// src/f4staging/f4blk_142480000_d_f5_mbsscraparray-bstarray-nipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSPathingLocation.h"
#include "BSReadWriteLock.h"
#include <intrin.h>

// @f4 0x14248d2e0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14248d2e0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// The thread's current memory context id (thread-local, +0x9c0 in the TLS block; no symbol in the map).
extern __declspec(thread) unsigned DAT_146a8c9c0;

// Scoped memory context: sets the id and restores the previous one.
// Q14: the accessor pair below is one of several equivalent spellings; this one was kept because the symbol keys it
// produces give the game's operand order in the first distance sum (see notes.md).
inline unsigned GetMemoryContext() { return DAT_146a8c9c0; }
inline void SetMemoryContext(unsigned auiContext) { DAT_146a8c9c0 = auiContext; }
struct BSMemoryContextScope {
  explicit BSMemoryContextScope(unsigned auiContext) : uiPrevious(GetMemoryContext()) { SetMemoryContext(auiContext); }
  ~BSMemoryContextScope() { SetMemoryContext(uiPrevious); }
  unsigned uiPrevious;
};

// bscore/bstarray.h: the kit declares the allocators and BSTArrayBase; the array template itself is written here.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  explicit BSTArray(unsigned auiReserveSize) {
    InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserveSize, sizeof(T));
  }
  ~BSTArray() {
    if (QBuffer()) {
      Deallocate();
      size = 0;
    }
  }
  T& operator[](unsigned auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }
  void Clear() {
    if (QBuffer())
      size = 0;
  }
  void Remove(unsigned aiIndex, unsigned aiHowMany) {
    if (aiHowMany == size) {
      Clear();
    } else {
      MoveItems(QBuffer(), aiIndex, aiIndex + aiHowMany, size - aiHowMany - aiIndex, sizeof(T));
      size -= aiHowMany;
    }
  }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  BSScrapArray() {}
  explicit BSScrapArray(unsigned auiReserveSize) : BSTArray<T, BSScrapArrayAllocator>(auiReserveSize) {}
};

// bssystem/bstsmartpointer.h (the class key and member name are the PDB's; the count accessors are written here)
struct BSIntrusiveRefCounted {
  unsigned IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
  unsigned DecRefCount() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
  unsigned uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
  static void Acquire(T* apPtr) { apPtr->IncRefCount(); }
  static void Release(T* apPtr) {
    if (apPtr->DecRefCount() == 0)
      delete apPtr;
  }
};

template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
  BSTSmartPointer() : pPtr(0) {}
  BSTSmartPointer(T* apPtr) : pPtr(apPtr) {
    if (pPtr)
      RefManager<T>::Acquire(pPtr);
  }
  ~BSTSmartPointer() {
    T* pOld = pPtr;
    if (pOld && pOld->DecRefCount() == 0)
      delete pOld;
  }
  T& operator*() const { return *pPtr; }
  T* operator->() const { return pPtr; }
  operator T*() const { return pPtr; }
  T* pPtr;
};

// gamebryo/corelibs/nimain/nismartpointer.h
template <class T>
class NiPointer {
public:
  NiPointer(T* apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer& operator=(const NiPointer& arPtr) {
    T* pOld = m_pObject;
    if (pOld != arPtr.m_pObject) {
      if (arPtr.m_pObject)
        arPtr.m_pObject->IncRefCount();
      m_pObject = arPtr.m_pObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  T* m_pObject;
};

class NiPoint2 {
public:
  NiPoint2(float afX, float afY) : x(afX), y(afY) {}
  float x;
  float y;
};

class BSNavmeshInfo;
class BSPathingAvoidNode;

class BSNavmesh : public BSIntrusiveRefCounted {
public:
  virtual ~BSNavmesh();
  bool GetEdgeVertices(unsigned short ausTriIndex, int aiEdgeIndex, NiPoint3* apRetVert1, NiPoint3* apRetVert2);
};

struct BSFastNavmeshTriHandle {
  BSNavmesh* pNavMesh;
  unsigned short usTriangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  BSFastNavmeshTriLocation(BSNavmesh* apNavMesh, unsigned short ausTriangle, const NiPoint3& arLocation)
      : Location(arLocation) {
    pNavMesh = apNavMesh;
    usTriangle = ausTriangle;
  }
  NiPoint3 Location;
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
  bool GetEdgeVertices(NiPoint3* apRetVert1, NiPoint3* apRetVert2) const {
    return pNavMesh->GetEdgeVertices(usTriangle, iEdge, apRetVert1, apRetVert2);
  }
  int iEdge;
};

// bscore/bstarray.h: BSTArrayRefCounted<T, Allocator>, the array then its count
template <class T, class Allocator>
class BSTArrayRefCounted : public BSTArray<T, Allocator> {
public:
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
  void DecRefCount();
  unsigned uiRefCount;
};
class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator> {};

// bspathfinding/bspathingrequest.h (0x140): only the member this function touches is named
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  BSPathingRequest();
  virtual ~BSPathingRequest();
  char Start_Goal[0x88];                                  // 0x10: Start, Goal
  struct BSPathingRestrictions {
    NiPointer<BSPathingAvoidNodeArray> spAvoidNodeArray;  // 0x98
    char AreaRestrictions[0x10];
  } Restrictions;
  char rest[0x140 - 0xb0];
};

// bscore/bstsmallarray.h
class BSTSmallArrayHeapAllocatorCore {
public:
  void Deallocate();
  void* QBuffer() { return bLocal ? static_cast<void*>(Local) : pHeap; }
  unsigned uiAllocSize : 31;
  unsigned bLocal : 1;
  union {
    void* pHeap;
    char Local[1];
  };
};
template <int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
  char LocalRest[N - 8];
};

template <> BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256> >::~BSTArray();

class BSPathingLockData : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingLockData();
};

// The filter set BuildNodePath takes: layout from the destructor inlined in this function.
struct NavmeshSearchHighLevelSolutionFilter {
  const BSScrapArray<const BSNavmeshInfo*>& rHighLevelSolution;
  BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256> > LockMeshes;
};
struct NavmeshSearchLedgeFilter {
  bool bAllowLedges;
};
struct NavmeshSearchDistFromCenterFilter {
  const NiPoint3* pCenter;
  float fSqrRadius;
};
struct NavmeshSearchDoorFilter {
  BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spActorLockData;
  bool bCanOpenDoors;
  bool bIgnoreLocks;
};
struct NavmeshSearchBadNodeFilter {
  const BSScrapArray<BSFastNavmeshEdgeHandle>* pBadNodes;
  float fBadNodeCostMultiplier;
};
struct NavmeshSearchTriangleFlagFilter {
  BSTArray<unsigned __int64, BSTSmallArrayHeapAllocator<64> > Flags;
  unsigned uiMustHaveFlags;
  unsigned uiCantHaveFlags;
};
struct NavmeshSearchAvoidNodeFilter {
  NiPointer<BSPathingAvoidNodeArray> spAvoidNodes;
};
struct NavmeshSearchEdgeLengthFilter {
  float fMaxEdgeLength;
};
struct INavmeshSearchFilterSet {
  virtual ~INavmeshSearchFilterSet();
};
struct BSNavmeshSearchFilters : INavmeshSearchFilterSet {
  BSNavmeshSearchFilters(const BSPathingRequest& arRequest, const BSScrapArray<const BSNavmeshInfo*>& arHighLevelSolution,
                         const BSScrapArray<BSFastNavmeshEdgeHandle>& arBadNodes);
  NavmeshSearchHighLevelSolutionFilter HighLevelSolutionFilter;
  NavmeshSearchLedgeFilter LedgeFilter;
  NavmeshSearchDistFromCenterFilter DistFromCenterFilter;
  NavmeshSearchDoorFilter DoorFilter;
  NavmeshSearchBadNodeFilter BadNodeFilter;
  NavmeshSearchTriangleFlagFilter TriangleFlagsFilter;
  NavmeshSearchAvoidNodeFilter AvoidNodeFilter;
  NavmeshSearchEdgeLengthFilter EdgeLengthFilter;
};

class BSNavmeshSearch {
public:
  BSNavmeshSearch();
  virtual ~BSNavmeshSearch();
  bool BuildNodePath(const BSFastNavmeshTriLocation& arStartNode, const BSFastNavmeshTriLocation& arGoalNode,
                     BSScrapArray<BSFastNavmeshTriLocation>& arReturnNodeArray,
                     BSScrapArray<BSFastNavmeshEdgeHandle>& arReturnLinkArray, INavmeshSearchFilterSet& arFilters,
                     const BSScrapArray<BSFastNavmeshTriLocation>* apOptionalStartsArray);
  char Search[0x1b0];
};

// A class with static members, as the map's decorated names say (the PDB prints them the same way).
class BSNavmeshMath {
public:
static bool LineSegmentToLine2DIntersection(const NiPoint3& arSegment1, const NiPoint3& arSegment2, const NiPoint3& arLine1,
                                     const NiPoint3& arLine2, NiPoint3* apReturnIntersection);
static bool Find2DIntersection(const NiPoint2& aSegment1Start, const NiPoint2& aSegment1End, const NiPoint2& aSegment2Start,
                        const NiPoint2& aSegment2End);
};

// The kit's BSPathingLocation and BSReadWriteLock are data only: their members are called by address.
extern bool FUN_142489f90(BSPathingLocation* apThis);  // BSPathingLocation::ResolveToClosestNavmeshAndTriangle
extern bool FUN_1424898f0(const BSPathingLocation* apThis,
                          BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arRetNavMesh,
                          unsigned short& arRetTriangle);  // BSPathingLocation::GetNavMeshAndTriangle
extern void FUN_141b10930(BSReadWriteLock* apThis);       // BSReadWriteLock::LockForRead
// AllocateSufficient<BSFastNavmeshTriLocation,BSScrapArrayAllocator>: called by address because the shared map names
// it with a stand-in argument type (BSFastNavmeshTriLocationArrayScrap), not the PDB's template signature.
extern void FUN_140781ac0(BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>& arArray, unsigned auiNumToAdd);

// The game calls its kept copy of Remove for the node array and inlines the link array's.
template <> void BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany);

// bspathfinding/bspathing.h (0x38)
class BSPathing {
public:
  virtual ~BSPathing();
  virtual void Slot1();
  virtual void Slot2();
  // slot 3: fills the array with every loaded navmesh info (name not in the PDB facts; the call site fixes the slot)
  virtual void GetAllLoadedNavMeshInfos(BSScrapArray<const BSNavmeshInfo*>& arInfos);

  bool ComputeApproximatePathingDistance(BSPathingLocation& aStartLocation, BSPathingLocation& aGoalLocation,
                                         BSPathingAvoidNodeArray* apAvoidNodeArray, float* apReturnDistance,
                                         BSScrapArray<BSFastNavmeshTriLocation>* apReturnNodes);
  void UnlockExpiredNavMeshesForRead();

  char DefaultTriangleFilter[0x10];  // 0x8
  char ExpiredNavmeshArray[0x18];    // 0x18
  BSReadWriteLock ExpiredNavmeshLock;  // 0x30
};
// BSTSingletonExplicit<BSPathing>'s instance pointer (no symbol in the map)
extern BSPathing* DAT_1458ceb18;

// Holds the expired-navmesh read lock for a scope.
struct BSPathingExpiredNavmeshReadLock {
  BSPathingExpiredNavmeshReadLock() { FUN_141b10930(&DAT_1458ceb18->ExpiredNavmeshLock); }
  ~BSPathingExpiredNavmeshReadLock() { DAT_1458ceb18->UnlockExpiredNavMeshesForRead(); }
};

// src: PC_PDB_2019 0x14248d2e0
bool BSPathing::ComputeApproximatePathingDistance(BSPathingLocation& aStartLocation, BSPathingLocation& aGoalLocation,
                                                  BSPathingAvoidNodeArray* apAvoidNodeArray, float* apReturnDistance,
                                                  BSScrapArray<BSFastNavmeshTriLocation>* apReturnNodes) {
  BSMemoryContextScope context(0x47);
  bool bResult = false;
  if (!FUN_142489f90(&aStartLocation)) {
    if (apReturnDistance)
      *apReturnDistance = (aGoalLocation.Location - aStartLocation.Location).Length();
    bResult = !FUN_142489f90(&aGoalLocation);
  } else if (!FUN_142489f90(&aGoalLocation)) {
    if (apReturnDistance)
      *apReturnDistance = (aGoalLocation.Location - aStartLocation.Location).Length();
  } else {
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spStartNavMesh;
    unsigned short sstartTri = 0xffff;
    if (!FUN_1424898f0(&aStartLocation, spStartNavMesh, sstartTri)) {
      if (apReturnDistance)
        *apReturnDistance = (aGoalLocation.Location - aStartLocation.Location).Length();
    } else {
      BSFastNavmeshTriLocation startNode(spStartNavMesh, sstartTri, aStartLocation.Location);
      BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spGoalNavMesh;
      unsigned short sgoalTri = 0xffff;
      if (!FUN_1424898f0(&aGoalLocation, spGoalNavMesh, sgoalTri)) {
        if (apReturnDistance)
          *apReturnDistance = (aGoalLocation.Location - aStartLocation.Location).Length();
      } else {
        BSFastNavmeshTriLocation goalNode(spGoalNavMesh, sgoalTri, aGoalLocation.Location);
        BSPathingExpiredNavmeshReadLock expiredLock;
        BSScrapArray<BSFastNavmeshTriLocation> localNodes;
        BSScrapArray<BSFastNavmeshTriLocation>* nodes = apReturnNodes ? apReturnNodes : &localNodes;
        nodes->Clear();
        FUN_140781ac0(*nodes, 32);
        BSScrapArray<BSFastNavmeshEdgeHandle> links(32);
        BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest(new BSPathingRequest);
        spRequest->Restrictions.spAvoidNodeArray = apAvoidNodeArray;
        BSScrapArray<const BSNavmeshInfo*> allLoadedInfos;
        GetAllLoadedNavMeshInfos(allLoadedInfos);
        BSScrapArray<BSFastNavmeshEdgeHandle> ignoreBadNodes;
        BSNavmeshSearchFilters filters(*spRequest, allLoadedInfos, ignoreBadNodes);
        BSNavmeshSearch search;
        // Q14: the named result is the second half of the operand-order tie described at BSMemoryContextScope.
        bool bFoundPath = search.BuildNodePath(startNode, goalNode, *nodes, links, filters, 0);
        if (!bFoundPath) {
          if (apReturnDistance)
            *apReturnDistance = (aGoalLocation.Location - aStartLocation.Location).Length();
        } else {
          (*nodes)[0].Location = aStartLocation.Location;
          if (nodes->size > 1)
            (*nodes)[nodes->size - 1].Location = aGoalLocation.Location;
          if (nodes->size > 2 && (apReturnDistance || apReturnNodes)) {
            for (unsigned i = 0; i < nodes->size - 2; ++i) {
              NiPoint3 startNodeCenter = (*nodes)[i].Location;
              NiPoint3 testEdge1;
              NiPoint3 testEdge2;
              links[i].GetEdgeVertices(&testEdge1, &testEdge2);
              bool bClear = true;
              unsigned j = i + 2;
              for (; j < nodes->size && bClear; ++j) {
                NiPoint3 nodeCenter = (*nodes)[j].Location;
                NiPoint3 parentEdge1;
                NiPoint3 parentEdge2;
                links[j - 1].GetEdgeVertices(&parentEdge1, &parentEdge2);
                NiPoint3 intersection;
                if (BSNavmeshMath::LineSegmentToLine2DIntersection(parentEdge1, parentEdge2, startNodeCenter,
                                                                   testEdge1, &intersection))
                  testEdge1 = intersection;
                else
                  testEdge1 = parentEdge1;
                if (BSNavmeshMath::LineSegmentToLine2DIntersection(parentEdge1, parentEdge2, startNodeCenter,
                                                                   testEdge2, &intersection))
                  testEdge2 = intersection;
                else
                  testEdge2 = parentEdge2;
                if (!BSNavmeshMath::Find2DIntersection(
                        NiPoint2(startNodeCenter.x, startNodeCenter.y), NiPoint2(nodeCenter.x, nodeCenter.y),
                        NiPoint2(testEdge1.x, testEdge1.y), NiPoint2(testEdge2.x, testEdge2.y)))
                  bClear = false;
              }
              if (j > i + 2) {
                unsigned uiRemove = j - i - 2;
                nodes->Remove(i + 1, uiRemove);
                links.Remove(i, uiRemove);
              }
            }
            for (unsigned i = 1; i < nodes->size - 1; ++i) {
              BSFastNavmeshTriLocation& node = (*nodes)[i];
              const BSFastNavmeshEdgeHandle& link = links[i - 1];
              NiPoint3 previous = (*nodes)[i - 1].Location;
              NiPoint3 edge1;
              NiPoint3 edge2;
              link.GetEdgeVertices(&edge1, &edge2);
              NiPoint3 toEdge1 = previous - edge1;
              NiPoint3 toEdge2 = previous - edge2;
              if (toEdge1.x * toEdge1.x + toEdge1.y * toEdge1.y + toEdge1.z * toEdge1.z <
                  toEdge2.x * toEdge2.x + toEdge2.y * toEdge2.y + toEdge2.z * toEdge2.z)
                node.Location = edge1;
              else
                node.Location = edge2;
            }
          }
          if (apReturnDistance) {
            *apReturnDistance = 0.0f;
            if (nodes->size > 1) {
              NiPoint3 previous = (*nodes)[0].Location;
              for (unsigned i = 1; i < nodes->size; ++i) {
                NiPoint3 current = (*nodes)[i].Location;
                *apReturnDistance += (current - previous).Length();
                previous = current;
              }
            }
          }
          bResult = true;
        }
      }
    }
  }
  return bResult;
}
}   // namespace f4m_14248d2e0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
