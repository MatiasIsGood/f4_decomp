// src/f4staging/f4blk_140760000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <float.h>
#include <intrin.h>
#include <new>

// @f4 0x14076ab60
namespace f4m_14076ab60 {
class BSPathingLocation {
public:
    NiPoint3 position;
};

namespace BSPathing {
enum TELEPORT_DOOR_PATH_RESTRICTION : int;
enum DOOR_LOCK_DISPOSITION : int;
}
class BSPathingLockData;

enum MEM_CONTEXT { kPathingContext = 0x4a };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }
private:
    MEM_CONTEXT previous;
};

// BSTArrayBase::SetAllocSize is not yet declared by the shared header.
extern "C" bool FUN_141b10f40(BSTArrayBase&, const BSTArrayBase::IAllocatorFunctor&, unsigned, unsigned, unsigned);

template <class T> class BSTArray {
public:
    bool SetAllocSize(unsigned count) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        return FUN_141b10f40(array, functor, allocator.capacity, count, sizeof(T));
    }

private:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

class TESObjectREFR;
struct TeleportLink {
    TESObjectREFR* door;
    NiPoint3 position;
};

class TeleportPath {
public:
    void Clear();
    BSTArray<TeleportLink> departures;
    BSTArray<TeleportLink> arrivals;
    NiPoint3 start;
    NiPoint3 goal;
};

class TeleportDoorSearch {
public:
    TeleportDoorSearch();
    virtual ~TeleportDoorSearch();
    bool BuildNodePath(const BSPathingLocation&, const BSPathingLocation&, TeleportPath*,
                       BSPathing::TELEPORT_DOOR_PATH_RESTRICTION, float, BSPathingLockData*, BSPathing::DOOR_LOCK_DISPOSITION);
private:
    unsigned char searchState[0x1c8];
};

class Pathing {
public:
    bool BuildTeleportDoorPath(const BSPathingLocation&, const BSPathingLocation&, TeleportPath*,
                               BSPathing::TELEPORT_DOOR_PATH_RESTRICTION, float, BSPathingLockData*, BSPathing::DOOR_LOCK_DISPOSITION);
};

// src: PC_PDB_2019 0x14076ab60
bool Pathing::BuildTeleportDoorPath(const BSPathingLocation& start, const BSPathingLocation& goal, TeleportPath* path,
                                    BSPathing::TELEPORT_DOOR_PATH_RESTRICTION restriction, float maxDistance,
                                    BSPathingLockData* locks, BSPathing::DOOR_LOCK_DISPOSITION lockDisposition) {
    AutoMemContext context(kPathingContext);
    TeleportDoorSearch search;
    path->Clear();
    path->departures.SetAllocSize(10);
    path->arrivals.SetAllocSize(10);
    if (search.BuildNodePath(start, goal, path, restriction, maxDistance, locks, lockDisposition)) {
        path->start = start.position;
        path->goal = goal.position;
        return true;
    }
    return false;
}
}   // namespace f4m_14076ab60

// @f4 0x14076aea0
namespace f4m_14076aea0 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    long refCount;

    void Delete() throw() { DeleteThis(); }
    void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            Delete();
    }
};

class NiAVObject;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned handle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) { handle = o.handle; }
    bool operator==(const BSPointerHandle& o) const { return handle == o.handle; }
};

class TESForm { public: virtual ~TESForm(); char record[0x18]; };
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
template <class T>
class NiPointer {
public:
    T* ptr;
    NiPointer() throw() : ptr(0) {}
    NiPointer(const NiPointer& o) throw() : ptr(o.ptr)
    {
        if (ptr)
            ptr->IncRefCount();
    }
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }
    void Set(T* value) throw()
    {
        T* old = ptr;
        if (old != value) {
            if (value)
                value->IncRefCount();
            ptr = value;
            if (old)
                old->DecRefCount();
        }
    }
};

// One slot of the handle manager's table.
struct HandleEntry {
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T Object;
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
    {
        unsigned value = aHandle.handle;
        if (!value) {
            spSmartPointerOut.Set(0);
        } else {
            unsigned index = value & 0x1fffff;
            HandleEntry& entry = DAT_1438cd030[index];
            spSmartPointerOut.Set(static_cast<T*>(entry.object));
            if (!(entry.state & 0x4000000) || ((entry.state ^ value) & 0x3e00000) != 0 ||
                (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != index) {
                spSmartPointerOut.Set(0);
            }
        }
        return spSmartPointerOut.ptr != 0;
    }
};

class DoorPointer : public NiPointer<TESObjectREFR> {
public:
    DoorPointer(const RefHandle& door) {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(door, *this);
    }
};
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& location) : x(location.x), y(location.y), z(location.z) {}
};
class TESWorldSpace;
class TESObjectCELL;
class BSPathingCell {};
class PathingCell : public BSPathingCell {
public:
    TESWorldSpace* GetWorldSpace() const;
    TESObjectCELL* GetInteriorCell() const;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> CellPtr;
class BSNavmeshInfo {
public:
    char connectivity[0x50];
    CellPtr spCell;
};
struct FindTriangleForLocationFilter {
    void* table;
    float minDelta, maxDelta;
};
extern char DAT_142c49170[], DAT_142c49158[];
class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    void* pNavMeshes;
    CellPtr spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    BSPathingLocation(const NiPoint3&, const CellPtr&);
    ~BSPathingLocation();
    const BSNavmeshInfo* GetNavmesh() const { return pNavMesh; }
    const CellPtr& GetCell() const;
    bool ResolveNavMeshInfo();
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter&);
    const BSNavmeshInfo* GetBestNavMeshInfo() const;
    void SetNavMeshInfo(const BSNavmeshInfo*);
    void SetTriangleIndex(unsigned short);
};
class PathingDoor {
public:
    RefHandle QDoor() const;
};
class DoorTeleportData;
extern DoorTeleportData* FUN_14047fc20(const TESObjectREFR*);
extern const NiPoint3& FUN_1400dff90(DoorTeleportData*);
struct ParentSpaceNode {
    bool bIsWorldSpace;
    TESWorldSpace* pWorldSpace;
    TESObjectCELL* pCell;
    ParentSpaceNode(bool worldSpace, TESObjectCELL* cell, TESWorldSpace* world)
        : bIsWorldSpace(worldSpace), pWorldSpace(world), pCell(cell) {}
};
struct TeleportLink {
    TESObjectREFR* pPathNodeDoor;
    NiPoint3 m_kDestinationPosition;
    TeleportLink(TESObjectREFR* door, const NiPoint3& position)
        : pPathNodeDoor(door), m_kDestinationPosition(position) {}
};
extern char DAT_142c4a948[], DAT_142c496c8[];
template <class T> class PathArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    __forceinline void append(const T& value) {
        struct Functor { void* table; BSTArrayHeapAllocator* heap; };
        Functor functor = {DAT_142c4a948, this};
        unsigned index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.table = DAT_142c496c8;
        if (index != ~0u)
            new (static_cast<T*>(data) + index) T(value);
    }
};
class TeleportPath {
public:
    PathArray<ParentSpaceNode> Spaces;
    PathArray<TeleportLink> Doors;
    NiPoint3 Start, End;
    bool bWorldMapOnly;
};
template <class T> struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    T& operator[](unsigned i) const { return static_cast<T*>(data)[i]; }
};
extern void FUN_1405157d0(ScrapArray<PathingDoor*>*);
extern void FUN_141b10fc0(BSTArrayBase*);
struct BSScrapNavmeshInfoPath {
    ScrapArray<const BSNavmeshInfo*> meshes;
    ScrapArray<PathingDoor*> doors;
    BSScrapNavmeshInfoPath();
    ~BSScrapNavmeshInfoPath() {
        FUN_1405157d0(&doors);
        if (meshes.data) {
            meshes.Deallocate();
            meshes.size = 0;
        }
        FUN_141b10fc0(&meshes);
    }
};
class BSPathingLockData;
class BSPathing {
public:
    enum DOOR_LOCK_DISPOSITION { kDefaultLockDisposition };
    bool BuildNavmeshInfoPathUsingPrecomputedPaths(BSPathingLockData* apActorLockData, const NiPoint3& arStartLocation,
    const BSNavmeshInfo* apStartMesh, const NiPoint3& arGoalLocation, const BSNavmeshInfo* apGoalMesh,
    BSScrapNavmeshInfoPath& arOutNavmeshInfoPath, BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisposition);
};

class TeleportDoorSearch {
public:
    unsigned __int64 searchState[(0x1d0-8)/8];
    TeleportDoorSearch();
    virtual ~TeleportDoorSearch();
};
extern bool FUN_14077c920(TeleportDoorSearch*, const BSPathingLocation&, const BSPathingLocation&,
    TeleportPath*, int, float, BSPathingLockData*, BSPathing::DOOR_LOCK_DISPOSITION);
class Pathing : public BSPathing {
public:
    bool BuildLowPath(BSPathingLocation& aOrigin, BSPathingLocation& aDestination, TeleportPath* apRetPath,
        BSPathingLockData* apActorLockData, DOOR_LOCK_DISPOSITION aeDoorLockDisp, bool abRunTeleportSearchIfNoNavmeshPath);
};

// src: PC_PDB_2019 0x14076aea0
bool Pathing::BuildLowPath(BSPathingLocation& aOrigin, BSPathingLocation& aDestination, TeleportPath* apRetPath,
    BSPathingLockData* apActorLockData, DOOR_LOCK_DISPOSITION aeDoorLockDisp, bool abRunTeleportSearchIfNoNavmeshPath) {
    bool found = false;
    if (aOrigin.ResolveNavMeshInfo() && aDestination.ResolveNavMeshInfo()) {
        if (aDestination.usTriangle == 0xffff) {
            BSPathingLocation scraplocation(aDestination.Location, aDestination.GetCell());
            FindTriangleForLocationFilter filter = {DAT_142c49170, FLT_MAX, FLT_MAX};
            if (scraplocation.ResolveToClosestNavmeshAndTriangle(filter)) {
                aDestination.SetNavMeshInfo(scraplocation.GetBestNavMeshInfo());
                aDestination.SetTriangleIndex(scraplocation.usTriangle);
                aDestination.Location.x = scraplocation.Location.x;
                aDestination.Location.y = scraplocation.Location.y;
                aDestination.Location.z = scraplocation.Location.z;
            }
            filter.table = DAT_142c49158;
        }
        BSScrapNavmeshInfoPath infoPath;
        found = BuildNavmeshInfoPathUsingPrecomputedPaths(apActorLockData, aOrigin.Location, aOrigin.GetNavmesh(),
            aDestination.Location, aDestination.GetNavmesh(), infoPath, aeDoorLockDisp);
        if (found) {
            PathingCell* cell = static_cast<PathingCell*>(infoPath.meshes[0]->spCell.ptr);
            ParentSpaceNode space(cell->GetWorldSpace() != 0, cell->GetInteriorCell(), cell->GetWorldSpace());
            apRetPath->Spaces.append(space);
            for (unsigned i = 0; i < infoPath.doors.size; ++i) {
                if (infoPath.doors[i]) {
                    DoorPointer spdoor(infoPath.doors[i]->QDoor());
                    TeleportLink link(spdoor.ptr, FUN_1400dff90(FUN_14047fc20(spdoor.ptr)));
                    apRetPath->Doors.append(link);
                    PathingCell* cell = static_cast<PathingCell*>(infoPath.meshes[i + 1]->spCell.ptr);
                    ParentSpaceNode nextSpace(cell->GetWorldSpace() != 0, cell->GetInteriorCell(), cell->GetWorldSpace());
                    apRetPath->Spaces.append(nextSpace);
                }
            }
            apRetPath->Start = aOrigin.Location;
            apRetPath->End = aDestination.Location;
        }
    }
    if (!found && abRunTeleportSearchIfNoNavmeshPath) {
        TeleportDoorSearch teleSearch;
        found = FUN_14077c920(&teleSearch, aOrigin, aDestination, apRetPath, 0, 0.0f, apActorLockData, aeDoorLockDisp);
    }
    return found;
}
}   // namespace f4m_14076aea0
