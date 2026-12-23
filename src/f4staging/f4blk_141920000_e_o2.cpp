// src/f4staging/f4blk_141920000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x14192e490
namespace f4m_14192e490 {
struct Obj_14192e490
{
    int FUN_14192e490();
};

int Obj_14192e490::FUN_14192e490()
{
    return 9;
}
}   // namespace f4m_14192e490

// @f4 0x14192e4a0
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_14192e4a0 {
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
// The zero entry of Havok's vector constant table.  src: reasoned (four zeros read from the game's data)
extern const __m128 DAT_143828470;

struct hkVector4f {
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void setZero() { m_quad = _mm_setzero_ps(); }
    // src: modding community (Havok headers)
    static HK_FORCE_INLINE const hkVector4f& getZero() { return reinterpret_cast<const hkVector4f&>(DAT_143828470); }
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
    HK_FORCE_INLINE hkTransformf() {}
    HK_FORCE_INLINE hkTransformf(const hkRotationf& r, const hkVector4f& t) : m_rotation(r), m_translation(t) {}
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
    char m_bool;
};
class hkpConstraintMotor;

// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};
// The constraint atoms used here.  src: modding community (Havok headers); offsets src: reasoned (from the stores)
struct __declspec(align(16)) hkpConstraintAtom {
    // src: modding community (Havok headers)
    enum AtomType {
        TYPE_SET_LOCAL_TRANSFORMS = 2,
        TYPE_SET_LOCAL_ROTATIONS = 4,
        TYPE_LIN = 7,
        TYPE_LIN_SOFT = 8,
        TYPE_LIN_LIMIT = 9,
        TYPE_2D_ANG = 12
    };
    HK_FORCE_INLINE hkpConstraintAtom(AtomType type) : m_type(type) {}
    hkEnum<AtomType, unsigned short> m_type;
};
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetLocalTransformsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_TRANSFORMS) {}
    hkTransformf m_transformA;       // +10
    hkTransformf m_transformB;       // +50
};
struct hkpSetLocalRotationsConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetLocalRotationsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_ROTATIONS) {}
    hkRotationf m_rotationA;         // +10
    hkRotationf m_rotationB;         // +40
};
struct hkpLinConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpLinConstraintAtom() : hkpConstraintAtom(TYPE_LIN) {}
    unsigned char m_axisIndex;       // +02
};
struct hkpLinSoftConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpLinSoftConstraintAtom() : hkpConstraintAtom(TYPE_LIN_SOFT) {}
    unsigned char m_axisIndex;       // +02
    float m_tau;                     // +04
    float m_damping;                 // +08
};
struct hkpLinLimitConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpLinLimitConstraintAtom() : hkpConstraintAtom(TYPE_LIN_LIMIT) {}
    unsigned char m_axisIndex;       // +02
    float m_min;                     // +04
    float m_max;                     // +08
};
struct hkp2dAngConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkp2dAngConstraintAtom() : hkpConstraintAtom(TYPE_2D_ANG) {}
    unsigned char m_freeRotationAxis;  // +02
};

// The base of constraint data.  src: modding community (Buffout 4 PDB)
class hkpConstraintData : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkpConstraintData() : m_userData(0) {}
    unsigned __int64 m_userData;    // +10
};

// A wheel: a soft limited suspension along one axis and free spin about another.  src: PC_PDB_2019 (class name)
class hkpWheelConstraintData : public hkpConstraintData {
public:
    // The atoms of the wheel, in solver order.  src: PC_PDB_2019 (struct name); members src: modding community
    // (Havok headers)
    struct __declspec(align(16)) Atoms {
        hkpSetLocalTransformsConstraintAtom m_suspensionBase;   // +00
        hkpLinLimitConstraintAtom m_lin0Limit;                  // +90
        hkpLinSoftConstraintAtom m_lin0Soft;                    // +A0
        hkpLinConstraintAtom m_lin1;                            // +B0
        hkpLinConstraintAtom m_lin2;                            // +C0
        hkpSetLocalRotationsConstraintAtom m_steeringBase;      // +D0
        hkp2dAngConstraintAtom m_2dAng;                         // +140
    };

    hkpWheelConstraintData();

    // src: PC_PDB_2019 (bound name)
    virtual hkBool isValid() const;

    Atoms m_atoms;                        // +20
    hkVector4f m_initialAxleInB;          // +170
    hkVector4f m_initialSteeringAxisInB;  // +180
};

// The wheel is usable when all four frames are rotations and the suspension limits are ordered.
// src: PC_PDB_2019 0x14192e4a0
hkBool hkpWheelConstraintData::isValid() const
{
    const hkTransformf steeringA(m_atoms.m_steeringBase.m_rotationA, hkVector4f::getZero());
    const hkTransformf steeringB(m_atoms.m_steeringBase.m_rotationB, hkVector4f::getZero());

    return m_atoms.m_suspensionBase.m_transformA.m_rotation.isOrthonormal()
        && m_atoms.m_suspensionBase.m_transformB.m_rotation.isOrthonormal()
        && steeringA.m_rotation.isOrthonormal()
        && steeringB.m_rotation.isOrthonormal()
        && m_atoms.m_lin0Limit.m_max >= m_atoms.m_lin0Limit.m_min;
}
}   // namespace f4m_14192e4a0
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14192e5a0
namespace f4m_14192e5a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1419c83b0(void*, int, void*);

void FUN_14192e5a0(Object* apArg1, void* apArg2)
{
    FUN_1419c83b0(&apArg1->m20, 0x150, apArg2);
}
}   // namespace f4m_14192e5a0

// @f4 0x14192e5c0
namespace f4m_14192e5c0 {
struct Result_14192e5c0
{
    uint32_t unk00;
    uint32_t unk04;
};

void FUN_14192e5c0(void* unused, uint8_t flag, Result_14192e5c0* result)
{
    if (flag)
    {
        result->unk04 = 6;
        result->unk00 = 0x30;
    }
    else
    {
        result->unk00 = 0;
        result->unk04 = 0;
    }
}
}   // namespace f4m_14192e5c0

// @f4 0x14192e5e0
namespace f4m_14192e5e0 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
    uint8_t pad2[0x8e];
    unsigned short m90; // +0x90
    uint8_t pad92[0xe];
    unsigned short ma0; // +0xa0
    uint8_t pada2[0xe];
    unsigned short mb0; // +0xb0
    uint8_t padb2[0xe];
    unsigned short mc0; // +0xc0
    uint8_t padc2[0xe];
    unsigned short md0; // +0xd0
    uint8_t padd2[0x6e];
    unsigned short m140; // +0x140
};


Object* FUN_14192e5e0(Object* apArg1)
{
    apArg1->m0 = 2;
    apArg1->m90 = 9;
    apArg1->ma0 = 8;
    apArg1->mb0 = 7;
    apArg1->mc0 = 7;
    apArg1->md0 = 4;
    apArg1->m140 = 0xc;
    return apArg1;
}
}   // namespace f4m_14192e5e0

// @f4 0x14192e630
namespace f4m_14192e630 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


Object* FUN_14192e630(Object* apArg1)
{
    apArg1->m0 = 7;
    return apArg1;
}
}   // namespace f4m_14192e630

// @f4 0x14192e640
namespace f4m_14192e640 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


Object* FUN_14192e640(Object* apArg1)
{
    apArg1->m0 = 9;
    return apArg1;
}
}   // namespace f4m_14192e640

// @f4 0x14192e650
namespace f4m_14192e650 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


Object* FUN_14192e650(Object* apArg1)
{
    apArg1->m0 = 8;
    return apArg1;
}
}   // namespace f4m_14192e650

// @f4 0x14192e660
namespace f4m_14192e660 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_14192e660(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_14192e660

// @f4 0x14192e670
namespace f4m_14192e670 {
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

void FUN_14192e670(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14192e670

// @f4 0x14192e6c0
namespace f4m_14192e6c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_14192e6c0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x190 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14192e6c0

// @f4 0x14192eac0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14192eac0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

extern const __declspec(align(16)) int DAT_142db9ea0[4];
extern const __declspec(align(16)) int DAT_142db9eb0[4];

class hkpHingeConstraintData
{
public:
    struct Atoms
    {
        unsigned short m_atomsType;
        unsigned char  m_pad02[0x0E];
        hkTransformf   m_transformA;
        hkTransformf   m_transformB;
    };

    void setInWorldSpace(hkTransformf const& bodyATransform,
                         hkTransformf const& bodyBTransform,
                         hkVector4f const& pivot,
                         hkVector4f const& axis);

    unsigned char m_base[0x20];
    Atoms m_atoms;
};

// src: PC_PDB_2019 0x14192eac0
void hkpHingeConstraintData::setInWorldSpace(
    hkTransformf const& bodyATransform,
    hkTransformf const& bodyBTransform,
    hkVector4f const& pivot,
    hkVector4f const& axis)
{
    hkVector4f perpToAxle2;
    hkVector4f perpToAxle1;
    hkVector4Util::calculatePerpendicularVector(axis, perpToAxle1);
    perpToAxle1.normalize<3>();
    perpToAxle2.setCross(axis, perpToAxle1);

    m_atoms.m_transformA.getRotation().getColumn<0>().setRotatedInverseDir(bodyATransform.getRotation(), axis);
    m_atoms.m_transformA.getRotation().getColumn<1>().setRotatedInverseDir(bodyATransform.getRotation(), perpToAxle1);
    m_atoms.m_transformA.getRotation().getColumn<2>().setRotatedInverseDir(bodyATransform.getRotation(), perpToAxle2);
    m_atoms.m_transformA.getTranslation().setTransformedInversePos(bodyATransform, pivot);

    m_atoms.m_transformB.getRotation().getColumn<0>().setRotatedInverseDir(bodyBTransform.getRotation(), axis);
    m_atoms.m_transformB.getRotation().getColumn<1>().setRotatedInverseDir(bodyBTransform.getRotation(), perpToAxle1);
    m_atoms.m_transformB.getRotation().getColumn<2>().setRotatedInverseDir(bodyBTransform.getRotation(), perpToAxle2);
    m_atoms.m_transformB.getTranslation().setTransformedInversePos(bodyBTransform, pivot);
}
}   // namespace f4m_14192eac0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14192ec90
namespace f4m_14192ec90 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_14192ec90()
{
    return 1;
}
}   // namespace f4m_14192ec90

// @f4 0x14192eca0
namespace f4m_14192eca0 {
extern float DAT_142c89518;

bool FUN_1416a3950(void* target, float tolerance);

struct Check_14192eca0 {
    float unk00;   
    float unk04;   
    float unk08;   
};

struct Object_14192eca0 {
    uint64_t unk00;           
    uint64_t unk08;           
    uint64_t unk10;           
    uint64_t unk18;           
    uint64_t unk20;           
    uint64_t unk28;           
    Check_14192eca0 check30;  
    uint32_t unk3c;           
    uint64_t unk40;           
    uint64_t unk48;           
    uint64_t unk50;           
    uint64_t unk58;           
    uint64_t unk60;           
    uint64_t unk68;           
    Check_14192eca0 check70;  
    uint32_t unk7c;           
    uint64_t unk80;           
    uint64_t unk88;           
    uint64_t unk90;           
    uint64_t unk98;           
    uint64_t unka0;           
    uint64_t unka8;           
    uint16_t unkB0;           
    uint8_t flagB2;           
    uint8_t unkB3;            
    uint32_t unkB4;           
    uint64_t unkB8;           
    uint64_t unkC0;           
    uint64_t unkC8;           
    uint16_t unkD0;           
    uint8_t flagD2;           
};

bool* FUN_14192eca0(Object_14192eca0* object, bool* result)
{
    if (object->flagD2 == 0 && object->flagB2 == 0) {
        *result = false;
        return result;
    }

    bool passed = FUN_1416a3950(&object->check30, DAT_142c89518)
               && FUN_1416a3950(&object->check70, DAT_142c89518);
    *result = passed;
    return result;
}
}   // namespace f4m_14192eca0

// @f4 0x14192ed30
namespace f4m_14192ed30 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1419c83b0(void*, int, void*);

void FUN_14192ed30(Object* apArg1, void* apArg2)
{
    FUN_1419c83b0(&apArg1->m20, 0xc0, apArg2);
}
}   // namespace f4m_14192ed30

// @f4 0x14192ed50
namespace f4m_14192ed50 {
// src: REASONED 0x14192ed50 - the neighbouring vtable slot (0x14192ed60) returns the float stored
// here from the same offset, so this slot is the setter that pairs with it.

class hkpConstraintData
{
public:
    virtual ~hkpConstraintData();

private:
    unsigned __int64 m_state[3];
};

class hkpHingeConstraintData : public hkpConstraintData
{
public:
    virtual void setBreachImpulse(float value);

    struct Atoms
    {
        unsigned __int64 m_state[0x17];
        float m_breachImpulse;
    };

    Atoms m_atoms;
};

void hkpHingeConstraintData::setBreachImpulse(float value)
{
    m_atoms.m_breachImpulse = value;
}
}   // namespace f4m_14192ed50

// @f4 0x14192ed60
namespace f4m_14192ed60 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    float md8; // +0xd8
};


float FUN_14192ed60(Object* apArg1)
{
    return apArg1->md8;
}
}   // namespace f4m_14192ed60

// @f4 0x14192ed70
namespace f4m_14192ed70 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkpHingeConstraintData
{
public:
    uint8_t unknown008[0xcb];
    uint8_t notifiedBodyIndex;

    virtual void setBodyToNotify(int bodyIdx);
};

void FUN_14192ed70(hkpHingeConstraintData* object, int bodyIdx)
{
    object->notifiedBodyIndex = (uint8_t)(1 << bodyIdx);
}
}   // namespace f4m_14192ed70

// @f4 0x14192ed90
namespace f4m_14192ed90 {
struct Object_14192ed90
{
    uint8_t unk00[0xd3];   
    uint8_t flags;         
};

uint32_t FUN_14192ed90(Object_14192ed90* obj)
{
    return obj->flags >> 1;
}
}   // namespace f4m_14192ed90

// @f4 0x14192eda0
namespace f4m_14192eda0 {
// src: PC_PDB_2019 0x14192eda0
// hkpHingeConstraintData::setSolvingMethod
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

class hkpHingeConstraintData
{
public:
	virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod method);

	char m_prefix[0xaa];        // 0x8 .. 0xb1
	unsigned char m_atomByte;   // 0xb2
	char m_gap[0x1f];           // 0xb3 .. 0xd1
	unsigned char m_flagByte;   // 0xd2
};

void hkpHingeConstraintData::setSolvingMethod(hkpConstraintAtom::SolvingMethod method)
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
}   // namespace f4m_14192eda0

// @f4 0x14192edd0
namespace f4m_14192edd0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xdc];
    int mdc; // +0xdc
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};


Object2* FUN_14192edd0(Object* apArg1, Object2* apArg2, Object3* apArg3)
{
    int value = apArg1->mdc;
    apArg2->m0 = 0;
    apArg3->m0 = value;
    return apArg2;
}
}   // namespace f4m_14192edd0

// @f4 0x14192edf0
namespace f4m_14192edf0 {
// The clamp bound is the shared one-float constant at this address.
extern float DAT_142c48d60;

// A local pointer to a volatile float keeps the parameter's spill/reload visible.
// The volatile qualification lives in this typedef, outside the function body.
typedef float volatile volatile_float;

// Minimal stand-in for hkpHingeConstraintData (Q5 debt): only the field the
// function touches is given a meaningful name.
struct hkpHingeConstraintData
{
    __int64 m_q00;
    __int64 m_q08;
    __int64 m_q10;
    __int64 m_q18;
    __int64 m_q20;
    __int64 m_q28;
    __int64 m_q30;
    __int64 m_q38;
    __int64 m_q40;
    __int64 m_q48;
    __int64 m_q50;
    __int64 m_q58;
    __int64 m_q60;
    __int64 m_q68;
    __int64 m_q70;
    __int64 m_q78;
    __int64 m_q80;
    __int64 m_q88;
    __int64 m_q90;
    __int64 m_q98;
    __int64 m_qa0;
    __int64 m_qa8;
    __int64 m_qb0;
    __int64 m_qb8;
    __int64 m_qc0;
    __int64 m_qc8;
    __int64 m_qd0;
    float m_qd8;
    float m_inertiaStabilizationFactor;
};

// src: PC_PDB_2019 0x14192edf0
int* FUN_14192edf0(hkpHingeConstraintData* object, int* result, float value)
{
    float one = DAT_142c48d60;
    float zero = 0.0f;
    float tmp = value;
    volatile_float* source = &tmp;
    __m128 v = _mm_set_ss(*source);

    *result = 0;
    __m128 larger = _mm_max_ss(v, _mm_load_ss(&zero));
    __m128 clamped = _mm_min_ss(larger, _mm_load_ss(&one));
    _mm_store_ss(&object->m_inertiaStabilizationFactor, clamped);
    return result;
}
}   // namespace f4m_14192edf0

// @f4 0x14192ee40
namespace f4m_14192ee40 {
struct SizeInfo_14192ee40
{
    uint32_t size;   
    uint32_t kind;   
};

void FUN_14192ee40(uint32_t unused, uint8_t flag, SizeInfo_14192ee40* info)
{
    if (flag)
    {
        info->kind = 5;
        info->size = 0x28;
    }
    else
    {
        info->size = 0;
        info->kind = 0;
    }
}
}   // namespace f4m_14192ee40

// @f4 0x14192ee60
#pragma push_macro("HK_FORCE_INLINE")
#pragma push_macro("HK_REAL_HIGH")
#pragma push_macro("HK_REAL_MAX")
namespace f4m_14192ee60 {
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
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    char m_bool;
};
class hkpConstraintMotor;

// The constraint atoms used here.  src: modding community (Havok headers); offsets src: reasoned (from the stores)
// An unsigned float packed into one byte.  src: modding community (Buffout 4 PDB)
class hkUFloat8 {
public:
    // src: PC_PDB_2019 (bound name)
    hkUFloat8& operator=(const float& fv);
    unsigned char m_value;
};

// The largest float value Havok uses as "no limit", and the square root of it.  src: modding community (Havok
// headers)
#define HK_REAL_MAX 3.40282e+38f
#define HK_REAL_HIGH 1.8446726e+19f

// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    HK_FORCE_INLINE hkEnum& operator=(ENUM e) { m_storage = static_cast<STORAGE>(e); return *this; }
    STORAGE m_storage;
};

// The constraint atoms used here.  src: modding community (Havok headers); offsets src: reasoned (from the stores)
struct hkpConstraintAtom {
    // src: modding community (Havok headers)
    enum AtomType {
        TYPE_SET_LOCAL_TRANSFORMS = 2,
        TYPE_SET_LOCAL_TRANSLATIONS = 3,
        TYPE_BALL_SOCKET = 5,
        TYPE_2D_ANG = 12,
        TYPE_SETUP_STABILIZATION = 23,
        TYPE_3D_ANG = 24
    };
    // src: modding community (Havok headers)
    enum SolvingMethod {
        METHOD_STABILIZED = 0,
        METHOD_OLD = 1
    };
    HK_FORCE_INLINE hkpConstraintAtom(AtomType type) : m_type(type) {}
    hkEnum<AtomType, unsigned short> m_type;
};
struct __declspec(align(16)) hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetLocalTransformsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_TRANSFORMS) {}
    hkTransformf m_transformA;       // +10
    hkTransformf m_transformB;       // +50
};
struct hkpSetupStabilizationAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetupStabilizationAtom() : hkpConstraintAtom(TYPE_SETUP_STABILIZATION)
    {
        m_enabled = false;
        m_maxLinImpulse = HK_REAL_MAX;
        m_maxAngImpulse = HK_REAL_MAX;
        m_maxAngle = HK_REAL_HIGH;
    }
    hkBool m_enabled;                // +02
    float m_maxLinImpulse;           // +04
    float m_maxAngImpulse;           // +08
    float m_maxAngle;                // +0C
};
struct hkp2dAngConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkp2dAngConstraintAtom() : hkpConstraintAtom(TYPE_2D_ANG) {}
    unsigned char m_freeRotationAxis;        // +02
    unsigned char m_padding[13];
};
struct hkpBallSocketConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpBallSocketConstraintAtom() : hkpConstraintAtom(TYPE_BALL_SOCKET)
    {
        m_solvingMethod = METHOD_OLD;
        m_bodiesToNotify = 0;
        m_velocityStabilizationFactor = 1.0f;
        m_enableLinearImpulseLimit = false;
        m_breachImpulse = HK_REAL_MAX;
        m_inertiaStabilizationFactor = 0.0f;
    }
    hkEnum<SolvingMethod, unsigned char> m_solvingMethod;   // +02
    unsigned char m_bodiesToNotify;                         // +03
    hkUFloat8 m_velocityStabilizationFactor;                // +04
    hkBool m_enableLinearImpulseLimit;                      // +05
    float m_breachImpulse;                                  // +08
    float m_inertiaStabilizationFactor;                     // +0C
};

// A hinge: a ball socket that turns about one axis only.  src: PC_PDB_2019 (class name)
class hkpHingeConstraintData {
public:
    // The atoms, in solver order.  src: PC_PDB_2019 (struct name); members src: modding community (Havok headers)
    struct __declspec(align(16)) Atoms {
        Atoms();
        hkpSetLocalTransformsConstraintAtom m_transforms;     // +00
        hkpSetupStabilizationAtom m_setupStabilization;       // +90
        hkp2dAngConstraintAtom m_2dAng;                       // +A0
        hkpBallSocketConstraintAtom m_ballSocket;             // +B0
    };
};

// Each atom sets its own defaults.  src: PC_PDB_2019 0x14192ee60
hkpHingeConstraintData::Atoms::Atoms()
{
}
}   // namespace f4m_14192ee60
#pragma pop_macro("HK_FORCE_INLINE")
#pragma pop_macro("HK_REAL_HIGH")
#pragma pop_macro("HK_REAL_MAX")

// @f4 0x14192ef10
namespace f4m_14192ef10 {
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

void FUN_14192ef10(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14192ef10

// @f4 0x14192ef60
namespace f4m_14192ef60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_14192ef60(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xe0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14192ef60

// @f4 0x14192eff0
namespace f4m_14192eff0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkFinishLoadedObjectFlag
{
public:
    uint32_t value;
};

class hkpPrismaticConstraintData
{
public:
    class Atoms
    {
    public:
        uint8_t unknown000[0x94];
        int16_t unknown094;
        int16_t unknown096;
    };
};

hkpPrismaticConstraintData::Atoms* FUN_14192eff0(hkpPrismaticConstraintData::Atoms* object, hkFinishLoadedObjectFlag f)
{
    object->unknown094 = -1;
    object->unknown096 = -1;
    if (f.value != 0)
    {
        object->unknown094 = 0x50;
        object->unknown096 = 0x54;
    }
    return object;
}
}   // namespace f4m_14192eff0
