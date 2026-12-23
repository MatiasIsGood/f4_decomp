// src/f4staging/f4blk_142510000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x14251e080
namespace f4m_14251e080 {
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&heap);
    }
};

// src: RTTI BSPathingLOSGridCell
extern void* DAT_143031200[];

// src: RTTI BSPathingLOSGridCell
struct BSPathingLOSGridCell {
    void** vtable;
    char unknown008[0x8];
    HeapArray array;

    void FUN_14251e080();
};

// The destructor body: back to its own vtable, then the array is torn down.
void BSPathingLOSGridCell::FUN_14251e080()
{
    vtable = DAT_143031200;
    array.Destroy();
}
}   // namespace f4m_14251e080

// @f4 0x14251e200
namespace f4m_14251e200 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Holder that forgets its target pointer (0x10) when destroyed.
struct TargetHolder
{
    void* unk00;
    void* unk08;
    void* target;  // 0x10

    ~TargetHolder() { target = 0; }

    TargetHolder* FUN_14251e200(uint32_t flags);
};

// Deleting destructor: clears the target and frees the holder when asked to.
TargetHolder* TargetHolder::FUN_14251e200(uint32_t flags)
{
    this->~TargetHolder();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_14251e200

// @f4 0x14251e250
namespace f4m_14251e250 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14251e000(void*, int);

void* FUN_14251e250(void* apArg1, int apArg2)
{
    FUN_14251e000(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14251e250

// @f4 0x14251e2b0
namespace f4m_14251e2b0 {
// One cell of the pathing line-of-sight grid. The class name and the vtable slot this
// function sits in come from the executable's RTTI; the array member is the engine's
// dynamic array of cell pointers, which is not in include/ yet, so the cell, its array and
// the memory manager are modelled here with only the members this code touches (Q5).
// src: RTTI

// The cell's own vtable, which the teardown writes back over the object's pointer to it.
struct BSPathingLOSGridCellVtable;
extern BSPathingLOSGridCellVtable DAT_143031200;

// BSTArray.h leaves the array's element count and heap block without constructors or
// destructors, because declaring them changes the code of every class built on them; until
// the BSTArray template lands they are reached by their addresses.
extern void FUN_141b10fc0(BSTArrayBase* self);
extern void FUN_141b11250(BSTArrayHeapAllocator* self);

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* self, unsigned int* state);

// The cell's array of grid cell pointers, released by handing its block back and dropping the
// count, then tearing down the count and the heap block themselves.
class BSPathingLOSGridCellPtrArray
{
public:
    ~BSPathingLOSGridCellPtrArray()
    {
        if (allocator.data != 0) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator; // +0x00: the heap block and its capacity
    BSTArrayBase base;               // +0x10: the element count
};

class BSPathingLOSGridCell
{
public:
    // Tears the cell down and, when the delete flag is set in the caller's flags, gives the
    // cell's own block back to the memory manager. Taking the flags and returning the object
    // is the shape of the class's destructor-and-free slot.  src: RTTI
    void* Destroy(unsigned int flags);

    BSPathingLOSGridCellVtable* vtable; // +0x00
    void* unknown08;                    // +0x08
    BSPathingLOSGridCellPtrArray cells; // +0x10
};

void* BSPathingLOSGridCell::Destroy(unsigned int flags)
{
    vtable = &DAT_143031200;

    cells.~BSPathingLOSGridCellPtrArray();

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }

    return this;
}
}   // namespace f4m_14251e2b0

// @f4 0x14251e340
namespace f4m_14251e340 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member10
{
	char data[0x30];
};

struct Member40
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
	Member40 k40;
};
extern void* DAT_1430311c0[];
void FUN_14251b480(Object* apThis);
void FUN_1424891c0(void* apThis);
void FUN_14251df10(void* apThis);

Object* FUN_14251e340(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_1430311c0;
	FUN_14251b480(apThis);
	FUN_1424891c0(&apThis->k40);
	FUN_14251df10(&apThis->k10);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_14251e340

// @f4 0x14251e3c0
namespace f4m_14251e3c0 {
// BSTArray<char, BSTArrayHeapAllocator>
struct CharArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const char& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t CharArray::Add(const char& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(char));
    if (index != (uint32_t)-1) {
        new (&static_cast<char*>(data)[index]) char(item);
    }
    return index;
}
}   // namespace f4m_14251e3c0

// @f4 0x14251e420
namespace f4m_14251e420 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_14251e420(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_14251e420

// @f4 0x14251e480
namespace f4m_14251e480 {
struct BSPathingLOSGridCell;  // BSPathingLOSGridCell

// BSTArray<BSPathingLOSGridCell*, BSTArrayHeapAllocator>
struct BSPathingLOSGridCellPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSPathingLOSGridCell* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSPathingLOSGridCellPtrArray::Add(BSPathingLOSGridCell* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSPathingLOSGridCell*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPathingLOSGridCell**>(data)[index]) BSPathingLOSGridCell*(item);
    }
    return index;
}
}   // namespace f4m_14251e480

// @f4 0x14251e4e0
namespace f4m_14251e4e0 {
// BSTArray<char, BSTArrayHeapAllocator>
struct CharArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CharArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 1  /* sizeof(char) */);
}
}   // namespace f4m_14251e4e0

// @f4 0x14251e520
namespace f4m_14251e520 {
struct BSPathingLOSGridCell;  // BSPathingLOSGridCell

// BSTArray<BSPathingLOSGridCell*, BSTArrayHeapAllocator>
struct BSPathingLOSGridCellPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingLOSGridCellPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPathingLOSGridCell*));
}
}   // namespace f4m_14251e520

// @f4 0x14251e560
namespace f4m_14251e560 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14251e560(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14251e560

// @f4 0x14251e6b0
namespace f4m_14251e6b0 {
// BSTArray<char, BSTArrayHeapAllocator>
struct CharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CharArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14251e6b0

// @f4 0x14251e6e0
namespace f4m_14251e6e0 {
struct BSPathingLOSGridCell;  // BSPathingLOSGridCell

// BSTArray<BSPathingLOSGridCell*, BSTArrayHeapAllocator>
struct BSPathingLOSGridCellPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPathingLOSGridCellPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14251e6e0

// @f4 0x14251e780
namespace f4m_14251e780 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14251e780(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14251e780

// @f4 0x14251e8e0
namespace f4m_14251e8e0 {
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

    TableEntry* FUN_14251e8e0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14251e8e0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_14251e8e0

// @f4 0x14251e960
namespace f4m_14251e960 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool FUN_14251e960(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_14251e960

// @f4 0x14251ea20
namespace f4m_14251ea20 {
// BSTScatterTableEntry<uint, BSPathingLOSGrid*>: one slot of the hash table.
struct UintBSPathingLOSGridEntry {
    uint32_t key;
    void* value;
    UintBSPathingLOSGridEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSPathingLOSGrid*: the counts of a hash table.
struct UintBSPathingLOSGridEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSPathingLOSGridEntry* GetNewEntry(UintBSPathingLOSGridEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSPathingLOSGridEntry* UintBSPathingLOSGridEntryKernel::GetNewEntry(UintBSPathingLOSGridEntry* entries)
{
    UintBSPathingLOSGridEntry* entry = nullptr;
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
}   // namespace f4m_14251ea20

// @f4 0x14251eb40
namespace f4m_14251eb40 {
// Does nothing (an empty override or callback).
void FUN_14251eb40()
{
}
}   // namespace f4m_14251eb40

// @f4 0x14251eb50
namespace f4m_14251eb50 {
struct Record_14251eb50
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_14251eb50(const Record_14251eb50* record)
{
    return record->unk08;
}
}   // namespace f4m_14251eb50

// @f4 0x14251eb60
namespace f4m_14251eb60 {
// Returns its argument unchanged.
void* FUN_14251eb60(void* object)
{
    return object;
}
}   // namespace f4m_14251eb60

// @f4 0x14251eb70
namespace f4m_14251eb70 {
void* FUN_14251eb70(void* value)
{
    return value;
}
}   // namespace f4m_14251eb70

// @f4 0x14251eb80
namespace f4m_14251eb80 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_14251eb80(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_14251eb80

// @f4 0x14251eb90
namespace f4m_14251eb90 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8_14251eb90(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace f4m_14251eb90

// @f4 0x14251eba0
namespace f4m_14251eba0 {
extern char DAT_1438a6b44;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14251eba0() const;
};

const void* BGSProcedureRangeExecState::FUN_14251eba0() const
{
    return &DAT_1438a6b44;
}
}   // namespace f4m_14251eba0

// @f4 0x14251ebb0
namespace f4m_14251ebb0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14251ebb0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14251ebb0

// @f4 0x14251ebc0
namespace f4m_14251ebc0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14251ebc0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14251ebc0

// @f4 0x14251ebd0
namespace f4m_14251ebd0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
};


void FUN_14251ebd0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s9();
    return;
}
}   // namespace f4m_14251ebd0

// @f4 0x14251ed40
namespace f4m_14251ed40 {
extern "C" void FUN_14251f360(void* self, uint32_t count);

struct VTable_14251d6e0 {
    void* pad00[4];
    void (*func20)(void* self, uint32_t* out);
    void* pad28[4];
    void (*func48)(void* self, void* item);
};

struct Object_14251d6e0 {
    VTable_14251d6e0* vtable;
};

struct Target_14251d6e0 {
    void* data;
};

extern "C" bool FUN_14251ed40(Object_14251d6e0* self, Target_14251d6e0* target)
{
    uint32_t count;
    self->vtable->func20(self, &count);
    FUN_14251f360(target, count);
    for (uint32_t i = 0; i < count; ++i) {
        self->vtable->func48(self, (uint8_t*)target->data + i);
    }
    return true;
}
}   // namespace f4m_14251ed40

// @f4 0x14251edb0
namespace f4m_14251edb0 {
extern "C" void FUN_14251f3f0(void* self, uint32_t count);
extern "C" void FUN_14251ec90(void* self, void* item);

struct Cls_14251d750 {
    void** vtable;
};

struct Cls_14251d750_arg {
    void** data;
};

extern "C" bool FUN_14251edb0(Cls_14251d750* self, Cls_14251d750_arg* arg)
{
    uint32_t count;
    void** vtbl = self->vtable;
    reinterpret_cast<void(*)(Cls_14251d750*, uint32_t*)>(vtbl[4])(self, &count);
    FUN_14251f3f0(arg, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            void** data = arg->data;
            FUN_14251ec90(self, &data[i]);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_14251edb0

// @f4 0x14251efe0
namespace f4m_14251efe0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_14251efe0
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_14251efe0* next;
};

struct Table_FUN_14251efe0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_14251efe0* entries;
};

void FUN_14251f180(Table_FUN_14251efe0* table, Entry_FUN_14251efe0* entries, unsigned int hash, Entry_FUN_14251efe0* source);

void FUN_14251efe0(Table_FUN_14251efe0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_14251efe0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_14251efe0* entries = (Entry_FUN_14251efe0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_14251efe0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_14251efe0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_14251f180(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14251efe0
