// src/f4staging/f4blk_141fb0000_9_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

// @f4 0x141fb9460
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141fb9460 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkVector4f DAT_142eaaf50;
extern const hkVector4f DAT_142eaaf60;
extern const hkSimdFloat32 DAT_1465773f0;

struct TriangleCache
{
	hkVector4f m_e01;
	hkVector4f m_e02;
	hkVector4f m_e12;
	hkVector4f m_normal;
	hkVector4f m_lengths;
	hkVector4f m_b0;
	hkVector4f m_b1;
	hkVector4f m_b2;
};

// src: PC_PDB_2019 0x141fb9460
void pointTriangleDistance_VectorCode(const hkVector4f& pos, const hkVector4f* __restrict v, const TriangleCache& cache,
	hkVector4f& normalDists, hkVector4f& posAndDistanceOut)
{
	const hkVector4f v0 = v[0];
	hkVector4f d0; d0.setSub(pos, v0);
	hkVector4f d1; d1.setSub(pos, v[1]);

	hkVector4fUtil::dot3_4vs4(cache.m_e01, d0, cache.m_e02, d0, cache.m_e12, d1, cache.m_normal, d0, normalDists);

	hkVector4f sideDists;
	hkVector4fUtil::dot3_3vs3(cache.m_b0, d0, cache.m_b1, d0, cache.m_b2, d1, sideDists);
	sideDists.zeroComponent<3>();

	hkVector4f maxParams; maxParams.setXYZ_W(cache.m_lengths, DAT_1465773f0);
	hkVector4f params; params.setMax(normalDists, DAT_142eaaf50);
	params.setMin(params, maxParams);

	hkVector4f p0; p0.setAddMul(v0, cache.m_e01, params.getComponent<0>());
	hkVector4f p1; p1.setAddMul(v0, cache.m_e02, params.getComponent<1>());
	hkVector4f p2; p2.setAddMul(v[1], cache.m_e12, params.getComponent<2>());
	hkVector4f p3; p3.setSubMul(pos, cache.m_normal, params.getComponent<3>());

	hkVector4f e0; e0.setSub(p0, pos);
	hkVector4f e1; e1.setSub(p1, pos);
	hkVector4f e2; e2.setSub(p2, pos);
	hkVector4f e3; e3.setSub(p3, pos);
	hkVector4f distances;
	hkVector4fUtil::dot3_4vs4(e0, e0, e1, e1, e2, e2, e3, e3, distances);

	hkVector4f dist0; dist0.setBroadcast<0>(distances);
	hkVector4f dist1; dist1.setBroadcast<1>(distances);
	hkVector4f dist2; dist2.setBroadcast<2>(distances);
	hkVector4f dist3; dist3.setBroadcast<3>(distances);

	p3.setW(dist3);
	const hkVector4fComparison inside = sideDists.horizontalMax<4>().lessEqualZero();
	// Q14: match Havok select mask/register reuse
	dist3.m_quad = _mm_or_ps(_mm_and_ps(dist3.m_quad, inside.m_mask), _mm_andnot_ps(inside.m_mask, DAT_142eaaf60.m_quad));

	const hkVector4fComparison use0 = dist0.less(dist1);
	const hkVector4fComparison use2 = dist2.less(dist3);
	hkVector4f best01; best01.m_quad = _mm_or_ps(_mm_andnot_ps(use0.m_mask, dist1.m_quad), _mm_and_ps(use0.m_mask, dist0.m_quad));
	const __m128& mask2 = use2.m_mask;
	const __m128& val2 = dist2.m_quad;
	const __m128& val3 = dist3.m_quad;
	hkVector4f best23; best23.m_quad = hkVector4_AdvancedInterface::quadSelect(mask2, val2, val3);
	const hkVector4fComparison use01 = best01.less(best23);

	p0.setW(dist0);
	p1.setW(dist1);
	p2.setW(dist2);
	hkVector4f r01; r01.setSelect(use0, p0, p1);
	hkVector4f r23; r23.setSelect(use2, p2, p3);
	posAndDistanceOut.setSelect(use01, r01, r23);
}
}   // namespace f4m_141fb9460
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fb9730
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141fb9730 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclCollisionTriangles {
public:
    struct Triangle {
        hkVector4f m_a, m_b, m_c;
    };
};

extern const hkSimdFloat32 DAT_142c7b730, DAT_143828490, DAT_143828480;
extern const hkVector4f DAT_142eaaf50;
extern const hkSimdFloat32 DAT_1465773f0, DAT_142eaaf60;
extern const float DAT_142eab0c0, DAT_142eab0c4;

class ParticleTriangleIterator {
    int m_flipped;
    const hkAabb16 *__restrict m_current, *__restrict m_other;
    const hkAabb16 *__restrict m_particles, *__restrict m_triangles;
    int m_numParticles, m_numTriangles;

    static __forceinline unsigned yz(const unsigned short *bounds) {
        return *reinterpret_cast<const unsigned *>(&bounds[1]);
    }

    __forceinline void selectRange() {
        m_flipped = m_particles->m_min[0] > m_triangles->m_min[0];
        if (m_flipped) {
            m_current = m_triangles;
            m_other = m_particles;
        } else {
            m_current = m_particles;
            m_other = m_triangles;
        }
    }

    __forceinline void findOverlap() {
        const hkAabb16 *other = m_other;
        const hkAabb16 *current = m_current;
        int flipped = m_flipped;
        do {
            while (other->m_min[0] < current->m_max[0]) {
                unsigned lower = yz(other->m_max) - yz(current->m_min);
                unsigned upper = yz(current->m_max) - yz(other->m_min);
                if (!((upper | lower) & 0x80008000u)) {
                    m_current = current;
                    m_other = other;
                    m_flipped = flipped;
                    return;
                }
                ++other;
            }
            ++(flipped ? m_triangles : m_particles);
            --(flipped ? m_numTriangles : m_numParticles);
            flipped = m_particles->m_min[0] > m_triangles->m_min[0];
            if (flipped) {
                current = m_triangles;
                other = m_particles;
            } else {
                current = m_particles;
                other = m_triangles;
            }
        } while (isValid());
    }

public:
    __forceinline ParticleTriangleIterator(const hkAabb16 *particles, int numParticles,
                                            const hkAabb16 *triangles, int numTriangles)
        : m_particles(particles), m_triangles(triangles),
          m_numParticles(numParticles), m_numTriangles(numTriangles) {
        selectRange();
        findOverlap();
    }

    __forceinline bool isValid() const { return m_numParticles > 0 && m_numTriangles > 0; }
    __forceinline void next() {
        ++m_other;
        findOverlap();
    }
    __forceinline void getKeys(unsigned &particle, unsigned &triangle) const {
        const hkAabb16 *p, *t;
        if (m_flipped) {
            p = m_other;
            t = m_triangles;
        } else {
            p = m_particles;
            t = m_other;
        }
        triangle = t->m_key;
        particle = p->m_key;
    }
};

static __forceinline float contactWeight(float exponent) {
    union { int bits; float weight; } result;
    result.bits = static_cast<int>(hkMath::max2(-87.0f, exponent) * DAT_142eab0c0 + DAT_142eab0c4);
    return result.weight;
}

struct TriangleCache {
    unsigned lastTriangle;
    hkVector4f ab, ac, bc, normal, sideAB, sideAC, sideBC, lengths;
    hkSimdFloat32 areaWeight;
    __forceinline TriangleCache() : lastTriangle(~0u) {
        ab.setZero();
        ac.setZero();
        bc.setZero();
        normal.setZero();
        lengths.setZero();
        sideAB.setZero();
        sideAC.setZero();
        sideBC.setZero();
        areaWeight = DAT_143828480;
    }
    __forceinline void update(const hclCollisionTriangles::Triangle &triangle, unsigned triangleIndex,
                  const hkSimdFloat32 &areaLimit, const hkSimdFloat32 &invAreaLimit) {
        if (lastTriangle != triangleIndex) {
            ab.setSub(triangle.m_b, triangle.m_a);
            ac.setSub(triangle.m_c, triangle.m_a);
            bc.setSub(triangle.m_c, triangle.m_b);
            normal.setCross(ab, bc);
            hkVector4f squared, inverse;
            hkVector4Util::dot3_4vs4(ab, ab, ac, ac, bc, bc, normal, normal, squared);
            inverse.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>(squared);
            lengths.setMul(squared, inverse);
            ab.mul(inverse.getComponent<0>());
            ac.mul(inverse.getComponent<1>());
            bc.mul(inverse.getComponent<2>());
            normal.mul(inverse.getComponent<3>());
            sideAB.setCross(ab, normal);
            sideAC.setCross(normal, ac);
            sideBC.setCross(bc, normal);
            areaWeight.setMin(lengths.getComponent<3>(), areaLimit);
            areaWeight.mul(invAreaLimit);
            lastTriangle = triangleIndex;
        }
    }
};

// src: PC_PDB_2019 0x141fb9730
void collideParticlesAndTriangles(const hkVector4f *__restrict particlePositions,
    const hkVector4f *__restrict prevParticlePositions, int numActiveParticles,
    hkAabb16 *__restrict particleAabbs, const hclCollisionTriangles::Triangle *__restrict triangles,
    int numTriangles, const hkAabb16 *__restrict triangleAabbs, const hkSimdFloat32 &radius,
    hkVector4f *__restrict contactPlanes) {
    const hkSimdFloat32 radiusSq = radius * radius + DAT_142c7b730;
    const hkSimdFloat32 areaLimit = radiusSq * DAT_143828490;
    hkSimdFloat32 invAreaLimit;
    invAreaLimit.setReciprocal(areaLimit);
    const hkSimdFloat32 scale = -DAT_143828490 / radiusSq;
    TriangleCache cache;
    ParticleTriangleIterator iter(particleAabbs, numActiveParticles, triangleAabbs, numTriangles);
    for (; iter.isValid(); iter.next()) {
        unsigned particleIndex, triangleIndex;
        iter.getKeys(particleIndex, triangleIndex);
        const hclCollisionTriangles::Triangle triangle = triangles[triangleIndex];
        cache.update(triangle, triangleIndex, areaLimit, invAreaLimit);
        const hkVector4f &position = particlePositions[particleIndex];
        hkVector4f fromA, fromB, projection, sides;
        fromA.setSub(position, triangle.m_a);
        fromB.setSub(position, triangle.m_b);
        hkVector4Util::dot3_4vs4(cache.ab, fromA, cache.ac, fromA, cache.bc, fromB, cache.normal, fromA, projection);
        hkVector4Util::dot3_3vs3(cache.sideAB, fromA, cache.sideAC, fromA, cache.sideBC, fromB, sides);
        sides.setXYZ_0(sides);
        hkVector4f upper, clamped;
        upper.setXYZ_W(cache.lengths, DAT_1465773f0);
        clamped.setMax(projection, DAT_142eaaf50);
        clamped.setMin(clamped, upper);
        hkVector4f onAB, onAC, onBC, onFace;
        onAB.setAddMul(triangle.m_a, cache.ab, clamped.getComponent<0>());
        onAC.setAddMul(triangle.m_a, cache.ac, clamped.getComponent<1>());
        onBC.setAddMul(triangle.m_b, cache.bc, clamped.getComponent<2>());
        onFace.setSubMul(position, cache.normal, clamped.getComponent<3>());

        hkVector4f dAB, dAC, dBC, dFace, distances;
        dAB.setSub(onAB, position);
        dAC.setSub(onAC, position);
        dBC.setSub(onBC, position);
        dFace.setSub(onFace, position);
        hkVector4Util::dot3_4vs4(dAB, dAB, dAC, dAC, dBC, dBC, dFace, dFace, distances);
        const hkSimdFloat32 distAB = distances.getComponent<0>();
        const hkSimdFloat32 distAC = distances.getComponent<1>();
        const hkSimdFloat32 distBC = distances.getComponent<2>();
        hkSimdFloat32 distFace;
        distFace = distances.getComponent<3>();
        onAB.setW(distAB);
        onAC.setW(distAC);
        onBC.setW(distBC);
        onFace.setW(distFace);
        distFace.setSelect(sides.horizontalMax<4>().lessEqualZero(), distFace, DAT_142eaaf60);
        const hkVector4fComparison first = distAB.less(distAC);
        const hkVector4fComparison second = distBC.less(distFace);
        hkSimdFloat32 firstDistance, secondDistance;
        firstDistance.setSelect(first, distAB, distAC);
        secondDistance.setSelect(second, distBC, distFace);
        hkVector4f firstPoint, secondPoint, closest;
        firstPoint.setSelect(first, onAB, onAC);
        secondPoint.setSelect(second, onBC, onFace);
        closest.setSelect(firstDistance.less(secondDistance), firstPoint, secondPoint);
        const float contribution = contactWeight((closest.getComponent<3>() * scale).getReal());
        hkVector4f plane;
        plane.setXYZ_W(cache.normal, -projection.getComponent<3>());
        hkSimdFloat32 weight;
        weight.load<1>(&contribution);
        contactPlanes[particleIndex].addMul(plane, weight * cache.areaWeight);
    }
}
}   // namespace f4m_141fb9730
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
