// src/f4staging/f4blk_142700000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14270c010
namespace f4m_14270c010 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	Member10_Object k10;
};

extern void* DAT_14307b798[];
void FUN_141b41ca0(void*);

Object* FUN_14270c010(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = auiArg1;
	apThis->pVtable = DAT_14307b798;
	FUN_141b41ca0(&apThis->k10);
	return apThis;
}
}   // namespace f4m_14270c010

// @f4 0x14270c040
namespace f4m_14270c040 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	Member10_Object k10;
};

extern void* DAT_14307b7b0[];
void FUN_141b41ca0(void*);

Object* FUN_14270c040(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = auiArg1;
	apThis->pVtable = DAT_14307b7b0;
	FUN_141b41ca0(&apThis->k10);
	return apThis;
}
}   // namespace f4m_14270c040

// @f4 0x14270c080
namespace f4m_14270c080 {
struct Name_FUN_141b41d70
{
    const char* data;
};

void FUN_141b41d70(Name_FUN_141b41d70* self, const char* s) throw();

struct Obj_14270c080
{
    void* owner;            // 0x00
    uint32_t id;            // 0x08
    uint32_t pad0c;
    Name_FUN_141b41d70 name;   // 0x10
};

Obj_14270c080* FUN_14270c080(Obj_14270c080* self, void* owner, uint32_t id, const char* name)
{
    self->owner = owner;
    self->id = id;
    FUN_141b41d70(&self->name, name);
    return self;
}
}   // namespace f4m_14270c080

// @f4 0x14270c0e0
namespace f4m_14270c0e0 {
struct BSTEventSinkBSScript_LogEvent;  // BSTEventSink<BSScript::LogEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSScript::LogEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSScript_LogEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14270c0e0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSScript_LogEventPtrArray::FUN_14270c0e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14270c0e0

// @f4 0x14270c150
namespace f4m_14270c150 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_14270c150(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_14270c150

// @f4 0x14270c220
namespace f4m_14270c220 {
// One chained hash-table slot.  src: reasoned name
struct HashEntry_14270c220
{
    void* key;                  // 00
    void* value;                // 08
    HashEntry_14270c220* next;  // 10
};

// src: reasoned name
struct HashTable_14270c220
{
    int unk00;
    uint32_t count;             // 04
    uint32_t limit;             // 08
    uint32_t unk0C;             // 0C
    void* end;                  // 10
    int unk18;
    HashEntry_14270c220* buckets;   // 20
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_14270cbd0(HashEntry_14270c220* entry, uint32_t* value);
void FUN_141b0f450(void* global, int* flag);
void FUN_141b0f2e0(void* global, void* block, bool mode);

// Releases every node of the table and frees its bucket array.
void FUN_14270c220(HashTable_14270c220* table)
{
    HashEntry_14270c220* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                FUN_14270cbd0(entry, (uint32_t*)&entry->key + 1);
                entry->next = 0;
            }
            ++entry;
        }
        entry = table->buckets;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, entry, false);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->unk0C = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->unk0C = 0;
    }
}
}   // namespace f4m_14270c220

// @f4 0x14270c310
namespace f4m_14270c310 {
void FUN_141b41e60(char*);
extern char DAT_14307b6f0[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_14270c310(char* arg0)
{
    FUN_141b41e60((arg0 + 0x10));
    *reinterpret_cast<char**>(arg0) = DAT_14307b6f0;
}
}   // namespace f4m_14270c310

// @f4 0x14270c340
namespace f4m_14270c340 {
void FUN_141b41e60(char*);
extern char DAT_14307b6f0[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_14270c340(char* arg0)
{
    FUN_141b41e60((arg0 + 0x10));
    *reinterpret_cast<char**>(arg0) = DAT_14307b6f0;
}
}   // namespace f4m_14270c340

// @f4 0x14270c450
namespace f4m_14270c450 {
struct MemoryManager14270c450;
extern MemoryManager14270c450 DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager14270c450* pool, int* initFlag);
void FUN_141b0f2e0(MemoryManager14270c450* pool, void* block, int flags);

struct PooledObject14270c450 {
    void* unk00;
    void* unk08;
    void* data;
    ~PooledObject14270c450() { data = 0; }
    PooledObject14270c450* ScalarDelete(unsigned int flags);
};

// src: reasoned name (scalar deleting destructor returning the block to the heap)
PooledObject14270c450* PooledObject14270c450::ScalarDelete(unsigned int flags)
{
    this->~PooledObject14270c450();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_14270c450

// @f4 0x14270c4a0
namespace f4m_14270c4a0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_96ccd348 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_96ccd348* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
extern const void* const DAT_14307b6f0[]; // BSScript::ICachedErrorMessage vtable

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_96ccd348* CachedErrorMessageImpl_96ccd348::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    vtable = DAT_14307b6f0; // inlined ICachedErrorMessage destructor
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14270c4a0

// @f4 0x14270c510
namespace f4m_14270c510 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_c7936a9e {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_c7936a9e* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
extern const void* const DAT_14307b6f0[]; // BSScript::ICachedErrorMessage vtable

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_c7936a9e* CachedErrorMessageImpl_c7936a9e::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    vtable = DAT_14307b6f0; // inlined ICachedErrorMessage destructor
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14270c510

// @f4 0x14270c580
namespace f4m_14270c580 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x57];
    unsigned char m60; // +0x60
    uint8_t pad61[0x17];
    unsigned char m78; // +0x78
};

extern int DAT_1438cce00;
extern unsigned char DAT_14307b708[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);
void* FUN_14270c150(void*);
void* FUN_14270c220(void*, int);

void* FUN_14270c580(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_14307b708;
    FUN_14270c220(&apArg1->m78, apArg2);
    FUN_141b41e60(&apArg1->m60);
    FUN_14270c150(&apArg1->m8);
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
}   // namespace f4m_14270c580

// @f4 0x14270c600
namespace f4m_14270c600 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14307b6f0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14270c600(void** self, uint32_t flags) {
    *self = DAT_14307b6f0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14270c600

// @f4 0x14270c650
namespace f4m_14270c650 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14270c650(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_14270c650(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_14270c650

// @f4 0x14270c6b0
namespace f4m_14270c6b0 {
struct BSTEventSinkBSScript_LogEvent;  // BSTEventSink<BSScript::LogEvent>

// BSTArray<BSTEventSink<BSScript::LogEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSScript_LogEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSScript_LogEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSScript_LogEvent*));
}
}   // namespace f4m_14270c6b0

// @f4 0x14270c6f0
namespace f4m_14270c6f0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14270c6f0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14270c6f0

// @f4 0x14270c780
namespace f4m_14270c780 {
struct BSTEventSinkBSScript_LogEvent;  // BSTEventSink<BSScript::LogEvent>

// BSTArray<BSTEventSink<BSScript::LogEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSScript_LogEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSScript_LogEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14270c780

// @f4 0x14270c810
namespace f4m_14270c810 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14270c810(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14270c810

// @f4 0x14270c8b0
namespace f4m_14270c8b0 {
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

    TableEntry* FUN_14270c8b0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14270c8b0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_14270c8b0

// @f4 0x14270c910
namespace f4m_14270c910 {
struct Value_14270c910
{
    uint32_t a, b, c;
};

struct Entry_14270c910
{
    uint32_t key;               // 0x00
    Value_14270c910 value;      // 0x04
    Entry_14270c910* next;      // 0x10
};

struct Table_14270c910
{
    char pad00[4];
    uint32_t capacity;          // 0x04
    char pad08[8];
    Entry_14270c910* sentinel;  // 0x10
    char pad18[8];
    Entry_14270c910* entries;   // 0x20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

static inline Entry_14270c910* Find_14270c910(Table_14270c910* table, Entry_14270c910* entries, uint32_t hash, const uint32_t* key)
{
    Entry_14270c910* result = 0;
    if (entries)
    {
        Entry_14270c910* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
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

bool FUN_14270c910(Table_14270c910* table, const uint32_t* key, Value_14270c910* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    Entry_14270c910* entry = Find_14270c910(table, table->entries, hash, key);
    bool found = entry != 0;
    if (found)
        *out = entry->value;
    return found;
}
}   // namespace f4m_14270c910

// @f4 0x14270c9b0
namespace f4m_14270c9b0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14270b440(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_14270c9b0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14270b440(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_14270c9b0

// @f4 0x14270ca30
namespace f4m_14270ca30 {
struct InternedName
{
    const char* entry;
};

struct NameSource;

extern InternedName DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void FUN_141b41d40(InternedName* name, const char* text);
InternedName& FUN_141b41ed0(InternedName* name, const InternedName& source);
void FUN_14270b5d0(NameSource* source, InternedName& name);
int FUN_142936bcc(void (*cleanup)());
void FUN_142b57d10();

struct NamedObject
{
    const void* vtable;
    NameSource* source;
    InternedName name;

    InternedName& FUN_14270ca30(InternedName& output);
};

InternedName& NamedObject::FUN_14270ca30(InternedName& output)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        FUN_142936bcc(FUN_142b57d10);
    }

    if (name.entry == DAT_1458d4170.entry)
        FUN_14270b5d0(source, name);

    return FUN_141b41ed0(&output, name);
}
}   // namespace f4m_14270ca30

// @f4 0x14270cab0
namespace f4m_14270cab0 {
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
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_14270cab0(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_14270cab0(BSFixedStringIBSTCreatorIProcedureEntry* entries)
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
}   // namespace f4m_14270cab0

// @f4 0x14270cba0
namespace f4m_14270cba0 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_14270cba0(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_14270cba0

// @f4 0x14270cbd0
namespace f4m_14270cbd0 {
// Does nothing (an empty override or callback).
void FUN_14270cbd0()
{
}
}   // namespace f4m_14270cbd0

// @f4 0x14270cbe0
namespace f4m_14270cbe0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14270cbe0Functor {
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
        Unknown14270cbe0Functor functor;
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

class UnknownEvent14270cbe0;
class Unknown14270cbe0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14270cbe0 {
public:
    virtual ~UnknownSink14270cbe0();
    virtual int ProcessEvent(const UnknownEvent14270cbe0* event, Unknown14270cbe0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14270cbe0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14270cbe0*> sinks;
    BSTArray<UnknownSink14270cbe0*> pendingRegisters;
    BSTArray<UnknownSink14270cbe0*> pendingUnregisters;
    int8_t notifying;

    void FUN_14270cbe0(const UnknownEvent14270cbe0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14270cbe0::FUN_14270cbe0(const UnknownEvent14270cbe0* event)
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
}   // namespace f4m_14270cbe0

// @f4 0x14270cf30
namespace f4m_14270cf30 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_14270cf30
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_14270cf30* next;
};

struct Table_FUN_14270cf30
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_14270cf30* entries;
};

void FUN_14270d0b0(Table_FUN_14270cf30* table, Entry_FUN_14270cf30* entries, unsigned int hash, Entry_FUN_14270cf30* source);

void FUN_14270cf30(Table_FUN_14270cf30* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_14270cf30* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_14270cf30* entries = (Entry_FUN_14270cf30*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_14270cf30), 0, false);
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
        Entry_FUN_14270cf30* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_14270d0b0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14270cf30
