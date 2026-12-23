// src/f4staging/f4blk_1400a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1400ab100
namespace f4m_1400ab100 {
struct TreeNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TreeNode* children[9];
    uint32_t keyCount;
};

struct NodePool
{
    void* vtable;
    uint32_t freeCount;
    uint32_t usedCount;
    TreeNode* root;
    TreeNode* freeList;
};

void FUN_1400a40f0(NodePool* pool, TreeNode** slot, void* context, bool recurse);
void FUN_141b138c0(NodePool* pool, TreeNode* node);
void FUN_141b13890(NodePool* pool);

void FUN_1400ab100(NodePool* pool)
{
    TreeNode** rootSlot = &pool->root;
    TreeNode* root = *rootSlot;
    if (root) {
        uint32_t count = root->keyCount;
        if (count) {
            uint64_t context;
            TreeNode** slot = root->children;
            do {
                FUN_1400a40f0(pool, slot, &context, true);
                ++slot;
            } while (--count);
            FUN_1400a40f0(pool, slot, &context, true);
        }
        FUN_141b138c0(pool, root);
        pool->usedCount -= 8;
    }
    *rootSlot = 0;
    TreeNode* next = pool->freeList;
    while (next) {
        TreeNode* node = next;
        next = node->children[0];
        FUN_141b138c0(pool, node);
    }
    pool->freeCount = 0;
    FUN_141b13890(pool);
}
}   // namespace f4m_1400ab100

// @f4 0x1400ab2d0
namespace f4m_1400ab2d0 {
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

void FUN_1400b3790(Entry* entry, Entry* source);
void FUN_141b0f450(void* heap, void* guard);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void FUN_1400ab2d0(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    FUN_1400b3790(entry, entry);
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
}   // namespace f4m_1400ab2d0

// @f4 0x1400ab390
namespace f4m_1400ab390 {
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

void FUN_1400b37a0(Entry* entry, Entry* source);
void FUN_141b0f450(void* heap, void* guard);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void FUN_1400ab390(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    FUN_1400b37a0(entry, entry);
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
}   // namespace f4m_1400ab390

// @f4 0x1400ab450
namespace f4m_1400ab450 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_1400b37b0(uint32_t* key, uint64_t* value);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b0f450(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void FUN_1400ab450(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                FUN_1400b37b0(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace f4m_1400ab450

// @f4 0x1400ab530
namespace f4m_1400ab530 {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// One chained hash-map slot.  src: reasoned name
struct MapEntry_1400ab530
{
    BSFixedString key;              // 0x00
    uint64_t value;                 // 0x08
    uint64_t unk10;                 // 0x10
    MapEntry_1400ab530* next;       // 0x18
};

// src: reasoned name
struct HashMap_1400ab530
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_1400ab530* buckets;    // 0x20
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1400b37d0(MapEntry_1400ab530* entry, uint64_t* value);
void FUN_141b0f450(void* global, int* flag);
void FUN_141b0f2e0(void* global, void* block, bool mode);

void FUN_1400ab530(HashMap_1400ab530* map)
{
    MapEntry_1400ab530* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_1400b37d0(entry, &entry->value);
                    entry->next = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        entry = map->buckets;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, entry, false);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_1400ab530

// @f4 0x1400ab630
namespace f4m_1400ab630 {
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void FUN_141b0f2e0(void*, void*, void*);
extern "C" void FUN_141b41e60(void*);
struct Ref { volatile long refs; };
struct S { char pad0[8]; Ref* field8; void* field10; };

void FUN_1400ab630(S* self)
{
        Ref* p = self->field8;
    if (p && _InterlockedDecrement(&p->refs) == 0) {
        FUN_141b41e60((char*)p + 8);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, p, nullptr);
    }
    return FUN_141b41e60(self);
}
}   // namespace f4m_1400ab630

// @f4 0x1400ab6e0
namespace f4m_1400ab6e0 {
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void FUN_141b0f2e0(void*, void*, void*);
extern "C" void FUN_141b41e60(void*);
struct Ref { volatile long refs; };
struct S { char pad0[8]; Ref* field8; void* field10; };

void FUN_1400ab6e0(S* self)
{
        self->field10 = nullptr;
    Ref* p = self->field8;
    if (p && _InterlockedDecrement(&p->refs) == 0) {
        FUN_141b41e60((char*)p + 8);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, p, nullptr);
    }
    return FUN_141b41e60(self);
}
}   // namespace f4m_1400ab6e0

// @f4 0x1400ab870
namespace f4m_1400ab870 {
extern "C" void FUN_141b11be0(void*);
extern "C" void FUN_141b10fc0(void*);
struct S { uint32_t flags; char pad04[4]; void* field08; uint32_t field10; };
void FUN_1400ab870(S* self)
{
    void* p = (self->flags & 0x80000000) ? (void*)&self->field08 : self->field08;
    if (p) {
        FUN_141b11be0(self);
        self->field10 = 0;
    }
    return FUN_141b10fc0(&self->field10);
}
}   // namespace f4m_1400ab870

// @f4 0x1400ab8b0
namespace f4m_1400ab8b0 {
extern "C" void FUN_1400b2a20(void* self, uint32_t flags, uint32_t count);
extern "C" void FUN_141b11be0(void* self);
extern "C" void FUN_141b10fc0(void* self);

struct FUN_1400ab8b0_Struct {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x68];
    uint32_t count;
};

extern "C" void FUN_1400ab8b0(FUN_1400ab8b0_Struct* self)
{
    void* data;
    if ((self->flags & 0x80000000U) != 0) {
        data = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(self) + 8);
    } else {
        data = self->data;
    }
    if (data != nullptr) {
        FUN_1400b2a20(self, 0, self->count);
        FUN_141b11be0(self);
        self->count = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x78);
}
}   // namespace f4m_1400ab8b0

// @f4 0x1400ab900
namespace f4m_1400ab900 {
extern "C" void FUN_141b11be0(void*);
extern "C" void FUN_141b10fc0(void*);
struct S { uint32_t flags; char pad04[4]; void* field08; uint32_t field10; };
void FUN_1400ab900(S* self)
{
    void* p = (self->flags & 0x80000000) ? (void*)&self->field08 : self->field08;
    if (p) {
        FUN_141b11be0(self);
        self->field10 = 0;
    }
    return FUN_141b10fc0(&self->field10);
}
}   // namespace f4m_1400ab900

// @f4 0x1400ab960
namespace f4m_1400ab960 {
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void FUN_141b0f2e0(void*, void*, void*);
extern "C" uint32_t FUN_141b22460(void*);
struct S { void* field0; };
void FUN_1400ab960(S* self)
{
    void* p = self->field0;
    if (p && FUN_141b22460(p) == 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0f2e0(&DAT_1438cc980, p, nullptr);
    }
}
}   // namespace f4m_1400ab960

// @f4 0x1400ab9c0
namespace f4m_1400ab9c0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void FUN_1401bdc10(RefCountedBlock* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void FUN_1400ab9c0(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FUN_1401bdc10(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_1400ab9c0

// @f4 0x1400aba40
namespace f4m_1400aba40 {
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void FUN_141b0f2e0(void*, void*, void*);
extern "C" void FUN_141b41e60(void*);
struct Ref { volatile long refs; };
struct S { Ref* field0; };

void FUN_1400aba40(S* self)
{
    Ref* p = self->field0;
    if (p && _InterlockedDecrement(&p->refs) == 0) {
        FUN_141b41e60((char*)p + 8);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0f2e0(&DAT_1438cc980, p, nullptr);
    }
}
}   // namespace f4m_1400aba40

// @f4 0x1400abaa0
namespace f4m_1400abaa0 {
extern "C" void FUN_141b41e60(void*);
struct S { char pad[8]; char field8; };
void FUN_1400abaa0(S* self)
{
    FUN_141b41e60(&self->field8);
    return FUN_141b41e60(self);
}
}   // namespace f4m_1400abaa0

// @f4 0x1400abb50
namespace f4m_1400abb50 {
class PtrArr : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct Holder {
    uint8_t pad0[8];
    PtrArr arrA;
    PtrArr arrB;
};

void FUN_141b10fc0(BSTArrayBase*);
void FUN_141b11250(BSTArrayHeapAllocator*);

static inline void ClearArr(PtrArr* a)
{
    if (a->data != 0)
    {
        a->Deallocate();
        a->size = 0;
    }
}

static inline void DestroyArr(PtrArr* a)
{
    ClearArr(a);
    FUN_141b10fc0(a);
    FUN_141b11250(a);
}

void FUN_1400abb50(Holder* h)
{
    ClearArr(&h->arrA);
    DestroyArr(&h->arrB);
    DestroyArr(&h->arrA);
}
}   // namespace f4m_1400abb50

// @f4 0x1400abc20
namespace f4m_1400abc20 {
extern "C" void* DAT_142c52548;
extern "C" void* DAT_142c4bdf0;
extern "C" void FUN_140699cc0(void* ptr);

struct ExtraActorCause_1400abc20 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void FUN_1400abc20(ExtraActorCause_1400abc20* self)
{
    void* ptr;
    self->vtable = &DAT_142c52548;
    ptr = self->unk18;
    if (ptr != nullptr) {
        self->unk18 = nullptr;
        FUN_140699cc0(ptr);
    }
    ptr = self->unk18;
    if (ptr != nullptr) {
        FUN_140699cc0(ptr);
    }
    self->vtable = &DAT_142c4bdf0;
}
}   // namespace f4m_1400abc20

// @f4 0x1400abc70
namespace f4m_1400abc70 {
extern "C" void FUN_140e25a70(void* p);
extern "C" void* DAT_142c4bdf0;
void FUN_1400abc70(void* self)
{
    FUN_140e25a70((char*)self + 0x18);
    *(void**)self = &DAT_142c4bdf0;
}
}   // namespace f4m_1400abc70

// @f4 0x1400abcc0
namespace f4m_1400abcc0 {
extern "C" void FUN_1400a6d50(void* p, void* fn, bool flag);
extern "C" char FUN_1400b37c0;
extern "C" void* DAT_142c4bdf0;
void FUN_1400abcc0(void* self)
{
    FUN_1400a6d50((char*)self + 0x20, &FUN_1400b37c0, true);
    *(void**)self = &DAT_142c4bdf0;
}
}   // namespace f4m_1400abcc0

// @f4 0x1400abd00
namespace f4m_1400abd00 {
extern "C" void FUN_1400aa980(void* p);
extern "C" void* DAT_142c4bdf0;
void FUN_1400abd00(void* self)
{
    FUN_1400aa980((char*)self + 0x60);
    *(void**)self = &DAT_142c4bdf0;
}
}   // namespace f4m_1400abd00

// @f4 0x1400abd50
namespace f4m_1400abd50 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t*);
void FUN_141b0f2e0(MemoryManager*, void*, bool);

struct BoneScaleEntries
{
    void* entries;
};
struct BoneScaleMap
{
    void* skeleton;
    BoneScaleEntries scales;
};
struct ExtraBoneScaleMap
{
    const void* dispatch;
    void* next;
    uint32_t type;
    BoneScaleMap* map;
};

extern const char DAT_142c52aa8;
extern const char DAT_142c4bdf0;
void FUN_1400ab530(BoneScaleEntries*);

void FUN_1400abd50(ExtraBoneScaleMap* extra)
{
    BoneScaleMap* map = extra->map;
    extra->dispatch = &DAT_142c52aa8;
    if (map)
    {
        FUN_1400ab530(&map->scales);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, map, false);
    }
    extra->dispatch = &DAT_142c4bdf0;
}
}   // namespace f4m_1400abd50

// @f4 0x1400abdf0
namespace f4m_1400abdf0 {
extern "C" void FUN_1401690c0(void* p);
extern "C" void* DAT_142c4bdf0;
void FUN_1400abdf0(void* self)
{
    FUN_1401690c0((char*)self + 0x18);
    *(void**)self = &DAT_142c4bdf0;
}
}   // namespace f4m_1400abdf0

// @f4 0x1400abe30
namespace f4m_1400abe30 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c52668;
extern "C" void* DAT_142c4bdf0;
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct ExtraCollisionData_1400abe30 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* ptr18;
};

extern "C" void FUN_1400abe30(ExtraCollisionData_1400abe30* self)
{
    void* p = self->ptr18;
    self->vtable = &DAT_142c52668;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, p, false);
    self->vtable = &DAT_142c4bdf0;
}
}   // namespace f4m_1400abe30

// @f4 0x1400abf20
namespace f4m_1400abf20 {
extern "C" void FUN_141b41e60(void* p);
extern "C" void* DAT_142c4bdf0;
void FUN_1400abf20(void* self)
{
    FUN_141b41e60((char*)self + 0x18);
    *(void**)self = &DAT_142c4bdf0;
}
}   // namespace f4m_1400abf20

// @f4 0x1400abf70
namespace f4m_1400abf70 {
void FUN_141b10fc0(void* base);
void FUN_141b11250(void* allocator);

struct ItemArray_1400abf70 : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        FUN_141b10fc0(&items);
        FUN_141b11250(this);
    }
};

struct ExtraData_1400abf70 {
    void* vtable;
    uint8_t unk08[0x10];
    ItemArray_1400abf70 array18;
    ItemArray_1400abf70 array30;
    ItemArray_1400abf70 array48;
    ItemArray_1400abf70 array60;
};

extern void* DAT_142c4bdf0[];

void FUN_1400abf70(ExtraData_1400abf70* data)
{
    data->array60.Destroy();
    data->array48.Destroy();
    data->array30.Destroy();
    data->array18.Destroy();
    data->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400abf70
