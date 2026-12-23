// src/f4staging/f4blk_140330000_f_o2_mnipoint3a-nipoint3copy-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"

// @f4 0x14033fa30
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_14033fa30 {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class TESObject;
class TESObjectCELL {
public:
    TESObjectREFR* GetFirstRefr(TESObject* apObject, bool abSkipDeleted);
};
class DoorTeleportData {
public:
    TESObjectCELL* pTransitionCell;
};

// Each call passes the reference in RCX. Its shared class lacks these member declarations.
extern DoorTeleportData* FUN_14047fc20(const TESObjectREFR* self);
extern NiMatrix3& FUN_140408790(const TESObjectREFR* self, NiMatrix3& arRot);
extern float FUN_1403f8540(const TESObjectREFR* self);

namespace {
static inline __m128 TransformRow(const __m128& row, const __m128& xAxis,
                                  const __m128& yAxis, const __m128& zAxis) {
    const __m128& x = _mm_shuffle_ps(row, row, 0);
    const __m128& y = _mm_shuffle_ps(row, row, 85);
    const __m128& z = _mm_shuffle_ps(row, row, 170);
    const __m128 xy = _mm_add_ps(_mm_mul_ps(x, xAxis), _mm_mul_ps(y, yAxis));
    return _mm_add_ps(xy, _mm_mul_ps(z, zAxis));
}

static inline NiMatrix3 Multiply(const NiMatrix3& lhs, const NiMatrix3& rhs) {
    NiMatrix3 result;
    const __m128 first = _mm_load_ps(lhs.m_pEntry[0].m_pt);
    const __m128 second = _mm_load_ps(lhs.m_pEntry[1].m_pt);
    const __m128 xAxis = _mm_load_ps(rhs.m_pEntry[0].m_pt);
    const __m128 yAxis = _mm_load_ps(rhs.m_pEntry[1].m_pt);
    const __m128 zAxis = _mm_load_ps(rhs.m_pEntry[2].m_pt);
    _mm_store_ps(result.m_pEntry[0].m_pt, TransformRow(first, xAxis, yAxis, zAxis));
    _mm_store_ps(result.m_pEntry[1].m_pt, TransformRow(second, xAxis, yAxis, zAxis));
    const __m128 third = _mm_load_ps(lhs.m_pEntry[2].m_pt);
    _mm_store_ps(result.m_pEntry[2].m_pt, TransformRow(third, xAxis, yAxis, zAxis));
    return result;
}

// src: PC_PDB_2019 0x14033fa30
TESObjectREFR* FindTransitionCellDeltaTransform(NiTransform& arOutDelta,
                                                const TESObjectREFR& arLinkedDoor) {
    DoorTeleportData* teleport = FUN_14047fc20(&arLinkedDoor);
    TESObjectCELL* cell = teleport ? teleport->pTransitionCell : 0;
    TESObjectREFR* door = 0;
    if (cell) {
        TESObject* object = reinterpret_cast<TESObject*>(arLinkedDoor.data.pObjectReference);
        door = cell->GetFirstRefr(object, true);
        if (door) {
            arOutDelta.m_Translate = arLinkedDoor.data.Location - door->data.Location;
            NiMatrix3 rotparent, rotinv, rot;
            FUN_140408790(door, rotparent);
            rotparent.Inverse(rotinv);
            FUN_140408790(&arLinkedDoor, rot);
            arOutDelta.m_Rotate = Multiply(rot, rotinv);
            arOutDelta.m_fScale = FUN_1403f8540(&arLinkedDoor) * (1.0f / FUN_1403f8540(door));
        }
    }
    return door;
}
}
}   // namespace f4m_14033fa30
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
