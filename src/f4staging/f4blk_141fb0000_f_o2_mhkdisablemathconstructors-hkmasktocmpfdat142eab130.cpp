// src/f4staging/f4blk_141fb0000_f_o2_mhkdisablemathconstructors-hkmasktocmpfdat142eab130.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142eab130
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" { extern __declspec(align(16)) const int DAT_142eab130[16*4]; }

// @f4 0x141fbf580
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141fbf580 {
// hkaSignedQuaternion::unpackSignedQuaternion24  // src: PC_PDB_2019 0x141fbf580
// Written after the Havok 2014.1.0 SDK (Animation/Internal/Compression/SignedQuaternion/hkaSignedQuaternion.h).
// Unpacks a quaternion stored in 24 bits: the three smallest components, 7 bits each, and the index of the largest
// one (2 bits), rebuilt from the unit length; the largest component's sign bit says whether it is negative.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first
#define HK_MASKTOCMP_F DAT_142eab130   // this unit's float comparison mask table, as the shared header asks
// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/Sse/hkSseVector4Comparison.inl: each unit holds its own
// hkVector4fComparison_maskToComparison table, declared HK_ALIGN16 (hkInt32 is int)


// src: Havok 2014.1.0 SDK, Animation/Internal/Compression/SignedQuaternion/hkaSignedQuaternion.h (the member this
// file defines); a private stand-in until include/ has the class
class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion24(const hkUint8* in, hkQuaternionf* out);
};

void hkaSignedQuaternion::unpackSignedQuaternion24(const hkUint8* in, hkQuaternionf* out)
{
    // the stored components lie in [-1/sqrt(2), 1/sqrt(2)], in 7-bit steps around res
    const hkSimdReal res = hkSimdReal::fromFloat(63.0f);
    const hkSimdReal scale = hkSimdReal::fromFloat(0.70710678f / 63.0f);

    hkInt16 quantized[3];
    quantized[0] = in[0] & 0x7f;
    quantized[1] = in[1] & 0x7f;
    quantized[2] = in[2] & 0x7f;

    const int maxi = (in[0] >> 7) | ((in[1] >> 6) & 2);

    // the three stored components go around the largest one, which is rebuilt below; iquat is 16-byte aligned as in
    // the SDK's compiled library (its source file is not shipped)
    int i = 0;
    __declspec(align(16)) hkInt32 iquat[4] = { 63, 63, 63, 63 };
    i += (i == maxi); iquat[i++] = quantized[0];
    i += (i == maxi); iquat[i++] = quantized[1];
    i += (i == maxi); iquat[i] = quantized[2];

    hkIntVector iquatv; iquatv.load<4>((const hkUint32*)&iquat[0]);

    hkVector4f quat;
    iquatv.convertS32ToF32(quat);
    quat.setSub(quat, res);
    quat.mul(scale);

    hkSimdReal maxLen = (hkSimdReal::getConstant<HK_QUADREAL_1>() - quat.lengthSquared<4>()).sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    if (in[2] & 0x80)
    {
        maxLen = -maxLen;
    }

    quat.setComponent(maxi, maxLen);
    out->m_vec = quat;
}
}   // namespace f4m_141fbf580
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141fbfc40
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141fbfc40 {
// hkaSignedQuaternion::unpackSignedQuaternion48  // src: PC_PDB_2019 0x141fbfc40
// Written after the Havok 2014.1.0 SDK (Animation/Internal/Compression/SignedQuaternion/hkaSignedQuaternion.h).
// Unpacks a quaternion stored in 48 bits: the three smallest components, 15 bits each, and the index of the largest
// one in the top bits of the first two words, rebuilt from the unit length; the third word's top bit is its sign.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first
#define HK_MASKTOCMP_F DAT_142eab130   // this unit's float comparison mask table, as the shared header asks
// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/Sse/hkSseVector4Comparison.inl: each unit holds its own
// hkVector4fComparison_maskToComparison table, declared HK_ALIGN16 (hkInt32 is int)


// src: Havok 2014.1.0 SDK, Animation/Internal/Compression/SignedQuaternion/hkaSignedQuaternion.h (the member this
// file defines); a private stand-in until include/ has the class
class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion48(const hkUint8* in8, hkQuaternionf* out);
};

void hkaSignedQuaternion::unpackSignedQuaternion48(const hkUint8* in8, hkQuaternionf* out)
{
    // the stored components lie in [-1/sqrt(2), 1/sqrt(2)], in 15-bit steps around res
    const hkSimdReal res = hkSimdReal::fromFloat(16383.0f);
    const hkSimdReal scale = hkSimdReal::fromFloat(0.70710678f / 16383.0f);

    const hkUint16* in = (const hkUint16*)in8;

    hkInt16 quantized[3];
    quantized[0] = in[0] & 0x7fff;
    quantized[1] = in[1] & 0x7fff;
    quantized[2] = in[2] & 0x7fff;

    const int maxi = ((in[0] & 0x8000) >> 15) | ((in[1] & 0x8000) >> 14);

    // the three stored components go around the largest one, which is rebuilt below; iquat is 16-byte aligned as in
    // the SDK's compiled library (its source file is not shipped)
    int i = 0;
    __declspec(align(16)) hkInt32 iquat[4] = { 0x3fff, 0x3fff, 0x3fff, 0x3fff };
    i += (i == maxi); iquat[i++] = quantized[0];
    i += (i == maxi); iquat[i++] = quantized[1];
    i += (i == maxi); iquat[i] = quantized[2];

    hkIntVector iquatv; iquatv.load<4>((const hkUint32*)&iquat[0]);

    hkVector4f quat;
    iquatv.convertS32ToF32(quat);
    quat.setSub(quat, res);
    quat.mul(scale);

    hkSimdReal maxLen = (hkSimdReal::getConstant<HK_QUADREAL_1>() - quat.lengthSquared<4>()).sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    if (in[2] & 0x8000)
    {
        maxLen = -maxLen;
    }

    quat.setComponent(maxi, maxLen);
    out->m_vec = quat;
}
}   // namespace f4m_141fbfc40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
