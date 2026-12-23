// src/f4staging/f4blk_142040000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x142048030
namespace f4m_142048030 {
extern "C" {
    void FUN_14210f2b0(void* param_rcx);
}

int32_t FUN_142048030(void* param_rcx, void* param_rdx, void* param_r8) {
    void* ptr = *(void**)param_r8;

    if (ptr != nullptr) {
        FUN_14210f2b0(ptr);
    }

    return 1;
}
}   // namespace f4m_142048030

// @f4 0x142048050
namespace f4m_142048050 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    void* m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);
void* FUN_14210ec90(void*, int);

void* FUN_142048050(Object* apArg1, int apArg2)
{
    apArg1->m20 = 0;
    if (apArg1->m8 != 0)
    {
        FUN_14210ec90(apArg1->m8, apArg2);
    }
    FUN_141b41e60(apArg1);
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
}   // namespace f4m_142048050

// @f4 0x1420480c0
namespace f4m_1420480c0 {
extern "C" void FUN_14210ec90(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1420480c0 {
    void* ptr;
};

extern "C" Cls_1420480c0* FUN_1420480c0(Cls_1420480c0* self, uint32_t flags)
{
    void* p = self->ptr;
    if (p != nullptr) {
        FUN_14210ec90(p);
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1420480c0

// @f4 0x142048120
namespace f4m_142048120 {
extern "C" void FUN_141b0f450(void* lock, void* threadId);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_140b36b50_Object {
    void** vtable;
};

extern "C" void* FUN_142048120(FUN_140b36b50_Object* self, int flags)
{
    FUN_140b36b50_Object* obj = *reinterpret_cast<FUN_140b36b50_Object**>(self);
    if (obj != nullptr) {
        typedef void (*VFunc)(FUN_140b36b50_Object*, int);
        VFunc fn = reinterpret_cast<VFunc>(obj->vtable[0]);
        fn(obj, 1);
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_142048120

// @f4 0x142048190
namespace f4m_142048190 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142041c70(void*, int);

void* FUN_142048190(void* apArg1, int apArg2)
{
    FUN_142041c70(apArg1, apArg2);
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
}   // namespace f4m_142048190

// @f4 0x1420481f0
namespace f4m_1420481f0 {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Elem2_8
{
	unsigned __int64 u0;
};

void FUN_14210ebf0(unsigned __int64);

unsigned int FUN_1420481f0(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 8);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_8* v2 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	unsigned __int64 v3 = apArg1->u0;
	if (v3)
	{
	FUN_14210ebf0(v3);
	}
	v2->u0 = apArg1->u0;
	}
	}
	return v1;
}
}   // namespace f4m_1420481f0

// @f4 0x142048270
namespace f4m_142048270 {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Elem2_0
{
	unsigned __int64 u0;
};

void FUN_14210ebf0(unsigned __int64);

unsigned int FUN_142048270(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 8);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	unsigned __int64 v3 = apArg1->u0;
	if (v3)
	{
	FUN_14210ebf0(v3);
	}
	v2->u0 = apArg1->u0;
	}
	}
	return v1;
}
}   // namespace f4m_142048270

// @f4 0x1420482f0
namespace f4m_1420482f0 {
struct Scaleform_PtrIMenu;  // Scaleform::Ptr<IMenu>
class ScrapHeap;

// BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator>
struct Scaleform_PtrIMenuArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Scaleform_PtrIMenuArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(Scaleform::Ptr<IMenu>) */);
}
}   // namespace f4m_1420482f0

// @f4 0x142048330
namespace f4m_142048330 {
struct Scaleform_PtrIMenu;  // Scaleform::Ptr<IMenu>

// BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>
struct Scaleform_PtrIMenuArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Scaleform_PtrIMenuArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(Scaleform::Ptr<IMenu>) */);
}
}   // namespace f4m_142048330

// @f4 0x142048370
namespace f4m_142048370 {
struct EntryAllocator;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void* FUN_142048370(EntryAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, static_cast<size_t>(count) * 40, 0, false);
}
}   // namespace f4m_142048370

// @f4 0x142048480
namespace f4m_142048480 {
struct BSTEventSinkMenuModeChangeEvent;  // BSTEventSink<MenuModeChangeEvent>

// BSTArray<BSTEventSink<MenuModeChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMenuModeChangeEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142048480

// @f4 0x1420484b0
namespace f4m_1420484b0 {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMenuModeCounterChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1420484b0

// @f4 0x1420484e0
namespace f4m_1420484e0 {
struct BSTEventSinkMenuOpenCloseEvent;  // BSTEventSink<MenuOpenCloseEvent>

// BSTArray<BSTEventSink<MenuOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMenuOpenCloseEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1420484e0

// @f4 0x142048510
namespace f4m_142048510 {
extern "C" void FUN_14210ec90(void* obj);
extern "C" void FUN_141b114b0(void* self);

struct Container_142048510 {
    uint64_t unk00;
    void** data;
    uint64_t unk10;
    uint32_t size;
    uint32_t pad1c;
};

extern "C" void FUN_142048510(Container_142048510* self, uint8_t flag)
{
    void** data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            void** p = data;
            for (uint32_t i = 0; i < size; ++i) {
                void* obj = *p;
                if (obj != nullptr) {
                    FUN_14210ec90(obj);
                }
                ++p;
            }
        }
        if (flag != 0) {
            FUN_141b114b0(self);
        }
        self->size = 0;
    }
}
}   // namespace f4m_142048510

// @f4 0x142048580
namespace f4m_142048580 {
class ScaleformObject;
void FUN_14210ec90(ScaleformObject* object);

// A counted Scaleform pointer.  src: modding community (Scaleform Ptr)
struct ObjectPtr {
    ~ObjectPtr() {
        if (object) {
            FUN_14210ec90(object);
        }
    }

    ScaleformObject* object;
};

struct ObjectPtrArray {
    void FUN_142048580(bool freeMemory);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Releases every pointer, optionally frees the block, and empties the array.
void ObjectPtrArray::FUN_142048580(bool freeMemory) {
    ObjectPtr* entry = static_cast<ObjectPtr*>(allocator.data);
    if (entry) {
        uint32_t count = base.size;
        if (count) {
            size_t remaining = count;
            do {
                entry->~ObjectPtr();
                ++entry;
            } while (--remaining);
        }
        if (freeMemory) {
            allocator.Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_142048580

// @f4 0x1420485f0
namespace f4m_1420485f0 {
extern "C" void FUN_141b11be0(void* self);

struct Cls_1420485f0 {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x1f8];
    uint32_t unk208;
};

extern "C" void FUN_1420485f0(Cls_1420485f0* self, uint8_t flag)
{
    uint32_t eax = self->flags >> 0x1f;
    void** rbx = &self->data;
    void* rcx;
    if (eax != 0) {
        rcx = rbx;
    } else {
        rcx = *rbx;
    }
    if (rcx == nullptr) {
        return;
    }
    uint32_t count = self->unk208;
    if (eax == 0) {
        rbx = static_cast<void**>(*rbx);
    }
    if (count != 0) {
        uint64_t n = count;
        do {
            void* p = *rbx;
            if (p != nullptr) {
                void** vtbl = *reinterpret_cast<void***>(p);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p, 1);
            }
            ++rbx;
        } while (--n);
    }
    if (flag != 0) {
        FUN_141b11be0(self);
    }
    self->unk208 = 0;
}
}   // namespace f4m_1420485f0

// @f4 0x142048720
namespace f4m_142048720 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142048720(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142048720

// @f4 0x142048760
namespace f4m_142048760 {
void FUN_14210ec90(void* object);
void FUN_141b41e60(void* object);

struct Object
{
    uint8_t unknown000[0x08];
    void* unknown008;
    uint8_t unknown010[0x10];
    void* unknown020;
};

void FUN_142048760(Object* object)
{
    object->unknown020 = 0;
    void* value = object->unknown008;
    if (value)
        FUN_14210ec90(value);
    FUN_141b41e60(object);
}
}   // namespace f4m_142048760

// @f4 0x142048790
namespace f4m_142048790 {
void FUN_14210ec90(void* object);

struct PointerList_142048790
{
    void* unk00;
    void** items;
};

void FUN_142048790(PointerList_142048790* list, uint32_t start, uint32_t count)
{
    void** item = &list->items[start];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (*item != 0)
            FUN_14210ec90(*item);
        ++item;
    }
}
}   // namespace f4m_142048790

// @f4 0x1420487e0
namespace f4m_1420487e0 {
void FUN_14210ec90(void* object);

struct PointerArrayOwner_1420487e0
{
    void** items;
};

void FUN_1420487e0(PointerArrayOwner_1420487e0* owner, uint32_t start, uint32_t count)
{
    void** item = &owner->items[start];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (*item)
            FUN_14210ec90(*item);
        ++item;
    }
}
}   // namespace f4m_1420487e0

// @f4 0x142048830
namespace f4m_142048830 {
struct Element
{
    virtual void unknown000(int value);
};

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    Element* elements;
};

void FUN_142048830(ElementArray* object, uint32_t index, uint32_t count)
{
    Element** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (Element**)object->elements;
    Element** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        Element* element = *current;
        if (element != NULL)
            element->unknown000(1);
        ++current;
    }
}
}   // namespace f4m_142048830

// @f4 0x142048920
namespace f4m_142048920 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_142046780(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_142046780(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_142048920(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_142048920

// @f4 0x142048980
namespace f4m_142048980 {
// A bucket of the chained hash table. Buckets are stored contiguously with a
// 40-byte stride; the key lives at offset 0 and the chain link at offset 0x20.
struct LookupNode
{
    uint64_t key;        // +0x00
    uint64_t unk08;      // +0x08
    uint64_t unk10;      // +0x10
    uint64_t unk18;      // +0x18
    LookupNode* next;    // +0x20
};

// Header of the hash table: the bucket count and the end sentinel.
struct LookupTable
{
    uint32_t unk00;          // +0x00
    uint32_t bucketCount;    // +0x04
    uint32_t unk08;          // +0x08
    uint32_t unk0c;          // +0x0c
    LookupNode* end;         // +0x10
};

// Looks up keyPtr in the table, returning the matching bucket or null.
LookupNode* FUN_142048980(LookupTable* table, LookupNode* buckets, uint32_t hash, uint64_t* keyPtr)
{
    LookupNode* found = nullptr;
    if (buckets)
    {
        uint32_t index = (table->bucketCount - 1) & hash;
        LookupNode* node = &buckets[index];
        if (node && node->next != found)
        {
            uint64_t key = *keyPtr;
            do
            {
                if (node->key == key)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    return found;
}
}   // namespace f4m_142048980

// @f4 0x1420489e0
namespace f4m_1420489e0 {
// FUN_1420489e0: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1420489e0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_142046780(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void FUN_1420489e0(void* const& a_key, void* a_value);
};

void Table_1420489e0::FUN_1420489e0(void* const& a_key, void* a_value)
{
	Table_1420489e0* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	t->FUN_142046780(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1420489e0

// @f4 0x142048a60
namespace f4m_142048a60 {
void* FUN_142045010(void* a, void* b, void* scratch);

// Calls FUN_142045010 with a scratch value in the third argument's slot.
void* FUN_142048a60(void* a, void* b)
{
    char scratch;
    return FUN_142045010(a, b, &scratch);
}
}   // namespace f4m_142048a60

// @f4 0x142048a80
namespace f4m_142048a80 {
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x20];
        Entry* next;
    };

    Entry* FUN_142048a80(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::FUN_142048a80(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_142048a80

// @f4 0x142048b10
namespace f4m_142048b10 {
extern "C" void FUN_14210ebf0(void* ptr);
extern "C" void FUN_14210ec90(void* ptr);

struct Src_142048b10 {
    uint8_t unk00[8];
    void* p08;
    uint64_t v10;
    uint64_t v18;
};

struct Dst_142048b10 {
    void* p00;
    uint64_t v08;
    uint64_t v10;
};

extern "C" void FUN_142048b10(void* a, Src_142048b10** src, Dst_142048b10* dst)
{
    Src_142048b10* s = *src;
    if (s != nullptr) {
        if (s->p08 != nullptr) {
            FUN_14210ebf0(s->p08);
        }
        if (dst->p00 != nullptr) {
            FUN_14210ec90(dst->p00);
        }
        dst->p00 = s->p08;
        dst->v08 = s->v10;
        dst->v10 = s->v18;
    }
}
}   // namespace f4m_142048b10

// @f4 0x142048b70
namespace f4m_142048b70 {
extern "C" void FUN_14210ebf0(void* ptr);
extern "C" void FUN_14210ec90(void* ptr);

struct Src_142048b10 {
    uint8_t unk00[8];
    void* p08;
    uint64_t v10;
    uint64_t v18;
};

struct Dst_142048b10 {
    void* p00;
    uint64_t v08;
    uint64_t v10;
};

extern "C" void FUN_142048b70(void* a, Src_142048b10** src, Dst_142048b10* dst)
{
    Src_142048b10* s = *src;
    if (s != nullptr) {
        if (s->p08 != nullptr) {
            FUN_14210ebf0(s->p08);
        }
        if (dst->p00 != nullptr) {
            FUN_14210ec90(dst->p00);
        }
        dst->p00 = s->p08;
        dst->v08 = s->v10;
        dst->v10 = s->v18;
    }
}
}   // namespace f4m_142048b70

// @f4 0x142048c20
namespace f4m_142048c20 {
extern unsigned char DAT_1465774d0[];
extern void* DAT_1458d0ac8;
void* FUN_14204cb10(void*);

void FUN_142048c20()
{
    if (DAT_1458d0ac8 == 0)
    {
        DAT_1458d0ac8 = FUN_14204cb10(DAT_1465774d0);
    }
}
}   // namespace f4m_142048c20

// @f4 0x142048c50
namespace f4m_142048c50 {
extern unsigned char DAT_1465774d0[];
extern void* DAT_1458d0ac8;
void* FUN_14204cb10(void*);

void FUN_142048c50()
{
    if (DAT_1458d0ac8 == 0)
    {
        DAT_1458d0ac8 = FUN_14204cb10(DAT_1465774d0);
    }
}
}   // namespace f4m_142048c50

// @f4 0x142048c80
namespace f4m_142048c80 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray142048c80 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_142048c80(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray142048c80::FUN_142048c80(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_142048c80

// @f4 0x142048ce0
namespace f4m_142048ce0 {
bool FUN_141b10e10(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

class IMenu;
void FUN_14210ebf0(IMenu* p);

namespace Scaleform
{
    template <class T>
    class Ptr
    {
    public:
        Ptr(const Ptr& other) throw()
        {
            if (other.pObject)
                FUN_14210ebf0(other.pObject);
            pObject = other.pObject;
        }
        T* pObject;
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    bool Insert(unsigned int aiIndex, const T& aValue);

    BSTArrayBase base;                    // 0x10
};

// src: PC_PDB_2019 0x142048ce0
template <>
bool BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::Insert(unsigned int aiIndex, const Scaleform::Ptr<IMenu>& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    bool inserted = FUN_141b10e10(&base, functor, this->data, this->capacity, aiIndex, sizeof(Scaleform::Ptr<IMenu>));
    if (inserted)
        new (static_cast<Scaleform::Ptr<IMenu>*>(this->data) + aiIndex) Scaleform::Ptr<IMenu>(aValue);
    return inserted;
}
}   // namespace f4m_142048ce0

// @f4 0x142048d70
namespace f4m_142048d70 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_142048d70(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_142048d70(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_142048d70

// @f4 0x142048db0
namespace f4m_142048db0 {
struct Scaleform_PtrIMenu;  // Scaleform::Ptr<IMenu>

// BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>
struct Scaleform_PtrIMenuArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Scaleform_PtrIMenuArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(Scaleform::Ptr<IMenu>) */);
}
}   // namespace f4m_142048db0

// @f4 0x142048de0
namespace f4m_142048de0 {
// Does nothing (an empty override or callback).
void FUN_142048de0()
{
}
}   // namespace f4m_142048de0

// @f4 0x142048df0
namespace f4m_142048df0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown142048df0Functor {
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
        Unknown142048df0Functor functor;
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

class UnknownEvent142048df0;
class Unknown142048df0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink142048df0 {
public:
    virtual ~UnknownSink142048df0();
    virtual int ProcessEvent(const UnknownEvent142048df0* event, Unknown142048df0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown142048df0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink142048df0*> sinks;
    BSTArray<UnknownSink142048df0*> pendingRegisters;
    BSTArray<UnknownSink142048df0*> pendingUnregisters;
    int8_t notifying;

    void FUN_142048df0(const UnknownEvent142048df0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown142048df0::FUN_142048df0(const UnknownEvent142048df0* event)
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
}   // namespace f4m_142048df0
