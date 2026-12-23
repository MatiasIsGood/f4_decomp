// src/f4staging/f4blk_140750000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>

// @f4 0x14075f010
namespace f4m_14075f010 {
struct RefObj_14075f010 {
    virtual ~RefObj_14075f010();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_14075f010 {
    RefObj_14075f010* ptr;

    __forceinline ~NiPtr_14075f010() {
        RefObj_14075f010* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

};

struct ScatterEntry_14075f010 {
    uint64_t key;
    NiPtr_14075f010 value;
    ScatterEntry_14075f010* next;

    __forceinline ~ScatterEntry_14075f010() {
        next = 0;
    }
};

struct AlwaysMatch_14075f010 {};

struct ScatterTable_14075f010 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14075f010* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_14075f010* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_14075f010* pred);
};

// src: PC_PDB_2019 0x14075f010
bool ScatterTable_14075f010::ConditionalRemoveAt(ScatterEntry_14075f010* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_14075f010* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_14075f010* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_14075f010* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_14075f010* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_14075f010();
                    } else {
                        cur->~ScatterEntry_14075f010();
                        memcpy_s(cur, sizeof(ScatterEntry_14075f010), next, sizeof(ScatterEntry_14075f010));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14075f010

// @f4 0x14075f250
namespace f4m_14075f250 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_14075f250(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14075f250

// @f4 0x14075f2a0
namespace f4m_14075f2a0 {
struct ArrayElement;

struct PointerArray
{
    ArrayElement** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t FUN_14075f2a0(ArrayElement* const& element);
};

uint32_t PointerArray::FUN_14075f2a0(ArrayElement* const& element)
{
    uint32_t found = uint32_t(-1);
    for (uint32_t index = 0; index < count; ++index)
    {
        if (found != uint32_t(-1))
            break;
        if (entries[index] == element)
            found = index;
    }
    return found;
}
}   // namespace f4m_14075f2a0

// @f4 0x14075f2f0
namespace f4m_14075f2f0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_14075f2f0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14075f2f0

// @f4 0x14075f340
namespace f4m_14075f340 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_14075f340(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14075f340

// @f4 0x14075f390
namespace f4m_14075f390 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_14075f390(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14075f390

// @f4 0x14075f3e0
namespace f4m_14075f3e0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_14075f3e0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14075f3e0

// @f4 0x14075f470
namespace f4m_14075f470 {
extern "C" uint32_t FUN_14075dcd0(void* visitor, uint64_t key);

struct _14075f470_Entry {
    uint64_t key;
    _14075f470_Entry* next;
};

struct _14075f470_Iter {
    _14075f470_Entry* cur;
    _14075f470_Entry* end;

    _14075f470_Iter(_14075f470_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _14075f470_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _14075f470_Entry* entries;

    _14075f470_Iter Begin() const {
        return _14075f470_Iter(entries, cap);
    }

    _14075f470_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void _14075f470_TraverseEntries(_14075f470_Table* table, void* visitor) {
    _14075f470_Iter it = table->Begin();
    _14075f470_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_14075dcd0(visitor, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_14075f470

// @f4 0x14075f520
namespace f4m_14075f520 {
struct ListedItem
{
	bool FUN_14075d310();  // the tested condition
};

// Stores the item's result and keeps going while it is false.
struct AnyItemFunctor
{
	uint32_t operator()(ListedItem* a_item)
	{
		*result = a_item->FUN_14075d310();
		return *result == false;
	}

	bool* result;  // 00
};

// src: reasoned - ForEach over the item list at +0x128 until the functor stops.
struct ItemListOwner
{
	uint32_t FUN_14075f520(AnyItemFunctor& a_functor);

	uint8_t      unk000[0x128];
	ListedItem** items;     // 128
	uint16_t     capacity;  // 130
	uint16_t     count;     // 132
};

uint32_t ItemListOwner::FUN_14075f520(AnyItemFunctor& a_functor)
{
	uint32_t result = 1;
	for (uint32_t i = 0; result == 1 && i < count; ++i) {
		if (items[i])
			result = a_functor(items[i]);
	}
	return result;
}
}   // namespace f4m_14075f520

// @f4 0x14075f590
namespace f4m_14075f590 {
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

// A bounding sphere.  src: RTTI (NiBound); layout src: reasoned
struct NiBound {
    float center[3];
    float radius;
};

// The collision object of a scene-graph object.  src: RTTI
class NiCollisionObject;

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// An object in the scene graph.  src: RTTI; layout src: modding community (CommonLibF4 NiAVObject)
class NiAVObject {
public:
    uint8_t pad00[0xb0];
    NiBound worldBound;                           // src: reasoned (+0xb0)
    uint8_t padC0[0x40];
    NiPointer<NiCollisionObject> collisionObject;  // src: modding community (CommonLibF4, +0x100)
};

// An array of scene-graph pointers.  src: modding community (Buffout 4 PDB, name); layout src: modding community
// (CommonLibF4 NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

// A scene-graph node with children.  src: RTTI; layout src: reasoned (children at +0x120)
class NiNode : public NiAVObject {
public:
    // NiNode::ForEachChild<_lambda_8bb1185025f586c04dc06955354bb931_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult FUN_14075f590(F& functor);

    uint8_t pad108[0x18];
    NiTObjectArray<NiPointer<NiAVObject> > children;
};

// A navmesh obstacle.  src: RTTI
class BSNavmeshObstacleData;

class ScrapHeap;

// src: RTTI
class NavMeshObstacleManager {
public:
    // NavMeshObstacleManager::GatherObstaclesFor3DRecursive<BSScrapArrayAllocator>  // src: modding community
    // (Buffout 4 PDB)
    static void FUN_14075fca0(NiAVObject* object, bool flag,
                              BSTArray<NiPointer<BSNavmeshObstacleData>, BSScrapArrayAllocator>& obstacles);
};

// _lambda_8bb1185025f586c04dc06955354bb931_: gathers the obstacles of each child (its type has no name in C++).
struct GatherObstacles8bb11850 {
    BSContainer::ForEachResult operator()(NiAVObject* child)
    {
        NavMeshObstacleManager::FUN_14075fca0(child, flag, obstacles);
        return BSContainer::kContinue;
    }

    bool& flag;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSScrapArrayAllocator>& obstacles;
};

// Calls the lambda on each child until it says to stop.
template <>
BSContainer::ForEachResult NiNode::FUN_14075f590<GatherObstacles8bb11850>(GatherObstacles8bb11850& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; result == BSContainer::kContinue && i < children.freeIndex; ++i) {
        NiAVObject* child = children.data[i].get();
        if (child) {
            result = functor(child);
        }
    }
    return result;
}
}   // namespace f4m_14075f590

// @f4 0x14075f600
namespace f4m_14075f600 {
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

// A bounding sphere.  src: RTTI (NiBound); layout src: reasoned
struct NiBound {
    float center[3];
    float radius;
};

// The collision object of a scene-graph object.  src: RTTI
class NiCollisionObject;

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// An object in the scene graph.  src: RTTI; layout src: modding community (CommonLibF4 NiAVObject)
class NiAVObject {
public:
    uint8_t pad00[0xb0];
    NiBound worldBound;                           // src: reasoned (+0xb0)
    uint8_t padC0[0x40];
    NiPointer<NiCollisionObject> collisionObject;  // src: modding community (CommonLibF4, +0x100)
};

// An array of scene-graph pointers.  src: modding community (Buffout 4 PDB, name); layout src: modding community
// (CommonLibF4 NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

// A scene-graph node with children.  src: RTTI; layout src: reasoned (children at +0x120)
class NiNode : public NiAVObject {
public:
    // NiNode::ForEachChild<_lambda_8bb1185025f586c04dc06955354bb931_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult FUN_14075f600(F& functor);

    uint8_t pad108[0x18];
    NiTObjectArray<NiPointer<NiAVObject> > children;
};

// A navmesh obstacle.  src: RTTI
class BSNavmeshObstacleData;

class ScrapHeap;

// src: RTTI
class NavMeshObstacleManager {
public:
    // NavMeshObstacleManager::GatherObstaclesFor3DRecursive<BSScrapArrayAllocator>  // src: modding community
    // (Buffout 4 PDB)
    static void FUN_14075fae0(NiAVObject* object, bool flag,
                              BSTArray<NiPointer<BSNavmeshObstacleData>, BSScrapArrayAllocator>& obstacles);
};

// _lambda_8bb1185025f586c04dc06955354bb931_: gathers the obstacles of each child (its type has no name in C++).
struct GatherObstacles8bb11850 {
    BSContainer::ForEachResult operator()(NiAVObject* child)
    {
        NavMeshObstacleManager::FUN_14075fae0(child, flag, obstacles);
        return BSContainer::kContinue;
    }

    bool& flag;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSScrapArrayAllocator>& obstacles;
};

// Calls the lambda on each child until it says to stop.
template <>
BSContainer::ForEachResult NiNode::FUN_14075f600<GatherObstacles8bb11850>(GatherObstacles8bb11850& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; result == BSContainer::kContinue && i < children.freeIndex; ++i) {
        NiAVObject* child = children.data[i].get();
        if (child) {
            result = functor(child);
        }
    }
    return result;
}
}   // namespace f4m_14075f600

// @f4 0x14075f670
namespace f4m_14075f670 {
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

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    operator T*() const { return ptr; }

    T* ptr;
};

// The navmesh obstacles of a reference.  src: RTTI
class BSNavmeshReferenceObstacleArray;

// A hash table: ids to navmesh obstacle arrays.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ObstacleTable {
public:
    struct Entry {
        uint32_t key;
        NiPointer<BSNavmeshReferenceObstacleArray> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSContainer::ForEachResult_  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_14075f670(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ObstacleTable::FUN_14075f670<BSContainer::ForEachResult(uint32_t, NiPointer<BSNavmeshReferenceObstacleArray>&)>(BSContainer::ForEachResult (&functor)(uint32_t, NiPointer<BSNavmeshReferenceObstacleArray>&))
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
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_14075f670

// @f4 0x14075f710
namespace f4m_14075f710 {
struct Context;
void FUN_140767250(void* value, uint32_t flags, Context* context);

// One slot of the map: the key, the value and the chain link, which is null while the slot is free.
struct MapEntry {
    uint64_t key;
    void* value;
    MapEntry* next;
};

// Walks the used slots of a map.
struct MapIterator {
    MapIterator() : entry(0), end(0) {}

    void SkipFree()
    {
        while (IsFree()) {
            ++entry;
        }
    }

    // Whether the iterator stands on a slot that holds nothing.
    bool IsFree() const { return entry < end && !entry->next; }

    MapIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < end && !entry->next);
        return *this;
    }

    MapEntry* entry;
    MapEntry* end;
};

// Hands each value on with the same context.
struct VisitValue {
    void operator()(void* value) const { FUN_140767250(value, 0, context); }

    Context* context;
};

// Scatter table from keys to pointers.  src: modding community (BSTScatterTable layout)
struct PointerMap {
    void FUN_14075f710(VisitValue& functor);

    MapIterator begin()
    {
        MapIterator it;
        if (entries) {
            it.entry = entries;
            it.end = entries + capacity;
            it.SkipFree();
        }
        return it;
    }

    MapEntry* end() { return entries ? entries + capacity : 0; }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    MapEntry* sentinel;
    uint64_t unk18;
    MapEntry* entries;
};

// Calls the functor for every value in the map.
void PointerMap::FUN_14075f710(VisitValue& functor)
{
    MapIterator it = begin();
    MapEntry* last = end();
    for (; it.entry != last; ++it) {
        functor(it.entry->value);
    }
}
}   // namespace f4m_14075f710

// @f4 0x14075f7b0
namespace f4m_14075f7b0 {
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


// An object that counts its references.  src: RTTI (NiRefObject); layout src: reasoned (the count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// The obstacles of the references on one navmesh.  src: RTTI
class BSNavmeshReferenceObstacleArray : public NiRefObject {
};

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other)
    {
        T* object = other.ptr;
        if (object) {
            object->IncRefCount();
        }
        ptr = object;
    }

    T* ptr;
};

// A hash table: navmesh ids to their obstacle arrays.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ObstacleTable {
public:
    struct Entry {
        uint32_t key;
        NiPointer<BSNavmeshReferenceObstacleArray> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::DebugTextPrinterFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_14075f7b0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Prints the obstacles of each navmesh.  src: modding community (Buffout 4 PDB, name)
struct DebugTextPrinterFunctor {
    // `anonymous_namespace'::DebugTextPrinterFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_140762db0(uint32_t navmeshID, NiPointer<BSNavmeshReferenceObstacleArray> obstacles);

    BSContainer::ForEachResult operator()(uint32_t& navmeshID, NiPointer<BSNavmeshReferenceObstacleArray>& obstacles)
    {
        return FUN_140762db0(navmeshID, obstacles);
    }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void ObstacleTable::FUN_14075f7b0<DebugTextPrinterFunctor>(DebugTextPrinterFunctor& functor)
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
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_14075f7b0

// @f4 0x14075f860
namespace f4m_14075f860 {
int FUN_14075d9f0(void* context, uint32_t id, void* value);
struct ListEntry { uint32_t id; uint32_t hint; void* value; void* owner; };
class EntryTable { public:
    uint32_t flag; uint32_t count; uint64_t reserved08; uint64_t reserved10; uint64_t reserved18; ListEntry* entries; };
struct Iter { ListEntry* cur; ListEntry* end;
  bool atEmpty() const { return cur < end && cur->owner == 0; } };
int FUN_14075f860(EntryTable* table, void* context)
{
    ListEntry* it = 0; ListEntry* end = 0;
    if (table->entries) {
        Iter i; i.cur = table->entries; i.end = i.cur + table->count;
        while (i.atEmpty()) ++i.cur;
        it = i.cur; end = i.end;
    }

    ListEntry* stop = 0;
    if (table->entries)
        stop = table->entries + table->count;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = FUN_14075d9f0(context, it->id, &it->value);
        do {
            ++it;
        } while (it < end && it->owner == 0);
    }
    return result;
}
}   // namespace f4m_14075f860

// @f4 0x14075f900
namespace f4m_14075f900 {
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

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    operator T*() const { return ptr; }

    T* ptr;
};

// A collision object.  src: RTTI
class bhkNPCollisionObject;

// A navmesh obstacle.  src: RTTI
class BSNavmeshObstacleData;

namespace BSContainer {
// Calls a functor with the key of each entry.  src: modding community (Buffout 4 PDB, name)
template <class K, class V, class F>
struct ForEachKeyFunctor {
    ForEachResult operator()(K& key, V& value) { return functor(key); }

    F& functor;
};

// Calls a functor with the value of each entry.  src: modding community (Buffout 4 PDB, name)
template <class K, class V, class F>
struct ForEachValueFunctor {
    ForEachResult operator()(K& key, V& value) { return functor(value); }

    F& functor;
};
}

// A hash table: collision objects to navmesh obstacles.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ObstacleDataTable {
public:
    struct Entry {
        bhkNPCollisionObject* key;
        NiPointer<BSNavmeshObstacleData> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSContainer::ForEachKeyFunctor<bhkNPCollisionObject*,NiPointer<BSNavmeshObstac  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_14075f900(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ObstacleDataTable::FUN_14075f900<BSContainer::ForEachKeyFunctor<bhkNPCollisionObject*, NiPointer<BSNavmeshObstacleData>, BSContainer::ForEachResult(bhkNPCollisionObject*)>>(BSContainer::ForEachKeyFunctor<bhkNPCollisionObject*, NiPointer<BSNavmeshObstacleData>, BSContainer::ForEachResult(bhkNPCollisionObject*)>& functor)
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
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_14075f900

// @f4 0x14075f9a0
namespace f4m_14075f9a0 {
extern "C" uint32_t FUN_14075dcd0(void* visitor, uint64_t key);

struct _14075f9a0_Entry {
    uint64_t key;
    _14075f9a0_Entry* next;
};

struct _14075f9a0_Iter {
    _14075f9a0_Entry* cur;
    _14075f9a0_Entry* end;

    _14075f9a0_Iter(_14075f9a0_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _14075f9a0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _14075f9a0_Entry* entries;

    _14075f9a0_Iter Begin() const {
        return _14075f9a0_Iter(entries, cap);
    }

    _14075f9a0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void _14075f9a0_TraverseEntries(_14075f9a0_Table* table, void** visitorPtr) {
    _14075f9a0_Iter it = table->Begin();
    _14075f9a0_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_14075dcd0(*visitorPtr, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_14075f9a0

// @f4 0x14075fa40
namespace f4m_14075fa40 {
struct _14075fa40_Entry {
    uint64_t key;
    uint64_t val;
    _14075fa40_Entry* next;
};

struct _14075fa40_Iter {
    _14075fa40_Entry* cur;
    _14075fa40_Entry* end;

    _14075fa40_Iter(_14075fa40_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _14075fa40_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _14075fa40_Entry* entries;

    _14075fa40_Iter Begin() const {
        return _14075fa40_Iter(entries, cap);
    }

    _14075fa40_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x14075fa40
void _14075fa40_TraverseEntries(_14075fa40_Table* table, uint32_t (*cb)(uint64_t)) {
    _14075fa40_Iter it = table->Begin();
    _14075fa40_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = cb(it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_14075fa40

// @f4 0x14075fe60
namespace f4m_14075fe60 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};
typedef unsigned char (*Callback)(__int64, __int64, int);
typedef __int64 (*Callback2)(__int64);

__int64 FUN_14012adf0();
unsigned char FUN_140153cc0(__int64);
__int64 FUN_14019bf50();
__int64 FUN_1401e29d0();
__int64 FUN_140286e90(__int64, __int64, int);
__int64 FUN_140408360(__int64);
__int64 FUN_14040f290();
void FUN_14075bf80(__int64);
unsigned char FUN_14075d310(__int64);
void FUN_14075fae0(__int64, unsigned char, __int64);
void FUN_141b41d40(__int64, __int64);
void FUN_141b41e60(__int64);

void FUN_14075fe60(__int64 obj, unsigned char flag, __int64 obj2)
{
    unsigned char flag2;
    __int64 value;
    unsigned char flag3;
    __int64 value2;
    unsigned char flag4;
    __int64 value3;
    unsigned int index;
    __int64 index2;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    int value4;
    flag2 = FUN_14040f290() != 0;
    FUN_141b41d40((__int64)&value, FUN_140408360(obj));
    if ((unsigned char)(unsigned int)flag == 0) {
        if (((Callback)*(__int64*)((char*)*(__int64*)((char*)obj + 0x50) + 8))(obj + 80, FUN_1401e29d0(), 0) == 0) {
            if (((Callback)*(__int64*)((char*)*(__int64*)((char*)obj + 0x50) + 8))(obj + 80, FUN_14019bf50(), 0) == 0) {
                if (FUN_140153cc0(obj) == 0) {
                    flag3 = 0;
                    goto done;
                }
            }
        }
    }
    flag3 = 1;
    done:
    value2 = ((Callback2)*(__int64*)((char*)*(__int64*)obj + 0x460))(obj);
    if (value2 != 0) {
        if (flag3 != 0) {
            if (FUN_14075d310(value2) == 0) {
                flag4 = 1;
                goto done2;
            }
        }
        flag4 = 0;
        done2:
        FUN_14075fae0(value2, flag4, obj2);
    }
    value3 = (unsigned int)*(int*)((char*)obj2 + 0x18);
    index = 0;
    index2 = index;
    if (value3 > 0) {
        do {
            ptr = *(__int64*)((char*)obj2 + 8);
            ptr2 = ptr + (index2 << 3);
            *(unsigned char*)((char*)*(__int64*)((char*)ptr + index2 * 8) + 0x121) = flag2;
            *(unsigned char*)((char*)*(__int64*)ptr2 + 0x122) = flag3;
            ptr3 = *(__int64*)ptr2;
            ptr4 = FUN_140286e90(FUN_14012adf0(), (__int64)&value, index);
            ptr5 = *(__int64*)((char*)ptr3 + 0x18);
            if (ptr5 != ptr4) {
                if (ptr4 != 0) {
                    _InterlockedIncrement((long*)((char*)ptr4 + 8));
                }
                *(__int64*)((char*)ptr3 + 0x18) = ptr4;
                if (ptr5 != 0) {
                    value4 = _InterlockedDecrement((long*)((char*)ptr5 + 8));
                    if (value4 == 0) {
                        ((VObject*)ptr5)->Unk_01();
                    }
                }
            }
            FUN_14075bf80(*(__int64*)ptr2);
            index2 = index2 + 1;
            index = index + 1;
        } while (index2 < value3);
    }
    FUN_141b41e60((__int64)&value);
}
}   // namespace f4m_14075fe60

// @f4 0x14075ffc0
namespace f4m_14075ffc0 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};
typedef unsigned char (*Callback)(__int64, __int64, int);
typedef __int64 (*Callback2)(__int64);

__int64 FUN_14012adf0();
unsigned char FUN_140153cc0(__int64);
__int64 FUN_14019bf50();
__int64 FUN_1401e29d0();
__int64 FUN_140286e90(__int64, __int64, int);
__int64 FUN_140408360(__int64);
__int64 FUN_14040f290();
void FUN_14075bf80(__int64);
unsigned char FUN_14075d310(__int64);
void FUN_14075fca0(__int64, unsigned char, __int64);
void FUN_141b41d40(__int64, __int64);
void FUN_141b41e60(__int64);

void FUN_14075ffc0(__int64 obj, unsigned char flag, __int64 obj2)
{
    unsigned char flag2;
    __int64 value;
    unsigned char flag3;
    __int64 value2;
    unsigned char flag4;
    __int64 value3;
    unsigned int index;
    __int64 index2;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    int value4;
    flag2 = FUN_14040f290() != 0;
    FUN_141b41d40((__int64)&value, FUN_140408360(obj));
    if ((unsigned char)(unsigned int)flag == 0) {
        if (((Callback)*(__int64*)((char*)*(__int64*)((char*)obj + 0x50) + 8))(obj + 80, FUN_1401e29d0(), 0) == 0) {
            if (((Callback)*(__int64*)((char*)*(__int64*)((char*)obj + 0x50) + 8))(obj + 80, FUN_14019bf50(), 0) == 0) {
                if (FUN_140153cc0(obj) == 0) {
                    flag3 = 0;
                    goto done;
                }
            }
        }
    }
    flag3 = 1;
    done:
    value2 = ((Callback2)*(__int64*)((char*)*(__int64*)obj + 0x460))(obj);
    if (value2 != 0) {
        if (flag3 != 0) {
            if (FUN_14075d310(value2) == 0) {
                flag4 = 1;
                goto done2;
            }
        }
        flag4 = 0;
        done2:
        FUN_14075fca0(value2, flag4, obj2);
    }
    value3 = (unsigned int)*(int*)((char*)obj2 + 0x10);
    index = 0;
    index2 = index;
    if (value3 > 0) {
        do {
            ptr = *(__int64*)obj2;
            ptr2 = ptr + (index2 << 3);
            *(unsigned char*)((char*)*(__int64*)((char*)ptr + index2 * 8) + 0x121) = flag2;
            *(unsigned char*)((char*)*(__int64*)ptr2 + 0x122) = flag3;
            ptr3 = *(__int64*)ptr2;
            ptr4 = FUN_140286e90(FUN_14012adf0(), (__int64)&value, index);
            ptr5 = *(__int64*)((char*)ptr3 + 0x18);
            if (ptr5 != ptr4) {
                if (ptr4 != 0) {
                    _InterlockedIncrement((long*)((char*)ptr4 + 8));
                }
                *(__int64*)((char*)ptr3 + 0x18) = ptr4;
                if (ptr5 != 0) {
                    value4 = _InterlockedDecrement((long*)((char*)ptr5 + 8));
                    if (value4 == 0) {
                        ((VObject*)ptr5)->Unk_01();
                    }
                }
            }
            FUN_14075bf80(*(__int64*)ptr2);
            index2 = index2 + 1;
            index = index + 1;
        } while (index2 < value3);
    }
    FUN_141b41e60((__int64)&value);
}
}   // namespace f4m_14075ffc0
