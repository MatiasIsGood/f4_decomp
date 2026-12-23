// src/f4staging/f4blk_141ad0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x141ade0b0
namespace f4m_141ade0b0 {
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

void FUN_141ae5790(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_141ade0b0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_141ae5790(entry, &entry->owner);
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
}   // namespace f4m_141ade0b0

// @f4 0x141ade170
namespace f4m_141ade170 {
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

void FUN_141ae57a0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_141ade170(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_141ae57a0(entry, &entry->owner);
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
}   // namespace f4m_141ade170

// @f4 0x141ade230
namespace f4m_141ade230 {
extern "C" {
void FUN_141ae57b0(void* entry, void* val);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141ade230(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                FUN_141ae57b0(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_141ade230

// @f4 0x141ade320
namespace f4m_141ade320 {
// addr: 0x140364e60
// src: reasoned from PC_PDB_2019 0x140364e60 (BSTScatterTableBase destructor, BSGeometry to NiPointer of BSFadeNode)

// src: reasoned from PC_PDB_2019 0x140364e60
class RefObj_140364e60
{
public:
    virtual ~RefObj_140364e60();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Entry_140364e60
{
    void* key;
    RefObj_140364e60* value;
    Entry_140364e60* pNext;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Table_140364e60
{
    unsigned int m_unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    Entry_140364e60* pTable;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void FUN_141ae57f0(Entry_140364e60* apEntry, RefObj_140364e60** apValue);
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);
void FUN_141b0f2e0(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void FUN_141ade320(Table_140364e60* apThis)
{
    if (apThis->pTable)
    {
        Entry_140364e60* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                FUN_141ae57f0(pEntry, &pEntry->value);
                RefObj_140364e60* pObj = pEntry->value;
                pEntry->pNext = 0;
                if (pObj)
                {
                    long count = _InterlockedDecrement(&pObj->m_uiRefCount);
                    if (count == 0)
                        pObj->DeleteThis();
                }
            }
            ++pEntry;
        }
        pEntry = apThis->pTable;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, pEntry, false);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
        apThis->uiLastFree = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->uiLastFree = 0;
    }
}
}   // namespace f4m_141ade320

// @f4 0x141ade400
namespace f4m_141ade400 {
struct Entry
{
    void* key;
    void* value;
    Entry* next;
};

struct TableSize
{
    uint32_t capacity;
    uint32_t freeCount;
};

struct ScatterTable
{
    uint32_t allocatorFlags;
    TableSize size;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141ae5810(void** key, void** value);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeEntries(Entry* entries)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, entries, false);
}

void FUN_141ade400(ScatterTable* table)
{
    Entry* entry = table->entries;
    const uint64_t emptySize = 0;
    if (entry)
    {
        uint32_t remaining = table->size.capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                FUN_141ae5810(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        FreeEntries(table->entries);
        memcpy(&table->size, &emptySize, sizeof(table->size));
        table->entries = 0;
    }
    else
    {
        memcpy(&table->size, &emptySize, sizeof(table->size));
    }
    table->nextFree = 0;
}
}   // namespace f4m_141ade400

// @f4 0x141ade4c0
namespace f4m_141ade4c0 {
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

void FUN_141ae5820(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_141ade4c0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_141ae5820(entry, &entry->owner);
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
}   // namespace f4m_141ade4c0

// @f4 0x141ade580
namespace f4m_141ade580 {
extern "C" {
void FUN_141ae5830(void* entry, void* val);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141ade580(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                FUN_141ae5830(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_141ade580

// @f4 0x141ade640
namespace f4m_141ade640 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct Entry_141ade640 {
    BSFixedString key;
    uint64_t unk08;
    void* ptr10;
};

extern "C" void FUN_141ae5840(Entry_141ade640* entry, uint64_t* out);

struct Map_141ade640 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[25];
    Entry_141ade640* items;

    void FUN_141ade640();
};

void Map_141ade640::FUN_141ade640() {
    Entry_141ade640* cur = items;
    if (cur != nullptr) {
        uint32_t n = count;
        if (n != 0) {
            do {
                --n;
                if (cur->ptr10 != nullptr) {
                    FUN_141ae5840(cur, &cur->unk08);
                    cur->ptr10 = nullptr;
                    cur->key.~BSFixedString();
                }
                ++cur;
            } while (n != 0);
        }
        count = 0;
        unk08 = 0;
        items = nullptr;
        unk0c = 0;
    } else {
        count = 0;
        unk08 = 0;
        unk0c = 0;
    }
}
}   // namespace f4m_141ade640

// @f4 0x141ade730
namespace f4m_141ade730 {
extern "C" int32_t DAT_1438cce00;
extern "C" int32_t DAT_1438cc980;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

struct FUN_140426bf0_Struct
{
    uint64_t unk00;
    long* refCount;
};

extern "C" void FUN_141ade730(FUN_140426bf0_Struct* self)
{
    long* refCount = self->refCount;
    if (refCount != nullptr)
    {
        if (_InterlockedDecrement(refCount) == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, refCount, false);
        }
    }
}
}   // namespace f4m_141ade730

// @f4 0x141ade7a0
namespace f4m_141ade7a0 {
extern "C" int32_t DAT_1438cce00;
extern "C" int32_t DAT_1438cc980;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

struct FUN_140426bf0_Struct
{
    uint64_t unk00;
    long* refCount;
};

extern "C" void FUN_141ade7a0(FUN_140426bf0_Struct* self)
{
    long* refCount = self->refCount;
    if (refCount != nullptr)
    {
        if (_InterlockedDecrement(refCount) == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, refCount, false);
        }
    }
}
}   // namespace f4m_141ade7a0

// @f4 0x141ade810
namespace f4m_141ade810 {
// src: reasoned name
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* manager, uint32_t* state);

// Iterates the container at +0x10, running the given hook on each element.
// src: reasoned name
extern "C" void FUN_141ad94f0(void* container, void (*hook)(void*), bool flag);
extern "C" void FUN_141ae5850(void* element);

// A reference-counted object; the count is the first word.  src: reasoned name
struct TrackedObject {
    volatile long refCount;  // +0x00
    char pad04[0x0c];
};

// The object holding an optional tracked instance.  src: reasoned name
struct TrackedHolder {
    char pad00[0x08];
    TrackedObject* tracked;  // +0x08
};

// Releases the tracked instance and destroys it when the last reference goes away.
void FUN_141ade810(TrackedHolder* self)
{
    TrackedObject* tracked = self->tracked;
    if (tracked == NULL)
        return;

    long count = _InterlockedDecrement(&tracked->refCount);
    if (count != 0)
        return;

    FUN_141ad94f0((char*)tracked + 0x10, FUN_141ae5850, true);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)DAT_1438cc980)->Deallocate(tracked, false);
}
}   // namespace f4m_141ade810

// @f4 0x141ade880
namespace f4m_141ade880 {
extern "C" int32_t DAT_1438cce00;
extern "C" int32_t DAT_1438cc980;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

struct FUN_140426bf0_Struct
{
    uint64_t unk00;
    long* refCount;
};

extern "C" void FUN_141ade880(FUN_140426bf0_Struct* self)
{
    long* refCount = self->refCount;
    if (refCount != nullptr)
    {
        if (_InterlockedDecrement(refCount) == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, refCount, false);
        }
    }
}
}   // namespace f4m_141ade880

// @f4 0x141ade910
namespace f4m_141ade910 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
    uint64_t unknown010;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void FUN_141b0f450(MemoryManager* manager, int* state);

void FUN_141ade910(Reference* reference)
{
    RefCounted* object = reference->object;
    reference->unknown010 = 0;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(object, false);
        }
    }
}
}   // namespace f4m_141ade910

// @f4 0x141ade9a0
namespace f4m_141ade9a0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Reference-counted block whose count is the first word.
struct RefCountedBlock {
    long refCount;
};

// Holder of one reference: the counted block at offset 8 and a second pointer at offset 0x10.
struct ReferenceHolder {
    uint64_t field_0;
    RefCountedBlock* block;
    void* field_10;
};

// Drops the holder's reference and clears the holder's second pointer. The block is freed when its count reaches zero.
void FUN_141ade9a0(ReferenceHolder* holder)
{
    RefCountedBlock* block = holder->block;
    holder->field_10 = nullptr;
    if (block != nullptr && _InterlockedDecrement(&block->refCount) == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, block, 0);
    }
}
}   // namespace f4m_141ade9a0

// @f4 0x141adea20
namespace f4m_141adea20 {
// Releases a reference to a shared hash map block and frees it when the last reference goes away.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

struct SharedMap_141adea20;

typedef void (*SharedMapVisitor)(void* entry, void* value);

void FUN_141ae5850(void* entry, void* value);
void FUN_141ad94f0(SharedMap_141adea20* map, SharedMapVisitor visitor, bool freeEntries);

struct SharedMap_141adea20 {
    uint64_t unk00;
};

struct SharedMapBlock_141adea20 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    SharedMap_141adea20 map;
};

struct SharedMapHandle_141adea20 {
    uint64_t unk00;
    SharedMapBlock_141adea20* block;
    uint64_t cursor;
};

void FUN_141adea20(SharedMapHandle_141adea20* handle)
{
    SharedMapBlock_141adea20* block = handle->block;
    handle->cursor = 0;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        FUN_141ad94f0(&block->map, FUN_141ae5850, true);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(block, false);
    }
}
}   // namespace f4m_141adea20

// @f4 0x141adead0
namespace f4m_141adead0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Reference-counted block whose count is the first word.
struct RefCountedBlock {
    long refCount;
};

// Holder of one reference: the counted block at offset 8 and a second pointer at offset 0x10.
struct ReferenceHolder {
    uint64_t field_0;
    RefCountedBlock* block;
    void* field_10;
};

// Drops the holder's reference and clears the holder's second pointer. The block is freed when its count reaches zero.
void FUN_141adead0(ReferenceHolder* holder)
{
    RefCountedBlock* block = holder->block;
    holder->field_10 = nullptr;
    if (block != nullptr && _InterlockedDecrement(&block->refCount) == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, block, 0);
    }
}
}   // namespace f4m_141adead0

// @f4 0x141adec40
namespace f4m_141adec40 {
// Does nothing (an empty override or callback).
void FUN_141adec40()
{
}
}   // namespace f4m_141adec40

// @f4 0x141adec50
namespace f4m_141adec50 {
// Does nothing (an empty override or callback).
void FUN_141adec50()
{
}
}   // namespace f4m_141adec50

// @f4 0x141adec60
namespace f4m_141adec60 {
// Does nothing (an empty override or callback).
void FUN_141adec60()
{
}
}   // namespace f4m_141adec60

// @f4 0x141adec70
namespace f4m_141adec70 {
// Does nothing (an empty override or callback).
void FUN_141adec70()
{
}
}   // namespace f4m_141adec70

// @f4 0x141adec80
namespace f4m_141adec80 {
// Does nothing (an empty override or callback).
void FUN_141adec80()
{
}
}   // namespace f4m_141adec80

// @f4 0x141adec90
namespace f4m_141adec90 {
// Does nothing (an empty override or callback).
void FUN_141adec90()
{
}
}   // namespace f4m_141adec90

// @f4 0x141adeca0
namespace f4m_141adeca0 {
// Does nothing (an empty override or callback).
void FUN_141adeca0()
{
}
}   // namespace f4m_141adeca0

// @f4 0x141adecb0
namespace f4m_141adecb0 {
// Does nothing (an empty override or callback).
void FUN_141adecb0()
{
}
}   // namespace f4m_141adecb0

// @f4 0x141adecc0
namespace f4m_141adecc0 {
// Does nothing (an empty override or callback).
void FUN_141adecc0()
{
}
}   // namespace f4m_141adecc0

// @f4 0x141adecd0
namespace f4m_141adecd0 {
// Does nothing (an empty override or callback).
void FUN_141adecd0()
{
}
}   // namespace f4m_141adecd0

// @f4 0x141adece0
namespace f4m_141adece0 {
// src: PC_PDB_2019 0x141adece0
class BSGameSound;
struct BSTObjectArenaScrapAlloc;

template <class Key, class Value, class Entry, class Allocator, unsigned int BlockSize, bool AllowDuplicates>
class BSTBTreePolicy
{
public:
    ~BSTBTreePolicy();
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry;
    ~BSTScrapSet();

private:
    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, false> tree;
};

// src: PC_PDB_2019 0x141adece0
template <>
BSTScrapSet<BSGameSound*>::~BSTScrapSet()
{
}
}   // namespace f4m_141adece0

// @f4 0x141adecf0
namespace f4m_141adecf0 {
// Does nothing (an empty override or callback).
void FUN_141adecf0()
{
}
}   // namespace f4m_141adecf0

// @f4 0x141aded00
namespace f4m_141aded00 {
// Stand-in for the array base; its destructor is FUN_141b10fc0.
struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class SmallAllocator_141aded00
{
public:
    void FUN_141b11be0() throw();       // frees the block

    uint32_t capacity;                  // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[0x20];
    };                                  // 0x08
};

class SmallArray_141aded00 : public SmallAllocator_141aded00
{
public:
    void FUN_141aded00();

    ~SmallArray_141aded00() throw()
    {
        void* data = (capacity & 0x80000000) ? (void*)local : heap;
        if (data)
        {
            FUN_141b11be0();
            base.size = 0;
        }
    }

    BSTArrayBase_FUN_141b10fc0 base;    // 0x28
};

void SmallArray_141aded00::FUN_141aded00()
{
    this->SmallArray_141aded00::~SmallArray_141aded00();
}
}   // namespace f4m_141aded00

// @f4 0x141aded40
namespace f4m_141aded40 {
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" void FUN_141aded40(void** self)
{
    long* ptr = reinterpret_cast<long*>(*self);
    if (ptr != nullptr) {
        if (_InterlockedDecrement(ptr) == 0) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
        }
    }
}
}   // namespace f4m_141aded40

// @f4 0x141aded90
namespace f4m_141aded90 {
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" void FUN_141aded90(void** self)
{
    long* ptr = reinterpret_cast<long*>(*self);
    if (ptr != nullptr) {
        if (_InterlockedDecrement(ptr) == 0) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
        }
    }
}
}   // namespace f4m_141aded90

// @f4 0x141adede0
namespace f4m_141adede0 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_141ae5850[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void FUN_141ad94f0(uint8_t* object, unsigned char* info, bool flag);
void FUN_141b0f450(MemoryManager* pool, int* state);
void FUN_141b0f2e0(MemoryManager* pool, void* object, int flags);

void FUN_141adede0(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    FUN_141ad94f0(&object->unknown010, DAT_141ae5850, true);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_141adede0

// @f4 0x141adee60
namespace f4m_141adee60 {
struct SharedBuffer
{
    volatile long references;
};

struct BufferHandle
{
    SharedBuffer* buffer;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

void FUN_141adee60(BufferHandle* handle)
{
    SharedBuffer* buffer = handle->buffer;
    if (buffer && !_InterlockedDecrement(&buffer->references)) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, buffer, false);
    }
}
}   // namespace f4m_141adee60

// @f4 0x141adef30
namespace f4m_141adef30 {
extern "C" void* DAT_142e09308;
extern "C" void* DAT_142c17508;
extern "C" void FUN_141b159c0(void* self);

struct BSAudioManagerThread_141adef30 {
    void* vtable;
    uint8_t unk08[0x48];
    void* handle50;
    void* handle58;
    uint8_t unk60;
};

extern "C" void FUN_141adef30(BSAudioManagerThread_141adef30* self)
{
    self->unk60 = 1;
    self->vtable = &DAT_142e09308;
    reinterpret_cast<void(__stdcall*)(void*)>(DAT_142c17508)(self->handle58);
    reinterpret_cast<void(__stdcall*)(void*)>(DAT_142c17508)(self->handle50);
    FUN_141b159c0(self);
}
}   // namespace f4m_141adef30

// @f4 0x141adef80
namespace f4m_141adef80 {
struct SmallArrayAllocator_141adef80
{
    uint32_t capacity;          // 0x00: high bit set = items stored inline
    uint32_t pad04;
    union
    {
        void* heap;             // 0x08
        char local[0x18];
    } storage;

    void* Data() { return (capacity & 0x80000000) ? (void*)storage.local : storage.heap; }
};

struct SmallArray_141adef80
{
    SmallArrayAllocator_141adef80 allocator;   // 0x00
    BSTArrayBase base;                         // 0x20
};

void FUN_141b11be0(SmallArrayAllocator_141adef80* allocator);   // small-array allocator Deallocate
void FUN_141b10fc0(BSTArrayBase* base);                         // BSTArrayBase destructor (BSTArray.h)

struct Owner_141adef80
{
    ~Owner_141adef80();

    char pad00[0x30];
    SmallArray_141adef80 items;   // 0x30
};

// Destroys the small array: frees its storage when it has any, then runs the base destructor.
Owner_141adef80::~Owner_141adef80()
{
    SmallArray_141adef80* array = &items;
    if (array->allocator.Data())
    {
        FUN_141b11be0(&array->allocator);
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
}
}   // namespace f4m_141adef80

// @f4 0x141adefd0
namespace f4m_141adefd0 {
struct Counted {
    virtual void Dtor0();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder_FUN_141adefd0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    Counted* object;
};

void FUN_141ba5830(Counted** slot);

void FUN_141adefd0(Holder_FUN_141adefd0* self)
{
    if (self->object) {
        Counted* held = self->object;
        _InterlockedIncrement((long*)&held->refCount);
        FUN_141ba5830(&held);
        Counted* tmp = held;
        if (tmp) {
            if (_InterlockedDecrement((long*)&tmp->refCount) == 0)
                tmp->DeleteThis();
        }
        Counted* old = self->object;
        if (old) {
            self->object = 0;
            uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
            if (remaining == 0)
                old->DeleteThis();
        }
    }
    Counted* last = self->object;
    if (last) {
        uint32_t remaining = _InterlockedDecrement((long*)&last->refCount);
        if (remaining == 0)
            last->DeleteThis();
    }
}
}   // namespace f4m_141adefd0
