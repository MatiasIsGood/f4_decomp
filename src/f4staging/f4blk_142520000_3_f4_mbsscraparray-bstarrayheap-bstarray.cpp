// src/f4staging/f4blk_142520000_3_f4_mbsscraparray-bstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSTSingletonImplicit.h"
#include "BSPathingLocation.h"
#include <intrin.h>

// @f4 0x142523780
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142523780 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSNavmesh;
class BSNavmeshInfo;
class MovementMessage;

template <class T, template<class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *operator->() const { return pPtr; }
  T *pPtr;
};

template <class K, class V> class BSTScrapHashMap;

struct BSFastNavmeshTriHandle {
  BSNavmesh *pNavmesh;
  unsigned short usTriangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
  int iEdgeIndex;
};

extern BSPathingLocation *FUN_142488de0(BSPathingLocation *self, const BSPathingLocation &arOther);
extern BSPathingLocation *FUN_142488e90(BSPathingLocation *self, const BSFastNavmeshTriLocation &arTriLocation);
extern void FUN_1424891c0(BSPathingLocation *self);
extern void FUN_1424892e0(BSPathingLocation *self, const NiPoint3 &arLocation);
extern void FUN_1424893c0(BSPathingLocation *self, unsigned short aiTriIndex);
extern void FUN_142489280(BSPathingLocation *self, const BSNavmeshInfo *apNavMeshInfo);
extern BSPathingLocation &FUN_1424891f0(BSPathingLocation *self, const BSPathingLocation &arLoc);

// Each smoothing location owns its cell until the search leaves its scope.
struct ScopedLocation : BSPathingLocation {
  explicit ScopedLocation(const BSPathingLocation &arOther) { FUN_142488de0(this, arOther); }
  explicit ScopedLocation(const BSFastNavmeshTriLocation &arTriLocation) { FUN_142488e90(this, arTriLocation); }
  ~ScopedLocation() { FUN_1424891c0(this); }
};

class BSPathingNode {
public:
  BSPathingLocation Location;
  BSTSmartPointer<MovementMessage> spActionAtNode;
  NiPoint3 Tangent;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  explicit BSTArray(unsigned int auiReserveSize) {
    InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserveSize, sizeof(T));
  }
  ~BSTArray() {
    T *pItem = static_cast<T *>(this->QBuffer());
    if (pItem) {
      if (size) {
        size_t uiCount = size;
        do {
          pItem->~T();
          ++pItem;
        } while (--uiCount);
      }
      this->Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned int auiIndex) { return static_cast<T *>(this->QBuffer())[auiIndex]; }
  unsigned int GetSize() const { return size; }
  T *GetLast() { return !size ? 0 : &static_cast<T *>(this->QBuffer())[size - 1]; }
  void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  explicit BSScrapArray(unsigned int auiReserveSize) : BSTArray<T, BSScrapArrayAllocator>(auiReserveSize) {}
};

template <class T, unsigned int N> class BSTSmallArray {
public:
  unsigned int uiCapacity;
  union {
    T *pHeapBuffer;
    char LocalBuffer[sizeof(T) * N];
  };
  unsigned int uiSize;
};

class BSVirtualPathingNode {
public:
  BSPathingLocation Location;
  BSTSmartPointer<MovementMessage> spActionAtNode;
};

class BSPathingSolution {
public:
  unsigned int uiRefCount;
  BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
  int iFirstLoadedVirtualNodeIndex;
  int iLastLoadedVirtualNodeIndex;
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
  float fGoalRadius;
  bool bIncompletePath;
  bool bRequestGoalUnused;
};

class IPathBuilderTracker {
public:
  virtual void reserved0();
  virtual void reserved1();
  virtual void reserved2();
  virtual void ReportTriangles(const BSScrapArray<BSFastNavmeshTriLocation> &arNodes,
                                  const BSScrapArray<BSFastNavmeshEdgeHandle> &arLinks);
  void Message(const char *apFormatString, ...);
};
// Separate tracker entry points report errors and warnings.
extern void FUN_1425204f0(IPathBuilderTracker *self, const char *apFormatString, ...);
extern void FUN_1425204b0(IPathBuilderTracker *self, const char *apFormatString, ...);

class NullPathBuilderTracker : public IPathBuilderTracker {};
struct PathFilter {
  virtual ~PathFilter();
  volatile long refCount;
};

struct BSPathSmootherRayCastParams {
  float fCost;
  PathFilter *pFilter;
  bool bCheckHeight;
  bool bUseCost;
  BSPathSmootherRayCastParams() : pFilter(0) {}
  ~BSPathSmootherRayCastParams() {
    PathFilter *p = pFilter;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};

struct IPathSmootherRayCast {
  virtual ~IPathSmootherRayCast();
};
class PathSmootherRayCastUsePreferredTris : public IPathSmootherRayCast {
public:
  PathSmootherRayCastUsePreferredTris(const BSPathSmootherRayCastParams &arParams);
  virtual ~PathSmootherRayCastUsePreferredTris();
  unsigned char rayCastData[0x18];
};

struct BSPathingAvoidNodeArray;
class BSPathingRequest {
public:
  IPathBuilderTracker &GetPathBuilderTracker() const;
  void GetSmoothingParameters(BSPathSmootherRayCastParams &arOutParams) const;

  unsigned char beforeGoal[0x58];
  BSPathingLocation GoalLocation;               // Goal.Location, 0x58
  unsigned char beforeAvoidNodes[0x10];
  BSPathingAvoidNodeArray *spAvoidNodeArray;    // Restrictions.spAvoidNodeArray, 0x98
  unsigned char beforeRetryCount[0x18];
  unsigned short uiRetryCount;                  // SearchParameters.uiRetryCount, 0xb8
  unsigned short uiSearchFlags;                 // SearchParameters.uiFlags
  bool TestSearchFlag(unsigned int bit) const { return ((uiSearchFlags >> bit) & 1) != 0; }
  unsigned char beforeOptionalStarts[0x64];
  BSTArray<int, BSTArrayHeapAllocator> OptionalStartArray;   // 0x120
};

class BSPathing {
public:
  bool PiecewiseSmoothPath(BSPathingRequest &arRequest, BSPathingSolution &arSolution,
                           IPathSmootherRayCast &arPreferredRayCast, const NiPoint3 &arStartLocation,
                           const NiPoint3 &arGoalLocation, BSScrapArray<BSFastNavmeshEdgeHandle> &arBadNodes,
                           const BSScrapArray<BSFastNavmeshTriLocation> &arNodes,
                           const BSScrapArray<BSFastNavmeshEdgeHandle> &arLinks) const;
};
extern BSPathing *DAT_1458ceb18;
extern bool DAT_1438a6c20;
extern unsigned int DAT_1438a6c80;
// The distance check reads its extra radius from memory on each pass.
extern const float DAT_142c4b1d0;

// BSNavmesh::QNavmeshInfo
extern BSNavmeshInfo *FUN_1424acdf0(const BSNavmesh *self);
// `anonymous namespace'::AddLoadedPathMeshes
extern void FUN_142527840(BSScrapArray<const BSNavmeshInfo *> &arOutAllowedMeshesA,
                          const BSPathingSolution &arPathSoFar, unsigned int auiFirstLoadedVirtualNode,
                          unsigned int auiLastLoadedVirtualNode,
                          const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> > &aspLoadedNavmeshes);
// `anonymous namespace'::AddConnectedPreferredMeshes
extern void FUN_1425279d0(BSScrapArray<const BSNavmeshInfo *> &arOutAllowedMeshesA,
                          const BSNavmeshInfo &arOriginInfo, const NiPoint3 &arOrigin,
                          const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> > &aspLoadedNavmeshes);
// `anonymous namespace'::UseAllLoadedNavmeshes
extern void FUN_142527b60(BSScrapArray<const BSNavmeshInfo *> &arOutAllowedMeshesA,
                          const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> > &aspLoadedNavmeshes);
// `anonymous namespace'::CheckEndLocationAgainstHighLevelPath
enum CHECK_END_LOCATION_RESULT { CHECK_END_FAR, CHECK_END_CLOSE, CHECK_END_WITHIN_RADIUS };
extern CHECK_END_LOCATION_RESULT FUN_142527cb0(const BSPathingRequest &arRequest,
                                               const BSPathingSolution &arPathSoFar,
                                               unsigned int auiLastLoadedVirtualNode,
                                               const NiPoint3 &arEndLocation, float afAdditionalRadius);
// `anonymous namespace'::MakePathFromNodeCenters
extern void FUN_142527e80(const BSScrapArray<BSFastNavmeshTriLocation> &arNodes, BSPathingSolution &arPathSoFar);

class IPathBuilder {
public:
  virtual ~IPathBuilder();
};

class BSPathBuilder : public IPathBuilder {
  enum ADD_NODES_FROM_NAVMESH_RESULT {
    ADD_NODES_NONE = -1,
    ADD_NODES_SUCCESS = 0,
    ADD_NODES_INCOMPLETE = 1,
    ADD_NODES_FAILED = 2
  };

  bool TryBuildStraightPath(BSPathingLocation &aStartLocation, BSPathingLocation &aGoalLocation);
  bool RunNavMeshSearch(BSPathingLocation &aStartLocation, BSPathingLocation &aGoalLocation,
                        const BSScrapArray<BSFastNavmeshEdgeHandle> &arBadNodes,
                        BSScrapArray<BSFastNavmeshTriLocation> &aNodes,
                        BSScrapArray<BSFastNavmeshEdgeHandle> &aLinks,
                        const BSScrapArray<const BSNavmeshInfo *> &arDetailedPathInfos);
  ADD_NODES_FROM_NAVMESH_RESULT
  AddNodesFromNavMesh(BSPathingLocation &aStartLocation, BSPathingLocation &aGoalLocation,
                      unsigned int aiFirstVirtualNodeIndex, unsigned int aiLastVirtualNodeIndex,
                      const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> > &aspLoadedNavmeshes);
  IPathBuilderTracker &GetTracker() {
    return spRequest.pPtr ? spRequest->GetPathBuilderTracker()
                          : BSTSingletonImplicit<NullPathBuilderTracker>::QInstance();
  }

  BSPathingLocation StartLocation;
  BSTSmartPointer<BSPathingRequest> spRequest;
  BSTSmartPointer<BSPathingSolution> spSolution;
  ScrapHeap *pScrapHeap;
  bool bPathUpdate;
};

// src: PC_PDB_2019 0x142523780
BSPathBuilder::ADD_NODES_FROM_NAVMESH_RESULT BSPathBuilder::AddNodesFromNavMesh(
    BSPathingLocation &aStartLocation, BSPathingLocation &aGoalLocation, unsigned int aiFirstVirtualNodeIndex,
    unsigned int aiLastVirtualNodeIndex,
    const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> > &aspLoadedNavmeshes) {
  ADD_NODES_FROM_NAVMESH_RESULT eResult = ADD_NODES_NONE;
  if (DAT_1438a6c20 && !spRequest->spAvoidNodeArray && !(spRequest->GoalLocation.uiClientData & 0xC)) {
    GetTracker().Message("Running straight-line check first");
    if (TryBuildStraightPath(aStartLocation, aGoalLocation)) {
      GetTracker().Message("Straight-line check succeeded");
      eResult = ADD_NODES_SUCCESS;
    } else {
      GetTracker().Message("Straight-line check failed, using navmesh search");
    }
  }
  if (eResult == ADD_NODES_NONE) {
    GetTracker().Message("Running navmesh search");

    BSScrapArray<BSFastNavmeshEdgeHandle> BadNodes(32);
    unsigned short usNumPasses = spRequest->uiRetryCount;
    if (usNumPasses > 5)
      usNumPasses = 5;
    else if (usNumPasses < 1)
      usNumPasses = 1;
    BSScrapArray<const BSNavmeshInfo *> detailedPathInfos(spSolution->VirtualPathingNodes.uiSize);

    const unsigned short iNumPasses = usNumPasses;
    bool bDone = false;
    for (unsigned short usPass = 0; usPass < iNumPasses; ++usPass) {
      if (bDone)
        break;
      GetTracker().Message("Pass %u of %u", usPass, iNumPasses);
      BSScrapArray<BSFastNavmeshTriLocation> nodes(32);
      BSScrapArray<BSFastNavmeshEdgeHandle> links(32);
      ScopedLocation smoothingStartLocation(aStartLocation);
      ScopedLocation smoothingGoalLocation(aGoalLocation);
      bool bAttemptSmoothing = true;

      if (usPass == 0) {
        FUN_142527840(detailedPathInfos, *spSolution.pPtr, aiFirstVirtualNodeIndex, aiLastVirtualNodeIndex,
                      aspLoadedNavmeshes);
        if (detailedPathInfos.size == 0) {
          FUN_142527b60(detailedPathInfos, aspLoadedNavmeshes);
        } else if (detailedPathInfos.size <= DAT_1438a6c80) {
          const BSNavmeshInfo *pStartInfo = detailedPathInfos[0];
          const BSNavmeshInfo *pGoalInfo = detailedPathInfos[detailedPathInfos.size - 1];
          if (pStartInfo && pGoalInfo) {
            FUN_1425279d0(detailedPathInfos, *pStartInfo, aStartLocation.Location, aspLoadedNavmeshes);
            FUN_1425279d0(detailedPathInfos, *pGoalInfo, aGoalLocation.Location, aspLoadedNavmeshes);
          }
        }
      } else if (usPass == 1) {
        FUN_142527b60(detailedPathInfos, aspLoadedNavmeshes);
      }

      if (detailedPathInfos.size == 0) {
        bAttemptSmoothing = false;
        eResult = ADD_NODES_FAILED;
        FUN_1425204f0(&GetTracker(), "Search did not find any loaded navmeshes to use for detailed path");
        bDone = true;
      } else {
        bool bSearchSucceeded =
            RunNavMeshSearch(aStartLocation, aGoalLocation, BadNodes, nodes, links, detailedPathInfos);
        if (bSearchSucceeded)
          GetTracker().Message("Triangle search succeeded and returned %u triangles", nodes.GetSize());
        else
          GetTracker().Message("Triangle search failed, but returned %u triangles", nodes.GetSize());

        if (nodes.GetSize()) {
          if (spRequest->OptionalStartArray.size > 0) {
            FUN_1424892e0(&smoothingStartLocation, nodes[0].Location);
            FUN_1424893c0(&smoothingStartLocation, nodes[0].usTriangle);
            FUN_142489280(&smoothingStartLocation, FUN_1424acdf0(nodes[0].pNavmesh));
          }
          ScopedLocation lastLoc(nodes[nodes.GetSize() - 1]);
          if (!bSearchSucceeded) {
            CHECK_END_LOCATION_RESULT eEnd = FUN_142527cb0(*spRequest.pPtr, *spSolution.pPtr,
                                                           aiLastVirtualNodeIndex, lastLoc.Location, DAT_142c4b1d0);
            if (eEnd == CHECK_END_WITHIN_RADIUS) {
              FUN_1424891f0(&smoothingGoalLocation, lastLoc);
              GetTracker().Message("Incomplete triangle path ends within goal radius, will attempt to smooth it");
            } else if (eEnd == CHECK_END_CLOSE) {
              GetTracker().Message("Incomplete triangle path is close to goal radius, will attempt to smooth it");
            } else if (usPass == 0) {
              bAttemptSmoothing = false;
              FUN_1425204b0(&GetTracker(), "Triangle Search failed, will try to use more navmeshes");
            } else {
              bDone = true;
              FUN_1425204f0(&GetTracker(), "Triangle search failed and incomplete path ends too far from goal point");
            }
          }
        } else {
          bAttemptSmoothing = false;
          if (usPass == 0) {
            FUN_1425204b0(&GetTracker(),
                          "Triangle Search failed and returned 0 triangles, will try to use more navmeshes");
          } else {
            eResult = ADD_NODES_FAILED;
            bDone = true;
            FUN_1425204f0(&GetTracker(), "Triangle search failed and returned 0 triangles");
          }
        }
        GetTracker().ReportTriangles(nodes, links);
      }
      bDone = bDone || usPass == iNumPasses - 1;

      if (bAttemptSmoothing) {
        GetTracker().Message("Running Pathsmoother");
        unsigned int uiPrevNodeCount = spSolution->CurrentPathingNodes.size;
        unsigned int uiPrevBadNodeCount = BadNodes.GetSize();
        bool bSmoothed;
        {
          BSPathSmootherRayCastParams params;
          spRequest->GetSmoothingParameters(params);
          PathSmootherRayCastUsePreferredTris preferredRayCast(params);
          bSmoothed = DAT_1458ceb18->PiecewiseSmoothPath(*spRequest.pPtr, *spSolution.pPtr, preferredRayCast,
                                                         smoothingStartLocation.Location,
                                                         smoothingGoalLocation.Location, BadNodes, nodes, links);
        }
        if (bSmoothed)
          GetTracker().Message("Path Smoothing completed");
        else
          FUN_1425204b0(&GetTracker(), "Path Smoothing failed and returned %u bad nodes", BadNodes.GetSize());

        if (spSolution->CurrentPathingNodes.size > 1) {
          BSPathingNode *pLastNode = spSolution->CurrentPathingNodes.GetLast();
          if (FUN_142527cb0(*spRequest.pPtr, *spSolution.pPtr, aiLastVirtualNodeIndex, pLastNode->Location.Location,
                            0.0f) == CHECK_END_WITHIN_RADIUS) {
            bDone = true;
            eResult = ADD_NODES_SUCCESS;
            if (!bSmoothed)
              GetTracker().Message("End of smoothed path is within goal radius, path completed");
          } else if (!bDone && (usPass <= 0 || BadNodes.GetSize() > uiPrevBadNodeCount)) {
            bDone = false;
            while (spSolution->CurrentPathingNodes.size != uiPrevNodeCount) {
              BSPathingSolution *solution = spSolution.pPtr;
              solution->CurrentPathingNodes.Remove(solution->CurrentPathingNodes.size - 1, 1);
            }
            GetTracker().Message("Trying the search again");
          } else {
            bDone = true;
            if (spRequest->uiSearchFlags & 1) {
              eResult = ADD_NODES_INCOMPLETE;
              FUN_1425204b0(&GetTracker(), "End of smoothed path is NOT within goal radius, path is incomplete");
            } else {
              while (spSolution->CurrentPathingNodes.size != uiPrevNodeCount) {
                BSPathingSolution *solution = spSolution.pPtr;
                solution->CurrentPathingNodes.Remove(solution->CurrentPathingNodes.size - 1, 1);
              }
              eResult = ADD_NODES_FAILED;
              FUN_1425204f0(&GetTracker(), "End of smoothed path is NOT within goal radius, and incomplete paths "
                                           "are not allowed, path failed");
            }
          }
        } else if (bDone) {
          if (spRequest->TestSearchFlag(2)) {
            FUN_142527e80(nodes, *spSolution.pPtr);
            if (spSolution->CurrentPathingNodes.size > 1) {
              BSPathingNode *pLastNode = spSolution->CurrentPathingNodes.GetLast();
              FUN_1425204b0(&GetTracker(), "Smoothing failed but request allows ignoring it, using triangle centers");
              if (FUN_142527cb0(*spRequest.pPtr, *spSolution.pPtr, aiLastVirtualNodeIndex,
                                pLastNode->Location.Location, 0.0f) == CHECK_END_WITHIN_RADIUS) {
                eResult = ADD_NODES_SUCCESS;
                GetTracker().Message("Last triangle center is within goal radius, path succeeded");
              } else if (spRequest->uiSearchFlags & 1) {
                eResult = ADD_NODES_INCOMPLETE;
                FUN_1425204b0(&GetTracker(), "Last triangle center is NOT within goal radius, path incomplete");
              } else {
                while (spSolution->CurrentPathingNodes.size != uiPrevNodeCount) {
                  BSPathingSolution *solution = spSolution.pPtr;
                  solution->CurrentPathingNodes.Remove(solution->CurrentPathingNodes.size - 1, 1);
                }
                eResult = ADD_NODES_FAILED;
                FUN_1425204f0(&GetTracker(), "Last triangle center is NOT within goal radius, and incomplete paths "
                                             "are not allowed, path failed");
              }
            } else {
              eResult = ADD_NODES_FAILED;
              FUN_1425204f0(&GetTracker(), "No triangle path, Smoothing Failed");
            }
          } else {
            eResult = ADD_NODES_FAILED;
            FUN_1425204f0(&GetTracker(), "Smoothing Failed, no more attempts");
          }
        }
      }
    }
  }
  return eResult;
}
}   // namespace f4m_142523780
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
