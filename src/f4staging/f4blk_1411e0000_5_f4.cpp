// src/f4staging/f4blk_1411e0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1411e5560
namespace f4m_1411e5560 {
// src: PC_PDB_2019 0x1411e5560

// Builds the navmesh-info level path from the start to the goal location. When
// the goal cannot be reached directly, retries through close edges around it;
// then trims the virtual path at the first node outside a loaded cell.

class BSNavmeshInfo;
class BSPathingLockData;
class BSPathingDoor;

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

class BSPathingCell
{
public:
    virtual ~BSPathingCell();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool IsLoaded() const;
};

struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool Unk08();
};

struct FindTriangleForLocationWaterFilter : public FindTriangleForLocationFilter
{
    FindTriangleForLocationWaterFilter(float afWaterHeight, uint8_t aucTraversalType, float afMinZ, float afMaxZ);
    virtual bool Unk08();

    uint64_t unk08[2];
};

class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& arLocation);
    BSPathingLocation(const NiPoint3& arLocation, const BSNavmeshInfo* apNavmeshInfo, uint16_t ausTriangle);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arLocation);

    const BSNavmeshInfo* GetBestNavMeshInfo() const;
    const BSTSmartPointer<BSPathingCell>& GetCell() const;
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);

    NiPoint3 Location;
    uint8_t unk0c[0x24];
};

class BSVirtualPathingNode : public BSPathingLocation
{
public:
    bool IsVirtualTeleportDoorNode() const;

    uint64_t unk30;
};

class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pAllocator(0), pBuffer(0), uiCapacity(0) {}
    void Deallocate();

    void* pAllocator;
    void* pBuffer;
    uint32_t uiCapacity;
};

void FUN_141b10d00(BSTArrayBase* apArray);
void FUN_141b10fc0(BSTArrayBase* apArray);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() { FUN_141b10d00(this); }
    ~BSScrapArray()
    {
        if (pBuffer) {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    T& operator[](uint32_t auiIndex) { return ((T*)pBuffer)[auiIndex]; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();
    template <class U>
    uint32_t Add(U aItem);
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity;
    union
    {
        void* pHeap;
        char LocalBuffer[N];
    };
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> >
{
public:
    T& operator[](uint32_t auiIndex)
    {
        T* pdata = (this->uiCapacity & 0x80000000) ? (T*)this->LocalBuffer : (T*)this->pHeap;
        return pdata[auiIndex];
    }
};

class BSIntrusiveRefCounted
{
public:
    uint32_t uiRefCount;
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    void SetLoadedVirtualNodeIndices(int aiFirst, int aiLast);


    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
};

class BSPathingRequest
{
public:
    uint8_t unk00[0xd0];
    BSPathingLockData* pLockData;     // +0xd0
    BSPathingLockData* GetLockData() const { return pLockData; }
    uint32_t unkd8;
    uint8_t ucTraversalType;          // +0xdc
    uint8_t unkdd[0x67];
    int iFlags;                       // +0x144
};

struct BSNavmeshEdgeLocation
{
    const BSNavmeshInfo* pNavmeshInfo;
    uint16_t usTriangle;
    uint8_t unk0a[0xe];
    NiPoint3 Location;
    uint32_t unk24;
};

struct BSScrapNavmeshInfoPath
{
public:
    BSScrapNavmeshInfoPath();

    BSScrapArray<const BSNavmeshInfo*> NavmeshInfos;
    BSTArray<BSTSmartPointer<BSPathingDoor>, BSScrapArrayAllocator> Doors;
};

namespace BSPathing
{
    enum DOOR_LOCK_DISPOSITION
    {
        DLD_NONE = 0
    };
}

template <class T, class U, uint32_t N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void ClearSearchData();
};

class BSNavmeshInfoSearch : public AStarSearch<const BSNavmeshInfo*, BSTSmartPointer<BSPathingDoor>, 22>
{
public:
    BSNavmeshInfoSearch();
    virtual ~BSNavmeshInfoSearch();

    bool Pathfind(BSPathingLockData* apLockData, const NiPoint3& arStart, const BSNavmeshInfo* apStartInfo, const NiPoint3& arGoal, const BSNavmeshInfo* apGoalInfo, BSScrapNavmeshInfoPath& arPath, BSPathing::DOOR_LOCK_DISPOSITION aeDisposition, bool abFlag);

    uint8_t unk08[0x236];
    bool bAllowLockedDoors;      // +0x23e
    uint8_t unk23f;
};

class PathingWaterInterface
{
public:
    virtual ~PathingWaterInterface();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual float GetWaterHeight(const BSPathingLocation& arLocation);
};

class Pathing
{
public:
    uint64_t unk00[7];
    PathingWaterInterface Water;      // +0x38
};

extern Pathing* DAT_1458cd038;

class CombatPathBuilder
{
public:
    virtual ~CombatPathBuilder();
    virtual void Unk08();
    virtual void Unk10();
    virtual float GetCloseEdgeRadius();

    bool FindCloseEdges(BSPathingLocation& arLocation, float afRadius, BSScrapArray<BSNavmeshEdgeLocation>& arEdges) const;
    bool CheckPathingDistance(const NiPoint3& arStart, const NiPoint3& arGoal, float afDistance) const;

protected:
    bool ConstructVirtualPath(const BSScrapNavmeshInfoPath& arPath, const BSPathingLocation& arGoal);

public:
    BSPathingRequest* pRequest;       // +0x08
    BSPathingSolution* pSolution;     // +0x10
    BSPathingLocation StartLocation;  // +0x18
    int iStatus;                      // +0x48
    uint8_t unk4c[0x34];
};

class CombatPathBuilderStandard : public CombatPathBuilder
{
public:
    BSPathingLocation GoalLocation;   // +0x80
    NiPoint3 GoalRadiusLocation;      // +0xb0
    float fGoalRadiusOverride;        // +0xbc
    uint8_t RayCastPathArray[0x110];  // +0xc0

protected:
    void BuildHighLevelPath();
};

void CombatPathBuilderStandard::BuildHighLevelPath()
{
    const BSNavmeshInfo* pstartInfo = StartLocation.GetBestNavMeshInfo();
    const BSNavmeshInfo* pgoalInfo = GoalLocation.GetBestNavMeshInfo();
    if (pstartInfo && pgoalInfo) {
        if (!((pRequest->iFlags >> 30) & 3)) {
            bool bfound = false;
            BSPathingSolution* psolution = pSolution;
            psolution->VirtualPathingNodes.Add(BSPathingLocation(StartLocation));
            if (pstartInfo == pgoalInfo) {
                BSPathingSolution* psolution = pSolution;
                psolution->VirtualPathingNodes.Add(BSPathingLocation(GoalLocation));
                bfound = true;
            } else {
                BSScrapNavmeshInfoPath infoPath;
                BSNavmeshInfoSearch infoSearch;
                infoSearch.bAllowLockedDoors = ((uint32_t)pRequest->iFlags >> 23) & 1;
                if (infoSearch.Pathfind(pRequest->GetLockData(), StartLocation.Location, pstartInfo, GoalLocation.Location, pgoalInfo, infoPath, BSPathing::DLD_NONE, false)
                    && ConstructVirtualPath(infoPath, GoalLocation)) {
                    bfound = true;
                } else {
                    BSScrapArray<BSNavmeshEdgeLocation> edgeArray;
                    float fradius = GetCloseEdgeRadius();
                    if (FindCloseEdges(GoalLocation, fradius, edgeArray)) {
                        for (uint32_t i = 0; i < edgeArray.size; ++i) {
                            if (CheckPathingDistance(edgeArray[i].Location, GoalLocation.Location, fradius)) {
                                infoSearch.ClearSearchData();
                                BSPathingLockData* plockData = pRequest->GetLockData();
                                if (infoSearch.Pathfind(plockData, StartLocation.Location, pstartInfo, edgeArray[i].Location, edgeArray[i].pNavmeshInfo, infoPath, BSPathing::DLD_NONE, false)
                                    && ConstructVirtualPath(infoPath, GoalLocation)) {
                                    GoalLocation = BSPathingLocation(edgeArray[i].Location, edgeArray[i].pNavmeshInfo, edgeArray[i].usTriangle);
                                    bfound = true;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            if (bfound) {
                const BSTSmartPointer<BSPathingCell>& spstartCell = StartLocation.GetCell();
                if (spstartCell.pObject && spstartCell.pObject->IsLoaded()) {
                    uint32_t ulastIndex = pSolution->VirtualPathingNodes.size - 1;
                    for (uint32_t i = 1; i < pSolution->VirtualPathingNodes.size; ++i) {
                        BSVirtualPathingNode& rnode = pSolution->VirtualPathingNodes[i];
                        const BSTSmartPointer<BSPathingCell>& spcell = rnode.GetCell();
                        if (!spcell.pObject || !spcell.pObject->IsLoaded() || rnode.IsVirtualTeleportDoorNode()) {
                            ulastIndex = i;
                            GoalLocation = rnode;
                            uint8_t uctraversalType = pRequest->ucTraversalType;
                            FindTriangleForLocationWaterFilter filter(DAT_1458cd038->Water.GetWaterHeight(GoalLocation), uctraversalType, 0.0f, 64.0f);
                            GoalLocation.ResolveNavMeshInfo(filter);
                            GoalRadiusLocation = GoalLocation.Location;
                            if (rnode.IsVirtualTeleportDoorNode())
                                fGoalRadiusOverride = 80.0f;
                            break;
                        }
                    }
                    pSolution->SetLoadedVirtualNodeIndices(0, ulastIndex);
                } else {
                    iStatus = 4;
                }
            } else {
                iStatus = 5;
            }
        }
    } else {
        iStatus = 5;
    }
}
}   // namespace f4m_1411e5560
