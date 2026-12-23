#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "IMovementInterface.h"
#include "BSPathingLocation.h"
#include "Actor.h"

class TESObjectCELL;
class TESWorldSpace;
class BSNavmesh;
class BSPathingSpace;
class BSPathingSolution;

typedef BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> BSPathingCellPtr;

// src: PDB 1.10.155 (BSPathingCell vtable)
class BSPathingCell
{
public:
    virtual ~BSPathingCell();
    virtual unsigned int GetType();
    virtual void Write(void* apStream);
    virtual void Read(void* apStream);
    virtual void FixupNumericID(void* apVisitor);
    virtual bool IsEqual(const BSPathingCellPtr& arCell);
    virtual void GetSpace(void* arSpace);
    virtual void* GetBhkWorld();
    virtual bool QValid();
    virtual bool QAttached();
    virtual bool QLoaded();
    virtual bool IsInSameSpace(const BSPathingCellPtr& arCell);   // slot 11
};

// src: PDB 1.10.155
struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh* apNavmesh, unsigned short ausTriangle, const NiPoint3& arNormal);
};

// src: PDB 1.10.155
class FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
public:
    FindTriangleForLocationTraversableFilter(unsigned char aucTraversalFlags, float afMaxDistBelow, float afMaxDistAbove);
    virtual ~FindTriangleForLocationTraversableFilter() {}
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh* apNavmesh, unsigned short ausTriangle, const NiPoint3& arNormal);

    unsigned char ucTraversalFlags;
    float fMaxDistBelow;
    float fMaxDistAbove;
};

// BSPathingLocation members (the shared header gives the layout only)
void FUN_142488da0(BSPathingLocation* apThis);                                         // BSPathingLocation::BSPathingLocation()
void FUN_142488de0(BSPathingLocation* apThis, const BSPathingLocation& arOther);       // BSPathingLocation::BSPathingLocation(const BSPathingLocation&)
void FUN_1424891c0(BSPathingLocation* apThis);                                         // BSPathingLocation::~BSPathingLocation
BSPathingLocation* FUN_1424891f0(BSPathingLocation* apThis, const BSPathingLocation& arOther);   // BSPathingLocation::operator=
const BSPathingCellPtr& FUN_142489a50(const BSPathingLocation* apThis);               // BSPathingLocation::GetCell
bool FUN_142489a60(const BSPathingLocation* apThis);                                   // BSPathingLocation::HasNavMeshData
bool FUN_142489ab0(BSPathingLocation* apThis, FindTriangleForLocationFilter& arFilter);   // BSPathingLocation::ResolveNavMeshInfo

// Q14: ends a BSPathingLocation's lifetime at scope exit (the shared header declares no destructor)
struct PathingLocationScope
{
    BSPathingLocation* pLocation;
    ~PathingLocationScope() { FUN_1424891c0(pLocation); }
};

// src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

// src: PDB 1.10.155
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
    bool FindClosestPointOnVirtualPath(BSPathingLocation& arLocation, BSPathingLocation& arClosest, float& arfParameter);
    bool FindPointOnVirtualPath(float afStartParameter, float afDistance, bool abForward, float& arfParameter, BSPathingLocation& arLocation) const;

    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

// src: PDB 1.10.155
struct BSPathingSolutionPtr
{
    BSPathingSolution* pPtr;
};

// src: PDB 1.10.155
class BSPathing
{
public:
    struct CheckLineOfSightFilter;
    bool CheckLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSPathingLocation* apIntersection, CheckLineOfSightFilter* apFilter);
};

// src: PDB 1.10.155
class Pathing : public BSPathing
{
public:
    BSPathingLocation MakePathingLocation(const NiPoint3& arLocation, TESObjectCELL* apCell, TESWorldSpace* apWorld);
    bool GetNavMeshZForLocation(const NiPoint3& arLocation, TESObjectCELL* apCell, TESWorldSpace* apWorld, float& arfZ);
};

namespace MovementUtils
{
    void ComputeDirectionFromEulerAngles(const NiPoint3& arAngles, NiPoint3& arDirection);
}

// src: PDB 1.10.155
struct IMovementQueryPathingState : public IMovementInterface
{
    virtual bool GetCurrentRequest(void* arRequest);
    virtual bool GetCurrentPath(BSPathingSolutionPtr& arPath);
};

// src: PDB 1.10.155
class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    virtual bool RegisterInterface(const BSFixedString& arName, IMovementInterface* apInterface);
    virtual IMovementInterface* GetInterface(const BSFixedString& arName);
    virtual const IMovementInterface* GetInterface(const BSFixedString& arName) const;

    BSIntrusiveRefCounted refCounted;
};

// src: PDB 1.10.155 (IMovementState vtable; ActorState.h leaves these slots unresolved)
struct MovementStateQueries
{
    virtual ~MovementStateQueries();
    virtual unsigned int DoGetNumericID();
    virtual void DoGetPathingLocation(BSPathingLocation& arLocation);
    virtual void DoGetLocation(NiPoint3& arLocation);
    virtual void DoGetEulerAngles(NiPoint3& arAngles);
    virtual float DoGetMovementSpeed();
    virtual float DoGetAnimationSpeed();
    virtual float DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed(NiPoint3& arSpeed);
    virtual void DoGetMovementRotation(NiPoint3& arRotation);
    virtual bool DoGetCurrentMaxSpeeds(void* arSpeeds);
    virtual float DoGetMovementRadius();   // slot 11
};

float FUN_140d85d90(Actor* apActor);            // Actor::ComputeOffsetForFollowers
unsigned char FUN_140d71b70(const Actor* apActor);   // Actor::GetTraversalFlags

extern Pathing* DAT_1458cd038;        // Pathing singleton instance
extern BSFixedString DAT_146594838;   // IMovementQueryPathingState::TypeString
extern NiPoint3 DAT_145c08da0;        // NiPoint3::ZERO

struct ActorFollowers : Actor
{
    bool AdjustTeleportLocationForFollowers(TESObjectCELL* apCell, TESWorldSpace* apWorld, float afHeading, NiPoint3& arInOutLocation);
};

// src: PC_PDB_2019 0x140d85f40
bool ActorFollowers::AdjustTeleportLocationForFollowers(TESObjectCELL* apCell, TESWorldSpace* apWorld, float afHeading, NiPoint3& arInOutLocation)
{
    float fOffset = FUN_140d85d90(this);
    bool bResult = fOffset > 0.0f;
    if (bResult)
    {
        MovementControllerNPC* pController = spMovementController.pPtr;
        if (pController)
            _InterlockedIncrement(&pController->refCounted.uiRefCount);
        bResult = pController != 0;
        if (bResult)
        {
            IMovementQueryPathingState* pPathingState = static_cast<IMovementQueryPathingState*>(pController->GetInterface(DAT_146594838));
            bResult = pPathingState != 0;
            if (bResult)
            {
                BSPathingSolutionPtr sppath;
                sppath.pPtr = 0;
                bResult = pPathingState->GetCurrentPath(sppath);
                if (bResult)
                {
                    BSPathingLocation startingPathingLoc = DAT_1458cd038->MakePathingLocation(arInOutLocation, apCell, apWorld);
                    BSPathingLocation ignoreLoc;
                    FUN_142488da0(&ignoreLoc);
                    float fclosestPathLocParameter = 0.0f;
                    bResult = sppath.pPtr->FindClosestPointOnVirtualPath(startingPathingLoc, ignoreLoc, fclosestPathLocParameter);
                    if (bResult)
                    {
                        BSPathingLocation teleportPathLoc;
                        FUN_142488da0(&teleportPathLoc);
                        float fignore;
                        bResult = sppath.pPtr->FindPointOnVirtualPath(fclosestPathLocParameter, fOffset, true, fignore, teleportPathLoc);
                        if (bResult && FUN_142489a50(&teleportPathLoc).pPtr && FUN_142489a50(&startingPathingLoc).pPtr
                            && FUN_142489a50(&teleportPathLoc).pPtr->IsInSameSpace(FUN_142489a50(&startingPathingLoc)))
                        {
                            arInOutLocation = teleportPathLoc.Location;
                        }
                        FUN_1424891c0(&teleportPathLoc);
                    }
                    FUN_1424891c0(&ignoreLoc);
                    FUN_1424891c0(&startingPathingLoc);
                }
                BSPathingSolution* pPath = sppath.pPtr;
                if (pPath && _InterlockedDecrement(&pPath->uiRefCount) == 0)
                    delete pPath;
            }
        }

        if (!bResult)
        {
            float fRadius = reinterpret_cast<MovementStateQueries*>(static_cast<ActorState*>(this))->DoGetMovementRadius();
            NiPoint3 directionVector = DAT_145c08da0;
            MovementUtils::ComputeDirectionFromEulerAngles(NiPoint3(0.0f, 0.0f, afHeading), directionVector);

            BSPathingLocation teleportLoc = DAT_1458cd038->MakePathingLocation(arInOutLocation, apCell, apWorld);
            PathingLocationScope teleportLocScope = { &teleportLoc };
            FindTriangleForLocationTraversableFilter filter(FUN_140d71b70(this), 0.0f, 64.0f);
            if (FUN_142489ab0(&teleportLoc, filter) && FUN_142489a60(&teleportLoc))
            {
                NiPoint3 targetPoint = arInOutLocation;
                targetPoint += directionVector * fOffset;
                NiPoint3 checkRayCastPoint = targetPoint + directionVector * fRadius;
                BSPathingLocation targetLoc;
                FUN_142488de0(&targetLoc, teleportLoc);
                BSPathingLocation intersectionLoc;
                FUN_142488da0(&intersectionLoc);
                if (DAT_1458cd038->CheckLineOfSight(teleportLoc, targetPoint, &intersectionLoc, 0)
                    && (FUN_1424891f0(&targetLoc, intersectionLoc), DAT_1458cd038->CheckLineOfSight(targetLoc, checkRayCastPoint, &intersectionLoc, 0)))
                {
                    arInOutLocation = targetLoc.Location;
                }
                else
                {
                    NiPoint3 toIntersection = intersectionLoc.Location - arInOutLocation;
                    if (toIntersection.x * toIntersection.x + toIntersection.y * toIntersection.y + toIntersection.z * toIntersection.z > fRadius * fRadius)
                    {
                        arInOutLocation.x = (directionVector.x * fRadius - intersectionLoc.Location.x) * -1.0f;
                        arInOutLocation.y = (directionVector.y * fRadius - intersectionLoc.Location.y) * -1.0f;
                        arInOutLocation.z = (directionVector.z * fRadius - intersectionLoc.Location.z) * -1.0f;
                        DAT_1458cd038->GetNavMeshZForLocation(arInOutLocation, apCell, apWorld, arInOutLocation.z);
                    }
                }
                FUN_1424891c0(&intersectionLoc);
                FUN_1424891c0(&targetLoc);
            }
        }

        if (pController && _InterlockedDecrement(&pController->refCounted.uiRefCount) == 0)
            delete pController;
    }
    return bResult;
}
