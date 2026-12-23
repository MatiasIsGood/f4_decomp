// src/f4staging/f4blk_1411e0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1411e66e0
namespace f4m_1411e66e0 {
struct NiPoint3 {
    float x, y, z;
    float DistanceSquared(const NiPoint3 &p) const {
        float dx = x - p.x, dy = y - p.y, dz = z - p.z;
        return dx * dx + dy * dy + dz * dz;
    }
};
struct BSPathingLocation {
    NiPoint3 Location;
    void *pNavMesh;
    void *pNavMeshes;
    void *spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
};
struct BSPathingNode {
    BSPathingLocation Location;
    void *spActionAtNode;
    NiPoint3 Tangent;
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  public:
    T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
    T *front() { return size ? static_cast<T *>(data) : 0; }
    T *back() {
        if (!size)
            return 0;
        return &(*this)[size - 1];
    }
    unsigned FUN_1408b4d80(const T &);
};
struct BSVirtualPathingNode {
    BSPathingLocation Location;
    void *spActionAtNode;
};
struct BSPathingSolution {
    unsigned refCount;
    struct {
        unsigned capacity;
        union {
            void *heap;
            BSVirtualPathingNode localNodes[2];
        };
        unsigned count;
    } VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex, iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode> CurrentPathingNodes;
    bool FUN_1411e44a0();
};
struct CombatNavmeshSearch {
    virtual ~CombatNavmeshSearch();
    long refCount;
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }
};
struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
struct CombatPathingRequest {
    struct Table {
        void *precedingMethods[12];
        void (*FinishSearch)(CombatPathingRequest *, CombatNavmeshSearch *);
    } *methods;
    unsigned refCount;
    struct {
        BSPathingLocation location;
        float radius;
    } Start;
    BSPathingGoal Goal;
    unsigned long long Restrictions[3];
    struct {
        float distanceLimit, timeLimit;
        unsigned short maxRetries;
        unsigned char flags;
    } SearchParameters;
};
struct CombatRayCastPath {
    CombatPathingRequest *spRequest;
    BSPathingLocation StartLocation, EndLocation;
    unsigned eResult;
    BSTArray<BSPathingNode> PathNodeArray;
};
class CombatPathBuilder {
  public:
    virtual ~CombatPathBuilder();
    CombatPathingRequest *spRequest;
    BSPathingSolution *spSolution;
    BSPathingLocation StartLocation;
    unsigned eState, uiStage;
    CombatNavmeshSearch *spSearch;
    void *NavmeshLock;
    BSTArray<unsigned> BadLinkArray;
    unsigned uiRetryCount;
    bool FUN_1411e46b0(const CombatNavmeshSearch *);
    void FUN_1411e5050(unsigned);
};
class CombatPathBuilderOpen : public CombatPathBuilder {
    CombatRayCastPath RayCastPath;
    NiPoint3 Destination;

  protected:
    void ConstructDetailedPath();
};
extern float DAT_143724158;
extern void FUN_1424891f0(BSPathingLocation *, const BSPathingLocation *);

// src: PC_PDB_2019 0x1411e66e0
void CombatPathBuilderOpen::ConstructDetailedPath() {
    unsigned badLinks = BadLinkArray.size;
    int count = RayCastPath.PathNodeArray.size;
    if (count) {
        if ((RayCastPath.StartLocation.uiFlags & 2u) <= 0) {
            if ((RayCastPath.EndLocation.uiFlags & 2u) > 0)
                --count;
            for (int i = 0; i < count; ++i)
                spSolution->CurrentPathingNodes.FUN_1408b4d80(RayCastPath.PathNodeArray[i]);
        } else {
            for (int i = count - 2; i >= 0; --i)
                spSolution->CurrentPathingNodes.FUN_1408b4d80(RayCastPath.PathNodeArray[i]);
        }
    }
    bool success = FUN_1411e46b0(spSearch);
    spRequest->methods->FinishSearch(spRequest, spSearch);
    if (spSearch) {
        CombatNavmeshSearch *search = spSearch;
        spSearch = 0;
        if (search)
            search->DecRef();
    }
    if (success) {
        CombatPathingRequest *request = spRequest;
        if (!(request->Goal.Location.Location.x != Destination.x ||
              request->Goal.Location.Location.y != Destination.y ||
              request->Goal.Location.Location.z != Destination.z)) {
            BSTArray<BSPathingNode> &nodes = spSolution->CurrentPathingNodes;
            BSPathingNode *last = nodes.size ? &nodes[nodes.size - 1] : 0;
            unsigned char clientData = request->Goal.Location.uiClientData;
            FUN_1424891f0(&request->Goal.Location, &last->Location);
            request->Goal.Location.uiClientData = clientData;
        }
    } else {
        if (BadLinkArray.size != badLinks &&
            ++uiRetryCount < spRequest->SearchParameters.maxRetries) {
            FUN_1411e5050(1);
        } else if (spSolution->CurrentPathingNodes.size &&
                   (spRequest->SearchParameters.flags & 1)) {
            BSPathingNode *last = spSolution->CurrentPathingNodes.back();
            BSPathingNode *first = spSolution->CurrentPathingNodes.front();
            if (first->Location.Location.DistanceSquared(last->Location.Location) >
                    DAT_143724158 * DAT_143724158 &&
                spSolution->FUN_1411e44a0()) {
                success = true;
            }
        }
    }
    if (success)
        eState = 4;
    else
        eState = uiStage == 1 ? 2 : 5;
}
}   // namespace f4m_1411e66e0
