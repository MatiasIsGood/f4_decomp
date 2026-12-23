// src/f4staging/f4blk_141780000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141782e50
namespace f4m_141782e50 {
struct hknpAabbQuery;
struct hknpCollisionQueryContext;
struct hknpPointQuery;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeQueryInfo;
class hkcdVertex;
class hknpCollisionQueryCollector;
class hknpShapeSignals;
struct hknpCdBody;

namespace hknpShapeType
{
enum Enum : int;
}

namespace hkcdGsk
{
struct Cache;
}

template <typename T>
class hkBlockStream
{
public:
    class Writer;
};

class hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertex) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int count, hkcdVertex* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int face, hkVector4f& plane, int& minAngle) const;
    virtual int getFaceVertices(int face, hkVector4f& plane, hkcdVertex* const vertices) const;
    virtual int getSupportingFace(const hkVector4f& surfacePoint, const hkVector4f& direction,
                                  const hkcdGsk::Cache* cache, bool useB, hkUint32 previousFace,
                                  hkVector4f& plane, int& minAngle) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contacts) const;
    virtual int getSignedDistanceContacts(const hknpCdBody& body, float maxDistance, int vertexOffset,
                                          hkBlockStream<SdfContactPoint>::Writer& writer) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(hkUint32* keys, int capacity, hkUint32 previousKey,
                             const GetShapeKeysConfig& config) const;
    virtual int getLeafShapes(const hkUint32* keys, int numKeys, hknpShapeCollector* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* context, const hknpRayCastQuery& query,
                             const hknpQueryFilterData& targetFilterData, const hknpShapeQueryInfo& targetInfo,
                             hknpCollisionQueryCollector* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* context, const hknpPointQuery& query,
                                const hknpQueryFilterData& targetFilterData, const hknpShapeQueryInfo& targetInfo,
                                hknpCollisionQueryCollector* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryInfo, const hknpQueryFilterData& targetFilterData,
                               const hknpShapeQueryInfo& targetInfo, hkArray<hkUint32>* hits, hkAabb* nmp) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryInfo, const hknpQueryFilterData& targetFilterData,
                               const hknpShapeQueryInfo& targetInfo, hknpCollisionQueryCollector* collector,
                               hkAabb* nmp) const;
};

class hknpQueryAabbNmpUtil
{
public:
    static void resetNmp(hkAabb* nmp);
};

struct hknpQueryAabbTimers
{
    struct Sample
    {
        const char* m_command;
        hkUint32 m_tick;
        hkUint32 m_auxTick;
    };

    struct Counter
    {
        const char* m_command;
        hkUint32 m_ticks;
        hkUint32 m_disabled;
        hkUint32 m_samples;

        inline void start(Sample& sample) const
        {
            if (!m_disabled) {
                sample.m_tick = static_cast<hkUint32>(__rdtsc());
            }
        }

        inline void stop(const Sample& sample)
        {
            if (!m_disabled) {
                const hkUint32 startTick = sample.m_tick;
                const hkUint32 endTick = static_cast<hkUint32>(__rdtsc());
                m_ticks += startTick > endTick ? 0xffffffffu - startTick + endTick : endTick - startTick;
                ++m_samples;
            }
        }
    };

    struct Scope
    {
        Counter* m_counter;
        Sample m_start;

        explicit Scope(Counter* counter) : m_counter(counter) { m_counter->start(m_start); }
        ~Scope() { m_counter->stop(m_start); }
    };

    Counter m_query;
    Counter m_sort;
    hkUint32 m_numHits;
};

namespace hkAlgorithm
{
static __forceinline void explicitStackQuickSort(hkUint32* data, int size)
{
    if (size <= 1) {
        return;
    }

    hkUint32* firstStack[64];
    hkUint32* lastStack[64];
    int top = 0;
    firstStack[0] = data;
    lastStack[0] = data + (size - 1);

    do {
        hkUint32* first = firstStack[top];
        hkUint32* last = lastStack[top];
        for (;;) {
            hkUint32* left = first;
            hkUint32* right = last;
            const hkUint32 pivot = first[(last - first) >> 1];
            do {
                while (*left < pivot) {
                    ++left;
                }
                while (pivot < *right) {
                    --right;
                }
                if (right < left) {
                    break;
                }
                if (right != left) {
                    const hkUint32 key = *right;
                    *right = *left;
                    *left = key;
                }
                --right;
                ++left;
            } while (left <= right);

            if (first < right) {
                if (left < last) {
                    // Defer the larger partition and sort the smaller one first.
                    if (last - left > right - first) {
                        firstStack[top] = left;
                        lastStack[top] = last;
                        ++top;
                        last = right;
                    } else {
                        firstStack[top] = first;
                        lastStack[top] = right;
                        ++top;
                        first = left;
                    }
                    continue;
                }
                last = right;
                continue;
            }
            if (left < last) {
                first = left;
                continue;
            }
            break;
        }
    } while (--top >= 0);
}
}

class hknpConvexCompositeCollisionDetector
{
public:
    static int queryAabbWithNmp(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                                const hknpShapeQueryInfo& queryInfo, const hknpShape& targetShape,
                                const hknpShapeQueryInfo& targetInfo, const hknpQueryFilterData& targetFilterData,
                                hkArray<hkUint32>* hits, hkAabb* __restrict nmp,
                                hknpQueryAabbTimers* __restrict timers);
};

// src: PC_PDB_2019 0x141782e50
int hknpConvexCompositeCollisionDetector::queryAabbWithNmp(
    hknpCollisionQueryContext* context, const hknpAabbQuery& query, const hknpShapeQueryInfo& queryInfo,
    const hknpShape& targetShape, const hknpShapeQueryInfo& targetInfo, const hknpQueryFilterData& targetFilterData,
    hkArray<hkUint32>* hits, hkAabb* __restrict nmp, hknpQueryAabbTimers* __restrict timers)
{
    {
        hknpQueryAabbTimers::Scope queryTimer(&timers->m_query);
        hknpQueryAabbNmpUtil::resetNmp(nmp);
        targetShape.queryAabbImpl(context, query, queryInfo, targetFilterData, targetInfo, hits, nmp);
    }

    const int numHits = hits->getSize();
    timers->m_numHits += numHits;

    {
        hknpQueryAabbTimers::Scope sortTimer(&timers->m_sort);
        hkAlgorithm::explicitStackQuickSort(hits->begin(), numHits);
    }
    return numHits;
}
}   // namespace f4m_141782e50
