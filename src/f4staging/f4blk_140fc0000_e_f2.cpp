// src/f4staging/f4blk_140fc0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140fce290
namespace f4m_140fce290 {
// src: PC_PDB_2019 0x140fce290

extern float g_145ad6f00;

class NiMatrix3 {
public:
	bool ToEulerAnglesZXY(float& rfZAngle, float& rfXAngle, float& rfYAngle) const;

	float m_pEntry[3][3];
};

class TESObjectREFR {
public:
	void SetAngleOnReferenceX(float afx);
	void SetAngleOnReferenceZ(float afz);
};

class Projectile : public TESObjectREFR {
public:
	void SetProjectileOrientation(const NiMatrix3& aRot);
};

void Projectile::SetProjectileOrientation(const NiMatrix3& aRot)
{
	float fy;
	float fz;
	float fx;
	aRot.ToEulerAnglesZXY(fz, fx, fy);
	SetAngleOnReferenceZ(fz);

	float fClamped = g_145ad6f00 * 89.0f;
	if (fx < -fClamped) {
		SetAngleOnReferenceX(-fClamped);
	} else {
		if (fx <= fClamped) {
			fClamped = fx;
		}
		SetAngleOnReferenceX(fClamped);
	}
}
}   // namespace f4m_140fce290
