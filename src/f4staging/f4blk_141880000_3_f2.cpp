// src/f4staging/f4blk_141880000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418831c0
namespace f4m_1418831c0 {
struct hkbUtils {
	static float calcTimeDeltaAdjustedGain(float gain, float currentTimestep, float baseTimestep);
};
// src: PC_PDB_2019 0x1418831c0
float hkbUtils::calcTimeDeltaAdjustedGain(float gain, float currentTimestep, float baseTimestep)
{
	if (baseTimestep <= 0.0f) return gain;
	float r = 1.0f - powf(1.0f - gain, currentTimestep / baseTimestep);
	return hkMath::clamp<float, float, float>(r, 0.0f, 1.0f);
}
}   // namespace f4m_1418831c0
