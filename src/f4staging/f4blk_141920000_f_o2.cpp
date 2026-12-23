// src/f4staging/f4blk_141920000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "havok_base.h"

// @f4 0x14192f020
#pragma push_macro("HK_FORCE_INLINE")
#pragma push_macro("HK_OFFSET_OF")
#pragma push_macro("HK_REAL_MAX")
namespace f4m_14192f020 {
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

// The byte offset of a member, computed as Havok does.  src: modding community (Havok headers)
#define HK_OFFSET_OF(CLASS, MEMBER) int(reinterpret_cast<unsigned __int64>(&(reinterpret_cast<CLASS*>(16)->MEMBER)) - 16)

// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};
class hkpConstraintMotor;

// The impulse and the position error of one solver row.  src: modding community (Havok headers)
class hkpSolverResults {
public:
    float m_impulseApplied;    // +00
    float m_internalSolverData;    // +04
};

// The byte offset of a member, computed as Havok does.  src: modding community (Havok headers)
#define HK_OFFSET_OF(CLASS, MEMBER) int(reinterpret_cast<unsigned __int64>(&(reinterpret_cast<CLASS*>(16)->MEMBER)) - 16)

// The largest float value Havok uses as "no limit".  src: modding community (Havok headers)
#define HK_REAL_MAX 3.40282e+38f

// The constraint atoms used here.  src: modding community (Havok headers); offsets src: reasoned (from the stores)
struct hkpConstraintAtom {
    // src: modding community (Havok headers)
    enum AtomType {
        TYPE_SET_LOCAL_TRANSFORMS = 2,
        TYPE_LIN = 7,
        TYPE_LIN_LIMIT = 9,
        TYPE_LIN_FRICTION = 10,
        TYPE_LIN_MOTOR = 11,
        TYPE_ANG = 13
    };
    HK_FORCE_INLINE hkpConstraintAtom(AtomType type) : m_type(type) {}
    hkEnum<AtomType, unsigned short> m_type;
};
struct __declspec(align(16)) hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetLocalTransformsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_TRANSFORMS) {}
    hkTransformf m_transformA;       // +10
    hkTransformf m_transformB;       // +50
};
struct hkpLinMotorConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpLinMotorConstraintAtom() : hkpConstraintAtom(TYPE_LIN_MOTOR), m_isEnabled(true),
        m_initializedOffset(-1), m_previousTargetPositionOffset(-1) {}
    hkBool m_isEnabled;                       // +02
    unsigned char m_motorAxis;                // +03
    short m_initializedOffset;                // +04
    short m_previousTargetPositionOffset;     // +06
    float m_targetPosition;                   // +08
    hkpConstraintMotor* m_motor;              // +10
};
struct hkpLinFrictionConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpLinFrictionConstraintAtom() : hkpConstraintAtom(TYPE_LIN_FRICTION), m_isEnabled(true) {}
    hkBool m_isEnabled;              // +02
    unsigned char m_frictionAxis;    // +03
    float m_maxFrictionForce;        // +04
    unsigned char m_padding[8];      // +08
};
struct hkpAngConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpAngConstraintAtom() : hkpConstraintAtom(TYPE_ANG) {}
    unsigned char m_firstConstrainedAxis;   // +02
    unsigned char m_numConstrainedAxes;     // +03
    unsigned char m_padding[12];            // +04
};
struct hkpLinConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpLinConstraintAtom() : hkpConstraintAtom(TYPE_LIN) {}
    unsigned char m_axisIndex;       // +02
    unsigned char m_padding[13];     // +03
};
struct hkpLinLimitConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpLinLimitConstraintAtom() : hkpConstraintAtom(TYPE_LIN_LIMIT) {}
    unsigned char m_axisIndex;       // +02
    float m_min;                     // +04
    float m_max;                     // +08
    unsigned char m_padding[4];      // +0C
};

// The base of constraint data.  src: modding community (Buffout 4 PDB)
class hkpConstraintData : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkpConstraintData() : m_userData(0) {}
    unsigned __int64 m_userData;    // +10
};

// A slider: one free linear axis, with a limit, friction and an optional motor.  src: PC_PDB_2019 (class name)
class hkpPrismaticConstraintData : public hkpConstraintData {
public:
    // The block of solver state kept for each constraint instance.  src: modding community (Havok headers);
    // offsets src: reasoned (from the stores)
    struct Runtime {
        hkpSolverResults m_solverResults[10];    // +00
        unsigned char m_initialized;             // +50
        float m_previousTargetPosition;          // +54
    };

    // The atoms of the slider, in solver order.  src: PC_PDB_2019 (struct name); members src: modding community
    // (Havok headers)
    struct __declspec(align(16)) Atoms {
        hkpSetLocalTransformsConstraintAtom m_transforms;   // +00
        hkpLinMotorConstraintAtom m_motor;                  // +90
        hkpLinFrictionConstraintAtom m_friction;            // +A8
        hkpAngConstraintAtom m_ang;                         // +B8
        hkpLinConstraintAtom m_lin0;                        // +C8
        hkpLinConstraintAtom m_lin1;                        // +D8
        hkpLinLimitConstraintAtom m_linLimit;               // +E8
    };

    hkpPrismaticConstraintData();

    Atoms m_atoms;    // +20
};

// Sets the default slider along x: no limit, no friction, motor off, identity frames.
// src: PC_PDB_2019 0x14192f020
hkpPrismaticConstraintData::hkpPrismaticConstraintData()
{
    m_atoms.m_transforms.m_transformA.setIdentity();
    m_atoms.m_transforms.m_transformB.setIdentity();
    m_atoms.m_linLimit.m_min = -HK_REAL_MAX;
    m_atoms.m_linLimit.m_max = HK_REAL_MAX;
    m_atoms.m_linLimit.m_axisIndex = 0;
    m_atoms.m_friction.m_maxFrictionForce = 0.0f;
    m_atoms.m_friction.m_frictionAxis = 0;
    m_atoms.m_motor.m_isEnabled = false;
    m_atoms.m_motor.m_motorAxis = 0;
    m_atoms.m_motor.m_initializedOffset = HK_OFFSET_OF(Runtime, m_initialized);
    m_atoms.m_motor.m_previousTargetPositionOffset = HK_OFFSET_OF(Runtime, m_previousTargetPosition);
    m_atoms.m_motor.m_targetPosition = 0.0f;
    m_atoms.m_motor.m_motor = 0;
    m_atoms.m_ang.m_firstConstrainedAxis = 0;
    m_atoms.m_ang.m_numConstrainedAxes = 3;
    m_atoms.m_lin0.m_axisIndex = 1;
    m_atoms.m_lin1.m_axisIndex = 2;
}
}   // namespace f4m_14192f020
#pragma pop_macro("HK_FORCE_INLINE")
#pragma pop_macro("HK_OFFSET_OF")
#pragma pop_macro("HK_REAL_MAX")

// @f4 0x14192f170
namespace f4m_14192f170 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0xb8];
    void* mc0;
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dd67d8[];
void FUN_14192f170(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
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

void FUN_14192f170(Object* apArg1)
{
    apArg1->m0 = DAT_142dd67d8;
    if (apArg1->mc0 != 0)
    {
        HkRemoveReference(apArg1->mc0);
    }
    apArg1->m0 = DAT_142c4a7c0;
}
}   // namespace f4m_14192f170

// @f4 0x14192f1f0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14192f1f0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hkpConstraintData : public hkReferencedObject {
    hkUlong m_userData;
};

class hkpPrismaticConstraintData : public hkpConstraintData {
    struct Atoms {
        struct Transforms {
            unsigned short m_type;
            hkTransformf m_transformA, m_transformB;
        } m_transforms;
    } m_atoms;
public:
    void setInWorldSpace(const hkTransformf&, const hkTransformf&, const hkVector4f&, const hkVector4f&);
};

// src: PC_PDB_2019 0x14192f1f0
void hkpPrismaticConstraintData::setInWorldSpace(const hkTransformf& bodyATransform,
    const hkTransformf& bodyBTransform, const hkVector4f& pivot, const hkVector4f& axis) {
    hkVector4f basis[3];
    basis[0] = axis;
    basis[0].normalize<3>();
    hkVector4Util::calculatePerpendicularVector(basis[0], basis[1]);
    basis[1].normalize<3>();
    basis[2].setCross(basis[0], basis[1]);

    hkVector4Util::rotateInversePoints(bodyATransform.getRotation(), &basis[0], 3, &m_atoms.m_transforms.m_transformA.getColumn(0));
    hkVector4Util::rotateInversePoints(bodyBTransform.getRotation(), &basis[0], 3, &m_atoms.m_transforms.m_transformB.getColumn(0));
    m_atoms.m_transforms.m_transformA.getTranslation().setTransformedInversePos(bodyATransform, pivot);
    m_atoms.m_transforms.m_transformB.getTranslation().setTransformedInversePos(bodyBTransform, pivot);
}
}   // namespace f4m_14192f1f0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14192f490
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14192f490 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatThree
#undef hkSse_floatHalf

struct Prismatic14192f490
{
    char pad[0x30];
    __m128 axisA;        // 0x30
    __m128 axisAPerp;    // 0x40
    __m128 binormalA;    // 0x50
    __m128 pivotA;       // 0x60
    __m128 axisB;        // 0x70
    __m128 axisBPerp;    // 0x80
    __m128 binormalB;    // 0x90
    __m128 pivotB;       // 0xa0
};

static __forceinline void normalize3_14192f490(__m128& v)
{
    const __m128 x = v;
    const __m128 sq = _mm_mul_ps(x, x);
    __m128 s = _mm_add_ps(_mm_shuffle_ps(sq, sq, 0x55), _mm_shuffle_ps(sq, sq, 0x00));
    s = _mm_add_ps(s, _mm_shuffle_ps(sq, sq, 0xaa));
    const __m128 inv = hkMath::quadReciprocalSquareRoot(s);
    const __m128 zm = _mm_cmple_ps(s, _mm_setzero_ps());
    v = _mm_mul_ps(x, _mm_andnot_ps(zm, inv));
}

static __forceinline __m128 perpendicular_14192f490(__m128 axis, __m128 perp)
{
    __m128 c = _mm_mul_ps(_mm_shuffle_ps(perp, perp, 0xc9), axis);
    c = _mm_sub_ps(c, _mm_mul_ps(_mm_shuffle_ps(axis, axis, 0xc9), perp));
    return _mm_shuffle_ps(c, c, 0xc9);
}

// src: PC_PDB_2019 0x14192f490
void FUN_14192f490(Prismatic14192f490* self, const __m128* pivotA, const __m128* pivotB,
                   const __m128* axisA, const __m128* axisB,
                   const __m128* axisAPerp, const __m128* axisBPerp)
{
    self->pivotA = *pivotA;
    self->pivotB = *pivotB;
    self->axisA = *axisA;
    normalize3_14192f490(self->axisA);
    self->axisAPerp = *axisAPerp;
    normalize3_14192f490(self->axisAPerp);
    self->binormalA = perpendicular_14192f490(self->axisA, self->axisAPerp);
    self->axisB = *axisB;
    normalize3_14192f490(self->axisB);
    self->axisBPerp = *axisBPerp;
    normalize3_14192f490(self->axisBPerp);
    self->binormalB = perpendicular_14192f490(self->axisB, self->axisBPerp);
}
}   // namespace f4m_14192f490
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14192f670
namespace f4m_14192f670 {
struct Object;

struct Object
{
    uint8_t pad0[0xc0];
    void* mc0; // +0xc0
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

void FUN_14192f670(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->mc0 != 0)
    {
        HkRemoveReference(apArg1->mc0);
    }
    apArg1->mc0 = apArg2;
}
}   // namespace f4m_14192f670

// @f4 0x14192f740
namespace f4m_14192f740 {
struct Obj_14192f740
{
    int FUN_14192f740();
};

int Obj_14192f740::FUN_14192f740()
{
    return 6;
}
}   // namespace f4m_14192f740

// @f4 0x14192f750
namespace f4m_14192f750 {
struct hkBool
{
    char m_bool;
    hkBool(bool b) : m_bool(b) {}
};

struct hkRotationf
{
    bool isOrthonormal(float epsilon) const;
    float m_col[12];
};

extern const float DAT_142c89518;

class hkpConstraintData
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02();
    virtual void Slot03(); virtual void Slot04(); virtual void Slot05();
    virtual hkBool isValid() const;
    char pad08[0x20 - 8];
};

class hkpPrismaticConstraintData : public hkpConstraintData
{
public:
    virtual hkBool isValid() const;

    char pad20[0x10];
    hkRotationf m_transformA;       // 0x30
    char pad60[0x10];
    hkRotationf m_transformB;       // 0x70
    char padA0[0x10c - 0xa0];
    float m_minLimit;               // 0x10c
    float m_maxLimit;               // 0x110
};

// src: PC_PDB_2019 0x14192f750
hkBool hkpPrismaticConstraintData::isValid() const
{
    return hkBool(m_transformA.isOrthonormal(DAT_142c89518)
               && m_transformB.isOrthonormal(DAT_142c89518)
               && m_maxLimit >= m_minLimit);
}
}   // namespace f4m_14192f750

// @f4 0x14192f7d0
namespace f4m_14192f7d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1419c83b0(void*, int, void*);

void FUN_14192f7d0(Object* apArg1, void* apArg2)
{
    FUN_1419c83b0(&apArg1->m20, 0xf8, apArg2);
}
}   // namespace f4m_14192f7d0

// @f4 0x14192f7f0
namespace f4m_14192f7f0 {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
};


void FUN_14192f7f0(void* apArg1, void* apArg2, Object* apArg3)
{
    apArg3->m4 = 0xa;
    apArg3->m0 = 0x58;
}
}   // namespace f4m_14192f7f0

// @f4 0x14192f800
namespace f4m_14192f800 {
struct SlotRecord {
	uint16_t kind;
	char gap0[0x8E];
	uint16_t slotA;
	bool flagA;
	int16_t slotB;
	int16_t slotC;
	char gap1[0x10];
	uint16_t slotD;
	bool flagD;
	char gap2[0xD];
	uint16_t slotE;
	char gap3[0xE];
	uint16_t slotF;
	char gap4[0xE];
	uint16_t slotG;
	char gap5[0xE];
	uint16_t slotH;
};

// src: reasoned name
SlotRecord* FUN_14192f800(SlotRecord* self)
{
	self->kind = 2;
	bool* flags = &self->flagA;
	uint16_t* ids = &self->slotA;

	ids[0] = 11;
	*flags = 1;
	int16_t none = -1;
	self->slotB = none;
	self->slotC = none;
	self->slotD = 10;
	flags[0x18] = 1;
	self->slotE = 13;
	self->slotF = 7;
	self->slotG = 7;
	self->slotH = 9;
	return self;
}
}   // namespace f4m_14192f800

// @f4 0x14192f870
namespace f4m_14192f870 {
// src: PC_PDB_2019 0x14192f870  hkpLinConstraintAtom::hkpLinConstraintAtom(hkFinishLoadedObjectFlag f)
struct FUN_14192f870
{
    FUN_14192f870();
};

FUN_14192f870::FUN_14192f870()
{
}
}   // namespace f4m_14192f870

// @f4 0x14192f880
namespace f4m_14192f880 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


Object* FUN_14192f880(Object* apArg1)
{
    apArg1->m0 = 0xd;
    return apArg1;
}
}   // namespace f4m_14192f880

// @f4 0x14192f890
namespace f4m_14192f890 {
// src: PC_PDB_2019 0x14192f890  hkpLinLimitConstraintAtom::hkpLinLimitConstraintAtom(hkFinishLoadedObjectFlag f)
struct FUN_14192f890
{
    FUN_14192f890();
};

FUN_14192f890::FUN_14192f890()
{
}
}   // namespace f4m_14192f890

// @f4 0x14192f8a0
namespace f4m_14192f8a0 {
// src: PC_PDB_2019 0x14192f8a0  hkpLinConstraintAtom::hkpLinConstraintAtom(hkFinishLoadedObjectFlag f)
struct FUN_14192f8a0
{
    FUN_14192f8a0();
};

FUN_14192f8a0::FUN_14192f8a0()
{
}
}   // namespace f4m_14192f8a0

// @f4 0x14192f8b0
namespace f4m_14192f8b0 {
// addr: 0x14192f8b0
// src: reasoned

struct Record14192f8b0
{
    unsigned short m_value;  // 0x00
    unsigned char m_flag;    // 0x02
};

Record14192f8b0* FUN_14192f8b0(Record14192f8b0* self)
{
    unsigned short& value = self->m_value;
    unsigned char& flag = self->m_flag;
    value = 10;
    flag = 1;
    return self;
}
}   // namespace f4m_14192f8b0

// @f4 0x14192f8c0
namespace f4m_14192f8c0 {
// src: PC_PDB_2019 0x14192f8c0  
struct FUN_14192f8c0
{
    FUN_14192f8c0();
};

FUN_14192f8c0::FUN_14192f8c0()
{
}
}   // namespace f4m_14192f8c0

// @f4 0x14192f8d0
namespace f4m_14192f8d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkFinishLoadedObjectFlag
{
};

struct hkpLinMotorConstraintAtom
{
    uint8_t unknown000[0x2];
    uint8_t m_isEnabled;
    uint8_t m_motorAxis;
    int16_t m_initializedOffset;
    int16_t m_previousTargetPositionOffset;
    float m_targetPosition;
    void* m_motor;
};

hkpLinMotorConstraintAtom* FUN_14192f8d0(hkpLinMotorConstraintAtom* const object, hkFinishLoadedObjectFlag f)
{
    object->m_initializedOffset = -1;
    object->m_previousTargetPositionOffset = -1;
    return object;
}
}   // namespace f4m_14192f8d0

// @f4 0x14192f8e0
namespace f4m_14192f8e0 {
class hkBool
{
public:
    hkBool() : m_bool(false) {}
    hkBool(bool b) : m_bool(b) {}
    hkBool& operator=(bool b)
    {
        m_bool = b;
        return *this;
    }

private:
    bool m_bool;
};

class hkpConstraintAtom
{
public:
    hkpConstraintAtom(uint16_t type) : m_type(type) {}

    uint16_t m_type;  // 0x00
};

class hkpLinMotorConstraintAtom : public hkpConstraintAtom
{
public:
    hkpLinMotorConstraintAtom();

    hkBool        m_isEnabled;                     // 0x02
    unsigned char m_motorAxis;                     // 0x03
    short         m_initializedOffset;             // 0x04
    short         m_previousTargetPositionOffset;  // 0x06
    float         m_targetPosition;                // 0x08
    void*         m_motor;                         // 0x10
};

hkpLinMotorConstraintAtom::hkpLinMotorConstraintAtom()
    : hkpConstraintAtom(11)
{
    m_isEnabled = true;
    m_initializedOffset = -1;
    m_previousTargetPositionOffset = -1;
}
}   // namespace f4m_14192f8e0

// @f4 0x14192f900
namespace f4m_14192f900 {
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

void FUN_14192f900(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14192f900

// @f4 0x14192f950
namespace f4m_14192f950 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14192f170(void* self);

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

hkObj* target_14192f950(hkObj* self, uint32_t flags) {
    FUN_14192f170(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x120 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14192f950

// @f4 0x14192f9f0
namespace f4m_14192f9f0 {
struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct hkpRagdollMotorConstraintAtom
{
    hkpRagdollMotorConstraintAtom(hkFinishLoadedObjectFlag f) throw()
    {
        m_initializedOffset = -1;
        m_previousTargetAnglesOffset = -1;
        if (f.m_finishing)
        {
            m_initializedOffset = 0x90;
            m_previousTargetAnglesOffset = 0x94;
        }
    }
    char pad00[4];
    short m_initializedOffset;              // +0x04
    short m_previousTargetAnglesOffset;     // +0x06
    char pad08[0x60 - 8];
};

struct hkpRagdollConstraintData
{
    struct Atoms
    {
        Atoms(hkFinishLoadedObjectFlag f);

        char pad00[160];
        hkpRagdollMotorConstraintAtom m_ragdollMotors;      // 160
        char pad100[384 - 256];
    };
};

// src: PC_PDB_2019 0x14192f9f0
hkpRagdollConstraintData::Atoms::Atoms(hkFinishLoadedObjectFlag f)
    : m_ragdollMotors(f)
{
}
}   // namespace f4m_14192f9f0

// @f4 0x14192fc40
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14192fc40 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hkpConstraintData : public hkReferencedObject {
    hkUlong m_userData;
};
struct hkpSetLocalTransformsConstraintAtom {
    hkUint16 m_type;
    hkTransformf m_transformA, m_transformB;
};
struct hkpRagdollMotorConstraintAtom {
    hkUint16 m_type;
    hkBool m_isEnabled;
    short m_initializedOffset, m_previousTargetAnglesOffset;
    hkMatrix3f m_target_bRca;
};
class hkpRagdollConstraintData : public hkpConstraintData {
public:
    struct Atoms {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkUint8 m_setupStabilization[16];
        hkpRagdollMotorConstraintAtom m_ragdollMotors;
    } m_atoms;
    void setInWorldSpace(const hkTransformf&, const hkTransformf&, const hkVector4f&,
                         const hkVector4f&, const hkVector4f&);
};

// src: PC_PDB_2019 0x14192fc40
void hkpRagdollConstraintData::setInWorldSpace(const hkTransformf& bodyATransform,
    const hkTransformf& bodyBTransform, const hkVector4f& pivot, const hkVector4f& twistAxisW,
    const hkVector4f& planeAxisW) {
    hkRotationf constraintBaseInW;
    constraintBaseInW.getColumn(0) = twistAxisW;
    constraintBaseInW.getColumn(0).normalize<3>();
    constraintBaseInW.getColumn(1) = planeAxisW;
    constraintBaseInW.getColumn(1).normalize<3>();
    constraintBaseInW.getColumn(2).setCross(constraintBaseInW.getColumn(0), constraintBaseInW.getColumn(1));
    hkVector4UtilImpl<float>::rotateInversePoints(bodyATransform.getRotation(), &constraintBaseInW.getColumn(0), 3, &m_atoms.m_transforms.m_transformA.getColumn(0));
    hkVector4UtilImpl<float>::rotateInversePoints(bodyBTransform.getRotation(), &constraintBaseInW.getColumn(0), 3, &m_atoms.m_transforms.m_transformB.getColumn(0));
    m_atoms.m_transforms.m_transformA.getTranslation().setTransformedInversePos(bodyATransform, pivot);
    m_atoms.m_transforms.m_transformB.getTranslation().setTransformedInversePos(bodyBTransform, pivot);
    m_atoms.m_ragdollMotors.m_target_bRca = m_atoms.m_transforms.m_transformB.getRotation();
}
}   // namespace f4m_14192fc40
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14192fea0
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14192fea0 {
extern "C" __declspec(align(16)) const int32_t DAT_142e869e0[16 * 4];
#define HK_MASKTOCMP_F DAT_142e869e0
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

// src: RTTI .?AVhkpRagdollConstraintData@@, Havok 2014.1 hkpRagdollConstraintData::setInBodySpace
struct hkpRagdollConstraintData_14192fea0 : public hkReferencedObject
{
    struct Atoms_14192fea0
    {
        struct SetLocalTransforms_14192fea0
        {
            hkUint8 m_header[0x10];
            hkTransformf m_transformA;
            hkTransformf m_transformB;
        } m_transforms;
        hkUint8 m_setupStabilization[0x10];
        struct RagdollMotor_14192fea0
        {
            hkUint8 m_header[0x10];
            hkMatrix3f m_target_bRca;
        } m_ragdollMotors;
    };

    hkUlong m_userData;
    __declspec(align(16)) Atoms_14192fea0 m_atoms;

    void setInBodySpace(
        const hkVector4f& pivotA,
        const hkVector4f& pivotB,
        const hkVector4f& planeAxisA,
        const hkVector4f& planeAxisB,
        const hkVector4f& twistAxisA,
        const hkVector4f& twistAxisB);
};

void hkpRagdollConstraintData_14192fea0::setInBodySpace(
    const hkVector4f& pivotA,
    const hkVector4f& pivotB,
    const hkVector4f& planeAxisA,
    const hkVector4f& planeAxisB,
    const hkVector4f& twistAxisA,
    const hkVector4f& twistAxisB)
{
    hkRotationf& bodyA = m_atoms.m_transforms.m_transformA.getRotation();
    hkRotationf& bodyB = m_atoms.m_transforms.m_transformB.getRotation();

    bodyA.getColumn<0>() = twistAxisA;
    bodyA.getColumn<0>().normalize<3>();
    bodyA.getColumn<1>() = planeAxisA;
    bodyA.getColumn<1>().normalize<3>();
    bodyA.getColumn<2>().setCross(bodyA.getColumn<0>(), bodyA.getColumn<1>());
    m_atoms.m_transforms.m_transformA.setTranslation(pivotA);

    bodyB.getColumn<0>() = twistAxisB;
    bodyB.getColumn<0>().normalize<3>();
    bodyB.getColumn<1>() = planeAxisB;
    bodyB.getColumn<1>().normalize<3>();
    bodyB.getColumn<2>().setCross(bodyB.getColumn<0>(), bodyB.getColumn<1>());
    m_atoms.m_transforms.m_transformB.setTranslation(pivotB);

    m_atoms.m_ragdollMotors.m_target_bRca = bodyB;
}
}   // namespace f4m_14192fea0
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
