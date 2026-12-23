// src/f4staging/f4blk_140e80000_d_o2_mhkmasktocmpfdat142d42600.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142d42600
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
extern "C" { extern __declspec(align(16)) const int DAT_142d42600[16*4]; }

// @f4 0x140e8da20
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_140e8da20 {


#define HK_MASKTOCMP_F DAT_142d42600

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
	virtual void unk53();
	virtual void unk54();
	virtual void unk55();
	virtual void unk56();
	virtual void GetLinearVelocity(hkVector4f& arLinVel) const;
	void GetLinearVelocity(NiPoint3& arLinVel) const;
};


// FUN_140e8da20: 158 bytes.
// Real name (PC_PDB_2019): bhkCharacterController::GetLinearVelocity
// Declaration: void bhkCharacterController::GetLinearVelocity(NiPoint3& arLinVel) const
// Decorated: ?GetLinearVelocity@bhkCharacterController@@QEBAXAEAVNiPoint3@@@Z
// Locals: hkp
// Original source file: Game/AI/AIProcess_MiddleHigh.cpp
// Tag it: // src: PC_PDB_2019 0x140e8da20
void bhkCharacterController::GetLinearVelocity(NiPoint3& arLinVel) const
{
	hkVector4f hkp;
	GetLinearVelocity(hkp);
	hkFloat32 vx = (hkFloat32)hkp.getComponent(0);
	arLinVel.x = vx * 69.99125f;
	hkFloat32 vy = (hkFloat32)hkp.getComponent(1);
	arLinVel.y = vy * 69.99125f;
	hkFloat32 vz = (hkFloat32)hkp.getComponent(2);
	arLinVel.z = vz * 69.99125f;
}
}   // namespace f4m_140e8da20
#pragma pop_macro("HK_MASKTOCMP_F")
