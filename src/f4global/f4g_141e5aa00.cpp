// src: PC_PDB_2019 0x141e5aa00
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int DAT_142e9bd90[64]; }
#define HK_MASKTOCMP_F DAT_142e9bd90
#define g_vectorfConstants DAT_142cbef40
#include "hkPlanarPrelude.h"
extern "C" { extern const hkQuadFloat32 DAT_142e9bf00; }
#include "havok_base.h"

class hclOperator : public hkReferencedObject
{
public:
	virtual void execute(class hclClothInstance*) const = 0;
	virtual void executeCpu(class hclBuffer&) const = 0;
	virtual void getUsedBuffers(void*) const = 0;
	virtual void getUsedTransformSets(void*) const = 0;
	virtual hkBool spuSupported(const class hclClothInstance*) const = 0;
	hkStringPtr m_name;
	hkEnum<int, unsigned int> m_type;
};

class hclSkinOperator : public hclOperator
{
public:
	struct BoneInfluence
	{
		hkUint8 m_boneIndex;
		hkUint8 m_weight;
	};
};

struct hclDualQuaternion
{
	hkVector4f m_nondual;
	hkVector4f m_dual;
};

class SimdSkinOutput
{
public:
	static __forceinline void transformDirection(const hkVector4f& vIn, const hkQuaternionf q, hkVector4f& vOut)
	{
		hkVector4f qxv; qxv.setCross(q.m_vec, vIn);
		hkVector4f uv; uv.setAddMul(qxv, vIn, q.m_vec.getComponent(3));
		hkVector4f uuv;
		uuv.setCross(q.m_vec, uv);
		vOut.setAddMul(vIn, uuv, hkSimdFloat32::getConstant<HK_QUADREAL_2>());	}
	static __forceinline void storeBlend(void* ptr, const hkVector4f& vec)
	{
		*static_cast<hkVector4f*>(ptr) = vec;
	}
};

class FloatSkinOutput
{
public:
	static __forceinline void transformDirection(const hkVector4f& vIn, const hkQuaternionf& q, hkVector4f& vOut)
	{
		hkVector4f qxv; qxv.setCross(q.m_vec, vIn);
		hkVector4f uv; uv.setAddMul(qxv, vIn, q.m_vec.getComponent(3));
		hkVector4f uuv;
		uuv.setCross(q.m_vec, uv);
		vOut.setAddMul(vIn, uuv, hkSimdFloat32::getConstant<HK_QUADREAL_2>());
	}
	static __forceinline void storeBlend(void* ptr, const hkVector4f& vec)
	{
		vec.store<3, HK_IO_BYTE_ALIGNED>(static_cast<hkReal*>(ptr));
	}
};

class EmptySkinInputOutput
{
public:
	static __forceinline void transformDirection(const hkVector4f&, const hkQuaternionf&, hkVector4f&) {}
	static __forceinline void storeBlend(void*, const hkVector4f&) {}
};

class DualQuaternionSkinning
{
public:
	template<class PosOut, class NormOut, class TanOut, class BitanOut>
	static void skinVertex(
		const hkUint16& numEntries,
		const hclSkinOperator::BoneInfluence* __restrict& influences,
		const void* __restrict bones,
		const hkVector4f& posIn,
		const hkVector4f& normIn,
		const hkVector4f& tanIn,
		const hkVector4f& bitanIn,
		void* __restrict posOut,
		void* __restrict normOut,
		void* __restrict tanOut,
		void* __restrict bitanOut);
};

template<class PosOut, class NormOut, class TanOut, class BitanOut>
void DualQuaternionSkinning::skinVertex(
	const hkUint16& numEntries, const hclSkinOperator::BoneInfluence* __restrict& influences,
	const void* __restrict bones, const hkVector4f& posIn, const hkVector4f& normIn,
	const hkVector4f& tanIn, const hkVector4f& bitanIn, void* __restrict posOut,
	void* __restrict normOut, void* __restrict tanOut, void* __restrict bitanOut)
{
	const hkSimdFloat32 inv255 = hkSimdFloat32::convert(DAT_142e9bf00);
	const hclDualQuaternion* dqBones = static_cast<const hclDualQuaternion*>(bones);
	hkVector4f nondual; nondual.setZero(); hkVector4f dual; dual.setZero();
	switch (numEntries) {
	case 1: nondual = dqBones[influences->m_boneIndex].m_nondual; dual = dqBones[influences->m_boneIndex].m_dual; influences++; break;
	case 2: { const hclDualQuaternion& dq0 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf0 = influences++; const hclDualQuaternion& dq1 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf1 = influences++; hkVector4f w0; w0.setAll(hkFloat32(inf0->m_weight)); hkVector4f w1; w1.setAll(hkFloat32(inf1->m_weight)); w0.mul(inv255); w1.mul(inv255); hkVector4f n0; n0.setMul(dq0.m_nondual, w0); hkVector4f d0; d0.setMul(dq0.m_dual, w0); nondual.setAddMul(n0, dq1.m_nondual, w1); dual.setAddMul(d0, dq1.m_dual, w1); const hkSimdFloat32 invLen = nondual.lengthInverse<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(); nondual.mul(invLen); dual.mul(invLen); break; }
	case 3: { const hclDualQuaternion& dq0 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf0 = influences++; const hclDualQuaternion& dq1 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf1 = influences++; const hclDualQuaternion& dq2 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf2 = influences++; hkVector4f w0; w0.setAll(hkFloat32(inf0->m_weight)); hkVector4f w1; w1.setAll(hkFloat32(inf1->m_weight)); hkVector4f w2; w2.setAll(hkFloat32(inf2->m_weight)); w0.mul(inv255); w1.mul(inv255); w2.mul(inv255); hkVector4f n0; n0.setMul(dq0.m_nondual, w0); hkVector4f d0; d0.setMul(dq0.m_dual, w0); nondual.setAddMul(n0, dq1.m_nondual, w1); dual.setAddMul(d0, dq1.m_dual, w1); nondual.addMul(dq2.m_nondual, w2); dual.addMul(dq2.m_dual, w2); const hkSimdFloat32 invLen = nondual.lengthInverse<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(); nondual.mul(invLen); dual.mul(invLen); break; }
	case 4: { const hclDualQuaternion& dq0 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf0 = influences++; const hclDualQuaternion& dq1 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf1 = influences++; const hclDualQuaternion& dq2 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf2 = influences++; const hclDualQuaternion& dq3 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf3 = influences++; hkVector4f w0; w0.setAll(hkFloat32(inf0->m_weight)); hkVector4f w1; w1.setAll(hkFloat32(inf1->m_weight)); hkVector4f w2; w2.setAll(hkFloat32(inf2->m_weight)); hkVector4f w3; w3.setAll(hkFloat32(inf3->m_weight)); w0.mul(inv255); w1.mul(inv255); w2.mul(inv255); w3.mul(inv255); hkVector4f n0; n0.setMul(dq0.m_nondual, w0); nondual.setAddMul(n0, dq1.m_nondual, w1); nondual.addMul(dq2.m_nondual, w2); nondual.addMul(dq3.m_nondual, w3); hkVector4f d0; d0.setMul(dq0.m_dual, w0); dual.setAddMul(d0, dq1.m_dual, w1); dual.addMul(dq2.m_dual, w2); dual.addMul(dq3.m_dual, w3); const hkSimdFloat32 invLen = nondual.lengthInverse<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(); nondual.mul(invLen); dual.mul(invLen); break; }
	}
	hkQuaternionf q; q.m_vec = nondual; hkVector4f& nondual2 = q.m_vec; hkVector4f& dual2 = dual;
	hkVector4f posT, normT, tanT, bitanT;
	PosOut::transformDirection(posIn, q, posT); NormOut::transformDirection(normIn, q, normT);
	TanOut::transformDirection(tanIn, q, tanT); BitanOut::transformDirection(bitanIn, q, bitanT);
	hkVector4f t; t.setCross(nondual2, dual2); t.subMul(nondual2, dual2.getComponent(3)); t.addMul(dual2, nondual2.getComponent(3));
	posT.addMul(t, hkSimdFloat32::getConstant<HK_QUADREAL_2>());
	PosOut::storeBlend(posOut, posT); NormOut::storeBlend(normOut, normT); TanOut::storeBlend(tanOut, tanT); BitanOut::storeBlend(bitanOut, bitanT);
}
template void DualQuaternionSkinning::skinVertex<SimdSkinOutput, SimdSkinOutput, FloatSkinOutput, EmptySkinInputOutput>(
	const hkUint16&, const hclSkinOperator::BoneInfluence* __restrict&, const void* __restrict,
	const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&,
	void* __restrict, void* __restrict, void* __restrict, void* __restrict);
