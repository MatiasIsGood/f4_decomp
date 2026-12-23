// src/f4staging/f4blk_141790000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x14179bb90
namespace f4m_14179bb90 {
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
struct TimerRecord
{
    const char *name;
    unsigned ticks;
};
struct Monitor
{
    void *start;
    char *end;
    void *capacity;
    char *limit;
    void timer(const char *name)
    {
        char *cursor = end;
        char *cap = limit;
        TimerRecord *command = reinterpret_cast<TimerRecord *>(cursor);
        if (cursor < cap)
        {
            command->name = name;
            const unsigned ticks = static_cast<unsigned>(__rdtsc());
            command->ticks = ticks;
            end = reinterpret_cast<char *>(command + 1);
        }
    }
};

class hknpCollisionQueryDispatcherBase;
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase *m_dispatcher;
};
class hknpShape;
class hknpBody;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody *> m_body;
    hkPadSpu<const hknpShape *> m_rootShape;
    hkPadSpu<const hknpShape *> m_parentShape;
    unsigned __int64 m_shapeKeyPath;
    hkPadSpu<const hkTransformf *> m_shapeToWorld;
    hkPadSpu<const void *> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
    hknpShapeQueryInfo(const hknpShapeQueryInfo &other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }
};
struct hknpShapeCastQuery
{
    char filterData[0x20];
    const hknpShape *m_shape;
    hkVector4f m_origin, m_direction;
};
class hknpCollisionQueryCollector
{
  public:
    void *vtable;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
extern void FUN_141578820(const hknpCollisionQueryDispatcherBase *, hknpCollisionQueryContext *,
                          const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *,
                          const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool,
                          hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
class hknpShapeQueryInterface
{
  public:
    static void castShape(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &,
                          const hknpShape &, const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                          hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
};

// src: PC_PDB_2019 0x14179bb90
void hknpShapeQueryInterface::castShape(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query,
                                        const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                                        const hknpQueryFilterData &targetShapeFilterData,
                                        const hknpShapeQueryInfo &targetShapeInfo,
                                        hknpCollisionQueryCollector *collector,
                                        hknpCollisionQueryCollector *startCollector)
{
    Monitor *monitor = static_cast<Monitor *>(TlsGetValue(DAT_145b02f18));
    monitor->timer("TtCastShape");
    hkTransformf queryShapeToWorldFullTransform;
    queryShapeToWorldFullTransform = *queryShapeInfo.m_shapeToWorld;
    queryShapeToWorldFullTransform.getTranslation()._setTransformedPos(*targetShapeInfo.m_shapeToWorld, query.m_origin);
    hknpShapeQueryInfo queryShapeInfoWithFullTransform(queryShapeInfo);
    queryShapeInfoWithFullTransform.m_shapeToWorld = &queryShapeToWorldFullTransform;
    collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold, query.m_direction.getComponent<3>());
    hkTransformf queryToTarget;
    queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);
    FUN_141578820(queryContext->m_dispatcher, queryContext, query, queryShapeInfoWithFullTransform, &targetShape,
                  targetShapeFilterData, targetShapeInfo, queryToTarget, false, collector, startCollector);
    monitor->timer(DAT_142c630d0);
}
}   // namespace f4m_14179bb90

// @f4 0x14179bee0
namespace f4m_14179bee0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14179bee0)

struct hkMemoryAllocator_14179bee0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_14179bee0 {
    uint32_t f;
};

template <typename T>
struct hkArray_14179bee0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14179bee0*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14179bee0<Elem_14179bee0>;
}   // namespace f4m_14179bee0

// @f4 0x14179bf40
namespace f4m_14179bf40 {
// src: PC_PDB_2019 0x140060630 (twin 0x14179bf40)

struct hkMemoryAllocator_14179bf40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_14179bf40 {
    uint32_t f;
};

template <typename T>
struct hkArray_14179bf40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14179bf40*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14179bf40<Elem_14179bf40>;
}   // namespace f4m_14179bf40

// @f4 0x14179bfa0
namespace f4m_14179bfa0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14179bfa0)

struct hkMemoryAllocator_14179bfa0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14179bfa0 {
    uint64_t f;
};

template <typename T>
struct hkArray_14179bfa0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14179bfa0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14179bfa0<Elem_14179bfa0>;
}   // namespace f4m_14179bfa0
