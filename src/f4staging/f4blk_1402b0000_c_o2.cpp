// src/f4staging/f4blk_1402b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1402bc0a0
namespace f4m_1402bc0a0 {
uint64_t FUN_141b41d40(uint64_t, uint32_t);

uint64_t FUN_1402bc0a0(uint64_t arg1)
{
    FUN_141b41d40(arg1, 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
    return arg1;
}
}   // namespace f4m_1402bc0a0

// @f4 0x1402bc330
namespace f4m_1402bc330 {
struct Object
{
	volatile unsigned __int64 u0;
	char pad08[0x44];
	volatile unsigned int u4c;
	char pad50[0x3c];
	volatile unsigned int u8c;
};


Object* FUN_1402bc330(Object* apThis)
{
	apThis->u4c = 0x3f800000;
	apThis->u0 = 0;
	apThis->u8c = 0x3f800000;
	return apThis;
}
}   // namespace f4m_1402bc330

// @f4 0x1402bc350
namespace f4m_1402bc350 {
// Returns the object itself.
void* FUN_1402bc350(void* self) { return self; }
}   // namespace f4m_1402bc350

// @f4 0x1402bc360
namespace f4m_1402bc360 {
struct FUN_1402bc360_Object;
void FUN_1416a3850(FUN_1402bc360_Object* object, void* arg, const __m128* position);

// Reasoned: sets the position (0x30) then finishes the setup.
struct FUN_1402bc360_Object
{
    FUN_1402bc360_Object* FUN_1402bc360(void* arg, const __m128* position);

    uint8_t unk00[0x30];
    __m128  position; // 0x30
};

FUN_1402bc360_Object* FUN_1402bc360_Object::FUN_1402bc360(void* arg, const __m128* pos)
{
    position = *pos;
    FUN_1416a3850(this, arg, pos);
    return this;
}
}   // namespace f4m_1402bc360

// @f4 0x1402bc390
namespace f4m_1402bc390 {
struct NiNode;  // NiNode
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<NiNode*, BSScrapArrayAllocator>
struct NiNodePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1402bc390();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void NiNodePtrArrayScrap::FUN_1402bc390()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1402bc390

// @f4 0x1402bc3c0
namespace f4m_1402bc3c0 {
struct BSDismember_DismemberCSData;  // BSDismember::DismemberCSData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSDismember::DismemberCSData*, BSTArrayHeapAllocator>
struct BSDismember_DismemberCSDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1402bc3c0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSDismember_DismemberCSDataPtrArray::FUN_1402bc3c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1402bc3c0

// @f4 0x1402bc400
namespace f4m_1402bc400 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1402bc400();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1402bc400()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1402bc400

// @f4 0x1402bc430
namespace f4m_1402bc430 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefCounted_1402bc430
{
public:
    virtual void Unused();
    virtual void Destroy();         // vtable slot 1
    long refCount;                  // 0x08
};

struct Element_1402bc430
{
    RefCounted_1402bc430* object;   // 0x00
    char pad[0xb8];

    ~Element_1402bc430() throw()
    {
        RefCounted_1402bc430* obj = object;
        if (obj && AtomicDecrement(&obj->refCount) == 0)
            obj->Destroy();
    }
};

class Allocator_FUN_141b11790
{
public:
    ~Allocator_FUN_141b11790() throw();
    void FUN_141b11720() throw();

    void* data;
    uint32_t capacity;
    uint32_t pad;
};

struct Base_FUN_141b10fc0 : public BSTArrayBase
{
    ~Base_FUN_141b10fc0() throw();
};

class RefArray_FUN_1402bc430 : public Allocator_FUN_141b11790, public Base_FUN_141b10fc0
{
public:
    ~RefArray_FUN_1402bc430() throw();
};

RefArray_FUN_1402bc430::~RefArray_FUN_1402bc430() throw()
{
    Element_1402bc430* entry = static_cast<Element_1402bc430*>(data);
    if (entry)
    {
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
                entry->~Element_1402bc430();
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        FUN_141b11720();
        size = 0;
    }
}
}   // namespace f4m_1402bc430

// @f4 0x1402bc4b0
namespace f4m_1402bc4b0 {
struct RefBase_1402bc4b0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1402bc4b0 { RefBase_1402bc4b0* obj; };

struct ScrapArr_1402bc4b0 {
    Elem_1402bc4b0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_1402bc4b0();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1402bc4b0::FUN_1402bc4b0() {
    Elem_1402bc4b0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_1402bc4b0

// @f4 0x1402bc690
namespace f4m_1402bc690 {
class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

struct Node {
    BSFixedString keys[6];
    void* children[7];
    uint32_t count;
};

struct FreeNode {
    uint64_t pad[6];
    FreeNode* next;
};

class Tree {
public:
    void Clear();
    uint64_t pad0;
    uint32_t field_8;
    uint32_t field_c;
    Node* root;
    FreeNode* freeList;
};

void FUN_1402b7fe0(Tree* t, void** child, uint32_t* out, bool flag);
void FUN_141b138c0(Tree* t, void* node);
void FUN_141b13890(Tree* t);

void Tree::Clear()
{
    Node* r = root;
    if (r) {
        uint32_t c = r->count;
        if (c) {
            void** child = r->children;
            BSFixedString* key = r->keys;
            uint32_t out;
            do {
                FUN_1402b7fe0(this, child, &out, true);
                key->~BSFixedString();
                ++child;
                ++key;
                --c;
            } while (c);
            FUN_1402b7fe0(this, child, &out, true);
        }
        FUN_141b138c0(this, r);
        field_c -= 6;
    }
    (&root)[0] = nullptr;
    for (FreeNode* fn = freeList; fn; ) {
        FreeNode* cur = fn;
        fn = fn->next;
        FUN_141b138c0(this, cur);
    }
    field_8 = 0;
    FUN_141b13890(this);
}
}   // namespace f4m_1402bc690

// @f4 0x1402bc7a0
namespace f4m_1402bc7a0 {
// The page allocator of an object arena: pages from the game heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaHeapAlloc {
    // BSTObjectArenaHeapAlloc::Deallocate  // src: PC_PDB_2019 0x141b137e0
    void Deallocate(void* block) const;
};

// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A pointer that holds a reference to a Gamebryo object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    T* object;
};

// src: PC_PDB_2019 (class name)
class NiAVObject : public NiRefObject {
};
// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    typedef T value_type;

    ~BSTObjectArena();

    void ClearFront(bool freePages);
    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::ClearFront(bool freePages)
{
    front->~T();
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<T*>(link)) {
        Page* next = *link;
        if (page == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(page);
            head = next;
        } else {
            *link = this->freePages;
            this->freePages = head;
            head = next;
        }
    }
    --size;
}

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::Clear(bool freePages)
{
    while (size) {
        ClearFront(freePages);
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}

// Frees every item and page.  src: PC_PDB_2019 0x1402bc7a0
template <>
BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace f4m_1402bc7a0

// @f4 0x1402bc8b0
namespace f4m_1402bc8b0 {
struct Slot56_1402bc8b0 {
    uint64_t f0, f1, f2, f3, f4, f5, f6;
};

struct Block_1402bc8b0 {
    Slot56_1402bc8b0 slots[0x380 / 0x38];
    Block_1402bc8b0* next;
};

struct BlockQueue_1402bc8b0 {
    Block_1402bc8b0* head;
    Block_1402bc8b0** tailPtr;
    Block_1402bc8b0* tail;
    Block_1402bc8b0* freeList;
    Slot56_1402bc8b0* writeCur;
    Slot56_1402bc8b0* readCur;
    uint32_t count;

    void FUN_141b137e0(Block_1402bc8b0* blk);
    inline void pop_block() {
        Block_1402bc8b0* blk = head;
        Block_1402bc8b0* next = blk->next;
        if (blk == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        FUN_141b137e0(blk);
        head = next;
    }
    void FUN_1402bc8b0();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_1402bc8b0::FUN_1402bc8b0() {
    while (count != 0) {
        ++readCur;
        Slot56_1402bc8b0* end = reinterpret_cast<Slot56_1402bc8b0*>(&head->next);
        if (readCur >= end) {
            Block_1402bc8b0* next = *reinterpret_cast<Block_1402bc8b0**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            FUN_141b137e0(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_1402bc8b0* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        FUN_141b137e0(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_1402bc8b0* next = freeList->next;
        FUN_141b137e0(freeList);
        freeList = next;
    }
}
}   // namespace f4m_1402bc8b0

// @f4 0x1402bc9b0
namespace f4m_1402bc9b0 {
struct RefObj_1402bc9b0 {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_1402bc9b0 {
    RefObj_1402bc9b0* ptr;
    ~QueueElem_1402bc9b0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_1402bc9b0 {
    QueueElem_1402bc9b0 items[16];
    QueuePage_1402bc9b0* next;
};

struct PagedQueue_1402bc9b0 {
    QueuePage_1402bc9b0* headPage;
    QueuePage_1402bc9b0** tailNextPtr;
    QueuePage_1402bc9b0* tailPage;
    QueuePage_1402bc9b0* freePages;
    QueueElem_1402bc9b0* writePtr;
    QueueElem_1402bc9b0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_1402bc9b0* queue, QueuePage_1402bc9b0* page);

inline void PagedQueue_1402bc9b0::ReleaseHeadPage(bool freeMem) {
    QueuePage_1402bc9b0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue_1402bc9b0(PagedQueue_1402bc9b0* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_1402bc9b0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 16) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_1402bc9b0* next = q->freePages->next;
        FUN_141b137e0(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_1402bc9b0

// @f4 0x1402bcad0
namespace f4m_1402bcad0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct TableEntry
{
    uint32_t key;
    void* value;
    TableEntry* next;
};
void FUN_1402bf730(const uint32_t* key, void** value);

struct ScatterTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    TableEntry* endMarker;
    void* allocator;
    TableEntry* entries;

    void FUN_1402bcad0();
};

inline void FreeTableEntries(TableEntry* entries)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, entries, false);
}

void ScatterTable::FUN_1402bcad0()
{
    TableEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                uint32_t key = entry->key;
                FUN_1402bf730(&key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        FreeTableEntries(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeIndex = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        freeIndex = 0;
    }
}
}   // namespace f4m_1402bcad0

// @f4 0x1402bcc70
namespace f4m_1402bcc70 {
extern "C" void FUN_141b11790(void* self);
// src: PC_PDB_2019 0x1402bcc70
void FUN_1402bcc70(void* self) { FUN_141b11790(self); }
}   // namespace f4m_1402bcc70

// @f4 0x1402bcc80
namespace f4m_1402bcc80 {
// Object whose vtable is installed here (src: RTTI BSTArrayBase::IAllocatorFunctor).
struct BSTArrayBase_IAllocatorFunctor {
    const void* const* vtable;
};

// vtable of BSTArrayBase::IAllocatorFunctor (src: RTTI .?AUIAllocatorFunctor@BSTArrayBase@@)
extern const void* const DAT_142c496c8[];

// src: RTTI (constructor of BSTArrayBase::IAllocatorFunctor with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSTArrayBase_IAllocatorFunctor_1402bcc80(BSTArrayBase_IAllocatorFunctor* object)
{
    object->vtable = DAT_142c496c8;
}
}   // namespace f4m_1402bcc80

// @f4 0x1402bcc90
namespace f4m_1402bcc90 {
extern "C" void FUN_141b10fc0(void* base);        // BSTArrayBase::~BSTArrayBase
extern "C" void FUN_141b111f0(void* allocator);   // BSTArrayHeapAllocator::Deallocate
extern "C" void FUN_141b11250(void* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
extern "C" void FUN_141b96670(void* object);      // NiExtraData::~NiExtraData

struct NiAVObject_1402bcc90 {
    virtual void unk00();
    virtual void Release();
    volatile long refCount;  // 0x08
};

struct LimbArray_1402bcc90 {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

class BSDismembermentExtraData {
public:
    virtual ~BSDismembermentExtraData();  // src: PC_PDB_2019 0x1402bcc90
    char basePad[0x10];                   // vftable at 0, NiExtraData part up to 0x18
    LimbArray_1402bcc90 limbs[16];        // 0x18, 16 * 0x18
};

// src: PC_PDB_2019 0x1402bcc90
BSDismembermentExtraData::~BSDismembermentExtraData()
{
    LimbArray_1402bcc90* array = limbs + 16;
    int index = 15;

    do {
        --array;
        NiAVObject_1402bcc90** buffer = static_cast<NiAVObject_1402bcc90**>(array->allocator.data);

        if (buffer != nullptr) {
            uint32_t count = array->base.size;
            if (count != 0) {
                uint64_t i = count;
                do {
                    NiAVObject_1402bcc90* object = *buffer;
                    if (object != nullptr) {
                        uint32_t newRefCount = _InterlockedDecrement(&object->refCount);
                        if (newRefCount == 0)
                            object->Release();
                    }
                    ++buffer;
                } while (--i != 0);
            }
            FUN_141b111f0(&array->allocator);
            array->base.size = 0;
        }

        FUN_141b10fc0(&array->base);
        FUN_141b11250(&array->allocator);
    } while (--index >= 0);

    FUN_141b96670(this);
}
}   // namespace f4m_1402bcc90

// @f4 0x1402bcd50
namespace f4m_1402bcd50 {
extern "C" void* DAT_142c6afd8;
extern "C" void FUN_141b96670(void* self);

struct BSShaderMaterialExtraData_1402bcd50 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void FUN_1402bcd50(BSShaderMaterialExtraData_1402bcd50* self)
{
    self->vtable = &DAT_142c6afd8;
    void* p = self->unk18;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        typedef void (*Deleter)(void*, int);
        Deleter fn = reinterpret_cast<Deleter>(vtbl[0]);
        fn(p, 1);
    }
    self->unk18 = nullptr;
    FUN_141b96670(self);
}
}   // namespace f4m_1402bcd50
