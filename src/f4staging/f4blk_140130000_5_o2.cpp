// src/f4staging/f4blk_140130000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x140135030
namespace f4m_140135030 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b544c0(void* object);

void* FUN_140135030(void* object, unsigned int flags)
{
    FUN_141b544c0(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140135030

// @f4 0x1401350a0
namespace f4m_1401350a0 {
// TESFile::InteriorCellOffsetDataStruct
struct TESFile_InteriorCellOffsetDataStruct {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<TESFile::InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>
struct TESFile_InteriorCellOffsetDataStructArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const TESFile_InteriorCellOffsetDataStruct& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t TESFile_InteriorCellOffsetDataStructArray::Add(const TESFile_InteriorCellOffsetDataStruct& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESFile_InteriorCellOffsetDataStruct));
    if (index != (uint32_t)-1) {
        new (&static_cast<TESFile_InteriorCellOffsetDataStruct*>(data)[index]) TESFile_InteriorCellOffsetDataStruct(item);
    }
    return index;
}
}   // namespace f4m_1401350a0

// @f4 0x140135120
namespace f4m_140135120 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_140135120(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140135120

// @f4 0x1401351c0
namespace f4m_1401351c0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode1401351c0 {
    explicit ListNode1401351c0(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode1401351c0* next;  // 08

    void FUN_1401351c0(void* const& value, ListNode1401351c0* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode1401351c0::FUN_1401351c0(void* const& value, ListNode1401351c0* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode1401351c0* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(ListNode1401351c0), 0, false);
        node->next = memory ? new (memory) ListNode1401351c0(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_1401351c0

// @f4 0x140135290
namespace f4m_140135290 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode140135290 {
    explicit ListNode140135290(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode140135290* next;  // 08

    void FUN_140135290(void* const& value, ListNode140135290* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode140135290::FUN_140135290(void* const& value, ListNode140135290* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode140135290* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(ListNode140135290), 0, false);
        node->next = memory ? new (memory) ListNode140135290(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_140135290

// @f4 0x140135360
namespace f4m_140135360 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t FUN_140135360();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140135360()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 12);
}
}   // namespace f4m_140135360

// @f4 0x1401353a0
namespace f4m_1401353a0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, TESFile*>: one slot of the hash table.
struct UintTESFileEntry {
    uint32_t key;
    void* value;
    UintTESFileEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, TESFile*>>
struct UintTESFileEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1401353a0(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintTESFileEntryAllocator::FUN_1401353a0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintTESFileEntry), 0, false);
}
}   // namespace f4m_1401353a0

// @f4 0x1401353f0
namespace f4m_1401353f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_1401353f0(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_1401353f0

// @f4 0x140135440
namespace f4m_140135440 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140135440()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_140135440

// @f4 0x140135490
namespace f4m_140135490 {
// Win32 time structures and the two conversion routines.
struct FILETIME
{
    uint32_t dwLowDateTime;   // 0x00
    uint32_t dwHighDateTime;  // 0x04
};

struct SYSTEMTIME
{
    uint16_t wYear;          // 0x00
    uint16_t wMonth;         // 0x02
    uint16_t wDayOfWeek;     // 0x04
    uint16_t wDay;           // 0x06
    uint16_t wHour;          // 0x08
    uint16_t wMinute;        // 0x0a
    uint16_t wSecond;        // 0x0c
    uint16_t wMilliseconds;  // 0x0e
};

extern "C" __declspec(dllimport) int FileTimeToLocalFileTime(const FILETIME* fileTime, FILETIME* localTime);
extern "C" __declspec(dllimport) int FileTimeToSystemTime(const FILETIME* fileTime, SYSTEMTIME* systemTime);

// Converts a UTC file time to local system time.
extern "C" int FUN_140135490(SYSTEMTIME* result, const FILETIME* fileTime)
{
    FILETIME localTime;
    FileTimeToLocalFileTime(fileTime, &localTime);
    return FileTimeToSystemTime(&localTime, result);
}
}   // namespace f4m_140135490

// @f4 0x1401354c0
namespace f4m_1401354c0 {
struct TESFile_InteriorCellOffsetDataStruct;  // TESFile::InteriorCellOffsetDataStruct

// BSTArray<TESFile::InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>
struct TESFile_InteriorCellOffsetDataStructArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESFile_InteriorCellOffsetDataStructArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401354c0

// @f4 0x140135530
namespace f4m_140135530 {
class TESFile;
template <class Key, class Value> class NiTMapItem;
template <class Item> class DFALL;
template <class Allocator, class Key, class Value> class NiTMapBase;

typedef NiTMapItem<unsigned int, TESFile*> FileMapItem;
typedef NiTMapBase<DFALL<FileMapItem>, unsigned int, TESFile*> FileMapBase;

// src: RTTI and CommonLibF4, NiTMapBase::clear_value, slot 4.
extern "C" void FUN_140135530(FileMapBase*, FileMapItem*)
{
}
}   // namespace f4m_140135530

// @f4 0x140135540
namespace f4m_140135540 {
void FUN_140135540(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_140135540

// @f4 0x140135560
namespace f4m_140135560 {
struct PairEntry_140135560
{
    uint32_t first;
    uint32_t second;
    uint64_t data;
};

void FUN_140135560(PairEntry_140135560* dest, uint64_t data, uint32_t* srcFirst, uint32_t* srcSecond)
{
    if (dest == 0)
        return;
    dest->first = *srcFirst;
    dest->second = *srcSecond;
    dest->data = data;
}
}   // namespace f4m_140135560

// @f4 0x140135580
namespace f4m_140135580 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_140135580(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140135580

// @f4 0x1401355c0
namespace f4m_1401355c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_1401355c0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401355c0

// @f4 0x140135600
namespace f4m_140135600 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_140135600(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140135600

// @f4 0x140135650
namespace f4m_140135650 {
// The global allocator instance and its one-time initialization state.
extern "C" {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* block, int flags);
}

// Stand-in for an allocated map item; the field at 0x10 holds the stored value.
struct AllocNode {
    void* unk00;
    void* unk08;
    void* unk10;
};

// NiTMap<IPointer, TESFile*>::FreeItem, virtual slot 6: clear the item's value and release it.
// src: RTTI vtable ??_7?$NiTMap@IPEAVTESFile@@@@6B@ (slot 6 = this address); reasoned name from the
// NiTMapBase AllocItem/FreeItem interface, where the neighbouring slot allocates a 0x18-byte item.
void FreeMapItem(void*, AllocNode* node)
{
    node->unk10 = nullptr;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, node, 0);
}
}   // namespace f4m_140135650

// @f4 0x140135710
namespace f4m_140135710 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140135710(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140135710(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140135710

// @f4 0x1401357d0
namespace f4m_1401357d0 {
// src: New Vegas Hash-map lookup by key reference.

struct CombatThreatRecord
{
    void* m_pThreatActor;
    float fRadius;
    void* m_fStartTime;
};

struct NiTMapItem
{
    NiTMapItem* pkNext;
    unsigned int uiHash;
    CombatThreatRecord* pkData;
};

struct NiTMapBase
{
    int m_uiHashSize;
    NiTMapItem** m_ppkHashTable;
    virtual ~NiTMapBase();
    virtual unsigned int __thiscall GetHash(unsigned int key);
    virtual bool __thiscall Matches(unsigned int key, unsigned int uiHash);
    bool __thiscall Lookup(unsigned int key, CombatThreatRecord*& value);
};


bool __thiscall NiTMapBase::Lookup(unsigned int key, CombatThreatRecord*& value)
{
    NiTMapItem* item;
    unsigned int index = GetHash(key);
    item = m_ppkHashTable[index];
    while (item)
    {
        if (Matches(key, item->uiHash))
        {
            value = item->pkData;
            return true;
        }
        item = item->pkNext;
    }
    return false;
}
}   // namespace f4m_1401357d0

// @f4 0x140135850
namespace f4m_140135850 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140135850
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140135850* next;
};

struct HashMap_140135850
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140135850* sentinel;
    uint64_t unk18;
    HashMapEntry_140135850* entries;
};

bool FUN_140135850(const HashMap_140135850* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_140135850* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140135850* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140135850

// @f4 0x1401358e0
namespace f4m_1401358e0 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_1401358e0(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 4);
    }
    return ok;
}
}   // namespace f4m_1401358e0

// @f4 0x140135a10
namespace f4m_140135a10 {
extern "C" {
    
    int32_t FUN_141b47cf0();
}














void FUN_140135a10(int32_t* out_val) {
    int32_t result = FUN_141b47cf0();
    
    
    out_val[0] &= 0x80000000;
    
    
    out_val[0] |= result;
}
}   // namespace f4m_140135a10

// @f4 0x140135a70
namespace f4m_140135a70 {
// BSTScatterTableEntry<uint, TESFile*>: one slot of the hash table.
struct UintTESFileEntry {
    uint32_t key;
    void* value;
    UintTESFileEntry* next;
};

// BSTScatterTableKernel for keys uint and values TESFile*: the counts of a hash table.
struct UintTESFileEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintTESFileEntry* FUN_140135a70(UintTESFileEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintTESFileEntry* UintTESFileEntryKernel::FUN_140135a70(UintTESFileEntry* entries)
{
    UintTESFileEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140135a70

// @f4 0x140135ad0
namespace f4m_140135ad0 {
struct HashEntry_140135ad0
{
    uint64_t value;     // 00
    HashEntry_140135ad0* next;    // 08
};

struct HashTable_140135ad0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140135ad0* FUN_140135ad0(HashTable_140135ad0* table, HashEntry_140135ad0* entries)
{
    HashEntry_140135ad0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140135ad0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140135ad0

// @f4 0x140135b20
namespace f4m_140135b20 {
struct Holder
{
    void* unk00;
    void* unk08;
};

void* FUN_140135b20(Holder* self)
{
    return self->unk08;
}
}   // namespace f4m_140135b20

// @f4 0x140135b30
namespace f4m_140135b30 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140135b30(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140135b30

// @f4 0x140135b40
namespace f4m_140135b40 {
// src: New Vegas Hash-map iterator advance and key/value output reference.
struct MapEntry
{
    MapEntry* next;
    unsigned int key;
    void* value;
};
struct PointerMap
{
    virtual void unknownVirtual();
    virtual unsigned int GetBucket(unsigned int key);
    unsigned int bucketCount;
    MapEntry** buckets;
    void __thiscall GetNext(MapEntry** position, unsigned int* outKey, void** outValue);
};
void PointerMap::GetNext(MapEntry** position, unsigned int* outKey, void** outValue)
{
    unsigned int bucket;
    {
        MapEntry* current = *position;
        *outKey = current->key;
        *outValue = current->value;
        if (current->next != 0)
        {
            *position = current->next;
        }
        else
        {
            bucket = GetBucket(current->key);
            ++bucket;
            for (; bucket < bucketCount; ++bucket)
            {
                current = buckets[bucket];
                if (current != 0)
                {
                    *position = current;
                    return;
                }
            }
            *position = 0;
        }
    }
}
}   // namespace f4m_140135b40

// @f4 0x140135d00
namespace f4m_140135d00 {
bool FUN_140135d00(const void* context, unsigned int left, unsigned int right)
{
    return left == right;
}
}   // namespace f4m_140135d00

// @f4 0x140135d10
namespace f4m_140135d10 {
struct HashTable {
    uint64_t unk00;
    uint32_t capacity;
};

// FUN_140135d10: maps a key to a bucket index.  src: reasoned name (placeholder kept)
uint32_t FUN_140135d10(HashTable* table, uint32_t key)
{
    return (uint32_t)((uint64_t)key % table->capacity);
}
}   // namespace f4m_140135d10

// @f4 0x140135d20
namespace f4m_140135d20 {
uint64_t FUN_141b4f6e0(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);

extern uint64_t DAT_145be8060;

uint64_t FUN_140135d20(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = DAT_145be8060;
    if (!(value1 == 0)) {
        const uint64_t callResult1 = FUN_141b4f6e0(value1, arg1, arg2, static_cast<uint32_t>(arg3), static_cast<uint32_t>(arg4));
        return callResult1;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140135d20

// @f4 0x140135d60
namespace f4m_140135d60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

class TESFile;
template <class Key, class Value>
class NiTMap;

template <class Key, class Value>
class NiTMapItem {
public:
    NiTMapItem* next;
    Key first;
    Value second;
};

// src: RTTI and modding community, map item allocation.
NiTMapItem<uint32_t, TESFile*>* FUN_140135d60(NiTMap<uint32_t, TESFile*>*)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return static_cast<NiTMapItem<uint32_t, TESFile*>*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(NiTMapItem<uint32_t, TESFile*>), 0, false));
}
}   // namespace f4m_140135d60

// @f4 0x140135da0
namespace f4m_140135da0 {
// Does nothing (an empty override or callback).
void FUN_140135da0()
{
}
}   // namespace f4m_140135da0

// @f4 0x140135db0
namespace f4m_140135db0 {
void FUN_140135db0()
{
}
}   // namespace f4m_140135db0

// @f4 0x140135dc0
namespace f4m_140135dc0 {
extern void* DAT_1458d3360;

bool FUN_140135dc0()
{
    return DAT_1458d3360 != 0;
}
}   // namespace f4m_140135dc0

// @f4 0x140135dd0
namespace f4m_140135dd0 {
// A global singleton pointer.
extern void* DAT_1458d3360;

// Returns the singleton stored at DAT_1458d3360.
void* FUN_140135dd0()
{
    return DAT_1458d3360;
}
}   // namespace f4m_140135dd0

// @f4 0x140135de0
namespace f4m_140135de0 {
// Returns the object itself.
void* FUN_140135de0(void* self) { return self; }
}   // namespace f4m_140135de0

// @f4 0x140135df0
namespace f4m_140135df0 {
// Returns the object itself.
void* FUN_140135df0(void* self) { return self; }
}   // namespace f4m_140135df0

// @f4 0x140135e00
namespace f4m_140135e00 {
// Returns the object itself.
void* FUN_140135e00(void* self) { return self; }
}   // namespace f4m_140135e00

// @f4 0x140135e10
namespace f4m_140135e10 {
// Returns the object itself.
void* FUN_140135e10(void* self) { return self; }
}   // namespace f4m_140135e10

// @f4 0x140135e20
namespace f4m_140135e20 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_140135e20(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_140135e20

// @f4 0x140135e30
namespace f4m_140135e30 {
struct Record_140135e30
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_140135e30(const Record_140135e30* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_140135e30

// @f4 0x140135e40
namespace f4m_140135e40 {
// src: reasoned name

extern unsigned char DAT_1436d59d0[];

void* FUN_140135e40()
{
    return DAT_1436d59d0;
}
}   // namespace f4m_140135e40

// @f4 0x140135e50
namespace f4m_140135e50 {
// src: reasoned name

extern unsigned char DAT_1436d59d4[];

void* FUN_140135e50()
{
    return DAT_1436d59d4;
}
}   // namespace f4m_140135e50

// @f4 0x140135e60
namespace f4m_140135e60 {
struct Obj {
    char m_pad_0x0[0x180];
    void* m_value;
};

void* FUN_140135e60(Obj* self) { return self->m_value; }
}   // namespace f4m_140135e60

// @f4 0x140135e70
namespace f4m_140135e70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140135e70(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140135e70

// @f4 0x140135e80
namespace f4m_140135e80 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_140135e80(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_140135e80

// @f4 0x140135e90
namespace f4m_140135e90 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140135e90(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140135e90

// @f4 0x140135ea0
namespace f4m_140135ea0 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_140135ea0(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_140135ea0

// @f4 0x140135eb0
namespace f4m_140135eb0 {
// src: reasoned name

extern unsigned char DAT_1458d3360[];

void* FUN_140135eb0()
{
    return DAT_1458d3360;
}
}   // namespace f4m_140135eb0

// @f4 0x140135ec0
namespace f4m_140135ec0 {
extern "C" {
    struct VTable_140135ec0 {
        void* unk_0x00;
        void* unk_0x08;
        void* unk_0x10;
        void* unk_0x18;
        void* unk_0x20;
        uint64_t (*func_0x28)(void*);
    };
}

void FUN_140135ec0(void* self) {
    VTable_140135ec0* vtable = *(VTable_140135ec0**)self;
    uint64_t result = vtable->func_0x28(self);
    uint64_t* field_ptr = (uint64_t*)((uint8_t*)self + 8);
    *field_ptr += result;
}
}   // namespace f4m_140135ec0

// @f4 0x140135ee0
namespace f4m_140135ee0 {
void FUN_141b0f230(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned char);

void FUN_140135ee0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	FUN_141b0f230(auiArg0, auiArg1, auiArg2, 0, 0);
}
}   // namespace f4m_140135ee0

// @f4 0x140135f00
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140135f00 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_140136aa0(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_140135f00(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b107a0(&hash, slot->key, 0);
                FUN_140136aa0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140135f00
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")
