// src/f4staging/f4blk_141340000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141347060
namespace f4m_141347060 {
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

void* FUN_141347060(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141347060

// @f4 0x1413470b0
namespace f4m_1413470b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1413470b0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413470b0

// @f4 0x141347110
namespace f4m_141347110 {
struct FUN_141347110_Object {
    uint8_t base[0x10];
    void* data;
};

void FUN_141b0f450(void* pool, void* flag);
void FUN_141b0f2e0(void* pool, void* block, int alignment);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Scalar deleting destructor: clears the data pointer and releases the object on request.
FUN_141347110_Object* FUN_141347110(FUN_141347110_Object* object, uint32_t flags)
{
    object->data = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141347110

// @f4 0x141347160
namespace f4m_141347160 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_141347160(void* apArg1, int apArg2)
{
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
}   // namespace f4m_141347160

// @f4 0x1413471c0
namespace f4m_1413471c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1413422f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1413471c0(void* apArg1, int apArg2)
{
    FUN_1413422f0(apArg1, apArg2);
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
}   // namespace f4m_1413471c0

// @f4 0x141347230
namespace f4m_141347230 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

extern uint32_t FUN_141b10d80(void* pBase, void* pFunctor, uint32_t uiAlloc, uint32_t uiElemSize);
extern void FUN_141b41d70(void* pDst, const void* pSrc);

struct BSTArrayAllocatorFunctor_141347230 {
    void* vftable;
    void* m_pArray;
};

struct Elem_141347230 {
    uint64_t m_o0;
    uint64_t m_o8;
};

struct Array_141347230 {
    void* m_o0;
    uint32_t m_o8;
    uint8_t m_oC[0x4];
    uint8_t m_o10[0x8];
};

uint32_t FUN_141347230(Array_141347230* pThis, const Elem_141347230* pSrc) {
    BSTArrayAllocatorFunctor_141347230 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_pArray = pThis;

    uint32_t idx = FUN_141b10d80(&pThis->m_o10, &functor, pThis->m_o8, 0x10);
    functor.vftable = &DAT_142c496c8;

    if (idx != 0xFFFFFFFFu) {
        Elem_141347230* pElem = reinterpret_cast<Elem_141347230*>(
            reinterpret_cast<uint8_t*>(pThis->m_o0) + (static_cast<size_t>(idx) << 4));
        if (pElem != nullptr) {
            FUN_141b41d70(pElem, pSrc);
            pElem->m_o8 = pSrc->m_o8;
        }
    }

    return idx;
}
}   // namespace f4m_141347230

// @f4 0x1413472d0
namespace f4m_1413472d0 {
struct BSTTupleBSFixedStringUInt64;  // BSTTuple<BSFixedString,unsigned___int64>

// BSTArray<BSTTuple<BSFixedString,unsigned___int64>, BSTArrayHeapAllocator>
struct BSTTupleBSFixedStringUInt64Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSFixedStringUInt64Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BSFixedString,unsigned___int64>) */);
}
}   // namespace f4m_1413472d0

// @f4 0x141347310
namespace f4m_141347310 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141347310(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141347310

// @f4 0x141347360
namespace f4m_141347360 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141347360(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141347360

// @f4 0x1413473b0
namespace f4m_1413473b0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1413473b0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1413473b0

// @f4 0x1413474e0
namespace f4m_1413474e0 {
extern "C" void* FUN_1426ec110(void* self);
extern "C" void* DAT_14671e578;

extern "C" void FUN_1413474e0(void* self, void* arg)
{
    void* global = DAT_14671e578;
    void* obj = *reinterpret_cast<void**>(global);
    void* result = FUN_1426ec110(self);
    void* target = DAT_14671e578;
    void* fn = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x78);
    reinterpret_cast<void(*)(void*, void*, void*)>(fn)(target, result, arg);
}
}   // namespace f4m_1413474e0

// @f4 0x141347520
namespace f4m_141347520 {
// src: PC_PDB_2019 0x141347520

extern "C" {
extern char DAT_145adcf60[];
void FUN_141b10d00(BSTArrayBase* p);
void FUN_141b10fc0(BSTArrayBase* p);
void FUN_141b114b0(void* p);
void FUN_141b41ed0(void* dst, const void* src);
void FUN_1426f0960(void* p);
}

struct ScriptVariable {
    unsigned char storage[0x10];
};

struct ScrapArgs {
    void* allocator;
    ScriptVariable* data;
    uint32_t field10;
    uint32_t field14;
    BSTArrayBase count;
};

struct TypeObject {
    void** vtable;              // +0x00
    long refCount;              // +0x08
    uint32_t pad;               // +0x0c
    char name[0x08];            // +0x10
};

struct QueryInterface {
    virtual void Reserved() = 0;
    virtual bool Query(void* a, void** b, void* c, void* d, void* e) = 0;
};

struct Translator {
    void* vtable;               // +0x00
    QueryInterface* iface;      // +0x08
    uint8_t done;               // +0x10
    unsigned char pad0[7];      // +0x11
    void* field18;              // +0x18
    unsigned char pad20[0x08];  // +0x20
    char destString1[0x08];     // +0x28
    char destString2[0x08];     // +0x30
    uint32_t field38;           // +0x38
};

void FUN_141347520(Translator* self)
{
    if (self->done)
        return;
    if (!self->iface)
        return;
    self->done = 1;

    uint32_t ecallType;
    TypeObject* pobjType = nullptr;
    ScrapArgs akArgs;
    akArgs.allocator = nullptr;
    akArgs.data = nullptr;
    akArgs.field10 = 0;
    FUN_141b10d00(&akArgs.count);

    bool ok = self->iface->Query(&ecallType, (void**)&pobjType, &self->field38, &self->field18, &akArgs);
    if (ok) {
        FUN_141b41ed0(&self->destString1, &pobjType->name);
        FUN_141b41ed0(&self->destString2, &DAT_145adcf60);
    }

    ScriptVariable* p = akArgs.data;
    if (p) {
        uint32_t n = akArgs.count.size;
        if (n) {
            ScriptVariable* q = p;
            size_t i = n;
            do {
                FUN_1426f0960(q);
                ++q;
            } while (--i);
        }
        FUN_141b114b0(&akArgs);
        akArgs.count.size = 0;
    }
    FUN_141b10fc0(&akArgs.count);

    TypeObject* obj = pobjType;
    if (obj) {
        if (_InterlockedDecrement(&obj->refCount) == 0)
            ((void (*)(TypeObject*, int))obj->vtable[0])(obj, 1);
    }
}
}   // namespace f4m_141347520

// @f4 0x141347630
namespace f4m_141347630 {
extern "C" void FUN_141b41e60(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_141347630(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_141b41e60(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_141347630

// @f4 0x1413476c0
namespace f4m_1413476c0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_1413476c0(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1413476c0

// @f4 0x1413477b0
namespace f4m_1413477b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1413477b0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1413477b0

// @f4 0x1413477f0
namespace f4m_1413477f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1413477f0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1413477f0

// @f4 0x141347830
namespace f4m_141347830 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141347830(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141347830

// @f4 0x1413478c0
namespace f4m_1413478c0 {
void FUN_141b41e60(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void FUN_1413478c0(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_141b41e60(entry);
        ++entry;
    }
}
}   // namespace f4m_1413478c0

// @f4 0x1413479d0
namespace f4m_1413479d0 {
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

    TableEntry* FUN_1413479d0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1413479d0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_1413479d0

// @f4 0x141347a30
namespace f4m_141347a30 {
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

    TableEntry* FUN_141347a30(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141347a30(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_141347a30

// @f4 0x141347a90
namespace f4m_141347a90 {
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

    TableEntry* FUN_141347a90(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141347a90(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_141347a90

// @f4 0x141347af0
namespace f4m_141347af0 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_141347af0
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_141347af0* next;
};

struct HashMap_141347af0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_141347af0* sentinel;
    uint64_t unk18;
    HashMapEntry_141347af0* entries;
};

bool FUN_141347af0(const HashMap_141347af0* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_141347af0* found = 0;
    if (a_map->entries) {
        const HashMapEntry_141347af0* entry = &a_map->entries[hash & (a_map->capacity - 1)];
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
}   // namespace f4m_141347af0

// @f4 0x141347b80
namespace f4m_141347b80 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_141347b80
{
    uint64_t key;
    uint64_t value;
    HashEntry_141347b80* next;
};

struct HashMap_141347b80
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_141347b80* sentinel;
    uint64_t unk18;
    HashEntry_141347b80* entries;
};

bool FUN_141347b80(HashMap_141347b80* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_141347b80* found = nullptr;
    if (map->entries) {
        HashEntry_141347b80* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_141347b80

// @f4 0x141347c20
namespace f4m_141347c20 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_141347c20
{
    uint64_t key;
    uint64_t value;
    HashEntry_141347c20* next;
};

struct HashMap_141347c20
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_141347c20* sentinel;
    uint64_t unk18;
    HashEntry_141347c20* entries;
};

bool FUN_141347c20(HashMap_141347c20* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_141347c20* found = nullptr;
    if (map->entries) {
        HashEntry_141347c20* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_141347c20

// @f4 0x141347cc0
namespace f4m_141347cc0 {
void FUN_141347520(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_141347cc0(char* p0)
{
    FUN_141347520(p0);
    return (p0 + 0x38);
}
}   // namespace f4m_141347cc0

// @f4 0x141347ce0
namespace f4m_141347ce0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* FUN_141347ce0(UnkObject* self) {
    return &self->unk28;
}
}   // namespace f4m_141347ce0

// @f4 0x141347cf0
namespace f4m_141347cf0 {
uint64_t FUN_141b1a1a0();

extern uint64_t DAT_145b5b6b0;

uint64_t FUN_141347cf0(uint64_t arg1)
{
    const uint64_t callResult91 = FUN_141b1a1a0();
    const uint64_t value161 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value261 = DAT_145b5b6b0;
    return (((callResult91 - value161) * 0xf4240) / value261);
}
}   // namespace f4m_141347cf0

// @f4 0x141347d30
namespace f4m_141347d30 {
// BSTScatterTableEntry<uint, BSLog*>: one slot of the hash table.
struct UintBSLogEntry {
    uint32_t key;
    void* value;
    UintBSLogEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSLog*: the counts of a hash table.
struct UintBSLogEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSLogEntry* GetNewEntry(UintBSLogEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSLogEntry* UintBSLogEntryKernel::GetNewEntry(UintBSLogEntry* entries)
{
    UintBSLogEntry* entry = nullptr;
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
}   // namespace f4m_141347d30

// @f4 0x141347d90
namespace f4m_141347d90 {
// BSTScatterTableEntry<BSFixedString, BSLog*>: one slot of the hash table.
struct BSFixedStringBSLogEntry {
    void* key;
    void* value;
    BSFixedStringBSLogEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSLog*: the counts of a hash table.
struct BSFixedStringBSLogEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSLogEntry* GetNewEntry(BSFixedStringBSLogEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSLogEntry* BSFixedStringBSLogEntryKernel::GetNewEntry(BSFixedStringBSLogEntry* entries)
{
    BSFixedStringBSLogEntry* entry = nullptr;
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
}   // namespace f4m_141347d90

// @f4 0x141347df0
namespace f4m_141347df0 {
// BSTScatterTableEntry<unsigned___int64, BSLog*>: one slot of the hash table.
struct UInt64BSLogEntry {
    uint64_t key;
    void* value;
    UInt64BSLogEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSLog*: the counts of a hash table.
struct UInt64BSLogEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64BSLogEntry* GetNewEntry(UInt64BSLogEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64BSLogEntry* UInt64BSLogEntryKernel::GetNewEntry(UInt64BSLogEntry* entries)
{
    UInt64BSLogEntry* entry = nullptr;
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
}   // namespace f4m_141347df0

// @f4 0x141347eb0
namespace f4m_141347eb0 {
void FUN_141347520(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_141347eb0(char* p0)
{
    FUN_141347520(p0);
    return (p0 + 0x28);
}
}   // namespace f4m_141347eb0

// @f4 0x141347ed0
namespace f4m_141347ed0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_141347ed0(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_141347ed0

// @f4 0x141347ee0
namespace f4m_141347ee0 {
extern "C" {
    void FUN_141347520(void* param1);
    void FUN_1426f0fb0(void* param1, void* param2);
}

void FUN_141347ee0(void* param_rcx, void* param_rdx) {
    void* param_rbx = param_rcx;
    void* param_rdi = param_rdx;

    FUN_141347520(param_rbx);

    void* arg_rdx = (uint8_t*)param_rbx + 0x18;
    void* arg_rcx = param_rdi;

    FUN_1426f0fb0(arg_rcx, arg_rdx);
}
}   // namespace f4m_141347ee0

// @f4 0x141347f10
namespace f4m_141347f10 {
struct Obj {
    char m_pad_0[0x8];
    char m_arr[1];
};

extern "C" void FUN_1426f0fb0(unsigned __int64, void*);
void FUN_141347f10(Obj* self, unsigned __int64 a) { FUN_1426f0fb0(a, self->m_arr); }
}   // namespace f4m_141347f10

// @f4 0x141347f20
namespace f4m_141347f20 {
void FUN_141347520(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_141347f20(char* p0)
{
    FUN_141347520(p0);
    return (p0 + 0x30);
}
}   // namespace f4m_141347f20

// @f4 0x141347f40
namespace f4m_141347f40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* FUN_141347f40(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_141347f40

// @f4 0x141347f50
namespace f4m_141347f50 {
extern "C" uint64_t FUN_141347f50(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141347f50

// @f4 0x141347f70
namespace f4m_141347f70 {
extern "C" uint64_t FUN_141347f70(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141347f70

// @f4 0x141347f90
namespace f4m_141347f90 {
extern "C" uint64_t FUN_141347f90(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141347f90

// @f4 0x141347fb0
namespace f4m_141347fb0 {
extern "C" uint64_t FUN_141347fb0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141347fb0

// @f4 0x141347fd0
namespace f4m_141347fd0 {
extern "C" uint64_t FUN_141347fd0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141347fd0

// @f4 0x141347ff0
namespace f4m_141347ff0 {
extern "C" uint64_t FUN_141347ff0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141347ff0
