// src/f4staging/f4blk_140bd0000_e_f2_mnipoint3a-nipoint3copy-nipoint3math.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "Setting.h"
#include "BSTArray_inst.h"
#include "NiPoint4.h"
#include "NiPointer.h"

// @f4 0x140bde7b0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
namespace f4m_140bde7b0 {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

namespace VATSMenuPrivate
{
class VatsMenuObj
{
  public:
    unsigned char menuState[0x120];
    unsigned char Camera[0xc0];
    unsigned char SavedCameraState[0x40];
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> TargetsA;

    TESObjectREFR* GetTarget(unsigned index) const
    {
        return static_cast<const NiPointer<TESObjectREFR>*>(TargetsA.data)[index];
    }
};

struct lambda_3cc52c5bc63062d21b6b33555d838b96
{
    int operator()(unsigned auiIndex1, unsigned auiIndex2) const;
    VatsMenuObj* pThis;
    NiPoint3* pcamPos;
    NiPoint3* pcamVec;
};
}

extern SettingT<INISettingCollection> fVATSInitialTargetAngleWeight;
extern Actor* DAT_145aa4388;
extern bool FUN_140d91080(Actor* self, Actor* apActor);

static inline __m128 cameraPosition(const NiPoint3& point)
{
    // The fourth lane is padding in an aligned position.
    NiPoint4 pos;
    pos.v.x = point.x;
    pos.v.y = point.y;
    pos.v.z = point.z;
    return _mm_load_ps(pos.m_pt);
}

static inline Actor* asActor(TESObjectREFR* ref)
{
    return ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
}

static inline float viewAngle(float cosine)
{
    if (cosine > -1.0f)
        return cosine < 1.0f ? acosf(cosine) : 0.0f;
    return 3.14159265358979323846f;
}

// src: PC_PDB_2019 0x140bde7b0
int VATSMenuPrivate::lambda_3cc52c5bc63062d21b6b33555d838b96::operator()(unsigned auiIndex1,
                                                                         unsigned auiIndex2) const
{
    Actor* a = asActor(pThis->GetTarget(auiIndex1));
    Actor* b = asActor(pThis->GetTarget(auiIndex2));
    int priorityA = a && !FUN_140d91080(a, DAT_145aa4388) ? 1 : 0;
    int priorityB = b && !FUN_140d91080(b, DAT_145aa4388) ? 1 : 0;
    int difference = priorityA - priorityB;
    if (!difference)
    {
        NiPoint3 deltaA = pThis->GetTarget(auiIndex1)->data.Location - NiPoint3A(cameraPosition(*pcamPos));
        const TESObjectREFR* targetB = pThis->GetTarget(auiIndex2);
        const NiPoint3& directionA = *pcamVec;
        const __m128 origin = cameraPosition(*pcamPos);
        // Location starts on a 16-byte boundary. The fourth lane is padding.
        const NiPoint4 posB = reinterpret_cast<const NiPoint4&>(targetB->data.Location);
        NiPoint3 deltaB = NiPoint3A(_mm_sub_ps(_mm_load_ps(posB.m_pt), origin));
        float forwardA = deltaA.Dot(directionA);
        float forwardB = deltaB.Dot(*pcamVec);
        if (forwardA < 0.0f && forwardB >= 0.0f)
            return 1;
        if (forwardB < 0.0f && forwardA >= 0.0f)
            return -1;

        float lengthA = deltaA.Length();
        float lengthB = deltaB.Length();
        float angleA = lengthA > 0.0f ? viewAngle(forwardA / lengthA) : 3.14159265358979323846f;
        float angleB = lengthB > 0.0f ? viewAngle(forwardB / lengthB) : 3.14159265358979323846f;
        float cost = (fVATSInitialTargetAngleWeight.Float() * angleA + 1.0f) * lengthA -
                     (fVATSInitialTargetAngleWeight.Float() * angleB + 1.0f) * lengthB;
        if (cost < 0.0f)
            return -1;
        return cost > 0.0f ? 1 : 0;
    }
    return difference;
}
}   // namespace f4m_140bde7b0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
