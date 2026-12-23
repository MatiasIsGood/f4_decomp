// src/f4staging/f4blk_1424f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1424f2030
namespace f4m_1424f2030 {
struct BSTTupleCharUint;  // BSTTuple<char*,uint>
class ScrapHeap;

// BSTArray<BSTTuple<char*,uint>, BSScrapArrayAllocator>
struct BSTTupleCharUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleCharUintArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<char*,uint>) */);
}
}   // namespace f4m_1424f2030

// @f4 0x1424f2070
namespace f4m_1424f2070 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0xb0>, public BSTArrayBase {
public:
    uint32_t FUN_1424f2070();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_1424f2070()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0xb0> > functor(this);
    return AddUninitialized(functor, oldCapacity, 16);
}
}   // namespace f4m_1424f2070

// @f4 0x1424f20b0
namespace f4m_1424f20b0 {
struct BSTSmartPointerMovementArbiterBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<MovementArbiter,BSTSmartPointerIntrusiveRefCount>
class ScrapHeap;

// BSTArray<BSTSmartPointer<MovementArbiter,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSTSmartPointerMovementArbiterBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerMovementArbiterBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<MovementArbiter,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1424f20b0

// @f4 0x1424f20f0
namespace f4m_1424f20f0 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity;
	char pad04[4];
	char local[N];
};

struct SmallArray
{
	BSTSmallArrayHeapAllocator<8> kAlloc;
	BSTArrayBase kBase;
};

uint32_t FUN_1424f20f0(SmallArray* apThis)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > kFunctor(&apThis->kAlloc);
	return apThis->kBase.AddUninitialized(kFunctor, apThis->kAlloc.capacity & 0x7fffffff, 8);
}
}   // namespace f4m_1424f20f0

// @f4 0x1424f2130
namespace f4m_1424f2130 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
public:
    uint32_t FUN_1424f2130();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_1424f2130()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_1424f2130

// @f4 0x1424f2170
namespace f4m_1424f2170 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_1424f2170(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 176); }
}   // namespace f4m_1424f2170

// @f4 0x1424f2180
namespace f4m_1424f2180 {
void FUN_141b119a0(void*, void*, void*, int);

void FUN_1424f2180(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b119a0(apArg1, apArg2, apArg3, 0xb0);
}
}   // namespace f4m_1424f2180

// @f4 0x1424f2190
namespace f4m_1424f2190 {
// Returns the argument unchanged.
int FUN_1424f2190(int value) { return value; }
}   // namespace f4m_1424f2190

// @f4 0x1424f21a0
namespace f4m_1424f21a0 {
struct ScratchHeap;

struct ScratchArray
{
    ScratchHeap* heap;
    void* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void FUN_1424f21a0(bool releaseStorage);
};

void FUN_141b114b0(ScratchArray* array);

void ScratchArray::FUN_1424f21a0(bool releaseStorage)
{
    if (entries)
    {
        if (releaseStorage)
            FUN_141b114b0(this);
        count = 0;
    }
}
}   // namespace f4m_1424f21a0

// @f4 0x1424f21d0
namespace f4m_1424f21d0 {
extern "C" {
void FUN_141b41e60(void* elem);
void FUN_141b11be0(void* arr);
}

struct _Elem_1424f21d0 {
    uint8_t raw[0x10];
    ~_Elem_1424f21d0() { FUN_141b41e60(this); }
};

struct _SmallArr_1424f21d0 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0xb0];
    };
    uint32_t size;

    _Elem_1424f21d0* Data() {
        return local ? (_Elem_1424f21d0*)inlineBuf : (_Elem_1424f21d0*)heapPtr;
    }

    static __forceinline void DestroyItems(_Elem_1424f21d0* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_Elem_1424f21d0();
            ++p;
        }
    }

    void ClearElements_1424f21d0(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void _SmallArr_1424f21d0::ClearElements_1424f21d0(bool freeMem) {
    if (Data()) {
        uint32_t n = size;
        _Elem_1424f21d0* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (freeMem) {
            FUN_141b11be0(this);
        }
        size = 0;
    }
}
}   // namespace f4m_1424f21d0

// @f4 0x1424f2260
namespace f4m_1424f2260 {
// The block of a BSTArray on the scrap heap: the heap, then the data.  src: RTTI (class key)
class BSScrapArrayAllocator {
public: // members
    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}

    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

// A reference-counted object deleted through its virtual destructor.
class ScrapArrayRefObject {
public: // members
    virtual ~ScrapArrayRefObject();

    volatile long refCount;
};

// A BSTArray of smart pointers on the scrap heap.
struct RefObjectScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b114b0(RefObjectScrapArray* array);  // frees the allocator's block

// src: reasoned name (releases every item, optionally frees the block, and empties the array)
void FUN_1424f2260(RefObjectScrapArray* array, bool freeMemory)
{
    ScrapArrayRefObject** entry = static_cast<ScrapArrayRefObject**>(array->allocator.data);
    if (entry) {
        if (array->base.size) {
            uint64_t remaining = array->base.size;
            do {
                ScrapArrayRefObject* object = *entry;
                if (object && _InterlockedDecrement(&object->refCount) == 0)
                    delete object;
                ++entry;
            } while (--remaining);
        }
        if (freeMemory)
            FUN_141b114b0(array);
        array->base.size = 0;
    }
}
}   // namespace f4m_1424f2260

// @f4 0x1424f22e0
namespace f4m_1424f22e0 {
struct RefObj_1424f22e0
{
    virtual void DeleteThis(int doFree);
    volatile long refCount;   // 0x08
};

struct PtrArray_1424f22e0
{
    unsigned int flags;       // 0x00, bit 31 = inline storage
    RefObj_1424f22e0* storage; // 0x08
    unsigned int count;       // 0x10
    RefObj_1424f22e0** Data() { return (flags >> 31) ? &storage : (RefObj_1424f22e0**)storage; }
    void FUN_141b11be0();
    void FUN_1424f22e0(bool freeStorage);
};

void PtrArray_1424f22e0::FUN_1424f22e0(bool freeStorage)
{
    if (Data())
    {
        unsigned int n = count;
        RefObj_1424f22e0** data = Data();
        for (unsigned int i = 0; i < n; ++i)
        {
            uintptr_t* slot = (uintptr_t*)&data[i];
            *slot &= ~(uintptr_t)1;
            RefObj_1424f22e0* p = (RefObj_1424f22e0*)*slot;
            if (p && _InterlockedDecrement(&p->refCount) == 0)
                p->DeleteThis(1);
        }
        if (freeStorage) FUN_141b11be0();
        count = 0;
    }
}
}   // namespace f4m_1424f22e0

// @f4 0x1424f2370
namespace f4m_1424f2370 {
struct RefCounted
{
    virtual void Destroy(uint32_t flags);
    long references;
};

struct TaggedReference
{
    uintptr_t value;

    void Release()
    {
        if (value &= ~uintptr_t(1))
        {
            RefCounted* object = reinterpret_cast<RefCounted*>(value);
            if (_InterlockedDecrement(&object->references) == 0)
            {
                object->Destroy(1);
            }
        }
    }
};

struct SmallReferenceArray
{
    uint32_t capacityAndStorage;
    union
    {
        TaggedReference* allocated;
        TaggedReference local[2];
    } entries;
    uint32_t count;

    TaggedReference* Data()
    {
        const uint32_t inlineStorage = capacityAndStorage >> 31;
        return inlineStorage ? entries.local : entries.allocated;
    }

    void FUN_1424f2370(bool freeStorage);
};

void FUN_141b11be0(SmallReferenceArray* array);


void SmallReferenceArray::FUN_1424f2370(bool freeStorage)
{
    if (Data())
    {
        const uint32_t entryCount = count;
        TaggedReference* entry = Data();
        if (entryCount)
        {
            size_t remaining = entryCount;
            do
            {
                entry->Release();
                ++entry;
            }
            while (--remaining);
        }
        if (freeStorage)
            FUN_141b11be0(this);
        count = 0;
    }

}
}   // namespace f4m_1424f2370

// @f4 0x1424f2400
namespace f4m_1424f2400 {
extern "C" void FUN_142563bb0(void* item);
extern "C" void FUN_141b138c0(void* q, void* page);

struct Item_1424f2400 {
    uint8_t data[28];

    ~Item_1424f2400() {
        FUN_142563bb0(this);
    }
};

struct Page_1424f2400 {
    Item_1424f2400 items[32];
    Page_1424f2400* next;
};

struct ChunkQueue_1424f2400 {
    uint64_t unk00;
    Page_1424f2400* head;
    Page_1424f2400** tailNext;
    Page_1424f2400* tail;
    Page_1424f2400* freeList;
    Item_1424f2400* headPtr;
    Item_1424f2400* curItem;
    uint32_t count;

    void PopFrontPage(Page_1424f2400* cur, Page_1424f2400* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_1424f2400::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1424f2400();
        Page_1424f2400* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_1424f2400* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1424f2400

// @f4 0x1424f2550
namespace f4m_1424f2550 {
extern "C" void FUN_142563e80(void* item);
extern "C" void FUN_141b138c0(void* q, void* page);

struct Item_1424f2550 {
    uint8_t data[168];

    ~Item_1424f2550() {
        FUN_142563e80(this);
    }
};

struct Page_1424f2550 {
    Item_1424f2550 items[32];
    Page_1424f2550* next;
};

struct ChunkQueue_1424f2550 {
    uint64_t unk00;
    Page_1424f2550* head;
    Page_1424f2550** tailNext;
    Page_1424f2550* tail;
    Page_1424f2550* freeList;
    Item_1424f2550* headPtr;
    Item_1424f2550* curItem;
    uint32_t count;

    void PopFrontPage(Page_1424f2550* cur, Page_1424f2550* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_1424f2550::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1424f2550();
        Page_1424f2550* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_1424f2550* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1424f2550

// @f4 0x1424f26a0
namespace f4m_1424f26a0 {
void FUN_142563bb0(void* item);
void FUN_1424f3020(void* allocator, bool flag);

// Destroys the current 0x1C-byte item (FUN_142563bb0) and steps the cursor (+0x30); past the end of the 0x380-byte
// block (+0x8) moves on with FUN_1424f3020. Lowers the count at +0x38 either way.
void FUN_1424f26a0(char** allocator, bool flag)
{
    FUN_142563bb0(allocator[6]);
    char* blockEnd = allocator[1] + 0x380;
    allocator[6] += 0x1C;
    if (allocator[6] >= blockEnd) {
        FUN_1424f3020(allocator, flag);
    }
    --*reinterpret_cast<uint32_t*>(allocator + 7);
}
}   // namespace f4m_1424f26a0

// @f4 0x1424f26f0
namespace f4m_1424f26f0 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x20];
	unsigned __int64 u30;
	unsigned int u38;
};

void FUN_142563e80(unsigned __int64);
void FUN_1424f30a0(Object*, unsigned int);

void FUN_1424f26f0(Object* apThis, unsigned char auiArg1)
{
	FUN_142563e80(apThis->u30);
	unsigned __int64 v0 = apThis->u8;
	apThis->u30 = apThis->u30 + 0xa8;
	if (apThis->u30 >= (v0 + 0x1500))
	{
	FUN_1424f30a0(apThis, (unsigned char)((unsigned char)auiArg1));
	}
	--apThis->u38;
}
}   // namespace f4m_1424f26f0

// @f4 0x1424f2740
namespace f4m_1424f2740 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_1424f2740();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_1424f2740()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_1424f2740

// @f4 0x1424f2750
namespace f4m_1424f2750 {
void FUN_141b11be0();

void FUN_1424f2750(void)
{
    FUN_141b11be0();
    return;
}
}   // namespace f4m_1424f2750

// @f4 0x1424f2760
namespace f4m_1424f2760 {
// Does nothing (an empty override or callback).
void FUN_1424f2760()
{
}
}   // namespace f4m_1424f2760

// @f4 0x1424f2770
namespace f4m_1424f2770 {
struct BSFixedString
{
    ~BSFixedString();
    uint8_t unknown000[0x10];
};

struct StringArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    BSFixedString* strings;
};

void FUN_1424f2770(StringArray* object, uint32_t index, uint32_t count)
{
    BSFixedString* base;
    if (object->flags & 0x80000000)
        base = (BSFixedString*)&object->strings;
    else
        base = object->strings;
    BSFixedString* current = base + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            current->BSFixedString::~BSFixedString();
            ++current;
            --remaining;
        } while (remaining != 0);
    }
}
}   // namespace f4m_1424f2770

// @f4 0x1424f27c0
namespace f4m_1424f27c0 {
// Base of reference-counted engine objects (NiRefObject).
class NiRefObject
{
public:
    virtual ~NiRefObject();

    long refCount;  // 0x08
};

// Smart pointer holding one reference (NiPointer).
struct RefObjectPointer
{
    NiRefObject* object;

    ~RefObjectPointer()
    {
        NiRefObject* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

// Array of smart pointers with its element block at 0x08.
struct RefObjectArray
{
    void* vtable;
    RefObjectPointer* items;  // 0x08

    void FUN_1424f27c0(uint32_t first, uint32_t count);
};

// Releases count elements starting at first.
void RefObjectArray::FUN_1424f27c0(uint32_t first, uint32_t count)
{
    RefObjectPointer* item = &items[first];
    for (uint32_t i = 0; i < count; ++i)
        item[i].~RefObjectPointer();
}
}   // namespace f4m_1424f27c0

// @f4 0x1424f2810
namespace f4m_1424f2810 {
struct HkObject_1424f2810
{
    virtual void Destroy(uint32_t flags);

    volatile long refCount;
};

struct HkArray_1424f2810
{
    uint32_t flags;                 // 0x00 (top bit: inline storage)
    uint32_t pad04;
    uint64_t slots[1];              // 0x08 (inline storage, or a pointer when the top bit of flags is clear)

    void FUN_1424f2810(uint32_t first, uint32_t count);
};

void HkArray_1424f2810::FUN_1424f2810(uint32_t first, uint32_t count)
{
    uint64_t* base = (flags & 0x80000000) ? slots : *(uint64_t**)&slots[0];
    uint64_t* p = base + first;
    for (uint32_t i = 0; i < count; ++i)
    {
        *p &= ~1ULL;
        HkObject_1424f2810* o = (HkObject_1424f2810*)*p;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->Destroy(1);
        ++p;
    }
}
}   // namespace f4m_1424f2810

// @f4 0x1424f2870
namespace f4m_1424f2870 {
class MovementArbiter {
public:
    virtual ~MovementArbiter();
    long refCount;
};

class MovementControllerAI {
public:
    class ActiveArbiterSmartPtr {
        uintptr_t taggedArbiter;
    public:
        ~ActiveArbiterSmartPtr() {
            taggedArbiter &= ~uintptr_t(1);
            MovementArbiter* arbiter = reinterpret_cast<MovementArbiter*>(taggedArbiter);
            if (arbiter && _InterlockedDecrement(&arbiter->refCount) == 0)
                delete arbiter;
        }
    };
};

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() {
        return (capacity & 0x80000000u) ? local : heap;
    }
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template <>
// src: PC_PDB_2019 0x1424f2870
void BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16> >::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    MovementControllerAI::ActiveArbiterSmartPtr* first = static_cast<MovementControllerAI::ActiveArbiterSmartPtr*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~ActiveArbiterSmartPtr();
}
}   // namespace f4m_1424f2870

// @f4 0x1424f28d0
namespace f4m_1424f28d0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_1424f28d0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1424f28d0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 16);
}
}   // namespace f4m_1424f28d0

// @f4 0x1424f2910
namespace f4m_1424f2910 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1424f2910 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_1424f2910(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1424f2910::FUN_1424f2910(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1424f2910

// @f4 0x1424f2950
namespace f4m_1424f2950 {
extern const void* const DAT_142c4b9d0[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayFor8ByteEntries_1424f2950(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_142c4b9d0, fields};
    return FUN_141b10d50(reinterpret_cast<BSTArrayBase*>(fields + 0x10), callback, count, 0x8);
}
}   // namespace f4m_1424f2950

// @f4 0x1424f2990
namespace f4m_1424f2990 {
extern const void* const DAT_142c52e70[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayFor8ByteEntries_1424f2990(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_142c52e70, fields};
    return FUN_141b10d50(reinterpret_cast<BSTArrayBase*>(fields + 0x18), callback, count, 0x8);
}
}   // namespace f4m_1424f2990

// @f4 0x1424f29d0
namespace f4m_1424f29d0 {
class DispatchInterface1424f29d0_17 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1424f29d0_27 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1424f29d0_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1424f29d0_41 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t FUN_1424f29d0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = (*reinterpret_cast<const uint64_t*>(arg1) & 0xfffffffffffffffeULL);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    reinterpret_cast<DispatchInterface1424f29d0_17*>((value2 & 0xfffffffffffffffeULL))->Invoke();
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    reinterpret_cast<DispatchInterface1424f29d0_27*>((value5 & 0xfffffffffffffffeULL))->Invoke();
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1);
    reinterpret_cast<DispatchInterface1424f29d0_34*>((value8 & 0xfffffffffffffffeULL))->Invoke();
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arg1);
    reinterpret_cast<DispatchInterface1424f29d0_41*>((value11 & 0xfffffffffffffffeULL))->Invoke();
    return 1;
}
}   // namespace f4m_1424f29d0

// @f4 0x1424f2a20
namespace f4m_1424f2a20 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_1424f2a20(char* apThis, uint32_t auiDest, uint32_t auiSource, uint32_t auiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, auiDest, auiSource, auiCount, 0x10);
}
}   // namespace f4m_1424f2a20

// @f4 0x1424f2a50
namespace f4m_1424f2a50 {
// The inline-buffer block of a BSTArray: bit 31 of the first field marks the inline buffer.  src: RTTI (the functor's
// class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;
    uint32_t unused4;
    union {
        void* heap;
        char local[N];
    };
    uint32_t GetCapacity() const
    {
        return capacityAndFlag & 0x7FFFFFFF;
    }
    void* GetData()
    {
        if (capacityAndFlag & 0x80000000) {
            return local;
        }
        return heap;
    }
};

struct Array_1424f2a50 : public BSTSmallArrayHeapAllocator<0xB0>, public BSTArrayBase {
};

// Moves `count` 16-byte items of an array with a 0xB0-byte inline buffer from index `source` to index `target`.
void FUN_1424f2a50(Array_1424f2a50* array, uint32_t target, uint32_t source, uint32_t count)
{
    array->MoveItems(array->GetData(), target, source, count, 0x10);
}
}   // namespace f4m_1424f2a50

// @f4 0x1424f2a90
namespace f4m_1424f2a90 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8_1424f2a90(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(items, dest, source, count, 0x8);
}
}   // namespace f4m_1424f2a90

// @f4 0x1424f2ad0
namespace f4m_1424f2ad0 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8_1424f2ad0(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(items, dest, source, count, 0x8);
}
}   // namespace f4m_1424f2ad0

// @f4 0x1424f2bd0
namespace f4m_1424f2bd0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct StaticObject {
    void* vtable;
};

extern int DAT_1465946c4;
extern uint32_t DAT_1465946d0;
extern StaticObject DAT_1465946c8;
extern char DAT_14302f038;
extern void DAT_142c02350();

void FUN_142936bcc(void (*function)());

static inline int BeginInit(int* flag)
{
    int state = *flag;
    if (state != 2) {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(flag), 1, 0);
        if (state == 1) {
            unsigned int tries = 0;
            do {
                unsigned long delay;
                if (tries < 10000) {
                    ++tries;
                    delay = 0;
                } else {
                    delay = 1;
                }
                Sleep(delay);
                state = *flag;
            } while (state == 1);
        }
    }
    return state;
}

// Returns a lazily constructed static object, guarded by a spin-wait initialisation flag.
StaticObject* FUN_1424f2bd0()
{
    int state = BeginInit(&DAT_1465946c4);
    if ((DAT_1465946d0 & 1) == 0) {
        DAT_1465946d0 |= 1;
        DAT_1465946c8.vtable = &DAT_14302f038;
        FUN_142936bcc(DAT_142c02350);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_1465946c4 = 2;
    }
    return &DAT_1465946c8;
}
}   // namespace f4m_1424f2bd0

// @f4 0x1424f2d10
namespace f4m_1424f2d10 {
// src: PC_PDB_2019 0x1424f2d10
struct BSFixedString {
    ~BSFixedString();
};

struct IMovementInterface {
};

struct MoveElement {
    BSFixedString key;
    IMovementInterface* iface;
};

// Stand-in for BSTArray<BSTTuple<BSFixedString, IMovementInterface*>, BSTSmallArrayHeapAllocator<176>>.
// The high bit of flags selects the inline buffer at +8; otherwise +8 holds the heap pointer.
struct ArrayStorage {
    uint32_t flags;
    uint32_t reserved;
    union {
        MoveElement* data;
        uint8_t buffer[176];
    };
    BSTArrayBase base;

    MoveElement* DataShift() const { return (flags >> 31) ? (MoveElement*)buffer : data; }
    MoveElement* DataBit() const { return (flags & 0x80000000) ? (MoveElement*)buffer : data; }

    void FUN_1424f2d10(unsigned int aiIndex, unsigned int aiHowMany);
};

void ArrayStorage::FUN_1424f2d10(unsigned int aiIndex, unsigned int aiHowMany)
{
    const uint32_t size = base.size;
    if (aiHowMany == size) {
        if (DataShift()) {
            MoveElement* q = DataShift();
            for (uint32_t i = 0; i < size; ++i) {
                q->~MoveElement();
                ++q;
            }
            base.size = 0;
        }
    } else {
        MoveElement* q = DataBit() + aiIndex;
        for (uint32_t i = 0; i < aiHowMany; ++i) {
            q->~MoveElement();
            ++q;
        }
        const uint32_t count = base.size - aiIndex - aiHowMany;
        base.MoveItems(DataBit(), aiIndex, aiIndex + aiHowMany, count, sizeof(MoveElement));
        base.size -= aiHowMany;
    }
}
}   // namespace f4m_1424f2d10

// @f4 0x1424f2e20
namespace f4m_1424f2e20 {
void FUN_1424f2e20(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x10);
    base->size -= count;
}
}   // namespace f4m_1424f2e20

// @f4 0x1424f2e80
namespace f4m_1424f2e80 {
class MovementAgent {
public:
    virtual ~MovementAgent();
    long refCount;
};

class MovementControllerAI {
public:
    class ActiveAgentSmartPtr {
        uintptr_t taggedAgent;
    public:
        ~ActiveAgentSmartPtr() {
            taggedAgent &= ~uintptr_t(1);
            MovementAgent* agent = reinterpret_cast<MovementAgent*>(taggedAgent);
            if (agent && _InterlockedDecrement(&agent->refCount) == 0)
                delete agent;
        }
    };
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    } Buffer;
    void* GetData() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    void RemoveFast(unsigned aiIndex, unsigned aiHowMany);
};

typedef MovementControllerAI::ActiveAgentSmartPtr ActiveAgentSmartPtr;

template<>
// src: PC_PDB_2019 0x1424f2e80
void BSTArray<ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8> >::RemoveFast(unsigned aiIndex, unsigned aiHowMany)
{
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    ActiveAgentSmartPtr* item = static_cast<ActiveAgentSmartPtr*>(GetData()) + aiIndex;
    for (unsigned i = 0; i < aiHowMany; ++i, ++item)
        item->~ActiveAgentSmartPtr();
    const unsigned sourceIndex = size - moved;
    MoveItems(GetData(), aiIndex, sourceIndex, moved, sizeof(ActiveAgentSmartPtr));
    size -= aiHowMany;
}
}   // namespace f4m_1424f2e80

// @f4 0x1424f2f50
namespace f4m_1424f2f50 {
struct Reference;
struct ReferenceDispatch
{
    void (*destroy)(Reference* reference, uint32_t flags);
};

struct Reference
{
    const ReferenceDispatch* dispatch;
    volatile long references;
};

struct TaggedReference
{
    uintptr_t value;

    void Release()
    {
        value &= ~uintptr_t(1);
        Reference* reference = reinterpret_cast<Reference*>(value);
        if (reference && !_InterlockedDecrement(&reference->references))
        {
            reference->dispatch->destroy(reference, 1);
        }
    }
};

struct ReferenceArray
{
    uint32_t capacityFlags;
    union
    {
        TaggedReference* heapEntries;
        TaggedReference inlineEntries[2];
    };
    uint32_t size;

    TaggedReference* GetEntries()
    {
        return (capacityFlags & 0x80000000) ? inlineEntries : heapEntries;
    }

    void FUN_1424f2f50(uint32_t first, uint32_t count);
};

void FUN_141b10d10(uint32_t* size, TaggedReference* entries, uint32_t destination,
                   uint32_t source, uint32_t count, uint32_t elementSize);

void ReferenceArray::FUN_1424f2f50(uint32_t first, uint32_t count)
{
    const uint32_t tail = size - first - count;
    const uint32_t moveCount = tail < count ? tail : count;
    TaggedReference* entry = &GetEntries()[first];
    if (count)
    {
        size_t remaining = count;
        do
        {
            entry->Release();
            ++entry;
        }
        while (--remaining);
    }
    const uint32_t source = size - moveCount;
    FUN_141b10d10(&size, GetEntries(), first, source, moveCount, sizeof(TaggedReference));
    size -= count;
}
}   // namespace f4m_1424f2f50
