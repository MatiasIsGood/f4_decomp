// src/f4staging/f4blk_140420000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>
#include <utility>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140424040
namespace f4m_140424040 {
namespace BSVisit
{
enum BSVisitControl
{
    kContinue = 0,
    kStop = 1,
    kSkipChildren = 2
};
}

class NiNode;
class bhkNPCollisionObject;

class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();
    virtual void CollisionReserved00();
    virtual void CollisionReserved01();
    virtual void CollisionReserved02();
    virtual void CollisionReserved03();
    virtual void CollisionReserved04();
    virtual void CollisionReserved05();
    virtual void CollisionReserved06();
    virtual void CollisionReserved07();
    virtual void CollisionReserved08();
    virtual void CollisionReserved09();
    virtual void CollisionReserved10();
    virtual void CollisionReserved11();
    virtual void CollisionReserved12();
    virtual void CollisionReserved13();
    virtual void CollisionReserved14();
    virtual void CollisionReserved15();
    virtual void CollisionReserved16();
    virtual void CollisionReserved17();
    virtual void CollisionReserved18();
    virtual void CollisionReserved19();
    virtual void CollisionReserved20();
    virtual void CollisionReserved21();
    virtual void CollisionReserved22();
    virtual void CollisionReserved23();
    virtual bhkNPCollisionObject* AsbhkNPCollisionObject();
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void ObjectReserved01();
    virtual void ObjectReserved02();
    virtual void ObjectReserved03();
    virtual NiNode* IsNode();

    uint8_t ucObjectData[0xF8];
    NiCollisionObject* m_spCollisionObject;
};

class NiTObjectArray
{
public:
    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;

    uint16_t GetSize() const { return m_usSize; }
    NiAVObject* GetAt(uint32_t uiIndex) const { return m_pBase[uiIndex]; }
};

class NiNode : public NiAVObject
{
public:
    uint8_t ucNodeData[0x20];
    NiTObjectArray m_children;
};

// Visitor that records the first collision object it is shown and stops the traversal there.
struct FindNPCollisionVisitor
{
    NiCollisionObject** ppCollisionObject;

    BSVisit::BSVisitControl operator()(NiCollisionObject* apCollisionObject) const
    {
        *ppCollisionObject = apCollisionObject;
        return *ppCollisionObject != 0 ? BSVisit::kStop : BSVisit::kContinue;
    }
};

// src: PC_PDB_2019 0x140424040
BSVisit::BSVisitControl FUN_140424040(NiAVObject* apAVObject, const FindNPCollisionVisitor& visitor)
{
    BSVisit::BSVisitControl eResult = BSVisit::kContinue;
    if (apAVObject)
    {
        NiCollisionObject* pCollisionObject = apAVObject->m_spCollisionObject;
        if (pCollisionObject && pCollisionObject->AsbhkNPCollisionObject())
        {
            eResult = visitor(pCollisionObject);
        }
        if (eResult == BSVisit::kSkipChildren)
        {
            eResult = BSVisit::kContinue;
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                uint32_t uiCount = pNode->m_children.GetSize();
                for (uint32_t i = 0; i < uiCount && eResult != BSVisit::kStop; ++i)
                {
                    eResult = FUN_140424040(pNode->m_children.GetAt(i), visitor);
                }
            }
        }
    }
    return eResult;
}
}   // namespace f4m_140424040

// @f4 0x140424120
namespace f4m_140424120 {
// FUN_140424120: walks a scene graph depth first. Each node is handed to FUN_140415e80 with the visitor; its result 0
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

uint32_t FUN_140415e80(Visitor* visitor, NiNode* node);

uint32_t FUN_140424120(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = FUN_140415e80(visitor, node);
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
                        result = FUN_140424120(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140424120

// @f4 0x1404241e0
namespace f4m_1404241e0 {
struct SceneObject;
struct SceneNode;
struct TraversalContext;

struct SceneObjectVtable
{
    typedef void (*Operation)();
    Operation objectOperations[4];
    SceneNode* (*asNode)(SceneObject* object);
    Operation nodeOperations[40];
    void (*prepareChildren)(SceneNode* node, bool recursive);
};

struct SceneObject
{
    const SceneObjectVtable* vtable;
};

struct SceneNode : SceneObject
{
    uint8_t sceneObjectState[0x120];
    SceneObject** children;
    uint16_t childCapacity;
    uint16_t childLimit;
    uint16_t childCount;
    uint16_t growthIncrement;
};

uint32_t FUN_1404241e0(SceneObject* object, TraversalContext* context)
{
    uint32_t result = 0;
    if (object)
    {
        SceneNode* node = object->vtable->asNode(object);
        if (node)
        {
            node->vtable->prepareChildren(node, true);
            uint32_t count = node->childLimit;
            for (uint32_t index = 0; index < count && result != 1; ++index)
            {
                SceneObject* child = node->children[index];
                if (child)
                {
                    result = FUN_1404241e0(child, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1404241e0

// @f4 0x1404242b0
namespace f4m_1404242b0 {
struct Node;

struct SceneObject
{
    virtual ~SceneObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Node* CastToNode();
};

// The node's child array (an object array at +0x120 of the node).
struct ChildArray
{
    const void* const* vtable;
    SceneObject** data;
    uint16_t capacity;
    uint16_t count;
};

struct Node : SceneObject
{
    ChildArray& GetChildren() { return *reinterpret_cast<ChildArray*>(reinterpret_cast<uint8_t*>(this) + 0x120); }
};

struct NodeVisitor
{
    int FUN_140428090(SceneObject* object);
};

// Visits a node and, unless the visitor skips or stops, every child below it.
int FUN_1404242b0(SceneObject* object, NodeVisitor* visitor)
{
    int result = 0;
    if (object)
    {
        Node* node = object->CastToNode();
        if (node)
        {
            result = visitor->FUN_140428090(node);
            if (result == 2)
                result = 0;
            else
            {
                ChildArray& children = node->GetChildren();
                uint32_t count = children.count;
                for (uint32_t i = 0; i < count; ++i)
                {
                    if (result == 1)
                        break;
                    SceneObject* child = children.data[i];
                    if (child)
                        result = FUN_1404242b0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1404242b0

// @f4 0x140424370
namespace f4m_140424370 {
struct TESForm;
struct TESBoundObject;
struct BGSEquipSlot;
struct ExtraDataList;
struct InventoryStack;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long refCount;
};

struct BGSObjectInstance
{
    TESForm* object;
    TBO_InstanceData* instanceData;
};

struct BGSInventoryEquipSlots
{
    BGSInventoryEquipSlots(unsigned int slots) : uiSlots(slots) {}
    bool QSlot(unsigned int index) const { return (uiSlots & (1u << index)) != 0; }

    unsigned int uiSlots;
};

struct InventoryStack
{
    void* vtable;
    unsigned int refCount;
    int unk0C;
    InventoryStack* next;
    ExtraDataList* extraData;
    uint32_t count;
    uint16_t flags;
    uint16_t unk26;

    BGSInventoryEquipSlots GetEquipSlots() const { return BGSInventoryEquipSlots(flags & 7); }
};

struct TESObjectREFR
{
    void* vtable;
};

struct BGSInventoryItem
{
    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(false), bTransferEquippedToSplitStack(false) {}
        virtual void WriteDataImpl(TESBoundObject* apObject, InventoryStack* apStack);

        bool bShouldSplitStacks;
        bool bTransferEquippedToSplitStack;
    };

    class ClearEquipFlagsFunctor : public StackDataWriteFunctor
    {
    public:
        virtual void WriteDataImpl(TESBoundObject* apObject, InventoryStack* apStack);
    };

    TESBoundObject* pObject;
    InventoryStack* spStackData;

    void MergeStacks();

    template <class T>
    void Unequip(T& arPostProcessFunc);
};

struct CompletelyRemoveWornFunctor
{
    TESObjectREFR* rRef;
};

extern "C" TBO_InstanceData* FUN_14008a430(ExtraDataList* list);
extern "C" void FUN_1402f7b50(BGSObjectInstance* result, TESForm* object, TBO_InstanceData* instanceData);
extern "C" const BGSEquipSlot* FUN_14013f6b0(const BGSObjectInstance& object, uint32_t index);
extern "C" void FUN_1401a80b0(BGSInventoryItem::StackDataWriteFunctor* functor, TESBoundObject* object, InventoryStack* stack);
extern char DAT_142c87a08;

// src: PC_PDB_2019 0x140424370
template <>
void BGSInventoryItem::Unequip<CompletelyRemoveWornFunctor>(CompletelyRemoveWornFunctor& arPostProcessFunc)
{
    InventoryStack* stack = spStackData;
    while (stack)
    {
        if (stack->flags & 7)
        {
            TESForm* itemObject = (TESForm*)pObject;
            BGSObjectInstance object;
            FUN_1402f7b50(&object, itemObject, FUN_14008a430(stack->extraData));
            BGSInventoryEquipSlots equipSlots = stack->GetEquipSlots();
            for (unsigned int i = 0; i < 3; ++i)
            {
                if (equipSlots.QSlot(i))
                {
                    TESForm* equipObject = object.object;
                    const BGSEquipSlot* equipSlot = FUN_14013f6b0(object, i);
                    BGSObjectInstance equipInstance;
                    FUN_1402f7b50(&equipInstance, equipObject, 0);

                    void** vtable = *(void***)arPostProcessFunc.rRef;
                    ((void (*)(void*, BGSObjectInstance*, const BGSEquipSlot*))vtable[0x3b0 / 8])(
                        arPostProcessFunc.rRef, &equipInstance, equipSlot);

                    TBO_InstanceData* shared = equipInstance.instanceData;
                    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
                        delete shared;
                }
            }

            ClearEquipFlagsFunctor clearFlags;
            clearFlags.bShouldSplitStacks = true;
            FUN_1401a80b0(&clearFlags, pObject, stack);

            TBO_InstanceData* shared = object.instanceData;
            if (shared && _InterlockedDecrement(&shared->refCount) == 0)
                delete shared;
        }
        stack = stack->next;
    }

    MergeStacks();
}
}   // namespace f4m_140424370

// @f4 0x140424560
namespace f4m_140424560 {
struct hkVector4_140424560
{
    __m128 m_quad;
};

struct hkTransform_140424560
{
    hkVector4_140424560 m_col0;
    hkVector4_140424560 m_col1;
    hkVector4_140424560 m_col2;
    hkVector4_140424560 m_translation;
};

struct QueryFilterData_140424560
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_140424560 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_140424560 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_140424560 m_earlyOutHitFraction;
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

void FUN_140413fe0(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_140424560* queryFilterData, void* targetShape, hkTransform_140424560* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void FUN_140424560(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_140424560* targetFilterData, void* queryInfo, const hkTransform_140424560* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_140424560 targetToQuery;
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

    FUN_140413fe0(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_140424560

// @f4 0x1404246e0
namespace f4m_1404246e0 {
void* FUN_1416a53b0(void* a, void* b, const void* data, uint32_t size);

bool FUN_1404246e0(void* a, void* b, void* value)
{
    return FUN_1416a53b0(a, b, &value, sizeof(value)) != NULL;
}
}   // namespace f4m_1404246e0

// @f4 0x140424750
namespace f4m_140424750 {
// src: PDB 1.10.155 - hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::subscribe<void (*)(hknpEventHandlerInput const &,hknpEvent const &)>

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern const unsigned char DAT_142c86ac8[]; // hkSlot::`vftable'
extern const unsigned char DAT_142c894c0[]; // GlobalSlot vftable
extern unsigned DAT_145b02960;              // hkMemoryRouter::s_memoryRouter.m_slotID

struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
};

struct Allocator
{
    AllocatorVtable* vtable;
};

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    unsigned __int64 owner;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* FUN_140424750(Signal* signal, const void* method)
{
    void** router = (void**)TlsGetValue(DAT_145b02960);
    Allocator* allocator = (Allocator*)router[11];
    void* memory = allocator->vtable->allocate(allocator, 32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = DAT_142c86ac8;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->owner = 0;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = DAT_142c894c0;
        return slot;
    }
    return nullptr;
}
}   // namespace f4m_140424750

// @f4 0x1404247f0
namespace f4m_1404247f0 {
void FUN_1402f7bf0(void* apThis);

void* FUN_1404247f0(void* apThis)
{
	FUN_1402f7bf0(apThis);
	return apThis;
}
}   // namespace f4m_1404247f0

// @f4 0x140424810
namespace f4m_140424810 {
void FUN_1402f7bf0(void* apThis);

void* FUN_140424810(void* apThis)
{
	FUN_1402f7bf0(apThis);
	return apThis;
}
}   // namespace f4m_140424810

// @f4 0x140424830
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140424830 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_140424830(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_140424830
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1404248a0
namespace f4m_1404248a0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1404248a0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1404248a0* FUN_1404248a0();
};

extern void FUN_141b10d00(void*);

Cls1404248a0* Cls1404248a0::FUN_1404248a0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1404248a0

// @f4 0x1404248d0
namespace f4m_1404248d0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1404248d0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1404248d0* FUN_1404248d0();
};

extern void FUN_141b10d00(void*);

Cls1404248d0* Cls1404248d0::FUN_1404248d0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1404248d0

// @f4 0x140424900
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140424900 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_140424900(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_140424900
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140424970
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140424970 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_140424970(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 40);
    return storage;
}
}   // namespace f4m_140424970
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1404249e0
namespace f4m_1404249e0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1404249e0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1404249e0* FUN_1404249e0();
};

extern void FUN_141b10d00(void*);

Cls1404249e0* Cls1404249e0::FUN_1404249e0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1404249e0

// @f4 0x140424a10
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140424a10 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_140424a10(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_140424a10
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140424ac0
namespace f4m_140424ac0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140424ac0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140424ac0

// @f4 0x140424ae0
namespace f4m_140424ae0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140424ae0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140424ae0

// @f4 0x140424b00
namespace f4m_140424b00 {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    void* field_00;
    void* field_08;
    uint32_t field_10;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* FUN_140424b00(ScrapArray* array, uint32_t capacity)
{
    array->allocator.field_00 = 0;
    array->allocator.field_08 = 0;
    array->allocator.field_10 = 0;
    FUN_141b10d00(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    FUN_141b10d50(&array->base, functor, capacity, 8);
    return array;
}
}   // namespace f4m_140424b00

// @f4 0x140424b70
namespace f4m_140424b70 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140424b70(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140424b70

// @f4 0x140424b90
namespace f4m_140424b90 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140424b90 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140424b90* FUN_140424b90();
};

extern void FUN_141b10d00(void*);

Cls140424b90* Cls140424b90::FUN_140424b90()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140424b90

// @f4 0x140424bc0
namespace f4m_140424bc0 {
extern "C" {
    void FUN_141b10d00(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint32_t unk_field_65;
};

TargetObject* FUN_140424bc0(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    FUN_141b10d00((uint8_t*)self + 0x208);
    return self;
}
}   // namespace f4m_140424bc0

// @f4 0x140424bf0
namespace f4m_140424bf0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140424bf0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140424bf0* FUN_140424bf0();
};

extern void FUN_141b10d00(void*);

Cls140424bf0* Cls140424bf0::FUN_140424bf0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140424bf0

// @f4 0x140424c20
namespace f4m_140424c20 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140424c20(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140424c20

// @f4 0x140424c40
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140424c40 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_140424c40(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_140424c40
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140424cb0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140424cb0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_140424cb0(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 40);
    return storage;
}
}   // namespace f4m_140424cb0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140424d20
namespace f4m_140424d20 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140424d20 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140424d20* FUN_140424d20();
};

extern void FUN_141b10d00(void*);

Cls140424d20* Cls140424d20::FUN_140424d20()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140424d20

// @f4 0x140424d50
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140424d50 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_140424d50(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_140424d50
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140424fd0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140424fd0 {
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
EventSourceState* FUN_140424fd0(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140424fd0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")
