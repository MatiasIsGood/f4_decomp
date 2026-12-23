// src/f4staging/f4blk_141eb0000_e_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141ebe610
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ebe610 {
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkMonitorStream
{
public:
	struct TimerCommand
	{
		const char* m_commandAndMonitor;
		hkUint32 m_time0;
		hkUint32 m_time1;
	};
	bool memoryAvailable() const { return m_end < m_capacityMinus16; }
	void timerCommand(const char* name)
	{
		if (memoryAvailable())
		{
			TimerCommand* h = m_end;
			h->m_commandAndMonitor = name;
			h->m_time0 = (hkUint32)__rdtsc();
			m_end = h + 1;
		}
	}
	TimerCommand* m_start;
	TimerCommand* m_end;
	TimerCommand* m_capacity;
	TimerCommand* m_capacityMinus16;
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

struct hclSimClothDataParticleData
{
	float m_mass;
	float m_invMass;
	float m_radius;
	float m_friction;
};

class hclSimClothData : public hkReferencedObject
{
public:
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t unk30;
	hkArray<hclSimClothDataParticleData> m_particleDatas;
	hkArray<hkUint16> m_fixedParticles;
	hkArray<hkUint16> m_triangleIndices;
	hkArray<hkUint8> m_triangleFlips;
};

class hclSimClothInstance : public hkReferencedObject
{
public:
	const hclSimClothData* m_simClothData;
	hkArray<hkVector4f> m_particlePositions;
	hkArray<hkVector4f> m_particlePositionsPrevious;
	hkArray<hkVector4f> m_particleNormals;
};

class hclSimulateOperator
{
public:
	void _updateNormalsCpu(hclSimClothInstance* simClothInstance) const;
};

// src: PC_PDB_2019 0x141ebe610
void hclSimulateOperator::_updateNormalsCpu(hclSimClothInstance* simClothInstance) const
{
	hkMonitorStream__m_instance.getData()->timerCommand("TtUpdate Sim Normals");
	const hclSimClothData* simClothData = simClothInstance->m_simClothData;
	hkVector4f* particlePositions = simClothInstance->m_particlePositions.begin();
	const int numParticles = simClothData->m_particleDatas.getSize();
	hkVector4f* particleNormals = simClothInstance->m_particleNormals.begin();
	const int numTriangles = simClothData->m_triangleIndices.getSize() / 3;
	hkString::memClear16(particleNormals, numParticles);
	const hkUint8* triangleFlips = simClothData->m_triangleFlips.begin();
	const hkUint16* triangleIndices = simClothData->m_triangleIndices.begin();
	const int numBlocks = numTriangles >> 3;
	for (int b = 0; b < numBlocks; b++)
	{
		hkVector4f four;
		four.setAll(4.0f);
		const hkUint16 a0 = triangleIndices[0];
		const hkUint16 b0 = triangleIndices[1];
		const hkUint16 c0 = triangleIndices[2];
		triangleIndices += 3;
		const hkUint16 a1 = triangleIndices[0];
		const hkUint16 b1 = triangleIndices[1];
		const hkUint16 c1 = triangleIndices[2];
		triangleIndices += 3;
		const hkUint16 a2 = triangleIndices[0];
		const hkUint16 b2 = triangleIndices[1];
		const hkUint16 c2 = triangleIndices[2];
		triangleIndices += 3;
		const hkUint16 a3 = triangleIndices[0];
		const hkUint16 b3 = triangleIndices[1];
		const hkUint16 c3 = triangleIndices[2];
		triangleIndices += 3;
		const hkUint16 a4 = triangleIndices[0];
		const hkUint16 b4 = triangleIndices[1];
		const hkUint16 c4 = triangleIndices[2];
		triangleIndices += 3;
		const hkUint16 a5 = triangleIndices[0];
		const hkUint16 b5 = triangleIndices[1];
		const hkUint16 c5 = triangleIndices[2];
		triangleIndices += 3;
		const hkUint16 a6 = triangleIndices[0];
		const hkUint16 b6 = triangleIndices[1];
		const hkUint16 c6 = triangleIndices[2];
		triangleIndices += 3;
		const hkUint16 a7 = triangleIndices[0];
		const hkUint16 b7 = triangleIndices[1];
		const hkUint16 c7 = triangleIndices[2];
		triangleIndices += 3;
		const hkVector4f& pA0 = particlePositions[a0];
		const hkVector4f& pA1 = particlePositions[a1];
		const hkVector4f& pA2 = particlePositions[a2];
		const hkVector4f& pA3 = particlePositions[a3];
		const hkVector4f& pA4 = particlePositions[a4];
		const hkVector4f& pA5 = particlePositions[a5];
		const hkVector4f& pA6 = particlePositions[a6];
		const hkVector4f& pA7 = particlePositions[a7];
		hkVector4f e10; e10.setSub(particlePositions[b0], pA0);
		hkVector4f e11; e11.setSub(particlePositions[b1], pA1);
		hkVector4f e12; e12.setSub(particlePositions[b2], pA2);
		hkVector4f e13; e13.setSub(particlePositions[b3], pA3);
		hkVector4f e14; e14.setSub(particlePositions[b4], pA4);
		hkVector4f e15; e15.setSub(particlePositions[b5], pA5);
		hkVector4f e16; e16.setSub(particlePositions[b6], pA6);
		hkVector4f e17; e17.setSub(particlePositions[b7], pA7);
		hkVector4f e20; e20.setSub(particlePositions[c0], pA0);
		hkVector4f e21; e21.setSub(particlePositions[c1], pA1);
		hkVector4f e22; e22.setSub(particlePositions[c2], pA2);
		hkVector4f e23; e23.setSub(particlePositions[c3], pA3);
		hkVector4f e24; e24.setSub(particlePositions[c4], pA4);
		hkVector4f e25; e25.setSub(particlePositions[c5], pA5);
		hkVector4f e26; e26.setSub(particlePositions[c6], pA6);
		hkVector4f e27; e27.setSub(particlePositions[c7], pA7);
		hkVector4f n0; n0.setCross(e10, e20);
		hkVector4f n1; n1.setCross(e11, e21);
		hkVector4f n2; n2.setCross(e12, e22);
		hkVector4f n3; n3.setCross(e13, e23);
		hkVector4f n4; n4.setCross(e14, e24);
		hkVector4f n5; n5.setCross(e15, e25);
		hkVector4f n6; n6.setCross(e16, e26);
		hkVector4f n7; n7.setCross(e17, e27);
		const hkUint8 flips = *triangleFlips;
		const hkVector4f& one = hkVector4f::getConstant<HK_QUADREAL_1>();
		hkVector4f s0; s0.setAll(hkFloat32((flips >> 7) & 1)); s0.mul(four); s0.setSub(one, s0); n0.mul(s0);
		hkVector4f s1; s1.setAll(hkFloat32((flips >> 6) & 1)); s1.mul(four); s1.setSub(one, s1); n1.mul(s1);
		hkVector4f s2; s2.setAll(hkFloat32((flips >> 5) & 1)); s2.mul(four); s2.setSub(one, s2); n2.mul(s2);
		hkVector4f s3; s3.setAll(hkFloat32((flips >> 4) & 1)); s3.mul(four); s3.setSub(one, s3); n3.mul(s3);
		hkVector4f s4; s4.setAll(hkFloat32((flips >> 3) & 1)); s4.mul(four); s4.setSub(one, s4); n4.mul(s4);
		hkVector4f s5; s5.setAll(hkFloat32((flips >> 2) & 1)); s5.mul(four); s5.setSub(one, s5); n5.mul(s5);
		hkVector4f s6; s6.setAll(hkFloat32((flips >> 1) & 1)); s6.mul(four); s6.setSub(one, s6); n6.mul(s6);
		hkVector4f s7; s7.setAll(hkFloat32(flips & 1)); s7.mul(four); s7.setSub(one, s7); n7.mul(s7);
		particleNormals[a0].add(n0);
		particleNormals[b0].add(n0);
		particleNormals[c0].add(n0);
		particleNormals[a1].add(n1);
		particleNormals[b1].add(n1);
		particleNormals[c1].add(n1);
		particleNormals[a2].add(n2);
		particleNormals[b2].add(n2);
		particleNormals[c2].add(n2);
		particleNormals[a3].add(n3);
		particleNormals[b3].add(n3);
		particleNormals[c3].add(n3);
		particleNormals[a4].add(n4);
		particleNormals[b4].add(n4);
		particleNormals[c4].add(n4);
		particleNormals[a5].add(n5);
		particleNormals[b5].add(n5);
		particleNormals[c5].add(n5);
		particleNormals[a6].add(n6);
		particleNormals[b6].add(n6);
		particleNormals[c6].add(n6);
		particleNormals[a7].add(n7);
		particleNormals[b7].add(n7);
		particleNormals[c7].add(n7);
		triangleFlips++;
	}
	const hkUint8 numLeft = hkUint8(numTriangles) % 8;
	for (hkUint8 i = 0; i < numLeft; i++)
	{
		const hkUint16 a = triangleIndices[0];
		const hkUint16 b = triangleIndices[1];
		const hkUint16 c = triangleIndices[2];
		triangleIndices += 3;
		const hkVector4f& pA = particlePositions[a];
		hkVector4f e1; e1.setSub(particlePositions[b], pA);
		hkVector4f e2; e2.setSub(particlePositions[c], pA);
		hkVector4f n; n.setCross(e1, e2);
		hkVector4f s; s.setAll(hkFloat32(hkUint8(*triangleFlips & hkUint8(1 << (7 - i))) >> (7 - i)));
		hkVector4f f4; f4.setAll(4.0f);
		s.mul(f4);
		s.setSub(hkVector4f::getConstant<HK_QUADREAL_1>(), s);
		n.mul(s);
		const hkVector4f& nr = simClothData ? n : n;
		hkVector4f& nA = particleNormals[a]; nA.setAdd(nr, nA);
		hkVector4f& nB = particleNormals[b]; nB.setAdd(nr, nB);
		particleNormals[c].add(nr);
	}
	hkVector4f* particleNormal = particleNormals;
	for (int i = 0; i < (numParticles >> 3); i++)
	{
		particleNormal[0].fastNormalize3();
		particleNormal[1].fastNormalize3();
		particleNormal[2].fastNormalize3();
		particleNormal[3].fastNormalize3();
		particleNormal[4].fastNormalize3();
		particleNormal[5].fastNormalize3();
		particleNormal[6].fastNormalize3();
		particleNormal[7].fastNormalize3();
		particleNormal += 8;
	}
	for (int i = 0; i < numParticles % 8; i++)
	{
		particleNormal->fastNormalize3();
		particleNormal++;
	}
	hkMonitorStream__m_instance.getData()->timerCommand("Et");
}
}   // namespace f4m_141ebe610
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
