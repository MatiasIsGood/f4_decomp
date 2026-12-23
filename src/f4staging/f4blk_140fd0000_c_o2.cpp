// src/f4staging/f4blk_140fd0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <stdint.h>
#include <emmintrin.h>
#include <utility>
#include "hkPlanarPrelude.h"

// @f4 0x140fdc030
namespace f4m_140fdc030 {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436d61f8[];
extern uint64_t FUN_14008a430(uint64_t);
extern uint64_t FUN_140098fd0(uint64_t);
extern void FUN_140402290(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_140fdbc70(uint64_t, uint64_t);

void FUN_140fdc030(uint64_t argument1,int64_t argument2,int64_t *argument3,uint64_t *argument4)
{
  int value1;
  int64_t value2;
  int64_t value3;
  int64_t *value4;

  value2 = (int64_t)__RTDynamicCast((void *)(argument1), (int32_t)(0), (void *)(DAT_1436cb140), (void *)(DAT_1436d61f8), (int)(0));
  if (value2 == 0) {
    return;
  }
  if (((argument3 != (int64_t *)0x0) ||
      ((argument2 != 0 && (argument3 = (int64_t *)FUN_14008a430((uint64_t)(argument2)), argument3 != (int64_t *)0x0)))
      ) && (value3 = ((Callback1R)(*(uint64_t *)(*argument3 + 0x38)))((uint64_t)(argument3)), value3 != 0)) {
    FUN_140fdbc70((uint64_t)(value3), (uint64_t)(argument4));
  }
  value4 = *(int64_t **)(value2 + 8);
  if (value4 == (int64_t *)0x0) {
    if (argument2 == 0) {
      return;
    }
    value4 = (int64_t *)FUN_140098fd0((uint64_t)(argument2));
    if (value4 == (int64_t *)0x0) {
      return;
    }
  }
  value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value4 + 0x348)))((uint64_t)(value4)));
  if ((value1 == 1) && (value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value4 + 0x358))))((uint64_t)(value4)), value1 == 1)) {
    FUN_140402290((uint64_t)(*(uint64_t *)*argument4), (uint64_t)(value4), (uint64_t)(*(uint64_t *)argument4[1]), (uint64_t)(0));
  }
  return;
}
}   // namespace f4m_140fdc030

// @f4 0x140fdc120
namespace f4m_140fdc120 {
class TESEnchantableForm {public:
    virtual ~TESEnchantableForm();
    void* field_08;
};

struct Node {
    virtual void* slot_00();
    virtual void* slot_01();
    virtual void* slot_02();
    virtual void* slot_03();
    virtual void* slot_04();
    virtual void* slot_05();
    virtual void* slot_06();
    virtual void* GetTarget();
};

struct Owner {};
struct Output {};

Node* FUN_14008a430(Owner* owner);
void* FUN_140098fd0(Owner* owner);
void FUN_140fdbe40(void* target, Output* output);
void FUN_140fda060(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void FUN_140fdc120(TESForm* form, Owner* owner, Node* node, Output* output)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(form);
    if (enchantable) {
        if (!node && owner) {
            node = FUN_14008a430(owner);
        }
        if (node) {
            void* target = node->GetTarget();
            if (target) {
                FUN_140fdbe40(target, output);
            }
        }
        void* value = enchantable->field_08;
        if (!value && owner) {
            value = FUN_140098fd0(owner);
        }
        FUN_140fda060(output, value);
    }
}
}   // namespace f4m_140fdc120

// @f4 0x140fdc1d0
namespace f4m_140fdc1d0 {
struct BSReadWriteLock_140fdc1d0
{
    void FUN_141b10930() throw(); // locks for reading
    void FUN_141b10bf0() throw(); // unlocks for reading

    uint64_t unk00;
};

// Holds a read lock for a scope.
struct ReadLocker_140fdc1d0
{
    ReadLocker_140fdc1d0(BSReadWriteLock_140fdc1d0* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~ReadLocker_140fdc1d0()
    {
        if (lock)
        {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock_140fdc1d0* lock;
};

struct Table_140fdc1d0
{
    void FUN_140fdbd10(void* item) throw(); // adds the item
};

struct Process_140fdc1d0
{
    uint8_t                   unk00[0x58];
    Table_140fdc1d0           table; // 0x58
    uint8_t                   unk59[0x1F];
    BSReadWriteLock_140fdc1d0 lock;  // 0x78
};

// A queued request for an actor without a process.
struct Request_140fdc1d0
{
    void* source; // 0x00
    void* item;   // 0x08
};

struct Queue_140fdc1d0
{
    void FUN_140fdbeb0(Request_140fdc1d0* request); // queues the request
};

Queue_140fdc1d0* FUN_1404011f0(); // the queue, if it exists
void*            FUN_1401a5f80(); // the current source

struct Actor_140fdc1d0
{
    void FUN_140fdc1d0(void* item, bool immediateOnly);

    uint8_t            unk00[0xF8];
    Process_140fdc1d0* process; // 0xF8
};

// Adds the item to the actor's process, or queues it when the actor has none (unless only immediate adds are wanted).
void Actor_140fdc1d0::FUN_140fdc1d0(void* item, bool immediateOnly)
{
    Process_140fdc1d0* p = process;
    if (p)
    {
        ReadLocker_140fdc1d0 locker(&p->lock);
        p->table.FUN_140fdbd10(item);
        return;
    }
    if (!immediateOnly)
    {
        Queue_140fdc1d0* queue = FUN_1404011f0();
        if (queue)
        {
            Request_140fdc1d0 request;
            request.source = FUN_1401a5f80();
            request.item = item;
            queue->FUN_140fdbeb0(&request);
        }
    }
}
}   // namespace f4m_140fdc1d0

// @f4 0x140fdc2b0
namespace f4m_140fdc2b0 {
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
bool FUN_140fdc2b0(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140fdc2b0

// @f4 0x140fdc310
namespace f4m_140fdc310 {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkInventoryKill_EventPtrArray& array, BSTEventSinkInventoryKill_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInventoryKill_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140fdc310

// @f4 0x140fdc370
namespace f4m_140fdc370 {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTEventSink<ProjectileBeginUpdateEvent>*>: tells whether two items are the same.
struct BSTEventSinkProjectileBeginUpdateEventEqualFunctor {
    bool operator()(const BSTEventSinkProjectileBeginUpdateEvent* a, const BSTEventSinkProjectileBeginUpdateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkProjectileBeginUpdateEventPtrArray& array, BSTEventSinkProjectileBeginUpdateEvent*& key, BSTEventSinkProjectileBeginUpdateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkProjectileBeginUpdateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140fdc370

// @f4 0x140fdc3d0
namespace f4m_140fdc3d0 {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkProjectileBeginUpdateEventPtrArray& array, BSTEventSinkProjectileBeginUpdateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkProjectileBeginUpdateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140fdc3d0

// @f4 0x140fdc430
namespace f4m_140fdc430 {
// Private type for FUN_140fdc430 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool FUN_140fdc430(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140fdc430

// @f4 0x140fdc490
namespace f4m_140fdc490 {
struct SceneObject;

struct ObjectArray
{
    SceneObject** objects;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

bool FUN_140fdc490(const ObjectArray* array, SceneObject* const& object)
{
    const uint32_t count = array->count;
    uint32_t found = uint32_t(-1);
    for (uint32_t index = 0; index < count; ++index)
    {
        if (found != uint32_t(-1))
            break;
        if (array->objects[index] == object)
            found = index;
    }
    return found != uint32_t(-1);
}
}   // namespace f4m_140fdc490

// @f4 0x140fdc4f0
namespace f4m_140fdc4f0 {
// src: RTTI
class BGSExplosion : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a BGSExplosion; returns whether the read worked.
bool FUN_140fdc4f0(Reader* reader, BGSExplosion** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<BGSExplosion*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_140fdc4f0

// @f4 0x140fdc550
namespace f4m_140fdc550 {
// src: RTTI
class BGSMaterialType : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a BGSMaterialType; returns whether the read worked.
bool FUN_140fdc550(Reader* reader, BGSMaterialType** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<BGSMaterialType*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_140fdc550

// @f4 0x140fdc5b0
namespace f4m_140fdc5b0 {
struct Node_140fdc5b0;
struct Leaf_140fdc5b0;

class Object_140fdc5b0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_140fdc5b0* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Leaf_140fdc5b0* unk40();
};

struct Node_140fdc5b0 {
    uint8_t field00[0x128];
    Object_140fdc5b0** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

struct Visitor_140fdc5b0 {
    uint8_t* flag;                  
};

int FUN_140fdc5b0(Object_140fdc5b0* object, Visitor_140fdc5b0* visitor)
{
    int result = 0;
    if (object)
    {
        if (object->unk40() != 0)
        {
            *visitor->flag = 1;
            result = 1;
        }
        else
        {
            Node_140fdc5b0* node = object->unk20();
            if (node != 0)
            {
                uint32_t count = node->count;
                uint32_t index = 0;
                while (index < count)
                {
                    if (result == 1)
                        break;
                    Object_140fdc5b0* child = node->children[index];
                    result = FUN_140fdc5b0(child, visitor);
                    ++index;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140fdc5b0

// @f4 0x140fdc670
namespace f4m_140fdc670 {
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

int FUN_140fda970(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_140fdc670(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_140fda970(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_140fdc670(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140fdc670

// @f4 0x140fdc750
namespace f4m_140fdc750 {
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

int FUN_140fda430(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_140fdc750(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_140fda430(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_140fdc750(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140fdc750

// @f4 0x140fdc830
namespace f4m_140fdc830 {
struct Target_140fdc830 { uint8_t pad00[0x28]; void* match; uint8_t pad30[0x24]; uint16_t cur; uint16_t found; };

struct NiNode_140fdc830;
struct ColObj_140fdc830 {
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
    virtual void* Check();

};
struct NiAVObject_140fdc830 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_140fdc830* IsNode();
    uint8_t pad08[0xf8];
    ColObj_140fdc830* colObj;
};
struct NiNode_140fdc830 : public NiAVObject_140fdc830 {
    uint8_t pad108[0x20];
    NiAVObject_140fdc830** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_140fdc830 {
    Target_140fdc830* tgt;
    uint32_t operator()(ColObj_140fdc830* c) const {
        if (c == tgt->match) {
            tgt->found = tgt->cur;
        }
        ++tgt->cur;
        return 0;
    }
};

// Recursively traverses scenegraph collision objects and applies the visitor.
// src: PC_PDB_2019 0x140fdc830
uint32_t Traverse_140fdc830(NiAVObject_140fdc830* obj, Functor_140fdc830& fn) {
    uint32_t res = 0;
    if (obj) {
        ColObj_140fdc830* col = obj->colObj;
        if (col && col->Check()) {
            res = fn(col);
        }
        NiNode_140fdc830* node = obj->IsNode();
        if (node) {
            uint32_t count = node->childrenCount;
            for (uint32_t i = 0; i < count && res != 1; ++i) {
                NiAVObject_140fdc830* child = node->children[i];
                res = Traverse_140fdc830(child, fn);
            }
        }
    }
    return res;
}
}   // namespace f4m_140fdc830

// @f4 0x140fdc900
namespace f4m_140fdc900 {
// FUN_140fdc900: walks a scene graph depth first. Each node is handed to FUN_140fda240 with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t FUN_140fda240(Visitor* visitor, NiNode* node);

uint32_t FUN_140fdc900(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = FUN_140fda240(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = FUN_140fdc900(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140fdc900

// @f4 0x140fdc9c0
namespace f4m_140fdc9c0 {
struct hkVector4_140fdc9c0
{
    __m128 m_quad;
};

struct hkTransform_140fdc9c0
{
    hkVector4_140fdc9c0 m_col0;
    hkVector4_140fdc9c0 m_col1;
    hkVector4_140fdc9c0 m_col2;
    hkVector4_140fdc9c0 m_translation;
};

struct QueryFilterData_140fdc9c0
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_140fdc9c0 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_140fdc9c0 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_140fdc9c0 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void FUN_140fd8970(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_140fdc9c0* queryFilterData, void* targetShape, hkTransform_140fdc9c0* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void FUN_140fdc9c0(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_140fdc9c0* targetFilterData, void* queryInfo, const hkTransform_140fdc9c0* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_140fdc9c0 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    FUN_140fd8970(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_140fdc9c0

// @f4 0x140fdcb40
namespace f4m_140fdcb40 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140fdcb40(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140fdcb40

// @f4 0x140fdcb60
namespace f4m_140fdcb60 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140fdcb60(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140fdcb60

// @f4 0x140fdcb80
namespace f4m_140fdcb80 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140fdcb80(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140fdcb80

// @f4 0x140fdcba0
namespace f4m_140fdcba0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140fdcba0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140fdcba0

// @f4 0x140fdcbc0
namespace f4m_140fdcbc0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140fdcbc0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140fdcbc0

// @f4 0x140fdcc80
namespace f4m_140fdcc80 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140FDCC80 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140FDCC80();
};

// Starts unlocked with empty lists.
LockedLists140FDCC80::LockedLists140FDCC80() : flag(false)
{
}
}   // namespace f4m_140fdcc80

// @f4 0x140fdccf0
namespace f4m_140fdccf0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140FDCCF0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140FDCCF0();
};

// Starts unlocked with empty lists.
LockedLists140FDCCF0::LockedLists140FDCCF0() : flag(false)
{
}
}   // namespace f4m_140fdccf0

// @f4 0x140fdcee0
namespace f4m_140fdcee0 {
struct hknpShape;

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

class hknpBody
{
public:
    hkTransformf m_transform;               // 00
    uint32_t m_flags;                       // 40
    uint32_t m_collisionFilterInfo;         // 44
    const hknpShape* m_shape;               // 48
    uint64_t m_aabbLow;                     // 50 (hkAabb16, first half)
    uint64_t m_aabbHigh;                    // 58 (hkAabb16, second half)
    uint32_t m_id;                          // 60
    uint32_t m_nextAttachedBodyId;          // 64
    uint32_t m_motionId;                    // 68
    uint32_t m_broadPhaseId;                // 6c
    uint16_t m_materialId;                  // 70
    uint8_t m_qualityId;                    // 72
    uint8_t m_timAngle;                     // 73
    uint16_t m_maxTimDistance;              // 74
    uint16_t m_maxContactDistance;          // 76
    uint32_t m_indexIntoActiveListOrDeactivatedIslandId; // 78
    uint16_t m_radiusOfComCenteredBoundingSphere; // 7c
    uint8_t m_spuFlags;                     // 7e
    uint8_t m_shapeSizeDiv16;               // 7f
    uint64_t m_motionToBodyRotation;        // 80
    uint64_t m_userData;                    // 88
};

class hknpCollisionQuery
{
public:
    hknpCollisionQuery()
    {
        uiUnknown00 = 0;
        m_materialId = 0xffff;
        m_collisionFilterInfo = 0;
        m_userData = 0;
        ucUnknown18 = 0;
    }

    uint64_t uiUnknown00;                   // meaning unknown
    uint16_t m_materialId;                  // 08 (guess: filter data, copied from hknpBody)
    uint32_t m_collisionFilterInfo;         // 0c (guess: filter data, copied from hknpBody)
    uint64_t m_userData;                    // 10 (guess: filter data, copied from hknpBody)
    uint8_t ucUnknown18;                    // meaning unknown
    const hknpShape* m_shape;               // 20
    uint64_t uiUnknown28;                   // meaning unknown
};

class hknpShapeCastQuery : public hknpCollisionQuery
{
public:
    hknpShapeCastQuery(const hknpBody& body, const hkVector4f& end);

    hkcdRay m_ray;                          // 30
    float m_accuracy;                       // 60
    float m_startTolerance;                 // 64
    float m_hitTolerance;                   // 68
    const hknpBody* m_body;                 // 70
};

// src: PC_PDB_2019 0x140fdcee0
hknpShapeCastQuery::hknpShapeCastQuery(const hknpBody& body, const hkVector4f& end)
{
    m_materialId = body.m_materialId;
    m_collisionFilterInfo = body.m_collisionFilterInfo;
    m_userData = body.m_userData;
    m_shape = body.m_shape;
    m_body = &body;
    m_accuracy = 0.001f;
    m_startTolerance = 0.0f;
    m_hitTolerance = 0.0f;

    hkVector4f direction;
    direction.setSub(end, body.m_transform.getTranslation());
    direction.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
    direction.zeroIfTrue(direction.equalZero());
    hkVector4f inverse;
    inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
    inverse.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    m_ray.m_direction = direction;
    m_ray.m_invDirection = inverse;
    m_ray.m_origin = body.m_transform.getTranslation();
}
}   // namespace f4m_140fdcee0

// @f4 0x140fdcfd0
namespace f4m_140fdcfd0 {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140fdcfd0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInventoryKill_EventPtrArray::FUN_140fdcfd0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140fdcfd0
