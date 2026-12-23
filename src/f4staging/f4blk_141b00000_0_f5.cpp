// src/f4staging/f4blk_141b00000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b00e8c
namespace f4m_141b00e8c {
extern float DAT_142c48d60;

struct PackedU64
{
    uint32_t lo;
    uint32_t hi;
};

struct MixParameters
{
    void* pInputBuffer;
    void* pOutputBuffer;
    float* pMatrixCoefficients;
    uint64_t unknown18;
    uint32_t srcFormatType;
    PackedU64 inFramesTimesChannels;
    PackedU64 inputChannelCount;
    PackedU64 outputChannelCount;
    int mixWithDestination;
    int isScalarMatrix;
};

struct CXAPOBase
{
    void* vftable;
    void* m_pRegistrationProperties;
    void (*m_pfnMatrixMixFunction)(MixParameters*);
    float* m_pfl32MatrixCoefficients;
    uint32_t m_nSrcFormatType;
    int m_fIsScalarMatrix;
    int m_fIsLocked;
    long m_lReferenceCount;
    void FUN_141b00e8c(void* pInputBuffer, void* pOutputBuffer,
                   unsigned int InputFrameCount, unsigned short InputChannelCount,
                   unsigned short OutputChannelCount, int fMixWithDestination);
};

void CXAPOBase::FUN_141b00e8c(void* pInputBuffer, void* pOutputBuffer,
                   unsigned int InputFrameCount, unsigned short InputChannelCount,
                   unsigned short OutputChannelCount, int fMixWithDestination)
{
    CXAPOBase& self = *this;
    if (pInputBuffer != pOutputBuffer)
    {
        float fl32Volume = DAT_142c48d60;
        MixParameters MatrixParameters;
        MatrixParameters.pInputBuffer = pInputBuffer;
        MatrixParameters.pOutputBuffer = pOutputBuffer;
        MatrixParameters.pMatrixCoefficients = &fl32Volume;
        if (self.m_pfl32MatrixCoefficients != 0)
            MatrixParameters.pMatrixCoefficients = self.m_pfl32MatrixCoefficients;
        MatrixParameters.unknown18 = 0;
        MatrixParameters.srcFormatType = self.m_nSrcFormatType;
        *(uint64_t*)&MatrixParameters.inFramesTimesChannels =
            (uint64_t)((uint32_t)InputChannelCount * InputFrameCount);
        *(uint64_t*)&MatrixParameters.inputChannelCount = (uint64_t)InputChannelCount;
        *(uint64_t*)&MatrixParameters.outputChannelCount = (uint64_t)OutputChannelCount;
        MatrixParameters.mixWithDestination = fMixWithDestination;
        MatrixParameters.isScalarMatrix = self.m_fIsScalarMatrix;
        self.m_pfnMatrixMixFunction(&MatrixParameters);
    }
}
}   // namespace f4m_141b00e8c

// @f4 0x141b00f18
namespace f4m_141b00f18 {
// src: PC_PDB_2019 0x141b00f18 CXAPOBase::UnlockForProcess (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route). Stand-in CXAPOBase layout (offsets from the verified constructor 0x141b016c4).

extern "C" __declspec(dllimport) void __stdcall CoTaskMemFree(void*);

class CXAPOBase
{
public:
    virtual void UnlockForProcess();
    const void* m_pRegistrationProperties;
    void* m_pfnMatrixMixFunction;
    void* m_pfl8ChannelMatrix;
    uint32_t m_SrcFormatType;
    int m_fIsScalarMatrix;
    int m_fIsLocked;
    long m_lReferenceCount;
};

void CXAPOBase::UnlockForProcess()
{
    m_fIsLocked = 0;
    if (m_pfl8ChannelMatrix) {
        CoTaskMemFree(m_pfl8ChannelMatrix);
        m_pfl8ChannelMatrix = 0;
    }
    m_pfnMatrixMixFunction = 0;
    m_SrcFormatType = 7;
    m_fIsScalarMatrix = 1;
}
}   // namespace f4m_141b00f18
