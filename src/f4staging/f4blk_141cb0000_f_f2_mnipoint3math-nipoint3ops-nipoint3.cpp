// src/f4staging/f4blk_141cb0000_f_f2_mnipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"

// @f4 0x141cbf290
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141cbf290 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiCloningProcess;
class NiControllerManager;
class NiNode;
class NiObjectGroup;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSDynamicTriShape;
class BSMultiBoundShape;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;

// src: PDB 1.10.155 (virtual slots 0 to 39, the reference count)
// src: PDB 1.10.155 (members, Distance)
class NiPlane
{
public:
    float Distance(const NiPoint3& point) const { return m_kNormal.Dot(point) - m_fConstant; }

    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: PDB 1.10.155 (members, GetPlane)
class NiFrustumPlanes
{
public:
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBasePlaneStates;
    unsigned int m_Pad[2];

    const NiPlane& GetPlane(unsigned int uiPlane) const { return m_akCullingPlanes[uiPlane]; }
};

// src: PDB 1.10.155 (enumerators)
class BSMultiBoundShape
{
public:
    enum BSMBCullResult
    {
        BS_CULL_UNTESTED = 0,
        BS_CULL_VISIBLE = 1,
        BS_CULL_CULLED = 2,
        BS_CULL_OCCLUDED = 3
    };
};

// src: PDB 1.10.155 (base, members, slots 40 and 41)
class BSOcclusionShape : public NiObject
{
public:
    virtual bool GetIsPlane() = 0;  // slot 40
    virtual bool GetIsBox() = 0;  // slot 41

    static bool TestLineSegmentAllPlanes(NiPoint3& kStart, NiPoint3& kEnd, const NiPlane& kPlane, const NiFrustumPlanes& kPlanes);
    static bool TestQuadVisible(const NiFrustumPlanes& aViewPlanes, NiPoint3* apQuadPoints, bool* apEdgeDisabled);

private:
    NiPoint3A kCenter;
    NiMatrix3 kRotation;
    BSMultiBoundShape::BSMBCullResult kCullResult;
    bool bDirtyVertices;
};

// src: PC_PDB_2019 0x141cbf290
__forceinline bool Cond_1(unsigned int uiBit, const NiFrustumPlanes& aViewPlanes, unsigned int& uiCrossed)
{
    return (uiBit & aViewPlanes.m_uiActivePlanes) && (uiBit & uiCrossed);
}

bool BSOcclusionShape::TestQuadVisible(const NiFrustumPlanes& aViewPlanes, NiPoint3* apQuadPoints, bool* apEdgeDisabled)
{
    NiPoint3 kRayEnd;
    const int uipair[4][2] = { { 0, 1 }, { 3, 2 }, { 0, 3 }, { 2, 1 } };
    {
      unsigned int ivertNegativeFlag[4];
      ivertNegativeFlag[0] = ivertNegativeFlag[1] = ivertNegativeFlag[2] = ivertNegativeFlag[3] = 0;

      union { unsigned int uiPlaneBit; unsigned char pad_1[12]; }; uiPlaneBit = 1;
      for (int iPlane = 0; iPlane < 6; ++iPlane, uiPlaneBit <<= 1)
      {
          if (aViewPlanes.m_uiActivePlanes & uiPlaneBit)
          {
              const NiPlane& kPlane = aViewPlanes.m_akCullingPlanes[iPlane];
              bool bAllNegative = true;
              for (int iVertex = 0; iVertex < 4; ++iVertex)
              {
                  if (kPlane.Distance(apQuadPoints[iVertex]) >= 0.0f)
                      bAllNegative = false;
                  else
                      ivertNegativeFlag[iVertex] = ivertNegativeFlag[iVertex] | (1 << iPlane);
              }
              if (bAllNegative)
                  return false;
          }
      }

      for (int iEdge = 0; iEdge < 4; ++iEdge)
      {
          unsigned int uiStart = uipair[iEdge][0];
          unsigned int uiEnd = uipair[iEdge][1];
          unsigned int uiEndFlag = ivertNegativeFlag[uiEnd];
          unsigned int uiStartFlag = ivertNegativeFlag[uiStart];
          apEdgeDisabled[iEdge] = (uiEndFlag & uiStartFlag) != 0;
          if (apEdgeDisabled[iEdge])
              continue;

        
          bool bIntersects = true;
          unsigned int uiCrossed = uiStartFlag ^ uiEndFlag;
          if ((uiCrossed & uiCrossed))
          {
              const NiPoint3& kStart = apQuadPoints[uiStart];
              NiPoint3 kDirection = apQuadPoints[uiEnd] - kStart;
              bIntersects = false;
              unsigned int uiBit = 1;
              for (unsigned int uiPlane = 0; uiPlane < 6 && !bIntersects; ++uiPlane, uiBit <<= 1)
              {
                  if (Cond_1(uiBit, aViewPlanes, uiCrossed))
                  {
                      const NiPlane& kPlane = aViewPlanes.m_akCullingPlanes[uiPlane];
                      NiPoint3 kOnPlane = kPlane.m_kNormal * kPlane.m_fConstant;
                      float fDenominator = kPlane.m_kNormal.Dot(kDirection);
                      if (fDenominator != 0.0f)
                      {
                          float fFraction = kPlane.m_kNormal.Dot(kOnPlane - kStart) / fDenominator;
                          if (fFraction >= 0.0f && fFraction <= 1.0f)
                          {
                              NiPoint3 kHit = kDirection * fFraction + kStart;
                              unsigned int uiOtherBit = 1;
                              bool bInside = true;
                              for (unsigned int uiOther = 0; uiOther < 6 && bInside; ++uiOther, uiOtherBit <<= 1)
                              {
                                  if ((uiOtherBit & aViewPlanes.m_uiActivePlanes) && uiOther != uiPlane && aViewPlanes.m_akCullingPlanes[uiOther].Distance(kHit) < 0.0f)
                                      bInside = false;
                              }
                              bIntersects = bInside;
                          }
                      }
                  }
              }
          }
          apEdgeDisabled[iEdge] = !bIntersects;
      }
    }

    if (!apEdgeDisabled[0] || !apEdgeDisabled[1] || !apEdgeDisabled[2] || !apEdgeDisabled[3])
        return true;

    bool bVisible = false;
    const NiPlane& kNearPlane = aViewPlanes.m_akCullingPlanes[0];
    NiPoint3 kRayStart;
    
    NiPoint3 kRayDirection;
    kRayStart = kNearPlane.m_kNormal * kNearPlane.m_fConstant;
    kRayEnd = kRayStart + kNearPlane.m_kNormal;
    kRayDirection = kRayEnd - kRayStart;
    NiPoint3 kQuadNormal = (apQuadPoints[1] - apQuadPoints[0]).UnitCross(apQuadPoints[2] - apQuadPoints[1]);
    float fDenominator = kQuadNormal.Dot(kRayDirection);
    if (fDenominator != 0.0f)
    {
        float fFraction = kQuadNormal.Dot(apQuadPoints[0] - kRayStart) / fDenominator;
        if (fFraction > 0.0f)
        {
            NiPoint3 kHit = kRayDirection * fFraction + kRayStart;
            NiPoint3 kCenter = (apQuadPoints[0] + apQuadPoints[1] + apQuadPoints[2] + apQuadPoints[3]) * 0.25f;
            NiPoint3 kOffset = kHit - kCenter;
            NiPoint3 kSecondSide = apQuadPoints[2] - apQuadPoints[1];
            float fSecondLength = kSecondSide.UnitizeGetLength();
            float fSecondDistance = fabsf(kSecondSide.Dot(kOffset));
            NiPoint3 kFirstSide = apQuadPoints[1] - apQuadPoints[0];
            float fFirstLength = kFirstSide.UnitizeGetLength();
            float fFirstDistance = fabsf(kFirstSide.Dot(kOffset));
            bVisible = fSecondDistance <= fSecondLength * 0.5f && fFirstDistance <= fFirstLength * 0.5f;
        }
    }

    if (!bVisible)
    for (int iPlane = 2; iPlane < 6 && !bVisible; ++iPlane)
    {
        if (TestLineSegmentAllPlanes(apQuadPoints[0], apQuadPoints[2], aViewPlanes.GetPlane(iPlane), aViewPlanes)
            || TestLineSegmentAllPlanes(*(1 + apQuadPoints), apQuadPoints[3], aViewPlanes.GetPlane(iPlane), aViewPlanes))
            bVisible = true;
    }
    return bVisible;
}
}   // namespace f4m_141cbf290
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
