// src/f4staging/f4blk_140c20000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <Windows.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <float.h>
#include <new>

// @f4 0x140c254c0
namespace f4m_140c254c0 {
// src: PC_PDB_2019 0x140c254c0

extern "C" __declspec(thread) int DAT_146a8c9c0;  // the thread's memory context

namespace BSContainer {
enum ForEachResult { Stop = 0, Continue = 1 };
}

struct MemoryContextScope {
    MemoryContextScope(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

class TESQuestTarget {
public:
    struct REF_DATA;

    char pad00[0x20];
    REF_DATA** pTargets;        // 0x20 TargetA
    unsigned __int64 uiCapacity;
    unsigned int uiTargetCount;  // 0x30

    struct iterator {
        iterator(REF_DATA** apCurrent) : pCurrent(apCurrent) {}
        REF_DATA* operator*() const { return *pCurrent; }
        iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        REF_DATA** pCurrent;
    };

    iterator begin() const { return iterator(uiTargetCount == 0 ? 0 : pTargets); }
    iterator end() const { return iterator(uiTargetCount == 0 ? 0 : pTargets + uiTargetCount); }

    template <class F>
    BSContainer::ForEachResult ForEachTarget(const F& arFunctor) const
    {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
            if (arFunctor.FUN_140c287e0(*it) != BSContainer::Continue) {
                return BSContainer::Stop;
            }
        }
        return BSContainer::Continue;
    }
};

class PipboyMapData {
public:
    class UpdateQuestTargetFunctor;
};

// the lambda in UpdateQuestTargetFunctor::operator(): updates the marker of one target reference
struct UpdateTargetRefFunctor {
    BSContainer::ForEachResult FUN_140c287e0(TESQuestTarget::REF_DATA* apRefData) const;

    PipboyMapData::UpdateQuestTargetFunctor* pThis;
};

class PipboyMapData::UpdateQuestTargetFunctor {
public:
    BSContainer::ForEachResult operator()(TESQuestTarget* apTarget);
};

BSContainer::ForEachResult PipboyMapData::UpdateQuestTargetFunctor::operator()(TESQuestTarget* apTarget)
{
    MemoryContextScope context(0x42);
    UpdateTargetRefFunctor Functor;
    Functor.pThis = this;
    apTarget->ForEachTarget(Functor);
    return BSContainer::Continue;
}
}   // namespace f4m_140c254c0

// @f4 0x140c257e0
namespace f4m_140c257e0 {
class HandleManager;
class TESWorldSpace;
class NiAVObject;
class PipboyObject;
struct _RTL_CRITICAL_SECTION;

// src: Windows API (kernel32 imports)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    // Q14: the assignment is written member by member; the implicit one copies the point through integer
    // registers and the code is 29 bytes shorter.
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
// src: modding-community layout (the position at d0)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14040f290
    TESWorldSpace* GetWorldspace();

    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t unk48;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t unk60;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t unk78;             // 78
    uint64_t unk80;             // 80
    uint64_t unk88;             // 88
    uint64_t unk90;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    uint64_t unka8;             // a8
    uint64_t unkb0;             // b0
    uint64_t unkb8;             // b8
    uint64_t unkc0;             // c0
    uint64_t unkc8;             // c8
    NiPoint3 data_location;     // d0
};

// src: PC_PDB_2019 (TESWorldSpace)
// src: modding-community layout (the world flags at 88)
class TESWorldSpace : public TESForm
{
public:
    // src: PC_PDB_2019 0x1404936d0
    void AdjustMapMarkerCoord(NiPoint3& arPoint, bool abReverse);

    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t unk48;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t unk60;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t unk78;             // 78
    uint64_t unk80;             // 80
    uint8_t cFlags;             // 88
};

// src: PC_PDB_2019 (MapMarker)
class MapMarker
{
public:
    // src: PC_PDB_2019 0x140af8bb0
    static bool GetPlayerMapPosition(NiPoint3& arPosition, TESWorldSpace* apWorld, NiAVObject* apObject);
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (owns the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (BSCriticalSection, the engine wrapper of a Windows critical section, 0x28 bytes)
// Lock and Unlock are what the lock guard calls.
class BSCriticalSection
{
public:
    void Lock() { EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(this)); }
    void Unlock() { LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(this)); }

    void* pDebugInfo;           // 00
    long lLockCount;            // 08
    long lRecursionCount;       // 0c
    void* hOwningThread;        // 10
    void* hLockSemaphore;       // 18
    uint64_t uiSpinCount;       // 20
};

// src: PC_PDB_2019 (PipboyDataGroup)
// src: reasoned name (the critical section that guards the group at 60)
class PipboyDataGroup
{
public:
    uint64_t unk00;             // 00
    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
    uint64_t unk18;             // 18
    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t unk48;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    BSCriticalSection DataLock; // 60
};

// src: PC_PDB_2019 (PipboyMapData, 0x238 bytes)
class PipboyMapData : public PipboyDataGroup
{
private:
    void UpdatePlayerMarkerPosition();

    // src: PC_PDB_2019 0x140c27740
    static void UpdateMarkerPosition(PipboyObject& arMarker, const NiPoint3& arPosition, float afScale);

public:

    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t unk168;                    // 168
    uint64_t unk170;                    // 170
    uint64_t unk178;                    // 178
    uint64_t unk180;                    // 180
    uint64_t unk188;                    // 188
    uint64_t unk190;                    // 190
    uint64_t unk198;                    // 198
    uint64_t unk1a0;                    // 1a0
    uint64_t unk1a8;                    // 1a8
    uint64_t unk1b0;                    // 1b0
    uint64_t unk1b8;                    // 1b8
    uint64_t unk1c0;                    // 1c0
    uint64_t unk1c8;                    // 1c8
    uint64_t unk1d0;                    // 1d0
    uint64_t unk1d8;                    // 1d8
    NiPoint3 PlayerLastLocalPosition;   // 1e0
    NiPoint3 PlayerLastWorldPosition;   // 1ec
    PipboyObject* pLocalPlayerMarker;   // 1f8
    PipboyObject* pWorldPlayerMarker;   // 200
};

// src: reasoned name (the player's handle and the player)
extern BSPointerHandle<TESObjectREFR> DAT_145aa4390;
extern TESObjectREFR* DAT_145aa4388;
// src: reasoned name (the scale of the player markers)
extern float DAT_142c48d68;

// src: PC_PDB_2019 0x140c257e0
// Moves the player's markers on the local and the world map of the Pip-Boy to where the player is now.
void PipboyMapData::UpdatePlayerMarkerPosition()
{
    // The player's position, moved onto the map of its worldspace.
    NiPoint3 localPosition;
    {
        BSPointerHandle<TESObjectREFR> hPlayer = DAT_145aa4390;
        // Q14: the lookup goes through an inline helper; a default-made owning holder handed straight to the
        // lookup zeroes the pointer before the handle copy and is 2 bytes longer.
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(hPlayer));
        localPosition = spref->data_location;
        TESWorldSpace* pWorld = spref->GetWorldspace();
        if (pWorld && !(pWorld->cFlags & 0x40))
            pWorld->AdjustMapMarkerCoord(localPosition, false);
    }
    PlayerLastLocalPosition = localPosition;

    // The player's position on the world map.
    MapMarker::GetPlayerMapPosition(PlayerLastWorldPosition, DAT_145aa4388->GetWorldspace(), 0);

    // Move both markers while the map data is locked.
    BSAutoLock<BSCriticalSection> lock(DataLock);
    UpdateMarkerPosition(*pLocalPlayerMarker, PlayerLastLocalPosition, DAT_142c48d68);
    UpdateMarkerPosition(*pWorldPlayerMarker, PlayerLastWorldPosition, DAT_142c48d68);
}
}   // namespace f4m_140c257e0

// @f4 0x140c25bb0
namespace f4m_140c25bb0 {
// src: PC_PDB_2019 0x140c25bb0

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

class BSCriticalSection
{
public:
    void Lock() { EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(cs)); }
    void Unlock() { LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(cs)); }
    char cs[0x28];
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESObjectREFR;
template <unsigned int N, unsigned int M> class BSUntypedPointerHandle { public: unsigned int uiHandle; };
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

class PipboyObject;
class PipboyValue
{
public:
    virtual ~PipboyValue();
};
class PipboyArray : public PipboyValue
{
public:
    void Clear();
};

struct MapMarkerData;

// identical-code-folded NoOpFunctor of the scatter-table kernel
void FUN_140c09fb0(const MapMarkerData* const& arKey, PipboyObject* const& arValue);

template <class K, class V>
struct MarkerEntry
{
    K key;
    V value;
    MarkerEntry* pNext;
};

struct TravelMarkerKernel
{
    typedef MarkerEntry<const MapMarkerData*, PipboyObject*> Entry;

    __forceinline void Clear()
    {
        if (pEntries) {
            Entry* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount--) {
                if (pEntry->pNext) {
                    FUN_140c09fb0(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
        }
        else {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiLastFree = uiCapacity;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;   // +0x04
    unsigned int uiFree;       // +0x08
    unsigned int uiLastFree;   // +0x0c
    Entry* pSentinel;          // +0x10
    void* pAllocPad;           // +0x18
    Entry* pEntries;           // +0x20
};

struct TravelMarkerMap
{
    __forceinline void Clear() { kKernel.Clear(); }
    void* pHashPad;              // +0x00
    TravelMarkerKernel kKernel;  // +0x08
};

struct RefrHandleMap
{
    char pad[0x30];
};

typedef BSPointerHandle<TESObjectREFR> RefrHandle;

template <class T>
struct BSTArrayIterator
{
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    T& operator*() const { return *pItem; }
    T* pItem;
};

struct HandleArray
{
    typedef BSTArrayIterator<RefrHandle> iterator;
    iterator begin() { return iterator(!uiSize ? 0 : pData); }
    iterator end() { return iterator(!uiSize ? 0 : pData + uiSize); }
    RefrHandle* pData;         // +0x00
    unsigned int uiCapacity;   // +0x08
    unsigned int uiPad0c;
    unsigned int uiSize;       // +0x10
};

struct PlayerData
{
    char pad0[0x738];
    HandleArray kTravelRefs;   // +0x738
};

extern "C" PlayerData* DAT_145aa4388;

class PipboyMapData
{
public:
    void PopulateTravelLocations(PipboyArray& arTravelLocationMarkers);

    struct AddTravelLocationFunctor
    {
        AddTravelLocationFunctor(PipboyArray& arArray, TravelMarkerMap& arMarkers, RefrHandleMap& arHandles)
            : rArray(arArray), rMarkers(arMarkers), rHandles(arHandles) {}
        BSContainer::ForEachResult operator()(RefrHandle& arHandle) const;
        PipboyArray& rArray;
        TravelMarkerMap& rMarkers;
        RefrHandleMap& rHandles;
    };

    char pad00[0x60];
    BSCriticalSection kLock;                   // +0x60
    char pad88[0xf0 - 0x88];
    TravelMarkerMap TravelLocationsMarkers;    // +0xf0
    RefrHandleMap TravelLocationRefrHandles;   // +0x120
};

void PipboyMapData::PopulateTravelLocations(PipboyArray& arTravelLocationMarkers)
{
    BSAutoLock<BSCriticalSection> kAutoLock(kLock);
    arTravelLocationMarkers.Clear();
    TravelLocationsMarkers.Clear();
    {
        AddTravelLocationFunctor visitor(arTravelLocationMarkers, TravelLocationsMarkers, TravelLocationRefrHandles);
        HandleArray& rRefs = DAT_145aa4388->kTravelRefs;
        for (HandleArray::iterator it = rRefs.begin(), itEnd = rRefs.end(); it != itEnd; ++it) {
            if (visitor(*it) != BSContainer::kContinue)
                break;
        }
    }
}
}   // namespace f4m_140c25bb0

// @f4 0x140c25cf0
namespace f4m_140c25cf0 {
class ScrapHeap {
public:
    void Deallocate(void* storage);
};

class MemoryManager {
public:
    static MemoryManager& GetSingleton();
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class BSTListScrapAllocator {
protected:
    static void Deallocate(void* storage) {
        if (storage)
            MemoryManager::GetSingleton().GetThreadScrapHeap()->Deallocate(storage);
    }
};

template <class T, class Allocator>
class BSTList : private Allocator {
    struct Node {
        Node* next;
        Node* previous;
        T value;
    };

public:
    class Iterator {
    public:
        explicit Iterator(Node* node) : node(node) {}
        bool operator!=(const Iterator& other) const { return node != other.node; }
        const T& operator*() const { return node->value; }
        void operator++() { node = node->next; }

    private:
        Node* node;
    };

    BSTList() : head(nullptr) {}
    ~BSTList() {
        Clear();
        Allocator::Deallocate(head);
    }
    void Clear();
    Iterator begin() const { return Iterator(head ? head->next : nullptr); }
    Iterator end() const { return Iterator(head); }

private:
    Node* head;
};

template <class T>
class BSScrapList : public BSTList<T, BSTListScrapAllocator> {};

template <class T>
class NiPointer {
public:
    T* operator->() const { return object; }

private:
    T* object;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

typedef BSScrapList<NiPointer<TESObjectREFR>> DoorList;

class TESObjectCELL {
public:
    void BuildLocalMapDoorList(DoorList& doors);
    bool IsAttached() const { return state == kAttached; }

private:
    enum { kAttached = 8 };
    char cellData[0x44];
    uint8_t state;
};

struct GridCell {
    TESObjectCELL* cell;
};

class GridCellArray {
public:
    GridCell* Get(unsigned int x, unsigned int y) const;
    unsigned int GetLength() const { return length; }

private:
    char gridData[0x10];
    unsigned int length;
};

class TES {
public:
    char worldData[0x18];
    GridCellArray* gridCells;
    char cellData[0x38];
    TESObjectCELL* interiorCell;
};

extern TES* DAT_145aa4288;

class BSAutoCriticalSection {
public:
    explicit BSAutoCriticalSection(CRITICAL_SECTION* section) : section(section) {
        EnterCriticalSection(section);
    }
    ~BSAutoCriticalSection() {
        if (section)
            LeaveCriticalSection(section);
    }

private:
    CRITICAL_SECTION* section;
};

class PipboyArray {
public:
    void Clear();
};

template <class T>
class MapIndexArray : private BSTArrayHeapAllocator, private BSTArrayBase {
public:
    void Clear() {
        if (data)
            size = 0;
    }
};

class PipboyMapData {
    void PopulateDoors(PipboyArray& markers);
    void AddDoorMarker(BSPointerHandle<TESObjectREFR> door, PipboyArray& markers);

    char dataGroup[0x60];
    CRITICAL_SECTION lock;
    char markersState[0xc8];
    MapIndexArray<unsigned int> doorMarkerIDs;
    MapIndexArray<unsigned int> doorRefIDs;
};

// src: PC_PDB_2019 0x140c25cf0
void PipboyMapData::PopulateDoors(PipboyArray& markers) {
    {
        BSAutoCriticalSection guard(&lock);
        markers.Clear();
        doorMarkerIDs.Clear();
        doorRefIDs.Clear();
    }

    DoorList doors;
    TES* world = DAT_145aa4288;
    if (TESObjectCELL* interior = world->interiorCell) {
        interior->BuildLocalMapDoorList(doors);
    } else if (GridCellArray* grid = world->gridCells) {
        for (unsigned int x = 0; x < grid->GetLength(); ++x) {
            for (unsigned int y = 0; y < grid->GetLength(); ++y) {
                TESObjectCELL* cell = grid->Get(x, y)->cell;
                if (cell && cell->IsAttached())
                    cell->BuildLocalMapDoorList(doors);
            }
        }
    }

    for (DoorList::Iterator door = doors.begin(); door != doors.end(); ++door)
        AddDoorMarker((*door)->GetHandle(), markers);
}
}   // namespace f4m_140c25cf0

// @f4 0x140c25e90
namespace f4m_140c25e90 {
class BSFixedStringCS {
    BSStringPool::Entry *pData;

  public:
    BSFixedStringCS(const BSFixedStringCS &) throw();
    BSFixedStringCS &operator=(const BSFixedStringCS &) throw();
    ~BSFixedStringCS() throw();
};
class BGSLocalizedString : public BSFixedStringCS {
  public:
    bool QEmpty() const throw();
};
class DoorTeleportData {
  public:
    const BGSLocalizedString &GetTeleportCellMapName() const throw();
};
class ExtraDataList;
extern const BGSLocalizedString &FUN_14008b8c0(const ExtraDataList *) throw();
class BSHandleRefObject : public NiRefObject {
  public:
    void release() {
        unsigned count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  public:
    char referenceData[0xd0];
    ExtraDataList *extraList;
    DoorTeleportData *GetTeleport() const throw();
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
  public:
    unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
  public:
    BSPointerHandle(const BSPointerHandle &other) { value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
template <class T> class NiPointer {
  public:
    T *pObject;
    explicit NiPointer(T *p) : pObject(p) {}
    ~NiPointer() {
        if (pObject)
            pObject->release();
    }
    T *operator->() const { return pObject; }
};
extern bool FUN_14000ab60(RefHandle &, TESObjectREFR *&) throw();
inline TESObjectREFR *ResolveDoor(RefHandle &handle) {
    TESObjectREFR *ref = 0;
    FUN_14000ab60(handle, ref);
    return ref;
}
class PipboyValue {
  public:
    PipboyValue(unsigned __int64 owner) throw();
    virtual ~PipboyValue();
    unsigned id;
    bool dirtyGame, dirtyCompanion;
    PipboyValue *parent;
};
template <class T> class PipboyPrimitiveValue : public PipboyValue {
  public:
    T value;
    PipboyPrimitiveValue(PipboyValue *owner, T initial)
        : PipboyValue(reinterpret_cast<size_t>(owner)), value(initial) {}
};
class PipboyObject : public PipboyValue {
    void AddMember(const BSFixedString &, PipboyValue *) throw();

  public:
    template <class T> void SetMember(const BSFixedString &key, const T &value) {
        typedef PipboyPrimitiveValue<T> Primitive;
        AddMember(key, new (MemoryManager::Instance().Allocate(sizeof(Primitive), 0, false))
                           Primitive(this, value));
    }
};
class PipboyArray {
  public:
    template <class T> T &CreateElement() throw();
};
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION *);
struct _RTL_CRITICAL_SECTION {
    void *debugInfo;
    long lockCount, recursionCount;
    void *owningThread;
    void *lockSemaphore;
    size_t spinCount;
};
class MarkerLock {
    _RTL_CRITICAL_SECTION *lock;

  public:
    explicit MarkerLock(_RTL_CRITICAL_SECTION *section) : lock(section) { EnterCriticalSection(lock); }
    ~MarkerLock() {
        if (lock)
            LeaveCriticalSection(lock);
    }
};
template <class T> class MarkerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  public:
    unsigned appendSlot() {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        return AddUninitialized(allocator, capacity, sizeof(T));
    }
    T *slot(unsigned i) { return static_cast<T *>(data) + i; }
};
namespace MapMarker {
enum MARKER_SCOPE { World, Local };
}
extern BSFixedString DAT_145a696c8, DAT_145a696d8, DAT_145a696e0, DAT_145a696f8;
class PipboyMapData {
    char dataGroup[0x60];
    _RTL_CRITICAL_SECTION criticalSection;
    char eventsAndTravelMarkers[0xc8];
    MarkerArray<PipboyObject *> DoorMarkers;
    MarkerArray<RefHandle> DoorRefrHandles;
    static void UpdateMarkerPositionFromRef(PipboyObject &, RefHandle, MapMarker::MARKER_SCOPE,
                                            float) throw();
    void AddDoorMarker(RefHandle aDoor, PipboyArray &arDoorMarkers);
};

// src: PC_PDB_2019 0x140c25e90
void PipboyMapData::AddDoorMarker(RefHandle aDoor, PipboyArray &arDoorMarkers) {
    NiPointer<TESObjectREFR> spdoorRef(ResolveDoor(aDoor));
    DoorTeleportData *teleport = spdoorRef->GetTeleport();
    BGSLocalizedString doorName = FUN_14008b8c0(spdoorRef->extraList);
    if (doorName.QEmpty())
        doorName = teleport->GetTeleportCellMapName();
    MarkerLock lock(&criticalSection);
    PipboyObject &marker = arDoorMarkers.CreateElement<PipboyObject>();
    marker.SetMember(DAT_145a696c8, doorName);
    marker.SetMember(DAT_145a696d8, 0.0f);
    marker.SetMember(DAT_145a696e0, 0.0f);
    marker.SetMember(DAT_145a696f8, false);
    UpdateMarkerPositionFromRef(marker, aDoor, MapMarker::Local, FLT_MAX);
    PipboyObject **slot = DoorMarkers.slot(DoorMarkers.appendSlot());
    if (slot)
        *slot = &marker;
    unsigned i = DoorRefrHandles.appendSlot();
    if (i != ~0u)
        new (DoorRefrHandles.slot(i)) RefHandle(aDoor);
}
}   // namespace f4m_140c25e90
