// src/f4staging/f4blk_142010000_9_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142019c80
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_142019c80 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

class hkMonitorStream
{
public:
    static hkMonitorStream& getInstance() { return *hkMonitorStream__m_instance.getData(); }

    void addTimerCommand(const char* name)
    {
        if (m_end < m_timerLimit) {
            TimerCommand* cmd = reinterpret_cast<TimerCommand*>(m_end);
            cmd->m_command = name;
            cmd->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(cmd + 1);
        }
    }

    void addTimerListCommand(const char* name, const char* first)
    {
        if (m_end < m_timerLimit) {
            TimerListCommand* cmd = reinterpret_cast<TimerListCommand*>(m_end);
            cmd->m_command = name;
            cmd->m_firstSplit = first;
            cmd->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(cmd + 1);
        }
    }

private:
    struct TimerCommand
    {
        const char* m_command;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    struct TimerListCommand : TimerCommand
    {
        const char* m_firstSplit;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_timerLimit;
};

namespace hkaPredictiveBlockCompression
{
    // src: forwards to ScalarDecoder::decodeSingleFrame (PC_PDB_2019 0x142014200)
    const hkUint8* FUN_1420141e0(const hkUint8* data, int frame, hkInt16* values);
    // src: forwards to ScalarDecoder::decodeAdjacentFrames (PC_PDB_2019 0x142014960)
    const hkUint8* FUN_1420141f0(const hkUint8* data, int frame, hkInt16* values);
}

// src: PC_PDB_2019 0x142019bc0
__forceinline void expandParams(hkUint16& mask, hkVector4f& scale, hkVector4f& bias,
                                const hkReal*& scales, const hkReal*& biases,
                                const hkSimdFloat32& defaultScale, const hkSimdFloat32& defaultBias)
{
    __declspec(align(16)) hkReal multiplier[4];
    __declspec(align(16)) hkReal offset[4];
    for (int i = 0; i < 4; ++i) {
        if (mask & 1) {
            defaultScale.store<1>(&multiplier[i]);
            defaultBias.store<1>(&offset[i]);
        } else {
            multiplier[i] = *scales++;
            offset[i] = *biases++;
        }
        mask >>= 1;
    }
    scale.load<4>(multiplier);
    bias.load<4>(offset);
}

// src: inferred from the paired groups of four signed samples
static __forceinline void dequantizePair(const hkInt16* values,
                                          const hkVector4f& scale0, const hkVector4f& bias0,
                                          const hkVector4f& scale1, const hkVector4f& bias1,
                                          hkVector4f& first, hkVector4f& second)
{
    hkIntVector packed, lo, hi;
    packed.load<4>(reinterpret_cast<const hkUint32*>(values));
    lo.setConvertHeadS16ToS32(packed);
    hi.setConvertTailS16ToS32(packed);
    hkVector4f x, y;
    lo.convertS32ToF32(x);
    hi.convertS32ToF32(y);
    first.setAddMul(bias0, scale0, x);
    second.setAddMul(bias1, scale1, y);
}

// src: PC_PDB_2019 0x142019c80
void loadDynamicData(const hkUint8*& compressedData, int frame, bool singleFrame,
                     const hkReal*& scalePtr, const hkReal*& offsetPtr,
                     const hkUint16*& isFixedRange, hkInt16* scratchSpace,
                     hkVector4f* dequantPtr, const hkSimdFloat32& leftAlpha,
                     const hkSimdFloat32& rightAlpha)
{
    hkMonitorStream::getInstance().addTimerListCommand("LtloadDynamic", "StDecompress");
    if (singleFrame)
        compressedData = hkaPredictiveBlockCompression::FUN_1420141e0(compressedData, frame, scratchSpace);
    else
        compressedData = hkaPredictiveBlockCompression::FUN_1420141f0(compressedData, frame, scratchSpace);

    hkMonitorStream::getInstance().addTimerCommand("StDequantize");
    const hkSimdFloat32 defaultScale = hkSimdFloat32::fromFloat(1.0f / 8191.0f);
    hkSimdFloat32 defaultBias;
    defaultBias.setZero();
    // Set bits select the default range and consume no stored scale or bias.
    hkUint16 mask = *isFixedRange++;
    hkVector4f scale0, scale1, scale2, scale3;
    hkVector4f bias0, bias1, bias2, bias3;
    expandParams(mask, scale0, bias0, scalePtr, offsetPtr, defaultScale, defaultBias);
    expandParams(mask, scale1, bias1, scalePtr, offsetPtr, defaultScale, defaultBias);
    expandParams(mask, scale2, bias2, scalePtr, offsetPtr, defaultScale, defaultBias);
    expandParams(mask, scale3, bias3, scalePtr, offsetPtr, defaultScale, defaultBias);

    hkVector4f a0, a1, a2, a3;
    dequantizePair(scratchSpace, scale0, bias0, scale1, bias1, a0, a1);
    dequantizePair(scratchSpace + 8, scale2, bias2, scale3, bias3, a2, a3);
    if (!singleFrame) {
        dequantPtr[0] = a0;
        dequantPtr[1] = a1;
        dequantPtr[2] = a2;
        dequantPtr[3] = a3;

        hkVector4f b0, b1, b2, b3;
        dequantizePair(scratchSpace + 16, scale0, bias0, scale1, bias1, b0, b1);
        dequantizePair(scratchSpace + 24, scale2, bias2, scale3, bias3, b2, b3);
        dequantPtr[4] = b0;
        dequantPtr[5] = b1;
        dequantPtr[6] = b2;
        dequantPtr[7] = b3;

        // Q14: Stage all four blends in an array before storing the sampled frame.
        hkVector4f mixed[4];
        hkVector4f w0, w1;
        w0.setAll(leftAlpha);
        w1.setAll(rightAlpha);
        a0.mul(w0);
        b0.mul(w1);
        mixed[0].setAdd(a0, b0);
        a1.mul(w0);
        b1.mul(w1);
        mixed[1].setAdd(a1, b1);
        a2.mul(w0);
        b2.mul(w1);
        mixed[2].setAdd(a2, b2);
        a3.mul(w0);
        b3.mul(w1);
        mixed[3].setAdd(a3, b3);

        dequantPtr[8] = mixed[0];
        dequantPtr[9] = mixed[1];
        dequantPtr[10] = mixed[2];
        dequantPtr[11] = mixed[3];
    } else {
        dequantPtr[8] = a0;
        dequantPtr[9] = a1;
        dequantPtr[10] = a2;
        dequantPtr[11] = a3;
    }
    hkMonitorStream::getInstance().addTimerCommand("lt");
}
}   // namespace f4m_142019c80
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
