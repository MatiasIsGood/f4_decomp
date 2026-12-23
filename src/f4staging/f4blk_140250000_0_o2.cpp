// src/f4staging/f4blk_140250000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x140250000
namespace f4m_140250000 {
// src: reasoned name

extern unsigned char DAT_1436dc630[];

void* FUN_140250000()
{
    return DAT_1436dc630;
}
}   // namespace f4m_140250000

// @f4 0x140250010
namespace f4m_140250010 {
// src: reasoned name

extern unsigned char DAT_1436dc4b0[];

void* FUN_140250010()
{
    return DAT_1436dc4b0;
}
}   // namespace f4m_140250010

// @f4 0x140250020
namespace f4m_140250020 {
// src: reasoned name

extern unsigned char DAT_1436dc3b0[];

void* FUN_140250020()
{
    return DAT_1436dc3b0;
}
}   // namespace f4m_140250020

// @f4 0x140250030
namespace f4m_140250030 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_140250030(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140250030

// @f4 0x140250060
namespace f4m_140250060 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_140250060(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140250060

// @f4 0x140250090
namespace f4m_140250090 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x140250090
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f  m_translation;
};

class hknpShape : public hkReferencedObject
{
};

struct hknpShapeInstance
{
    hkTransformf              m_transform;
    hkVector4f                m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short            m_shapeTag;
    unsigned short            m_destructionTag;
    unsigned char             m_padding[30];
};

template void hkArrayBase<hknpShapeInstance>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_140250090

// @f4 0x140250170
namespace f4m_140250170 {
// FUN_140250170: empties an array of 32-byte entries. Unless bit 31 of the capacity word says
// the storage is not owned, the buffer goes back to a_allocator; the array is then left empty
// and marked as not owning any storage.

class ScrapAllocator
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Deallocate(void* a_block, unsigned int a_bytes);
};

struct Entry32
{
    unsigned char pad00[0x20];
};

struct Entry32Array
{
    Entry32* data;
    unsigned int size;
    int capacity;
};

void FUN_140250170(Entry32Array* a_array, ScrapAllocator* a_allocator)
{
    a_array->size = 0;
    if (a_array->capacity >= 0) {
        a_allocator->Deallocate(a_array->data, (a_array->capacity & 0x3fffffff) * sizeof(Entry32));
    }
    a_array->data = 0;
    a_array->capacity = 0x80000000;
}
}   // namespace f4m_140250170

// @f4 0x1402501d0
namespace f4m_1402501d0 {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

struct hknpBody;
class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId(const hknpMaterialId& other) : m_value(other.m_value) {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf* m_shapeToWorld;
    const void* m_shapeKeyMask;
    float m_shapeConvexRadius;
    hkUint32 m_shapeIsScaled;
    hkUint32 m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    const hknpShape* m_shape;
    float m_maxDistance;
    const hknpBody* m_body;
};

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[1];
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const void* m_shapeTagCodec;
    void* m_queryTriangle;
    void* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);

namespace
{
// src: PC_PDB_2019 0x1402501d0
void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}
}   // namespace f4m_1402501d0

// @f4 0x140250370
namespace f4m_140250370 {
class Shape_140250370
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual unsigned int GetType();
};

struct Key_140250370
{
    uint16_t a;
    uint32_t b;
    uint64_t c;
};

struct Transform_140250370
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint32_t d;
};

struct Info_140250370
{
    Info_140250370(const Key_140250370& k, const Transform_140250370& t, Shape_140250370* s) throw()
    {
        key.a = k.a;
        key.b = k.b;
        key.c = k.c;
        transform.a = t.a;
        transform.b = t.b;
        transform.c = t.c;
        transform.d = t.d;
        shape = s;
    }

    Key_140250370 key;
    Transform_140250370 transform;
    Shape_140250370* shape;
};

class Filter_140250370
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual bool Check(int mode, bool flag, const Info_140250370* a, const Info_140250370* b);
};

struct Body_140250370
{
    Filter_140250370* filter;
    Key_140250370 key;
    uint64_t pad18;
    Shape_140250370* shape;
};

struct Context_140250370
{
    int* typeIndex;
};

typedef bool (*CollideFn_140250370)(Context_140250370* ctx, Body_140250370* a, const Transform_140250370* ta,
    Shape_140250370* shapeB, const Key_140250370* keyB, const Transform_140250370* tb,
    void* p8, bool p9, void* p10, void* p11);

struct Dispatcher_140250370
{
    CollideFn_140250370 fns[1];
};

void FUN_140250370(Dispatcher_140250370* dispatchTable, Context_140250370* ctx, Body_140250370* a,
    const Transform_140250370* ta, Shape_140250370* shapeB, const Key_140250370* keyB,
    const Transform_140250370* tb, void* p8, bool p9, void* p10, void* p11)
{
    if (a->filter)
    {
        Info_140250370 infoA(a->key, *ta, a->shape);
        Info_140250370 infoB(*keyB, *tb, shapeB);
        if (!a->filter->Check(2, !p9, &infoA, &infoB))
            return;
    }
    int typeA = ctx->typeIndex[(int)a->shape->GetType()];
    dispatchTable->fns[ctx->typeIndex[(int)shapeB->GetType()] + typeA * 11](ctx, a, ta, shapeB, keyB, tb, p8, p9, p10, p11);
}
}   // namespace f4m_140250370

// @f4 0x140250520
namespace f4m_140250520 {
// One 0x60-byte record of the array below.  src: reasoned (the record's
// constructor at FUN_1414db1e0 initialises these fields).
struct Element {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

// A growable block of Element records.  src: reasoned (the growth helper
// FUN_1414d7200 reads the same three fields).
struct ElementArray {
    Element* data;
    int32_t size;
    uint32_t capacityFlags;
};

void FUN_1414d7200(void* allocator, ElementArray* array, uint32_t itemSize);
void FUN_1414db1e0(Element* element);

// Appends one default-constructed record and returns it.
Element* FUN_140250520(ElementArray* array, void* allocator)
{
    if (array->size == (int32_t)(array->capacityFlags & 0x3FFFFFFFu))
        FUN_1414d7200(allocator, array, sizeof(Element));

    Element* element = &array->data[array->size];
    if (element)
        FUN_1414db1e0(element);

    return &array->data[array->size++];
}
}   // namespace f4m_140250520

// @f4 0x1402506e0
namespace f4m_1402506e0 {
// Fills a square table of handler pointers: defaults first, then entries enabled by the type mask.
struct HandlerTable {
    void* entry[11][11];
};

extern char DAT_1401f93a0;
extern char DAT_1401f9d40;
extern char DAT_1401f9d60;
extern char DAT_1401f9da0;
extern char DAT_1401f9dc0;
extern char DAT_1401f9d80;
extern char DAT_1401f9de0;
extern char DAT_1401f9e00;
extern char DAT_1401f9e20;
extern char DAT_1401f93b0;
extern char FUN_1401f93e0;
extern char FUN_14022ea90;
extern char FUN_14022ed90;
extern char FUN_14022f090;
extern char FUN_14022ec10;
extern char FUN_14022ef10;
extern char FUN_14022f390;
extern char FUN_1401f9e40;
extern char FUN_14022f210;
extern char FUN_1401fa080;
extern char FUN_14022e910;
extern char FUN_1401fa3c0;
extern char FUN_140231f10;
extern char FUN_1402319f0;
extern char FUN_140230d90;
extern char FUN_140230790;
extern char FUN_140232f90;
extern char FUN_1402329b0;
extern char FUN_140231c80;
extern char FUN_140230a60;
extern char FUN_140232c70;

inline void RegisterEntry(unsigned int mask, HandlerTable* table, int a, int b, void* fn)
{
    int bits = (1 << a) | (1 << b);
    if ((mask & bits) == bits) {
        table->entry[a][b] = fn;
    }
}

void FUN_1402506e0(unsigned int mask, HandlerTable* table)
{
    for (int row = 0; row < 11; ++row) {
        for (int column = 0; column < 11; ++column) {
            RegisterEntry(0xFFFFFFFFu, table, row, column, &DAT_1401f93a0);
        }
        table->entry[row][0] = &DAT_1401f93b0;
        table->entry[0][row] = &DAT_1401f93b0;
    }
    RegisterEntry(mask, table, 1, 1, &FUN_1401f93e0);
    RegisterEntry(mask, table, 1, 2, &DAT_1401f9d40);
    RegisterEntry(mask, table, 2, 1, &FUN_14022ea90);
    RegisterEntry(mask, table, 1, 3, &DAT_1401f9d60);
    RegisterEntry(mask, table, 3, 1, &FUN_14022ed90);
    RegisterEntry(mask, table, 1, 4, &DAT_1401f9da0);
    RegisterEntry(mask, table, 4, 1, &FUN_14022f090);
    RegisterEntry(mask, table, 1, 5, &DAT_1401f9dc0);
    RegisterEntry(mask, table, 5, 1, &FUN_14022ec10);
    RegisterEntry(mask, table, 1, 6, &DAT_1401f9d80);
    RegisterEntry(mask, table, 6, 1, &FUN_14022ef10);
    RegisterEntry(mask, table, 2, 2, &DAT_1401f9de0);
    RegisterEntry(mask, table, 6, 2, &DAT_1401f9e00);
    RegisterEntry(mask, table, 2, 6, &FUN_14022f390);
    RegisterEntry(mask, table, 6, 6, &DAT_1401f9e20);
    RegisterEntry(mask, table, 3, 3, &FUN_1401f9e40);
    RegisterEntry(mask, table, 3, 2, &FUN_1401f9e40);
    RegisterEntry(mask, table, 2, 3, &FUN_14022f210);
    RegisterEntry(mask, table, 3, 6, &FUN_1401f9e40);
    RegisterEntry(mask, table, 6, 3, &FUN_14022f210);
    RegisterEntry(mask, table, 4, 2, &FUN_1401fa080);
    RegisterEntry(mask, table, 2, 4, &FUN_14022e910);
    RegisterEntry(mask, table, 4, 3, &FUN_1401fa080);
    RegisterEntry(mask, table, 3, 4, &FUN_14022e910);
    RegisterEntry(mask, table, 4, 6, &FUN_1401fa080);
    RegisterEntry(mask, table, 6, 4, &FUN_14022e910);
    RegisterEntry(mask, table, 4, 4, &FUN_1401fa3c0);
    RegisterEntry(mask, table, 4, 5, &FUN_1401fa3c0);
    RegisterEntry(mask, table, 5, 2, &FUN_1401fa080);
    RegisterEntry(mask, table, 2, 5, &FUN_14022e910);
    RegisterEntry(mask, table, 5, 3, &FUN_1401fa080);
    RegisterEntry(mask, table, 3, 5, &FUN_14022e910);
    RegisterEntry(mask, table, 5, 4, &FUN_1401fa3c0);
    RegisterEntry(mask, table, 5, 5, &FUN_1401fa3c0);
    RegisterEntry(mask, table, 5, 6, &FUN_1401fa080);
    RegisterEntry(mask, table, 6, 5, &FUN_14022e910);
    for (int index = 0; index < 11; ++index) {
        RegisterEntry(mask, table, 8, index, &FUN_140231f10);
        RegisterEntry(mask, table, index, 8, &FUN_1402319f0);
        RegisterEntry(mask, table, 7, index, &FUN_140230d90);
        RegisterEntry(mask, table, index, 7, &FUN_140230790);
        RegisterEntry(mask, table, 9, index, &FUN_140232f90);
        RegisterEntry(mask, table, index, 9, &FUN_1402329b0);
    }
    RegisterEntry(mask, table, 8, 8, &FUN_140231c80);
    RegisterEntry(mask, table, 7, 7, &FUN_140230a60);
    RegisterEntry(mask, table, 9, 9, &FUN_140232c70);
}
}   // namespace f4m_1402506e0

// @f4 0x140250ab0
namespace f4m_140250ab0 {
extern "C" {
void FUN_1401f93c0();
void FUN_1401f93d0();
void FUN_1401fa430();
void FUN_140230310();
void FUN_14022e2d0();
void FUN_14022fcb0();
void FUN_14022e1e0();
void FUN_1402300f0();
void FUN_14022e280();
void FUN_140230530();
void FUN_14022e320();
void FUN_14022fed0();
void FUN_14022e230();
void FUN_140232700();
void FUN_140232190();
void FUN_1402316e0();
void FUN_140231060();
void FUN_140233880();
void FUN_140233250();
void FUN_140232440();
void FUN_140231360();
void FUN_140233540();
}

typedef void (*DispatchFn_140250ab0)();

struct DispatchTable_140250ab0 {
    DispatchFn_140250ab0 entries[11][11];

    inline void set(int mask, int a, int b, DispatchFn_140250ab0 fn) {
        int req = (1 << a) | (1 << b);
        if ((mask & req) == req) {
            entries[a][b] = fn;
        }
    }

    inline void setSymmetric(int mask, int a, int b, DispatchFn_140250ab0 fnAB, DispatchFn_140250ab0 fnBA) {
        set(mask, a, b, fnAB);
        set(mask, b, a, fnBA);
    }
};

static __forceinline void SetCastBlock_140250ab0(int shapeMask, DispatchTable_140250ab0& table, int col, DispatchFn_140250ab0 fnPair1, DispatchFn_140250ab0 fnCol) {
    int bit = 1 << col;
    if (shapeMask & bit) {
        for (int i = 0; i < 10; ++i) {
            if (i == 1) {
                table.set(shapeMask, col, 1, fnPair1);
            }
            table.set(shapeMask, i, col, fnCol);
        }
    }
}

// Initializes the 11x11 Havok shape-cast dispatch table from the enabled shape type bitmask.
// src: reasoned name
void InitializeCastShapeFunctions_140250ab0(int shapeMask, DispatchTable_140250ab0& table) {
    for (int i = 0; i < 11; ++i) {
        for (int j = 0; j < 11; ++j) {
            table.set(-1, i, j, FUN_1401f93c0);
        }
        table.set(-1, i, 0, FUN_1401f93d0);
        table.set(-1, 0, i, FUN_1401f93d0);
    }
    table.set(shapeMask, 1, 1, FUN_1401fa430);

    SetCastBlock_140250ab0(shapeMask, table, 6, FUN_140230310, FUN_14022e2d0);
    SetCastBlock_140250ab0(shapeMask, table, 2, FUN_14022fcb0, FUN_14022e1e0);
    SetCastBlock_140250ab0(shapeMask, table, 3, FUN_1402300f0, FUN_14022e280);
    SetCastBlock_140250ab0(shapeMask, table, 4, FUN_140230530, FUN_14022e320);
    SetCastBlock_140250ab0(shapeMask, table, 5, FUN_14022fed0, FUN_14022e230);

    for (int i = 0; i < 11; ++i) {
        table.setSymmetric(shapeMask, 8, i, FUN_140232700, FUN_140232190);
        table.setSymmetric(shapeMask, 7, i, FUN_1402316e0, FUN_140231060);
        table.setSymmetric(shapeMask, 9, i, FUN_140233880, FUN_140233250);
    }
    table.set(shapeMask, 8, 8, FUN_140232440);
    table.set(shapeMask, 7, 7, FUN_140231360);
    table.set(shapeMask, 9, 9, FUN_140233540);
}
}   // namespace f4m_140250ab0

// @f4 0x140250dd0
namespace f4m_140250dd0 {
class hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    enum
    {
        kShapeTypeCount = 11  // reasoned name: row length of the table
    };

    template <class FUNC>
    struct DispatchTable
    {
        FUNC aFunctions[kShapeTypeCount][kShapeTypeCount];  // reasoned name; [shape type A][shape type B]
    };
};

typedef void (*ClosestPointsHandler)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*);

void FUN_140231f10(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void FUN_1402319f0(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void FUN_140230d90(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void FUN_140230790(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void FUN_140232f90(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void FUN_1402329b0(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void FUN_140231c80(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void FUN_140230a60(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void FUN_140232c70(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsHandler>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ClosestPointsHandler func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the shape cast dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x140250dd0
void _initializeUnwrapClosestPointsHandlertions(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsHandler>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, FUN_140231f10);
        SetPairFunction(dispatchTable, shapeMask, i, 8, FUN_1402319f0);
        SetPairFunction(dispatchTable, shapeMask, 7, i, FUN_140230d90);
        SetPairFunction(dispatchTable, shapeMask, i, 7, FUN_140230790);
        SetPairFunction(dispatchTable, shapeMask, 9, i, FUN_140232f90);
        SetPairFunction(dispatchTable, shapeMask, i, 9, FUN_1402329b0);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, FUN_140231c80);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, FUN_140230a60);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, FUN_140232c70);
}
}
}   // namespace f4m_140250dd0

// @f4 0x140250f00
namespace f4m_140250f00 {
class hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    enum
    {
        kShapeTypeCount = 11  // reasoned name: row length of the table
    };

    template <class FUNC>
    struct DispatchTable
    {
        FUNC aFunctions[kShapeTypeCount][kShapeTypeCount];  // reasoned name; [shape type A][shape type B]
    };
};

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

void FUN_140232700(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_140232190(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_1402316e0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_140231060(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_140233880(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_140233250(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_140232440(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_140231360(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_140233540(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ShapeCastFunc func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the shape cast dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x140250f00
void _initializeUnwrapShapeCastFunctions(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, FUN_140232700);
        SetPairFunction(dispatchTable, shapeMask, i, 8, FUN_140232190);
        SetPairFunction(dispatchTable, shapeMask, 7, i, FUN_1402316e0);
        SetPairFunction(dispatchTable, shapeMask, i, 7, FUN_140231060);
        SetPairFunction(dispatchTable, shapeMask, 9, i, FUN_140233880);
        SetPairFunction(dispatchTable, shapeMask, i, 9, FUN_140233250);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, FUN_140232440);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, FUN_140231360);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, FUN_140233540);
}
}
}   // namespace f4m_140250f00
