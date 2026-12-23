// src/f4staging/f4blk_140210000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"

// @f4 0x140216f00
namespace f4m_140216f00 {
// Set while this thread already holds the physics world's lock.
extern __declspec(thread) bool DAT_146a8d539;

// Scale from game units to Havok units.
extern "C" const float DAT_1458df638;
// Radius of the query triangle.
extern "C" const float DAT_142c4b198;
// Collision filter info used by the ground query.
extern "C" const unsigned int DAT_142e3ec9c;

class TESObjectREFR;
class hknpBody;
class hknpShape;

// src: PC_PDB_2019 (hknpBSWorld)
class hknpBSWorld
{
public:
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead
};

// src: PC_PDB_2019 (bhkWorld)
class bhkWorld
{
public:
    void* pVTable;
    char cPad08[0x58];
    hknpBSWorld* spWorldNP;
};

// src: PC_PDB_2019 (hknpTriangleShape)
class hknpTriangleShape : public hkReferencedObject
{
public:
    static hknpTriangleShape* createEmptyTriangleShape(float radius);
    void setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c);
};

// src: PC_PDB_2019 (hknpCollisionFilter)
class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type
    {
        TYPE_UNKNOWN,
        TYPE_CONSTRAINT,
        TYPE_GROUP,
        TYPE_PAIR,
        TYPE_USER
    };

    hknpCollisionFilter(Type aType) : m_type(static_cast<unsigned char>(aType)) {}
    virtual ~hknpCollisionFilter() {}

    unsigned char m_type;
};

// src: PC_PDB_2019 (CFilter)
struct CFilter
{
    unsigned int uiFilter;
};

// src: PC_PDB_2019 (hknpBSCustomCollisionFilter)
class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    hknpBSCustomCollisionFilter(unsigned __int64 aCollideAgainstLayers, unsigned int auiFilter)
        : hknpCollisionFilter(TYPE_USER), CollideAgainstLayers(aCollideAgainstLayers), IgnoreNoCollisionFlag(false)
    {
        CustomFilter.uiFilter = auiFilter;
    }
    virtual ~hknpBSCustomCollisionFilter() {}

    unsigned __int64 CollideAgainstLayers;
    CFilter CustomFilter;
    bool IgnoreNoCollisionFlag;
};

// src: PC_PDB_2019 (hknpQueryFilterData)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xFFFF), m_collisionFilterInfo(0), m_userData(0) {}

    unsigned short m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

// src: PC_PDB_2019 (hknpCollisionQuery)
struct hknpCollisionQuery
{
    hknpCollisionQuery() : m_filter(0), m_levelOfDetail(0) {}

    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

// src: PC_PDB_2019 (hknpClosestPointsQuery)
struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hknpClosestPointsQuery(const hknpShape* apShape, float afMaxDistance) : m_shape(apShape), m_maxDistance(afMaxDistance), m_body(0) {}

    const hknpShape* m_shape;
    float m_maxDistance;
    const hknpBody* m_body;
};

// src: PC_PDB_2019 (hknpCollisionQueryCollector)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual ~hknpCollisionQueryCollector() {}

    int m_hints;
    __m128 m_earlyOutThreshold;
};

// src: PC_PDB_2019 (hknpCollisionResult)
struct hknpCollisionResult
{
    hkVector4f m_position;
    hkVector4f m_normal;
    char cRest[0x40];
};

// src: PC_PDB_2019 (hknpClosestHitCollector)
class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    virtual ~hknpClosestHitCollector() {}
    bool hasHit() const { return m_hasHit != 0; }

    hknpCollisionResult m_hit;
    char m_hasHit;
};

// src: PC_PDB_2019 (hknpAnyHitCollector)
class hknpAnyHitCollector : public hknpClosestHitCollector
{
public:
    virtual ~hknpAnyHitCollector() {}
};

// src: PC_PDB_2019 (hknpWorld)
class hknpWorld
{
public:
    void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& queryShapeTransform, hknpCollisionQueryCollector* collector) const;
};

namespace Workshop
{
// src: PC_PDB_2019 (Workshop::GroundIntersectCollector)
class GroundIntersectCollector : public hknpAnyHitCollector
{
public:
    GroundIntersectCollector(const hknpBSWorld& arPhysicsWorld, const TESObjectREFR* apIgnore);
    virtual ~GroundIntersectCollector() {}

    const hknpBSWorld* pPhysicsWorld;
    const TESObjectREFR* pIgnore;
};
} // namespace Workshop

// Holds a read lock on a physics world unless this thread already holds its lock.
struct bhkWorldReadLock
{
    enum Mode
    {
        kRead,
        kWrite,
        kNone
    };

    bhkWorldReadLock(bhkWorld* apWorld) : eMode(kRead)
    {
        if (!DAT_146a8d539) {
            pWorld = apWorld ? apWorld->spWorldNP : 0;
            if (pWorld)
                pWorld->FUN_141d6d8d0();
        } else {
            pWorld = 0;
            eMode = kNone;
        }
    }
    ~bhkWorldReadLock()
    {
        if (pWorld) {
            if (eMode == kRead)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    Mode eMode;
};

// Tests a triangle against the ground for workshop placement (a lambda in Workshop.cpp).
struct GroundTriangleTest
{
    bool FUN_140216f00(const NiPoint3& arPoint0, const NiPoint3& arPoint1, const NiPoint3& arPoint2) const;

    hknpBSWorld*& pPhysicsWorld;
    const TESObjectREFR*& pIgnore;
    bhkWorld*& pWorld;
    const hkTransformf& kTransform;
};

// src: PC_PDB_2019 0x140216f00 (lambda in Workshop.cpp)
bool GroundTriangleTest::FUN_140216f00(const NiPoint3& arPoint0, const NiPoint3& arPoint1, const NiPoint3& arPoint2) const
{
    hkVector4f triPoint1HK;
    triPoint1HK.m_quad.m128_f32[0] = arPoint0.x * DAT_1458df638;
    triPoint1HK.m_quad.m128_f32[1] = arPoint0.y * DAT_1458df638;
    triPoint1HK.m_quad.m128_f32[2] = arPoint0.z * DAT_1458df638;
    triPoint1HK.m_quad.m128_f32[3] = 0.0f;
    hkVector4f triPoint2HK;
    triPoint2HK.m_quad.m128_f32[0] = arPoint1.x * DAT_1458df638;
    triPoint2HK.m_quad.m128_f32[1] = arPoint1.y * DAT_1458df638;
    triPoint2HK.m_quad.m128_f32[2] = arPoint1.z * DAT_1458df638;
    triPoint2HK.m_quad.m128_f32[3] = 0.0f;
    hkVector4f triPoint3HK;
    triPoint3HK.m_quad.m128_f32[0] = arPoint2.x * DAT_1458df638;
    triPoint3HK.m_quad.m128_f32[1] = arPoint2.y * DAT_1458df638;
    triPoint3HK.m_quad.m128_f32[2] = arPoint2.z * DAT_1458df638;
    triPoint3HK.m_quad.m128_f32[3] = 0.0f;

    hkRefPtr<hknpTriangleShape> spTriangle = hkRefNew<hknpTriangleShape>(hknpTriangleShape::createEmptyTriangleShape(DAT_142c4b198));
    spTriangle->setVertices(triPoint1HK, triPoint2HK, triPoint3HK);

    Workshop::GroundIntersectCollector intersectCollector(*pPhysicsWorld, pIgnore);
    hknpClosestPointsQuery intersectQuery(reinterpret_cast<const hknpShape*>(spTriangle.val()), 0.0f);
    hknpBSCustomCollisionFilter customFilter(0x20022116, 0x60000);
    intersectQuery.m_filterData.m_collisionFilterInfo = DAT_142e3ec9c;
    intersectQuery.m_filter = &customFilter;
    {
        bhkWorldReadLock kLock(pWorld);
        reinterpret_cast<const hknpWorld*>(pPhysicsWorld)->getClosestPoints(intersectQuery, kTransform, &intersectCollector);
    }
    return intersectCollector.hasHit();
}
}   // namespace f4m_140216f00
