// src/f4staging/f4blk_140380000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x14038a050
namespace f4m_14038a050 {
struct HashEntry {
    int key;
    uint8_t value;
    uint8_t unk_05[3];
    HashEntry* next;
};

struct HashTable {
    uint8_t unk_00[4];
    uint32_t bucketCount;
    uint8_t unk_08[8];
    HashEntry* end;
    uint8_t unk_18[8];
    HashEntry* buckets;
};

void FUN_141b107a0(uint32_t* hash, int key, int seed);

// FUN_14038a050: finds the entry for a key in the bucket table and copies its byte value out.
bool FUN_14038a050(HashTable* table, const int* keyRef, uint8_t* valueOut)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *keyRef, 0);
    HashEntry* match = 0;
    if (table->buckets) {
        HashEntry* node = table->buckets + ((table->bucketCount - 1) & hash);
        if (node && node->next) {
            int key = *keyRef;
            do {
                if (node->key == key) {
                    match = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool found = match != 0;
    if (found) {
        *valueOut = match->value;
    }
    return found;
}
}   // namespace f4m_14038a050

// @f4 0x14038a0e0
namespace f4m_14038a0e0 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_14038a0e0(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace f4m_14038a0e0

// @f4 0x14038a180
namespace f4m_14038a180 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSLocation factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSLocationFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x6b);
}
}   // namespace f4m_14038a180

// @f4 0x14038a190
namespace f4m_14038a190 {
class BGSLocationFactory
{
public:
    virtual ~BGSLocationFactory();
    virtual const char* FUN_14038a190() const;

private:
    const char* formName;
};

const char* BGSLocationFactory::FUN_14038a190() const
{
    return formName;
}
}   // namespace f4m_14038a190

// @f4 0x14038a1a0
namespace f4m_14038a1a0 {
typedef uint8_t Entry[16];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count10ByteEntriesFrom0To0(const Entry* const* start, const Entry* const* finish) {
    return finish[0] - start[0];
}
}   // namespace f4m_14038a1a0

// @f4 0x14038a1b0
namespace f4m_14038a1b0 {
typedef uint8_t Entry[24];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count18ByteEntriesFrom0To0(const Entry* const* start, const Entry* const* finish) {
    return finish[0] - start[0];
}
}   // namespace f4m_14038a1b0

// @f4 0x14038a1e0
namespace f4m_14038a1e0 {
// BSTScatterTableEntry<uint, BSTArray<BSTTuple<uint,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTArray<BSTTuple<uint,uint>,BSTArrayHeapAllocator>*: the counts of a hash table.
struct UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* FUN_14038a1e0(UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntryKernel::FUN_14038a1e0(UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* entries)
{
    UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* entry = nullptr;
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
}   // namespace f4m_14038a1e0

// @f4 0x14038a240
namespace f4m_14038a240 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

HashEntry* FUN_14038a240(HashTable* table, HashEntry* entries)
{
    HashEntry* freeEntry = nullptr;
    const uint32_t freeCount = table->freeCount;
    if (freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &entries[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        }
        while (freeEntry == nullptr);
        table->freeCount = freeCount - 1;
    }
    return freeEntry;
}
}   // namespace f4m_14038a240

// @f4 0x14038a2a0
namespace f4m_14038a2a0 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_14038a2a0(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_14038a2a0(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace f4m_14038a2a0

// @f4 0x14038a300
namespace f4m_14038a300 {
struct HashEntry_14038a300
{
    uint64_t value;     // 00
    HashEntry_14038a300* next;    // 08
};

struct HashTable_14038a300
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_14038a300* FUN_14038a300(HashTable_14038a300* table, HashEntry_14038a300* entries)
{
    HashEntry_14038a300* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_14038a300* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_14038a300

// @f4 0x14038a350
namespace f4m_14038a350 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSLocation factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSLocationFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace f4m_14038a350

// @f4 0x14038a360
namespace f4m_14038a360 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14038a360(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14038a360

// @f4 0x14038a370
namespace f4m_14038a370 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSLocation factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE FUN_14038a370(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(71);
}
}   // namespace f4m_14038a370

// @f4 0x14038a380
namespace f4m_14038a380 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_14038a380(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_14038a380

// @f4 0x14038a3a0
namespace f4m_14038a3a0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_14038a3a0(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_14038a3a0

// @f4 0x14038a3c0
namespace f4m_14038a3c0 {
struct UnkObject {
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
    uint8_t unk58;
};

void* FUN_14038a3c0(UnkObject* self) {
    return &self->unk58;
}
}   // namespace f4m_14038a3c0

// @f4 0x14038a3d0
namespace f4m_14038a3d0 {
extern "C" uint64_t FUN_14038a3d0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14038a3d0

// @f4 0x14038a3f0
namespace f4m_14038a3f0 {
extern "C" uint64_t FUN_14038a3f0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14038a3f0

// @f4 0x14038a410
namespace f4m_14038a410 {
extern "C" uint64_t FUN_14038a410(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14038a410

// @f4 0x14038a430
namespace f4m_14038a430 {
extern "C" uint64_t FUN_14038a430(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14038a430

// @f4 0x14038a450
namespace f4m_14038a450 {
extern "C" uint64_t FUN_14038a450(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14038a450

// @f4 0x14038a470
namespace f4m_14038a470 {
extern "C" uint64_t FUN_14038a470(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14038a470

// @f4 0x14038a490
namespace f4m_14038a490 {
extern "C" uint64_t FUN_14038a490(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_14038a490

// @f4 0x14038a4b0
namespace f4m_14038a4b0 {
extern "C" uint64_t FUN_14038a4b0(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_14038a4b0

// @f4 0x14038a4d0
namespace f4m_14038a4d0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_14038a4d0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14038a4d0

// @f4 0x14038a4e0
namespace f4m_14038a4e0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_14038a4e0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14038a4e0

// @f4 0x14038a4f0
namespace f4m_14038a4f0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_14038a4f0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14038a4f0

// @f4 0x14038a500
namespace f4m_14038a500 {
class DecrementAndMask {
public:
    uint32_t FUN_14038a500(uint32_t mask) const;

    uint32_t value;
    uint32_t count;
};

uint32_t DecrementAndMask::FUN_14038a500(uint32_t mask) const
{
    return (count - 1) & mask;
}
}   // namespace f4m_14038a500

// @f4 0x14038a510
namespace f4m_14038a510 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_14038a510(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_14038a510

// @f4 0x14038a530
namespace f4m_14038a530 {
// FUN_14038a530: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_14038a530 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_14038a530 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void FUN_14038a530(Entry_14038a530* a_entries);
};

void Table_14038a530::FUN_14038a530(Entry_14038a530* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_14038a530

// @f4 0x14038a550
namespace f4m_14038a550 {
// FUN_14038a550: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_14038a550 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_14038a550 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void FUN_14038a550(Entry_14038a550* a_entries);
};

void Table_14038a550::FUN_14038a550(Entry_14038a550* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_14038a550

// @f4 0x14038a570
namespace f4m_14038a570 {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots_14038a570(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}
}   // namespace f4m_14038a570

// @f4 0x14038a590
namespace f4m_14038a590 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_14038a590(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_14038a590

// @f4 0x14038a5c0
namespace f4m_14038a5c0 {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLocationLinked_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkLocationLinked_Event*));
}
}   // namespace f4m_14038a5c0

// @f4 0x14038a5f0
namespace f4m_14038a5f0 {
struct BSTTupleUintUint;  // BSTTuple<uint,uint>

// BSTArray<BSTTuple<uint,uint>, BSTArrayHeapAllocator>
struct BSTTupleUintUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleUintUintArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTTuple<uint,uint>) */);
}
}   // namespace f4m_14038a5f0

// @f4 0x14038a620
namespace f4m_14038a620 {
struct BSTTupleBGSLocationRefTypeUint;  // BSTTuple<BGSLocationRefType*,uint>

// BSTArray<BSTTuple<BGSLocationRefType*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSLocationRefTypeUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleBGSLocationRefTypeUintArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSTTuple<BGSLocationRefType*,uint>) */);
}
}   // namespace f4m_14038a620

// @f4 0x14038a650
namespace f4m_14038a650 {
struct SpecialRefData;  // SpecialRefData

// BSTArray<SpecialRefData, BSTArrayHeapAllocator>
struct SpecialRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void SpecialRefDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(SpecialRefData) */);
}
}   // namespace f4m_14038a650

// @f4 0x14038a680
namespace f4m_14038a680 {
struct UniqueNPCData;  // UniqueNPCData

// BSTArray<UniqueNPCData, BSTArrayHeapAllocator>
struct UniqueNPCDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void UniqueNPCDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(UniqueNPCData) */);
}
}   // namespace f4m_14038a680

// @f4 0x14038a6b0
namespace f4m_14038a6b0 {
// Does nothing (an empty override or callback).
void FUN_14038a6b0()
{
}
}   // namespace f4m_14038a6b0

// @f4 0x14038a6c0
namespace f4m_14038a6c0 {
// Does nothing (an empty override or callback).
void FUN_14038a6c0()
{
}
}   // namespace f4m_14038a6c0

// @f4 0x14038a6d0
namespace f4m_14038a6d0 {
// Does nothing (an empty override or callback).
void FUN_14038a6d0()
{
}
}   // namespace f4m_14038a6d0

// @f4 0x14038a6e0
namespace f4m_14038a6e0 {
// Does nothing (an empty override or callback).
void FUN_14038a6e0()
{
}
}   // namespace f4m_14038a6e0

// @f4 0x14038a6f0
namespace f4m_14038a6f0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14038a6f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown14038a6f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent14038a6f0;
class Unknown14038a6f0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14038a6f0 {
public:
    virtual ~UnknownSink14038a6f0();
    virtual int ProcessEvent(const UnknownEvent14038a6f0* event, Unknown14038a6f0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14038a6f0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14038a6f0*> sinks;
    BSTArray<UnknownSink14038a6f0*> pendingRegisters;
    BSTArray<UnknownSink14038a6f0*> pendingUnregisters;
    int8_t notifying;

    void FUN_14038a6f0(const UnknownEvent14038a6f0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14038a6f0::FUN_14038a6f0(const UnknownEvent14038a6f0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_14038a6f0

// @f4 0x14038a9f0
namespace f4m_14038a9f0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14038a9f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown14038a9f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent14038a9f0;
class Unknown14038a9f0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14038a9f0 {
public:
    virtual ~UnknownSink14038a9f0();
    virtual int ProcessEvent(const UnknownEvent14038a9f0* event, Unknown14038a9f0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14038a9f0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14038a9f0*> sinks;
    BSTArray<UnknownSink14038a9f0*> pendingRegisters;
    BSTArray<UnknownSink14038a9f0*> pendingUnregisters;
    int8_t notifying;

    void FUN_14038a9f0(const UnknownEvent14038a9f0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14038a9f0::FUN_14038a9f0(const UnknownEvent14038a9f0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_14038a9f0

// @f4 0x14038ad70
namespace f4m_14038ad70 {
struct LS { volatile long v; };
extern LS DAT_1459d661c;
extern "C" {
    extern int DAT_1459d6688;
    extern char DAT_1459d6620;
    extern char DAT_142b68540;
    void FUN_1407ecfb0(void*);
    void FUN_142936bcc(void*);
    __declspec(dllimport) void __stdcall Sleep(uint32_t);
}

class Factory {
public:
    void* FUN_14038ad70();
};

void* Factory::FUN_14038ad70()
{
    long state = DAT_1459d661c.v;
    if (state != 2) {
        long old = _InterlockedCompareExchange(&DAT_1459d661c.v, 1, 0);
        state = old;
        if (old == 1) {
            for (uint32_t i = 0; ; ) {
                if (i < 10000) { ++i; Sleep(0); }
                else Sleep(1);
                state = DAT_1459d661c.v;
                if (state != 1) break;
            }
        }
    }
    int flags = DAT_1459d6688;
    void* obj = &DAT_1459d6620;
    if (!(flags & 1)) {
        flags |= 1;
        DAT_1459d6688 = flags;
        FUN_1407ecfb0(obj);
        FUN_142936bcc(&DAT_142b68540);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_1459d661c.v = 2;
    }
    return obj;
}
}   // namespace f4m_14038ad70

// @f4 0x14038afd0
namespace f4m_14038afd0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_14038afd0(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_14038afd0
