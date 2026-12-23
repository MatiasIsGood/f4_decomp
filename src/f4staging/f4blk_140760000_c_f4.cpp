// src/f4staging/f4blk_140760000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x14076c3b0
namespace f4m_14076c3b0 {
// src: PC_PDB_2019 0x14076c3b0

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class TESObjectCELL : public TESForm {};

class TESWorldSpace : public TESForm {
public:
    static int GetKeyForWorldCoord(const NiPoint3& arCoord);
};

class BGSWorldLocation {
public:
    bool GetCellOrWorld(TESObjectCELL*& arpCell, TESWorldSpace*& arpWorldSpace) const;

    NiPoint3 Point;  // 0x00
    TESForm* pSpace; // 0x10
};

// Key of a pathing cell: an exterior is its worldspace's form ID and the cell key of the coordinate, an interior
// cell is its own form ID (field names are descriptive).
struct PathingCellInfo {
    PathingCellInfo() : uiWorldSpaceID(0), uiCellID(0) {}

    uint32_t uiWorldSpaceID;  // 0x00
    uint32_t uiCellID;        // 0x04
};

class BSPathingCell;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pPtr;
};

class Pathing {
public:
    bool GetPathingCell(const BGSWorldLocation& arWorldLocation, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell);
    bool GetPathingCell(const PathingCellInfo& arCellInfo, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell);
};

bool Pathing::GetPathingCell(const BGSWorldLocation& arWorldLocation, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell) {
    ScopedMemoryContext kContext(0x47);
    PathingCellInfo newCellInfo;
    TESWorldSpace* pworldSpace = nullptr;
    TESObjectCELL* pcell = nullptr;
    arWorldLocation.GetCellOrWorld(pcell, pworldSpace);
    if (pworldSpace) {
        newCellInfo.uiWorldSpaceID = pworldSpace->iFormID;
        newCellInfo.uiCellID = TESWorldSpace::GetKeyForWorldCoord(arWorldLocation.Point);
    } else {
        newCellInfo.uiCellID = pcell->iFormID;
    }
    return GetPathingCell(newCellInfo, aspRetCell);
}
}   // namespace f4m_14076c3b0

// @f4 0x14076c470
namespace f4m_14076c470 {
// Memory contexts.  src: PDB 1.10.155
enum MEM_CONTEXT
{
    MC_NM_SYSTEM = 0x47,
};

// The thread's current memory context.  src: PDB 1.10.155
extern "C" __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// The last timer tick, stamped on cache entries.  src: reasoned
extern unsigned __int64 DAT_145b5b6d8;

// Switches the thread's memory context for its scope.  src: PDB 1.10.155
struct AutoMemContext
{
    explicit AutoMemContext(MEM_CONTEXT aeContext) : iOldMemContext(DAT_146a8c9c0) { DAT_146a8c9c0 = aeContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

namespace BSCRC32
{
    // src: PC_PDB_2019
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

// A cell's identity: its worldspace and cell.  src: PDB 1.10.155
struct PathingCellInfo
{
    unsigned int WorldSpaceID; // 0x0
    int iCellKey;              // 0x4
};

// The form in which a cell info reaches the cell constructor.  src: PC_PDB_2019
struct Position : PathingCellInfo
{
};

class BSPathingCell
{
public:
    virtual ~BSPathingCell(); // slot 0

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedExchangeAdd(&uiRefCount, -1) - 1; }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            delete this;
    }

    long uiRefCount; // 0x8
};

class PathingCell : public BSPathingCell
{
public:
    PathingCell(const Position* apPosition); // src: PC_PDB_2019

    PathingCellInfo Info; // 0x10
};

// Refcount release through BSIntrusiveRefCounted.  src: PDB 1.10.155
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { apObject->IncRef(); }
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            pObject->DecRefCount();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& aOther)
    {
        T* old = pPtr;
        T* next = aOther.pPtr;
        if (next == old) return *this;
        if (next)
            RefManager<T>::Acquire(next);
        pPtr = next;
        if (old)
            RefManager<T>::Release(old);
        return *this;
    }
    template <class U>
    BSTSmartPointer& operator=(const BSTSmartPointer<U, RefManager>& aOther)
    {
        T* old = pPtr;
        T* next = aOther.pPtr;
        if (next)
            RefManager<T>::Acquire(next);
        pPtr = next;
        if (old)
            RefManager<T>::Release(old);
        return *this;
    }
    BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr)
        {
            T* old = pPtr;
            if (apPtr)
                RefManager<T>::Acquire(apPtr);
            pPtr = apPtr;
            if (old)
                RefManager<T>::Release(old);
        }
        return *this;
    }

    T* pPtr; // 0x0
};

// A key/value pair.  src: PDB 1.10.155
template <class T0, class T1>
struct BSTTuple
{
    T0 first;  // 0x0
    T1 second; // 0x8
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class T0, class T1>
    unsigned int Add(T0 aaFirst, T1 aaSecond); // src: PC_PDB_2019
};

// One loaded-cell table entry.  src: PDB 1.10.155
struct LoadedCellEntry
{
    PathingCellInfo Key;                                                  // 0x0
    BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> Value; // 0x8
    LoadedCellEntry* pNext;                                               // 0x10
};

// The loaded-cells hash table.  src: PDB 1.10.155
struct LoadedCellsTable
{
    char pad0[0xC];
    unsigned int uiSize;               // 0xC
    unsigned int uiFree;               // 0x10
    unsigned int uiLastFree;           // 0x14
    LoadedCellEntry* pTerminator;      // 0x18
    char pad20[8];
    LoadedCellEntry* pTable;           // 0x28
};

class Pathing
{
public:
    // src: PC_PDB_2019 0x14076c470
    bool GetPathingCell(const PathingCellInfo& arCellInfo, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell);

    char pad0[0x88];
    BSSpinLock CellCacheLock; // 0x88
    LoadedCellsTable LoadedCells; // 0x90
    BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> >, BSTArrayHeapAllocator> RecentCells; // 0xC0
};

// Finds the pathing cell for a cell info, creating and caching it on a miss.  src: PC_PDB_2019 0x14076c470
static_assert(sizeof(PathingCellInfo)==8,"cell key");
static_assert(offsetof(PathingCell,Info)==0x10,"cell info");
static_assert(sizeof(PathingCell)==0x18,"cell allocation");
static_assert(sizeof(LoadedCellEntry)==0x18,"bucket stride");
static_assert(offsetof(LoadedCellEntry,Value)==8,"cell");
static_assert(offsetof(LoadedCellEntry,pNext)==0x10,"chain");
static_assert(offsetof(Pathing,CellCacheLock)==0x88,"lock");
static_assert(offsetof(Pathing,LoadedCells)+offsetof(LoadedCellsTable,uiSize)==0x9c,"size");
static_assert(offsetof(Pathing,LoadedCells)+offsetof(LoadedCellsTable,pTerminator)==0xa8,"end");
static_assert(offsetof(Pathing,LoadedCells)+offsetof(LoadedCellsTable,pTable)==0xb8,"buckets");
static_assert(offsetof(Pathing,RecentCells)==0xc0,"recent");
bool Pathing::GetPathingCell(const PathingCellInfo& arCellInfo, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell)
{
    AutoMemContext memContext(MC_NM_SYSTEM);
    BSAutoLock<BSSpinLock> cellCacheLock(CellCacheLock);
    BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> spCell;

    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&arCellInfo), 0);

    LoadedCellEntry* pFoundEntry = nullptr;
    LoadedCellEntry* pTable = LoadedCells.pTable;
    if (pTable != nullptr)
    {
        LoadedCellEntry* pEntry = &pTable[uiCRC & (LoadedCells.uiSize - 1)];
        if (pEntry != nullptr && pEntry->pNext != nullptr)
        {
            do
            {
                if (pEntry->Key.WorldSpaceID == arCellInfo.WorldSpaceID && pEntry->Key.iCellKey == arCellInfo.iCellKey)
                {
                    pFoundEntry = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != LoadedCells.pTerminator);
        }
    }

    bool found = pFoundEntry != nullptr;

    if (found)
    {
        if (pFoundEntry->Value.pPtr)
            spCell = pFoundEntry->Value;
    }
    if (!found)
    {
        typedef BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> > RecentEntry;

        unsigned __int64 uiOldestTime = -1;
        auto& recent = RecentCells;
        unsigned int uiOldestIndex = -1;
        unsigned int uiFoundIndex = -1;

        unsigned int uiSize = recent.size;
        for (unsigned int uiIndex = 0; uiIndex < uiSize; ++uiIndex)
        {
            if (uiFoundIndex != -1)
                break;
            RecentEntry& arEntry = static_cast<RecentEntry*>(recent.data)[uiIndex];
            PathingCell* pCell = arEntry.second.pPtr;
            if (pCell->Info.WorldSpaceID == arCellInfo.WorldSpaceID && pCell->Info.iCellKey == arCellInfo.iCellKey)
            {
                uiFoundIndex = uiIndex;
                uiOldestIndex = -1;
            }
            else if (arEntry.first < uiOldestTime)
            {
                uiOldestTime = arEntry.first;
                uiOldestIndex = uiIndex;
            }
        }

        unsigned __int64 uiLastTime = DAT_145b5b6d8;
        if (uiFoundIndex != -1)
        {
            static_cast<RecentEntry*>(recent.data)[uiFoundIndex].first = uiLastTime;
            if (static_cast<RecentEntry*>(recent.data)[uiFoundIndex].second.pPtr)
                spCell = static_cast<RecentEntry*>(recent.data)[uiFoundIndex].second;
        }
        else
        {
            void* pMemory = MemoryManager::Instance().Allocate(0x18, 0, false);
            if (pMemory != nullptr)
            {
                PathingCell* pNewCell = new (pMemory) PathingCell(static_cast<const Position*>(&arCellInfo));
                if (pNewCell != nullptr)
                    spCell = pNewCell;
            }

            if (RecentCells.size >= 0x20)
            {
                static_cast<RecentEntry*>(recent.data)[uiOldestIndex].first = uiLastTime;
                static_cast<RecentEntry*>(recent.data)[uiOldestIndex].second = spCell;
            }
            else
            {
                recent.Add(uiLastTime, spCell);
            }
        }
    }

    aspRetCell = spCell;
    return aspRetCell.pPtr != nullptr;
}
}   // namespace f4m_14076c470

// @f4 0x14076c9e0
namespace f4m_14076c9e0 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&refCount); }
protected:
    long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event> class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    uint8_t notifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { protected: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };

class NiPoint3A {
    __m128 value;
public:
    const NiPoint3A& operator=(const NiPoint3A& rhs) {
        value = rhs.value;
        return *this;
    }
};

class TESBoundObject : public TESForm {};
class TESObjectCELL;
class NiAVObject;
struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* objectReference;
};

// The base offsets are present in RTTI. The reference constructor at
// 0x1403eb590 initializes the event source before pParentCell and data.
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* object);
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* pPtr;
public:
    T* get() const { return pPtr; }
};

template <class T> class NiPointer {
    T* pPtr;
public:
    NiPointer() : pPtr(0) {}
    ~NiPointer() { if (pPtr) pPtr->DecRefCount(); }
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    NiPointer(const NiPointer& other) : pPtr(other.pPtr) {
        if (pPtr)
            pPtr->IncRefCount();
    }
private:
    NiPointer& operator=(const NiPointer&);
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
    uint32_t bits;
public:
    BSUntypedPointerHandle() : bits(0) {}
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
    Handle handle;
public:
    NiPointer<T> get() const;
};

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

template <class T, class Handle>
NiPointer<T> BSPointerHandle<T, Handle>::get() const
{
    NiPointer<T> result;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, result);
    return result;
}

struct BSIntrusiveRefCounted { long refCount; };
class BSPathingDoor : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingDoor();
};
class PathingDoor : public BSPathingDoor {
public:
    BSPointerHandle<TESObjectREFR> QDoor() const;
};

class Pathing {
public:
    virtual bool GetPathingDoorRefrAngle(const BSTSmartPointer<BSPathingDoor>& door, NiPoint3A& angle);
};

// src: PC_PDB_2019 0x14076c9e0
bool Pathing::GetPathingDoorRefrAngle(const BSTSmartPointer<BSPathingDoor>& door, NiPoint3A& angle)
{
    bool found = false;
    NiPointer<TESObjectREFR> reference = static_cast<PathingDoor*>(door.get())->QDoor().get();
    if (reference.get()) {
        angle = reference->data.angle;
        found = true;
    }
    return found;
}
}   // namespace f4m_14076c9e0
