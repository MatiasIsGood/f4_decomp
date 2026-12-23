// src/f4staging/f4blk_140290000_9_f4_mnipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3A.h"
#include "NiPoint2.h"

// @f4 0x140299a10
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("VIRTUAL_PAD16")
#pragma push_macro("VIRTUAL_PAD4")
namespace f4m_140299a10 {
#define NIPOINT3A_SPECIAL_MEMBERS

typedef __m128 XMVECTOR;
struct XMMATRIX {
  XMVECTOR r[4];
};
struct XMHALF4 {
  unsigned short x, y, z, w;
};
struct XMVECTORF32 {
  union {
    float f[4];
    XMVECTOR v;
  };
};
extern const XMVECTOR DAT_142c6a730;
extern const XMVECTOR DAT_142c6a6d0;
extern const XMVECTOR DAT_142c48f50;
namespace DirectX { namespace PackedVector {
// @f4-second-body 0x140261cc0
float XMConvertHalfToFloat(unsigned short Value) {
  unsigned Mantissa = (unsigned)(Value & 0x03FF);
  unsigned Exponent;
  if ((Value & 0x7C00) != 0) {
    Exponent = (unsigned)((Value >> 10) & 0x1F);
  } else if (Mantissa != 0) {
    Exponent = 1;
    do {
      Exponent--;
      Mantissa <<= 1;
    } while ((Mantissa & 0x0400) == 0);
    Mantissa &= 0x03FF;
  } else {
    Exponent = (unsigned)-112;
  }
  unsigned Result = ((Value & 0x8000) << 16) | ((Exponent + 112) << 23) | (Mantissa << 13);
  float result;
  memcpy(&result, &Result, sizeof(result));
  return result;
}
} }
using DirectX::PackedVector::XMConvertHalfToFloat;

static inline XMVECTOR XMLoadHalf4(const XMHALF4 *pSource) {
  XMVECTORF32 vResult = {XMConvertHalfToFloat(pSource->x), XMConvertHalfToFloat(pSource->y),
                         XMConvertHalfToFloat(pSource->z), XMConvertHalfToFloat(pSource->w)};
  return vResult.v;
}
static inline XMVECTOR XMVectorReplicate(float Value) {
  return _mm_set_ps1(Value);
}
static inline XMVECTOR XMVectorNegate(XMVECTOR V) {
  XMVECTOR Z = _mm_setzero_ps();
  return _mm_sub_ps(Z, V);
}
static inline XMVECTOR XMVectorSubtract(XMVECTOR V1, XMVECTOR V2) {
  return _mm_sub_ps(V1, V2);
}
static inline XMVECTOR XMVectorMin(XMVECTOR V1, XMVECTOR V2) {
  return _mm_min_ps(V1, V2);
}
static inline XMVECTOR XMVectorMax(XMVECTOR V1, XMVECTOR V2) {
  return _mm_max_ps(V1, V2);
}
static inline XMVECTOR XMVector3Dot(XMVECTOR V1, XMVECTOR V2) {
  XMVECTOR vDot = _mm_mul_ps(V1, V2);
  XMVECTOR vTemp = _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(2, 1, 2, 1));
  vDot = _mm_add_ss(vDot, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
  vDot = _mm_add_ss(vDot, vTemp);
  return _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(0, 0, 0, 0));
}
static inline XMVECTOR XMVector3Transform(XMVECTOR V, const XMMATRIX &M) {
  XMVECTOR vResult = _mm_shuffle_ps(V, V, _MM_SHUFFLE(0, 0, 0, 0));
  vResult = _mm_mul_ps(vResult, M.r[0]);
  XMVECTOR vTemp = _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
  vTemp = _mm_mul_ps(vTemp, M.r[1]);
  vResult = _mm_add_ps(vResult, vTemp);
  vTemp = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
  vTemp = _mm_mul_ps(vTemp, M.r[2]);
  vResult = _mm_add_ps(vResult, vTemp);
  vResult = _mm_add_ps(vResult, M.r[3]);
  return vResult;
}
static inline XMVECTOR XMVectorPermute0423(XMVECTOR V1, XMVECTOR V2) {
  XMVECTOR shuffled1 = _mm_shuffle_ps(V1, V1, _MM_SHUFFLE(3, 2, 0, 0));
  XMVECTOR shuffled2 = _mm_shuffle_ps(V2, V2, _MM_SHUFFLE(3, 2, 0, 0));
  XMVECTOR masked1 = _mm_andnot_ps(DAT_142c6a6d0, shuffled1);
  XMVECTOR masked2 = _mm_and_ps(DAT_142c6a6d0, shuffled2);
  return _mm_or_ps(masked1, masked2);
}
static inline XMVECTOR XMVectorPermute0145(XMVECTOR V1, XMVECTOR V2) {
  return _mm_shuffle_ps(V1, V2, _MM_SHUFFLE(1, 0, 1, 0));
}
static inline unsigned XMVector3GreaterR(XMVECTOR V1, XMVECTOR V2) {
  XMVECTOR vTemp = _mm_cmpgt_ps(V1, V2);
  unsigned CR = 0;
  int iTest = _mm_movemask_ps(vTemp) & 7;
  if (iTest == 7)
    CR = 0x80;
  else if (!iTest)
    CR = 0x20;
  return CR;
}
static inline unsigned XMVector3EqualR(XMVECTOR V1, XMVECTOR V2) {
  XMVECTOR vTemp = _mm_cmpeq_ps(V1, V2);
  unsigned CR = 0;
  int iTest = _mm_movemask_ps(vTemp) & 7;
  if (iTest == 7)
    CR = 0x80;
  else if (!iTest)
    CR = 0x20;
  return CR;
}
static inline bool XMComparisonAnyTrue(unsigned CR) {
  return (CR & 0x20) != 0x20;
}
static inline bool XMComparisonAnyFalse(unsigned CR) {
  return (CR & 0x80) != 0x80;
}

class NiColorA {
public:
  float r, g, b, a;
  NiColorA() {}
  NiColorA(float fR, float fG, float fB, float fA)
      : r(fR), g(fG), b(fB), a(fA) {}
};
extern const NiColorA DAT_143848ca0;
extern const NiPoint2 DAT_145c08fd8;

class BSGeometrySegmentData {
public:
  unsigned GetStartIndex(unsigned auiSegmentIndex, unsigned auiSubSegmentIndex) const;
  unsigned GetNumPrimitives(unsigned auiSegmentIndex, unsigned auiSubSegmentIndex) const;
};

#define VIRTUAL_PAD4(n) virtual void Unk##n##0(); virtual void Unk##n##1(); virtual void Unk##n##2(); virtual void Unk##n##3();
#define VIRTUAL_PAD16(n) VIRTUAL_PAD4(n##0) VIRTUAL_PAD4(n##1) VIRTUAL_PAD4(n##2) VIRTUAL_PAD4(n##3)
class BSGeometry {
public:
  VIRTUAL_PAD16(0)
  VIRTUAL_PAD16(1)
  VIRTUAL_PAD16(2)
  VIRTUAL_PAD4(30)
  VIRTUAL_PAD4(31)
  virtual void Unk56();
  virtual void Unk57();
  virtual void Unk58();
  virtual BSGeometrySegmentData *GetSegmentData();
};

#undef VIRTUAL_PAD4
#undef VIRTUAL_PAD16

namespace BSDismember {
struct VertexData {
  NiColorA Color;
  NiColorA BoneWeights;
  NiPoint3A Position;
  NiPoint3A Normal;
  NiPoint3A Binormal;
  NiPoint3A Tangent;
  NiPoint2 TexCoord0;
  char pad68[8];
  NiPoint2 TexCoord1;
  char pad78[8];
  unsigned char uiBoneIndex[4];
  char pad84[12];
  unsigned short uiOriginalIndex;
  char pad92[14];
  unsigned short uiMyIndex;
  char pada2[0xe];
  float fEyeData;
  char padB4[12];
  ~VertexData();
};
// The constructor receives the object address and returns it after initializing the vertex.
// @f4-second-body 0x14029fe50
VertexData *FUN_14029fe50(VertexData *self) {
  // Both color members are cleared before the vertex defaults are assigned.
  self->Color.r = 0.0f;
  self->Color.g = 0.0f;
  self->Color.b = 0.0f;
  self->Color.a = 0.0f;
  self->BoneWeights.r = 0.0f;
  self->BoneWeights.g = 0.0f;
  self->BoneWeights.b = 0.0f;
  self->BoneWeights.a = 0.0f;
  self->Color = DAT_143848ca0;
  self->BoneWeights = NiColorA(0.0f, 0.0f, 0.0f, 0.0f);
  self->Tangent = NiPoint3::ZERO;
  self->Position = self->Normal = self->Binormal = _mm_load_ps(&self->Tangent.x);
  self->TexCoord0 = self->TexCoord1 = DAT_145c08fd8;
  memset(self->uiBoneIndex, 0, sizeof(self->uiBoneIndex));
  self->uiMyIndex = 0xffff;
  self->fEyeData = 0.0f;
  return self;
}

__declspec(align(16)) struct MeatCapData {
  char data[0x347010];
};
class DismembermentData : public MeatCapData {
public:
  XMVECTOR Transform[3];
  char pad347040[0x3470d0 - 0x347040];
  XMVECTOR CutPos;
  XMVECTOR CutNormal;
  XMVECTOR BoundsMin;
  XMVECTOR BoundsMax;
  BSGeometry *pGeometry;
  void *pad347118[2];
  unsigned char *pVertices;
  unsigned short *pIndices;
  void *pad347138;
  unsigned char *pTriFlags;
  unsigned __int64 uiVertexDesc;
  unsigned uiVertexSize;
  unsigned uiSegment;
  unsigned uiSubSegment;
  unsigned uiTriCount;
  void SetTriFlag(unsigned auiTri, unsigned char acFlag) {
    if (auiTri < uiTriCount)
      pTriFlags[auiTri] = acFlag;
  }
};
bool ProcessSegmentFaceCut(DismembermentData *apData, bool abForceBody,
                           bool abForceLimb, bool abForceNoCut,
                           bool &arbIntersected);

void ExtractVertexData(const unsigned char *apVertices, unsigned short auiIndex,
                       unsigned __int64 auiVertexDesc, VertexData &arVD);
void DoFacePlaneCut(const XMVECTOR &arCutPos, const XMVECTOR &arCutNormal,
                    VertexData &arV0, VertexData &arV1, VertexData &arV2,
                    MeatCapData *apMeatCapData);
void StoreTriData(VertexData &arV0, VertexData &arV1, VertexData &arV2,
                  MeatCapData *apMeatCap, unsigned char acFlags);
}

// src: PC_PDB_2019 0x140299a10
bool BSDismember::ProcessSegmentFaceCut(DismembermentData *apData,
                                        bool abForceBody, bool abForceLimb,
                                        bool abForceNoCut,
                                        bool &arbIntersected) {
  bool bAnyBody = false;
  bool bAnyLimb = false;
  const XMVECTOR vZero = XMVectorReplicate(0.0f);
  const XMVECTOR vEpsilon = XMVectorReplicate(5.0f);
  bool bForceBody = abForceBody && !abForceLimb;
  bool bForceLimb = abForceLimb && !abForceBody;
  BSGeometry *pGeometry = apData->pGeometry;
  unsigned uiStart = pGeometry->GetSegmentData()->GetStartIndex(
      apData->uiSegment, apData->uiSubSegment);
  unsigned uiNumPrimitives = pGeometry->GetSegmentData()->GetNumPrimitives(
      apData->uiSegment, apData->uiSubSegment);
  if (uiNumPrimitives < 0x1000) {
    unsigned uiCount = uiNumPrimitives * 3;
    unsigned uiTri = uiStart / 3;
    unsigned uiIndex = uiStart;
    while (uiIndex < uiStart + uiCount) {
      bool bBody = bForceBody;
      bool bLimb = bForceLimb;
      if (!bForceBody && !bForceLimb) {
        unsigned short usIndex0 = apData->pIndices[uiIndex++];
        unsigned short usIndex1 = apData->pIndices[uiIndex++];
        unsigned short usIndex2 = apData->pIndices[uiIndex++];
        unsigned uiVertexSize = apData->uiVertexSize;
        XMVECTOR vPos0 = XMLoadHalf4(reinterpret_cast<const XMHALF4 *>(
            apData->pVertices + usIndex0 * uiVertexSize));
        XMVECTOR vPos1 = XMLoadHalf4(reinterpret_cast<const XMHALF4 *>(
            apData->pVertices + usIndex1 * uiVertexSize));
        XMVECTOR vPos2 = XMLoadHalf4(reinterpret_cast<const XMHALF4 *>(
            apData->pVertices + usIndex2 * uiVertexSize));
        XMVECTOR vDist0 = XMVector3Dot(
            XMVectorSubtract(vPos0, apData->CutPos), apData->CutNormal);
        XMVECTOR vDist1 = XMVector3Dot(
            XMVectorSubtract(vPos1, apData->CutPos), apData->CutNormal);
        XMVECTOR vDist2 = XMVector3Dot(
            XMVectorSubtract(vPos2, apData->CutPos), apData->CutNormal);
        XMVECTOR vDists = XMVectorPermute0145(
            XMVectorPermute0423(vDist0, vDist1), vDist2);
        unsigned uiGreater = XMVector3GreaterR(vDists, vZero);
        unsigned uiEqual = XMVector3EqualR(vDists, vZero);
        bBody = XMComparisonAnyTrue(uiGreater);
        bLimb = XMComparisonAnyFalse(uiGreater);
        bool bOnPlane = XMComparisonAnyTrue(uiEqual);
        bool bNearBody =
            XMComparisonAnyFalse(XMVector3GreaterR(vDists, vEpsilon));
        bool bNearLimb = XMComparisonAnyTrue(
            XMVector3GreaterR(vDists, XMVectorNegate(vEpsilon)));
        if (!abForceNoCut) {
          if ((bBody && bLimb) || bOnPlane) {
            XMMATRIX kTransform;
            kTransform.r[0] = apData->Transform[0];
            kTransform.r[1] = apData->Transform[1];
            kTransform.r[2] = apData->Transform[2];
            kTransform.r[3] = DAT_142c48f50;

            XMVECTOR x0 = _mm_mul_ps(_mm_shuffle_ps(vPos0, vPos0, _MM_SHUFFLE(0, 0, 0, 0)), kTransform.r[0]);
            XMVECTOR y0 = _mm_mul_ps(_mm_shuffle_ps(vPos0, vPos0, _MM_SHUFFLE(1, 1, 1, 1)), kTransform.r[1]);
            XMVECTOR z0 = _mm_mul_ps(_mm_shuffle_ps(vPos0, vPos0, _MM_SHUFFLE(2, 2, 2, 2)), kTransform.r[2]);
            XMVECTOR vWorld0 = _mm_add_ps(_mm_add_ps(_mm_add_ps(x0, y0), z0), kTransform.r[3]);
            XMVECTOR vWorld1 = XMVector3Transform(vPos1, kTransform);
            XMVECTOR vWorld2 = XMVector3Transform(vPos2, kTransform);
            apData->BoundsMin = XMVectorMin(XMVectorMin(XMVectorMin(apData->BoundsMin, vWorld0), vWorld1), vWorld2);
            apData->BoundsMax = XMVectorMax(XMVectorMax(XMVectorMax(apData->BoundsMax, vWorld0), vWorld1), vWorld2);

            VertexData vd0;
            FUN_14029fe50(&vd0);
            VertexData vd1;
            FUN_14029fe50(&vd1);
            VertexData vd2;
            FUN_14029fe50(&vd2);
            ExtractVertexData(apData->pVertices, usIndex0, apData->uiVertexDesc,
                          vd0);
            ExtractVertexData(apData->pVertices, usIndex1, apData->uiVertexDesc,
                          vd1);
            ExtractVertexData(apData->pVertices, usIndex2, apData->uiVertexDesc,
                          vd2);
            _mm_store_ss(&vd0.fEyeData, vDist0);
            _mm_store_ss(&vd1.fEyeData, vDist1);
            _mm_store_ss(&vd2.fEyeData, vDist2);
            DoFacePlaneCut(apData->CutPos, apData->CutNormal, vd0, vd1, vd2,
                          apData);
            apData->SetTriFlag(uiTri, 4);
            arbIntersected = true;
          } else if ((bBody && bNearBody) || (bLimb && bNearLimb)) {

            VertexData vd0;
            FUN_14029fe50(&vd0);
            VertexData vd1;
            FUN_14029fe50(&vd1);
            VertexData vd2;
            FUN_14029fe50(&vd2);
            ExtractVertexData(apData->pVertices, usIndex0, apData->uiVertexDesc,
                          vd0);
            ExtractVertexData(apData->pVertices, usIndex1, apData->uiVertexDesc,
                          vd1);
            ExtractVertexData(apData->pVertices, usIndex2, apData->uiVertexDesc,
                          vd2);
            _mm_store_ss(&vd0.fEyeData, vDist0);
            _mm_store_ss(&vd1.fEyeData, vDist1);
            _mm_store_ss(&vd2.fEyeData, vDist2);
            if (bBody && bNearBody)
              StoreTriData(vd0, vd1, vd2, apData, 8);
            else if (bLimb && bNearLimb)
              StoreTriData(vd0, vd1, vd2, apData, 0x10);
          }
        }
      } else
        uiIndex += 3;
      if (bBody) {
        if (!bLimb)
          apData->SetTriFlag(uiTri, 1);
      } else if (bLimb)
        apData->SetTriFlag(uiTri, 2);
      bAnyBody |= bBody;
      bAnyLimb |= bLimb;
      ++uiTri;
    }
  }
  return bAnyBody && !bAnyLimb;
}
}   // namespace f4m_140299a10
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("VIRTUAL_PAD16")
#pragma pop_macro("VIRTUAL_PAD4")
