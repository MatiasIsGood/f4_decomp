// src/f4staging/f4blk_140410000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <cstdint>

// @f4 0x14041a090
namespace f4m_14041a090 {
struct Base_A_14041a090 { char pad[0x68]; };
struct Base_B_14041a090 { char pad[8]; };
struct Item_14041a090 : Base_A_14041a090, Base_B_14041a090 {};

class ScrapArray_14041a090 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;

    Base_B_14041a090*& operator[](uint32_t i) { return ((Base_B_14041a090**)data)[i]; }
};

uint32_t FUN_14041a090(ScrapArray_14041a090* array, Item_14041a090* item)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
    {
        Base_B_14041a090** slot = &(*array)[index];
        if (slot)
            *slot = item;
    }
    return index;
}
}   // namespace f4m_14041a090

// @f4 0x14041a110
namespace f4m_14041a110 {
class TESBoundObject;

namespace TESObjectREFR {
namespace HandleOutfitItemsFunctor {
union SecondData {
    void* pExtra;
    unsigned int uiStackID;
};
}
}

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase {
    template <class T1, class T2>
    uint32_t Add(T1 aP0, T2 aP1);
};

// src: PC_PDB_2019 0x14041a110
template <class T, class Allocator>
template <class T1, class T2>
uint32_t BSTArray<T, Allocator>::Add(T1 aP0, T2 aP1)
{
    BSTArrayAllocatorFunctor<Allocator> functor(static_cast<Allocator*>(this));
    uint32_t index = BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    if (index != -1) {
        BSTTuple<T1, T2> tuple = { aP0, aP1 };
        T* item = (T*)data + index;
        if (item) {
            *item = tuple;
        }
    }
    return index;
}

template struct BSTArray<BSTTuple<TESBoundObject*, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>;
template uint32_t BSTArray<BSTTuple<TESBoundObject*, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>::Add<TESBoundObject*, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>(TESBoundObject*, TESObjectREFR::HandleOutfitItemsFunctor::SecondData);
}   // namespace f4m_14041a110

// @f4 0x14041a180
namespace f4m_14041a180 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

// BSTSmallArray<uint64_t, 64>: inline storage while bit 31 of capacity is set.
struct KeyArray : BSTSmallArrayHeapAllocator<0x200>, BSTArrayBase
{
    uint32_t Find(const uint64_t& key)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i)
        {
            const uint64_t* items = (capacity & 0x80000000) ? reinterpret_cast<const uint64_t*>(local) : static_cast<const uint64_t*>(heap);
            if (items[i] == key)
                index = i;
        }
        return index;
    }

    uint32_t FUN_140429530(const uint64_t& key);
    uint32_t FUN_14041a180(const uint64_t& key);
};

// Returns the index of key, adding it when it is not present yet.
uint32_t KeyArray::FUN_14041a180(const uint64_t& key)
{
    uint32_t index = Find(key);
    if (index == 0xFFFFFFFF)
        index = FUN_140429530(key);
    return index;
}
}   // namespace f4m_14041a180

// @f4 0x14041a1f0
namespace f4m_14041a1f0 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t FUN_14041a1f0(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace f4m_14041a1f0

// @f4 0x14041a2a0
namespace f4m_14041a2a0 {
struct Array_14041a2a0
{
    char pad00[8];
    void** data;      // 0x08
    char pad10[8];
    uint32_t size;    // 0x18

    int FUN_140429760(void** item) throw();   // push back
    int FUN_14041a2a0(void** item);
};

int Array_14041a2a0::FUN_14041a2a0(void** item)
{
    int found = -1;
    for (uint32_t i = 0; i < size && found == -1; ++i)
    {
        if (data[i] == *item)
            found = i;
    }
    int result = found;
    if (found == -1)
        result = FUN_140429760(item);
    return result;
}
}   // namespace f4m_14041a2a0

// @f4 0x14041a300
namespace f4m_14041a300 {
class NiAVObject {
public:
    uint8_t pad00[8];
    volatile long refCount;
};

template <class T>
class NiPointer {
public:
    T* ptr;
    NiPointer(const NiPointer& rhs) : ptr(rhs.ptr) {
        T* p = rhs.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct BSTObjectArenaScrapAlloc {};

extern "C" uint32_t FUN_14041b150(void* self, const NiPointer<NiAVObject>* item, uint32_t* out);

template <class T, class Alloc, uint32_t N>
class BSTObjectArena {
private:
    void* Reserve();

public:
    uint8_t pad00[0x38];
    uint32_t count;

    uint32_t AddUnique(const T& item) {
        uint32_t dummy;
        uint32_t idx = FUN_14041b150(this, &item, &dummy);
        if (idx == static_cast<uint32_t>(-1)) {
            idx = count;
            void* slot = Reserve();
            if (slot) {
                new (slot) T(item);
            }
        }
        return idx;
    }
};

uint32_t FUN_14041a300(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>* self, const NiPointer<NiAVObject>& item) {
    return self->AddUnique(item);
}
}   // namespace f4m_14041a300

// @f4 0x14041a360
namespace f4m_14041a360 {
// vftable of BSInputEnableManager::DebugNameFunctor<lambda>.  src: RTTI
extern const void* const DAT_142c894e0[];

// src: RTTI - BSInputEnableManager::DebugNameFunctor<lambda>: the lambda's capture.
struct DebugNameFunctor14041a360 {
    const void* const* vftable;   // 00
    void* capture;                // 08
};
void FUN_141b22180(void* a, void* b, DebugNameFunctor14041a360* functor);

void FUN_14041a360(void* a, void* b, void* capture)
{
    DebugNameFunctor14041a360 functor;
    functor.vftable = DAT_142c894e0;
    functor.capture = capture;
    FUN_141b22180(a, b, &functor);
}
}   // namespace f4m_14041a360

// @f4 0x14041a3a0
namespace f4m_14041a3a0 {
// FUN_14041a3a0: hashes a 16-bit key with a given seed through the engine's hash of a 32-bit value. The key is a
// private stand-in in own words.

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

struct ShortKey
{
    uint32_t FUN_14041a3a0(uint32_t seed) const;

    uint16_t value;
};

uint32_t ShortKey::FUN_14041a3a0(uint32_t seed) const
{
    uint32_t hash;
    FUN_141b107a0(&hash, value, seed);
    return hash;
}
}   // namespace f4m_14041a3a0

// @f4 0x14041a3c0
namespace f4m_14041a3c0 {
// Builds a lookup key from an id and a mode.  src: reasoned name
void FUN_141b107a0(uint32_t* out, uint32_t id, uint32_t mode);

// Object whose first word is the id.  src: reasoned name
struct IdHolder {
    uint16_t id;    // +0
};

// Returns the lookup key for the holder's id.  src: reasoned name
uint32_t FUN_14041a3c0(IdHolder* holder, uint32_t mode)
{
    uint32_t key;
    FUN_141b107a0(&key, holder->id, mode);
    return key;
}
}   // namespace f4m_14041a3c0

// @f4 0x14041a410
namespace f4m_14041a410 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void FUN_14042a920(HandleMapEntry* entry);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntry_14041a410(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        FUN_14042a920(entry);
                    } else {
                        FUN_14042a920(entry);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14041a410

// @f4 0x14041a870
namespace f4m_14041a870 {
struct RecordPoint {
    float x, y, z;
    RecordPoint(const RecordPoint& point) : x(point.x), y(point.y), z(point.z) {}
};

struct Entry {
    RecordPoint position, direction;
    void* object;
    unsigned char kind, flags, mode, state;
};

class ScrapHeap;
struct EntryStorage {
    ScrapHeap* heap;
    Entry* entries;
};

// src: reasoned from scrap array insertion
void ConstructScrapArrayEntries(EntryStorage* storage, unsigned first, unsigned count, const Entry& value)
{
    Entry* next = storage->entries + first;
    for (unsigned i = 0; i < count; ++i, ++next)
        new (next) Entry(value);
}
}   // namespace f4m_14041a870

// @f4 0x14041ac80
namespace f4m_14041ac80 {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkActorValueEvents_ActorValueChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkActorValueEvents_ActorValueChangedEvent* a, const BSTEventSinkActorValueEvents_ActorValueChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14041ac80(BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray& array, BSTEventSinkActorValueEvents_ActorValueChangedEvent*& key, uint32_t start, BSTEventSinkActorValueEvents_ActorValueChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkActorValueEvents_ActorValueChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14041ac80

// @f4 0x14041acd0
namespace f4m_14041acd0 {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14041acd0(BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray& array, BSTEventSinkActorValueEvents_ActorValueChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActorValueEvents_ActorValueChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14041acd0

// @f4 0x14041ad20
namespace f4m_14041ad20 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSAnimationGraphEvent>*, BSTEventSink<BSAnimationGraphEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSAnimationGraphEventEqualFunctor {
    bool operator()(const BSTEventSinkBSAnimationGraphEvent* a, const BSTEventSinkBSAnimationGraphEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14041ad20(BSTEventSinkBSAnimationGraphEventPtrArray& array, BSTEventSinkBSAnimationGraphEvent*& key, uint32_t start, BSTEventSinkBSAnimationGraphEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSAnimationGraphEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14041ad20

// @f4 0x14041ad70
namespace f4m_14041ad70 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14041ad70(BSTEventSinkBSAnimationGraphEventPtrArray& array, BSTEventSinkBSAnimationGraphEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSAnimationGraphEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14041ad70

// @f4 0x14041adc0
namespace f4m_14041adc0 {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTEventSink<InventoryInterface::CountChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkInventoryInterface_CountChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkInventoryInterface_CountChangedEvent* a, const BSTEventSinkInventoryInterface_CountChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14041adc0(BSTEventSinkInventoryInterface_CountChangedEventPtrArray& array, BSTEventSinkInventoryInterface_CountChangedEvent*& key, uint32_t start, BSTEventSinkInventoryInterface_CountChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkInventoryInterface_CountChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14041adc0

// @f4 0x14041ae10
namespace f4m_14041ae10 {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14041ae10(BSTEventSinkInventoryInterface_CountChangedEventPtrArray& array, BSTEventSinkInventoryInterface_CountChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInventoryInterface_CountChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14041ae10

// @f4 0x14041ae60
namespace f4m_14041ae60 {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Activation::Event>*, BSTEventSink<Activation::Event>*>: tells whether two items are the same.
struct BSTEventSinkActivation_EventEqualFunctor {
    bool operator()(const BSTEventSinkActivation_Event* a, const BSTEventSinkActivation_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14041ae60(BSTEventSinkActivation_EventPtrArray& array, BSTEventSinkActivation_Event*& key, uint32_t start, BSTEventSinkActivation_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkActivation_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14041ae60

// @f4 0x14041aeb0
namespace f4m_14041aeb0 {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14041aeb0(BSTEventSinkActivation_EventPtrArray& array, BSTEventSinkActivation_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActivation_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14041aeb0

// @f4 0x14041af00
namespace f4m_14041af00 {
uint32_t FUN_14041af00(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 520);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_14041af00

// @f4 0x14041af60
namespace f4m_14041af60 {
typedef uint64_t _Elem_14041af60;
struct _SmallArr_14041af60 {
    uint32_t capFlags;
    uint32_t pad04;
    union {
        _Elem_14041af60 inlineBuf[1];
        _Elem_14041af60* heapPtr;
    };
    uint8_t pad10[0x1f8];
    uint32_t size;

    int32_t Find(const uint64_t* key) {
        int32_t idx = -1;
        for (uint32_t i = 0; i < size && idx == -1; ++i) {
            _Elem_14041af60* data = (capFlags & 0x80000000) ? inlineBuf : heapPtr;
            if (data[i] == *key) {
                idx = i;
            }
        }
        return idx;
    }
};

// Scans inline-or-heap array storage linearly for *key and returns its index or -1.
// src: reasoned name
int32_t FindKey_14041af60(_SmallArr_14041af60* arr, const uint64_t* key) {
    return arr->Find(key);
}
}   // namespace f4m_14041af60

// @f4 0x14041afc0
namespace f4m_14041afc0 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_14041afc0(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_14041afc0
