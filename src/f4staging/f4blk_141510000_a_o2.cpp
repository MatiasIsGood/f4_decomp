// src/f4staging/f4blk_141510000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x14151a8f0
namespace f4m_14151a8f0 {
static inline void Help_1(__m128& v1019, __m128& v1018, __m128& v1020, __m128& v1021)
{
    v1019 = (__m128)(v1018);
    v1020 = (__m128)(v1018);
    v1021 = _mm_shuffle_ps(v1019, v1018, (int)85);
}

__forceinline void Help_2(__int64& v1005, __int64& v1003, __int64& v1015, __int64& v1002, __int64& v1016, __m128& v1017, __m128& v1001, __m128& v1018, __m128& v1019, __m128& v1020, __m128& v1021, __m128& v1022, __m128& v1023, __m128& v1024, __m128& v1025, float& t5001, float& t5002, __m128& v1014, unsigned int& v1006)
{
    if (v1005 < v1003) {
        v1015 = (__int64)(v1002 + (__int64)16);
        v1016 = (__int64)(v1003 - (__int64)1);
        do {
            v1017 = (__m128)(v1001);
            v1018 = _mm_mul_ps(v1017, *(__m128*)((char*)(v1015)));
            Help_1(v1019, v1018, v1020, v1021);
            v1022 = _mm_shuffle_ps(v1020, v1018, (int)0);
            v1023 = _mm_shuffle_ps(v1018, v1018, (int)170);
            v1024 = _mm_add_ps(v1021, v1022);
            v1025 = _mm_add_ps(v1024, v1023);
            t5001 = _mm_cvtss_f32(v1025);
            t5002 = _mm_cvtss_f32(v1014);
            if (_mm_ucomigt_ss(v1025, v1014)) {
                v1006 = (unsigned int)((unsigned int)(v1005));
                v1014 = (__m128)(v1025);
            }
            v1005 = (unsigned int)((unsigned int)(v1005) + (int)1);
            v1015 = (__int64)(v1015 + (__int64)16);
            v1016 = (__int64)(v1016 - (__int64)1);
        } while (v1016 != (__int64)0);
    }
}

__int64 FUN_14151a8f0(__int64 a0, __int64 a1, __int64 a2)
{
    __m128 v1001;
    __int64 v1002;
    __int64 v1003;
    __m128 v1004;
    __int64 v1005;
    unsigned int v1006;
    __m128 v1007;
    __m128 v1008;
    __m128 v1009;
    __m128 v1012;
    __m128 v1013;
    __m128 v1014;
    __int64 v1015;
    __int64 v1016;
    __m128 v1017;
    __m128 v1018;
    __m128 v1019;
    __m128 v1020;
    __m128 v1021;
    __m128 v1022;
    __m128 v1023;
    __m128 v1024;
    float t5002;
    __int64 v1026;
    __int64 v1027;
    __m128 v1025;
    {
      float t5001;
      __m128 v1028;
      v1004 = (__m128)(*(__m128*)((char*)((__int64)(a1))));
      v1001 = (__m128)(v1004);
      v1002 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
      v1003 = (__int64)(*(int*)((char*)((__int64)(a0)) + 8));
      v1005 = (unsigned int)((int)1);
      v1006 = (unsigned int)((unsigned int)0);
      v1007 = _mm_mul_ps(v1004, *(__m128*)((char*)(v1002)));
      v1008 = (__m128)(v1007);
      v1009 = (__m128)(v1007);
      __m128 v1010;
      v1010 = _mm_shuffle_ps(v1008, v1007, (int)85);
      __m128 v1011 = _mm_shuffle_ps(v1009, v1007, (int)0);
      v1012 = _mm_shuffle_ps(v1007, v1007, (int)170);
      v1013 = _mm_add_ps(v1010, v1011);
      v1014 = _mm_add_ps(v1013, v1012);
      Help_2(v1005, v1003, v1015, v1002, v1016, v1017, v1001, v1018, v1019, v1020, v1021, v1022, v1023, v1024, v1025, t5001, t5002, v1014, v1006);
      v1026 = (__int64)((int)(v1006));
      v1027 = (__int64)(v1026 + v1026);
      v1028 = (__m128)(*(__m128*)((char*)(v1002) + (v1027)*8));
      *(__m128*)((char*)((__int64)(a2))) = (__m128)(v1028);
    }
    return (__int64)(v1027);
}
}   // namespace f4m_14151a8f0

// @f4 0x14151a980
namespace f4m_14151a980 {
// src: PC_PDB_2019 0x14151a980

class hkVector4f
{
public:
	__m128 m_quad;

	void setZero() { m_quad = _mm_setzero_ps(); }
};

class hkcdVertex : public hkVector4f
{
};

class hkTransformf
{
public:
	hkVector4f m_rotation[3];
	hkVector4f m_translation;
};

class hkcdGsk_Vector4Shape
{
public:
	void getSupportingVertex(const hkVector4f& direction, hkcdVertex& vertexOut) const;
};

class RayCastTarget
{
public:
	void FUN_14151a980(void const* shapeA, const hkVector4f& directionA, void const* shapeB,
	                   const hkTransformf& aTb, hkcdVertex* vertexAinAOut, hkcdVertex* vertexBinBOut,
	                   hkVector4f* vertexBinAout) const;
};

void RayCastTarget::FUN_14151a980(void const* shapeA, const hkVector4f& directionA, void const* shapeB,
                                  const hkTransformf& aTb, hkcdVertex* vertexAinAOut, hkcdVertex* vertexBinBOut,
                                  hkVector4f* vertexBinAout) const
{
	vertexBinBOut->setZero();
	vertexBinAout->setZero();
	static_cast<const hkcdGsk_Vector4Shape*>(shapeA)->getSupportingVertex(directionA, *vertexAinAOut);
}
}   // namespace f4m_14151a980
