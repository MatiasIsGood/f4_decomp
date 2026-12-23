// src/f4staging/f4blk_141cc0000_7_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include <xmmintrin.h>

// @f4 0x141cc7960
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141cc7960 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiObject : public NiRefObject {
public:
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
};

class BSMultiBoundShape : public NiObject {
public:
    virtual void SetCenter(const NiPoint3& akCenter);
    virtual bool MoveToWorld(const NiTransform& akWorld);

    unsigned int eCullResult;   // 0x10
};

class BSMultiBoundSphere : public BSMultiBoundShape {
public:
    virtual bool MoveToWorld(const NiTransform& akWorld);

    NiPoint3 Center;            // 0x18
    float Radius;               // 0x24
};

// Q14: Inlined NiTransform::operator*(const NiPoint3&) using 16-byte aligned SIMD temporaries
// (shared NiPoint3A.h lacks align(16) and _mm_load_ps/_mm_store_ps operators, and NiTransform.h
// declares operator*(const NiPoint3&) out of line).
struct __declspec(align(16)) BSMultiBoundSphere_AlignedPoint3 : public NiPoint3 {
    BSMultiBoundSphere_AlignedPoint3() {}
    BSMultiBoundSphere_AlignedPoint3(const NiPoint3& akPt) { x = akPt.x; y = akPt.y; z = akPt.z; }
    BSMultiBoundSphere_AlignedPoint3(float afX, float afY, float afZ) { x = afX; y = afY; z = afZ; }
    BSMultiBoundSphere_AlignedPoint3(const __m128& akVec) { _mm_store_ps(&x, akVec); }

    BSMultiBoundSphere_AlignedPoint3 operator+(const BSMultiBoundSphere_AlignedPoint3& akOther) const
    {
        return BSMultiBoundSphere_AlignedPoint3(_mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&akOther.x)));
    }

    BSMultiBoundSphere_AlignedPoint3 operator*(float afScale) const
    {
        return BSMultiBoundSphere_AlignedPoint3(_mm_mul_ps(_mm_load_ps(&x), _mm_set_ps1(afScale)));
    }

    unsigned char pad_000c[0x4];
};

static inline BSMultiBoundSphere_AlignedPoint3 TransformPointToWorld(const NiTransform& akWorld, NiPoint3 akPoint)
{
    return BSMultiBoundSphere_AlignedPoint3(
               akWorld.m_Rotate.m_pEntry[0].v.x * akPoint.x +
                   akWorld.m_Rotate.m_pEntry[1].v.x * akPoint.y +
                   akWorld.m_Rotate.m_pEntry[2].v.x * akPoint.z,
               akWorld.m_Rotate.m_pEntry[0].v.y * akPoint.x +
                   akWorld.m_Rotate.m_pEntry[1].v.y * akPoint.y +
                   akWorld.m_Rotate.m_pEntry[2].v.y * akPoint.z,
               akWorld.m_Rotate.m_pEntry[0].v.z * akPoint.x +
                   akWorld.m_Rotate.m_pEntry[1].v.z * akPoint.y +
                   akWorld.m_Rotate.m_pEntry[2].v.z * akPoint.z) *
               akWorld.m_fScale +
           BSMultiBoundSphere_AlignedPoint3(akWorld.m_Translate);
}

// src: PC_PDB_2019 0x141cc7960
bool BSMultiBoundSphere::MoveToWorld(const NiTransform& akWorld)
{
    SetCenter(TransformPointToWorld(akWorld, Center));
    Radius *= akWorld.m_fScale;
    return true;
}
}   // namespace f4m_141cc7960
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
