// src/f4staging/f4blk_141c50000_9_o2_mnipoint3a-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "NiPoint3A.h"
#include <emmintrin.h>
#include <string.h>

// @f4 0x141c595a0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141c595a0 {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiExtraData;

namespace DirectX {
namespace PackedVector {
float XMConvertHalfToFloat(unsigned short Value);
}
}
namespace BSRandom {
float Float0To1();
}
// The key passed to GetExtraData is the address of a global string handle.
extern const BSFixedString DAT_145c0a080;
extern const __m128 DAT_142c5af20;
extern const __m128 DAT_142c4a520;
// WeightedRandom_BinarySearch lives in an anonymous namespace, so it is declared by address.
extern unsigned int FUN_141c5ab70(float const *apCDF, unsigned int auiCount);

class NiObjectNET : public NiRefObject {
public:
  NiExtraData *GetExtraData(const BSFixedString &kKey) const;
};

class NiAVObject : public NiObjectNET {
public:
  char objectState[0x120 - sizeof(NiObjectNET)];
};

class BSTriShape : public NiAVObject {
public:
  char geometryState[0x40];
  unsigned int TriangleCount;
  unsigned short VertexCount;
};

class NiExtraData : public NiRefObject {
public:
  BSFixedString m_kName;
};

class NiBinaryExtraData : public NiExtraData {
public:
  char *m_pcBinaryData;
};

class NiPSysEmitter {
public:
  virtual ~NiPSysEmitter();
  char emitterState[0x70 - 8];
};

class NiPSysMeshEmitter : public NiPSysEmitter {
public:
  enum InitialVelocityType { VELOCITY_USE_NORMALS = 0 };
  enum MeshEmissionType { EMIT_FROM_FACE_SURFACE = 3 };
  char geometryLists[0x70];
  InitialVelocityType m_eInitVelocityType;
  MeshEmissionType m_eEmissionType;

protected:
  void TransformIntoCoordinateSpace(NiAVObject *pkObj, NiPoint3A &kPosition,
                                    NiPoint3A &kVelocity);
  bool EmitFromFace(BSTriShape *pkGeomEmitter,
                    const BSTArray<float, BSTArrayHeapAllocator> &TriangleCDF,
                    NiPoint3 &kPosition, NiPoint3 &kVelocity);
};

// The half-float streams expand into aligned SIMD vectors.
typedef __declspec(align(16)) NiPoint3A MeshPoint;

static inline void GetHalf3(NiPoint3A &out, const unsigned short *base,
                            unsigned index) {
  const unsigned short *h = base + 3u * index;
  out.x = DirectX::PackedVector::XMConvertHalfToFloat(h[0]);
  out.y = DirectX::PackedVector::XMConvertHalfToFloat(h[1]);
  out.z = DirectX::PackedVector::XMConvertHalfToFloat(h[2]);
}

static inline __m128 Normalize(__m128 V) {
  __m128 vLengthSq = _mm_mul_ps(V, V);
  __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, 0x99);
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, 0x55);
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, 0);
  __m128 vResult = _mm_mul_ps(_mm_rsqrt_ps(vLengthSq), V);
  return _mm_and_ps(vResult, _mm_cmpneq_ps(vResult, DAT_142c5af20));
}

static inline float Length(const NiPoint3A &V) {
  __m128 vLengthSq = _mm_mul_ps(V, V);
  __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, 0x66);
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, 0x55);
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, 0);
  __m128 vResult = _mm_sqrt_ps(vLengthSq);
  vResult = _mm_and_ps(vResult, _mm_cmpneq_ps(vResult, DAT_142c4a520));
  return _mm_cvtss_f32(vResult);
}

static inline float FastSqrt(float x) {
  float half = x * 0.5f;
  int i;
  memcpy(&i, &x, sizeof(i));
  i = 0x5f3759df - (i >> 1);
  float y;
  memcpy(&y, &i, sizeof(y));
  return (1.5f - half * y * y) * y * x;
}

// src: PC_PDB_2019 0x141c595a0
bool NiPSysMeshEmitter::EmitFromFace(
    BSTriShape *pkGeomEmitter,
    const BSTArray<float, BSTArrayHeapAllocator> &TriangleCDF,
    NiPoint3 &kPosition, NiPoint3 &kVelocity) {
  bool emitted;
  if (pkGeomEmitter) {
    NiBinaryExtraData *pData = static_cast<NiBinaryExtraData *>(
        pkGeomEmitter->GetExtraData(DAT_145c0a080));
    if (pData) {
      MeshPoint position(kPosition);
      MeshPoint velocity(kVelocity);

      unsigned count = pkGeomEmitter->VertexCount;
      const unsigned short *positions =
          reinterpret_cast<const unsigned short *>(pData->m_pcBinaryData);
      const unsigned short *normals = positions + 3u * count;
      const unsigned short *triangles = normals + 3u * count;

      unsigned int uiTriangle =
          FUN_141c5ab70(static_cast<const float *>(TriangleCDF.data),
                        pkGeomEmitter->TriangleCount);
      const size_t offset = uiTriangle + uiTriangle + uiTriangle;
      unsigned i0 = triangles[offset];
      unsigned i1 = triangles[offset + 1];
      unsigned i2 = triangles[offset + 2];

      MeshPoint vertex0;
      GetHalf3(vertex0, positions, i0);
      MeshPoint vertex1;
      GetHalf3(vertex1, positions, i1);
      MeshPoint vertex2;
      GetHalf3(vertex2, positions, i2);

      position = _mm_mul_ps(_mm_add_ps(_mm_add_ps(vertex0, vertex1), vertex2),
                            _mm_set1_ps(1.0f / 3.0f));

      if (m_eInitVelocityType == VELOCITY_USE_NORMALS) {
        MeshPoint normal0;
        GetHalf3(normal0, normals, i0);
        MeshPoint normal1;
        GetHalf3(normal1, normals, i1);
        MeshPoint normal2;
        GetHalf3(normal2, normals, i2);
        normal0 = _mm_mul_ps(
            _mm_add_ps(_mm_add_ps(normal0, normal1), normal2),
            _mm_set1_ps(1.0f / 3.0f));
        normal0 = Normalize(normal0);
        float speed = Length(velocity);
        const __m128 &magnitude = _mm_set1_ps(speed);
        velocity = _mm_mul_ps(normal0, magnitude);
      }

      if (m_eEmissionType == EMIT_FROM_FACE_SURFACE) {
        float r1 = FastSqrt(BSRandom::Float0To1());
        float r2 = BSRandom::Float0To1();
        float weight0 = 1.0f - r1;
        float complement = 1.0f - r2;
        float weight2 = r2 * r1;
        float weight1 = complement * r1;
        const NiPoint3A &term2 = _mm_mul_ps(vertex2, _mm_set1_ps(weight2));
        const NiPoint3A &term1 = _mm_mul_ps(vertex1, _mm_set1_ps(weight1));
        const __m128 &term0 = _mm_mul_ps(vertex0, _mm_set1_ps(weight0));
        const __m128 &edge = _mm_add_ps(term0, term1);
        position = _mm_add_ps(edge, term2);
      }

      TransformIntoCoordinateSpace(pkGeomEmitter, position, velocity);
      kPosition = position;
      kVelocity = velocity;
      emitted = true;
    } else {
      emitted = false;
    }
  } else {
    emitted = false;
  }
  return emitted;
}
}   // namespace f4m_141c595a0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
