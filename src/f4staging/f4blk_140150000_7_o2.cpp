// src/f4staging/f4blk_140150000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x140157070
namespace f4m_140157070 {
extern char DAT_1436d7768;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* manager, void* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* FUN_140157070(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_1436d7768;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(FUN_141b0efd0(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_140157070

// @f4 0x140157340
namespace f4m_140157340 {
void FUN_140157070(void*);

void* FUN_140157340(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_140157070(ptr);
    return apArg1;
}
}   // namespace f4m_140157340

// @f4 0x1401573c0
namespace f4m_1401573c0 {
// addr: 0x1401573c0
// src: RTTI (BSVMLoadTask vtable)

extern "C" void FUN_141ca4bd0(void*, int, bool);
extern unsigned char DAT_142c59a58[];

struct LoadTask_1401573c0 { void* vtable; char pad[0x58]; };

LoadTask_1401573c0* FUN_1401573c0(LoadTask_1401573c0* self, void* a, unsigned int b, void* c, void* d, char e)
{
    FUN_141ca4bd0(self, e != 0, true);
    *(void**)((char*)self + 0x40) = a;
    self->vtable = DAT_142c59a58;
    *(void**)((char*)self + 0x48) = d;
    *(void**)((char*)self + 0x50) = (void*)(uint64_t)b;
    *(void**)((char*)self + 0x58) = c;
    return self;
}
}   // namespace f4m_1401573c0

// @f4 0x1401574a0
namespace f4m_1401574a0 {
struct BSTTupleTESFormBGSTypedFormValuePair_SharedVal;  // BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>
struct BSTTupleTESFormBGSTypedFormValuePair_SharedValArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1401574a0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleTESFormBGSTypedFormValuePair_SharedValArray::FUN_1401574a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1401574a0

// @f4 0x140157570
namespace f4m_140157570 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_140129be0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_140157570(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_140129be0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140157570

// @f4 0x140157630
namespace f4m_140157630 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_140158780(TableEntry* entry, void** value);
void FUN_141b41e60(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_140157630(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_140158780(entry, &entry->value);
                entry->next = NULL;
                FUN_141b41e60(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_140157630

// @f4 0x140157750
namespace f4m_140157750 {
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

struct OwnedState;

void FUN_141b0ed40(void* member) throw();

// Heap block whose member at 0x08 is torn down by its own routine.
struct OwnedState
{
    ~OwnedState() { FUN_141b0ed40(&member); }

    void* unk00;
    uint8_t member[0x10];  // 0x08
};

// Owning pointer to a heap-allocated state block.
struct OwnedStatePointer
{
    OwnedState* state;

    void FUN_140157750();
};

// Destroys and frees the owned state block, if any.
void OwnedStatePointer::FUN_140157750()
{
    OwnedState* current = state;
    if (current)
    {
        current->~OwnedState();
        GameHeapFree(current);
    }
}
}   // namespace f4m_140157750

// @f4 0x1401577a0
#pragma push_macro("BSFixedString_1401577a0")
namespace f4m_1401577a0 {
// addr: 0x1401577a0
// src: reasoned from PC_PDB_2019 0x1401577a0

#define BSFixedString_1401577a0 BSFixedString
// Destroys the editor-ID map: frees its entry table and resets its counters.

class TESForm_1401577a0;

class BSFixedString_1401577a0
{
public:
    ~BSFixedString_1401577a0();

    const char* data; // +0x00
};

struct ScatterEntry_1401577a0
{
    BSFixedString_1401577a0 key;      // +0x00
    TESForm_1401577a0* value;         // +0x08
    ScatterEntry_1401577a0* next;     // +0x10
};

extern "C" void FUN_140158780(const BSFixedString_1401577a0& key, TESForm_1401577a0* const& value);
extern "C" void FUN_141b0f2e0(void* manager, void* p, bool unk);
extern "C" void FUN_141b0f450(char* manager, uint32_t* fence);
extern "C" void FUN_140157630(struct ScatterTable_1401577a0& table);

extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

struct ScatterTable_1401577a0
{
    uint32_t m_uiUnk00;      // +0x00
    uint32_t m_uiCount;      // +0x04
    uint32_t m_uiFree; uint32_t m_uiLastFree;
    uint32_t m_uiUnk10;      // +0x10
    uint32_t m_uiUnk14;      // +0x14
    uint32_t m_uiUnk18;      // +0x18
    uint32_t m_uiUnk1C;      // +0x1C
    ScatterEntry_1401577a0* m_pEntries; // +0x20
};

class TESForm_1401577a0
{
public:
    class AllFormsByEditorID_1401577a0
    {
    public:
        void FUN_1401577a0();

        uint64_t m_unk00;
        ScatterTable_1401577a0 m_table; // +0x08
    };
};

void TESForm_1401577a0::AllFormsByEditorID_1401577a0::FUN_1401577a0()
{
    ScatterTable_1401577a0* table = &m_table;
    ScatterEntry_1401577a0* pEntry = table->m_pEntries;
    if (pEntry != nullptr)
    {
        uint32_t i = table->m_uiCount;
        while (i-- != 0)
        {
            if (pEntry->next != nullptr)
            {
                FUN_140158780(pEntry->key, pEntry->value);
                pEntry->next = nullptr;
                pEntry->key.~BSFixedString_1401577a0();
            }
            ++pEntry;
        }

        ScatterEntry_1401577a0* pEntries = table->m_pEntries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(DAT_1438cc980, pEntries, false);
        table->m_pEntries = nullptr;
        table->m_uiCount = 0;
    }
    else
    {
        table->m_uiCount = 0;
    }
    table->m_uiFree = 0;
    table->m_uiLastFree = 0;

    FUN_140157630(*table);
}
}   // namespace f4m_1401577a0
#pragma pop_macro("BSFixedString_1401577a0")

// @f4 0x140157980
namespace f4m_140157980 {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};

extern unsigned __int64 DAT_145a73360;
void FUN_140cde0b0(unsigned __int64, unsigned int);

unsigned int FUN_140157980(void*, Arg1* apArg1)
{
	FUN_140cde0b0(DAT_145a73360, apArg1->u0);
	return 1;
}
}   // namespace f4m_140157980

// @f4 0x1401579a0
namespace f4m_1401579a0 {
struct Object;
struct Arg1;
struct Type2_0;
struct Type3_0;

struct Object
{
	Type2_0* p0;
};

struct Arg1
{
	unsigned int u0;
};

struct Type2_0
{
	Type3_0* p0;
};

struct Type3_0
{
	unsigned __int64 u0;
};

void FUN_140d09a20(unsigned __int64, unsigned int, unsigned int);

unsigned int FUN_1401579a0(Object* apThis, Arg1* apArg1)
{
	FUN_140d09a20(apThis->p0->p0->u0, apArg1->u0, 0);
	return 1;
}
}   // namespace f4m_1401579a0

// @f4 0x1401579d0
namespace f4m_1401579d0 {
extern "C" void FUN_141b0ed40(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void FUN_1401579d0(void* self, void* ptr)
{
    if (ptr == nullptr) {
        return;
    }
    FUN_141b0ed40(reinterpret_cast<uint8_t*>(ptr) + 8);
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_1401579d0

// @f4 0x140157a40
namespace f4m_140157a40 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_140157a40(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140157a40

// @f4 0x140157ac0
namespace f4m_140157ac0 {
// The owner whose second word is initialized by the reset call.
struct OwnerBlock
{
    uint64_t tag;    // 0x00
    uint64_t body;   // 0x08
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140157570(void*);
void FUN_141b0f450(void*, int*);
void FUN_141b0f2e0(void*, void*, bool);

// Resets the block and, when asked to, runs the release pass.
void* FUN_140157ac0(OwnerBlock* owner, int flags)
{
    FUN_140157570(&owner->body);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, owner, 0);
    }
    return owner;
}
}   // namespace f4m_140157ac0

// @f4 0x140157b20
namespace f4m_140157b20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_140157b20(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_140157b20

// @f4 0x140157b80
namespace f4m_140157b80 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1401577a0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140157b80(void* object, uint32_t flags)
{
    FUN_1401577a0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140157b80

// @f4 0x140157be0
namespace f4m_140157be0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b58f10(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140157be0(void* object, uint32_t flags)
{
    FUN_141b58f10(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140157be0

// @f4 0x140157c40
namespace f4m_140157c40 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b58ea0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140157c40(void* object, uint32_t flags)
{
    FUN_141b58ea0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140157c40

// @f4 0x140157ca0
namespace f4m_140157ca0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141ca4c30(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140157ca0(void* object, uint32_t flags)
{
    FUN_141ca4c30(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140157ca0

// @f4 0x140157d00
namespace f4m_140157d00 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c59740;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140157d00(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c59740;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140157d00

// @f4 0x140157d50
namespace f4m_140157d50 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c59740;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140157d50(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c59740;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140157d50

// @f4 0x140157da0
namespace f4m_140157da0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c59740;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140157da0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c59740;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140157da0

// @f4 0x140157df0
namespace f4m_140157df0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b0ed40(void*, int);

void* FUN_140157df0(void* apArg1, int apArg2)
{
    FUN_141b0ed40((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_140157df0

// @f4 0x140157e50
namespace f4m_140157e50 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140152030(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140157e50(void* object, uint32_t flags)
{
    FUN_140152030(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140157e50

// @f4 0x140157eb0
namespace f4m_140157eb0 {
// BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>
struct BSTTupleTESFormBGSTypedFormValuePair_SharedVal {
    BSTTupleTESFormBGSTypedFormValuePair_SharedVal(const BSTTupleTESFormBGSTypedFormValuePair_SharedVal& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>
struct BSTTupleTESFormBGSTypedFormValuePair_SharedValArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleTESFormBGSTypedFormValuePair_SharedVal& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleTESFormBGSTypedFormValuePair_SharedValArray::Add(const BSTTupleTESFormBGSTypedFormValuePair_SharedVal& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleTESFormBGSTypedFormValuePair_SharedVal));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleTESFormBGSTypedFormValuePair_SharedVal*>(data)[index]) BSTTupleTESFormBGSTypedFormValuePair_SharedVal(item);
    }
    return index;
}
}   // namespace f4m_140157eb0

// @f4 0x140157f10
namespace f4m_140157f10 {
uint64_t FUN_140150ec0(uint64_t);
uint64_t FUN_1401509d0(uint64_t);

uint64_t FUN_140157f10(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        const uint64_t callResult1 = FUN_1401509d0(value1);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        return callResult1;
    }
    const uint64_t callResult1 = FUN_140150ec0(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = callResult1;
    return callResult1;
}
}   // namespace f4m_140157f10

// @f4 0x140157f40
namespace f4m_140157f40 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t FUN_140157f40();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140157f40()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 16);
}
}   // namespace f4m_140157f40

// @f4 0x140157f80
namespace f4m_140157f80 {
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

// BSTScatterTableEntry<uint, TESForm*>: one slot of the hash table.
struct UintTESFormEntry {
    uint32_t key;
    void* value;
    UintTESFormEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, TESForm*>>
struct UintTESFormEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_140157f80(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintTESFormEntryAllocator::FUN_140157f80(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintTESFormEntry), 0, false);
}
}   // namespace f4m_140157f80

// @f4 0x140157fd0
namespace f4m_140157fd0 {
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

// BSTScatterTableEntry<TESForm*, TESForm*>: one slot of the hash table.
struct TESFormTESFormEntry {
    void* key;
    void* value;
    TESFormTESFormEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm*, TESForm*>>
struct TESFormTESFormEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_140157fd0(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESFormTESFormEntryAllocator::FUN_140157fd0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(TESFormTESFormEntry), 0, false);
}
}   // namespace f4m_140157fd0
