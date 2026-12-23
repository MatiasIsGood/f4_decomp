// src/f4staging/f4blk_141ce0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>

// @f4 0x141ce1060
namespace f4m_141ce1060 {
struct Owner_141ce1060 {
    uint8_t unk00[0x20];
    void* unk20;
};

void FUN_141b10470(uint32_t* out, void* source, uint32_t zero1, uint32_t zero2);
bool FUN_141ce0f00(Owner_141ce1060* owner, void* unk20, uint32_t count, void* source, void* arg1, void* arg2);
void FUN_141ce1a90(Owner_141ce1060* owner);

void FUN_141ce1060(Owner_141ce1060* owner, void* source, void* arg1, void* arg2)
{
    uint32_t count;
    uint32_t* out = &count;
    FUN_141b10470(out, *(void**)source, 0, 0);

    const uint32_t total = count;
    void* unk = owner->unk20;
    bool ok = FUN_141ce0f00(owner, unk, total, source, arg1, arg2);

    for (;;)
    {
        if (ok)
            return;

        FUN_141ce1a90(owner);
        ok = FUN_141ce0f00(owner, owner->unk20, total, source, arg1, arg2);
    }
}
}   // namespace f4m_141ce1060

// @f4 0x141ce1100
namespace f4m_141ce1100 {
struct Source_141ce1100
{
    uint8_t unk00[0x10];
    uint8_t name[8]; // 0x10
};

void* FUN_141b41fe0(const void* name);

struct Entry_141ce1100
{
    Entry_141ce1100* FUN_141ce1100(void* owner, void* unused, Source_141ce1100* source); // constructor

    void*             name;   // 0x00
    Source_141ce1100* source; // 0x08
    void*             owner;  // 0x10
};

Entry_141ce1100* Entry_141ce1100::FUN_141ce1100(void* o, void* unused, Source_141ce1100* s)
{
    name = FUN_141b41fe0(s->name);
    source = s;
    owner = o;
    return this;
}
}   // namespace f4m_141ce1100

// @f4 0x141ce1150
namespace f4m_141ce1150 {
// Resolves the value stored in the sub-object.  src: reasoned name
extern "C" void* FUN_141b41fe0(void* aSub);

// The owner of the sub-object.  src: reasoned name
struct Owner
{
    char pad000[0x10];
    char m_sub[0x10];  // 0x10
};

// The two-word result.  src: reasoned name
struct Result
{
    void* m_p0;  // 0x00
    void* m_p8;  // 0x08
};

// Resolves the value and fills the result.
// src: reasoned name
Result* FUN_141ce1150(Result* result, void* a2, Owner* a3)
{
    void* value = FUN_141b41fe0(a3->m_sub);
    result->m_p0 = value;
    result->m_p8 = a3;
    return result;
}
}   // namespace f4m_141ce1150

// @f4 0x141ce1190
namespace f4m_141ce1190 {
// NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>> (Gamebryo array of 8-byte NiAVObject* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiAVObject {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>> (src: RTTI)
extern const void* const DAT_142e32980[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>>(maxSize, growBy)
NiTArray_NiAVObject* ConstructNiTArray_NiAVObject(NiTArray_NiAVObject* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e32980;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_141ce1190

// @f4 0x141ce11e0
namespace f4m_141ce11e0 {
// NiTPrimitiveArray<NiAVObject*>, a NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_NiAVObject {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>> base and of NiTPrimitiveArray<NiAVObject*> (src: RTTI)
extern const void* const DAT_142e32980[];
extern const void* const DAT_142e32990[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<NiAVObject*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_NiAVObject* ConstructNiTPrimitiveArray_NiAVObject(NiTPrimitiveArray_NiAVObject* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e32980;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_142e32990;
    return array;
}
}   // namespace f4m_141ce11e0

// @f4 0x141ce1250
namespace f4m_141ce1250 {
struct NiAVObject;
struct NodeReferences;

extern const void* const DAT_142e329a8[];
extern const void* const DAT_142e32990[];
void FUN_141b94ee0(NodeReferences* references);

struct NodeArray
{
    const void* dispatch;
    NiAVObject** nodes;
    uint16_t capacity;
    uint16_t endIndex;
    uint16_t count;
    uint16_t growth;

    void Initialize()
    {
        dispatch = DAT_142e32990;
        capacity = 0;
        endIndex = 0;
        count = 0;
        growth = 1;
        nodes = 0;
    }
};

struct NodeReferences
{
    const void* dispatch;
    uint32_t referenceCount;
    NodeArray array;

    NodeReferences* FUN_141ce1250();
};

NodeReferences* NodeReferences::FUN_141ce1250()
{
    FUN_141b94ee0(this);
    dispatch = DAT_142e329a8;
    array.Initialize();
    return this;
}
}   // namespace f4m_141ce1250

// @f4 0x141ce1290
namespace f4m_141ce1290 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
};

extern void* DAT_142e32838[];
void FUN_141b94ee0();
void FUN_141cfb850(Object*, unsigned __int64);

Object* FUN_141ce1290(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141b94ee0();
	apThis->pVtable = DAT_142e32838;
	apThis->u10 = 0;
	FUN_141cfb850(apThis, auiArg1);
	return apThis;
}
}   // namespace f4m_141ce1290

// @f4 0x141ce1330
namespace f4m_141ce1330 {
extern void FUN_141b3d920(void* memory);
extern long DAT_145c08e70;

extern void* DAT_142e329a8;
extern void* DAT_142e32980;
extern void* DAT_142c4cc38;

struct NodeReferences_141ce1330 {
    void* vtable;          
    uint8_t unk08[0x8];    
    void* arrayVtable;     
    void** array;          
    uint16_t unk20;        
    uint16_t count;        
    uint16_t unk24;        
};

void FUN_141ce1330(NodeReferences_141ce1330* object)
{
    object->vtable = &DAT_142e329a8;

    uint16_t index = 0;
    while (index < object->count) {
        object->array[index] = 0;
        ++index;
    }

    (&object->count)[0] = 0;
    object->unk24 = 0;

    void** array = object->array;
    object->arrayVtable = &DAT_142e32980;
    FUN_141b3d920(array);

    object->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
}
}   // namespace f4m_141ce1330

// @f4 0x141ce13a0
namespace f4m_141ce13a0 {
extern "C" void* DAT_142e32838;
extern "C" void* DAT_142c4cc38;
extern "C" void FUN_141cfb850(void* self, int32_t arg);
extern "C" volatile long DAT_145c08e70;

extern "C" void FUN_141ce13a0(void* self)
{
    *reinterpret_cast<void**>(self) = &DAT_142e32838;
    FUN_141cfb850(self, 0);
    *reinterpret_cast<void**>(self) = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
}
}   // namespace f4m_141ce13a0

// @f4 0x141ce13e0
namespace f4m_141ce13e0 {
class DispatchInterface141ce13e0_21 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_141ce13e0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (arg2 == value1) {
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    if (value1 == 0) {
        return arg1;
    }
    reinterpret_cast<DispatchInterface141ce13e0_21*>(value1)->Invoke(1);
    return arg1;
}
}   // namespace f4m_141ce13e0

// @f4 0x141ce1410
namespace f4m_141ce1410 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141ce1410(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141ce1410

// @f4 0x141ce1450
namespace f4m_141ce1450 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141ce1450(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141ce1450

// @f4 0x141ce1500
namespace f4m_141ce1500 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e32980[];
void FUN_141b3d920(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141ce1500(void** self, uint32_t flags) {
    self[0] = DAT_142e32980;
    FUN_141b3d920(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141ce1500

// @f4 0x141ce1570
namespace f4m_141ce1570 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e32980[];
void FUN_141b3d920(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141ce1570(void** self, uint32_t flags) {
    self[0] = DAT_142e32980;
    FUN_141b3d920(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141ce1570

// @f4 0x141ce15e0
namespace f4m_141ce15e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141ce1330(void*, int);

void* FUN_141ce15e0(void* apArg1, int apArg2)
{
    FUN_141ce1330(apArg1, apArg2);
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
}   // namespace f4m_141ce15e0

// @f4 0x141ce1640
namespace f4m_141ce1640 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


extern int DAT_1438cce00;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142e32838[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141cfb850(Object*, int);

Object* FUN_141ce1640(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e32838;
    FUN_141cfb850(apArg1, 0);
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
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
}   // namespace f4m_141ce1640

// @f4 0x141ce16f0
namespace f4m_141ce16f0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141ce16f0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141ce16f0

// @f4 0x141ce1760
namespace f4m_141ce1760 {
void* FUN_141b41fe0(void* object);

struct PairHolder_141ce1760
{
    void* unk00;
    void* unk08;
    void* unk10;
};

void FUN_141ce1760(PairHolder_141ce1760* holder, void* first, void* unused, void** source)
{
    if (holder == 0)
        return;
    void* object = *source;
    void* result = FUN_141b41fe0((char*)object + 0x10);
    holder->unk08 = object;
    holder->unk10 = first;
    holder->unk00 = result;
}
}   // namespace f4m_141ce1760

// @f4 0x141ce17d0
namespace f4m_141ce17d0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_141ce17d0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141ce17d0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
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
}   // namespace f4m_141ce17d0

// @f4 0x141ce1830
namespace f4m_141ce1830 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket_141ce1830
{
    uint64_t key;       // 0x00
    uint64_t value;     // 0x08
    TableBucket_141ce1830* next;  // 0x10
};

struct HashTable_141ce1830
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket_141ce1830* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket_141ce1830* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void FUN_141b10470(uint32_t* hash, uint64_t key, uint32_t seed, uint32_t flags);

// Looks a key up in the hash table and reports its stored value.
bool FUN_141ce1830(HashTable_141ce1830* table, const uint64_t* key, uint64_t* out)
{
    uint32_t hash;
    FUN_141b10470(&hash, *key, 0, 0);

    TableBucket_141ce1830* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket_141ce1830* bucket = &table->buckets[hash & (table->mask - 1)];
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
}   // namespace f4m_141ce1830

// @f4 0x141ce18d0
namespace f4m_141ce18d0 {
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
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_141ce18d0(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_141ce18d0(BSFixedStringIBSTCreatorIProcedureEntry* entries)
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
}   // namespace f4m_141ce18d0

// @f4 0x141ce1930
namespace f4m_141ce1930 {
struct Entry_141ce1930
{
    const char* key;                  // 0x00
    void* value;                      // 0x08
    Entry_141ce1930* next;            // 0x10: null when the slot is empty
};

struct Table_141ce1930
{
    uint32_t pad00;
    uint32_t pad04;
    uint32_t pad08;
    uint32_t capacity;                // 0x0c
    uint64_t pad10;
    Entry_141ce1930* sentinel;        // 0x18
    uint64_t pad20;
    Entry_141ce1930* entries;         // 0x28
};

struct Owner_141ce1930
{
    char pad[0x6f8];
    Table_141ce1930* table;           // 0x6f8

    void* FUN_141ce1930(const char* key);
};

void FUN_141b10470(uint32_t* out, const char* text, uint32_t a, uint32_t b) throw();

static Entry_141ce1930* Find(Table_141ce1930* table, uint32_t hash, const char* key)
{
    Entry_141ce1930* result = 0;
    if (table->entries)
    {
        Entry_141ce1930* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

void* Owner_141ce1930::FUN_141ce1930(const char* key)
{
    void* result = 0;
    Table_141ce1930* t = table;
    if (t && key)
    {
        uint32_t hash;
        FUN_141b10470(&hash, key, 0, 0);
        Entry_141ce1930* found = Find(t, hash, key);
        if (found)
            result = found->value;
    }
    return result;
}
}   // namespace f4m_141ce1930

// @f4 0x141ce19e0
namespace f4m_141ce19e0 {
class NiRTTI;
class BSNodeReferences;
extern const NiRTTI DAT_14609be98;

// src: RTTI identifies the receiver of FUN_141ce19e0. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSNodeReferences_GetRTTI(const BSNodeReferences*)
{
    return &DAT_14609be98;
}
}   // namespace f4m_141ce19e0

// @f4 0x141ce19f0
namespace f4m_141ce19f0 {
class NiRTTI;
class BSReference;
extern const NiRTTI DAT_14609be88;

// src: RTTI identifies the receiver of FUN_141ce19f0. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSReference_GetRTTI(const BSReference*)
{
    return &DAT_14609be88;
}
}   // namespace f4m_141ce19f0

// @f4 0x141ce1a00
namespace f4m_141ce1a00 {
uint64_t FUN_141b10470(uint64_t, uint64_t, uint32_t, uint32_t);

uint32_t FUN_141ce1a00(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    FUN_141b10470(reinterpret_cast<uintptr_t>(&outputValue1), value1, 0, 0);
    const uint32_t value3 = outputValue1;
    return value3;
}
}   // namespace f4m_141ce1a00

// @f4 0x141ce1a90
namespace f4m_141ce1a90 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10470(unsigned int* hash, unsigned __int64 key, unsigned int seed, unsigned int flags);

struct Entry_FUN_141ce1a90
{
    unsigned __int64 key;
    void* value[1];
    Entry_FUN_141ce1a90* next;
};

struct Table_FUN_141ce1a90
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141ce1a90* entries;
};

void FUN_141ce1d00(Table_FUN_141ce1a90* table, Entry_FUN_141ce1a90* entries, unsigned int hash, Entry_FUN_141ce1a90* source);

void FUN_141ce1a90(Table_FUN_141ce1a90* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141ce1a90* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141ce1a90* entries = (Entry_FUN_141ce1a90*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141ce1a90), 0, false);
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
        Entry_FUN_141ce1a90* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10470(&hash, e->key, 0, 0);
                FUN_141ce1d00(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141ce1a90

// @f4 0x141ce1c00
namespace f4m_141ce1c00 {
struct ScatterTableEntry141ce0db0;
unsigned int FUN_141b10470(unsigned int* hash, const char* name, unsigned int mode, unsigned int seed);
struct ScatterTable141ce0db0
{
    uint32_t pad00;
    uint32_t capacity;                      // 0x04
    uint32_t free;                          // 0x08
    uint32_t pad0c;
    void* sentinel;                         // 0x10
    void* pad18;
    ScatterTableEntry141ce0db0* entries;    // 0x20
};

struct ExtractFunctor_141ce1c00
{
    ExtractFunctor_141ce1c00(unsigned long long* v) : pValue(v) {}
    unsigned long long* pValue;
};
bool ScatterTable_Remove_141ce0db0(ScatterTable141ce0db0* table, ScatterTableEntry141ce0db0* entries,
                                   unsigned int hash, const unsigned long long* key, unsigned long long** extract);
// The table's default hash policy: CRC32 of the key string.
inline unsigned int HashKey_141ce1c00(const char* key)
{
    unsigned int hash;
    FUN_141b10470(&hash, key, 0, 0);
    return hash;
}

class NiObjectNET;

struct StreamObjectRefMap_141ce1c00
{
    uint64_t pad00;
    ScatterTable141ce0db0 table;            // 0x08

    bool RemoveAt(const char* const& aKey, NiObjectNET*& aValue);
};

// src: PC_PDB_2019 0x141ce1c00
bool StreamObjectRefMap_141ce1c00::RemoveAt(const char* const& aKey, NiObjectNET*& aValue)
{
    ScatterTable141ce0db0* t = &table;
    unsigned int hash = HashKey_141ce1c00(aKey);
    unsigned long long* extract = (unsigned long long*)&aValue;
    return ScatterTable_Remove_141ce0db0(t, t->entries, hash, (const unsigned long long*)&aKey, &extract);
}
}   // namespace f4m_141ce1c00

// @f4 0x141ce1c60
namespace f4m_141ce1c60 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_141ce0db0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_141ce1c60(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_141ce0db0(a, b, c, d, &value);
}
}   // namespace f4m_141ce1c60

// @f4 0x141ce1c90
namespace f4m_141ce1c90 {
uint64_t FUN_141b10470(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t FUN_141ce0db0(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t FUN_141ce1c90(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint32_t outputValue1;
    uint64_t outputValue2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    FUN_141b10470(reinterpret_cast<uintptr_t>(&outputValue1), value1, 0, 0);
    const uint32_t value3 = outputValue1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    outputValue2 = arg3;
    const uint64_t callResult2 = FUN_141ce0db0(arg1, value4, value3, arg2, reinterpret_cast<uintptr_t>(&outputValue2));
    return callResult2;
}
}   // namespace f4m_141ce1c90

// @f4 0x141ce1d00
namespace f4m_141ce1d00 {
struct ScatterEntry_141ce1d00 {
    const char* key;
    uint64_t value;
    ScatterEntry_141ce1d00* next;
};

struct ScatterTable_141ce1d00;
extern ScatterEntry_141ce1d00* FUN_141ce18d0(ScatterTable_141ce1d00* table, ScatterEntry_141ce1d00* entries);
extern void FUN_141b10470(uint32_t* outHash, const char* key, uint32_t len, uint32_t seed);

struct ScatterTable_141ce1d00 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141ce1d00* sentinel;

    // src: reasoned name (insert pre-packed string-key scatter table entry without growing)
    bool InsertEntry(ScatterEntry_141ce1d00* entries, uint32_t hash, const ScatterEntry_141ce1d00* entry);
};

bool ScatterTable_141ce1d00::InsertEntry(ScatterEntry_141ce1d00* entries, uint32_t hash, const ScatterEntry_141ce1d00* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry_141ce1d00* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry_141ce1d00), entry, sizeof(ScatterEntry_141ce1d00));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry_141ce1d00* freeSlot = FUN_141ce18d0(this, entries);
            uint32_t existingHash;
            FUN_141b10470(&existingHash, bucket->key, 0, 0);
            ScatterEntry_141ce1d00* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry_141ce1d00), entry, sizeof(ScatterEntry_141ce1d00));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry_141ce1d00), bucket, sizeof(ScatterEntry_141ce1d00));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry_141ce1d00), entry, sizeof(ScatterEntry_141ce1d00));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_141ce1d00

// @f4 0x141ce1e60
namespace f4m_141ce1e60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void FUN_141b10470(void*, void*, int, int);
unsigned char FUN_141ce0f00(void*, void*, int, void*, void*, void*);
void FUN_141ce1a90(void*);

void FUN_141ce1e60(Object2* apArg1, Object* apArg2, void* apArg3)
{
    int tmp;
    char tmp2;
    FUN_141b10470(&tmp, apArg2->m0, 0, 0);
    int value = tmp;
    if ((FUN_141ce0f00(apArg1, apArg1->m20, tmp, apArg2, apArg3, &tmp2)) == 0)
    {
        do
        {
            FUN_141ce1a90(apArg1);
        } while ((FUN_141ce0f00(apArg1, apArg1->m20, value, apArg2, apArg3, &tmp2)) == 0);
    }
}
}   // namespace f4m_141ce1e60

// @f4 0x141ce1f20
namespace f4m_141ce1f20 {
uint64_t FUN_141d02e20();
uint64_t FUN_141d03510(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t FUN_141ce1f20(uint64_t arg1, uint64_t arg2)
{
    FUN_141d02e20();
    FUN_141d03510(arg1 + 0x28, arg2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = arg2;
    if (arg2 == 0) {
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg2)->value);
    return arg1;
}
}   // namespace f4m_141ce1f20

// @f4 0x141ce1f70
namespace f4m_141ce1f70 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Member28
{
	char data[0x28];
};

struct Object
{
	char pad00[0x28];
	Member28 k28;
	NiRefObject* p50;
};
void FUN_141d03630(void* apThis);
void FUN_141d02f40(Object* apThis);

void FUN_141ce1f70(Object* apThis)
{
	if (NiRefObject* p50 = apThis->p50)
	{
		if (_InterlockedDecrement(&p50->m_uiRefCount) == 0)
			p50->DeleteThis();
	}
	FUN_141d03630(&apThis->k28);
	FUN_141d02f40(apThis);
}
}   // namespace f4m_141ce1f70

// @f4 0x141ce1fb0
namespace f4m_141ce1fb0 {
uint64_t FUN_141ce2ee0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_141d03be0(uint64_t);

extern unsigned char DAT_142e32d30[];

uint64_t FUN_141ce1fb0(uint64_t arg1, float arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
        uint32_t value3;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg2;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142e32d30);
    localState1.value3 = static_cast<uint32_t>(arg6);
    FUN_141ce2ee0(arg1, reinterpret_cast<uintptr_t>(&localState1), arg3, arg4, arg5);
    const uint64_t callResult2 = FUN_141d03be0(reinterpret_cast<uintptr_t>(&localState1));
    return callResult2;
}
}   // namespace f4m_141ce1fb0
