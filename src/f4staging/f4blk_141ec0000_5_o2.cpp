// src/f4staging/f4blk_141ec0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ec5450
namespace f4m_141ec5450 {
int64_t FUN_141ec5450(int64_t argument1)
{
  return (uint64_t)*(uint32_t *)(argument1 + 0xa0) +
         (uint64_t)
         (uint32_t)(*(int *)(argument1 + 0x90) + *(int *)(argument1 + 0x80) + *(int *)(argument1 + 0x60)) * 4
         + 0xb0;
}
}   // namespace f4m_141ec5450

// @f4 0x141ec55f0
namespace f4m_141ec55f0 {
class hkaSplineCompressedAnimation
{
private:
	static inline hkUint8 read8(const hkUint8* __restrict & dataInOut)
	{
		hkUint8 v = *dataInOut;
		dataInOut += 1;
		return v;
	}

	static inline hkUint16 read16(const hkUint8* __restrict & dataInOut)
	{
		hkUint16 v = *reinterpret_cast<const hkUint16*>(dataInOut);
		dataInOut += 2;
		return v;
	}

	// Binary search for the knot span containing u in the quantized knot vector U[0..n+p+1].
	static inline int findSpan(int n, int p, hkUint8 u, const hkUint8* U)
	{
		if (u >= U[n + 1]) return n;
		if (u <= U[0]) return p;

		int low = p;
		int high = n + 1;
		int mid = (low + high) / 2;
		while (u < U[mid] || u >= U[mid + 1])
		{
			if (u < U[mid]) high = mid;
			else low = mid;
			mid = (low + high) / 2;
		}
		return mid;
	}

	static int readKnots(const hkUint8* __restrict & dataInOut, int* __restrict _n, int* __restrict _p, hkUint8 quantizedTime, hkReal frameDuration, hkReal* __restrict U);
};

// src: PC_PDB_2019 0x141ec55f0
int hkaSplineCompressedAnimation::readKnots(const hkUint8* __restrict & dataInOut, int* __restrict _n, int* __restrict _p, hkUint8 quantizedTime, hkReal frameDuration, hkReal* __restrict U)
{
	int n = read16(dataInOut);
	int p = read8(dataInOut);
	int m = n + p + 1;

	int span = findSpan(n, p, quantizedTime, dataInOut);

	hkSimdFloat32 d;
	d.setFromFloat(frameDuration);

	int i = 0;
	for (; i < 2 * p - 3; i += 4)
	{
		hkIntVector v;
		v.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(&dataInOut[span - p + 1 + i]));
		v.setSplit8To32(v);
		hkVector4f vf;
		v.convertS32ToF32(vf);
		vf.mul(d);
		vf.store<4>(&U[i]);
	}
	for (; i < 2 * p; ++i)
	{
		hkSimdFloat32 f;
		f.setFromUint8(dataInOut[span - p + 1 + i]);
		f.mul(d);
		f.store<1>(&U[i]);
	}

	*_p = p;
	*_n = n;
	dataInOut += m + 1;
	return span;
}
}   // namespace f4m_141ec55f0

// @f4 0x141ec5930
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141ec5930 {
#define hkSse_floatTwo DAT_142db9e90
// The shared reciprocal helper reads the float-two vector at this address.
class hkaSplineCompressedAnimation {static void evaluateSimple1(float,int,float const*,hkVector4f const*,hkVector4f&);};
// src: PC_PDB_2019 0x141ec5930
void hkaSplineCompressedAnimation::evaluateSimple1(float uR,int,float const* U,hkVector4f const* P,hkVector4f& out){hkVector4f knots;knots.load<2,HK_IO_NATIVE_ALIGNED>(U);hkSimdFloat32 u=hkSimdFloat32::fromFloat(uR);hkSimdFloat32 left=u-knots.getComponent<0>();hkSimdFloat32 right=knots.getComponent<1>()-u;hkSimdFloat32 width=right+left;hkSimdFloat32 alpha;alpha.setDiv(left,width);out.setInterpolate(P[0],P[1],alpha);}
}   // namespace f4m_141ec5930
#pragma pop_macro("hkSse_floatTwo")
