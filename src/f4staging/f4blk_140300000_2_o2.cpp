// src/f4staging/f4blk_140300000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x140302090
namespace f4m_140302090 {
extern "C" void FUN_1427d04c0(void* self);
extern "C" void* DAT_142c732b8;

struct RootFacade_140302090 {
    void* vtable;
    uint8_t unk08[0x1b8];
    void* unk1c0;
    void* unk1c8;
};

extern "C" RootFacade_140302090* FUN_140302090(RootFacade_140302090* self)
{
    FUN_1427d04c0(self);
    self->vtable = &DAT_142c732b8;
    self->unk1c0 = nullptr;
    self->unk1c8 = nullptr;
    return self;
}
}   // namespace f4m_140302090

// @f4 0x1403020d0
namespace f4m_1403020d0 {
class DispatchInterface1403020d0_3d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_141ca7d50(uint64_t);

extern unsigned char DAT_142c73600[];

void FUN_1403020d0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c73600);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value191 == 0)) {
        FUN_141ca7d50(value191);
    }
    const uint64_t value331 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value331 == 0)) {
        const uint32_t atomicValue421 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value331 + 0x30)->fetch_sub(1) - 1);
        if (!(atomicValue421 != 0)) {
            const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value331);
            reinterpret_cast<DispatchInterface1403020d0_3d*>(value331)->Invoke(1);
        }
    }
}
}   // namespace f4m_1403020d0

// @f4 0x140302120
namespace f4m_140302120 {
// src: PC_PDB_2019 0x140302120
// BSSimpleList<BGSStaticCollection::REF_COL_DATA>::~BSSimpleList (Shared/TESForms/Objects/BGSStaticCollection.cpp):
// RemoveAll inlined. Written free because the shared BSSimpleList template does not declare the destructor yet.

extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt) { x = kPt.x; y = kPt.y; z = kPt.z; return *this; }

    float x;
    float y;
    float z;

};

// NiPoint3::ZERO (built at startup)
extern const NiPoint3 DAT_145c08da0;

class BGSStaticCollection
{
public:
    struct REF_COL_DATA
    {
        REF_COL_DATA() : kLocation(DAT_145c08da0), kAngle(DAT_145c08da0), fScale(-1.0f) {}

        NiPoint3 kLocation;
        NiPoint3 kAngle;
        float    fScale;
    };
};

void FUN_140302120(BSSimpleList<BGSStaticCollection::REF_COL_DATA>* apList)
{
    while (apList->m_pkNext)
    {
        BSSimpleList<BGSStaticCollection::REF_COL_DATA>* pNext = apList->m_pkNext->m_pkNext;
        apList->m_pkNext->m_pkNext = 0;
        BSSimpleList<BGSStaticCollection::REF_COL_DATA>* pNode = apList->m_pkNext;
        if (pNode) {
            FUN_140302120(pNode);
            MemoryManager::GetSingleton().Deallocate(pNode, false);
        }
        apList->m_pkNext = pNext;
    }
    apList->m_item = BGSStaticCollection::REF_COL_DATA();
}
}   // namespace f4m_140302120

// @f4 0x140302200
namespace f4m_140302200 {
extern void FUN_140302b90(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_140302200(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_140302b90(data);
                data += 0x60;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_140302200

// @f4 0x140302270
namespace f4m_140302270 {
// An intrusively reference-counted object held by pointer in the array.
struct RefCountedItem {
    virtual void Unk00();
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

// One array element: a smart pointer to a reference-counted object and a second word.
struct RefCountedItemEntry {
    RefCountedItem* item;
    uint64_t unk08;
};

// A BSTArray of entries holding reference-counted objects.
struct RefCountedItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

void FUN_140302270(RefCountedItemArray* array)
{
    RefCountedItemEntry* items = (RefCountedItemEntry*)array->allocator.data;
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            uint64_t remaining = count;
            do {
                RefCountedItem* item = items->item;
                if (item) {
                    item->DecRefCount();
                }
                ++items;
            } while (--remaining);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}
}   // namespace f4m_140302270

// @f4 0x1403022e0
namespace f4m_1403022e0 {
struct RefBase_1403022e0 {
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

struct Elem_1403022e0 { RefBase_1403022e0* obj; };

struct ScrapArr_1403022e0 {
    Elem_1403022e0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_1403022e0();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1403022e0::FUN_1403022e0() {
    Elem_1403022e0* p = data;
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
}   // namespace f4m_1403022e0

// @f4 0x140302350
namespace f4m_140302350 {
void FUN_140304270(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_140302350(void* apArg1)
{
    FUN_140304270(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_140302350

// @f4 0x1403024e0
namespace f4m_1403024e0 {
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct RefObj_1403024e0 {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) ReleaseThis();
        return r;
    }
};
struct SmartPtr_1403024e0 {
    RefObj_1403024e0* ptr;
    ~SmartPtr_1403024e0() {
        if (ptr) ptr->DecRef();
    }
};
struct Page_1403024e0 { SmartPtr_1403024e0 items[32]; Page_1403024e0* next; };
struct ChunkQueue_1403024e0 {
    uint64_t unk00; Page_1403024e0* head; Page_1403024e0** tailNext; Page_1403024e0* tail;
    Page_1403024e0* freeList; SmartPtr_1403024e0* headPtr; SmartPtr_1403024e0* curItem; uint32_t count;
    void PopFront() {
        Page_1403024e0* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        FUN_141b138c0(this, head);
        head = next;
    }
    ~ChunkQueue_1403024e0();
};

// Releases remaining smart pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue_1403024e0::~ChunkQueue_1403024e0() {
    while (count != 0) { curItem->~SmartPtr_1403024e0(); ++curItem; if (curItem >= &head->items[32]) PopFront(); --count; }
    while (head != NULL) { PopFront(); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_1403024e0* next = freeList->next; FUN_141b138c0(this, freeList); freeList = next; }
    FUN_141b13890(this);
}
}   // namespace f4m_1403024e0

// @f4 0x140302610
namespace f4m_140302610 {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_140302610(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_140302610

// @f4 0x140302740
namespace f4m_140302740 {
struct CacheKey;
struct CacheValue;
struct MemoryManager;

extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_140304fe0(CacheKey** key, CacheValue** value);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct CacheEntry
{
    CacheKey* key;
    CacheValue* value;
    CacheEntry* next;

    void Clear()
    {
        if (next)
        {
            FUN_140304fe0(&key, &value);
            next = 0;
        }
    }
};

struct CacheTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    CacheEntry* chainEnd;
    void* allocator;
    CacheEntry* entries;
};

inline void ReleaseEntries(CacheEntry* entries)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, entries, false);
}

void FUN_140302740(CacheTable* table)
{
    CacheEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining--)
        {
            entry->Clear();
            ++entry;
        }
        ReleaseEntries(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = 0;
        table->lastFreeIndex = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFreeIndex = 0;
    }
}
}   // namespace f4m_140302740

// @f4 0x140302870
namespace f4m_140302870 {
class TESForm;
class BGSStaticCollection;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSStaticCollection, 37>::~ConcreteFormFactory()
{
    FUN_140151c30(37);
    FUN_140151af0(this);
}
}   // namespace f4m_140302870

// @f4 0x1403028d0
namespace f4m_1403028d0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1403028d0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1403028d0

// @f4 0x140302900
namespace f4m_140302900 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_140302900();
};

void ObjectStub::FUN_140302900()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140302900

// @f4 0x140302b10
namespace f4m_140302b10 {
void FUN_1403022e0(uint64_t);
void FUN_140302b90(uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_140302b10(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  FUN_1403022e0((uint64_t)(argument1 + 3));
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_140302b90((uint64_t)(value1));
        value1 = value1 + 0x60;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140302b10

// @f4 0x140302b90
namespace f4m_140302b90 {
// addr: 0x140302b90
// src: PC_PDB_2019 0x140302b90
// src: public symbol name BSMeshCombiner::DescEntry::~DescEntry

void FUN_141b10fc0(void* self);   // BSTArrayBase::~BSTArrayBase
void FUN_141b11250(void* self);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

struct NiRefObject_140302b90
{
    virtual ~NiRefObject_140302b90();
    virtual void DeleteThis();

    long refCount;
};

struct ShapeEntry_140302b90
{
    ~ShapeEntry_140302b90()
    {
        NiRefObject_140302b90* p = shape;
        if (p)
        {
            uint32_t newCount = _InterlockedDecrement(&p->refCount);
            if (newCount == 0)
                p->DeleteThis();
        }
    }

    NiRefObject_140302b90* shape;
    uint64_t unk08;
};

struct ShapeArray_140302b90
{
    ~ShapeArray_140302b90()
    {
        ShapeEntry_140302b90* items = (ShapeEntry_140302b90*)alloc.data;
        if (items)
        {
            int n = base.size;
            if (n)
            {
                uint64_t left = (uint32_t)n;
                for (uint64_t i = 0; i < left; ++i)
                    items[i].~ShapeEntry_140302b90();
            }
            alloc.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&alloc);
    }

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct DescEntry_140302b90
{
    void FUN_140302b90();

    uint64_t uldesc;
    uint8_t shapes[3 * sizeof(ShapeArray_140302b90)];
    uint32_t uiNumVerts;
    float fExtraLeafAnimData[2];
    bool bHasExtraLeafAnimData;
};

void DescEntry_140302b90::FUN_140302b90()
{
    int count = 3;
    ShapeArray_140302b90* p = (ShapeArray_140302b90*)shapes + count;
    while (--count >= 0)
        (--p)->~ShapeArray_140302b90();
}
}   // namespace f4m_140302b90

// @f4 0x140302c20
namespace f4m_140302c20 {
struct BSTArray_140302c20 {
    BSTArrayBase base;   
};

void FUN_140304270(BSTArray_140302c20* array, uint8_t flag);
void FUN_141b10fc0(void* functor);
void FUN_141b11250(BSTArray_140302c20* array);

struct BSTArrayHolder_140302c20 {
    uint64_t unk00;   
    BSTArray_140302c20 array;  
};

void FUN_140302c20(BSTArrayHolder_140302c20* holder)
{
    BSTArray_140302c20* array = &holder->array;
    FUN_140304270(array, 1);
    FUN_141b10fc0((uint8_t*)array + 0x10);
    FUN_141b11250(array);
}
}   // namespace f4m_140302c20

// @f4 0x140302cf0
namespace f4m_140302cf0 {
// addr: 0x140302cf0
// src: PC_PDB_2019 0x140302cf0
// src: RTTI class BGSStaticCollection::RootFacade
extern "C" void FUN_14000e6f0(void* queue, void* entry);
extern "C" void FUN_140305270(void* handleArray);
extern "C" bool FUN_141b6e100(void* entry);
extern "C" void FUN_1427d0a00(void* self);
extern "C" char* DAT_1458cd0a0;
extern void* DAT_142c732b8[];
struct RootFacade_140302cf0 {
    void** vt;
    char pad[0x1b8];
    void* handleArray;
    void* entry;
};
void FUN_140302cf0(RootFacade_140302cf0* self) {
    self->vt = DAT_142c732b8;
    void* entry = self->entry;
    if (entry) {
        char* db = DAT_1458cd0a0;
        if (FUN_141b6e100(entry)) {
            unsigned t = *(unsigned*)(db + 0x8b700) + 0x1ff;
            unsigned long long idx = t ^ (t & 0xfffffe00u);
            FUN_14000e6f0(db + (idx + idx * 2 + 0x110e0) * 8, entry);
        }
    }
    FUN_140305270(self->handleArray);
    FUN_1427d0a00(self);
}
}   // namespace f4m_140302cf0

// @f4 0x140302da0
namespace f4m_140302da0 {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void FUN_140305270(RefObject* object);

RefPtr* FUN_140302da0(RefPtr* self, RefPtr* source)
{
    RefObject* newObject = source->object;
    RefObject* oldObject = self->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        self->object = newObject;
        FUN_140305270(oldObject);
    }
    return self;
}
}   // namespace f4m_140302da0

// @f4 0x140302dd0
namespace f4m_140302dd0 {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x28];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_140302dd0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_140302dd0(RefObject* other)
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
}   // namespace f4m_140302dd0

// @f4 0x140302e30
namespace f4m_140302e30 {
struct FlaggedObject_140302e30 {
    void* unk00;
    uint8_t flag;
};

void FUN_141c91e10(FlaggedObject_140302e30* self);

FlaggedObject_140302e30* FUN_140302e30(FlaggedObject_140302e30* self, bool value)
{
    self->flag = (uint8_t)value;
    FUN_141c91e10(self);
    return self;
}
}   // namespace f4m_140302e30

// @f4 0x140302e60
namespace f4m_140302e60 {
// Object with a 16-bit reference count packed next to a 16-bit owner count in one 32-bit word.
class PackedRefObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void DeleteThis();  // slot 3

    uint16_t refCount;    // 0x08
    uint16_t ownerCount;  // 0x0a

    void AddRef()
    {
        long* word = reinterpret_cast<long*>(&refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    }

    void Release()
    {
        long* word = reinterpret_cast<long*>(&refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
            DeleteThis();
    }
};

// Smart pointer to a packed-count object.
struct PackedRefPointer
{
    PackedRefObject* object;

    void FUN_140302e60(const PackedRefPointer& other);
};

// Copy assignment: takes a reference on the new object, then drops the old one.
void PackedRefPointer::FUN_140302e60(const PackedRefPointer& other)
{
    PackedRefObject* newObject = other.object;
    if (newObject && newObject->ownerCount)
        newObject->AddRef();
    PackedRefObject* oldObject = object;
    if (oldObject && oldObject->ownerCount)
        oldObject->Release();
    object = other.object;
}
}   // namespace f4m_140302e60

// @f4 0x140302f40
namespace f4m_140302f40 {
struct FlaggedObject_140302e30;

struct FlaggedObject {
    void* unk00;
    uint8_t flag;
};
void FUN_141c91e10(FlaggedObject_140302e30*);

FlaggedObject* FUN_140302f40(FlaggedObject* self, bool value)
{
    self->flag = (uint8_t)value;
    FUN_141c91e10((FlaggedObject_140302e30*)self);
    return self;
}
}   // namespace f4m_140302f40

// @f4 0x140302f80
namespace f4m_140302f80 {
struct Ref { virtual void Delete(unsigned);virtual void slot1();virtual void slot2();virtual void Release();
 union {long refs;struct {unsigned short count,flags;};};unsigned unk0c;
 void Add(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old+1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);}}
 void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}
};

struct Name{const char* text;void FUN_1414b0210(const Name&);};
struct hknpBodyCinfo{void* shape;unsigned reserved,motion;unsigned char quality;unsigned short material;unsigned filter,flags;float distance;Name name;unsigned long long user;__m128 position,orientation;unsigned char spu;Ref* frame;hknpBodyCinfo& operator=(const hknpBodyCinfo&);};
// src: PC_PDB_2019 0x140302f80
hknpBodyCinfo& hknpBodyCinfo::operator=(const hknpBodyCinfo& other){shape=other.shape;reserved=other.reserved;motion=other.motion;quality=other.quality;material=other.material;filter=other.filter;flags=other.flags;distance=other.distance;name.FUN_1414b0210(other.name);user=other.user;position=other.position;orientation=other.orientation;spu=other.spu;if(other.frame)other.frame->Add();if(frame)frame->Drop();frame=other.frame;return *this;}
}   // namespace f4m_140302f80
