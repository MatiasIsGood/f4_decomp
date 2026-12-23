// src/f4staging/f4blk_142a80000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a8c8a0
namespace f4m_142a8c8a0 {
// src: PC_PDB_2019 0x142a8c8a0: fVATSAPCostStimpak. One definition, two functions: its dynamic initializer 0x142a8c8a0 and its atexit
// destructor 0x142bd1440.
SettingT<GameSettingCollection> fVATSAPCostStimpak("fVATSAPCostStimpak", 20.0f);
}   // namespace f4m_142a8c8a0

// @f4 0x142a8c910
namespace f4m_142a8c910 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
	~MemoryContextScope() { DAT_146a8c9c0 = saved; }
	uint32_t saved;
};

// src: RTTI (GameSettingCollection); Add is slot 1
class GameSettingCollection
{
public:
	virtual ~GameSettingCollection();
	virtual void Add(void* setting);
};

extern GameSettingCollection* DAT_1458e1030;   // the singleton
extern unsigned char DAT_143782ec0[];         // the setting object
void FUN_1400240b0();                          // creates the singleton on first use
void DestroyGameSetting_fVATSAPCostWeaponThrown();
int FUN_142936bcc(void (*function)());         // atexit

// src: STRING "fVATSAPCostWeaponThrown" (the key of the setting at DAT_143782ec0)
void InitGameSetting_fVATSAPCostWeaponThrown()
{
	{
		MemoryContextScope scope(0x63);
		FUN_1400240b0();
		DAT_1458e1030->Add(DAT_143782ec0);
	}
	FUN_142936bcc(DestroyGameSetting_fVATSAPCostWeaponThrown);
}
}   // namespace f4m_142a8c910

// @f4 0x142a8c980
namespace f4m_142a8c980 {
// src: PC_PDB_2019 0x142a8c980: fVATSBackgroundRectScale. One definition, two functions: its dynamic initializer 0x142a8c980 and its atexit
// destructor 0x142bd14c0.
SettingT<INISettingCollection> fVATSBackgroundRectScale("fVATSBackgroundRectScale:Interface", 1.0f);
}   // namespace f4m_142a8c980

// @f4 0x142a8c9f0
namespace f4m_142a8c9f0 {
// src: PC_PDB_2019 0x142a8c9f0: fVATSEnterSec. One definition, two functions: its dynamic initializer 0x142a8c9f0 and its atexit
// destructor 0x142bd1500.
SettingT<INISettingCollection> fVATSEnterSec("fVATSEnterSec:VATS", 0.0f);
}   // namespace f4m_142a8c9f0

// @f4 0x142a8ca60
namespace f4m_142a8ca60 {
// src: PC_PDB_2019 0x142a8ca60: fVATSExitSec. One definition, two functions: its dynamic initializer 0x142a8ca60 and its atexit
// destructor 0x142bd1540.
SettingT<INISettingCollection> fVATSExitSec("fVATSExitSec:VATS", 0.0f);
}   // namespace f4m_142a8ca60

// @f4 0x142a8cad0
namespace f4m_142a8cad0 {
// src: PC_PDB_2019 0x142a8cad0: fVATSFreeLookFOVPercent. One definition, two functions: its dynamic initializer 0x142a8cad0 and its atexit
// destructor 0x142bd1580.
SettingT<INISettingCollection> fVATSFreeLookFOVPercent("fVATSFreeLookFOVPercent:VATS", 0.6f);
}   // namespace f4m_142a8cad0

// @f4 0x142a8cb40
namespace f4m_142a8cb40 {
// src: PC_PDB_2019 0x142a8cb40: fVATSInitialTargetAngleWeight. One definition, two functions: its dynamic initializer 0x142a8cb40 and its atexit
// destructor 0x142bd15c0.
SettingT<INISettingCollection> fVATSInitialTargetAngleWeight("fVATSInitialTargetAngleWeight:VATS", 10.0f);
}   // namespace f4m_142a8cb40

// @f4 0x142a8cbb0
namespace f4m_142a8cbb0 {
// src: PC_PDB_2019 0x142a8cbb0: fVATSInputFreeLookDelay. One definition, two functions: its dynamic initializer 0x142a8cbb0 and its atexit
// destructor 0x142bd1600.
SettingT<INISettingCollection> fVATSInputFreeLookDelay("fVATSInputFreeLookDelay:VATS", 0.5f);
}   // namespace f4m_142a8cbb0

// @f4 0x142a8cc20
namespace f4m_142a8cc20 {
// src: PC_PDB_2019 0x142a8cc20: fVATSLongBurstFakeShotFreq. One definition, two functions: its dynamic initializer 0x142a8cc20 and its atexit
// destructor 0x142bd1640.
SettingT<INISettingCollection> fVATSLongBurstFakeShotFreq("fVATSLongBurstFakeShotFreq:VATS", 0.5f);
}   // namespace f4m_142a8cc20

// @f4 0x142a8cc90
namespace f4m_142a8cc90 {
// src: PC_PDB_2019 0x142a8cc90: fVATSMouseLimbPickMinimumPrecision. One definition, two functions: its dynamic initializer 0x142a8cc90 and its atexit
// destructor 0x142bd1680.
SettingT<INISettingCollection> fVATSMouseLimbPickMinimumPrecision("fVATSMouseLimbPickMinimumPrecision:Interface", 0.9985f);
}   // namespace f4m_142a8cc90

// @f4 0x142a8cd00
namespace f4m_142a8cd00 {
// src: PC_PDB_2019 0x142a8cd00: fVATSOcclusionQueryIssueSec. One definition, two functions: its dynamic initializer 0x142a8cd00 and its atexit
// destructor 0x142bd16c0.
SettingT<INISettingCollection> fVATSOcclusionQueryIssueSec("fVATSOcclusionQueryIssueSec:VATS", 0.5f);
}   // namespace f4m_142a8cd00

// @f4 0x142a8cd70
namespace f4m_142a8cd70 {
// src: PC_PDB_2019 0x142a8cd70: fVATSOffscreenPartFocusDelay. One definition, two functions: its dynamic initializer 0x142a8cd70 and its atexit
// destructor 0x142bd1700.
SettingT<INISettingCollection> fVATSOffscreenPartFocusDelay("fVATSOffscreenPartFocusDelay:VATS", 1.5f);
}   // namespace f4m_142a8cd70

// @f4 0x142a8cde0
namespace f4m_142a8cde0 {
// src: PC_PDB_2019 0x142a8cde0: fVATSPartChanceUpdateSec. One definition, two functions: its dynamic initializer 0x142a8cde0 and its atexit
// destructor 0x142bd1740.
SettingT<INISettingCollection> fVATSPartChanceUpdateSec("fVATSPartChanceUpdateSec:VATS", 2.0f);
}   // namespace f4m_142a8cde0

// @f4 0x142a8ce50
namespace f4m_142a8ce50 {
// src: PC_PDB_2019 0x142a8ce50: fVATSPartSelectDistanceWeight. One definition, two functions: its dynamic initializer 0x142a8ce50 and its atexit
// destructor 0x142bd1780.
SettingT<INISettingCollection> fVATSPartSelectDistanceWeight("fVATSPartSelectDistanceWeight:VATS", 0.3f);
}   // namespace f4m_142a8ce50

// @f4 0x142a8cec0
namespace f4m_142a8cec0 {
// src: PC_PDB_2019 0x142a8cec0: fVATSPlayerCachedNavmeshLocationMaxDistance. One definition, two functions: its dynamic initializer 0x142a8cec0 and its atexit
// destructor 0x142bd17c0.
SettingT<INISettingCollection> fVATSPlayerCachedNavmeshLocationMaxDistance("fVATSPlayerCachedNavmeshLocationMaxDistance:VATS", 100.0f);
}   // namespace f4m_142a8cec0

// @f4 0x142a8cf30
namespace f4m_142a8cf30 {
// src: PC_PDB_2019 0x142a8cf30: fVATSPotentialTargetRaycastDist. One definition, two functions: its dynamic initializer 0x142a8cf30 and its atexit
// destructor 0x142bd1800.
SettingT<INISettingCollection> fVATSPotentialTargetRaycastDist("fVATSPotentialTargetRaycastDist:VATS", 3500.0f);
}   // namespace f4m_142a8cf30

// @f4 0x142a8cfa0
namespace f4m_142a8cfa0 {
// src: PC_PDB_2019 0x142a8cfa0: fVATSTargetSelectSec. One definition, two functions: its dynamic initializer 0x142a8cfa0 and its atexit
// destructor 0x142bd1840.
SettingT<INISettingCollection> fVATSTargetSelectSec("fVATSTargetSelectSec:VATS", 0.5f);
}   // namespace f4m_142a8cfa0
