// src/f4staging/f4blk_142550000_c_f2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>

// @f4 0x14255ccd0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14255ccd0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PDB 1.10.155 (class, struct and member names of the stand-in type)
namespace BSNavmeshObstacleCutter
{
	struct Segment
	{
		NiPoint3 Pos0;
		NiPoint3 Pos1;

		float GetPosition(const NiPoint3& arPos, float afHeight) const; // src: PC_PDB_2019 0x14255ccd0
	};
}

// src: PC_PDB_2019 0x14255ccd0
float BSNavmeshObstacleCutter::Segment::GetPosition(const NiPoint3& arPos, float afHeight) const
{
	NiPoint3 kVec = arPos - Pos0;
	NiPoint3 kDir = Pos1 - Pos0;
	float fLengthSquared = kDir.Dot(kDir);
	float fDot = kDir.Dot(kVec);
	float fFactor;
	if (fDot > 0.0f && fDot < fLengthSquared)
		fFactor = fDot / fLengthSquared;
	else
		fFactor = fDot <= 0.0f ? 0.0f : 1.0f;
	NiPoint3 kPoint = Pos0 + kDir * fFactor;
	float fX = arPos.x - kPoint.x;
	float fY = arPos.y - kPoint.y;
	float fZ = arPos.z - kPoint.z;
	if (fZ > afHeight)
		fZ -= afHeight;
	else if (fZ > 0.0f)
		fZ = 0.0f;
	if (fY * fY + fX * fX >= 25.0f || fabsf(fZ) >= 64.0f)
		return -FLT_MAX;
	return 1.0f - fFactor;
}
}   // namespace f4m_14255ccd0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
