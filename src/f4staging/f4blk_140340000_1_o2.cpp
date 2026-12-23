// src/f4staging/f4blk_140340000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140341110
namespace f4m_140341110 {
struct SubMap_140341110 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141b0f2e0(void* mgr, void* ptr, bool zero);
extern "C" SubMap_140341110* FUN_1401cdab0(void* ptr, uint32_t arg);
extern "C" void FUN_1401cdb60(SubMap_140341110* sub);
extern "C" void FUN_141b109b0(void* lock);
extern "C" void FUN_141b10c00(void* lock);
extern "C" void FUN_140341050(SubMap_140341110* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

static inline void* GetMemMgr_140341110() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_140341110 {
    void* lock;
    AutoWriteLock_140341110(void* l) : lock(l) {
        FUN_141b109b0(l);
    }
    ~AutoWriteLock_140341110() {
        if (lock) {
            FUN_141b10c00(lock);
        }
    }
};

struct AutoTag_140341110 {
    uint32_t prev;
    AutoTag_140341110(uint32_t v) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }
    ~AutoTag_140341110() {
        DAT_146a8c9c0 = prev;
    }
};

struct Handler_140341110 {
    uint64_t unk00[4];
    SubMap_140341110* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory tag and dispatches to it.
// src: reasoned name
void Handler_140341110::Dispatch(void* a2, void* a3) {
    AutoTag_140341110 tag(0x3c);
    if (!subMap) {
        void* mem = FUN_141b0efd0(GetMemMgr_140341110(), sizeof(SubMap_140341110), 0, false);
        SubMap_140341110* created = mem ? FUN_1401cdab0(mem, 1) : NULL;
        if (_InterlockedCompareExchange64(reinterpret_cast<long long*>(&subMap), reinterpret_cast<long long>(created), 0) != 0 && created) {
            {
                AutoWriteLock_140341110 guard(&created->lock);
            }
            FUN_1401cdb60(created);
            FUN_141b0f2e0(GetMemMgr_140341110(), created, false);
        }
    }
    FUN_140341050(subMap, a2, a3);
}
}   // namespace f4m_140341110

// @f4 0x140341250
namespace f4m_140341250 {
extern unsigned char DAT_1458e3cd0[];
extern void* DAT_1458e3c58;
void* FUN_140341c70(void*, void*);

void FUN_140341250(void* apArg1)
{
    if (DAT_1458e3c58 == 0)
    {
        DAT_1458e3c58 = FUN_140341c70(DAT_1458e3cd0, apArg1);
    }
}
}   // namespace f4m_140341250

// @f4 0x140341280
namespace f4m_140341280 {
extern unsigned char DAT_1458e3c60[];
extern void* DAT_1458e3c50;
void* FUN_140341d20(void*, void*);

void FUN_140341280(void* apArg1)
{
    if (DAT_1458e3c50 == 0)
    {
        DAT_1458e3c50 = FUN_140341d20(DAT_1458e3c60, apArg1);
    }
}
}   // namespace f4m_140341280

// @f4 0x1403412b0
namespace f4m_1403412b0 {
extern unsigned char DAT_1458e3cd0[];
extern void* DAT_1458e3c58;
void* FUN_140341c70(void*, void*);

void FUN_1403412b0(void* apArg1)
{
    if (DAT_1458e3c58 == 0)
    {
        DAT_1458e3c58 = FUN_140341c70(DAT_1458e3cd0, apArg1);
    }
}
}   // namespace f4m_1403412b0

// @f4 0x1403412e0
namespace f4m_1403412e0 {
extern unsigned char DAT_1458e3c60[];
extern void* DAT_1458e3c50;
void* FUN_140341d20(void*, void*);

void FUN_1403412e0(void* apArg1)
{
    if (DAT_1458e3c50 == 0)
    {
        DAT_1458e3c50 = FUN_140341d20(DAT_1458e3c60, apArg1);
    }
}
}   // namespace f4m_1403412e0

// @f4 0x140341310
namespace f4m_140341310 {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTEventSink<AutoLoadDoorRolloverEvent>*>: tells whether two items are the same.
struct BSTEventSinkAutoLoadDoorRolloverEventEqualFunctor {
    bool operator()(const BSTEventSinkAutoLoadDoorRolloverEvent* a, const BSTEventSinkAutoLoadDoorRolloverEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140341310(BSTEventSinkAutoLoadDoorRolloverEventPtrArray& array, BSTEventSinkAutoLoadDoorRolloverEvent*& key, BSTEventSinkAutoLoadDoorRolloverEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkAutoLoadDoorRolloverEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140341310

// @f4 0x140341370
namespace f4m_140341370 {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140341370(BSTEventSinkAutoLoadDoorRolloverEventPtrArray& array, BSTEventSinkAutoLoadDoorRolloverEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAutoLoadDoorRolloverEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140341370

// @f4 0x1403413d0
namespace f4m_1403413d0 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ClearQuickContainerEvent>*, BSTEventSink<ClearQuickContainerEvent>*>: tells whether two items are the same.
struct BSTEventSinkClearQuickContainerEventEqualFunctor {
    bool operator()(const BSTEventSinkClearQuickContainerEvent* a, const BSTEventSinkClearQuickContainerEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_1403413d0(BSTEventSinkClearQuickContainerEventPtrArray& array, BSTEventSinkClearQuickContainerEvent*& key, BSTEventSinkClearQuickContainerEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkClearQuickContainerEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1403413d0

// @f4 0x140341430
namespace f4m_140341430 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140341430(BSTEventSinkClearQuickContainerEventPtrArray& array, BSTEventSinkClearQuickContainerEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkClearQuickContainerEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140341430

// @f4 0x140341490
namespace f4m_140341490 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DoorLockpick::Event>*, BSTEventSink<DoorLockpick::Event>*>: tells whether two items are the same.
struct BSTEventSinkDoorLockpick_EventEqualFunctor {
    bool operator()(const BSTEventSinkDoorLockpick_Event* a, const BSTEventSinkDoorLockpick_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140341490(BSTEventSinkDoorLockpick_EventPtrArray& array, BSTEventSinkDoorLockpick_Event*& key, BSTEventSinkDoorLockpick_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDoorLockpick_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140341490

// @f4 0x1403414f0
namespace f4m_1403414f0 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_1403414f0(BSTEventSinkDoorLockpick_EventPtrArray& array, BSTEventSinkDoorLockpick_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDoorLockpick_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1403414f0

// @f4 0x140341550
namespace f4m_140341550 {
struct Cache_140341550
{
    char pad00[0x10];
    char member[1];             // 0x10
};

extern Cache_140341550* DAT_1458e3c58;
extern char* DAT_1458cec18;
extern char DAT_1458e3cd0;

Cache_140341550* FUN_140341c70(void* storage, void* source);
void FUN_140342f20(void* member, void* arg);

void FUN_140341550(void* arg)
{
    Cache_140341550* cache = DAT_1458e3c58;
    if (!cache)
    {
        cache = FUN_140341c70(&DAT_1458e3cd0, DAT_1458cec18 + 0x10);
        DAT_1458e3c58 = cache;
    }
    FUN_140342f20(cache->member, arg);
}
}   // namespace f4m_140341550

// @f4 0x1403415a0
namespace f4m_1403415a0 {
struct Manager1403415a0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source1403415a0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager1403415a0* DAT_1458e3c50;
extern Source1403415a0* DAT_1458cec18;
extern char DAT_1458e3c60[];
Manager1403415a0* FUN_140341d20(void* storage, void* source);
void FUN_140343220(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_1403415a0(void* item)
{
    Manager1403415a0* manager = DAT_1458e3c50;
    if (manager == NULL)
    {
        manager = FUN_140341d20(DAT_1458e3c60, DAT_1458cec18->data);
        DAT_1458e3c50 = manager;
    }
    FUN_140343220(manager->items, item);
}
}   // namespace f4m_1403415a0

// @f4 0x1403415f0
namespace f4m_1403415f0 {
// addr: 0x1403415f0
// src: public symbol PC_PDB_2019 0x1403415f0

struct NiNode_1403415f0;
struct BSGeometry_1403415f0;

struct NiAVObject_1403415f0 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual NiNode_1403415f0* IsNode();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual BSGeometry_1403415f0* IsGeometry();
};

struct BSGeometry_1403415f0 : NiAVObject_1403415f0 {
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52(bool);
};

struct NiNode_1403415f0 : NiAVObject_1403415f0 {
    uint8_t pad08[0x120];
    NiAVObject_1403415f0** children;
    uint16_t capacity;
    uint16_t childCount;
};

enum BSVisitControl_1403415f0 {
    VisitContinue_1403415f0 = 0,
    VisitStop_1403415f0 = 1
};

struct Visitor_1403415f0 {
    uint8_t dummy;
};

BSVisitControl_1403415f0 FUN_1403415f0(NiAVObject_1403415f0* apAVObject, const Visitor_1403415f0& visitor)
{
    BSVisitControl_1403415f0 result = VisitContinue_1403415f0;
    if (apAVObject) {
        BSGeometry_1403415f0* geom = apAVObject->IsGeometry();
        if (geom) {
            geom->v52(false);
            result = VisitContinue_1403415f0;
        } else {
            NiNode_1403415f0* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->childCount;
                for (uint32_t i = 0; i < count; ++i) {
                    if (result == VisitStop_1403415f0) {
                        break;
                    }
                    NiAVObject_1403415f0** children = node->children;
                    NiAVObject_1403415f0* child = children[i];
                    result = FUN_1403415f0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403415f0

// @f4 0x1403416b0
namespace f4m_1403416b0 {
struct NiNode_1403416b0;
struct BSGeom_1403416b0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void VisitAction(uint32_t arg);
};
struct NiAVObject_1403416b0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_1403416b0* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom_1403416b0* IsGeometry();
};
struct NiNode_1403416b0 : public NiAVObject_1403416b0 {
    uint8_t pad08[0x120];
    NiAVObject_1403416b0** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_1403416b0 {

    uint32_t operator()(BSGeom_1403416b0* g) const {
        g->VisitAction(0);
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x1403416b0
uint32_t Traverse_1403416b0(NiAVObject_1403416b0* obj, Functor_1403416b0& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom_1403416b0* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode_1403416b0* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject_1403416b0* child = node->children[i];
                    res = Traverse_1403416b0(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace f4m_1403416b0

// @f4 0x140341770
namespace f4m_140341770 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_14033f900(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_140341770(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_14033f900(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_140341770(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140341770

// @f4 0x140341850
namespace f4m_140341850 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140341850(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140341850

// @f4 0x140341870
namespace f4m_140341870 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140341870(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140341870

// @f4 0x140341890
namespace f4m_140341890 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140341890(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140341890

// @f4 0x140341950
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140341950 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* FUN_140341950(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140341950
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1403419c0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1403419c0 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* FUN_1403419c0(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_1403419c0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140341a30
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140341a30 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* FUN_140341a30(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140341a30
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140341aa0
namespace f4m_140341aa0 {
extern "C" {
    void FUN_141b42770(void* param1, void* param2);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint32_t unk_field_1;
    uint8_t unk_field_2;
    uint8_t pad_0x10;
    uint32_t unk_field_4;
    uint16_t unk_field_5;
    uint8_t unk_field_6;
    uint8_t unk_field_7;
};

TargetObject* FUN_140341aa0(TargetObject* self, uint32_t* unk_arg1) {
    ((uint8_t*)self)[0x10] = 0;
    
    uint32_t val = *unk_arg1;
    self->unk_field_0 = val;
    
    FUN_141b42770((uint8_t*)self + 8, (uint8_t*)unk_arg1 + 8);
    
    ((uint8_t*)self)[0x10] = 1;
    
    return self;
}
}   // namespace f4m_140341aa0

// @f4 0x140341bc0
namespace f4m_140341bc0 {
extern "C" {
    void FUN_141b42770(void* param1, void* param2);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint32_t unk_field_1;
    uint8_t unk_field_2;
    uint8_t pad_0x10;
    uint32_t unk_field_4;
    uint16_t unk_field_5;
    uint8_t unk_field_6;
    uint8_t unk_field_7;
};

TargetObject* FUN_140341bc0(TargetObject* self, uint32_t* unk_arg1) {
    ((uint8_t*)self)[0x10] = 0;
    
    uint32_t val = *unk_arg1;
    self->unk_field_0 = val;
    
    FUN_141b42770((uint8_t*)self + 8, (uint8_t*)unk_arg1 + 8);
    
    ((uint8_t*)self)[0x10] = 1;
    
    return self;
}
}   // namespace f4m_140341bc0

// @f4 0x140341c00
namespace f4m_140341c00 {
class TESForm;
class TESObjectDOOR;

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
ConcreteFormFactory<TESObjectDOOR, 32>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(32, this);
}
}   // namespace f4m_140341c00

// @f4 0x140341df0
namespace f4m_140341df0 {
void FUN_141b42770(void* apThis, void* apOther);

char* FUN_140341df0(char* apThis, char* apOther)
{
	*reinterpret_cast<int*>(apThis) = *reinterpret_cast<int*>(apOther);
	FUN_141b42770(apThis + 8, apOther + 8);
	return apThis;
}
}   // namespace f4m_140341df0

// @f4 0x140341e20
namespace f4m_140341e20 {
// The head of a record: a 32-bit value followed by an embedded container
// starting at offset 8.
struct RecordHead
{
    int value;
    int unk04;
};

void FUN_141b42770(void* container, void* other);

// src: reasoned name (stores the incoming value, initialises the embedded
// container and returns the record).
RecordHead* FUN_140341e20(RecordHead* self, const int* value, void* other)
{
    self->value = *value;
    FUN_141b42770((unsigned char*)self + 8, other);
    return self;
}
}   // namespace f4m_140341e20

// @f4 0x140341e50
namespace f4m_140341e50 {
extern "C" {
    void FUN_141b42770(void* param1, void* param2);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint32_t unk_field_1;
    uint8_t unk_field_2;
    uint8_t pad_0x10;
    uint32_t unk_field_4;
    uint16_t unk_field_5;
    uint8_t unk_field_6;
    uint8_t unk_field_7;
};

TargetObject* FUN_140341e50(TargetObject* self, uint32_t* unk_arg1) {
    ((uint8_t*)self)[0x10] = 0;
    
    uint32_t val = *unk_arg1;
    self->unk_field_0 = val;
    
    FUN_141b42770((uint8_t*)self + 8, (uint8_t*)unk_arg1 + 8);
    
    ((uint8_t*)self)[0x10] = 1;
    
    return self;
}
}   // namespace f4m_140341e50

// @f4 0x140341f70
namespace f4m_140341f70 {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140341f70();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkAutoLoadDoorRolloverEventPtrArray::FUN_140341f70()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140341f70

// @f4 0x140341fb0
namespace f4m_140341fb0 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140341fb0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkClearQuickContainerEventPtrArray::FUN_140341fb0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140341fb0

// @f4 0x140341ff0
namespace f4m_140341ff0 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140341ff0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDoorLockpick_EventPtrArray::FUN_140341ff0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140341ff0
