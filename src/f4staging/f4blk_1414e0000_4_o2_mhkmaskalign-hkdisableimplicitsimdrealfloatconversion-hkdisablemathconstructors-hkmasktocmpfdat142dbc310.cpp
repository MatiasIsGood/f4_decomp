// src/f4staging/f4blk_1414e0000_4_o2_mhkmaskalign-hkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors-hkmasktocmpfdat142dbc310.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142dbc310
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414e4cf0
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1414e4cf0 {
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F DAT_142dbc310
#define HKMASKALIGN_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1414e4cf0 (function name)
class hkClass;
struct hkcdRay;
class hknpBody;
class hknpCollisionQueryCollector;
class hknpShape;
class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpHeightFieldShape;
struct hknpCollisionQueryContext;
struct hknpCollisionResult;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hknpShapeQueryInfo;
template <typename TMapValue, typename TMapAllocator> class hkArray;
struct hkContainerHeapAllocator;

class hkcdVertex : public hkVector4f
{
public:
    using hkVector4f::operator=;
};

// src: PDB 1.10.155 (struct, presets)
struct hknpMaterialId : public hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0xffff,
        PRESET_DEFAULT = 0
    };

    hknpMaterialId() {}
    hknpMaterialId(Preset aePreset) : hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155 (struct, presets)
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0x7fffffff,
        PRESET_WORLD = 0
    };

    hknpBodyId() {}
    hknpBodyId(Preset aePreset) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155 (struct, members, the defaults)
struct hknpQueryFilterData
{
    hknpQueryFilterData() {}

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

extern const hkUint32 DAT_142dbe8c0[33];

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_size;

    __forceinline hkUint32 makeKey(hkUint32 subkey, int sizeInBits) const
    {
        return (m_key & DAT_142dbe8c0[m_size]) | (((subkey + 1) << (sizeof(hkUint32) * 8 - (m_size + sizeInBits))) - 1);
    }
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpWorld;
struct hknpBodyIdPair;

// src: PDB 1.10.155 (struct, enum)
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        POINT_QUERY = 3,
        GET_CLOSEST_POINTS = 4,
        QUERY_AABB = 5
    };
};

struct hknpCollisionFilter
{
    // src: PDB 1.10.155 (class, nested struct, members)
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned int m_shapeKey;
        const hknpShape* m_shape;
    };

    static const FilterInput& getQueryShapeInput(bool swapped, const FilterInput& queryInput, const FilterInput& targetInput)
    {
        return swapped ? queryInput : targetInput;
    }
    static const FilterInput& getTargetShapeInput(bool swapped, const FilterInput& queryInput, const FilterInput& targetInput)
    {
        return swapped ? targetInput : queryInput;
    }

    virtual ~hknpCollisionFilter();
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual void unknown008();
    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* bodyIdPairs, int numBodyIdPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char collisionType) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& filterData, const hknpBody& body) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool swapped, const FilterInput& inputA, const FilterInput& inputB) const;

    unsigned char unknown010[8];
};

struct hknpShapeTagCodec
{
    virtual ~hknpShapeTagCodec();
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual void unknown008();
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* rootShape, hknpQueryFilterData* targetFilterData) const;
    virtual void decode(unsigned short materialId, hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* rootShape,
        const hknpShape* parentShape, unsigned int shapeKey, const hknpShape* shape,
        hknpQueryFilterData* targetFilterData) const;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionFilter* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hkcdRayCastResult
{
    hkcdRayCastResult() {}
    hkcdRayCastResult(int value) { m_value = (unsigned int)value; }
    unsigned int isHit() const { return m_value; }
    unsigned int m_value;
};

namespace hkcdRayQueryFlags
{
    enum Enum
    {
        NO_FLAGS = 0,
        DISABLE_BACK_FACING_TRIANGLE_HITS = 1,
        DISABLE_FRONT_FACING_TRIANGLE_HITS = 2,
        ENABLE_INSIDE_HITS = 4,
        ENABLE_EXTRA_TRIANGLE_BEVELPLANES = 8
    };
}

namespace hkcdRayCastTriangle
{
    hkcdRayCastResult safeUsingDynamicTolerance(const hkcdRay& ray, const hkVector4f& vertex0, const hkVector4f& vertex1,
        const hkVector4f& vertex2, hkFlags<hkcdRayQueryFlags::Enum, unsigned int> flags, hkSimdFloat32& hitFraction,
        hkVector4f& hitNormal);
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.h
struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;

    __forceinline void setEndPoints(hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32Parameter fraction);
    __forceinline hkSimdFloat32 getFraction() const { return m_direction.getComponent<3>(); }
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.inl
__forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_MID, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask(hkVector4ComparisonMask::MASK_XYZ)));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.inl
__forceinline void hkcdRay::setEndPoints(hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32Parameter fraction)
{
    hkVector4f direction;
    direction.setSub(end, start);
    hkcdRay_setDirection(direction, fraction, this);
    m_origin = start;
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl
__forceinline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4fParameter rayInvDirection, const hkAabb& aabb,
    hkSimdFloat32* fractionInOut)
{
    hkVector4f dNearTemp;
    dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;
    dFarTemp.setMul(aabb.m_max, rayInvDirection);
    hkVector4f dNear;
    dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;
    dFar.setMax(dNearTemp, dFarTemp);
    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farMin.setMin(farMin, fraction);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl
__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl
__forceinline int hkcdIntersectRayBundleAabb(const hkcdRay& ray, const hkAabb& aabb0, const hkAabb& aabb1,
    const hkAabb& aabb2, const hkAabb& aabb3, const hkSimdFloat32& earlyOutHitFraction)
{
    hkVector4f dNearTemp0, dNearTemp1, dNearTemp2, dNearTemp3;
    hkVector4f dFarTemp0, dFarTemp1, dFarTemp2, dFarTemp3;
    dNearTemp0.setSub(aabb0.m_min, ray.m_origin);
    dFarTemp0.setSub(aabb0.m_max, ray.m_origin);
    dNearTemp1.setSub(aabb1.m_min, ray.m_origin);
    dFarTemp1.setSub(aabb1.m_max, ray.m_origin);
    dNearTemp2.setSub(aabb2.m_min, ray.m_origin);
    dFarTemp2.setSub(aabb2.m_max, ray.m_origin);
    dNearTemp3.setSub(aabb3.m_min, ray.m_origin);
    dFarTemp3.setSub(aabb3.m_max, ray.m_origin);
    dNearTemp0.mul(ray.m_invDirection);
    dFarTemp0.mul(ray.m_invDirection);
    dNearTemp1.mul(ray.m_invDirection);
    dFarTemp1.mul(ray.m_invDirection);
    dNearTemp2.mul(ray.m_invDirection);
    dFarTemp2.mul(ray.m_invDirection);
    dNearTemp3.mul(ray.m_invDirection);
    dFarTemp3.mul(ray.m_invDirection);
    hkVector4f dNear0;
    dNear0.setMin(dNearTemp0, dFarTemp0);
    hkVector4f dFar0;
    dFar0.setMax(dNearTemp0, dFarTemp0);
    hkVector4f dNear1;
    dNear1.setMin(dNearTemp1, dFarTemp1);
    hkVector4f dFar1;
    dFar1.setMax(dNearTemp1, dFarTemp1);
    hkVector4f dNear2;
    dNear2.setMin(dNearTemp2, dFarTemp2);
    hkVector4f dFar2;
    dFar2.setMax(dNearTemp2, dFarTemp2);
    hkVector4f dNear3;
    dNear3.setMin(dNearTemp3, dFarTemp3);
    hkVector4f dFar3;
    dFar3.setMax(dNearTemp3, dFarTemp3);
    _MM_TRANSPOSE4_PS(dNear0.m_quad, dNear1.m_quad, dNear2.m_quad, dNear3.m_quad);
    _MM_TRANSPOSE4_PS(dFar0.m_quad, dFar1.m_quad, dFar2.m_quad, dFar3.m_quad);
    hkVector4f fraction;
    fraction.setAll(earlyOutHitFraction);
    dNear0.setMax(dNear0, dNear1);
    dNear2.setMax(dNear2, hkVector4f::getZero());
    dFar0.setMin(dFar0, dFar1);
    dFar2.setMin(dFar2, fraction);
    dNear0.setMax(dNear0, dNear2);
    dFar0.setMin(dFar0, dFar2);
    hkVector4fComparison nearLtFar = dNear0.lessEqual(dFar0);
    return nearLtFar.getMask();
}

// src: PDB 1.10.155 (struct, members, the defaults)
struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }

    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpRayCastQuery : hknpCollisionQuery
{
    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, unsigned int> m_flags;
    unsigned char unknown054[12];
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void unknown008();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    __forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

    int m_hints;
    unsigned int unknown00c;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155 (struct, members, the defaults)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };

    __forceinline hknpCollisionResult() { clear(); }

    __forceinline void clear()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId::INVALID;
        m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::INVALID;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId::INVALID;
        m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::INVALID;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_hitResult = 0;
    }

    hkVector4 m_position;
    hkVector4 m_normal;
    hkPadSpu<hkReal> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

struct hknpMinMaxQuadTree
{
    unsigned char unknown000[16];
    hkVector4f m_offset;
    float m_multiplier;
    float m_invMultiplier;
    unsigned char unknown028[8];
};

class hknpCompositeShape
{
public:
    virtual ~hknpCompositeShape();
    virtual void unknown008();
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertices, int maxVertices) const;
    virtual void getSupportingVertex(const hkVector4f& point, void* vertex) const;
    virtual void convertVertexIdsToVertices(const unsigned char* vertexIds, int numVertices, void* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceIndex, hkVector4f& plane, int& numVertices) const;
    virtual int getFaceVertices(int faceIndex, hkVector4f& plane, hkcdVertex* vertices) const;
    virtual int getSupportingFace(const hkVector4f& point, const hkVector4f& direction, const void* cache, bool useSimilar,
        unsigned int shapeKey, hkVector4f& faceVertices, int& numVertices) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contacts) const;
    virtual int getSignedDistanceContacts(const void* body, float radius, int maxContacts, void* contacts) const;
    virtual void* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int* shapeKeys, int maxShapeKeys, unsigned int shapeKeyMask, const void* config) const;
    virtual int getLeafShapes(const unsigned int* captureAreaShapeKeys, int numCaptureAreas, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector) const;
    virtual void queryPointImpl(void* queryContext, const void* query, const void* targetShapeFilterData,
        const void* targetShapeInfo, void* collector) const;
    virtual int queryAabbImpl(void* queryContext, const void* query, const void* targetShapeFilterData,
        const void* targetShapeInfo, const void* collectorInfo, hkArray<unsigned int, hkContainerHeapAllocator>* shapeKeys,
        hkAabb* aabb) const;
    virtual void queryAabbImpl(void* queryContext, const void* query, const void* targetShapeFilterData,
        const void* targetShapeInfo, const void* collectorInfo, hknpCollisionQueryCollector* collector,
        hkAabb* aabb) const;
    virtual int selectLevelOfDetail(const void* solverInfo, const void* body, int level) const;
    virtual void buildMassProperties(const void* config, void* properties) const;
    virtual int buildSurfaceGeometry(const void* config, void* geometry) const;
    virtual void checkConsistency() const;

    int m_refCount;
    int unknown00c;
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    unsigned char unknown028[8];
    unsigned char m_edgeWeldingMap[0x28];
    unsigned int m_shapeTagCodecInfo;
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    virtual int getType() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual void getSignedDistances(const void* query, void* contacts) const;
    virtual int getShapeKeys(unsigned int* shapeKeys, int maxShapeKeys, unsigned int shapeKeyMask, const void* config) const;
    virtual int getLeafShapes(const unsigned int* captureAreaShapeKeys, int numCaptureAreas, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector) const;
    virtual int queryAabbImpl(void* queryContext, const void* query, const void* targetShapeFilterData,
        const void* targetShapeInfo, const void* collectorInfo, hkArray<unsigned int, hkContainerHeapAllocator>* shapeKeys,
        hkAabb* aabb) const;
    virtual void queryAabbImpl(void* queryContext, const void* query, const void* targetShapeFilterData,
        const void* targetShapeInfo, const void* collectorInfo, hknpCollisionQueryCollector* collector,
        hkAabb* aabb) const;
    virtual int buildSurfaceGeometry(const void* config, void* geometry) const;
    virtual void getQuadInfoAt(int x, int z, hkVector4f* vertices, unsigned short* materialId, unsigned int* shapeTag) const = 0;
    virtual void getCoarseMinMax(int level, int x, int z, hkVector4f* minY, hkVector4f* maxY) const;

    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    hkVector4f m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
    int m_numBitsX;
    int m_numBitsZ;
    hknpMinMaxQuadTree m_minMaxTree;
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
};

namespace hknpHeightFieldShapeUtils
{
    struct NoCacheT
    {
    };

    template <typename TShape, typename TCache>
    struct QuadCollector
    {
        const TShape* m_obj;
        TCache m_cache;

        __forceinline void collect4Heights(int x, int z, hkVector4f* heightsOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut)
        {
            m_obj->getQuadInfoAt(x, z, heightsOut, shapeTagOut, triangleFlipOut);
        }
    };

    template <typename TShape, typename TCache>
    struct TriangleEvaluator : public QuadCollector<TShape, TCache>
    {
        hkVector4f m_heights;
        unsigned short m_shapeTag;
        unsigned int m_triangleFlip;

        __forceinline void gatherHeightsAndInfo(int x, int z)
        {
            this->collect4Heights(x, z, &m_heights, &m_shapeTag, &m_triangleFlip);
        }
    };

    struct QuadTreeWalkerStackElement
    {
        hkAabb m_aabb;
        int m_level;
        int m_x;
        int m_z;
        float m_minSquaredDist;
    };

    static __forceinline void createRotationMasks(const hkcdRay& ray, int& rotOffsetOut,
        hkVector4fComparison& mask0Out, hkVector4fComparison& mask1Out,
        hkVector4fComparison& mask2Out, hkVector4fComparison& mask3Out)
    {
        const hkVector4ComparisonMask::Mask minMasks[4] = {
            hkVector4ComparisonMask::MASK_NONE,
            hkVector4ComparisonMask::MASK_X,
            hkVector4ComparisonMask::MASK_XZ,
            hkVector4ComparisonMask::MASK_Z
        };
        rotOffsetOut = 0;
        int signs = ray.m_direction.lessZero().getMask();
        switch (signs & 5)
        {
        case 0: rotOffsetOut = 0; break;
        case 1: rotOffsetOut = 1; break;
        case 5: rotOffsetOut = 2; break;
        case 4: rotOffsetOut = 3; break;
        default: break;
        }
        mask0Out.set(minMasks[rotOffsetOut]);
        mask1Out.set(minMasks[(rotOffsetOut + 1) & 3]);
        mask2Out.set(minMasks[(rotOffsetOut - 2) & 3]);
        mask3Out.set(minMasks[(rotOffsetOut - 1) & 3]);
    }

    static __forceinline void descendQuadTreeWithRay(
        QuadTreeWalkerStackElement* stack,
        int* stackSize,
        const hkAabb& aabb,
        const hkVector4f& minY,
        const hkVector4f& maxY,
        int x,
        int z,
        int nextlevel,
        const hkcdRay& ray,
        int rotOffset,
        const hkSimdFloat32& earlyOutHitFraction,
        const hkVector4fComparison& mask0,
        const hkVector4fComparison& mask1,
        const hkVector4fComparison& mask2,
        const hkVector4fComparison& mask3)
    {
        --(*stackSize);
        hkVector4f center;
        aabb.getCenter(center);

        hkAabb aabb0, aabb1, aabb2, aabb3;
        aabb0.m_min.setSelect(mask0, center, aabb.m_min);
        aabb0.m_max.setSelect(mask0, aabb.m_max, center);
        aabb0.m_min.setComponent<1>(minY.getComponent<0>());
        aabb0.m_max.setComponent<1>(maxY.getComponent<0>());

        aabb1.m_min.setSelect(mask1, center, aabb.m_min);
        aabb1.m_max.setSelect(mask1, aabb.m_max, center);
        aabb1.m_min.setComponent<1>(minY.getComponent<1>());
        aabb1.m_max.setComponent<1>(maxY.getComponent<1>());

        aabb2.m_min.setSelect(mask2, center, aabb.m_min);
        aabb2.m_max.setSelect(mask2, aabb.m_max, center);
        aabb2.m_min.setComponent<1>(minY.getComponent<2>());
        aabb2.m_max.setComponent<1>(maxY.getComponent<2>());

        aabb3.m_min.setSelect(mask3, center, aabb.m_min);
        aabb3.m_max.setSelect(mask3, aabb.m_max, center);
        aabb3.m_min.setComponent<1>(minY.getComponent<3>());
        aabb3.m_max.setComponent<1>(maxY.getComponent<3>());

        int hits = hkcdIntersectRayBundleAabb(ray, aabb0, aabb1, aabb2, aabb3, earlyOutHitFraction);

        if (hits & hkVector4ComparisonMask::MASK_Z)
        {
            QuadTreeWalkerStackElement& element = stack[(*stackSize)++];
            element.m_level = nextlevel;
            element.m_x = (((rotOffset - 1) >> 1) & 1) + x * 2;
            element.m_z = (((rotOffset - 2) >> 1) & 1) + z * 2;
            element.m_aabb = aabb2;
        }
        if (hits & hkVector4ComparisonMask::MASK_Y)
        {
            QuadTreeWalkerStackElement& element = stack[(*stackSize)++];
            element.m_level = nextlevel;
            element.m_x = (((rotOffset - 2) >> 1) & 1) + x * 2;
            element.m_z = (((rotOffset + 1) >> 1) & 1) + z * 2;
            element.m_aabb = aabb1;
        }
        else if (hits & hkVector4ComparisonMask::MASK_W)
        {
            QuadTreeWalkerStackElement& element = stack[(*stackSize)++];
            element.m_level = nextlevel;
            element.m_x = ((rotOffset >> 1) & 1) + x * 2;
            element.m_z = (((rotOffset - 1) >> 1) & 1) + z * 2;
            element.m_aabb = aabb3;
        }
        if (hits & hkVector4ComparisonMask::MASK_X)
        {
            QuadTreeWalkerStackElement& element = stack[(*stackSize)++];
            element.m_level = nextlevel;
            element.m_x = (((rotOffset + 1) >> 1) & 1) + x * 2;
            element.m_z = ((rotOffset >> 1) & 1) + z * 2;
            element.m_aabb = aabb0;
        }
    }
}

namespace
{
    enum ENodeEval
    {
        eDiscard = 0,
        eNode = 1,
        eLeaf = 2
    };

    template <int TA, int TB> class QuadTreeWalker
    {
    public:
        __declspec(noalias) QuadTreeWalker(const hknpHeightFieldShape* __restrict shape, const hkVector4f& posA, const hkVector4f& posB); // Q14: models intra-TU non-escaping analysis for same-TU ctor (hknpheightfieldshape.cpp:88)

        __forceinline hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& top()
        {
            return m_stack[m_stackSize - 1];
        }

        __forceinline void calcNextMinMax(int rotOffset, hkVector4f* __restrict minYOut, hkVector4f* __restrict maxYOut)
        {
            const hkAabb& topAabb = top().m_aabb;
            int nextLevel = (m_stack + m_stackSize - 1)->m_level - 1;
            minYOut->setAll(topAabb.m_min.getComponent<1>());
            maxYOut->setAll(topAabb.m_max.getComponent<1>());
            if (nextLevel >= m_hfShape->m_minMaxTreeCoarseness)
            {
                m_hfShape->getCoarseMinMax(nextLevel, (m_stack + m_stackSize - 1)->m_x, (m_stack + m_stackSize - 1)->m_z, minYOut, maxYOut);
                switch (rotOffset)
                {
                case 1:
                    minYOut->setPermutation<hkVectorPermutation::YZWX>(*minYOut);
                    maxYOut->setPermutation<hkVectorPermutation::YZWX>(*maxYOut);
                    break;
                case 2:
                    minYOut->setPermutation<hkVectorPermutation::ZWXY>(*minYOut);
                    maxYOut->setPermutation<hkVectorPermutation::ZWXY>(*maxYOut);
                    break;
                case 3:
                    minYOut->setPermutation<hkVectorPermutation::WXYZ>(*minYOut);
                    maxYOut->setPermutation<hkVectorPermutation::WXYZ>(*maxYOut);
                    break;
                default:
                    break;
                }
            }
        }

        __forceinline ENodeEval evalTop()
        {
            if ((m_stack + m_stackSize - 1)->m_level == 0)
            {
                if ((m_stack + m_stackSize - 1)->m_x < m_hfShape->m_intSizeX && (m_stack + m_stackSize - 1)->m_z < m_hfShape->m_intSizeZ)
                {
                    m_eval.gatherHeightsAndInfo((m_stack + m_stackSize - 1)->m_x, (m_stack + m_stackSize - 1)->m_z);
                    m_cornerLeafHeights = m_eval.m_heights;
                    m_shapeTag = m_eval.m_shapeTag;
                    m_triangleFlip = m_eval.m_triangleFlip;
                    return eLeaf;
                }
                return eDiscard;
            }
            return eNode;
        }

        __forceinline hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement* getNextLeafRay(
            const hkcdRay& ray,
            int rotOffset,
            const hkSimdFloat32& earlyOutHitFraction,
            const hkVector4fComparison& mask0,
            const hkVector4fComparison& mask1,
            const hkVector4fComparison& mask2,
            const hkVector4fComparison& mask3)
        {
            while (m_stackSize > 0)
            {
                ENodeEval res = evalTop();
                if (res == eLeaf)
                {
                    return &m_stack[--m_stackSize];
                }
                if (res == eDiscard)
                {
                    --m_stackSize;
                    continue;
                }
                hkVector4f minY, maxY;
                calcNextMinMax(rotOffset, &minY, &maxY);
                hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement* topElem = m_stack + m_stackSize - 1;
                hknpHeightFieldShapeUtils::descendQuadTreeWithRay(
                    m_stack, &m_stackSize, top().m_aabb, minY, maxY,
                    topElem->m_x, topElem->m_z, topElem->m_level - 1,
                    ray, rotOffset, earlyOutHitFraction,
                    mask0, mask1, mask2, mask3);
            }
            return nullptr;
        }

        hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement m_stack[48];
        int m_stackSize;
        const hknpHeightFieldShape* m_hfShape;
        hkVector4f m_cornerLeafHeights;
        unsigned short m_shapeTag;
        unsigned int m_triangleFlip;
        hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape, hknpHeightFieldShapeUtils::NoCacheT> m_eval;
    };
}

template <typename TElement> struct hkRelArray
{
    unsigned short m_size;
    unsigned short m_offset;
    __forceinline TElement* begin() const { return reinterpret_cast<TElement*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + m_offset); }
};

struct hknpConvexPolytopeShapeFace
{
    unsigned short m_firstIndex;
    unsigned char m_numIndices;
    unsigned char m_minHalfAngle;
};

class hknpTriangleShape
{
public:
    unsigned char unknown000[0x14];
    float m_convexRadius;
    unsigned char unknown018[0x18];
    hkRelArray<hkcdVertex> m_vertices;
    unsigned char unknown034[12];
    hkRelArray<hkVector4f> m_planes;
    hkRelArray<hknpConvexPolytopeShapeFace> m_faces;
    hkRelArray<unsigned char> m_indices;

    __forceinline void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c)
    {
        hkcdVertex* vertices = m_vertices.begin();
        hkVector4f* planes = m_planes.begin();
        hkVector4f normal;
        hkVector4UtilImpl<float>::setNormalOfTriangle(normal, a, b, c);
        hkSimdFloat32 invLength = normal.lengthInverse<3>();
        hkSimdFloat32 d = -normal.dot<3>(a);
        normal.setXYZ_W(normal, d);
        normal.mul(invLength);

        vertices[0] = a;
        vertices[1] = b;
        vertices[2] = c;
        vertices[3] = a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);

        planes[0] = normal;
        planes[1].setNeg<4>(normal);
        planes[2] = normal;
        planes[3] = normal;
    }
};

class hknpBody
{
public:
    unsigned char unknown000[0x60];
    hknpBodyId m_bodyId;
};

namespace hknpHeightFieldShapeUtils
{
    __forceinline hkUint32 shapeKeyFromCoordinates(int bitsPerX, int x, int z, int triIndex)
    {
        return (hkUint32)((z << (bitsPerX + 1)) + triIndex + (x << 1));
    }

    __forceinline void rayTriangleQuadCheckHelper(
        const hkcdRay& ray,
        hkAabb& aabb,
        const hkVector4f& heights,
        const hkVector4fComparison& flipSelect,
        const hkVector4f& floatToIntScale,
        hkFlags<hkcdRayQueryFlags::Enum, unsigned int> flags,
        const hkSimdFloat32& earlyOutFraction,
        hkSimdFloat32* earlyOutHitFractionOut0,
        hkSimdFloat32* earlyOutHitFractionOut1,
        hkVector4f* normalOut0,
        hkcdRayCastResult* hit0,
        hkVector4f* normalOut1,
        hkcdRayCastResult* hit1)
    {
        (void)floatToIntScale;
        hit0->m_value = 0;
        hit1->m_value = 0;
        aabb.m_min.setComponent<1>(heights.horizontalMin<4>());
        aabb.m_max.setComponent<1>(heights.horizontalMax<4>());
        hkSimdFloat32 fraction = earlyOutFraction;
        if (hkcdIntersectRayAabb(ray, aabb, &fraction))
        {
            hkVector4f c0 = aabb.m_min;
            c0.setComponent<1>(heights.getComponent<0>());
            hkVector4f c1 = aabb.m_min;
            c1.setComponent<1>(heights.getComponent<1>());
            c1.setComponent<0>(aabb.m_max.getComponent<0>());
            hkVector4f c3 = aabb.m_max;
            c3.setComponent<1>(heights.getComponent<3>());
            hkVector4f c2 = aabb.m_min;
            c2.setComponent<1>(heights.getComponent<2>());
            c2.setComponent<2>(aabb.m_max.getComponent<2>());
            hkVector4f cFlip;
            cFlip.setSelect(flipSelect, c3, c1);
            *earlyOutHitFractionOut0 = ray.getFraction();
            *earlyOutHitFractionOut1 = ray.getFraction();
            *hit0 = hkcdRayCastTriangle::safeUsingDynamicTolerance(ray, c0, c2, cFlip, flags, *earlyOutHitFractionOut0, *normalOut0);
            cFlip.setSelect(flipSelect, c0, c2);
            *hit1 = hkcdRayCastTriangle::safeUsingDynamicTolerance(ray, c3, c1, cFlip, flags, *earlyOutHitFractionOut1, *normalOut1);
        }
    }

    __forceinline void fillQueryResult(
        hknpCollisionResult* resultOut,
        hknpCollisionQueryType::Enum queryType,
        const hkVector4f& pos,
        const hkVector4f& normal,
        const hknpRayCastQuery& ray,
        const hknpShapeQueryInfo& shapeInfo,
        const hkSimdFloat32& hitFraction,
        unsigned int shapeKey,
        int bitsPerKey,
        const hknpQueryFilterData& shapeFilterData,
        hkcdRayCastResult hitResult)
    {
        (void)bitsPerKey;
        resultOut->m_queryType = queryType;
        resultOut->m_position.setTransformedPos(*shapeInfo.m_shapeToWorld, pos);
        resultOut->m_normal.setRotatedDir(shapeInfo.m_shapeToWorld->getRotation(), normal);
        resultOut->m_fraction = hitFraction.getReal();
        resultOut->m_queryBodyInfo.m_shapeMaterialId = ray.m_filterData.m_materialId;
        resultOut->m_queryBodyInfo.m_shapeCollisionFilterInfo = ray.m_filterData.m_collisionFilterInfo;
        resultOut->m_queryBodyInfo.m_shapeUserData = ray.m_filterData.m_userData;
        resultOut->m_hitBodyInfo.m_bodyId = shapeInfo.m_body ? shapeInfo.m_body->m_bodyId : hknpBodyId(hknpBodyId::INVALID);
        resultOut->m_hitBodyInfo.m_shapeKey = shapeKey;
        resultOut->m_hitBodyInfo.m_shapeMaterialId = shapeFilterData.m_materialId;
        resultOut->m_hitBodyInfo.m_shapeCollisionFilterInfo = shapeFilterData.m_collisionFilterInfo;
        resultOut->m_hitBodyInfo.m_shapeUserData = shapeFilterData.m_userData;
        resultOut->m_hitResult = hitResult.m_value;
    }
}

// src: PC_PDB_2019 0x1414e4cf0
void hknpHeightFieldShape::castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    hknpCollisionQueryCollector* collector) const
{
    const hkVector4f& scale = m_floatToIntScale;
    hkVector4f origin;
    origin.setMul(scale, query.m_ray.m_origin);
    hkVector4f direction;
    direction.setMul(scale, query.m_ray.m_direction);
    hkVector4f to;
    to.setAdd(origin, direction);

    hkcdRay localRay;
    localRay.setEndPoints(origin, to, collector->getEarlyOutThreshold());

    hkVector4f endPos;
    endPos.setAddMul(origin, direction, collector->getEarlyOutThreshold());

    int rotOffset;
    hkVector4fComparison mask0, mask1, mask2, mask3;
    hknpHeightFieldShapeUtils::createRotationMasks(query.m_ray, rotOffset, mask0, mask1, mask2, mask3);

    const bool stopAtFirstHit = (collector->m_hints & 1) != 0;
    hkSimdFloat32 earlyOutHitFraction = collector->getEarlyOutThreshold();

    hkVector4fComparison extractMask[4];
    extractMask[0].set(hkVector4ComparisonMask::MASK_NONE);
    extractMask[1].set(hkVector4ComparisonMask::MASK_X);
    extractMask[2].set(hkVector4ComparisonMask::MASK_Z);
    extractMask[3].set(hkVector4ComparisonMask::MASK_XZ);

    QuadTreeWalker<0, 0> quadTreeWalker(this, origin, endPos);

    while (hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement* leaf =
        quadTreeWalker.getNextLeafRay(localRay, rotOffset, earlyOutHitFraction, mask0, mask1, mask2, mask3))
    {
        hkVector4f vertices[4];
        for (int i = 0; i < 4; i++)
        {
            hkVector4f v;
            v.setSelect(extractMask[i], leaf->m_aabb.m_max, leaf->m_aabb.m_min);
            v.setComponent<1>(quadTreeWalker.m_cornerLeafHeights.getComponent(i));
            v.mul(m_intToFloatScale);
            vertices[i] = v;
        }

        int x = leaf->m_x;
        int z = leaf->m_z;
        int triangleFlip = (int)quadTreeWalker.m_triangleFlip;
        hkVector4fComparison flipSelect;
        flipSelect.set(triangleFlip ? hkVector4ComparisonMask::MASK_XYZW : hkVector4ComparisonMask::MASK_NONE);

        hkcdRayCastResult hit[2];
        hkSimdFloat32 hitFractions[2];
        hkVector4f normals[2];
        hknpHeightFieldShapeUtils::rayTriangleQuadCheckHelper(
            localRay, leaf->m_aabb, quadTreeWalker.m_cornerLeafHeights, flipSelect, m_floatToIntScale,
            query.m_flags, earlyOutHitFraction, &hitFractions[0], &hitFractions[1],
            &normals[0], &hit[0], &normals[1], &hit[1]);

        for (int triIndex = 0; triIndex < 2; triIndex++)
        {
            if (hit[triIndex].isHit())
            {
                hkVector4f normal = normals[triIndex];
                hkSimdFloat32 hitFraction = hitFractions[triIndex];

                unsigned int targetShapeKey = targetShapeInfo.m_shapeKeyPath.makeKey(
                    hknpHeightFieldShapeUtils::shapeKeyFromCoordinates(m_numBitsX, x, z, triIndex),
                    m_numShapeKeyBits);

                hknpQueryFilterData targetChildShapeFilterData = targetShapeFilterData;
                if (queryContext->m_shapeTagCodec)
                {
                    hknpTriangleShape* targetTriangleShape = queryContext->m_targetTriangle;
                    targetTriangleShape->m_convexRadius = m_convexRadius;
                    if (triIndex == 0)
                    {
                        hkVector4f flipVert = triangleFlip ? vertices[3] : vertices[2];
                        targetTriangleShape->_setVertices(vertices[0], flipVert, vertices[1]);
                    }
                    else
                    {
                        hkVector4f flipVert = triangleFlip ? vertices[0] : vertices[1];
                        targetTriangleShape->_setVertices(flipVert, vertices[2], vertices[3]);
                    }
                    queryContext->m_shapeTagCodec->decode(quadTreeWalker.m_shapeTag, hknpCollisionQueryType::RAY_CAST,
                        targetShapeInfo.m_body, targetShapeInfo.m_rootShape, (const hknpShape*)this,
                        targetShapeKey, (const hknpShape*)targetTriangleShape, &targetChildShapeFilterData);

                    if (query.m_filter)
                    {
                        hknpCollisionFilter::FilterInput shapeFilterInputA;
                        shapeFilterInputA.m_filterData = query.m_filterData;
                        shapeFilterInputA.m_body = nullptr;
                        shapeFilterInputA.m_rootShape = nullptr;
                        shapeFilterInputA.m_parentShape = nullptr;
                        shapeFilterInputA.m_shapeKey = 0xffffffff;
                        shapeFilterInputA.m_shape = nullptr;

                        hknpCollisionFilter::FilterInput shapeFilterInputB;
                        shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                        shapeFilterInputB.m_body = targetShapeInfo.m_body;
                        shapeFilterInputB.m_rootShape = targetShapeInfo.m_rootShape;
                        shapeFilterInputB.m_parentShape = (const hknpShape*)this;
                        shapeFilterInputB.m_shapeKey = targetShapeKey;
                        shapeFilterInputB.m_shape = (const hknpShape*)targetTriangleShape;

                        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true,
                            shapeFilterInputA, shapeFilterInputB))
                        {
                            continue;
                        }
                    }
                }

                normal.mul(m_floatToIntScale);
                normal.normalize<3>();
                hkVector4f pos;
                pos.setAddMul(query.m_ray.m_origin, query.m_ray.m_direction, hitFraction);
                hknpCollisionResult output;
                hknpHeightFieldShapeUtils::fillQueryResult(&output, hknpCollisionQueryType::RAY_CAST,
                    pos, normal, query, targetShapeInfo, hitFraction, targetShapeKey, m_numShapeKeyBits,
                    targetChildShapeFilterData, hit[triIndex]);
                collector->addHit(output);
                if (stopAtFirstHit && collector->hasHit())
                {
                    return;
                }
                earlyOutHitFraction = collector->getEarlyOutThreshold();
            }
        }
    }
}
}   // namespace f4m_1414e4cf0
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_MASKTOCMP_F")
