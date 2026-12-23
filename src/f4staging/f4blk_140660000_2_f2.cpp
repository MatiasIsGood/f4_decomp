// src/f4staging/f4blk_140660000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140662580
namespace f4m_140662580 {
class ActorValueInfo;

class ActorValueOwner
{
public:
	virtual ~ActorValueOwner();
	virtual float GetActorValue(const ActorValueInfo& arInfo);
};

// Stand-in for the bases of TESObjectREFR that precede its ActorValueOwner.
class TESObjectREFR
{
public:
	char pad00[0x58];
	ActorValueOwner actorValueOwner;
};

extern const float DAT_142c48d60; // 1.0f

// Combat formula tuning values (initialised data; names unknown).
extern float DAT_143729e40; // resistance scale (1.0)
extern float DAT_143729e58; // resistance offset (0.0)
extern float DAT_143729e10; // damage scale (0.25)
extern float DAT_143729e28; // damage offset (0.0)
extern float DAT_143729e70; // exponent (0.5)
extern float DAT_143729e88; // maximum reduction (0.01 -> at most 99% of the damage is kept)
extern float DAT_143729ea0; // minimum reduction (0.85 -> at least 15% of the damage is kept)

// The resistance lambda from CombatFormulas.cpp; its closure type cannot be named, so the captures are modelled here
// and the call operator is named by placeholder.
struct CombatFormulasResistanceLambda
{
	const float& rfResistanceBonus;
	TESObjectREFR* pTarget;

	float FUN_140662580(float afPreResistDamage, const ActorValueInfo& arResistanceActorValue) const;
};

// src: PC_PDB_2019 0x140662580 (lambda operator() in CombatFormulas.cpp)
float CombatFormulasResistanceLambda::FUN_140662580(float afPreResistDamage, const ActorValueInfo& arResistanceActorValue) const
{
	const float fScale = DAT_143729e40;
	const float fOffset = DAT_143729e58;
	float fResult = afPreResistDamage;
	const float fResistance = (pTarget->actorValueOwner.GetActorValue(arResistanceActorValue) + rfResistanceBonus) * fScale + fOffset;
	if (fResistance > 0.0f)
	{
		float fMult = powf((DAT_143729e10 * afPreResistDamage + DAT_143729e28) / fResistance, DAT_143729e70);
		const float fMax = DAT_142c48d60 - DAT_143729e88;
		const float fMin = DAT_142c48d60 - DAT_143729ea0;
		if (fMult > fMax)
			fMult = fMax;
		else if (fMult < fMin)
			fMult = fMin;
		fResult = fMult * afPreResistDamage;
	}
	return fResult;
}
}   // namespace f4m_140662580
