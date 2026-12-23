// src/f4staging/f4blk_140630000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <utility>

// @f4 0x14063f110
namespace f4m_14063f110 {
// addr: 0x14063f190
// src: public symbol names, PC_PDB_2019 0x14063f190

struct BodyId_14063f190 {
    unsigned int value;
    BodyId_14063f190() {}
};

struct ThreadSafetyCheck_14063f190 {
    uint8_t unk00[8];
};

struct BodyManager_14063f190 {
    uint8_t unk00[0x680];
};

struct World_14063f190 {
    uint8_t unk00[0x10];
    BodyManager_14063f190 bodyManager;
    ThreadSafetyCheck_14063f190 threadSafety;
};

struct PhysicsSystem_14063f190;

struct CollisionObject_14063f190 {
    uint8_t unk00[0x20];
    PhysicsSystem_14063f190* spSystem;
    unsigned int uiSystemBodyIdx;
    BodyId_14063f190 FUN_141d7f7c0() const throw();
    bool FUN_14063f110(unsigned short key, const float& arProp);
};

World_14063f190* FUN_141d83d90(PhysicsSystem_14063f190* system) throw();
void FUN_1414b2700(ThreadSafetyCheck_14063f190* check) throw();
void FUN_1414b28c0(ThreadSafetyCheck_14063f190* check) throw();
void FUN_14063fcb0(BodyManager_14063f190* manager, BodyId_14063f190 id, unsigned short key, const float& value) throw();

struct WriteGuard_14063f190 {
    ThreadSafetyCheck_14063f190& check;
    WriteGuard_14063f190(ThreadSafetyCheck_14063f190& c) : check(c) { FUN_1414b2700(&check); }
    ~WriteGuard_14063f190() { FUN_1414b28c0(&check); }
};

bool CollisionObject_14063f190::FUN_14063f110(unsigned short key, const float& arProp)
{
    BodyId_14063f190 tmp = FUN_141d7f7c0();
    BodyId_14063f190 bodyId = tmp;
    if (bodyId.value != 0x7fffffff) {
        World_14063f190* world = FUN_141d83d90(spSystem);
        WriteGuard_14063f190 guard(world->threadSafety);
        FUN_14063fcb0(&world->bodyManager, bodyId, key, arProp);
    }
    return false;
}
}   // namespace f4m_14063f110

// @f4 0x14063f190
namespace f4m_14063f190 {
// addr: 0x14063f190
// src: public symbol names, PC_PDB_2019 0x14063f190

struct BodyId_14063f190 {
    unsigned int value;
    BodyId_14063f190() {}
};

struct ThreadSafetyCheck_14063f190 {
    uint8_t unk00[8];
};

struct BodyManager_14063f190 {
    uint8_t unk00[0x680];
};

struct World_14063f190 {
    uint8_t unk00[0x10];
    BodyManager_14063f190 bodyManager;
    ThreadSafetyCheck_14063f190 threadSafety;
};

struct PhysicsSystem_14063f190;

struct CollisionObject_14063f190 {
    uint8_t unk00[0x20];
    PhysicsSystem_14063f190* spSystem;
    unsigned int uiSystemBodyIdx;
    BodyId_14063f190 FUN_141d7f7c0() const throw();
    bool FUN_14063f190(unsigned short key, const float& arProp);
};

World_14063f190* FUN_141d83d90(PhysicsSystem_14063f190* system) throw();
void FUN_1414b2700(ThreadSafetyCheck_14063f190* check) throw();
void FUN_1414b28c0(ThreadSafetyCheck_14063f190* check) throw();
void FUN_14063fd90(BodyManager_14063f190* manager, BodyId_14063f190 id, unsigned short key, const float& value) throw();

struct WriteGuard_14063f190 {
    ThreadSafetyCheck_14063f190& check;
    WriteGuard_14063f190(ThreadSafetyCheck_14063f190& c) : check(c) { FUN_1414b2700(&check); }
    ~WriteGuard_14063f190() { FUN_1414b28c0(&check); }
};

bool CollisionObject_14063f190::FUN_14063f190(unsigned short key, const float& arProp)
{
    BodyId_14063f190 tmp = FUN_141d7f7c0();
    BodyId_14063f190 bodyId = tmp;
    if (bodyId.value != 0x7fffffff) {
        World_14063f190* world = FUN_141d83d90(spSystem);
        WriteGuard_14063f190 guard(world->threadSafety);
        FUN_14063fd90(&world->bodyManager, bodyId, key, arProp);
    }
    return false;
}
}   // namespace f4m_14063f190

// @f4 0x14063f210
namespace f4m_14063f210 {
// addr: 0x14063f190
// src: public symbol names, PC_PDB_2019 0x14063f190

struct BodyId_14063f190 {
    unsigned int value;
    BodyId_14063f190() {}
};

struct ThreadSafetyCheck_14063f190 {
    uint8_t unk00[8];
};

struct BodyManager_14063f190 {
    uint8_t unk00[0x680];
};

struct World_14063f190 {
    uint8_t unk00[0x10];
    BodyManager_14063f190 bodyManager;
    ThreadSafetyCheck_14063f190 threadSafety;
};

struct PhysicsSystem_14063f190;

struct CollisionObject_14063f190 {
    uint8_t unk00[0x20];
    PhysicsSystem_14063f190* spSystem;
    unsigned int uiSystemBodyIdx;
    BodyId_14063f190 FUN_141d7f7c0() const throw();
    bool FUN_14063f210(unsigned short key, const float& arProp);
};

World_14063f190* FUN_141d83d90(PhysicsSystem_14063f190* system) throw();
void FUN_1414b2700(ThreadSafetyCheck_14063f190* check) throw();
void FUN_1414b28c0(ThreadSafetyCheck_14063f190* check) throw();
void FUN_14063fe70(BodyManager_14063f190* manager, BodyId_14063f190 id, unsigned short key, const float& value) throw();

struct WriteGuard_14063f190 {
    ThreadSafetyCheck_14063f190& check;
    WriteGuard_14063f190(ThreadSafetyCheck_14063f190& c) : check(c) { FUN_1414b2700(&check); }
    ~WriteGuard_14063f190() { FUN_1414b28c0(&check); }
};

bool CollisionObject_14063f190::FUN_14063f210(unsigned short key, const float& arProp)
{
    BodyId_14063f190 tmp = FUN_141d7f7c0();
    BodyId_14063f190 bodyId = tmp;
    if (bodyId.value != 0x7fffffff) {
        World_14063f190* world = FUN_141d83d90(spSystem);
        WriteGuard_14063f190 guard(world->threadSafety);
        FUN_14063fe70(&world->bodyManager, bodyId, key, arProp);
    }
    return false;
}
}   // namespace f4m_14063f210

// @f4 0x14063f290
namespace f4m_14063f290 {
struct Node_14063f290;
struct Leaf_14063f290;

class Object_14063f290 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_14063f290* AsNode();
};

class SubObject_14063f290 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void* UnkC8();
};

struct Node_14063f290 {
    uint8_t unk00[0x100];
    SubObject_14063f290* sub;       
    uint8_t unk108[0x20];
    Object_14063f290** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

struct SubInner_14063f290 {
    uint8_t unk00[0x10];
    void* unk10;
};

struct SubInner2_14063f290 {
    uint8_t unk00[0x108];
    uint8_t flags;                  
};

float FUN_141d803e0(SubObject_14063f290* sub);

int FUN_14063f290(Object_14063f290* object, float** accumulator)
{
    int result = 0;
    if (object) {
        SubObject_14063f290* sub = ((Node_14063f290*)object)->sub;
        if (sub) {
            if (sub->UnkC8()) {
                SubInner_14063f290* inner = (SubInner_14063f290*)sub;
                if (inner->unk10) {
                    SubInner2_14063f290* inner2 = (SubInner2_14063f290*)inner->unk10;
                    if (!(inner2->flags & 1)) {
                        float* target = *accumulator;
                        float value = FUN_141d803e0(sub);
                        *target = *target + value;
                    }
                }
                result = 0;
            }
        }

        Node_14063f290* node = object->AsNode();
        if (node) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_14063f290* child = node->children[i];
                result = FUN_14063f290(child, accumulator);
            }
        }
    }
    return result;
}
}   // namespace f4m_14063f290

// @f4 0x14063f370
namespace f4m_14063f370 {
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

int FUN_14063e170(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_14063f370(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_14063e170(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_14063f370(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14063f370

// @f4 0x14063f450
namespace f4m_14063f450 {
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

int FUN_14063e440(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_14063f450(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_14063e440(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_14063f450(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14063f450

// @f4 0x14063f530
namespace f4m_14063f530 {
extern "C" void* FUN_141d7f810(void* c);
extern "C" uint32_t FUN_141d8f4c0(void* p);

struct NiNode_14063f530;
struct ColObj_14063f530 {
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
struct NiAVObject_14063f530 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_14063f530* IsNode();
    uint8_t pad08[0xf8];
    ColObj_14063f530* colObj;
};
struct NiNode_14063f530 : public NiAVObject_14063f530 {
    uint8_t pad108[0x20];
    NiAVObject_14063f530** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_14063f530 {
    uint32_t* pTotal;
    uint32_t operator()(ColObj_14063f530* c) const {
        *pTotal += FUN_141d8f4c0(FUN_141d7f810(c));
        return 0;
    }
};

// Recursively traverses scenegraph collision objects and applies the visitor.
// src: PC_PDB_2019 0x14063f530
uint32_t Traverse_14063f530(NiAVObject_14063f530* obj, Functor_14063f530& fn) {
    uint32_t res = 0;
    if (obj) {
        ColObj_14063f530* col = obj->colObj;
        if (col && col->Check()) {
            res = fn(col);
        }
        NiNode_14063f530* node = obj->IsNode();
        if (node) {
            uint32_t count = node->childrenCount;
            for (uint32_t i = 0; i < count && res != 1; ++i) {
                NiAVObject_14063f530* child = node->children[i];
                res = Traverse_14063f530(child, fn);
            }
        }
    }
    return res;
}
}   // namespace f4m_14063f530

// @f4 0x14063f600
namespace f4m_14063f600 {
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

int FUN_14063e540(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_14063f600(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_14063e540(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_14063f600(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14063f600

// @f4 0x14063f8c0
namespace f4m_14063f8c0 {
struct hkVector4_14063f8c0
{
    __m128 m_quad;
};

struct hkTransform_14063f8c0
{
    hkVector4_14063f8c0 m_col0;
    hkVector4_14063f8c0 m_col1;
    hkVector4_14063f8c0 m_col2;
    hkVector4_14063f8c0 m_translation;
};

struct QueryFilterData_14063f8c0
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_14063f8c0 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_14063f8c0 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_14063f8c0 m_earlyOutHitFraction;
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

void FUN_14063d1d0(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_14063f8c0* queryFilterData, void* targetShape, hkTransform_14063f8c0* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void FUN_14063f8c0(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_14063f8c0* targetFilterData, void* queryInfo, const hkTransform_14063f8c0* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_14063f8c0 targetToQuery;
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

    FUN_14063d1d0(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_14063f8c0

// @f4 0x14063fa40
namespace f4m_14063fa40 {
// The lookup table that owns the bit set and its entries.  src: reasoned name
struct BitTable
{
    char pad0[8];
    unsigned int* m_pBits;      // +0x08
    char pad10[8];
    unsigned int m_uiCount;     // +0x18
    char pad1C[4];
    unsigned int* m_pEntries;   // +0x20
};

// Resolves the table for the id.  src: reasoned name
void* FUN_1416e6080(void* aOwner, unsigned int aId, unsigned int aFlags);

// The index the lookup uses.  src: reasoned name
struct IndexArg
{
    int m_iIndex;  // +0x00
};

// Returns the entry for the index when the table has it and its bit is set.
// src: reasoned name
unsigned int* FUN_14063fa40(void* aOwner, IndexArg aIndexArg, unsigned short aId)
{
    BitTable* table = (BitTable*)FUN_1416e6080((char*)aOwner + 0x48, aId, 0);
    unsigned int* result = NULL;
    unsigned int index = aIndexArg.m_iIndex;
    if (table && table->m_uiCount > index
        && ((table->m_pBits[(int)index >> 5] >> (index & 0x1F)) & 1) != 0)
        result = &table->m_pEntries[index];
    return result;
}
}   // namespace f4m_14063fa40

// @f4 0x14063faa0
namespace f4m_14063faa0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;
typedef unsigned int hkBool32;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator DAT_14382a4d0;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

class hkBitField
{
public:
    int get(int index) const { return (m_words.m_data[index >> 5] >> (index & 31)) & 1; }
    void set(int index) { m_words.m_data[index >> 5] |= 1 << (index & 31); }

    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkLocalFrame : public hkReferencedObject
{
};

class hknpCharacterProxy;

struct hknpCharacterProxyProperty
{
    hknpCharacterProxy* m_proxyController;
};

struct hkSimplePropertyValue
{
    hkUint64 m_data;
};

class hknpBody;
class hknpWorld;
class hknpMotionManager;

class hknpBodyManager
{
public:
    // Per-body property storage of one property key: occupancy bits + one value slot per body.
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    // Returns body `id`'s value of property `key`, or null if it has none.
    // src: PC_PDB_2019 0x14063faa0
    template<typename T>
    T* getProperty(hknpBodyId id, hkUint16 key) const
    {
        const PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (buffer && static_cast<unsigned int>(buffer->m_occupancy.m_numBits) > id.value() && buffer->m_occupancy.get(id.value()))
        {
            return &static_cast<T*>(buffer->m_properties)[id.value()];
        }
        return 0;
    }

    // Sets property `key` of body `id`, growing (or creating) the key's buffer as needed.
        template<typename T>
    void setProperty(hknpBodyId id, hkUint16 key, const T& value)
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
        {
            buffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), 0);
            m_propertyMap.insert(key, buffer);
        }
        else if (id.value() >= static_cast<unsigned int>(buffer->m_occupancy.m_numBits))
        {
            PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), buffer);
            PropertyBuffer::destruct(buffer);
            buffer = newBuffer;
            m_propertyMap.insert(key, buffer);
        }
        buffer->m_occupancy.set(id.value());
        static_cast<T*>(buffer->m_properties)[id.value()] = value;
    }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    char m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<int, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<void*, hkContainerHeapAllocator> m_bodyNames;
    hkMap<hkUint16, PropertyBuffer*> m_propertyMap;
};

template float* hknpBodyManager::getProperty<float>(hknpBodyId id, hkUint16 key) const;
}   // namespace f4m_14063faa0

// @f4 0x14063fb00
namespace f4m_14063fb00 {
struct hknpBodyId { unsigned m_value; };
template<class Key> struct hkMapOperations {};
template<class Key, class Value, class Ops> class hkMapBase {
public:
    Value getWithDefault(Key key, Value fallback) const;
};
struct BodyArray { void* data; int size; unsigned capacityAndFlags; };
// src: PC_PDB_2019 0x14063fb00
class hknpBodyManager {
public:
    struct PropertyBuffer {
        unsigned long long elementSize;
        unsigned* words;
        int wordCount;
        int capacity;
        unsigned bitCount;
        void* values;
        bool contains(int bit) const {
            return ((words[static_cast<intptr_t>(bit) >> 5] >> (bit & 31)) & 1) != 0;
        }
    };
    void* world;
    void* motionManager;
    BodyArray bodies;
    bool userOwned;
    hknpBodyId firstFree;
    BodyArray previousAabbs;
    BodyArray names;
    hkMapBase<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short> > propertyMap;

    template<class T> T* getProperty(hknpBodyId bodyId, unsigned short key) const {
        PropertyBuffer* buffer = propertyMap.getWithDefault(key, 0);
        if (buffer && buffer->bitCount > bodyId.m_value && buffer->contains(bodyId.m_value))
            return static_cast<T*>(buffer->values) + bodyId.m_value;
        return 0;
    }
};
template bool* hknpBodyManager::getProperty<bool>(hknpBodyId, unsigned short) const;
}   // namespace f4m_14063fb00

// @f4 0x14063fb60
namespace f4m_14063fb60 {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct BodyId_14063fbd0 {
    unsigned int value;
    BodyId_14063fbd0() {}
};

struct ThreadSafetyCheck_14063fbd0 {
    uint8_t unk00[8];
};

struct BodyManager_14063fbd0 {
    uint8_t unk00[0x680];
};

void FUN_1414b2700(ThreadSafetyCheck_14063fbd0* check) throw();
void FUN_1414b28c0(ThreadSafetyCheck_14063fbd0* check) throw();
void FUN_14063fcb0(BodyManager_14063fbd0* manager, BodyId_14063fbd0 id, unsigned short key, const float& value) throw();

struct World_14063fbd0 {
    uint8_t unk00[0x10];
    BodyManager_14063fbd0 bodyManager;
    ThreadSafetyCheck_14063fbd0 threadSafety;
    void FUN_14063fb60(BodyId_14063fbd0 bodyId, unsigned short key, const float& value);
};

struct WriteGuard_14063fbd0 {
    ThreadSafetyCheck_14063fbd0& check;
    WriteGuard_14063fbd0(ThreadSafetyCheck_14063fbd0& c) : check(c) { FUN_1414b2700(&check); }
    ~WriteGuard_14063fbd0() { FUN_1414b28c0(&check); }
};

void World_14063fbd0::FUN_14063fb60(BodyId_14063fbd0 bodyId, unsigned short key, const float& value)
{
    WriteGuard_14063fbd0 guard(threadSafety);
    FUN_14063fcb0(&bodyManager, bodyId, key, value);
}
}   // namespace f4m_14063fb60

// @f4 0x14063fbd0
namespace f4m_14063fbd0 {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct BodyId_14063fbd0 {
    unsigned int value;
    BodyId_14063fbd0() {}
};

struct ThreadSafetyCheck_14063fbd0 {
    uint8_t unk00[8];
};

struct BodyManager_14063fbd0 {
    uint8_t unk00[0x680];
};

void FUN_1414b2700(ThreadSafetyCheck_14063fbd0* check) throw();
void FUN_1414b28c0(ThreadSafetyCheck_14063fbd0* check) throw();
void FUN_14063fd90(BodyManager_14063fbd0* manager, BodyId_14063fbd0 id, unsigned short key, const float& value) throw();

struct World_14063fbd0 {
    uint8_t unk00[0x10];
    BodyManager_14063fbd0 bodyManager;
    ThreadSafetyCheck_14063fbd0 threadSafety;
    void FUN_14063fbd0(BodyId_14063fbd0 bodyId, unsigned short key, const float& value);
};

struct WriteGuard_14063fbd0 {
    ThreadSafetyCheck_14063fbd0& check;
    WriteGuard_14063fbd0(ThreadSafetyCheck_14063fbd0& c) : check(c) { FUN_1414b2700(&check); }
    ~WriteGuard_14063fbd0() { FUN_1414b28c0(&check); }
};

void World_14063fbd0::FUN_14063fbd0(BodyId_14063fbd0 bodyId, unsigned short key, const float& value)
{
    WriteGuard_14063fbd0 guard(threadSafety);
    FUN_14063fd90(&bodyManager, bodyId, key, value);
}
}   // namespace f4m_14063fbd0

// @f4 0x14063fc40
namespace f4m_14063fc40 {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct BodyId_14063fbd0 {
    unsigned int value;
    BodyId_14063fbd0() {}
};

struct ThreadSafetyCheck_14063fbd0 {
    uint8_t unk00[8];
};

struct BodyManager_14063fbd0 {
    uint8_t unk00[0x680];
};

void FUN_1414b2700(ThreadSafetyCheck_14063fbd0* check) throw();
void FUN_1414b28c0(ThreadSafetyCheck_14063fbd0* check) throw();
void FUN_14063fe70(BodyManager_14063fbd0* manager, BodyId_14063fbd0 id, unsigned short key, const float& value) throw();

struct World_14063fbd0 {
    uint8_t unk00[0x10];
    BodyManager_14063fbd0 bodyManager;
    ThreadSafetyCheck_14063fbd0 threadSafety;
    void FUN_14063fc40(BodyId_14063fbd0 bodyId, unsigned short key, const float& value);
};

struct WriteGuard_14063fbd0 {
    ThreadSafetyCheck_14063fbd0& check;
    WriteGuard_14063fbd0(ThreadSafetyCheck_14063fbd0& c) : check(c) { FUN_1414b2700(&check); }
    ~WriteGuard_14063fbd0() { FUN_1414b28c0(&check); }
};

void World_14063fbd0::FUN_14063fc40(BodyId_14063fbd0 bodyId, unsigned short key, const float& value)
{
    WriteGuard_14063fbd0 guard(threadSafety);
    FUN_14063fe70(&bodyManager, bodyId, key, value);
}
}   // namespace f4m_14063fc40

// @f4 0x14063fcb0
namespace f4m_14063fcb0 {
struct Chunk_14063fcb0
{
    char pad00[8];
    uint32_t* bits;             // 0x08
    char pad10[8];
    uint32_t size;              // 0x18
    uint32_t* values;           // 0x20
};

struct Index_14063fcb0 { int value; };

struct Map_14063fcb0
{
    char pad00[0x1c];
    uint32_t capacityAndFlags;  // 0x1c
    char pad20[0x28];
    char entries[0x14];         // 0x48

    void FUN_14063fcb0(Index_14063fcb0 index, uint16_t key, const uint32_t* value);
};

Chunk_14063fcb0* FUN_1416e6080(void* map, uint16_t key, void* extra) throw();
Chunk_14063fcb0* FUN_1416e36f0(int count, uint32_t capacity, Chunk_14063fcb0* old) throw();
void FUN_1416e3840(Chunk_14063fcb0* old) throw();
void FUN_1416e61a0(void* map, void* table, uint16_t key, Chunk_14063fcb0* chunk) throw();
extern char DAT_14382a4d0;

void Map_14063fcb0::FUN_14063fcb0(Index_14063fcb0 idx, uint16_t key, const uint32_t* value)
{
    Chunk_14063fcb0* chunk = FUN_1416e6080(&entries, key, 0);
    if (!chunk) {
        chunk = FUN_1416e36f0(4, capacityAndFlags & 0x3fffffff, 0);
        FUN_1416e61a0(&entries, &DAT_14382a4d0, key, chunk);
    } else if ((uint32_t)idx.value >= chunk->size) {
        Chunk_14063fcb0* bigger = FUN_1416e36f0(4, capacityAndFlags & 0x3fffffff, chunk);
        FUN_1416e3840(chunk);
        chunk = bigger;
        FUN_1416e61a0(&entries, &DAT_14382a4d0, key, chunk);
    }
    int64_t word = (int64_t)idx.value >> 5;
    uint32_t* bits = chunk->bits;
    uint32_t mask = 1 << (idx.value & 0x1f);
    bits[word] |= mask;
    chunk->values[(uint32_t)idx.value] = *value;
}
}   // namespace f4m_14063fcb0

// @f4 0x14063fd90
namespace f4m_14063fd90 {
class hkMemoryAllocator;

extern hkMemoryAllocator DAT_14382a4d0;

struct hknpBodyId {
    unsigned int m_serialAndIndex;
};

template <typename KEY>
struct hkMapOperations {};

template <typename KEY, typename VAL, typename OPS>
class hkMapBase {
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;

    VAL getWithDefault(KEY key, VAL def) const;
    unsigned int insert(hkMemoryAllocator& alloc, KEY key, VAL val);
};

class hknpBodyManager {
public:
    struct PropertyBuffer {
        unsigned char pad00[0x08];
        unsigned int* m_validBits;
        unsigned char pad10[0x08];
        unsigned int m_capacity;
        unsigned char pad1C[0x04];
        void* m_data;

        static PropertyBuffer* construct(int elementSize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);
    };

    unsigned char pad00[0x1C];
    int m_bodiesCapacityAndFlags;
    unsigned char pad20[0x28];
    hkMapBase<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short>> m_propertyMap;

    template <typename T>
    void setProperty(hknpBodyId bodyId, unsigned short key, const T& value);
};

// src: PC_PDB_2019 0x14063fd90
template <>
void hknpBodyManager::setProperty<float>(hknpBodyId bodyId, unsigned short key, const float& value) {
    PropertyBuffer* buf = m_propertyMap.getWithDefault(key, nullptr);
    if (!buf) {
        buf = PropertyBuffer::construct(sizeof(float), m_bodiesCapacityAndFlags & 0x3fffffff, nullptr);
        m_propertyMap.insert(DAT_14382a4d0, key, buf);
    } else if (bodyId.m_serialAndIndex >= buf->m_capacity) {
        PropertyBuffer* newBuf = PropertyBuffer::construct(sizeof(float), m_bodiesCapacityAndFlags & 0x3fffffff, buf);
        PropertyBuffer::destruct(buf);
        buf = newBuf;
        m_propertyMap.insert(DAT_14382a4d0, key, buf);
    }

    int idx = static_cast<int>(bodyId.m_serialAndIndex);
    buf->m_validBits[idx >> 5] |= (1u << (idx & 31));
    static_cast<float*>(buf->m_data)[bodyId.m_serialAndIndex] = value;
}
}   // namespace f4m_14063fd90

// @f4 0x14063fe70
namespace f4m_14063fe70 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;
typedef unsigned int hkBool32;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator DAT_14382a4d0;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

class hkBitField
{
public:
    int get(int index) const { return (m_words.m_data[index >> 5] >> (index & 31)) & 1; }
    void set(int index) { m_words.m_data[index >> 5] |= 1 << (index & 31); }

    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkLocalFrame : public hkReferencedObject
{
};

class hknpCharacterProxy;

struct hknpCharacterProxyProperty
{
    hknpCharacterProxy* m_proxyController;
};

struct hkSimplePropertyValue
{
    hkUint64 m_data;
};

class hknpBody;
class hknpWorld;
class hknpMotionManager;

class hknpBodyManager
{
public:
    // Per-body property storage of one property key: occupancy bits + one value slot per body.
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        hkBitField m_occupancy;
        void* m_properties;
    };

        // Sets property `key` of body `id`, growing (or creating) the key's buffer as needed.
    // src: PC_PDB_2019 0x14063fe70
    template<typename T>
    void setProperty(hknpBodyId id, hkUint16 key, const T& value)
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
        {
            buffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), 0);
            m_propertyMap.insert(key, buffer);
        }
        else if (id.value() >= static_cast<unsigned int>(buffer->m_occupancy.m_numBits))
        {
            PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), buffer);
            PropertyBuffer::destruct(buffer);
            buffer = newBuffer;
            m_propertyMap.insert(key, buffer);
        }
        buffer->m_occupancy.set(id.value());
        static_cast<T*>(buffer->m_properties)[id.value()] = value;
    }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    char m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<int, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<void*, hkContainerHeapAllocator> m_bodyNames;
    hkMap<hkUint16, PropertyBuffer*> m_propertyMap;
};

template void hknpBodyManager::setProperty<bool>(hknpBodyId id, hkUint16 key, const bool& value);
}   // namespace f4m_14063fe70

// @f4 0x14063ff60
namespace f4m_14063ff60 {
struct Source_14063ff60
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual uint32_t Slot20(uint32_t* a, uint32_t b, uint32_t c, void* d);
};

struct Params_14063ff60
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct Holder_14063ff60
{
    Source_14063ff60* source;   // 0x00
    Params_14063ff60 params;    // 0x08
    uint32_t id;                // 0x20
    char pad[0xfc];
    uint32_t result;            // 0x120
    uint32_t result2;           // 0x124
};

Holder_14063ff60* FUN_14063ff60(Holder_14063ff60* self, Source_14063ff60* source, const Params_14063ff60* params)
{
    self->source = source;
    Params_14063ff60* p = &self->params;
    p->a = params->a;
    p->b = params->b;
    p->c = params->c;
    uint32_t* pid = &self->id;
    *pid = 0xffffffff;
    self->result = self->source->Slot20(pid, 0x40, 0xffffffff, p);
    self->result2 = 0;
    return self;
}
}   // namespace f4m_14063ff60
