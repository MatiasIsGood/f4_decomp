#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatOne DAT_142db9e80
#define hkSse_piOver2 DAT_142db9e30
#define hkSse_signMask DAT_142db9e00
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0
#include "hkPlanarPrelude.h"
#include "havok_base.h"

extern __declspec(align(16)) const hkInt32 DAT_142dcc4e0[4];
extern __declspec(align(16)) const hkInt32 DAT_142dcc4f0[4];
extern __declspec(align(16)) const hkInt32 DAT_142dcc500[4];
extern __declspec(align(16)) const hkInt32 DAT_142dcc510[4];
extern __declspec(align(16)) const hkInt32 DAT_142dcc520[4];
extern __declspec(align(16)) const hkInt32 DAT_142dcc530[4];

extern const hkReal DAT_142c48d60;
extern const hkReal DAT_142d055bc;
extern const hkReal DAT_142c4caf0;

static __forceinline hkFloat32 acosApprox(const hkFloat32 r) {
  __m128 xx = _mm_load_ss(&r);
  __m128 a = _mm_andnot_ps(*(__m128 *)hkMath::hkSse_signMask, xx);
  a = _mm_min_ps(*(__m128 *)hkMath::hkSse_floatOne, a);
  __m128 sign = _mm_and_ps(*(__m128 *)hkMath::hkSse_signMask, xx);
  __m128 lessLimit = _mm_cmplt_ps(a, *(__m128 *)DAT_142dcc4e0);
  __m128 zGT = _mm_mul_ps(*(__m128 *)hkMath::hkSse_floatHalf, _mm_sub_ps(*(__m128 *)hkMath::hkSse_floatOne, a));
  __m128 xGT = _mm_sqrt_ps(zGT);
  __m128 xLE = a;
  __m128 zLE = _mm_mul_ps(xLE, xLE);
  __m128 rangeMask = _mm_cmpgt_ps(a, *(__m128 *)hkMath::hkSse_floatHalf);
  __m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
  __m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));
  __m128 zz = _mm_mul_ps(*(__m128 *)DAT_142dcc4f0, z);
  zz = _mm_add_ps(*(__m128 *)DAT_142dcc500, zz);
  zz = _mm_mul_ps(zz, z);
  zz = _mm_add_ps(*(__m128 *)DAT_142dcc510, zz);
  zz = _mm_mul_ps(zz, z);
  zz = _mm_add_ps(*(__m128 *)DAT_142dcc520, zz);
  zz = _mm_mul_ps(zz, z);
  zz = _mm_add_ps(*(__m128 *)DAT_142dcc530, zz);
  zz = _mm_mul_ps(zz, z);
  zz = _mm_mul_ps(zz, x);
  zz = _mm_add_ps(zz, x);
  __m128 zzGT = _mm_add_ps(zz, zz);
  zzGT = _mm_sub_ps(*(__m128 *)hkMath::hkSse_piOver2, zzGT);
  zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));
  zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));
  zz = _mm_xor_ps(zz, sign);
  return _mm_cvtss_f32(_mm_sub_ps(*(__m128 *)hkMath::hkSse_piOver2, zz));
}

class hkaSkeleton;
class hkaPose {
public:
  enum BoneFlag { LOCAL_DIRTY = 1, MODEL_DIRTY = 2 };
  enum PropagateOrNot { DONT_PROPAGATE, PROPAGATE };
  const hkaSkeleton *m_skeleton;
  mutable hkArray<hkQsTransformf> m_localPose, m_modelPose;
  mutable hkArray<unsigned> m_boneFlags;
  const hkQsTransformf &getBoneModelSpace(int bone) const {
    return !(m_boneFlags[bone] & MODEL_DIRTY) ? m_modelPose[bone] : calculateBoneModelSpace(bone);
  }
  hkQsTransformf &accessBoneModelSpace(int boneIdx, PropagateOrNot propagateOrNot);

private:
  const hkQsTransformf &calculateBoneModelSpace(int bone) const;
};

class hkbHandIkDriverInfo : public hkReferencedObject {
public:
  struct Hand {
    hkVector4f m_elbowAxisLS;
    hkVector4f m_backHandNormalLS;
    hkVector4f m_handOffsetLS;
    hkQuaternionf m_handOrienationOffsetLS;
    hkReal m_maxElbowAngleDegrees;
    hkReal m_minElbowAngleDegrees;
    hkInt16 m_shoulderIndex;
    hkInt16 m_shoulderSiblingIndex;
    hkInt16 m_elbowIndex;
    hkInt16 m_elbowSiblingIndex;
    hkInt16 m_wristIndex;
    hkBool m_enforceEndPosition;
    hkBool m_enforceEndRotation;
    hkStringPtr m_localFrameName;
  };
  hkArray<Hand> m_hands;
};

class hkbHandIkDriver {
private:
  void orientHand(int handIndex, hkReal fractionToRotate, const hkVector4f &desiredUpMS,
                  const hkQsTransformf &worldFromModel, const hkbHandIkDriverInfo &info, hkaPose &poseInOut);
};

// src: PC_PDB_2019 0x14187c220
void hkbHandIkDriver::orientHand(int handIndex, hkReal fractionToRotate, const hkVector4f &desiredUpMS,
                                 const hkQsTransformf &worldFromModel, const hkbHandIkDriverInfo &info,
                                 hkaPose &poseInOut) {
  const hkbHandIkDriverInfo::Hand &hand = info.m_hands[handIndex];
  const int wristIndex = hand.m_wristIndex;
  const hkQuaternionf wristRotation = poseInOut.getBoneModelSpace(wristIndex).m_rotation;
  hkVector4f backHandNormalMS;
  backHandNormalMS.setRotatedDir(wristRotation, hand.m_backHandNormalLS);
  const hkReal dot = desiredUpMS.dot<3>(backHandNormalMS).getReal();
  hkQuaternionf rotation;
  rotation.setIdentity();
  if (!(dot - DAT_142c48d60 >= DAT_142d055bc)) {
    const hkReal angle = acosApprox(dot);
    hkVector4f axis;
    axis.setCross(backHandNormalMS, desiredUpMS);
    if (axis.length<3>().getReal() > DAT_142c4caf0) {
      axis.normalize<3>();
      rotation.setAxisAngle(axis, angle * fractionToRotate);
    }
  }
  hkQuaternionf newRotation;
  newRotation.setMul(rotation, wristRotation);
  newRotation.normalize();
  poseInOut.accessBoneModelSpace(wristIndex, hkaPose::PROPAGATE).m_rotation = newRotation;
}
