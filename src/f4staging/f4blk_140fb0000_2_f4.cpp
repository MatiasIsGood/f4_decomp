// src/f4staging/f4blk_140fb0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x140fb2ee0
namespace f4m_140fb2ee0 {
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02f18; // monitor stream TLS slot
extern const float DAT_1437b2b48; // Havok to game length scale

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

class Actor;
class NiNode;
class BGSBodyPartData;
class Explosion;
class hknpCollisionQueryDispatcherBase;

struct hknpShape
{
    char pad[0x14];
    float m_convexRadius;
};
struct hknpBody
{
    hkTransformf m_transform;
    unsigned m_pad40;
    unsigned m_flags;
    const hknpShape *m_shape;
};
class bhkNPCollisionObject;
class CFilter
{
  public:
    CFilter() : m_filter(0) {}
    CFilter(unsigned aFilter) : m_filter(aFilter) {}
    unsigned GetLayer() const { return m_filter & 0x7f; }
    bool GetNoCollide() const { return (m_filter >> 14) & 1; }
    unsigned m_filter;
};
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    void *m_userData;
};
struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
    const void *m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hknpClosestPointsQuery(const hknpShape *shape, float maxDistance)
        : m_shape(shape), m_maxDistance(maxDistance), m_body(0)
    {
    }
    const hknpShape *m_shape;
    float m_maxDistance;
    const void *m_body;
};
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    unsigned m_key;
    unsigned m_size;
};
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo()
        : m_body(0), m_rootShape(0), m_parentShape(0), m_shapeToWorld(0), m_shapeKeyMask(0),
          m_shapeConvexRadius(0.0f), m_shapeIsScaled(0), m_shapeScaleMode(0)
    {
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
    }
    hknpShapeQueryInfo(const hknpShapeQueryInfo &o, const hkTransformf *toWorld)
        : m_body(o.m_body), m_rootShape(o.m_rootShape), m_parentShape(o.m_parentShape),
          m_shapeKeyPath(o.m_shapeKeyPath), m_shapeToWorld(toWorld), m_shapeKeyMask(o.m_shapeKeyMask),
          m_shapeConvexRadius(o.m_shapeConvexRadius), m_shapeIsScaled(o.m_shapeIsScaled),
          m_shapeScaleMode(o.m_shapeScaleMode), m_shapeScale(o.m_shapeScale), m_shapeScaleOffset(o.m_shapeScaleOffset)
    {
    }
    hkPadSpu<const void *> m_body;
    hkPadSpu<const hknpShape *> m_rootShape;
    hkPadSpu<const hknpShape *> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf *> m_shapeToWorld;
    hkPadSpu<const void *> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
};
struct hknpCollisionResult
{
    struct BodyInfo
    {
        unsigned m_bodyId;
        unsigned short m_shapeMaterialId;
        unsigned m_shapeKey;
        unsigned m_shapeCollisionFilterInfo;
        unsigned __int64 m_shapeUserData;
        void clear()
        {
            m_bodyId = 0x7fffffff;
            m_shapeKey = 0xffffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    unsigned m_hitResult;
    float getFraction() const { return m_fraction; }
};
class hknpCollisionQueryCollector
{
  public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult &hit);
    unsigned m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
  public:
    hknpClosestHitCollector()
    {
        m_hints = 0;
        m_hit.m_queryType = 0;
        m_hit.m_hitResult = 0;
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
        m_hit.m_position.setZero();
        m_hit.m_normal.setZero();
        m_hit.m_fraction = 3.40282e38f;
        m_hit.m_queryBodyInfo.clear();
        m_hit.m_hitBodyInfo.clear();
        m_hasHit = false;
    }
    hknpCollisionResult m_hit;
    bool m_hasHit;
};
struct hknpCollisionQueryContext
{
    hknpCollisionQueryContext();
    __forceinline ~hknpCollisionQueryContext()
    {
        if (m_flag == 0)
        {
            m_a->removeReference();
            m_b->removeReference();
        }
    }
    const hknpCollisionQueryDispatcherBase *m_dispatcher;
    void *m_pad8;
    hkReferencedObject *m_a;
    hkReferencedObject *m_b;
    int m_flag;
};

class hknpBSWorld
{
  public:
    char pad0[0x200];
    const hknpCollisionQueryDispatcherBase *m_collisionQueryDispatcher;
};
struct FilterSource
{
    char pad[0xc];
    unsigned m_info;
};
struct NiAVObject
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode *GetAsNiNode();
};
class bhkNPCollisionObject
{
  public:
    char pad[0x10];
    NiAVObject *m_sceneObject;
};
struct ExplodedLimb
{
    int m_limb;
    void *m_data;
    float m_dist;
};
struct ExplosionTarget;
struct BGSBodyPart
{
    char pad[0x100];
    void *m_data;
};

extern const hknpBody *FUN_141d7f660(const bhkNPCollisionObject *self);
extern int FUN_140d9cab0(Actor *self, NiNode *apNode);
extern BGSBodyPartData *FUN_140d6fdc0(const Actor *self);
extern BGSBodyPart *FUN_14055f600(const BGSBodyPartData *self, int aType);
extern void FUN_1415789e0(const hknpCollisionQueryDispatcherBase *self, hknpCollisionQueryContext *queryContext,
                          const hknpClosestPointsQuery &query, const hknpShapeQueryInfo &queryShapeInfo,
                          const hknpShape *targetShape, const hknpQueryFilterData &targetShapeFilterData,
                          const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget,
                          bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);
extern void FUN_140fb1090(Explosion *self, ExplosionTarget *arTarget, const ExplodedLimb *arLimb);

class Explosion
{
  public:
    char pad[0x53c];
    float m_radius;
};

struct lambda_306420c5eee27fd4f6ba5b54c687ec85
{
    Actor *&pActor;
    const hknpShape *&pShape;
    FilterSource &filter;
    hknpBSWorld *&pWorld;
    const hkTransformf &xform;
    Explosion *pExplosion;
    ExplosionTarget *&pTarget;
    int operator()(bhkNPCollisionObject *apCollisionObject) const;
};

static __forceinline void getClosestPointsWithShapeInfo(hknpCollisionQueryContext *ctx, const hknpClosestPointsQuery &query,
                                const hkTransformf &xform, const hknpShapeQueryInfo &tmpQ,
                                const hknpBody &body, const hknpShape &targetShape,
                                const hknpQueryFilterData &targetFilter, const hknpShapeQueryInfo &tmpT,
                                hknpClosestHitCollector *collector)
{
    Monitor *monitor = static_cast<Monitor *>(TlsGetValue(DAT_145b02f18));
    monitor->timer("TtGetClosestPoints");
    hknpShapeQueryInfo queryInfo(tmpQ, &xform);
    queryInfo.m_shapeConvexRadius = query.m_shape->m_convexRadius;
    hknpShapeQueryInfo targetInfo(tmpT, &body.m_transform);
    targetInfo.m_shapeConvexRadius = targetShape.m_convexRadius;
    hkTransformf queryToTarget;
    queryToTarget._setMulInverseMul(*targetInfo.m_shapeToWorld, *queryInfo.m_shapeToWorld);
    float maxDistance = query.m_maxDistance;
    hkSimdFloat32 maxDist;
    maxDist.setFromFloat(maxDistance);
    collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold, maxDist);
    FUN_1415789e0(ctx->m_dispatcher, ctx, query, queryInfo, &targetShape, targetFilter, targetInfo, queryToTarget,
                  false, collector);
    monitor->timer("Et");
}

static __forceinline void getClosestPoints(hknpCollisionQueryContext *ctx, const hknpClosestPointsQuery &query,
                                const hkTransformf &xform, const hknpBody &body, hknpClosestHitCollector *collector)
{
    const hknpShape *targetShape = body.m_shape;
    Monitor *monitor = static_cast<Monitor *>(TlsGetValue(DAT_145b02f18));
    monitor->timer("TtGetClosestPoints");
    const hknpShape *queryShape = query.m_shape;
    hknpShapeQueryInfo tmpQ;
    tmpQ.m_shapeConvexRadius = queryShape->m_convexRadius;
    hknpQueryFilterData targetFilter;
    hknpShapeQueryInfo tmpT;
    getClosestPointsWithShapeInfo(ctx, query, xform, tmpQ, body, *targetShape, targetFilter, tmpT, collector);
    monitor->timer("Et");
}

// src: PC_PDB_2019 0x140fb2ee0
int lambda_306420c5eee27fd4f6ba5b54c687ec85::operator()(bhkNPCollisionObject *apCollisionObject) const
{
    const hknpBody *body = FUN_141d7f660(apCollisionObject);
    if (body)
    {
        CFilter flags(body->m_flags);
        unsigned type = flags.GetLayer();
        if (type == 8 || type - 0x20 <= 1)
        {
            if (!flags.GetNoCollide())
            {
                NiNode *node = apCollisionObject->m_sceneObject ? apCollisionObject->m_sceneObject->GetAsNiNode() : 0;
                int limb = FUN_140d9cab0(pActor, node);
                BGSBodyPart *part = FUN_14055f600(FUN_140d6fdc0(pActor), limb);
                if (part && part->m_data)
                {
                    hknpClosestHitCollector collector;
                    hknpCollisionQueryContext context;
                    hknpClosestPointsQuery localQuery(pShape, 0.0f);
                    localQuery.m_filterData.m_collisionFilterInfo = filter.m_info;
                    context.m_dispatcher = pWorld->m_collisionQueryDispatcher;
                    getClosestPoints(&context, localQuery, xform, *body, &collector);
                    if (collector.m_hasHit)
                    {
                        ExplodedLimb exploded;
                        Explosion *explosion = pExplosion;
                        exploded.m_limb = limb;
                        exploded.m_data = part->m_data;
                        exploded.m_dist = collector.m_hit.getFraction() * DAT_1437b2b48 + explosion->m_radius;
                        FUN_140fb1090(explosion, pTarget, &exploded);
                    }
                }
            }
        }
    }
    return 0;
}
}   // namespace f4m_140fb2ee0
