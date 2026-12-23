// src/f4staging/f4blk_140750000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <new>
#include <windows.h>
#include <string.h>

// @f4 0x1407582c0
namespace f4m_1407582c0 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& other)
    {
        T* object = other.m_pObject;
        if (object)
            object->IncRefCount();
        m_pObject = object;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct BSTScatterTableDefaultKVStorage {
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    typedef V ValueType;

    bool IsEmpty() const { return !next; }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class E>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator() : entry(0), last(0) {}
    BSTScatterTableIterator(E* apTable, uint32_t size) : entry(0), last(0)
    {
        if (apTable) {
            entry = apTable;
            last = apTable + size;
            Skip();
        }
    }
    explicit BSTScatterTableIterator(E* apEnd) : entry(apEnd), last(apEnd) {}

    bool IsValid() const { return entry >= last || !entry->IsEmpty(); }
    void Skip()
    {
        while (!IsValid())
            ++entry;
    }

    BSTScatterTableIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && entry->IsEmpty());
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }
    E* operator->() const { return entry; }
    E& operator*() const { return *entry; }

    E* entry;
    E* last;
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableIterator<Entry> iterator;

    iterator begin() const { return iterator(entries, size); }
    iterator end() const { return iterator(entries ? entries + size : 0); }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
};

enum DEBUGTEXT_LOCATION {
};

class IDebugText {
public:
    virtual ~IDebugText();
    virtual void Unk01();
    virtual void Unk02(DEBUGTEXT_LOCATION aeLocation, int aiCount);
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Print(DEBUGTEXT_LOCATION aeLocation, int aiColor, const char* apFormat, ...);
};

class ObstacleTaskData {
public:
    void PrintDebugText(DEBUGTEXT_LOCATION aeLocation, IDebugText* apText);
};

class BSNavmeshObstacleData : public NiRefObject {
public:
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    unsigned int uiFormID;
};

class BSNavmeshObstacleUndoData : public NiRefObject {
public:
    int eType;
    NiPointer<BSNavmeshObstacleData> spObstacle;
};

class BSNavmesh : public NiRefObject {
public:
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator> ObstacleUndoA;
};

class TESChildCell {
public:
    virtual ~TESChildCell();
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if (!_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)))
            delete this;
    }
};

extern BSReadWriteLock DAT_145a05fd0;

class NavMeshArray : public BSTArray<NiPointer<NavMesh>, BSTArrayHeapAllocator> {
public:
    NiPointer<NavMesh> GetNavMesh(uint32_t auiIndex)
    {
        BSAutoReadLock lock(DAT_145a05fd0);
        NavMesh* pNavMesh = auiIndex >= size ? 0 : (*this)[auiIndex].m_pObject;
        return NiPointer<NavMesh>(pNavMesh);
    }
};

class TESObjectCELL;

class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
};

class TESObjectCELL : public TESForm {
public:
    void GetDataXandY(int& arX, int& arY) const;
    NavMeshArray* GetNavMeshArray();
    bool IsInterior() const { return (cCellFlags & 1) != 0; }

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t cCellFlags;
    uint8_t unk41;
    uint8_t unk42;
    uint8_t unk43;
    uint8_t unk44;
    uint8_t unk45;
    uint8_t unk46;
    uint8_t unk47;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    TESWorldSpace* pWorldSpace;
};

class TES {
public:
    TESObjectCELL* GetCurrentCell();
};

extern TES* DAT_145aa4288;

class BSNavmeshReferenceObstacleArray : public NiRefObject {
};

namespace {
struct DebugTextPrinterFunctor {
    DebugTextPrinterFunctor(IDebugText* apText) : pText(apText) {}
    BSContainer::ForEachResult FUN_140762db0(unsigned int auiFormID, NiPointer<BSNavmeshReferenceObstacleArray> aspArray);

    IDebugText* pText;
};
}

class NavMeshObstacleManager {
public:
    void PrintDebugText(IDebugText* apText);

    bool unk00;
    bool bUpdateAllObstacles;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> FormIDMap;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    BSTHashMap<unsigned int, ObstacleTaskData*, BSTDefaultScatterTable> CurrentNavMeshTaskMap;
    BSTArray<ObstacleTaskData*, BSTArrayHeapAllocator> BackgroundTasks;
};

// src: PC_PDB_2019 0x1407582c0
void NavMeshObstacleManager::PrintDebugText(IDebugText* apText)
{
    apText->Print(static_cast<DEBUGTEXT_LOCATION>(0), 1, "Background Tasks:");
    for (uint32_t i = 0; i < BackgroundTasks.size; ++i)
        BackgroundTasks[i]->PrintDebugText(static_cast<DEBUGTEXT_LOCATION>(0), apText);
    apText->Unk02(static_cast<DEBUGTEXT_LOCATION>(0), 3);
    apText->Print(static_cast<DEBUGTEXT_LOCATION>(0), 1, "Next Batch:");
    DebugTextPrinterFunctor ftor(apText);
    for (BSTHashMap<unsigned int, ObstacleTaskData*, BSTDefaultScatterTable>::iterator it = CurrentNavMeshTaskMap.begin(), itEnd = CurrentNavMeshTaskMap.end(); it != itEnd; ++it)
        it->second->PrintDebugText(static_cast<DEBUGTEXT_LOCATION>(0), apText);
    apText->Print(static_cast<DEBUGTEXT_LOCATION>(2), 1, "Current Navmeshes:");
    if (DAT_145aa4288->GetCurrentCell()) {
        int cellx;
        int celly;
        DAT_145aa4288->GetCurrentCell()->GetDataXandY(cellx, celly);
        TESObjectCELL* pCurrentCell = DAT_145aa4288->GetCurrentCell();
        if (!pCurrentCell->IsInterior() && pCurrentCell->pWorldSpace) {
            TESWorldSpace* pWorldSpace = pCurrentCell->pWorldSpace;
            for (int x = cellx - 1; x <= cellx + 1; ++x) {
                for (int y = celly - 1; y <= celly + 1; ++y) {
                    TESObjectCELL* pCell = pWorldSpace->GetCellFromKey((static_cast<short>(x) << 16) | static_cast<unsigned short>(y));
                    if (pCell) {
                        NavMeshArray* pNavMeshes = pCell->GetNavMeshArray();
                        if (pNavMeshes) {
                            for (uint32_t i = 0; i < pNavMeshes->size; ++i) {
                                NiPointer<NavMesh> spNavMesh = pNavMeshes->GetNavMesh(i);
                                apText->Print(static_cast<DEBUGTEXT_LOCATION>(2), 1, "Navmesh %08x:", spNavMesh->iFormID);
                                for (uint32_t j = 0; j < spNavMesh->ObstacleUndoA.size; ++j) {
                                    NiPointer<BSNavmeshObstacleUndoData> spUndo = spNavMesh->ObstacleUndoA[j];
                                    switch (spUndo->eType) {
                                    case 1:
                                        apText->Print(static_cast<DEBUGTEXT_LOCATION>(2), 1, "\tObstacle %08x (ACTIVE)", spUndo->spObstacle ? spUndo->spObstacle->uiFormID : -1);
                                        break;
                                    case 2:
                                        apText->Print(static_cast<DEBUGTEXT_LOCATION>(2), 1, "\tObstacle %08x (UNDONE)", spUndo->spObstacle ? spUndo->spObstacle->uiFormID : -1);
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    apText->Print(static_cast<DEBUGTEXT_LOCATION>(1), 3, "Current Obstacles:");
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable>::iterator it = FormIDMap.begin(), itEnd = FormIDMap.end(); it != itEnd && result == BSContainer::kContinue; ++it)
        result = ftor.FUN_140762db0(it->first, it->second);
}
}   // namespace f4m_1407582c0

// @f4 0x140758740
namespace f4m_140758740 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};

struct SafeSleep {
    unsigned spins;
    SafeSleep() : spins(0) {}
    void Wait() {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class ObstacleTaskData;
template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Add(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        unsigned index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != unsigned(-1))
            new (static_cast<T*>(data) + index) T(value);
    }
};

class NavMeshObstacleManager {
public:
    char obstacleState[648];
    BSTArray<ObstacleTaskData*> ProcessedTasks;
    BSSpinLock ProcessedTaskLock;
    void AddProcessedTask(ObstacleTaskData* apTaskData);
};

// src: PC_PDB_2019 0x140758740
void NavMeshObstacleManager::AddProcessedTask(ObstacleTaskData* apTaskData)
{
    MemoryContextScope context(0x4b);
    unsigned thread = GetCurrentThreadId();
    long* count = reinterpret_cast<long*>(const_cast<uint32_t*>(&ProcessedTaskLock.lockCount));
    if (ProcessedTaskLock.owningThread == thread) {
        _InterlockedIncrement(count);
    } else {
        SafeSleep backoff;
        while (_InterlockedCompareExchange(count, 1, 0)) {
            backoff.Wait();
        }
        ProcessedTaskLock.owningThread = thread;
        _mm_mfence();
    }
    ProcessedTasks.Add(apTaskData);
    ProcessedTaskLock.Unlock();
}
}   // namespace f4m_140758740

// @f4 0x140758d10
namespace f4m_140758d10 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_140758d10
{
    explicit ScopedMemoryContext_140758d10(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140758d10() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class bhkNPCollisionObject;

class CollisionObjectArray_140758d10 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;
};

extern BSSpinLock DAT_145a06040;    // AddObstaclesLock

class NavMeshObstacleManager
{
public:
    void AddObstacleToUpdateList(const bhkNPCollisionObject* apColObj);

    char pad00[0x80];
    CollisionObjectArray_140758d10 ObstaclesToAddToUpdateA;     // 0x80
};

// src: PC_PDB_2019 0x140758d10
void NavMeshObstacleManager::AddObstacleToUpdateList(const bhkNPCollisionObject* apColObj)
{
    ScopedMemoryContext_140758d10 context(0x4b);
    DAT_145a06040.Lock();
    CollisionObjectArray_140758d10* array = &ObstaclesToAddToUpdateA;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(void*));
    if (index != 0xffffffff)
    {
        const bhkNPCollisionObject** slot = (const bhkNPCollisionObject**)array->data + index;
        if (slot)
            *slot = apColObj;
    }
    DAT_145a06040.Unlock();
}
}   // namespace f4m_140758d10

// @f4 0x140758df0
namespace f4m_140758df0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_140758df0
{
    explicit ScopedMemoryContext_140758df0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140758df0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class bhkNPCollisionObject;

class CollisionObjectArray_140758df0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;
};

extern BSSpinLock DAT_145a06048;    // RemoveObstaclesLock

class NavMeshObstacleManager
{
public:
    void RemoveObstacleFromUpdateList(const bhkNPCollisionObject* apColObj);

    char pad00[0x98];
    CollisionObjectArray_140758df0 ObstaclesToRemoveFromUpdateA;     // 0x98
};

// src: PC_PDB_2019 0x140758df0
void NavMeshObstacleManager::RemoveObstacleFromUpdateList(const bhkNPCollisionObject* apColObj)
{
    ScopedMemoryContext_140758df0 context(0x4b);
    DAT_145a06048.Lock();
    CollisionObjectArray_140758df0* array = &ObstaclesToRemoveFromUpdateA;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(void*));
    if (index != 0xffffffff)
    {
        const bhkNPCollisionObject** slot = (const bhkNPCollisionObject**)array->data + index;
        if (slot)
            *slot = apColObj;
    }
    DAT_145a06048.Unlock();
}
}   // namespace f4m_140758df0

// @f4 0x140758ed0
namespace f4m_140758ed0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

class BSCriticalSection {
public:
    void Lock() { EnterCriticalSection(&criticalSection); }
    void Unlock() { LeaveCriticalSection(&criticalSection); }

    CRITICAL_SECTION criticalSection;
};

struct BSTSetKeyValuePolicy {
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        return hash;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    K& GetValue() { return first; }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V&, BSTScatterTableEntry* nextEntry)
    {
        first = key;
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    BSTScatterTableEntry* next;
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }
    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140761080
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, template <class> class HashPolicy>
class BSTSet {
public:
    __forceinline void Insert(const K& key) { table.SetAt(key, key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, HashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> > table;
};

class bhkNPCollisionObject;

extern BSCriticalSection DAT_145a06018;

class NavMeshObstacleManager {
private:
    void OnLostCollisionObject(const bhkNPCollisionObject* apColObj);

public:
    uint64_t unk000[34];
    BSTSet<const bhkNPCollisionObject*, BSTScatterTableDefaultHashPolicy> LostCollisionObjectSet;
};

// src: PC_PDB_2019 0x140758ed0
void NavMeshObstacleManager::OnLostCollisionObject(const bhkNPCollisionObject* apColObj)
{
    AutoMemContext context(0x4b);
    BSAutoLock<BSCriticalSection> lock(DAT_145a06018);
    LostCollisionObjectSet.Insert(apColObj);
}
}   // namespace f4m_140758ed0
