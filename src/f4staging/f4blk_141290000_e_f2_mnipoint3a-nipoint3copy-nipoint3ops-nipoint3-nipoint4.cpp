// src/f4staging/f4blk_141290000_e_f2_mnipoint3a-nipoint3copy-nipoint3ops-nipoint3-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x14129e490
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_14129e490 {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

namespace DirectX {
// src: PC_PDB_2019 0x14018a1b0
// @f4-second-body 0x14018a1b0
void XMScalarSinCos(float* pSin, float* pCos, float Value) {
    const float pi = 3.141592654f;
    float turns = Value * 0.159154943f;
    int wholeTurns = static_cast<int>(Value >= 0.0f ? turns + 0.5f : turns - 0.5f);
    float y = Value - 6.283185307f * static_cast<float>(wholeTurns);
    float sign;
    if (y > 1.570796327f) {
        y = pi - y;
        sign = -1.0f;
    } else if (y < -1.570796327f) {
        y = -pi - y;
        sign = -1.0f;
    } else {
        sign = 1.0f;
    }
    float y2 = y * y;
    *pSin = (((((-2.3889859e-8f * y2 + 2.7525562e-6f) * y2 - 0.00019840874f)
            * y2 + 0.0083333310f) * y2 - 0.16666667f) * y2 + 1.0f) * y;
    *pCos = (((((-2.6051615e-7f * y2 + 2.4760495e-5f) * y2 - 0.0013888378f)
            * y2 + 0.041666638f) * y2 - 0.5f) * y2 + 1.0f) * sign;
}
}
extern const __m128 DAT_142c6ae70, DAT_142c5aec0;
extern float DAT_143808730, DAT_1438087d8, DAT_143808850, DAT_143808868, DAT_143808880;

class NiUpdateData {
public:
  float fTime;
  void *pCamera;
  unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
  NiUpdateData() : fTime(0.f), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
};
class NiAVObject {
public:
  char objectState[0x30];
  NiTransform m_kLocal;
};
extern void FUN_141ba3be0(NiAVObject *self, NiUpdateData &arData);
class NiNode : public NiAVObject {};
// The handle points to the resource entry. Only its node at offset 0x20 is read.
struct PickModel {
  char resourceData[0x20];
  NiPointer<NiNode> node;
};

static inline NiMatrix3 RotationY(float angle) {
  float sine, cosine;
  DirectX::XMScalarSinCos(&sine, &cosine, angle);
  __m128 forward = _mm_shuffle_ps(_mm_set_ss(sine), _mm_set_ss(cosine), _MM_SHUFFLE(3,0,3,0));
  __m128 right = _mm_mul_ps(_mm_shuffle_ps(forward, forward, _MM_SHUFFLE(3,0,1,2)), DAT_142c6ae70);
  NiMatrix3 rotation;
  _mm_store_ps(rotation.m_pEntry[0].m_pt, right);
  _mm_store_ps(rotation.m_pEntry[1].m_pt, DAT_142c5aec0);
  _mm_store_ps(rotation.m_pEntry[2].m_pt, forward);
  return rotation;
}

static __forceinline NiMatrix3 Product(const NiMatrix3 &orig, const NiMatrix3 &rotation) {
  NiMatrix3 product;
  __m128 axisX = _mm_load_ps(rotation.m_pEntry[0].m_pt);
  __m128 axisY = _mm_load_ps(rotation.m_pEntry[1].m_pt);
  __m128 axisZ = _mm_load_ps(rotation.m_pEntry[2].m_pt);
  __m128 row0 = _mm_load_ps(orig.m_pEntry[0].m_pt);
  __m128 row1 = _mm_load_ps(orig.m_pEntry[1].m_pt);
  // Q14: Keep the first weighted axis in a matrix row before accumulating.
  NiPoint4 x0;
  _mm_store_ps(x0.m_pt, _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0), axisX));
  __m128 y0 = _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0x55), axisY);
  __m128 z0 = _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0xaa), axisZ);
  __m128 xy0 = _mm_add_ps(_mm_load_ps(x0.m_pt), y0);
  __m128 result0 = _mm_add_ps(xy0, z0);
  _mm_store_ps(product.m_pEntry[0].m_pt, result0);
  __m128 x1 = _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0), axisX);
  __m128 y1 = _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0x55), axisY);
  __m128 z1 = _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0xaa), axisZ);
  __m128 xy1 = _mm_add_ps(x1, y1);
  __m128 result1 = _mm_add_ps(xy1, z1);
  _mm_store_ps(product.m_pEntry[1].m_pt, result1);
  __m128 row2 = _mm_load_ps(orig.m_pEntry[2].m_pt);
  __m128 x2 = _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0), axisX);
  __m128 y2 = _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0x55), axisY);
  __m128 xy2 = _mm_add_ps(x2, y2);
  __m128 z2 = _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0xaa), axisZ);
  __m128 result2 = _mm_add_ps(xy2, z2);
  _mm_store_ps(product.m_pEntry[2].m_pt, result2);
  return product;
}

class NiControllerManager;
class NiControllerSequence;

class LockpickingMenu {
protected:
  char menuBase[0xe0];
  NiMatrix3 OrigPickRotate;
  NiPoint3 OrigPickTranslate;
  NiControllerManager *pLockAnimManager;
  NiControllerSequence *pLockIntroAnim, *pLockRotateAnim;
  NiControllerManager *pPickAnimManager;
  NiControllerSequence *pPickIntroAnim, *pPickBendAnim, *pPickBreakAnim;
  NiControllerSequence *pCurrPickAnim, *pCurrLockAnim;
  // Both resource handles occupy one pointer slot.
  PickModel *hLockModel, *hPickModel;
  NiPointer<NiNode> spLockRoot;
  float fCurrPickAnimElapsedSecs, fCurrLockAnimElapsedSecs, fPickAngle, fLockAngle;
  void RotateLockpickModel(float afAngle);
};

// src: PC_PDB_2019 0x14129e490
void LockpickingMenu::RotateLockpickModel(float afAngle) {
  PickModel *model = hPickModel;
  if (!model || !model->node)
    return;
  NiUpdateData UpdateData;
  NiPoint3 delta = -OrigPickTranslate + NiPoint3(DAT_143808868, 0.f, DAT_143808880);
  NiMatrix3 rotation = RotationY(-(afAngle * DAT_143808730));
  float lockAngle = (DAT_1438087d8 - fLockAngle) * DAT_143808730;
  NiPoint3 direction;
  direction.x = cosf(lockAngle);
  direction.y = 0.f;
  direction.z = sinf(lockAngle);
  NiPoint3 scaled = DAT_143808850 * direction;
  __declspec(align(16)) NiPoint3A center;
  center.x = scaled.x;
  center.y = scaled.y;
  center.z = scaled.z;
  __declspec(align(16)) NiPoint3A translation(OrigPickTranslate + delta - rotation * delta);
  __m128 sum = _mm_add_ps(center, translation);
  model->node->m_kLocal.m_Translate = NiPoint3(sum.m128_f32[0], sum.m128_f32[1], sum.m128_f32[2]);
  NiMatrix3 product = Product(OrigPickRotate, rotation);
  __m128 row1 = _mm_load_ps(product.m_pEntry[1].m_pt);
  __m128 row2 = _mm_load_ps(product.m_pEntry[2].m_pt);
  NiMatrix3 &result = hPickModel->node->m_kLocal.m_Rotate;
  // Q14: Start the second row before finishing the first.
  result.m_pEntry[0].v.x = product.m_pEntry[0].v.x;
  _mm_store_ss(&result.m_pEntry[1].v.x, row1);
  result.m_pEntry[0].v.y = product.m_pEntry[0].v.y;
  result.m_pEntry[0].v.z = product.m_pEntry[0].v.z;
  result.m_pEntry[0].v.w = product.m_pEntry[0].v.w;
  _mm_store_ss(&result.m_pEntry[1].v.y, _mm_shuffle_ps(row1, row1, 0x55));
  _mm_store_ss(&result.m_pEntry[1].v.z, _mm_shuffle_ps(row1, row1, 0xaa));
  result.m_pEntry[1].v.w = row1.m128_f32[3];
  _mm_store_ss(&result.m_pEntry[2].v.x, row2);
  _mm_store_ss(&result.m_pEntry[2].v.y, _mm_shuffle_ps(row2, row2, 0x55));
  _mm_store_ss(&result.m_pEntry[2].v.z, _mm_shuffle_ps(row2, row2, 0xaa));
  result.m_pEntry[2].v.w = row2.m128_f32[3];
  FUN_141ba3be0(hPickModel->node, UpdateData);
}
}   // namespace f4m_14129e490
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
