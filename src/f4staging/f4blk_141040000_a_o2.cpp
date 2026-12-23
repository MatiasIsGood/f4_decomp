// src/f4staging/f4blk_141040000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSScrapArray.h"

// @f4 0x14104a030
namespace f4m_14104a030 {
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

    void FUN_14104a030();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14104a030()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14104a030

// @f4 0x14104a060
namespace f4m_14104a060 {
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

    void FUN_14104a060();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14104a060()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14104a060

// @f4 0x14104a090
namespace f4m_14104a090 {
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

    void FUN_14104a090();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14104a090()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14104a090

// @f4 0x14104a0c0
namespace f4m_14104a0c0 {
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

    void FUN_14104a0c0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14104a0c0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14104a0c0

// @f4 0x14104a0f0
namespace f4m_14104a0f0 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x7f8];
    uint32_t value;
};

void FUN_141b11be0(Object* object);
void FUN_141b10fc0(uint32_t* value);

void FUN_14104a0f0(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        FUN_141b11be0(object);
        object->value = 0;
    }
    FUN_141b10fc0(&object->value);
}
}   // namespace f4m_14104a0f0

// @f4 0x14104a130
namespace f4m_14104a130 {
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

    void FUN_14104a130();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14104a130()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14104a130

// @f4 0x14104a160
namespace f4m_14104a160 {
// src: RTTI (class key, via BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator
{
public:
    void* scrapHeap;    // 00
    void* data;         // 08
    uint32_t capacity;  // 10
};

void FUN_141b114b0(BSScrapArrayAllocator* allocator);
void FUN_141b10fc0(BSTArrayBase* base);

// A BSTArray on the scrap heap: the allocator block, then the element count.
class ScrapHeapArray
{
public:
    void FUN_14104a160();

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

void ScrapHeapArray::FUN_14104a160()
{
    if (allocator.data) {
        FUN_141b114b0(&allocator);
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_14104a160

// @f4 0x14104a190
namespace f4m_14104a190 {
struct RefBase_14104a190 {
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

struct Elem_14104a190 { RefBase_14104a190* obj; };

struct ScrapArr_14104a190 {
    Elem_14104a190* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_14104a190();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_14104a190::FUN_14104a190() {
    Elem_14104a190* p = data;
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
}   // namespace f4m_14104a190

// @f4 0x14104a200
namespace f4m_14104a200 {
struct RefBase_14104a200 {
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

struct Elem_14104a200 { RefBase_14104a200* obj; uint64_t unk08; };

struct ScrapArr_14104a200 {
    Elem_14104a200* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_14104a200();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_14104a200::FUN_14104a200() {
    Elem_14104a200* p = data;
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
}   // namespace f4m_14104a200

// @f4 0x14104a2f0
namespace f4m_14104a2f0 {
// src: PC_PDB_2019 0x14104a2f0
// BSTScatterTableBase<...BGSObjectInstance -> unsigned int map...>::~BSTScatterTableBase (Game/AI/Combat/CombatInventory.cpp):
// runs the no-op functor and releases the instance data of every used entry, then frees the entry table.

// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

    static char DAT_1438cc980;            // the singleton's storage (cbuffer)
    static unsigned int DAT_1438cce00;    // its init fence

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// src: PC_PDB_2019 (TBO_InstanceData, reduced: BSIntrusiveRefCounted with a virtual destructor)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BGSObjectInstance, reduced)
class BGSObjectInstance
{
public:
    void* pObject;                      // 00
    TBO_InstanceData* pInstanceData;    // 08
};

struct BGSObjectInstanceCountEntry
{
    BGSObjectInstance key;                // 00
    unsigned int value;                   // 10
    BGSObjectInstanceCountEntry* pNext;   // 18
};

// BSTScatterTableKernel<...>::NoOpFunctor
void FUN_14104c310(BGSObjectInstanceCountEntry* apEntry, unsigned int* apValue);

struct BGSObjectInstanceCountMapTraits {};
struct BGSObjectInstanceCountMapHashPolicy {};

class BGSObjectInstanceCountMapBase : BGSObjectInstanceCountMapTraits, BGSObjectInstanceCountMapHashPolicy
{
public:
    ~BGSObjectInstanceCountMapBase();

    uint32_t uiSize;                        // 04
    uint32_t uiFree;                        // 08
    uint32_t uiLastFree;                    // 0C
    BGSObjectInstanceCountEntry* pSentinel;   // 10
    uint64_t uiAllocatorSize;               // 18
    BGSObjectInstanceCountEntry* pTable;      // 20
};

BGSObjectInstanceCountMapBase::~BGSObjectInstanceCountMapBase()
{
    if (pTable)
    {
        BGSObjectInstanceCountEntry* pEntry = pTable;
        for (uint32_t i = uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                FUN_14104c310(pEntry, &pEntry->value);
                TBO_InstanceData* pData = pEntry->key.pInstanceData;
                pEntry->pNext = 0;
                if (pData && !_InterlockedDecrement(&pData->uiRefCount))
                    delete pData;
            }
            ++pEntry;
        }
        pEntry = pTable;
        MemoryManager::GetSingleton().Deallocate(pEntry, false);
        uiSize = 0;
        uiFree = 0;
        pTable = 0;
        uiLastFree = 0;
    }
    else
    {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
    }
}
}   // namespace f4m_14104a2f0

// @f4 0x14104a3d0
namespace f4m_14104a3d0 {
// src: PC_PDB_2019 0x14104a3d0
// BSTScatterTableBase<...BGSObjectInstance set...>::~BSTScatterTableBase (Game/AI/Combat/CombatInventory.cpp):
// runs the no-op functor and releases the instance data of every used entry, then frees the entry table.

// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

    static char DAT_1438cc980;            // the singleton's storage (cbuffer)
    static unsigned int DAT_1438cce00;    // its init fence

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// src: PC_PDB_2019 (TBO_InstanceData, reduced: BSIntrusiveRefCounted with a virtual destructor)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BGSObjectInstance, reduced)
class BGSObjectInstance
{
public:
    void* pObject;                      // 00
    TBO_InstanceData* pInstanceData;    // 08
};

struct BGSObjectInstanceSetEntry
{
    BGSObjectInstance value;            // 00
    BGSObjectInstanceSetEntry* pNext;   // 10
};

// BSTScatterTableKernel<...>::NoOpFunctor
void FUN_14104c320(BGSObjectInstanceSetEntry* apEntry, BGSObjectInstanceSetEntry* apValue);

struct BGSObjectInstanceSetTraits {};
struct BGSObjectInstanceSetHashPolicy {};

class BGSObjectInstanceSetBase : BGSObjectInstanceSetTraits, BGSObjectInstanceSetHashPolicy
{
public:
    ~BGSObjectInstanceSetBase();

    uint32_t uiSize;                        // 04
    uint32_t uiFree;                        // 08
    uint32_t uiLastFree;                    // 0C
    BGSObjectInstanceSetEntry* pSentinel;   // 10
    uint64_t uiAllocatorSize;               // 18
    BGSObjectInstanceSetEntry* pTable;      // 20
};

BGSObjectInstanceSetBase::~BGSObjectInstanceSetBase()
{
    BGSObjectInstanceSetEntry* pEntry = pTable;
    if (pEntry)
    {
        for (uint32_t i = uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                FUN_14104c320(pEntry, pEntry);
                TBO_InstanceData* pData = pEntry->value.pInstanceData;
                pEntry->pNext = 0;
                if (pData && !_InterlockedDecrement(&pData->uiRefCount))
                    delete pData;
            }
            ++pEntry;
        }
        pEntry = pTable;
        MemoryManager::GetSingleton().Deallocate(pEntry, false);
        uiSize = 0;
        uiFree = 0;
        pTable = 0;
        uiLastFree = 0;
    }
    else
    {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
    }
}
}   // namespace f4m_14104a3d0

// @f4 0x14104a5c0
namespace f4m_14104a5c0 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x7f8];
    uint32_t value;
};

void FUN_141b11be0(Object* object);
void FUN_141b10fc0(uint32_t* value);

void FUN_14104a5c0(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        FUN_141b11be0(object);
        object->value = 0;
    }
    FUN_141b10fc0(&object->value);
}
}   // namespace f4m_14104a5c0

// @f4 0x14104a680
namespace f4m_14104a680 {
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

    void FUN_14104a680();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14104a680()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14104a680

// @f4 0x14104a6b0
namespace f4m_14104a6b0 {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    volatile long refCount; // 0x08
};

struct Reference_14104a6b0
{
    uint8_t           unk00[0x20];
    BSHandleRefObject handleRef; // 0x20
};

// A counted pointer to a reference.
struct ReferencePtr_14104a6b0
{
    ~ReferencePtr_14104a6b0()
    {
        if (reference)
        {
            BSHandleRefObject* counted = &reference->handleRef;
            if (((_InterlockedExchangeAdd(&counted->refCount, -1) - 1) & 0x3FF) == 0)
            {
                counted->DeleteThis();
            }
        }
    }

    Reference_14104a6b0* reference;
};

// src: RTTI
class MagicItemTraversalFunctor
{
public:
    virtual ~MagicItemTraversalFunctor() {}

    uint8_t unk08[0x18];
};

struct Functor_14104a6b0 : MagicItemTraversalFunctor
{
    void FUN_14104a6b0();

    ReferencePtr_14104a6b0 first;  // 0x20
    ReferencePtr_14104a6b0 second; // 0x28
};

// Destructor: releases both references, then runs the base destructor.
void Functor_14104a6b0::FUN_14104a6b0()
{
    second.~ReferencePtr_14104a6b0();
    first.~ReferencePtr_14104a6b0();
    this->MagicItemTraversalFunctor::~MagicItemTraversalFunctor();
}
}   // namespace f4m_14104a6b0

// @f4 0x14104a730
namespace f4m_14104a730 {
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

    void FUN_14104a730();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14104a730()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14104a730

// @f4 0x14104a790
namespace f4m_14104a790 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_14104a790(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_14104a790

// @f4 0x14104a980
namespace f4m_14104a980 {
struct Target14104a980 {
    void* vftable;  // 00
    char data[1];   // 08
};
void FUN_14104d1e0(void* data, void* item);

// Visitor functor holding the target; forwards each item to the target's data and continues.
struct Visitor14104a980 {
    Target14104a980* target;

    int32_t FUN_14104a980(void* item);
};

int32_t Visitor14104a980::FUN_14104a980(void* item)
{
    FUN_14104d1e0(target->data, item);
    return 1;
}
}   // namespace f4m_14104a980

// @f4 0x14104a9c0
namespace f4m_14104a9c0 {
struct Counted_14104a9c0 {
    virtual void* Delete(uint32_t flags);
    long refCount;
};

struct Handle_14104a9c0 {
    void* object;
    Counted_14104a9c0* counted;
};

void FUN_1402f7b50(Handle_14104a9c0* out, void* item, uint32_t flag);
void FUN_141041760(void* target, Handle_14104a9c0* handle);

struct Adapter_14104a9c0 {
    void* vtable;
    void* target;

    int FUN_14104a9c0(void* item);
};

int Adapter_14104a9c0::FUN_14104a9c0(void* item)
{
    Handle_14104a9c0 handle;
    FUN_1402f7b50(&handle, item, 0);
    FUN_141041760(target, &handle);
    Counted_14104a9c0* c = handle.counted;
    if (c) {
        if (_InterlockedDecrement(&c->refCount) == 0)
            c->Delete(1);
    }
    return 1;
}
}   // namespace f4m_14104a9c0

// @f4 0x14104aa10
namespace f4m_14104aa10 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141045c00(void*);

void FUN_14104aa10(Object* apArg1)
{
    FUN_141045c00(&apArg1->m8);
}
}   // namespace f4m_14104aa10

// @f4 0x14104aa20
namespace f4m_14104aa20 {
// Always true (a trivial override).
bool FUN_14104aa20()
{
    return true;
}
}   // namespace f4m_14104aa20

// @f4 0x14104aa30
namespace f4m_14104aa30 {
void FUN_14103ee80(void*);

void FUN_14104aa30(void* apArg1)
{
    FUN_14103ee80(*(void**)apArg1);
}
}   // namespace f4m_14104aa30

// @f4 0x14104aa40
namespace f4m_14104aa40 {
void FUN_14103ede0(void*);

void FUN_14104aa40(void* apArg1)
{
    FUN_14103ede0(*(void**)apArg1);
}
}   // namespace f4m_14104aa40

// @f4 0x14104aa50
namespace f4m_14104aa50 {
extern "C" void FUN_1402f7bf0(void* out, void* src);

struct RefCounted_14104aa50 {
    void* vtable;
    volatile long refCount;
};

extern "C" bool FUN_14104aa50(void* a, void** b, void** c)
{
    void* out[2];
    FUN_1402f7bf0(out, reinterpret_cast<uint8_t*>(*b) + 0x10);
    bool result;
    if (c[0] == out[0] && c[1] == out[1]) {
        result = true;
    } else {
        result = false;
    }
    RefCounted_14104aa50* rc = static_cast<RefCounted_14104aa50*>(out[1]);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vt = static_cast<void**>(rc->vtable);
            typedef void (*Fn)(RefCounted_14104aa50*, int);
            reinterpret_cast<Fn>(vt[0])(rc, 1);
        }
    }
    return result;
}
}   // namespace f4m_14104aa50

// @f4 0x14104aad0
namespace f4m_14104aad0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14104aad0(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14104aad0

// @f4 0x14104ab20
namespace f4m_14104ab20 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_14104ab20 {
    void* vtable;
    void* refObj;
    uint64_t unk10;
    uint64_t unk18;
};

struct RefObj_14104ab20 {
    void** vtable;
    volatile long refCount;
};

extern "C" Cls_14104ab20* FUN_14104ab20(Cls_14104ab20* self, uint32_t flags)
{
    self->unk18 = 0;
    RefObj_14104ab20* ref = static_cast<RefObj_14104ab20*>(self->refObj);
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*Fn)(void*, int);
            reinterpret_cast<Fn>(ref->vtable[0])(ref, 1);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14104ab20

// @f4 0x14104aba0
namespace f4m_14104aba0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_1407740e0)(void*, int);

struct RefCounted_1407740e0 {
    void** vtable;
    volatile long refCount;
};

struct FUN_1407740e0_Struct {
    uint64_t unk00;
    RefCounted_1407740e0* ptr08;
    uint64_t unk10;
};

extern "C" FUN_1407740e0_Struct* FUN_14104aba0(FUN_1407740e0_Struct* self, int32_t flags)
{
    self->unk10 = 0;
    RefCounted_1407740e0* obj = self->ptr08;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_VTABLE_DTOR_1407740e0 dtor = reinterpret_cast<FUN_VTABLE_DTOR_1407740e0>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14104aba0

// @f4 0x14104ac20
namespace f4m_14104ac20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d41818[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14104ac20(void** self, uint32_t flags) {
    *self = DAT_142d41818;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14104ac20

// @f4 0x14104ac70
namespace f4m_14104ac70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d41818[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14104ac70(void** self, uint32_t flags) {
    *self = DAT_142d41818;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14104ac70

// @f4 0x14104acc0
namespace f4m_14104acc0 {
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

void* FUN_14104acc0(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14104acc0

// @f4 0x14104ad30
namespace f4m_14104ad30 {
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

void* FUN_14104ad30(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14104ad30

// @f4 0x14104adb0
namespace f4m_14104adb0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_14104adb0(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_14104adb0

// @f4 0x14104ae20
namespace f4m_14104ae20 {
struct CombatInventoryItem;  // CombatInventoryItem
class ScrapHeap;

// BSTArray<CombatInventoryItem*, BSScrapArrayAllocator>
struct CombatInventoryItemPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatInventoryItemPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CombatInventoryItem*));
}
}   // namespace f4m_14104ae20

// @f4 0x14104ae60
namespace f4m_14104ae60 {
struct CombatInventoryResourceManager_ActorValueEntry;  // CombatInventoryResourceManager::ActorValueEntry
class ScrapHeap;

// BSTArray<CombatInventoryResourceManager::ActorValueEntry, BSScrapArrayAllocator>
struct CombatInventoryResourceManager_ActorValueEntryArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatInventoryResourceManager_ActorValueEntryArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(CombatInventoryResourceManager::ActorValueEntry) */);
}
}   // namespace f4m_14104ae60

// @f4 0x14104aea0
namespace f4m_14104aea0 {
struct NiPointerCombatInventoryItem;  // NiPointer<CombatInventoryItem>

// BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>
struct NiPointerCombatInventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerCombatInventoryItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<CombatInventoryItem>) */);
}
}   // namespace f4m_14104aea0

// @f4 0x14104aee0
namespace f4m_14104aee0 {
struct CombatEquippedItem;  // CombatEquippedItem

// BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>
struct CombatEquippedItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatEquippedItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(CombatEquippedItem) */);
}
}   // namespace f4m_14104aee0

// @f4 0x14104af20
namespace f4m_14104af20 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_14104af20(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 2048); }
}   // namespace f4m_14104af20

// @f4 0x14104af30
namespace f4m_14104af30 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14104af30(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 32;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14104af30

// @f4 0x14104af80
namespace f4m_14104af80 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14104af80(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14104af80
