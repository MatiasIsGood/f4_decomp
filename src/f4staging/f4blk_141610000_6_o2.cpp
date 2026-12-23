// src/f4staging/f4blk_141610000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1416160f0
namespace f4m_1416160f0 {
void FUN_141b41ca0(void* apThis);

void* FUN_1416160f0(void* apThis)
{
	FUN_141b41ca0(apThis);
	return apThis;
}
}   // namespace f4m_1416160f0

// @f4 0x141616120
namespace f4m_141616120 {
class BSFixedString
{
public:
    void* data;  // 0x00

    __declspec(nothrow) BSFixedString(const BSFixedString& aOther);
};

struct Self : BSFixedString
{
    float m_f8;            // 0x08
    unsigned char m_bc;    // 0x0c

    Self(const BSFixedString& aName, float aValue, unsigned char aFlag);
};

Self::Self(const BSFixedString& aName, float aValue, unsigned char aFlag)
    : BSFixedString(aName)
{
    m_bc = aFlag;
    m_f8 = aValue;
}
}   // namespace f4m_141616120

// @f4 0x141616190
namespace f4m_141616190 {
extern void* DAT_142dbea98[];
void FUN_1414a5bd0(void* apThis);

void** FUN_141616190(void** apThis)
{
	*apThis = DAT_142dbea98;
	FUN_1414a5bd0(apThis + 1);
	return apThis;
}
}   // namespace f4m_141616190

// @f4 0x1416162e0
namespace f4m_1416162e0 {
extern "C" void __fastcall FUN_141b114b0(void* arr);
extern "C" void __fastcall FUN_141b10fc0(void* base);

extern "C" void __fastcall FUN_141b41e60(void* p);

struct _1416162e0_Elem {
    uint8_t pad0[0x8];
    void* name;
};

struct _1416162e0_Arr {
    uint64_t pad0;
    _1416162e0_Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void _1416162e0_Arr::Clear() {
    _1416162e0_Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            FUN_141b41e60(&p[i].name);
        }
        FUN_141b114b0(this);
        size = 0;
    }
    FUN_141b10fc0(&size);
}
}   // namespace f4m_1416162e0

// @f4 0x141616340
namespace f4m_141616340 {
void FUN_141b114b0(void* array);
void FUN_141b10fc0(void* base);

// src: REASONED; Releases the small array storage and base.
void FUN_141616340(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        FUN_141b114b0(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x18);
}
}   // namespace f4m_141616340

// @f4 0x141616370
namespace f4m_141616370 {
struct BSTTupleFloatNiQuaternion;  // BSTTuple<float,NiQuaternion>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSTTuple<float,NiQuaternion>, BSScrapArrayAllocator>
struct BSTTupleFloatNiQuaternionArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_141616370();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleFloatNiQuaternionArrayScrap::FUN_141616370()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_141616370

// @f4 0x1416163a0
namespace f4m_1416163a0 {
struct Entry
{
    uint8_t unknown000[0x70];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void FUN_141616cf0(Entry* entry);
void FUN_141b114b0(Object* object);
void FUN_141b10fc0(uint32_t* count);

void FUN_1416163a0(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                FUN_141616cf0(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        FUN_141b114b0(object);
        object->count = 0;
    }
    FUN_141b10fc0(&object->count);
}
}   // namespace f4m_1416163a0

// @f4 0x141616400
namespace f4m_141616400 {
extern "C" void __fastcall FUN_141b114b0(void* arr);
extern "C" void __fastcall FUN_141b10fc0(void* base);

extern "C" void __fastcall FUN_141b41e60(void* p);

struct _141616400_Elem {
    uint8_t pad0[0x8];
    void* name;
};

struct _141616400_Arr {
    uint64_t pad0;
    _141616400_Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void _141616400_Arr::Clear() {
    _141616400_Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            FUN_141b41e60(&p[i].name);
        }
        FUN_141b114b0(this);
        size = 0;
    }
    FUN_141b10fc0(&size);
}
}   // namespace f4m_141616400

// @f4 0x141616460
namespace f4m_141616460 {
void FUN_141b114b0(void* array);
void FUN_141b10fc0(void* base);

// src: REASONED; Releases the small array storage and base.
void FUN_141616460(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        FUN_141b114b0(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x18);
}
}   // namespace f4m_141616460

// @f4 0x141616490
namespace f4m_141616490 {
void FUN_141b114b0(void* array);
void FUN_141b10fc0(void* base);

// src: REASONED; Releases the small array storage and base.
void FUN_141616490(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        FUN_141b114b0(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x18);
}
}   // namespace f4m_141616490

// @f4 0x1416164c0
namespace f4m_1416164c0 {
struct Entry
{
    uint8_t unknown000[0x70];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void FUN_141616cf0(Entry* entry);
void FUN_141b114b0(Object* object);
void FUN_141b10fc0(uint32_t* count);

void FUN_1416164c0(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                FUN_141616cf0(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        FUN_141b114b0(object);
        object->count = 0;
    }
    FUN_141b10fc0(&object->count);
}
}   // namespace f4m_1416164c0

// @f4 0x141616520
namespace f4m_141616520 {
void FUN_141618190(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_141616520(void* apArg1)
{
    FUN_141618190(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_141616520

// @f4 0x141616670
namespace f4m_141616670 {
struct Reference
{
    void* object;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* pool, int* state);

void FUN_141616670(Reference* reference)
{
    void* object = (void*)((uintptr_t)reference->object & 0xfffffffffffffffeULL);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(object, false);
}
}   // namespace f4m_141616670

// @f4 0x1416166b0
namespace f4m_1416166b0 {
struct Reference
{
    void* object;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* pool, int* state);

void FUN_1416166b0(Reference* reference)
{
    void* object = (void*)((uintptr_t)reference->object & 0xfffffffffffffffeULL);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(object, false);
}
}   // namespace f4m_1416166b0

// @f4 0x141616730
namespace f4m_141616730 {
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

void FUN_141619610(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_141616730(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_141619610(entry, &entry->owner);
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
}   // namespace f4m_141616730

// @f4 0x1416167f0
namespace f4m_1416167f0 {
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

void FUN_141619620(TableEntry* entry, void** value);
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
void FUN_1416167f0(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_141619620(entry, &entry->value);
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
}   // namespace f4m_1416167f0

// @f4 0x1416168c0
namespace f4m_1416168c0 {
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

void FUN_141619630(TableEntry* entry, void** value);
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
void FUN_1416168c0(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_141619630(entry, &entry->value);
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
}   // namespace f4m_1416168c0

// @f4 0x141616990
namespace f4m_141616990 {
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

void FUN_141619640(TableEntry* entry, void** value);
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
void FUN_141616990(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_141619640(entry, &entry->value);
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
}   // namespace f4m_141616990

// @f4 0x141616a60
namespace f4m_141616a60 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void FUN_141619650(Entry* entry, uint64_t* value);
void FUN_141b14580(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void FUN_141616a60(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    FUN_141619650(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace f4m_141616a60

// @f4 0x141616c70
namespace f4m_141616c70 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void FUN_141610550(RefCountedBlock* object);
void FUN_141b0f450(void*,void*);
void FUN_141b0f2e0(void*,void*,int);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void FUN_141616c70(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FUN_141610550(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, (void*)&DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_141616c70

// @f4 0x141616dd0
namespace f4m_141616dd0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
    uint8_t pad10[0x18];
    Object3* m28;
};

struct Object2
{
    uint32_t m0;
    uint32_t m4;
    uint32_t m8;
    uint32_t mc;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
    void* m10;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b41e60(void* object);
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141616990(Object2* object);

static inline void FreeMemory(void* ptr)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, 0);
}

void FUN_141616dd0(Object* object)
{
    Object3* entries = object->m28;
    Object2* table = (Object2*)((uint8_t*)object + 8);
    if (entries) {
        uint32_t count = table->m4;
        if (count) {
            uint32_t remaining = count;
            do {
                --remaining;
                if (entries->m10) {
                    void* str = entries->m8;
                    if (str) {
                        FUN_141b41e60(str);
                        FreeMemory(str);
                    }
                    entries->m10 = nullptr;
                    FUN_141b41e60(entries);
                }
                entries = (Object3*)((uint8_t*)entries + 0x18);
            } while (remaining);
        }
    } else {
        table->m4 = 0;
    }
    uint32_t value = table->m4;
    table->m8 = value;
    table->mc = value;
    FUN_141616990(table);
}
}   // namespace f4m_141616dd0

// @f4 0x141616ea0
namespace f4m_141616ea0 {
uint64_t FUN_1414a5c20(uint64_t);
uint64_t FUN_14160eef0(uint64_t, uint64_t);

extern unsigned char DAT_142dbea98[];
extern uint64_t DAT_1458d0770;

uint64_t FUN_141616ea0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142dbea98);
    const uint64_t value191 = DAT_1458d0770;
    if (!(value191 == 0)) {
        const uint64_t value311 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        if (!(value311 == 0)) {
            FUN_14160eef0(value191, arg1 + 0x8);
        }
    }
    return FUN_1414a5c20(arg1);
}
}   // namespace f4m_141616ea0

// @f4 0x141616ee0
namespace f4m_141616ee0 {
struct FixedString { const char* value; };
struct ResourceList { void* entries; uint32_t capacity; uint32_t allocator; };
struct ListState { uint32_t size; };
struct Registration
{
    void* registry;
    void* callback;
    void* context;
    void* token;
    void* owner;
};

struct RegisteredResources
{
    FixedString name;
    void* owner;
    Registration registration;
    ResourceList resources;
    ListState resourceState;
};

void FUN_141618190(ResourceList* resources, bool releaseStorage);
void FUN_141b10fc0(ListState* state);
void FUN_141b11250(ResourceList* resources);
void FUN_140cfacb0();
void FUN_140cf5b80(Registration* registration, void (*callback)(), bool remove);
void FUN_141b41e60(FixedString* name);

void FUN_141616ee0(RegisteredResources* entry)
{
    FUN_141618190(&entry->resources, true);
    FUN_141b10fc0(&entry->resourceState);
    FUN_141b11250(&entry->resources);
    FUN_140cf5b80(&entry->registration, FUN_140cfacb0, true);
    FUN_141b41e60(&entry->name);
}
}   // namespace f4m_141616ee0

// @f4 0x141616f30
namespace f4m_141616f30 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141616f30(void* object)
{
    if (object != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
}
}   // namespace f4m_141616f30

// @f4 0x141616f80
namespace f4m_141616f80 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141616f80(void* object)
{
    if (object != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
}
}   // namespace f4m_141616f80

// @f4 0x141616fd0
namespace f4m_141616fd0 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141610550(Counted* object);
void FUN_141b0f450(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* FUN_141616fd0(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_141610550(previous);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_141616fd0
