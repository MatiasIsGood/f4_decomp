// src/f4staging/f4blk_140300000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include <string.h>

// @f4 0x14030b020
namespace f4m_14030b020 {
// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// One 8-byte entry of the lock data array.
struct ActorLockEntry_14030b020 {
    static void* operator new[](size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete[](void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    uint32_t unk00;
    uint32_t unk04;
};

// src: PC_PDB_2019 (ActorLockData)
class ActorLockData {
public:
    ActorLockData& operator=(const ActorLockData& other);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ActorLockEntry_14030b020* entries;
    uint8_t entryCount;
    uint8_t unk21;
    uint8_t unk22;
    uint8_t unk23;
};

// Copies the header fields, reallocates the entry block when the counts differ, then copies the entries.
// src: PC_PDB_2019 0x14030b020
ActorLockData& ActorLockData::operator=(const ActorLockData& other)
{
    unk00 = other.unk00;
    unk08 = other.unk08;
    unk10 = other.unk10;
    if (entryCount != other.entryCount) {
        delete[] entries;
        if (entryCount) {
            entries = new ActorLockEntry_14030b020[entryCount];
        } else {
            entries = 0;
        }
    }
    if (entryCount) {
        memcpy_s(entries, entryCount * 4, other.entries, entryCount * 4);
    }
    unk21 = other.unk21;
    unk22 = other.unk22;
    unk23 = other.unk23;
    return *this;
}
}   // namespace f4m_14030b020

// @f4 0x14030b1a0
namespace f4m_14030b1a0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14030b1a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14030b1a0

// @f4 0x14030b220
namespace f4m_14030b220 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14030b220(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14030b220

// @f4 0x14030b2d0
namespace f4m_14030b2d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14030b2d0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14030b2d0

// @f4 0x14030b320
namespace f4m_14030b320 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14030b320(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14030b320

// @f4 0x14030b3a0
namespace f4m_14030b3a0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14030b3a0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14030b3a0

// @f4 0x14030b3c0
namespace f4m_14030b3c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14030b3c0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14030b3c0

// @f4 0x14030b490
namespace f4m_14030b490 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm {
};

// An object and its stacks.  src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* pStackData;
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown14030b490Result {
    kStop = 0,
    kContinue = 1,
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14030b490Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14030b490Functor {
    const void* const* vtable;
    Unknown14030b490Allocator* allocator;
};

// Gathers the keys of an inventory, and whether the lock's own key is among them.  src: PC_PDB_2019 GatherKeysFunctor
struct Unknown14030b490Gather {
    Unknown14030b490Result operator()(BGSInventoryItem& item)
    {
        TESBoundObject* object = item.pObject;
        if (object) {
            if (object == key) {
                hasKey = true;
            } else if (object->cFormType == 0x2f) {
                Unknown14030b490Functor functor;
                functor.vtable = DAT_142c49db8;
                functor.allocator = &allocator;
                uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(TESBoundObject*));
                functor.vtable = DAT_142c496c8;
                TESBoundObject** slot = static_cast<TESBoundObject**>(allocator.data) + index;
                if (slot) {
                    *slot = object;
                }
            }
        }
        return kContinue;
    }

    Unknown14030b490Allocator allocator;
    BSTArrayBase base;
    TESForm* key;
    bool hasKey;
};
// A position in the array.
class Unknown14030b490Iterator {
public:
    explicit Unknown14030b490Iterator(BGSInventoryItem* item) : item(item) {}
    BGSInventoryItem*& Get() { return item; }
    BGSInventoryItem& operator*() const { return *item; }
    Unknown14030b490Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown14030b490Iterator& other) const { return item != other.item; }

    BGSInventoryItem* item;
};

// A BSTArray<BGSInventoryItem> on the heap allocator.
class Unknown14030b490Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown14030b490Iterator begin()
    {
        BGSInventoryItem* first = nullptr;
        if (size) {
            first = static_cast<BGSInventoryItem*>(data);
        }
        return Unknown14030b490Iterator(first);
    }
    Unknown14030b490Iterator end()
    {
        BGSInventoryItem* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSInventoryItem*>(data) + size;
        }
        return Unknown14030b490Iterator(last);
    }

    // Visits every item until the functor stops.  src: PC_PDB_2019 0x14030b490 (BSTArray::ForEach)
    Unknown14030b490Result FUN_14030b490(Unknown14030b490Gather& functor);
};

Unknown14030b490Result Unknown14030b490Array::FUN_14030b490(Unknown14030b490Gather& functor)
{
    Unknown14030b490Result result = kContinue;
    for (auto& item : *this) {
        result = functor(item);
        if (result != kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14030b490

// @f4 0x14030b550
namespace f4m_14030b550 {
struct BSReadWriteLock_14030b550
{
    void FUN_141b10930() throw(); // locks for reading
    void FUN_141b10bf0() throw(); // unlocks for reading

    uint64_t unk00;
};

// Holds a read lock for a scope.
struct ReadLocker_14030b550
{
    ReadLocker_14030b550(BSReadWriteLock_14030b550* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~ReadLocker_14030b550()
    {
        if (lock)
        {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock_14030b550* lock;
};

struct Table_14030b550
{
    void FUN_14030b490(void* argument) throw(); // the unlocked operation
};

struct Owner_14030b550
{
    void FUN_14030b550(void* argument);

    uint8_t                   unk00[0x58];
    Table_14030b550           table; // 0x58
    uint8_t                   unk59[0x1F];
    BSReadWriteLock_14030b550 lock;  // 0x78
};

// Runs the table operation under the read lock.
void Owner_14030b550::FUN_14030b550(void* argument)
{
    ReadLocker_14030b550 locker(&lock);
    table.FUN_14030b490(argument);
}
}   // namespace f4m_14030b550

// @f4 0x14030b5a0
namespace f4m_14030b5a0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ContainerItemExtra;

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm {
};

// One entry of a container.  src: PC_PDB_2019 ContainerObject
struct ContainerObject {
    int32_t i_count;
    TESBoundObject* pObj;
    ContainerItemExtra* pItemExtra;
};

namespace BSContainer {
enum ForEachResult {
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// An object and its stacks.  src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 BGSInventoryItem::Stack
    class Stack {
    public:
        void* vtable;
        uint32_t refCount;
        Stack* spNextStack;
        void* spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    void SetObject(TESBoundObject* apObject, uint32_t auiCount)
    {
        pObject = apObject;
        if (pStackData) {
            pStackData->uiCount = auiCount < 1 ? 1 : auiCount;
        }
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14030b5a0Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14030b5a0Functor {
    const void* const* vtable;
    Unknown14030b5a0Allocator* allocator;
};

// The keys found in a container, and whether the lock's own key is among them.
struct Unknown14030b5a0Keys {
    void Add(TESBoundObject* const& key)
    {
        Unknown14030b5a0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(TESBoundObject*));
        functor.vtable = DAT_142c496c8;
        new (static_cast<TESBoundObject**>(allocator.data) + index) TESBoundObject*(key);
    }

    Unknown14030b5a0Allocator allocator;
    BSTArrayBase base;
    TESForm* key;
    bool hasKey;
};

// What the visit captures: an item to fill from each entry, and the keys found.
struct Unknown14030b5a0 {
    BGSInventoryItem& item;
    Unknown14030b5a0Keys& keys;

    BSContainer::ForEachResult operator()(const ContainerObject& arObject) const
    {
        item.SetObject(arObject.pObj, arObject.i_count);
        TESBoundObject* object = item.pObject;
        Unknown14030b5a0Keys& found = keys;
        if (object) {
            if (object == found.key) {
                found.hasKey = true;
            } else if (object->cFormType == 0x2f) {
                found.Add(object);
            }
        }
        return BSContainer::FER_CONTINUE;
    }
};

// The objects a container starts with.  src: PC_PDB_2019 (TESContainer)
class TESContainer {
public:
    virtual ~TESContainer();

    // Calls arFunc on each entry until it stops.  src: PC_PDB_2019 0x14030b5a0
    BSContainer::ForEachResult FUN_14030b5a0(Unknown14030b5a0& arFunc) const;

    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

BSContainer::ForEachResult TESContainer::FUN_14030b5a0(Unknown14030b5a0& arFunc) const
{
    BSContainer::ForEachResult result = BSContainer::FER_CONTINUE;
    for (uint32_t i = 0; i < uiNumContainerObjects && result == BSContainer::FER_CONTINUE; ++i) {
        ContainerObject* object = pContainerObjectsA[i];
        if (object) {
            result = arFunc(*object);
        }
    }
    return result;
}
}   // namespace f4m_14030b5a0

// @f4 0x14030b750
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14030b750 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_14030b750(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_14030b750
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14030b7c0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14030b7c0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_14030b7c0(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_14030b7c0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14030b830
namespace f4m_14030b830 {
uint64_t FUN_141b10d00(uint64_t);
uint64_t FUN_141b10d50(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t FUN_14006b2a0();

extern unsigned char DAT_142c49db8[];

uint64_t FUN_14030b830(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((arg1 + 0x18) - 0x8) = 0;
    FUN_141b10d00((arg1 + 0x18));
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    localState1.value2 = arg1;
    FUN_141b10d50(arg1 + 0x18, reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(static_cast<uint64_t>(8) - 0x6), 8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x28) = 0;
    const uint64_t callResult3 = FUN_14006b2a0();
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(callResult3 + 0x40);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value10;
    return arg1;
}
}   // namespace f4m_14030b830

// @f4 0x14030b8a0
namespace f4m_14030b8a0 {
struct TESKey;  // TESKey
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<TESKey*, BSScrapArrayAllocator>
struct TESKeyPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_14030b8a0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESKeyPtrArrayScrap::FUN_14030b8a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_14030b8a0

// @f4 0x14030b8d0
namespace f4m_14030b8d0 {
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

    void FUN_14030b8d0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14030b8d0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14030b8d0

// @f4 0x14030b900
namespace f4m_14030b900 {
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

    void FUN_14030b900();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14030b900()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14030b900

// @f4 0x14030b940
namespace f4m_14030b940 {
extern uint8_t DAT_142c49db8;

struct Form {
    uint8_t pad0[0x1a];
    uint8_t type;
};

struct Functor {
    void* vt;
    void* alloc;
};

struct Obj {
    uint8_t pad0[0x8];
    void* data;
    uint32_t cap;
    uint8_t pad14[0x4];
    uint8_t arr[8];
    Form* target;
    uint8_t flag;
};

uint32_t FUN_141b10d80(void* arr, Functor* f, uint32_t cap, uint32_t itemSize);

uint32_t FUN_14030b940(Obj* self, Form** pp)
{
    Form* item = *pp;
    if (item != nullptr)
    {
        if (item == self->target)
        {
            self->flag = 1;
        }
        else if (item->type == 0x2f)
        {
            Functor functor;
            ((void**)&functor)[0] = &DAT_142c49db8;
            functor.alloc = self;
            uint32_t idx = FUN_141b10d80((uint8_t*)self + 0x18, &functor, self->cap, 8);
            Form** slot = (Form**)((uint8_t*)self->data + (uint64_t)idx * 8);
            if (slot != nullptr)
                *slot = item;
        }
    }
    return 1;
}
}   // namespace f4m_14030b940

// @f4 0x14030b9c0
namespace f4m_14030b9c0 {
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
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t FUN_14030b9c0(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(value));
    new (array->elements + index) void*(value);
    return index;
}
}   // namespace f4m_14030b9c0

// @f4 0x14030ba20
namespace f4m_14030ba20 {
struct TESKey;  // TESKey
class ScrapHeap;

// BSTArray<TESKey*, BSScrapArrayAllocator>
struct TESKeyPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESKeyPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESKey*));
}
}   // namespace f4m_14030ba20

// @f4 0x14030ba60
namespace f4m_14030ba60 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14030ba60(bool enable);
};

void NiCamera::FUN_14030ba60(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14030ba60

// @f4 0x14030bab0
namespace f4m_14030bab0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14030bab0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_14030bab0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14030bab0::FUN_14030bab0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14030bab0

// @f4 0x14030bb20
namespace f4m_14030bb20 {
// addr: 0x14030bb20
// src: reasoned (stream buffer constructor with two array members)

extern "C" void FUN_141b47f50(void* self);
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_141b11250(void* self);
extern "C" void FUN_141b10fc0(void* self);

struct HeapPart_14030bb20
{
    HeapPart_14030bb20() { FUN_141b10fd0(this); }
    ~HeapPart_14030bb20() { FUN_141b11250(this); }
    void*    data;
    uint32_t capacity;
};

struct BasePart_14030bb20
{
    BasePart_14030bb20() { FUN_141b10d00(this); }
    ~BasePart_14030bb20() { FUN_141b10fc0(this); }
    uint32_t size;
};

struct ArrayPart_14030bb20 : HeapPart_14030bb20, BasePart_14030bb20
{
};

struct ScrapPart_14030bb20
{
    ScrapPart_14030bb20(uint32_t a_size)
    {
        size = a_size;
        FUN_141b47f50(this);
        flags = 0;
        cursor = buffer;
    }

    void*    buffer;   // 0x00
    uint32_t size;     // 0x08
    void*    cursor;   // 0x10
    uint16_t flags;    // 0x18
};

struct FormStreamer_14030bb20 : ScrapPart_14030bb20
{
    FormStreamer_14030bb20(uint32_t a_size);

    ArrayPart_14030bb20 array1;  // 0x20
    ArrayPart_14030bb20 array2;  // 0x38
    bool      done;    // 0x50
};

FormStreamer_14030bb20::FormStreamer_14030bb20(uint32_t a_size) : ScrapPart_14030bb20(a_size)
{
    done = false;
}
}   // namespace f4m_14030bb20

// @f4 0x14030bb80
namespace f4m_14030bb80 {
class TESFile;

// The save game's write buffer.
struct SaveBuffer
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;

    void WriteByte(uint8_t value)
    {
        *cursor = value;
        ++cursor;
    }

    void WriteUInt32(uint32_t value)
    {
        const uint8_t* bytes = reinterpret_cast<const uint8_t*>(&value);
        for (int i = 0; i < 4; ++i)
            WriteByte(bytes[i]);
    }
};

// Writes one plugin entry to the save buffer.
struct SaveFileEntryWriter
{
    explicit SaveFileEntryWriter(SaveBuffer* buffer) : buffer(buffer) {}

    SaveBuffer* buffer;
};

// A BSTArray of pointers.
struct PointerArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// The loaded plugins, full and light.  src: modding community
struct TESFileCollection
{
    PointerArray files;
    PointerArray smallFiles;
};

// src: modding community (layout of the game's form data handler)
struct TESDataHandler
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    PointerArray formArrays[0x9F];
    void* regionList;
    uint64_t unkF58;
    uint64_t unkF60;
    uint64_t unkF68;
    uint64_t unkF70;
    uint64_t unkF78;
    uint64_t unkF80;
    uint64_t unkF88;
    uint64_t unkF90;
    uint64_t unkF98;
    uint32_t nextID;
    TESFile* activeFile;
    BSSimpleList<TESFile*> files;
    TESFileCollection compiledFileCollection;
};

extern TESDataHandler* DAT_1458cf080;

void FUN_14030c280(PointerArray* files, const SaveFileEntryWriter& writer);
void FUN_14030c360(PointerArray* files, const SaveFileEntryWriter& writer);

// Writes the version and the names of the loaded plugins, full ones first, then light ones.
void FUN_14030bb80(SaveBuffer* buffer)
{
    buffer->WriteUInt32(2);
    TESDataHandler* dataHandler = DAT_1458cf080;

    buffer->WriteUInt32(dataHandler->compiledFileCollection.files.base.size);
    FUN_14030c280(&dataHandler->compiledFileCollection.files, SaveFileEntryWriter(buffer));

    buffer->WriteUInt32(dataHandler->compiledFileCollection.smallFiles.base.size);
    FUN_14030c360(&dataHandler->compiledFileCollection.smallFiles, SaveFileEntryWriter(buffer));
}
}   // namespace f4m_14030bb80

// @f4 0x14030bc80
namespace f4m_14030bc80 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14030bc80Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A plugin file.  src: f4decomp_symbols.json (TESFile::GetCompileIndex)
class TESFile {
public:
    uint8_t GetCompileIndex();
};

// The loaded plugin files.  src: f4decomp_symbols.json (TESDataHandler::GetListFile)
class TESDataHandler {
public:
    TESFile* GetListFile(const char* apFileName);
};

// The data handler singleton.
extern TESDataHandler* DAT_1458cf080;

// A BSTArray<TESFile*, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (TESFileCollection field types)
class Unknown14030bc80FileArray {
public:
    void Add(TESFile* const& arFile)
    {
        Unknown14030bc80Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(TESFile*));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            TESFile** slot = static_cast<TESFile**>(allocator.data) + index;
            if (slot) {
                *slot = arFile;
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The plugin files a form stream refers to.  src: PC_PDB_2019 TESFileCollection
class TESFileCollection {
public:
    Unknown14030bc80FileArray FileA;
    Unknown14030bc80FileArray SmallFileA;
};

namespace BSStreamer {

// The scrap-heap buffer of a streamer.  src: PC_PDB_2019 BSStreamer::ScrapAllocator
class ScrapAllocator {
public:
    uint8_t* BufferA;
    uint32_t uiSize;
};

// Reads and writes values at a position in a buffer.  src: PC_PDB_2019 BSStreamer::BaseT
template <class Allocator>
class BaseT : public Allocator {
public:
    // Reads a value byte by byte.
    template <class T>
    BaseT& operator>>(T& arValue)
    {
        uint8_t* pValue = reinterpret_cast<uint8_t*>(&arValue);
        for (uint32_t i = 0; i < sizeof(T); ++i) {
            pValue[i] = *pLoc++;
        }
        return *this;
    }

    // Reads a string: its length, then its characters.
    BaseT& operator>>(char* apString)
    {
        uint32_t uiLength;
        *this >> uiLength;
        if (uiLength) {
            strcpy_s(apString, uiLength, reinterpret_cast<const char*>(pLoc));
            pLoc += uiLength;
        }
        return *this;
    }

    uint8_t* pLoc;
    uint16_t usVersion;
};

// src: PC_PDB_2019 BSStreamer::ScrapStreamer
class ScrapStreamer : public BaseT<ScrapAllocator> {
};

// A stream of forms and the plugin files they come from.  src: PC_PDB_2019 BSStreamer::BGSFormStreamer
class BGSFormStreamer {
public:
    void ReadHeader();

    ScrapStreamer Streamer;
    TESFileCollection Files;
    bool bMissingFiles;
};

// Reads the header: the version, then the plugin files (and, from version 2, the small plugin files).
// src: PC_PDB_2019 0x14030bc80
void BGSFormStreamer::ReadHeader()
{
    uint32_t version = 0;
    Streamer >> version;
    Streamer.usVersion = static_cast<uint16_t>(version);
    uint32_t filecount = 0;
    Streamer >> filecount;
    for (uint32_t i = 0; i < filecount; ++i) {
        char pfilename[260];
        memset(pfilename, 0, sizeof(pfilename));
        Streamer >> pfilename;
        TESFile* pFile = DAT_1458cf080->GetListFile(pfilename);
        if (!pFile || pFile->GetCompileIndex() == 0xff) {
            bMissingFiles = true;
        }
        Files.FileA.Add(pFile);
    }
    if (version >= 2) {
        Streamer >> filecount;
        for (uint32_t i = 0; i < filecount; ++i) {
            char pfilename[260];
            memset(pfilename, 0, sizeof(pfilename));
            Streamer >> pfilename;
            TESFile* pFile = DAT_1458cf080->GetListFile(pfilename);
            if (!pFile || pFile->GetCompileIndex() == 0xff) {
                bMissingFiles = true;
            }
            Files.SmallFileA.Add(pFile);
        }
    }
}

}
}   // namespace f4m_14030bc80

// @f4 0x14030bfd0
namespace f4m_14030bfd0 {
struct Writer_14030bfd0 {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;
};

struct Source_14030bfd0 {
    uint8_t unk00[0x14];
    uint32_t value;
};

extern "C" void FUN_14030bfd0(Writer_14030bfd0* self, Source_14030bfd0* src)
{
    uint32_t value = (src != nullptr) ? src->value : 0;
    uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
    self->cursor[0] = bytes[0];
    ++self->cursor;
    self->cursor[0] = bytes[1];
    ++self->cursor;
    self->cursor[0] = bytes[2];
    ++self->cursor;
    self->cursor[0] = bytes[3];
    ++self->cursor;
}
}   // namespace f4m_14030bfd0
