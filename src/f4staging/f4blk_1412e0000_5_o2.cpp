// src/f4staging/f4blk_1412e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <stddef.h>
#include <atomic>
#include "BSTArray.h"
#include <new>
#include "BaseFormComponent.h"

// @f4 0x1412e52f0
namespace f4m_1412e52f0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412e52f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412e52f0

// @f4 0x1412e5370
namespace f4m_1412e5370 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412e5370(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412e5370

// @f4 0x1412e53f0
namespace f4m_1412e53f0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412e53f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412e53f0

// @f4 0x1412e5480
namespace f4m_1412e5480 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1412e5480(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412e5480

// @f4 0x1412e54a0
namespace f4m_1412e54a0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1412e54a0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412e54a0

// @f4 0x1412e54f0
namespace f4m_1412e54f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412e54f0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1412e54f0

// @f4 0x1412e5540
namespace f4m_1412e5540 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412e5540(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1412e5540

// @f4 0x1412e55a0
namespace f4m_1412e55a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412e55a0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1412e55a0

// @f4 0x1412e55f0
namespace f4m_1412e55f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412e55f0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1412e55f0

// @f4 0x1412e5670
namespace f4m_1412e5670 {
typedef uint64_t code_t(...);

uint8_t FUN_1412e6000(int64_t, int64_t *a2);

unsigned int FUN_1412e5670(int64_t *a1, int *a2)
{
    unsigned int minValue = 1;
    uint64_t *destPtr;
    unsigned int handleValue;
    int64_t targetObject;
    int64_t *sourcePtr;
    int64_t *targetPtr;

    if (a2 != (int *)0x0) {
        destPtr = (uint64_t *)*a1;
        handleValue = (unsigned int)*a2;
        *destPtr = *(uint64_t *)(a2 + 2);
        targetObject = destPtr[1];
        if (targetObject != 0) {
            if (handleValue < minValue) {
                handleValue = minValue;
            }
            *(unsigned int *)(targetObject + 0x20) = handleValue;
        }
        sourcePtr = (int64_t *)*a1;
        targetPtr = (int64_t *)a1[1];
        targetPtr[1] = *sourcePtr;
        FUN_1412e6000((int64_t)sourcePtr, targetPtr);
        minValue = (*targetPtr == 0);
    }
    return minValue;
}
}   // namespace f4m_1412e5670

// @f4 0x1412e5700
namespace f4m_1412e5700 {
struct CursorTarget {
    uint8_t header[0x20];
    uint32_t count;
};

struct VisitCursor {
    void* node;
    CursorTarget* target;

    void Set(void* newNode, uint32_t count) {
        node = newNode;
        if (target)
            target->count = count < 1 ? 1 : count;
    }
};

struct VisitState {
    void* visitor;
    int result;
};

struct VisitEntry {
    uint32_t count;
    void* node;
};

void FUN_1412e6080(VisitCursor* cursor, VisitState* state);

// Visits one entry: points the cursor at it and runs the visitor.
struct VisitEntryClosure {
    VisitCursor* cursor;
    VisitState* state;

    int FUN_1412e5700(VisitEntry* entry) const;
};

int VisitEntryClosure::FUN_1412e5700(VisitEntry* entry) const {
    int result = 1;
    if (entry) {
        cursor->Set(entry->node, entry->count);
        VisitState* visit = state;
        FUN_1412e6080(cursor, visit);
        result = visit->result;
    }
    return result;
}
}   // namespace f4m_1412e5700

// @f4 0x1412e57a0
namespace f4m_1412e57a0 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_1412e57a0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1412e57a0

// @f4 0x1412e5870
namespace f4m_1412e5870 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_1412e5870(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1412e5870

// @f4 0x1412e5940
namespace f4m_1412e5940 {
extern "C" {
void __fastcall FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
bool __fastcall FUN_1412e4f60(uint64_t key);
bool __fastcall FUN_1412e5180(uint64_t key);
}

struct IterEntry_1412e5940 {
    uint64_t key;
    uint8_t flag;
    uint8_t pad09[7];
    IterEntry_1412e5940* next;
};

struct IterScatterTable_1412e5940 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry_1412e5940* sentinel;
    uint64_t pad18;
    IterEntry_1412e5940* entries;

    // Iterates scatter-table entries and removes entries whose predicate returns true.
    // src: PC_PDB_2019 0x1412e5940
    void PurgeMatchingEntries();
};

void IterScatterTable_1412e5940::PurgeMatchingEntries() {
    IterEntry_1412e5940* cur = 0;
    IterEntry_1412e5940* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    IterEntry_1412e5940* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        bool remove = cur->flag ? FUN_1412e4f60(cur->key) : FUN_1412e5180(cur->key);
        if (remove) {
            IterEntry_1412e5940* next = cur->next;
            if (next) {
                IterEntry_1412e5940* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    FUN_141b10830(&h, cur->key, 0);
                    IterEntry_1412e5940* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->flag = next->flag;
                    cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}
}   // namespace f4m_1412e5940

// @f4 0x1412e5ad0
namespace f4m_1412e5ad0 {
struct Cls_1412e5ad0 {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;
};

extern "C" uint32_t FUN_1412e5ad0(Cls_1412e5ad0* self, uint32_t* key, uint32_t start, bool (*pred)(void*, uint32_t))
{
    uint32_t count = self->size;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = start;
    if (i < count) {
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            void* base = self->data;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            uint32_t off = i;
            void* elem = static_cast<uint8_t*>(base) + static_cast<uint64_t>(off) * 8;
            if (pred(elem, *key)) {
                idx = i;
            }
            ++i;
        } while (i < count);
    }
    return idx;
}
}   // namespace f4m_1412e5ad0

// @f4 0x1412e5bf0
namespace f4m_1412e5bf0 {
class TESObjectREFR;

void FUN_1412e5b40(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_1412e5bf0();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_1412e5bf0()
{
    unk18++;
    FUN_1412e5b40(this);
    unk18--;
}
}   // namespace f4m_1412e5bf0

// @f4 0x1412e5c10
namespace f4m_1412e5c10 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& arusID, unsigned int& aruiFormID) const;
};

enum EXTRA_DATA_TYPE
{
    EXTRA_DATA_TYPE_ALIAS_INSTANCE_ARRAY = 0x88,
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int uiRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
        unsigned int iCount;
    };


    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// The visitor of BGSGameScriptHandlePolicy.cpp that finds the base object whose stack has a unique id.
// src: PC_PDB_2019 (GameScript::FindBaseObjVisitor, anonymous namespace; layout from its use)
struct FindBaseObjVisitor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        pCurrentObject = arItem.pObject;
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const BGSInventoryItem::Stack* pStack = arItem.pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = (*this)(*pStack->spExtra);
        return pFoundObject ? BSContainer::Stop : BSContainer::Continue;
    }

    BSContainer::ForEachResult operator()(const ExtraDataList& arExtra)
    {
        unsigned short usID = 0;
        unsigned int uiFormID = 0;
        arExtra.GetUniqueID(usID, uiFormID);
        if (usID == usUniqueID)
            pFoundObject = pCurrentObject;
        return pFoundObject ? BSContainer::Stop : BSContainer::Continue;
    }

    TESBoundObject* pFoundObject;
    TESBoundObject* pCurrentObject;
    unsigned short usUniqueID;
};

// BSTArray<BGSInventoryItem>::ForEach<FindBaseObjVisitor>: visits the items until the visitor stops.
// src: PC_PDB_2019 0x1412e5c10
BSContainer::ForEachResult FUN_1412e5c10(const BSTArray<BGSInventoryItem>& arItems, FindBaseObjVisitor& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (BSTArray<BGSInventoryItem>::const_iterator it = arItems.begin(), itEnd = arItems.end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}
}   // namespace f4m_1412e5c10

// @f4 0x1412e5cf0
namespace f4m_1412e5cf0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1412e5cf0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1412e5cf0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1412e5cf0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1412e5cf0 {
    explicit ReadLockGuard1412e5cf0(ReadWriteLock1412e5cf0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1412e5cf0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1412e5cf0* lock;
};

struct Collection1412e5cf0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1412e5cf0 lock;  // 78

    void FUN_1412e5cf0(void* argument);
};
// Work on the items with `argument`.
void FUN_1412e5c10(void* items, void* argument) throw();

// Run FUN_1412e5c10 on the items under the read lock.
void Collection1412e5cf0::FUN_1412e5cf0(void* argument)
{
    ReadLockGuard1412e5cf0 guard(&lock);
    FUN_1412e5c10(items, argument);
}
}   // namespace f4m_1412e5cf0

// @f4 0x1412e5d40
namespace f4m_1412e5d40 {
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
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace GameScript {
namespace {
struct FindRefrObjVisitor;
}
}

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::ForEachExtraList<GameScript::`anonymous namespace'::FindRefrObjVisitor>  // src: modding
    // community (Buffout 4 PDB)
    void FUN_1412e6080(GameScript::FindRefrObjVisitor& functor);

    TESBoundObject* object;
    void* stacks;
};

namespace GameScript {
namespace {
// Finds a reference's object in the extra data of the items.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned
struct FindRefrObjVisitor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        item.FUN_1412e6080(*this);
        return result;
    }

    uint8_t pad00[0x8];
    BSContainer::ForEachResult result;  // src: reasoned (+0x8)
};
}
}

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<GameScript::FindRefrObjVisitor>(GameScript::FindRefrObjVisitor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1412e5d40

// @f4 0x1412e5dc0
namespace f4m_1412e5dc0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1412e5dc0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1412e5dc0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1412e5dc0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1412e5dc0 {
    explicit ReadLockGuard1412e5dc0(ReadWriteLock1412e5dc0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1412e5dc0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1412e5dc0* lock;
};

struct Collection1412e5dc0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1412e5dc0 lock;  // 78

    void FUN_1412e5dc0(void* argument);
};
// Work on the items with `argument`.
void FUN_1412e5d40(void* items, void* argument) throw();

// Run FUN_1412e5d40 on the items under the read lock.
void Collection1412e5dc0::FUN_1412e5dc0(void* argument)
{
    ReadLockGuard1412e5dc0 guard(&lock);
    FUN_1412e5d40(items, argument);
}
}   // namespace f4m_1412e5dc0

// @f4 0x1412e5e10
namespace f4m_1412e5e10 {
// FUN_1412e5e10: forwards to the object's handler (slot 7), marking the handler busy (nesting
// counter at +0x18) for the duration of the call.

struct NestedHandler
{
    void FUN_1412e5b40(void* a_argument);

    unsigned char pad00[0x18];
    unsigned char depth;
};

class HandlerOwner
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual NestedHandler* GetHandler();

    void FUN_1412e5e10(void* a_argument);
};

void HandlerOwner::FUN_1412e5e10(void* a_argument)
{
    NestedHandler* handler = GetHandler();
    if (handler) {
        ++handler->depth;
        handler->FUN_1412e5b40(a_argument);
        --handler->depth;
    }
}
}   // namespace f4m_1412e5e10

// @f4 0x1412e5e50
namespace f4m_1412e5e50 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& arusID, unsigned int& aruiFormID) const;
};

enum EXTRA_DATA_TYPE
{
    EXTRA_DATA_TYPE_ALIAS_INSTANCE_ARRAY = 0x88,
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int uiRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
        unsigned int iCount;
    };


    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (ContainerObject: the count, then the object)
struct ContainerObject
{
    unsigned int uiCount;
    TESBoundObject* pObject;
};

// src: PC_PDB_2019 (TESContainer, 24 bytes)
class TESContainer : public BaseFormComponent
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// The visitor of BGSGameScriptHandlePolicy.cpp that finds the object whose stack has a unique id.
// src: PC_PDB_2019 (GameScript::FindUniqueIDVisitor; layout from its use)
struct FindUniqueIDVisitor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        pCurrentObject = arItem.pObject;
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const BGSInventoryItem::Stack* pStack = arItem.pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = (*this)(*pStack->spExtra);
        return pFoundObject ? BSContainer::Stop : BSContainer::Continue;
    }

    BSContainer::ForEachResult operator()(const ExtraDataList& arExtra)
    {
        unsigned short usID = 0;
        unsigned int uiFormID = 0;
        arExtra.GetUniqueID(usID, uiFormID);
        if (usID == usUniqueID)
            pFoundObject = pCurrentObject;
        return pFoundObject ? BSContainer::Stop : BSContainer::Continue;
    }

    TESBoundObject* pFoundObject;
    TESBoundObject* pCurrentObject;
    unsigned short usUniqueID;
};

// The container lambda: loads a base container entry into the scratch item and hands it to the visitor.
class lambda_2cbcd0390020ab116c186f63a1e7efa2
{
public:
    BSContainer::ForEachResult operator()(const ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apObject)
        {
            BGSInventoryItem& rItem = rScratchItem;
            const unsigned int uiCount = apObject->uiCount;
            rItem.pObject = apObject->pObject;
            if (rItem.pStackData)
                rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
            eResult = rVisitor(rScratchItem);
        }
        return eResult;
    }

    BGSInventoryItem& rScratchItem;
    FindUniqueIDVisitor& rVisitor;
};

// Hands every object of the container to the functor until it stops.
// src: PC_PDB_2019 0x1412e5e50
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        eResult = arFunc(pContainerObjectsA[i]);
        if (eResult != BSContainer::Continue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<lambda_2cbcd0390020ab116c186f63a1e7efa2>(const lambda_2cbcd0390020ab116c186f63a1e7efa2& arFunc);
}   // namespace f4m_1412e5e50

// @f4 0x1412e5f60
namespace f4m_1412e5f60 {
struct Limits {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t minimum;
};

struct Sink {
    void* value;
    Limits* limits;
};

struct Status {
    uint64_t unk00;
    int32_t state;
};

struct Item {
    uint32_t count;
    void* payload;
};

struct Context {
    Sink* sink;
    Status* status;
};

struct ItemList {
    uint64_t unk00;
    Item** items;
    uint32_t size;

    int FUN_1412e5f60(Context* ctx);
};

void FUN_1412e6080(Sink* sink, Status* status);

static int ApplyItem(Context* ctx, Item* item)
{
    int result = 1;
    if (item) {
        Sink* sink = ctx->sink;
        void* payload = item->payload;
        uint32_t count = item->count;
        sink->value = payload;
        if (sink->limits) {
            if (count < 1)
                count = 1;
            sink->limits->minimum = count;
        }
        Status* status = ctx->status;
        FUN_1412e6080(ctx->sink, status);
        result = status->state;
    }
    return result;
}

int ItemList::FUN_1412e5f60(Context* ctx)
{
    int result = 1;
    for (uint32_t i = 0; i < size; ++i) {
        result = ApplyItem(ctx, items[i]);
        if (result != 1)
            i = size;
    }
    return result;
}
}   // namespace f4m_1412e5f60
