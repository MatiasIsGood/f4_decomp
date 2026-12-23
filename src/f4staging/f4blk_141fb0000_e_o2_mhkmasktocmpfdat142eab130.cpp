// src/f4staging/f4blk_141fb0000_e_o2_mhkmasktocmpfdat142eab130.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142eab130
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fbec60
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("hkVector4Comparison_maskToLastIndex")
namespace f4m_141fbec60 {
#define HK_MASKTOCMP_F DAT_142eab130
#define hkVector4Comparison_maskToLastIndex DAT_142dcab90

extern const float DAT_142eab328; // Scale from the retained component range to signed seven-bit units.
extern const hkVector4f DAT_142c67d70; // Broadcast signed-integer overflow threshold.
extern const hkIntVector DAT_142eab350; // Broadcast quantization bias for seven-bit components.

class hkaSignedQuaternion
{
public:
    static void __cdecl packSignedQuaternion24(const hkQuaternionf* quaternion, unsigned char* output);
};

// src: PC_PDB_2019 0x141fbec60
void hkaSignedQuaternion::packSignedQuaternion24(const hkQuaternionf* quaternion, unsigned char* output)
{
    const hkVector4f& components = quaternion->getImag();
    const int dropped = components.getIndexOfMaxAbsComponent<4>();
    const float scale = DAT_142eab328;
    hkVector4f scaled;
    scaled.setMul(hkSimdFloat32::fromFloat(scale), components);

    hkIntVector packed;
    const hkVector4fComparison overflow = scaled.greaterEqual(DAT_142c67d70);
    packed.m_quad = _mm_xor_si128(_mm_cvttps_epi32(scaled.getQuad()), _mm_castps_si128(overflow.m_mask));
    packed.setAddU32(packed, DAT_142eab350);
    packed.setConvertSaturateS32ToS16(packed, packed);
    packed.setConvertSaturateS16ToU8(packed, packed);

    __declspec(align(16)) hkUint32 storage[4];
    packed.store<4>(storage);
    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(storage);

    int index = dropped == 0;
    output[0] = bytes[index++];
    index += index == dropped;
    output[1] = bytes[index++];
    index += index == dropped;
    const unsigned char third = bytes[index];
    output[2] = third;

    const hkSimdFloat32 droppedComponent = components.getComponent(dropped);
    output[0] |= static_cast<unsigned char>(dropped << 7);
    output[1] |= static_cast<unsigned char>((dropped & ~1) << 6);
    const bool negative = droppedComponent.isLessZero() != 0;
    output[2] = static_cast<unsigned char>(third | (negative << 7));
}
}   // namespace f4m_141fbec60
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("hkVector4Comparison_maskToLastIndex")
