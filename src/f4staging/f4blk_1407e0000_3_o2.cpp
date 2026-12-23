// src/f4staging/f4blk_1407e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiRefObject.h"
#include <emmintrin.h>
#include <utility>
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x1407e3040
namespace f4m_1407e3040 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_1407e3040(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1407e3040

// @f4 0x1407e3320
namespace f4m_1407e3320 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_1407e4270(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_1407e3320(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_1407e4270(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_1407e3320(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1407e3320

// @f4 0x1407e33f0
namespace f4m_1407e33f0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_1407e4380(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_1407e33f0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_1407e4380(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_1407e33f0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1407e33f0

// @f4 0x1407e34c0
namespace f4m_1407e34c0 {
// Walks a scene graph depth first and hands every geometry to the visitor until the visitor asks to stop.
// This instance hands the ripple fade value to the material of every water geometry.

class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class BSShaderProperty;
class NiAlphaProperty;

// src: PC_PDB_2019 (BSVisit::BSVisitControl)
namespace BSVisit {
enum BSVisitControl {
    kContinue = 0,
    kStop = 1
};
}

// The root of the scene-graph classes.  src: RTTI (NiObject); virtual function names: modding community
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

// src: RTTI (NiObjectNET)
class NiObjectNET : public NiObject {
public:
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
};

// src: RTTI (NiAVObject)
class NiAVObject : public NiObjectNET {
public:
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    operator T*() const { return object; }
    T* operator->() const { return object; }

    T* object;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
};

// src: PC_PDB_2019 (class name)
template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int index) const { return m_pBase[index]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
};

// src: RTTI (NiNode)
class NiNode : public NiAVObject {
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren.GetAt(index); }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // 120
};

// src: RTTI (BSIntrusiveRefCounted)
struct BSIntrusiveRefCounted {
    uint32_t refCount;  // 08
};

// src: RTTI (BSShaderMaterial)
class BSShaderMaterial : public BSIntrusiveRefCounted {
public:
    virtual ~BSShaderMaterial();

    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

// src: RTTI (BSWaterShaderMaterial)
class BSWaterShaderMaterial : public BSShaderMaterial {
public:
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t unk50;
    float unk54;
};

// src: RTTI (NiProperty)
class NiProperty : public NiObjectNET {
};

// src: RTTI (NiShadeProperty)
class NiShadeProperty : public NiProperty {
};

// src: RTTI (BSShaderProperty)
class BSShaderProperty : public NiShadeProperty {
public:
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    BSShaderMaterial* material;  // 58
};

// src: RTTI (BSGeometry)
class BSGeometry : public NiAVObject {
public:
    uint64_t unk120;
    uint64_t unk128;
    NiPointer<NiAlphaProperty> alphaProperty;  // 130
    NiPointer<BSShaderProperty> shaderProperty;  // 138
};

// src: PC_PDB_2019 (DoFadeWaterRipples)
class DoFadeWaterRipples {
public:
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry)
    {
        BSShaderProperty* shaderProperty = apGeometry->shaderProperty;
        if (shaderProperty) {
            static_cast<BSWaterShaderMaterial*>(shaderProperty->material)->unk54 = fFade;
        }
        return BSVisit::kContinue;
    }

    float fFade;  // 00  src: reasoned name
};

namespace BSVisit {
// src: PC_PDB_2019 0x1407e34c0
template <class T>
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, T& visitor)
{
    BSVisitControl result = kContinue;
    if (apAVObject) {
        BSGeometry* geometry = apAVObject->IsGeometry();
        if (geometry) {
            result = visitor(geometry);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                unsigned int count = node->GetArrayCount();
                for (unsigned int i = 0; i < count && result != kStop; ++i) {
                    result = TraverseScenegraphGeometries(node->GetAt(i), visitor);
                }
            }
        }
    }
    return result;
}

template BSVisitControl TraverseScenegraphGeometries<DoFadeWaterRipples>(NiAVObject* apAVObject,
                                                                         DoFadeWaterRipples& visitor);
}
}   // namespace f4m_1407e34c0

// @f4 0x1407e3580
namespace f4m_1407e3580 {
struct hkVector4_1407e3580
{
    __m128 m_quad;
};

struct hkTransform_1407e3580
{
    hkVector4_1407e3580 m_col0;
    hkVector4_1407e3580 m_col1;
    hkVector4_1407e3580 m_col2;
    hkVector4_1407e3580 m_translation;
};

struct QueryFilterData_1407e3580
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_1407e3580 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_1407e3580 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_1407e3580 m_earlyOutHitFraction;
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

void FUN_1407e1a20(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_1407e3580* queryFilterData, void* targetShape, hkTransform_1407e3580* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void FUN_1407e3580(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_1407e3580* targetFilterData, void* queryInfo, const hkTransform_1407e3580* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_1407e3580 targetToQuery;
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

    FUN_1407e1a20(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_1407e3580

// @f4 0x1407e3700
namespace f4m_1407e3700 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1407e3700(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1407e3700

// @f4 0x1407e3720
namespace f4m_1407e3720 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1407e3720(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1407e3720

// @f4 0x1407e3740
namespace f4m_1407e3740 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1407e3740(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1407e3740

// @f4 0x1407e3760
namespace f4m_1407e3760 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1407e3760(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1407e3760

// @f4 0x1407e3920
namespace f4m_1407e3920 {
extern "C" void *FUN_141b3d6c0(unsigned int bytes);
extern "C" char DAT_142d02ae8;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *FUN_1407e3920(unsigned int buckets_);
};

MapStub *MapStub::FUN_1407e3920(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &DAT_142d02ae8;
    this->size = 0;

    void *table = FUN_141b3d6c0(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace f4m_1407e3920

// @f4 0x1407e3990
namespace f4m_1407e3990 {
class Actor;
class WadingWaterData;
template <int A, int B> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* FUN_141b3d6c0(unsigned int size);
void* FUN_142936d38(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(FUN_141b3d6c0(hashSize * 8));
        FUN_142936d38(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, K, V>
{
public:
    NiTPointerMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTPointerMap@V?$BSPointerHandle@VActor@@V?$BSUntypedPointerHandle@$0BF@$04@@@@PEAVWadingWaterData@@@@6B@)
template <>
NiTPointerMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, WadingWaterData*>::NiTPointerMap(unsigned int hashSize) : NiTMapBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, WadingWaterData*>(hashSize)
{
}
}   // namespace f4m_1407e3990

// @f4 0x1407e3a80
namespace f4m_1407e3a80 {
struct RefBase_1407e3a80 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1407e3a80 { RefBase_1407e3a80* obj; };

struct ScrapArr_1407e3a80 {
    Elem_1407e3a80* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_1407e3a80();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1407e3a80::FUN_1407e3a80() {
    Elem_1407e3a80* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_1407e3a80

// @f4 0x1407e3af0
namespace f4m_1407e3af0 {
struct RefBase_1407e3af0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1407e3af0 { RefBase_1407e3af0* obj; };

struct ScrapArr_1407e3af0 {
    Elem_1407e3af0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_1407e3af0();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1407e3af0::FUN_1407e3af0() {
    Elem_1407e3af0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_1407e3af0

// @f4 0x1407e3b60
namespace f4m_1407e3b60 {
struct RefBase_1407e3b60 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1407e3b60 { RefBase_1407e3b60* obj; };

struct ScrapArr_1407e3b60 {
    Elem_1407e3b60* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_1407e3b60();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1407e3b60::FUN_1407e3b60() {
    Elem_1407e3b60* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_1407e3b60

// @f4 0x1407e3bd0
namespace f4m_1407e3bd0 {
struct RefBase_1407e3bd0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1407e3bd0 { RefBase_1407e3bd0* obj; };

struct ScrapArr_1407e3bd0 {
    Elem_1407e3bd0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_1407e3bd0();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1407e3bd0::FUN_1407e3bd0() {
    Elem_1407e3bd0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_1407e3bd0

// @f4 0x1407e3d50
namespace f4m_1407e3d50 {
uint64_t FUN_1407e5aa0();
uint64_t FUN_141b3d920(uint64_t);

extern unsigned char DAT_142d02ae8[];

uint64_t FUN_1407e3d50(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d02ae8);
    FUN_1407e5aa0();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return FUN_141b3d920(value3);
}
}   // namespace f4m_1407e3d50

// @f4 0x1407e3d80
namespace f4m_1407e3d80 {
// Stand-in for the node and owner (Q5 flagged until include/ has the classes).
struct Node1407e3d80 {
    Node1407e3d80* next;   // +0x00
    void* unk08;           // +0x08
    uint32_t f10;          // +0x10
};

class Owner1407e3d80 {
public:
    Node1407e3d80* head;    // +0x00
    void* f08;              // +0x08
    uint32_t f10;           // +0x10

    void FUN_1407e3d80();
};

extern void FUN_141bb7480(uint32_t*, Node1407e3d80*);

void Owner1407e3d80::FUN_1407e3d80()
{
    Node1407e3d80* node = head;
    while (node) {
        Node1407e3d80* cur = node;
        node = node->next;
        cur->f10 = 0;
        FUN_141bb7480(&f10, cur);
    }
    f10 = 0;
    head = 0;
    f08 = 0;
}
}   // namespace f4m_1407e3d80

// @f4 0x1407e3de0
namespace f4m_1407e3de0 {
// Stand-in for the node and owner (Q5 flagged until include/ has the classes).
struct Node1407e3de0 {
    Node1407e3de0* next;   // +0x00
    void* unk08;           // +0x08
    uint32_t f10;          // +0x10
};

class Owner1407e3de0 {
public:
    Node1407e3de0* head;    // +0x00
    void* f08;              // +0x08
    uint32_t f10;           // +0x10

    void FUN_1407e3de0();
};

extern void FUN_141bb7480(uint32_t*, Node1407e3de0*);

void Owner1407e3de0::FUN_1407e3de0()
{
    Node1407e3de0* node = head;
    while (node) {
        Node1407e3de0* cur = node;
        node = node->next;
        cur->f10 = 0;
        FUN_141bb7480(&f10, cur);
    }
    f10 = 0;
    head = 0;
    f08 = 0;
}
}   // namespace f4m_1407e3de0

// @f4 0x1407e3e40
namespace f4m_1407e3e40 {
// NiTPointerMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData*> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTPointerMap_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_WadingWaterData {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTPointerMap and of its NiTMapBase (src: RTTI)
extern const void* const DAT_142d02b28[];
extern const void* const DAT_142d02ae8[];
// RemoveAll of this map type
void FUN_1407e5aa0(NiTPointerMap_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_WadingWaterData* map);
// NiFree
void FUN_141b3d920(void* memory);

// src: RTTI: destructor of NiTPointerMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData*> (NiTMapBase destructor inlined)
void DestroyNiTPointerMap_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_WadingWaterData(NiTPointerMap_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_WadingWaterData* map)
{
    map->vtable = DAT_142d02b28;
    FUN_1407e5aa0(map);
    map->vtable = DAT_142d02ae8;
    FUN_1407e5aa0(map);
    FUN_141b3d920(map->m_ppkHashTable);
}
}   // namespace f4m_1407e3e40

// @f4 0x1407e3eb0
namespace f4m_1407e3eb0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_1407e3eb0(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (apObject != pOld)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_1407e3eb0

// @f4 0x1407e3ef0
namespace f4m_1407e3ef0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1407e3ef0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1407e3ef0

// @f4 0x1407e3f30
namespace f4m_1407e3f30 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_1407e3f30(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1407e3f30

// @f4 0x1407e3f70
namespace f4m_1407e3f70 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1407e3f70(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1407e3f70

// @f4 0x1407e3fb0
namespace f4m_1407e3fb0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_1407e3fb0(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1407e3fb0

// @f4 0x1407e3ff0
namespace f4m_1407e3ff0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_1407e3ff0(OwnedRef** destination, OwnedRef* other) {
    auto next = other;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1407e3ff0
