// src/f4staging/f4blk_141fb0000_a_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

// @f4 0x141fba850
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141fba850 {
// src: PC_PDB_2019 0x141fba850
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclShape
{
public:
	struct hclShapeBufferStorage
	{
		__declspec(align(16)) hkUint8 m_buffer[512];
	};
};

class hclCollisionConvexes
{
public:
	struct Convex
	{
		const hclShape* m_convex;
		hkTransformf m_transform;
		hkAabb m_aabb;
	};
};

class hclConvexGeometryShape : public hclShape
{
public:
	hclConvexGeometryShape* createTransformedShape(const hkTransformf& transform, hclShape::hclShapeBufferStorage& buffer) const;
	void getClosestPoint(const hkVector4f& position, const hkSimdFloat32& tolerance, unsigned short particleIndex, hkVector4f& closestPoint, hkVector4f& normal, hkSimdFloat32& distance) const;
	void getClosestPoint4(const hkVector4f* const positions, const hkVector4f& tolerance, const unsigned short* const particleIndices, hkVector4f* const closestPoints, hkVector4f* const normals, hkVector4f& distances) const
	{
		hkSimdFloat32 d0, d1, d2, d3;
		getClosestPoint(positions[0], tolerance.getComponent<0>(), particleIndices[0], closestPoints[0], normals[0], d0);
		getClosestPoint(positions[1], tolerance.getComponent<1>(), particleIndices[1], closestPoints[1], normals[1], d1);
		getClosestPoint(positions[2], tolerance.getComponent<2>(), particleIndices[2], closestPoints[2], normals[2], d2);
		getClosestPoint(positions[3], tolerance.getComponent<3>(), particleIndices[3], closestPoints[3], normals[3], d3);
		distances.set(d0, d1, d2, d3);
	}
};

// game's Havok hkMath::fastExp: clamps at -87 (about ln FLT_MIN) and pre-combines the constants; kit prelude text differs
static inline hkFloat32 fastExp(hkFloat32 x)
{
	const hkFloat32 clamped = hkMath::max2(-87.0f, x);
	union { float f; int i; } u;
	u.i = (int)(12102203*clamped + (1065353216 - 545947));
	return u.f;
}

template <typename SHAPE>
void collideParticlesAndConvex(const hkVector4f* __restrict particlePositions, const hkVector4f* __restrict prevParticlePositions, int numActiveParticles, hkAabb16* __restrict particleAabbs, const hclCollisionConvexes::Convex* convex, const hkSimdFloat32& radius, const hkSimdFloat32& collisionTolerance, hkVector4f* __restrict contactPlanes)
{
	hkSimdReal factor; factor.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(-hkSimdReal::getConstant<HK_QUADREAL_2>(), radius * radius + hkSimdReal(1e-4f));

	hclShape::hclShapeBufferStorage buffer;
	const SHAPE* shape = static_cast<const SHAPE*>(convex->m_convex)->createTransformedShape(convex->m_transform, buffer);

	hkMxSinglef<4> zero; zero.setZero();

	const int numSimdParticles = numActiveParticles - (numActiveParticles % 4);
	for (int i = 0; i < numSimdParticles; i += 4)
	{
		hkMxVectorf<4> normals;
		hkUint16 particleIndex[4];
		particleIndex[0] = particleAabbs[i + 0].m_key;
		particleIndex[1] = particleAabbs[i + 1].m_key;
		particleIndex[2] = particleAabbs[i + 2].m_key;
		particleIndex[3] = particleAabbs[i + 3].m_key;

		hkMxVectorf<4> poss; poss.gather<sizeof(hkVector4f)>(particlePositions, particleIndex);
		poss.setW(zero);

		hkVector4f dists;
		hkMxVectorf<4> curs = poss;
		normals.setZero();

		hkVector4f tolerance; tolerance.setAll(collisionTolerance);
		shape->getClosestPoint4(poss.m_vec.v, tolerance, particleIndex, curs.m_vec.v, normals.m_vec.v, dists);

		dists.mul(dists);
		dists.mul(factor);

		hkMxRealf<4> weights;
		weights.m_real.r[0] = hkSimdReal::fromFloat(fastExp(dists.getComponent<0>().getReal()));
		weights.m_real.r[1] = hkSimdReal::fromFloat(fastExp(dists.getComponent<1>().getReal()));
		weights.m_real.r[2] = hkSimdReal::fromFloat(fastExp(dists.getComponent<2>().getReal()));
		weights.m_real.r[3] = hkSimdReal::fromFloat(fastExp(dists.getComponent<3>().getReal()));

		hkMxVectorf<4> diffs; diffs.setSub(curs, poss);
		hkVector4f dots; hkVector4fUtil::dot3_4vs4(normals.m_vec.v[0], diffs.m_vec.v[0], normals.m_vec.v[1], diffs.m_vec.v[1], normals.m_vec.v[2], diffs.m_vec.v[2], normals.m_vec.v[3], diffs.m_vec.v[3], dots);
		normals.setW(hkMxRealf<4>(dots));
		normals.mul(weights);

		contactPlanes[particleIndex[0]].add(normals.m_vec.v[0]);
		contactPlanes[particleIndex[1]].add(normals.m_vec.v[1]);
		contactPlanes[particleIndex[2]].add(normals.m_vec.v[2]);
		contactPlanes[particleIndex[3]].add(normals.m_vec.v[3]);
	}

	for (int i = numSimdParticles; i < numActiveParticles; i++)
	{
		const hkUint16 index = particleAabbs[i].m_key;
		const hkVector4f& particlePos = particlePositions[index];
		hkVector4f pos; pos.setXYZ_0(particlePos);
		hkVector4f normal; normal.setZero();
		hkSimdReal dist;
		hkVector4f cur = pos;
		shape->getClosestPoint(pos, collisionTolerance, index, cur, normal, dist);

		dist = dist * dist * factor;
		hkVector4f diff; diff.setSub(cur, pos);
		hkVector4f contactPlane; contactPlane.setXYZ_W(normal, diff.dot<3>(normal));
		contactPlane.mul(hkSimdReal(fastExp(dist.getReal())));
		contactPlanes[index].add(contactPlane);
	}
}

template void collideParticlesAndConvex<hclConvexGeometryShape>(const hkVector4f* __restrict particlePositions, const hkVector4f* __restrict prevParticlePositions, int numActiveParticles, hkAabb16* __restrict particleAabbs, const hclCollisionConvexes::Convex* convex, const hkSimdFloat32& radius, const hkSimdFloat32& collisionTolerance, hkVector4f* __restrict contactPlanes);
}   // namespace f4m_141fba850
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fbaf80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141fbaf80 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclShape {
  public:
    struct hclShapeBufferStorage {
        hkVector4f m_storage[32];
    };
};

class hclConvexHeightFieldShape : public hclShape {
  public:
    hclConvexHeightFieldShape *createTransformedShape(const hkTransformf &,
                                                      hclShape::hclShapeBufferStorage &) const;
    void getClosestPoint4(const hkVector4f *const, const hkVector4f &, const unsigned short *const,
                          hkVector4f *const, hkVector4f *const, hkVector4f &) const;
    void getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, unsigned short, hkVector4f &,
                         hkVector4f &, hkSimdFloat32 &) const;
};

class hclCollisionConvexes {
  public:
    struct Convex {
        const hclShape *m_convex;
        hkTransformf m_transform;
    };
};

extern const hkSimdFloat32 DAT_142c7b730;

static __forceinline float contactWeight(float exponent) {
    union {
        int bits;
        float weight;
    } result;
    result.bits = static_cast<int>(hkMath::max2(-87.0f, exponent) * 12102203.0f + 1064807296.0f);
    return result.weight;
}

static __forceinline hkSimdFloat32 broadcastWeight(float exponent) {
    hkSimdFloat32 weight;
    const float f = contactWeight(exponent);
    weight.m_real = _mm_set1_ps(f);
    return weight;
}

// src: PC_PDB_2019 0x141fbaf80
template <class Shape>
void collideParticlesAndConvex(const hkVector4f *__restrict particlePositions,
                               const hkVector4f *__restrict prevParticlePositions, int numActiveParticles,
                               hkAabb16 *__restrict particleAabbs, const hclCollisionConvexes::Convex *convex,
                               const hkSimdFloat32 &radius, const hkSimdFloat32 &collisionTolerance,
                               hkVector4f *__restrict contactPlanes) {
    hclShape::hclShapeBufferStorage buffer;
    const hkSimdFloat32 scale =
        -hkSimdFloat32::getConstant<HK_QUADREAL_2>() / (radius * radius + DAT_142c7b730);
    const Shape *shape =
        static_cast<const Shape *>(convex->m_convex)->createTransformedShape(convex->m_transform, buffer);
    const int groupEnd = numActiveParticles - numActiveParticles % 4;
    int i = 0;
    for (; i < groupEnd; i += 4) {
        unsigned short particleIndex[4];
        hkVector4f dists, tolerance;
        hkMxVectorf<4> curs;
        hkMxVectorf<4> poss;
        hkMxVectorf<4> normals;
        particleIndex[0] = particleAabbs[i + 0].m_key;
        particleIndex[1] = particleAabbs[i + 1].m_key;
        particleIndex[2] = particleAabbs[i + 2].m_key;
        particleIndex[3] = particleAabbs[i + 3].m_key;
        curs.gather<sizeof(hkVector4f)>(particlePositions, particleIndex);
        hkMxSinglef<4> zero;
        zero.setZero();
        curs.setW(zero);
        poss = curs;
        normals.m_vec.v[0].setZero();
        normals.m_vec.v[1].setZero();
        normals.m_vec.v[2].setZero();
        normals.m_vec.v[3].setZero();
        tolerance.setAll(collisionTolerance);
        shape->getClosestPoint4(curs.m_vec.v, tolerance, particleIndex, poss.m_vec.v, normals.m_vec.v, dists);
        dists.mul(dists);
        dists.mul(scale);
        hkMxRealf<4> weights;
        weights.setReal<0>(broadcastWeight(dists.getComponent<0>().getReal()));
        weights.setReal<1>(broadcastWeight(dists.getComponent<1>().getReal()));
        weights.setReal<2>(broadcastWeight(dists.getComponent<2>().getReal()));
        weights.setReal<3>(broadcastWeight(dists.getComponent<3>().getReal()));
        hkMxVectorf<4> offsets;
        hkVector4f depths;
        offsets.setSub(poss, curs);
        hkVector4Util::dot3_4vs4(offsets.getVector<0>(), normals.getVector<0>(), offsets.getVector<1>(),
                                 normals.getVector<1>(), offsets.getVector<2>(), normals.getVector<2>(),
                                 offsets.getVector<3>(), normals.getVector<3>(), depths);
        hkMxRealf<4> planeDists;
        planeDists.setBroadcast(depths);
        normals.setW(planeDists);

        normals.m_vec.v[0].mul(weights.getReal<0>());
        hkVector4f &plane0 = contactPlanes[particleIndex[0]];
        normals.m_vec.v[1].mul(weights.getReal<1>());
        normals.m_vec.v[2].mul(weights.getReal<2>());
        normals.m_vec.v[3].mul(weights.getReal<3>());
        plane0.add(normals.getVector<0>());
        contactPlanes[particleIndex[1]].add(normals.getVector<1>());
        contactPlanes[particleIndex[2]].add(normals.getVector<2>());
        contactPlanes[particleIndex[3]].add(normals.getVector<3>());
    }
    for (i = groupEnd; i < numActiveParticles; ++i) {
        unsigned short particleIndex = particleAabbs[i].m_key;
        hkSimdFloat32 dist;
        hkVector4f cur;
        const hkVector4f &position = particlePositions[particleIndex];
        cur.setXYZ_0(position);
        hkVector4f pos = cur;
        hkVector4f normal;
        normal.setZero();
        shape->getClosestPoint(cur, collisionTolerance, particleIndex, pos, normal, dist);
        dist = dist * dist * scale;
        hkVector4f weight;
        weight.setAll(contactWeight(dist.getReal()));
        hkVector4f offset;
        offset.setSub(pos, cur);
        hkVector4f plane = normal;
        plane.setW(offset.dot<3>(normal));
        plane.mul(weight);
        contactPlanes[particleIndex].add(plane);
    }
}

template void collideParticlesAndConvex<hclConvexHeightFieldShape>(
    const hkVector4f *__restrict, const hkVector4f *__restrict, int, hkAabb16 *__restrict,
    const hclCollisionConvexes::Convex *, const hkSimdFloat32 &, const hkSimdFloat32 &,
    hkVector4f *__restrict);
}   // namespace f4m_141fbaf80
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
