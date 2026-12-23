// src/f4staging/f4blk_140dc0000_d_o2_mnipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <string.h>
#include <xmmintrin.h>

// @f4 0x140dcd7d0
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_140dcd7d0 {
#define NIPOINT4_SPECIAL_MEMBERS

extern BSFixedString DAT_145ac67a8;  // FXPickEndNode prefix

class NiRTTI;
class NiNode;
class NiAVObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    BSFixedString m_kName;
    void* m_spControllers;
    void* m_pExtra;
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class NiNode : public NiAVObject {};

namespace BSContainer
{
    enum ForEachResult : int { kStop, kContinue };
}

struct PickEndClosure
{
    const NiPoint3* pTranslate;
    const NiMatrix3* pRotate;

    BSContainer::ForEachResult operator()(NiAVObject* apChild) const;
};

static inline NiMatrix3 MakeRotation(__m128 x, __m128 y, __m128 z)
{
    NiMatrix3 result;
    _mm_store_ps(result.m_pEntry[2].m_pt, z);
    _mm_store_ps(result.m_pEntry[1].m_pt, y);
    _mm_store_ps(result.m_pEntry[0].m_pt, x);
    return result;
}

static inline NiMatrix3 InverseRotation(const NiMatrix3& rotation)
{
    NiMatrix3 inverse;
    if (!rotation.Inverse(inverse)) {
        NiMatrix3 zero;
        _mm_store_ps(zero.m_pEntry[0].m_pt, _mm_setzero_ps());
        _mm_store_ps(zero.m_pEntry[1].m_pt, _mm_setzero_ps());
        _mm_store_ps(zero.m_pEntry[2].m_pt, _mm_setzero_ps());
        return zero;
    }
    return MakeRotation(_mm_load_ps(inverse.m_pEntry[0].m_pt),
                        _mm_load_ps(inverse.m_pEntry[1].m_pt),
                        _mm_load_ps(inverse.m_pEntry[2].m_pt));
}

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

static inline NiMatrix3 MultiplyRotation(const NiMatrix3& left, const NiMatrix3& right)
{
    NiMatrix3 product;
    AxisValue xAxis(_mm_load_ps(left.m_pEntry[0].m_pt));
    AxisValue yAxis(_mm_load_ps(left.m_pEntry[1].m_pt));
    AxisValue zAxis(_mm_load_ps(left.m_pEntry[2].m_pt));

    AxisValue first(_mm_load_ps(right.m_pEntry[0].m_pt));
    AxisValue second(_mm_load_ps(right.m_pEntry[1].m_pt));
    AxisValue firstX = first.splat<0>() * xAxis;
    _mm_store_ps(product.m_pEntry[0].m_pt,
                 firstX + first.splat<1>() * yAxis + first.splat<2>() * zAxis);

    AxisValue secondX = second.splat<0>() * xAxis;
    _mm_store_ps(product.m_pEntry[1].m_pt,
                 secondX + second.splat<1>() * yAxis + second.splat<2>() * zAxis);

    AxisValue third(_mm_load_ps(right.m_pEntry[2].m_pt));
    AxisValue thirdX = third.splat<0>() * xAxis;
    _mm_store_ps(product.m_pEntry[2].m_pt,
                 third.splat<1>() * yAxis + thirdX + third.splat<2>() * zAxis);
    return product;
}

// The closure holds the translation and rotation by reference.
// src: PC_PDB_2019 0x140dcd7d0
BSContainer::ForEachResult PickEndClosure::operator()(NiAVObject* apChild) const
{
    if (apChild->IsNode() && apChild->m_kName.QString()) {
        const char* pPrefix = DAT_145ac67a8.QString();
        const char* pName = apChild->m_kName.QString();
        if (_strnicmp(pName, pPrefix, DAT_145ac67a8.QLength()) == 0) {
            apChild->m_kLocal.m_Translate = *pTranslate;
            apChild->m_kLocal.m_Rotate =
                MultiplyRotation(InverseRotation(apChild->m_pkParent->m_kWorld.m_Rotate), *pRotate);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140dcd7d0
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
