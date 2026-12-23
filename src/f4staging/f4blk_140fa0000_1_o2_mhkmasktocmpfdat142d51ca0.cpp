// src/f4staging/f4blk_140fa0000_1_o2_mhkmasktocmpfdat142d51ca0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142d51ca0
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
extern "C" {
extern __declspec(align(16)) const int DAT_142d51ca0[16 * 4];     // this unit's float comparison mask table
}

// @f4 0x140fa1df0
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_140fa1df0 {


#define HK_MASKTOCMP_F DAT_142d51ca0

class bhkCharacterController
{
public:
	virtual void unk00();
	virtual void unk01();
	virtual void unk02();
	virtual void unk03();
	virtual void unk04();
	virtual void unk05();
	virtual void unk06();
	virtual void unk07();
	virtual void unk08();
	virtual void unk09();
	virtual void unk10();
	virtual void unk11();
	virtual void unk12();
	virtual void unk13();
	virtual void unk14();
	virtual void unk15();
	virtual void unk16();
	virtual void unk17();
	virtual void unk18();
	virtual void unk19();
	virtual void unk20();
	virtual void unk21();
	virtual void unk22();
	virtual void unk23();
	virtual void unk24();
	virtual void unk25();
	virtual void unk26();
	virtual void unk27();
	virtual void unk28();
	virtual void unk29();
	virtual void unk30();
	virtual void unk31();
	virtual void unk32();
	virtual void unk33();
	virtual void unk34();
	virtual void unk35();
	virtual void unk36();
	virtual void unk37();
	virtual void unk38();
	virtual void unk39();
	virtual void unk40();
	virtual void unk41();
	virtual void unk42();
	virtual void unk43();
	virtual void unk44();
	virtual void unk45();
	virtual void unk46();
	virtual void unk47();
	virtual void unk48();
	virtual void unk49();
	virtual void unk50();
	virtual void unk51();
	virtual void unk52();
	virtual void GetPredictedPositionImpl(hkVector4f& arPos, bool bWantActualVelocity) const;   // +0x1a8 (slot 53)
	virtual void unk53();
	virtual void unk54();
	virtual void unk55();
	virtual void unk56();
	virtual void GetLinearVelocity(hkVector4f& arLinVel) const;   // +0x1c8 (slot 57)

	void GetPredictedPosition(NiPoint3& arPos) const;
};

// src: PC_PDB_2019 0x140fa1df0
void bhkCharacterController::GetPredictedPosition(NiPoint3& arPos) const
{
	hkVector4f hkp;
	GetPredictedPositionImpl(hkp, true);
	// 69.99125f is the Havok-to-game unit scale the executable keeps as the const float fHk2BSScaleSC (DAT_1437b28c0)
	hkFloat32 vx = (hkFloat32)hkp.getComponent(0);
	arPos.x = vx * 69.99125f;
	hkFloat32 vy = (hkFloat32)hkp.getComponent(1);
	arPos.y = vy * 69.99125f;
	hkFloat32 vz = (hkFloat32)hkp.getComponent(2);
	arPos.z = vz * 69.99125f;
}
}   // namespace f4m_140fa1df0
#pragma pop_macro("HK_MASKTOCMP_F")
