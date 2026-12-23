// src/f4staging/f4blk_140d10000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <cstdint>

// @f4 0x140d17020
namespace f4m_140d17020 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140d185e0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140d16e60(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140d17020(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140d16e60(table, table->entries, keyHash, key, value, extra)) {
        FUN_140d185e0(table);
    }
}
}   // namespace f4m_140d17020

// @f4 0x140d170b0
namespace f4m_140d170b0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140d170b0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140d170b0

// @f4 0x140d170d0
namespace f4m_140d170d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140d170d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140d170d0

// @f4 0x140d173a0
namespace f4m_140d173a0 {
struct BGSCreatedObjectManager_CreatedMagicItemData;  // BGSCreatedObjectManager::CreatedMagicItemData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator>
struct BGSCreatedObjectManager_CreatedMagicItemDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d173a0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCreatedObjectManager_CreatedMagicItemDataArray::FUN_140d173a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d173a0

// @f4 0x140d173e0
namespace f4m_140d173e0 {
extern void FUN_14006cda0(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_140d173e0(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_14006cda0(data);
                data += 0x28;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_140d173e0

// @f4 0x140d174c0
namespace f4m_140d174c0 {
extern "C" {
void FUN_140d183f0(void* entry, void* val);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_140d174c0(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                FUN_140d183f0(entries, entries + 8);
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
}   // namespace f4m_140d174c0

// @f4 0x140d17580
namespace f4m_140d17580 {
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

void FUN_140d18400(Entry* entry, Entry* source);
void FUN_141b0f450(void* heap, void* guard);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void FUN_140d17580(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    FUN_140d18400(entry, entry);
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
}   // namespace f4m_140d17580

// @f4 0x140d17730
namespace f4m_140d17730 {
uint8_t FUN_140153cc0(char*);
void FUN_140d14a80(char*, char*);
void FUN_140d14c30(char*, char*);
extern char* DAT_1458d0788;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140d17730(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (arg1 != value1) {
        if (arg1 != 0) {
            uint8_t result2 = FUN_140153cc0(arg1);
            if (result2 != 0) {
                uint8_t value3 = *reinterpret_cast<uint8_t*>((arg1 + 0x1A));
                if (value3 == 0x30) {
                    char* value4 = DAT_1458d0788;
                    FUN_140d14a80(value4, arg1);
                }
            }
        }
        *reinterpret_cast<char**>(arg0) = arg1;
        if (value1 != 0) {
            uint8_t result8 = FUN_140153cc0(value1);
            if (result8 != 0) {
                uint8_t value9 = *reinterpret_cast<uint8_t*>((value1 + 0x1A));
                if (value9 == 0x30) {
                    char* value10 = DAT_1458d0788;
                    FUN_140d14c30(value10, value1);
                }
            }
        }
    }
    return arg0;
}
}   // namespace f4m_140d17730

// @f4 0x140d178c0
namespace f4m_140d178c0 {
extern "C" void* DAT_1458cf080;
extern "C" void FUN_14010ec30(void* self, void* ptr);

extern "C" int32_t FUN_140d178c0(void* self, void** ptr)
{
    void* obj = *ptr;
    FUN_14010ec30(DAT_1458cf080, obj);
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*ReleaseFunc)(void*, int);
        ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtable[0]);
        release(obj, 1);
    }
    return 1;
}
}   // namespace f4m_140d178c0

// @f4 0x140d17930
namespace f4m_140d17930 {
extern "C" void* DAT_1458cf080;
extern "C" void FUN_14010ec30(void* self, void* ptr);

struct Cls_140d17930 {
    void* unk00;
};

extern "C" int FUN_140d17930(Cls_140d17930* self, void** slot)
{
    void* obj = *slot;
    void** saved = slot;
    FUN_14010ec30(DAT_1458cf080, obj);
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, int);
        reinterpret_cast<Fn>(vtable[0])(obj, 1);
    }
    *saved = nullptr;
    return 1;
}
}   // namespace f4m_140d17930

// @f4 0x140d17980
namespace f4m_140d17980 {
extern "C" void* DAT_1458cf080;
extern "C" void FUN_14010ec30(void* a, void* b);

struct Cls_140d17980 {
    void* vtable;
};

extern "C" int FUN_140d17980(void* a, void* b, Cls_140d17980** c)
{
    Cls_140d17980* obj = *c;
    FUN_14010ec30(DAT_1458cf080, obj);
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, int);
        reinterpret_cast<Fn>(vtbl[0])(obj, 1);
    }
    return 1;
}
}   // namespace f4m_140d17980

// @f4 0x140d179c0
namespace f4m_140d179c0 {
extern "C" void* DAT_1458cf080;
extern "C" void FUN_14010ec30(void* self);

struct Vtbl_140d179c0 {
    void (*fn00)(void* self, int flag);
};

struct Obj_140d179c0 {
    Vtbl_140d179c0* vtable;
};

extern "C" int FUN_140d179c0(void* a, Obj_140d179c0* obj)
{
    FUN_14010ec30(DAT_1458cf080);
    if (obj != nullptr) {
        Vtbl_140d179c0* vt = obj->vtable;
        vt->fn00(obj, 1);
    }
    return 1;
}
}   // namespace f4m_140d179c0

// @f4 0x140d17a10
namespace f4m_140d17a10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* FUN_140d17a10(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apObject, 0);
    }
    return apObject;
}
}   // namespace f4m_140d17a10

// @f4 0x140d17a60
namespace f4m_140d17a60 {
struct MemoryManager;

struct EventSink
{
    const void* dispatch;
    void* listener;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* object, bool aligned);

EventSink* FUN_140d17a60(EventSink* sink, uint32_t deleteFlags)
{
    sink->listener = 0;
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, sink, false);
    }
    return sink;
}
}   // namespace f4m_140d17a60

// @f4 0x140d17ab0
namespace f4m_140d17ab0 {
extern "C" bool FUN_140153cc0(void* self);
extern "C" void FUN_140d14a80(void* self, void* arg);
extern "C" void* DAT_1458d0788;

extern "C" void* FUN_140d17ab0(void* self)
{
    if (self != nullptr) {
        if (FUN_140153cc0(self)) {
            if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self) + 0x1A) == 0x30) {
                FUN_140d14a80(DAT_1458d0788, self);
            }
        }
    }
    return self;
}
}   // namespace f4m_140d17ab0

// @f4 0x140d17b00
namespace f4m_140d17b00 {
struct BGSCreatedObjectManager_CreatedMagicItemData;  // BGSCreatedObjectManager::CreatedMagicItemData

// BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator>
struct BGSCreatedObjectManager_CreatedMagicItemDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCreatedObjectManager_CreatedMagicItemDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSCreatedObjectManager::CreatedMagicItemData) */);
}
}   // namespace f4m_140d17b00

// @f4 0x140d17b40
namespace f4m_140d17b40 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140d17b40(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 32;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140d17b40

// @f4 0x140d17b90
namespace f4m_140d17b90 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140d17b90(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140d17b90

// @f4 0x140d17d20
namespace f4m_140d17d20 {
struct BGSCreatedObjectManager_CreatedMagicItemData;  // BGSCreatedObjectManager::CreatedMagicItemData

// BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator>
struct BGSCreatedObjectManager_CreatedMagicItemDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCreatedObjectManager_CreatedMagicItemDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d17d20

// @f4 0x140d17d50
namespace f4m_140d17d50 {
extern "C" void FUN_14006cda0(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_140d17d50(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_14006cda0(p);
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
}   // namespace f4m_140d17d50

// @f4 0x140d17e20
namespace f4m_140d17e20 {
// EffectItem (40 bytes)
struct EffectItem {
    // EffectItem::EffectItem  // src: modding community (Buffout 4 PDB)
    void FUN_14006cd60();

    uint8_t bytes[40];
};

// BSTArray<EffectItem, BSTArrayHeapAllocator>
struct EffectItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void EffectItemArray::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    EffectItem* item = &static_cast<EffectItem*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->FUN_14006cd60();
        }
        ++item;
    }
}
}   // namespace f4m_140d17e20

// @f4 0x140d17eb0
namespace f4m_140d17eb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140d17eb0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140d17eb0

// @f4 0x140d17ef0
namespace f4m_140d17ef0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140d17ef0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140d17ef0

// @f4 0x140d17f60
namespace f4m_140d17f60 {
// EffectItem (40 bytes)
struct EffectItem {
    // EffectItem::~EffectItem  // src: modding community (Buffout 4 PDB)
    void FUN_14006cda0();

    uint8_t bytes[40];
};

// BSTArray<EffectItem, BSTArrayHeapAllocator>
struct EffectItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void EffectItemArray::DestructItems(uint32_t start, uint32_t count)
{
    EffectItem* item = &static_cast<EffectItem*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_14006cda0();
        ++item;
    }
}
}   // namespace f4m_140d17f60
