#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"
#include <intrin.h>

class BSNavmeshInfo;
class BSVirtualPathingNode;
class CombatPathingRequest;

template<class T, template<class> class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

BSPathingLocation* FUN_142488da0(BSPathingLocation*);
BSPathingLocation* FUN_142488de0(BSPathingLocation*, const BSPathingLocation&);
void FUN_1424891c0(BSPathingLocation*);

// src: reasoned name for the two locations on opposite sides of a portal.
struct PortalLocations
{
    void Initialize()
    {
        BSPathingLocation* location = Locations;
        for (int remaining = 1; remaining >= 0; --remaining, ++location)
            FUN_142488da0(location);
    }

    void Destroy()
    {
        BSPathingLocation* location = Locations + 2;
        for (int remaining = 1; remaining >= 0; --remaining)
            FUN_1424891c0(--location);
    }

    BSPathingLocation Locations[2];
};

class BSPathingDoor : public BSIntrusiveRefCounted
{
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual01();
    virtual void UnknownVirtual02();
    virtual void UnknownVirtual03();
    virtual void UnknownVirtual04();
    virtual void UnknownVirtual05();
    virtual void UnknownVirtual06();
    virtual void UnknownVirtual07();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual09();
    virtual bool GetThisSideDoorLoc(BSPathingLocation& arLocation) const;
    virtual bool GetOtherSideDoorLoc(BSPathingLocation& arLocation) const;
};

template<>
class BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }

    ~BSTSmartPointer();

    BSPathingDoor* pPtr;
};

typedef BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> DoorPtr;
typedef const BSNavmeshInfo* NavmeshInfoPtr;

// src: reasoned name for the navmesh and door at a portal.
struct NavmeshPortal
{
    const NavmeshInfoPtr* Infos;
    const DoorPtr* Doors;
};

template<class Allocator>
struct BSNavmeshInfoPathBase
{
    NavmeshPortal GetPortalArrays() const
    {
        NavmeshPortal portal = {
            static_cast<const NavmeshInfoPtr*>(NavmeshInfos.data),
            static_cast<const DoorPtr*>(Doors.data)
        };
        return portal;
    }

    BSTArray<NavmeshInfoPtr, Allocator> NavmeshInfos;  // src: reasoned from node construction.
    BSTArray<DoorPtr, Allocator> Doors;  // src: reasoned from portal lookups.
};

struct BSScrapNavmeshInfoPath : BSNavmeshInfoPathBase<BSScrapArrayAllocator>
{
};

typedef BSTSmallArrayHeapAllocator<112> VirtualNodeAllocator;

template<>
class BSTArray<BSVirtualPathingNode, VirtualNodeAllocator> : public VirtualNodeAllocator, public BSTArrayBase
{
public:
    template<class A> unsigned int Add(A aFirst);
    template<class A, class B> unsigned int Add(A aFirst, B aSecond);
    template<class A, class B, class C> unsigned int Add(A aFirst, B aSecond, C aThird);
};

template<class T, int Count> class BSTSmallArray;

template<>
class BSTSmallArray<BSVirtualPathingNode, 2> : public BSTArray<BSVirtualPathingNode, VirtualNodeAllocator>
{
};

unsigned int FUN_140288d40(BSTArray<BSVirtualPathingNode, VirtualNodeAllocator>*, BSPathingLocation*);

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    void Clear();

    // src: PC_PDB_2019 0x1411eb420
    unsigned int AddVirtualPathingNode(NavmeshInfoPtr apInfo, const NiPoint3& arPoint, const DoorPtr& arDoor)
    {
        return VirtualPathingNodes.Add(apInfo, arPoint, arDoor);
    }

    // src: PC_PDB_2019 0x14079b230
    unsigned int AddVirtualPathingNode(const NiPoint3& arPoint, NavmeshInfoPtr apInfo)
    {
        return VirtualPathingNodes.Add(arPoint, apInfo);
    }

    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
};

class IPathBuilder
{
public:
    virtual void UnknownVirtual00();
};

class CombatPathBuilder : public IPathBuilder
{
protected:
    bool ConstructVirtualPath(const BSScrapNavmeshInfoPath& arInfoPath, const BSPathingLocation& arGoalLocation);

    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;
};

// src: PC_PDB_2019 0x1411e4b40
bool CombatPathBuilder::ConstructVirtualPath(const BSScrapNavmeshInfoPath& arInfoPath,
                                            const BSPathingLocation& arGoalLocation)
{
    for (unsigned int i = 0; i < arInfoPath.NavmeshInfos.size - 1; ++i)
    {
        if (static_cast<const DoorPtr*>(arInfoPath.Doors.data)[i].pPtr)
        {
            PortalLocations portalLocationArray;
            portalLocationArray.Initialize();
            if (!static_cast<const DoorPtr*>(arInfoPath.Doors.data)[i].pPtr->GetThisSideDoorLoc(portalLocationArray.Locations[0]) ||
                !static_cast<const DoorPtr*>(arInfoPath.Doors.data)[i].pPtr->GetOtherSideDoorLoc(portalLocationArray.Locations[1]))
            {
                spSolution.pPtr->Clear();
                portalLocationArray.Destroy();
                return false;
            }

            const NavmeshPortal portal = arInfoPath.GetPortalArrays();
            spSolution.pPtr->AddVirtualPathingNode(
                portal.Infos[i], portalLocationArray.Locations[0].Location, portal.Doors[i]);
            spSolution.pPtr->AddVirtualPathingNode(
                portalLocationArray.Locations[1].Location,
                static_cast<const NavmeshInfoPtr*>(arInfoPath.NavmeshInfos.data)[i + 1]);
            portalLocationArray.Destroy();
        }
        else if (i != 0 && (!static_cast<const DoorPtr*>(arInfoPath.Doors.data)[i - 1].pPtr ||
                            i < arInfoPath.NavmeshInfos.size - 2))
        {
            spSolution.pPtr->VirtualPathingNodes.Add(static_cast<const NavmeshInfoPtr*>(arInfoPath.NavmeshInfos.data)[i]);
        }
    }

    BSPathingSolution* pSolution = spSolution.pPtr;  // Q14: Load the solution before copying the goal.
    BSPathingLocation goalLocation;
    FUN_140288d40(&pSolution->VirtualPathingNodes, FUN_142488de0(&goalLocation, arGoalLocation));
    return true;
}
