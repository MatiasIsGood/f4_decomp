#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450
#include "hkPlanarPrelude.h"


extern __declspec(align(16)) const hkUint32 DAT_142dba810[4];
extern __declspec(align(16)) const hkUint32 DAT_142dba820[4];

// src: PC_PDB_2019 0x1414d2fd0
void FUN_1417545b0(hkQuaternionfParameter qi, hkRotationf& rotationOut)
{

	;


	const hkQuadFloat32 xyzw = qi.m_vec.m_quad;
	const hkQuadFloat32 xyzw2 = _mm_add_ps(xyzw,xyzw);



	hkQuadFloat32 tmp2 = _mm_shuffle_ps(xyzw, xyzw, (((1) << 6) | ((0) << 4) | ((0) << 2) | ((1))));
	hkQuadFloat32 tmp3 = _mm_shuffle_ps(xyzw2, xyzw2, (((2) << 6) | ((2) << 4) | ((1) << 2) | ((1))) );
	tmp2 = _mm_mul_ps(tmp2,tmp3);

	hkQuadFloat32 tmp4 = _mm_shuffle_ps(xyzw, xyzw, (((3) << 6) | ((3) << 4) | ((3) << 2) | ((2))) );
	hkQuadFloat32 tmp5 = _mm_shuffle_ps(xyzw2, xyzw2, (((0) << 6) | ((1) << 4) | ((2) << 2) | ((2))) );
	tmp4 = _mm_mul_ps(tmp4,tmp5);

	hkQuadFloat32 tmp1 = _mm_mul_ss( xyzw, xyzw2 );


	hkQuadFloat32 tmp6 = g_vectorfConstants[HK_QUADREAL_1000];
	tmp6 = _mm_sub_ss( tmp6, tmp1 );
	tmp6 = _mm_sub_ss( tmp6, tmp2 );


	tmp2 = _mm_xor_ps ( tmp2, *(const hkQuadFloat32*)&DAT_142dba810 );
	tmp4 = _mm_xor_ps ( tmp4, *(const hkQuadFloat32*)&DAT_142dba820 );
	tmp4 = _mm_add_ss ( tmp4, g_vectorfConstants[HK_QUADREAL_1000]);
	tmp3 = _mm_sub_ps(tmp4,tmp2);
	rotationOut.setColumn<0>((const hkVector4f&)tmp3);


	tmp2 = _mm_move_ss( tmp2, tmp1 );
	tmp4 = _mm_xor_ps ( tmp4, *(const hkQuadFloat32*)&DAT_142dba810 );
	tmp4 = _mm_sub_ps(tmp4,tmp2);
	tmp4 = _mm_shuffle_ps(tmp4, tmp4, (((2) << 6) | ((3) << 4) | ((0) << 2) | ((1))) );
	rotationOut.setColumn<1>((const hkVector4f&)tmp4);


	tmp3 = _mm_movehl_ps( tmp3, tmp4 );
	tmp3 = _mm_shuffle_ps(tmp3,tmp6, (((2) << 6) | ((0) << 4) | ((3) << 2) | ((1))) );
	rotationOut.setColumn<2>((const hkVector4f&)tmp3);
}
