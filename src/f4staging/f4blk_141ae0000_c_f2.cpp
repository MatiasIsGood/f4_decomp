// src/f4staging/f4blk_141ae0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141aec2b0
namespace f4m_141aec2b0 {
// src: PC_PDB_2019 0x141aec2b0

class BSIAudioEffectParameters
{
public:
    virtual ~BSIAudioEffectParameters();
    virtual int32_t GetType() const;
};

namespace BSAudioEffects
{
    class BSStateVariableFilterParams : public BSIAudioEffectParameters
    {
    public:
        enum FILTER_MODE
        {
            FILTER_MODE_LOWPASS = 0,
            FILTER_MODE_HIGHPASS = 1,
            FILTER_MODE_BANDPASS = 2
        };

        virtual bool IsEqual(const BSIAudioEffectParameters& arOther) const;

        float fCenterFreq;
        float fQValue;
        FILTER_MODE eFilterMode;
    };
}

bool BSAudioEffects::BSStateVariableFilterParams::IsEqual(const BSIAudioEffectParameters& arOther) const
{
    const BSStateVariableFilterParams& other = static_cast<const BSStateVariableFilterParams&>(arOther);
    bool bEqual = arOther.GetType() == GetType();
    if (bEqual)
    {
        bEqual = fCenterFreq == other.fCenterFreq
              && fQValue == other.fQValue
              && eFilterMode == other.eFilterMode;
    }
    return bEqual;
}
}   // namespace f4m_141aec2b0

// @f4 0x141aec840
namespace f4m_141aec840 {
// src: PDB 1.10.155
struct BSIAudioEffectParameters
{
    virtual ~BSIAudioEffectParameters() {}
    virtual unsigned int GetKey() const = 0;
};

// src: PDB 1.10.155
struct BSDelayEffectParams : BSIAudioEffectParameters
{
    float WetPct;
    float FeedbackPct;
    unsigned int DelayMS;
};

bool FUN_141aec840(BSDelayEffectParams *aThis, const BSIAudioEffectParameters *aOther)
{
    unsigned int otherKey = aOther->GetKey();
    bool result = (otherKey == aThis->GetKey());
    if (result)
    {
        const BSDelayEffectParams *other = static_cast<const BSDelayEffectParams *>(aOther);
        result = aThis->WetPct == other->WetPct
              && aThis->FeedbackPct == other->FeedbackPct
              && aThis->DelayMS == other->DelayMS;
    }
    return result;
}
}   // namespace f4m_141aec840
