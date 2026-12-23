// src/f4staging/f4blk_1424d0000_b_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1424dbc30
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1424dbc30 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (base, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) static_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && static_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the dereference and the arrow): the count is the
// object's reference-counted base
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer();
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer();
    NiPointer(T* apObject);
    ~NiPointer();

    operator T*() const;
    T* operator->() const;

    T* m_pObject;
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const;
    const T* operator->() const;
    BSTArrayConstIterator& operator++();

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayIterator: base, the pointer constructor, the destructor, the
// dereference, the arrow and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*pCurrent); }
    T* operator->() const;
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, begin and end)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray();
    ~BSTArray();

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    BSTArrayConstIterator<T> begin() const;
    BSTArrayConstIterator<T> end() const;
};

class BSPathingCell;
class NavMeshInfo;
class BSNavmeshObstacleData;
class BSNavmeshObstacleUndoData;
struct BSNavmeshClosedDoorInfo;
class BSNavmeshCoverEdge;
struct BSNavmeshEdgeExtraInfo;
class BSNavmeshInfo;
struct BSNavmeshTriangle;
struct BSNavmeshTriangleDoorPortal;
struct BSNavmeshVertex;
struct BSNavmeshWaypoint;
class TESObjectCELL;

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x30)
struct BSNavmeshGrid
{
    BSNavmeshGrid();

    unsigned int iGridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    NiPoint3 GridBoundsMin;
    NiPoint3 GridBoundsMax;
    BSTArray<unsigned short, BSTArrayHeapAllocator>* GridData;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slot 1, the members at their offsets and
// GetTriangleCount, the size, 0x208; the maps are gaps named by their offset)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    struct DisabledLink;

    BSNavmesh();

    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;

    unsigned int GetTriangleCount() const { return Triangles.size; }

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;
    BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator> DoorPortals;
    BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator> ClosedDoors;
    BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator> CoverArray;
    unsigned char unknown0a0[0x30];
    BSNavmeshGrid MeshGrid;
    BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator> Obstacles;
    unsigned char unknown118[0x8];
    BSTArray<unsigned short, BSTArrayHeapAllocator> ObstaclePOVs;
    unsigned char unknown138[0x90];
    BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator> DisabledLinksA;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spParentCell;
    BSNavmeshInfo* pNavmeshInfo;
    BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator> WaypointsA;
};

// src: PDB 1.10.155 (the destructor, virtual slot 1, the size, 0x8)
class TESChildCell
{
public:
    virtual ~TESChildCell();
    virtual TESObjectCELL* GetSaveParentCell() const = 0;
};

// src: PDB 1.10.155 (bases, the destructor, the constructor, the overrides declared, the size, 0x230)
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
public:
    NavMesh();

    virtual ~NavMesh();
    virtual void Save();
    virtual bool SavesBefore(TESForm* apForm);
    virtual bool SavesBefore(FORM* apGroupFORM);
    virtual void ProcessBeforeSave();
    virtual TESObjectCELL* GetSaveParentCell() const;
    virtual unsigned int QNavmeshID() const;
};

// src: PC_PDB_2019 0x14255b100, 0x14255b140, 0x14255b1a0; src: PDB 1.10.155 (the destructor, the constructor,
// CutNavmesh with its parameters, members at their offsets, the size, 0x28)
class BSNavmeshObstacleCutter
{
public:
    BSNavmeshObstacleCutter();
    ~BSNavmeshObstacleCutter();

    bool CutNavmesh(BSNavmesh& arNavmesh, const NiPointer<BSNavmeshObstacleData>& arBox, const bool abRemoveOverlapped,
                    const bool abAddUndoData);

    NiPointer<BSNavmeshObstacleData> spObstacle;
    BSNavmeshObstacleUndoData* pUndoData;
    BSTArray<unsigned short, BSTArrayHeapAllocator> OverlappedTriangles;
};

// src: PDB 1.10.155 (the base, virtual slot 1, the size, 0x50; the members are one gap named by their offset)
class BSThread
{
public:
    BSThread(const BSThread&);
    BSThread();
    BSThread& operator=(const BSThread&);

    virtual ~BSThread();
    virtual unsigned int ThreadProc();

    unsigned char unknown008[0x48];
};

// src: PDB 1.10.155 (the constructor, the destructor, members at their offsets, the size, 0x8)
class BSEventFlag
{
public:
    BSEventFlag(bool abManual, bool abInitialState, const char* apName);
    ~BSEventFlag();

    void* hEvent;
};

namespace DynamicNavmesh
{
    struct OperationRecord;
    struct PrecutActivationRecord;

    // src: PDB 1.10.155 (base, members at their offsets, the size, 0x50)
    class BuildTask : public BSIntrusiveRefCounted
    {
    public:
        BSTArray<OperationRecord, BSTArrayHeapAllocator> BuildOperationsA;        // 08
        BSTArray<PrecutActivationRecord, BSTArrayHeapAllocator> BuildPrecutTogglesA;  // 20
        BSTArray<unsigned int, BSTArrayHeapAllocator> BuildNewNavmeshesToPrecutA;     // 38
    };

    // src: PDB 1.10.155 (members at their offsets, the size, 0xc0; the untouched members are gaps named by their
    // offset)
    struct OperationRecord
    {
        unsigned char unknown000[0x70];
        BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavmeshToInject;  // 70
        unsigned char unknown078[0x18];
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA;  // 90
        unsigned char unknown0a8[0x18];
    };

    // src: PC_PDB_2019 0x1424dbc30; src: PDB 1.10.155 (base, the constructor, members at their offsets, the size,
    // 0xb8; the nested records)
    class BuildThread : public BSThread
    {
    public:
        struct InjectedNavmeshRecord;
        struct NavmeshReplacementRecord;

        BuildThread();

    private:
        void CutInjectedNavmeshes();

    public:

        BSTArray<NavmeshReplacementRecord, BSTArrayHeapAllocator> CurrentNavmeshReplacementsA;      // 50
        BSTArray<InjectedNavmeshRecord, BSTArrayHeapAllocator> InjectedNavmeshesA;                  // 68
        BSTArray<NavMeshInfo*, BSTArrayHeapAllocator> PreviousInjectedNavmeshesA;                   // 80
        BSEventFlag HasWork;                                                                        // 98
        BSEventFlag WorkComplete;                                                                   // a0
        BSTSmartPointer<BuildTask, BSTSmartPointerIntrusiveRefCount> spBuildTask;                 // a8
        bool Exiting;                                                                               // b0
    };

    // src: PDB 1.10.155 (members at their offsets, the size, 0x20)
    struct BuildThread::InjectedNavmeshRecord
    {
        unsigned int uiNavmeshID;                                                              // 00
        BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spParentCell;       // 08
        NavMeshInfo* pInfo;                                                                    // 10
        BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavmesh;                // 18
    };

    // src: PC_PDB_2019 0x1424dbc30
    void BuildThread::CutInjectedNavmeshes()
    {
        for (InjectedNavmeshRecord& record : InjectedNavmeshesA)
        {
            // Q14: the copy of this record's navmesh pointer, held across both loops, kept for the bytes (the PDB lists no such local)
            BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavmesh = record.spNavmesh;
            if (spNavmesh.pPtr && spNavmesh->GetTriangleCount() > 0)
            {
                for (OperationRecord& operation : spBuildTask->BuildOperationsA)
                {
                    if (!operation.spNavmeshToInject.pPtr)
                    {
                        BSNavmeshObstacleCutter cutter;
                        for (NiPointer<BSNavmeshObstacleData>& spObstacle : operation.spObstaclesA)
                            cutter.CutNavmesh(*spNavmesh, spObstacle, true, false);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1424dbc30
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
