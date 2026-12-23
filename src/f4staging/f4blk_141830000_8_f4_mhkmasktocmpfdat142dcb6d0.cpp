// src/f4staging/f4blk_141830000_8_f4_mhkmasktocmpfdat142dcb6d0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142dcb6d0
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141838820
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141838820 {
#define g_vectorfConstants DAT_143828450
#define HK_MASKTOCMP_F DAT_142dcb6d0

extern const int DAT_142dcb9d0[16];
extern const int DAT_142dcbc98[4];

class hkcdSimdTree {
public:
    static void runDiagnostics();
};

// src: PC_PDB_2019 0x141838820
void hkcdSimdTree::runDiagnostics()
{
    hkIntVector values;
    values.set(1, 2, 3, 4);
    for (int test = 0; test < 16; ++test) {
        const int mask = test & 15;
        hkVector4fComparison comp;
        comp.set(static_cast<hkVector4ComparisonMask::Mask>(mask));

        hkIntVector compactedValues = values;
        hkVector4f sortKeys = hkVector4f::getConstant<HK_QUADREAL_8421>();
        sortKeys.zeroIfFalse(comp);
        {
            hkVector4f low, high, otherValues;
            hkIntVector otherIndices;
            low.setPermutation<hkVectorPermutation::XXZZ>(sortKeys);
            high.setPermutation<hkVectorPermutation::YYWW>(sortKeys);
            const hkVector4fComparison swap = low.less(high);
            otherIndices.setPermutation<hkVectorPermutation::YXWZ>(compactedValues);
            otherValues.setPermutation<hkVectorPermutation::YXWZ>(sortKeys);
            sortKeys.setSelect(swap, otherValues, sortKeys);
            compactedValues.setSelect(swap, otherIndices, compactedValues);
        }
        {
            hkVector4f low, high, otherValues;
            hkIntVector otherIndices;
            low.setPermutation<hkVectorPermutation::XYXY>(sortKeys);
            high.setPermutation<hkVectorPermutation::ZWZW>(sortKeys);
            const hkVector4fComparison swap = low.less(high);
            otherIndices.setPermutation<hkVectorPermutation::ZWXY>(compactedValues);
            otherValues.setPermutation<hkVectorPermutation::ZWXY>(sortKeys);
            sortKeys.setSelect(swap, otherValues, sortKeys);
            compactedValues.setSelect(swap, otherIndices, compactedValues);
        }
        {
            hkVector4f low, high;
            hkIntVector otherIndices;
            low.setPermutation<hkVectorPermutation::XYYW>(sortKeys);
            high.setPermutation<hkVectorPermutation::XZZW>(sortKeys);
            const hkVector4fComparison swap = low.less(high);
            otherIndices.setPermutation<hkVectorPermutation::XZYW>(compactedValues);
            compactedValues.setSelect(swap, otherIndices, compactedValues);
        }
        const int numBits = DAT_142dcb9d0[comp.getMask()];
        int numBitsCheck = 0;
        for (int temp = mask; temp; temp >>= 1) {
            if (temp & 1)
                ++numBitsCheck;
        }
        if (numBits != numBitsCheck) {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Invalid bit count";
            if (hkError::messageError(0x516d29ff, assertBuf, "DataStructures\\SimdTree\\hkcdSimdTree.cpp", 1116))
                __debugbreak();
        }
        int j = 0;
        for (int lane = 0; lane < 4; ++lane) {
            if (mask & DAT_142dcbc98[lane]) {
                const int index = compactedValues.m_quad.m128i_i32[j++];
                if (values.m_quad.m128i_i32[lane] != index) {
                    char assertBuf[512];
                    hkErrStream ostr(assertBuf, sizeof(assertBuf));
                    ostr << "Invalid element";
                    if (hkError::messageError(0x51ad29ff, assertBuf, "DataStructures\\SimdTree\\hkcdSimdTree.cpp", 1125))
                        __debugbreak();
                }
            }
        }
        if (j != numBits) {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Unmatched elements and bit count";
            if (hkError::messageError(0x54ad29ff, assertBuf, "DataStructures\\SimdTree\\hkcdSimdTree.cpp", 1130))
                __debugbreak();
        }
    }
}
}   // namespace f4m_141838820
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
