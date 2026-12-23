#include "f4_common.h"
#include <math.h>
#include <intrin.h>
#include "AIProcess.h"
#include "Actor.h"
#include "BSPathingLocation.h"
#include "NiPoint2.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
class BSNavmesh;
class Pathing;
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};
class BSPathingCell : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingCell();
};
struct BSNavmeshVertex
{
    NiPoint3 Location;
};
struct BSNavmeshTriangle
{
    unsigned __int16 Vertices[3];
    unsigned __int16 Triangles[3];
    float fHeight;
    unsigned int uiFlags;
    bool IsFlagSet(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
    unsigned __int8 ucTraversalFlags;
};
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};
class BSNavmeshInfo
{
public:
    unsigned int NavMeshID;
    NiPoint3 ApproxLocation;
    void* pConnectedDoorsA;
    unsigned int* pAdjacentMeshesA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
    unsigned __int16 usConnectedDoorCount;
    unsigned __int16 usAdjacentMeshCount;
    float fPreferredPercent;
    BSNavmesh* pNavMesh;
};
struct FindTriangleForLocationFilter
{
    FindTriangleForLocationFilter();
    virtual bool IsValidTriangle(const NiPoint3& arPosition, const BSNavmesh* apNavMesh, unsigned __int16 ausTriangle, const NiPoint3& arTriangleCenter);
};
struct FindTriangleForLocationCheckDeltaZ : FindTriangleForLocationFilter
{
    FindTriangleForLocationCheckDeltaZ(float afMaxDistAbove, float afMaxDistBelow);
    float fMaxDistAbove;
    float fMaxDistBelow;
};
struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationCheckDeltaZ
{
    FindTriangleForLocationTraversableFilter(unsigned __int8 aucTraversalFlags, float afMaxDistAbove, float afMaxDistBelow);
    unsigned __int8 ucTraversalFlags;
};
struct FindTriangleForLocationWaterFilter : FindTriangleForLocationTraversableFilter
{
    FindTriangleForLocationWaterFilter(float afWaterHeight, unsigned __int8 aucTraversalFlags, float afMaxDistAbove, float afMaxDistBelow);
    float fWaterHeight;
    bool bCanFloat;
};
// Only the cached pathing location block at the end of the high process data is known here.
struct HighProcessData
{
    char pad0000[0x278];
    BSPathingLocation CachedPathingLocation;
    BSNavmesh* pCachedPathingLocationNavmesh;
    BSSpinLock CachedPathingLocationLock;
};
template<> class BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSNavmesh* pPtr;
};
bool FUN_142489490(const BSPathingLocation* apThis, NiPoint2* arOutTriangleRange);
bool FUN_142489830(const BSPathingLocation* apThis, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>* arRetNavMesh);
bool FUN_142489ab0(BSPathingLocation* apThis, FindTriangleForLocationFilter* arFilter);
BSPathingLocation* FUN_142488fd0(BSPathingLocation* apThis, const NiPoint3* arLocation, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>* aspCell);
void FUN_1424891c0(BSPathingLocation* apThis);
BSPathingLocation* FUN_1424891f0(BSPathingLocation* apThis, const BSPathingLocation* arLocation);
bool FUN_1424b3180(const BSNavmesh* apThis, unsigned __int16 asTriangleIndex, const NiPoint3* arLocation, float* arfRetZDiff);
bool FUN_14076c070(void* apThis, const TESObjectREFR* apRef, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>* aspRetCell);
float FUN_140410b80(const TESObjectREFR* apThis);
unsigned __int8 FUN_140d71b70(const Actor* apThis);
void FUN_14248c5c0(FindTriangleForLocationTraversableFilter* apThis, unsigned __int8 aucTraversalFlags, float afMaxDistAbove, float afMaxDistBelow);
void FUN_14248c6e0(FindTriangleForLocationWaterFilter* apThis, float afWaterHeight, unsigned __int8 aucTraversalFlags, float afMaxDistAbove, float afMaxDistBelow);
extern void* DAT_1458cd038;
// src: PC_PDB_2019 0x140e48eb0
// AIProcess::GetCachedPathingLocation: returns the actor's pathing location from the high-process cache,
// refreshing the cache first when the actor has moved off the cached triangle or the navmesh changed.
bool FUN_140e48eb0(AIProcess* apThis, const Actor& arActor, BSPathingLocation& arPathingLocation)
{
    bool bResult = false;
    if (apThis->pHigh != nullptr)
    {
        BSAutoLock<BSSpinLock> lock(apThis->pHigh->CachedPathingLocationLock);
        BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spcell;
        NiPoint2 triangleRange;
        float fzdiff;
        const NiPoint3& rLocation = arActor.data.Location;
        const NiPoint3& rCachedLocation = apThis->pHigh->CachedPathingLocation.Location;
        // The cache is stale when the actor moved in x/y, moved more than 8 units in z, or the navmesh was replaced.
        bool bStale = rCachedLocation.x != rLocation.x
            || rCachedLocation.y != rLocation.y
            || fabsf(rCachedLocation.z - rLocation.z) > 8.0f
            || apThis->pHigh->CachedPathingLocation.pNavMesh == nullptr
            || apThis->pHigh->CachedPathingLocation.pNavMesh->pNavMesh != apThis->pHigh->pCachedPathingLocationNavmesh;
        bool bZRangeFailed = false;
        if (!bStale)
        {
            if (!FUN_142489490(&apThis->pHigh->CachedPathingLocation, &triangleRange)
                || rLocation.z < triangleRange.x - 64.0f
                || rLocation.z > triangleRange.y)
            {
                bStale = true;
                bZRangeFailed = true;
            }
            else
            {
                goto CachedLocationValid;
            }
        }
        {
            BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spMesh;
            spMesh.pPtr = nullptr;
            // Still above the cached triangle: only the stored position needs updating.
            if (!bZRangeFailed
                && FUN_142489830(&apThis->pHigh->CachedPathingLocation, &spMesh))
            {
                fzdiff = 0.0f;
                unsigned __int16 usTriangle = apThis->pHigh->CachedPathingLocation.usTriangle;
                if (usTriangle < spMesh.pPtr->Triangles.size
                    && !static_cast<const BSNavmeshTriangle*>(spMesh.pPtr->Triangles.data)[usTriangle].IsFlagSet(5)
                    && FUN_1424b3180(spMesh.pPtr, usTriangle, &rLocation, &fzdiff))
                {
                    if (fzdiff <= 0.0f && fzdiff >= -64.0f)
                    {
                        apThis->pHigh->CachedPathingLocation.Location = rLocation;
                        goto ReleaseMesh;
                    }
                }
            }
            if (bStale)
            {
                // Rebuild the cached location from the actor's pathing cell and resolve its triangle.
                spcell.pPtr = nullptr;
                FUN_14076c070(DAT_1458cd038, &arActor, &spcell);
                BSPathingLocation newLocation;
                const BSPathingLocation* pNewLocation = FUN_142488fd0(&newLocation, &rLocation, &spcell);
                FUN_1424891f0(&apThis->pHigh->CachedPathingLocation, pNewLocation);
                FUN_1424891c0(&newLocation);
                if (FUN_140410b80(&arActor) > arActor.data.Location.z)
                {
                    FindTriangleForLocationWaterFilter filter(FUN_140410b80(&arActor), FUN_140d71b70(&arActor), 0.0f, 64.0f);
                    FUN_142489ab0(&apThis->pHigh->CachedPathingLocation, &filter);
                }
                else
                {
                    FindTriangleForLocationTraversableFilter filter(FUN_140d71b70(&arActor), 0.0f, 64.0f);
                    FUN_142489ab0(&apThis->pHigh->CachedPathingLocation, &filter);
                }
                const BSNavmeshInfo* pCachedNavMeshInfo = apThis->pHigh->CachedPathingLocation.pNavMesh;
                BSNavmesh* pCachedNavmesh;
                if (pCachedNavMeshInfo != nullptr)
                    pCachedNavmesh = pCachedNavMeshInfo->pNavMesh;
                else
                    pCachedNavmesh = nullptr;
                apThis->pHigh->pCachedPathingLocationNavmesh = pCachedNavmesh;
                BSPathingCell* pCell = spcell.pPtr;
                if (pCell != nullptr)
                {
                    if (_InterlockedDecrement(&pCell->uiRefCount) == 0)
                        delete pCell;
                }
            }
        ReleaseMesh:
            {
                BSNavmesh* pMesh = spMesh.pPtr;
                if (pMesh != nullptr && _InterlockedDecrement(&pMesh->uiRefCount) == 0)
                    delete pMesh;
            }
        }
    CachedLocationValid:
        FUN_1424891f0(&arPathingLocation, &apThis->pHigh->CachedPathingLocation);
        bResult = true;
    }
    return bResult;
}
