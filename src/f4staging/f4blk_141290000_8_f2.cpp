// src/f4staging/f4blk_141290000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiTransform.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x141298c50
namespace f4m_141298c50 {
namespace DirectX {
void XMScalarSinCos(float *pSin, float *pCos, float Value);
}

extern const __m128 DAT_142c5af30;
extern const __m128 DAT_142c5aed0;
struct XMMATRIX {
  __m128 r[4];
};
static inline XMMATRIX XMMatrixRotationZ(float Angle) {
  float fSinAngle, fCosAngle;
  DirectX::XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);
  __m128 vSin = _mm_set_ss(fSinAngle);
  __m128 vCos = _mm_set_ss(fCosAngle);
  XMMATRIX M;
  __m128 vTemp = _mm_unpacklo_ps(vCos, vSin);
  M.r[0] = vTemp;
  vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(3, 2, 0, 1));
  M.r[1] = _mm_mul_ps(vTemp, DAT_142c5af30);
  M.r[2] = DAT_142c5aed0;
  M.r[3] = _mm_setr_ps(0, 0, 0, 1);
  return M;
}
struct PackedRow {
  __m128 lanes;
  PackedRow() {}
  PackedRow(__m128 v) : lanes(v) {}
  PackedRow operator*(PackedRow v) const { return _mm_mul_ps(lanes, v.lanes); }
  PackedRow &operator+=(PackedRow v) {
    lanes = _mm_add_ps(lanes, v.lanes);
    return *this;
  }
  template <int N> PackedRow splat() const {
    return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N));
  }
};

struct BasisMatrix {
  PackedRow x, y, z;
  void set(const XMMATRIX &basis) {
    x = basis.r[0];
    y = basis.r[1];
    z = basis.r[2];
  }
  BasisMatrix operator*(const BasisMatrix &other) const {
    BasisMatrix rhs = other;
    BasisMatrix result;
    PackedRow xContribution = rhs.x * x.splat<0>();
    result.x = rhs.y * x.splat<1>();
    result.x += xContribution;
    result.x += rhs.z * x.splat<2>();
    PackedRow yContribution = rhs.x * y.splat<0>();
    result.y = rhs.y * y.splat<1>();
    result.y += yContribution;
    result.y += rhs.z * y.splat<2>();
    result.z = rhs.transform(z);
    return result;
  }
  PackedRow transform(PackedRow v) const {
    PackedRow sum = x * v.splat<0>();
    sum += y * v.splat<1>();
    sum += z * v.splat<2>();
    return sum;
  }
};

class NiAVObject {
public:
  char objectState[0x30];
  NiTransform m_kLocal;
  static void setRow(NiPoint4 &dest, float x, float y, float z, float w) {
    dest.v.x = x;
    dest.v.y = y;
    dest.v.z = z;
    dest.v.w = w;
  }
  static void copyRow(NiPoint4 &dest, const NiPoint4 &src) {
    setRow(dest, src.v.x, src.v.y, src.v.z, src.v.w);
  }
  void setRotation(const BasisMatrix &rotation) {
    NiMatrix3 result;
    _mm_store_ps(&result.m_pEntry[0].v.x, rotation.x.lanes);
    _mm_store_ps(&result.m_pEntry[1].v.x, rotation.y.lanes);
    _mm_store_ps(&result.m_pEntry[2].v.x, rotation.z.lanes);
    for (int i = 0; i < 3; ++i)
      copyRow(m_kLocal.m_Rotate.m_pEntry[i], result.m_pEntry[i]);
  }
};

struct ModelEntry {
  char header[0xc];
  volatile unsigned flags;
  char modelState[0x10];
  NiAVObject *model;
  bool isReady() const {
    unsigned state = flags & 0x70000000;
    return state == 0x30000000 || state == 0x40000000;
  }
};

class LoadingMenu {
protected:
  void RotateModel(float afDelta);

public:
  char uiState[0x118];
  ModelEntry *entry;
  char entryState[0x7c];
  float angle, fModelMinAggregateRotation, fModelMaxAggregateRotation;
  char transformState[0x28];
  BasisMatrix basis;
  char updateState[0x10];
  unsigned long long LastAdvanceMovieTime;
  char timeState[0x10];
  unsigned long long lastRotationTime;
  char animationState[0x46];
  bool AutoRotateInvert;
};
extern const float DAT_142d4bc40, DAT_142c54434;
extern const double DAT_142c89530;
extern float DAT_1438081fc, DAT_143808200;

class bhkNPCollisionObject {
public:
  static void ResetSim(NiAVObject *apObject, bool);
};

// src: PC_PDB_2019 0x141298c50
void LoadingMenu::RotateModel(float afDelta) {
  if (!entry || !entry->isReady())
    return;
  ModelEntry *current = entry;
  if (!current->model)
    return;
  float degrees = (angle + afDelta) * DAT_1438081fc;
  if (afDelta < 0 && fModelMinAggregateRotation > DAT_142d4bc40) {
    if (degrees < fModelMinAggregateRotation)
      afDelta = fModelMinAggregateRotation * DAT_143808200 - angle;
  } else if (afDelta > 0 && fModelMaxAggregateRotation < DAT_142c54434 &&
             degrees > fModelMaxAggregateRotation) {
    afDelta = fModelMaxAggregateRotation * DAT_143808200 - angle;
  }
  if (fabsf(afDelta) > DAT_142c89530) {
    angle += afDelta;
    BasisMatrix rotation;
    rotation.set(XMMatrixRotationZ(-angle));
    current->model->setRotation(rotation * basis);
    bhkNPCollisionObject::ResetSim(this->entry->model, true);
    lastRotationTime = LastAdvanceMovieTime;
  } else
    AutoRotateInvert = !AutoRotateInvert;
}
}   // namespace f4m_141298c50
