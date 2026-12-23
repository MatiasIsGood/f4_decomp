// src/f4staging/f4blk_141b00000_1_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include <stdarg.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

// @f4 0x141b0101c
namespace f4m_141b0101c {
// src: PC_PDB_2019 0x141b0101c BubbleSort (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code (xapobase.obj), Visual C++ 2005 SP1 /O1 /MD (kit route). Static in the PDB.

void BubbleSort(float* rgfltInp, int* rgiInMap, int cNum)
{
    bool fSwapped;
    do {
        fSwapped = false;
        for (int i = 0; i < cNum - 1; i++) {
            if (rgfltInp[i] > rgfltInp[i + 1]) {
                std::swap(rgfltInp[i], rgfltInp[i + 1]);
                std::swap(rgiInMap[i], rgiInMap[i + 1]);
                fSwapped = true;
            }
        }
    } while (fSwapped);
}
}   // namespace f4m_141b0101c

// @f4 0x141b0109c
#pragma push_macro("FALSE")
#pragma push_macro("TRUE")
#pragma push_macro("WAVE_FORMAT_EXTENSIBLE")
namespace f4m_141b0109c {
typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
#define FALSE 0
#define TRUE 1
#define WAVE_FORMAT_EXTENSIBLE 0xFFFE

#pragma pack(push, 1)
typedef struct tWAVEFORMATEX
{
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
} WAVEFORMATEX;

struct WAVEFORMATEXTENSIBLE
{
    WAVEFORMATEX Format;
    union
    {
        WORD wValidBitsPerSample;
        WORD wSamplesPerBlock;
        WORD wReserved;
    } Samples;
    DWORD dwChannelMask;
    DWORD SubFormatData1;
    WORD SubFormatData2;
    WORD SubFormatData3;
    BYTE SubFormatData4[8];
};
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace
{

// src: reasoned name (sits among the wave format helpers of this namespace)
// A format without a channel mask is accepted; otherwise the mask needs one bit per channel.
BOOL IsValidChannelMask(const WAVEFORMATEX* pFormat)
{
    BOOL isValid = TRUE;
    if (pFormat->cbSize < sizeof(WAVEFORMATEXTENSIBLE) - sizeof(WAVEFORMATEX))
    {
        isValid = FALSE;
    }
    else
    {
        DWORD mask = reinterpret_cast<const WAVEFORMATEXTENSIBLE*>(pFormat)->dwChannelMask;
        if (mask != 0)
        {
        WORD bits = 0;
        while (mask != 0)
        {
            ++bits;
            mask &= mask - 1;
        }
        if (bits != pFormat->nChannels)
            isValid = FALSE;
        }
    }
    return isValid;
}

}
}   // namespace f4m_141b0109c
#pragma pop_macro("FALSE")
#pragma pop_macro("TRUE")
#pragma pop_macro("WAVE_FORMAT_EXTENSIBLE")

// @f4 0x141b010d4
#pragma push_macro("FALSE")
#pragma push_macro("TRUE")
#pragma push_macro("WAVE_FORMAT_EXTENSIBLE")
namespace f4m_141b010d4 {
typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
#define FALSE 0
#define TRUE 1
#define WAVE_FORMAT_EXTENSIBLE 0xFFFE

#pragma pack(push, 1)
typedef struct tWAVEFORMATEX
{
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
} WAVEFORMATEX;

struct WAVEFORMATEXTENSIBLE
{
    WAVEFORMATEX Format;
    union
    {
        WORD wValidBitsPerSample;
        WORD wSamplesPerBlock;
        WORD wReserved;
    } Samples;
    DWORD dwChannelMask;
    DWORD SubFormatData1;
    WORD SubFormatData2;
    WORD SubFormatData3;
    BYTE SubFormatData4[8];
};
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace
{

// src: reasoned name (sits among the wave format helpers of this namespace)
BOOL IsValidWmaWaveFormat(const WAVEFORMATEX* pFormat)
{
    BOOL isValid = TRUE;
    if (pFormat->wBitsPerSample != 16)
        isValid = FALSE;
    if (pFormat->wFormatTag == WAVE_FORMAT_EXTENSIBLE)
    {
        if (reinterpret_cast<const WAVEFORMATEXTENSIBLE*>(pFormat)->Samples.wValidBitsPerSample != 16)
            isValid = FALSE;
    }
    if (pFormat->nBlockAlign == 0)
        isValid = FALSE;
    if (pFormat->nAvgBytesPerSec == 0)
        isValid = FALSE;
    return isValid;
}

}
}   // namespace f4m_141b010d4
#pragma pop_macro("FALSE")
#pragma pop_macro("TRUE")
#pragma pop_macro("WAVE_FORMAT_EXTENSIBLE")

// @f4 0x141b0110c
#pragma push_macro("FALSE")
#pragma push_macro("TRUE")
namespace f4m_141b0110c {
typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
#define FALSE 0
#define TRUE 1

#pragma pack(push, 1)
typedef struct tWAVEFORMATEX
{
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
} WAVEFORMATEX;

struct XMA2WAVEFORMATEX
{
    WAVEFORMATEX wfx;
    WORD NumStreams;
    DWORD ChannelMask;
    DWORD SamplesEncoded;
    DWORD BytesPerBlock;
    DWORD PlayBegin;
    DWORD PlayLength;
    DWORD LoopBegin;
    DWORD LoopLength;
    BYTE LoopCount;
    BYTE EncoderVersion;
    WORD BlockCount;
};
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace
{

// src: reasoned name (sits next to IsValidXmaWaveFormat and checks the XMA2 fields)
BOOL IsValidXma2WaveFormat(const WAVEFORMATEX* pFormat)
{
    const XMA2WAVEFORMATEX* pXma2 = reinterpret_cast<const XMA2WAVEFORMATEX*>(pFormat);
    BOOL isValid = TRUE;
    if (pFormat->nBlockAlign != pFormat->nChannels * 2)
        isValid = FALSE;
    if (pFormat->wBitsPerSample != 16)
        isValid = FALSE;
    if (pFormat->cbSize != sizeof(XMA2WAVEFORMATEX) - sizeof(WAVEFORMATEX))
    {
        isValid = FALSE;
    }
    else
    {
        if (pXma2->EncoderVersion < 3)
            isValid = FALSE;
        if (pXma2->BlockCount == 0)
            isValid = FALSE;
        if (pXma2->BytesPerBlock == 0 || pXma2->BytesPerBlock > 0x7ff800)
            isValid = FALSE;
        DWORD mask = pXma2->ChannelMask;
        if (mask != 0)
        {
            WORD bits = 0;
            do
            {
                ++bits;
                mask &= mask - 1;
            } while (mask != 0);
            if (bits != pFormat->nChannels)
                isValid = FALSE;
        }
        if (pXma2->NumStreams != (pFormat->nChannels + 1) / 2)
            isValid = FALSE;
        if (pXma2->PlayBegin + pXma2->PlayLength > pXma2->SamplesEncoded)
            isValid = FALSE;
        if (pXma2->LoopBegin + pXma2->LoopLength > pXma2->SamplesEncoded)
            isValid = FALSE;
    }
    return isValid;
}

}
}   // namespace f4m_141b0110c
#pragma pop_macro("FALSE")
#pragma pop_macro("TRUE")

// @f4 0x141b011c8
namespace f4m_141b011c8 {
// src: PC_PDB_2019 0x141b011c8 XAPOBaseWaveHlpNameSpace::IsValidXmaWaveFormat(pFormat)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD. Stand-in layouts.

#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
struct XMASTREAMFORMAT { uint32_t PseudoBytesPerSec; uint32_t SampleRate; uint32_t LoopStart; uint32_t LoopEnd; uint8_t SubframeData; uint8_t Channels; uint16_t ChannelMask; };
struct XMAWAVEFORMAT { uint16_t FormatTag; uint16_t BitsPerSample; uint16_t EncodeOptions; uint16_t LargestSkip; uint16_t NumStreams; uint8_t LoopCount; uint8_t Version; XMASTREAMFORMAT XmaStreams[1]; };
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace {
int IsValidXmaWaveFormat(const tWAVEFORMATEX* pFormat)
{
    int result;
    if (pFormat->cbSize < 0x20) {
        result = 0;
    } else {
        const XMAWAVEFORMAT* pXma = (const XMAWAVEFORMAT*)pFormat;
        result = 1;
        if (pXma->BitsPerSample != 0x10) result = 0;
        if (pXma->Version != 2) result = 0;
        if (pXma->NumStreams == 0) result = 0;
        uint32_t rate = pXma->XmaStreams[0].SampleRate;
        if (rate == 0) result = 0;
        for (int i = 0; i < pXma->NumStreams; i++) {
            const XMASTREAMFORMAT* s = &pXma->XmaStreams[i];
            if (s->SampleRate != rate) result = 0;
            if ((s->SubframeData & 0xf) > 4) result = 0;
            if ((s->SubframeData & 0xf0) > 0x30) result = 0;
            if (s->Channels != 1 && s->Channels != 2) result = 0;
            uint16_t m = s->ChannelMask;
            if (m != 0) {
                uint16_t n = 0;
                for (; m != 0; m &= m - 1) n++;
                if (n != s->Channels) result = 0;
            }
        }
    }
    return result;
}
}
}   // namespace f4m_141b011c8

// @f4 0x141b01288
#pragma push_macro("FALSE")
#pragma push_macro("TRUE")
namespace f4m_141b01288 {
typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
#define FALSE 0
#define TRUE 1

#pragma pack(push, 1)
typedef struct tWAVEFORMATEX
{
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
} WAVEFORMATEX;

struct ADPCMCOEFSET
{
    short iCoef1;
    short iCoef2;
};

struct ADPCMWAVEFORMAT
{
    WAVEFORMATEX wfx;
    WORD wSamplesPerBlock;
    WORD wNumCoef;
    ADPCMCOEFSET aCoef[7];
};
#pragma pack(pop)

extern const short DAT_142e0a088[7];
extern const short DAT_142e0a098[7];

namespace XAPOBaseWaveHlpNameSpace
{

// src: reasoned name (sits among the wave format helpers and checks the ADPCM fields)
BOOL IsValidAdpcmWaveFormat(const WAVEFORMATEX* pFormat)
{
    const ADPCMWAVEFORMAT* pAdpcm = reinterpret_cast<const ADPCMWAVEFORMAT*>(pFormat);
    BOOL isValid = TRUE;
    if (pFormat->nChannels != 1 && pFormat->nChannels != 2)
        isValid = FALSE;
    if (pFormat->wBitsPerSample != 4)
        isValid = FALSE;
    if (pFormat->cbSize != 32)
        isValid = FALSE;
    if (isValid)
    {
        if (pAdpcm->wNumCoef != 7)
        {
            isValid = FALSE;
        }
        else
        {
            for (int i = 0; i < 7; ++i)
            {
                if (pAdpcm->aCoef[i].iCoef1 != DAT_142e0a088[i])
                    isValid = FALSE;
                if (pAdpcm->aCoef[i].iCoef2 != DAT_142e0a098[i])
                    isValid = FALSE;
            }
        }
        if (pAdpcm->wSamplesPerBlock != (pFormat->nBlockAlign - 7 * pFormat->nChannels) * 8 / (4 * pFormat->nChannels) + 2)
            isValid = FALSE;
        if (pAdpcm->wSamplesPerBlock == 0)
            isValid = FALSE;
    }
    return isValid;
}

}
}   // namespace f4m_141b01288
#pragma pop_macro("FALSE")
#pragma pop_macro("TRUE")

// @f4 0x141b01344
#pragma push_macro("FALSE")
#pragma push_macro("TRUE")
#pragma push_macro("WAVE_FORMAT_EXTENSIBLE")
namespace f4m_141b01344 {
typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
#define FALSE 0
#define TRUE 1
#define WAVE_FORMAT_EXTENSIBLE 0xFFFE

#pragma pack(push, 1)
typedef struct tWAVEFORMATEX
{
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
} WAVEFORMATEX;

struct WAVEFORMATEXTENSIBLE
{
    WAVEFORMATEX Format;
    union
    {
        WORD wValidBitsPerSample;
        WORD wSamplesPerBlock;
        WORD wReserved;
    } Samples;
    DWORD dwChannelMask;
    DWORD SubFormatData1;
    WORD SubFormatData2;
    WORD SubFormatData3;
    BYTE SubFormatData4[8];
};
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace
{

// src: reasoned name (sits among the wave format helpers of this namespace)
BOOL IsValidFloatWaveFormat(const WAVEFORMATEX* pFormat)
{
    BOOL isValid = TRUE;
    if (pFormat->wBitsPerSample != 32)
        isValid = FALSE;
    if (pFormat->wFormatTag == WAVE_FORMAT_EXTENSIBLE)
    {
        const WAVEFORMATEXTENSIBLE* pExtensible = reinterpret_cast<const WAVEFORMATEXTENSIBLE*>(pFormat);
        if (pExtensible->Samples.wValidBitsPerSample != 32 && pExtensible->Samples.wValidBitsPerSample != 0)
            isValid = FALSE;
    }
    if (pFormat->nBlockAlign != pFormat->nChannels * pFormat->wBitsPerSample / 8)
        isValid = FALSE;
    if (pFormat->nAvgBytesPerSec != pFormat->nSamplesPerSec * pFormat->nBlockAlign)
        isValid = FALSE;
    return isValid;
}

}
}   // namespace f4m_141b01344
#pragma pop_macro("FALSE")
#pragma pop_macro("TRUE")
#pragma pop_macro("WAVE_FORMAT_EXTENSIBLE")

// @f4 0x141b013a4
#pragma push_macro("FALSE")
#pragma push_macro("TRUE")
#pragma push_macro("WAVE_FORMAT_EXTENSIBLE")
namespace f4m_141b013a4 {
typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
#define FALSE 0
#define TRUE 1
#define WAVE_FORMAT_EXTENSIBLE 0xFFFE

#pragma pack(push, 1)
typedef struct tWAVEFORMATEX
{
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
} WAVEFORMATEX;

struct WAVEFORMATEXTENSIBLE
{
    WAVEFORMATEX Format;
    union
    {
        WORD wValidBitsPerSample;
        WORD wSamplesPerBlock;
        WORD wReserved;
    } Samples;
    DWORD dwChannelMask;
    DWORD SubFormatData1;
    WORD SubFormatData2;
    WORD SubFormatData3;
    BYTE SubFormatData4[8];
};
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace
{

// src: reasoned name (sits among the wave format helpers of this namespace)
BOOL IsValidPcmWaveFormat(const WAVEFORMATEX* pFormat)
{
    BOOL isValid = TRUE;
    if (pFormat->wBitsPerSample != 8 && pFormat->wBitsPerSample != 16 && pFormat->wBitsPerSample != 24 &&
        pFormat->wBitsPerSample != 32)
        isValid = FALSE;
    if (pFormat->wFormatTag == WAVE_FORMAT_EXTENSIBLE)
    {
        const WAVEFORMATEXTENSIBLE* pExtensible = reinterpret_cast<const WAVEFORMATEXTENSIBLE*>(pFormat);
        if (pExtensible->Samples.wValidBitsPerSample != 0 && pExtensible->Samples.wValidBitsPerSample != 8 &&
            pExtensible->Samples.wValidBitsPerSample != 16 && pExtensible->Samples.wValidBitsPerSample != 20 &&
            pExtensible->Samples.wValidBitsPerSample != 24 && pExtensible->Samples.wValidBitsPerSample != 32)
            isValid = FALSE;
        if (pExtensible->Samples.wValidBitsPerSample > pFormat->wBitsPerSample)
            isValid = FALSE;
    }
    if (pFormat->nBlockAlign != pFormat->nChannels * pFormat->wBitsPerSample / 8)
        isValid = FALSE;
    if (pFormat->nAvgBytesPerSec != pFormat->nSamplesPerSec * pFormat->nBlockAlign)
        isValid = FALSE;
    return isValid;
}

}
}   // namespace f4m_141b013a4
#pragma pop_macro("FALSE")
#pragma pop_macro("TRUE")
#pragma pop_macro("WAVE_FORMAT_EXTENSIBLE")

// @f4 0x141b01454
namespace f4m_141b01454 {
// DirectX SDK XMA 1 stream and file headers.
struct XmaStreamFormat
{
    uint32_t pseudoBytesPerSecond, sampleRate, loopStart, loopEnd;
    uint8_t subframeData, channels;
    uint16_t channelMask;
};
struct XmaWaveFormat
{
    uint16_t formatTag, bitsPerSample, encodeOptions, largestSkip, numStreams;
    uint8_t loopCount, version;
    XmaStreamFormat streams[1];
};
// The Windows multimedia SDK packs these format headers on byte boundaries.
#pragma pack(push, 1)
struct tWAVEFORMATEX
{
    uint16_t wFormatTag, nChannels;
    uint32_t nSamplesPerSec, nAvgBytesPerSec;
    uint16_t nBlockAlign, wBitsPerSample, cbSize;
};

struct WaveFormatExtensible
{
    tWAVEFORMATEX format;
    uint16_t validBitsPerSample;
    uint32_t channelMask;
    uint8_t subFormatGuid[16];
};

struct Xma2WaveFormat
{
    tWAVEFORMATEX format;
    uint16_t numStreams;
    uint32_t channelMask, samplesEncoded, bytesPerBlock;
    uint32_t playBegin, playLength, loopBegin, loopLength;
    uint8_t loopCount, encoderVersion;
    uint16_t blockCount;
};
#pragma pack(pop)

extern const uint32_t DAT_143843030[8];

namespace XAPOBaseWaveHlpNameSpace
{
    // The Windows SDK xapobase.lib names this helper and its eight-entry speaker-mask table.
    inline unsigned long GetPseudoChannelMask(unsigned long channels)
    {
        unsigned long mask = 0;
        if (channels >= 1 && channels <= 8)
            mask = DAT_143843030[channels - 1];
        return mask;
    }
}

// src: XMA stream masks and the WAVEFORMATEXTENSIBLE speaker layout.
namespace XAPOBaseWaveHlpNameSpace
{
unsigned long ChannelMaskFromWaveFormat(const tWAVEFORMATEX* format, int useDefaultMask)
{
    uint32_t mask = 0;
    if (format->wFormatTag == 0x165) {
        const XmaWaveFormat* xma = reinterpret_cast<const XmaWaveFormat*>(format);
        for (int i = 0; i < xma->numStreams; ++i) {
            uint16_t bits = xma->streams[i].channelMask;
            mask |= (bits & 0xff) | (bits >> 8);
        }
    } else if (format->wFormatTag == 0x166) {
        mask = reinterpret_cast<const Xma2WaveFormat*>(format)->channelMask;
    } else if (format->wFormatTag == 0xfffe) {
        mask = reinterpret_cast<const WaveFormatExtensible*>(format)->channelMask;
    } else if (format->nChannels == 1) {
        mask = 4;
    } else if (format->nChannels == 2) {
        mask = 3;
    } else if (useDefaultMask) {
        mask = XAPOBaseWaveHlpNameSpace::GetPseudoChannelMask(format->nChannels);
    }
    return mask;
}
}
}   // namespace f4m_141b01454

// @f4 0x141b014dc
namespace f4m_141b014dc {
typedef int32_t BOOL;

// Wave format tags.  src: Windows mmreg.h
enum WaveFormatTags {
    WAVE_FORMAT_PCM = 0x0001,
    WAVE_FORMAT_XMA2 = 0x0165,
};

#pragma pack(push, 1)

// A wave format header, byte-packed as the Windows headers declare it.  src: Windows mmreg.h (WAVEFORMATEX)
struct WaveFormatEx {
    uint16_t wFormatTag;
    uint16_t nChannels;
    uint32_t nSamplesPerSec;
    uint32_t nAvgBytesPerSec;
    uint16_t nBlockAlign;
    uint16_t wBitsPerSample;
    uint16_t cbSize;
};

// The PCM wave format that has no extra-size field.  src: Windows mmreg.h (PCMWAVEFORMAT)
struct PcmWaveFormat {
    uint16_t wFormatTag;
    uint16_t nChannels;
    uint32_t nSamplesPerSec;
    uint32_t nAvgBytesPerSec;
    uint16_t nBlockAlign;
    uint16_t wBitsPerSample;
};

#pragma pack(pop)

// Size in bytes of a wave format: XMA2 formats take 0x20 bytes, a PCM format takes the size of the extended header
// when bFlag is set and of the plain PCM header otherwise, and every other format the header plus its extra bytes.
// src: PC_PDB_2019 0x141b014dc
size_t FUN_141b014dc(const WaveFormatEx* pWaveFormat, BOOL bFlag)
{
    if (pWaveFormat->wFormatTag == WAVE_FORMAT_XMA2) {
        return 0x20;
    }
    if (pWaveFormat->wFormatTag == WAVE_FORMAT_PCM) {
        return bFlag ? sizeof(WaveFormatEx) : sizeof(PcmWaveFormat);
    }
    return sizeof(WaveFormatEx) + pWaveFormat->cbSize;
}
}   // namespace f4m_141b014dc

// @f4 0x141b0150c
namespace f4m_141b0150c {
// src: PC_PDB_2019 0x141b0150c XAPOBaseWaveHlpNameSpace::CompareMemoryOffset (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, built with Visual C++ 2005 SP1 /O1 /MD (kit route). The callee is the static CRT's memcmp-style compare.

uint64_t FUN_142936d3e(uint64_t, uint64_t, uint64_t);

namespace XAPOBaseWaveHlpNameSpace {
uint32_t CompareMemoryOffset(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3)
{
    uint64_t r0;
    r0 = FUN_142936d3e((a0 + a3), (a1 + a3), (a2 - a3));
    return (uint32_t)((uint32_t)r0 == 0);
}
}
}   // namespace f4m_141b0150c

// @f4 0x141b01544
namespace f4m_141b01544 {
// src: PC_PDB_2019 0x141b01544 StringVPrintfWorkerA (library brief, PDB facts drop edec9b8); the strsafe.h worker used by the
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).
long StringVPrintfWorkerA(char* pszDest, size_t cchDest, size_t* pcchNewDestLength, const char* pszFormat, va_list argList)
{
    long hr = 0;
    size_t cchMax = cchDest - 1;
    size_t cchNewDestLength = 0;
    int iRet = _vsnprintf(pszDest, cchMax, pszFormat, argList);

    if ((iRet < 0) || (((size_t)iRet) > cchMax))
    {
        pszDest[cchMax] = '\0';
        cchNewDestLength = cchMax;
        hr = (long)0x8007007A;
    }
    else if (((size_t)iRet) == cchMax)
    {
        pszDest[cchMax] = '\0';
        cchNewDestLength = cchMax;
    }
    else
    {
        cchNewDestLength = (size_t)iRet;
    }

    if (pcchNewDestLength)
    {
        *pcchNewDestLength = cchNewDestLength;
    }
    return hr;
}
}   // namespace f4m_141b01544

// @f4 0x141b016c4
namespace f4m_141b016c4 {
// src: PC_PDB_2019 0x141b016c4 CXAPOBase::CXAPOBase (library brief, PDB facts drop edec9b8); written as a free function over
// byte offsets of the object (Q4/Q9 debt). DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

uint64_t FUN_141b016c4(uint8_t* a0, uint64_t a1)
{
    *(uint64_t*)(a0 + 0x8) = a1;
    *(uint32_t*)(a0 + 0x20) = 7;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x18) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x24) = 1;
    *(uint32_t*)(a0 + 0x2c) = 1;
    *(uint32_t*)(a0 + 0x28) = 0;
    return (uint64_t)a0;
}
}   // namespace f4m_141b016c4

// @f4 0x141b016ec
namespace f4m_141b016ec {
extern "C" __declspec(dllimport) void* __stdcall GetProcessHeap();
extern "C" __declspec(dllimport) void* __stdcall HeapAlloc(void* heap, unsigned long flags, size_t bytes);
extern "C" __declspec(dllimport) int __stdcall HeapFree(void* heap, unsigned long flags, void* block);

void FUN_141b0101c(float* fltValues, int* pIndices, int cCount);

// src: PC_PDB_2019 0x141b016ec
long SetMixFromAngles(int cSrcChannels, int cDstChannels, float* fltSrcAngles, float* fltDstAngles, float* fltMixMtx)
{
    long hr = 0;
    int* pSrcMap = 0;
    int* pDstMap = 0;
    float* pDstSum = 0;

    pSrcMap = (int*)HeapAlloc(GetProcessHeap(), 0, cSrcChannels * sizeof(int));
    if (!pSrcMap)
    {
        hr = 0x8007000e;
        goto lerror;
    }

    pDstMap = (int*)HeapAlloc(GetProcessHeap(), 0, cDstChannels * sizeof(int));
    if (!pDstMap)
    {
        hr = 0x8007000e;
        goto lerror;
    }

    pDstSum = (float*)HeapAlloc(GetProcessHeap(), 0, cDstChannels * sizeof(float));
    if (!pDstSum)
    {
        hr = 0x8007000e;
        goto lerror;
    }

    for (int i = 0; i < cSrcChannels; ++i)
        pSrcMap[i] = i;
    for (int i = 0; i < cDstChannels; ++i)
        pDstMap[i] = i;

    FUN_141b0101c(fltSrcAngles, pSrcMap, cSrcChannels);
    FUN_141b0101c(fltDstAngles, pDstMap, cDstChannels);

    int iSrcFirst = cSrcChannels;
    int iDstFirst = cDstChannels;
    for (int i = 0; i < cSrcChannels; ++i)
    {
        if (fltSrcAngles[i] >= 0.0f)
        {
            iSrcFirst = i;
            break;
        }
    }

    for (int i = 0; i < cDstChannels; ++i)
    {
        if (fltDstAngles[i] >= 0.0f)
        {
            iDstFirst = i;
            break;
        }
    }

    int cValidDst = cDstChannels - iDstFirst;

    for (int i = 0; i < cDstChannels; ++i)
    {
        pDstSum[i] = 0.0f;
        for (int j = 0; j < cSrcChannels; ++j)
            fltMixMtx[i * cSrcChannels + j] = 0.0f;
    }

    if (cValidDst > 0)
    {
        for (int iSrc = iSrcFirst; iSrc < cSrcChannels; iSrc++)
        {
            int iDst = iDstFirst;
            for (; iDst < cDstChannels; ++iDst)
            {
                if (fltSrcAngles[iSrc] <= fltDstAngles[iDst])
                    break;
            }

            int iDstNext = iDstFirst + (iDst - iDstFirst) % cValidDst;
            int iDstPrev = iDstFirst + (iDst - iDstFirst + cValidDst - 1) % cValidDst;

            float fltDiff = fltDstAngles[iDstNext] - fltDstAngles[iDstPrev];
            float fltSpan = fltDiff - floorf(fltDiff / 360.0f) * 360.0f;

            float fltDelta = fltSrcAngles[iSrc] - fltDstAngles[iDstPrev];
            float fltOffset = fltDelta - floorf(fltDelta / 360.0f) * 360.0f;

            if (iDstPrev == iDstNext)
            {
                fltMixMtx[pDstMap[iDstPrev] * cSrcChannels + pSrcMap[iSrc]] = 1.0f;
                pDstSum[pDstMap[iDstPrev]] += 1.0f;
            }
            else
            {
                if (fltSpan == 0.0f)
                {
                    hr = 0x80070057;
                    goto lerror;
                }

                double dAngle = (fltOffset / fltSpan) * 3.1415926535 * 0.5;
                float fltPrev = (float)cos(dAngle);
                if (fltPrev < 0.0f)
                    fltPrev = 0.0f;
                float fltNext = (float)sin(dAngle);
                if (fltNext < 0.0f)
                    fltNext = 0.0f;
                if (cDstChannels == 1)
                {
                    fltPrev = fltNext = 1.0f;
                }

                fltMixMtx[pDstMap[iDstPrev] * cSrcChannels + pSrcMap[iSrc]] = fltPrev;
                fltMixMtx[pDstMap[iDstNext] * cSrcChannels + pSrcMap[iSrc]] = fltNext;
                pDstSum[pDstMap[iDstPrev]] += fltPrev;
                pDstSum[pDstMap[iDstNext]] += fltNext;
            }
        }

        float fltMax = 0.0f;
        for (int i = 0; i < cDstChannels; ++i)
        {
            if (pDstSum[i] > fltMax)
                fltMax = pDstSum[i];
        }

        if (fltMax != 0.0f)
        {
            for (int d = 0; d < cDstChannels; ++d)
            {
                for (int s = 0; s < cSrcChannels; ++s)
                {
                    fltMixMtx[d * cSrcChannels + s] = (float)(int)((fltMixMtx[d * cSrcChannels + s] / fltMax) * 1000.0f + 0.5f) / 1000.0f;
                }
            }
        }
    }

lerror:
    HeapFree(GetProcessHeap(), 0, pSrcMap);
    HeapFree(GetProcessHeap(), 0, pDstMap);
    HeapFree(GetProcessHeap(), 0, pDstSum);
    return hr;
}
}   // namespace f4m_141b016ec

// @f4 0x141b01c24
namespace f4m_141b01c24 {
// src: PC_PDB_2019 0x141b01c24 XAPOBaseWaveHlpNameSpace::GuidFromWaveFormat (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint64_t Data4; };   // Q14: Data4 held as one 8-byte field (guiddef.h has unsigned char[8]); with the array VS2005 /GS treats the local as a buffer and adds a cookie the game lacks
struct WAVEFORMATEXTENSIBLE { tWAVEFORMATEX Format; uint16_t wValidBitsPerSample; uint32_t dwChannelMask; _GUID SubFormat; };
#pragma pack(pop)
extern _GUID DAT_142e0a078;

namespace XAPOBaseWaveHlpNameSpace {
_GUID GuidFromWaveFormat(const tWAVEFORMATEX* pFormat)
{
    if (pFormat->wFormatTag == 0xfffe)
        return ((const WAVEFORMATEXTENSIBLE*)pFormat)->SubFormat;
    _GUID guid = DAT_142e0a078;
    guid.Data1 = pFormat->wFormatTag;
    return guid;
}
}
}   // namespace f4m_141b01c24

// @f4 0x141b01c5c
namespace f4m_141b01c5c {
// src: PC_PDB_2019 0x141b01c5c XAPOBaseWaveHlpNameSpace::TagFromWaveFormat(pFormat) (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route). Stand-in layouts of the wave format records.

#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
struct GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
struct WAVEFORMATEXTENSIBLE { tWAVEFORMATEX Format; uint16_t wValidBitsPerSample; uint32_t dwChannelMask; GUID SubFormat; };
#pragma pack(pop)
extern uint8_t DAT_142e0a07c[];
uint64_t FUN_142936d3e(const void*, const void*, uint32_t);

namespace XAPOBaseWaveHlpNameSpace {
uint16_t TagFromWaveFormat(const tWAVEFORMATEX* pFormat)
{
    uint32_t tag = pFormat->wFormatTag;   // Q14: widened local, compared as 16 bits, keeps the tag in eax for the return
    if ((uint16_t)tag == 0xfffe) {
        const WAVEFORMATEXTENSIBLE* pExt = (const WAVEFORMATEXTENSIBLE*)pFormat;
        if ((uint32_t)FUN_142936d3e(&pExt->SubFormat.Data2, DAT_142e0a07c, 0xc) == 0)
            return (uint16_t)pExt->SubFormat.Data1;
        return 0;
    }
    return (uint16_t)tag;
}
}
}   // namespace f4m_141b01c5c

// @f4 0x141b01c98
namespace f4m_141b01c98 {
// src: PC_PDB_2019 0x141b01c98 XAPOBaseWaveHlpNameSpace::AllocateWaveFormatCopy (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
#pragma pack(pop)

void* AllocateDefaultAlignedBytes(uint64_t);

namespace XAPOBaseWaveHlpNameSpace {

tWAVEFORMATEX* AllocateWaveFormatCopy(const tWAVEFORMATEX* pFormatSource)
{
    uint64_t nCopySize;
    uint64_t nAllocSize;
    if (pFormatSource->wFormatTag == 0x165) {
        nCopySize = 0x20;
    } else if (pFormatSource->wFormatTag == 1) {
        nCopySize = 0x10;
    } else {
        nCopySize = 0x12 + (uint64_t)pFormatSource->cbSize;
    }
    if (pFormatSource->wFormatTag == 0x165) {
        nAllocSize = 0x20;
    } else if (pFormatSource->wFormatTag == 1) {
        nAllocSize = 0x12;
    } else {
        nAllocSize = 0x12 + (uint64_t)pFormatSource->cbSize;
    }
    tWAVEFORMATEX* p = (tWAVEFORMATEX*)AllocateDefaultAlignedBytes(nAllocSize);
    if (p) {
        memcpy(p, pFormatSource, nCopySize);
        memset((uint8_t*)p + nCopySize, 0, nAllocSize - nCopySize);
    }
    return p;
}
}
}   // namespace f4m_141b01c98

// @f4 0x141b01d38
namespace f4m_141b01d38 {
// src: PC_PDB_2019 0x141b01d38 XAPOBaseWaveHlpNameSpace::WaveFormatCopy (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).
#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
#pragma pack(pop)


namespace XAPOBaseWaveHlpNameSpace {
void WaveFormatCopy(const tWAVEFORMATEX* pFormatSource, tWAVEFORMATEX* pFormatDest, unsigned __int64* pnSizeDest)
{
    unsigned __int64 nSizeOld = *pnSizeDest;
    unsigned __int64 nSize;
    if (pFormatSource->wFormatTag == 0x165) {
        nSize = 0x20;
    } else if (pFormatSource->wFormatTag == 1) {
        nSize = 0x12;
    } else {
        nSize = sizeof(tWAVEFORMATEX) + pFormatSource->cbSize;
    }
    *pnSizeDest = nSize;
    if (nSize <= nSizeOld) { // Q14: operand order
        unsigned __int64 nCopy;
        if (pFormatSource->wFormatTag == 0x165) {
            nCopy = 0x20;
        } else if (pFormatSource->wFormatTag == 1) {
            nCopy = 0x10;
        } else {
            nCopy = sizeof(tWAVEFORMATEX) + pFormatSource->cbSize;
        }
        memcpy(pFormatDest, pFormatSource, nCopy);
        memset((uint8_t*)pFormatDest + nCopy, 0, nSizeOld - nCopy);
    }
}
}
}   // namespace f4m_141b01d38

// @f4 0x141b01dc8
namespace f4m_141b01dc8 {
// 0x141b01dc8 (388 B) XAPOBaseWaveHlpNameSpace::WaveFormatInitialize  // src: PDB 1.10.155
// DirectX SDK XAPO helper (xapobase.obj), Visual C++ 2005 SP1.
// src: Windows SDK mmreg.h / guiddef.h (tWAVEFORMATEX, WAVEFORMATEXTENSIBLE, ADPCMWAVEFORMAT, GUID)

typedef unsigned short WORD;
typedef unsigned long DWORD;

struct _GUID
{
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};
typedef _GUID GUID;

#pragma pack(push, 1)
struct tWAVEFORMATEX
{
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
};
#pragma pack(pop)
typedef tWAVEFORMATEX WAVEFORMATEX;

struct WAVEFORMATEXTENSIBLE
{
    WAVEFORMATEX Format;
    union
    {
        WORD wValidBitsPerSample;
        WORD wSamplesPerBlock;
        WORD wReserved;
    } Samples;
    DWORD dwChannelMask;
    GUID SubFormat;
};

#pragma pack(push, 2)
struct ADPCMCOEFSET
{
    short iCoef1;
    short iCoef2;
};

struct ADPCMWAVEFORMAT
{
    WAVEFORMATEX wfx;
    WORD wSamplesPerBlock;
    WORD wNumCoef;
    ADPCMCOEFSET aCoef[7];
};
#pragma pack(pop)

extern const GUID DAT_142e0a078;          // {00000000-0000-0010-8000-00aa00389b71} wave-format GUID template
extern const short DAT_142e0a088[7];      // standard ADPCM iCoef1 values
extern const short DAT_142e0a098[7];      // standard ADPCM iCoef2 values
extern const DWORD DAT_143843030[8];      // SPEAKER_MONO .. SPEAKER_7POINT1_SURROUND by channel count - 1

namespace XAPOBaseWaveHlpNameSpace
{
    inline GUID GuidFromTag(WORD wFormatTag)
    {
        GUID guid = DAT_142e0a078;
        guid.Data1 = wFormatTag;
        return guid;
    }

    void WaveFormatInitialize(WAVEFORMATEX* pFormat, size_t uFormatSize, WORD wFormatTag, WORD nChannels,
                              DWORD nSamplesPerSec, WORD wBitsPerSample, WORD wValidBitsPerSample,
                              DWORD dwChannelMask, WORD wSamplesPerAdpcmBlock)
    {
        WORD wBits = (wFormatTag == 2) ? 4 : ((wFormatTag == 3) ? 32 : 0);
        if (wBitsPerSample != 0)
            wBits = wBitsPerSample;

        pFormat->cbSize = (WORD)(uFormatSize - sizeof(WAVEFORMATEX));
        pFormat->wBitsPerSample = wBits;
        pFormat->nChannels = nChannels;
        pFormat->nSamplesPerSec = nSamplesPerSec;

        if (wFormatTag != 2)
        {
            pFormat->nBlockAlign = (WORD)(wBits * nChannels / 8);
            pFormat->nAvgBytesPerSec = pFormat->nBlockAlign * nSamplesPerSec;
        }
        else
        {
            ADPCMWAVEFORMAT* pAdpcm = (ADPCMWAVEFORMAT*)pFormat;
            pFormat->nBlockAlign = (WORD)(nChannels * 7 + (wSamplesPerAdpcmBlock - 2) * nChannels * 4 / 8);
            pFormat->nAvgBytesPerSec = pFormat->nBlockAlign * nSamplesPerSec / wSamplesPerAdpcmBlock;
            pAdpcm->wNumCoef = 7;
            pAdpcm->wSamplesPerBlock = wSamplesPerAdpcmBlock;
            for (int i = 0; i < 7; i++)
            {
                pAdpcm->aCoef[i].iCoef1 = DAT_142e0a088[i];
                pAdpcm->aCoef[i].iCoef2 = DAT_142e0a098[i];
            }
        }

        if (uFormatSize != sizeof(WAVEFORMATEXTENSIBLE))
        {
            pFormat->wFormatTag = wFormatTag;
        }
        else
        {
            WAVEFORMATEXTENSIBLE* pFormatEx = (WAVEFORMATEXTENSIBLE*)pFormat;
            pFormat->wFormatTag = 0xfffe;
            if (wValidBitsPerSample != 0)
                wBits = wValidBitsPerSample;
            pFormatEx->SubFormat = GuidFromTag(wFormatTag);
            pFormatEx->Samples.wValidBitsPerSample = wBits;
            if (dwChannelMask == 0xffffffff)
            {
                DWORD dwMask = 0;
                if ((DWORD)(nChannels - 1) <= 7)
                    dwMask = DAT_143843030[(DWORD)(nChannels - 1)];
                pFormatEx->dwChannelMask = dwMask;
            }
            else
            {
                pFormatEx->dwChannelMask = dwChannelMask;
            }
        }
    }
}
}   // namespace f4m_141b01dc8

// @f4 0x141b01fa0
namespace f4m_141b01fa0 {
// src: PC_PDB_2019 0x141b01fa0 StringCbPrintfA (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

// strsafe.h helpers (STRSAFEWORKERAPI static __inline); the original inlines both into StringCbPrintfA.
static __inline long StringVPrintfWorkerA(char* pszDest, size_t cchDest, size_t* pcchNewDestLength, const char* pszFormat, va_list argList)
{
    long hr = 0;
    size_t cchMax = cchDest - 1;
    size_t cchNewDestLength = 0;
    int iRet = _vsnprintf(pszDest, cchMax, pszFormat, argList);

    if ((iRet < 0) || (((size_t)iRet) > cchMax))
    {
        pszDest[cchMax] = '\0';
        cchNewDestLength = cchMax;
        hr = (long)0x8007007A;
    }
    else if (((size_t)iRet) == cchMax)
    {
        pszDest[cchMax] = '\0';
        cchNewDestLength = cchMax;
    }
    else
    {
        cchNewDestLength = (size_t)iRet;
    }

    if (pcchNewDestLength)
    {
        *pcchNewDestLength = cchNewDestLength;
    }
    return hr;
}

static __inline long StringValidateDestA(const char* pszDest, size_t cchDest, const size_t cchMax)
{
    long hr = 0;

    if ((cchDest == 0) || (cchDest > cchMax))
    {
        hr = (long)0x80070057;
    }
    return hr;
}

long StringCbPrintfA(char* pszDest, unsigned __int64 cbDest, const char* pszFormat, ...)
{
    size_t cchDest = cbDest / sizeof(char);
    long hr = StringValidateDestA(pszDest, cchDest, 2147483647);

    if (hr >= 0)
    {
        va_list argList;
        va_start(argList, pszFormat);
        hr = StringVPrintfWorkerA(pszDest, cchDest, 0, pszFormat, argList);
        va_end(argList);
    }
    return hr;
}
}   // namespace f4m_141b01fa0
