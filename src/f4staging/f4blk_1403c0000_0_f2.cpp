// src/f4staging/f4blk_1403c0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1403c0ef0
namespace f4m_1403c0ef0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float nx, float ny, float nz) {
    y = ny;
    z = nz;
    x = nx;
  }
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};
extern void FUN_14018a1b0(float *sine, float *cosine, float radians);
extern const __m128 DAT_142c5af30, DAT_142c5aed0;
struct Rotation4 {
  __m128 rows[4];
  static Rotation4 aroundZ(float angle) {
    float sine, cosine;
    FUN_14018a1b0(&sine, &cosine, angle);
    __m128 sinRow = _mm_set_ss(sine);
    __m128 cosRow = _mm_set_ss(cosine);
    cosRow = _mm_unpacklo_ps(cosRow, sinRow);
    Rotation4 value;
    value.rows[0] = cosRow;
    cosRow = _mm_shuffle_ps(cosRow, cosRow, 0xe1);
    value.rows[1] = _mm_mul_ps(cosRow, DAT_142c5af30);
    value.rows[2] = DAT_142c5aed0;
    value.rows[3] = _mm_setr_ps(0, 0, 0, 1);
    return value;
  }
};
struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
  void Set(float nx, float ny, float nz, float nw) {
    x = nx;
    y = ny;
    z = nz;
    w = nw;
  }
  void SetVector(__m128 v) {
    Set(v.m128_f32[0], v.m128_f32[1], v.m128_f32[2], 0.0f);
  }
  float Dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
};
struct NiMatrix3 {
  NiPoint4 rows[3];
  NiMatrix3(const NiMatrix3 &r) {
    _mm_store_ps(&rows[0].x, _mm_load_ps(&r.rows[0].x));
    _mm_store_ps(&rows[1].x, _mm_load_ps(&r.rows[1].x));
    _mm_store_ps(&rows[2].x, _mm_load_ps(&r.rows[2].x));
  }
  void set(const Rotation4 &v) {
    rows[0].SetVector(v.rows[0]);
    rows[1].SetVector(v.rows[1]);
    rows[2].SetVector(v.rows[2]);
  }
  NiPoint3 transposeMultiply(const NiPoint3 &p) const {
    return NiPoint3(rows[0].Dot(p), rows[1].Dot(p), rows[2].Dot(p));
  }
};
extern NiMatrix3 DAT_143848810;
class ExtraDataList;
extern float FUN_1400944f0(ExtraDataList *);
class TESWorldSpace {
public:
  unsigned char worldData[0x2b8];
  float fNorthRotation;
};
class TESObjectCELL {
public:
  unsigned char formAndLocks[0x40];
  unsigned short sCellFlags, sCellGameFlags;
  unsigned char cCellState;
  bool bAutoWaterLoaded, bCellDetached;
  ExtraDataList *spExtraList;
  unsigned char cellData[0x78];
  TESWorldSpace *pWorldSpace;
  float GetNorthRotation() const {
    return sCellFlags & 1 ? FUN_1400944f0(spExtraList)
                          : pWorldSpace->fNorthRotation;
  }
  void AdjustCoordForNorthRotation(const NiPoint3 &, NiPoint3 &, bool);
};

// src: PC_PDB_2019 0x1403c0ef0
void TESObjectCELL::AdjustCoordForNorthRotation(const NiPoint3 &aStartCoord,
                                                NiPoint3 &aOutCoord,
                                                bool abClockwise) {
  float rotation = abClockwise ? -1.0f : 1.0f;
  rotation *= GetNorthRotation();
  if (rotation != 0.0f) {
    NiMatrix3 rotmat = DAT_143848810;
    rotmat.set(Rotation4::aroundZ(-rotation));
    aOutCoord = rotmat.transposeMultiply(aStartCoord);
  } else {
    aOutCoord = aStartCoord;
  }
}
}   // namespace f4m_1403c0ef0
