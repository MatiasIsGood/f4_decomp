// src/f4staging/f4blk_1411e0000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1411e40f0
namespace f4m_1411e40f0 {
class BSNavmesh;
class CombatPathingRequest;

struct BSNavmeshTriangle {
  char geometry[0x14];
  unsigned char uiFlags;
  char tail[3];
};

class BSNavmeshData {
public:
  char header[0x28];
  BSNavmeshTriangle *pTriangles;
};

struct BSFastNavmeshTriHandle {
  BSNavmeshData *pNavMesh;
  unsigned short usTriangle;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
};

extern void FUN_142488da0(void *self) throw();
extern void FUN_1424891c0(void *self) throw();

class BSPathingLocation {
public:
  NiPoint3 Location;
  float pad0c;
  char rest[0x20];
  BSPathingLocation() { FUN_142488da0(this); }
  ~BSPathingLocation() { FUN_1424891c0(this); }
  bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation &arRetLocation) const
      throw();
};

struct CombatPathingSearchPolicyStandard {
  CombatPathingRequest *pRequest;
  void *pState;
  bool bReverse;
  bool bAllowExtraRaycasts;
  bool bUseCustomCost;
  bool bPad13;
  bool bAvoidEdges;
  CombatPathingSearchPolicyStandard()
      : pRequest(0), pState(0), bReverse(false), bAllowExtraRaycasts(false),
        bUseCustomCost(true), bPad13(false), bAvoidEdges(false) {}
  void Setup(CombatPathingRequest *apRequest) throw();
};

extern const void *DAT_142d79fc0[];
extern const void *DAT_142d32b08[];

class BSPathing {
public:
  struct CheckLineOfSightFilter {
    const void *const *vtable;
  };
  bool CheckLineOfSightRadius(class BSPathingLocation &arStartLocation,
                              class BSPathingLocation &arGoalLocation,
                              float afRadius,
                              class BSPathingLocation &arOutLocation,
                              CheckLineOfSightFilter *apCenterFilter,
                              CheckLineOfSightFilter *apSideFilter,
                              bool abAllowExtraRaycasts) throw();
};

struct CheckNavmeshPathFilterBase : BSPathing::CheckLineOfSightFilter {
  __forceinline CheckNavmeshPathFilterBase() { vtable = DAT_142d79fc0; }
};

struct CheckNavmeshPathFilter : CheckNavmeshPathFilterBase {
  CombatPathingSearchPolicyStandard policy;
  ~CheckNavmeshPathFilter() { vtable = DAT_142d32b08; }
};

class BSPathingCellManager {
public:
  virtual void Unk00();
  virtual void Unk01();
  virtual void Unk02();
  virtual void Unk03();
  virtual void Unk04();
  virtual void Unk05();
  virtual void Unk06();
  virtual void Unk07();
  virtual void Unk08();
  virtual float GetHeight(const BSPathingLocation &arLocation);
};

class CombatPathingRequestData {
public:
  char header[0xc0];
  float fRadius;
};

extern BSPathing *DAT_1458ceb18;
extern BSPathingCellManager *DAT_145a060e0;

class IPathBuilder {
public:
  virtual ~IPathBuilder();
};

class CombatPathBuilder : public IPathBuilder {
public:
  CombatPathingRequestData *spRequest;
  bool CheckNavmeshPath(BSPathingLocation &arStartLocation,
                        BSPathingLocation &arEndLocation);
};

// src: PC_PDB_2019 0x1411e40f0
bool CombatPathBuilder::CheckNavmeshPath(BSPathingLocation &arStartLocation,
                                         BSPathingLocation &arEndLocation) {
  bool bResult = false;
  BSPathingLocation endLocation;
  BSFastNavmeshTriLocation endPathingLocation;
  CheckNavmeshPathFilter filter;
  filter.policy.Setup(reinterpret_cast<CombatPathingRequest *>(spRequest));
  const bool bAllowExtraRaycasts = filter.policy.bAllowExtraRaycasts;
  const float fRadius = spRequest->fRadius;
  if (DAT_1458ceb18->CheckLineOfSightRadius(
          arStartLocation, arEndLocation, fRadius, endLocation,
          &filter, 0, bAllowExtraRaycasts)) {
    if (endLocation.GetFastNavMeshTriLocation(endPathingLocation)) {
      if (endPathingLocation.pNavMesh->pTriangles[endPathingLocation.usTriangle]
              .uiFlags & 4) {
        float fHeight = DAT_145a060e0->GetHeight(arEndLocation);
        float fMin = arEndLocation.Location.z;
        if (fMin >= fHeight)
          fMin = fHeight;
        if (endPathingLocation.Location.z <= fMin)
          endPathingLocation.Location.z = fMin;
      }
      float fDiff = arEndLocation.Location.z - endPathingLocation.Location.z;
      if (fabsf(fDiff) < 180.0f)
        bResult = true;
    }
  }
  return bResult;
}
}   // namespace f4m_1411e40f0
