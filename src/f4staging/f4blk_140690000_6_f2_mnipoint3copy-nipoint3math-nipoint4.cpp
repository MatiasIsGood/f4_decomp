// src/f4staging/f4blk_140690000_6_f2_mnipoint3copy-nipoint3math-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "NiTransform.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x1406968e0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_1406968e0 {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern const __m128 DAT_142c48f50;

static inline __m128 Vector(const NiPoint4 &p) { return _mm_load_ps(p.m_pt); }
static inline void TransposeRotation(NiMatrix3 &result, const NiMatrix3 &m) {
  __m128 a = Vector(m.m_pEntry[0]), b = Vector(m.m_pEntry[1]), c = Vector(m.m_pEntry[2]);
  __m128 ab = _mm_shuffle_ps(a, b, 0x44), cd = _mm_shuffle_ps(c, DAT_142c48f50, 0x44);
  __m128 abHigh = _mm_shuffle_ps(a, b, 0xee), cdHigh = _mm_shuffle_ps(c, DAT_142c48f50, 0xee);
  _mm_store_ps(result.m_pEntry[0].m_pt, _mm_shuffle_ps(ab, cd, 0x88));
  _mm_store_ps(result.m_pEntry[1].m_pt, _mm_shuffle_ps(ab, cd, 0xdd));
  _mm_store_ps(result.m_pEntry[2].m_pt, _mm_shuffle_ps(abHigh, cdHigh, 0x88));
}

struct AxisValue {
  __m128 data;
  AxisValue(__m128 v) : data(v) {}
  operator __m128() const { return data; }
  AxisValue operator+(AxisValue v) const { return _mm_add_ps(data, v.data); }
  AxisValue operator*(AxisValue v) const { return _mm_mul_ps(data, v.data); }
  template <int lane> AxisValue splat() const {
    return _mm_shuffle_ps(data, data, _MM_SHUFFLE(lane, lane, lane, lane));
  }
};

static inline NiMatrix3 Multiply(const NiMatrix3 &rotation, const NiMatrix3 &orientation) {
  NiMatrix3 product;
  AxisValue xAxis(Vector(rotation.m_pEntry[0]));
  AxisValue yAxis(Vector(rotation.m_pEntry[1]));
  AxisValue zAxis(Vector(rotation.m_pEntry[2]));
  AxisValue first(Vector(orientation.m_pEntry[0]));
  AxisValue second(Vector(orientation.m_pEntry[1]));
  AxisValue xTerm = first.splat<0>() * xAxis;
  _mm_store_ps(product.m_pEntry[0].m_pt, (first.splat<1>() * yAxis + xTerm) + first.splat<2>() * zAxis);
  _mm_store_ps(product.m_pEntry[1].m_pt,
               (second.splat<1>() * yAxis + second.splat<0>() * xAxis) + second.splat<2>() * zAxis);
  AxisValue third(Vector(orientation.m_pEntry[2]));
  _mm_store_ps(product.m_pEntry[2].m_pt,
               (third.splat<1>() * yAxis + third.splat<0>() * xAxis) + third.splat<2>() * zAxis);
  return product;
}
static inline void CopyRotation(NiMatrix3 &dest, const NiMatrix3 &product) {
  for (unsigned i = 0; i < 3; ++i)
    dest.m_pEntry[i] = product.m_pEntry[i];
}

class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  NiQuaternion() {}
  // Each axis-angle construction takes an angle and a point by reference.
  NiQuaternion(float, const NiPoint3 &);
  void Slerp(float, const NiQuaternion &, const NiQuaternion &);
  void ToRotation(NiMatrix3 &) const;
};

struct OBJ_TREE {
  float fTrunkFlexibility, fBranchFlexibility, fTrunkAmplitude, fFrontAmplitude, fBackAmplitude,
      fSideAmplitude, fFrontFrequency, fBackFrequency, fSideFrequency;
};
struct BoneData {
  NiMatrix3 kLocalBoneRotation;
  NiPoint3 kWorldBoneDir;
  unsigned uiParentWorldBoneRotationIndex;
};
class NiAVObject {
public:
  char netAndParent[0x30];
  NiTransform m_kLocal, m_kWorld;
};
class BSTreeNode : public NiAVObject {
public:
  char worldAndFade[0x108];
  float fCurrentShaderLODLevel;
  char leafState[0x10];
  float fRunningTime;
  char leafAnimation[0x14];
  unsigned uiBranchAnimationRangeStart, uiNumBranchesToAnimate;
  BSTArray<NiAVObject *, BSTArrayHeapAllocator> kTrunkBones, kBranchBones;
};

enum etWindType { BranchNoise = 2 };
extern float GetWindNoise(float, etWindType);
extern NiPoint3 DAT_145a012f8;
extern NiPoint3 DAT_145a01308;
extern unsigned DAT_145a01314;
extern float DAT_143734314;
extern float DAT_145c09830[];

static inline NiPoint3 RotateTangent(const NiMatrix3& parent, const NiPoint3& tangent) {
  NiPoint3 result;
  const float xFromY = parent.m_pEntry[1].v.x * tangent.y;
  const float zFromX = parent.m_pEntry[0].v.z * tangent.x;
  result.x = parent.m_pEntry[0].v.x * tangent.x + xFromY + parent.m_pEntry[2].v.x * tangent.z;
  result.y = parent.m_pEntry[0].v.y * tangent.x + parent.m_pEntry[1].v.y * tangent.y + parent.m_pEntry[2].v.y * tangent.z;
  result.z = zFromX + parent.m_pEntry[1].v.z * tangent.y + parent.m_pEntry[2].v.z * tangent.z;
  return result;
}
// src: PC_PDB_2019 0x1406968e0
void UpdateBranchAnimations_Impl(BSTreeNode *apTreeNode, const OBJ_TREE &arData, const BoneData *apBones,
                                 const NiMatrix3 *apParentRots, float afWindStrength) {
  const unsigned total = apTreeNode->kBranchBones.size;
  unsigned count = apTreeNode->uiNumBranchesToAnimate;
  if (total == count) {
    float blend = (1.0f - apTreeNode->fCurrentShaderLODLevel - 0.85f) * 10.000004f;
    if (blend > 1.0f)
      blend = 1.0f;
    else if (blend < 0.0f)
      blend = 0.0f;
    count = static_cast<unsigned>(count * blend);
  }
  if (!count)
    return;
  const unsigned start = apTreeNode->uiBranchAnimationRangeStart;
  const unsigned end = total < start + count ? total : start + count;
  NiMatrix3 inverse;
  TransposeRotation(inverse, apTreeNode->m_kWorld.m_Rotate);
  const NiPoint3 wind = inverse * DAT_145a012f8;
  NiPoint3 tangent;
  tangent.x = -wind.y;
  tangent.y = wind.x;
  tangent.z = 0;
  float phase = static_cast<float>(start);
  for (unsigned i = start; i < end; ++i, ++phase) {
    const BoneData &bone = apBones[i];
    const NiMatrix3 &parent = apParentRots[bone.uiParentWorldBoneRotationIndex];
    if (!(DAT_145a01314 & 1)) {
      DAT_145a01314 |= 1;
      DAT_145a01308.x = 0;
      DAT_145a01308.y = 0;
      DAT_145a01308.z = 1;
    }
    NiPoint3 trunkAxis;
    trunkAxis = parent * DAT_145a01308;
    NiPoint3 offset = bone.kWorldBoneDir;
    offset.z = 0;
    offset.Unitize();
    NiPoint3 branchWindTangent;
    branchWindTangent = RotateTangent(parent, tangent);
    const float alignment = offset.Dot(wind);
    const float back = arData.fBackAmplitude;
    const float front = arData.fFrontAmplitude;
    float amplitude;
    if (back == front) amplitude = back;
    else {
      float t = (1.0f - (alignment + 1.0f) * 0.5f - back) / (front - back);
      t = t > 0.0f ? (t < 1.0f ? t : 1.0f) : 0.0f;
      float value = front > t ? front : t;
      amplitude = back < value ? back : value;
    }
    const float speed = alignment > 0 ? arData.fFrontFrequency : arData.fBackFrequency;
    const float fSideAmplitude = arData.fSideAmplitude;
    const float time =
        (apTreeNode->fRunningTime + DAT_145c09830[static_cast<int>((512.0f / DAT_143734314) * phase) & 511]) *
        afWindStrength;
    const float side = GetWindNoise(time * arData.fSideFrequency, BranchNoise);
    const float bend = GetWindNoise(time * speed, BranchNoise);
    NiQuaternion quatFrontAndBack(bend * amplitude, branchWindTangent);
    NiQuaternion quatSide(side * fSideAmplitude, trunkAxis);
    NiQuaternion finalQuat;
    finalQuat.Slerp(fabsf(alignment), quatSide, quatFrontAndBack);
    NiMatrix3 rMatrix;
    finalQuat.ToRotation(rMatrix);
    const NiMatrix3 rotation = rMatrix;
    const NiMatrix3 result = Multiply(rotation, bone.kLocalBoneRotation);
    CopyRotation(static_cast<NiAVObject **>(apTreeNode->kBranchBones.data)[i]->m_kLocal.m_Rotate, result);
  }
}
}   // namespace f4m_1406968e0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
