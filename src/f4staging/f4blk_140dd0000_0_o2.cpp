// src/f4staging/f4blk_140dd0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x140dd0000
namespace f4m_140dd0000 {
// The intrusive ref-counted base of an animation graph data channel.  // src: PDB 1.10.155
struct AnimationGraphDataChannel
{
    void* pad0;             // +0
    volatile long refCount; // +8  BSIntrusiveRefCounted::m_uiRefCount
};

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    void* pScrapHeap;
    AnimationGraphDataChannel** pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t FUN_141b10d80(BSTArrayBase* base, ScrapAllocatorFunctor* functor, uint32_t allocSize, uint32_t itemSize);

// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct AnimationGraphChannelScrapArray
{
    BSScrapArrayAllocator allocator; // +0
    BSTArrayBase base;               // +0x18
};

// BSTArray<...>::Add  // src: PDB 1.10.155
uint32_t FUN_140dd0000(AnimationGraphChannelScrapArray* array, AnimationGraphDataChannel* value)
{
    ScrapAllocatorFunctor functor;
    functor.vftable = DAT_142c49db8;
    functor.pAllocator = &array->allocator;
    uint32_t index = FUN_141b10d80(&array->base, &functor, array->allocator.uiAllocSize, 8u);
    if (index != 0xFFFFFFFFu)
    {
        AnimationGraphDataChannel** dest = &array->allocator.pBuffer[index];
        if (dest != nullptr)
        {
            *dest = value;
            if (value != nullptr)
                _InterlockedIncrement(&value->refCount);
        }
    }
    return index;
}
}   // namespace f4m_140dd0000

// @f4 0x140dd0070
namespace f4m_140dd0070 {
struct RefCountedObject
{
    const void* dispatch;
    volatile long referenceCount;
};

struct ObjectReference
{
    RefCountedObject* object;

    explicit ObjectReference(RefCountedObject* value) : object(value)
    {
        if (value)
        {
            _InterlockedIncrement(&value->referenceCount);
        }
    }
};

struct ScrapHeap;
struct AllocatorFunctorVTable;

struct ScrapStorage
{
    ScrapHeap* heap;
    ObjectReference* entries;
    uint32_t capacity;
};

struct ScrapArray : ScrapStorage
{
    uint32_t count;
};

struct AllocatorFunctor
{
    const AllocatorFunctorVTable* dispatch;
    ScrapStorage* storage;
};

extern const AllocatorFunctorVTable DAT_142c49db8;
uint32_t FUN_141b10d80(uint32_t* count, AllocatorFunctor* allocator,
                       uint32_t capacity, uint32_t elementSize);

uint32_t FUN_140dd0070(ScrapArray* array, RefCountedObject* object)
{
    AllocatorFunctor allocator = { &DAT_142c49db8, array };
    const uint32_t index = FUN_141b10d80(&array->count, &allocator, array->capacity, sizeof(*array->entries));
    if (index != UINT32_MAX)
    {
        new (array->entries + index) ObjectReference(object);
    }
    return index;
}
}   // namespace f4m_140dd0070

// @f4 0x140dd00e0
namespace f4m_140dd00e0 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t FUN_140dd00e0(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace f4m_140dd00e0

// @f4 0x140dd0150
namespace f4m_140dd0150 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t FUN_140dd0150(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace f4m_140dd0150

// @f4 0x140dd01c0
namespace f4m_140dd01c0 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;
};

// One reference-counted engine object.  src: reasoned name
struct ArrayItem {
    const void* dispatch;
    volatile long referenceCount;
};

// An array slot that owns one reference to an engine object.  src: reasoned name
struct ItemPointer {
    ArrayItem* pointer;

    explicit ItemPointer(ArrayItem* entry) : pointer(entry)
    {
        if (entry)
            _InterlockedIncrement(&entry->referenceCount);
    }
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// An array of owning pointers whose storage comes from a scrap heap.  src: reasoned name
class PointerArray : public BSScrapArrayAllocator {
public:
    ItemPointer* items;      // 0x08
    uint32_t capacity;       // 0x10
    uint32_t unk14;          // 0x14
    BSTArrayBase base;       // 0x18
};

uint32_t FUN_140dd01c0(PointerArray* array, ArrayItem* entry)
{
    const uint32_t available = array->capacity;
    ScrapArrayAllocatorFunctor allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(ItemPointer));
    if (index != UINT32_MAX)
        new (array->items + index) ItemPointer(entry);
    return index;
}
}   // namespace f4m_140dd01c0

// @f4 0x140dd0230
namespace f4m_140dd0230 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t FUN_140dd0230(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace f4m_140dd0230

// @f4 0x140dd02a0
namespace f4m_140dd02a0 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t FUN_140dd02a0(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace f4m_140dd02a0

// @f4 0x140dd0310
namespace f4m_140dd0310 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t FUN_140dd0310(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace f4m_140dd0310

// @f4 0x140dd0380
namespace f4m_140dd0380 {
class Primary_140dd0380
{
public:
    virtual void Primary0();
};

class Secondary_140dd0380
{
public:
    virtual void Secondary0();
};

class Object_140dd0380 : public Primary_140dd0380, public Secondary_140dd0380
{
};

// src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    Secondary_140dd0380** data; // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_140dd0380 : public BSScrapArrayAllocator
{
public:
    uint32_t FUN_140dd0380(Object_140dd0380* object);

    BSTArrayBase base;          // 0x18
};

uint32_t ScrapArray_140dd0380::FUN_140dd0380(Object_140dd0380* object)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
    {
        Secondary_140dd0380** slot = data + index;
        if (slot)
            *slot = object;
    }
    return index;
}
}   // namespace f4m_140dd0380

// @f4 0x140dd0520
namespace f4m_140dd0520 {
class ScrapHeap;

struct BSScrapArrayOfPointers_140dd0520 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers_140dd0520::AddUnique(void* const& item)
{
    uint32_t index = Find(item);
    if (index == 0xFFFFFFFF) {
        index = Push(item);
    }
    return index;
}
}   // namespace f4m_140dd0520

// @f4 0x140dd05d0
namespace f4m_140dd05d0 {
uint64_t FUN_141b10f40(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c4b9d0[];

void FUN_140dd05d0(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1);
    if ((value1 + static_cast<uint32_t>(arg2)) <= (value2 & ~(1u << 31))) {
        return;
    }
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c4b9d0);
    FUN_141b10f40((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), (value2 & ~(1u << 31)), (value1 + static_cast<uint32_t>(arg2)), 8);
    return;
}
}   // namespace f4m_140dd05d0

// @f4 0x140dd0810
namespace f4m_140dd0810 {
struct ScatterTableEntry140dd0810
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140dd0810* next;
};

struct ScatterTable140dd0810
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140dd0810* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140dd0810(ScatterTable140dd0810* table, ScatterTableEntry140dd0810* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140dd0810* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140dd0810* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140dd0810* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140dd0810

// @f4 0x140dd0f20
namespace f4m_140dd0f20 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140dd0f20(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dd0f20

// @f4 0x140dd0f70
namespace f4m_140dd0f70 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140dd0f70(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dd0f70

// @f4 0x140dd0fc0
namespace f4m_140dd0fc0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140dd0fc0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dd0fc0
