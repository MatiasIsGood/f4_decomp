// src/f4staging/f4blk_1414e0000_9_o2_mhkmaskalign-hkdisablemathconstructors-hkmasktocmpfdat142dbc310.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142dbc310
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1414e9330
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1414e9330 {
#define HK_MASKTOCMP_F DAT_142dbc310
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS

typedef hkUint16 hknpShapeTag;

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

    hkUint64 m_unk08, m_unk10, m_unk18, m_unk20, m_unk28, m_unk30, m_unk38, m_unk40, m_unk48, m_unk50, m_unk58;
};

class hknpHeightFieldShape : public hknpShape
{
public:
    virtual void getQuadInfoAt(int x, int z, hkVector4* heightOut, hknpShapeTag* shapeTagOut, hkBool32* triangleFlipOut) const;
    virtual void getCoarseMinMax(int level, int x, int z, hkVector4* minOut, hkVector4* maxOut) const;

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
}

namespace hkAabbUtil
{
    void calcAabb(const hkTransformf& transform, const hkAabb& aabbIn, hkAabb& aabbOut);
}

namespace hknpHeightFieldShapeUtils
{
    __forceinline void pushChildren(QuadTreeWalkerStackElement* stack, int& stackSize, const hkAabb* children, const hkVector4* distances,
        const hkSimdReal& maxDistSq, int level, int x, int z)
    {
        for (int i = 0; i < 4; i++)
        {
            hkSimdReal d; d = distances[i].getComponent<0>();
            if (d <= maxDistSq)
            {
                const int index = distances[i].getInt16W();
                QuadTreeWalkerStackElement& e = stack[stackSize++];
                d.store<1, HK_IO_NATIVE_ALIGNED>(&e.m_minDistSq);
                e.m_level = level;

                const int offsetX = ((index + 1) >> 1) & 1;
                const int offsetZ = (index >> 1) & 1;
                e.m_x = x * 2 + offsetX;
                e.m_z = z * 2 + offsetZ;
                e.m_aabb.m_min = children[index].m_min;
                e.m_aabb.m_max = children[index].m_max;
            }
        }
    }

    __forceinline hkVector4Comparison lessX(const hkVector4& a, const hkVector4& b)
    {
        hkVector4Comparison mask;
        mask = a.getComponent<0>().less(b.getComponent<0>());
        return mask;
    }

    // Puts the vector with the larger x component first.
    __forceinline void sortPair(hkVector4& a, hkVector4& b)
    {
        const hkVector4 oldA = a;
        const hkVector4 oldB = b;
        hkVector4Comparison mask;
        mask = lessX(oldA, oldB);
        a.setSelect(mask, oldB, oldA);
        b.setSelect(mask, oldA, oldB);
    }

    // Sorts four vectors by their x component, largest first.
    __forceinline void sortDescending(hkVector4& a, hkVector4& b, hkVector4& c, hkVector4& d)
    {
        sortPair(a, c);
        sortPair(b, d);
        sortPair(a, b);
        sortPair(c, d);
        sortPair(b, c);
    }

    template <int N>
    __forceinline void descendQuadTreeWithClosestPoint(
        QuadTreeWalkerStackElement* stack, int& stackSize, const hkAabb& parent,
        const hkVector4& minY, const hkVector4& maxY, int level, int x, int z,
        hkSimdRealParameter maxDistSq, hkVector4Parameter center, hkVector4Parameter halfExtents,
        const hkVector4& intToFloatScale, const hkTransform& shapeToWorld)
    {
        hkVector4Comparison mask[4];
        mask[0].set(hkVector4ComparisonMask::MASK_NONE);
        mask[1].set(hkVector4ComparisonMask::MASK_X);
        mask[2].set(hkVector4ComparisonMask::MASK_XZ);
        mask[3].set(hkVector4ComparisonMask::MASK_Z);

        hkVector4 mid; mid.setAdd(parent.m_max, parent.m_min);
        mid.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());

        hkAabb children[4];
        hkVector4 distances[4];
        for (int i = 0; i < 4; i++)
        {
            children[i].m_min.setSelect(mask[i], mid, parent.m_min);
            children[i].m_max.setSelect(mask[i], parent.m_max, mid);
            children[i].m_min.setComponent<1>(minY.getComponent(i));
            children[i].m_max.setComponent<1>(maxY.getComponent(i));

            hkAabb scaled;
            scaled.m_min = children[i].m_min;
            scaled.m_max = children[i].m_max;
            scaled.m_min.mul(intToFloatScale);
            scaled.m_max.mul(intToFloatScale);
            hkAabb transformed;
            hkAabbUtil::calcAabb(shapeToWorld, scaled, transformed);

            transformed.m_max.add(halfExtents);
            transformed.m_min.sub(halfExtents);
            hkVector4 closest;
            closest.setMin(transformed.m_max, center);
            closest.setMax(transformed.m_min, closest);
            closest.sub(center);

            distances[i].setAll(closest.lengthSquared<3>());
            distances[i].setInt24W(i);
        }

        // Farthest child first, so that the nearest one is on top of the stack.
        sortDescending(distances[0], distances[1], distances[2], distances[3]);

        pushChildren(stack, stackSize, children, distances, maxDistSq, level, x, z);
    }
}

namespace
{
    struct QuadEvaluator
    {
        void getQuadInfoAt(int x, int z)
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

        QuadTreeWalker(const hknpHeightFieldShape* __restrict shape, const hkVector4& aabbMin, const hkVector4& aabbMax);

        __forceinline void descend(const hkAabb& parent, const hkVector4& minY, const hkVector4& maxY, int level, int x, int z,
            const hkSimdReal& maxDistSq, const hkVector4& center, const hkVector4& halfExtents, const hkVector4& intToFloatScale,
            const hkTransform& shapeToWorld)
        {
            hknpHeightFieldShapeUtils::descendQuadTreeWithClosestPoint<1>(
                m_stack, m_stackSize, parent, minY, maxY, level, x, z,
                maxDistSq, center, halfExtents, intToFloatScale, shapeToWorld);
        }

        void pop() { m_stackSize--; }
        Element& top() { return m_stack[m_stackSize - 1]; }

        int evalTop(hkLong offset, int& level)
        {
            level = hkAddByteOffsetConst(m_stack, offset)->m_level;
            if (level == 0)
            {
                if (hkAddByteOffsetConst(m_stack, offset)->m_x < m_shape->m_intSizeX && hkAddByteOffsetConst(m_stack, offset)->m_z < m_shape->m_intSizeZ)
                {
                    m_evaluator.getQuadInfoAt(hkAddByteOffsetConst(m_stack, offset)->m_x, hkAddByteOffsetConst(m_stack, offset)->m_z);
                    m_quadHeights = m_evaluator.m_quadHeights;
                    m_quadShapeTag = m_evaluator.m_quadShapeTag;
                    m_quadTriangleFlip = m_evaluator.m_quadTriangleFlip;
                    return 2;
                }
                return 0;
            }
            return 1;
        }

        void calcNextMinMax(int level, hkLong offset, hkVector4& minY, hkVector4& maxY)
        {
            if (level >= m_shape->m_minMaxTreeCoarseness)
            {
                m_shape->getCoarseMinMax(level, hkAddByteOffsetConst(m_stack, offset)->m_x, hkAddByteOffsetConst(m_stack, offset)->m_z, &minY, &maxY);
            }
        }

        // Byte offset of the top element in the stack.
        hkLong topOffset() const { return m_stackSize * sizeof(Element) - sizeof(Element); }

        __forceinline hkBool32 calcClosestDistanceSquaredLowerEstimate(const hkTransform& heightfieldToWorld, const hkVector4& intToFloatScale, int level,
            const hkVector4& queryCenter, const hkVector4& queryHalfExtents, const hkSimdReal& maxSquaredDist, hkSimdReal* distSquaredOut)
        {
            hkSimdReal maxCurrentSquaredDist = maxSquaredDist;
            bool res = false;

            while (m_stackSize)
            {
                int nodeLevel;
                const int nodeEval = evalTop(topOffset(), nodeLevel);
                hkAabb scaledAabb;
                hkAabb scaledAabbWs;
                if (nodeEval == 2 || nodeLevel <= level)
                {
                    scaledAabb.m_min = top().m_aabb.m_min;
                    scaledAabb.m_max = top().m_aabb.m_max;
                    if (nodeEval == 2)
                    {
                        scaledAabb.m_min.setComponent<1>(m_quadHeights.horizontalMin<4>());
                        scaledAabb.m_max.setComponent<1>(m_quadHeights.horizontalMax<4>());
                    }
                    scaledAabb.m_min.mul(intToFloatScale);
                    scaledAabb.m_max.mul(intToFloatScale);
                    hkAabbUtil::calcAabb(heightfieldToWorld, scaledAabb, scaledAabbWs);
                    scaledAabbWs.m_max.add(queryHalfExtents);
                    scaledAabbWs.m_min.sub(queryHalfExtents);
                    hkVector4 closest;
                    closest.setMin(scaledAabbWs.m_max, queryCenter);
                    closest.setMax(scaledAabbWs.m_min, closest);
                    closest.sub(queryCenter);
                    const hkSimdReal dist = closest.lengthSquared<3>();
                    if (dist < maxCurrentSquaredDist)
                    {
                        maxCurrentSquaredDist = dist;
                        res = true;
                        if (dist.isLessEqualZero())
                        {
                            break;
                        }
                    }
                    pop();
                }
                else if (nodeEval == 0)
                {
                    pop();
                }
                else
                {
                    hkVector4 minY; minY.setBroadcast<1>(top().m_aabb.m_min);
                    hkVector4 maxY; maxY.setBroadcast<1>(top().m_aabb.m_max);

                    const int childLevel = nodeLevel - 1;
                    calcNextMinMax(childLevel, topOffset(), minY, maxY);

                    const int nextLevel = top().m_level - 1;
                    const int z = top().m_z;
                    const int x = top().m_x;
                    const hkAabb& parent = top().m_aabb;
                    pop();

                    descend(parent, minY, maxY, nextLevel, x, z, maxCurrentSquaredDist, queryCenter, queryHalfExtents,
                        intToFloatScale, heightfieldToWorld);
                }
            }
            *distSquaredOut = maxCurrentSquaredDist;
            return res;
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

// src: PC_PDB_2019 0x1414e9330
template <int QUAD_TYPE>
static unsigned int hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate(const hknpHeightFieldShape* heightfield, const hkTransform& heightfieldToWorld,
    const hkAabb& intAabb, int level, const hkVector4& queryCenter, const hkVector4& queryHalfExtents, const hkSimdReal& maxSquaredDist,
    hkSimdReal* distSquaredOut)
{
    QuadTreeWalker<QUAD_TYPE, 0> quadTreeWalker(heightfield, intAabb.m_min, intAabb.m_max);
    return quadTreeWalker.calcClosestDistanceSquaredLowerEstimate(heightfieldToWorld, heightfield->m_intToFloatScale, level, queryCenter, queryHalfExtents,
        maxSquaredDist, distSquaredOut);
}

template unsigned int hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate<1>(const hknpHeightFieldShape* heightfield,
    const hkTransform& heightfieldToWorld, const hkAabb& intAabb, int level, const hkVector4& queryCenter, const hkVector4& queryHalfExtents,
    const hkSimdReal& maxSquaredDist, hkSimdReal* distSquaredOut);
}   // namespace f4m_1414e9330
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
