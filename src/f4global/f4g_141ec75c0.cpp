#include "f4_common.h"
#include <xmmintrin.h>

class hkVector4f;
extern const hkVector4f DAT_143828480;  // (1,1,1,1)

class hkVector4f
{
public:
	void setZero() { m_quad = _mm_setzero_ps(); }
	float getComponent0() const { return _mm_cvtss_f32(m_quad); }
	__m128 m_quad;
};

class hkaSplineCompressedAnimation
{
public:
	template <int N> void sampleScale(float time, unsigned char quantizedTime, unsigned char mask, const unsigned char*& dataInOut, hkVector4f& out) const;

private:
	template <int N> void readNURBSCurve(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime, float frameDuration, float u, unsigned char mask, const hkVector4f& I, hkVector4f& out) const;

public:
	uint8_t unk00[0x50];
	float m_frameDuration;  // 50
};

// src: PC_PDB_2019 0x141ec75c0
template <>
void hkaSplineCompressedAnimation::sampleScale<0>(float time, unsigned char quantizedTime, unsigned char mask, const unsigned char*& dataInOut, hkVector4f& out) const
{
	if (!mask)
		out = DAT_143828480;
	else
		readNURBSCurve<0>(const_cast<const unsigned char* __restrict&>(dataInOut), quantizedTime, m_frameDuration, time, mask, DAT_143828480, out);
	dataInOut = reinterpret_cast<const unsigned char*>((reinterpret_cast<uintptr_t>(dataInOut) + 3) & ~static_cast<uintptr_t>(3));
}
