// src/f4staging/f4blk_1401f0000_f_f2_mnipoint3a-nipoint3ops-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include <math.h>

// @f4 0x1401ff910
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_1401ff910 {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

struct AxisValue
{
    __m128 data;
    AxisValue(__m128 v) : data(v) {}
    operator __m128() const { return data; }
    AxisValue operator+(AxisValue v) const { return _mm_add_ps(data, v.data); }
    AxisValue operator*(AxisValue v) const { return _mm_mul_ps(data, v.data); }
    template <int lane> AxisValue splat() const
    {
        return _mm_shuffle_ps(data, data, _MM_SHUFFLE(lane, lane, lane, lane));
    }
};

static inline NiMatrix3 product(const NiMatrix3& left, const NiMatrix3& right)
{
    NiMatrix3 result;
    const AxisValue xAxis = _mm_load_ps(left.m_pEntry[0].m_pt);
    const __m128 yAxis = _mm_load_ps(left.m_pEntry[1].m_pt);
    const AxisValue zAxis = _mm_load_ps(left.m_pEntry[2].m_pt);
    const AxisValue first = _mm_load_ps(right.m_pEntry[0].m_pt);
    const AxisValue second = _mm_load_ps(right.m_pEntry[1].m_pt);
    const AxisValue& firstX = first.splat<0>();
    const AxisValue& firstY = first.splat<1>();
    const AxisValue col0 = (firstY * yAxis + firstX * xAxis) + first.splat<2>() * zAxis;
    _mm_store_ps(result.m_pEntry[0].m_pt, col0);

    const AxisValue& secondX = second.splat<0>();
    const AxisValue& secondY = second.splat<1>();
    const AxisValue& secondYProduct = secondY * yAxis;
    const AxisValue& secondZ = second.splat<2>();
    const AxisValue col1 = (secondYProduct + secondX * xAxis) + secondZ * zAxis;
    _mm_store_ps(result.m_pEntry[1].m_pt, col1);

    const AxisValue third = _mm_load_ps(right.m_pEntry[2].m_pt);
    const AxisValue col2 = (third.splat<1>() * yAxis + third.splat<0>() * xAxis) + third.splat<2>() * zAxis;
    _mm_store_ps(result.m_pEntry[2].m_pt, col2);

    return result;
}

class NiQuaternion
{
  public:
    float w, x, y, z;
    void ToRotation(NiMatrix3& rot) const;
};

class NiAVObject
{
  public:
    char objectAndLocalTransform[0x70];
    NiTransform world;
};

// Get3D occupies slot 140 on the reference's primary virtual table.
struct ReferenceTable
{
    void (*other[140])();
    NiAVObject* (*Get3D)(const TESObjectREFR*);
};

class bhkWorld;
struct SnapPoint
{
    char objectHeader[0x10];
    BSFixedString name;
    NiQuaternion rotation;
    NiPoint3 position;
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

extern bool FUN_1401fec90(class BSFixedString const* apParentName, class BSFixedString const* apChildName);
extern class TESObjectREFR* FUN_1401ff360(class TESObjectREFR const& arRefr,
                                          class NiPoint3 const& arConnectPointWS,
                                          class bhkWorld const& arPhysicsWorld, float aRadius);

extern const float DAT_1458df654;
extern const float DAT_142c4b198;
extern const float DAT_142c4b1b4;

struct lambda_251b328ca0810e9aa5057e781d3511e9
{
    TESObjectREFR* refr;
    TESObjectREFR* const* pSourceRefr;
    SnapPoint* const* pSourceSnap;
    bool* pConnected;
    SnapPoint* const* pItemSnap;
    int* pNameMatches;
    const NiMatrix3* pItemRot;
    const NiPoint3* pItemEuler;
    bool* pResult;
    const float* pMaxDistSq;
    bhkWorld* const* ppWorld;
    int* pRejectedMatches;
    // The argument holds one pointer, read through the incoming reference.
    BSContainer::ForEachResult operator()(SnapPoint* const& arspTargetSnapPoint) const;
};

// src: PC_PDB_2019 0x1401ff910
BSContainer::ForEachResult lambda_251b328ca0810e9aa5057e781d3511e9::operator()(
    SnapPoint* const& arspTargetSnapPoint) const
{
    if (refr == *pSourceRefr && arspTargetSnapPoint == *pSourceSnap)
    {
        *pConnected = true;
    }
    else if (FUN_1401fec90(&(*pItemSnap)->name, &arspTargetSnapPoint->name))
    {
        ++*pNameMatches;
        const SnapPoint* item = *pItemSnap;
        const NiPoint3& targetPoint = arspTargetSnapPoint->position;
        NiPoint3 diff = item->position - targetPoint;
        const ReferenceTable* table = *reinterpret_cast<const ReferenceTable* const*>(refr);
        const NiTransform& world = table->Get3D(refr)->world;
        __declspec(align(16)) NiPoint3A translate;
        translate.x = world.m_Translate.x;
        translate.y = world.m_Translate.y;
        translate.z = world.m_Translate.z;
        const float py = targetPoint.y, px = targetPoint.x, pz = targetPoint.z;
        __declspec(align(16)) NiPoint3A rotated;
        rotated.x = px * world.m_Rotate.m_pEntry[0].m_pt[0] + py * world.m_Rotate.m_pEntry[1].m_pt[0] +
                    pz * world.m_Rotate.m_pEntry[2].m_pt[0];
        rotated.y = px * world.m_Rotate.m_pEntry[0].m_pt[1] + py * world.m_Rotate.m_pEntry[1].m_pt[1] +
                    pz * world.m_Rotate.m_pEntry[2].m_pt[1];
        rotated.z = px * world.m_Rotate.m_pEntry[0].m_pt[2] + py * world.m_Rotate.m_pEntry[1].m_pt[2] +
                    pz * world.m_Rotate.m_pEntry[2].m_pt[2];
        translate += NiPoint3A(_mm_mul_ps(_mm_set1_ps(world.m_fScale), _mm_load_ps(&rotated.x)));
        __m128 ws = _mm_load_ps(&translate.x);
        NiPoint3 targetPointWS;
        targetPointWS.x = _mm_cvtss_f32(ws);
        targetPointWS.y = _mm_cvtss_f32(_mm_shuffle_ps(ws, ws, 0x55));
        targetPointWS.z = _mm_cvtss_f32(_mm_shuffle_ps(ws, ws, 0xaa));
        NiMatrix3 targetPointRotLS;
        arspTargetSnapPoint->rotation.ToRotation(targetPointRotLS);
        {
            NiMatrix3 targetPointRotateWS;
            const AxisValue first = _mm_load_ps(targetPointRotLS.m_pEntry[0].m_pt);
            const AxisValue xAxis = _mm_load_ps(pItemRot->m_pEntry[0].m_pt);
            const AxisValue yAxis = _mm_load_ps(pItemRot->m_pEntry[1].m_pt);
            const AxisValue zAxis = _mm_load_ps(pItemRot->m_pEntry[2].m_pt);
            const AxisValue second = _mm_load_ps(targetPointRotLS.m_pEntry[1].m_pt);
            const AxisValue& firstY = first.splat<1>();
            const AxisValue& firstX = first.splat<0>();
            const AxisValue& firstZ = first.splat<2>();
            const AxisValue col0 = (firstX * xAxis + firstY * yAxis) + firstZ * zAxis;
            _mm_store_ps(targetPointRotateWS.m_pEntry[0].m_pt, col0);

            const AxisValue third = _mm_load_ps(targetPointRotLS.m_pEntry[2].m_pt);
            const AxisValue col1 = (second.splat<0>() * xAxis + second.splat<1>() * yAxis) + second.splat<2>() * zAxis;
            _mm_store_ps(targetPointRotateWS.m_pEntry[1].m_pt, col1);

            const AxisValue& thirdY = third.splat<1>();
            const AxisValue& thirdX = third.splat<0>();
            const AxisValue& thirdZ = third.splat<2>();
            const AxisValue col2 = (thirdX * xAxis + thirdY * yAxis) + thirdZ * zAxis;
            _mm_store_ps(targetPointRotateWS.m_pEntry[2].m_pt, col2);

            _mm_store_ps(targetPointRotLS.m_pEntry[0].m_pt, _mm_load_ps(targetPointRotateWS.m_pEntry[0].m_pt));
            _mm_store_ps(targetPointRotLS.m_pEntry[1].m_pt, _mm_load_ps(targetPointRotateWS.m_pEntry[1].m_pt));
            _mm_store_ps(targetPointRotLS.m_pEntry[2].m_pt, _mm_load_ps(targetPointRotateWS.m_pEntry[2].m_pt));
        }
        NiMatrix3 itemRotInv;
        targetPointRotLS.Inverse(itemRotInv);
        NiMatrix3 diffRot;
        diffRot = product(itemRotInv, *pItemRot);
        NiPoint3 eulerDiff;
        diffRot.ToEulerAnglesZXY(eulerDiff.z, eulerDiff.x, eulerDiff.y);
        *pResult = diff.Dot(diff) <= *pMaxDistSq &&
                   fabsf(eulerDiff.z - DAT_1458df654 - pItemEuler->z) < DAT_142c4b198 &&
                   !FUN_1401ff360(*refr, targetPointWS, **ppWorld, DAT_142c4b1b4);
        if (!*pResult)
            ++*pRejectedMatches;
    }
    return *pResult ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_1401ff910
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
