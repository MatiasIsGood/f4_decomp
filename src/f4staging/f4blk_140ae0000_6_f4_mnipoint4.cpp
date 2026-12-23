// src/f4staging/f4blk_140ae0000_6_f4_mnipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "MemoryManager.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x140ae6670
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_140ae6670 {
#define NIPOINT4_SPECIAL_MEMBERS

namespace DirectX {
void XMScalarSinCos(float *pSin, float *pCos, float Value);
}

extern const __m128 DAT_142c5aed0, DAT_142c5aec0, DAT_142c5af30, DAT_142c6ae70;

struct RotationMatrix {
  __m128 x, y, z;
  static RotationMatrix aroundZ(float angle) {
    RotationMatrix matrix;
    matrix.z = _mm_setr_ps(0, 0, 1, 0);
    float sinAngle, cosAngle;
    DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    matrix.x = _mm_unpacklo_ps(c, s);
    matrix.y =
        _mm_mul_ps(_mm_shuffle_ps(matrix.x, matrix.x, 0xe1), DAT_142c5af30);
    return matrix;
  }

  static RotationMatrix aroundY(float angle) {
    RotationMatrix matrix;
    float sinAngle, cosAngle;
    DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    matrix.y = DAT_142c5aec0;
    matrix.z = _mm_shuffle_ps(s, c, 0xcc);
    matrix.x =
        _mm_mul_ps(_mm_shuffle_ps(matrix.z, matrix.z, 0xc6), DAT_142c6ae70);
    return matrix;
  }
};

static inline void SetRotation(NiMatrix3 &dest, const RotationMatrix &basis) {
  _mm_store_ps(dest.m_pEntry[0].m_pt, basis.x);
  _mm_store_ps(dest.m_pEntry[1].m_pt, basis.y);
  _mm_store_ps(dest.m_pEntry[2].m_pt, basis.z);
}

static inline __m128 TransformRow(const __m128 &row, const __m128 &xAxis,
                                  const __m128 &yAxis, const __m128 &zAxis) {
  const __m128 &x = _mm_shuffle_ps(row, row, 0);
  const __m128 &y = _mm_shuffle_ps(row, row, 85);
  const __m128 &z = _mm_shuffle_ps(row, row, 170);
  const __m128 xy = _mm_add_ps(_mm_mul_ps(x, xAxis), _mm_mul_ps(y, yAxis));
  return _mm_add_ps(xy, _mm_mul_ps(z, zAxis));
}

static inline NiMatrix3 ComposePitchAndHeading(const NiMatrix3 &pitch, const NiMatrix3 &heading) {
  NiMatrix3 result;
  const __m128 first = _mm_load_ps(pitch.m_pEntry[0].m_pt);
  const __m128 second = _mm_load_ps(pitch.m_pEntry[1].m_pt);
  const __m128 xAxis = _mm_load_ps(heading.m_pEntry[0].m_pt);
  const __m128 yAxis = _mm_load_ps(heading.m_pEntry[1].m_pt);
  const __m128 zAxis = _mm_load_ps(heading.m_pEntry[2].m_pt);
  _mm_store_ps(result.m_pEntry[0].m_pt, TransformRow(first, xAxis, yAxis, zAxis));
  _mm_store_ps(result.m_pEntry[1].m_pt, TransformRow(second, xAxis, yAxis, zAxis));
  // Heading leaves the vertical axis fixed. Use unit Z for the light direction.
  const __m128 third = _mm_load_ps(pitch.m_pEntry[2].m_pt);
  _mm_store_ps(result.m_pEntry[2].m_pt, TransformRow(third, xAxis, yAxis, DAT_142c5aed0));
  return result;
}

extern const NiMatrix3 DAT_143848810;

class NiColor {
public:
  float r, g, b;
  NiColor &operator=(const NiColor &other) {
    r = other.r;
    g = other.g;
    b = other.b;
    return *this;
  }
};

class NiUpdateData {
public:
  float time;
  void *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
  NiUpdateData()
      : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};

class NiAVObject {
public:
  char objectState[0x30];
  NiTransform m_kLocal;
  NiTransform m_kWorld;
  char boundsAndFlags[0x120 - 0xb0];

  void SetRotate(const NiMatrix3 &rotation) { m_kLocal.m_Rotate = rotation; }
  void Update(NiUpdateData &arData);
};

class NiLight : public NiAVObject {
public:
  NiColor m_kAmb, m_kDiff, m_kSpec;
  float m_fDimmer;
  char boundsAndRenderer[0x170 - 0x148];
};

class NiDirectionalLight : public NiLight {
public:
  NiDirectionalLight();
  NiPoint3 m_kWorldDir;
  NiColor kEffectColor;
};

namespace Interface3D {
class Renderer {
public:
  void Offscreen_SetDirectionalLight(float fXYPlaneAngle, float fZAngle,
                                     NiColor aDiffuse, float afDimmerVal);
  char sceneState[0x5a];
  bool NeedsLightSetupOffscreen;
  char lightingState[0x230 - 0x5b];
  NiDirectionalLight *pDirectionalLight;
};

extern const float DAT_14377c6f8;

// src: PC_PDB_2019 0x140ae6670
void Renderer::Offscreen_SetDirectionalLight(float fXYPlaneAngle, float fZAngle,
                                            NiColor aDiffuse, float afDimmerVal) {
  void *storage = MemoryManager::Instance().Allocate(sizeof(NiDirectionalLight), 16, true);
  NiDirectionalLight *light = storage ? new (storage) NiDirectionalLight : nullptr;
  const float angleScale = DAT_14377c6f8;
  pDirectionalLight = light;

  NiMatrix3 lightDir = DAT_143848810, tilt;
  SetRotation(lightDir, RotationMatrix::aroundZ(-(angleScale * fXYPlaneAngle)));
  SetRotation(tilt, RotationMatrix::aroundY(-(angleScale * fZAngle)));
  light->SetRotate(ComposePitchAndHeading(tilt, lightDir));
  pDirectionalLight->m_kDiff = aDiffuse;
  pDirectionalLight->m_fDimmer = afDimmerVal;

  NiUpdateData kupdate;
  pDirectionalLight->Update(kupdate);
  NeedsLightSetupOffscreen = true;
}
}
}   // namespace f4m_140ae6670
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
