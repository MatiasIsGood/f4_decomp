// src/f4staging/f4blk_1417c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1417c43a0
namespace f4m_1417c43a0 {
// src: PC_PDB_2019 0x1417c43a0 (hkSweptTransformf::_approxTransformAt; Havok vector types as stand-ins)

extern __m128 DAT_142db9ea0;   // hkVector4f constant 3.0
extern __m128 DAT_142db9eb0;   // hkVector4f constant 0.5

// One Newton-Raphson step on the estimate: 0.5 * e * (3 - r * e * e)
inline __m128 quadReciprocalSquareRoot1417c43a0(const __m128& r)
{
    const __m128 e = _mm_rsqrt_ps(r);
    return _mm_mul_ps(_mm_sub_ps(DAT_142db9ea0, _mm_mul_ps(_mm_mul_ps(e, r), e)), _mm_mul_ps(e, DAT_142db9eb0));
}

struct hkVector4f1417c43a0
{
    __m128 m_quad;
};

struct hkQuaternionf1417c43a0
{
    hkVector4f1417c43a0 m_vec;
};

struct hkSimdFloat321417c43a0
{
    __m128 m_real;
};

struct hkRotationf1417c43a0
{
    hkVector4f1417c43a0 m_col0;
    hkVector4f1417c43a0 m_col1;
    hkVector4f1417c43a0 m_col2;
};

struct hkTransformf1417c43a0
{
    hkRotationf1417c43a0 m_rotation;
    hkVector4f1417c43a0 m_translation;
};

// hkRotationf::set(const hkQuaternionf&)
void FUN_1416a3850(hkRotationf1417c43a0* self, const hkQuaternionf1417c43a0* q);

struct hkSweptTransformf1417c43a0
{
    hkVector4f1417c43a0 m_centerOfMass0;      // w: time 0
    hkVector4f1417c43a0 m_centerOfMass1;      // w: 1 / delta time
    hkQuaternionf1417c43a0 m_rotation0;
    hkQuaternionf1417c43a0 m_rotation1;
    hkVector4f1417c43a0 m_centerOfMassLocal;

    void FUN_1417c43a0(const hkSimdFloat321417c43a0& t, hkTransformf1417c43a0& transformOut) const;
};

void hkSweptTransformf1417c43a0::FUN_1417c43a0(const hkSimdFloat321417c43a0& t, hkTransformf1417c43a0& transformOut) const
{
    const __m128 dt = _mm_mul_ps(_mm_sub_ps(t.m_real, _mm_shuffle_ps(m_centerOfMass0.m_quad, m_centerOfMass0.m_quad, 0xff)),
                                 _mm_shuffle_ps(m_centerOfMass1.m_quad, m_centerOfMass1.m_quad, 0xff));

    hkQuaternionf1417c43a0 q;
    q.m_vec.m_quad = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(m_rotation1.m_vec.m_quad, m_rotation0.m_vec.m_quad), dt), m_rotation0.m_vec.m_quad);
    {
        const __m128 x2 = _mm_mul_ps(q.m_vec.m_quad, q.m_vec.m_quad);
        const __m128 sum0 = _mm_add_ps(_mm_shuffle_ps(x2, x2, 0x4e), x2);
        const __m128 lenSq = _mm_add_ps(_mm_shuffle_ps(sum0, sum0, 0xb1), sum0);
        const __m128 invLen = quadReciprocalSquareRoot1417c43a0(lenSq);
        q.m_vec.m_quad = _mm_mul_ps(q.m_vec.m_quad, invLen);
    }

    FUN_1416a3850(&transformOut.m_rotation, &q);

    const __m128 pos = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(m_centerOfMass1.m_quad, m_centerOfMass0.m_quad), dt), m_centerOfMass0.m_quad);
    transformOut.m_translation.m_quad = pos;

    const __m128 local = m_centerOfMassLocal.m_quad;
    const hkRotationf1417c43a0& r = transformOut.m_rotation;
    const __m128 shift = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(local, local, 0x55), r.m_col1.m_quad),
                                               _mm_mul_ps(_mm_shuffle_ps(local, local, 0x00), r.m_col0.m_quad)),
                                    _mm_mul_ps(_mm_shuffle_ps(local, local, 0xaa), r.m_col2.m_quad));
    transformOut.m_translation.m_quad = _mm_sub_ps(pos, shift);
}
}   // namespace f4m_1417c43a0

// @f4 0x1417c4480
namespace f4m_1417c4480 {
namespace hkAabbUtil
{
    void __cdecl calcAabb(const hkTransformf& localToWorld, const hkVector4f& halfExtents, const hkVector4f& center,
                          const hkSimdFloat32& extraRadius, hkAabb& aabbOut);
}

// The world-space box of an oriented box: each half extent axis is rotated into world space and its absolute value
// summed, then the box is grown by the extra radius around the transformed center.
// src: PC_PDB_2019 0x1417c4480
void __cdecl hkAabbUtil::calcAabb(const hkTransformf& localToWorld, const hkVector4f& halfExtents,
                                  const hkVector4f& center, const hkSimdFloat32& extraRadius, hkAabb& aabbOut)
{
    hkVector4f he0; he0.setBroadcast<0>(halfExtents);
    hkVector4f he1; he1.setBroadcast<1>(halfExtents);
    hkVector4f he2; he2.setBroadcast<2>(halfExtents);

    he0.mul(localToWorld.getColumn<0>());
    he1.mul(localToWorld.getColumn<1>());
    he2.mul(localToWorld.getColumn<2>());

    he0.setAbs(he0);
    he1.setAbs(he1);
    he2.setAbs(he2);

    he0.add(he1);
    he2.setAdd(he2, extraRadius);
    he0.add(he2);

    hkVector4f transformedCenter;
    transformedCenter._setTransformedPos(localToWorld, center);

    aabbOut.m_max.setAdd(transformedCenter, he0);
    hkVector4f negExtent; negExtent.setNeg<4>(he0);
    aabbOut.m_min.setAdd(negExtent, transformedCenter);
}
}   // namespace f4m_1417c4480

// @f4 0x1417c4590
namespace f4m_1417c4590 {
extern __m128 DAT_143828660;

struct Vec4Pair_1417c4590 {
    __m128 unk00;   
    __m128 unk10;   
};

void FUN_1417c4590(Vec4Pair_1417c4590* self) {
    __m128 a = DAT_143828660;
    __m128i mask = _mm_setzero_si128();
    self->unk10 = a;
    mask = _mm_insert_epi16(mask, 0x8000, 1);
    __m128 b = _mm_castsi128_ps(_mm_shuffle_epi32(mask, 0));
    self->unk00 = _mm_xor_ps(b, self->unk10);
}
}   // namespace f4m_1417c4590

// @f4 0x1417c45c0
namespace f4m_1417c45c0 {
struct Bounds_1417c45c0
{
    float lower[4];                     
    float upper[4];                     
};

bool FUN_1417c45c0(const Bounds_1417c45c0* inner, const Bounds_1417c45c0* outer, uint8_t* counter)
{
    __m128 innerUpper = _mm_load_ps(inner->upper);
    __m128 outerLower = _mm_load_ps(outer->lower);
    uint32_t count = *counter;
    __m128 upperOk = _mm_cmple_ps(innerUpper, _mm_load_ps(outer->upper));
    __m128 lowerOk = _mm_cmple_ps(outerLower, _mm_load_ps(inner->lower));
    __m128 combined = _mm_and_ps(upperOk, lowerOk);

    if ((_mm_movemask_ps(combined) & 7) == 7 && count != 0)
    {
        uint8_t remaining = (uint8_t)count;
        --remaining;
        *counter = remaining;
        return true;
    }

    *counter = 0xff;
    return false;
}
}   // namespace f4m_1417c45c0

// @f4 0x1417c4600
namespace f4m_1417c4600 {
// src: PC_PDB_2019 0x1417c4600

struct hknpQueryAabbNmpUtil
{
	static unsigned int checkOverlapWithNmp(const hkAabb& queryAabb, const hkAabb& targetAabb, hkAabb* nmpInOut);
};

unsigned int hknpQueryAabbNmpUtil::checkOverlapWithNmp(const hkAabb& queryAabb, const hkAabb& targetAabb, hkAabb* nmpInOut)
{
	return queryAabb.overlapsUpdateSmallestNonExtraHitAabb(targetAabb, *nmpInOut);
}
}   // namespace f4m_1417c4600

// @f4 0x1417c4670
namespace f4m_1417c4670 {
extern __m128 DAT_143828660;

void FUN_1417c4670(__m128* out)
{
    __m128 v = DAT_143828660;
    __m128i mask = _mm_setzero_si128();
    out[0] = v;
    mask = _mm_insert_epi16(mask, 0x8000, 1);
    __m128 shuffled = _mm_castsi128_ps(_mm_shuffle_epi32(mask, 0));
    out[1] = _mm_xor_ps(shuffled, out[0]);
}
}   // namespace f4m_1417c4670

// @f4 0x1417c46a0
namespace f4m_1417c46a0 {
struct Vec_1417c46a0
{
    __m128 first;
    __m128 second;
};

__m128* FUN_1417c46a0(__m128* result, const Vec_1417c46a0* a, const Vec_1417c46a0* b)
{
    __m128* out = result;
    __m128 xmm0 = b->second;
    __m128 xmm2 = a->first;
    xmm0 = _mm_sub_ps(xmm0, a->second);
    xmm2 = _mm_sub_ps(xmm2, b->first);
    xmm2 = _mm_min_ps(xmm2, xmm0);
    __m128 xmm1 = xmm2;
    __m128 xmm0copy = xmm2;
    xmm1 = _mm_shuffle_ps(xmm1, xmm2, 0x55);
    xmm0copy = _mm_shuffle_ps(xmm0copy, xmm2, 0);
    xmm2 = _mm_shuffle_ps(xmm2, xmm2, 0xaa);
    xmm1 = _mm_min_ps(xmm1, xmm0copy);
    xmm2 = _mm_min_ps(xmm2, xmm1);
    *out = xmm2;
    return out;
}
}   // namespace f4m_1417c46a0

// @f4 0x1417c46e0
namespace f4m_1417c46e0 {
struct Vec_1417c46e0
{
    __m128 first;
    __m128 second;
};

__m128* FUN_1417c46e0(__m128* result, const Vec_1417c46e0* a, const Vec_1417c46e0* b)
{
    __m128* out = result;
    __m128 xmm0 = b->second;
    __m128 xmm2 = a->first;
    xmm0 = _mm_sub_ps(xmm0, a->second);
    xmm2 = _mm_sub_ps(xmm2, b->first);
    xmm2 = _mm_min_ps(xmm2, xmm0);
    __m128 xmm1 = xmm2;
    __m128 xmm0copy = xmm2;
    xmm1 = _mm_shuffle_ps(xmm1, xmm2, 0x55);
    xmm0copy = _mm_shuffle_ps(xmm0copy, xmm2, 0);
    xmm2 = _mm_shuffle_ps(xmm2, xmm2, 0xaa);
    xmm1 = _mm_min_ps(xmm1, xmm0copy);
    xmm2 = _mm_min_ps(xmm2, xmm1);
    *out = xmm2;
    return out;
}
}   // namespace f4m_1417c46e0

// @f4 0x1417c4720
namespace f4m_1417c4720 {
struct Record_1417c4720
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned char unk18;
    unsigned char value;
};
unsigned char FUN_1417c4720(const Record_1417c4720* record)
{
    return record->value;
}
}   // namespace f4m_1417c4720

// @f4 0x1417c4c40
namespace f4m_1417c4c40 {
// src: PC_PDB_2019 0x1417c4c40

class hkClass {
public:
    int getObjectSize() const;
};

class hkClassMember {
public:
    enum Type {
        TYPE_VOID = 0,
        TYPE_BOOL = 1,
        TYPE_CHAR = 2,
        TYPE_INT8 = 3,
        TYPE_UINT8 = 4,
        TYPE_INT16 = 5,
        TYPE_UINT16 = 6,
        TYPE_INT32 = 7,
        TYPE_UINT32 = 8,
        TYPE_INT64 = 9,
        TYPE_UINT64 = 10,
        TYPE_REAL = 11,
        TYPE_VECTOR4 = 12,
        TYPE_QUATERNION = 13,
        TYPE_MATRIX3 = 14,
        TYPE_ROTATION = 15,
        TYPE_QSTRANSFORM = 16,
        TYPE_MATRIX4 = 17,
        TYPE_TRANSFORM = 18,
        TYPE_ZERO = 19,
        TYPE_POINTER = 20,
        TYPE_FUNCTIONPOINTER = 21,
        TYPE_ARRAY = 22,
        TYPE_INPLACEARRAY = 23,
        TYPE_ENUM = 24,
        TYPE_STRUCT = 25,
        TYPE_SIMPLEARRAY = 26,
        TYPE_HOMOGENEOUSARRAY = 27,
        TYPE_VARIANT = 28,
        TYPE_CSTRING = 29,
        TYPE_ULONG = 30,
        TYPE_FLAGS = 31,
        TYPE_HALF = 32,
        TYPE_STRINGPTR = 33,
        TYPE_RELARRAY = 34,
        TYPE_MAX = 35
    };

    Type getArrayType() const;
    int getArrayMemberSize() const;
};

extern "C" const hkClass* FUN_1417c4cb0(const hkClassMember* member);

typedef struct {
    short m_size;
    char m_pad[22];
} TypePropertyEntry;

extern "C" const TypePropertyEntry DAT_1438300a0[];

int hkClassMember::getArrayMemberSize() const
{
    if (getArrayType() == TYPE_ENUM || getArrayType() == TYPE_FLAGS) {
        return -1;
    }
    if (getArrayType() != TYPE_STRUCT) {
        return DAT_1438300a0[getArrayType()].m_size;
    }
    return FUN_1417c4cb0(this)->getObjectSize();
}
}   // namespace f4m_1417c4c40

// @f4 0x1417c4cb0
namespace f4m_1417c4cb0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1417c4cb0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1417c4cb0()
{
    return form;
}
}   // namespace f4m_1417c4cb0

// @f4 0x1417c4cc0
namespace f4m_1417c4cc0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1417c4cc0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1417c4cc0()
{
    return form;
}
}   // namespace f4m_1417c4cc0

// @f4 0x1417c4cd0
namespace f4m_1417c4cd0 {
// FUN_1417c4cd0: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1417c4cd0(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1417c4cd0

// @f4 0x1417c4ce0
namespace f4m_1417c4ce0 {
class hkClass;
class hkClassEnum;
class hkCustomAttributes;

// Layout from the PDB: hkClassMember, 40 bytes.
class hkClassMember {
public:
    // src: PC_PDB_2019 0x1417c4ce0
    int getCstyleArraySize() const;

    const char* m_name;                      // 0x00
    const hkClass* m_class;                  // 0x08
    const hkClassEnum* m_enum;               // 0x10
    unsigned char m_type;                    // 0x18
    unsigned char m_subtype;                 // 0x19
    short m_cArraySize;                      // 0x1a
    unsigned short m_flags;                  // 0x1c
    unsigned short m_offset;                 // 0x1e
    const hkCustomAttributes* m_attributes;  // 0x20
};

int hkClassMember::getCstyleArraySize() const { return m_cArraySize; }
}   // namespace f4m_1417c4ce0

// @f4 0x1417c4cf0
namespace f4m_1417c4cf0 {
// FUN_1417c4cf0: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1417c4cf0(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1417c4cf0

// @f4 0x1417c4d00
namespace f4m_1417c4d00 {
struct FlagPair_1417c4d00
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t first;   
    uint8_t second;  
};

void FUN_1419327a0(uint8_t first, uint8_t second, void* arg);

void FUN_1417c4d00(FlagPair_1417c4d00* self, void* arg)
{
    FUN_1419327a0(self->first, self->second, arg);
}
}   // namespace f4m_1417c4d00

// @f4 0x1417c4d20
namespace f4m_1417c4d20 {
extern void FUN_141932840(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1417c4d20(int64_t argument1,uint64_t argument2,int argument3)
{
  FUN_141932840((uint64_t)(*(uint8_t *)(argument1 + 0x18)), (uint64_t)(*(uint8_t *)(argument1 + 0x19)), (uint64_t)(argument2), (uint64_t)((int64_t)argument3));
  return;
}
}   // namespace f4m_1417c4d20

// @f4 0x1417c4d40
namespace f4m_1417c4d40 {
struct Holder_1417c4d40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* target;               
};

int FUN_1415005a0(void* target);

int FUN_1417c4d40(Holder_1417c4d40* holder)
{
    void* target = holder->target;
    if (target != 0)
        return FUN_1415005a0(target);
    return 0;
}
}   // namespace f4m_1417c4d40
