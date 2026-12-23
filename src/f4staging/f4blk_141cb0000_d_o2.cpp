// src/f4staging/f4blk_141cb0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiRefObject.h"
#include "Setting.h"
#include <string.h>

// @f4 0x141cbd080
namespace f4m_141cbd080 {
// src: PC_PDB_2019 0x141cbd080

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long lRefCount;   // +08
};

class NiAVObject : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* p = pObject;
        if (p)
        {
            const long lCount = _InterlockedDecrement(&p->lRefCount);
            if (lCount == 0)
                p->DeleteThis();
        }
    }
    operator T*() const { return pObject; }
    T* pObject;
};

template <class T>
struct BSTArrayIterator
{
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    T& operator*() const { return *pItem; }
    T* pItem;
};


template <class T>
class PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(data) + size); }

    __forceinline void clear()
    {
        T* pItems = static_cast<T*>(data);
        if (pItems)
        {
            const unsigned int uiSize = size;
            if (uiSize)
            {
                unsigned __int64 uiCount = uiSize;
                do
                {
                    pItems->~T();
                    ++pItems;
                } while (--uiCount);
            }
            size = 0;
        }
    }
};

class BSPortalGraph : public NiRefObject
{
public:
    void ProcessQueuedRemovals();
private:
    
    void DetachSafeQAlwaysRenderChild(NiAVObject* apChild);
public:
    typedef PointerArray<NiPointer<NiAVObject> > ObjectArray;

    char pad10[0x90 - 0x10];
    ObjectArray kDetachAlwaysRenderQueue;   // +0x90
};

void BSPortalGraph::ProcessQueuedRemovals()
{
    for (ObjectArray::iterator it = kDetachAlwaysRenderQueue.begin(), itEnd = kDetachAlwaysRenderQueue.end(); it != itEnd; ++it)
    {
        auto DetachChild = [&]()
        {
            if (*it != nullptr)
                DetachSafeQAlwaysRenderChild(*it);
        };
        DetachChild();
    }
    kDetachAlwaysRenderQueue.clear();
}
}   // namespace f4m_141cbd080

// @f4 0x141cbd140
namespace f4m_141cbd140 {
struct Resource
{
    const void* dispatch;
    long references;
};

struct ResourceArray
{
    Resource** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

struct ResourceCollection
{
    uint8_t collectionState[0xa8];
    ResourceArray resources;
};

extern const char DAT_142c4a948;

struct ArrayAllocatorBinding
{
    const void* dispatch;
    ResourceArray* array;

    explicit ArrayAllocatorBinding(ResourceArray* storage) : dispatch(&DAT_142c4a948), array(storage) {}
};

uint32_t FUN_141b10d80(uint32_t* count, ArrayAllocatorBinding* allocator, uint32_t capacity, uint32_t entrySize);

struct ResourcePtr
{
    Resource* resource;

    explicit ResourcePtr(Resource* value) throw() : resource(value)
    {
        _InterlockedIncrement(&value->references);
    }
};

void FUN_141cbd140(ResourceCollection* collection, Resource* resource)
{
    if (resource)
    {
        ResourceArray& resources = collection->resources;
        ArrayAllocatorBinding allocator(&resources);
        const uint32_t index = FUN_141b10d80(&resources.count, &allocator, resources.capacity, sizeof(ResourcePtr));
        if (index != uint32_t(-1))
            new (resources.entries + index) ResourcePtr(resource);
    }
}
}   // namespace f4m_141cbd140

// @f4 0x141cbd1b0
namespace f4m_141cbd1b0 {
struct EntryArray
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct Object
{
    uint8_t unknown000[0xa8];
    EntryArray items;
};

void FUN_141cbeaf0(EntryArray* array, int index, int flag);

void FUN_141cbd1b0(Object* object, void* value)
{
    EntryArray* array = &object->items;
    int index = -1;
    uint32_t count = array->count;
    for (uint32_t i = 0; i < count && index == -1; ++i)
    {
        if (array->entries[i] == value)
            index = (int)i;
    }
    if (index != -1)
        FUN_141cbeaf0(array, index, 1);
}
}   // namespace f4m_141cbd1b0

// @f4 0x141cbd210
namespace f4m_141cbd210 {
struct Item_141cbd210 {
    char unk00[0xc0];
    int stamp;  // c0
};

struct Ref_141cbd210 {
    char unk000[0x10];
    Item_141cbd210* item;  // 10
    char unk018[0x128];
    int stamp;             // 140
};

// src: reasoned; true when the reference still points at the item with the same stamp. Name unknown.
bool FUN_141cbd210(const Item_141cbd210* item, const Ref_141cbd210* ref)
{
    return item == ref->item && item->stamp == ref->stamp;
}
}   // namespace f4m_141cbd210

// @f4 0x141cbd230
namespace f4m_141cbd230 {
// src: modding community, scene graph inheritance
class NiObject : public NiRefObject {};
class NiObjectNET : public NiObject {};
class NiAVObject : public NiObjectNET {};

class NiNode;
class BSMultiBoundRoom;
class BSOcclusionShape;
class BSPortal;

// src: modding community, intrusive scene graph pointer
template <class T>
class NiPointer {
public:
    explicit NiPointer(T* object) : object(object)
    {
        if (object)
            object->IncRefCount();
    }

    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object)
            object->IncRefCount();
    }

    ~NiPointer() throw() // Q14: Releasing a reference is a non-throwing operation.
    {
        if (object)
            object->DecRefCount();
    }

    T* Get() const { return object; } // src: reasoned, access to the retained object

private:
    T* object; // src: reasoned, retained object
};

// src: modding community, linked list with head, tail and count
template <class T>
class NiTPointerList {
    struct Node {
        Node* next;
        Node* previous;
        T item;
    };

    Node* head;
    Node* tail;
    uint32_t count;
};

// src: PC_PDB_2019, array layout and element construction
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }

    template <class U>
    uint32_t Add(U item) throw() // Q14: Allocation failure is reported by the index.
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const uint32_t index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != UINT32_MAX)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

// src: PC_PDB_2019 0x141cbd230
class BSPortalGraph : public NiRefObject {
    void AttachSafeQAlwaysRenderChild(NiAVObject* pkChild);

    NiTPointerList<BSOcclusionShape*> lOccluderList;
    NiTPointerList<BSPortal*> lPortalList;
    BSTArray<NiPointer<BSMultiBoundRoom>> lMultiBoundRoomList;
    BSTArray<NiPointer<NiAVObject>> m_kAlwaysRenderChildren;
    NiPointer<NiNode> spPortalNodeRoot;
    BSTArray<NiPointer<NiAVObject>> kAttachAlwaysRenderQueue;
    BSTArray<NiPointer<NiAVObject>> kDetachAlwaysRenderQueue;
    BSTArray<NiPointer<NiNode>> kUnboundNodes;
    uint32_t uiWorldID;
};

// src: PC_PDB_2019 0x1400078e0
class AutoMemContext {
public:
    explicit AutoMemContext(uint32_t context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    uint32_t previousContext;
};

// src: PC_PDB_2019 0x141cbd230
void BSPortalGraph::AttachSafeQAlwaysRenderChild(NiAVObject* pkChild)
{
    const uint32_t portalGraphMemoryContext = 24; // src: reasoned, allocation context used for portal graph children
    AutoMemContext memoryContext(portalGraphMemoryContext);
    if (!pkChild)
        return;

    bool alreadyAttached = false;
    for (uint32_t index = 0; index < m_kAlwaysRenderChildren.GetSize(); ++index) {
        const NiPointer<NiAVObject> child = m_kAlwaysRenderChildren[index];
        if (child.Get() && child.Get() == pkChild)
            alreadyAttached = true;
    }

    if (!alreadyAttached)
        m_kAlwaysRenderChildren.Add(pkChild);
}
}   // namespace f4m_141cbd230

// @f4 0x141cbd4d0
namespace f4m_141cbd4d0 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_141cbd4d0(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_141cbd4d0

// @f4 0x141cbd540
namespace f4m_141cbd540 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_141cbd540: hash a 64-bit value with the supplied seed.
uint32_t FUN_141cbd540(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141cbd540

// @f4 0x141cbd560
namespace f4m_141cbd560 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_141cbd560(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_141cbd560

// @f4 0x141cbd5a0
namespace f4m_141cbd5a0 {
struct ScatterTableEntry141cbd5a0
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry141cbd5a0* next;
};

struct ScatterTable141cbd5a0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141cbd5a0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_141cbd5a0(ScatterTable141cbd5a0* table, ScatterTableEntry141cbd5a0* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141cbd5a0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141cbd5a0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry141cbd5a0* next = entry->next;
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
}   // namespace f4m_141cbd5a0

// @f4 0x141cbd6b0
namespace f4m_141cbd6b0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141cbd6b0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141cbd6b0

// @f4 0x141cbd700
namespace f4m_141cbd700 {
struct Resource;
struct ResourceArray
{
    Resource** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int32_t FUN_141cbd700(Resource* const& resource, uint32_t start) const;
};

int32_t ResourceArray::FUN_141cbd700(Resource* const& resource, uint32_t start) const
{
    int32_t found = -1;
    for (uint32_t index = start; index < count && found == -1; ++index)
    {
        if (entries[index] == resource)
            found = index;
    }
    return found;
}
}   // namespace f4m_141cbd700

// @f4 0x141cbd750
namespace f4m_141cbd750 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141cbd750(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141cbd750

// @f4 0x141cbd7a0
namespace f4m_141cbd7a0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141cbd7a0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141cbd7a0

// @f4 0x141cbd7f0
namespace f4m_141cbd7f0 {
// The same machine code as Find<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&) (0x14001cf40); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_141cbd7f0(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141cbd7f0

// @f4 0x141cbd840
namespace f4m_141cbd840 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_141cbd840(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_141cbd840(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_141cbd840

// @f4 0x141cbd8b0
namespace f4m_141cbd8b0 {
struct Entry;
struct EntryArray
{
    Entry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

bool FUN_141cbd8b0(const EntryArray* array, Entry* const& entry)
{
    const uint32_t missing = uint32_t(-1);
    const uint32_t count = array->count;
    uint32_t found = missing;
    uint32_t index = 0;
    if (index < count)
    {
        size_t byteOffset = 0;
        do
        {
            if (found != missing)
                break;
            Entry** entries = array->entries;
            Entry* current = *reinterpret_cast<Entry**>(
                reinterpret_cast<unsigned char*>(entries) + byteOffset);
            if (current == entry)
                found = index;
            ++index;
            byteOffset += sizeof(Entry*);
        } while (index < count);
    }
    return found != missing;
}
}   // namespace f4m_141cbd8b0

// @f4 0x141cbd910
namespace f4m_141cbd910 {
// Linear search container: elements follow the pointer at offset zero, and the
// element count is stored at offset 0x10.
struct SearchArray {
    const uint64_t* data;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t size;
};

// Returns whether the array contains the pointed-to value.
bool FUN_141cbd910(const SearchArray* array, const uint64_t* value)
{
    uint32_t found = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < array->size && found == 0xFFFFFFFFu; ++i) {
        if (array->data[i] == *value) {
            found = i;
        }
    }
    return found != 0xFFFFFFFFu;
}
}   // namespace f4m_141cbd910

// @f4 0x141cbd970
namespace f4m_141cbd970 {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_141cbd970(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141cbd970

// @f4 0x141cbd9d0
namespace f4m_141cbd9d0 {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_141cbd9d0(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141cbd9d0

// @f4 0x141cbda30
namespace f4m_141cbda30 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_141cbda30(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_141cbda30

// @f4 0x141cbdaf0
namespace f4m_141cbdaf0 {
struct Entry {
    uint64_t reserved00;
    void* value;
    void* handle;
};

struct Owner {
    uint32_t reserved00;
    int32_t count;
    int32_t size08;
    int32_t size0C;
    uint8_t pad10[0x10];
    Entry* entries;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141cf0a50(void* value);
void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, Entry* entries, int zero);

void FUN_141cbdaf0(Owner* self, void*, bool clearEntries)
{
    if (self->entries != NULL) {
        int n = self->count;
        if (n != 0) {
            Entry* cursor = self->entries;
            do {
                --n;
                if (cursor->handle != NULL) {
                    FUN_141cf0a50(cursor->value);
                    cursor->handle = NULL;
                }
                ++cursor;
            } while (n != 0);
        }
        if (clearEntries) {
            Entry* entries = self->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, entries, 0);
            self->count = 0;
            self->entries = NULL;
        }
    } else {
        self->count = 0;
    }
    self->size08 = self->count;
    self->size0C = self->count;
}
}   // namespace f4m_141cbdaf0

// @f4 0x141cbdbb0
namespace f4m_141cbdbb0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_141cbe680(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_141cbdbb0(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_141cbdbb0(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_141cbe680(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141cbdbb0

// @f4 0x141cbdd20
namespace f4m_141cbdd20 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141cbe850(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141cbdbb0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141cbdd20(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141cbdbb0(table, table->entries, keyHash, key, value, extra)) {
        FUN_141cbe850(table);
    }
}
}   // namespace f4m_141cbdd20

// @f4 0x141cbddc0
namespace f4m_141cbddc0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141cbddc0: construct the array allocator and base, then return it.
void* FUN_141cbddc0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141cbddc0

// @f4 0x141cbdf20
namespace f4m_141cbdf20 {
struct RefBase_141cbdf20 {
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

struct Elem_141cbdf20 { RefBase_141cbdf20* obj; };

struct ScrapArr_141cbdf20 {
    Elem_141cbdf20* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_141cbdf20();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_141cbdf20::FUN_141cbdf20() {
    Elem_141cbdf20* p = data;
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
}   // namespace f4m_141cbdf20

// @f4 0x141cbdfe0
namespace f4m_141cbdfe0 {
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

void FUN_141cbe7d0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_141cbdfe0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_141cbe7d0(entry, &entry->owner);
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
}   // namespace f4m_141cbdfe0
