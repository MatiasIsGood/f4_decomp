// src/f4staging/f4blk_1414f0000_c_o2_mhkmaskalign-hkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors-hkmasktocmpfdat142dbc310.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142dbc310
#include "f4_common.h"
#include <hkPlanarPrelude.h>
#include <hkcdRay.h>

// @f4 0x1414fc900
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1414fc900 {
// src: PC_PDB_2019 0x1414fc900
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F DAT_142dbc310
#define HKMASKALIGN_SPECIAL_MEMBERS

namespace hkAabbUtil
{
    void calcAabb(const hkTransformf& BtoA, const hkAabb& aabb, hkAabb& aabbOut);
}

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    hkUint64 m_pad;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint8 m_edgeWeldingMap[40];
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_padComp;
};

struct hknpMinMaxQuadTree
{
    hkArray<hkUint8> m_coarseTreeData;
    hkVector4f m_offset;
    hkReal m_multiplier;
    hkReal m_invMultiplier;
    hkUint32 m_pad[2];
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    virtual void vslot02() const = 0;
    virtual void vslot03() const = 0;
    virtual void vslot04() const = 0;
    virtual void vslot05() const = 0;
    virtual void vslot06() const = 0;
    virtual void vslot07() const = 0;
    virtual void vslot08() const = 0;
    virtual void vslot09() const = 0;
    virtual void vslot10() const = 0;
    virtual void vslot11() const = 0;
    virtual void vslot12() const = 0;
    virtual void vslot13() const = 0;
    virtual void vslot14() const = 0;
    virtual void vslot15() const = 0;
    virtual void vslot16() const = 0;
    virtual void vslot17() const = 0;
    virtual void vslot18() const = 0;
    virtual void vslot19() const = 0;
    virtual void vslot20() const = 0;
    virtual void vslot21() const = 0;
    virtual void vslot22() const = 0;
    virtual void vslot23() const = 0;
    virtual void vslot24() const = 0;
    virtual void vslot25() const = 0;
    virtual void vslot26() const = 0;
    virtual void vslot27() const = 0;
    virtual void getQuadHeightsAndInfo(int x, int z, hkVector4f* heightsOut, hkUint16* flipOut, hkUint32* shapeTagOut) const = 0;
    virtual void getCoarseMinMax(int level, int x, int z, hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut) const;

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
    struct QuadTreeWalkerStackElement
    {
        hkAabb m_aabb;
        int m_level;
        int m_x;
        int m_z;
        hkReal m_minSquaredDist;
    };

    struct NoCacheT {};

    template <typename ShapeType, typename CacheType>
    struct QuadCollector
    {
        const ShapeType* m_shape;
        hkUint64 m_pad;
        hkVector4f m_heights;
        hkUint16 m_info;
        hkUint32 m_shapeTag;

        __forceinline void collect4Heights(int x, int z)
        {
            m_shape->getQuadHeightsAndInfo(x, z, &m_heights, &m_info, &m_shapeTag);
        }
    };

    template <typename ShapeType, typename CacheType>
    struct TriangleEvaluator
    {
        hkVector4f m_heights;
        hkUint16 m_info;
        hkUint32 m_shapeTag;
        QuadCollector<ShapeType, CacheType> m_collector;

        __forceinline void gatherHeightsAndInfo(int x, int z)
        {
            m_collector.collect4Heights(x, z);
            m_heights = m_collector.m_heights;
            m_info = m_collector.m_info;
            m_shapeTag = m_collector.m_shapeTag;
        }
    };

    static __forceinline hkVector4fComparison compareKeys(hkVector4f a, hkVector4f b)
    {
        return a.getComponent<0>().less(b.getComponent<0>());
    }

    static __forceinline void sortPairDesc(hkVector4f& a, hkVector4f& b)
    {
        const hkVector4f va = a;
        const hkVector4f vb = b;
        const hkVector4fComparison cmp = compareKeys(va, vb);
        a.setSelect(cmp, vb, va);
        b.setSelect(cmp, va, vb);
    }

    static __forceinline void descendQuadTreeWithExtendedRay(
        QuadTreeWalkerStackElement* stack,
        int& stackSize,
        const hkAabb& aabb,
        const hkVector4f& minY,
        const hkVector4f& maxY,
        int x,
        int z,
        int nextLevel,
        const hkcdRay& ray,
        const hkVector4f& rayHalfExtent,
        const hkSimdFloat32& earlyOutHitFraction,
        const hkVector4f& intToFloatScale,
        const hkTransformf& heightfieldToWorld)
    {
        --stackSize;
        hkVector4fComparison masks[4];
        masks[0].set(hkVector4ComparisonMask::MASK_NONE);
        masks[1].set(hkVector4ComparisonMask::MASK_X);
        masks[2].set(hkVector4ComparisonMask::MASK_XZ);
        masks[3].set(hkVector4ComparisonMask::MASK_Z);

        hkVector4f center;
        aabb.getCenter(center);

        hkAabb childAabbs[4];
        hkVector4f sortKeys[4];

        for (int i = 0; i < 4; ++i)
        {
            childAabbs[i].m_min.setSelect(masks[i], center, aabb.m_min);
            childAabbs[i].m_max.setSelect(masks[i], aabb.m_max, center);
            childAabbs[i].m_min.setComponent<1>(minY.getComponent(i));
            childAabbs[i].m_max.setComponent<1>(maxY.getComponent(i));

            hkAabb scaledAabb;
            scaledAabb.m_min.setMul(intToFloatScale, childAabbs[i].m_min);
            scaledAabb.m_max.setMul(intToFloatScale, childAabbs[i].m_max);

            hkAabb worldAabb;
            hkAabbUtil::calcAabb(heightfieldToWorld, scaledAabb, worldAabb);

            worldAabb.m_min.sub(rayHalfExtent);
            worldAabb.m_max.add(rayHalfExtent);
            worldAabb.m_min.sub(ray.m_origin);
            worldAabb.m_max.sub(ray.m_origin);
            hkVector4f t1 = ray.m_invDirection;
            hkVector4f t0 = ray.m_invDirection;
            t0.mul(worldAabb.m_min);
            t1.mul(worldAabb.m_max);

            hkVector4f nearT; nearT.setMin(t0, t1);
            hkVector4f farT;  farT.setMax(t0, t1);

            hkSimdFloat32 tNear = nearT.horizontalMax<3>();
            tNear.setMax(tNear, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
            hkSimdFloat32 tFar = farT.horizontalMin<3>();
            tFar.setMin(tFar, earlyOutHitFraction);

            sortKeys[i].setAll(tNear);
            sortKeys[i].setInt24W(tNear.isLessEqual(tFar) ? i : 8);
        }

        {
            hkVector4f& s0 = sortKeys[0];
            hkVector4f& s2 = sortKeys[2];
            sortPairDesc(s0, s2);
        }
        sortPairDesc(sortKeys[1], sortKeys[3]);
        sortPairDesc(sortKeys[0], sortKeys[1]);
        sortPairDesc(sortKeys[2], sortKeys[3]);
        sortPairDesc(sortKeys[1], sortKeys[2]);

        for (int i = 0; i < 4; ++i)
        {
            const int childIdx = sortKeys[i].getInt16W();
            if (childIdx < 4)
            {
                QuadTreeWalkerStackElement& newElem = stack[stackSize++];
                newElem.m_level = nextLevel;
                newElem.m_x = x * 2 + (((childIdx + 1) >> 1) & 1);
                newElem.m_z = z * 2 + ((childIdx >> 1) & 1);
                newElem.m_aabb = childAabbs[childIdx];
            }
        }
    }
}

namespace
{
    template <bool USE_EXTENDED, bool USE_CACHE>
    class QuadTreeWalker
    {
    public:
        enum ENodeEval
        {
            EVAL_OUTSIDE = 0,
            EVAL_INTERNAL = 1,
            EVAL_LEAF = 2
        };

        __forceinline hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& top()
        {
            return *(m_stack + m_stackSize - 1);
        }

        __forceinline ENodeEval evalTop()
        {
            const hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& t = top();
            if (t.m_level == 0)
            {
                if (t.m_x < m_shape->m_intSizeX && t.m_z < m_shape->m_intSizeZ)
                {
                    return EVAL_LEAF;
                }
                return EVAL_OUTSIDE;
            }
            return EVAL_INTERNAL;
        }

        __forceinline void calcNextMinMax(hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut)
        {
            const hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& t = m_stack[m_stackSize - 1];
            minOut->setBroadcast<1>(t.m_aabb.m_min);
            maxOut->setBroadcast<1>(t.m_aabb.m_max);
            const hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& t2 = top();
            const int nextLevel = t2.m_level - 1;
            if (nextLevel >= m_shape->m_minMaxTreeCoarseness)
            {
                m_shape->getCoarseMinMax(nextLevel, t2.m_x, t2.m_z, minOut, maxOut);
            }
        }

        __forceinline hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement* getNextLeafExtendedRay(
            const hkcdRay& ray,
            const hkVector4f& rayHalfExtent,
            const hkSimdFloat32& earlyOutHitFraction,
            const hkVector4f& intToFloatScale,
            const hkTransformf& heightfieldToWorld)
        {
            while (m_stackSize > 0)
            {
                const ENodeEval eval = evalTop();
                if (eval == EVAL_LEAF)
                {
                    const hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& t = top();
                    m_triEval.m_collector.collect4Heights(t.m_x, t.m_z);
                    hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement* res = &m_stack[--m_stackSize];
                    m_triEval.m_heights = m_triEval.m_collector.m_heights;
                    m_triEval.m_info = m_triEval.m_collector.m_info;
                    m_triEval.m_shapeTag = m_triEval.m_collector.m_shapeTag;
                    return res;
                }
                if (eval == EVAL_OUTSIDE)
                {
                    --m_stackSize;
                    continue;
                }
                hkVector4f maxY;
                hkVector4f minY;
                calcNextMinMax(&minY, &maxY);

                const hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& elem = top();
                const int nextLevel = elem.m_level - 1;
                const int parentZ = elem.m_z;
                const int parentX = elem.m_x;
                const hkAabb& parentAabb = m_stack[m_stackSize - 1].m_aabb;

                hknpHeightFieldShapeUtils::descendQuadTreeWithExtendedRay(
                    m_stack, m_stackSize, parentAabb, minY, maxY,
                    parentX, parentZ, nextLevel,
                    ray, rayHalfExtent, earlyOutHitFraction, intToFloatScale, heightfieldToWorld);
            }
            return 0;
        }

        hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement m_stack[48];
        int m_stackSize;
        const hknpHeightFieldShape* m_shape;
        hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape, hknpHeightFieldShapeUtils::NoCacheT> m_triEval;
    };
}

hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement* FUN_1414fc900(
    QuadTreeWalker<true, false>* walker,
    const hkcdRay& ray,
    const hkVector4f& rayHalfExtent,
    const hkSimdFloat32& earlyOutHitFraction,
    const hkVector4f& intToFloatScale,
    const hkTransformf& heightfieldToWorld)
{
    return walker->getNextLeafExtendedRay(ray, rayHalfExtent, earlyOutHitFraction, intToFloatScale, heightfieldToWorld);
}
}   // namespace f4m_1414fc900
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_MASKTOCMP_F")
