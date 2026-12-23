// src/f4staging/f4blk_141e50000_4_o2_mhkmasktocmpfdat142e9bd90.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142e9bd90
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" __declspec(align(16)) const int DAT_142e9bd90[16 * 4];

// @f4 0x141e54db0
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141e54db0 {
// src: PC_PDB_2019 0x141e54db0
// Havok Cloth dual quaternion skinning of one vertex (hclSkinOperatorCpu.cpp): blend up to four bone dual
// quaternions by their 8-bit weights, normalize by the real part, then transform the position and rotate
// the normal, tangent and bitangent (no translation for those).
// Ported from this account's matched skinVertex<Simd,Empty,Empty,Empty> (0x141e5c0f0), which built on an earlier
// exact-size draft by worker 4 of 2026-12-04. Same recipe: scalar weight conversion + setAll, hkSimdFloat32
// 1/255 local, one shared W comparison mask, position added to the rotation last.
// 2.0 is an hkSimdFloat32 local declared after both translation terms, as in the matched <Simd,Simd,Simd,Empty>.
// The output policy takes the vector BY VALUE: with a const reference the translation cross copies qd instead of
// multiplying the shuffled real part in place (+3 bytes).
// Q14: the tail reads both quaternions through local reference aliases (register choice only).
#define HK_MASKTOCMP_F DAT_142e9bd90
   // comparison mask table of this unit

extern "C" const hkVector4f DAT_142e9bf00;   // 1/255 in all lanes
extern "C" const hkVector4f DAT_142cbef80;   // 2.0 in all lanes

class hclSkinOperator
{
public:
	struct BoneInfluence
	{
		hkUint8 m_boneIndex;
		hkUint8 m_weight;
	};
};

struct DualQuaternion
{
	hkVector4f m_real;
	hkVector4f m_dual;
};

class SimdSkinOutput
{
public:
	static __forceinline void store(void* __restrict out, const hkVector4f v) { *static_cast<hkVector4f*>(out) = v; }
};

class EmptySkinInputOutput
{
public:
	static __forceinline void store(void* __restrict, const hkVector4f&) {}
};

class DualQuaternionSkinning
{
public:
	template <typename PosOut, typename NormOut, typename TanOut, typename BitanOut>
	static void skinVertex(const hkUint16& numEntries, const hclSkinOperator::BoneInfluence* __restrict& inf,
		const void* __restrict bones, const hkVector4f& Pin, const hkVector4f& Nin, const hkVector4f& Tin,
		const hkVector4f& Bin, void* __restrict Pout, void* __restrict Nout, void* __restrict Tout, void* __restrict Bout);
};

static __forceinline const hkVector4f getWeight(const hclSkinOperator::BoneInfluence* b, const hkSimdFloat32& inv255)
{
	hkVector4f w; w.setAll(hkFloat32(b->m_weight));
	w.mul(inv255);
	return w;
}

// Q14: hkVector4f::getComponent(int) with the comparison mask passed in, so the three W extractions share one
// mask register as in the game (the header's version loads the mask per call and folds it into each AND).
static __forceinline const hkSimdFloat32 getMaskedComponent(const hkVector4fComparison& cmp, const hkVector4f& v)
{
	__m128 selected = _mm_and_ps(cmp.m_mask, v.m_quad);
	__m128 zwxy = _mm_shuffle_ps(selected, selected, _MM_SHUFFLE(1, 0, 3, 2));
	selected = _mm_or_ps(selected, zwxy);
	__m128 yxwz = _mm_shuffle_ps(selected, selected, _MM_SHUFFLE(2, 3, 0, 1));
	selected = _mm_or_ps(selected, yxwz);
	return hkSimdFloat32::convert(selected);
}

static __forceinline void rotateVectorHalf(const hkVector4f& q, const hkVector4fComparison& wMask, const hkVector4f& v, hkVector4f& out)
{
	hkVector4f t; t.setCross(q, v);
	t.addMul(v, getMaskedComponent(wMask, q));
	out.setCross(q, t);
}

static __forceinline void rotateVector(const hkVector4f& q, const hkVector4fComparison& wMask, const hkVector4f& v, hkVector4f& out)
{
	hkVector4f t; t.setCross(q, v);
	t.addMul(v, getMaskedComponent(wMask, q));
	out.setCross(q, t);
	out.mul(DAT_142cbef80);
	out.add(v);
}

static __forceinline void rotateVectorV(const hkVector4f& q, const hkVector4fComparison& wMask, const hkVector4f v, hkVector4f& out)
{
	hkVector4f t; t.setCross(q, v);
	t.addMul(v, getMaskedComponent(wMask, q));
	out.setCross(q, t);
	out.mul(DAT_142cbef80);
	out.add(v);
}

template <>
void DualQuaternionSkinning::skinVertex<SimdSkinOutput, SimdSkinOutput, SimdSkinOutput, SimdSkinOutput>(const hkUint16& numEntries, const hclSkinOperator::BoneInfluence* __restrict& inf,
	const void* __restrict bones, const hkVector4f& Pin, const hkVector4f& Nin, const hkVector4f& Tin,
	const hkVector4f& Bin, void* __restrict Pout, void* __restrict Nout, void* __restrict Tout, void* __restrict Bout)
{
	const DualQuaternion* __restrict dqs = static_cast<const DualQuaternion*>(bones);
	hkSimdFloat32 inv255; inv255.m_real = DAT_142e9bf00.m_quad;

	hkVector4f qr; qr.setZero();
	hkVector4f qd; qd.setZero();

	switch (numEntries)
	{
		case 1:
		{
			const DualQuaternion* d0 = &dqs[inf->m_boneIndex];
			qr = d0->m_real;
			qd = d0->m_dual;
			inf++;
			break;
		}
		case 2:
		{
			const hclSkinOperator::BoneInfluence* i0 = inf; const DualQuaternion* d0 = &dqs[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i1 = inf; const DualQuaternion* d1 = &dqs[inf->m_boneIndex]; inf++;
			const hkVector4f w0 = getWeight(i0, inv255);
			const hkVector4f w1 = getWeight(i1, inv255);
			qr.setMul(w0, d0->m_real);
			qd.setMul(w0, d0->m_dual);
			qr.addMul(w1, d1->m_real);
			qd.addMul(w1, d1->m_dual);
			const hkSimdFloat32 len2 = qr.lengthSquared<4>();
			const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
			qr.mul(invLen);
			qd.mul(invLen);
			break;
		}
		case 3:
		{
			const hclSkinOperator::BoneInfluence* i0 = inf; const DualQuaternion* d0 = &dqs[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i1 = inf; const DualQuaternion* d1 = &dqs[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i2 = inf; const DualQuaternion* d2 = &dqs[inf->m_boneIndex]; inf++;
			const hkVector4f w0 = getWeight(i0, inv255);
			const hkVector4f w1 = getWeight(i1, inv255);
			const hkVector4f w2 = getWeight(i2, inv255);
			qr.setMul(w0, d0->m_real);
			qd.setMul(w0, d0->m_dual);
			qr.addMul(w1, d1->m_real);
			qd.addMul(w1, d1->m_dual);
			qr.addMul(w2, d2->m_real);
			qd.addMul(w2, d2->m_dual);
			const hkSimdFloat32 len2 = qr.lengthSquared<4>();
			const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
			qr.mul(invLen);
			qd.mul(invLen);
			break;
		}
		case 4:
		{
			const hclSkinOperator::BoneInfluence* i0 = inf; const DualQuaternion* d0 = &dqs[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i1 = inf; const DualQuaternion* d1 = &dqs[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i2 = inf; const DualQuaternion* d2 = &dqs[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i3 = inf; const DualQuaternion* d3 = &dqs[inf->m_boneIndex]; inf++;
			const hkVector4f w0 = getWeight(i0, inv255);
			const hkVector4f w1 = getWeight(i1, inv255);
			const hkVector4f w2 = getWeight(i2, inv255);
			const hkVector4f w3 = getWeight(i3, inv255);
			qr.setMul(w0, d0->m_real);
			qd.setMul(w0, d0->m_dual);
			qr.addMul(w1, d1->m_real);
			qd.addMul(w1, d1->m_dual);
			qr.addMul(w2, d2->m_real);
			qd.addMul(w2, d2->m_dual);
			qr.addMul(w3, d3->m_real);
			qd.addMul(w3, d3->m_dual);
			const hkSimdFloat32 len2 = qr.lengthSquared<4>();
			const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
			qr.mul(invLen);
			qd.mul(invLen);
			break;
		}
	}

	// Q14: reference aliases (the cross of the two quaternions reads qd directly); they only steer registers.
	const hkVector4f& rr = qr;
	const hkVector4f& rd = qd;
	hkVector4f t; t.setCross(rr, Pin);
	hkVector4fComparison wMask; wMask.set(hkVector4ComparisonMask::MASK_W);
	t.addMul(Pin, getMaskedComponent(wMask, rr));
	hkVector4f rotated; rotated.setCross(rr, t);
	hkVector4f tN; tN.setCross(rr, Nin);
	tN.addMul(Nin, getMaskedComponent(wMask, rr));
	hkVector4f rotatedN; rotatedN.setCross(rr, tN);
	hkVector4f tT; tT.setCross(rr, Tin);
	tT.addMul(Tin, getMaskedComponent(wMask, rr));
	hkVector4f rotatedT; rotatedT.setCross(rr, tT);
	hkVector4f tB; tB.setCross(rr, Bin);
	tB.addMul(Bin, getMaskedComponent(wMask, rr));
	hkVector4f rotatedB; rotatedB.setCross(rr, tB);
	hkVector4f trans; trans.setCross(rr, qd);
	trans.subMul(rr, getMaskedComponent(wMask, rd));
	trans.addMul(rd, getMaskedComponent(wMask, rr));
	hkSimdFloat32 two; two.m_real = DAT_142cbef80.m_quad;
	rotated.mul(two);
	trans.mul(two);
	rotated.add(Pin);
	hkVector4f P; P.setAdd(trans, rotated); SimdSkinOutput::store(Pout, P);
	rotatedN.mul(two);
	rotatedN.add(Nin);
	SimdSkinOutput::store(Nout, rotatedN);
	rotatedT.mul(two);
	rotatedT.add(Tin);
	SimdSkinOutput::store(Tout, rotatedT);
	rotatedB.mul(two);
	rotatedB.add(Bin);
	SimdSkinOutput::store(Bout, rotatedB);
}
}   // namespace f4m_141e54db0
#pragma pop_macro("HK_MASKTOCMP_F")
