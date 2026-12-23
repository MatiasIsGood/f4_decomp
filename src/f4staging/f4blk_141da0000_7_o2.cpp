// src/f4staging/f4blk_141da0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>

// @f4 0x141da7920
namespace f4m_141da7920 {
class Entry;
class Target;

extern "C" void FUN_141dab060(Entry* entry, Target* target);

class EntryArray
{
public:
    void FUN_141da7920(Target* target);

    uint8_t unknown000[0x60];
    Entry** entries;
    uint8_t unknown068[0x8];
    uint32_t count;
};

void EntryArray::FUN_141da7920(Target* target)
{
    Entry** current = count == 0 ? 0 : entries;
    Entry** end = count == 0 ? 0 : entries + count;
    for (; current != end; ++current)
    {
        Entry* entry = *current;
        FUN_141dab060(entry, target);
    }
}
}   // namespace f4m_141da7920

// @f4 0x141da7980
namespace f4m_141da7980 {
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
        const T* ptr;
    public:
        const_iterator(const T* p) : ptr(p) {}
        const T& operator*() const { return *ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const const_iterator& other) const { return ptr != other.ptr; }
    };
    const T* buffer() const { return static_cast<const T*>(this->data); }
    const_iterator begin() const { return size == 0 ? 0 : buffer(); }
    const_iterator end() const { return size ? buffer() + size : 0; }
};

class hclClothData;
class hclClothInstance
{
    unsigned char instanceState[0x1c];
public:
    float timing;
};
class NiExtraData { unsigned char storage[0x18]; };
class BSClothExtraData : public NiExtraData
{
    BSTArray<hkRefPtr<hclClothData> > ClothDataA;
    struct SkeletonSetStorage { unsigned char storage[0x30]; } SkeletonSet;
    BSTArray<hkRefPtr<hclClothInstance> > ClothInstanceA;
public:
    float GetTimingData() const;
};

extern unsigned int DAT_146542c38;

// src: PC_PDB_2019 0x141da7980
float BSClothExtraData::GetTimingData() const
{
    float total = 0.0f;
    for (const auto& instance : ClothInstanceA)
    {
        const float time = DAT_146542c38 * instance->timing;
        total += time > 0.0f ? time : 0.0f;
    }
    return total;
}
}   // namespace f4m_141da7980

// @f4 0x141da79f0
namespace f4m_141da79f0 {
struct SimClothInstance {
    uint8_t pad00[0x194];
    uint32_t targetLODLevel;
};

struct ClothInstance {
    uint8_t pad00[0x40];
    SimClothInstance** simCloths;
    int32_t simClothCount;
};

struct ClothInstanceArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    struct iterator {
        ClothInstance** ptr;
        iterator(ClothInstance** p) : ptr(p) {}
        ClothInstance*& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
    };

    iterator begin() const {
        return iterator(base.size == 0 ? 0 : static_cast<ClothInstance**>(allocator.data));
    }

    iterator end() const {
        return iterator(base.size == 0 ? 0 : static_cast<ClothInstance**>(allocator.data) + base.size);
    }
};

struct BSClothExtraData {
    uint8_t pad00[0x60];
    ClothInstanceArray instances;
};

void FUN_141da79f0(BSClothExtraData* extraData, uint32_t targetLODLevel) {
    for (ClothInstance* instance : extraData->instances) {
        if (instance->simClothCount > 0) {
            instance->simCloths[0]->targetLODLevel = targetLODLevel;
        }
    }
}
}   // namespace f4m_141da79f0

// @f4 0x141da7a40
namespace f4m_141da7a40 {
template <class Entry>
struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    Entry* Iterator(size_t index, uint32_t length) const
    {
        Entry* iterator = 0;
        if (length)
            iterator = entries + index;
        return iterator;
    }
};

struct BehaviorNode
{
    uint8_t runtimeState[0x1b7];
    bool enabled;
};

struct NodeGroup
{
    uint8_t groupState[0x40];
    BehaviorNode** nodes;
    int32_t nodeCount;
};

struct NodeGraph
{
    uint8_t graphState[0x60];
    EntryArray<NodeGroup*> groups;

    void FUN_141da7a40(bool enabled);
};

void NodeGraph::FUN_141da7a40(bool enabled)
{
    const uint32_t count = groups.count;
    NodeGroup** current = groups.Iterator(0, count);
    NodeGroup** end = groups.Iterator(count, count);
    while (current != end)
    {
        NodeGroup* group = *current;
        if (group->nodeCount > 0)
            group->nodes[0]->enabled = enabled;
        ++current;
    }
}
}   // namespace f4m_141da7a40

// @f4 0x141da7a90
namespace f4m_141da7a90 {
struct SceneResource;
struct ResourceCollector;

struct ResourceGroup
{
    void* dispatch;
    uint64_t stateAt08;
    uint64_t stateAt10;
    uint64_t stateAt18;
    uint64_t stateAt20;
    uint64_t stateAt28;
    uint64_t stateAt30;
    uint64_t stateAt38;
    SceneResource** resources;
    int32_t resourceCount;
};

struct GroupArray
{
    ResourceGroup** entries;
    uint64_t capacity;
    uint32_t count;

    ResourceGroup** IteratorAt(uint32_t index, uint32_t available) const
    {
        ResourceGroup** iterator = 0;
        if (available)
            iterator = entries + index;
        return iterator;
    }
};

struct ResourceGroups
{
    void* dispatch;
    uint64_t stateAt08;
    uint64_t stateAt10;
    uint64_t stateAt18;
    uint64_t stateAt20;
    uint64_t stateAt28;
    uint64_t stateAt30;
    uint64_t stateAt38;
    uint64_t stateAt40;
    uint64_t stateAt48;
    uint64_t stateAt50;
    uint64_t stateAt58;
    GroupArray groups;

    void FUN_141da7a90(ResourceCollector* collector) const;
};

void FUN_141daf3e0(SceneResource* resource, ResourceCollector* collector);

void ResourceGroups::FUN_141da7a90(ResourceCollector* collector) const
{
    const uint32_t count = groups.count;
    ResourceGroup** current = groups.IteratorAt(0, count);
    ResourceGroup** end = groups.IteratorAt(count, count);
    for (; current != end; ++current)
    {
        ResourceGroup* group = *current;
        if (group->resourceCount > 0)
            FUN_141daf3e0(group->resources[0], collector);
    }
}
}   // namespace f4m_141da7a90

// @f4 0x141da7b10
namespace f4m_141da7b10 {
union RefCountWord {
    long raw;
    struct {
        uint32_t count : 16;
        uint32_t flags : 16;
    } bits;
};

// Object with a 16-bit reference count in the low half of its count word.
class SharedResource {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void DeleteThis();

    bool IsCounted() const { return refFlags != 0; }
    void IncRef() {
        long oldValue;
        long newValue;
        do {
            oldValue = refWord;
            RefCountWord word;
            word.raw = oldValue;
            word.bits.count = word.bits.count + 1;
            newValue = word.raw;
        } while (_InterlockedCompareExchange(&refWord, newValue, oldValue) != oldValue);
    }
    uint16_t DecRef() {
        long oldValue;
        long newValue;
        do {
            oldValue = refWord;
            RefCountWord word;
            word.raw = oldValue;
            word.bits.count = word.bits.count - 1;
            newValue = word.raw;
        } while (_InterlockedCompareExchange(&refWord, newValue, oldValue) != oldValue);
        return static_cast<uint16_t>(newValue);
    }

    union {
        volatile long refWord;
        struct {
            uint16_t refCount;
            uint16_t refFlags;
        };
    };
};

struct ResourceInsertHint {};

void FUN_141b10830(uint32_t& crc, SharedResource* key, uint32_t seed);

struct ResourceSet {
    uint8_t unk00[0x20];
    void* entries;

    bool FUN_141da8970(void* tableEntries, uint32_t hash, SharedResource* const& key, SharedResource* const& value,
                       ResourceInsertHint& hint);
    void FUN_141daa4b0();
};

struct ResourceOwner {
    uint8_t unk00[0x38];
    ResourceSet resources;
};

struct ResourceRegistrar {
    ResourceOwner* owner;

    int FUN_141da7b10(SharedResource* resource);
};

// Adds the resource to the owner's set, growing the set until the insert succeeds.
int ResourceRegistrar::FUN_141da7b10(SharedResource* resource) {
    if (resource && resource->IsCounted())
        resource->IncRef();
    SharedResource* key = resource;
    ResourceSet& set = owner->resources;
    ResourceInsertHint hint;
    uint32_t crc;
    FUN_141b10830(crc, resource, 0);
    uint32_t hash = crc;
    while (!set.FUN_141da8970(set.entries, hash, key, key, hint))
        set.FUN_141daa4b0();
    if (resource && resource->IsCounted() && resource->DecRef() == 0)
        resource->DeleteThis();
    return 1;
}
}   // namespace f4m_141da7b10

// @f4 0x141da7ec0
namespace f4m_141da7ec0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141da6240();

void FUN_141da7ec0(void)
{
    FUN_141da6240();
    return;
}
}   // namespace f4m_141da7ec0

// @f4 0x141da7ed0
namespace f4m_141da7ed0 {
// An object whose low 16 bits at +08 hold the reference count.
class RefCountedObject {
public:
    virtual void Unk00();

    void IncRef()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = refCount;
            newValue = ((oldValue + 1) ^ oldValue) & 0xFFFF ^ oldValue;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&refCount, (long)newValue, (long)oldValue) != oldValue);
    }

    uint32_t refCount;
};

// A pointer that holds a reference while the object is live.
class RefCountedPointer {
public:
    RefCountedPointer(RefCountedObject* newObject)
    {
        if (newObject && (uint16_t)(newObject->refCount >> 16) != 0) {
            newObject->IncRef();
        }
        object = newObject;
    }

    RefCountedObject* object;
};

struct RefCountedPointerArray_141da7ed0 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

uint32_t FUN_141da7ed0(RefCountedPointerArray_141da7ed0* array, RefCountedObject* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(RefCountedPointer));
    if (index != 0xFFFFFFFF) {
        new (static_cast<RefCountedPointer*>(array->data) + index) RefCountedPointer(item);
    }
    return index;
}
}   // namespace f4m_141da7ed0

// @f4 0x141da7f60
namespace f4m_141da7f60 {
// An object whose low 16 bits at +08 hold the reference count.
class RefCountedObject {
public:
    virtual void Unk00();

    void IncRef()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = refCount;
            newValue = ((oldValue + 1) ^ oldValue) & 0xFFFF ^ oldValue;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&refCount, (long)newValue, (long)oldValue) != oldValue);
    }

    uint32_t refCount;
};

// A pointer that holds a reference while the object is live.
class RefCountedPointer_141da7f60 {
public:
    RefCountedPointer_141da7f60(RefCountedObject* newObject)
    {
        if (newObject && (uint16_t)(newObject->refCount >> 16) != 0) {
            newObject->IncRef();
        }
        object = newObject;
    }

    RefCountedObject* object;
};

struct RefCountedPointerArray_141da7ed0_141da7f60 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

uint32_t FUN_141da7f60(RefCountedPointerArray_141da7ed0_141da7f60* array, RefCountedObject* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(RefCountedPointer_141da7f60));
    if (index != 0xFFFFFFFF) {
        new (static_cast<RefCountedPointer_141da7f60*>(array->data) + index) RefCountedPointer_141da7f60(item);
    }
    return index;
}
}   // namespace f4m_141da7f60

// @f4 0x141da7ff0
namespace f4m_141da7ff0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_141da7ff0: hash a 64-bit value with the supplied seed.
uint32_t FUN_141da7ff0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141da7ff0
