// src/f4staging/f4blk_1407d0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <xmmintrin.h>
#include <type_traits>

// @f4 0x1407d9320
namespace f4m_1407d9320 {
// src: REASONED compares the selected object field with the supplied field.
bool CompareDwordAt18WithArgumentField0E(const uint32_t* fields, const uint32_t* expected) {
    return fields[6] == expected[0];
}
}   // namespace f4m_1407d9320

// @f4 0x1407d9330
namespace f4m_1407d9330 {
struct hknpBodyId {
    uint32_t value;
};

struct BGSWaterCollisionManager {
    class RefInWater {
    public:
        struct BodyIdArray {
            uint32_t capacityAndFlags;
            uint32_t pad04;
            union {
                hknpBodyId* heapEntries;
                hknpBodyId localEntries[1];
            };
            uint32_t size;
        };

        BodyIdArray BodyIdA;
        uint32_t hRef;
        hknpBodyId CameraBodyId;
    };

    static bool FindByBodyId(RefInWater const* apObject1, hknpBodyId aBodyId);
};

// src: PC_PDB_2019 0x1407d9330
bool BGSWaterCollisionManager::FindByBodyId(RefInWater const* apObject1, hknpBodyId aBodyId)
{
    int index = -1;
    for (uint32_t i = 0; i < apObject1->BodyIdA.size && index == -1; ++i) {
        hknpBodyId const* entries = (apObject1->BodyIdA.capacityAndFlags & 0x80000000)
            ? apObject1->BodyIdA.localEntries
            : apObject1->BodyIdA.heapEntries;
        if (entries[i].value == aBodyId.value)
            index = static_cast<int>(i);
    }
    return index != -1;
}
}   // namespace f4m_1407d9330

// @f4 0x1407d94c0
namespace f4m_1407d94c0 {
struct First;
struct Second;
struct Item;
void FUN_1407d8230(First* first, Item* item, Second* second);

// A callback's captured state.  src: reasoned name
struct Capture {
    First* first;
    Second** second;
};

// Hands each item to the captured state; always continues.
int FUN_1407d94c0(const Capture* capture, Item* item)
{
    FUN_1407d8230(capture->first, item, *capture->second);
    return 1;
}
}   // namespace f4m_1407d94c0

// @f4 0x1407d9500
namespace f4m_1407d9500 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407d9500(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407d9500

// @f4 0x1407d9580
namespace f4m_1407d9580 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407d9580(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407d9580

// @f4 0x1407d9610
namespace f4m_1407d9610 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407d9610(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1407d9610

// @f4 0x1407d9660
namespace f4m_1407d9660 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407d9660(ManagedObject* const& object)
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
}   // namespace f4m_1407d9660

// @f4 0x1407d96e0
namespace f4m_1407d96e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407d96e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407d96e0

// @f4 0x1407d9700
namespace f4m_1407d9700 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407d9700(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407d9700

// @f4 0x1407d9830
namespace f4m_1407d9830 {
struct ScatterTableEntry1407d9830
{
    uint32_t key;
    ScatterTableEntry1407d9830* next;
};

struct ScatterTable1407d9830
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1407d9830* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_1407d9830(ScatterTable1407d9830* table, ScatterTableEntry1407d9830* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1407d9830* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1407d9830* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1407d9830* next = entry->next;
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
}   // namespace f4m_1407d9830

// @f4 0x1407d9920
namespace f4m_1407d9920 {
// Finds, from a start index on, the first element of an array that a test function accepts for a given value, and
// answers its index (-1 when there is none). Here: the water collision manager's references in water, tested
// against a physics body id.
// Names from the PDB (src: PDB 1.10.155): the Find template, QBuffer, BGSWaterCollisionManager::RefInWater, hknpBodyId and its
// handle value; the array is a private stand-in over include/ BSTArray.h until the BSTArray template arrives.

// src: PDB 1.10.155 (a Havok physics body handle)
struct hknpBodyId
{
    uint32_t m_value;
};

// src: PDB 1.10.155
class BGSWaterCollisionManager
{
public:
    class RefInWater;
};

// BSTArray<T, Allocator>: only what this function reads.
template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
    const T* QBuffer() const { return static_cast<const T*>(this->data); }
    const T& operator[](uint32_t index) const { return QBuffer()[index]; }
};

// src: PDB 1.10.155 (function template name)
template <class T, class Function, class Allocator, class Key>
uint32_t Find(const BSTArray<T, Allocator>& array, const Key& value, uint32_t startIndex, Function* test)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = array.QSize();
    for (uint32_t i = startIndex; i < count && index == static_cast<uint32_t>(-1); ++i)
    {
        if (test(array[i], value))
            index = i;
    }
    return index;
}

template uint32_t Find<BGSWaterCollisionManager::RefInWater*,
                       bool(const BGSWaterCollisionManager::RefInWater*, hknpBodyId), BSTArrayHeapAllocator,
                       hknpBodyId>(const BSTArray<BGSWaterCollisionManager::RefInWater*, BSTArrayHeapAllocator>& array,
                                   const hknpBodyId& value, uint32_t startIndex,
                                   bool (*test)(const BGSWaterCollisionManager::RefInWater*, hknpBodyId));
}   // namespace f4m_1407d9920

// @f4 0x1407d99b0
namespace f4m_1407d99b0 {
template<class T> struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* items() const { return static_cast<T*>(data); }
};
uint32_t FUN_1407d99b0(PointerArray<void*>* array, const uint32_t* key, uint32_t start,
    bool (*predicate)(void* item, uint32_t* key))
{
    uint32_t size = array->size;
    uint32_t result = 0xffffffff;
    for (uint32_t i = start; i < size && result == 0xffffffff; ++i)
    {
        uint32_t current = *key;
        if (predicate(array->items()[i], &current))
            result = i;
    }
    return result;
}
}   // namespace f4m_1407d99b0

// @f4 0x1407d9a30
namespace f4m_1407d9a30 {
struct Item;
struct Context;

uint32_t FUN_1407d9390(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_1407d9a30(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_1407d9390(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1407d9a30

// @f4 0x1407d9aa0
namespace f4m_1407d9aa0 {
extern "C" void FUN_1407d8230(void* ctx, uint32_t key, void* extra);
struct _1407d9aa0_Ctx {
    void* p0;
    void** p8;
};
struct _1407d9aa0_Entry {
    uint32_t key;
    uint32_t pad04;
    _1407d9aa0_Entry* next;
};

struct _1407d9aa0_Iter {
    _1407d9aa0_Entry* cur;
    _1407d9aa0_Entry* end;

    _1407d9aa0_Iter(_1407d9aa0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1407d9aa0_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _1407d9aa0_Entry* entries;

    _1407d9aa0_Iter Begin() const {
        return _1407d9aa0_Iter(entries, cap);
    }

    _1407d9aa0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x1407d9aa0
void _1407d9aa0_TraverseEntries(_1407d9aa0_Table* table, _1407d9aa0_Ctx* ctx) {
    _1407d9aa0_Iter it = table->Begin();
    _1407d9aa0_Entry* end = table->End();
    while (it.cur != end) {
        FUN_1407d8230(ctx->p0, it.cur->key, *ctx->p8);
        it.Advance();
    }
}
}   // namespace f4m_1407d9aa0

// @f4 0x1407d9b40
namespace f4m_1407d9b40 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The id of a physics body.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (32 bits)
struct hknpBodyId {
    uint32_t serialAndIndex;
};

// The physics world.  src: RTTI
class hknpBSWorld;

// The water collision manager.  src: modding community (Buffout 4 PDB, name)
class BGSWaterCollisionManager {
public:
    // One update of the water collision.  src: modding community (Buffout 4 PDB, name)
    class BGSWaterUpdateI {
    public:
        // BGSWaterCollisionManager::BGSWaterUpdateI::Remove  // src: modding community (Buffout 4 PDB)
        void FUN_1407d8230(hknpBodyId body, hknpBSWorld* world);
    };
};

// A hash table: a set of physics body ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BodySet {
public:
    struct Entry {
        hknpBodyId key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<hknpBodyId,BSTScatterTableDefaultHashPolicy,BSTScatter  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1407d9b40(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_88d50a503d50315095209e347da75963_: removes each body from the update (its type has no name in C++).
struct RemoveBodies {
    void operator()(hknpBodyId body) const
    {
        update->FUN_1407d8230(body, world);
    }

    BGSWaterCollisionManager::BGSWaterUpdateI* update;
    hknpBSWorld*& world;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(hknpBodyId const& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void BodySet::FUN_1407d9b40<SetForEachConstShimFunctor<RemoveBodies>>(SetForEachConstShimFunctor<RemoveBodies>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1407d9b40

// @f4 0x1407d9c40
namespace f4m_1407d9c40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int DAT_145b02960;
extern unsigned char DAT_142c86ac8[];
extern unsigned char DAT_142d02928[];

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);
    virtual void blockFree(void* objectMemory, unsigned int nbytes);
};

struct hkUptr2 { hkUptr x; hkUptr y; };

struct hkMemberSlotStub {
    void** m_vft;
    hkUptr m_objRef;
    hkUptr volatile m_member;
    float m_event[4];
};

void* FUN_1407d9c40(void* owner, hkUptr member, hkUptr2 const& event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(DAT_145b02960)) + 0x58);
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x28));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        __m128 ev = _mm_loadu_ps(reinterpret_cast<float const*>(&event));
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_vft = reinterpret_cast<void**>(DAT_142d02928);
        _mm_storeu_ps(p->m_event, ev);
        return p;
    }
    return 0;
}
}   // namespace f4m_1407d9c40

// @f4 0x1407d9cd0
namespace f4m_1407d9cd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int DAT_145b02960;
extern unsigned char DAT_142c86ac8[];
extern unsigned char DAT_142d028e8[];

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);
    virtual void blockFree(void* objectMemory, unsigned int nbytes);
};

struct hkUptr2 { hkUptr x; hkUptr y; };

struct hkMemberSlotStub {
    void** m_vft;
    hkUptr m_objRef;
    hkUptr volatile m_member;
    float m_event[4];
};

void* FUN_1407d9cd0(void* owner, hkUptr member, hkUptr2 const& event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(DAT_145b02960)) + 0x58);
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x28));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        __m128 ev = _mm_loadu_ps(reinterpret_cast<float const*>(&event));
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_vft = reinterpret_cast<void**>(DAT_142d028e8);
        _mm_storeu_ps(p->m_event, ev);
        return p;
    }
    return 0;
}
}   // namespace f4m_1407d9cd0

// @f4 0x1407d9d60
namespace f4m_1407d9d60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct HavokAllocator
{
    virtual ~HavokAllocator();
    virtual void* Allocate(int32_t bytes);
};

struct MemoryRouter
{
    std::aligned_storage<0x58, 8>::type routerState;
    HavokAllocator* heap;
};

struct Waterfall;

struct MemberCallback
{
    uintptr_t method;
    int32_t thisAdjustment;
};

struct WaterfallSlot;
extern const void* const DAT_142c86ac8[];

struct SlotLink
{
    const void* const* dispatch;
    WaterfallSlot* next;

    SlotLink(const uintptr_t& head) : dispatch(DAT_142c86ac8)
    {
        next = reinterpret_cast<WaterfallSlot*>(head & ~uintptr_t(3));
    }
};

struct WaterfallSignal;

struct WaterfallSlot : SlotLink
{
    struct Receiver
    {
        Waterfall* target;
        explicit Receiver(Waterfall* waterfall) : target(waterfall) {}
    } receiver;
    MemberCallback callback;

    WaterfallSlot(WaterfallSignal* signal, Waterfall* target, __m128 handler);
};

struct WaterfallSignal
{
    uintptr_t taggedHead;
};

extern unsigned long DAT_145b02960;
extern const void* const DAT_142c86ac8[];
extern const void* const DAT_142d02908[];

inline WaterfallSlot::WaterfallSlot(WaterfallSignal* signal, Waterfall* target, __m128 handler)
    : SlotLink(signal->taggedHead), receiver(target)
{
    signal->taggedHead = (static_cast<uint32_t>(signal->taggedHead) & 3) |
                         reinterpret_cast<uintptr_t>(this);
    dispatch = DAT_142d02908;
    _mm_storeu_ps(reinterpret_cast<float*>(&callback), handler);
}

WaterfallSlot* FUN_1407d9d60(WaterfallSignal* signal, Waterfall* receiver,
                            const MemberCallback& callback)
{
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(DAT_145b02960));
    WaterfallSlot* slot = static_cast<WaterfallSlot*>(router->heap->Allocate(sizeof(WaterfallSlot)));
    return slot ? new (slot) WaterfallSlot(signal, receiver,
        _mm_loadu_ps(reinterpret_cast<const float*>(&callback))) : 0;
}
}   // namespace f4m_1407d9d60

// @f4 0x1407d9df0
namespace f4m_1407d9df0 {
void FUN_1416a52e0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_1407d9df0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_1416a52e0(auiArg0, auiArg1, auiArg2, auiArg3, 0x10);
	return auiArg1;
}
}   // namespace f4m_1407d9df0

// @f4 0x1407d9e10
namespace f4m_1407d9e10 {
void FUN_1416a52e0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_1407d9e10(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_1416a52e0(auiArg0, auiArg1, auiArg2, auiArg3, 0x10);
	return auiArg1;
}
}   // namespace f4m_1407d9e10

// @f4 0x1407d9e30
namespace f4m_1407d9e30 {
void FUN_1416a52e0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_1407d9e30(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_1416a52e0(auiArg0, auiArg1, auiArg2, auiArg3, 0x10);
	return auiArg1;
}
}   // namespace f4m_1407d9e30

// @f4 0x1407d9e50
namespace f4m_1407d9e50 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1407d9e50(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1407d9e50

// @f4 0x1407d9f90
namespace f4m_1407d9f90 {
extern char DAT_1437187b8;
void FUN_141b10fd0(BSTArrayHeapAllocator* a);
void FUN_141b10d00(BSTArrayBase* a);

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() throw() : uiRefCount(0) {}
    uint32_t uiRefCount;
};

struct ObjectArray
{
    ObjectArray() throw() { FUN_141b10fd0(&alloc); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct RemoveSet
{
    RemoveSet() throw() : uiSize(0), uiFreeCount(0), uiFreeIdx(0), pEol(&DAT_1437187b8), pTable(0) {}
    char pad[12];
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeIdx;
    void* pEol;
    void* pPad;
    void* pTable;
};

class BGSWaterCollisionManager
{
public:
    class BGSWaterUpdateI;
    static BGSWaterUpdateI* spListHead;
};

class BGSWaterCollisionManager::BGSWaterUpdateI : public BSIntrusiveRefCounted
{
public:
    BGSWaterUpdateI();
    virtual ~BGSWaterUpdateI();

    uint32_t uiFlags;                       // 0x0c
    ObjectArray ObjectA;                    // 0x10
    BGSWaterUpdateI* pNext;                 // 0x28
    void* pWaterType;                       // 0x30
    void* pCurrents;                        // 0x38
    void* spColObj;                         // 0x40
    RemoveSet RemovePostUpdate;
};

extern BGSWaterCollisionManager::BGSWaterUpdateI* DAT_145a57a30;

// src: PC_PDB_2019 0x1407d9f90
BGSWaterCollisionManager::BGSWaterUpdateI::BGSWaterUpdateI()
    : uiFlags(0), pNext(0), pWaterType(0), pCurrents(0), spColObj(0)
{
    BGSWaterUpdateI* head = DAT_145a57a30;
    BGSWaterUpdateI* p = head;
    bool found = false;
    while (p) {
        if (found)
            break;
        if (p == this)
            found = true;
        else
            p = p->pNext;
    }
    if (!found) {
        pNext = head;
        DAT_145a57a30 = this;
    }
}
}   // namespace f4m_1407d9f90
