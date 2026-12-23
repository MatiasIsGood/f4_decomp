// src/f4staging/f4blk_141bc0000_e_o2_mnipoint3a-nipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include <xmmintrin.h>

// @f4 0x141bce1e0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_141bce1e0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

namespace DirectX {
struct __declspec(align(16)) XMVECTORI32 {
  union {
    int i[4];
    __m128 v;
  };
  operator __m128() const { return v; }
};
extern const XMVECTORI32 g_XMMask3;
extern const XMVECTORI32 g_XMMaskW;
} // namespace DirectX

struct PackedRotation {
  __m128 row[3];
  __m128 rotate(__m128 v) const {
    PackedRotation weighted;
    weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
    weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
    weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
    __m128 sum = _mm_add_ps(weighted.row[1], weighted.row[0]);
    return _mm_add_ps(sum, weighted.row[2]);
  }
};

struct AffineMatrix {
  PackedRotation rotation;
  __m128 origin;
};

static __forceinline AffineMatrix LoadTransform(const NiTransform &src) {
  AffineMatrix value;
  value.rotation.row[2] = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
  value.rotation.row[0] = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
  value.rotation.row[1] = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
  value.origin = _mm_load_ps(&src.m_Translate.x);
  return value;
}

static __forceinline void StoreTransform(NiTransform &dest, const AffineMatrix &src) {
  _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, src.rotation.row[0]);
  _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, src.rotation.row[1]);
  _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, src.rotation.row[2]);
  _mm_store_ps(&dest.m_Translate.x, src.origin);
}

static __forceinline void TransformCenter(const NiTransform &transform, const NiPoint3 &pt,
                                          NiPoint3 &dest) {
  __declspec(align(16)) NiPoint3A rotatedPoint;
  rotatedPoint.x = pt.x * transform.m_Rotate.m_pEntry[0].v.x +
                   pt.y * transform.m_Rotate.m_pEntry[1].v.x +
                   pt.z * transform.m_Rotate.m_pEntry[2].v.x;
  rotatedPoint.y = pt.x * transform.m_Rotate.m_pEntry[0].v.y +
                   pt.y * transform.m_Rotate.m_pEntry[1].v.y +
                   pt.z * transform.m_Rotate.m_pEntry[2].v.y;
  rotatedPoint.z = pt.x * transform.m_Rotate.m_pEntry[0].v.z +
                   pt.y * transform.m_Rotate.m_pEntry[1].v.z +
                   pt.z * transform.m_Rotate.m_pEntry[2].v.z;
  NiPoint3A scaled(_mm_mul_ps(_mm_load_ps(&rotatedPoint.x), _mm_set1_ps(transform.m_fScale)));
  dest.x = scaled.x;
  dest.y = scaled.y;
  dest.z = scaled.z;
  dest += transform.m_Translate;
}

static __forceinline __m128 SplatY(__m128 row) { return _mm_shuffle_ps(row, row, 0x55); }

static __forceinline __m128 SplatZ(__m128 row) { return _mm_shuffle_ps(row, row, 0xaa); }

class NiBound {
public:
  NiPoint3 m_kCenter;
  union {
    float m_fRadius;
    int m_iRadiusBits;
  };
  void Update(const NiBound &bound, const NiTransform &xform);
  void Merge(const NiBound *pBound);
  NiBound() {
    m_kCenter = NiPoint3::ZERO;
    m_iRadiusBits = 0;
  }
};

class NiSkinData {
public:
  struct BoneData {
    NiTransform m_kSkinToBone;
    NiBound m_kBound;
    void *m_pkBoneVertData;
    unsigned short m_usVerts;
  };
  char objectState[0x10];
  NiTransform m_kRootParentToSkin;
  BoneData *m_pkBoneData;
  unsigned int m_uiBones;
};

class NiAVObject {
public:
  char sceneState[0x70];
  NiTransform m_kWorld;
};

class NiSkinPartition;

class NiSkinInstance {
public:
  void UpdateModelBound(NiBound &kBound);

  char objectState[0x10];
  // Both skin pointers expose the stored object without acquiring a reference.
  NiSkinData *m_spSkinData;
  NiSkinPartition *m_spSkinPartition;
  NiAVObject *m_pkRootParent;
  NiAVObject **m_ppkBones;
  const NiTransform **m_ppkBoneWorldTransforms;
};

// src: PC_PDB_2019 0x141bce1e0
void NiSkinInstance::UpdateModelBound(NiBound &kBound) {
  const NiTransform *pkBoneWorld = m_ppkBoneWorldTransforms[0];
  NiSkinData::BoneData *pkBoneData = m_spSkinData->m_pkBoneData;
  if (pkBoneWorld)
    kBound.Update(pkBoneData[0].m_kBound, *pkBoneWorld);
  unsigned int uiBones = m_spSkinData->m_uiBones;
  for (unsigned int i = 1; i < uiBones; ++i) {
    NiBound kBoneBound;
    const NiTransform *pkWorld = m_ppkBoneWorldTransforms[i];
    if (pkWorld) {
      TransformCenter(*pkWorld, pkBoneData[i].m_kBound.m_kCenter, kBoneBound.m_kCenter);
      kBoneBound.m_fRadius = pkBoneData[i].m_kBound.m_fRadius * pkWorld->m_fScale;
      kBound.Merge(&kBoneBound);
    }
  }

  NiTransform kWorldToRootParent;
  kWorldToRootParent.m_fScale = 1.0f;
  m_pkRootParent->m_kWorld.InvertNonUniform(kWorldToRootParent);

  // Compose the rotation in pairs of rows. The last row packs translation and scale.
  const NiTransform &right = kWorldToRootParent;
  const AffineMatrix left = LoadTransform(m_spSkinData->m_kRootParentToSkin);
  AffineMatrix product;
  const PackedRotation &basis = left.rotation;
  const __m128 rowX = _mm_load_ps(right.m_Rotate.m_pEntry[0].m_pt);
  const __m128 rowY = _mm_load_ps(right.m_Rotate.m_pEntry[1].m_pt);
  const __m128 rowYY = _mm_mul_ps(_mm_shuffle_ps(rowY, rowY, 0x55), basis.row[1]);
  product.rotation.row[0] = basis.rotate(rowX);
  const __m128 rowYX = _mm_mul_ps(_mm_shuffle_ps(rowY, rowY, 0), basis.row[0]);
  const __m128 rowYZ = _mm_mul_ps(_mm_shuffle_ps(rowY, rowY, 0xaa), basis.row[2]);
  product.rotation.row[1] = _mm_add_ps(_mm_add_ps(rowYY, rowYX), rowYZ);
  const __m128 rowZ = _mm_load_ps(right.m_Rotate.m_pEntry[2].m_pt);
  const __m128 offset = _mm_load_ps(&right.m_Translate.x);
  const __m128 offsetY = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0x55), basis.row[1]);
  product.rotation.row[2] = basis.rotate(rowZ);
  const __m128 offsetX = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0), basis.row[0]);
  const __m128 offsetZ = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0xaa), basis.row[2]);
  const __m128 rotated = _mm_add_ps(_mm_add_ps(offsetY, offsetX), offsetZ);
  __m128 factor = _mm_shuffle_ps(left.origin, left.origin, 0xff);
  __m128 translation = _mm_and_ps(left.origin, DirectX::g_XMMask3);
  __m128 w = _mm_and_ps(offset, DirectX::g_XMMaskW);
  __m128 xyz = _mm_and_ps(rotated, DirectX::g_XMMask3);
  __m128 composed = _mm_or_ps(w, xyz);
  product.origin = _mm_add_ps(_mm_mul_ps(composed, factor), translation);

  NiTransform kXform;
  kXform.m_fScale = 1.0f; // A newly constructed transform starts at unit scale.
  StoreTransform(kXform, product);

  // Rotate the center by the matrix columns before applying the uniform scale.
  __declspec(align(16)) NiPoint3A rotatedPoint;
  const __m128 px = _mm_load_ss(&kBound.m_kCenter.x);
  const __m128 py = _mm_load_ss(&kBound.m_kCenter.y);
  const __m128 pz = _mm_load_ss(&kBound.m_kCenter.z);
  const NiPoint4 *rows = kXform.m_Rotate.m_pEntry;
  const __m128 xFromX = _mm_mul_ss(px, _mm_load_ps(rows[0].m_pt));
  const __m128 xFromY = _mm_mul_ss(py, _mm_load_ps(rows[1].m_pt));
  const __m128 xFromZ = _mm_mul_ss(_mm_load_ps(rows[2].m_pt), pz);
  const __m128 sumX = _mm_add_ss(_mm_add_ss(xFromY, xFromX), xFromZ);
  _mm_store_ss(&rotatedPoint.x, sumX);
  const __m128 yFromX = _mm_mul_ss(px, SplatY(_mm_load_ps(rows[0].m_pt)));
  const __m128 yFromY = _mm_mul_ss(SplatY(_mm_load_ps(rows[1].m_pt)), py);
  const __m128 yFromZ = _mm_mul_ss(SplatY(_mm_load_ps(rows[2].m_pt)), pz);
  const __m128 sumY = _mm_add_ss(_mm_add_ss(yFromX, yFromY), yFromZ);
  _mm_store_ss(&rotatedPoint.y, sumY);
  const __m128 zFromX = _mm_mul_ss(px, SplatZ(_mm_load_ps(rows[0].m_pt)));
  const __m128 zFromY = _mm_mul_ss(SplatZ(_mm_load_ps(rows[1].m_pt)), py);
  const __m128 zFromZ = _mm_mul_ss(SplatZ(_mm_load_ps(rows[2].m_pt)), pz);
  const __m128 sumZ = _mm_add_ss(_mm_add_ss(zFromX, zFromY), zFromZ);
  _mm_store_ss(&rotatedPoint.z, sumZ);

  const __m128 scaled = _mm_mul_ps(_mm_load_ps(&rotatedPoint.x), _mm_set1_ps(kXform.m_fScale));
  const NiPoint3A center(scaled);
  _mm_store_ss(&kBound.m_kCenter.x, scaled);
  kBound.m_kCenter.y = center.y;
  kBound.m_kCenter.z = center.z;
  kBound.m_kCenter += kXform.m_Translate;
  kBound.m_fRadius *= kXform.m_fScale;
}
}   // namespace f4m_141bce1e0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
