// src/f4staging/f4blk_141fb0000_c_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

// @f4 0x141fbcaf0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141fbcaf0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkQuadFloat32 DAT_142c7b730;   // 1e-4 in all four lanes

struct hclShape
{
	struct hclShapeBufferStorage
	{
		__declspec(align(16)) char m_storage[512];
	};
};

struct hclCollisionConvexes
{
	struct Convex
	{
		const hclShape* m_convex;
		hkTransformf m_transform;
		hkAabb m_aabb;
	};
};

class hclTaperedCapsuleShape : public hclShape
{
public:
	hclTaperedCapsuleShape* createTransformedShape(const hkTransformf& transform, hclShape::hclShapeBufferStorage& buffer) const;

	void getClosestPoint(const hkVector4f& pos, const hkSimdFloat32& tolerance, unsigned short particleIndex,
		hkVector4f& point, hkVector4f& normal, hkSimdFloat32& dist) const;

	void getClosestPoint4(const hkVector4f positions[4], const hkVector4f& tolerance, const unsigned short particleIndices[4],
		hkVector4f points[4], hkVector4f normals[4], hkVector4f& dists) const;
};

// exp(x) for x clamped at -87, with the bias constants folded into one
static inline hkFloat32 computeFactor(hkFloat32 x)
{
	const hkFloat32 v = hkMath::max2(-87.0f, x);
	union { float f; int i; } u; u.i = (int)(12102203 * v + (1065353216 - 545947));
	return u.f;
}

template <typename SHAPE>
void collideParticlesAndConvex(const hkVector4f* __restrict particlePositions, const hkVector4f* __restrict prevParticlePositions,
	int numActiveParticles, hkAabb16* __restrict particleAabbs, const hclCollisionConvexes::Convex* convex,
	const hkSimdFloat32& radius, const hkSimdFloat32& collisionTolerance, hkVector4f* __restrict contactPlanes)
{
	hkSimdFloat32 eps; eps.m_real = DAT_142c7b730;
	const hkSimdFloat32 radiusSquared = radius * radius + eps;
	hkSimdFloat32 zero; zero.setZero();
	const hkSimdFloat32 negTwo = zero - hkSimdFloat32::getConstant<HK_QUADREAL_2>();
	hkSimdFloat32 invRadiusSquared; invRadiusSquared.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(radiusSquared);
	hkSimdFloat32 scale = negTwo; scale.mul(invRadiusSquared);

	hclShape::hclShapeBufferStorage buffer;
	const SHAPE* shape = static_cast<const SHAPE*>(convex->m_convex)->createTransformedShape(convex->m_transform, buffer);


	const int numGrouped = numActiveParticles - numActiveParticles % 4;
	for (int i = 0; i < numGrouped; i += 4)
	{
		unsigned short particleIndex[4];
		particleIndex[1] = particleAabbs[i + 1].m_key;
		particleIndex[2] = particleAabbs[i + 2].m_key;
		particleIndex[0] = particleAabbs[i + 0].m_key;
		particleIndex[3] = particleAabbs[i + 3].m_key;

		hkVector4f poss[4];
		poss[0] = *hkAddByteOffsetConst(particlePositions, particleIndex[0] * hkUint32(sizeof(hkVector4f)));
		poss[1] = *hkAddByteOffsetConst(particlePositions, particleIndex[1] * hkUint32(sizeof(hkVector4f)));
		poss[2] = *hkAddByteOffsetConst(particlePositions, particleIndex[2] * hkUint32(sizeof(hkVector4f)));
		poss[3] = *hkAddByteOffsetConst(particlePositions, particleIndex[3] * hkUint32(sizeof(hkVector4f)));
		poss[0].setW(zero);
		poss[1].setW(zero);
		poss[2].setW(zero);
		poss[3].setW(zero);

		hkVector4f curs[4];
		curs[0] = poss[0];
		curs[1] = poss[1];
		curs[2] = poss[2];
		curs[3] = poss[3];

		hkVector4f tolerance; tolerance.setAll(collisionTolerance);
		hkVector4f normals[4];
		normals[0].setZero();
		normals[1].setZero();
		normals[2].setZero();
		normals[3].setZero();
		hkVector4f dists;
		shape->getClosestPoint4(poss, tolerance, particleIndex, curs, normals, dists);

		dists.mul(dists);
		dists.mul(scale);

		const hkSimdFloat32 f0 = hkSimdFloat32::fromFloat(computeFactor(dists.getComponent<0>().getReal()));
		hkVector4f f1; f1.setAll(computeFactor(dists.getComponent<1>().getReal()));
		hkVector4f f2; f2.setAll(computeFactor(dists.getComponent<2>().getReal()));
		hkVector4f f3; f3.setAll(computeFactor(dists.getComponent<3>().getReal()));

		hkVector4f deltas[4];
		deltas[0].setSub(curs[0], poss[0]);
		deltas[1].setSub(curs[1], poss[1]);
		deltas[2].setSub(curs[2], poss[2]);
		deltas[3].setSub(curs[3], poss[3]);
		hkVector4f dots;
		hkVector4Util::dot3_4vs4(deltas[0], normals[0], deltas[1], normals[1], deltas[2], normals[2], deltas[3], normals[3], dots);

		hkSimdFloat32 offsets[4] = { dots.getComponent<0>(), dots.getComponent<1>(), dots.getComponent<2>(), dots.getComponent<3>() };
		normals[0].setW(offsets[0]);
		normals[1].setW(offsets[1]);
		normals[2].setW(offsets[2]);
		normals[3].setW(offsets[3]);
		normals[0].mul(f0);
		normals[1].mul(f1);
		normals[2].mul(f2);
		normals[3].mul(f3);

		contactPlanes[particleIndex[0]].add(normals[0]);
		contactPlanes[particleIndex[1]].add(normals[1]);
		hkVector4f& plane2 = contactPlanes[particleIndex[2]];
		plane2.add(normals[2]);
		hkVector4f& plane3 = contactPlanes[particleIndex[3]];
		plane3.add(normals[3]);
	}

	for (int i = numGrouped; i < numActiveParticles; i++)
	{
		const unsigned short particleIndex = particleAabbs[i].m_key;
		const hkVector4f& position = particlePositions[particleIndex];
		hkVector4f pos; pos.setXYZ_0(position);
		hkVector4f normal; normal.setZero();
		hkSimdFloat32 dist;
		hkVector4f cur = pos;
		shape->getClosestPoint(pos, collisionTolerance, particleIndex, cur, normal, dist);

		hkVector4f diff; diff.setSub(cur, pos);
		dist = dist * dist * scale;
		hkVector4f f; f.setAll(computeFactor(dist.getReal()));
		hkVector4f plane; plane.setXYZ_W(normal, diff.dot<3>(normal));
		plane.mul(f);
		contactPlanes[particleIndex].add(plane);
	}
}

// src: PC_PDB_2019 0x141fbcaf0
template void collideParticlesAndConvex<hclTaperedCapsuleShape>(const hkVector4f* __restrict particlePositions, const hkVector4f* __restrict prevParticlePositions,
	int numActiveParticles, hkAabb16* __restrict particleAabbs, const hclCollisionConvexes::Convex* convex,
	const hkSimdFloat32& radius, const hkSimdFloat32& collisionTolerance, hkVector4f* __restrict contactPlanes);
}   // namespace f4m_141fbcaf0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
