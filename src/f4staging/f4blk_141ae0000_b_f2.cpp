// src/f4staging/f4blk_141ae0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141aebc30
namespace f4m_141aebc30 {
namespace BSAudioEffects
{
struct BSIAudioEffectParameters
{
	virtual int GetType() const = 0;
	virtual int GetParameterId() const = 0;
};

struct BSOverdriveParams : BSIAudioEffectParameters
{
	float fInGain;
	float fOutGain;
	float fLowThresh;
	float fHighThresh;

	virtual bool IsEqual(const BSIAudioEffectParameters& arOther) const;
};
}

// src: PC_PDB_2019 0x141aebc30
bool BSAudioEffects::BSOverdriveParams::IsEqual(const BSIAudioEffectParameters& arOther) const
{
	const int otherId = arOther.GetParameterId();
	const int ownId = GetParameterId();
	const BSOverdriveParams& other = static_cast<const BSOverdriveParams&>(arOther);
	bool result = otherId == ownId;
	if (result)
		result = fInGain == other.fInGain && fOutGain == other.fOutGain && fHighThresh == other.fHighThresh && fLowThresh == other.fLowThresh;
	return result;
}
}   // namespace f4m_141aebc30
