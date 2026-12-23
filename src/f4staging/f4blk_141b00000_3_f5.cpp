// src/f4staging/f4blk_141b00000_3_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b030a4
namespace f4m_141b030a4 {
// src: PC_PDB_2019 0x141b030a4 CXAPOBase::IsInputFormatSupported (PDB name)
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

long CXAPOBase::IsInputFormatSupported(const tWAVEFORMATEX* pOutputFormat, const tWAVEFORMATEX* pRequestedInputFormat, tWAVEFORMATEX** ppSupportedInputFormat)
{
    int fAllocated = 0;
    tWAVEFORMATEX* pSupported = (tWAVEFORMATEX*)pRequestedInputFormat;
    long hr = ValidateFormatDefault((tWAVEFORMATEX*)pOutputFormat, 0);
    if (hr < 0) {
        hr = (long)0x80070057;
    } else {
        if (!XAPOBaseWaveHlpNameSpace::IsValidWaveFormat(pRequestedInputFormat))
            hr = (long)0x80070057;
        if (hr >= 0) {
            if (ppSupportedInputFormat) {
                pSupported = XAPOAllocateWaveFormatExtensibleCopy(pRequestedInputFormat);
                fAllocated = 1;
                hr = pSupported ? 0 : (long)0x8007000e;
            }
        }
        if (hr >= 0) {
            hr = ValidateFormatDefault(pSupported, fAllocated);
            if (hr >= 0)
                hr = ValidateFormatPair(pOutputFormat, pSupported, fAllocated);
        }
        if (hr >= 0) {
            if (fAllocated)
                CoTaskMemFree(pSupported);
        } else if (fAllocated && pSupported) {
            if (hr == (long)0x88970001)
                *ppSupportedInputFormat = pSupported;
            else
                CoTaskMemFree(pSupported);
        }
    }
    return hr;
}
}   // namespace f4m_141b030a4
