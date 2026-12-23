// src/f4staging/f4blk_141750000_a_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14175add0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14175add0 {
// src: Havok 2014.1 SDK Source/Common/Base/Math/Vector/hkPackedVector3.inl:24-104 (hkPackedVector3::_pack, HK_FORCE_INLINE at hkPackedVector3.h:32; generic int-vector branch), ported by hand and written directly in pack; constants bound as DAT_<addr> externs; 2^31 compare of hkIntVector::setConvertF32toS32 inlined by hand ; the out-of-line copy of _pack is written as FUN_14175add0(self, vIn) because the prelude declares _pack forceinline and the checker found no emitted body for the method
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

extern const __m128i DAT_142dc4280; // exponentMask
extern const __m128i DAT_142dc4290; // offsetCst
extern const __m128 DAT_142dc42b0; // rounding
extern const hkQuadUint DAT_142dc42d0;
static const hkUint32 hkPackedVector3_roundingCorrectionCst[4] = {0, 0, 0, 0x3f800000};
extern const __m128 DAT_142c67d70; // 2^31

void FUN_14175add0(hkPackedVector3* self, hkVector4fParameter vIn)
{
    hkIntVector iMa;
    {
        hkVector4f v; v.setXYZ_W(vIn, hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>());
        hkVector4f vRounded; vRounded.load<4>((const hkFloat32*)&DAT_142dc42b0); vRounded.mul(v);
        hkIntVector mask; mask.load<4>((const hkUint32*)&DAT_142dc4280);
        iMa.loadAsFloat32BitRepresentation(vRounded);
        iMa.setAnd(iMa, mask);
        iMa.setHorizontalMaxS32<4>(iMa);
    }
    hkVector4f correctedV;
    {
        hkIntVector iv; iv.loadAsFloat32BitRepresentation(vIn);
        hkIntVector offset; offset.load<4>((const hkUint32*)&DAT_142dc4290);
        iv.setAddU32(iv, offset);
        iv.setSubU32(iv, iMa);
        iMa.setSubU32(iMa, offset);
        iv.storeAsFloat32BitRepresentation(correctedV);
    }
    hkIntVector result;
    {
        __m128 overflow = _mm_cmpge_ps(correctedV.m_quad, DAT_142c67d70);
        result.m_quad = _mm_xor_si128(_mm_cvttps_epi32(correctedV.m_quad), _mm_castps_si128(overflow));
    }
    hkIntVector roundingCorrection; roundingCorrection.load<4>((const hkUint32*)&DAT_142dc42d0);
    result.setAddU32(result, roundingCorrection);
    int maW = iMa.getU32<3>() + hkPackedVector3_roundingCorrectionCst[3];
    self->m_values[0] = result.getU16<1>();
    self->m_values[1] = result.getU16<3>();
    self->m_values[2] = result.getU16<5>();
    self->m_values[3] = (hkUint16)(maW >> 16);
}
}   // namespace f4m_14175add0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14175aeb0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14175aeb0 {
// src: PC_PDB_2019 0x14175aeb0 (hkPackedVector8_3::_pack); body from the twin 0x14175ab70: hkPackedVector8_3::_pack generic-int-vector branch, Havok 2014.1 SDK Source/Common/Base/Math/Vector/hkPackedVector3.inl:109-166 (and :199-204 for the double overload), ported by hand; constants bound as DAT_<addr> externs

#ifndef HK_DISABLE_MATH_CONSTRUCTORS

#define HK_DISABLE_MATH_CONSTRUCTORS

#endif




extern const hkQuadUint DAT_142dc4280;

extern const hkQuadUint DAT_142dc42c0;

extern const hkQuadUint DAT_142dc42a0;

extern const hkQuadUint DAT_142dc42e0;



static const hkUint32 hkPackedVector8_3_roundingCorrectionCst[4] = {0, 0, 0, 0x7f000000};



// hkPackedVector8_3::_pack (PC_PDB_2019); the shared prelude declares it __forceinline, so the game's kept
// out-of-line copy is written as a free function on the packed vector
void FUN_14175aeb0(hkPackedVector8_3* pThis, const hkVector4f& vIn)

{

    hkIntVector iMa;

    {

        hkVector4f v; v.setXYZ_W(vIn, hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>());

        hkVector4f vRounded; vRounded.load<4>(reinterpret_cast<const hkFloat32*>(&DAT_142dc42c0)); vRounded.mul(v);

        hkIntVector mask; mask.load<4>((const hkUint32*)&DAT_142dc4280);

        iMa.loadAsFloat32BitRepresentation(vRounded);

        iMa.setAnd(iMa, mask);

        iMa.setHorizontalMaxS32<4>(iMa);

    }

    hkVector4f correctedV;

    {

        hkIntVector iv; iv.loadAsFloat32BitRepresentation(vIn);

        hkIntVector offset; offset.load<4>((const hkUint32*)&DAT_142dc42a0);

        iv.setAddU32(iv, offset);

        iv.setSubU32(iv, iMa);

        iMa.setSubU32(iMa, offset);

        iv.storeAsFloat32BitRepresentation(correctedV);

    }

    hkIntVector result; result.setConvertF32toS32(correctedV);

    hkIntVector roundingCorrection; roundingCorrection.load<4>((const hkUint32*)&DAT_142dc42e0);

    result.setAddU32(result, roundingCorrection);

    int maW = (iMa.getU32<3>() * 2) + hkPackedVector8_3_roundingCorrectionCst[3];

    pThis->m_values.m_u8[0] = result.getU8<3>();

    pThis->m_values.m_u8[1] = result.getU8<7>();

    pThis->m_values.m_u8[2] = result.getU8<11>();

    pThis->m_values.m_u8[3] = (hkUint8)(maW >> 24);

}
}   // namespace f4m_14175aeb0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
