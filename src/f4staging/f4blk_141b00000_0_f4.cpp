// src/f4staging/f4blk_141b00000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b00fbc
namespace f4m_141b00fbc {
struct XAPO_REGISTRATION_PROPERTIES;

struct CXAPOBase_ {
    void* pVtable;
    const XAPO_REGISTRATION_PROPERTIES* m_pRegistrationProperties;
    void* m_pfnMatrixMixFunction;
    float* m_pfl32MatrixCoefficients;
    unsigned int m_nSrcFormatType;
    int m_fIsScalarMatrix;
    int m_fIsLocked;
    long m_lReferenceCount;
};

extern "C" { extern void (*DAT_142c18600)(void*); }

// src: PC_PDB_2019 0x141b00fbc
void FUN_141b00fbc(CXAPOBase_* apThis) {
    if (apThis->m_pfl32MatrixCoefficients != 0) {
        DAT_142c18600(apThis->m_pfl32MatrixCoefficients);
        apThis->m_pfl32MatrixCoefficients = 0;
    }
}
}   // namespace f4m_141b00fbc
