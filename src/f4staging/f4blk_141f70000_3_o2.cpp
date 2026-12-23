// src/f4staging/f4blk_141f70000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <math.h>
#include <stdint.h>

// @f4 0x141f73020
namespace f4m_141f73020 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* FUN_141f73020(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 0x18);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141f73020

// @f4 0x141f730b0
namespace f4m_141f730b0 {
struct Obj_141f730b0
{
    char pad00[0x94];
    int16_t a;     // 0x94
    int16_t b;     // 0x96
};

Obj_141f730b0* FUN_141f730b0(Obj_141f730b0* self, int flag)
{
    self->a = -1;
    self->b = -1;
    if (flag)
    {
        self->a = 0x70;
        self->b = 0x74;
    }
    return self;
}
}   // namespace f4m_141f730b0

// @f4 0x141f730e0
namespace f4m_141f730e0 {
// Havok 2013/2014 constraint atom layouts.
struct hkVector4f
{
    __m128 m_quad;

    void setZero()
    {
        m_quad = _mm_setzero_ps();
    }
};

extern "C" const unsigned char DAT_142e7d028[];
extern "C" const hkVector4f DAT_143828620;
extern "C" const hkVector4f DAT_143828630;
extern "C" const hkVector4f DAT_143828640;

struct hkMatrix3f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    void setIdentity()
    {
        m_col0.m_quad = DAT_143828620.m_quad;
        m_col1.m_quad = DAT_143828630.m_quad;
        m_col2.m_quad = DAT_143828640.m_quad;
    }
};

struct hkRotationf : hkMatrix3f
{
};

struct hkTransformf
{
    hkRotationf m_rotation;
    hkVector4f m_translation;

    void setIdentity()
    {
        m_rotation.setIdentity();
        m_translation.setZero();
    }
};

struct hkpConstraintAtom
{
    unsigned short m_type;
};

struct __declspec(align(16)) hkpSetLocalTransformsConstraintAtom : hkpConstraintAtom
{
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

struct hkBool
{
    char m_bool;

    hkBool& operator=(bool b)
    {
        m_bool = (char)b;
        return *this;
    }
};

struct hkpConstraintMotor;

struct hkpLinMotorConstraintAtom : hkpConstraintAtom
{
    hkBool m_isEnabled;
    unsigned char m_motorAxis;
    __int16 m_initializedOffset;
    __int16 m_previousTargetPositionOffset;
    float m_targetPosition;
    hkpConstraintMotor* m_motor;

    void setDefaults()
    {
        m_isEnabled = true;
        m_initializedOffset = -1;
        m_previousTargetPositionOffset = -1;
    }
};

struct hkpLinFrictionConstraintAtom : hkpConstraintAtom
{
    hkBool m_isEnabled;
    unsigned char m_frictionAxis;
    float m_maxFrictionForce;
    unsigned char m_padding[8];
};

struct hkpAngConstraintAtom : hkpConstraintAtom
{
    unsigned char m_firstConstrainedAxis;
    unsigned char m_numConstrainedAxes;
    unsigned char m_padding[12];
};

struct hkpLinLimitConstraintAtom : hkpConstraintAtom
{
    unsigned char m_axisIndex;
    float m_min;
    float m_max;
    unsigned char m_padding[4];
};

// src: PDB 1.10.155
struct hkBaseObject
{
    const void* __vftable;
};

struct hkReferencedObject : hkBaseObject
{
    unsigned int m_memSizeAndRefCount;
};

struct hkpConstraintData : hkReferencedObject
{
    unsigned __int64 m_userData;
};

struct hkpLinearClearanceConstraintData : hkpConstraintData
{
    struct __declspec(align(16)) Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpLinMotorConstraintAtom m_motor;
        hkpLinFrictionConstraintAtom m_friction0;
        hkpLinFrictionConstraintAtom m_friction1;
        hkpLinFrictionConstraintAtom m_friction2;
        hkpAngConstraintAtom m_ang;
        hkpLinLimitConstraintAtom m_linLimit0;
        hkpLinLimitConstraintAtom m_linLimit1;
        hkpLinLimitConstraintAtom m_linLimit2;
    };

    Atoms m_atoms;

    hkpLinearClearanceConstraintData* FUN_141f730e0();
};

// hkpLinearClearanceConstraintData::hkpLinearClearanceConstraintData  // src: PDB 1.10.155
hkpLinearClearanceConstraintData* hkpLinearClearanceConstraintData::FUN_141f730e0()
{
    m_memSizeAndRefCount = 0xffff0001;
    __vftable = DAT_142e7d028;
    m_userData = 0;

    m_atoms.m_transforms.m_type = 2;
    m_atoms.m_motor.m_type = 11;
    m_atoms.m_motor.setDefaults();

    m_atoms.m_friction0.m_type = 10;
    m_atoms.m_friction0.m_isEnabled = true;
    m_atoms.m_friction1.m_type = 10;
    m_atoms.m_friction1.m_isEnabled = true;
    m_atoms.m_friction2.m_type = 10;
    m_atoms.m_friction2.m_isEnabled = true;

    m_atoms.m_ang.m_type = 13;
    m_atoms.m_linLimit0.m_type = 9;
    m_atoms.m_linLimit1.m_type = 9;
    m_atoms.m_linLimit2.m_type = 9;

    m_atoms.m_transforms.m_transformA.setIdentity();
    m_atoms.m_transforms.m_transformB.setIdentity();

    m_atoms.m_linLimit0.m_min = 0.0f;
    m_atoms.m_linLimit0.m_max = 0.0f;
    m_atoms.m_linLimit0.m_axisIndex = 0;

    m_atoms.m_linLimit1.m_min = 0.0f;
    m_atoms.m_linLimit1.m_max = 0.0f;
    m_atoms.m_linLimit1.m_axisIndex = 1;

    m_atoms.m_linLimit2.m_min = 0.0f;
    m_atoms.m_linLimit2.m_max = 0.0f;
    m_atoms.m_linLimit2.m_axisIndex = 2;

    m_atoms.m_friction0.m_maxFrictionForce = 0.0f;
    m_atoms.m_friction0.m_frictionAxis = 0;

    m_atoms.m_friction1.m_maxFrictionForce = 0.0f;
    m_atoms.m_friction1.m_frictionAxis = 1;

    m_atoms.m_friction2.m_maxFrictionForce = 0.0f;
    m_atoms.m_friction2.m_frictionAxis = 2;

    m_atoms.m_motor.m_isEnabled = false;
    m_atoms.m_motor.m_motorAxis = 0;
    m_atoms.m_motor.m_initializedOffset = 0x70;
    m_atoms.m_motor.m_previousTargetPositionOffset = 0x74;
    m_atoms.m_motor.m_targetPosition = 0.0f;
    m_atoms.m_motor.m_motor = 0;

    m_atoms.m_ang.m_firstConstrainedAxis = 0;
    m_atoms.m_ang.m_numConstrainedAxes = 3;

    return this;
}
}   // namespace f4m_141f730e0

// @f4 0x141f73260
namespace f4m_141f73260 {
// src: RTTI (vtable ??_7hkBaseObject@@6B@)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() throw() {}
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr() throw()
    {
        hkReferencedObject* p = m_pntr;
        if (p)
            p->removeReference();
    }
    T* m_pntr;
};

class hkpConstraintData : public hkReferencedObject
{
public:
    virtual ~hkpConstraintData() throw() {}

    char pad10[0x20 - 0x10];
};

struct Atoms_141f73260
{
    ~Atoms_141f73260() throw() {}
    char atomsPad[0xc0 - 0x20];
    hkRefPtr<hkReferencedObject> m_ref;
    char tail[0x140 - 0xc8];
};

class hkpLinearClearanceConstraintData : public hkpConstraintData
{
public:
    virtual ~hkpLinearClearanceConstraintData() throw();
    Atoms_141f73260 m_atoms;
};

hkpLinearClearanceConstraintData::~hkpLinearClearanceConstraintData() throw()
{
}
}   // namespace f4m_141f73260

// @f4 0x141f732e0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f732e0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hkpLinearClearanceConstraintData {
public:
    enum Type { TYPE_PRISMATIC, TYPE_CYLINDRICAL, TYPE_PLANAR };
    void setInWorldSpace(Type, const hkTransformf&, const hkTransformf&,
                         const hkVector4f&, const hkVector4f&, const hkVector4f&);
    void setInBodySpace(Type, const hkVector4f&, const hkVector4f&, const hkVector4f&,
                        const hkVector4f&, const hkVector4f&, const hkVector4f&);
};

// src: PC_PDB_2019 0x141f732e0
void hkpLinearClearanceConstraintData::setInWorldSpace(Type type, const hkTransformf& bodyATransform,
    const hkTransformf& bodyBTransform, const hkVector4f& pivot, const hkVector4f& axis1, const hkVector4f& axis2) {
    hkVector4f lpA, lpB, l1A, l1B, l2A, l2B;
    l1A.setRotatedInverseDir(bodyATransform.getRotation(), axis1);
    l1A.normalize<3>();
    l2A.setRotatedInverseDir(bodyATransform.getRotation(), axis2);
    l2A.normalize<3>();
    lpA.setTransformedInversePos(bodyATransform, pivot);
    l1B.setRotatedInverseDir(bodyBTransform.getRotation(), axis1);
    l1B.normalize<3>();
    l2B.setRotatedInverseDir(bodyBTransform.getRotation(), axis2);
    l2B.normalize<3>();
    lpB.setTransformedInversePos(bodyBTransform, pivot);
    setInBodySpace(type, lpA, lpB, l1A, l1B, l2A, l2B);
}
}   // namespace f4m_141f732e0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f73550
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_pi")
#pragma push_macro("hkSse_piOver2")
#pragma push_macro("hkSse_signMask")
namespace f4m_141f73550 {
#define hkSse_floatOne DAT_142db9e80
#define hkSse_signMask DAT_142db9e00
#define hkSse_pi DAT_142db9e10
#define hkSse_piOver2 DAT_142db9e30
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

extern __declspec(align(16)) const hkInt32 DAT_142db9ea0[4];
extern __declspec(align(16)) const hkInt32 DAT_142db9eb0[4];

__forceinline static hkQuadFloat32 __cdecl quadRsqrt_141f73550(const hkQuadFloat32& r)
{
	const hkQuadFloat32 e = _mm_rsqrt_ps(r);
	const hkQuadFloat32 he = _mm_mul_ps(*(__m128*)DAT_142db9eb0, e);
	const hkQuadFloat32 ree = _mm_mul_ps(_mm_mul_ps(r, e), e);
	return _mm_mul_ps(he, _mm_sub_ps(*(__m128*)DAT_142db9ea0, ree));
}

template <hkMathAccuracyMode A>
__forceinline static hkSingleFloat32 sqrtInv_141f73550(hkSimdFloat32Parameter self)
{
	const hkSingleFloat32 equalsZero = _mm_cmple_ps(self.m_real, _mm_setzero_ps());
	hkSimdFloat32 selfNonZero = self;
	hkSingleFloat32 e;
	switch (A)
	{
		case HK_ACC_23_BIT: e = quadRsqrt_141f73550(selfNonZero.m_real); break;
		case HK_ACC_12_BIT: e = _mm_rsqrt_ps(selfNonZero.m_real); break;
		default: e = _mm_div_ps(g_vectorfConstants[HK_QUADREAL_1], _mm_sqrt_ps(selfNonZero.m_real)); break;
	}
	return _mm_andnot_ps(equalsZero, e);
}

class hkpLinearClearanceConstraintData
{
public:
	enum Type
	{
		TYPE_0 = 0,
		TYPE_1 = 1,
		TYPE_2 = 2
	};

	struct Atoms
	{
		unsigned short m_transformsAtomType;
		unsigned short m_transformsAtomPad;
		unsigned int m_transformsAtomFlags[3];

		hkTransformf m_transformA;
		hkTransformf m_transformB;

		unsigned char m_atomsTail[0x4b];

		unsigned char m_linLimitPad;
	};

	void setInBodySpace(Type type, hkVector4f const& pivotA, hkVector4f const& pivotB,
	                    hkVector4f const& axis1A, hkVector4f const& axis1B,
	                    hkVector4f const& axis2A, hkVector4f const& axis2B);

	void* m_vtable;
	int m_userData;
	int m_unk0c;
	int m_unk10;
	int m_unk14;
	int m_unk18;
	int m_unk1c;
	Atoms m_atoms;
};

// src: PC_PDB_2019 0x141f73550
void hkpLinearClearanceConstraintData::setInBodySpace(Type type, hkVector4f const& pivotA,
                                                      hkVector4f const& pivotB,
                                                      hkVector4f const& axis1A,
                                                      hkVector4f const& axis1B,
                                                      hkVector4f const& axis2A,
                                                      hkVector4f const& axis2B)
{
	hkTransformf& transformA = m_atoms.m_transformA;
	hkTransformf& transformB = m_atoms.m_transformB;

	transformA.getTranslation() = pivotA;
	transformB.getTranslation() = pivotB;

	transformA.getColumn(0) = axis1A;
	transformA.getColumn(0).normalize3();
	transformA.getColumn(1) = axis2A;
	transformA.getColumn(1).normalize3();
	transformA.getColumn(2).setCross(transformA.getColumn(0), transformA.getColumn(1));

	transformB.getColumn(0) = axis1B;
	transformB.getColumn(0).normalize3();
	transformB.getColumn(1) = axis2B;
	transformB.getColumn(1).normalize3();
	transformB.getColumn(2).setCross(transformB.getColumn(0), transformB.getColumn(1));

	const hkInt8 axisIndex[3] = { 3, 2, 0 };
	m_atoms.m_linLimitPad = axisIndex[type];
}
}   // namespace f4m_141f73550
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_pi")
#pragma pop_macro("hkSse_piOver2")
#pragma pop_macro("hkSse_signMask")

// @f4 0x141f73750
namespace f4m_141f73750 {
class Shared_1414cec70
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

    void AddRef() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
        }
    }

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
            if ((uint16_t)desired == 0)
                Destroy();
        }
    }
};

struct Holder_141f73750
{
    char pad[0xc0];
    Shared_1414cec70* ptr;
};

void FUN_141f73750(Holder_141f73750* self, Shared_1414cec70* incoming)
{
    if (incoming)
        incoming->AddRef();
    Shared_1414cec70* old = self->ptr;
    if (old)
        old->Release();
    self->ptr = incoming;
}
}   // namespace f4m_141f73750

// @f4 0x141f73820
namespace f4m_141f73820 {
// Returns the constraint-data type identifier for this constraint.
int FUN_141f73820()
{
    return 0x19;
}
}   // namespace f4m_141f73820

// @f4 0x141f73830
namespace f4m_141f73830 {
// src: PC_PDB_2019 0x141f73830
class hkBool
{
public:
    hkBool(bool b) : m_bool(b) {}
    char m_bool;
};

extern float DAT_142c89518; // 1e-5f

class hkRotationf
{
public:
    bool isOrthonormal(float epsilon = DAT_142c89518) const;
    float m_cols[12];
};

class hkpConstraintData
{
public:
    virtual ~hkpConstraintData();
};

struct hkpLinLimitConstraintAtom_141f73830
{
    unsigned int m_header;
    float m_min;
    float m_max;
    unsigned int m_pad;
};

class hkpLinearClearanceConstraintData : public hkpConstraintData
{
public:
    virtual hkBool isValid() const;
    char pad08[0x28];
    hkRotationf m_rotationA;   // +0x30
    char pad60[0x10];
    hkRotationf m_rotationB;   // +0x70
    char padA0[0x5b];
    unsigned char m_type;      // +0xfb
    char padFC[0x0c];
    hkpLinLimitConstraintAtom_141f73830 m_linLimit0; // +0x108
    hkpLinLimitConstraintAtom_141f73830 m_linLimit1; // +0x118
    hkpLinLimitConstraintAtom_141f73830 m_linLimit2; // +0x128
};

hkBool hkpLinearClearanceConstraintData::isValid() const
{
    return m_rotationA.isOrthonormal() && m_rotationB.isOrthonormal() &&
           m_linLimit0.m_max >= m_linLimit0.m_min &&
           m_linLimit1.m_max >= m_linLimit1.m_min &&
           m_linLimit2.m_max >= m_linLimit2.m_min &&
           m_type <= 3;
}
}   // namespace f4m_141f73830

// @f4 0x141f738d0
namespace f4m_141f738d0 {
void FUN_1419c83b0(void* dest, uint32_t size, const void* src);

void FUN_141f738d0(void* object, const void* src)
{
    FUN_1419c83b0(static_cast<char*>(object) + 0x20, 0x118, src);
}
}   // namespace f4m_141f738d0

// @f4 0x141f738f0
namespace f4m_141f738f0 {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
};


void FUN_141f738f0(void* apArg1, void* apArg2, Object* apArg3)
{
    apArg3->m4 = 0xe;
    apArg3->m0 = 0x78;
}
}   // namespace f4m_141f738f0

// @f4 0x141f73900
namespace f4m_141f73900 {
// The numbers registered on the object: a kind word and a table of small
// 0x10-byte parameter slots.  The slots are volatile: each one is published as
// it is written and read back without further synchronisation.
// src: reasoned name
struct InitTarget {
    volatile uint16_t kind;                 // 0x000
    unsigned char unknown002[0x8e];
    volatile uint16_t rangeValue;           // 0x090
    volatile uint8_t rangeEnabled;          // 0x092
    unsigned char unknown093[1];
    volatile int16_t rangeLow;             // 0x094
    volatile int16_t rangeHigh;            // 0x096
    unsigned char unknown098[0x10];
    volatile uint16_t slotA8Value;          // 0x0a8
    volatile uint8_t slotA8Enabled;         // 0x0aa
    unsigned char unknown0ab[0x0d];
    volatile uint16_t slotB8Value;          // 0x0b8
    volatile uint8_t slotB8Enabled;         // 0x0ba
    unsigned char unknown0bb[0x0d];
    volatile uint16_t slotC8Value;          // 0x0c8
    volatile uint8_t slotC8Enabled;         // 0x0ca
    unsigned char unknown0cb[0x0d];
    volatile uint16_t slotD8Value;          // 0x0d8
    unsigned char unknown0da[0x0e];
    volatile uint16_t slotE8Value;          // 0x0e8
    unsigned char unknown0ea[0x0e];
    volatile uint16_t slotF8Value;          // 0x0f8
    unsigned char unknown0fa[0x0e];
    volatile uint16_t slot108Value;         // 0x108
};

// Initialises the object's parameter table and returns it.  src: reasoned name
InitTarget* FUN_141f73900(InitTarget* self)
{
    self->kind = 2;
    self->rangeValue = 0xb;
    self->rangeEnabled = 1;
    self->rangeLow = -1;
    self->rangeHigh = -1;

    self->slotA8Value = 0xa;
    self->slotA8Enabled = 1;
    self->slotB8Value = 0xa;
    self->slotB8Enabled = 1;
    self->slotC8Value = 0xa;
    self->slotC8Enabled = 1;

    self->slotD8Value = 0xd;
    self->slotE8Value = 9;
    self->slotF8Value = 9;
    self->slot108Value = 9;
    return self;
}
}   // namespace f4m_141f73900

// @f4 0x141f73990
namespace f4m_141f73990 {
// Returns its argument unchanged.
void* FUN_141f73990(void* object)
{
    return object;
}
}   // namespace f4m_141f73990

// @f4 0x141f739a0
namespace f4m_141f739a0 {
// Returns its argument unchanged.
void* FUN_141f739a0(void* object)
{
    return object;
}
}   // namespace f4m_141f739a0

// @f4 0x141f739b0
namespace f4m_141f739b0 {
// src: reasoned - constant getter
int FUN_141f739b0()
{
    return 0x118;
}
}   // namespace f4m_141f739b0

// @f4 0x141f739c0
namespace f4m_141f739c0 {
// Returns the square root of the value (a scalar SSE square root).
float FUN_141f739c0(float value)
{
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_load_ss(&value)));
}
}   // namespace f4m_141f739c0

// @f4 0x141f739e0
namespace f4m_141f739e0 {
// Clears the sign bit of each of the four lanes (absolute value of four floats held as integers).
__m128i FUN_141f739e0(__m128i a_value)
{
	return _mm_srli_epi32(_mm_slli_epi32(a_value, 1), 1);
}
}   // namespace f4m_141f739e0

// @f4 0x141f73a00
namespace f4m_141f73a00 {
// Returns the absolute value of the float (its sign bit cleared with SSE integer shifts).
float FUN_141f73a00(float value)
{
    __m128i bits = _mm_castps_si128(_mm_load_ss(&value));
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(bits, 1), 1)));
}
}   // namespace f4m_141f73a00

// @f4 0x141f73a20
namespace f4m_141f73a20 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10_141f73a20(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0x41200000;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
    return fields;
}
}   // namespace f4m_141f73a20

// @f4 0x141f73a40
namespace f4m_141f73a40 {
// Returns its argument unchanged.
void* FUN_141f73a40(void* object)
{
    return object;
}
}   // namespace f4m_141f73a40

// @f4 0x141f73a50
namespace f4m_141f73a50 {
// A critically damped spring that smooths a value toward a target.  src: PC_PDB_2019 (layout)
class BSSpringState {
public:
    float Update(float timestep, float maxSmoothedValue, float maxAbsInputValue);

    float m_SpringConstant;               // 0x00
    float m_IN_ValueToSmooth;             // 0x04
    float m_Current;                      // 0x08
    float m_Equilibrium;                  // 0x0c
    float m_Velocity;                     // 0x10
};

// Scalar SSE helpers (reasoned): they load their arguments from memory, as the game's do.
inline float SSEClamp(float afValue, float afMin, float afMax)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&afValue), _mm_load_ss(&afMin)), _mm_load_ss(&afMax)));
}

inline float SSEAbs(float afValue)
{
    __m128i kBits = _mm_castps_si128(_mm_load_ss(&afValue));
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(kBits, 1), 1)));
}

inline float SSESqrt(float afValue)
{
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_load_ss(&afValue)));
}

// Advances the spring by timestep: the input (clamped to +-maxAbsInputValue and scaled to maxSmoothedValue) is the
// equilibrium, and the exact critically damped solution moves the current value toward it.  src: PC_PDB_2019 0x141f73a50
float BSSpringState::Update(float timestep, float maxSmoothedValue, float maxAbsInputValue)
{
    float fScale = maxSmoothedValue / maxAbsInputValue;
    m_Equilibrium = SSEClamp(-m_IN_ValueToSmooth, -maxAbsInputValue, maxAbsInputValue) * fScale;
    float fOffset = m_Current - m_Equilibrium;
    if (SSEAbs(fOffset) > 0.0001f) {
        float fOmega = SSESqrt(m_SpringConstant);
        float fDecay = expf(-(fOmega * timestep));
        float fB = fOmega * fOffset + m_Velocity;
        float fDisplacement = (fB * timestep + fOffset) * fDecay;
        m_Current = m_Equilibrium + fDisplacement;
        m_Velocity = fB * fDecay - fDisplacement * fOmega;
    }
    return m_Current;
}
}   // namespace f4m_141f73a50

// @f4 0x141f73c50
namespace f4m_141f73c50 {
struct Object;
struct Arg1;

struct Member58_Object
{
	char data[0x78];
};

struct Memberd0_Object
{
	char data[0x18];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned char u50;
	char pad51[0x7];
	Member58_Object k58;
	Memberd0_Object kd0;
	unsigned __int64 ue8;
	unsigned int uf0;
	unsigned int uf4;
};

struct Member58_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x7];
	Member58_Arg1 k58;
};

extern void* DAT_142def588[];
extern void* DAT_142ea6778[];
void FUN_1418bb5a0();
void FUN_141f73a20(void*);
void FUN_1416550a0(void*, void*, unsigned int);

Object* FUN_141f73c50(Object* apThis, Arg1* apArg1)
{
	FUN_1418bb5a0();
	apThis->pVtable = DAT_142def588;
	apThis->u50 = (unsigned char)apArg1->u50;
	apThis->pVtable = DAT_142ea6778;
	FUN_141f73a20(&apThis->kd0);
	apThis->ue8 = 0;
	apThis->uf0 = 0;
	apThis->uf4 = 0x80000000;
	FUN_1416550a0(&apThis->k58, &apArg1->k58, 0x8c);
	return apThis;
}
}   // namespace f4m_141f73c50

// @f4 0x141f73f10
namespace f4m_141f73f10 {
void FUN_141f73f10(void* self)
{
    *reinterpret_cast<uint32_t*>(static_cast<unsigned char*>(self) + 0xf0) = 0;
}
}   // namespace f4m_141f73f10

// @f4 0x141f73f30
namespace f4m_141f73f30 {
class hkbCharacter;

// src: PC_PDB_2019 (class name)
class hkbVariableBindingSet {
public:
    struct Binding;

    const Binding* findBindingByMemberPath(const char* memberPath) const;
};

// src: PC_PDB_2019 (class name and the bone index fields)
class BSReverseSpineTwistModifier {
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    uint8_t unk08[0x10 - 0x08];
    hkbVariableBindingSet* m_variableBindingSet;   // hkRefPtr
    uint8_t unk18[0x5a - 0x18];
    short m_COMIndex;
    short m_Bone0Index;
    uint8_t unk5E[0x80 - 0x5e];
    short m_Bone1Index;
    uint8_t unk82[0xb0 - 0x82];
    short m_Bone2Index;
};

// src: PC_PDB_2019 0x141f73f30
bool BSReverseSpineTwistModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    const hkbVariableBindingSet* bindings = m_variableBindingSet;
    const hkBool comValid = m_COMIndex >= 0 || (bindings && bindings->findBindingByMemberPath("COMIndex"));
    const hkBool bone0Valid = m_Bone0Index >= 0 || (bindings && bindings->findBindingByMemberPath("Bone0Index"));
    const hkBool bone1Valid = m_Bone1Index >= 0 || (bindings && bindings->findBindingByMemberPath("Bone1Index"));
    const hkBool bone2Valid = m_Bone2Index >= 0 || (bindings && bindings->findBindingByMemberPath("Bone2Index"));
    const bool valid = comValid && bone0Valid && bone1Valid && bone2Valid;
    if (!valid) {
        if (!comValid) {
            errorString = "You must specify a COM bone.";
        } else if (!bone0Valid) {
            errorString = "You must specify a first bone.";
        } else if (!bone1Valid) {
            errorString = "You must specify a second bone.";
        } else if (!bone2Valid) {
            errorString = "You must specify a third bone.";
        }
    }
    return valid;
}
}   // namespace f4m_141f73f30
