// src/f4staging/f4blk_140c00000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include "MemoryManager.h"

// @f4 0x140c08030
namespace f4m_140c08030 {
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

void FUN_140c09ff0(TableEntry* entry, void** value);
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
void FUN_140c08030(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_140c09ff0(entry, &entry->value);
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
}   // namespace f4m_140c08030

// @f4 0x140c08100
namespace f4m_140c08100 {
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

void FUN_140c0a000(TableEntry* entry, void** value);
void FUN_141b427e0(TableEntry* entry);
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
void FUN_140c08100(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_140c0a000(entry, &entry->value);
                entry->next = NULL;
                FUN_141b427e0(entry);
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
}   // namespace f4m_140c08100

// @f4 0x140c081d0
namespace f4m_140c081d0 {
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

void FUN_140c0a010(TableEntry* entry, void** value);
void FUN_141b427e0(TableEntry* entry);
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
void FUN_140c081d0(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_140c0a010(entry, &entry->value);
                entry->next = NULL;
                FUN_141b427e0(entry);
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
}   // namespace f4m_140c081d0

// @f4 0x140c082a0
namespace f4m_140c082a0 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void FUN_140c0a020(Entry* entry, Entry* source);
void FUN_141b0f450(void* heap, void* guard);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void FUN_140c082a0(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    FUN_140c0a020(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_140c082a0

// @f4 0x140c086f0
namespace f4m_140c086f0 {
void FUN_140c082a0(char*);
void FUN_141b111f0(char*);
void FUN_141b10fc0(char*);
void FUN_141b11250(char*);
void FUN_140c07c40(char*);
void FUN_140c07a00(char*);
void FUN_140c05420(char*);
extern char DAT_142c87ab0[];
extern char DAT_142d2a038[];
extern char DAT_142d2a188[];
extern char DAT_142d2a1a0[];
extern char DAT_142d2a1b8[];
extern char DAT_142d2a1d0[];
extern char DAT_142d2a1e8[];
extern char DAT_142d2a200[];
extern char DAT_142d2a218[];
extern char DAT_142d2a230[];
extern char DAT_142d2a248[];
extern void* DAT_142c17318;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c086f0(char* arg0)
{
    FUN_140c082a0((arg0 + 0x170));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x150));
    if (value2 != 0) {
        FUN_141b111f0((arg0 + 0x150));
        *reinterpret_cast<uint32_t*>((arg0 + 0x160)) = 0;
    }
    FUN_141b10fc0((arg0 + 0x160));
    FUN_141b11250((arg0 + 0x150));
    FUN_140c07c40((arg0 + 0x128));
    FUN_140c07a00((arg0 + 0xF8));
    *reinterpret_cast<char**>((arg0 + 0xE0)) = DAT_142d2a248;
    *reinterpret_cast<char**>((arg0 + 0xD8)) = DAT_142d2a230;
    *reinterpret_cast<char**>((arg0 + 0xD0)) = DAT_142d2a218;
    *reinterpret_cast<char**>((arg0 + 0xC8)) = DAT_142d2a200;
    *reinterpret_cast<char**>((arg0 + 0xC0)) = DAT_142d2a1e8;
    *reinterpret_cast<char**>((arg0 + 0xB8)) = DAT_142d2a1d0;
    *reinterpret_cast<char**>((arg0 + 0xB0)) = DAT_142d2a1b8;
    *reinterpret_cast<char**>((arg0 + 0xA8)) = DAT_142d2a1a0;
    *reinterpret_cast<char**>((arg0 + 0xA0)) = DAT_142d2a188;
    *reinterpret_cast<char**>((arg0 + 0x98)) = DAT_142c87ab0;
    *reinterpret_cast<char**>(arg0) = DAT_142d2a038;
    reinterpret_cast<void (*)(char*)>(DAT_142c17318)((arg0 + 0x60));
    FUN_140c05420((arg0 + 0x8));
}
}   // namespace f4m_140c086f0

// @f4 0x140c08810
namespace f4m_140c08810 {
extern "C" void FUN_140c08030(void* self);
extern "C" void FUN_140c05420(void* self);
extern "C" void* DAT_142d2a260;
extern "C" void* DAT_142d2a038;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* section);

extern "C" void FUN_140c08810(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_140c08030(p + 0xB0);
    *reinterpret_cast<void**>(p + 0x98) = &DAT_142d2a260;
    *reinterpret_cast<void**>(p) = &DAT_142d2a038;
    DeleteCriticalSection(p + 0x60);
    FUN_140c05420(p + 8);
}
}   // namespace f4m_140c08810

// @f4 0x140c08860
namespace f4m_140c08860 {
void FUN_140c07e80(char*);
void FUN_141b111f0(char*);
void FUN_141b10fc0(char*);
void FUN_141b11250(char*);
void FUN_14037c3f0(char*);
void FUN_140c07d00(char*);
void FUN_140c05420(char*);
extern char DAT_142d2a038[];
extern char DAT_142d2a1a0[];
extern char DAT_142d2a278[];
extern char DAT_142d2a290[];
extern char DAT_142d2a2a8[];
extern char DAT_142d2a2c0[];
extern char DAT_142d2a2d8[];
extern char DAT_142d2a2f0[];
extern char DAT_142d2a308[];
extern char DAT_142d2a320[];
extern char DAT_142d2a338[];
extern void* DAT_142c17318;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c08860(char* arg0)
{
    FUN_140c07e80((arg0 + 0x1B8));
    FUN_140c07e80((arg0 + 0x188));
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x168));
    if (value3 != 0) {
        FUN_141b111f0((arg0 + 0x168));
        *reinterpret_cast<uint32_t*>((arg0 + 0x178)) = 0;
    }
    FUN_141b10fc0((arg0 + 0x178));
    FUN_141b11250((arg0 + 0x168));
    char* value8 = *reinterpret_cast<char**>((arg0 + 0x150));
    if (value8 != 0) {
        FUN_141b111f0((arg0 + 0x150));
        *reinterpret_cast<uint32_t*>((arg0 + 0x160)) = 0;
    }
    FUN_141b10fc0((arg0 + 0x160));
    FUN_141b11250((arg0 + 0x150));
    FUN_14037c3f0((arg0 + 0x128));
    FUN_140c07d00((arg0 + 0xF8));
    *reinterpret_cast<char**>((arg0 + 0xE0)) = DAT_142d2a1a0;
    *reinterpret_cast<char**>((arg0 + 0xD8)) = DAT_142d2a338;
    *reinterpret_cast<char**>((arg0 + 0xD0)) = DAT_142d2a320;
    *reinterpret_cast<char**>((arg0 + 0xC8)) = DAT_142d2a308;
    *reinterpret_cast<char**>((arg0 + 0xC0)) = DAT_142d2a2f0;
    *reinterpret_cast<char**>((arg0 + 0xB8)) = DAT_142d2a2d8;
    *reinterpret_cast<char**>((arg0 + 0xB0)) = DAT_142d2a2c0;
    *reinterpret_cast<char**>((arg0 + 0xA8)) = DAT_142d2a2a8;
    *reinterpret_cast<char**>((arg0 + 0xA0)) = DAT_142d2a290;
    *reinterpret_cast<char**>((arg0 + 0x98)) = DAT_142d2a278;
    *reinterpret_cast<char**>(arg0) = DAT_142d2a038;
    reinterpret_cast<void (*)(char*)>(DAT_142c17318)((arg0 + 0x60));
    FUN_140c05420((arg0 + 0x8));
}
}   // namespace f4m_140c08860

// @f4 0x140c089c0
namespace f4m_140c089c0 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct HeapArray_140c089c0 : BSTArrayHeapAllocator
{
    BSTArrayBase base;                 

    void Destroy()
    {
        if (data) {
            Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(this);
    }
};

struct Owner_140c089c0
{
    void* vtable;                          
    uint8_t unk08[0x58];                   
    CRITICAL_SECTION criticalSection;      
    uint8_t unk88[0x10];                   
    void* eventSinkVtable;                 
    uint8_t unkA0[8];                      
    HeapArray_140c089c0 firstArray;        
    HeapArray_140c089c0 secondArray;       
};

void FUN_140c05420(void* subObject);

extern void* DAT_142d2a1d0[];
extern void* DAT_142d2a038[];
extern void (*DAT_142c17318)(CRITICAL_SECTION*);

void FUN_140c089c0(Owner_140c089c0* obj)
{
    obj->secondArray.Destroy();
    obj->firstArray.Destroy();
    obj->eventSinkVtable = DAT_142d2a1d0;
    obj->vtable = DAT_142d2a038;
    DAT_142c17318(&obj->criticalSection);
    FUN_140c05420(&obj->unk08);
}
}   // namespace f4m_140c089c0

// @f4 0x140c08a80
namespace f4m_140c08a80 {
void FUN_140c05420(char*);
extern char DAT_142c87ab0[];
extern char DAT_142d13bc8[];
extern char DAT_142d2a038[];
extern char DAT_142d2a188[];
extern char DAT_142d2a1a0[];
extern char DAT_142d2a1b8[];
extern char DAT_142d2a218[];
extern char DAT_142d2a248[];
extern char DAT_142d2a290[];
extern char DAT_142d2a2d8[];
extern char DAT_142d2a350[];
extern char DAT_142d2a368[];
extern char DAT_142d2a380[];
extern char DAT_142d2a398[];
extern void* DAT_142c17318;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c08a80(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x98)) = DAT_142d2a248;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x90)) = DAT_142d2a2d8;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x88)) = DAT_142d13bc8;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x80)) = DAT_142d2a218;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x78)) = DAT_142d2a290;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x70)) = DAT_142d2a398;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x68)) = DAT_142d2a380;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x60)) = DAT_142d2a1b8;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x58)) = DAT_142d2a368;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x50)) = DAT_142d2a350;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x48)) = DAT_142d2a188;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x40)) = DAT_142c87ab0;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x38)) = DAT_142d2a1a0;
    *reinterpret_cast<char**>(((arg0 + 0x60) - 0x60)) = DAT_142d2a038;
    reinterpret_cast<void (*)(char*)>(DAT_142c17318)((arg0 + 0x60));
    FUN_140c05420((arg0 + 0x8));
}
}   // namespace f4m_140c08a80

// @f4 0x140c08b50
namespace f4m_140c08b50 {
void FUN_140c05420(char*);
void FUN_140c07dc0(char*);
extern char DAT_142d2a038[];
extern char DAT_142d2a2c0[];
extern char DAT_142d2a2d8[];
extern void* DAT_142c17318;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140c08b50(char* arg0)
{
    FUN_140c07dc0((arg0 + 0xC0));
    *reinterpret_cast<char**>((arg0 + 0xA0)) = DAT_142d2a2c0;
    *reinterpret_cast<char**>((arg0 + 0x98)) = DAT_142d2a2d8;
    *reinterpret_cast<char**>(arg0) = DAT_142d2a038;
    reinterpret_cast<void (*)(char*)>(DAT_142c17318)((arg0 + 0x60));
    FUN_140c05420((arg0 + 0x8));
}
}   // namespace f4m_140c08b50

// @f4 0x140c08bb0
namespace f4m_140c08bb0 {
void FUN_140c05420(char*);
extern char DAT_142d2a038[];
extern char DAT_142d2a3b0[];
extern char DAT_142d2a3c8[];
extern void* DAT_142c17318;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140c08bb0(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x40)) = DAT_142d2a3c8;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x38)) = DAT_142d2a3b0;
    *reinterpret_cast<char**>(((arg0 + 0x60) - 0x60)) = DAT_142d2a038;
    reinterpret_cast<void (*)(char*)>(DAT_142c17318)((arg0 + 0x60));
    FUN_140c05420((arg0 + 0x8));
}
}   // namespace f4m_140c08bb0

// @f4 0x140c08c00
namespace f4m_140c08c00 {
void FUN_140c05420(char*);
extern char DAT_142d2a038[];
extern char DAT_142d2a1a0[];
extern void* DAT_142c17318;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140c08c00(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x38)) = DAT_142d2a1a0;
    *reinterpret_cast<char**>(((arg0 + 0x60) - 0x60)) = DAT_142d2a038;
    reinterpret_cast<void (*)(char*)>(DAT_142c17318)((arg0 + 0x60));
    FUN_140c05420((arg0 + 0x8));
}
}   // namespace f4m_140c08c00

// @f4 0x140c08c40
namespace f4m_140c08c40 {
void FUN_140c05420(char*);
void FUN_140c07b80(char*);
void FUN_140c07f50(char*);
extern char DAT_142c87ab0[];
extern char DAT_142d13bc8[];
extern char DAT_142d1d490[];
extern char DAT_142d2a038[];
extern char DAT_142d2a1a0[];
extern char DAT_142d2a218[];
extern char DAT_142d2a3e0[];
extern void* DAT_142c17318;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140c08c40(char* arg0)
{
    FUN_140c07f50((arg0 + 0x110));
    FUN_140c07b80((arg0 + 0xE0));
    *reinterpret_cast<char**>((arg0 + 0xC0)) = DAT_142d2a218;
    *reinterpret_cast<char**>((arg0 + 0xB8)) = DAT_142d2a3e0;
    *reinterpret_cast<char**>((arg0 + 0xB0)) = DAT_142d1d490;
    *reinterpret_cast<char**>((arg0 + 0xA8)) = DAT_142d13bc8;
    *reinterpret_cast<char**>((arg0 + 0xA0)) = DAT_142c87ab0;
    *reinterpret_cast<char**>((arg0 + 0x98)) = DAT_142d2a1a0;
    *reinterpret_cast<char**>(arg0) = DAT_142d2a038;
    reinterpret_cast<void (*)(char*)>(DAT_142c17318)((arg0 + 0x60));
    FUN_140c05420((arg0 + 0x8));
}
}   // namespace f4m_140c08c40

// @f4 0x140c08ce0
namespace f4m_140c08ce0 {
void FUN_140c05420(char*);
extern char DAT_142c87ab0[];
extern char DAT_142cb9d28[];
extern char DAT_142d11408[];
extern char DAT_142d28e30[];
extern char DAT_142d2a038[];
extern char DAT_142d2a3f8[];
extern char DAT_142d2a410[];
extern char DAT_142d2a428[];
extern void* DAT_142c17318;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140c08ce0(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x68)) = DAT_142d28e30;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x60)) = DAT_142d11408;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x58)) = DAT_142d2a428;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x50)) = DAT_142c87ab0;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x48)) = DAT_142cb9d28;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x40)) = DAT_142d2a410;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x38)) = DAT_142d2a3f8;
    *reinterpret_cast<char**>(((arg0 + 0x60) - 0x60)) = DAT_142d2a038;
    reinterpret_cast<void (*)(char*)>(DAT_142c17318)((arg0 + 0x60));
    FUN_140c05420((arg0 + 0x8));
}
}   // namespace f4m_140c08ce0

// @f4 0x140c08d60
namespace f4m_140c08d60 {
void FUN_140c05420(char*);
void FUN_140c07ac0(char*);
void FUN_140c08100(char*);
void FUN_140c081d0(char*);
extern char DAT_142d2a038[];
extern char DAT_142d2a1a0[];
extern char DAT_142d2a440[];
extern void* DAT_142c17318;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140c08d60(char* arg0)
{
    FUN_140c081d0((arg0 + 0x118));
    FUN_140c08100((arg0 + 0xE8));
    FUN_140c07ac0((arg0 + 0xB8));
    *reinterpret_cast<char**>((arg0 + 0xA0)) = DAT_142d2a440;
    *reinterpret_cast<char**>((arg0 + 0x98)) = DAT_142d2a1a0;
    *reinterpret_cast<char**>(arg0) = DAT_142d2a038;
    reinterpret_cast<void (*)(char*)>(DAT_142c17318)((arg0 + 0x60));
    FUN_140c05420((arg0 + 0x8));
}
}   // namespace f4m_140c08d60

// @f4 0x140c08dd0
namespace f4m_140c08dd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UActorValueChangedEvent@ActorValueEvents@@@@)
template <>
class BSTEventSink<ActorValueEvents::ActorValueChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ActorValueEvents::ActorValueChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ActorValueEvents::ActorValueChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<ActorValueEvents::ActorValueChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c08dd0

// @f4 0x140c08e20
namespace f4m_140c08e20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BGSActorCellEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSActorCellEvent@@@@)
template <>
class BSTEventSink<BGSActorCellEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSActorCellEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSActorCellEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BGSActorCellEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c08e20

// @f4 0x140c08e70
namespace f4m_140c08e70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace FavoriteMgr_Events {
    struct ComponentFavoriteEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UComponentFavoriteEvent@FavoriteMgr_Events@@@@)
template <>
class BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>* object, unsigned int flags)
{
    object->BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c08e70

// @f4 0x140c08ec0
namespace f4m_140c08ec0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ActorEquipManagerEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ActorEquipManagerEvent@@@@)
template <>
class BSTEventSink<ActorEquipManagerEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ActorEquipManagerEvent::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ActorEquipManagerEvent::Event>* object, unsigned int flags)
{
    object->BSTEventSink<ActorEquipManagerEvent::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c08ec0

// @f4 0x140c08f10
namespace f4m_140c08f10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ActorItemEquipped {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ActorItemEquipped@@@@)
template <>
class BSTEventSink<ActorItemEquipped::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ActorItemEquipped::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ActorItemEquipped::Event>* object, unsigned int flags)
{
    object->BSTEventSink<ActorItemEquipped::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c08f10

// @f4 0x140c08f60
namespace f4m_140c08f60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BGSInventoryItemEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@BGSInventoryItemEvent@@@@)
template <>
class BSTEventSink<BGSInventoryItemEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSInventoryItemEvent::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSInventoryItemEvent::Event>* object, unsigned int flags)
{
    object->BSTEventSink<BGSInventoryItemEvent::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c08f60

// @f4 0x140c08fb0
namespace f4m_140c08fb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace CustomMarkerUpdate {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@CustomMarkerUpdate@@@@)
template <>
class BSTEventSink<CustomMarkerUpdate::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<CustomMarkerUpdate::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<CustomMarkerUpdate::Event>* object, unsigned int flags)
{
    object->BSTEventSink<CustomMarkerUpdate::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c08fb0
