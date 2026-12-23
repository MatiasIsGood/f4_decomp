// src/f4staging/f4blk_1403d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1403d4010
namespace f4m_1403d4010 {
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

    void FUN_1403d4010();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1403d4010()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1403d4010

// @f4 0x1403d4040
namespace f4m_1403d4040 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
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
class bhkNPCollisionObjectBase : public NiRefObject
{
};

// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// The block of a BSTArray taken from a thread's scrap heap.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    uint64_t unk00;
    void* data;
    uint32_t capacity;
};

void FUN_141b10fc0(BSTArrayBase* base);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x1403d4040
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    FUN_141b10fc0(this);
}

template BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, uint32_t>, BSScrapArrayAllocator>::~BSTArray();
}   // namespace f4m_1403d4040

// @f4 0x1403d40b0
namespace f4m_1403d40b0 {
struct RefBase_1403d40b0 {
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

struct Elem_1403d40b0 { RefBase_1403d40b0* obj; uint64_t unk08; uint64_t unk10; };

struct ScrapArr_1403d40b0 {
    Elem_1403d40b0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_1403d40b0();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1403d40b0::FUN_1403d40b0() {
    Elem_1403d40b0* p = data;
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
}   // namespace f4m_1403d40b0

// @f4 0x1403d4120
namespace f4m_1403d4120 {
struct LOADED_CELL_DATA_AnimatedRefObject;  // LOADED_CELL_DATA::AnimatedRefObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1403d4120();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void LOADED_CELL_DATA_AnimatedRefObjectArray::FUN_1403d4120()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1403d4120

// @f4 0x1403d4160
namespace f4m_1403d4160 {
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

    void FUN_1403d4160();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1403d4160()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1403d4160

// @f4 0x1403d4190
namespace f4m_1403d4190 {
struct RefBase_1403d4190 {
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

struct Elem_1403d4190 { RefBase_1403d4190* obj; };

struct ScrapArr_1403d4190 {
    Elem_1403d4190* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_1403d4190();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1403d4190::FUN_1403d4190() {
    Elem_1403d4190* p = data;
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
}   // namespace f4m_1403d4190

// @f4 0x1403d4200
namespace f4m_1403d4200 {
struct HandleRefObject
{
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    long packedRefCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

struct ObjectReference
{
    void* formVtable;
    void* formOwner;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t formType;
    HandleRefObject handleRef;
};

struct ReferenceArray
{
    ObjectReference** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;
};

void FUN_141b111f0(ReferenceArray* array);
void FUN_141b10fc0(uint32_t* size);
void FUN_141b11250(ReferenceArray* array);

void FUN_1403d4200(ReferenceArray* array)
{
    ObjectReference** entry = array->entries;
    if (entry)
    {
        if (uint32_t count = array->size)
        {
            size_t remaining = count;
            do
            {
                ObjectReference* reference = *entry;
                if (reference)
                {
                    reference->handleRef.Release();
                }
                ++entry;
            } while (--remaining);
        }
        FUN_141b111f0(array);
        array->size = 0;
    }

    FUN_141b10fc0(&array->size);
    FUN_141b11250(array);
}
}   // namespace f4m_1403d4200

// @f4 0x1403d42f0
namespace f4m_1403d42f0 {
// src: PC_PDB_2019 0x1403d42f0
struct BSTObjectArenaScrapAllocBase {
    void* m_heap;
    ~BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void Deallocate(void*) const throw();
};
extern "C" void FUN_1403cd720(void* self, void* node, void* functor, bool flag) throw();
namespace {
    struct NoOpFunctor {};
    struct Entry { char pad[0xa0]; void* next; };
    struct Node {
        char pad[0xa0];
        void* children[11];
        unsigned int count;
    };
    struct TreePolicy : BSTObjectArenaScrapAlloc {
        unsigned int m_scrapCount;
        unsigned int m_count;
        Node* m_root;
        void* m_scrap;
        ~TreePolicy() throw();
    };
    TreePolicy::~TreePolicy() throw() {
        Node* root = m_root;
        if (root) {
            unsigned int count = root->count;
            if (count) {
                struct ChildRef { void** p; } child = { root->children };
                NoOpFunctor functor;
                do {
                    FUN_1403cd720(this, child.p, &functor, true);
                    ++child.p;
                    --count;
                } while (count);
                FUN_1403cd720(this, child.p, &functor, true);
            }
            Deallocate(root);
            m_count -= 10;
        }
        m_root = 0;
        void** pScrap = &m_scrap;
        if (*pScrap) {
            void* scrap = *pScrap;
            do {
                void* cur = scrap;
                scrap = ((Entry*)scrap)->next;
                Deallocate(cur);
            } while (scrap);
        }
        m_scrapCount = 0;
    }
}
}   // namespace f4m_1403d42f0

// @f4 0x1403d44d0
namespace f4m_1403d44d0 {
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Page_1403d44d0 {
    uint64_t items[64];
    Page_1403d44d0* next;
};

struct ChunkQueue_1403d44d0 {
    uint64_t unk00;
    Page_1403d44d0* head;
    Page_1403d44d0** tailNext;
    Page_1403d44d0* tail;
    Page_1403d44d0* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;

    void PopFrontPage(Page_1403d44d0* cur, Page_1403d44d0* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b138c0(this, cur);
        head = next;
    }

    ~ChunkQueue_1403d44d0();
};

// Drains remaining uint64 items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_1403d44d0::~ChunkQueue_1403d44d0() {
    while (count != 0) {
        Page_1403d44d0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[64]) {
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
        Page_1403d44d0* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_1403d44d0

// @f4 0x1403d45f0
namespace f4m_1403d45f0 {
// FUN_1403d45f0  // src: PC_PDB_2019 0x1403d45f0
// BSTObjectArena<CollectedObjectData, BSTObjectArenaScrapAlloc, 64>::~BSTObjectArena

extern "C" void FUN_1403023b0(void* arena);
extern "C" void FUN_1403d49f0(void* arena);
extern "C" void FUN_1403d4b20(void* arena);
extern "C" void FUN_141b138c0(void* arena, void* block);
extern "C" void FUN_141b13890(void* arena);

struct ArenaPage
{
    char cBuffer[0x3000];
    ArenaPage* pNext;
};

struct CollectedObjectArena
{
    void* pScrapAlloc;            // 0x00 BSTObjectArenaScrapAlloc
    ArenaPage* pHead;             // 0x08
    ArenaPage** ppTail;           // 0x10
    ArenaPage* pCurr;             // 0x18
    ArenaPage* pAvail;            // 0x20
    char* pCurrAddPos;            // 0x28
    char* pCurrHeadPos;           // 0x30
    unsigned int Size;            // 0x38

    void Deallocate(ArenaPage* page)
    {
        FUN_141b138c0(this, page);
    }
};

void FUN_1403d45f0(CollectedObjectArena* aArena)
{
    if (aArena->Size != 0)
    {
        ArenaPage** p_pHead = &aArena->pHead;
        do
        {
            char* pCurrHeadPos = aArena->pCurrHeadPos;
            FUN_1403d49f0(pCurrHeadPos + 0x80);
            FUN_1403023b0(pCurrHeadPos + 0x40);
            FUN_1403d4b20(pCurrHeadPos);

            ArenaPage* pPage = *p_pHead;
            aArena->pCurrHeadPos += 0xC0;
            if (aArena->pCurrHeadPos >= (char*)&pPage->pNext)
            {
                ArenaPage* pNextPage = pPage->pNext;
                if (pPage == aArena->pCurr)
                {
                    aArena->pCurrAddPos = nullptr;
                    aArena->pCurrHeadPos = nullptr;
                    aArena->ppTail = p_pHead;
                    aArena->pCurr = nullptr;
                }
                else
                {
                    aArena->pCurrHeadPos = (char*)pNextPage;
                }
                aArena->Deallocate(pPage);
                *p_pHead = pNextPage;
            }
        } while (--aArena->Size != 0);
    }

    ArenaPage** v9 = &aArena->pHead;
    while (aArena->pHead != nullptr)
    {
        ArenaPage* pNextPage = aArena->pHead->pNext;
        if (aArena->pHead == aArena->pCurr)
        {
            aArena->pCurrAddPos = nullptr;
            aArena->pCurrHeadPos = nullptr;
            aArena->ppTail = v9;
            aArena->pCurr = nullptr;
        }
        else
        {
            aArena->pCurrHeadPos = (char*)pNextPage;
        }
        aArena->Deallocate(aArena->pHead);
        aArena->pHead = pNextPage;
    }

    aArena->pCurr = nullptr;
    aArena->pCurrAddPos = nullptr;
    aArena->pCurrHeadPos = nullptr;
    aArena->ppTail = v9;
    if (aArena->pAvail != nullptr)
    {
        ArenaPage* pNext;
        do
        {
            pNext = aArena->pAvail->pNext;
            aArena->Deallocate(aArena->pAvail);
            aArena->pAvail = pNext;
        } while (aArena->pAvail != nullptr);
    }
    FUN_141b13890(aArena);
}
}   // namespace f4m_1403d45f0

// @f4 0x1403d4730
namespace f4m_1403d4730 {
// BSTObjectArena<hknpBodyCinfo,BSTObjectArenaScrapAlignAlloc<16>,32>::~BSTObjectArena  // src: PDB 1.10.155

extern "C" void FUN_1414b01c0(void* aString);                    // hkStringPtr::~hkStringPtr // src: PDB 1.10.155
extern "C" void FUN_141b14580(void* aHeap, void* aBlock);        // ScrapHeap::Deallocate // src: PDB 1.10.155
extern "C" void FUN_141b13890(void* aArena);                     // BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase // src: PDB 1.10.155

struct ArenaPage
{
    char cBuffer[0xC00];
    ArenaPage* pNext;
};

struct RefCountedObject
{
    void** pVTable;  // 0x00
    union {
        volatile long m_memSizeAndRefCount;  // 0x08
        struct {
            unsigned short m_refCount;  // 0x08
            unsigned short m_memSize;   // 0x0a
        };
    };
};

struct ArenaElement
{
    char _pad00[0x20];
    char m_stringPtr[8];  // hkStringPtr // src: PDB 1.10.155
    char _pad28[0x30];
    RefCountedObject* m_refObject;  // 0x58
};

struct BodyCinfoArena
{
    void* pScrapHeap;             // 0x00 BSTObjectArenaScrapAlignAlloc<16>
    ArenaPage* pHead;             // 0x08
    ArenaPage** ppTail;           // 0x10
    void* pCurr;                  // 0x18
    ArenaPage* pAvail;            // 0x20
    char* pCurrAddPos;            // 0x28
    char* pCurrHeadPos;           // 0x30
    unsigned int Size;            // 0x38

    void Deallocate(ArenaPage* page)
    {
        FUN_141b14580(this->pScrapHeap, page);
    }
};

void FUN_1403d4730(BodyCinfoArena* aArena)
{
    if (aArena->Size != 0)
    {
        ArenaPage** p_pHead = &aArena->pHead;
        do
        {
            ArenaElement* pElement = (ArenaElement*)aArena->pCurrHeadPos;
            RefCountedObject* pRefObject = pElement->m_refObject;
            if (pRefObject != nullptr && pRefObject->m_memSize != 0)
            {
                long previous;
                long updated;
                do
                {
                    previous = pRefObject->m_memSizeAndRefCount;
                    updated = previous ^ (((previous - 1) ^ previous) & 0xffff);
                } while (_InterlockedCompareExchange(&pRefObject->m_memSizeAndRefCount, updated, previous) != previous);
                if ((unsigned short)updated == 0)
                {
                    ((void(__fastcall**)(RefCountedObject*))pRefObject->pVTable)[3](pRefObject);
                }
            }
            pElement->m_refObject = nullptr;
            FUN_1414b01c0(pElement->m_stringPtr);
            ArenaPage* v6 = *p_pHead;
            aArena->pCurrHeadPos += sizeof(ArenaElement);
            if (aArena->pCurrHeadPos >= (char*)&v6->pNext)
            {
                ArenaPage* pNextPage = v6->pNext;
                if (v6 == aArena->pCurr)
                {
                    aArena->pCurrAddPos = nullptr;
                    aArena->pCurrHeadPos = nullptr;
                    aArena->ppTail = p_pHead;
                    aArena->pCurr = nullptr;
                }
                else
                {
                    aArena->pCurrHeadPos = (char*)pNextPage;
                }
                aArena->Deallocate(v6);
                *p_pHead = pNextPage;
            }
        } while (--aArena->Size != 0);
    }

    ArenaPage** v9 = &aArena->pHead;
    while (aArena->pHead != nullptr)
    {
        ArenaPage* pNextPage = aArena->pHead->pNext;
        if (aArena->pHead == aArena->pCurr)
        {
            aArena->pCurrAddPos = nullptr;
            aArena->pCurrHeadPos = nullptr;
            aArena->ppTail = v9;
            aArena->pCurr = nullptr;
        }
        else
        {
            aArena->pCurrHeadPos = (char*)pNextPage;
        }
        aArena->Deallocate(aArena->pHead);
        aArena->pHead = pNextPage;
    }

    aArena->pCurr = nullptr;
    aArena->pCurrAddPos = nullptr;
    aArena->pCurrHeadPos = nullptr;
    aArena->ppTail = v9;
    if (aArena->pAvail != nullptr)
    {
        ArenaPage* pNext;
        do
        {
            pNext = aArena->pAvail->pNext;
            aArena->Deallocate(aArena->pAvail);
            aArena->pAvail = pNext;
        } while (aArena->pAvail != nullptr);
    }
    FUN_141b13890(aArena);
}
}   // namespace f4m_1403d4730

// @f4 0x1403d48b0
namespace f4m_1403d48b0 {
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct PadBase_1403d48b0 {
    virtual void Dummy() = 0;
    uint64_t pad[3];
};

struct RefBase_1403d48b0 {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;
};

struct RefObj_1403d48b0 : PadBase_1403d48b0, RefBase_1403d48b0 {
    uint32_t DecRef() {
        RefBase_1403d48b0* b = static_cast<RefBase_1403d48b0*>(this);
        uint32_t r = (uint32_t)_InterlockedDecrement(&b->refCount);
        if ((r & 0x3ff) == 0) {
            b->ReleaseThis();
        }
        return r;
    }
};

struct Item_1403d48b0 {
    RefObj_1403d48b0* ptr;

    ~Item_1403d48b0() {
        RefObj_1403d48b0* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_1403d48b0 {
    Item_1403d48b0 items[64];
    Page_1403d48b0* next;
};

struct ChunkQueue_1403d48b0 {
    uint64_t unk00;
    Page_1403d48b0* head;
    Page_1403d48b0** tailNext;
    Page_1403d48b0* tail;
    Page_1403d48b0* freeList;
    Item_1403d48b0* headPtr;
    Item_1403d48b0* curItem;
    uint32_t count;

    void PopFrontPage(Page_1403d48b0* cur, Page_1403d48b0* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b138c0(this, cur);
        head = next;
    }

    ~ChunkQueue_1403d48b0();
};

// Releases queued 10-bit refcounted smart pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue_1403d48b0::~ChunkQueue_1403d48b0() {
    while (count != 0) {
        curItem->~Item_1403d48b0();
        Page_1403d48b0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[64]) {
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
        Page_1403d48b0* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_1403d48b0

// @f4 0x1403d49f0
namespace f4m_1403d49f0 {
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct RefObj_1403d49f0 {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) ReleaseThis();
        return r;
    }
};
struct SmartPtr_1403d49f0 {
    RefObj_1403d49f0* ptr;
    ~SmartPtr_1403d49f0() {
        if (ptr) ptr->DecRef();
    }
};
struct Page_1403d49f0 { SmartPtr_1403d49f0 items[32]; Page_1403d49f0* next; };
struct ChunkQueue_1403d49f0 {
    uint64_t unk00; Page_1403d49f0* head; Page_1403d49f0** tailNext; Page_1403d49f0* tail;
    Page_1403d49f0* freeList; SmartPtr_1403d49f0* headPtr; SmartPtr_1403d49f0* curItem; uint32_t count;
    void PopFront() {
        Page_1403d49f0* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        FUN_141b138c0(this, head);
        head = next;
    }
    ~ChunkQueue_1403d49f0();
};

// Releases remaining smart pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue_1403d49f0::~ChunkQueue_1403d49f0() {
    while (count != 0) { curItem->~SmartPtr_1403d49f0(); ++curItem; if (curItem >= &head->items[32]) PopFront(); --count; }
    while (head != NULL) { PopFront(); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_1403d49f0* next = freeList->next; FUN_141b138c0(this, freeList); freeList = next; }
    FUN_141b13890(this);
}
}   // namespace f4m_1403d49f0

// @f4 0x1403d4c50
namespace f4m_1403d4c50 {
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct RefBase_1403d4c50 {
    virtual ~RefBase_1403d4c50();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TargetObj_1403d4c50 {
    uint8_t pad[0x20];
    RefBase_1403d4c50 ref;
};

struct Item_1403d4c50 {
    TargetObj_1403d4c50* ptr;

    ~Item_1403d4c50() {
        TargetObj_1403d4c50* p = ptr;
        if (p) {
            p->ref.DecRef();
        }
    }
};

struct Page_1403d4c50 {
    Item_1403d4c50 items[32];
    Page_1403d4c50* next;
};

struct ChunkQueue_1403d4c50 {
    uint64_t unk00;
    Page_1403d4c50* head;
    Page_1403d4c50** tailNext;
    Page_1403d4c50* tail;
    Page_1403d4c50* freeList;
    Item_1403d4c50* headPtr;
    Item_1403d4c50* curItem;
    uint32_t count;

    void PopFrontPage(Page_1403d4c50* cur, Page_1403d4c50* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b138c0(this, cur);
        head = next;
    }

    ~ChunkQueue_1403d4c50();
};

// Releases remaining handle-ref items and frees active and free-list pages.
// src: reasoned name
ChunkQueue_1403d4c50::~ChunkQueue_1403d4c50() {
    while (count != 0) {
        curItem->~Item_1403d4c50();
        Page_1403d4c50* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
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
        Page_1403d4c50* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_1403d4c50

// @f4 0x1403d4d90
namespace f4m_1403d4d90 {
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct PadBase_1403d4d90 {
    virtual void Dummy() = 0;
    uint64_t pad[3];
};

struct RefBase_1403d4d90 {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;
};

struct RefObj_1403d4d90 : PadBase_1403d4d90, RefBase_1403d4d90 {
    uint32_t DecRef() {
        RefBase_1403d4d90* b = static_cast<RefBase_1403d4d90*>(this);
        uint32_t r = (uint32_t)_InterlockedDecrement(&b->refCount);
        if ((r & 0x3ff) == 0) {
            b->ReleaseThis();
        }
        return r;
    }
};

struct Item_1403d4d90 {
    RefObj_1403d4d90* ptr;

    ~Item_1403d4d90() {
        RefObj_1403d4d90* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_1403d4d90 {
    Item_1403d4d90 items[64];
    Page_1403d4d90* next;
};

struct ChunkQueue_1403d4d90 {
    uint64_t unk00;
    Page_1403d4d90* head;
    Page_1403d4d90** tailNext;
    Page_1403d4d90* tail;
    Page_1403d4d90* freeList;
    Item_1403d4d90* headPtr;
    Item_1403d4d90* curItem;
    uint32_t count;

    void PopFrontPage(Page_1403d4d90* cur, Page_1403d4d90* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b138c0(this, cur);
        head = next;
    }

    ~ChunkQueue_1403d4d90();
};

// Releases queued 10-bit refcounted smart pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue_1403d4d90::~ChunkQueue_1403d4d90() {
    while (count != 0) {
        curItem->~Item_1403d4d90();
        Page_1403d4d90* cur = head;
        ++curItem;
        if (curItem >= &cur->items[64]) {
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
        Page_1403d4d90* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_1403d4d90

// @f4 0x1403d4f20
namespace f4m_1403d4f20 {
// FUN_1403d4f20: clears a hash map. Every occupied entry is destroyed and unlinked, the entry
// block goes back to the pool, and the map is left empty.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

struct MapEntry
{
    void* key;
    void* value;
    MapEntry* next;
};

void FUN_1403db950(MapEntry* a_entry, void** a_value);

struct EntryMap
{
    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int good;
    void* sentinel;
    void* unk18;
    MapEntry* entries;
};

void FUN_1403d4f20(EntryMap* a_map)
{
    MapEntry* entry = a_map->entries;
    if (entry) {
        unsigned int remaining = a_map->capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                FUN_1403db950(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        MapEntry* block = a_map->entries;
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, block, 0);
        a_map->capacity = 0;
        a_map->free = 0;
        a_map->entries = 0;
        a_map->good = 0;
    } else {
        a_map->capacity = 0;
        a_map->free = 0;
        a_map->good = 0;
    }
}
}   // namespace f4m_1403d4f20

// @f4 0x1403d4fe0
namespace f4m_1403d4fe0 {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void FUN_1403db960(void* entry, void* field);
void FUN_141b14580(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void FUN_1403d4fe0(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    FUN_1403db960(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace f4m_1403d4fe0
