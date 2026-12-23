// src/f4staging/f4blk_142520000_1_f4_mbstarray-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTSmallArrayHeapAllocator_112.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x142521d00
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_142521d00 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSNavmeshInfo;
class BSPathingCell;
class BSVirtualPathingNode;
class BSPathingLockData;
class BSPathingDoor;

// src: PC_PDB_2019 BSIntrusiveRefCounted
struct BSIntrusiveRefCounted
{
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount
template <class T> struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRef();
        return apObject;
    }
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 BSTSmartPointer
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
  public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pPtr(arRhs.pPtr)
    {
        RefManager<T>::Acquire(arRhs.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pOld = pPtr;
        if (pOld != arRhs.pPtr)
        {
            pPtr = arRhs.pPtr;
            if (pPtr)
                RefManager<T>::Acquire(pPtr);
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation
{
  public:
    BSPathingLocation();
    BSPathingLocation(const BSPathingLocation& arLocation);
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// src: PC_PDB_2019 BSPathingDoor
class BSPathingDoor : public BSIntrusiveRefCounted
{
  public:
    virtual ~BSPathingDoor();
    virtual void Unused08() = 0;
    virtual void Unused10() = 0;
    virtual void Unused18() = 0;
    virtual void Unused20() = 0;
    virtual void Unused28() = 0;
    virtual void Unused30() = 0;
    virtual void Unused38() = 0;
    virtual void Unused40() = 0;
    virtual void Unused48() = 0;
    // the door's location on the side the path arrives from, and on the side it leaves to
    virtual bool GetThisSideLocation(BSPathingLocation& arLocation) const = 0;
    virtual bool GetOtherSideLocation(BSPathingLocation& arLocation) const = 0;
};

// src: PC_PDB_2019 BSPathingLockData
class BSPathingLockData : public BSIntrusiveRefCounted
{
  public:
    virtual ~BSPathingLockData();
};

// src: PC_PDB_2019 BSTArray
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
  public:
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            DestructItems(0, size);
            Allocator::Deallocate();
            size = 0;
        }
    }

    void DestructItems(unsigned int auiStart, unsigned int auiCount)
    {
        if (auiCount)
        {
            T* pItem = static_cast<T*>(this->QBuffer()) + auiStart;
            for (uint64_t i = auiCount; i; --i, ++pItem)
                pItem->~T();
        }
    }

    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    template <class A> unsigned int Add(A aArg);
    template <class A, class B> unsigned int Add(A aArg1, B aArg2);
    template <class A, class B, class C> unsigned int Add(A aArg1, B aArg2, C aArg3);
};

// src: PC_PDB_2019 BSNavmeshInfoPathBase<BSScrapArrayAllocator>
template <class Allocator> struct BSNavmeshInfoPathBase
{
    BSTArray<const BSNavmeshInfo*, Allocator> Infos;
    BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, Allocator> Doors;
};

// src: PC_PDB_2019 BSScrapNavmeshInfoPath
struct BSScrapNavmeshInfoPath : public BSNavmeshInfoPathBase<BSScrapArrayAllocator>
{
    BSScrapNavmeshInfoPath();
};

// src: PC_PDB_2019 BSPathingSolution
class BSPathingSolution : public BSIntrusiveRefCounted
{
  public:
    unsigned int AddVirtualPathingNode(const BSNavmeshInfo* apNavmeshInfo, const NiPoint3& arLocation,
                                       const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor);
    unsigned int AddVirtualPathingNode(const NiPoint3& arLocation, const BSNavmeshInfo* apNavmeshInfo);

    // Q14: inline copies of the two AddVirtualPathingNode bodies; the loop's calls are inlined, the first door's are not
    unsigned int AddDoorNodes(const BSNavmeshInfo* apInfo, const NiPoint3& arThisSide,
                              const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor)
    {
        return VirtualPathingNodes.Add(apInfo, arThisSide, arspDoor);
    }
    unsigned int AddOtherSideNode(const NiPoint3& arOtherSide, const BSNavmeshInfo* apInfo)
    {
        return VirtualPathingNodes.Add(arOtherSide, apInfo);
    }

    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<void*, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

// src: PC_PDB_2019 IPathBuilderTracker
class IPathBuilderTracker
{
  public:
    virtual ~IPathBuilderTracker();
    void Error(const char* apFormatString, ...);
};

// src: PC_PDB_2019 NullPathBuilderTracker
class NullPathBuilderTracker : public IPathBuilderTracker
{
};

// src: PC_PDB_2019 BSTSingletonImplicit
template <class T> struct BSTSingletonImplicit
{
    static T& QInstance();
};

// src: PC_PDB_2019 BSPathingStart
class BSPathingStart
{
  public:
    BSPathingLocation Location;
    float Tangent;
};

// src: PC_PDB_2019 BSPathingGoal
class BSPathingGoal
{
  public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// src: PC_PDB_2019 BSPathingRestrictions
class BSPathingRestrictions
{
  public:
    void* pRestrictions[3];
};

// src: PC_PDB_2019 BSPathingSearchParameters
class BSPathingSearchParameters
{
  public:
    float fMaxDistance;
    float fMaxCost;
    void* pParameters;
};

// src: PC_PDB_2019 BSPathingActorAttributes
class BSPathingActorAttributes
{
  public:

    float fRadius;
    float fHeight;
    float fFloatHeight;
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData;
    // bits 2-3: 1 when locked doors may be opened, 2 when doors are ignored
    union
    {
        unsigned int uiData;
        struct
        {
            unsigned char uiSearchType : 2;
            unsigned char uiDoorMode : 2;
        };
    };
    unsigned char ucTraversalFlags;
};

// src: PC_PDB_2019 BSPathingRequest
class BSPathingRequest : public BSIntrusiveRefCounted
{
  public:
    virtual ~BSPathingRequest();

    IPathBuilderTracker& GetPathBuilderTracker() const;

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
};

// src: PC_PDB_2019 BSPathing
class BSPathing
{
  public:
    enum DOOR_LOCK_DISPOSITION
    {
        DOORS_LOCKED = 0,
        DOORS_UNLOCKABLE = 1
    };

    bool BuildNavmeshInfoPathUsingPrecomputedPaths(BSPathingLockData* apLockData, const NiPoint3& arStart,
                                                   const BSNavmeshInfo* apStartMesh, const NiPoint3& arGoal,
                                                   const BSNavmeshInfo* apGoalMesh, BSScrapNavmeshInfoPath& arPath,
                                                   DOOR_LOCK_DISPOSITION aeDisposition);
};

// The pathing singleton.
extern BSPathing* DAT_1458ceb18;

// The error reported when no navmesh path joins start and goal.
extern const char DAT_1430315d0[];
void FUN_1425204f0(IPathBuilderTracker* apTracker, const char* apFormatString, ...);  // IPathBuilderTracker::Error

class ScrapHeap;

// src: PC_PDB_2019 IPathBuilder
class IPathBuilder
{
  public:
    virtual ~IPathBuilder();
};

// src: PC_PDB_2019 BSPathBuilder
class BSPathBuilder : public IPathBuilder
{
  public:
    IPathBuilderTracker& QPathBuilderTracker() const
    {
        if (spRequest)
            return spRequest->GetPathBuilderTracker();
        return BSTSingletonImplicit<NullPathBuilderTracker>::QInstance();
    }

  private:
    bool BuildNavMeshInfoPath(const BSNavmeshInfo* apStartMesh, const BSNavmeshInfo* apGoalMesh);

    BSPathingLocation StartLocation;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;
    ScrapHeap* pScrapHeap;
    bool bPathUpdate;
};

// src: PC_PDB_2019 BSPathBuilder::BuildNavMeshInfoPath
bool BSPathBuilder::BuildNavMeshInfoPath(const BSNavmeshInfo* apStartMesh, const BSNavmeshInfo* apGoalMesh)
{
    BSScrapNavmeshInfoPath infoPath;
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData;
    if ((spRequest->ActorAttributes.uiData & 0xc) != 8)
        spLockData = spRequest->ActorAttributes.spLockData;
    bool bResult = DAT_1458ceb18->BuildNavmeshInfoPathUsingPrecomputedPaths(
        spLockData.get(), StartLocation.Location, apStartMesh, spRequest->Goal.Location.Location, apGoalMesh, infoPath,
        spRequest->ActorAttributes.uiDoorMode == 1 ? BSPathing::DOORS_UNLOCKABLE : BSPathing::DOORS_LOCKED);

    if (infoPath.Infos.QSize() >= 2)
    {
        spSolution->VirtualPathingNodes.Add(BSPathingLocation(StartLocation));

        if (infoPath.Doors[0])
        {
            BSPathingLocation thisSideDoorLoc;
            BSPathingLocation otherSideDoorLoc;
            if (infoPath.Doors[0]->GetThisSideLocation(thisSideDoorLoc) &&
                infoPath.Doors[0]->GetOtherSideLocation(otherSideDoorLoc))
            {
                spSolution->AddVirtualPathingNode(infoPath.Infos[0], thisSideDoorLoc.Location, infoPath.Doors[0]);
                spSolution->AddVirtualPathingNode(otherSideDoorLoc.Location, infoPath.Infos[1]);
            }
            else
            {
                FUN_1425204f0(&QPathBuilderTracker(), "Found an invalid Teleport Door location");
                bResult = false;
            }
        }

        bool bValidDoors = true;
        for (unsigned int i = 1; i < infoPath.Infos.QSize() - 1; ++i)
        {
            if (!bValidDoors)
                break;
            if (infoPath.Doors[i])
            {
                BSPathingLocation thisSideDoorLoc;
                BSPathingLocation otherSideDoorLoc;
                if (infoPath.Doors[i]->GetThisSideLocation(thisSideDoorLoc) &&
                    infoPath.Doors[i]->GetOtherSideLocation(otherSideDoorLoc))
                {
                    spSolution->AddDoorNodes(infoPath.Infos[i], thisSideDoorLoc.Location, infoPath.Doors[i]);
                    spSolution->AddOtherSideNode(otherSideDoorLoc.Location, infoPath.Infos[i + 1]);
                }
                else
                {
                    FUN_1425204f0(&QPathBuilderTracker(), "Found an invalid Teleport Door location");
                    bValidDoors = false;
                }
            }
            else if (i < infoPath.Infos.QSize() - 2 || !infoPath.Doors[i - 1])
            {
                spSolution->VirtualPathingNodes.Add(infoPath.Infos[i]);
            }
        }

        if (!bValidDoors)
            bResult = false;
        if (bResult)
            spSolution->VirtualPathingNodes.Add(BSPathingLocation(spRequest->Goal.Location));
        else
            spSolution->bIncompletePath = spSolution->VirtualPathingNodes.QSize() > 1;
    }
    else if (infoPath.Infos.QSize() == 1 && !bResult)
    {
        FUN_1425204f0(&QPathBuilderTracker(), DAT_1430315d0);
    }

    return bResult;
}
}   // namespace f4m_142521d00
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
