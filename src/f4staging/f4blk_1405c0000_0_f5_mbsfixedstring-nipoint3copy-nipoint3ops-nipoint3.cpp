// src/f4staging/f4blk_1405c0000_0_f5_mbsfixedstring-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <xmmintrin.h>

// @f4 0x1405c09b0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1405c09b0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

static inline void setRow(NiPoint4 &row, float x, float y, float z, float w) {
    row.v.x = x;
    row.v.y = y;
    row.v.z = z;
    row.v.w = w;
}

static inline void copyRow(NiPoint4 &dst, const NiPoint4 &src) {
    setRow(dst, src.v.x, src.v.y, src.v.z, src.v.w);
}

static inline void copyRotation(NiMatrix3 &dst, const NiMatrix3 &src) {
    for (int i = 0; i < 3; ++i)
        copyRow(dst.m_pEntry[i], src.m_pEntry[i]);
}

static inline __m128 loadRow(const NiPoint4 &row) { return _mm_load_ps(row.m_pt); }

// Q14: The first two columns use an aligned X weight. The third uses direct products.
static inline __m128 rotateLast(const __m128 *axes, __m128 row) {
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(row, row, 0), axes[0]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(row, row, 0x55), axes[1]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(row, row, 0xaa), axes[2]);
    return _mm_add_ps(_mm_add_ps(x, y), z);
}
static inline __m128 rotateColumn(const __m128 *axes, __m128 row) {
    NiPoint4 xWeight;
    _mm_store_ps(xWeight.m_pt, _mm_shuffle_ps(row, row, 0));
    const __m128 &yWeight = _mm_shuffle_ps(row, row, 0x55);
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(loadRow(xWeight), axes[0]), _mm_mul_ps(yWeight, axes[1])),
                      _mm_mul_ps(_mm_shuffle_ps(row, row, 0xaa), axes[2]));
}
static __forceinline void compose(NiMatrix3 &a, const NiMatrix3 &b) {
    NiMatrix3 result;
    NiPoint4 first = b.m_pEntry[0];
    NiPoint4 second = b.m_pEntry[1];
    __m128 third = loadRow(b.m_pEntry[2]);
    const __m128 axes[] = {loadRow(a.m_pEntry[0]), loadRow(a.m_pEntry[1]), loadRow(a.m_pEntry[2])};
    _mm_store_ps(result.m_pEntry[0].m_pt, rotateColumn(axes, loadRow(first)));
    __m128 rotatedY = rotateColumn(axes, loadRow(second));
    __m128 rotatedZ = rotateLast(axes, third);
    _mm_store_ps(result.m_pEntry[1].m_pt, rotatedY);
    _mm_store_ps(result.m_pEntry[2].m_pt, rotatedZ);
    copyRotation(a, result);
}

static inline NiPoint3 rotatePoint(const NiMatrix3 &rot, const NiPoint3 &p) {
    return NiPoint3(rot.m_pEntry[0].v.x * p.x + rot.m_pEntry[1].v.x * p.y + rot.m_pEntry[2].v.x * p.z,
                    rot.m_pEntry[0].v.y * p.x + rot.m_pEntry[1].v.y * p.y + rot.m_pEntry[2].v.y * p.z,
                    rot.m_pEntry[0].v.z * p.x + rot.m_pEntry[1].v.z * p.y + rot.m_pEntry[2].v.z * p.z);
}

class NiObjectNET {
  public:
    char objectData[0x10];
    BSFixedString m_kName;
    char extraData[0x18];
};
class NiAVObject : public NiObjectNET {
  public:
    NiTransform m_kLocal;
};
extern const NiPoint3 DAT_1438487d0;
extern const BSFixedString DAT_1458d4c18;
namespace BGSCharacterMorph {
struct Transform {
    NiPoint3 kPosition, kRotation, kScale;
    Transform() : kPosition(NiPoint3::ZERO), kRotation(NiPoint3::ZERO), kScale(NiPoint3::ZERO) {}
    bool IsIdentity() const {
        return kPosition == NiPoint3::ZERO && kRotation == NiPoint3::ZERO && kScale == NiPoint3::ZERO;
    }
};
} // namespace BGSCharacterMorph
class NiExtraData {
  public:
    char objectData[0x18];
};
class BSTransformExtra : public NiExtraData {
  public:
    NiTransform kTransform;
    BSTransformExtra();
    // Allocation tests for a null result before constructing the extra data.
    static void *operator new(size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};
class NiUpdateData {
  public:
    float fTime;
    void *pCamera;
    unsigned flags, renderObjects, fadeNodeDepth;
    NiUpdateData() : fTime(0.0f), pCamera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};
class TESNPC {
  private:
    void MorphFaceBone(NiAVObject *, bool) const;
};
extern void FUN_1405b4ad0(const TESNPC *, BGSCharacterMorph::Transform &, const BSFixedString &);
extern NiExtraData *FUN_141b97a10(const NiObjectNET *, const BSFixedString &);
extern bool FUN_141b978c0(NiObjectNET *, NiExtraData *);
extern void FUN_141c94ff0(NiMatrix3 &, float, float, float);
extern void FUN_141ba3be0(NiAVObject *, NiUpdateData &);

// src: PC_PDB_2019 0x1405c09b0
void TESNPC::MorphFaceBone(NiAVObject *apObj, bool aUpdate3D) const {
    if (!apObj)
        return;
    BGSCharacterMorph::Transform ktransform;
    BSFixedString cname(apObj->m_kName.QString() + 5);
    FUN_1405b4ad0(this, ktransform, cname);
    bool update = false;
    BSTransformExtra *extra = static_cast<BSTransformExtra *>(FUN_141b97a10(apObj, DAT_1458d4c18));
    NiTransform &local = apObj->m_kLocal;
    if (extra) {
        copyRotation(local.m_Rotate, extra->kTransform.m_Rotate);
        local.m_Translate = extra->kTransform.m_Translate;
        update = aUpdate3D;
    }
    if (!ktransform.IsIdentity()) {
        if (!extra) {
            extra = new BSTransformExtra;
            copyRotation(extra->kTransform.m_Rotate, local.m_Rotate);
            extra->kTransform.m_Translate = local.m_Translate;
            FUN_141b978c0(apObj, extra);
        }
        ktransform.kPosition = rotatePoint(local.m_Rotate, ktransform.kPosition);
        NiMatrix3 kmorphRot;
        kmorphRot.FromEulerAnglesZXY(ktransform.kRotation.z, ktransform.kRotation.x, ktransform.kRotation.y);
        ktransform.kScale += DAT_1438487d0;
        FUN_141c94ff0(kmorphRot, ktransform.kScale.x, ktransform.kScale.y, ktransform.kScale.z);
        local.m_Translate = local.m_Translate + ktransform.kPosition;
        compose(local.m_Rotate, kmorphRot);
        update = aUpdate3D;
    }
    if (update) {
        NiUpdateData data;
        FUN_141ba3be0(apObj, data);
    }
}
}   // namespace f4m_1405c09b0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
