// src/f4staging/f4blk_141fb0000_f_o2_mhkmaskalign-hkmasktocmpfdat142eab130.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142eab130
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fbfa10
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141fbfa10 {
#define HK_MASKTOCMP_F DAT_142eab130
#define HKMASKALIGN_SPECIAL_MEMBERS

class hkaSignedQuaternion {
public:
    static void unpackSignedQuaternion40(const unsigned char* __restrict in, hkQuaternionf* __restrict out);
};

// src: PC_PDB_2019 0x141fbfa10
void hkaSignedQuaternion::unpackSignedQuaternion40(const unsigned char* __restrict in, hkQuaternionf* __restrict out)
{
    hkVector4f constant;
    constant.setAll(hkSimdFloat32::fromFloat(2047.0f));

    hkIntVector inV;
    inV.loadNotAligned<2>(reinterpret_cast<const hkUint32*>(in));

    // Each stored component occupies 12 bits. The middle one starts mid-byte.
    hkIntVector permBytes;
    permBytes.m_quad.m128i_u32[0] = 0x00000100;
    permBytes.m_quad.m128i_u32[1] = 0x00000201;
    permBytes.m_quad.m128i_u32[2] = 0x00000403;
    permBytes.m_quad.m128i_u32[3] = 0x00000000;

    hkIntVector mask;
    mask.m_quad.m128i_u32[0] = 0x0fff;
    mask.m_quad.m128i_u32[1] = 0x0fff;
    mask.m_quad.m128i_u32[2] = 0x0fff;
    mask.m_quad.m128i_u32[3] = 0x0000;

    // Reciprocal of the product of 2047 and the square root of two.
    hkSimdFloat32 scale = hkSimdFloat32::fromFloat(0.0003454356628935784f);

    // Fill the unused lane with the bias so it becomes zero after subtraction.
    hkIntVector signmask2;
    signmask2.m_quad.m128i_u32[0] = 0;
    signmask2.m_quad.m128i_u32[1] = 0;
    signmask2.m_quad.m128i_u32[2] = 0;
    signmask2.m_quad.m128i_u32[3] = 0x07ff;

    hkIntVector permuted;
    permuted.setPermuteU8(inV, permBytes);

    hkIntVector shifted;
    shifted.setShiftRight32<4>(permuted);

    hkIntVector selected;
    selected.setSelect<hkVector4ComparisonMask::MASK_Y>(shifted, permuted);
    selected.setAnd(selected, mask);
    selected.setOr(selected, signmask2);

    hkVector4f v;
    selected.convertS32ToF32(v);
    v.sub(constant);
    v.mul(scale);

    hkSimdFloat32 dot = v.dot<4>(v);
    hkSimdFloat32 oneMinusDot = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - dot;
    hkSimdFloat32 w = oneMinusDot.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    // Bit 38 carries the sign of the reconstructed component.
    hkIntVector signmask;
    signmask.m_quad.m128i_u32[0] = 0x40;
    signmask.m_quad.m128i_u32[1] = 0x40;
    signmask.m_quad.m128i_u32[2] = 0x40;
    signmask.m_quad.m128i_u32[3] = 0x40;
    hkIntVector signBits;
    signBits.setAnd(inV, signmask);
    signBits.setBroadcast<1>(signBits);
    hkVector4fComparison signCmp = signBits.equalS32(signmask);
    w.setFlipSign(w, signCmp);

    // Bits 36 and 37 select the reconstructed component.
    hkIntVector shiftMask;
    shiftMask.m_quad.m128i_u32[0] = 0;
    shiftMask.m_quad.m128i_u32[1] = 0x30;
    shiftMask.m_quad.m128i_u32[2] = 0;
    shiftMask.m_quad.m128i_u32[3] = 0;
    hkIntVector shiftBits;
    shiftBits.setAnd(shiftMask, inV);
    shiftBits.setBroadcast<1>(shiftBits);

    hkVector4f& quaternion = out->m_vec;
    // Q14: The W case needs no permutation and writes the result directly.
    switch (shiftBits.getComponent<0>()) {
        case 0x00:
            v.setPermutation<hkVectorPermutation::WXYZ>(v);
            v.setComponent<0>(w);
            break;
        case 0x10:
            v.setPermutation<hkVectorPermutation::XWYZ>(v);
            v.setComponent<1>(w);
            break;
        case 0x20:
            v.setPermutation<hkVectorPermutation::XYWZ>(v);
            v.setComponent<2>(w);
            break;
        case 0x30:
            quaternion.setXYZ_W(v, w);
            return;
    }
    quaternion = v;
}
}   // namespace f4m_141fbfa10
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
