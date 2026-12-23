// src/f4staging/f4blk_140820000_d_f2_mnipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <xmmintrin.h>

// @f4 0x14082dd50
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_14082dd50 {
#define NIPOINT4_SPECIAL_MEMBERS

class NiTimeController : public NiRefObject {
  public:
    unsigned short m_uFlags;
    float m_fFrequency, m_fPhase, m_fLoKeyTime;
};

class NiCamera;
class NiUpdateData {
  public:
    float fTime;
    NiCamera *pCamera;
    unsigned Flags, RenderObjects, FadeNodeDepth;
    NiUpdateData(float t) : fTime(t), pCamera(0), Flags(1), RenderObjects(0), FadeNodeDepth(0) {}
};

class NiExtraDataContainer;
class NiNode;
class NiAVObject : public NiRefObject {
  public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer *pExtra;
    NiNode *m_pkParent;
    NiTransform m_kLocal;
    void Update(NiUpdateData &arData);
};

struct ShakeAnimation {
    char animationState[16];
    NiPointer<NiAVObject> node;
};

template<int lane> static inline __m128 splat(__m128 v) {
    return _mm_shuffle_ps(v, v, _MM_SHUFFLE(lane, lane, lane, lane));
}

static inline __m128 axis(const NiMatrix3 &matrix, unsigned int index) {
    return _mm_load_ps(matrix.m_pEntry[index].m_pt);
}

static inline __m128 transformColumn(const NiMatrix3 &matrix, __m128 v) {
    const __m128 x = _mm_mul_ps(splat<0>(v), axis(matrix, 0));
    const __m128 y = _mm_mul_ps(splat<1>(v), axis(matrix, 1));
    const __m128 z = _mm_mul_ps(splat<2>(v), axis(matrix, 2));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

static inline NiMatrix3 multiply(const NiMatrix3 &left, const NiMatrix3 &right) {
    NiMatrix3 result;
    const __m128 basisX = axis(right, 0);
    const __m128 basisY = axis(right, 1);
    const __m128 basisZ = axis(right, 2);
    const __m128 rotatedX = transformColumn(left, basisX);
    const __m128 rotatedY = transformColumn(left, basisY);
    _mm_store_ps(result.m_pEntry[0].m_pt, rotatedX);
    _mm_store_ps(result.m_pEntry[1].m_pt, rotatedY);
    const __m128 rotatedZ = transformColumn(left, basisZ);
    _mm_store_ps(result.m_pEntry[2].m_pt, rotatedZ);
    return result;
}

extern ShakeAnimation *DAT_145a589e0;
extern float DAT_145a589d0, DAT_145a589d4, DAT_145b5b6d0, DAT_14372c2d0;

// src: PC_PDB_2019 0x14082dd50
float GetCameraShake(float afTime, NiMatrix3 &apReturnShake) {
    NiAVObject *node = DAT_145a589e0->node;
    if (node)
        node->IncRefCount();
    float strength;
    if (node && DAT_145a589d0 != 0 && DAT_145a589d4 != 0 && node->m_spControllers) {
        NiUpdateData UpdateData1(node->m_spControllers->m_fLoKeyTime);
        node->Update(UpdateData1);
        NiMatrix3 startRot;
        const NiMatrix3 &rotation = node->m_kLocal.m_Rotate;
        _mm_store_ps(startRot.m_pEntry[0].m_pt, _mm_load_ps(rotation.m_pEntry[0].m_pt));
        _mm_store_ps(startRot.m_pEntry[1].m_pt, _mm_load_ps(rotation.m_pEntry[1].m_pt));
        _mm_store_ps(startRot.m_pEntry[2].m_pt, _mm_load_ps(rotation.m_pEntry[2].m_pt));
        NiUpdateData UpdateData2(afTime);
        node->Update(UpdateData2);
        NiMatrix3 inverse;
        if (!startRot.Inverse(inverse)) {
            _mm_store_ps(inverse.m_pEntry[0].m_pt, _mm_setzero_ps());
            _mm_store_ps(inverse.m_pEntry[1].m_pt, _mm_setzero_ps());
            _mm_store_ps(inverse.m_pEntry[2].m_pt, _mm_setzero_ps());
        }
        const NiMatrix3 delta = multiply(inverse, rotation);

        // Q14: Write both leading X components before finishing the first column.
        const __m128 col1 = axis(delta, 1);
        const __m128 col2 = axis(delta, 2);
        _mm_store_ss(&apReturnShake.m_pEntry[0].v.x, axis(delta, 0));
        apReturnShake.m_pEntry[1].v.x = delta.m_pEntry[1].v.x;
        _mm_store_ss(&apReturnShake.m_pEntry[0].v.y, _mm_shuffle_ps(axis(delta, 0), axis(delta, 0), 0x55));
        _mm_store_ss(&apReturnShake.m_pEntry[0].v.z, _mm_shuffle_ps(axis(delta, 0), axis(delta, 0), 0xaa));
        _mm_store_ss(&apReturnShake.m_pEntry[0].v.w, _mm_shuffle_ps(axis(delta, 0), axis(delta, 0), 0xff));
        apReturnShake.m_pEntry[1].v.y = delta.m_pEntry[1].v.y;
        _mm_store_ss(&apReturnShake.m_pEntry[1].v.z, _mm_shuffle_ps(col1, col1, 0xaa));
        _mm_store_ss(&apReturnShake.m_pEntry[1].v.w, _mm_shuffle_ps(col1, col1, 0xff));
        apReturnShake.m_pEntry[2].v.x = delta.m_pEntry[2].v.x;
        _mm_store_ss(&apReturnShake.m_pEntry[2].v.y, _mm_shuffle_ps(col2, col2, 0x55));
        _mm_store_ss(&apReturnShake.m_pEntry[2].v.z, _mm_shuffle_ps(col2, col2, 0xaa));
        _mm_store_ss(&apReturnShake.m_pEntry[2].v.w, _mm_shuffle_ps(col2, col2, 0xff));

        DAT_145a589d4 -= DAT_145b5b6d0;
        if (DAT_145a589d4 >= 0) {
            strength =
                DAT_145a589d4 < DAT_14372c2d0 ? DAT_145a589d4 * DAT_145a589d0 / DAT_14372c2d0 : DAT_145a589d0;
        } else {
            // Expiration and the missing animation case share the same reset.
            goto reset;
        }
    } else {
        if (DAT_145a589d4 != 0 || DAT_145a589d0 != 0) {
        reset:
            DAT_145a589d4 = 0;
            DAT_145a589d0 = 0;
        }
        strength = DAT_145a589d0;
    }
    if (node)
        node->DecRefCount();
    return strength;
}
}   // namespace f4m_14082dd50
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
