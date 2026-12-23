// src/f4staging/f4blk_1408a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x1408a70f0
namespace f4m_1408a70f0 {
extern long DAT_145c08e70;
struct NiRefObject
{
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    uint32_t refCount;
};
struct __declspec(align(16)) ShapeData { float values[40]; };
struct Extent2 { Extent2() : minX(-3.402823466e+38f), minY(-3.402823466e+38f) {} float minX; float minY; };

struct B1 : NiRefObject { B1(void* o) : unk18(0), owner(o) {} virtual ~B1(); void* owner; void* unk18; Extent2 ext; };
struct CombatAreaShape : B1
{
    CombatAreaShape(void* owner, void* extra, const ShapeData* shape);
    virtual ~CombatAreaShape();
    uint32_t type; uint8_t flagA; uint8_t flagB; ShapeData data; void* extra;
};
// src: CombatAreaShape, named by its vtable symbol
CombatAreaShape::CombatAreaShape(void* ownerArg, void* extraArg, const ShapeData* shape)
    : B1(ownerArg), type(1), flagA(1), flagB(1), data(*shape), extra(extraArg) {}
}   // namespace f4m_1408a70f0

// @f4 0x1408a7220
namespace f4m_1408a7220 {
extern "C" {
    void FUN_1409b3be0(void* param);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
    uint64_t unk_field_3;
};

TargetObject* FUN_1408a7220(TargetObject* self, void* unk_arg1, void* unk_arg2) {
    FUN_1409b3be0(self);
    ((TargetObject*)self)->unk_field_2 = unk_arg2;
    return self;
}
}   // namespace f4m_1408a7220

// @f4 0x1408a7300
namespace f4m_1408a7300 {
// src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>): the allocator of scrap-heap arrays.
class BSScrapArrayAllocator {
public:
    void* heap;         // 00
    void* data;         // 08
    uint32_t capacity;  // 10
};

// src: reasoned name. One 0x38-byte item of the array, destroyed through 0x1424891c0.
struct ScrapItem38 {
    char bytes[0x38];
};

void FUN_1424891c0(ScrapItem38* item);                  // the item's destructor
void FUN_141b114b0(BSScrapArrayAllocator* allocator);  // BSScrapArrayAllocator::Deallocate
void FUN_141b10fc0(BSTArrayBase* base);                 // BSTArrayBase's destructor

// A BSTArray of 0x38-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapItemArray38 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (the destructor of a BSScrapArray<T> with 0x38-byte items, one instance of the template,
// written out as a free function). Destroys every item, frees the block, then runs the base destructor.
void FUN_1408a7300(ScrapItemArray38* array)
{
    ScrapItem38* items = static_cast<ScrapItem38*>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            FUN_1424891c0(items);
        }
        FUN_141b114b0(array);
        array->size = 0;
    }
    FUN_141b10fc0(array);
}
}   // namespace f4m_1408a7300

// @f4 0x1408a7360
namespace f4m_1408a7360 {
struct CombatAimController;  // CombatAimController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatAimController*, BSTArrayHeapAllocator>
struct CombatAimControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1408a7360();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatAimControllerPtrArray::FUN_1408a7360()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1408a7360

// @f4 0x1408a73a0
namespace f4m_1408a73a0 {
struct CombatTargetSelector;  // CombatTargetSelector
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatTargetSelector*, BSTArrayHeapAllocator>
struct CombatTargetSelectorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1408a73a0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatTargetSelectorPtrArray::FUN_1408a73a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1408a73a0

// @f4 0x1408a73e0
namespace f4m_1408a73e0 {
struct CombatViewController;  // CombatViewController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatViewController*, BSTArrayHeapAllocator>
struct CombatViewControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1408a73e0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatViewControllerPtrArray::FUN_1408a73e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1408a73e0

// @f4 0x1408a7420
namespace f4m_1408a7420 {
struct RefBase_1408a7420 {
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

struct Elem_1408a7420 { RefBase_1408a7420* obj; };

struct ScrapArr_1408a7420 {
    Elem_1408a7420* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_1408a7420();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1408a7420::FUN_1408a7420() {
    Elem_1408a7420* p = data;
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
}   // namespace f4m_1408a7420

// @f4 0x1408a7490
namespace f4m_1408a7490 {
struct RefBase_1408a7490 {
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

struct Elem_1408a7490 { RefBase_1408a7490* obj; };

struct ScrapArr_1408a7490 {
    Elem_1408a7490* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_1408a7490();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1408a7490::FUN_1408a7490() {
    Elem_1408a7490* p = data;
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
}   // namespace f4m_1408a7490

// @f4 0x1408a7500
namespace f4m_1408a7500 {
struct NavigationLocation
{
    float x;
    float y;
    float z;
    const void* cell;
    const void* mesh;
    const void* triangle;
    void* meshReference;
    uint32_t triangleIndex;
};

struct ScrapHeap;

struct LocationAllocator
{
    ScrapHeap* heap;
    NavigationLocation* entries;
    uint32_t capacity;
};

struct LocationArray
{
    LocationAllocator allocator;
    BSTArrayBase count;

    void FUN_1408a7500();
};

void FUN_1424891c0(NavigationLocation* location);
void FUN_141b114b0(LocationAllocator* allocator);
void FUN_141b10fc0(BSTArrayBase* count);

void LocationArray::FUN_1408a7500()
{
    NavigationLocation* entry = allocator.entries;
    if (entry) {
        uint32_t entryCount = count.size;
        if (entryCount) {
            size_t remaining = entryCount;
            do {
                FUN_1424891c0(entry);
                ++entry;
            } while (--remaining);
        }
        FUN_141b114b0(&allocator);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1408a7500

// @f4 0x1408a7560
namespace f4m_1408a7560 {
// FUN_1408a7560: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1408a7560 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1408a7560 {
    void FUN_1408a7560();

    SmallArrayAllocator_1408a7560 allocator;  // 00
    BSTArrayBase              base;       // 188
};

void SmallArray_1408a7560::FUN_1408a7560()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1408a7560

// @f4 0x1408a7700
namespace f4m_1408a7700 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_1408a9390(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1408a7700(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1408a9390(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1408a7700

// @f4 0x1408a77c0
namespace f4m_1408a77c0 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_1408a93a0(TableEntry* entry, void** value);
void FUN_141b41e60(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_1408a77c0(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_1408a93a0(entry, &entry->value);
                entry->next = NULL;
                FUN_141b41e60(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_1408a77c0

// @f4 0x1408a7890
namespace f4m_1408a7890 {
// Memory manager's instance storage and its initialization fence. // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

struct CombatBehaviorTree;

// A key/value node in a scatter-table bucket chain. // src: PDB 1.10.155
struct BSTScatterTableEntry
{
    BSFixedString Key;
    CombatBehaviorTree const* Value;
    BSTScatterTableEntry* pNext;
};

// Header of the scatter table used by the combat behavior tree map. // src: PDB 1.10.155
struct BSTScatterTableBase
{
    char Reserved[4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    char Reserved2[0x10];
    BSTScatterTableEntry* pTable;
};

// Destroys one node's key and value without freeing the node. // src: PDB 1.10.155
extern void FUN_1408a93b0(BSFixedString* aKey, CombatBehaviorTree const** aValue);

// Returns a block to the game's memory manager. // src: PDB 1.10.155
extern void FUN_141b0f2e0(unsigned char* aPool, void* aBlock, bool aDiscard);

// Brings the memory manager's initialization state up to date. // src: PDB 1.10.155
extern void FUN_141b0f450(unsigned char* aPool, unsigned int* aFence);

// Releases a fixed string's reference. // src: PDB 1.10.155
extern void FUN_141b41e60(BSFixedString* aString);

// BSTScatterTableBase<BSFixedString, CombatBehaviorTree const*>::~BSTScatterTableBase() // src: PDB 1.10.155
void FUN_1408a7890(BSTScatterTableBase* thisTable)
{
    BSTScatterTableEntry* pTable = thisTable->pTable;
    if (pTable != nullptr)
    {
        for (unsigned int i = thisTable->uiSize; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                FUN_1408a93b0(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
                FUN_141b41e60(&pTable->Key);
            }
        }
        BSTScatterTableEntry* pAllocated = thisTable->pTable;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, pAllocated, false);
        thisTable->uiSize = 0;
        thisTable->uiFree = 0;
        thisTable->pTable = nullptr;
        thisTable->uiLastFree = 0;
    }
    else
    {
        thisTable->uiSize = 0;
        thisTable->uiFree = 0;
        thisTable->uiLastFree = 0;
    }
}
}   // namespace f4m_1408a7890

// @f4 0x1408a7a10
namespace f4m_1408a7a10 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x180 bytes inline (count after the inline space).
struct SmallArray180 : public BSTSmallArrayHeapAllocator<0x180>, public BSTArrayBase {
};

void FUN_141b11be0(void* allocator);      // frees the heap block of a small array
void FUN_141b10fc0(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void FUN_1408a7a10(SmallArray180* array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        FUN_141b11be0(array);
        array->size = 0;
    }
    FUN_141b10fc0(array);
}
}   // namespace f4m_1408a7a10

// @f4 0x1408a7ae0
namespace f4m_1408a7ae0 {
void FUN_1408a58d0(void*, void*, int);
void FUN_1408a7700(void*);

void FUN_1408a7ae0(void* apArg1)
{
    {
        uint64_t value;
        FUN_1408a58d0((uint8_t*)apArg1 + 8, &value, 0);
    }
    FUN_1408a7700((uint8_t*)apArg1 + 8);
}
}   // namespace f4m_1408a7ae0

// @f4 0x1408a7b30
namespace f4m_1408a7b30 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* FUN_1408a7b30(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_1408a7b30

// @f4 0x1408a7b70
namespace f4m_1408a7b70 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* FUN_1408a7b70(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_1408a7b70

// @f4 0x1408a7bb0
namespace f4m_1408a7bb0 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* FUN_1408a7bb0(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_1408a7bb0

// @f4 0x1408a7fb0
namespace f4m_1408a7fb0 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

struct ArrayBlock_1408a7fb0
{
    uint32_t flags;              
    uint32_t unk04;
    void* data;                  
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t size;               
};

void FUN_141b11be0(ArrayBlock_1408a7fb0* block);
void FUN_141b10fc0(uint32_t* size);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

int FUN_1408a7fb0(void* unused, void* unused2, ArrayBlock_1408a7fb0* block)
{
    if (block != nullptr)
    {
        void* data;
        if ((block->flags & 0x80000000) != 0)
            data = (uint8_t*)block + 8;
        else
            data = block->data;

        if (data != nullptr)
        {
            FUN_141b11be0(block);
            block->size = 0;
        }

        FUN_141b10fc0(&block->size);

        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    return 1;
}
}   // namespace f4m_1408a7fb0
