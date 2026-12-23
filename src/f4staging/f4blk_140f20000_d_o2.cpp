// src/f4staging/f4blk_140f20000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x140f2d010
namespace f4m_140f2d010 {
extern "C" void FUN_142488de0(void* self);

struct FUN_140f2d010_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" FUN_140f2d010_Struct* FUN_140f2d010(FUN_140f2d010_Struct* self, uint32_t unused_edx, uint32_t* src, uint32_t value)
{
    FUN_142488de0(self);
    self->unk30 = src[0];
    self->unk34 = src[1];
    self->unk38 = src[2];
    self->unk3c = value;
    return self;
}
}   // namespace f4m_140f2d010

// @f4 0x140f2d060
namespace f4m_140f2d060 {
// The bounds constructor.  src: traced callee
extern "C" void FUN_142488da0(void* p);

// The default extents.  src: reasoned name
extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

// The pathing search area.  src: reasoned name
struct SearchArea {
    uint8_t m_pad000[0x30];
    float m_f30;      // +0x30
    float m_f34;      // +0x34
    float m_f38;      // +0x38
    uint32_t m_u3c;   // +0x3c
};

// Constructs the search area.  src: reasoned name
SearchArea* FUN_140f2d060(SearchArea* self)
{
    FUN_142488da0(self);
    self->m_f30 = DAT_145c08da0;
    self->m_f34 = DAT_145c08da4;
    self->m_f38 = DAT_145c08da8;

    uint32_t* pEnd = &self->m_u3c;
    *pEnd = 0;
    return self;
}
}   // namespace f4m_140f2d060

// @f4 0x140f2d0f0
namespace f4m_140f2d0f0 {
struct Entry
{
    uint8_t unknown000[0x40];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void FUN_1424891c0(Entry* entry);
void FUN_141b114b0(Object* object);
void FUN_141b10fc0(uint32_t* count);

void FUN_140f2d0f0(Object* object)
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
                FUN_1424891c0(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        FUN_141b114b0(object);
        object->count = 0;
    }
    FUN_141b10fc0(&object->count);
}
}   // namespace f4m_140f2d0f0

// @f4 0x140f2d160
namespace f4m_140f2d160 {
extern void FUN_1424891c0(void* elem);
extern void FUN_141b114b0(void* self);
extern void FUN_141b10fc0(void* base);

void FUN_140f2d160(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_1424891c0(data);
                data += 0x40;
                --n;
            } while (n != 0);
        }
        FUN_141b114b0(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    FUN_141b10fc0(base + 0x18);
}
}   // namespace f4m_140f2d160

// @f4 0x140f2d1c0
namespace f4m_140f2d1c0 {
extern void FUN_1424891c0(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_140f2d1c0(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_1424891c0(data);
                data += 0x40;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_140f2d1c0

// @f4 0x140f2d230
namespace f4m_140f2d230 {
// A refcounted object: vtable at +0, refcount at +8.
struct RefObject {
    virtual void Release(int flags);
    long refCount;
};

// The owning structure: an 8-byte lock, then the heap allocator block, then the element count.
struct BSTRefArray {
    BSSpinLock lock;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern void FUN_141b114b0(BSTRefArray* array);
extern void* FUN_141b10fc0(void* sizeField);

void* FUN_140f2d230(BSTRefArray* self)
{
    RefObject** data = static_cast<RefObject**>(self->allocator.data);
    if (data) {
        unsigned int count = self->base.size;
        if (count != 0) {
            RefObject** it = data;
            size_t n = count;
            do {
                RefObject* object = *it;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    object->Release(1);
                }
                ++it;
            } while (--n != 0);
        }
        FUN_141b114b0(self);
        self->base.size = 0;
    }
    return FUN_141b10fc0(&self->base.size);
}
}   // namespace f4m_140f2d230

// @f4 0x140f2d2a0
namespace f4m_140f2d2a0 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct RefCountedItem_140f2d2a0 {
    virtual ~RefCountedItem_140f2d2a0();

    long refCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray_140f2d2a0 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void FUN_140f2d2a0(RefCountedItemArray_140f2d2a0* array)
{
    RefCountedItem_140f2d2a0** items = static_cast<RefCountedItem_140f2d2a0**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                RefCountedItem_140f2d2a0* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}
}   // namespace f4m_140f2d2a0

// @f4 0x140f2d3c0
namespace f4m_140f2d3c0 {
// src: reasoned name
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b14580(void* alloc, void* page);
extern "C" void FUN_141b13890(void* q);

struct FixedStr_140f2d3c0 {
    void* s;
    ~FixedStr_140f2d3c0() { FUN_141b41e60(this); }
};

struct Item_140f2d3c0 {
    uint8_t pad00[0xd0];
    FixedStr_140f2d3c0 str;
    uint8_t padD8[0x8];
};

struct Page_140f2d3c0 {
    Item_140f2d3c0 items[32];
    Page_140f2d3c0* next;
};

struct ChunkQueue_140f2d3c0 {
    void* alloc;
    Page_140f2d3c0* head;
    Page_140f2d3c0** tailNext;
    Page_140f2d3c0* tail;
    Page_140f2d3c0* freeList;
    Item_140f2d3c0* headPtr;
    Item_140f2d3c0* curItem;
    uint32_t count;

    void PopFrontPage(Page_140f2d3c0* cur, Page_140f2d3c0* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b14580(alloc, cur);
        head = next;
    }

    void PopFreePage(Page_140f2d3c0* cur, Page_140f2d3c0* next) {
        FUN_141b14580(alloc, cur);
        freeList = next;
    }

    ~ChunkQueue_140f2d3c0();
};

ChunkQueue_140f2d3c0::~ChunkQueue_140f2d3c0() {
    while (count != 0) {
        curItem->str.~FixedStr_140f2d3c0();
        Page_140f2d3c0* cur = head;
        ++curItem;
        if ((uint8_t*)curItem >= (uint8_t*)&cur->next) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        PopFreePage(freeList, freeList->next);
    }
    FUN_141b13890(this);
}
}   // namespace f4m_140f2d3c0

// @f4 0x140f2d510
namespace f4m_140f2d510 {
void FUN_140f2f5c0(char* entry, void** value);

// Destroys every occupied entry and resets the hash map to empty.
void FUN_140f2d510(char* map)
{
    char* entry = *(char**)(map + 0x618);
    if (entry)
    {
        unsigned int count = *(unsigned int*)(map + 4);
        while (count)
        {
            --count;
            if (*(void**)(entry + 0x10))
            {
                FUN_140f2f5c0(entry, (void**)(entry + 8));
                *(void**)(entry + 0x10) = 0;
            }
            entry += 0x18;
        }
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(char**)(map + 0x618) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
    else
    {
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
}
}   // namespace f4m_140f2d510

// @f4 0x140f2d5a0
namespace f4m_140f2d5a0 {
struct EffectEntry
{
    void* effect;
    void* registration;
    void* owner;
};

void FUN_140f2f5d0(EffectEntry* entry, void** registration);
void FUN_141b41e60(EffectEntry* entry);

struct EffectCollection
{
    uint32_t flags;
    uint32_t count;
    uint32_t capacity;
    uint32_t nextEntry;
    uint8_t effectStorage[0x308];
    EffectEntry* entries;

    void FUN_140f2d5a0();
};

void EffectCollection::FUN_140f2d5a0()
{
    EffectEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = count;
        while (remaining)
        {
            --remaining;
            if (entry->owner)
            {
                FUN_140f2f5d0(entry, &entry->registration);
                entry->owner = 0;
                FUN_141b41e60(entry);
            }
            ++entry;
        }

        count = 0;
        capacity = 0;
        entries = 0;
        nextEntry = 0;
    }
    else
    {
        count = 0;
        capacity = 0;
        nextEntry = 0;
    }
}
}   // namespace f4m_140f2d5a0

// @f4 0x140f2d7a0
namespace f4m_140f2d7a0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_140f2d7a0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_140f2d7a0(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140f2d7a0

// @f4 0x140f2d7e0
namespace f4m_140f2d7e0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_140f2d7e0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_140f2d7e0(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140f2d7e0

// @f4 0x140f2d820
namespace f4m_140f2d820 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted140f2d820 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer140f2d820 {
    RefCounted140f2d820* object;

    SmartPointer140f2d820* FUN_140f2d820(const SmartPointer140f2d820& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer140f2d820* SmartPointer140f2d820::FUN_140f2d820(const SmartPointer140f2d820& other)
{
    RefCounted140f2d820* newObject = other.object;
    RefCounted140f2d820* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_140f2d820

// @f4 0x140f2d860
namespace f4m_140f2d860 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_140f2d860(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_140f2d860(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140f2d860

// @f4 0x140f2d8a0
namespace f4m_140f2d8a0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_140f2d8a0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_140f2d8a0(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140f2d8a0

// @f4 0x140f2d8e0
namespace f4m_140f2d8e0 {
uint64_t FUN_140f2d8e0(uint64_t arg1, uint64_t arg2)
{
    const __m128 value1 = _mm_load_ps(reinterpret_cast<const float*>(arg2));
    _mm_store_ps(reinterpret_cast<float*>(arg1), value1);
    const __m128 value3 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x10), value3);
    const __m128 value5 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x20), value5);
    const __m128 value7 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x30));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x30), value7);
    const __m128 value9 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x40));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x40), value9);
    const __m128 value11 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x50));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x50), value11);
    const __m128 value13 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x60));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x60), value13);
    const __m128 value15 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x70));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x70), value15);
    const __m128 value17 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x80));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x80), value17);
    const __m128 value19 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x90));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x90), value19);
    const uint32_t value21 = *reinterpret_cast<const uint32_t*>(arg2 + 0xa0);
    *reinterpret_cast<uint32_t*>(arg1 + 0xa0) = value21;
    const uint32_t value23 = *reinterpret_cast<const uint32_t*>(arg2 + 0xa4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xa4) = value23;
    const uint32_t value25 = *reinterpret_cast<const uint32_t*>(arg2 + 0xa8);
    *reinterpret_cast<uint32_t*>(arg1 + 0xa8) = value25;
    const uint32_t value27 = *reinterpret_cast<const uint32_t*>(arg2 + 0xac);
    *reinterpret_cast<uint32_t*>(arg1 + 0xac) = value27;
    const uint32_t value29 = *reinterpret_cast<const uint32_t*>(arg2 + 0xb0);
    *reinterpret_cast<uint32_t*>(arg1 + 0xb0) = value29;
    const uint32_t value31 = *reinterpret_cast<const uint32_t*>(arg2 + 0xb4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xb4) = value31;
    const uint32_t value33 = *reinterpret_cast<const uint32_t*>(arg2 + 0xb8);
    *reinterpret_cast<uint32_t*>(arg1 + 0xb8) = value33;
    const uint32_t value35 = *reinterpret_cast<const uint32_t*>(arg2 + 0xbc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xbc) = value35;
    const uint32_t value37 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc0);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc0) = value37;
    const uint8_t value39 = *reinterpret_cast<const uint8_t*>(arg2 + 0xc4);
    *reinterpret_cast<uint8_t*>(arg1 + 0xc4) = static_cast<uint8_t>(static_cast<uint32_t>(value39));
    return arg1;
}
}   // namespace f4m_140f2d8e0

// @f4 0x140f2d9c0
namespace f4m_140f2d9c0 {
struct Arg1;
struct Object;

struct Memberd0_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0xd0];
	Memberd0_Arg1 kd0;
	unsigned int ud8;
};

struct Memberd0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xd0];
	Memberd0_Object kd0;
	unsigned int ud8;
};

void FUN_140f2d8e0();
void FUN_141b41ed0(void*, void*);

Object* FUN_140f2d9c0(Object* apThis, Arg1* apArg1)
{
	FUN_140f2d8e0();
	FUN_141b41ed0(&apThis->kd0, &apArg1->kd0);
	apThis->ud8 = apArg1->ud8;
	return apThis;
}
}   // namespace f4m_140f2d9c0

// @f4 0x140f2da10
namespace f4m_140f2da10 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
};

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
};

void FUN_1424891f0();

Object* FUN_140f2da10(Object* apThis, Arg1* apArg1)
{
	FUN_1424891f0();
	apThis->u30 = apArg1->u30;
	apThis->u34 = apArg1->u34;
	apThis->u38 = apArg1->u38;
	apThis->u3c = apArg1->u3c;
	return apThis;
}
}   // namespace f4m_140f2da10

// @f4 0x140f2dcb0
namespace f4m_140f2dcb0 {
class BSFixedString
{
public:
    uint64_t data;

    BSFixedString()
    {
        extern void FUN_141b41ca0(void*);
        FUN_141b41ca0(this);
    }
};

class MovementAgent
{
public:
    virtual void* vf0(int);
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60(void*);
    int refCount;
};

class SPtr
{
public:
    MovementAgent* ptr;

    SPtr() : ptr(0) {}

    inline void Assign(MovementAgent* p)
    {
        if (p != ptr)
        {
            MovementAgent* old = ptr;
            if (p != 0)
            {
                _InterlockedIncrement((long*)&p->refCount);
            }
            ptr = p;
            if (old != 0)
            {
                if (0 == _InterlockedDecrement((long*)&old->refCount))
                {
                    old->vf0(1);
                }
            }
        }
    }

    inline void Release()
    {
        MovementAgent* p = ptr;
        if (p != 0)
        {
            if (_InterlockedDecrement((long*)&p->refCount) == 0)
            {
                p->vf0(1);
            }
        }
    }
};

class BSPathingStreamRead
{
public:
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40(uint8_t*);
};

class Creator
{
public:
    virtual void vf0();
    virtual MovementAgent* Create();
};

struct FactoryEntry
{
    uint64_t key;
    Creator* creator;
    FactoryEntry* next;
};

struct FactoryManager
{
    uint8_t pad0[0xc];
    int size;
    uint8_t pad10[0x8];
    FactoryEntry* sentinel;
    uint8_t pad20[0x600];
    FactoryEntry* entries;

    inline FactoryEntry* Find(uint32_t hash, uint64_t key)
    {
        FactoryEntry* result = 0;
        if (entries != 0)
        {
            FactoryEntry* cur = &entries[hash & (size - 1)];
            if (cur != 0 && cur->next != 0)
            {
                do
                {
                    if (cur->key == key)
                    {
                        result = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur != 0 && cur != sentinel);
            }
        }
        return result;
    }
};

void FUN_141b41ca0(void*);
void FUN_141b41e60(void* __restrict object);
uint8_t FUN_1424e6e30(uint8_t, BSFixedString*);
uint8_t FUN_1424ee660(void*, const BSFixedString*, SPtr*);
FactoryManager* FUN_140282470();
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

class __declspec(novtable) LoadAgent
{
public:
    void* controller;

    int operator()(BSPathingStreamRead& arReadBuffer);
};

// src: PC_PDB_2019 0x140f2dcb0
int LoadAgent::operator()(BSPathingStreamRead& arReadBuffer)
{
    int result;
    result = 1;
    BSFixedString agentType;
    uint8_t ucagentType;
    arReadBuffer.vf40(&ucagentType);
    FUN_1424e6e30(ucagentType, &agentType);

    SPtr spagent;
    if (!FUN_1424ee660(this->controller, &agentType, &spagent))
    {
        MovementAgent* created = 0;
        FactoryManager* factory = FUN_140282470();
        uint32_t hash;
        FUN_141b10830(&hash, agentType.data, 0);

        FactoryEntry* entry = factory->Find(hash, agentType.data);
        if (entry != 0 && entry->creator != 0)
        {
            created = entry->creator->Create();
        }

        spagent.Assign(created);
    }

    if (spagent.ptr != 0)
    {
        spagent.ptr->vf60(&arReadBuffer);
    }
    else
    {
        result = 0;
    }

    spagent.Release();
    FUN_141b41e60(&agentType);
    return result;
}
}   // namespace f4m_140f2dcb0

// @f4 0x140f2df90
namespace f4m_140f2df90 {
// Visitor: passes each item's type to the receiver, then lets the item apply itself to the receiver.  Always
// continues.

class Receiver
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void SetType(uint8_t a_type);  // slot 8
};

class VisitedItem
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual uint8_t GetType();  // slot 2
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void ApplyTo(Receiver* a_receiver);  // slot 11
};

struct ItemVisitor
{
	uint32_t FUN_140f2df90(VisitedItem* a_item);  // 1: continue

	Receiver* receiver;  // 00
};

uint32_t ItemVisitor::FUN_140f2df90(VisitedItem* a_item)
{
	uint8_t type = a_item->GetType();
	receiver->SetType(type);
	a_item->ApplyTo(receiver);
	return 1;
}
}   // namespace f4m_140f2df90

// @f4 0x140f2dfe0
namespace f4m_140f2dfe0 {
struct VTable_140f2dfe0 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t (*func18)(void*);
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void (*func40)(void*, uint8_t);
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void (*func68)(void*, void*);
};

struct Obj_140f2dfe0 {
    VTable_140f2dfe0* vtable;
};

struct Holder_140f2dfe0 {
    Obj_140f2dfe0* obj;
};

extern "C" uint32_t FUN_140f2dfe0(Holder_140f2dfe0* self, Obj_140f2dfe0* arg)
{
    uint8_t result = arg->vtable->func18(arg);
    Obj_140f2dfe0* obj = self->obj;
    obj->vtable->func40(obj, result);
    arg->vtable->func68(arg, self->obj);
    return 1;
}
}   // namespace f4m_140f2dfe0
