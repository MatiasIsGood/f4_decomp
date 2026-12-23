// src/f4staging/f4blk_141d90000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <emmintrin.h>
#include <float.h>

// @f4 0x141d97b20
namespace f4m_141d97b20 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141d97b20 {
    // Takes the new reference, drops the old one.
    __forceinline hkRefPtr_141d97b20& operator=(hkReferencedObject* pointer)
    {
        if (pointer)
            pointer->addReference();
        if (object)
            object->removeReference();
        object = pointer;
        return *this;
    }
    hkReferencedObject* object;
};

// An object holding an hkRefPtr<T> at +0x38.  src: reasoned
struct HavokReferenceOwner_141d97b20 {
    void SetReference(hkReferencedObject* pointer);

    uint8_t unk000[0x38];
    hkRefPtr_141d97b20 object;
};

// src: reasoned name (replaces the held object)
void HavokReferenceOwner_141d97b20::SetReference(hkReferencedObject* pointer)
{
    object = pointer;
}
}   // namespace f4m_141d97b20

// @f4 0x141d97bb0
namespace f4m_141d97bb0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

class Shared_141d97bb0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((desired & 0xffff) == 0)
                Destroy();
        }
    }
};

extern Shared_141d97bb0* DAT_146543de0;

struct ScopedMemoryContext_141d97bb0
{
    explicit ScopedMemoryContext_141d97bb0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141d97bb0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141d97bb0()
{
    ScopedMemoryContext_141d97bb0 scope(0x35);
    Shared_141d97bb0* r = DAT_146543de0;
    if (r)
        r->Release();
}
}   // namespace f4m_141d97bb0

// @f4 0x141d97c40
namespace f4m_141d97c40 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// A static hkRefPtr (one reference-counted Havok object pointer).
extern hkReferencedObject* DAT_146543e10;

// src: reasoned name (drops the static pointer's reference and clears it)
void ReleaseHavokReference_141d97c40()
{
    if (DAT_146543e10)
        DAT_146543e10->removeReference();
    DAT_146543e10 = 0;
}
}   // namespace f4m_141d97c40

// @f4 0x141d97ca0
namespace f4m_141d97ca0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator *) throw();
extern void FUN_141b10d00(BSTArrayBase *) throw();

struct hkVector4f {
  __m128 v;
  hkVector4f() {}
  hkVector4f(float x, float y, float z, float w) : v(_mm_setr_ps(x, y, z, w)) {}
  hkVector4f(const hkVector4f &o) : v(o.v) {}
  hkVector4f &operator=(const hkVector4f &o) {
    v = o.v;
    return *this;
  }
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};

extern __m128 DAT_142db9e00, DAT_142db9e40, DAT_142db9ec0, DAT_142db9e50,
    DAT_142db9e60, DAT_142db9e70, DAT_142db9eb0, DAT_142db9dd0, DAT_142db9de0,
    DAT_142db9df0, DAT_142db9e80, DAT_142db9da0, DAT_142db9db0, DAT_142db9dc0;
extern hkVector4f DAT_143828470;
extern NiPoint3 DAT_145c08da0;
extern float DAT_1438532b4, DAT_1438532c4;

static __forceinline __m128 quadCos(const __m128 &inX) {
  __m128 x = _mm_andnot_ps(DAT_142db9e00, inX);
  __m128 y = _mm_mul_ps(x, DAT_142db9e40);
  __m128i one = *(__m128i *)&DAT_142db9ec0;
  __m128i two = _mm_add_epi32(one, one);
  __m128i four = _mm_add_epi32(two, two);
  __m128i emm2 = _mm_cvttps_epi32(y);
  emm2 = _mm_add_epi32(emm2, one);
  emm2 = _mm_andnot_si128(one, emm2);
  y = _mm_cvtepi32_ps(emm2);
  emm2 = _mm_sub_epi32(emm2, two);
  __m128i emm0 = _mm_andnot_si128(emm2, four);
  emm0 = _mm_slli_epi32(emm0, 29);
  __m128 sign_bit = _mm_castsi128_ps(emm0);
  __m128 xmm1 = DAT_142db9e50;
  __m128 xmm2 = DAT_142db9e60;
  __m128 xmm3 = DAT_142db9e70;
  xmm1 = _mm_mul_ps(y, xmm1);
  xmm2 = _mm_mul_ps(y, xmm2);
  xmm3 = _mm_mul_ps(y, xmm3);
  x = _mm_add_ps(x, xmm1);
  x = _mm_add_ps(x, xmm2);
  x = _mm_add_ps(x, xmm3);
  y = DAT_142db9dd0;
  __m128 z = _mm_mul_ps(x, x);
  y = _mm_mul_ps(y, z);
  y = _mm_add_ps(y, DAT_142db9de0);
  y = _mm_mul_ps(y, z);
  y = _mm_add_ps(y, DAT_142db9df0);
  y = _mm_mul_ps(y, z);
  y = _mm_mul_ps(y, z);
  __m128 tmp = _mm_mul_ps(z, DAT_142db9eb0);
  y = _mm_sub_ps(y, tmp);
  y = _mm_add_ps(y, DAT_142db9e80);
  __m128 y2 = _mm_load_ps((const float *)&DAT_142db9da0);
  y2 = _mm_mul_ps(y2, z);
  y2 = _mm_add_ps(y2, DAT_142db9db0);
  y2 = _mm_mul_ps(y2, z);
  y2 = _mm_add_ps(y2, DAT_142db9dc0);
  y2 = _mm_mul_ps(y2, z);
  y2 = _mm_mul_ps(y2, x);
  y2 = _mm_add_ps(y2, x);
  emm2 = _mm_and_si128(emm2, two);
  emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
  __m128 poly_mask = _mm_castsi128_ps(emm2);
  y2 = _mm_and_ps(poly_mask, y2);
  y = _mm_andnot_ps(poly_mask, y);
  y = _mm_or_ps(y, y2);
  y = _mm_min_ps(y, DAT_142db9e80);
  y = _mm_xor_ps(y, sign_bit);
  return y;
}

static __forceinline __m128 quadSin(const __m128 &inX) {
  __m128 x = _mm_andnot_ps(DAT_142db9e00, inX);
  __m128 sign_bit = _mm_and_ps(DAT_142db9e00, inX);
  __m128 y = _mm_mul_ps(x, DAT_142db9e40);
  __m128i one = *(__m128i *)&DAT_142db9ec0;
  __m128i two = _mm_add_epi32(one, one);
  __m128i four = _mm_add_epi32(two, two);
  __m128i emm2 = _mm_cvttps_epi32(y);
  emm2 = _mm_add_epi32(emm2, one);
  emm2 = _mm_andnot_si128(one, emm2);
  y = _mm_cvtepi32_ps(emm2);
  __m128i emm0 = _mm_and_si128(emm2, four);
  emm0 = _mm_slli_epi32(emm0, 29);
  __m128 swap_sign_bit = _mm_castsi128_ps(emm0);
  sign_bit = _mm_xor_ps(sign_bit, swap_sign_bit);
  __m128 xmm1 = DAT_142db9e50;
  __m128 xmm2 = DAT_142db9e60;
  __m128 xmm3 = DAT_142db9e70;
  xmm1 = _mm_mul_ps(y, xmm1);
  xmm2 = _mm_mul_ps(y, xmm2);
  xmm3 = _mm_mul_ps(y, xmm3);
  x = _mm_add_ps(x, xmm1);
  x = _mm_add_ps(x, xmm2);
  x = _mm_add_ps(x, xmm3);
  y = DAT_142db9dd0;
  __m128 z = _mm_mul_ps(x, x);
  y = _mm_mul_ps(y, z);
  y = _mm_add_ps(y, DAT_142db9de0);
  y = _mm_mul_ps(y, z);
  y = _mm_add_ps(y, DAT_142db9df0);
  y = _mm_mul_ps(y, z);
  y = _mm_mul_ps(y, z);
  __m128 tmp = _mm_mul_ps(z, DAT_142db9eb0);
  y = _mm_sub_ps(y, tmp);
  y = _mm_add_ps(y, DAT_142db9e80);
  __m128 y2 = DAT_142db9da0;
  y2 = _mm_mul_ps(y2, z);
  y2 = _mm_add_ps(y2, DAT_142db9db0);
  y2 = _mm_mul_ps(y2, z);
  y2 = _mm_add_ps(y2, DAT_142db9dc0);
  y2 = _mm_mul_ps(y2, z);
  y2 = _mm_mul_ps(y2, x);
  y2 = _mm_add_ps(y2, x);
  emm2 = _mm_and_si128(emm2, two);
  emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
  __m128 poly_mask = _mm_castsi128_ps(emm2);
  y2 = _mm_and_ps(poly_mask, y2);
  y = _mm_andnot_ps(poly_mask, y);
  y = _mm_or_ps(y, y2);
  y = _mm_min_ps(y, DAT_142db9e80);
  y = _mm_xor_ps(y, sign_bit);
  return y;
}

static __forceinline float hkCos(const float r) {
  __m128 rr = _mm_load_ss(&r);
  return _mm_cvtss_f32(quadCos(rr));
}
static __forceinline float hkSin(const float r) {
  __m128 rr = _mm_load_ss(&r);
  return _mm_cvtss_f32(quadSin(rr));
}

struct FlagsT { unsigned short v; FlagsT() : v(0) {} };
struct SysPtr { void *p; SysPtr() : p(0) {} };
struct BodyId { unsigned v; BodyId() : v(0xFFFFFFFF) {} };
class NiCollisionObject {
public:
  virtual void DestroyNiCollisionObject();
  char base[0x10];

protected:
  NiCollisionObject();
};

class bhkNPCollisionObjectBase : public NiCollisionObject {
public:
  bhkNPCollisionObjectBase()  {}
  virtual void LockMotionImpl();
  FlagsT flags;
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
  bhkNPCollisionObject()  {}
  virtual void CreateInstance();
  SysPtr system;
  BodyId systemBodyIdx;
};

class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject {
public:
  bhkNPCollisionObjectUnlinked() {}
  virtual void UnlinkedPlaceholder();
};

struct BSTEventSourceArray {
  BSTArrayHeapAllocator block;
  BSTArrayBase count;
  BSTEventSourceArray() {
    FUN_141b10fd0(&block);
    FUN_141b10d00(&count);
  }
};

struct BSTEventSourceLock {
  volatile BSSpinLock state;
  BSTEventSourceLock() {
    state.owningThread = 0;
    state.lockCount = 0;
  }
};
template <class T> struct BSTEventSource {
  BSTEventSourceLock lock;
  BSTEventSourceArray sinks, pendingRegisters, pendingUnregisters;
  bool notifying;
  BSTEventSource() : notifying(false) {}
};
struct bhkCharacterMoveFinishEvent;
struct bhkNonSupportContactEvent;
struct bhkCharacterStateChangeEvent;

class hknpCharacterStateManager;
class hknpCharacterState {
public:
  enum hknpCharacterStateType { kStateOnGround };
};
class hknpCharacterContext {
public:
  hknpCharacterContext(const hknpCharacterStateManager *,
                       hknpCharacterState::hknpCharacterStateType);
  char data[0x60];
};
class BSBound {
public:
  BSBound();
  char data[0x30];
};

struct MemoryContext {
  volatile unsigned category;
};
extern __declspec(thread) MemoryContext DAT_146a8c9c0;

struct hkStepInfo {
  float startTime, endTime, deltaTime, invDeltaTime;
};

struct hknpCharacterSurfaceInfo {
  bool isSurfaceDynamic;
  unsigned char supportedState;
  float surfaceDistanceExcess;
  hkVector4f surfaceNormal;
  hkVector4f surfaceVelocity;
  hknpCharacterSurfaceInfo(const hkVector4f &up)
      : isSurfaceDynamic(false), supportedState(2), surfaceDistanceExcess(0),
        surfaceNormal(up) {
    surfaceVelocity.v = _mm_setzero_ps();
  }
};

extern char DAT_143715828, DAT_1438533b8;
template <char *Sentinel> struct HashMapStub {
  unsigned long long pad;
  unsigned capacity, freeCount, goodCount, pad2;
  void *sentinel;
  void *pad3;
  void *entries;
  HashMapStub() : freeCount(0), goodCount(0), pad2(0), sentinel(Sentinel), entries(0) {}
};

class bhkCharacterControllerCinfo {
public:
  char pad0[0x28];
  hknpCharacterState::hknpCharacterStateType state;
  char pad1[0x8];
  const hknpCharacterStateManager *stateManager;
  float stepHeight;
  char pad2[0xc];
  float center, height, radius;
  char pad3[4];
  float actorHeight;
  char pad4[0xc];
  hkVector4f rotCenter;
};

class bhkNPCollisionObject;
struct ShapePair {
  void *a, *b;
  ShapePair() : a(0), b(0) {}
};
class bhkICharOrientationController;
class hknpShape;
struct DamageImpactData;

class bhkCharacterController : public bhkNPCollisionObjectUnlinked,
                               public BSTEventSource<bhkCharacterMoveFinishEvent>,
                               public BSTEventSource<bhkNonSupportContactEvent>,
                               public BSTEventSource<bhkCharacterStateChangeEvent> {
public:
  bhkCharacterController(const bhkCharacterControllerCinfo &arInfo);
  virtual void GetKeepDistanceImpl();
  hkVector4f ForwardVec;
  hkStepInfo StepInfo;
  hkVector4f OutVelocity, InitialVelocity, VelocityMod, Direction, RotCenter,
      PushDelta, FakeSupportStart, hkUp, hkSupportNorm;
  BSBound CollisionBound, BumperCollisionBound;
  NiPoint3 CachedLinearVelocity, RemainderDeltaWS;
  bhkICharOrientationController *pOrientationCtrl;
  hknpCharacterSurfaceInfo SurfaceInfo;
  hknpCharacterContext Context;
  unsigned iFlags;
  int eWantState;
  float fVelocityTime, fRotMod, fRotModTime, fCalculatePitchTimer, fAcrobatics,
      fCenter, fWaterHeight, fJumpHeight, fFallStartHeight, fFallTime, fGravity,
      fPitchAngle, fRollAngle, fPitchMult, fScale, fSwimFloatHeight,
      fActorHeight, fSpeedPct;
  unsigned iPushCount;
  int eShapeType, eSizedShapeType;
  ShapePair spShapes;
  float fRadius, fHeight, fDestRadius, fLODDistance;
  int eSize;
  unsigned iPriority;
  int iSupportCount;
  bhkNPCollisionObject *spSupportBody;
  float fBumpedForce;
  bhkNPCollisionObject *spBumpedBody, *spBumpedCharCollisionObject;
  HashMapStub<&DAT_143715828> BumpedBodyIdExpirationM;
  void *pUserData;
  HashMapStub<&DAT_1438533b8> DamageImpacts;
  float fMaxSlope;
  unsigned eSupportMaterial;
  int eSupportLayer;
  float fStepHeight, StepHeightMod, StepHeightModTimer;
  const float fCastDepthC;
  unsigned iNumCollisions, uiStickyCollisionGroup;
  bool bAllSurfacesStopped, bStickyCollisions, bFakeSupport, bCalculatePitch,
      bUseBumper, bHasBumper, bInAirPreMove;
};

// src: PC_PDB_2019 0x141d97ca0
bhkCharacterController::bhkCharacterController(const bhkCharacterControllerCinfo &arInfo)
    : ForwardVec(1.0f, 0.0f, 0.0f, 0.0f), OutVelocity(DAT_143828470),
      InitialVelocity(DAT_143828470), VelocityMod(DAT_143828470),
      Direction(DAT_143828470), RotCenter(arInfo.rotCenter),
      PushDelta(DAT_143828470), FakeSupportStart(DAT_143828470),
      hkUp(0.0f, 0.0f, 1.0f, 0.0f), hkSupportNorm(DAT_143828470),
      CachedLinearVelocity(DAT_145c08da0), RemainderDeltaWS(DAT_145c08da0),
      pOrientationCtrl(0), SurfaceInfo(hkVector4f(0.0f, 0.0f, 1.0f, 0.0f)), Context(arInfo.stateManager, arInfo.state),
      iFlags(0), eWantState(0), fVelocityTime(0), fRotMod(0), fRotModTime(0),
      fCalculatePitchTimer(0), fAcrobatics(0), fCenter(arInfo.center),
      fWaterHeight(-FLT_MAX), fJumpHeight(0), fFallStartHeight(0),
      fFallTime(0), fGravity(1.0f), fPitchAngle(0), fRollAngle(0),
      fPitchMult(1.0f), fScale(1.0f), fSwimFloatHeight(0),
      fActorHeight(arInfo.actorHeight), fSpeedPct(0), iPushCount(0),
      eShapeType(2), eSizedShapeType(2), fRadius(arInfo.radius),
      fHeight(arInfo.height), fDestRadius(arInfo.radius), fLODDistance(-1.0f),
      eSize(0), iPriority(0), iSupportCount(0), spSupportBody(0),
      fBumpedForce(0), spBumpedBody(0), spBumpedCharCollisionObject(0),
      pUserData(0), fMaxSlope(hkCos(DAT_1438532c4 * DAT_1438532b4)),
      eSupportMaterial(0), eSupportLayer(0),
      fStepHeight(arInfo.stepHeight), StepHeightMod(0), StepHeightModTimer(0),
      fCastDepthC(fStepHeight / hkSin(fMaxSlope) * fMaxSlope), iNumCollisions(0), uiStickyCollisionGroup(0),
      bAllSurfacesStopped(false), bStickyCollisions(false), bFakeSupport(false),
      bCalculatePitch(true), bUseBumper(false), bHasBumper(false),
      bInAirPreMove(false) {
  StepInfo.deltaTime = 0;
  unsigned previous = DAT_146a8c9c0.category;
  DAT_146a8c9c0.category = previous;
}
}   // namespace f4m_141d97ca0
