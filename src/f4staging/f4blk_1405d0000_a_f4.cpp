// src/f4staging/f4blk_1405d0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1405daa60
namespace f4m_1405daa60 {
class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T* current;
    explicit BSTArrayIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
};

template<class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* buffer() const { return static_cast<T*>(data); }
    BSTArrayIterator<T> begin() const { 
        T* current = 0;
        if (size) current = buffer();
        return BSTArrayIterator<T>(current);
     }
    BSTArrayIterator<T> end() const { 
        T* last = 0;
        if (size) last = buffer() + size;
        return BSTArrayIterator<T>(last);
     }
    T& operator[](unsigned index) { return buffer()[index]; }
};
class BGSLocation;
class TESQuest;
class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    virtual bool Load() = 0;
    virtual void InitItem() = 0;
    virtual const BSFixedString& QType() const = 0;
    virtual TESQuest* QExternalQuest() const = 0;
    virtual void ClearExternalQuest() = 0;
    virtual void UpdateFromExternalAlias() const = 0;
    virtual BGSBaseAlias* GetLinkedAlias() const = 0;
    BSFixedString aliasName;
    TESQuest* owningQuest;
    unsigned aliasID, flags;
    bool HasExternalLink() const { return ((flags >> 20) & 1) != 0; }
    void DetachFromAlias(BGSBaseAlias*);
    void UpdateLinkedAliases() const;
};
class BSReadWriteLock {
    unsigned writerThread, lock;
public:
    void LockForWrite();
    void UnlockWrite();
};
struct BSWriteLockGuard {
    BSReadWriteLock* lock;
    explicit BSWriteLockGuard(BSReadWriteLock* ptr) : lock(ptr) { lock->LockForWrite(); }
    ~BSWriteLockGuard() { if (lock) lock->UnlockWrite(); }
};
class IOManager;
extern IOManager* DAT_145fff088;
class IOTask {
public:
    virtual ~IOTask();
    char taskState[0x28];
    volatile long refCount;
};
class IOManager { public: void CancelTask(IOTask*, void*); };
struct HandleArray {
    unsigned capacity;
    union { unsigned local; unsigned* heap; };
    BSTArrayBase items;
    unsigned* buffer() { return capacity & 0x80000000 ? &local : heap; }
    void eraseFirst() {
        unsigned remaining = items.size - 1;
        unsigned count = remaining < 1 ? remaining : 1;
        unsigned source = items.size - count;
        items.MoveItems(buffer(), 0, source, count, sizeof(unsigned));
        --items.size;
    }
};
struct LocationEntry {
    unsigned key;
    BGSLocation* value;
    LocationEntry* next;
};
extern void FUN_14049d660(unsigned const&, BGSLocation* const&);
struct LocationMap {
    char metadata[12];
    unsigned capacity;
    unsigned freeCount, freeOffset;
    char allocator[16];
    LocationEntry* entries;
    __forceinline void clear() {
        if (entries) {
            LocationEntry* entry = entries;
            for (unsigned left = capacity; left--; ++entry) {
                if (entry->next) {
                    FUN_14049d660(entry->key, entry->value);
                    entry->next = 0;
                }
            }
            LocationEntry* storage = entries;
            MemoryManager::Instance().Deallocate(storage, false);
            entries = 0;
            capacity = 0;
        } else {
            capacity = 0;
        }

        freeCount = 0;
        freeOffset = 0;
    }
};
struct RefPromoteAutoLock { RefPromoteAutoLock(); ~RefPromoteAutoLock(); };
extern void FUN_14018ca80(RefPromoteAutoLock*);
extern void FUN_14018cb20(RefPromoteAutoLock*);
inline RefPromoteAutoLock::RefPromoteAutoLock() { FUN_14018ca80(this); }
inline RefPromoteAutoLock::~RefPromoteAutoLock() { FUN_14018cb20(this); }
extern BSFixedString DAT_1459da838, DAT_1458e29a8;
extern unsigned DAT_1438cce04;
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class H> class BSPointerHandle : public H {
public:
    explicit BSPointerHandle(unsigned ref) { value = ref; }
    BSPointerHandle(const BSPointerHandle& ref) { value = ref.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
class BGSRefAlias : public BGSBaseAlias {
public:
    void RemoveFromRef(RefHandle) const;
};
class BGSDynamicPersistenceManager;
extern BGSDynamicPersistenceManager* DAT_1458d0888;
extern void FUN_14018beb0(BGSDynamicPersistenceManager*, const BSTArray<unsigned>*, TESForm*);
class TESQuest : public TESForm {
public:
    char instanceAndFileData[0x50];
    BSTArray<BGSBaseAlias*> pAliasesA;
    LocationMap pAliasedLocMap;
    BSTArray<HandleArray> hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    char questData[0x1d8];
    unsigned uiTotalRefsAliased;
    char stageAndEditorID[0x14];
    const class BGSStoryEvent* pStartEventData;
    IOTask* spPromoteTask;
    BSTArray<unsigned> PromotedRefsArray;
    void ReserveAliasedForms(bool) const;
    void ClearAliases();
};

// src: PC_PDB_2019 0x1405daa60
void TESQuest::ClearAliases() {
    RefPromoteAutoLock promotelocker;
    {
        BSWriteLockGuard guard(&AliasAccessLock);
        ReserveAliasedForms(false);
        if (spPromoteTask) {
            DAT_145fff088->CancelTask(spPromoteTask, 0);
            IOTask* task = spPromoteTask;
            if (task) {
                spPromoteTask = 0;
                if (!_InterlockedDecrement(&task->refCount))
                    delete task;
            }
        }
        for (unsigned i = 0; i < pAliasesA.size; ++i) {
            BGSBaseAlias* alias = pAliasesA[i];
            if (alias && (alias->QType().pData == DAT_1459da838.pData ||
                          alias->QType().pData == DAT_1458e29a8.pData)) {
                while (hAliasedHandlesA[i].items.size) {
                    RefHandle ref(hAliasedHandlesA[i].buffer()[0]);
                    hAliasedHandlesA[i].eraseFirst();
                    --uiTotalRefsAliased;
                    if (ref.value != DAT_1438cce04)
                        static_cast<BGSRefAlias*>(alias)->RemoveFromRef(ref);
                }
            }
        }
        if (PromotedRefsArray.size) {
            FUN_14018beb0(DAT_1458d0888, &PromotedRefsArray, this);
            if (PromotedRefsArray.data) {
                PromotedRefsArray.Deallocate();
                PromotedRefsArray.size = 0;
            }
        }

        pAliasedLocMap.clear();
        void* eventData = const_cast<BGSStoryEvent*>(pStartEventData);
        MemoryManager::Instance().Deallocate(eventData, false);
        pStartEventData = 0;
        RemoveChange(0x10000000);
        for (auto alias : pAliasesA) {
            if (alias) {
                if (alias->HasExternalLink()) {
                    BGSBaseAlias* linked = alias->GetLinkedAlias();
                    if (linked)
                        alias->DetachFromAlias(linked);
                }
                alias->UpdateLinkedAliases();
            }
        }
    }
}
}   // namespace f4m_1405daa60

// @f4 0x1405dadd0
namespace f4m_1405dadd0 {
class BGSLocation;
class BGSStoryEvent;
class TESObjectREFR;

// A read/write lock (private copy of the flag-only BSReadWriteLock.h with the two members called here).
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;           // 0x4
};

// Holds a lock for writing for its scope.  src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// ---- BSTHashMap (the scatter table family; KillTable from the verified Clear of BGSScene::KillSDM 0x14058a7e0) ----
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(Entry* apEntries) const { MemoryManager::Instance().Deallocate(apEntries, false); }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    void Clear(bool abFreeMemory = true);

private:
    // src: PC_PDB_2019 private template KillTable<F>(F&, bool) (kept copies e.g. 0x14016e430)
    template <class F>
    void KillTable(F& aFunctor, bool abFreeMemory)
    {
        typename Traits::entry_type* pEntry = pTable;
        if (pEntry) {
            unsigned int uiCount = this->uiSize;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    aFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
            if (abFreeMemory) {
                Traits::allocator_type::Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        } else {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

protected:
    typename Traits::entry_type* pTable;
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

// BSTScatterTableKernel<...unsigned int, BGSLocation*...>::NoOpFunctor (0x14049d660): its decorated name is not in the
// shared symbol map, so the location map's Clear passes it under its address name
void FUN_14049d660(const unsigned int& arKey, BGSLocation* const& arValue);

typedef BSTScatterTableTraits<unsigned int, BGSLocation*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation*, BSTScatterTableDefaultKVStorage> >, 8>
    AliasedLocTraits;

template <>
inline void BSTScatterTableBase<AliasedLocTraits>::Clear(bool abFreeMemory)
{
    KillTable(FUN_14049d660, abFreeMemory);
}

// ---- BSTSmallArray / BSTArray (the iterator recipe) ----
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();   // 0x141b11be0

    unsigned int uiCapacity : 31;   // 0x00
    unsigned int bLocal : 1;
};

template <unsigned int BUFFER_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() const { return bLocal ? const_cast<char*>(cLocalBuffer) : pHeapBuffer; }

    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[BUFFER_SIZE];
    };   // 0x08
};

template <class T, unsigned int COUNT>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * COUNT>, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 (BSTArray::Clear(bool), kept copies e.g. 0x141439fc0)
    void Clear(bool abFreeMemory = true)
    {
        if (this->QBuffer())
        {
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle<TESObjectREFR>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// The visitor TESQuest::ClearPartialAliasFill runs over its aliased references.  src: PC_PDB_2019
// (<lambda_70f841fb9da9444230baebd0b11ce1ca>, ForEachAliasedRef's functor; it captures nothing)
struct lambda_70f841fb9da9444230baebd0b11ce1ca
{
    // Q14: a lambda's closure has a constructor; built through it the empty temporary stores nothing (a value-initialized
    // POD struct would store a zero byte), and being a temporary it lets the unlock at the end become a tail call
    lambda_70f841fb9da9444230baebd0b11ce1ca() {}
};

// src: PC_PDB_2019 (TESQuest, 752 bytes): the members this function uses, at their PDB offsets
class TESQuest
{
public:
    void ClearPartialAliasFill();

    template <class F>
    void ForEachAliasedRef(const F& aFunctor) const;   // ForEachAliasedRef<lambda_70f841fb...> 0x1405e8d10

    char pad000[0x88];
    BSTHashMap<unsigned int, BGSLocation*> pAliasedLocMap;                                                       // 0x88
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;          // 0xb8
    BSReadWriteLock AliasAccessLock;                                                                            // 0xd0
    char pad0d8[0x2b0 - 0xd8];
    unsigned int uiTotalRefsAliased;                                                                            // 0x2b0
    unsigned short usCurrentStage;                                                                              // 0x2b4
    bool bAlreadyRun;                                                                                           // 0x2b6
    char pad2b7[0x2c8 - 0x2b7];
    const BGSStoryEvent* pStartEventData;                                                                       // 0x2c8
};

// src: PC_PDB_2019 0x1405dadd0
void TESQuest::ClearPartialAliasFill()
{
    BSAutoWriteLock kLock(&AliasAccessLock);
    ForEachAliasedRef(lambda_70f841fb9da9444230baebd0b11ce1ca());
    pAliasedLocMap.Clear();
    for (BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>, BSTArrayHeapAllocator>::iterator it = hAliasedHandlesA.begin(), itEnd = hAliasedHandlesA.end(); it != itEnd; ++it)
        (*it).Clear();
    uiTotalRefsAliased = 0;
    pStartEventData = 0;
}
}   // namespace f4m_1405dadd0

// @f4 0x1405daf40
namespace f4m_1405daf40 {
// src: modding community
struct BSReadWriteLock {
    void UnlockWrite();

    uint32_t owningThread;
    uint32_t lockCount;
};

void FUN_141b109b0(BSReadWriteLock* lock);

// Holds a write lock for a scope.  src: modding community (BSAutoWriteLock)
struct BSAutoWriteLock {
    explicit BSAutoWriteLock(BSReadWriteLock* lock) : lock(lock) { FUN_141b109b0(lock); }
    ~BSAutoWriteLock() {
        if (lock) {
            lock->UnlockWrite();
        }
    }

    BSReadWriteLock* lock;
};

class GlobalLock_14018ca80 {
public:
    GlobalLock_14018ca80();

    uint8_t unk00;
};

void FUN_14018cb20(GlobalLock_14018ca80* lock);

class RegisteredObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void** GetOwner();
};

extern void* DAT_1458e29a8;

struct ObjectRegistry {
    void FUN_1405daf40(RegisteredObject* object);
    uint32_t FUN_1405e2c50(RegisteredObject* object);
    void FUN_1405f3070(uint32_t index);

    uint8_t unk000[0xd0];
    BSReadWriteLock lock;
};

// Unregisters the object unless it belongs to the global owner.
void ObjectRegistry::FUN_1405daf40(RegisteredObject* object) {
    if (!object) {
        return;
    }
    if (*object->GetOwner() == DAT_1458e29a8) {
        return;
    }
    GlobalLock_14018ca80 globalLock;
    {
        BSAutoWriteLock guard(&lock);
        uint32_t index = FUN_1405e2c50(object);
        if (index != 0xffffffff) {
            FUN_1405f3070(index);
        }
    }
    FUN_14018cb20(&globalLock);
}
}   // namespace f4m_1405daf40
