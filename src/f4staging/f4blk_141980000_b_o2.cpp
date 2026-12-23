// src/f4staging/f4blk_141980000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14198b0e0
#pragma push_macro("g_vectorfConstants")
namespace f4m_14198b0e0 {
#define g_vectorfConstants DAT_143828450

class hkLocalFrame {
public:
    void getTransformToRoot(hkTransformf &transform) const;
};
class hkbSpatialQueryInterface {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void lock();
    virtual void unlock();
};
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {
public:
    virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8();
    virtual void p9(); virtual void p10(); virtual void p11(); virtual void p12(); virtual void p13();
    virtual void getRigidBodyTransformImpl(void *rigidBody, hkQsTransformf &transformOut) const;
    virtual void getRigidBodyFutureTransformImpl(void *rigidBody, hkReal timestep, hkQsTransformf &futureTransformOut) const;
};
class hkbCharacter;
class hkbHandle : public hkReferencedObject {
public:
    const hkLocalFrame *m_frame;
    void *m_rigidBody;
    hkbCharacter *m_character;
    void getExtrapolatedWorldFromHandle(hkbPhysicsInterface *physicsInterface, hkTransformf &worldFromHandle,
                                        hkReal timeStep) const;
};

// src: PC_PDB_2019 0x14198b0e0
void hkbHandle::getExtrapolatedWorldFromHandle(hkbPhysicsInterface *physicsInterface, hkTransformf &worldFromHandle,
                                               hkReal timeStep) const {
    if (!m_rigidBody && !m_character) {
        worldFromHandle.setIdentity();
        return;
    }
    hkTransformf frameFromRoot;
    if (!m_frame) {
        frameFromRoot.setIdentity();
    } else {
        m_frame->getTransformToRoot(frameFromRoot);
    }
    if (!m_rigidBody) {
        return;
    }
    if (!physicsInterface) {
        worldFromHandle.setIdentity();
        return;
    }
    hkQsTransformf rigidBodyTransform;
    physicsInterface->lock();
    if (timeStep > 0.0f) {
        physicsInterface->getRigidBodyFutureTransformImpl(m_rigidBody, timeStep, rigidBodyTransform);
    } else {
        physicsInterface->getRigidBodyTransformImpl(m_rigidBody, rigidBodyTransform);
    }
    physicsInterface->unlock();
    worldFromHandle.setMul(rigidBodyTransform, frameFromRoot);
}
}   // namespace f4m_14198b0e0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14198b240
namespace f4m_14198b240 {
struct CompareRecord_14198b240 {
    uint8_t unk00[0x10];
    uint64_t field10;   
    uint64_t field18;   
    uint64_t field20;   
    uint16_t field28;   
};

bool FUN_14198b240(const CompareRecord_14198b240* lhs, const CompareRecord_14198b240* rhs)
{
    return lhs->field10 == rhs->field10
        && lhs->field18 == rhs->field18
        && lhs->field20 == rhs->field20
        && lhs->field28 == rhs->field28;
}
}   // namespace f4m_14198b240

// @f4 0x14198b270
namespace f4m_14198b270 {
// Quad of four floats the engine's math helpers work on.
typedef __m128 hkQuad;

namespace hkMath
{
hkQuad FUN_14198b270(const hkQuad& q);
}

// src: PC_PDB_2019 0x14198b270
hkQuad hkMath::FUN_14198b270(const hkQuad& q)
{
    __m128i i = _mm_castps_si128(q);
    i = _mm_slli_epi32(i, 1);
    i = _mm_srli_epi32(i, 1);
    return _mm_castsi128_ps(i);
}
}   // namespace f4m_14198b270

// @f4 0x14198b290
namespace f4m_14198b290 {
// src: PC_PDB_2019 0x14198b290

extern "C" {
extern const __m128 DAT_142c4c7e0;
extern const __m128 DAT_143828470;
extern const __m128 DAT_143828650;
}

class hkStringPtr
{
public:
    const char* m_string;
    hkStringPtr();
};

class hkVector4f
{
public:
    __m128 m_quad;
    hkVector4f() {}
    hkVector4f(const __m128& a_quad) : m_quad(a_quad) {}
};

class hkQuaternionf
{
public:
    __m128 m_quad;
    hkQuaternionf() {}
    hkQuaternionf(const __m128& a_quad) : m_quad(a_quad) {}
};

struct HandAxes
{
    hkVector4f m_elbowAxisLS;
    hkVector4f m_backHandNormalLS;
    __forceinline HandAxes(__m128 a_axis) : m_elbowAxisLS(a_axis), m_backHandNormalLS(a_axis) {}
};

class hkbHandIkDriverInfo
{
public:
    struct Hand : HandAxes
    {
        hkVector4f m_handOffsetLS;
        hkQuaternionf m_handOrienationOffsetLS;
        float m_maxElbowAngleDegrees;
        float m_minElbowAngleDegrees;
        short m_shoulderIndex;
        short m_shoulderSiblingIndex;
        short m_elbowIndex;
        short m_elbowSiblingIndex;
        short m_wristIndex;
        char m_enforceEndPosition;
        char m_enforceEndRotation;
        char m_pad[4];
        hkStringPtr m_localFrameName;

        Hand();
    };
};

hkbHandIkDriverInfo::Hand::Hand()
    : HandAxes(DAT_142c4c7e0),
      m_handOffsetLS(DAT_143828470),
      m_handOrienationOffsetLS(DAT_143828650),
      m_maxElbowAngleDegrees(180.0f),
      m_minElbowAngleDegrees(0.0f),
      m_shoulderIndex(-1),
      m_shoulderSiblingIndex(-1),
      m_elbowIndex(-1),
      m_elbowSiblingIndex(-1),
      m_wristIndex(-1),
      m_enforceEndPosition(1),
      m_enforceEndRotation(0),
      m_localFrameName()
{
}
}   // namespace f4m_14198b290

// @f4 0x14198b300
namespace f4m_14198b300 {
// The SIMD constant contains 1.0f in all four lanes.
extern const hkQuadFloat32 DAT_143828480;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
};

class hkbHandIkDriverInfo : public hkReferencedObject
{
public:
    struct Hand
    {
        hkVector4f m_elbowAxisLS;
        hkVector4f m_backHandNormalLS;
        hkVector4f m_handOffsetLS;
        hkQuaternionf m_handOrienationOffsetLS;
        hkFloat32 m_maxElbowAngleDegrees;
        hkFloat32 m_minElbowAngleDegrees;
        hkInt16 m_shoulderIndex;
        hkInt16 m_shoulderSiblingIndex;
        hkInt16 m_elbowIndex;
        hkInt16 m_elbowSiblingIndex;
        hkInt16 m_wristIndex;
        hkBool m_enforceEndPosition;
        hkBool m_enforceEndRotation;
        hkStringPtr m_localFrameName;
    };

    bool isValid(const hkaSkeleton* skeleton, hkStringPtr& errorString) const;

    hkArray<Hand> m_hands;
    hkInt8 m_fadeInOutCurve;
};

// As in hkVector4f::isNormalized, check only the three directional components.
static __forceinline bool isNormalizedDirection(const hkVector4f& direction, hkFloat32 epsilon = 1e-4f)
{
    if (direction.isOk<3>()) {
        const hkSimdFloat32 lengthDifference =
            direction.lengthSquared<3>() - hkSimdFloat32::convert(DAT_143828480);
        hkSimdFloat32 lengthError;
        lengthError.setAbs(lengthDifference);
        return lengthError < hkSimdFloat32::fromFloat(epsilon);
    }
    return false;
}

// src: PC_PDB_2019 0x14198b300
bool hkbHandIkDriverInfo::isValid(const hkaSkeleton* skeleton, hkStringPtr& errorString) const
{
    for (int i = 0; i < m_hands.getSize(); ++i) {
        const Hand& hand = m_hands[i];
        hkInt16 shoulderIndex;
        hkInt16 elbowIndex;
        hkInt16 wristIndex;
        if ((shoulderIndex = hand.m_shoulderIndex) < 0 || (elbowIndex = hand.m_elbowIndex) < 0 ||
            (wristIndex = hand.m_wristIndex) < 0) {
            errorString = "You must specify all three bone indices.";
            return false;
        }
        if (shoulderIndex == elbowIndex || shoulderIndex == wristIndex || elbowIndex == wristIndex) {
            errorString = "You must specify unique bone indices for the three bones.";
            return false;
        }
        if (!isNormalizedDirection(hand.m_elbowAxisLS)) {
            errorString = "Elbow axis must be normalized.";
            return false;
        }
        if (!isNormalizedDirection(hand.m_backHandNormalLS)) {
            errorString = "Back hand normal must be normalized.";
            return false;
        }
        if (skeleton) {
            int elbowDepth = -1;
            int shoulderDepth = -1;
            hkInt16 boneIndex = wristIndex;
            for (int depth = 0; boneIndex != -1; ++depth) {
                if (boneIndex == elbowIndex) {
                    elbowDepth = depth;
                }
                if (boneIndex == shoulderIndex) {
                    shoulderDepth = depth;
                }
                boneIndex = skeleton->m_parentIndices[boneIndex];
            }
            if (elbowDepth <= 0 || shoulderDepth <= 0 || elbowDepth >= shoulderDepth) {
                errorString = "The bones are out of order.  The shoulder must be rootward of the elbow and the elbow "
                              "must be rootward of the wrist.";
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_14198b300

// @f4 0x14198b590
namespace f4m_14198b590 {
struct Transform_14198b590 {
    uint8_t unk00[0x40];
};

struct Object_14198b590 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(Transform_14198b590* out);
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual Object_14198b590* unk48();
};

void FUN_141507a10(void* dest, Transform_14198b590* a, Transform_14198b590* b);

void FUN_14198b590(Object_14198b590* object, void* dest)
{
    if (object->unk48() != 0)
    {
        Transform_14198b590 local60;
        Transform_14198b590 local20;
        Object_14198b590* node = object->unk48();
        FUN_14198b590(node, &local60);
        object->unk20(&local20);
        FUN_141507a10(dest, &local60, &local20);
    }
    else
    {
        object->unk20((Transform_14198b590*)dest);
    }
}
}   // namespace f4m_14198b590

// @f4 0x14198b620
namespace f4m_14198b620 {
typedef void (*Callback0V)(void);
typedef uint64_t (*Callback1R)(uint64_t);
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_141654140(uint64_t, uint64_t, uint64_t);

void FUN_14198b620(int64_t *argument1,uint64_t argument2)
{
  int64_t *value1;
  uint8_t buffer48 [64];

  ((Callback0V)(*(uint64_t *)(*argument1 + 0x30)))();
  for (value1 = (int64_t *)((Callback1R)(*(uint64_t *)(*argument1 + 0x48)))((uint64_t)(argument1)); value1 != (int64_t *)0x0;
      value1 = (int64_t *)((Callback1R)(*(uint64_t *)(*value1 + 0x48)))((uint64_t)(value1))) {
    ((Callback2V)(*(uint64_t *)(*value1 + 0x20)))((uint64_t)(value1), (uint64_t)(buffer48));
    FUN_141654140((uint64_t)(argument2), (uint64_t)(buffer48), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_14198b620

// @f4 0x14198b690
namespace f4m_14198b690 {
// src: PC_PDB_2019 0x14198b690
// hkLocalFrame::getLocalPosition

struct __declspec(align(16)) hkVector4f
{
    __m128 m_quad;
};

struct __declspec(align(16)) hkTransformf
{
    unsigned char m_rotation[0x30];     // 0x00
    hkVector4f m_translation;           // 0x30
};

class hkLocalFrame
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void getTransform(hkTransformf& transform) const;    // slot 4 (0x20)
    virtual void getLocalPosition(hkVector4f& position) const;
};

void hkLocalFrame::getLocalPosition(hkVector4f& position) const
{
    hkTransformf transform;
    getTransform(transform);
    position.m_quad = transform.m_translation.m_quad;
}
}   // namespace f4m_14198b690

// @f4 0x14198b6c0
namespace f4m_14198b6c0 {
typedef float hkReal;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        m_data[m_size] = t;
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    unsigned int m_memSizeAndRefCount;
};

class hkTransformf;
class hkVector4f;
class hkLocalFrameCollector;
class hkLocalFrameGroup;

class hkLocalFrame : public hkReferencedObject
{
public:
    virtual void getLocalTransform(hkTransformf& transform) const = 0;
    virtual void setLocalTransform(const hkTransformf& transform) = 0;
    virtual void getLocalPosition(hkVector4f& position) const;
    virtual void getNearbyFrames(const hkVector4f& target, hkReal maxDistance, hkLocalFrameCollector& collector) const = 0;
    virtual const char* getName() const = 0;
    virtual const hkLocalFrame* getParentFrame() const = 0;
    virtual void setParentFrame(const hkLocalFrame* parentFrame) = 0;
    virtual int getNumChildFrames() const = 0;
    virtual hkLocalFrame* getChildFrame(int i) const = 0;
    virtual const hkLocalFrameGroup* getGroup() const = 0;
    virtual void setGroup(const hkLocalFrameGroup* localFrameGroup) = 0;
    virtual void getDescendants(hkArrayBase<const hkLocalFrame*>& descendants, hkMemoryAllocator& a) const;
};

// Appends every frame below this one, depth first.
// src: PC_PDB_2019 0x14198b6c0
void hkLocalFrame::getDescendants(hkArrayBase<const hkLocalFrame*>& descendants, hkMemoryAllocator& a) const
{
    if (getNumChildFrames() == 0)
    {
        return;
    }
    for (int i = 0; i < getNumChildFrames(); i++)
    {
        const hkLocalFrame* child = getChildFrame(i);
        if (child)
        {
            descendants._pushBack(a, child);
            child->getDescendants(descendants, a);
        }
    }
}
}   // namespace f4m_14198b6c0

// @f4 0x14198b8a0
namespace f4m_14198b8a0 {
struct SourceData {
    uint8_t unknown000[0x10];
    __m128 unknown010;
    __m128 unknown020;
    __m128 unknown030;
    __m128 unknown040;
};

void FUN_14198b8a0(SourceData* source, __m128* destination)
{
    destination[0] = source->unknown010;
    destination[1] = source->unknown020;
    destination[2] = source->unknown030;
    destination[3] = source->unknown040;
}
}   // namespace f4m_14198b8a0

// @f4 0x14198b8d0
namespace f4m_14198b8d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkTransformf
{
    __m128 data[4];
};

class hkSimpleLocalFrame
{
public:
    uint8_t base[0x10];
    hkTransformf m_transform;
    uint8_t unknown050[0x30];
};

void FUN_14198b8d0(hkSimpleLocalFrame* object, const hkTransformf& transform)
{
    object->m_transform = transform;
}
}   // namespace f4m_14198b8d0

// @f4 0x14198b900
namespace f4m_14198b900 {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkTransformf
{
public:
    hkVector4f m_rotation[3];
    hkVector4f m_translation;
};

class hkSimpleLocalFrame
{
public:
    virtual void getLocalPosition(hkVector4f& position) const;

    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
    hkTransformf m_transform;
};

// The frame's position relative to its parent is the translation of its transform.
// src: PC_PDB_2019 0x14198b900
void hkSimpleLocalFrame::getLocalPosition(hkVector4f& position) const
{
    position.m_quad = m_transform.m_translation.m_quad;
}
}   // namespace f4m_14198b900

// @f4 0x14198ba10
namespace f4m_14198ba10 {
// src: PC_PDB_2019 0x14198ba10  virtual int hkSimpleLocalFrame::getNumChildFrames() const
struct FUN_14198ba10
{
    uint8_t pad0[0x58];   // 0x00
    int value;                // 0x58
    int get() const;
};

int FUN_14198ba10::get() const
{
    return value;
}
}   // namespace f4m_14198ba10

// @f4 0x14198ba20
namespace f4m_14198ba20 {
// src: PC_PDB_2019 0x14198ba20
//
// hkSimpleLocalFrame::getChildFrame: the frame keeps its children in an array,
// so a child is the array's data block indexed by the child's position. The
// array's own header is not modelled here; its block pointer is read by offset.

class hkLocalFrame;

class hkSimpleLocalFrame
{
public:
	virtual hkLocalFrame* getChildFrame(int i) const;
};

hkLocalFrame* hkSimpleLocalFrame::getChildFrame(int i) const
{
	hkLocalFrame* const* pChildren = *(hkLocalFrame* const* const*)((char*)this + 0x50);
	return pChildren[i];
}
}   // namespace f4m_14198ba20

// @f4 0x14198ba40
namespace f4m_14198ba40 {
struct Object;

struct Object
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_14198ba40(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m68 != 0)
    {
        HkRemoveReference(apArg1->m68);
    }
    apArg1->m68 = apArg2;
}
}   // namespace f4m_14198ba40

// @f4 0x14198bb10
namespace f4m_14198bb10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_14198bb10(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14198bb10

// @f4 0x14198bb80
namespace f4m_14198bb80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14198b780(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14198bb80(hkObj* self, uint32_t flags) {
    FUN_14198b780(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14198bb80

// @f4 0x14198bbe0
namespace f4m_14198bbe0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkLocalFrame;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x14198bbe0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<const hkLocalFrame*>::_pushBack(hkMemoryAllocator& alloc, const hkLocalFrame* const& t);
}   // namespace f4m_14198bbe0

// @f4 0x14198bc40
namespace f4m_14198bc40 {
struct Obj_14198bc40
{
    char pad[104];
    __int64 f;
};

__int64 FUN_14198bc40(Obj_14198bc40* p)
{
    return p->f;
}
}   // namespace f4m_14198bc40

// @f4 0x14198bc50
namespace f4m_14198bc50 {
struct UnkObject_14198bc50 {
    uint8_t unk00[0x70];
    uint64_t unk70;
};

uint64_t FUN_14198bc50(UnkObject_14198bc50* obj)
{
    return obj->unk70 & ~1ull;
}
}   // namespace f4m_14198bc50

// @f4 0x14198bc60
namespace f4m_14198bc60 {
struct Obj_14198bc60
{
    char pad[96];
    __int64 f;
    __int64 FUN_14198bc60();
};

__int64 Obj_14198bc60::FUN_14198bc60()
{
    return f;
}
}   // namespace f4m_14198bc60

// @f4 0x14198bc70
namespace f4m_14198bc70 {
class hkLocalFrame;
class hkSimpleLocalFrame { public: unsigned __int64 prefix[11]; const hkLocalFrame* m_parentFrame; virtual void setParentFrame(const hkLocalFrame*); };
// src: PC_PDB_2019 0x14198bc70
void hkSimpleLocalFrame::setParentFrame(const hkLocalFrame* parentFrame) { m_parentFrame = parentFrame; }
}   // namespace f4m_14198bc70

// @f4 0x14198bc80
#pragma push_macro("g_vectorfConstants")
namespace f4m_14198bc80 {
#define g_vectorfConstants DAT_143828450

class hkLocalFrame;
class hkLocalFrameGroup;
class hkbCharacter;
class hkbHandle;
class hkLocalFrameCollector : public hkReferencedObject {
public:
};

class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkReferencedObject *m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;

  __forceinline hkbHandle() : m_rigidBody(0) {}
  __forceinline void clear() throw() {
    m_frame = 0;
    if ((&m_rigidBody)[0]) (&m_rigidBody)[0]->removeReference();
    m_rigidBody = 0;
    (&m_character)[0] = 0;
    (&m_animationBoneIndex)[0] = -1;
  }
  __forceinline bool isValid() const throw() { return (m_rigidBody != 0) || (m_character != 0); }
  __forceinline void operator=(const hkbHandle &handle) throw() {
    m_frame = handle.m_frame;
    if (handle.m_rigidBody) handle.m_rigidBody->addReference();
    if (m_rigidBody) m_rigidBody->removeReference();
    (&m_rigidBody)[0] = handle.m_rigidBody;
    m_character = handle.m_character;
    m_animationBoneIndex = handle.m_animationBoneIndex;
  }
};

class hkbClosestLocalFrameCollector : public hkLocalFrameCollector {
public:
  hkbClosestLocalFrameCollector(const char *localFrameName) throw();
  virtual ~hkbClosestLocalFrameCollector() throw();
  virtual void addFrame(const hkLocalFrame *frame, float distance);
  void setCharacterAndBone(hkbCharacter *character, short animationBoneIndex) throw();

  hkbHandle m_handle;
  float m_closestDist;
  hkbHandle m_defaultHandle;
  float m_minDistance;
  const char *m_localFrameName;
  const hkLocalFrameGroup *m_group;
};

class hkLocalFrame {
public:
  virtual ~hkLocalFrame();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void getNearbyFrames(const hkVector4f &target, float maxDistance, hkLocalFrameCollector &collector) const;
  __forceinline void getNearby(const hkVector4f &target, float maxDistance, hkLocalFrameCollector &collector) const throw() {
    getNearbyFrames(target, maxDistance, collector);
  }
};

struct hkaSkeletonX {
  struct LocalFrameOnBone {
    const hkLocalFrame *m_localFrame;
    short m_boneIndex;
  };
  char pad[0x68];
  hkArray<LocalFrameOnBone> m_localFrames;
};
struct hkbCharacterSetupX {
  char pad[0x20];
  hkaSkeletonX *m_skeleton;
};
class hkbCharacter {
public:
  char pad[0x78];
  hkbCharacterSetupX *m_setup;
};
class hkbContext {
public:
  hkbCharacter *m_character;
};

class hkbHandleUtils {
public:
  static bool getHandleOnSkeleton(const hkbContext &context, const char *localFrameName, hkbHandle &handleOut) throw();
};

// src: PC_PDB_2019 0x14198bc80
bool hkbHandleUtils::getHandleOnSkeleton(const hkbContext &context, const char *localFrameName, hkbHandle &handleOut) throw() {
  handleOut.clear();
  const hkaSkeletonX *skeleton = context.m_character->m_setup->m_skeleton;
  if (!localFrameName || !localFrameName[0]) {
    return false;
  }
  for (int i = 0; i < skeleton->m_localFrames.getSize(); i++) {
    const hkLocalFrame *localFrame = skeleton->m_localFrames[i].m_localFrame;
    hkVector4f target = hkVector4f::getZero();
    hkbClosestLocalFrameCollector collector(localFrameName);
    const hkaSkeletonX::LocalFrameOnBone &lf = skeleton->m_localFrames[i];
    collector.setCharacterAndBone(context.m_character, lf.m_boneIndex);
    localFrame->getNearby(target, 3.40282e+38f, collector);
    if (collector.m_handle.isValid()) {
      handleOut = collector.m_handle;
      return true;
    }
  }
  return false;
}
}   // namespace f4m_14198bc80
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14198beb0
namespace f4m_14198beb0 {
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void GetClassType() const;
    virtual void CalcContentStatistics() const;
    virtual void DeleteThisReferencedObject() const;

    union {
        volatile long iReferences;
        struct {
            uint16_t usCount;
            uint16_t usAllocatedSize;
        };
    };

    void RemoveReference() const {
        if (!usAllocatedSize) {
            return;
        }
        long iBefore;
        long iAfter;
        do {
            iBefore = iReferences;
            union PackedCount {
                long iWord;
                struct {
                    unsigned uiCount : 16;
                    unsigned uiAlloc : 16;
                };
            } kNext;
            kNext.iWord = iBefore;
            --kNext.uiCount;
            iAfter = kNext.iWord;
        } while (_InterlockedCompareExchange(
                     &const_cast<hkReferencedObject*>(this)->iReferences,
                     iAfter,
                     iBefore) != iBefore);
        if (!static_cast<uint16_t>(iAfter)) {
            DeleteThisReferencedObject();
        }
    }
};

struct RefPtr {
    hkReferencedObject* pPtr;

    void Release() {
        if (pPtr) {
            pPtr->RemoveReference();
        }
        pPtr = 0;
    }
};

class hkbHandle : public hkReferencedObject {
public:
    void* pFrame;
    RefPtr spRigidBody;
    void* pCharacter;
    uint8_t ucPad28[0x10];

    void DestroyHandle() {
        spRigidBody.Release();
        this->hkBaseObject::~hkBaseObject();
    }
};

class hkbClosestLocalFrameCollector : public hkReferencedObject {
public:
    hkbHandle kHandle1;
    hkbHandle kHandle2;

    void FUN_14198beb0();
};

void hkbClosestLocalFrameCollector::FUN_14198beb0() {
    kHandle2.DestroyHandle();
    kHandle1.DestroyHandle();
    this->hkBaseObject::~hkBaseObject();
}
}   // namespace f4m_14198beb0

// @f4 0x14198bf70
namespace f4m_14198bf70 {
class hkBaseObject {
public:
    virtual ~hkBaseObject();
};
class hkReferencedObject : public hkBaseObject {
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    uint32_t m_memSizeAndRefCount;
};
class hkbCharacterController;
template <class T> struct hkRefPtr { T* ptr; hkRefPtr() : ptr(0) {} };
class hkVector4f { public: __m128 m_quad; hkVector4f() {} hkVector4f(const hkVector4f& other) : m_quad(other.m_quad) {} };
extern hkVector4f DAT_143828470;
class hkbCharacterControllerDriver : public hkReferencedObject {
public:
    hkbCharacterControllerDriver();
    virtual ~hkbCharacterControllerDriver();
    hkRefPtr<hkbCharacterController> m_controller;
    hkVector4f m_expectedPosition;
    hkVector4f m_horizontalDisplacement;
    float m_verticalDisplacement;
    bool m_isSupported;
    hkVector4f m_supportingNormal;
    hkVector4f m_storedPosition;
    hkVector4f m_storedLinearVelocity;
    bool m_isEnabled;
};

// src: PC_PDB_2019 0x14198bf70
hkbCharacterControllerDriver::hkbCharacterControllerDriver()
    : m_expectedPosition(DAT_143828470), m_horizontalDisplacement(DAT_143828470),
      m_verticalDisplacement(0.0f), m_isSupported(true), m_supportingNormal(DAT_143828470),
      m_storedPosition(DAT_143828470), m_storedLinearVelocity(DAT_143828470), m_isEnabled(true)
{}
}   // namespace f4m_14198bf70

// @f4 0x14198bfe0
namespace f4m_14198bfe0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};


extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142de2160[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* FUN_14198bfe0(Object* apArg1)
{
    apArg1->m0 = DAT_142de2160;
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_14198bfe0
