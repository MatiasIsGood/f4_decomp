// src/f4staging/f4blk_140730000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x140734220
namespace f4m_140734220 {
struct Vec { float x, y, z, w; };

extern "C" uint16_t FUN_1403aa990(float f);

void FUN_140734220(uint16_t* out, Vec* v)
{
    __m128 v0 = _mm_load_ps(&v->x);
    out[0] = FUN_1403aa990(_mm_cvtss_f32(v0));
    __m128 v1 = _mm_load_ss(&v->y);
    out[1] = FUN_1403aa990(_mm_cvtss_f32(v1));
}
}   // namespace f4m_140734220

// @f4 0x140734370
namespace f4m_140734370 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140734370(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140734370

// @f4 0x1407343c0
namespace f4m_1407343c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407343c0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407343c0

// @f4 0x140734560
namespace f4m_140734560 {
extern const __m128 DAT_142c5af30, DAT_142c5aed0;
namespace BSRandom {
float FloatTwoPi();
}
namespace DirectX {
void XMScalarSinCos(float *pSin, float *pCos, float Value);
}
struct RotationAxes {
  __m128 rows[4];
  static RotationAxes aroundZ(float radians) {
    float sine, cosine;
    DirectX::XMScalarSinCos(&sine, &cosine, radians);
    __m128 x = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    RotationAxes a;
    a.rows[0] = x;
    a.rows[1] = _mm_mul_ps(_mm_shuffle_ps(x, x, 0xe1), DAT_142c5af30);
    a.rows[2] = DAT_142c5aed0;
    a.rows[3] = _mm_setr_ps(0, 0, 0, 1);
    return a;
  }
};
struct AxisValue {
  __m128 data;
  AxisValue(__m128 v) : data(v) {}
  operator __m128() const { return data; }
  AxisValue operator+(AxisValue v) const { return _mm_add_ps(data, v.data); }
  AxisValue operator*(AxisValue v) const { return _mm_mul_ps(data, v.data); }
  template <int lane> AxisValue splat() const {
    return _mm_shuffle_ps(data, data, _MM_SHUFFLE(lane, lane, lane, lane));
  }
};
class NiMatrix3 {
public:
  struct Row {
    float cells[4];
    Row &operator=(const Row &rhs) {
      cells[0] = rhs.cells[0];
      cells[1] = rhs.cells[1];
      cells[2] = rhs.cells[2];
      cells[3] = rhs.cells[3];
      return *this;
    }
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];

  NiMatrix3 operator*(NiMatrix3 const &rhs) const {
    NiMatrix3 product;
    AxisValue xAxis = AxisValue(static_cast<__m128>(row[0]));
    AxisValue yAxis = AxisValue(static_cast<__m128>(row[1]));
    AxisValue zAxis = AxisValue(static_cast<__m128>(row[2]));
    AxisValue first(static_cast<__m128>(rhs.row[0]));
    AxisValue firstX = first.splat<0>() * xAxis;
    product.row[0] =
        (first.splat<1>() * yAxis + firstX) + first.splat<2>() * zAxis;
    AxisValue second(static_cast<__m128>(rhs.row[1]));
    product.row[1] = (second.splat<1>() * yAxis + second.splat<0>() * xAxis) +
                     second.splat<2>() * zAxis;
    AxisValue third(static_cast<__m128>(rhs.row[2]));
    product.row[2] = (third.splat<1>() * yAxis + third.splat<0>() * xAxis) +
                     third.splat<2>() * zAxis;
    return product;
  }
};

class __declspec(align(16)) NiPoint3A {
public:
  float x, y, z;
  NiPoint3A(const NiPoint3 &point) : x(point.x), y(point.y), z(point.z) {}
};
class BSUtilities {
public:
  static void GetRotationZToVectorTranspose(const NiPoint3A &apVector,
                                            NiMatrix3 &arResult);
};
class TESObjectCELL;
class NiAVObject;
class BSTempEffectParticle {
public:
  static BSTempEffectParticle *Spawn(TESObjectCELL *apCell, float afLifetime,
                                     const char *apParticleFilename,
                                     const NiMatrix3 &aRotation,
                                     const NiPoint3 &aPosition, float afScale,
                                     unsigned int auiFlags,
                                     NiAVObject *apFollowObject);
  static BSTempEffectParticle *Spawn(TESObjectCELL *apCell, float afLifetime,
                                     const char *apParticleFilename,
                                     const NiPoint3 &aVector,
                                     const NiPoint3 &aPosition, float afScale,
                                     unsigned int aiFlags,
                                     NiAVObject *apFollowObject);
};
// src: PC_PDB_2019 0x140734560
BSTempEffectParticle *
BSTempEffectParticle::Spawn(TESObjectCELL *apCell, float afLifetime,
                            const char *apParticleFilename,
                            const NiPoint3 &aVector, const NiPoint3 &aPosition,
                            float afScale, unsigned int aiFlags,
                            NiAVObject *apFollowObject) {
  RotationAxes spin = RotationAxes::aroundZ(-BSRandom::FloatTwoPi());
  NiMatrix3 rotation;
  rotation.row[0] = spin.rows[0];
  rotation.row[1] = spin.rows[1];
  rotation.row[2] = spin.rows[2];
  NiPoint3A aligned(aVector);
  NiMatrix3 particleRot;
  BSUtilities::GetRotationZToVectorTranspose(aligned, particleRot);
  particleRot = particleRot * rotation;
  return Spawn(apCell, afLifetime, apParticleFilename, particleRot, aPosition,
               afScale, aiFlags, apFollowObject);
}
}   // namespace f4m_140734560

// @f4 0x140734cc0
namespace f4m_140734cc0 {
void FUN_140734ce0(void *object);

void FUN_140734cc0(void *object, void *value) {
  char *bytes = static_cast<char *>(object);
  *reinterpret_cast<void **>(bytes + 0xe0) = value;
  FUN_140734ce0(object);
}
}   // namespace f4m_140734cc0

// @f4 0x140734ce0
namespace f4m_140734ce0 {
struct Inner_140734ce0 {
    uint8_t unk00[0xa0];
    uint8_t unkA0[8];
};

struct Owner_140734ce0 {
    uint8_t unk00[0x30];
    Inner_140734ce0* inner;
    uint8_t unk38[0xa8];
    void* unkE0;
    uint8_t unkE8[8];
    uint8_t unkF0[8];
    uint8_t unkF8[8];
};

struct Request_140734ce0 {
    void* unkE0;
    void* innerData;
    Inner_140734ce0* inner;
    void* dataF0;
    void* dataF8;
    bool enabled;
    bool visible;
    bool unk4a;
    uint64_t unk50;
};

struct Manager_140734ce0;
extern Manager_140734ce0* DAT_1459da120;

void FUN_140734d70(Owner_140734ce0* owner);
void FUN_140d19f20(Manager_140734ce0* manager, Request_140734ce0* request, uint32_t* result);

void FUN_140734ce0(Owner_140734ce0* owner)
{
    uint32_t result;
    FUN_140734d70(owner);
    Inner_140734ce0* inner = owner->inner;
    if (inner && owner->unkE0)
    {
        Request_140734ce0 request;
        request.unkE0 = owner->unkE0;
        request.innerData = inner->unkA0;
        request.inner = inner;
        request.dataF0 = owner->unkF0;
        request.dataF8 = owner->unkF8;
        request.enabled = true;
        request.visible = true;
        request.unk4a = false;
        request.unk50 = 0;
        FUN_140d19f20(DAT_1459da120, &request, &result);
    }
}
}   // namespace f4m_140734ce0

// @f4 0x140734d70
namespace f4m_140734d70 {
struct Object;

struct Memberf0_Object
{
	char data[0x8];
};

struct Memberf8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xf0];
	Memberf0_Object kf0;
	Memberf8_Object kf8;
};

unsigned char FUN_141ac81f0(void*);
void FUN_141ac8110(void*);
void FUN_141ac88c0(void*, unsigned char);

void FUN_140734d70(Object* apThis)
{
	unsigned char r0 = FUN_141ac81f0(&apThis->kf0);
	if ((unsigned char)r0)
	{
	FUN_141ac8110(&apThis->kf0);
	unsigned char r2 = FUN_141ac81f0(&apThis->kf0);
	if ((unsigned char)r2)
	{
	FUN_141ac88c0(&apThis->kf0, 1);
	}
	}
	unsigned char r4 = FUN_141ac81f0(&apThis->kf8);
	if ((unsigned char)r4)
	{
	FUN_141ac8110(&apThis->kf8);
	unsigned char r6 = FUN_141ac81f0(&apThis->kf8);
	if ((unsigned char)r6)
	{
	FUN_141ac88c0(&apThis->kf8, 1);
	}
	}
}
}   // namespace f4m_140734d70

// @f4 0x140734e10
namespace f4m_140734e10 {
class ParticleEffectNode;
struct ParticleSystem;
struct ParticleEffectRegistry;

class ParticleEffectParent {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Detach(ParticleEffectNode* child);
};

class ParticleEffectNode {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual ParticleSystem* AsParticleSystem();

    char base[0x20];
    ParticleEffectParent* parent;
};

struct TempParticleEffect {
    char base[0x30];
    ParticleEffectNode* node;
};

extern ParticleEffectRegistry* DAT_1458d0aa8;
extern void FUN_1427af590(ParticleEffectRegistry*, ParticleEffectNode*);
extern void FUN_1403f6440(ParticleSystem*);

void FUN_140734e10(TempParticleEffect* effect)
{
    if (!effect->node)
        return;

    FUN_1427af590(DAT_1458d0aa8, effect->node);
    if (effect->node->parent)
        effect->node->parent->Detach(effect->node);

    ParticleSystem* particles = effect->node->AsParticleSystem();
    if (particles)
        FUN_1403f6440(particles);
}
}   // namespace f4m_140734e10

// @f4 0x140734e70
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140734e70 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

static inline float AbsFloat(float fVal)
{
    return fVal < 0.0f ? -fVal : fVal;
}

class NiMatrix3
{
public:
    struct Row
    {
        float cells[4];
        Row& operator=(const Row& rhs)
        {
            cells[0] = rhs.cells[0];
            cells[1] = rhs.cells[1];
            cells[2] = rhs.cells[2];
            cells[3] = rhs.cells[3];
            return *this;
        }
        operator __m128() const { return _mm_load_ps(cells); }
        Row& operator=(__m128 v)
        {
            _mm_store_ps(cells, v);
            return *this;
        }
    };
    __declspec(align(16)) Row row[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    union
    {
        float packed[4];
        struct
        {
            NiPoint3 m_Translate;
            float m_fScale;
        };
    };

    NiTransform() : m_fScale(1.0f) {}

    NiTransform operator*(const NiTransform& rhs) const
    {
        NiTransform res;
        for (int r = 0; r < 3; ++r)
        {
            __m128 v = rhs.m_Rotate.row[r];
            __m128 p0 = _mm_mul_ps(m_Rotate.row[0], _mm_shuffle_ps(v, v, 0x00));
            __m128 p1 = _mm_mul_ps(m_Rotate.row[1], _mm_shuffle_ps(v, v, 0x55));
            __m128 p2 = _mm_mul_ps(m_Rotate.row[2], _mm_shuffle_ps(v, v, 0xaa));
            res.m_Rotate.row[r] = _mm_add_ps(_mm_add_ps(p0, p1), p2);
        }
        __m128 tv = _mm_load_ps(rhs.packed);
        __m128 tp = _mm_add_ps(
            _mm_add_ps(
                _mm_mul_ps(m_Rotate.row[0], _mm_shuffle_ps(tv, tv, 0x00)),
                _mm_mul_ps(m_Rotate.row[1], _mm_shuffle_ps(tv, tv, 0x55))),
            _mm_mul_ps(m_Rotate.row[2], _mm_shuffle_ps(tv, tv, 0xaa)));
        __m128 selfV = _mm_load_ps(packed);
        _mm_store_ps(res.packed, _mm_add_ps(_mm_mul_ps(tp, _mm_shuffle_ps(selfV, selfV, 0xff)), selfV));
        res.m_fScale = m_fScale * rhs.m_fScale;
        return res;
    }
};

struct NiUpdateData
{
    NiUpdateData() : fTime(0.0f), f08(0), f10(0), f18(0) {}

    float fTime;
    uint64_t f08;
    uint64_t f10;
    uint32_t f18;
};

class NiAVObject : public NiRefObject
{
public:
    virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21();
    virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25();
    virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45();
    virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52();
    virtual void Update(NiUpdateData& arData);

    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    NiTransform m_local;
    NiTransform m_world;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BGSParticleObjectCloneTask;
class NiNode;

class BSTempEffect : public NiRefObject
{
public:
    virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21();
    virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25();
    virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42();
    virtual bool Update(float afTimeDelta);

    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
};

class BSTempEffectParticle : public BSTempEffect
{
public:
    virtual bool Update(float afTimeDelta);
    bool CheckAttachParticleObject();

    NiPointer<NiAVObject> spParticleObject;
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;
    uint64_t ModelHandle;
    NiPointer<NiNode> spParentNode;
    NiMatrix3 Rotation;
    NiPoint3 Position;
    float fScale;
    unsigned int uiFlags;
    uint32_t uiUnused94;
    NiPointer<NiAVObject> spFollowObject;
    NiTransform kFollowOffset;
};

bool BSTempEffectParticle::Update(float afTimeDelta)
{
    if (CheckAttachParticleObject())
    {
        bool bResult = BSTempEffect::Update(afTimeDelta);

        if (spFollowObject && spFollowObject->m_uiRefCount == 1)
            spFollowObject = 0;

        if (spParticleObject && spFollowObject)
        {
            NiTransform newTransform = spFollowObject->m_world * kFollowOffset;
            spParticleObject->m_local.m_Translate = newTransform.m_Translate;
            spParticleObject->m_local.m_Rotate = newTransform.m_Rotate;
            spParticleObject->m_local.m_fScale = AbsFloat(newTransform.m_fScale);

            NiUpdateData updateData;
            spParticleObject->Update(updateData);
        }

        return bResult;
    }
    return true;
}
}   // namespace f4m_140734e70
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
