// src/f4staging/f4blk_140330000_f_o2_mnipoint3a-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "Actor.h"

// @f4 0x14033fce0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14033fce0 {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class TESWorldSpace;
extern const float DAT_142c48d60;

static inline void SetRow(NiPoint4& dst, float x, float y, float z, float w)
{
    dst.v.x = x;
    dst.v.y = y;
    dst.v.z = z;
    dst.v.w = w;
}
static inline void CopyRow(NiPoint4& dst, const NiPoint4& src)
{
    SetRow(dst, src.v.x, src.v.y, src.v.z, src.v.w);
}

struct PackedRow
{
    __m128 lanes;
    PackedRow(__m128 v) : lanes(v) {}
    PackedRow operator*(PackedRow v) const { return _mm_mul_ps(lanes, v.lanes); }
    PackedRow operator+(PackedRow rhs) const { return _mm_add_ps(lanes, rhs.lanes); }
    template <int N> PackedRow splat() const { return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N)); }
};

class NiUpdateData
{
  public:
    float fTime;
    void* pCamera;
    unsigned int uiFlags, uiRenderObjects, uiFadeNodeDepth;
    NiUpdateData() : fTime(0.0f), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
};

class NiAVObject
{
  public:
    unsigned char objectState[0x30];
    NiTransform m_kLocal; // 0x30
};

// TESObjectREFR and Actor virtual slots used here; the shared headers omit the virtual table past TESForm.
struct RefMethods
{
    void* slots0to131[132];
    bool (*DetachHavok)(TESObjectREFR*, NiAVObject*); // slot 0x84 (+0x420)
    void* slots133to139[7];
    NiAVObject* (*Get3D)(const TESObjectREFR*); // slot 0x8c (+0x460)
    void* slots141to201[61];
    void (*SetPosition)(Actor*, const NiPoint3&, bool); // slot 0xca (+0x650), Actor
};
static inline const RefMethods& Methods(const TESObjectREFR* apRef)
{
    return **reinterpret_cast<const RefMethods* const*>(apRef);
}

extern void FUN_140408850(const TESObjectREFR* self,
                          NiTransform& arOutTransform);        // TESObjectREFR::GetTransform
extern void FUN_140da8ba0(Actor* self, const NiPoint3& arRot); // Actor::SetRotation
extern bool FUN_140d8a160(const Actor* self);                  // Actor::ShouldBeRagdolled
extern void FUN_14040c060(TESObjectREFR* self,
                          const NiPoint3& arPoint); // TESObjectREFR::SetLocationOnReference
extern void FUN_14040bd70(TESObjectREFR* self, const NiPoint3& arPoint); // TESObjectREFR::SetAngleOnReference
extern NiMatrix3& FUN_140408790(const TESObjectREFR* self, NiMatrix3& arRot); // TESObjectREFR::GetOrientation
extern void FUN_141d81150(NiAVObject* apObject, bool);             // bhkNPCollisionObject::ResetSim
extern void FUN_141ba3be0(NiAVObject* self, NiUpdateData& arData); // NiAVObject::Update
extern TESWorldSpace* FUN_14040f290(const TESObjectREFR* self);    // TESObjectREFR::GetWorldSpace
extern void FUN_14040d170(TESObjectREFR* apRef, TESObjectCELL* apInterior,
                          TESWorldSpace* apWorld); // TESObjectREFR::MoveRefToNewSpace
// TESObjectREFR::GetParentCell, the engine's inline accessor (the shared header carries no methods)
static inline TESObjectCELL* GetParentCell(const TESObjectREFR& arRef)
{
    return arRef.pParentCell;
}
static inline void StoreRotation(NiMatrix3& rot, const NiPoint4 (&product)[3])
{
    _mm_store_ps(rot.m_pEntry[2].m_pt, _mm_load_ps(product[2].m_pt));
    _mm_store_ps(rot.m_pEntry[1].m_pt, _mm_load_ps(product[1].m_pt));
    _mm_store_ps(rot.m_pEntry[0].m_pt, _mm_load_ps(product[0].m_pt));
}
// src: PC_PDB_2019 0x14033fce0
void MoveRefToLinkedCell(const NiMatrix3& arDeltaRot, TESObjectREFR& arHereDoor, TESObjectREFR& arThereDoor,
                         TESObjectREFR& arMoveRef)
{
    NiTransform reftrans;
    reftrans.m_fScale = DAT_142c48d60;
    FUN_140408850(&arMoveRef, reftrans);
    // Only the first three lanes contribute to the rotated displacement.
    NiPoint4 delta;
    delta.v.x = reftrans.m_Translate.x - arHereDoor.data.Location.x;
    delta.v.y = reftrans.m_Translate.y - arHereDoor.data.Location.y;
    delta.v.z = reftrans.m_Translate.z - arHereDoor.data.Location.z;
    PackedRow basisY = _mm_load_ps(arDeltaRot.m_pEntry[1].m_pt);
    PackedRow basisX = _mm_load_ps(arDeltaRot.m_pEntry[0].m_pt);
    PackedRow basisZ = _mm_load_ps(arDeltaRot.m_pEntry[2].m_pt);
    PackedRow row = _mm_load_ps(delta.m_pt);
    PackedRow rowWeightX = row.splat<0>();
    PackedRow rowWeightY = row.splat<1>();
    PackedRow rowWeightZ = row.splat<2>();
    NiPoint4 offset;
    _mm_store_ps(offset.m_pt, (basisY * rowWeightY + basisX * rowWeightX + basisZ * rowWeightZ).lanes);
    NiPoint3A translated = _mm_add_ps(_mm_load_ps(&arThereDoor.data.Location.x), _mm_load_ps(offset.m_pt));
    NiPoint3 newpos = translated;
    NiPoint4 product[3];

    PackedRow input0 = _mm_load_ps(reftrans.m_Rotate.m_pEntry[0].m_pt);
    PackedRow y0 = input0.splat<1>() * basisY;
    __m128 result0 = (y0 + input0.splat<0>() * basisX + input0.splat<2>() * basisZ).lanes;
    _mm_store_ps(product[0].m_pt, result0);
    PackedRow input1 = _mm_load_ps(reftrans.m_Rotate.m_pEntry[1].m_pt);
    PackedRow y1 = input1.splat<1>() * basisY;
    __m128 result1 = (y1 + input1.splat<0>() * basisX + input1.splat<2>() * basisZ).lanes;
    _mm_store_ps(product[1].m_pt, result1);
    PackedRow input2 = _mm_load_ps(reftrans.m_Rotate.m_pEntry[2].m_pt);
    NiPoint4 weightX;
    _mm_store_ps(weightX.m_pt, input2.splat<0>().lanes);
    PackedRow partX = PackedRow(_mm_load_ps(weightX.m_pt)) * basisX;
    PackedRow partY = input2.splat<1>() * basisY;
    __m128 result2 = _mm_add_ps(_mm_add_ps(partY.lanes, partX.lanes), (input2.splat<2>() * basisZ).lanes);
    _mm_store_ps(product[2].m_pt, result2);
    NiMatrix3 rot;
    StoreRotation(rot, product);
    NiPoint3 newrot;
    rot.ToEulerAnglesXYZ(newrot.x, newrot.y, newrot.z);

    NiAVObject* p3D = Methods(&arMoveRef).Get3D(&arMoveRef);
    bool b3D = p3D != 0;
    Actor* pActor = arMoveRef.cFormType == 0x41 ? static_cast<Actor*>(&arMoveRef) : 0; // 0x41: FORM_TYPE_ACHR
    bool bUpdate3D = true;
    if (pActor)
    {
        Methods(pActor).SetPosition(pActor, newpos, true);
        FUN_140da8ba0(pActor, newrot);
        Methods(pActor).DetachHavok(pActor, 0);
        bUpdate3D = FUN_140d8a160(pActor);
    }
    else
    {
        FUN_14040c060(&arMoveRef, newpos);
        FUN_14040bd70(&arMoveRef, newrot);
    }
    if (bUpdate3D && b3D)
    {
        p3D->m_kLocal.m_Translate = newpos;
        const NiMatrix3& orientation = FUN_140408790(&arMoveRef, rot);
        for (int i = 0; i < 3; ++i)
            CopyRow(p3D->m_kLocal.m_Rotate.m_pEntry[i], orientation.m_pEntry[i]);
        FUN_141d81150(p3D, true);
        NiUpdateData update;
        FUN_141ba3be0(p3D, update);
    }
    FUN_14040d170(&arMoveRef, GetParentCell(arThereDoor), FUN_14040f290(&arThereDoor));
}
}   // namespace f4m_14033fce0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
