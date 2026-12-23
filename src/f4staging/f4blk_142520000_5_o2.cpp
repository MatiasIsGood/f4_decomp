// src/f4staging/f4blk_142520000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1425251a0
namespace f4m_1425251a0 {
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingRequest;
class MovementMessage;
class ScrapHeap;
class MovementLog;
template<class T> class BSTArray;
class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*>* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
};
class BSVirtualPathingNode {
public:
    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
};
template<class T, unsigned N> class BSTSmallArray {
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        T* heap;
        T storage[N];
    };
public:
    BSTArrayBase count;
    const T& operator[](unsigned i) const { return (local ? storage : heap)[i]; }
};
class BSPathingSolution {
public:
    unsigned refCount;
    BSTSmallArray<BSVirtualPathingNode,2> VirtualPathingNodes;
    unsigned FindNodeIndex(const BSVirtualPathingNode* node) const {
        for (unsigned i=0; i<VirtualPathingNodes.count.size; ++i)
            if (&VirtualPathingNodes[i] == node)
                return i;
        return ~0u;
    }
};
MovementLog* FUN_1424c2a60(BSPathingRequest*);
MovementLog* FUN_1424c3d40();
void FUN_142520480(MovementLog*, const char*, ...);
unsigned FUN_142529a60(BSPathingSolution*, const BSVirtualPathingNode*);
class BSPathBuilder;
bool FUN_142525910(BSPathBuilder*, BSVirtualPathingNode*, BSVirtualPathingNode*, BSPathingLocation*);
bool FUN_142526b10(BSPathBuilder*, BSVirtualPathingNode*, BSVirtualPathingNode*, BSPathingLocation*, bool);
extern const char DAT_143031fe0[], DAT_143032060[], DAT_1430320d0[];

class IPathBuilder {
public:
    virtual ~IPathBuilder();
};
class BSPathBuilder : public IPathBuilder {
    BSPathingLocation StartLocation;
    BSPathingRequest* spRequest;
    BSPathingSolution* spSolution;
    ScrapHeap* pScrapHeap;
    bool bPathUpdate;

    MovementLog* GetLog() const { return spRequest ? FUN_1424c2a60(spRequest) : FUN_1424c3d40(); }
    bool GetStartLocation(BSVirtualPathingNode* apPrevNode, BSVirtualPathingNode* apCurrentNode, BSPathingLocation* apRetPathingLocation);
};

// src: PC_PDB_2019 0x1425251a0
bool BSPathBuilder::GetStartLocation(BSVirtualPathingNode* apPrevNode, BSVirtualPathingNode* apCurrentNode, BSPathingLocation* apRetPathingLocation) {
    if (apPrevNode) {
        if (apPrevNode->Location.uiClientData & 1) {
            FUN_142520480(GetLog(), DAT_143031fe0, spSolution->FindNodeIndex(apPrevNode),
                          spSolution->FindNodeIndex(apCurrentNode), spSolution->FindNodeIndex(apPrevNode));
            if (FUN_142525910(this, apPrevNode, apCurrentNode, apRetPathingLocation))
                goto found;
        }
        if (!(apPrevNode->Location.uiClientData & 2))
            goto tryCurrent;
        {
            BSPathingSolution* solution = spSolution;
            MovementLog* log = GetLog();
            FUN_142520480(log, DAT_143032060, FUN_142529a60(solution, apCurrentNode), FUN_142529a60(solution, apPrevNode));
            if (!FUN_142526b10(this, apCurrentNode, apPrevNode, apRetPathingLocation, true))
                goto tryCurrent;
        }
    found:
        return true;
    }
tryCurrent:
    if (apCurrentNode->Location.uiClientData & 2) {
        FUN_142520480(GetLog(), DAT_1430320d0, spSolution->FindNodeIndex(apCurrentNode));
        return FUN_142526b10(this, apCurrentNode, apCurrentNode, apRetPathingLocation, true);
    }
    return false;
}
}   // namespace f4m_1425251a0

// @f4 0x1425253f0
namespace f4m_1425253f0 {
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
};
class BSVirtualPathingNode {
public:
  BSPathingLocation Location;
  void *spActionAtNode;
};
template <class T, unsigned N> struct NodeArrayStorage {
  unsigned capacity;
  union {
    T *heap;
    T local[N];
  };
  const T &operator[](unsigned i) const {
    return (capacity >> 31 ? local : heap)[i];
  }
};
struct BSPathingSolution {
  unsigned references;
  struct NodeArray : NodeArrayStorage<BSVirtualPathingNode, 2>, BSTArrayBase {
  } VirtualPathingNodes;
  unsigned indexOf(const BSVirtualPathingNode *node) const {
    for (unsigned i = 0; i < VirtualPathingNodes.size; ++i)
      if (&VirtualPathingNodes[i] == node)
        return i;
    return ~0u;
  }
};
class BSPathingRequest;
struct PathLog;
extern PathLog *FUN_1424c2a60(BSPathingRequest *);
extern PathLog *FUN_1424c3d40();
extern void FUN_142520480(PathLog *, const char *, ...);
extern unsigned FUN_142529a60(BSPathingSolution *, BSVirtualPathingNode *);
class BSPathBuilder {
  void *interfaceTable;
  BSPathingLocation StartLocation;
  BSPathingRequest *spRequest;
  BSPathingSolution *spSolution;
  void *pScrapHeap;
  bool bPathUpdate;

  PathLog *log() const {
    return spRequest ? FUN_1424c2a60(spRequest) : FUN_1424c3d40();
  }
  bool FUN_142526190(BSVirtualPathingNode *, BSVirtualPathingNode *,
                     BSPathingLocation &);
  bool FUN_142526b10(BSVirtualPathingNode *, const NiPoint3 &,
                     BSPathingLocation *, bool);
  bool GetEndLocation(BSVirtualPathingNode *, BSVirtualPathingNode *,
                      BSPathingLocation *);
};

// src: PC_PDB_2019 0x1425253f0
bool BSPathBuilder::GetEndLocation(BSVirtualPathingNode *apCurrentNode,
                                   BSVirtualPathingNode *apNextNode,
                                   BSPathingLocation *apRetPathingLocation) {
  bool success = false;
  if (apNextNode) {
    if (apNextNode->Location.uiClientData & 1) {
      FUN_142520480(
          log(),
          "VirtualNode %u has no location, Attempting to Find an exit point "
          "from Virtual Node %u to the NavMesh of Virtual Node %u",
          spSolution->indexOf(apNextNode), spSolution->indexOf(apCurrentNode),
          spSolution->indexOf(apNextNode));
      success = FUN_142526190(apCurrentNode, apNextNode, *apRetPathingLocation);
    }
    if (!success && (apNextNode->Location.uiClientData & 2)) {
      BSPathingSolution *solution = spSolution;
      PathLog *logger = log();
      FUN_142520480(logger,
                    "VirtualNode %u has no location, Attempting to use the "
                    "location of VirtualNode %u to find closest open edge",
                    FUN_142529a60(solution, apCurrentNode),
                    FUN_142529a60(solution, apNextNode));
      success = FUN_142526b10(apCurrentNode, apNextNode->Location.Location,
                              apRetPathingLocation, false);
    }
    if (success)
      return true;
  }
  if (apCurrentNode->Location.uiClientData & 2) {
    FUN_142520480(
        log(),
        "VirtualNode %u has actual location data, Finding closest open edge",
        spSolution->indexOf(apCurrentNode));
    return FUN_142526b10(apCurrentNode, apCurrentNode->Location.Location,
                         apRetPathingLocation, false);
  }
  return false;
}
}   // namespace f4m_1425253f0
