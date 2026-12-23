// src/f4staging/f4blk_140dd0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x140dde0a0
namespace f4m_140dde0a0 {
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

int FUN_140dc9270(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_140dde0a0(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_140dc9270(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_140dde0a0(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140dde0a0

// @f4 0x140dde180
namespace f4m_140dde180 {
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

int FUN_140dcb530(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_140dde180(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_140dcb530(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_140dde180(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140dde180

// @f4 0x140dde260
namespace f4m_140dde260 {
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

int FUN_140dcb110(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_140dde260(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_140dcb110(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_140dde260(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140dde260

// @f4 0x140dde340
namespace f4m_140dde340 {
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

int FUN_140dcb760(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_140dde340(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_140dcb760(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_140dde340(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140dde340

// @f4 0x140dde420
namespace f4m_140dde420 {
// src: PC_PDB_2019 0x140dde420
// BSVisit::TraverseScenegraphNPCollision<lambda> (Game/AI/Actor.cpp): depth-first walk over a scene graph, handing each
// object's Havok NP collision object to the visitor, until the visitor asks to stop.

class NiNode;
class hkVector4f;

// src: PC_PDB_2019 (bhkNPCollisionObject::SetVelocity); slot 25 tells whether the object is in a physics world
class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void* GetWorld();
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    bool SetVelocity(const hkVector4f& arLinear, const hkVector4f& arAngular);
};

// src: RTTI / vtable layout; fields from PC_PDB_2019 (NiAVObject; slot 4 IsNode returns this in NiNode)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    char pad08[0x100 - 0x08];                     // NiObjectNET data, transforms, bounds: not used here
    bhkNPCollisionObject* m_spCollisionObject;    // 100 NiPointer<NiCollisionObject>
};

class NiNode : public NiAVObject
{
public:
    char pad108[0x128 - sizeof(NiAVObject)];   // NiAVObject tail and NiNode data before the children, not used here
    NiAVObject** m_children;                   // 128 NiTObjectArray<NiPointer<NiAVObject>>
    uint16_t m_childrenCapacity;               // 130
    uint16_t m_childrenSize;                   // 132
};

extern const hkVector4f DAT_143828470;   // the zero vector

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };

    // The Actor.cpp lambda this traversal was instantiated with: stops every collision object that is in a world.
    struct StopCollisionVelocityFunctor
    {
        BSVisitControl operator()(bhkNPCollisionObject* collision) const
        {
            if (collision->GetWorld())
                collision->SetVelocity(DAT_143828470, DAT_143828470);
            return kContinue;
        }
    };

    template <class Functor>
    BSVisitControl TraverseScenegraphNPCollision(NiAVObject* apAVObject, const Functor& visitor)
    {
        uint32_t i = 0;
        BSVisitControl result = kContinue;
        if (apAVObject) {
            bhkNPCollisionObject* collision = apAVObject->m_spCollisionObject;
            if (collision)
                visitor(collision);
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->m_childrenSize;
                for (; i < count; ++i) {
                    if (result == kStop)
                        break;
                    NiAVObject* child = node->m_children[i];
                    result = TraverseScenegraphNPCollision(child, visitor);
                }
            }
        }
        return result;
    }

    template BSVisitControl TraverseScenegraphNPCollision<StopCollisionVelocityFunctor>(NiAVObject* apAVObject, const StopCollisionVelocityFunctor& visitor);
}
}   // namespace f4m_140dde420

// @f4 0x140dde4f0
namespace f4m_140dde4f0 {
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

int FUN_140dc9170(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_140dde4f0(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_140dc9170(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_140dde4f0(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140dde4f0

// @f4 0x140dde5d0
namespace f4m_140dde5d0 {
struct Arg_140dde5d0;

class Node_140dde5d0;

class Child_140dde5d0
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24();
    virtual void* GetTarget();      // 0xc8
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44();
    virtual void Notify(Arg_140dde5d0* arg);    // 0x168
};

class Node_140dde5d0;
struct List_140dde5d0
{
    void* data;
    inline Node_140dde5d0* operator[](uint32_t i) const;
};

class Node_140dde5d0
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual Node_140dde5d0* GetNode();  // 0x20

    int FUN_140dde5d0(Arg_140dde5d0** arg);

    char pad08[0xf8];
    Child_140dde5d0* child;             // 0x100
    char pad108[0x20];
    List_140dde5d0 children;            // 0x128
    char pad130[2];
    uint16_t childCount;                // 0x132
};

inline Node_140dde5d0* List_140dde5d0::operator[](uint32_t i) const { return ((Node_140dde5d0**)data)[i]; }

int Node_140dde5d0::FUN_140dde5d0(Arg_140dde5d0** arg)
{
    uint32_t i = 0;
    int result = i;
    if (this)
    {
        Child_140dde5d0* c = child;
        if (c)
        {
            if (c->GetTarget())
                c->Notify(*arg);
        }
        Node_140dde5d0* node = GetNode();
        if (node)
        {
            uint32_t count = node->childCount;
            for (; i < count && result != 1; ++i)
                result = node->children[i]->FUN_140dde5d0(arg);
        }
    }
    return result;
}
}   // namespace f4m_140dde5d0

// @f4 0x140dde6a0
namespace f4m_140dde6a0 {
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

int FUN_140dcb190(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_140dde6a0(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_140dcb190(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_140dde6a0(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140dde6a0

// @f4 0x140dde780
namespace f4m_140dde780 {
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

int FUN_140dcb0a0(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_140dde780(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_140dcb0a0(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_140dde780(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140dde780

// @f4 0x140ddea40
namespace f4m_140ddea40 {
extern "C" {
extern uint32_t DAT_145ac67f4;
extern uint32_t DAT_145ac67f0;
extern const char DAT_142d40198[];
unsigned int __fastcall FUN_14108a550(const char* str);
void __fastcall FUN_141b107a0(uint32_t* outHash, uint32_t val, uint32_t seed);
}

struct Handler_140ddea40 {
    uint8_t pad00[0x18];
    Handler_140ddea40* pNext;
};

struct Entry_140ddea40 {
    uint32_t key;
    uint32_t pad04;
    Handler_140ddea40* val;
    Entry_140ddea40* next;
};

struct Table_140ddea40 {
    uint8_t pad00[0x08];
    volatile long kLock;
    uint32_t pad0c;
    Handler_140ddea40* pDeferredHead;
    uint8_t pad18[0x224 - 0x18];
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t pad22c;
    Entry_140ddea40* pSentinel;
    uint8_t pad238[0x3b8 - 0x238];
    Entry_140ddea40* pEntries;

    __forceinline bool EraseBucket(Entry_140ddea40* cur, uint32_t key, Handler_140ddea40** outVal) {
        Entry_140ddea40* prev = 0;
        do {
            if (cur->key == key) {
                if (outVal) {
                    *outVal = cur->val;
                }
                Entry_140ddea40* next = cur->next;
                if (next == pSentinel) {
                    if (prev) {
                        prev->next = pSentinel;
                    }
                    cur->next = 0;
                } else {
                    cur->next = 0;
                    memcpy_s(cur, sizeof(Entry_140ddea40), next, sizeof(Entry_140ddea40));
                    next->next = 0;
                }
                ++uiFreeCount;
                return true;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != pSentinel);
        return false;
    }

    bool UnregisterMessageHandler();
};

// Removes the registered message handler from the scatter table and queues it for deferred cleanup.
// src: PC_PDB_2019 0x140ddea40
bool Table_140ddea40::UnregisterMessageHandler() {
    if ((DAT_145ac67f4 & 1) == 0) {
        DAT_145ac67f4 |= 1;
        DAT_145ac67f0 = FUN_14108a550(DAT_142d40198);
    }
    uint32_t key = DAT_145ac67f0;
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    if (pEntries) {
        Entry_140ddea40* cur = &pEntries[hash & (uiCapacity - 1)];
        if (cur->next) {
            Handler_140ddea40* handler;
            if (EraseBucket(cur, key, &handler)) {
                while (_InterlockedCompareExchange(&kLock, 1, 0) != 0) {}
                _mm_mfence();
                handler->pNext = pDeferredHead;
                pDeferredHead = handler;
                _mm_mfence();
                _InterlockedCompareExchange(&kLock, 0, 1);
                return true;
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_140ddea40

// @f4 0x140ddeb90
namespace f4m_140ddeb90 {
class MovementMessageActivateDoor;

extern uint32_t FUN_142534e90();    // MovementMessageActivateDoor::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddeb90
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageActivateDoor>()
{
    uint32_t key = FUN_142534e90();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace f4m_140ddeb90

// @f4 0x140ddecb0
namespace f4m_140ddecb0 {
class MovementMessageActorCollision {
public:
    static uint32_t GetClassType();
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddecb0
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageActorCollision>()
{
    uint32_t key = MovementMessageActorCollision::GetClassType();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace f4m_140ddecb0

// @f4 0x140ddedd0
namespace f4m_140ddedd0 {
class MovementMessageApproachingDoor;

extern uint32_t FUN_142534d30();    // MovementMessageApproachingDoor::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddedd0
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageApproachingDoor>()
{
    uint32_t key = FUN_142534d30();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace f4m_140ddedd0

// @f4 0x140ddeef0
namespace f4m_140ddeef0 {
class MovementMessageBlocked;

extern uint32_t FUN_1425368e0();    // MovementMessageBlocked::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddeef0
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageBlocked>()
{
    uint32_t key = FUN_1425368e0();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace f4m_140ddeef0
