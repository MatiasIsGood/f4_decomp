// src/f4staging/f4blk_141920000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x14192a3d0
namespace f4m_14192a3d0 {
// src: PC_PDB_2019 0x14192a3d0
class hkVector4f;
class hkDisplayAABB {
public:
    class hkVector4f const & getMinExtent();
};

class hkVector4f const & hkDisplayAABB::getMinExtent()
{
    return *reinterpret_cast<class hkVector4f const*>(reinterpret_cast<const char*>(this) + 0x70);
}
}   // namespace f4m_14192a3d0

// @f4 0x14192a3e0
namespace f4m_14192a3e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};


void* FUN_14192a3e0(Object* apArg1)
{
    return &apArg1->m80;
}
}   // namespace f4m_14192a3e0

// @f4 0x14192a3f0
namespace f4m_14192a3f0 {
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

void FUN_14192a3f0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14192a3f0

// @f4 0x14192a440
namespace f4m_14192a440 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141927fd0(void* self);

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

hkObj* target_14192a440(hkObj* self, uint32_t flags) {
    FUN_141927fd0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14192a440

// @f4 0x14192a4a0
namespace f4m_14192a4a0 {
// addr: 0x14192a4a0
// src: reasoned constructor sequence

extern void* DAT_142dd50d8[];
extern void* DAT_142dd5300[];
extern "C" const __m128 DAT_143828620;
extern "C" const __m128 DAT_143828630;
extern "C" const __m128 DAT_143828640;

struct DisplayWireframe_14192a4a0
{
    void* vtbl;
    int32_t f08;
    void* f10;
    char pad18[8];
    __m128 f20;
    __m128 f30;
    __m128 f40;
    __m128 f50;
    int32_t f60;
    char pad64[12];
    void* f70;
    int32_t f78;
    int32_t f7c;
};

DisplayWireframe_14192a4a0* FUN_14192a4a0(DisplayWireframe_14192a4a0* self)
{
    self->f08 = 0xffff0001;
    self->f60 = 12;
    self->f10 = 0;
    self->vtbl = DAT_142dd50d8;
    __m128* p = &self->f20;
    p[0] = DAT_143828620;
    p[1] = DAT_143828630;
    p[2] = DAT_143828640;
    p[3] = _mm_setzero_ps();
    self->vtbl = DAT_142dd5300;
    int32_t* a = &self->f78;
    self->f70 = 0;
    a[0] = 0;
    a[1] = 0x80000000;
    self->f10 = 0;
    return self;
}
}   // namespace f4m_14192a4a0

// @f4 0x14192a510
namespace f4m_14192a510 {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    void* m70; // +0x70
    int m78; // +0x78
};

void FUN_1415d99a0(void*, void*, void*, int);

void FUN_14192a510(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_1415d99a0(apArg2, apArg3, apArg1->m70, apArg1->m78);
}
}   // namespace f4m_14192a510

// @f4 0x14192a530
namespace f4m_14192a530 {
class Object_14192a530 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_14192a530 DAT_14382a4d0;

void FUN_141927fd0(void* object);

struct BufferOwner_14192a530 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    void* data;
    uint32_t unk74;
    int32_t count;
};

void FUN_14192a530(BufferOwner_14192a530* buffer)
{
    int32_t count = buffer->count;
    buffer->unk74 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 16;
        Object_14192a530* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    FUN_141927fd0(buffer);
}
}   // namespace f4m_14192a530

// @f4 0x14192a590
namespace f4m_14192a590 {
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

void FUN_14192a590(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14192a590

// @f4 0x14192a5e0
namespace f4m_14192a5e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0xa];
    unsigned short ma; // +0xa
    uint8_t padc[0x64];
    void* m70; // +0x70
    int m78; // +0x78
    int m7c; // +0x7c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_14382a4d0[];
void FUN_141927fd0(Object*);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* FUN_14192a5e0(Object* apArg1, int apArg2)
{
    int value = apArg1->m7c;
    apArg1->m78 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m70, (value & 0x3fffffff) * 0x10);
    }
    apArg1->m70 = 0;
    apArg1->m7c = 0x80000000;
    FUN_141927fd0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        int value4 = 0x80;
        if (apArg1->ma != 0xffff)
        {
            value4 = apArg1->ma;
        }
        Object3* result3 = TlsGetValue(DAT_145b02960);
        result3->m58->vf2(apArg1, value4);
    }
    return apArg1;
}
}   // namespace f4m_14192a5e0

// @f4 0x14192a680
namespace f4m_14192a680 {
// src: PC_PDB_2019 (hkDisplayWireframe), 128 bytes
class hkDisplayWireframe {
public:
    virtual void buildGeometry();
};

// The base display object draws no geometry.
// src: PC_PDB_2019 0x14192a680
void hkDisplayWireframe::buildGeometry()
{
}
}   // namespace f4m_14192a680

// @f4 0x14192a690
namespace f4m_14192a690 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_14192a690(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_14192a690

// @f4 0x14192a6c0
namespace f4m_14192a6c0 {
struct GridLayout_14192a6c0
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint64_t unk18;                       
    uint64_t unk20;                       
    uint64_t unk28;                       
    uint64_t unk30;                       
    uint64_t unk38;                       
    uint64_t unk40;                       
    uint64_t unk48;                       
    uint64_t unk50;                       
    uint64_t unk58;                       
    uint64_t unk60;                       
    uint64_t unk68;                       
    uint64_t unk70;                       
    uint64_t unk78;                       
    uint64_t unk80;                       
    uint64_t unk88;                       
    uint64_t unk90;                       
    uint64_t unk98;                       
    uint32_t unkA0;                       
    int16_t unkA4;                        
    int16_t unkA6;                        
    int16_t unkA8;                        
};

GridLayout_14192a6c0* FUN_14192a6c0(GridLayout_14192a6c0* layout, int preset)
{
    layout->unkA4 = -1;
    layout->unkA6 = -1;
    layout->unkA8 = -1;

    if (preset)
    {
        layout->unkA4 = 0x50;
        layout->unkA6 = 0x54;
        layout->unkA8 = 0x20;
    }

    return layout;
}
}   // namespace f4m_14192a6c0

// @f4 0x14192a880
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14192a880 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

struct HingeTransform
{
	hkVector4f m_col0;
	hkVector4f m_col1;
	hkVector4f m_col2;
	hkVector4f m_translation;
};

struct HingeTransformsAtom
{
	unsigned short m_type; // hkpConstraintAtom::m_type // src: PDB 1.10.155
	HingeTransform m_transformA;
	HingeTransform m_transformB;
};

struct hkpLimitedHingeConstraintData
{
	char m_base[0x20]; // hkpConstraintData base subobject // src: PDB 1.10.155
	HingeTransformsAtom m_atoms;

	void setInBodySpace(const hkVector4f& pivotA, const hkVector4f& pivotB,
		const hkVector4f& axisA, const hkVector4f& axisB,
		const hkVector4f& axisAPerp, const hkVector4f& axisBPerp); // src: PC_PDB_2019 0x14192a880
};

void hkpLimitedHingeConstraintData::setInBodySpace(const hkVector4f& pivotA, const hkVector4f& pivotB,
	const hkVector4f& axisA, const hkVector4f& axisB,
	const hkVector4f& axisAPerp, const hkVector4f& axisBPerp)
{
	HingeTransform& transformB = m_atoms.m_transformB;
	HingeTransform& transformA = m_atoms.m_transformA;

	const __m128 col0 = axisA.m_quad;
	transformA.m_col0.m_quad = col0;
	transformA.m_col0.normalize<3>();

	const __m128 col1 = axisAPerp.m_quad;
	transformA.m_col1.m_quad = col1;
	hkVector4f normalizedCol1;
	normalizedCol1.m_quad = col1;
	normalizedCol1.normalize<3>();
	transformA.m_col1 = normalizedCol1;

	transformA.m_col2.setCross(transformA.m_col0, transformA.m_col1);
	transformA.m_translation = pivotA;

	const __m128 bcol0 = axisB.m_quad;
	transformB.m_col0.m_quad = bcol0;
	transformB.m_col0.normalize<3>();

	const __m128 bcol1 = axisBPerp.m_quad;
	transformB.m_col1.m_quad = bcol1;
	hkVector4f normalizedBCol1;
	normalizedBCol1.m_quad = bcol1;
	normalizedBCol1.normalize<3>();
	transformB.m_col1 = normalizedBCol1;

	transformB.m_col2.setCross(transformB.m_col0, transformB.m_col1);
	transformB.m_translation = pivotB;
}
}   // namespace f4m_14192a880
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14192aa60
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14192aa60 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450

class hkpConstraintData : public hkReferencedObject {
    hkUlong m_userData;
};
class hkpLimitedHingeConstraintData : public hkpConstraintData {
    struct Atoms {
        struct Transforms {
            unsigned short m_type;
            hkTransformf m_transformA, m_transformB;
        } m_transforms;
    } m_atoms;
public:
    void setInWorldSpace(const hkTransformf&, const hkTransformf&, const hkVector4f&, const hkVector4f&);
};

// src: PC_PDB_2019 0x14192aa60
void hkpLimitedHingeConstraintData::setInWorldSpace(const hkTransformf& bodyATransform, const hkTransformf& bodyBTransform,
    const hkVector4f& pivot, const hkVector4f& axisIn)
{
    hkVector4f axis = axisIn;
    axis.normalize<3>();
    hkVector4f perpToAxle1;
    hkVector4Util::calculatePerpendicularVector(axis, perpToAxle1);
    perpToAxle1.normalize<3>();
    hkVector4f perpToAxle2;
    perpToAxle2.setCross(axis, perpToAxle1);

    m_atoms.m_transforms.m_transformA.getRotation().getColumn<0>().setRotatedInverseDir(bodyATransform.getRotation(), axis);
    m_atoms.m_transforms.m_transformA.getRotation().getColumn<1>().setRotatedInverseDir(bodyATransform.getRotation(), perpToAxle1);
    m_atoms.m_transforms.m_transformA.getRotation().getColumn<2>().setRotatedInverseDir(bodyATransform.getRotation(), perpToAxle2);
    m_atoms.m_transforms.m_transformA.getTranslation().setTransformedInversePos(bodyATransform, pivot);
    m_atoms.m_transforms.m_transformB.getRotation().getColumn<0>().setRotatedInverseDir(bodyBTransform.getRotation(), axis);
    m_atoms.m_transforms.m_transformB.getRotation().getColumn<1>().setRotatedInverseDir(bodyBTransform.getRotation(), perpToAxle1);
    m_atoms.m_transforms.m_transformB.getRotation().getColumn<2>().setRotatedInverseDir(bodyBTransform.getRotation(), perpToAxle2);
    m_atoms.m_transforms.m_transformB.getTranslation().setTransformedInversePos(bodyBTransform, pivot);
}
}   // namespace f4m_14192aa60
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14192aca0
namespace f4m_14192aca0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    void* md0; // +0xd0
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

void FUN_14192aca0(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->md0 != 0)
    {
        HkRemoveReference(apArg1->md0);
    }
    apArg1->md0 = apArg2;
}
}   // namespace f4m_14192aca0

// @f4 0x14192ad30
namespace f4m_14192ad30 {
void FUN_14192ad30(int64_t argument1,uint64_t *argument2,char argument3)
{
  *(char *)(argument1 + 0xc2) = argument3;
  *(bool *)(argument1 + 0xea) = argument3 == '\0';
  if (argument2 != (uint64_t *)0x0) {
    *argument2 = 0;
    argument2[1] = 0;
    argument2[2] = 0;
    argument2[3] = 0;
  }
  return;
}
}   // namespace f4m_14192ad30

// @f4 0x14192ad70
namespace f4m_14192ad70 {
struct Obj_14192ad70
{
    int FUN_14192ad70();
};

int Obj_14192ad70::FUN_14192ad70()
{
    return 2;
}
}   // namespace f4m_14192ad70

// @f4 0x14192ad80
#pragma push_macro("HK_FORCE_INLINE")
#pragma push_macro("HK_OFFSET_OF")
namespace f4m_14192ad80 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    long m_memSizeAndRefCount;
};

// Entries of Havok's vector constant table: the unit vectors along x, y and z.  src: reasoned (values read from the
// game's data; the symbol map has no names for them)
extern const __m128 DAT_143828620;
extern const __m128 DAT_143828630;
extern const __m128 DAT_143828640;

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
struct hkVector4f {
    HK_FORCE_INLINE void setZero() { m_quad = _mm_setzero_ps(); }
    __m128 m_quad;
};
// A 3x3 matrix as three columns.  src: modding community (Buffout 4 PDB)
struct hkMatrix3f {
    HK_FORCE_INLINE void setIdentity()
    {
        m_col0.m_quad = DAT_143828620;
        m_col1.m_quad = DAT_143828630;
        m_col2.m_quad = DAT_143828640;
    }
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};
// A rotation matrix.  src: modding community (Buffout 4 PDB)
struct hkRotationf : public hkMatrix3f {
    // src: PC_PDB_2019 (bound name)
    bool isOrthonormal(float epsilon = 1e-5f) const;
};
// A rotation and a translation.  src: modding community (Buffout 4 PDB)
struct hkTransformf {
    HK_FORCE_INLINE void setIdentity()
    {
        m_rotation.setIdentity();
        m_translation.setZero();
    }
    hkRotationf m_rotation;
    hkVector4f m_translation;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    char m_bool;
};
class hkpConstraintMotor;

// The constraint atoms used here.  src: modding community (Havok headers); offsets src: reasoned (from the stores)
// The impulse and the position error of one solver row.  src: modding community (Havok headers)
class hkpSolverResults {
public:
    float m_impulseApplied;        // +00
    float m_internalSolverData;    // +04
};

// The byte offset of a member, computed as Havok does.  src: modding community (Havok headers)
#define HK_OFFSET_OF(CLASS, MEMBER) int(reinterpret_cast<unsigned __int64>(&(reinterpret_cast<CLASS*>(16)->MEMBER)) - 16)

struct hkpConstraintAtom {
    // src: modding community (Havok headers)
    enum SolvingMethod {
        METHOD_STABILIZED = 0,
        METHOD_OLD = 1
    };
    unsigned short m_type;
};
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    hkTransformf m_transformA;       // +10
    hkTransformf m_transformB;       // +50
};
struct hkpSetupStabilizationAtom : public hkpConstraintAtom {
    hkBool m_enabled;                // +02
    float m_maxLinImpulse;           // +04
    float m_maxAngImpulse;           // +08
    float m_maxAngle;                // +0C
};
struct hkpAngMotorConstraintAtom : public hkpConstraintAtom {
    hkBool m_isEnabled;                                 // +02
    unsigned char m_motorAxis;                          // +03
    short m_initializedOffset;                          // +04
    short m_previousTargetAngleOffset;                  // +06
    short m_correspondingAngLimitSolverResultOffset;    // +08
    float m_targetAngle;                                // +0C
    hkpConstraintMotor* m_motor;                        // +10
    unsigned char m_padding[16];                        // +18
};
struct hkpAngFrictionConstraintAtom : public hkpConstraintAtom {
    unsigned char m_isEnabled;               // +02
    unsigned char m_firstFrictionAxis;       // +03
    unsigned char m_numFrictionAxes;         // +04
    float m_maxFrictionTorque;               // +08
    unsigned char m_padding[4];
};
struct hkpAngLimitConstraintAtom : public hkpConstraintAtom {
    unsigned char m_isEnabled;               // +02
    unsigned char m_limitAxis;               // +03
    float m_minAngle;                        // +04
    float m_maxAngle;                        // +08
    float m_angularLimitsTauFactor;          // +0C
};
struct hkp2dAngConstraintAtom : public hkpConstraintAtom {
    unsigned char m_freeRotationAxis;        // +02
    unsigned char m_padding[13];
};
struct hkpBallSocketConstraintAtom : public hkpConstraintAtom {
    unsigned char m_solvingMethod;           // +02
    unsigned char m_padding[13];
};

// The base of constraint data.  src: modding community (Buffout 4 PDB)
class hkpConstraintData : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkpConstraintData() : m_userData(0) {}
    unsigned __int64 m_userData;    // +10
};

// A hinge with an angle limit, friction and an optional motor.  src: PC_PDB_2019 (class name)
class hkpLimitedHingeConstraintData : public hkpConstraintData {
public:
    // The solver rows of the hinge, in order.  src: modding community (Havok headers)
    enum {
        SOLVER_RESULT_MOTOR = 0,
        SOLVER_RESULT_MOTOR_INTERNAL = 1,
        SOLVER_RESULT_FRICTION = 2,
        SOLVER_RESULT_FRICTION_INTERNAL = 3,
        SOLVER_RESULT_LIMIT = 4,
        SOLVER_RESULT_ANG_0 = 5,
        SOLVER_RESULT_ANG_1 = 6,
        SOLVER_RESULT_LIN_0 = 7,
        SOLVER_RESULT_LIN_1 = 8,
        SOLVER_RESULT_LIN_2 = 9,
        SOLVER_RESULT_MAX = 10
    };

    // The block of solver state kept for each constraint instance.  src: modding community (Havok headers);
    // offsets src: reasoned (from the stores)
    struct Runtime {
        hkpSolverResults m_solverResults[SOLVER_RESULT_MAX];    // +00
        unsigned char m_initialized;                            // +50
        float m_previousTargetAngle;                            // +54
    };

    // The atoms of the hinge, in solver order.  src: PC_PDB_2019 (struct name); members src: modding community
    // (Havok headers)
    struct __declspec(align(16)) Atoms {
        // src: PC_PDB_2019 (bound name)
        Atoms();
        hkpSetLocalTransformsConstraintAtom m_transforms;     // +00
        hkpSetupStabilizationAtom m_setupStabilization;       // +90
        hkpAngMotorConstraintAtom m_angMotor;                 // +A0
        hkpAngFrictionConstraintAtom m_angFriction;           // +C8
        hkpAngLimitConstraintAtom m_angLimit;                 // +D8
        hkp2dAngConstraintAtom m_2dAng;                       // +E8
        hkpBallSocketConstraintAtom m_ballSocket;             // +F8
    };

    hkpLimitedHingeConstraintData();

    // src: PC_PDB_2019 (bound name)
    virtual hkBool isValid() const;

    Atoms m_atoms;    // +20
};

// The hinge is usable when stabilized solving has its setup atom, both frames are rotations and a running motor
// has its angle limit.  src: PC_PDB_2019 0x14192ad80
hkBool hkpLimitedHingeConstraintData::isValid() const
{
    if (m_atoms.m_ballSocket.m_solvingMethod == hkpConstraintAtom::METHOD_STABILIZED && !m_atoms.m_setupStabilization.m_enabled)
    {
        return false;
    }

    return m_atoms.m_transforms.m_transformA.m_rotation.isOrthonormal() && m_atoms.m_transforms.m_transformB.m_rotation.isOrthonormal()
        && (!m_atoms.m_angMotor.m_isEnabled || m_atoms.m_angLimit.m_isEnabled);
}
}   // namespace f4m_14192ad80
#pragma pop_macro("HK_FORCE_INLINE")
#pragma pop_macro("HK_OFFSET_OF")

// @f4 0x14192ae20
namespace f4m_14192ae20 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1419c83b0(void*, int, void*);

void FUN_14192ae20(Object* apArg1, void* apArg2)
{
    FUN_1419c83b0(&apArg1->m20, 0x108, apArg2);
}
}   // namespace f4m_14192ae20

// @f4 0x14192ae40
namespace f4m_14192ae40 {
// src: PC_PDB_2019 0x14192ae40
// hkpLimitedHingeConstraintData: layout from the PDB (size 0x130), base hkpConstraintData at 0,
// m_atoms at +0x20. The stored field lives at +0x120.
struct hkpLimitedHingeConstraintData {
    char pad00[0x120];
    float m_breachImpulse;   // +0x120
};

void FUN_14192ae40(hkpLimitedHingeConstraintData* self, float value) {
    self->m_breachImpulse = value;
}
}   // namespace f4m_14192ae40

// @f4 0x14192ae50
namespace f4m_14192ae50 {
struct Object;

struct Object
{
    uint8_t pad0[0x120];
    float m120; // +0x120
};


float FUN_14192ae50(Object* apArg1)
{
    return apArg1->m120;
}
}   // namespace f4m_14192ae50

// @f4 0x14192ae60
namespace f4m_14192ae60 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkpLimitedHingeConstraintData
{
    uint8_t unknown000[0x11b];
    uint8_t bodyToNotify;
};

void FUN_14192ae60(hkpLimitedHingeConstraintData* object, int bodyIndex)
{
    object->bodyToNotify = (uint8_t)(1 << bodyIndex);
}
}   // namespace f4m_14192ae60

// @f4 0x14192ae80
namespace f4m_14192ae80 {
struct Object_14192ae80
{
    uint8_t unk00[0x11b];   
    uint8_t flags;          
};

uint32_t FUN_14192ae80(Object_14192ae80* object)
{
    return object->flags >> 1;
}
}   // namespace f4m_14192ae80

// @f4 0x14192ae90
namespace f4m_14192ae90 {
// src: PC_PDB_2019 0x14192ae90
// hkpLimitedHingeConstraintData::setSolvingMethod
// Selects the solving mode by setting the two atom bytes.

class hkpConstraintAtom
{
public:
	enum SolvingMethod
	{
		SOLVING_METHOD_0 = 0,
		SOLVING_METHOD_1 = 1
	};
};

class hkpLimitedHingeConstraintData
{
public:
	virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod method);

	char m_prefix[0xaa];        // 0x8 .. 0xb1
	unsigned char m_atomByte;   // 0xb2
	char m_gap[0x67];           // 0xb3 .. 0x119
	unsigned char m_flagByte;   // 0x11a
};

void hkpLimitedHingeConstraintData::setSolvingMethod(hkpConstraintAtom::SolvingMethod method)
{
	switch (method)
	{
	case hkpConstraintAtom::SOLVING_METHOD_0:
		m_atomByte = 1;
		m_flagByte = 0;
		break;
	case hkpConstraintAtom::SOLVING_METHOD_1:
		m_atomByte = 0;
		m_flagByte = 1;
		break;
	}
}
}   // namespace f4m_14192ae90

// @f4 0x14192aec0
namespace f4m_14192aec0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x124];
    int m124; // +0x124
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};


Object2* FUN_14192aec0(Object* apArg1, Object2* apArg2, Object3* apArg3)
{
    int value = apArg1->m124;
    apArg2->m0 = 0;
    apArg3->m0 = value;
    return apArg2;
}
}   // namespace f4m_14192aec0

// @f4 0x14192aee0
namespace f4m_14192aee0 {
extern const float DAT_142c48d60;

class hkpLimitedHingeConstraintData
{
public:
    virtual hkResult setInertiaStabilizationFactor(float inertiaStabilizationFactorIn);

    char pad20[0x104];
    float m_inertiaStabilizationFactor;
};

inline float ClampFloat(float value, float lo, float hi)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&value), _mm_load_ss(&lo)), _mm_load_ss(&hi)));
}

// src: PC_PDB_2019 0x14192aee0
hkResult hkpLimitedHingeConstraintData::setInertiaStabilizationFactor(float inertiaStabilizationFactorIn)
{
    float value = ClampFloat(inertiaStabilizationFactorIn, 0.0f, DAT_142c48d60);
    *((float*)((uint8_t*)this + 0x124)) = value;
    hkResult result;
    result.m_enum = (hkResultEnum)0;
    return result;
}
}   // namespace f4m_14192aee0

// @f4 0x14192af30
namespace f4m_14192af30 {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
};


void FUN_14192af30(void* apArg1, void* apArg2, Object* apArg3)
{
    apArg3->m4 = 0xa;
    apArg3->m0 = 0x60;
}
}   // namespace f4m_14192af30

// @f4 0x14192af40
namespace f4m_14192af40 {
// Writes a 16-bit value through the given pointer and returns the pointer.
uint16_t* FUN_14192af40(uint16_t* dst, uint16_t value)
{
    *dst = value;
    return dst;
}
}   // namespace f4m_14192af40

// @f4 0x14192af50
namespace f4m_14192af50 {
// src: PC_PDB_2019 0x14192af50  hkEnum<hkpConstraintAtom::SolvingMethod,unsigned char>::hkEnum<hkpConstraintAtom::SolvingMethod,unsigned char>()
struct FUN_14192af50
{
    FUN_14192af50();
};

FUN_14192af50::FUN_14192af50()
{
}
}   // namespace f4m_14192af50

// @f4 0x14192af60
namespace f4m_14192af60 {
struct Obj_14192af60 { unsigned char f; Obj_14192af60(int e); };
Obj_14192af60::Obj_14192af60(int e) { f = (unsigned char)e; }
}   // namespace f4m_14192af60

// @f4 0x14192af70
namespace f4m_14192af70 {
// src: PC_PDB_2019 0x14192af70  hkEnum<hkpConstraintAtom::SolvingMethod,unsigned char>::hkEnum<hkpConstraintAtom::SolvingMethod,unsigned char>()
struct FUN_14192af70
{
    FUN_14192af70();
};

FUN_14192af70::FUN_14192af70()
{
}
}   // namespace f4m_14192af70

// @f4 0x14192af80
namespace f4m_14192af80 {
// src: PC_PDB_2019 0x14192af80

struct hkBool {
    char m_bool;
    hkBool() {}
    hkBool(bool b) : m_bool(b) {}
    operator bool() const { return m_bool != 0; }
};

class hkUFloat8 {
public:
    uint8_t m_value;
    hkUFloat8& operator=(const float& a_val);
};

struct hkpConstraintAtom {
    enum AtomType {
        TYPE_INVALID = 0,
        TYPE_BRIDGE,
        TYPE_SET_LOCAL_TRANSFORMS,
        TYPE_SET_LOCAL_TRANSLATIONS,
        TYPE_SET_LOCAL_ROTATIONS,
        TYPE_BALL_SOCKET,
        TYPE_STIFF_SPRING,
        TYPE_LIN,
        TYPE_LIN_SOFT,
        TYPE_LIN_LIMIT,
        TYPE_LIN_FRICTION,
        TYPE_LIN_MOTOR,
        TYPE_2D_ANG,
        TYPE_ANG,
        TYPE_ANG_LIMIT,
        TYPE_TWIST_LIMIT,
        TYPE_CONE_LIMIT,
        TYPE_ANG_FRICTION,
        TYPE_ANG_MOTOR,
        TYPE_RAGDOLL_MOTOR,
        TYPE_PULLEY,
        TYPE_OVERWRITE_PIVOT,
        TYPE_CONTACT,
        TYPE_SETUP_STABILIZATION
    };

    uint16_t m_type;
    hkpConstraintAtom(AtomType type) : m_type(type) {}
};

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    uint8_t m_pad[142];

    hkpSetLocalTransformsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_TRANSFORMS) {}
};

struct hkpSetupStabilizationAtom : public hkpConstraintAtom {
    hkBool  m_enabled;
    float   m_maxAngle;
    float   m_maxLinearImpulse;
    float   m_maxAngularImpulse;

    hkpSetupStabilizationAtom()
        : hkpConstraintAtom(TYPE_SETUP_STABILIZATION),
          m_enabled(0),
          m_maxAngle(3.402820018375656e+38f),
          m_maxLinearImpulse(3.402820018375656e+38f),
          m_maxAngularImpulse(1.8446726481523507e+19f)
    {}
};

struct hkpAngMotorConstraintAtom : public hkpConstraintAtom {
    hkBool  m_isEnabled;
    uint8_t m_motorAxis;
    int16_t m_initializedOffset;
    int16_t m_previousTargetAngleOffset;
    int16_t m_correspondingAngLimitSolverResultOffset;
    uint8_t m_pad[30];

    hkpAngMotorConstraintAtom()
        : hkpConstraintAtom(TYPE_ANG_MOTOR),
          m_isEnabled(true),
          m_initializedOffset(-1),
          m_previousTargetAngleOffset(-1),
          m_correspondingAngLimitSolverResultOffset(-1)
    {}
};

struct hkpAngFrictionConstraintAtom : public hkpConstraintAtom {
    hkBool  m_isEnabled;
    uint8_t m_firstFrictionAxis;
    uint8_t m_numFrictionAxes;
    uint8_t m_pad[11];

    hkpAngFrictionConstraintAtom()
        : hkpConstraintAtom(TYPE_ANG_FRICTION),
          m_isEnabled(true),
          m_numFrictionAxes(1)
    {}
};

struct hkpAngLimitConstraintAtom : public hkpConstraintAtom {
    hkBool  m_isEnabled;
    uint8_t m_pad[13];

    hkpAngLimitConstraintAtom()
        : hkpConstraintAtom(TYPE_ANG_LIMIT),
          m_isEnabled(true)
    {}
};

struct hkp2dAngConstraintAtom : public hkpConstraintAtom {
    uint8_t m_pad[14];

    hkp2dAngConstraintAtom()
        : hkpConstraintAtom(TYPE_2D_ANG)
    {}
};

struct hkpBallSocketConstraintAtom : public hkpConstraintAtom {
    uint8_t   m_solvingMethod;
    uint8_t   m_bodiesToNotify;
    hkUFloat8 m_velocityStabilizationFactor;
    uint8_t   m_pad5;
    float     m_maxImpulse;
    float     m_inertiaStabilizationFactor;
    uint8_t   m_pad10[8];

    hkpBallSocketConstraintAtom()
        : hkpConstraintAtom(TYPE_BALL_SOCKET),
          m_solvingMethod(1),
          m_bodiesToNotify(0)
    {
        m_velocityStabilizationFactor = 1.0f;
        m_pad5 = 0;
    }
};

struct hkpLimitedHingeConstraintData {
    struct Atoms {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpSetupStabilizationAtom           m_setupStabilization;
        hkpAngMotorConstraintAtom           m_angMotor;
        hkpAngFrictionConstraintAtom        m_angFriction;
        hkpAngLimitConstraintAtom           m_angLimit;
        hkp2dAngConstraintAtom              m_2dAng;
        hkpBallSocketConstraintAtom         m_ballSocket;

        Atoms();
    };
};

hkpLimitedHingeConstraintData::Atoms::Atoms()
{
    m_ballSocket.m_maxImpulse = 3.402820018375656e+38f;
    m_ballSocket.m_inertiaStabilizationFactor = 0.0f;
}
}   // namespace f4m_14192af80
