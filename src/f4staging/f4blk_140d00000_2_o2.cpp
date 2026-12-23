// src/f4staging/f4blk_140d00000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x140d02170
namespace f4m_140d02170 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_140d02170: notify the optional object, then report success.
int FUN_140d02170(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140d02170

// @f4 0x140d021a0
namespace f4m_140d021a0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_140d021a0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140d021a0

// @f4 0x140d02250
namespace f4m_140d02250 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140d02250(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140d02250

// @f4 0x140d022d0
namespace f4m_140d022d0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d022d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d022d0

// @f4 0x140d02360
namespace f4m_140d02360 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140d02360(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d02360

// @f4 0x140d02380
namespace f4m_140d02380 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140d02380(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d02380

// @f4 0x140d023d0
namespace f4m_140d023d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d023d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d023d0

// @f4 0x140d02420
namespace f4m_140d02420 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d02420(ManagedObject* const& object)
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
}   // namespace f4m_140d02420

// @f4 0x140d024c0
namespace f4m_140d024c0 {
struct BGSChangeFlagStats {
    unsigned changeFlag;
    unsigned count;
    unsigned size;
};

template <class T> struct ArrayQuickSortFunctor {
    bool operator()(const T& item, const T& pivot) const {
        return pivot.size > item.size;
    }
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

extern void FUN_141b11260(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

template <>
// src: PC_PDB_2019 0x140d024c0
unsigned ArrayPartitionRecursive(BSTArray<BGSChangeFlagStats, BSTArrayHeapAllocator>& arArray,
                                 const ArrayQuickSortFunctor<BGSChangeFlagStats>& arFunctor,
                                 unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const BGSChangeFlagStats& pivot = arArray[aiLowIndex];
    BGSChangeFlagStats temporary;
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last)
            FUN_141b11260(&arArray[left], &arArray[last], &temporary, sizeof(temporary));
    }
    FUN_141b11260(&arArray[aiLowIndex], &arArray[last], &temporary, sizeof(temporary));
    return last;
}
}   // namespace f4m_140d024c0

// @f4 0x140d025b0
namespace f4m_140d025b0 {
struct BGSSaveLoadBaseObjectStats {
    unsigned statsBeforeSortKey[3];
    unsigned sortKey;
    unsigned remainingStats[2];
};

class ScrapHeap;
template <class T> struct ArrayQuickSortFunctor {
    bool operator()(const T& item, const T& pivot) const {
        return pivot.sortKey > item.sortKey;
    }
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    unsigned char* QBuffer() { return static_cast<unsigned char*>(this->data); }
    T& operator[](unsigned index) { return reinterpret_cast<T*>(QBuffer())[index]; }
};

extern void FUN_141b11260(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

template <>
// src: PC_PDB_2019 0x140d025b0
unsigned ArrayPartitionRecursive(BSTArray<BGSSaveLoadBaseObjectStats, BSScrapArrayAllocator>& arArray,
                                 const ArrayQuickSortFunctor<BGSSaveLoadBaseObjectStats>& arFunctor,
                                 unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const size_t firstOffset = aiLowIndex * sizeof(BGSSaveLoadBaseObjectStats);
    const BGSSaveLoadBaseObjectStats& pivot = arArray[aiLowIndex];
    BGSSaveLoadBaseObjectStats temporary;
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last)
            FUN_141b11260(&arArray[left], &arArray[last], &temporary, sizeof(temporary));
    }
    unsigned char* storage = arArray.QBuffer();
    FUN_141b11260(storage + firstOffset, reinterpret_cast<BGSSaveLoadBaseObjectStats*>(storage) + last, &temporary, sizeof(temporary));
    return last;
}
}   // namespace f4m_140d025b0

// @f4 0x140d026a0
namespace f4m_140d026a0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_140d024c0(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_140d026a0(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_140d024c0(range, items, low, high);
        if (split != 0) {
            FUN_140d026a0(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140d026a0

// @f4 0x140d02730
namespace f4m_140d02730 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t FUN_140d025b0(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void FUN_140d02730(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = FUN_140d025b0(sorter, data, low, high);
            if (pivot != 0)
                FUN_140d02730(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_140d02730

// @f4 0x140d027c0
namespace f4m_140d027c0 {
struct ScatterTableEntry140d027c0
{
    uint32_t key;
    uint64_t value[2];
    ScatterTableEntry140d027c0* next;
};

struct ScatterTable140d027c0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140d027c0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_140d027c0(ScatterTable140d027c0* table, ScatterTableEntry140d027c0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140d027c0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140d027c0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140d027c0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140d027c0

// @f4 0x140d028e0
namespace f4m_140d028e0 {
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

// The saved changes of one form.  src: RTTI; layout src: reasoned (16 bytes, 8-byte aligned)
class BGSFormChanges {
public:
    void* data[2];
};

// A hash table: form ids to their saved changes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FormChangesTable {
public:
    struct Entry {
        uint32_t key;
        BGSFormChanges value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BGSSaveLoadGameUtil::BuildStatsFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_140d028e0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace BGSSaveLoadGameUtil {
// Counts the saved changes of each form.  src: modding community (Buffout 4 PDB, name)
struct BuildStatsFunctor {
    // BGSSaveLoadGameUtil::BuildStatsFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_140d04110(uint32_t formID, BGSFormChanges& changes);

    BSContainer::ForEachResult operator()(uint32_t& formID, BGSFormChanges& changes) { return FUN_140d04110(formID, changes); }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void FormChangesTable::FUN_140d028e0<BGSSaveLoadGameUtil::BuildStatsFunctor>(BGSSaveLoadGameUtil::BuildStatsFunctor& functor)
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
}   // namespace f4m_140d028e0

// @f4 0x140d02980
namespace f4m_140d02980 {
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

// The saved changes of one form.  src: RTTI; layout src: reasoned (16 bytes, 8-byte aligned)
class BGSFormChanges {
public:
    void* data[2];
};

// A hash table: form ids to their saved changes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FormChangesTable {
public:
    struct Entry {
        uint32_t key;
        BGSFormChanges value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BGSSaveLoadGameUtil::GatherUnloadedFormsFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_140d02980(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace BGSSaveLoadGameUtil {
// Gathers the forms whose changes are saved but that are not loaded.  src: modding community (Buffout 4 PDB, name)
struct GatherUnloadedFormsFunctor {
    // BGSSaveLoadGameUtil::GatherUnloadedFormsFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_140d04270(uint32_t formID, BGSFormChanges& changes);

    BSContainer::ForEachResult operator()(uint32_t& formID, BGSFormChanges& changes) { return FUN_140d04270(formID, changes); }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void FormChangesTable::FUN_140d02980<BGSSaveLoadGameUtil::GatherUnloadedFormsFunctor>(BGSSaveLoadGameUtil::GatherUnloadedFormsFunctor& functor)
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
}   // namespace f4m_140d02980

// @f4 0x140d02a20
namespace f4m_140d02a20 {
// src: PC_PDB_2019 0x140d02a20

struct TESForm {
    unsigned char data[32];
};

enum BGSChangeFlags : unsigned int {
    kChangeNone = 0
};

struct BGSSaveLoadBaseObjectStats {
    TESForm* pBaseObject;       // +0x00
    unsigned int uiCount;       // +0x08
    unsigned int uiSize;        // +0x0C
    BGSChangeFlags iChangeFlags;// +0x10
};

struct BSTScatterTableEntry {
    TESForm* key;                       // +0x00
    BGSSaveLoadBaseObjectStats value;   // +0x08
    BSTScatterTableEntry* next;         // +0x20
};

struct BSTScatterTableKernel {
    unsigned char pad0[4];              // +0x00
    unsigned int mask;                  // +0x04
    unsigned char pad8[8];              // +0x08
    BSTScatterTableEntry* end;          // +0x10
};

bool FUN_140d02a20(const BSTScatterTableKernel* self, const BSTScatterTableEntry* apTable,
                   unsigned int auiHashValue, TESForm** aKey, BGSSaveLoadBaseObjectStats& aValue)
{
    const BSTScatterTableEntry* found = nullptr;
    if (apTable) {
        const BSTScatterTableEntry* entry = &apTable[auiHashValue & (self->mask - 1)];
        if (entry && entry->next) {
            TESForm* key = *aKey;
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != self->end);
        }
    }
    const bool result = (found != nullptr);
    if (result)
        aValue = found->value;
    return result;
}
}   // namespace f4m_140d02a20

// @f4 0x140d02b00
namespace f4m_140d02b00 {
extern "C" void FUN_141b14580(void* a, void* b);

struct Cls_140d02b00 {
    uint8_t unk00[4];
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

struct Node_140d02b00 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" uint32_t FUN_140d02b00(Cls_140d02b00* self, void (*callback)(void*, void*), uint8_t flag)
{
    Node_140d02b00* node = static_cast<Node_140d02b00*>(self->unk20);
    uint32_t result = 0;
    if (node != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (node->unk18 != nullptr) {
                    callback(node, &node->unk08);
                    node->unk18 = nullptr;
                }
                node = reinterpret_cast<Node_140d02b00*>(reinterpret_cast<uint8_t*>(node) + 0x20);
            } while (count != 0);
        }
        if (flag != 0) {
            FUN_141b14580(self->unk18, self->unk20);
            self->count = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->count = 0;
    }
    result = self->count;
    self->unk08 = result;
    self->unk0c = result;
    return result;
}
}   // namespace f4m_140d02b00

// @f4 0x140d02ba0
namespace f4m_140d02ba0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_140d02ba0(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 32) != nullptr) {
                fn(table, table + 8);
                *reinterpret_cast<void**>(table + 32) = nullptr;
            }
            table += 40;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_140d02ba0

// @f4 0x140d02c60
namespace f4m_140d02c60 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_140d024c0(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_140d026a0(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_140d02c60(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_140d024c0(list, key, 0, last);
            if (found != 0) {
                FUN_140d026a0(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_140d026a0(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140d02c60

// @f4 0x140d02ce0
namespace f4m_140d02ce0 {
// The empty ordering functor passed by address.  src: reasoned name
struct Less {};

// An array sorted in place; the element count sits at +0x10.  src: reasoned name
struct SortedArray {
    char unknown000[0x10];
    uint32_t size;

    void FUN_140d02ce0();
};

uint32_t FUN_140d024c0(SortedArray* array, Less* less, uint32_t low, uint32_t high);
void FUN_140d026a0(SortedArray* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(SortedArray* array, Compare* compare)
{
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = FUN_140d024c0(array, compare, 0, high);
            if (0 < pivot)
                FUN_140d026a0(array, compare, 0, pivot - 1);
            if (pivot < array->size - 1)
                FUN_140d026a0(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void SortedArray::FUN_140d02ce0()
{
    SortAll(this, &Less());
}
}   // namespace f4m_140d02ce0

// @f4 0x140d02d60
namespace f4m_140d02d60 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t FUN_140d025b0(SortList* list, void* context, uint32_t low, uint32_t high);
void FUN_140d02730(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void FUN_140d02d60(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = FUN_140d025b0(list, context, 0, last);
            if (pivot != 0)
                FUN_140d02730(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                FUN_140d02730(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_140d02d60

// @f4 0x140d02de0
namespace f4m_140d02de0 {
// The empty ordering functor passed by address.  src: reasoned name
struct Less {};

// An array sorted in place; the element count sits at +0x18.  src: reasoned name
struct SortedArray {
    char unknown000[0x18];
    uint32_t size;

    void FUN_140d02de0();
};

uint32_t FUN_140d025b0(SortedArray* array, Less* less, uint32_t low, uint32_t high);
void FUN_140d02730(SortedArray* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(SortedArray* array, Compare* compare)
{
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = FUN_140d025b0(array, compare, 0, high);
            if (0 < pivot)
                FUN_140d02730(array, compare, 0, pivot - 1);
            if (pivot < array->size - 1)
                FUN_140d02730(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void SortedArray::FUN_140d02de0()
{
    SortAll(this, &Less());
}
}   // namespace f4m_140d02de0
