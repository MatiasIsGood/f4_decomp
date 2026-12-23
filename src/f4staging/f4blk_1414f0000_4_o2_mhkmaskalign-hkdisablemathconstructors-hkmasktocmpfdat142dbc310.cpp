// src/f4staging/f4blk_1414f0000_4_o2_mhkmaskalign-hkdisablemathconstructors-hkmasktocmpfdat142dbc310.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142dbc310
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"

// @f4 0x1414f46c0
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1414f46c0 {
#define HK_MASKTOCMP_F DAT_142dbc310
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS

typedef hkUint16 hknpShapeTag;
typedef hkUint32 hknpShapeKey;

extern "C" const hkUint32 DAT_142dbe8c0[];   // high-bit masks of a shape key path, by path size

struct hknpBodyId
{
    hknpBodyId() {}
    explicit hknpBodyId(hkUint32 serialAndIndex) : m_serialAndIndex(serialAndIndex) {}

    static hknpBodyId invalid() { return hknpBodyId(0x7fffffff); }

    hkUint32 m_serialAndIndex;
};

class hknpShape;

class hknpBody
{
public:
    hkTransform m_transform;
    hkAabb16 m_aabb;
    const hknpShape* m_shape;
    hkUint32 m_flags;
    hkUint32 m_unk5c;
    hknpBodyId m_id;
};

class hknpShape
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_unk0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkUint64 m_unk20;
    hkUint64 m_unk28;
    hkUint64 m_unk30;
    hkUint64 m_unk38;
    hkUint64 m_unk40;
    hkUint64 m_unk48;
    hkUint64 m_unk50;
    hkUint64 m_unk58;
};

class hknpHeightFieldShape : public hknpShape
{
public:
    virtual void getQuadInfoAt(int x, int z, hkVector4* heightOut, hknpShapeTag* shapeTagOut, hkBool32* triangleFlipOut) const;
    virtual void getCoarseMinMax(int level, int x, int z, hkVector4* minOut, hkVector4* maxOut) const;

    inline hknpShapeKey shapeKeyFromCoordinates(int x, int z, int triangleIndex) const
    {
        return (z << (m_numBitsX + 1)) + (x << 1) + triangleIndex;
    }

    hkVector4 m_aabbMin;
    hkVector4 m_aabbMax;
    hkVector4 m_floatToIntScale;
    hkVector4 m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
    int m_numBitsX;
    int m_numBitsZ;
    hkUint64 m_minMaxTree[6];
    int m_minMaxTreeCoarseness;
};

struct hknpShapeKeyPath
{
    inline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
    {
        const hk_size_t shift = sizeof(hknpShapeKey) * 8 - (m_size + subKeySize);
        return (((subKey + 1) << shift) - 1) | (m_key & DAT_142dbe8c0[m_size]);
    }

    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
};

struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}

    inline void operator=(const hknpQueryFilterData& other)
    {
        m_materialId = other.m_materialId;
        m_collisionFilterInfo = other.m_collisionFilterInfo;
        m_userData = other.m_userData;
    }

    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

class hknpShapeTagCodec
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void decode(hknpShapeTag shapeTag, int queryType, const hknpBody* body, const hknpShape* rootShape,
        const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape, hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionFilter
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

    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual bool isCollisionEnabled(int queryType, bool targetShapeIsB, const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQueryContext
{
    void* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpAabbQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkAabb m_aabb;
};

class hknpQueryAabbNmpUtil
{
public:
    static unsigned int checkOverlapWithNmp(const hkAabb& a, const hkAabb& b, hkAabb* out);
};

namespace hknpHeightFieldShapeUtils
{
    struct QuadTreeWalkerStackElement
    {
        hkAabb m_aabb;
        int m_level;
        int m_x;
        int m_z;
        hkReal m_minDistSq;
    };

    __forceinline void hselAN(hkVector4f& out, const hkVector4fComparison& c, const hkVector4f& t, const hkVector4f& f)
    {
        __m128 a = _mm_and_ps(c.m_mask, t.m_quad);
        __m128 b = _mm_andnot_ps(c.m_mask, f.m_quad);
        out.m_quad = _mm_or_ps(a, b);
    }

    __forceinline hkBool32 ovl01(hkVector4f amin, hkVector4f amax, hkVector4f bmin, hkVector4f bmax)
    {
        hkVector4Comparison x = hkVector4Comparison::convert(_mm_cmple_ps(amin.m_quad, bmax.m_quad));
        hkVector4Comparison y = hkVector4Comparison::convert(_mm_cmple_ps(bmin.m_quad, amax.m_quad));
        hkVector4Comparison both; both.setAnd(x, y);
        return both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
    }

    template <int N>
    __forceinline void descendQuadTreeWithAabb(QuadTreeWalkerStackElement* stack, int& stackSize, const hkAabb& aabb,
        const hkVector4f& minY, const hkVector4f& maxY, int x, int z, int level, const hkAabb& queryAabb, hkAabb* leafAabb)
    {
        --stackSize;

        hkVector4 mid; mid.setAdd(aabb.m_min, aabb.m_max);
        mid.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());

        hkVector4Comparison quadrant00; quadrant00.set(hkVector4ComparisonMask::MASK_NONE);
        hkVector4Comparison quadrant10; quadrant10.set(hkVector4ComparisonMask::MASK_X);
        hkVector4Comparison quadrant11; quadrant11.set(hkVector4ComparisonMask::MASK_XZ);
        hkVector4Comparison quadrant01; quadrant01.set(hkVector4ComparisonMask::MASK_Z);

        hkAabb child00;
        hselAN(child00.m_min, quadrant00, mid, aabb.m_min);
        child00.m_max.m_quad = _mm_or_ps(_mm_and_ps(quadrant00.m_mask, aabb.m_max.m_quad), _mm_andnot_ps(quadrant00.m_mask, mid.m_quad));
        child00.m_min.setComponent<1>(minY.getComponent<0>());
        child00.m_max.setComponent<1>(maxY.getComponent<0>());

        hkAabb child10;
        hselAN(child10.m_min, quadrant10, mid, aabb.m_min);
        child10.m_max.m_quad = _mm_or_ps(_mm_and_ps(quadrant10.m_mask, aabb.m_max.m_quad), _mm_andnot_ps(quadrant10.m_mask, mid.m_quad));
        child10.m_min.setComponent<1>(minY.getComponent<1>());
        child10.m_max.setComponent<1>(maxY.getComponent<1>());

        hkAabb child11;
        hselAN(child11.m_min, quadrant11, mid, aabb.m_min);
        child11.m_max.m_quad = _mm_or_ps(_mm_and_ps(quadrant11.m_mask, aabb.m_max.m_quad), _mm_andnot_ps(quadrant11.m_mask, mid.m_quad));
        child11.m_min.setComponent<1>(minY.getComponent<2>());
        child11.m_max.setComponent<1>(maxY.getComponent<2>());

        hkAabb child01;
        hselAN(child01.m_min, quadrant01, mid, aabb.m_min);
        child01.m_max.m_quad = _mm_or_ps(_mm_and_ps(quadrant01.m_mask, aabb.m_max.m_quad), _mm_andnot_ps(quadrant01.m_mask, mid.m_quad));
        child01.m_min.setComponent<1>(minY.getComponent<3>());
        child01.m_max.setComponent<1>(maxY.getComponent<3>());

        if (N == 0 ? child00.overlaps(queryAabb) : hknpQueryAabbNmpUtil::checkOverlapWithNmp(queryAabb, child00, leafAabb))
        {
                QuadTreeWalkerStackElement& e = stack[stackSize++];
                e.m_level = level;
                e.m_x = x * 2;
                e.m_z = z * 2;
                e.m_aabb = child00;
            }
        if (N == 0 ? child10.overlaps(queryAabb) : hknpQueryAabbNmpUtil::checkOverlapWithNmp(queryAabb, child10, leafAabb))
        {
                QuadTreeWalkerStackElement& e = stack[stackSize++];
                e.m_level = level;
                e.m_x = x * 2 + 1;
                e.m_z = z * 2;
                e.m_aabb = child10;
            }
        hkVector4Comparison m11a = hkVector4Comparison::convert(_mm_cmple_ps(queryAabb.m_min.m_quad, child11.m_max.m_quad));
        hkVector4Comparison m11b = hkVector4Comparison::convert(_mm_cmple_ps(child11.m_min.m_quad, queryAabb.m_max.m_quad));
        hkVector4Comparison both11; both11.setAnd(m11a, m11b);
        if (N == 0 ? both11.allAreSet<hkVector4ComparisonMask::MASK_XYZ>() : hknpQueryAabbNmpUtil::checkOverlapWithNmp(queryAabb, child11, leafAabb))
        {
                QuadTreeWalkerStackElement& e = stack[stackSize++];
                e.m_level = level;
                e.m_x = x * 2 + 1;
                e.m_z = z * 2 + 1;
                e.m_aabb = child11;
            }
        if (N == 0 ? ovl01(queryAabb.m_min, queryAabb.m_max, child01.m_min, child01.m_max) : hknpQueryAabbNmpUtil::checkOverlapWithNmp(queryAabb, child01, leafAabb))
        {
                QuadTreeWalkerStackElement& e = stack[stackSize++];
                e.m_level = level;
                e.m_x = x * 2;
                e.m_z = z * 2 + 1;
                e.m_aabb = child01;
            }
    }
}

namespace
{
    struct QuadEvaluator
    {
        __forceinline void getQuadInfoAt(int x, int z)
        {
            m_shape->getQuadInfoAt(x, z, &m_quadHeights, &m_quadShapeTag, &m_quadTriangleFlip);
        }

        const hknpHeightFieldShape* m_shape;
        hkVector4 m_quadHeights;
        hknpShapeTag m_quadShapeTag;
        hkBool32 m_quadTriangleFlip;
    };

    template <int A, int B>
    class QuadTreeWalker
    {
    public:
        typedef hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement Element;

        QuadTreeWalker(const hknpHeightFieldShape* __restrict shape, const hkVector4& aabbMin, const hkVector4& aabbMax);   // __restrict as in the debug-info name

        Element& top() { return *(m_stack + m_stackSize - 1); }

        __forceinline void calcNextMinMax(int level, int x, int z, hkVector4& minY, hkVector4& maxY)
        {
            if (level >= m_shape->m_minMaxTreeCoarseness)
            {
                m_shape->getCoarseMinMax(level, x, z, &minY, &maxY);
            }
        }

        // Q14: stand-in walker step (evaluate the leaf on top and pop it)
        __forceinline Element* evalTop()
        {
            m_evaluator.getQuadInfoAt(top().m_x, top().m_z);
            m_quadHeights = m_evaluator.m_quadHeights;
            m_quadShapeTag = m_evaluator.m_quadShapeTag;
            m_quadTriangleFlip = m_evaluator.m_quadTriangleFlip;
            m_stackSize--;
            return &m_stack[m_stackSize];
        }

        // Q14: stand-in for the walker's next-leaf search against a box
        __forceinline Element* getNextLeafAabb(const hkAabb& aabb, hkAabb* __restrict leafAabb)
        {
            while (m_stackSize)
            {
                if (top().m_level == 0)
                {
                    if (top().m_x < m_shape->m_intSizeX && top().m_z < m_shape->m_intSizeZ)
                    {
                        return evalTop();
                    }
                    m_stackSize--;
                    continue;
                }

                hkVector4 maxY; hkVector4 minY;
                minY.setBroadcast<1>((m_stack[m_stackSize - 1].m_aabb.m_min));
                maxY.setBroadcast<1>((m_stack[m_stackSize - 1].m_aabb.m_max));
                calcNextMinMax(top().m_level - 1, top().m_x, top().m_z, minY, maxY);

                hknpHeightFieldShapeUtils::descendQuadTreeWithAabb<0>(m_stack, m_stackSize, m_stack[m_stackSize - 1].m_aabb, minY, maxY, top().m_x, top().m_z, top().m_level - 1, aabb, leafAabb);
            }
            return 0;
        }

        Element m_stack[48];
        int m_stackSize;
        const hknpHeightFieldShape* m_shape;
        hkVector4 m_quadHeights;
        hknpShapeTag m_quadShapeTag;
        hkBool32 m_quadTriangleFlip;
        QuadEvaluator m_evaluator;
    };
}

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hkUint16 m_shapeMaterialId;
        hknpShapeKey m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    // Q14: stand-in constructor; the body ids and the hit's shape key are always set by the caller
    __forceinline hknpCollisionResult() { clear(); }

    __forceinline void clear()
    {
        m_queryType = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_hitResult = 0;
    }

    hkVector4 m_position;
    hkVector4 m_normal;
    hkPadSpu<hkReal> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint32 m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

// Q14: hit report without filter data (no shape tag codec)
__forceinline void addHit(hknpCollisionQueryCollector* collector, const hknpBody* queryBody, const hknpBody* targetBody, hknpShapeKey targetShapeKey)
{
    hknpCollisionResult hit;
    hit.m_queryType = 5;
    hit.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->m_id : hknpBodyId::invalid();
    hit.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId::invalid();
    hit.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    collector->addHit(hit);
}

// Q14: hit report with the decoded filter data
__forceinline void addHit(hknpCollisionQueryCollector* collector, const hknpBody* queryBody, const hknpBody* targetBody, hknpShapeKey targetShapeKey,
    const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData)
{
    hknpCollisionResult hit;
    hit.m_queryType = 5;
    hit.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->m_id : hknpBodyId::invalid();
    hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
    hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
    hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
    hit.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId::invalid();
    hit.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
    hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
    hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
    collector->addHit(hit);
}

template <typename T, int N>
void hknpHeightFieldShape_queryAabb(const hknpCollisionQueryContext& queryContext, const hknpAabbQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hkAabb& intAabb, const hknpHeightFieldShape* targetShape,
    const hknpShapeQueryInfo& targetShapeInfo, const hknpQueryFilterData& targetShapeFilterData, T* collector, hkAabb* nmp);

// src: PC_PDB_2019 0x1414f46c0
template <>
void hknpHeightFieldShape_queryAabb<hknpCollisionQueryCollector, 0>(const hknpCollisionQueryContext& queryContext,
    const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hkAabb& intAabb, const hknpHeightFieldShape* targetShape,
    const hknpShapeQueryInfo& targetShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
    hknpCollisionQueryCollector* collector, hkAabb* nmp)
{
    typedef QuadTreeWalker<0, 0>::Element Element;
    QuadTreeWalker<0, 0> quadTreeWalker(targetShape, intAabb.m_min, intAabb.m_max);

    while (const Element* leaf = quadTreeWalker.getNextLeafAabb(intAabb, 0))
    {
        const hknpShapeKey primitiveKey0 = targetShape->shapeKeyFromCoordinates(leaf->m_x, leaf->m_z, 0);
        const hknpShapeKey targetShapeKey0 = targetShapeInfo.m_shapeKeyPath.makeKey(primitiveKey0, targetShape->m_numShapeKeyBits);
        const hknpShapeKey targetShapeKey1 = targetShapeInfo.m_shapeKeyPath.makeKey(primitiveKey0 + 1, targetShape->m_numShapeKeyBits);

        if (queryContext.m_shapeTagCodec)
        {
            const hknpShapeTagCodec* shapeTagCodec = queryContext.m_shapeTagCodec;
            hknpQueryFilterData targetChildShapeFilterData0 = targetShapeFilterData;
            hknpQueryFilterData targetChildShapeFilterData1 = targetShapeFilterData;
            shapeTagCodec->decode(quadTreeWalker.m_quadShapeTag, 5, targetShapeInfo.m_body, targetShapeInfo.m_rootShape,
                targetShape, targetShapeKey0, nullptr, &targetChildShapeFilterData0);
            shapeTagCodec->decode(quadTreeWalker.m_quadShapeTag, 5, targetShapeInfo.m_body, targetShapeInfo.m_rootShape,
                targetShape, targetShapeKey1, nullptr, &targetChildShapeFilterData1);

            if (query.m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = query.m_filterData;
                shapeFilterInputA.m_body = queryShapeInfo.m_body;
                shapeFilterInputA.m_rootShape = queryShapeInfo.m_rootShape;
                shapeFilterInputA.m_parentShape = queryShapeInfo.m_parentShape;
                shapeFilterInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
                shapeFilterInputA.m_shape = nullptr;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_body = targetShapeInfo.m_body;
                shapeFilterInputB.m_rootShape = targetShapeInfo.m_rootShape;
                shapeFilterInputB.m_parentShape = targetShape;
                shapeFilterInputB.m_shape = nullptr;
                shapeFilterInputB.m_shapeKey = targetShapeKey0;
                shapeFilterInputB.m_filterData = targetChildShapeFilterData0;
                if (!query.m_filter->isCollisionEnabled(5, true, shapeFilterInputA, shapeFilterInputB))
                {
                    continue;
                }

                shapeFilterInputB.m_filterData = targetChildShapeFilterData1;
                shapeFilterInputB.m_shapeKey = targetShapeKey1;
                if (!query.m_filter->isCollisionEnabled(5, true, shapeFilterInputA, shapeFilterInputB))
                {
                    continue;
                }
            }

            addHit(collector, queryShapeInfo.m_body, targetShapeInfo.m_body, targetShapeKey0, query.m_filterData, targetChildShapeFilterData0);
            addHit(collector, queryShapeInfo.m_body, targetShapeInfo.m_body, targetShapeKey1, query.m_filterData, targetChildShapeFilterData1);
        }
        else
        {
            addHit(collector, queryShapeInfo.m_body, targetShapeInfo.m_body, targetShapeKey0);
            addHit(collector, queryShapeInfo.m_body, targetShapeInfo.m_body, targetShapeKey1);
        }
    }
}
}   // namespace f4m_1414f46c0
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
