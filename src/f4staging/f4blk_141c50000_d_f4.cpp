// src/f4staging/f4blk_141c50000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c5d4c0
namespace f4m_141c5d4c0 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    const char* m_pData;   // +0x00
};

// src: PC_PDB_2019 (NiPSysModifierCtlr)
class NiPSysModifierCtlr {
public:
    virtual void Unk00();
    virtual ~NiPSysModifierCtlr();

protected:
    NiPSysModifierCtlr(const BSFixedString& arName);

public:
    uint8_t m_pad008[0x58];   // to +0x60
};

// src: PC_PDB_2019 0x141c5d4c0 (NiPSysEmitterCtlr)
class NiPSysEmitterCtlr : public NiPSysModifierCtlr {
public:
    NiPSysEmitterCtlr(const char* pcModifierName);

    void* m_spEmitterActiveInterpolator;   // +0x60
    void* m_pkLastBirthRateInterpolator;   // +0x68

    // volatile so cl keeps the -FLT_MAX store after the zero stores: the game
    // stores 0x60, 0x68, 0x74, 0x78 first, then 0x70.
    volatile float m_fLastScaledTime;      // +0x70

    float fFracParticle;                   // +0x74
    bool m_bLastActive;                    // +0x78
};

// The modifier name is wrapped in a temporary BSFixedString for the base ctor;
// the temporary's destructor makes this an /EHsc-less build in the game (no
// C++ EH state in the target), so the checker takes its no-/EHsc pass.
NiPSysEmitterCtlr::NiPSysEmitterCtlr(const char* pcModifierName)
    : NiPSysModifierCtlr(BSFixedString(pcModifierName))
    , m_spEmitterActiveInterpolator(0)
    , m_pkLastBirthRateInterpolator(0)
    , fFracParticle(0.0f)
    , m_bLastActive(false)
    , m_fLastScaledTime(-3.402823466e+38f)
{
}
}   // namespace f4m_141c5d4c0
