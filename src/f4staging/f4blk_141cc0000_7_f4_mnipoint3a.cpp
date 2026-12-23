// src/f4staging/f4blk_141cc0000_7_f4_mnipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x141cc7d70
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_141cc7d70 {
#define NIPOINT3A_SPECIAL_MEMBERS

static inline bool operator==(const NiPoint4& lhs, const NiPoint4& rhs) {
    enum { allTrue = 0x80, allFalse = 0x20 };
    const int mask = _mm_movemask_ps(_mm_cmpeq_ps(_mm_load_ps(lhs.m_pt), _mm_load_ps(rhs.m_pt)));
    const unsigned conditions = mask == 15 ? allTrue : mask == 0 ? allFalse : 0;
    return (conditions & allTrue) != 0;
}

static inline bool operator==(const NiMatrix3& lhs, const NiMatrix3& rhs) {
    return lhs.m_pEntry[0] == rhs.m_pEntry[0] && lhs.m_pEntry[1] == rhs.m_pEntry[1] && lhs.m_pEntry[2] == rhs.m_pEntry[2];
}

static inline void SetRow(NiPoint4& dest, float x, float y, float z, float w) {
    dest.v.x = x;
    dest.v.y = y;
    dest.v.z = z;
    dest.v.w = w;
}

static inline void CopyRow(NiPoint4& dest, const NiPoint4& src) {
    float x = src.v.x;
    float y = src.v.y;
    float z = src.v.z;
    float w = src.v.w;
    SetRow(dest, x, y, z, w);
}

static inline void CopyRotation(NiMatrix3& dest, const NiMatrix3& src) {
    const NiPoint4& first = src.m_pEntry[0];
    SetRow(dest.m_pEntry[0], first.v.x, first.v.y, first.v.z, first.v.w);
    CopyRow(dest.m_pEntry[1], src.m_pEntry[1]);
    CopyRow(dest.m_pEntry[2], src.m_pEntry[2]);
}

extern NiMatrix3 DAT_143848810;
extern const __m128 DAT_142c5aeb0;
extern const __m128 DAT_142c5aec0;
extern const __m128 DAT_142c5aed0;

class NiRTTI;
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
};

extern NiRTTI DAT_145fff0c8;
extern NiRTTI DAT_145fff0d8;

class BSMultiBoundShape : public NiObject {
public:
    // Unused virtual slots precede the bounds update.
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual bool MoveToWorld(const class NiTransform& akWorld);
    virtual void SetCenter(const NiPoint3& akCenter);
    int kCullResult;
};

class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    BSMultiBoundAABB(const NiPoint3& akCenter, const NiPoint3& akExtents);
    __declspec(align(16)) NiPoint3A Center;
    NiPoint3A HalfExtents;
};

class BSMultiBoundOBB : public BSMultiBoundAABB {
public:
    BSMultiBoundOBB(const NiPoint3& akCenter, const NiPoint3& akExtents, const NiMatrix3& akRotation);
    NiMatrix3 Axis;
};

class BSOcclusionShape : public NiObject {
public:
    NiPoint3A kCenter;
    NiMatrix3 kRotation;
    int kCullResult;
    bool bDirtyVertices;
};

class BSOcclusionBox : public BSOcclusionShape {
public:
    void UpdateVertices();
    NiPoint3A kHalfExtents;
    unsigned char kCachedPlanes[224];
    NiPoint3A kCachedVertices[8];
    BSMultiBoundShape* pMBShape;
};

static __forceinline __m128 Rotate(const NiMatrix3& m, const __m128& v) {
    return _mm_add_ps(
        _mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(v, v, 0), _mm_load_ps(m.m_pEntry[0].m_pt)),
            _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), _mm_load_ps(m.m_pEntry[1].m_pt))),
        _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), _mm_load_ps(m.m_pEntry[2].m_pt)));
}

// src: PC_PDB_2019 0x141cc7d70
void BSOcclusionBox::UpdateVertices() {
    if (!bDirtyVertices)
        return;
    __m128 vx = _mm_mul_ps(kHalfExtents, DAT_142c5aeb0);
    __m128 vy = _mm_mul_ps(kHalfExtents, DAT_142c5aec0);
    __m128 vz = _mm_mul_ps(kHalfExtents, DAT_142c5aed0);
    __m128 X = Rotate(kRotation, vx);
    __m128 Y = Rotate(kRotation, vy);
    __m128 Z = Rotate(kRotation, vz);

    // Use all four lanes of the aligned center for the first corner.
    const NiPoint4 center = *reinterpret_cast<const NiPoint4*>(&kCenter);
    kCachedVertices[7] = _mm_sub_ps(_mm_add_ps(_mm_sub_ps(_mm_load_ps(center.m_pt), X), Y), Z);
    kCachedVertices[6] = _mm_sub_ps(_mm_sub_ps(_mm_sub_ps(kCenter, X), Y), Z);
    kCachedVertices[5] = _mm_sub_ps(_mm_sub_ps(_mm_add_ps(kCenter, X), Y), Z);
    kCachedVertices[4] = _mm_sub_ps(_mm_add_ps(_mm_add_ps(kCenter, X), Y), Z);
    kCachedVertices[3] = _mm_add_ps(_mm_add_ps(_mm_sub_ps(kCenter, X), Y), Z);
    kCachedVertices[2] = _mm_add_ps(_mm_sub_ps(_mm_sub_ps(kCenter, X), Y), Z);
    kCachedVertices[1] = _mm_add_ps(_mm_sub_ps(_mm_add_ps(kCenter, X), Y), Z);
    kCachedVertices[0] = _mm_add_ps(_mm_add_ps(_mm_add_ps(kCenter, X), Y), Z);

    if (kRotation == DAT_143848810) {
        if (pMBShape && pMBShape->GetRTTI() == &DAT_145fff0c8) {
            pMBShape->SetCenter(kCenter);
            BSMultiBoundAABB* shape = static_cast<BSMultiBoundAABB*>(pMBShape);
            shape->HalfExtents.x = kHalfExtents.x;
            shape->HalfExtents.y = kHalfExtents.y;
            shape->HalfExtents.z = kHalfExtents.z;
        } else {
            delete pMBShape;
            void* p = MemoryManager::Instance().Allocate(sizeof(BSMultiBoundAABB), 16, true);
            BSMultiBoundAABB* shape = new (p) BSMultiBoundAABB(kCenter, kHalfExtents);
            pMBShape = shape;
        }
    } else {
        if (pMBShape && pMBShape->GetRTTI() == &DAT_145fff0d8) {
            pMBShape->SetCenter(kCenter);
            BSMultiBoundOBB* shape = static_cast<BSMultiBoundOBB*>(pMBShape);
            shape->HalfExtents.x = kHalfExtents.x;
            shape->HalfExtents.y = kHalfExtents.y;
            shape->HalfExtents.z = kHalfExtents.z;
            CopyRotation(static_cast<BSMultiBoundOBB*>(pMBShape)->Axis, kRotation);
        } else {
            delete pMBShape;
            void* p = MemoryManager::Instance().Allocate(sizeof(BSMultiBoundOBB), 16, true);
            BSMultiBoundOBB* shape = new (p) BSMultiBoundOBB(kCenter, kHalfExtents, kRotation);
            pMBShape = shape;
        }
    }
    bDirtyVertices = false;
}
}   // namespace f4m_141cc7d70
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
