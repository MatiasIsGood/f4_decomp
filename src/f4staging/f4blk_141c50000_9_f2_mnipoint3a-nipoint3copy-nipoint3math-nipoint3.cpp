// src/f4staging/f4blk_141c50000_9_f2_mnipoint3a-nipoint3copy-nipoint3math-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include <string.h>

// @f4 0x141c59e00
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c59e00 {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS


class NiExtraData;
namespace BSRandom {
float Float0To1();
}
// The key passed to GetExtraData is the address of a global string handle.
extern const BSFixedString DAT_145c0a080;
extern unsigned int FUN_141c5ab70(float const *apCDF, unsigned int auiCount);
extern void FUN_141c5abf0(class BSTriShape *apGeom, unsigned int auiIndex, class NiPoint3A &aVertex,
                          class NiPoint3A &aNormal);
extern void FUN_140df4090(class NiPoint3 &v);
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
  bool EmitFromSkinnedFace(BSTriShape *, const BSTArray<float, BSTArrayHeapAllocator> &, NiPoint3 &,
                           NiPoint3 &);
};
static inline float FastSqrt(float x) {
  float half = x * 0.5f;
  int i;
  memcpy(&i, &x, sizeof(i));
  i = 0x5f3759df - (i >> 1);
  float y;
  memcpy(&y, &i, sizeof(y));
  return (1.5f - half * y * y) * y * x;
}

// src: PC_PDB_2019 0x141c59e00
bool NiPSysMeshEmitter::EmitFromSkinnedFace(
    BSTriShape *pkGeomEmitter, const BSTArray<float, BSTArrayHeapAllocator> &TriangleCDF,
    NiPoint3 &kPosition, NiPoint3 &kVelocity) {
  if (pkGeomEmitter) {
    NiBinaryExtraData *pData =
        static_cast<NiBinaryExtraData *>(pkGeomEmitter->GetExtraData(DAT_145c0a080));
    if (!pData)
      return false;

    // The position and normal streams each contain three half floats per vertex.
    unsigned count = pkGeomEmitter->VertexCount;
    const unsigned short *positions =
        reinterpret_cast<const unsigned short *>(pData->m_pcBinaryData);
    const unsigned short *normals = positions + 3u * count;
    const unsigned short *triangles = normals + 3u * count;

    unsigned int uiTriangle =
        FUN_141c5ab70(static_cast<const float *>(TriangleCDF.data), pkGeomEmitter->TriangleCount);
    const size_t offset = uiTriangle + uiTriangle + uiTriangle;
    unsigned a = triangles[offset];
    unsigned b = triangles[offset + 1];
    unsigned c = triangles[offset + 2];

    __declspec(align(16)) NiPoint3A vertex0, vertex1, vertex2, normal0, normal1, normal2;
    FUN_141c5abf0(pkGeomEmitter, a, vertex0, normal0);
    FUN_141c5abf0(pkGeomEmitter, b, vertex1, normal1);
    FUN_141c5abf0(pkGeomEmitter, c, vertex2, normal2);

    kPosition.x = (vertex0.x + vertex1.x + vertex2.x) * (1.f / 3.f);
    kPosition.y = (vertex0.y + vertex1.y + vertex2.y) * (1.f / 3.f);
    kPosition.z = (vertex0.z + vertex1.z + vertex2.z) * (1.f / 3.f);

    if (m_eInitVelocityType == VELOCITY_USE_NORMALS) {
      NiPoint3 &kAvgNormal = normal1;
      kAvgNormal = NiPoint3((normal0.x + normal1.x + normal2.x) * (1.f / 3.f),
                            (normal0.y + normal1.y + normal2.y) * (1.f / 3.f),
                            (normal0.z + normal1.z + normal2.z) * (1.f / 3.f));
      FUN_140df4090(kAvgNormal);
      float speed = kVelocity.Length();
      kVelocity.x = _mm_cvtss_f32(_mm_load_ss(&kAvgNormal.x)) * speed;
      kVelocity.y = _mm_cvtss_f32(_mm_load_ss(&kAvgNormal.y)) * speed;
      kVelocity.z = _mm_cvtss_f32(_mm_load_ss(&kAvgNormal.z)) * speed;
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
      __m128 p = _mm_add_ps(edge, term2);
      kPosition.x = _mm_cvtss_f32(p);
      kPosition.y = _mm_cvtss_f32(_mm_shuffle_ps(p, p, 0x55));
      kPosition.z = _mm_cvtss_f32(_mm_shuffle_ps(p, p, 0xaa));
    }
    return true;
  } else {
    return false;
  }
}
}   // namespace f4m_141c59e00
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
