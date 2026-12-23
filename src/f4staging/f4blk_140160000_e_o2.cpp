// src/f4staging/f4blk_140160000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <stdint.h>

// @f4 0x14016e0a0
namespace f4m_14016e0a0 {
struct Obj_14016e0a0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void* Resolve(void* arg);
    char pad[0x1a - 8];
    uint8_t kind;           // 0x1a
};

struct Slot_14016e0a0
{
    void** out;             // 0x00
    void* arg;              // 0x08
};

struct Query_14016e0a0
{
    uint8_t* kind;          // 0x00
    Slot_14016e0a0** slot;  // 0x08
};

struct Entry_14016e0a0
{
    Obj_14016e0a0* obj;     // 0x00
    char pad08[0x20];
};

struct Array_14016e0a0
{
    Entry_14016e0a0* data;  // 0x00
    uint32_t capacity;      // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10

    Entry_14016e0a0* begin() { return size == 0 ? 0 : data; }
    Entry_14016e0a0* end() { return size == 0 ? 0 : data + size; }

    int FUN_14016e0a0(Query_14016e0a0* query);
};

int Array_14016e0a0::FUN_14016e0a0(Query_14016e0a0* query)
{
    int result = 1;
    Entry_14016e0a0* it = begin();
    Entry_14016e0a0* last = end();
    for (; it != last; ++it)
    {
        Obj_14016e0a0* obj = it->obj;
        if (obj->kind == *query->kind)
        {
            Slot_14016e0a0* slot = *query->slot;
            *slot->out = obj->Resolve(slot->arg);
            result = *slot->out == 0;
        }
        else
            result = 1;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14016e0a0

// @f4 0x14016e160
namespace f4m_14016e160 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* FUN_140e7ace0(void* object);
void* FUN_140e7ad00(void* object);
void FUN_1400244d0(BSSpinLock* lock, const char* name);
uint32_t FUN_14016e0a0(void* object, PointerPair* pair);

uint32_t FUN_14016e160(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_14016e0a0(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_14016e160

// @f4 0x14016e210
namespace f4m_14016e210 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel14016e210 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_14016e0a0(void*, void**);

int FUN_14016e210(Rel14016e210* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel14016e210* obj = (Rel14016e210*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_14016e0a0(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_14016e210

// @f4 0x14016e2b0
namespace f4m_14016e2b0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A handle to a playing sound.  src: modding community (Buffout 4 PDB, name)
class BSSoundHandle {
public:
    // BSSoundHandle::Release  // src: modding community (Buffout 4 PDB)
    void FUN_141ac88c0(bool stop);

    uint32_t soundID;
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
struct BSTSmartPointerIntrusiveRefCount;

// A pointer that holds a reference on its object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return ptr; }

    T* ptr;
};

namespace {
// The sound of one animation event.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct AnimSoundEntry {
    uint32_t refCount;
    BSSoundHandle sound;
};
}

// A hash table: names to animation sounds.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class AnimSoundTable {
public:
    struct Entry {
        BSFixedString key;
        BSTSmartPointer<AnimSoundEntry> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_788da6c5ea08fe4d0b93c55262e44eaf_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_14016e2b0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_788da6c5ea08fe4d0b93c55262e44eaf_: releases each sound (its type has no name in C++).
struct ReleaseSounds788da6c5 {
    BSContainer::ForEachResult operator()(BSFixedString& name, BSTSmartPointer<AnimSoundEntry>& entry)
    {
        entry->sound.FUN_141ac88c0(true);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void AnimSoundTable::FUN_14016e2b0<ReleaseSounds788da6c5>(ReleaseSounds788da6c5& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_14016e2b0

// @f4 0x14016e350
namespace f4m_14016e350 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void FUN_14016f830(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool FUN_14016e350(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        FUN_14016f830(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_14016e350

// @f4 0x14016e3c0
namespace f4m_14016e3c0 {
struct SharedResource;

struct ResourcePointer
{
    SharedResource* resource;
};

struct ResourceEntry
{
    uint32_t key;
    ResourcePointer value;
    ResourceEntry* next;
};

struct ResourceTable
{
    uint32_t reserved00;
    uint32_t capacity;
    uint64_t reserved08;
    ResourceEntry* endOfChain;
};

ResourcePointer& FUN_14016f920(ResourcePointer* destination, const ResourcePointer& source);

inline ResourceEntry* FindResource(const ResourceTable* table, ResourceEntry* buckets,
                                   uint32_t hash, const uint32_t* key)
{
    ResourceEntry* found = 0;
    if (buckets)
    {
        ResourceEntry* entry = &buckets[(table->capacity - 1) & hash];
        if (entry && entry->next)
        {
            const uint32_t lookupKey = *key;
            do
            {
                if (entry->key == lookupKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry && entry != table->endOfChain);
        }
    }
    return found;
}

bool FUN_14016e3c0(const ResourceTable* table, ResourceEntry* buckets, uint32_t hash,
                  const uint32_t* key, ResourcePointer* output)
{
    ResourceEntry* entry = FindResource(table, buckets, hash, key);
    const bool found = entry != 0;
    if (found)
    {
        FUN_14016f920(output, entry->value);
    }
    return found;
}
}   // namespace f4m_14016e3c0

// @f4 0x14016e430
namespace f4m_14016e430 {
class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
};
extern char DAT_1438cc980[];       // MemoryManager singleton buffer
extern uint32_t DAT_1438cce00;     // MemoryManager init fence
inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

extern char DAT_140170490[];   // inner table functor: void(const BSFixedString&, const BSTSmartPointer<AnimSoundEntry>&)
void FUN_14016e550(void* apTable, void* apFunctor, bool abFreeMemory);   // inner BSTScatterTableBase<BSFixedString, AnimSoundEntry...>::KillTable

template <uint32_t A, uint32_t B> class BSUntypedPointerHandle { public: uint32_t iHandle; };
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
};
class TESObjectREFR;

struct BSTSmartPointerIntrusiveRefCount {
};
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() { Release(pObject); }
    static void Release(T* p) {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->~T();
            GetMemoryManager().Deallocate(p, false);
        }
    }
    T* pObject;
};

namespace {
class RefAnimSounds {
public:
    ~RefAnimSounds() { FUN_14016e550(&kSounds, DAT_140170490, true); }
    uint64_t unk00;
    char kSounds[0x28];          // 08 BSTHashMap<BSFixedString, BSTSmartPointer<AnimSoundEntry>>
    volatile long uiRefCount;    // 30
};
}

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSTSmartPointer<RefAnimSounds, BSTSmartPointerIntrusiveRefCount> RefAnimSoundsPtr;

template <class K, class V>
struct BSTScatterTableDefaultKVStorage {
    K GetKey() const { return key; }
    K key;     // 00
    V value;   // 08
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : public S<K, V> {
    BSTScatterTableEntry* pNext;   // 10
};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E, uint32_t N> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class H, class A>
struct BSTScatterTableTraits {
    typedef K KeyType;
    typedef V ValueType;
    typedef BSTScatterTableEntry<K, V, S> EntryType;
};

template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::EntryType EntryType;
    template <class F>
    void KillTable(F& aFunctor, bool abFreeMemory);
    uint32_t unk00;
    uint32_t uiCapacity;    // 04
    uint32_t uiFree;        // 08
    uint32_t uiFreeIndex;   // 0c
    const EntryType* pSentinel;   // 10
    uint64_t unk18;
    EntryType* pEntries;    // 20
};

typedef BSTScatterTableTraits<RefHandle, RefAnimSoundsPtr, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<RefHandle>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<RefHandle, RefAnimSoundsPtr, BSTScatterTableDefaultKVStorage>, 8> > RefAnimSoundsTraits;
typedef void RefAnimSoundsFunctor(const RefHandle&, const RefAnimSoundsPtr&);

// src: PC_PDB_2019 0x14016e430
template <>
template <>
void BSTScatterTableBase<RefAnimSoundsTraits>::KillTable<RefAnimSoundsFunctor>(RefAnimSoundsFunctor& aFunctor, bool abFreeMemory) {
    if (pEntries) {
        EntryType* pEntry = pEntries;
        uint32_t uiCount = uiCapacity;
        while (uiCount) {
            --uiCount;
            if (pEntry->pNext) {
                aFunctor(pEntry->GetKey(), pEntry->value);
                RefAnimSounds* pSounds = pEntry->value.pObject;
                pEntry->pNext = 0;
                RefAnimSoundsPtr::Release(pSounds);
            }
            ++pEntry;
        }
        if (abFreeMemory) {
            void* pMemory = pEntries;
            GetMemoryManager().Deallocate(pMemory, false);
            uiCapacity = 0;
            pEntries = 0;
        }
    } else {
        uiCapacity = 0;
    }
    uiFree = uiCapacity;
    uiFreeIndex = uiCapacity;
}
}   // namespace f4m_14016e430

// @f4 0x14016e550
namespace f4m_14016e550 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14016e550 {
    volatile long refCount;
};

struct Cls_14016e550 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Entry_14016e550 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void FUN_14016e550(Cls_14016e550* self, void (*callback)(void*, void*), uint8_t flag)
{
    Entry_14016e550* entry = static_cast<Entry_14016e550*>(self->unk20);
    if (entry != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (entry->unk10 != nullptr) {
                    callback(entry, &entry->unk08);
                    RefCounted_14016e550* rbx = static_cast<RefCounted_14016e550*>(entry->unk08);
                    entry->unk10 = nullptr;
                    if (rbx != nullptr) {
                        if (_InterlockedDecrement(&rbx->refCount) == 0) {
                            FUN_141b41e60(reinterpret_cast<uint8_t*>(rbx) + 0x10);
                            if (DAT_1438cce00 != 2) {
                                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                            }
                            FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
                        }
                    }
                    FUN_141b41e60(entry);
                }
                entry = reinterpret_cast<Entry_14016e550*>(reinterpret_cast<uint8_t*>(entry) + 0x18);
            } while (count != 0);
        }
        if (flag != 0) {
            void* block = self->unk20;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, false);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t n = self->unk04;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace f4m_14016e550

// @f4 0x14016e670
namespace f4m_14016e670 {
// src: reasoned name from the reference count released by the table.
struct ReferencedFormTable;

// src: reasoned names from the occupied slots and their chain links.
struct FormTableEntry;

struct FormTableSlot {
    ReferencedFormTable* table;
    FormTableEntry* next;
};

struct FormTableEntry {
    uint32_t formID;
    FormTableSlot slot;
};

// src: reasoned names from the slot walk and the free-slot bookkeeping.
struct FormTable {
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FormTableEntry* endOfChain;
    void* allocationContext;
    FormTableEntry* entries;
};

// src: reasoned names from the nested cleanup and atomic reference release.
struct ReferencedFormTable {
    uintptr_t owner;
    FormTable table;
    long refCount;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_140170490;

void FUN_1401710c0(ReferencedFormTable* table);
void FUN_14016e550(FormTable* table, const void* endOfChain, bool releaseStorage);
void FUN_141b0f450(MemoryManager* manager, int* state);

// src: reasoned name from clearing occupied slots and optionally freeing their storage.
void ClearFormTable(FormTable* table, const void* endOfChain, bool releaseStorage)
{
    FormTableEntry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->capacity;
        if (remaining) {
            do {
                --remaining;
                FormTableSlot& slot = entry->slot;
                if (slot.next) {
                    FUN_1401710c0(slot.table);
                    ReferencedFormTable* referencedTable = slot.table;
                    slot.next = nullptr;
                    if (referencedTable && _InterlockedDecrement(&referencedTable->refCount) == 0) {
                        FUN_14016e550(&referencedTable->table, &DAT_140170490, true);
                        if (DAT_1438cce00 != 2) {
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        DAT_1438cc980.Deallocate(referencedTable, false);
                    }
                }
                ++entry;
            } while (remaining);
        }

        if (releaseStorage) {
            FormTableEntry* entries = table->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(entries, false);
            table->capacity = 0;
            table->entries = nullptr;
        }
    } else {
        table->capacity = 0;
    }

    table->freeIndex = table->freeCount = table->capacity;
}
}   // namespace f4m_14016e670

// @f4 0x14016e790
namespace f4m_14016e790 {
struct RefObj_14016e790 {
    uint64_t unk00[6];
    volatile long refCount;
};

struct SmartPtr_14016e790;
extern "C" {
void FUN_14016f920(SmartPtr_14016e790* dst, const SmartPtr_14016e790* src);
}

struct SmartPtr_14016e790 {
    RefObj_14016e790* ptr;

    SmartPtr_14016e790(const SmartPtr_14016e790& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_14016e790 {
    uint32_t key;
    SmartPtr_14016e790 value;
    ScatterEntry_14016e790* next;
    ScatterEntry_14016e790(const uint32_t& newKey, const SmartPtr_14016e790& newValue, ScatterEntry_14016e790* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14016e790;
extern ScatterEntry_14016e790* FUN_1401702a0(ScatterTable_14016e790* table, ScatterEntry_14016e790* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_14016e790 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14016e790* sentinel;
    bool SetAt(ScatterEntry_14016e790* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14016e790* value);
};

// src: PC_PDB_2019 0x14016e790
bool ScatterTable_14016e790::SetAt(ScatterEntry_14016e790* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14016e790* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14016e790* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14016e790(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14016e790* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_14016f920(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14016e790* freeEntry = FUN_1401702a0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_14016e790* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_14016e790(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14016e790), entry, sizeof(ScatterEntry_14016e790));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_14016e790(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14016e790

// @f4 0x14016e920
namespace f4m_14016e920 {
struct FixedStr_14016e920;
extern "C" void FUN_141b41d70(FixedStr_14016e920* dst, const FixedStr_14016e920* src);

struct FixedStr_14016e920 {
    void* pData;
    __forceinline FixedStr_14016e920(const FixedStr_14016e920& o) { FUN_141b41d70(this, &o); }
};

struct RefObj_14016e920 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t member10;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);
void FUN_141b41e60(uint64_t* m);
}

struct SmartPtr_14016e920 {
    RefObj_14016e920* ptr;

    __forceinline SmartPtr_14016e920& operator=(const SmartPtr_14016e920& other) {
        RefObj_14016e920* old = ptr;
        RefObj_14016e920* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_141b41e60(&old->member10);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    __forceinline SmartPtr_14016e920(const SmartPtr_14016e920& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry_14016e920;
extern "C" void FUN_14016ff00(ScatterEntry_14016e920* dst, ScatterEntry_14016e920* next, const FixedStr_14016e920* key, const SmartPtr_14016e920* value);

struct ScatterEntry_14016e920 {
    FixedStr_14016e920 key;
    SmartPtr_14016e920 value;
    ScatterEntry_14016e920* next;

    __forceinline ScatterEntry_14016e920(ScatterEntry_14016e920* nextEntry, const FixedStr_14016e920& newKey, const SmartPtr_14016e920& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14016e920;
extern ScatterEntry_14016e920* FUN_140170300(ScatterTable_14016e920* table, ScatterEntry_14016e920* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_14016e920 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14016e920* sentinel;
    bool SetAt(ScatterEntry_14016e920* entries, uint32_t hash, const FixedStr_14016e920* key, const SmartPtr_14016e920* value);
};

// src: PC_PDB_2019 0x14016e920
bool ScatterTable_14016e920::SetAt(ScatterEntry_14016e920* entries, uint32_t hash, const FixedStr_14016e920* key, const SmartPtr_14016e920* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14016e920* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14016e920(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14016e920* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14016e920* freeEntry = FUN_140170300(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_14016e920* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_14016ff00(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14016e920), entry, sizeof(ScatterEntry_14016e920));
                        home->next = freeEntry;
                        FUN_14016ff00(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14016e920

// @f4 0x14016eaf0
namespace f4m_14016eaf0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_14016e790(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140170560(Object* object);

// Retries an operation until it succeeds.
void FUN_14016eaf0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_14016e790(object, object->field_20, value, id, arg, extra))
        FUN_140170560(object);
}
}   // namespace f4m_14016eaf0

// @f4 0x14016eb80
namespace f4m_14016eb80 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140170670(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14016e920(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14016eb80(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14016e920(table, table->entries, keyHash, key, value, extra)) {
        FUN_140170670(table);
    }
}
}   // namespace f4m_14016eb80

// @f4 0x14016eee0
namespace f4m_14016eee0 {
uint64_t FUN_1400244d0(uint64_t, uint32_t);

uint64_t FUN_14016eee0(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    if (arg2 == 0) {
        return arg1;
    }
    FUN_1400244d0(arg2, 0);
    return arg1;
}
}   // namespace f4m_14016eee0
