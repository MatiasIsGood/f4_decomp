// src/f4staging/f4blk_141e50000_5_o2_mhkmasktocmpfdat142e9bd90.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142e9bd90
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" __declspec(align(16)) const int DAT_142e9bd90[16 * 4];

// @f4 0x141e55390
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141e55390 {
// src: PC_PDB_2019 0x141e55390
// Havok Cloth linear blend skinning of one vertex (hclSkinOperatorCpu.cpp): blend up to eight bone matrices by their
// 8-bit weights, then transform the position. Port of the matched DualQuaternionSkinning::skinVertex 0x141e5c0f0
// (earlier contributors: specialization form, mask table, weight conversion rule).
#define HK_MASKTOCMP_F DAT_142e9bd90
   // comparison mask table of this unit

extern "C" const hkVector4f DAT_142e9bf00;   // 1/255 in all lanes

class hclSkinOperator
{
public:
	struct BoneInfluence
	{
		hkUint8 m_boneIndex;
		hkUint8 m_weight;
	};
};

class SimdSkinOutput
{
public:
	static __forceinline void store(void* __restrict out, const hkVector4f& v) { *static_cast<hkVector4f*>(out) = v; }
};

class EmptySkinInputOutput
{
public:
	static __forceinline void store(void* __restrict, const hkVector4f&) {}
};

class LinearBlendSkinning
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

template <>
void LinearBlendSkinning::skinVertex<SimdSkinOutput, SimdSkinOutput, SimdSkinOutput, SimdSkinOutput>(const hkUint16& numEntries, const hclSkinOperator::BoneInfluence* __restrict& inf,
	const void* __restrict bones, const hkVector4f& Pin, const hkVector4f& Nin, const hkVector4f& Tin,
	const hkVector4f& Bin, void* __restrict Pout, void* __restrict Nout, void* __restrict Tout, void* __restrict Bout)
{
	const hkMatrix4f* __restrict mats = static_cast<const hkMatrix4f*>(bones);
	hkSimdFloat32 inv255; inv255.m_real = DAT_142e9bf00.m_quad;

	// Q14: the output locals are declared before the blend; needed for the bytes (they decide which
	// first-column loads fold into the multiply).
	hkVector4f N, T, B;
	hkMatrix4f m; m.setZero();

	switch (numEntries)
	{
		case 1:
		{
			const hkMatrix4f* b0 = &mats[inf->m_boneIndex];
			inf++;
			m = *b0;
			break;
		}
		case 2:
		{
			const hclSkinOperator::BoneInfluence* i0 = inf; const hkMatrix4f* b0 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i1 = inf; const hkMatrix4f* b1 = &mats[inf->m_boneIndex]; inf++;
			const hkVector4f w0 = getWeight(i0, inv255);
			const hkVector4f w1 = getWeight(i1, inv255);
			m.setMul(w0.getComponent<0>(), *b0);
			hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), *b1);
			m._add(t1);
			break;
		}
		case 3:
		{
			const hclSkinOperator::BoneInfluence* i0 = inf; const hkMatrix4f* b0 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i1 = inf; const hkMatrix4f* b1 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i2 = inf; const hkMatrix4f* b2 = &mats[inf->m_boneIndex]; inf++;
			const hkVector4f w0 = getWeight(i0, inv255);
			const hkVector4f w1 = getWeight(i1, inv255);
			const hkVector4f w2 = getWeight(i2, inv255);
			m.setMul(w0.getComponent<0>(), *b0);
			hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), *b1);
			hkMatrix4f t2; t2.setMul(w2.getComponent<0>(), *b2);
			m._add(t1);
			m._add(t2);
			break;
		}
		case 4:
		{
			const hclSkinOperator::BoneInfluence* i0 = inf; const hkMatrix4f* b0 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i1 = inf; const hkMatrix4f* b1 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i2 = inf; const hkMatrix4f* b2 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i3 = inf; const hkMatrix4f* b3 = &mats[inf->m_boneIndex]; inf++;
			const hkVector4f w0 = getWeight(i0, inv255);
			const hkVector4f w1 = getWeight(i1, inv255);
			const hkVector4f w2 = getWeight(i2, inv255);
			const hkVector4f w3 = getWeight(i3, inv255);
			m.setMul(w0.getComponent<0>(), *b0);
			hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), *b1);
			hkMatrix4f t2; t2.setMul(w2.getComponent<0>(), *b2);
			hkMatrix4f t3; t3.setMul(w3.getComponent<0>(), *b3);
			m._add(t1);
			m._add(t2);
			m._add(t3);
			break;
		}
		case 5:
		{
			const hclSkinOperator::BoneInfluence* i0 = inf; const hkMatrix4f* b0 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i1 = inf; const hkMatrix4f* b1 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i2 = inf; const hkMatrix4f* b2 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i3 = inf; const hkMatrix4f* b3 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i4 = inf; const hkMatrix4f* b4 = &mats[inf->m_boneIndex]; inf++;
			const hkVector4f w0 = getWeight(i0, inv255);
			const hkVector4f w1 = getWeight(i1, inv255);
			const hkVector4f w2 = getWeight(i2, inv255);
			const hkVector4f w3 = getWeight(i3, inv255);
			const hkVector4f w4 = getWeight(i4, inv255);
			m.setMul(w0.getComponent<0>(), *b0);
			hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), *b1);
			hkMatrix4f t2; t2.setMul(w2.getComponent<0>(), *b2);
			hkMatrix4f t3; t3.setMul(w3.getComponent<0>(), *b3);
			hkMatrix4f t4; t4.setMul(w4.getComponent<0>(), *b4);
			m._add(t1);
			m._add(t2);
			m._add(t3);
			m._add(t4);
			break;
		}
		case 6:
		{
			const hclSkinOperator::BoneInfluence* i0 = inf; const hkMatrix4f* b0 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i1 = inf; const hkMatrix4f* b1 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i2 = inf; const hkMatrix4f* b2 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i3 = inf; const hkMatrix4f* b3 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i4 = inf; const hkMatrix4f* b4 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i5 = inf; const hkMatrix4f* b5 = &mats[inf->m_boneIndex]; inf++;
			const hkVector4f w0 = getWeight(i0, inv255);
			const hkVector4f w1 = getWeight(i1, inv255);
			const hkVector4f w2 = getWeight(i2, inv255);
			const hkVector4f w3 = getWeight(i3, inv255);
			const hkVector4f w4 = getWeight(i4, inv255);
			const hkVector4f w5 = getWeight(i5, inv255);
			// Q14: the first weight's broadcast is a named local in this case only; needed for the bytes (the first
			// matrix's first column is then loaded and multiplied instead of folded into the multiply).
			const hkSimdFloat32 s0 = w0.getComponent<0>();
			m.setMul(s0, *b0);
			hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), *b1);
			hkMatrix4f t2; t2.setMul(w2.getComponent<0>(), *b2);
			hkMatrix4f t3; t3.setMul(w3.getComponent<0>(), *b3);
			hkMatrix4f t4; t4.setMul(w4.getComponent<0>(), *b4);
			hkMatrix4f t5; t5.setMul(w5.getComponent<0>(), *b5);
			m._add(t1);
			m._add(t2);
			m._add(t3);
			m._add(t4);
			m._add(t5);
			break;
		}
		case 7:
		{
			const hclSkinOperator::BoneInfluence* i0 = inf; const hkMatrix4f* b0 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i1 = inf; const hkMatrix4f* b1 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i2 = inf; const hkMatrix4f* b2 = &mats[inf->m_boneIndex]; inf++;
			// Q14: the matrix pointer of the fourth influence is declared before its influence pointer in this case only;
			// needed for the bytes (the declaration order decides whether its first-column load folds into the multiply).
			const hkMatrix4f* b3 = &mats[inf->m_boneIndex]; const hclSkinOperator::BoneInfluence* i3 = inf; inf++;
			const hclSkinOperator::BoneInfluence* i4 = inf; const hkMatrix4f* b4 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i5 = inf; const hkMatrix4f* b5 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i6 = inf; const hkMatrix4f* b6 = &mats[inf->m_boneIndex]; inf++;
			const hkVector4f w0 = getWeight(i0, inv255);
			const hkVector4f w1 = getWeight(i1, inv255);
			const hkVector4f w2 = getWeight(i2, inv255);
			const hkVector4f w3 = getWeight(i3, inv255);
			const hkVector4f w4 = getWeight(i4, inv255);
			const hkVector4f w5 = getWeight(i5, inv255);
			const hkVector4f w6 = getWeight(i6, inv255);
			m.setMul(w0.getComponent<0>(), *b0);
			hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), *b1);
			hkMatrix4f t2; t2.setMul(w2.getComponent<0>(), *b2);
			hkMatrix4f t3; t3.setMul(w3.getComponent<0>(), *b3);
			hkMatrix4f t4; t4.setMul(w4.getComponent<0>(), *b4);
			hkMatrix4f t5; t5.setMul(w5.getComponent<0>(), *b5);
			hkMatrix4f t6; t6.setMul(w6.getComponent<0>(), *b6);
			m._add(t1);
			m._add(t2);
			m._add(t3);
			m._add(t4);
			m._add(t5);
			m._add(t6);
			break;
		}
		case 8:
		{
			const hclSkinOperator::BoneInfluence* i0 = inf; const hkMatrix4f* b0 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i1 = inf; const hkMatrix4f* b1 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i2 = inf; const hkMatrix4f* b2 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i3 = inf; const hkMatrix4f* b3 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i4 = inf; const hkMatrix4f* b4 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i5 = inf; const hkMatrix4f* b5 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i6 = inf; const hkMatrix4f* b6 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i7 = inf; const hkMatrix4f* b7 = &mats[inf->m_boneIndex]; inf++;
			const hkVector4f w0 = getWeight(i0, inv255);
			const hkVector4f w1 = getWeight(i1, inv255);
			const hkVector4f w2 = getWeight(i2, inv255);
			const hkVector4f w3 = getWeight(i3, inv255);
			const hkVector4f w4 = getWeight(i4, inv255);
			const hkVector4f w5 = getWeight(i5, inv255);
			const hkVector4f w6 = getWeight(i6, inv255);
			const hkVector4f w7 = getWeight(i7, inv255);
			m.setMul(w0.getComponent<0>(), *b0);
			hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), *b1);
			hkMatrix4f t2; t2.setMul(w2.getComponent<0>(), *b2);
			hkMatrix4f t3; t3.setMul(w3.getComponent<0>(), *b3);
			hkMatrix4f t4; t4.setMul(w4.getComponent<0>(), *b4);
			hkMatrix4f t5; t5.setMul(w5.getComponent<0>(), *b5);
			hkMatrix4f t6; t6.setMul(w6.getComponent<0>(), *b6);
			hkMatrix4f t7; t7.setMul(w7.getComponent<0>(), *b7);
			m._add(t1);
			m._add(t2);
			m._add(t3);
			m._add(t4);
			m._add(t5);
			m._add(t6);
			m._add(t7);
			break;
		}
	}

	hkVector4f P; m.transformPosition(Pin, P);
	SimdSkinOutput::store(Pout, P);
	N.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(Nin.m_quad, Nin.m_quad, 0x00), m.getColumn<0>().m_quad), _mm_mul_ps(_mm_shuffle_ps(Nin.m_quad, Nin.m_quad, 0x55), m.getColumn<1>().m_quad)), _mm_mul_ps(_mm_shuffle_ps(Nin.m_quad, Nin.m_quad, 0xaa), m.getColumn<2>().m_quad));
	SimdSkinOutput::store(Nout, N);
	T.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(Tin.m_quad, Tin.m_quad, 0x00), m.getColumn<0>().m_quad), _mm_mul_ps(_mm_shuffle_ps(Tin.m_quad, Tin.m_quad, 0x55), m.getColumn<1>().m_quad)), _mm_mul_ps(_mm_shuffle_ps(Tin.m_quad, Tin.m_quad, 0xaa), m.getColumn<2>().m_quad));
	SimdSkinOutput::store(Tout, T);
	B.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(Bin.m_quad, Bin.m_quad, 0x00), m.getColumn<0>().m_quad), _mm_mul_ps(_mm_shuffle_ps(Bin.m_quad, Bin.m_quad, 0x55), m.getColumn<1>().m_quad)), _mm_mul_ps(_mm_shuffle_ps(Bin.m_quad, Bin.m_quad, 0xaa), m.getColumn<2>().m_quad));
	SimdSkinOutput::store(Bout, B);
}
}   // namespace f4m_141e55390
#pragma pop_macro("HK_MASKTOCMP_F")
