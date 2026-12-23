// src/f4staging/f4blk_140060000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x140068530
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_140068530 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hkcdVertex : public hkVector4f {};
class hknpShape;
class hknpShapeKeyMask;

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffffu, hknpBodyIdBaseDiscriminant> hknpBodyId;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

class hknpBody
{
public:
    const hknpBodyId& getId() const { return m_id; }

private:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint8 m_shapeState[0x10];
    hknpBodyId m_id;
};

struct hknpShapeKeyPath
{
    hknpShapeKey getKey() const { return m_key; }

    hknpShapeKey m_key;
    int m_numBits;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<hkReal> m_shapeConvexRadius;
    hkPadSpu<hkBool32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

namespace hknpCollisionQueryType
{
enum Enum { UNDEFINED = 0, CLOSEST_POINTS = 4 };
}

struct hknpCollisionResult
{
    struct BodyInfo
    {
        __forceinline void reset()
        {
            m_bodyId = hknpBodyId::invalid();
            m_shapeKey = ~hknpShapeKey(0);
            m_collisionFilterInfo = 0;
            m_userData = 0;
            m_materialId = hknpMaterialId::invalid();
        }

        __forceinline void set(const hknpShapeQueryInfo& shapeInfo, const hknpQueryFilterData& filterData)
        {
            const hknpBody* body = shapeInfo.m_body;
            const hknpBodyId& bodyId = body ? body->getId() : hknpBodyId::invalid();
            m_bodyId = bodyId;
            m_shapeKey = shapeInfo.m_shapeKeyPath.getKey();
            m_materialId = filterData.m_materialId;
            m_collisionFilterInfo = filterData.m_collisionFilterInfo;
            m_userData = filterData.m_userData;
        }

        hknpBodyId m_bodyId;
        hknpMaterialId m_materialId;
        hknpShapeKey m_shapeKey;
        hkPadSpu<hkUint32> m_collisionFilterInfo;
        hkPadSpu<hkUlong> m_userData;
    };

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<hkReal> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    hkUint32 m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk
{
enum GetClosestPointStatus { LAST_HIT_STATUS = 4 };

struct GetClosestPointInput
{
    hkTransformf m_bToA;
    hkBool32 m_computePenetration;
    hkSimdFloat32 m_maxDistance;
    hkReal m_toleranceScale;
};

struct Cache
{
    hkUint8 m_vertexIds[4];
    hkUint8 m_dimAndStatus;
};

struct GetClosestPointOutput
{
    hkSimdFloat32 m_distance;
    hkVector4f m_normalInA;
    hkVector4f m_pointInA;
};

GetClosestPointStatus getClosestPoint(const hkcdVertex* verticesA, int numVerticesA, const hkcdVertex* verticesB,
                                     int numVerticesB, const GetClosestPointInput& input, Cache* __restrict cache,
                                     GetClosestPointOutput& output);
}

struct hknpConvexShapeUtil
{
    static bool getClosestPointsWithScale(const hkcdVertex* queryVertices, int numQueryVertices,
                                          const hknpQueryFilterData& queryFilterData,
                                          const hknpShapeQueryInfo& queryShapeInfo,
                                          const hkcdVertex* targetVertices, int numTargetVertices,
                                          const hknpQueryFilterData& targetFilterData,
                                          const hknpShapeQueryInfo& targetShapeInfo,
                                          const hkTransformf& queryToTarget,
                                          hknpCollisionQueryCollector* __restrict collector);
};

extern const hkReal DAT_142c4cfe0;

namespace
{
template <class Index>
__forceinline void scaleVertices(hkcdVertex* scaledVertices, const hkcdVertex* vertices,
                                 int numVertices, const hknpShapeQueryInfo& shapeInfo)
{
    for (Index i = 0; i < numVertices; ++i) {
        hkcdVertex& output = scaledVertices[i];
        const hkcdVertex& vertex = vertices[i];
        hkVector4f scaled;
        scaled.setAddMul(shapeInfo.m_shapeScaleOffset, shapeInfo.m_shapeScale, vertex);
        // The fourth component encodes the vertex ID, not a position component.
        output.setXYZ_W(scaled, vertex);
    }
}

__forceinline void closestPointOnTriangle(const hkVector4f& point, const hkcdVertex* triangle,
                                          hkVector4f& closestPoint)
{
    hkVector4f minFraction, maxFraction;
    minFraction.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_0>(), hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>());
    maxFraction.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_1>(), hkVector4f::getConstant<HK_QUADREAL_MAX>());
    hkVector4f edge0, edge1, edge2;
    edge0.setSub(triangle[1], triangle[0]);
    edge1.setSub(triangle[2], triangle[1]);
    edge2.setSub(triangle[0], triangle[2]);
    hkVector4f offset0, offset1, offset2;
    offset0.setSub(point, triangle[0]);
    offset1.setSub(point, triangle[1]);
    offset2.setSub(point, triangle[2]);

    hkVector4f normal, cross0, cross1, cross2;
    normal.setCross(edge0, edge1);
    cross0.setCross(edge0, offset0);
    cross1.setCross(edge1, offset1);
    cross2.setCross(edge2, offset2);

    hkVector4f side;
    hkVector4fUtil::dot3_3vs3(cross0, normal, cross1, normal, cross2, normal, side);
    if (side.greater(minFraction).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        hkSimdFloat32 fraction;
        fraction.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(normal.dot<3>(offset0), normal.lengthSquared<3>());
        closestPoint.setSubMul(point, normal, fraction);
    } else {
        // Project onto each segment, then choose the closest of the three edge points.
        hkVector4f lengthSquared, offsetDot, fractions;
        hkVector4fUtil::dot3_3vs3(edge0, edge0, edge1, edge1, edge2, edge2, lengthSquared);
        hkVector4fUtil::dot3_3vs3(offset0, edge0, offset1, edge1, offset2, edge2, offsetDot);
        fractions.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(offsetDot, lengthSquared);
        fractions.setClamped(fractions, minFraction, maxFraction);
        offset1.subMul(edge1, fractions.getComponent<1>());
        offset2.subMul(edge2, fractions.getComponent<2>());
        offset0.subMul(edge0, fractions.getComponent<0>());
        hkVector4f closest;
        closest = offset0;
        closest.setSelect(closest.lengthSquared<3>().less(offset1.lengthSquared<3>()), closest, offset1);
        closest.setSelect(closest.lengthSquared<3>().less(offset2.lengthSquared<3>()), closest, offset2);
        closestPoint.setSub(point, closest);
    }
}
}

// src: PC_PDB_2019 0x140068530
bool hknpConvexShapeUtil::getClosestPointsWithScale(const hkcdVertex* queryVertices, int numQueryVertices,
                                                   const hknpQueryFilterData& queryFilterData,
                                                   const hknpShapeQueryInfo& queryShapeInfo,
                                                   const hkcdVertex* targetVertices, int numTargetVertices,
                                                   const hknpQueryFilterData& targetFilterData,
                                                   const hknpShapeQueryInfo& targetShapeInfo,
                                                   const hkTransformf& queryToTarget,
                                                   hknpCollisionQueryCollector* __restrict collector)
{
    if (queryShapeInfo.m_shapeIsScaled) {
        hkcdVertex* scaledVertices = hkAllocateStack<hkcdVertex>(numQueryVertices);
        scaleVertices<hkLong>(scaledVertices, queryVertices, numQueryVertices, queryShapeInfo);
        queryVertices = scaledVertices;
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        hkcdVertex* scaledVertices = hkAllocateStack<hkcdVertex>(numTargetVertices);
        scaleVertices<int>(scaledVertices, targetVertices, numTargetVertices, targetShapeInfo);
        targetVertices = scaledVertices;
    }

    hkReal queryRadiusValue, targetRadiusValue;
    targetRadiusValue = targetShapeInfo.m_shapeConvexRadius;
    queryRadiusValue = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 distance = collector->m_earlyOutThreshold;
    hkVector4f position, normal;
    normal.setZero();
    position.setZero();
    const hkSimdFloat32 targetRadius = hkSimdFloat32::fromFloat(targetRadiusValue);
    const hkSimdFloat32 radiusSum = hkSimdFloat32::fromFloat(queryRadiusValue) + targetRadius;
    bool hasHit;

    if (numQueryVertices == 1 && numTargetVertices == 3) {
        hkVector4f point, pointOnTriangle, direction;
        point._setTransformedPos(queryToTarget, queryVertices[0]);
        closestPointOnTriangle(point, targetVertices, pointOnTriangle);
        direction.setSub(point, pointOnTriangle);
        const hkSimdFloat32 separation = direction.normalizeWithLength<3>() - radiusSum;
        if (separation.isLess(distance)) {
            normal = direction;
            distance = separation;
            hasHit = true;
            position.setAddMul(pointOnTriangle, direction, targetRadius);
        } else {
            hasHit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_toleranceScale = DAT_142c4cfe0;
        input.m_maxDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
        input.m_computePenetration = 1;
        hkcdGsk::Cache cache = {{0, 0, 0, 0}, 0x41};
        input.m_bToA = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        const hkcdGsk::GetClosestPointStatus status = hkcdGsk::getClosestPoint(
            targetVertices, numTargetVertices, queryVertices, numQueryVertices, input, &cache, output);
        hkSimdFloat32 separation;
        separation.setSub(output.m_distance, radiusSum);
        if (status <= hkcdGsk::LAST_HIT_STATUS && separation.isLess(distance)) {
            const hkVector4f& normalInA = output.m_normalInA;
            position = output.m_pointInA;
            hasHit = true;
            position.subMul(normalInA, targetRadius);
            distance = separation;
            normal.setNeg<4>(normalInA);
        } else {
            hasHit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        hkDeallocateStack(const_cast<hkcdVertex*>(targetVertices), numTargetVertices);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        hkDeallocateStack(const_cast<hkcdVertex*>(queryVertices), numQueryVertices);
    }

    if (hasHit) {
        hknpCollisionResult hit;
        hit.m_fraction = distance.getReal();
        hit.m_queryType = hknpCollisionQueryType::CLOSEST_POINTS;
        hit.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, position);
        hit.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normal);
        hit.m_queryBodyInfo.set(queryShapeInfo, queryFilterData);
        hit.m_hitBodyInfo.set(targetShapeInfo, targetFilterData);
        collector->addHit(hit);
        return true;
    }
    return false;
}
}   // namespace f4m_140068530
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x140068f20
namespace f4m_140068f20 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * FUN_140068f20();
};

// FUN_140068f20: returns the pointer stored at offset 0x20 of the object.
void * Object20::FUN_140068f20()
{
    return this->unk20;
}
}   // namespace f4m_140068f20

// @f4 0x140068f30
namespace f4m_140068f30 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};


void FUN_140068f30(Object* apArg1)
{
    apArg1->m20->vf6();
}
}   // namespace f4m_140068f30

// @f4 0x140068f40
namespace f4m_140068f40 {
extern unsigned char DAT_143828620[];

void* FUN_140068f40()
{
    return DAT_143828620;
}
}   // namespace f4m_140068f40

// @f4 0x140068f50
namespace f4m_140068f50 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned short m8; // +0x8
};

struct Object2
{
    unsigned short m0; // +0x0
};


Object2* FUN_140068f50(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m8;
    return apArg2;
}
}   // namespace f4m_140068f50

// @f4 0x140068f60
namespace f4m_140068f60 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int FUN_140068f60(Object* apArg1)
{
    return apArg1->mc & 0xc0ffffff;
}
}   // namespace f4m_140068f60

// @f4 0x140068f70
namespace f4m_140068f70 {
struct hknpShapeKeyPath
{
    unsigned int getKey() const;

    unsigned int m_key;
    int m_size;
};

// src: PC_PDB_2019 0x140068f70
unsigned int hknpShapeKeyPath::getKey() const
{
    return m_key;
}
}   // namespace f4m_140068f70

// @f4 0x140068f80
namespace f4m_140068f80 {
// src: PC_PDB_2019 0x140068f80  hknpAllHitsCollector::getNumHits
struct hknpAllHitsCollector
{
    void** vtbl;              // 0x00
    uint8_t pad0[0x18];      // 0x08
    int numHits;              // 0x20
    virtual int getNumHits() const;
};

int hknpAllHitsCollector::getNumHits() const
{
    return numHits;
}
}   // namespace f4m_140068f80

// @f4 0x140068f90
namespace f4m_140068f90 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void FUN_140068f90(Object* apArg1)
{
    apArg1->m20->vf5();
}
}   // namespace f4m_140068f90

// @f4 0x140068fa0
namespace f4m_140068fa0 {
// src: PC_PDB_2019 0x140068fa0
class hknpShape {
public:
    unsigned char getNumShapeKeyBits() const;
};

unsigned char hknpShape::getNumShapeKeyBits() const
{
    return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 0x12);
}
}   // namespace f4m_140068fa0

// @f4 0x140068fb0
namespace f4m_140068fb0 {
// src: PC_PDB_2019 0x140068fb0  hkTransformf::getRotation
struct hkRotationf;

struct hkTransformf
{
    void** vtbl;              // 0x00
    virtual hkRotationf& getRotation();
};

hkRotationf& hkTransformf::getRotation()
{
    return *(hkRotationf*)this;
}
}   // namespace f4m_140068fb0

// @f4 0x140068fc0
namespace f4m_140068fc0 {
// src: PC_PDB_2019 0x140068fc0  hkTransformf::getRotation const
struct hkRotationf;

struct hkTransformf
{
    void** vtbl;              // 0x00
    virtual const hkRotationf& getRotation() const;
};

const hkRotationf& hkTransformf::getRotation() const
{
    return *(const hkRotationf*)this;
}
}   // namespace f4m_140068fc0

// @f4 0x140068fd0
namespace f4m_140068fd0 {
// src: PC_PDB_2019 0x140068fd0
class hkVector4f;
class hknpShapeInstance {
public:
    class hkVector4f const & getScale() const;
};

class hkVector4f const & hknpShapeInstance::getScale() const
{
    return *reinterpret_cast<class hkVector4f const*>(reinterpret_cast<const char*>(this) + 0x40);
}
}   // namespace f4m_140068fd0

// @f4 0x140068fe0
namespace f4m_140068fe0 {
// src: PC_PDB_2019 0x140068fe0
//
// hknpShapeInstance::getScaleMode: one bit of the instance's flag word chooses
// the scale mode, and the mode is the inverse of that bit.

class hknpShape
{
public:
	enum ScaleMode
	{
		kScaleMode_Uniform = 0
	};
};

struct hknpShapeInstance
{
	hknpShape::ScaleMode getScaleMode() const;
};

hknpShape::ScaleMode hknpShapeInstance::getScaleMode() const
{
	unsigned int uiFlags = *(unsigned int*)((char*)this + 0xc);
	return (hknpShape::ScaleMode)((~(uiFlags >> 5)) & 1);
}
}   // namespace f4m_140068fe0

// @f4 0x140068ff0
namespace f4m_140068ff0 {
struct Obj_140068ff0
{
    char pad[80];
    void* f;
    void* FUN_140068ff0();
};

void* Obj_140068ff0::FUN_140068ff0()
{
    return f;
}
}   // namespace f4m_140068ff0
