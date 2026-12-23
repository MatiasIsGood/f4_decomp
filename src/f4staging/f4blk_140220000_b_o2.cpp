// src/f4staging/f4blk_140220000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x14022b0f0
namespace f4m_14022b0f0 {
struct Node_14022b0f0;
struct Leaf_14022b0f0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_14022b0f0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_14022b0f0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_14022b0f0* AsLeaf();
};

struct Node_14022b0f0 {
    uint8_t unk00[0x128];
    Object_14022b0f0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_140204f70(void* visitor, Leaf_14022b0f0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_14022b0f0(Object_14022b0f0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_14022b0f0* leaf = object->AsLeaf()) {
            result = FUN_140204f70(visitor, leaf);
        } else if (Node_14022b0f0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_14022b0f0* child = node->children[i];
                result = FUN_14022b0f0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_14022b0f0

// @f4 0x14022b1b0
namespace f4m_14022b1b0 {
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

int FUN_1401fcdd0(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_14022b1b0(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_1401fcdd0(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_14022b1b0(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14022b1b0

// @f4 0x14022b290
namespace f4m_14022b290 {
// BSVisit::TraverseScenegraphNPCollision<<lambda_21945b2c6aac364fe12c1c26eb244ac0> >
// src: PC_PDB_2019 0x14022b290
class NiNode;

class NiCollisionObject
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24();
    virtual void* IsNPCollisionObject();     // slot 25
    virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33();
    virtual void vf34(); virtual void vf35(); virtual void vf36(); virtual void vf37();
    virtual void vf38(); virtual void vf39(); virtual void vf40(); virtual void vf41();
    virtual void vf42(); virtual void vf43(); virtual void vf44();
    virtual void Apply(void* apData);         // slot 45
};

template <class T> class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class NiAVObject
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual NiNode* IsNode();          // slot 4
    char pad008[0x100 - 0x8];
    NiPointer<NiCollisionObject> spCollisionObject; // +0x100
};

template <class T> class NiTObjectArray
{
public:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int i) const { return m_pBase[i]; }
};

class NiNode : public NiAVObject
{
public:
    char pad108[0x128 - 0x108];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren; // +0x128
};

namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1 };

template <class F> BSVisitControl TraverseScenegraphNPCollision(NiAVObject* apAVObject, const F& visitor)
{
    BSVisitControl eResult = kContinue;
    if (apAVObject)
    {
        NiCollisionObject* pCollision = apAVObject->spCollisionObject;
        if (pCollision && pCollision->IsNPCollisionObject())
            eResult = visitor(pCollision);
        NiNode* pNode = apAVObject->IsNode();
        if (pNode)
        {
            unsigned int uiCount = pNode->m_kChildren.GetSize();
            for (unsigned int i = 0; i < uiCount && eResult != kStop; ++i)
                eResult = TraverseScenegraphNPCollision(pNode->m_kChildren.GetAt(i), visitor);
        }
    }
    return eResult;
}
}

struct Lambda_14022b290
{
    void** ppData;
    BSVisit::BSVisitControl operator()(NiCollisionObject* apCollision) const
    {
        apCollision->Apply(*ppData);
        return BSVisit::kContinue;
    }
};

template BSVisit::BSVisitControl BSVisit::TraverseScenegraphNPCollision<Lambda_14022b290>(NiAVObject*, const Lambda_14022b290&);
}   // namespace f4m_14022b290

// @f4 0x14022b360
namespace f4m_14022b360 {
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

int FUN_140216b80(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_14022b360(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_140216b80(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_14022b360(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14022b360

// @f4 0x14022b440
namespace f4m_14022b440 {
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

int FUN_14021aaa0(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_14022b440(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_14021aaa0(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_14022b440(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14022b440

// @f4 0x14022b520
namespace f4m_14022b520 {
struct NiRTTI;
struct NiNode;
struct NiSwitchNode;
struct NiAVObject;
struct NiTimeController;
struct NiExtraDataContainer;
struct NiCollisionObject;
struct BhkNPCollisionObject;

struct NiObject
{
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual NiAVObject* IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual BhkNPCollisionObject* IsBhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();

    uint32_t referenceCount;
};

struct NiCollisionObject : NiObject
{
    NiAVObject* sceneObject;
};

struct NiTransform
{
    float rotation[3][4];
    float translation[3];
    float scale;
};

struct NiBound
{
    float center[3];
    float radius;
};

struct NiAVObject : NiObject
{
    const void* name;
    NiTimeController* controllers;
    NiExtraDataContainer* extraData;
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiCollisionObject* collisionObject;
    uint64_t flags;
    uintptr_t userData;
    float fadeAmount;
    int8_t multType;
    int8_t meshLodFadeLevel;
    int8_t currentMeshLod;
    int8_t previousMeshLod;
};

struct ChildArray
{
    const void* vtable;
    NiAVObject** entries;
    uint16_t capacity;
    uint16_t length;
};

struct NiNode : NiAVObject
{
    ChildArray children;
};

struct AxisAlignedBox
{
    __m128 minimum;
    __m128 maximum;
};

struct BoundsAccumulator
{
    AxisAlignedBox* bounds;
};

enum TraversalResult { Continue, Stop };

void FUN_141d810c0(NiCollisionObject* collision, AxisAlignedBox* bounds);

TraversalResult FUN_14022b520(NiAVObject* object, const BoundsAccumulator& accumulator)
{
    uint32_t index = 0;
    TraversalResult result = Continue;
    if (object)
    {
        NiCollisionObject* collision = object->collisionObject;
        if (collision && collision->IsBhkNPCollisionObject())
        {
            AxisAlignedBox bounds;
            FUN_141d810c0(collision, &bounds);
            AxisAlignedBox* combined = accumulator.bounds;
            const __m128 minimum = combined->minimum;
            const __m128 maximum = combined->maximum;
            combined->minimum = _mm_min_ps(minimum, bounds.minimum);
            combined->maximum = _mm_max_ps(maximum, bounds.maximum);
        }

        if (NiNode* node = object->IsNode())
        {
            const uint32_t count = node->children.length;
            for (; index < count; ++index)
            {
                if (result == Stop)
                {
                    break;
                }
                NiAVObject* child = node->children.entries[index];
                result = FUN_14022b520(child, accumulator);
            }
        }
    }
    return result;
}
}   // namespace f4m_14022b520

// @f4 0x14022b600
namespace f4m_14022b600 {
namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1 };
}

class NiAVObject;
class NiNode;

class bhkNPCollisionObject {
public:
    bool GetAabb(hkAabb& aabb) const;
};

extern hkVector4 DAT_1458dfe00;
extern hkVector4 DAT_1458dfe10;

typedef void* (*VirtualSlotFn)(void* self);

template <int Slot>
inline void* CallVirtualSlot(void* self) {
    VirtualSlotFn* vtable = *reinterpret_cast<VirtualSlotFn**>(self);
    return vtable[Slot](self);
}

inline unsigned int NodeChildCount(NiNode* node) {
    return *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(node) + 0x132);
}

inline NiAVObject* NodeChildAt(NiNode* node, unsigned int index) {
    NiAVObject** children = *reinterpret_cast<NiAVObject***>(reinterpret_cast<char*>(node) + 0x128);
    return children[index];
}

BSVisit::BSVisitControl FUN_14022b600(NiAVObject* apAVObject, const void* visitor)
{
    unsigned int i = 0;
    BSVisit::BSVisitControl result = BSVisit::kContinue;
    if (apAVObject != nullptr) {
        bhkNPCollisionObject* collision =
            *reinterpret_cast<bhkNPCollisionObject**>(reinterpret_cast<char*>(apAVObject) + 0x100);
        if (collision != nullptr && CallVirtualSlot<25>(collision) != nullptr) {
            hkAabb aabb;
            collision->GetAabb(aabb);
            DAT_1458dfe00.setMin(DAT_1458dfe00, aabb.m_min);
            DAT_1458dfe10.setMax(DAT_1458dfe10, aabb.m_max);
        }
        NiNode* node = static_cast<NiNode*>(CallVirtualSlot<4>(apAVObject));
        if (node != nullptr) {
            unsigned int count = NodeChildCount(node);
            if (count != 0) {
                do {
                    if (result == BSVisit::kStop) {
                        break;
                    }
                    result = FUN_14022b600(NodeChildAt(node, i), visitor);
                    ++i;
                } while (i < count);
            }
        }
    }
    return result;
}
}   // namespace f4m_14022b600

// @f4 0x14022b6f0
namespace f4m_14022b6f0 {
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

int FUN_140216b10(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_14022b6f0(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_140216b10(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_14022b6f0(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14022b6f0

// @f4 0x14022b7d0
namespace f4m_14022b7d0 {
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

int FUN_140214220(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_14022b7d0(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_140214220(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_14022b7d0(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14022b7d0

// @f4 0x14022b8b0
namespace f4m_14022b8b0 {
// FUN_14022b8b0: walks a scene graph depth first. Each node is handed to FUN_14021b150 with the visitor; its result 0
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

uint32_t FUN_14021b150(Visitor* visitor, NiNode* node);

uint32_t FUN_14022b8b0(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = FUN_14021b150(visitor, node);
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
                        result = FUN_14022b8b0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14022b8b0
