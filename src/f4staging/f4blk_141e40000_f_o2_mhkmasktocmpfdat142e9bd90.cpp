// src/f4staging/f4blk_141e40000_f_o2_mhkmasktocmpfdat142e9bd90.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142e9bd90
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" __declspec(align(16)) const int DAT_142e9bd90[16 * 4];

// @f4 0x141e4f2f0
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141e4f2f0 {
// src: PC_PDB_2019 0x141e4f2f0
// Havok Cloth dual quaternion skinning of one vertex (hclSkinOperatorCpu.cpp): blend up to four bone dual
// quaternions by their 8-bit weights, normalize by the real part, then transform the position and rotate
// the normal, tangent and bitangent (no translation for those).
// Ported from this account's matched skinVertex<Simd,Empty,Empty,Empty> (0x141e5c0f0), which built on an earlier
// exact-size draft by worker 4 of 2026-12-04. Same recipe: scalar weight conversion + setAll, hkSimdFloat32
// 1/255 local, one shared W comparison mask, position added to the rotation last.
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
	static __forceinline void store(void* __restrict out, const hkVector4f& v) { *static_cast<hkVector4f*>(out) = v; }
};

class FloatSkinOutput
{
public:
	static __forceinline void store(void* __restrict out, const hkVector4f& v)
	{
		hkFloat32* p = static_cast<hkFloat32*>(out);
		_mm_store_sd(reinterpret_cast<double*>(p), _mm_castps_pd(v.m_quad));
		_mm_store_ss(p + 2, _mm_movehl_ps(v.m_quad, v.m_quad));
	}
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
void DualQuaternionSkinning::skinVertex<FloatSkinOutput, FloatSkinOutput, FloatSkinOutput, FloatSkinOutput>(const hkUint16& numEntries, const hclSkinOperator::BoneInfluence* __restrict& inf,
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
	rotated.mul(DAT_142cbef80);
	// Q14: the normal, tangent and bitangent inputs are read into locals through their quads (the position is
	// not): their first cross products then copy the shuffled real part instead of the input, as the game does
	// (register choice only). Same recipe as this account's matched <Simd,Simd,Float,Float> (0x141e59280).
	hkVector4f normal; normal.m_quad = Nin.m_quad;
	hkVector4f tN; tN.setCross(rr, normal);
	tN.addMul(normal, getMaskedComponent(wMask, rr));
	hkVector4f rotatedN; rotatedN.setCross(rr, tN);
	rotatedN.mul(DAT_142cbef80);
	rotatedN.add(normal);
	hkVector4f tangent; tangent.m_quad = Tin.m_quad;
	hkVector4f tT; tT.setCross(rr, tangent);
	tT.addMul(tangent, getMaskedComponent(wMask, rr));
	hkVector4f rotatedT; rotatedT.setCross(rr, tT);
	rotatedT.mul(DAT_142cbef80);
	rotatedT.add(tangent);
	hkVector4f bitangent; bitangent.m_quad = Bin.m_quad;
	hkVector4f tB; tB.setCross(rr, bitangent);
	tB.addMul(bitangent, getMaskedComponent(wMask, rr));
	hkVector4f rotatedB; rotatedB.setCross(rr, tB);
	rotatedB.mul(DAT_142cbef80);
	rotatedB.add(bitangent);
	// Q14: the cross of the two quaternions written out (same operations as hkVector4f::setCross): the game then
	// multiplies the shuffled real part by qd in place.
	const hkQuadFloat32 transDiff = _mm_sub_ps(_mm_mul_ps(rr.m_quad, _mm_shuffle_ps(qd.m_quad, qd.m_quad, _MM_SHUFFLE(3,0,2,1))), _mm_mul_ps(qd.m_quad, _mm_shuffle_ps(rr.m_quad, rr.m_quad, _MM_SHUFFLE(3,0,2,1))));
	hkVector4f trans; trans.m_quad = _mm_shuffle_ps(transDiff, transDiff, _MM_SHUFFLE(3,0,2,1));
	trans.subMul(rr, getMaskedComponent(wMask, rd));
	trans.addMul(rd, getMaskedComponent(wMask, rr));
	trans.mul(DAT_142cbef80);
	rotated.add(Pin);
	hkVector4f P; P.setAdd(trans, rotated); FloatSkinOutput::store(Pout, P);
	FloatSkinOutput::store(Nout, rotatedN);
	FloatSkinOutput::store(Tout, rotatedT);
	FloatSkinOutput::store(Bout, rotatedB);
}
}   // namespace f4m_141e4f2f0
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e4f8d0
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141e4f8d0 {
// src: PC_PDB_2019 0x141e4f8d0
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

class FloatSkinOutput
{
public:
	static __forceinline void store(void* __restrict out, const hkVector4f& v)
	{
		hkFloat32* p = static_cast<hkFloat32*>(out);
		_mm_store_sd(reinterpret_cast<double*>(p), _mm_castps_pd(v.m_quad));
		_mm_store_ss(p + 2, _mm_movehl_ps(v.m_quad, v.m_quad));
	}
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
	hkVector4f w; auto kTmp4 = b->m_weight; w.setAll(hkFloat32(kTmp4));
	w.mul(inv255);
	return w;
}

template <>
void LinearBlendSkinning::skinVertex<FloatSkinOutput, FloatSkinOutput, FloatSkinOutput, FloatSkinOutput>(const hkUint16& numEntries, const hclSkinOperator::BoneInfluence* __restrict& inf,
	const void* __restrict bones, const hkVector4f& Pin, const hkVector4f& Nin, const hkVector4f& Tin,
	const hkVector4f& Bin, void* __restrict Pout, void* __restrict Nout, void* __restrict Tout, void* __restrict Bout)
{
	const hkMatrix4f* __restrict mats = static_cast<const hkMatrix4f*>(bones);
	hkSimdFloat32 inv255; inv255.m_real = DAT_142e9bf00.m_quad;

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
			const hkMatrix4f* b0 = &mats[inf->m_boneIndex]; const hclSkinOperator::BoneInfluence* i0 = inf; inf++;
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
			const hkMatrix4f* b0 = &mats[inf->m_boneIndex]; const hclSkinOperator::BoneInfluence* i0 = inf; inf++;
			const hkMatrix4f* b1 = &mats[inf->m_boneIndex]; const hclSkinOperator::BoneInfluence* i1 = inf; inf++;
			const hclSkinOperator::BoneInfluence* i2 = inf; const hkMatrix4f* b2 = &mats[inf->m_boneIndex]; inf++;
			const hkMatrix4f* b3 = &mats[inf->m_boneIndex]; const hclSkinOperator::BoneInfluence* i3 = inf; inf++;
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
			const hkMatrix4f* b1 = &mats[inf->m_boneIndex]; const hclSkinOperator::BoneInfluence* i1 = inf; inf++;
			const hclSkinOperator::BoneInfluence* i2 = inf; const hkMatrix4f* b2 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i3 = inf; const hkMatrix4f* b3 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i4 = inf; const hkMatrix4f* b4 = &mats[inf->m_boneIndex]; inf++;
			const hkVector4f w0 = getWeight(i0, inv255);
			const hkVector4f w1 = getWeight(i1, inv255);
			const hkVector4f w2 = getWeight(i2, inv255);
			const hkVector4f w3 = getWeight(i3, inv255);
			const hkVector4f w4 = getWeight(i4, inv255);
			m.setMul(w0.getComponent<0>(), *b0);
			hkMatrix4f t1; hkMatrix4f t2;
			t1.setMul(w1.getComponent<0>(), *b1); t2.setMul(w2.getComponent<0>(), *b2);
			hkMatrix4f t3; hkMatrix4f t4;
			t3.setMul(w3.getComponent<0>(), *b3); t4.setMul(w4.getComponent<0>(), *b4);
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
			const hkMatrix4f* b5 = &mats[inf->m_boneIndex]; const hclSkinOperator::BoneInfluence* i5 = inf; inf++;
			const hkVector4f w0 = getWeight(i0, inv255);
			const hkVector4f w1 = getWeight(i1, inv255);
			const hkVector4f w2 = getWeight(i2, inv255);
			const hkVector4f w3 = getWeight(i3, inv255);
			const hkVector4f w4 = getWeight(i4, inv255);
			const hkVector4f w5 = getWeight(i5, inv255);
			m.setMul(w0.getComponent<0>(), *b0);
			hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), *b1);
			hkMatrix4f t2; hkMatrix4f t3;
			t2.setMul(w2.getComponent<0>(), *b2); t3.setMul(w3.getComponent<0>(), *b3);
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
			const hclSkinOperator::BoneInfluence* i3 = inf; const hkMatrix4f* b3 = &mats[inf->m_boneIndex]; inf++;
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
			hkMatrix4f t5; hkMatrix4f t6;
			t5.setMul(w5.getComponent<0>(), *b5); t6.setMul(w6.getComponent<0>(), *b6);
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
			const hkMatrix4f* b2 = &mats[inf->m_boneIndex]; const hclSkinOperator::BoneInfluence* i2 = inf; inf++;
			const hclSkinOperator::BoneInfluence* i3 = inf; const hkMatrix4f* b3 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i4 = inf; const hkMatrix4f* b4 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i5 = inf; const hkMatrix4f* b5 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i6 = inf; const hkMatrix4f* b6 = &mats[inf->m_boneIndex]; inf++;
			const hclSkinOperator::BoneInfluence* i7 = inf; const hkMatrix4f* b7 = &mats[inf->m_boneIndex]; inf++;
			const hkVector4f w0 = getWeight(i0, inv255);
			const hkVector4f w1 = getWeight(i1, inv255);
			const hkVector4f w2 = getWeight(i2, inv255);
			auto* pTmp4 = &i3;
			const hkVector4f w3 = getWeight(*pTmp4, inv255);
			const hkVector4f w4 = getWeight(i4, inv255);
			const hkVector4f w5 = getWeight(i5, inv255);
			const hkVector4f w6 = getWeight(i6, inv255);
			const hkVector4f w7 = getWeight(i7, inv255);
			m.setMul(w0.getComponent<0>(), *b0);
			hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), *b1);
			hkMatrix4f t2; t2.setMul(w2.getComponent<0>(), *b2);
			hkMatrix4f t3; t3.setMul(w3.getComponent<0>(), *b3);
			hkMatrix4f t4; auto* pTmp1 = &w4; t4.setMul(pTmp1->getComponent<0>(), *b4);
			hkMatrix4f t5; t5.setMul(w5.getComponent<0>(), *b5);
			hkMatrix4f t6; auto* pTmp5 = &w6; t6.setMul(pTmp5->getComponent<0>(), *b6);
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
	m.transformDirection(Nin, N);
	m.transformDirection(Tin, T);
	m.transformDirection(Bin, B);
	FloatSkinOutput::store(Pout, P);
	FloatSkinOutput::store(Nout, N);
	FloatSkinOutput::store(Tout, T);
	FloatSkinOutput::store(Bout, B);
}
}   // namespace f4m_141e4f8d0
#pragma pop_macro("HK_MASKTOCMP_F")
