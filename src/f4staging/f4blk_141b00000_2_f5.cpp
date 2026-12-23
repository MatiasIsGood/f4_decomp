// src/f4staging/f4blk_141b00000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141b02058
namespace f4m_141b02058 {
extern "C" __declspec(dllimport) void* __stdcall GetProcessHeap();
extern "C" __declspec(dllimport) void* __stdcall HeapAlloc(void* heap, unsigned long flags, size_t bytes);
extern "C" __declspec(dllimport) int __stdcall HeapFree(void* heap, unsigned long flags, void* block);

int FUN_141b016ec(int cSrcChannels, int cDstChannels, float* fltSrcAngles, float* fltDstAngles, float* fltMixMtx);

static inline int CountChannels(unsigned int mask)
{
    int count = 0;
    while (mask)
    {
        mask &= mask - 1;
        count++;
    }
    return count;
}

// src: PDB 1.10.155
long SetMixFromChannelMask(int cSrcChannels, int cDstChannels, unsigned int srcMask, unsigned int dstMask, float* fltMixMtx)
{
    if (cSrcChannels == 0 || cDstChannels == 0)
        return 0x80070057;

    if (srcMask != 0 && cSrcChannels != CountChannels(srcMask))
        return 0x80070057;
    if (dstMask != 0 && cDstChannels != CountChannels(dstMask))
        return 0x80070057;

    int fCommon = (srcMask == 0x3f || srcMask == 0x60f) && (dstMask == 0x3f || dstMask == 0x60f);
    if (srcMask == 0 || dstMask == 0)
        fCommon = 1;

    if (fCommon)
    {
        memset(fltMixMtx, 0, cSrcChannels * cDstChannels * sizeof(float));
        int count = cSrcChannels;
        if (cDstChannels < cSrcChannels)
            count = cDstChannels;
        for (int i = 0; i < count; ++i)
            fltMixMtx[i * (cSrcChannels + 1)] = 1.0f;
        return 0;
    }

    if (srcMask == 4)
    {
        fltMixMtx[0] = 1.0f;
        if (cDstChannels > 1)
        {
            fltMixMtx[1] = 1.0f;
            for (int i = 2; i < cDstChannels; ++i)
                fltMixMtx[i] = 0.0f;
        }
        return 0;
    }

    float rgfltSpeakerDirection[11] = {
        330.0f, 30.0f, 0.0f, -360.0f, 225.0f, 135.0f, 345.0f, 15.0f, 180.0f, 250.0f, 110.0f
    };

    long hr;
    unsigned int bit = 1;
    int cSrcCount = 0;
    int cDstCount = 0;
    float* pDstAngles = 0;
    float* pSrcAngles = (float*)HeapAlloc(GetProcessHeap(), 0, cSrcChannels * sizeof(float));
    if (!pSrcAngles)
    {
        hr = 0x8007000e;
        goto lerror;
    }
    pDstAngles = (float*)HeapAlloc(GetProcessHeap(), 0, cDstChannels * sizeof(float));
    if (!pDstAngles)
    {
        hr = 0x8007000e;
        goto lerror;
    }

    for (unsigned int i = 0; i < 11; ++i)
    {
        if (srcMask & bit)
        {
            if (cSrcCount == cSrcChannels)
            {
                hr = 0x80070057;
                goto lerror;
            }
            pSrcAngles[cSrcCount++] = rgfltSpeakerDirection[i];
        }
        if (dstMask & bit)
        {
            if (cDstCount == cDstChannels)
            {
                hr = 0x80070057;
                goto lerror;
            }
            pDstAngles[cDstCount++] = rgfltSpeakerDirection[i];
        }
        bit <<= 1;
    }

    for (int i = cSrcCount; i < cSrcChannels; ++i)
        pSrcAngles[i] = -360.0f;
    for (int i = cDstCount; i < cDstChannels; ++i)
        pDstAngles[i] = -360.0f;

    hr = FUN_141b016ec(cSrcChannels, cDstChannels, pSrcAngles, pDstAngles, fltMixMtx);
    if (hr < 0)
        goto lerror;

    int iSrc = 0;
    int iDst = 0;
    bit = 1;
    for (unsigned int i = 0; i < 11; ++i)
    {
        if (i < 11 && rgfltSpeakerDirection[i] >= 0.0f)
            goto loopend;

        if ((srcMask & bit) && (dstMask & bit))
            fltMixMtx[iDst * cSrcChannels + iSrc] = 1.0f;

        if (!(srcMask & bit) && (dstMask & bit))
        {
            if (!(bit & 8))
            {
                hr = 0x80004001;
                goto lerror;
            }
        }
        if ((srcMask & bit) && !(dstMask & bit))
        {
            if (bit & 8)
            {
                if (cSrcChannels == 1)
                {
                    for (int d = 0; d < cDstChannels; ++d)
                        fltMixMtx[d] = 1.0f / (float)cDstChannels;
                }
                else
                {
                    float fltLfe = 1.0f / (float)(cSrcChannels - 1);
                    for (int d = 0; d < cDstChannels; ++d)
                    {
                        for (int s = 0; s < cSrcChannels; ++s)
                        {
                            if (s == iSrc)
                                fltMixMtx[d * cSrcChannels + s] = fltLfe / ((float)cDstChannels + fltLfe);
                            else
                                fltMixMtx[d * cSrcChannels + s] = ((float)cDstChannels * fltMixMtx[d * cSrcChannels + s]) / ((float)cDstChannels + fltLfe);
                        }
                    }
                }
            }
            else
            {
                hr = 0x80004001;
                goto lerror;
            }
        }

    loopend:
        if (srcMask & bit)
            ++iSrc;
        if (dstMask & bit)
            ++iDst;
        bit <<= 1;
    }

lerror:
    HeapFree(GetProcessHeap(), 0, pSrcAngles);
    HeapFree(GetProcessHeap(), 0, pDstAngles);
    return hr;
}
}   // namespace f4m_141b02058

// @f4 0x141b02510
namespace f4m_141b02510 {
// src: PC_PDB_2019 0x141b02510 XAPOBaseWaveHlpNameSpace::PrintWaveFormatDetails (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

#pragma pack(push, 1)
struct tWAVEFORMATEX {
    uint16_t wFormatTag;
    uint16_t nChannels;
    uint32_t nSamplesPerSec;
    uint32_t nAvgBytesPerSec;
    uint16_t nBlockAlign;
    uint16_t wBitsPerSample;
    uint16_t cbSize;
};
#pragma pack(pop)

long StringCbPrintfA(char* pszDest, unsigned __int64 cbDest, const char* pszFormat, ...);

namespace XAPOBaseWaveHlpNameSpace {
unsigned short TagFromWaveFormat(const tWAVEFORMATEX* pFormat);

void PrintWaveFormatDetails(const tWAVEFORMATEX* pFormat, char* pOutputString, unsigned __int64 nOutputStringSize)
{
    unsigned short tag = TagFromWaveFormat(pFormat);
    if (tag == 0x165) {
        StringCbPrintfA(pOutputString, nOutputStringSize, "XMA1");
        return;
    }
    const char* channels;
    if (pFormat->nChannels == 1) channels = "Mono";
    else if (pFormat->nChannels == 2) channels = "Stereo";
    else if (pFormat->nChannels == 3) channels = "2.1";
    else if (pFormat->nChannels == 4) channels = "Quad";
    else if (pFormat->nChannels == 5) channels = "4.1";
    else if (pFormat->nChannels == 6) channels = "5.1";
    else if (pFormat->nChannels == 7) channels = "6.1";
    else channels = (pFormat->nChannels == 8) ? "7.1" : "ManyChannels";
    const char* type;
    if (tag == 3) type = "Float";
    else if (tag == 2) type = "Adpcm";
    else if (tag == 0x166) type = "XMA2";
    else if (tag == 0x161) type = "WMAStd";
    else if (tag == 0x162) type = "WMAPro";
    else if (tag == 0x164) type = "WMASpdif";
    else if (tag == 0x92) type = "AC3Spdif";
    else if (tag != 1) type = "Unknown";
    else if (pFormat->wBitsPerSample == 8) type = "Pcm8Bit";
    else if (pFormat->wBitsPerSample == 16) type = "Pcm16Bit";
    else if (pFormat->wBitsPerSample == 24) type = "Pcm24Bit";
    else type = (pFormat->wBitsPerSample == 32) ? "Pcm32Bit" : "BadBitsPerSample";
    StringCbPrintfA(pOutputString, nOutputStringSize, "%luk%s%s", pFormat->nSamplesPerSec / 1000, type, channels);
}
}
}   // namespace f4m_141b02510

// @f4 0x141b026d4
namespace f4m_141b026d4 {
// src: PC_PDB_2019 0x141b026d4 XAPOBaseWaveHlpNameSpace::WaveFillSilence (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace {
uint16_t TagFromWaveFormat(const tWAVEFORMATEX* pFormat);
}

namespace XAPOBaseWaveHlpNameSpace {
void WaveFillSilence(void* pvBuffer, unsigned __int64 nSizeInBytes, const tWAVEFORMATEX* pFormat)
{
    uint32_t fill;
    if (TagFromWaveFormat(pFormat) == 1 || TagFromWaveFormat(pFormat) == 3) {
        fill = (pFormat->wBitsPerSample == 8) ? 0x80 : 0;   // 8-bit PCM silence is 0x80
    } else {
        fill = 0;
    }
    memset(pvBuffer, fill, nSizeInBytes);
}
}
}   // namespace f4m_141b026d4

// @f4 0x141b02738
namespace f4m_141b02738 {
// src: PC_PDB_2019 0x141b02738 XAPOBaseWaveHlpNameSpace::IsValidWaveFormat(pFormat)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD. Stand-in layouts.

#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
#pragma pack(pop)

int FUN_141b0110c(const tWAVEFORMATEX*);
int FUN_141b011c8(const tWAVEFORMATEX*);
int FUN_141b010d4(const tWAVEFORMATEX*);
int FUN_141b01344(const tWAVEFORMATEX*);
int FUN_141b01288(const tWAVEFORMATEX*);
int FUN_141b013a4(const tWAVEFORMATEX*);
int FUN_141b0109c(const tWAVEFORMATEX*);

namespace XAPOBaseWaveHlpNameSpace {
unsigned short TagFromWaveFormat(const tWAVEFORMATEX* pFormat);
void PrintWaveFormatDetails(const tWAVEFORMATEX* pFormat, char* pBuffer, size_t cchBuffer);

int IsValidWaveFormat(const tWAVEFORMATEX* pFormat)
{
    int result = 1;
    char szDetails[0x40];
    if (pFormat->wFormatTag != 0x165) {
        if (pFormat->nChannels == 0) result = 0;
        if (pFormat->nSamplesPerSec == 0) result = 0;
    }
    switch (TagFromWaveFormat(pFormat)) {
    case 1:
        if (!FUN_141b013a4(pFormat)) result = 0;
        break;
    case 3:
        if (!FUN_141b01344(pFormat)) result = 0;
        break;
    case 2:
        if (!FUN_141b01288(pFormat)) result = 0;
        break;
    case 0x161:
    case 0x162:
        if (!FUN_141b010d4(pFormat)) result = 0;
        break;
    case 0x165:
        if (!FUN_141b011c8(pFormat)) result = 0;
        break;
    case 0x166:
        if (!FUN_141b0110c(pFormat)) result = 0;
        break;
    }
    if (pFormat->wFormatTag == 0xfffe)
        if (!FUN_141b0109c(pFormat)) result = 0;
    if (!result && pFormat->wFormatTag != 0x165)
        PrintWaveFormatDetails(pFormat, szDetails, sizeof(szDetails));
    return result;
}
}
}   // namespace f4m_141b02738

// @f4 0x141b0284c
namespace f4m_141b0284c {
// src: PC_PDB_2019 0x141b0284c XAPOBaseWaveHlpNameSpace::WaveFormatExtensibleCopy (PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).
#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
struct WAVEFORMATEXTENSIBLE { tWAVEFORMATEX Format; uint16_t wValidBitsPerSample; uint32_t dwChannelMask; _GUID SubFormat; };
#pragma pack(pop)
extern _GUID DAT_142e0a078;
unsigned long FUN_141b01454(const tWAVEFORMATEX* pFormat, int bGenerateIfNecessary);   // XAPOBaseWaveHlpNameSpace::ChannelMaskFromWaveFormat (PDB hint, not in the symbol map)

namespace XAPOBaseWaveHlpNameSpace {
void WaveFormatCopy(const tWAVEFORMATEX* pFormatSource, tWAVEFORMATEX* pFormatDest, unsigned __int64* pnSizeDest);
// Q14: the original inlines GuidFromWaveFormat's non-extensible path (it never calls 0x141b01c24) and reuses the tag read
// before WaveFormatCopy; a by-value helper on that tag reproduces the frame (a local _GUID in the body adds a /GS cookie).
static inline _GUID SubFormatFromTag(uint16_t wFormatTag)
{
    _GUID guid = DAT_142e0a078;
    guid.Data1 = wFormatTag;
    return guid;
}

void WaveFormatExtensibleCopy(const tWAVEFORMATEX* pFormatSource, WAVEFORMATEXTENSIBLE* pFormatDest, unsigned __int64* pnSizeDest, int bGenerateIfNecessary)
{
    uint16_t tag = pFormatSource->wFormatTag;   // Q14: read once before the copy, as in the original
    WaveFormatCopy(pFormatSource, &pFormatDest->Format, pnSizeDest);
    if (tag != 0xfffe) {
        pFormatDest->Format.wFormatTag = 0xfffe;
        pFormatDest->Format.cbSize = 22;
        pFormatDest->wValidBitsPerSample = pFormatSource->wBitsPerSample;
        pFormatDest->dwChannelMask = FUN_141b01454(pFormatSource, bGenerateIfNecessary);
        pFormatDest->SubFormat = SubFormatFromTag(tag);
        *pnSizeDest = sizeof(WAVEFORMATEXTENSIBLE);
    }
}
}
}   // namespace f4m_141b0284c

// @f4 0x141b028c8
namespace f4m_141b028c8 {
// src: PC_PDB_2019 0x141b028c8 XAPOBaseWaveHlpNameSpace::AllocateWaveFormatInitialize
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
#pragma pack(pop)

void* AllocateDefaultAlignedBytes(uint64_t);

namespace XAPOBaseWaveHlpNameSpace {
void WaveFormatInitialize(tWAVEFORMATEX*, uint64_t, uint16_t, uint16_t, unsigned long, uint16_t, uint16_t, unsigned long, uint16_t);

tWAVEFORMATEX* AllocateWaveFormatInitialize(uint64_t nFormatSize, uint16_t wFormatTag, uint16_t nChannels, unsigned long nSamplesPerSec, uint16_t wBitsPerSample, uint16_t wValidBitsPerSample, unsigned long dwChannelMask, uint16_t wSamplesPerAdpcmBlock)
{
    if (wFormatTag == 2) {
        nFormatSize = 0x32;
    } else {
        if (nFormatSize == 0) {
            nFormatSize = 0x12;
        }
        if (nChannels > 2 || dwChannelMask != 0 || (wValidBitsPerSample != 0 && wValidBitsPerSample != wBitsPerSample) || (wFormatTag == 1 && wBitsPerSample > 0x10)) {
            nFormatSize = 0x28;
        }
    }
    tWAVEFORMATEX* p = (tWAVEFORMATEX*)AllocateDefaultAlignedBytes(nFormatSize);
    if (p) {
        WaveFormatInitialize(p, nFormatSize, wFormatTag, nChannels, nSamplesPerSec, wBitsPerSample, wValidBitsPerSample, dwChannelMask, wSamplesPerAdpcmBlock);
    }
    return p;
}
}
}   // namespace f4m_141b028c8

// @f4 0x141b029b0
namespace f4m_141b029b0 {
typedef long HRESULT;
typedef int BOOL;
typedef unsigned short WORD;
typedef unsigned long DWORD;
typedef unsigned int UINT32;

extern "C" __declspec(dllimport) void* __stdcall CoTaskMemAlloc(size_t cb);
extern "C" __declspec(dllimport) void __stdcall CoTaskMemFree(void* pv);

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

struct GUID
{
    DWORD Data1;
    WORD Data2;
    WORD Data3;
    unsigned char Data4[8];
};

typedef struct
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
} WAVEFORMATEXTENSIBLE;
#pragma pack(pop)

#pragma pack(push, 1)
struct XAPO_REGISTRATION_PROPERTIES
{
    GUID clsid;
    wchar_t FriendlyName[256];
    wchar_t CopyrightInfo[256];
    UINT32 MajorVersion;
    UINT32 MinorVersion;
    UINT32 Flags;
    UINT32 MinInputBufferCount;
    UINT32 MaxInputBufferCount;
    UINT32 MinOutputBufferCount;
    UINT32 MaxOutputBufferCount;
};

struct XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS
{
    const WAVEFORMATEX* pFormat;
    UINT32 MaxFrameCount;
};
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace
{
    WORD TagFromWaveFormat(const WAVEFORMATEX* pFormat);
}

extern const float DAT_142deffd0;
extern const UINT32 DAT_143843030[8];

// src: PC_PDB_2019 0x141b02058
HRESULT SetMixFromChannelMask(int InputChannelCount, int OutputChannelCount, UINT32 InputChannelMask, UINT32 OutputChannelMask, float* pMatrixCoefficients);
void* FUN_141b09a54(UINT32 SrcFormatType, size_t InputChannelCount, size_t OutputChannelCount, UINT32 MatrixFlags);

struct IXAPO
{
    virtual long LockForProcess(UINT32 InputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters, UINT32 OutputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters) = 0;
};

class CXAPOBase : public IXAPO
{
public:
    virtual long LockForProcess(UINT32 InputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters, UINT32 OutputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters);

    const XAPO_REGISTRATION_PROPERTIES* m_pRegistrationProperties;  // 08
    void* m_pfnMatrixMixFunction;                                   // 10
    float* m_pfl32MatrixCoefficients;                               // 18
    UINT32 m_nSrcFormatType;                                        // 20
    BOOL m_fIsScalarMatrix;                                         // 24
    BOOL m_fIsLocked;                                               // 28
    long m_lReferenceCount;                                         // 2C
};

// src: PC_PDB_2019 0x141b029b0
long CXAPOBase::LockForProcess(UINT32 InputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters, UINT32 OutputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters)
{
    for (size_t u = 0; u < InputLockedParameterCount; ++u)
    {
        if (m_pRegistrationProperties->Flags & 2)
        {
            XAPOBaseWaveHlpNameSpace::TagFromWaveFormat(pInputLockedParameters[u].pFormat);
            XAPOBaseWaveHlpNameSpace::TagFromWaveFormat(pOutputLockedParameters[u].pFormat);
        }
    }

    HRESULT hr = 0;
    if (2 == (m_pRegistrationProperties->Flags & 2))
    {
        UINT32 nInputChannels = pInputLockedParameters[0].pFormat->nChannels;
        UINT32 nOutputChannels = pOutputLockedParameters[0].pFormat->nChannels;

        m_pfl32MatrixCoefficients = (float*)CoTaskMemAlloc(nInputChannels * nOutputChannels * sizeof(float));
        if (m_pfl32MatrixCoefficients == 0)
        {
            hr = (HRESULT)0x8007000E;
        }
        else
        {
            const WAVEFORMATEX* pInputFormat = pInputLockedParameters[0].pFormat;
            WORD wBitsPerSample = pInputFormat->wBitsPerSample;
            WORD wValidBitsPerSample = wBitsPerSample;
            UINT32 dwInputChannelMask = 0;
            if (pInputFormat->wFormatTag == 0xFFFE)
            {
                dwInputChannelMask = ((const WAVEFORMATEXTENSIBLE*)pInputFormat)->dwChannelMask;
                wValidBitsPerSample = ((const WAVEFORMATEXTENSIBLE*)pInputFormat)->Samples.wValidBitsPerSample;
            }

            const WAVEFORMATEX* pOutputFormat = pOutputLockedParameters[0].pFormat;
            UINT32 dwOutputChannelMask = 0;
            if (pOutputFormat->wFormatTag == 0xFFFE)
                dwOutputChannelMask = ((const WAVEFORMATEXTENSIBLE*)pOutputFormat)->dwChannelMask;

            // Q14: the WORD casts and the unsigned constant are chosen for the bytes (mov eax, ebp / add eax, -1)
            if (dwInputChannelMask == 0 && (unsigned short)nInputChannels - 1U <= 7)
                dwInputChannelMask = DAT_143843030[(unsigned short)nInputChannels - 1U];
            if (dwOutputChannelMask == 0 && (unsigned short)nOutputChannels - 1U <= 7)
                dwOutputChannelMask = DAT_143843030[(unsigned short)nOutputChannels - 1U];

            hr = SetMixFromChannelMask(nInputChannels, nOutputChannels, dwInputChannelMask, dwOutputChannelMask, m_pfl32MatrixCoefficients);
            if (hr >= 0)
            {
                m_fIsScalarMatrix = 0;

                UINT32 uMatrixFlags = 4;
                if (nInputChannels == nOutputChannels)
                {
                    uMatrixFlags = 7;
                    for (size_t uOutput = 0; uOutput < nOutputChannels; ++uOutput)
                    {
                        for (size_t uInput = 0; uInput < nInputChannels; ++uInput)
                        {
                            if (uInput != uOutput)
                            {
                                if (m_pfl32MatrixCoefficients[uOutput * nInputChannels + uInput] != DAT_142deffd0)
                                    uMatrixFlags &= ~3;
                            }
                            else if (m_pfl32MatrixCoefficients[uOutput * nInputChannels + uInput] != m_pfl32MatrixCoefficients[0])
                            {
                                uMatrixFlags &= ~1;
                            }
                        }
                    }
                }

                if (uMatrixFlags & 1)
                {
                    CoTaskMemFree(m_pfl32MatrixCoefficients);
                    m_pfl32MatrixCoefficients = 0;
                    m_fIsScalarMatrix = 1;
                }

                if (XAPOBaseWaveHlpNameSpace::TagFromWaveFormat(pInputLockedParameters[0].pFormat) == 1)
                {
                    if (wBitsPerSample == 32)
                    {
                        if (wValidBitsPerSample == 32)
                        {
                            m_pfnMatrixMixFunction = FUN_141b09a54(6, nInputChannels, nOutputChannels, uMatrixFlags);
                            m_nSrcFormatType = 6;
                        }
                        else if (wValidBitsPerSample == 24)
                        {
                            m_pfnMatrixMixFunction = FUN_141b09a54(5, nInputChannels, nOutputChannels, uMatrixFlags);
                            m_nSrcFormatType = 5;
                        }
                        else
                        {
                            m_pfnMatrixMixFunction = FUN_141b09a54(3, nInputChannels, nOutputChannels, uMatrixFlags);
                            m_nSrcFormatType = 3;
                        }
                    }
                    else if (wBitsPerSample == 24)
                    {
                        if (wValidBitsPerSample == 24)
                        {
                            m_pfnMatrixMixFunction = FUN_141b09a54(4, nInputChannels, nOutputChannels, uMatrixFlags);
                            m_nSrcFormatType = 4;
                        }
                        else
                        {
                            m_pfnMatrixMixFunction = FUN_141b09a54(2, nInputChannels, nOutputChannels, uMatrixFlags);
                            m_nSrcFormatType = 2;
                        }
                    }
                    else if (wBitsPerSample == 16)
                    {
                        m_pfnMatrixMixFunction = FUN_141b09a54(1, nInputChannels, nOutputChannels, uMatrixFlags);
                        m_nSrcFormatType = 1;
                    }
                    else
                    {
                        m_pfnMatrixMixFunction = FUN_141b09a54(0, nInputChannels, nOutputChannels, uMatrixFlags);
                        m_nSrcFormatType = 0;
                    }
                }
                else
                {
                    m_pfnMatrixMixFunction = FUN_141b09a54(7, nInputChannels, nOutputChannels, uMatrixFlags);
                    m_nSrcFormatType = 7;
                }
            }
        }

        if (hr < 0)
        {
            if (m_pfl32MatrixCoefficients != 0)
            {
                CoTaskMemFree(m_pfl32MatrixCoefficients);
                m_pfl32MatrixCoefficients = 0;
            }
            m_pfnMatrixMixFunction = 0;
            m_fIsScalarMatrix = 0;
            m_nSrcFormatType = 7;
        }
    }

    if (hr >= 0)
        m_fIsLocked = 1;
    return hr;
}
}   // namespace f4m_141b029b0

// @f4 0x141b02c84
namespace f4m_141b02c84 {
// src: PC_PDB_2019 0x141b02c84 CXAPOBase::ValidateFormatPair (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route). Stand-in types.

#pragma pack(push, 1)
struct tWAVEFORMATEX
{
    uint16_t wFormatTag;
    uint16_t nChannels;
    uint32_t nSamplesPerSec;
    uint32_t nAvgBytesPerSec;
    uint16_t nBlockAlign;
    uint16_t wBitsPerSample;
    uint16_t cbSize;
};
struct tWAVEFORMATEXTENSIBLE
{
    tWAVEFORMATEX Format;
    uint16_t wValidBitsPerSample;
};
#pragma pack(pop)

struct XAPO_REGISTRATION_PROPERTIES
{
    uint8_t clsid[16];
    wchar_t FriendlyName[256];
    wchar_t CopyrightInfo[256];
    uint32_t MajorVersion;
    uint32_t MinorVersion;
    uint32_t Flags;   // +0x418: 1 channels, 2 frame rate, 4 bits per sample must match
};

class CXAPOBase
{
public:
    virtual void UnlockForProcess();
    const XAPO_REGISTRATION_PROPERTIES* m_pRegistrationProperties;
protected:
    long ValidateFormatPair(const tWAVEFORMATEX* pSupportedFormat, tWAVEFORMATEX* pRequestedFormat, int fOverwrite);
};

long CXAPOBase::ValidateFormatPair(const tWAVEFORMATEX* pSupportedFormat, tWAVEFORMATEX* pRequestedFormat, int fOverwrite)
{
    long hr = 0;
    if (m_pRegistrationProperties->Flags & 1) {
        if (pRequestedFormat->nChannels != pSupportedFormat->nChannels) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pRequestedFormat->nChannels = pSupportedFormat->nChannels;
        }
    }
    if (m_pRegistrationProperties->Flags & 2) {
        if (pRequestedFormat->nSamplesPerSec != pSupportedFormat->nSamplesPerSec) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pRequestedFormat->nSamplesPerSec = pSupportedFormat->nSamplesPerSec;
        }
    }
    if (m_pRegistrationProperties->Flags & 4) {
        if (pRequestedFormat->wBitsPerSample != pSupportedFormat->wBitsPerSample) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pRequestedFormat->wBitsPerSample = pSupportedFormat->wBitsPerSample;
        }
        const tWAVEFORMATEXTENSIBLE* pS = (const tWAVEFORMATEXTENSIBLE*)pSupportedFormat;
        tWAVEFORMATEXTENSIBLE* pR = (tWAVEFORMATEXTENSIBLE*)pRequestedFormat;
        if (pSupportedFormat->wFormatTag == 0xfffe) {
            if (pRequestedFormat->wFormatTag == 0xfffe) {
                if (pR->wValidBitsPerSample != pS->wValidBitsPerSample) {
                    hr = (long)0x88970001;
                    if (fOverwrite)
                        pR->wValidBitsPerSample = pS->wValidBitsPerSample;
                }
            } else if (pRequestedFormat->wBitsPerSample != pS->wValidBitsPerSample) {
                hr = (long)0x88970001;
            }
        } else if (pRequestedFormat->wFormatTag == 0xfffe) {
            if (pR->wValidBitsPerSample != pSupportedFormat->wBitsPerSample) {
                hr = (long)0x88970001;
                if (fOverwrite)
                    pR->wValidBitsPerSample = pSupportedFormat->wBitsPerSample;
            }
        }
    }
    return hr;
}
}   // namespace f4m_141b02c84

// @f4 0x141b02d3c
namespace f4m_141b02d3c {
// src: PC_PDB_2019 0x141b02d3c CXAPOBase::ValidateFormatDefault (PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route). Stand-in types.
#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
struct WAVEFORMATEXTENSIBLE { tWAVEFORMATEX Format; uint16_t wValidBitsPerSample; uint32_t dwChannelMask; _GUID SubFormat; };
#pragma pack(pop)
extern _GUID DAT_142e0a078;

namespace XAPOBaseWaveHlpNameSpace {
int IsValidWaveFormat(const tWAVEFORMATEX* pFormat);
uint16_t TagFromWaveFormat(const tWAVEFORMATEX* pFormat);
}

// Q14: the original builds the IEEE-float SubFormat from the base wave-format GUID with Data1 = tag; a by-value
// helper reproduces it without a body-local GUID (which would add a /GS cookie). Same helper as WaveFormatExtensibleCopy.
static inline _GUID SubFormatFromTag(uint16_t wFormatTag)
{
    _GUID guid = DAT_142e0a078;
    guid.Data1 = wFormatTag;
    return guid;
}

class CXAPOBase
{
protected:
    virtual long ValidateFormatDefault(tWAVEFORMATEX* pFormat, int fOverwrite);
};

long CXAPOBase::ValidateFormatDefault(tWAVEFORMATEX* pFormat, int fOverwrite)
{
    long hr = 0;
    if (!XAPOBaseWaveHlpNameSpace::IsValidWaveFormat(pFormat)) {
        hr = (long)0x80070057;
    } else {
        if (XAPOBaseWaveHlpNameSpace::TagFromWaveFormat(pFormat) != 3) {
            hr = (long)0x88970001;
            if (fOverwrite) {
                if (pFormat->wFormatTag == 0xfffe)
                    ((WAVEFORMATEXTENSIBLE*)pFormat)->SubFormat = SubFormatFromTag(3);
                else
                    pFormat->wFormatTag = 3;
            }
        }
        if (pFormat->nChannels < 1) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pFormat->nChannels = 1;
        } else if (pFormat->nChannels > 0x40) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pFormat->nChannels = 0x40;
        }
        if (pFormat->nSamplesPerSec < 1000) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pFormat->nSamplesPerSec = 1000;
        } else if (pFormat->nSamplesPerSec > 200000) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pFormat->nSamplesPerSec = 200000;
        }
        if (pFormat->wBitsPerSample != 0x20) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pFormat->wBitsPerSample = 0x20;
        }
        if (pFormat->wFormatTag == 0xfffe) {
            if (((WAVEFORMATEXTENSIBLE*)pFormat)->wValidBitsPerSample != 0x20) {
                hr = (long)0x88970001;
                if (fOverwrite)
                    ((WAVEFORMATEXTENSIBLE*)pFormat)->wValidBitsPerSample = 0x20;
            }
        }
    }
    return hr;
}
}   // namespace f4m_141b02d3c

// @f4 0x141b02e34
namespace f4m_141b02e34 {
// src: PC_PDB_2019 0x141b02e34 XAPOAllocateWaveFormatExtensibleCopy (PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).
#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
struct WAVEFORMATEXTENSIBLE { tWAVEFORMATEX Format; uint16_t wValidBitsPerSample; uint32_t dwChannelMask; _GUID SubFormat; };
#pragma pack(pop)
extern _GUID DAT_142e0a078;
unsigned long FUN_141b01454(const tWAVEFORMATEX* pFormat, int bGenerateIfNecessary);
extern "C" __declspec(dllimport) void* __stdcall CoTaskMemAlloc(size_t);

// Q14: by-value helper for the SubFormat (base wave-format GUID with Data1 = tag); a body-local GUID adds a /GS cookie.
static inline _GUID SubFormatFromTag(uint16_t wFormatTag)
{
    _GUID guid = DAT_142e0a078;
    guid.Data1 = wFormatTag;
    return guid;
}

tWAVEFORMATEX* XAPOAllocateWaveFormatExtensibleCopy(const tWAVEFORMATEX* pSourceFormat)
{
    size_t nDestSize;
    if (pSourceFormat->wFormatTag == 0x165) {
        nDestSize = 0x20;
    } else if (pSourceFormat->wFormatTag == 1) {
        nDestSize = 0x12;
    } else {
        nDestSize = 0x12 + (size_t)pSourceFormat->cbSize;
    }
    if (nDestSize < 0x28) { // Q14: a separate clamp to sizeof(WAVEFORMATEXTENSIBLE) after the chain, as the original branches
        nDestSize = 0x28;
    }
    WAVEFORMATEXTENSIBLE* p = (WAVEFORMATEXTENSIBLE*)CoTaskMemAlloc(nDestSize);
    if (p) {
        size_t nCopy;
        if (pSourceFormat->wFormatTag == 0x165) {
            nCopy = 0x20;
        } else if (pSourceFormat->wFormatTag == 1) {
            nCopy = 0x10;
        } else {
            nCopy = 0x12 + (size_t)pSourceFormat->cbSize;
        }
        memcpy(p, pSourceFormat, nCopy);
        memset((uint8_t*)p + nCopy, 0, nDestSize - nCopy);
        if (pSourceFormat->wFormatTag != 0xfffe) {
            p->wValidBitsPerSample = pSourceFormat->wBitsPerSample;
            p->dwChannelMask = FUN_141b01454(pSourceFormat, 1);
            p->Format.cbSize = 22;
            p->Format.wFormatTag = 0xfffe;
            p->SubFormat = SubFormatFromTag(pSourceFormat->wFormatTag);
        }
    }
    return (tWAVEFORMATEX*)p;
}
}   // namespace f4m_141b02e34

// @f4 0x141b02f28
namespace f4m_141b02f28 {
// src: PC_PDB_2019 0x141b02f28 XAPOBaseWaveHlpNameSpace::AllocateWaveFormatExtensibleCopy (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
struct GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
struct WAVEFORMATEXTENSIBLE { tWAVEFORMATEX Format; uint16_t wValidBitsPerSample; uint32_t dwChannelMask; GUID SubFormat; };
#pragma pack(pop)

void* AllocateDefaultAlignedBytes(uint64_t);

namespace XAPOBaseWaveHlpNameSpace {
void WaveFormatExtensibleCopy(const tWAVEFORMATEX*, WAVEFORMATEXTENSIBLE*, uint64_t*, int);

WAVEFORMATEXTENSIBLE* AllocateWaveFormatExtensibleCopy(const tWAVEFORMATEX* pFormatSource, int bGenerateIfNecessary)
{
    uint64_t nDestSize;
    uint64_t nSize; // Q14: temporary for the pre-clamp size
    if (pFormatSource->wFormatTag == 0x165) {
        nSize = 0x20;
    } else if (pFormatSource->wFormatTag == 1) {
        nSize = 0x12;
    } else {
        nSize = 0x12 + (uint64_t)pFormatSource->cbSize;
    }
    nDestSize = (nSize < 0x28) ? 0x28 : nSize; // Q14
    WAVEFORMATEXTENSIBLE* p = (WAVEFORMATEXTENSIBLE*)AllocateDefaultAlignedBytes(nDestSize);
    if (p) {
        WaveFormatExtensibleCopy(pFormatSource, p, &nDestSize, bGenerateIfNecessary);
    }
    return p;
}
}
}   // namespace f4m_141b02f28

// @f4 0x141b02fa8
namespace f4m_141b02fa8 {
// src: PC_PDB_2019 0x141b02fa8 CXAPOBase::IsOutputFormatSupported (PDB name)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD. Stand-in types.

#pragma pack(push, 1)
struct tWAVEFORMATEX
{
    uint16_t wFormatTag;
    uint16_t nChannels;
    uint32_t nSamplesPerSec;
    uint32_t nAvgBytesPerSec;
    uint16_t nBlockAlign;
    uint16_t wBitsPerSample;
    uint16_t cbSize;
};
#pragma pack(pop)

extern "C" __declspec(dllimport) void __stdcall CoTaskMemFree(void*);

namespace XAPOBaseWaveHlpNameSpace
{
    int IsValidWaveFormat(const tWAVEFORMATEX* pFormat);
}
tWAVEFORMATEX* XAPOAllocateWaveFormatExtensibleCopy(const tWAVEFORMATEX* pFormat);

// IXAPO order (IUnknown, then GetRegistrationProperties ... CalcOutputFrames); ValidateFormatDefault is slot 13 (+0x68).
class CXAPOBase
{
public:
    virtual long QueryInterface(const void* riid, void** ppvObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual long GetRegistrationProperties(void** ppRegProps);
    virtual long IsInputFormatSupported(const tWAVEFORMATEX* pOutputFormat, const tWAVEFORMATEX* pRequestedInputFormat, tWAVEFORMATEX** ppSupportedInputFormat);
    virtual long IsOutputFormatSupported(const tWAVEFORMATEX* pInputFormat, const tWAVEFORMATEX* pRequestedOutputFormat, tWAVEFORMATEX** ppSupportedOutputFormat);
    virtual long Initialize(const void* pData, unsigned int cbDataSize);
    virtual void Reset();
    virtual long LockForProcess(unsigned int InputLockedParameterCount, const void* pInputLockedParameters, unsigned int OutputLockedParameterCount, const void* pOutputLockedParameters);
    virtual void UnlockForProcess();
    virtual void Process(unsigned int InputProcessParameterCount, const void* pInputProcessParameters, unsigned int OutputProcessParameterCount, void* pOutputProcessParameters, int IsEnabled);
    virtual unsigned int CalcInputFrames(unsigned int OutputFrameCount);
    virtual unsigned int CalcOutputFrames(unsigned int InputFrameCount);
protected:
    virtual long ValidateFormatDefault(tWAVEFORMATEX* pFormat, int fOverwrite);
    long ValidateFormatPair(const tWAVEFORMATEX* pSupportedFormat, tWAVEFORMATEX* pRequestedFormat, int fOverwrite);
};

long CXAPOBase::IsOutputFormatSupported(const tWAVEFORMATEX* pInputFormat, const tWAVEFORMATEX* pRequestedOutputFormat, tWAVEFORMATEX** ppSupportedOutputFormat)
{
    int fAllocated = 0;
    tWAVEFORMATEX* pSupported = (tWAVEFORMATEX*)pRequestedOutputFormat;
    long hr = ValidateFormatDefault((tWAVEFORMATEX*)pInputFormat, 0);
    if (hr < 0) {
        hr = (long)0x80070057;
    } else {
        if (!XAPOBaseWaveHlpNameSpace::IsValidWaveFormat(pRequestedOutputFormat))
            hr = (long)0x80070057;
        if (hr >= 0) {
            if (ppSupportedOutputFormat) {
                pSupported = XAPOAllocateWaveFormatExtensibleCopy(pRequestedOutputFormat);
                fAllocated = 1;
                hr = pSupported ? 0 : (long)0x8007000e;
            }
        }
        if (hr >= 0) {
            hr = ValidateFormatDefault(pSupported, fAllocated);
            if (hr >= 0)
                hr = ValidateFormatPair(pInputFormat, pSupported, fAllocated);
        }
        if (hr >= 0) {
            if (fAllocated)
                CoTaskMemFree(pSupported);
        } else if (fAllocated && pSupported) {
            if (hr == (long)0x88970001)
                *ppSupportedOutputFormat = pSupported;
            else
                CoTaskMemFree(pSupported);
        }
    }
    return hr;
}
}   // namespace f4m_141b02fa8
