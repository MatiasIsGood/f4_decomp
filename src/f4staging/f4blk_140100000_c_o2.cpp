// src/f4staging/f4blk_140100000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSimpleList.h"

// @f4 0x14010c210
namespace f4m_14010c210 {
extern "C" {
extern char FUN_1436d4fc8;
extern uint8_t FUN_1438cc980[];
extern uint32_t FUN_1438cce00;
bool __fastcall FUN_1407a7290(void* entry, void* data);
void __fastcall FUN_1407a7210(void* data);
void __fastcall FUN_141b6d030(void* entry);
void __fastcall FUN_141b0f450(void* mgr, uint32_t* state);
void __fastcall FUN_141b0f2e0(void* mgr, void* ptr, bool aligned);
void __fastcall FUN_14010b3d0(void* queue, void* entry);
}

namespace BSResource {

struct VolInt_14010c210 {
    volatile long v;
    explicit VolInt_14010c210(long x) : v(x) {}
};

struct Entry_14010c210 {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt_14010c210 uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue_14010c210 {
    uint8_t pad00[0x18];
};

struct EntryDBBase_14010c210 {
    uint8_t pad00[0x80];
    VolInt_14010c210 kLock;
    uint32_t pad84;
    Entry_14010c210** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x14564];
    Queue_14010c210 aQueues[0x80];

    void ReleaseEntry(Entry_14010c210* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x14010c210
void EntryDBBase_14010c210::ReleaseEntry(Entry_14010c210* apEntry, uint32_t auiSlot) {
    VolInt_14010c210 desired((long)0x80000000);
    VolInt_14010c210 expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (FUN_1407a7290(apEntry, apEntry->kData)) {
            VolInt_14010c210 des2((long)0x70000000);
            VolInt_14010c210 exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry_14010c210** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry_14010c210* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry_14010c210*>(&FUN_1436d4fc8);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt_14010c210 zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        FUN_1407a7210(apEntry->kData);
        if (apEntry) {
            FUN_141b6d030(apEntry);
            if (FUN_1438cce00 != 2) {
                FUN_141b0f450(FUN_1438cc980, &FUN_1438cce00);
            }
            FUN_141b0f2e0(FUN_1438cc980, apEntry, false);
        }
    } else {
        FUN_14010b3d0(&aQueues[(auiSlot - 1) & 0x7f], apEntry);
    }
}

} // namespace BSResource
}   // namespace f4m_14010c210

// @f4 0x14010c390
namespace f4m_14010c390 {
// src: reasoned
struct MemoryManager;
// src: reasoned
struct DeferredQueue;
// src: reasoned
struct EntrySubObject {};

// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);

// src: RTTI
struct MemoryManager {
    // src: reasoned
    static MemoryManager* GetSingleton();
};

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: reasoned
MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// src: RTTI
struct BSTAtomicValue {
    volatile long raw;
};

// src: reasoned
struct CacheEntry {
    uint32_t hash;
    uint32_t entryHeader04;
    uint32_t entryHeader08;
    BSTAtomicValue state;
    uint64_t entryData10;
    uint64_t entryData18;
    EntrySubObject subObj;
};

// src: reasoned
extern "C" bool FUN_1407b8c60(CacheEntry* entry, EntrySubObject* subObj);
// src: reasoned
extern "C" void FUN_1407b8be0(EntrySubObject* subObj);
// src: reasoned
extern "C" void FUN_141b6d030(CacheEntry* entry);
// src: reasoned
extern "C" void FUN_14010b510(DeferredQueue* queue, CacheEntry* entry);
// src: reasoned
extern "C" CacheEntry DAT_1436d4fc4;

// src: reasoned
struct DeferredQueue {
    uint64_t queueWords[3];
};

// src: reasoned
static long AtomicCompareExchange(BSTAtomicValue* target,
                                  long desiredVal,
                                  long expectedVal) {
    BSTAtomicValue desired = { desiredVal };
    BSTAtomicValue expected = { expectedVal };
    return _InterlockedCompareExchange(&target->raw, desired.raw, expected.raw);
}

// src: reasoned
static long AtomicExchange(BSTAtomicValue* target, long desiredVal) {
    BSTAtomicValue desired = { desiredVal };
    return _InterlockedExchange(&target->raw, desired.raw);
}

// BSResource::EntryDBBase::ReleaseEntry  // src: reasoned
struct HashCache {
    uint8_t headerData[0x80];
    BSTAtomicValue writeLock;
    uint32_t lockAlign;
    CacheEntry** table;
    uint32_t capacity;
    uint32_t tombstoneCount;
    uint32_t entryCount;
    uint8_t middleData[0x13600 - 0x9C];
    DeferredQueue deferredQueues[128];

    // src: reasoned
    void FUN_14010c390(CacheEntry* entry, uint32_t shardHint);
};

// src: reasoned
void HashCache::FUN_14010c390(CacheEntry* entry, uint32_t shardHint) {
    if (AtomicCompareExchange(&writeLock, static_cast<long>(0x80000000u), 0) == 0) {
        _mm_mfence();
        int status = 2;
        if (FUN_1407b8c60(entry, &entry->subObj)) {
            if (AtomicCompareExchange(&entry->state, 0x70000000, 0x40000000) == 0x40000000) {
                uint32_t mask = capacity - 1;
                uint32_t cap = capacity;
                uint32_t slot = entry->hash & mask;
                status = 3;
                CacheEntry** slots = table;
                do {
                    CacheEntry* cur = slots[slot];
                    if (cur == entry) {
                        slots[slot] = &DAT_1436d4fc4;
                        ++tombstoneCount;
                        --entryCount;
                        status = 0;
                        break;
                    }
                    if (!cur) {
                        cap = 1;
                    } else {
                        slot = (slot * 5 + 1) & mask;
                    }
                } while (--cap != 0);
            }
        }
        _mm_mfence();
        AtomicExchange(&writeLock, 0);

        if (status == 0 || status == 3) {
            FUN_1407b8be0(&entry->subObj);
            if (entry) {
                FUN_141b6d030(entry);
                FUN_141b0f2e0(MemoryManager::GetSingleton(), entry, false);
            }
            return;
        }
    }

    FUN_14010b510(&deferredQueues[(shardHint - 1) & 0x7Fu], entry);
}
}   // namespace f4m_14010c390

// @f4 0x14010c510
namespace f4m_14010c510 {
// Value handed to an interlocked operation; the member is volatile like the game's atomic values.
struct AtomicValue {
    volatile uint32_t value;
    AtomicValue(uint32_t v) : value(v) {}
};

struct AtomicFlags {
    uint32_t value;

    uint32_t CompareExchange(uint32_t newValue, uint32_t expected)
    {
        AtomicValue exchange(newValue);
        AtomicValue comparand(expected);
        return _InterlockedCompareExchange(reinterpret_cast<long*>(&value), exchange.value, comparand.value);
    }

    uint32_t Exchange(uint32_t newValue)
    {
        AtomicValue exchange(newValue);
        return _InterlockedExchange(reinterpret_cast<long*>(&value), exchange.value);
    }
};

struct ItemHandle {
    void* object;
};

struct Item {
    uint32_t hash;
    uint32_t unk04;
    uint32_t unk08;
    AtomicFlags state;
    uint64_t unk10;
    uint64_t unk18;
    ItemHandle handle;
};

struct ItemQueue {
    void* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
    uint32_t unk14;
};

struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern Item DAT_1436d4fcc;
void FUN_141b0f450(HeapManager* heap, int* state);
void FUN_141b0f2e0(HeapManager* heap, void* memory, bool aligned);
bool FUN_1407af790(Item* item, ItemHandle* handle);
void FUN_1407af6e0(ItemHandle* handle);
void FUN_141b6d030(Item* item);
void FUN_14010b470(ItemQueue* queue, Item* item);

struct ItemManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    AtomicFlags lock;
    uint32_t unk84;
    Item** entries;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t count;

    // One pending-release queue per frame slot (128 of them, far into the object).
    ItemQueue* GetQueue(uint32_t index)
    {
        return reinterpret_cast<ItemQueue*>(reinterpret_cast<uint8_t*>(this) + 0x22600) + index;
    }

    void FUN_14010c510(Item* item, uint32_t frame);
};

// Releases an item right away when the table lock is free and its state switches from 0x40000000 to 0x70000000:
// the item is removed from the open-addressed table (its slot becomes the tombstone) and freed.
// Otherwise the item goes to the pending queue of the frame slot.
void ItemManager::FUN_14010c510(Item* item, uint32_t frame)
{
    if (lock.CompareExchange(0x80000000, 0) == 0) {
        _mm_mfence();
        int result = 2;
        if (FUN_1407af790(item, &item->handle) && item->state.CompareExchange(0x70000000, 0x40000000) == 0x40000000) {
            uint32_t mask = capacity - 1;
            uint32_t index = item->hash & mask;
            uint32_t remaining = capacity;
            result = 3;
            do {
                Item* entry = entries[index];
                if (entry == item) {
                    entries[index] = &DAT_1436d4fcc;
                    ++freeCount;
                    --count;
                    result = 0;
                    break;
                }
                if (entry == 0)
                    remaining = 1;
                else
                    index = (index * 5 + 1) & mask;
            } while (--remaining);
        }
        _mm_mfence();
        lock.Exchange(0);
        if (result == 0 || result == 3) {
            FUN_1407af6e0(&item->handle);
            if (item) {
                FUN_141b6d030(item);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, item, false);
            }
            return;
        }
    }
    FUN_14010b470(GetQueue((frame - 1) & 0x7f), item);
}
}   // namespace f4m_14010c510

// @f4 0x14010c690
namespace f4m_14010c690 {
// addr: 0x14010c690
// src: PC_PDB_2019 0x14010c690
// src: public symbol name, PC_PDB_2019 0x14010c690

// BSFixedString
struct BSFixedString_14010c690
{
    const char* pData;

    ~BSFixedString_14010c690() { FUN_141b41e60(); }

    // release
    void FUN_141b41e60() throw();
};

// BSResource::EntryBase
struct EntryBase_14010c690;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool FUN_141b6e100(EntryBase_14010c690* apEntry) throw();

// BSResource::EntryQueue
struct EntryQueue_14010c690
{
    EntryBase_14010c690* pHead;
    EntryBase_14010c690* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void FUN_1400541c0(EntryBase_14010c690* apEntry) throw();
};

// BSResource::EntryDB for materials
struct EntryDB_14010c690
{
    uint8_t pad00000[0x100700];
    EntryQueue_14010c690 queues[32];
    uint32_t uiQueueIndex;
};

extern EntryDB_14010c690* DAT_1458cf070;

// BSResource::RHandleType
struct RHandle_14010c690
{
    EntryBase_14010c690* pEntry;

    RHandle_14010c690(EntryBase_14010c690* apEntry) : pEntry(apEntry) {}

    ~RHandle_14010c690()
    {
        EntryBase_14010c690* pOld = pEntry;
        if (pOld)
        {
            EntryDB_14010c690* pDB = DAT_1458cf070;
            if (FUN_141b6e100(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 31;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~31u);
                ((EntryQueue_14010c690*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->FUN_1400541c0(pOld);
            }
        }
    }
};

// BSResource::EntryDBTraits::CArgs
struct CArgs_14010c690
{
    uint64_t uiData;
    BSFixedString_14010c690 name;
};

// BSResource::StreamerTraits::StreamRequest
struct StreamRequest_14010c690
{
    uint8_t pad00[0x38];
    EntryBase_14010c690* pEntry;
};

// BSTLocklessQueue::PtrMultiProdCons
struct PtrMultiProdCons_14010c690
{
    StreamRequest_14010c690* cells[0x4000];
    uint8_t areas[0x200];

    // Add
    void FUN_140109260(StreamRequest_14010c690* apObject) throw();
};

// resource streamer with 8192 request slots
struct Streamer_14010c690
{
    StreamRequest_14010c690* pTable[0x4000];
    StreamRequest_14010c690 objects[0x2000];
    PtrMultiProdCons_14010c690 freeList;
    PtrMultiProdCons_14010c690 queue;
    CArgs_14010c690 cargs[0x2000];

    // ReleaseRequest
    void FUN_14010c690(StreamRequest_14010c690* apReq);
};

void Streamer_14010c690::FUN_14010c690(StreamRequest_14010c690* apReq)
{
    RHandle_14010c690 kHandle(apReq->pEntry);
    apReq->pEntry = 0;

    cargs[static_cast<uint32_t>(apReq - objects)].~CArgs_14010c690();

    queue.FUN_140109260(apReq);
}
}   // namespace f4m_14010c690

// @f4 0x14010c890
namespace f4m_14010c890 {
void FUN_14010c890(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14010c890

// @f4 0x14010c8f0
namespace f4m_14010c8f0 {
void FUN_14010c8f0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14010c8f0

// @f4 0x14010c950
namespace f4m_14010c950 {
struct TaggedRBNode_14010c950 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_14010c950* left;
    TaggedRBNode_14010c950* right;
    TaggedRBNode_14010c950** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_14010c950* GetParent() const {
        return reinterpret_cast<TaggedRBNode_14010c950*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_14010c950* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool FUN_140104770(TaggedRBNode_14010c950** rootPtr, TaggedRBNode_14010c950*& x, TaggedRBNode_14010c950*& xParent);
extern bool FUN_1401048b0(TaggedRBNode_14010c950** rootPtr, TaggedRBNode_14010c950*& x, TaggedRBNode_14010c950*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_14010c950(TaggedRBNode_14010c950* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_14010c950** rootPtr = node->rootPtr;
    TaggedRBNode_14010c950* x;
    TaggedRBNode_14010c950* xParent;
    TaggedRBNode_14010c950* y = node;
    TaggedRBNode_14010c950* cx;
    TaggedRBNode_14010c950* cp;

    TaggedRBNode_14010c950* left = node->left;
    TaggedRBNode_14010c950* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_14010c950* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = FUN_140104770(rootPtr, x, xParent);
            } else {
                done = FUN_1401048b0(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_14010c950

// @f4 0x14010caf0
namespace f4m_14010caf0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

inline void Free_14010caf0(void* p)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, p, false);
}

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class ImageSpaceModifierInstance {
public:
    virtual ~ImageSpaceModifierInstance();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

typedef BSSimpleList<NiPointer<ImageSpaceModifierInstance> > ModList;

void FUN_140106170(ModList* apNode);   // ~BSSimpleList

// src: PC_PDB_2019 0x14010caf0 (BSSimpleList<NiPointer<ImageSpaceModifierInstance> >::RemoveAll)
void FUN_14010caf0(ModList* apList, void (*apDeallocateFn)(ModList*, void*), void* apArg)
{
    while (apList->m_pkNext) {
        ModList* pNext = apList->m_pkNext->m_pkNext;
        apList->m_pkNext->m_pkNext = 0;
        if (apDeallocateFn) {
            apDeallocateFn(apList->m_pkNext, apArg);
        } else {
            ModList* pNode = apList->m_pkNext;
            if (pNode) {
                FUN_140106170(pNode);
                Free_14010caf0(pNode);
            }
        }
        apList->m_pkNext = pNext;
    }
    ImageSpaceModifierInstance* p = apList->m_item.m_pObject;
    if (p) {
        apList->m_item.m_pObject = 0;
        if (AtomicDecrement(&p->m_uiRefCount) == 0)
            p->DeleteThis();
    }
}
}   // namespace f4m_14010caf0

// @f4 0x14010cbc0
namespace f4m_14010cbc0 {
class TESActorBase;

// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x14010cbc0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTTuple<TESActorBase*, uint16_t> > BSTArray<BSTTuple<TESActorBase*, uint16_t>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTTuple<TESActorBase*, uint16_t> >);
}   // namespace f4m_14010cbc0

// @f4 0x14010cc60
namespace f4m_14010cc60 {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14010cc60(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkCellAttachDetachEventPtrArray::FUN_14010cc60(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkCellAttachDetachEvent*));
    size -= count;
}
}   // namespace f4m_14010cc60

// @f4 0x14010ccc0
namespace f4m_14010ccc0 {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14010ccc0(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkLoadingStatusChanged_EventPtrArray::FUN_14010ccc0(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkLoadingStatusChanged_Event*));
    size -= count;
}
}   // namespace f4m_14010ccc0

// @f4 0x14010cd20
namespace f4m_14010cd20 {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14010cd20(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void TESObjectCELLPtrArray::FUN_14010cd20(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(TESObjectCELL*));
    size -= count;
}
}   // namespace f4m_14010cd20

// @f4 0x14010cd80
namespace f4m_14010cd80 {
class TESActorBase;
template<class A, class B> struct BSTTuple { A first; B second; };
typedef BSTTuple<TESActorBase*, unsigned short> ActorEntry;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ActorEntry, BSTArrayHeapAllocator> ActorEntryArray;
typedef BSTArrayIterator<ActorEntry> ActorEntryIterator;

template<>
// src: PC_PDB_2019 0x14010cd80
ActorEntryIterator ActorEntryArray::RemoveFast(ActorEntryIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(ActorEntry));
    --size;
    return ActorEntryIterator(*this, index);
}
}   // namespace f4m_14010cd80

// @f4 0x14010ce10
namespace f4m_14010ce10 {
struct BSTTupleTESActorBaseUshort;  // BSTTuple<TESActorBase*,ushort>

// BSTArray<BSTTuple<TESActorBase*,ushort>, BSTArrayHeapAllocator>
struct BSTTupleTESActorBaseUshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14010ce10(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTTupleTESActorBaseUshortArray::FUN_14010ce10(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 16  /* sizeof(BSTTuple<TESActorBase*,ushort>) */);
    size -= count;
}
}   // namespace f4m_14010ce10

// @f4 0x14010ced0
namespace f4m_14010ced0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_14010ced0 {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending_14010ced0(const Entry_14010ced0* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest_14010ced0 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_14010ced0* pNextDead;
    uint8_t pad20[0x18];
    Entry_14010ced0* pEntry;
};

struct LightLock_14010ced0 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_14010ced0 {
    LightLock_14010ced0* pLock;
    explicit AutoLightLock_14010ced0(LightLock_14010ced0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_14010ced0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest_14010ced0* __fastcall FUN_14010d840(void* streamer, const BSResource::Entry_14010ced0* entry);
BSResource::StreamRequest_14010ced0* __fastcall FUN_1401046b0(BSResource::StreamRequest_14010ced0* node);
void __fastcall FUN_14010c950(BSResource::StreamRequest_14010ced0* node);
void __fastcall FUN_14010d2d0(void* streamer, BSResource::StreamRequest_14010ced0* req);
BSResource::StreamRequest_14010ced0* __fastcall FUN_14010ab80(void* queue);
void __fastcall FUN_14010d8c0(void* streamer, BSResource::StreamRequest_14010ced0* req);
void __fastcall FUN_14010c740(void* streamer, BSResource::StreamRequest_14010ced0*& deadHead);
}

namespace BSResource {

struct Streamer_14010ced0 {
    uint8_t pad0[0xa0000];
    uint8_t kQueue[0x60400];
    LightLock_14010ced0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_14010ced0* pCurrent;

    void RescheduleEntry(Entry_14010ced0* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x14010ced0
void Streamer_14010ced0::RescheduleEntry(Entry_14010ced0* apEntry, uint32_t auiPriority) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest_14010ced0* pDeadHead = 0;
    {
        AutoLightLock_14010ced0 guard(kLock);
        StreamRequest_14010ced0* pReq = FUN_14010d840(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > auiPriority) {
                if (pReq == pCurrent) {
                    pCurrent = FUN_1401046b0(pReq);
                }
                FUN_14010c950(pReq);
                pReq->uiKey = (static_cast<uint64_t>(auiPriority) << 32) | static_cast<uint32_t>(pReq->uiKey);
                FUN_14010d2d0(this, pReq);
            }
        } else {
            for (StreamRequest_14010ced0* pQReq = FUN_14010ab80(kQueue); pQReq != 0; pQReq = FUN_14010ab80(kQueue)) {
                _mm_mfence();
                if (IsPending_14010ced0(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(auiPriority) << 32);
                    }
                    FUN_14010d2d0(this, pQReq);
                    FUN_14010d8c0(this, pQReq);
                    continue;
                }
                StreamRequest_14010ced0* pOld = pDeadHead;
                pDeadHead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    FUN_14010c740(this, pDeadHead);
}

} // namespace BSResource
}   // namespace f4m_14010ced0
