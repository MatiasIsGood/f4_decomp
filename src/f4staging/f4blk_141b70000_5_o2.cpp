// src/f4staging/f4blk_141b70000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <emmintrin.h>
#include "MemoryManager.h"

// @f4 0x141b75040
namespace f4m_141b75040 {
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
void FUN_141b75040(Object* object) {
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
}   // namespace f4m_141b75040

// @f4 0x141b750e0
namespace f4m_141b750e0 {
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
void FUN_141b750e0(Object* object) {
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
}   // namespace f4m_141b750e0

// @f4 0x141b75180
namespace f4m_141b75180 {
void FUN_141b10fc0(BSTArrayBase *base);
void FUN_141b11250(BSTArrayHeapAllocator *allocator);

struct ArrayEntry {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;

  ~ArrayEntry() throw() {
    if (allocator.data) {
      allocator.Deallocate();
      base.size = 0;
    }
    FUN_141b10fc0(&base);
    FUN_141b11250(&allocator);
  }
};

// src: reasoned name: object owning three engine arrays.
struct ArrayOwner {
  void *vtable;
  ArrayEntry first;
  ArrayEntry second;
  ArrayEntry third;

  ~ArrayOwner() throw();
};

ArrayOwner::~ArrayOwner() throw() {}
}   // namespace f4m_141b75180

// @f4 0x141b75220
namespace f4m_141b75220 {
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
void FUN_141b75220(Object* object) {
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
}   // namespace f4m_141b75220

// @f4 0x141b752c0
namespace f4m_141b752c0 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Item_141b752c0 {
    uint8_t pad00[0x0e];
    uint16_t flag0e;
    uint64_t pad10;
    void* s1;
    void* s2;
    ~Item_141b752c0() {
        if (flag0e == 0) {
            FUN_141b41e60(&s1);
        }
        FUN_141b41e60(&s2);
    }
};
struct Page_141b752c0 { Item_141b752c0 items[32]; Page_141b752c0* next; };
struct ChunkQueue_141b752c0 {
    uint64_t unk00; Page_141b752c0* head; Page_141b752c0** tailNext; Page_141b752c0* tail;
    Page_141b752c0* freeList; Item_141b752c0* headPtr; Item_141b752c0* curItem; uint32_t count;
    void PopFrontPage(Page_141b752c0* cur, Page_141b752c0* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        FUN_141b138c0(this, cur); head = next;
    }
    ~ChunkQueue_141b752c0();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_141b752c0::~ChunkQueue_141b752c0() {
    while (count != 0) { curItem->~Item_141b752c0(); Page_141b752c0* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_141b752c0* next = freeList->next; FUN_141b138c0(this, freeList); freeList = next; }
    FUN_141b13890(this);
}
}   // namespace f4m_141b752c0

// @f4 0x141b75460
namespace f4m_141b75460 {
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

struct RefStream_141b75460
{
    virtual void Destroy(uint32_t flags) throw();
    char pad08[4];
    volatile long refs;     // 0x0c
};

// Smart pointer to a reference-counted stream (count in the upper 20 bits of refs).
struct StreamPtr_141b75460
{
    ~StreamPtr_141b75460() throw()
    {
        RefStream_141b75460* s = stream;
        if (s)
        {
            long old = s->refs;
            long expected, desired;
            do
            {
                expected = old;
                desired = expected - 0x1000;
                old = _InterlockedCompareExchange(&s->refs, desired, expected);
            } while (old != expected);
            if ((desired & 0xfffff000) == 0)
                s->Destroy(1);
        }
    }

    RefStream_141b75460* stream;
};

namespace BSResource
{
    // src: RTTI (class name)
    class StreamBase
    {
    public:
        virtual ~StreamBase() throw() {}

        uint32_t size;          // 0x08
        uint32_t pad0c;
        uint64_t pad10;
    };

    namespace Archive2
    {
        // src: RTTI (class name)
        class AsyncReaderStream : public StreamBase
        {
        public:
            virtual ~AsyncReaderStream() throw();

            StreamPtr_141b75460 stream;     // 0x18
            char pad20[0x30 - 0x20];
            BSFixedString name;             // 0x30
        };
    }
}

BSResource::Archive2::AsyncReaderStream::~AsyncReaderStream() throw()
{
}
}   // namespace f4m_141b75460

// @f4 0x141b754e0
namespace f4m_141b754e0 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x30 and +0x38.  src: reasoned name
struct Owner {
    char unknown000[0x30];
    First first;
    char unknown031[0x7];
    Second second;

    void FUN_141b754e0();
};

void FUN_141b0ed40(Second* second);
void FUN_141b0ed40(First* first);

// Tears the members down, last first.
void Owner::FUN_141b754e0()
{
    FUN_141b0ed40(&second);
    FUN_141b0ed40(&first);
}
}   // namespace f4m_141b754e0

// @f4 0x141b75510
namespace f4m_141b75510 {
extern "C" {
    void FUN_141b41e60(void* self);
}

struct TargetObject {
    uint8_t unk00[0x156];
    uint16_t flag_156;
    uint8_t unk158[0x8];
};

extern "C" void FUN_141b75510(TargetObject* self)
{
    if (self->flag_156 == 0) {
        FUN_141b41e60((uint8_t*)self + 0x160);
    }
    FUN_141b41e60((uint8_t*)self + 0x168);
}
}   // namespace f4m_141b75510

// @f4 0x141b75540
namespace f4m_141b75540 {
extern "C" {
    void FUN_141b41e60(void* self);
}

struct TargetObject {
    uint8_t unk00[0x156];
    uint16_t flag_156;
    uint8_t unk158[0x8];
};

extern "C" void FUN_141b75540(TargetObject* self)
{
    if (self->flag_156 == 0) {
        FUN_141b41e60((uint8_t*)self + 0x160);
    }
    FUN_141b41e60((uint8_t*)self + 0x168);
}
}   // namespace f4m_141b75540

// @f4 0x141b75570
namespace f4m_141b75570 {
class SharedResource
{
public:
	virtual void DeletingDestructor(uint32_t a_flags);  // 00

	void Release()
	{
		long current = state;
		long expected;
		long newValue;
		do {
			expected = current;
			newValue = expected - 0x1000;
			current = _InterlockedCompareExchange(&state, newValue, expected);
		} while (current != expected);
		if ((newValue & 0xFFFFF000) == 0)
			DeletingDestructor(1);
	}

	uint32_t unk08;  // 08
	long     state;  // 0C
};

class ResourceUser
{
public:
	void FUN_141b0ed40();  // base cleanup
	void FUN_141b75570();

	uint64_t        unk00;     // 00
	SharedResource* resource;  // 08
};

void ResourceUser::FUN_141b75570()
{
	if (resource)
		resource->Release();
	FUN_141b0ed40();
}
}   // namespace f4m_141b75570

// @f4 0x141b755d0
namespace f4m_141b755d0 {
void FUN_141b41e60(void* object);

struct Object_141b755d0 {
    char unk00[0xe];
    unsigned short shared;  // 0e
    char unk10[8];
    char first[8];          // 18
    char second[8];         // 20
};

// src: reasoned; destroys the +0x18 member unless shared, then the +0x20 member. Name unknown.
void FUN_141b755d0(Object_141b755d0* object)
{
    if (object->shared == 0) {
        FUN_141b41e60(object->first);
    }
    FUN_141b41e60(object->second);
}
}   // namespace f4m_141b755d0

// @f4 0x141b75600
namespace f4m_141b75600 {
struct RefObject_141b75600
{
    virtual ~RefObject_141b75600();

    uint32_t unk08;                  
    long refCountAndFlags;           

    void DecRef()
    {
        long current = refCountAndFlags;
        long expected;
        long released;
        do {
            expected = current;
            released = expected - 0x1000;
            current = _InterlockedCompareExchange(&refCountAndFlags, released, expected);
        } while (current != expected);
        if ((released & 0xFFFFF000) == 0) {
            delete this;
        }
    }
};

struct Object_141b75600
{
    void* registeredSinkVtable;                   
    void* clearSinkVtable;                        
    uint64_t unk10;                               
    void* unk18;                                  
    uint64_t unk20;                               
    uint64_t unk28;                               
    RefObject_141b75600* entries30[256];          
    RefObject_141b75600* entries830[256];         
};

void FUN_141b16b20(void* arg);

extern void* DAT_142c57290;
extern void* DAT_142c56428;

void FUN_141b75600(Object_141b75600* object)
{
    uint32_t count = 0xff;
    RefObject_141b75600** current = &object->entries830[256];
    int remaining = (int)count;
    do {
        current -= 1;
        RefObject_141b75600* entry = *current;
        if (entry) {
            entry->DecRef();
        }
    } while (--remaining >= 0);

    remaining = (int)count;
    current = &object->entries30[256];
    do {
        current -= 1;
        RefObject_141b75600* entry = *current;
        if (entry) {
            entry->DecRef();
        }
    } while (--remaining >= 0);

    FUN_141b16b20(object->unk18);
    object->clearSinkVtable = &DAT_142c57290;
    object->registeredSinkVtable = &DAT_142c56428;
}
}   // namespace f4m_141b75600

// @f4 0x141b756f0
namespace f4m_141b756f0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Manager;
struct Object2_141b756f0;
struct Object3_141b756f0;

struct Manager
{
    ~Manager();
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
    uint8_t pad5[0x3];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x1c57];
    unsigned char m1c68; // +0x1c68
    uint8_t pad1c69[0x57];
    unsigned char m1cc0; // +0x1cc0
    uint8_t pad1cc1[0x57];
    unsigned char m1d18; // +0x1d18
    uint8_t pad1d19[0x57];
    unsigned char m1d70; // +0x1d70
    uint8_t pad1d71[0x5f];
    unsigned char m1dd0; // +0x1dd0
    uint8_t pad1dd1[0x27];
    unsigned char m1df8; // +0x1df8
    uint8_t pad1df9[0x17];
    unsigned char m1e10; // +0x1e10
};

struct Object2_141b756f0
{
    void* m0; // +0x0
};

struct Object3_141b756f0
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern unsigned char DAT_142e13708[];
extern void* DAT_145c05fe8;
void* FUN_14054a210(void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(Object3_141b756f0*);
void* FUN_141b11250(Object3_141b756f0*);
void* FUN_141b41e60(void*);
void* FUN_141b59da0(void*);
void* FUN_141b75040(void*);
void* FUN_141b750e0(void*);
void* FUN_141b75180(void*);
void* FUN_141b75220(void*);
void* FUN_141b75600(void*);
void* FUN_141b7c3f0(void*, void*);
void* FUN_141b7c590(void*, void*);
void* FUN_141b8cfb0(Object2_141b756f0*);

// src: PC_PDB_2019 0x141b756f0
Manager::~Manager()
{
    void* value;
    if (&this->m8 != 0)
    {
        value = &this->m10;
    }
    else
    {
        value = 0;
    }
    FUN_141b7c3f0(&this->m1d70, value);
    FUN_141b7c590(&this->m1c68, &this->m8);
    Object2_141b756f0* sub = (Object2_141b756f0*)&this->m1e10;
    sub->m0 = DAT_142e13708;
    FUN_141b8cfb0(sub);
    Object3_141b756f0* sub2 = (Object3_141b756f0*)&this->m1df8;
    void* value14 = sub2->m0;
    if (sub2->m0 != 0)
    {
        void* value12 = sub2->m0;
        if (sub2->m10 != 0)
        {
            int value7 = sub2->m10;
            void* value8 = sub2->m0;
            void* cur = value8;
            unsigned __int64 cur2 = (unsigned int)value7;
            do
            {
                FUN_141b41e60(cur);
                cur = (uint8_t*)cur + 0x8;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value12 = cur;
        }
        FUN_141b111f0(sub2);
        sub2->m10 = 0;
        value14 = value12;
    }
    FUN_141b10fc0(&sub2->m10);
    FUN_141b11250(sub2);
    FUN_14054a210(&this->m1dd0);
    FUN_141b750e0(&this->m1d70);
    FUN_141b75220(&this->m1d18);
    FUN_141b75040(&this->m1cc0);
    FUN_141b75180(&this->m1c68);
    FUN_141b75600(&this->m8);
    FUN_141b59da0(&this->m4);
    DAT_145c05fe8 = 0;
}
}   // namespace f4m_141b756f0

// @f4 0x141b75890
namespace f4m_141b75890 {
// A reference-counted object whose count lives in the high bits.
struct RefObject
{
    void** vtable;            // 0x00
    uint32_t field08;
    long count;               // 0x0c
};

// The owner.
struct Self
{
    unsigned char pad08[8];
    RefObject* object;        // 0x08
};

extern "C" void FUN_141b0ed40(Self* self);

// Releases one reference and destroys the object when the last one goes.
extern "C" void FUN_141b75890(Self* self)
{
    RefObject* object = self->object;
    if (object != 0)
    {
        long old = object->count;
        long expected;
        long next;
        do
        {
            expected = old;
            next = old - 0x1000;
        }
        while ((old = _InterlockedCompareExchange((long*)&object->count, next, old)) != expected);

        if ((next & 0xfffff000) == 0)
            ((void (*)(RefObject*, int))object->vtable[0])(object, 1);
    }

    FUN_141b0ed40(self);
}
}   // namespace f4m_141b75890

// @f4 0x141b758f0
namespace f4m_141b758f0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Free the element storage of a cursor array.  src: PDB 1.10.155
void FUN_141b72b60(void* array, bool clearAll);
// Remove the thread cursor from the thread event source.  src: PDB 1.10.155
void FUN_141b1d080(void* self);
// BSTArrayBase::~BSTArrayBase  src: PDB 1.10.155
void FUN_141b10fc0(BSTArrayBase* base);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  src: PDB 1.10.155
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// vftable of BSResource::SDirectory2::ThreadCursor  src: RTTI
extern const unsigned char DAT_142e13808[];
// vftable of BSTEventSink<BSThreadEvent::ThreadEvent>  src: RTTI
extern const unsigned char DAT_142e137f0[];
// Singleton instance pointer of ThreadCursor  src: PDB 1.10.155
extern unsigned __int64 DAT_145c05ff0;

// BSResource::SDirectory2::ThreadCursor  src: PDB 1.10.155
struct ThreadCursor {
    const unsigned char* vftable;              // 0x00
    unsigned char singletonGap[4];             // 0x08
    long lock;                                 // 0x0c  BSNonReentrantSpinLock::uiLock
    BSTArrayHeapAllocator cursorAllocator;     // 0x10 : data, capacity
    BSTArrayBase cursorSize;                   // 0x20 : size
    unsigned int tlsSlot;                      // 0x30
};

// BSResource::SDirectory2::ThreadCursor::~ThreadCursor  src: PDB 1.10.155
void FUN_141b758f0(ThreadCursor* self)
{
    self->vftable = DAT_142e13808;
    FUN_141b1d080(self);

    unsigned int spin = 0;
    long* lock = &self->lock;
    while (_InterlockedCompareExchange(lock, 1, 0) != 0)
    {
        if (spin < 10000)
        {
            ++spin;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    FUN_141b72b60(&self->cursorAllocator, true);

    if (lock != nullptr)
    {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }

    if (self->cursorAllocator.data != nullptr)
    {
        self->cursorAllocator.Deallocate();
        self->cursorSize.size = 0;
    }
    FUN_141b10fc0(&self->cursorSize);
    FUN_141b11250(&self->cursorAllocator);

    DAT_145c05ff0 = 0;
    self->vftable = DAT_142e137f0;
}
}   // namespace f4m_141b758f0

// @f4 0x141b759c0
namespace f4m_141b759c0 {
struct RefCounted_141b759c0 {
    virtual void Release(int flag);
    uint8_t unk08[4];
    volatile long refCount;
};

extern "C" RefCounted_141b759c0** FUN_141b759c0(RefCounted_141b759c0** self, RefCounted_141b759c0** other)
{
    RefCounted_141b759c0* r9 = *other;
    RefCounted_141b759c0* r8 = *self;
    if (r9 != r8) {
        if (r9 != nullptr) {
            long eax = r9->refCount;
            long edx;
            do {
                edx = eax;
                long ecx = eax + 0x1000;
                eax = _InterlockedCompareExchange(&r9->refCount, ecx, eax);
            } while (eax != edx);
        }
        *self = r9;
        if (r8 != nullptr) {
            long eax = r8->refCount;
            long edx;
            long ecx;
            do {
                edx = eax;
                ecx = eax - 0x1000;
                eax = _InterlockedCompareExchange(&r8->refCount, ecx, eax);
            } while (eax != edx);
            if ((ecx & 0xfffff000) == 0) {
                r8->Release(1);
            }
        }
    }
    return self;
}
}   // namespace f4m_141b759c0

// @f4 0x141b75a30
namespace f4m_141b75a30 {
void FUN_141b10bf0(void* lock);

// Owner of the lock guarding a context.
struct ContextOwner
{
    uint8_t pad0000[0x1c58];
    uint8_t lock[8];  // 0x1c58
};

// One bound slot.
struct BoundSlot
{
    uint64_t key;
    void* object;  // 0x08
};

// Context whose slots are bound while it is held.
struct BindContext
{
    BoundSlot slots[16];       // 0x000
    uint32_t values[16];       // 0x100
    uint32_t count;            // 0x140
    uint8_t pad144[0x170 - 0x144];
    ContextOwner* owner;       // 0x170

    // Unbinds every slot.
    void Clear()
    {
        if (count)
        {
            uint32_t i = count - 1;
            do
            {
                slots[i].object = 0;
                values[i] = 0;
            } while (i--);
            count = 0;
        }
    }
};

// Holds a context and releases its owner's lock when the context is replaced.
struct BindContextHolder
{
    BindContext* context;

    BindContextHolder& FUN_141b75a30(BindContext* other);
};

// Switches to another context; the previous one is cleared and its lock released.
BindContextHolder& BindContextHolder::FUN_141b75a30(BindContext* other)
{
    BindContext* old = context;
    if (other != old)
    {
        context = other;
        if (old)
        {
            old->Clear();
            FUN_141b10bf0(old->owner->lock);
        }
    }
    return *this;
}
}   // namespace f4m_141b75a30

// @f4 0x141b75bf0
namespace f4m_141b75bf0 {
void FUN_141b41ed0(void* destination, void* source);

struct Object
{
    uint64_t value;
};

Object* FUN_141b75bf0(Object* object, Object* source)
{
    object->value = source->value;
    FUN_141b41ed0(&object->value + 1, &source->value + 1);
    return object;
}
}   // namespace f4m_141b75bf0

// @f4 0x141b75f40
namespace f4m_141b75f40 {
struct Arg1;

class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct Arg1
{
	char pad00[0x156];
	unsigned short u156;
	char pad158[0x8];
	BSFixedString k160;
	BSFixedString k168;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);

unsigned int FUN_141b75f40(void*, Arg1* apArg1)
{
	if (apArg1)
	{
	if (!apArg1->u156)
	{
	apArg1->k160.~BSFixedString();
	}
	apArg1->k168.~BSFixedString();
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(apArg1, false);
	}
	return 1;
}
}   // namespace f4m_141b75f40
