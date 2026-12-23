// src/f4staging/f4blk_142bd0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bd1440
namespace f4m_142bd1440 {
// src: PC_PDB_2019 0x142a8c8a0: fVATSAPCostStimpak. One definition, two functions: its dynamic initializer 0x142a8c8a0 and its atexit
// destructor 0x142bd1440.
SettingT<GameSettingCollection> fVATSAPCostStimpak("fVATSAPCostStimpak", 20.0f);
}   // namespace f4m_142bd1440

// @f4 0x142bd14c0
namespace f4m_142bd14c0 {
// src: PC_PDB_2019 0x142a8c980: fVATSBackgroundRectScale. One definition, two functions: its dynamic initializer 0x142a8c980 and its atexit
// destructor 0x142bd14c0.
SettingT<INISettingCollection> fVATSBackgroundRectScale("fVATSBackgroundRectScale:Interface", 1.0f);
}   // namespace f4m_142bd14c0

// @f4 0x142bd1500
namespace f4m_142bd1500 {
// src: PC_PDB_2019 0x142a8c9f0: fVATSEnterSec. One definition, two functions: its dynamic initializer 0x142a8c9f0 and its atexit
// destructor 0x142bd1500.
SettingT<INISettingCollection> fVATSEnterSec("fVATSEnterSec:VATS", 0.0f);
}   // namespace f4m_142bd1500

// @f4 0x142bd1540
namespace f4m_142bd1540 {
// src: PC_PDB_2019 0x142a8ca60: fVATSExitSec. One definition, two functions: its dynamic initializer 0x142a8ca60 and its atexit
// destructor 0x142bd1540.
SettingT<INISettingCollection> fVATSExitSec("fVATSExitSec:VATS", 0.0f);
}   // namespace f4m_142bd1540

// @f4 0x142bd1580
namespace f4m_142bd1580 {
// src: PC_PDB_2019 0x142a8cad0: fVATSFreeLookFOVPercent. One definition, two functions: its dynamic initializer 0x142a8cad0 and its atexit
// destructor 0x142bd1580.
SettingT<INISettingCollection> fVATSFreeLookFOVPercent("fVATSFreeLookFOVPercent:VATS", 0.6f);
}   // namespace f4m_142bd1580

// @f4 0x142bd15c0
namespace f4m_142bd15c0 {
// src: PC_PDB_2019 0x142a8cb40: fVATSInitialTargetAngleWeight. One definition, two functions: its dynamic initializer 0x142a8cb40 and its atexit
// destructor 0x142bd15c0.
SettingT<INISettingCollection> fVATSInitialTargetAngleWeight("fVATSInitialTargetAngleWeight:VATS", 10.0f);
}   // namespace f4m_142bd15c0

// @f4 0x142bd1600
namespace f4m_142bd1600 {
// src: PC_PDB_2019 0x142a8cbb0: fVATSInputFreeLookDelay. One definition, two functions: its dynamic initializer 0x142a8cbb0 and its atexit
// destructor 0x142bd1600.
SettingT<INISettingCollection> fVATSInputFreeLookDelay("fVATSInputFreeLookDelay:VATS", 0.5f);
}   // namespace f4m_142bd1600

// @f4 0x142bd1640
namespace f4m_142bd1640 {
// src: PC_PDB_2019 0x142a8cc20: fVATSLongBurstFakeShotFreq. One definition, two functions: its dynamic initializer 0x142a8cc20 and its atexit
// destructor 0x142bd1640.
SettingT<INISettingCollection> fVATSLongBurstFakeShotFreq("fVATSLongBurstFakeShotFreq:VATS", 0.5f);
}   // namespace f4m_142bd1640

// @f4 0x142bd1680
namespace f4m_142bd1680 {
// src: PC_PDB_2019 0x142a8cc90: fVATSMouseLimbPickMinimumPrecision. One definition, two functions: its dynamic initializer 0x142a8cc90 and its atexit
// destructor 0x142bd1680.
SettingT<INISettingCollection> fVATSMouseLimbPickMinimumPrecision("fVATSMouseLimbPickMinimumPrecision:Interface", 0.9985f);
}   // namespace f4m_142bd1680

// @f4 0x142bd16c0
namespace f4m_142bd16c0 {
// src: PC_PDB_2019 0x142a8cd00: fVATSOcclusionQueryIssueSec. One definition, two functions: its dynamic initializer 0x142a8cd00 and its atexit
// destructor 0x142bd16c0.
SettingT<INISettingCollection> fVATSOcclusionQueryIssueSec("fVATSOcclusionQueryIssueSec:VATS", 0.5f);
}   // namespace f4m_142bd16c0

// @f4 0x142bd1700
namespace f4m_142bd1700 {
// src: PC_PDB_2019 0x142a8cd70: fVATSOffscreenPartFocusDelay. One definition, two functions: its dynamic initializer 0x142a8cd70 and its atexit
// destructor 0x142bd1700.
SettingT<INISettingCollection> fVATSOffscreenPartFocusDelay("fVATSOffscreenPartFocusDelay:VATS", 1.5f);
}   // namespace f4m_142bd1700

// @f4 0x142bd1740
namespace f4m_142bd1740 {
// src: PC_PDB_2019 0x142a8cde0: fVATSPartChanceUpdateSec. One definition, two functions: its dynamic initializer 0x142a8cde0 and its atexit
// destructor 0x142bd1740.
SettingT<INISettingCollection> fVATSPartChanceUpdateSec("fVATSPartChanceUpdateSec:VATS", 2.0f);
}   // namespace f4m_142bd1740

// @f4 0x142bd1780
namespace f4m_142bd1780 {
// src: PC_PDB_2019 0x142a8ce50: fVATSPartSelectDistanceWeight. One definition, two functions: its dynamic initializer 0x142a8ce50 and its atexit
// destructor 0x142bd1780.
SettingT<INISettingCollection> fVATSPartSelectDistanceWeight("fVATSPartSelectDistanceWeight:VATS", 0.3f);
}   // namespace f4m_142bd1780

// @f4 0x142bd17c0
namespace f4m_142bd17c0 {
// src: PC_PDB_2019 0x142a8cec0: fVATSPlayerCachedNavmeshLocationMaxDistance. One definition, two functions: its dynamic initializer 0x142a8cec0 and its atexit
// destructor 0x142bd17c0.
SettingT<INISettingCollection> fVATSPlayerCachedNavmeshLocationMaxDistance("fVATSPlayerCachedNavmeshLocationMaxDistance:VATS", 100.0f);
}   // namespace f4m_142bd17c0

// @f4 0x142bd1800
namespace f4m_142bd1800 {
// src: PC_PDB_2019 0x142a8cf30: fVATSPotentialTargetRaycastDist. One definition, two functions: its dynamic initializer 0x142a8cf30 and its atexit
// destructor 0x142bd1800.
SettingT<INISettingCollection> fVATSPotentialTargetRaycastDist("fVATSPotentialTargetRaycastDist:VATS", 3500.0f);
}   // namespace f4m_142bd1800

// @f4 0x142bd1840
namespace f4m_142bd1840 {
// src: PC_PDB_2019 0x142a8cfa0: fVATSTargetSelectSec. One definition, two functions: its dynamic initializer 0x142a8cfa0 and its atexit
// destructor 0x142bd1840.
SettingT<INISettingCollection> fVATSTargetSelectSec("fVATSTargetSelectSec:VATS", 0.5f);
}   // namespace f4m_142bd1840

// @f4 0x142bd1880
namespace f4m_142bd1880 {
// src: PC_PDB_2019 0x142a8d010: fVATSTargetUpdateSec. One definition, two functions: its dynamic initializer 0x142a8d010 and its atexit
// destructor 0x142bd1880.
SettingT<INISettingCollection> fVATSTargetUpdateSec("fVATSTargetUpdateSec:VATS", 1.0f);
}   // namespace f4m_142bd1880

// @f4 0x142bd18c0
namespace f4m_142bd18c0 {
// src: PC_PDB_2019 0x142a8d080: fVATSThumbstickSelectionAngle. One definition, two functions: its dynamic initializer 0x142a8d080 and its atexit
// destructor 0x142bd18c0.
SettingT<INISettingCollection> fVATSThumbstickSelectionAngle("fVATSThumbstickSelectionAngle:VATS", 80.0f);
}   // namespace f4m_142bd18c0

// @f4 0x142bd1900
namespace f4m_142bd1900 {
// src: PC_PDB_2019 0x142a8d0f0: fVATSThumbstickSelectionAnglePower. One definition, two functions: its dynamic initializer 0x142a8d0f0 and its atexit
// destructor 0x142bd1900.
SettingT<INISettingCollection> fVATSThumbstickSelectionAnglePower("fVATSThumbstickSelectionAnglePower:VATS", 1.8f);
}   // namespace f4m_142bd1900

// @f4 0x142bd1940
namespace f4m_142bd1940 {
// src: PC_PDB_2019 0x142a8d160: fVATSWaitIntroDelay. One definition, two functions: its dynamic initializer 0x142a8d160 and its atexit
// destructor 0x142bd1940.
SettingT<INISettingCollection> fVATSWaitIntroDelay("fVATSWaitIntroDelay:VATS", 0.1f);
}   // namespace f4m_142bd1940

// @f4 0x142bd1980
namespace f4m_142bd1980 {
// src: PC_PDB_2019 0x142a8d1d0: fVATSWaitWeaponSightedRelease. One definition, two functions: its dynamic initializer 0x142a8d1d0 and its atexit
// destructor 0x142bd1980.
SettingT<INISettingCollection> fVATSWaitWeaponSightedRelease("fVATSWaitWeaponSightedRelease:VATS", 0.5f);
}   // namespace f4m_142bd1980

// @f4 0x142bd19c0
namespace f4m_142bd19c0 {
// src: PC_PDB_2019 0x142a8d240: uVATSMouseLimbPickEdgeSwitch. One definition, two functions: its dynamic initializer 0x142a8d240 and its atexit
// destructor 0x142bd19c0.
SettingT<INISettingCollection> uVATSMouseLimbPickEdgeSwitch("uVATSMouseLimbPickEdgeSwitch:Interface", 20u);
}   // namespace f4m_142bd19c0

// @f4 0x142bd1a00
namespace f4m_142bd1a00 {
// src: PC_PDB_2019 0x142a8d2a0: uVATSNumAutoMeleeHits. One definition, two functions: its dynamic initializer 0x142a8d2a0 and its atexit
// destructor 0x142bd1a00.
SettingT<INISettingCollection> uVATSNumAutoMeleeHits("uVATSNumAutoMeleeHits:VATS", 7u);
}   // namespace f4m_142bd1a00

// @f4 0x142bd1a40
namespace f4m_142bd1a40 {
// src: PC_PDB_2019 0x142a8d300: uVATSNumAutoShots. One definition, two functions: its dynamic initializer 0x142a8d300 and its atexit
// destructor 0x142bd1a40.
SettingT<INISettingCollection> uVATSNumAutoShots("uVATSNumAutoShots:VATS", 3u);
}   // namespace f4m_142bd1a40

// @f4 0x142bd1a80
namespace f4m_142bd1a80 {
// src: PC_PDB_2019 0x142a8d360: uVATSNumLongBurstShots. One definition, two functions: its dynamic initializer 0x142a8d360 and its atexit
// destructor 0x142bd1a80.
SettingT<INISettingCollection> uVATSNumLongBurstShots("uVATSNumLongBurstShots:VATS", 10u);
}   // namespace f4m_142bd1a80

// @f4 0x142bd1c40
namespace f4m_142bd1c40 {
// src: PC_PDB_2019 0x142a8d880: fExamine3DScreenPositionX. One definition, two functions: its dynamic initializer 0x142a8d880 and its atexit
// destructor 0x142bd1c40.
SettingT<INISettingCollection> fExamine3DScreenPositionX("fExamine3DScreenPositionX:Interface", 0.5f);
}   // namespace f4m_142bd1c40

// @f4 0x142bd1c80
namespace f4m_142bd1c80 {
// src: PC_PDB_2019 0x142a8d8f0: fExamine3DScreenPositionY. One definition, two functions: its dynamic initializer 0x142a8d8f0 and its atexit
// destructor 0x142bd1c80.
SettingT<INISettingCollection> fExamine3DScreenPositionY("fExamine3DScreenPositionY:Interface", 0.35f);
}   // namespace f4m_142bd1c80

// @f4 0x142bd1cc0
namespace f4m_142bd1cc0 {
// src: PC_PDB_2019 0x142a8d960: fExamineAnimTime. One definition, two functions: its dynamic initializer 0x142a8d960 and its atexit
// destructor 0x142bd1cc0.
SettingT<INISettingCollection> fExamineAnimTime("fExamineAnimTime:Interface", 128.0f);
}   // namespace f4m_142bd1cc0

// @f4 0x142bd1d00
namespace f4m_142bd1d00 {
// src: PC_PDB_2019 0x142a8da30: fWorkbenchItemScreenScale. One definition, two functions: its dynamic initializer 0x142a8da30 and its atexit
// destructor 0x142bd1d00.
SettingT<INISettingCollection> fWorkbenchItemScreenScale("fWorkbenchItemScreenScale:Interface", 1.5f);
}   // namespace f4m_142bd1d00

// @f4 0x142bd1d50
namespace f4m_142bd1d50 {
// src: PC_PDB_2019 0x142a8dad0: uModConsumptionSoundTime. One definition, two functions: its dynamic initializer 0x142a8dad0 and its atexit
// destructor 0x142bd1d50.
SettingT<INISettingCollection> uModConsumptionSoundTime("uModConsumptionSoundTime:Interface", 250u);
}   // namespace f4m_142bd1d50

// @f4 0x142bd1e70
namespace f4m_142bd1e70 {
// src: PC_PDB_2019 0x142a8dcd0: bWorkshopAutoSaveOnExit. One definition, two functions: its dynamic initializer 0x142a8dcd0 and its atexit
// destructor 0x142bd1e70.
SettingT<INISettingCollection> bWorkshopAutoSaveOnExit("bWorkshopAutoSaveOnExit:Workshop", false);
}   // namespace f4m_142bd1e70

// @f4 0x142bd1eb0
namespace f4m_142bd1eb0 {
// src: PC_PDB_2019 0x142a8ddb0: fWorkshopAnimTime. One definition, two functions: its dynamic initializer 0x142a8ddb0 and its atexit
// destructor 0x142bd1eb0.
SettingT<INISettingCollection> fWorkshopAnimTime("fWorkshopAnimTime:Interface", 500.0f);
}   // namespace f4m_142bd1eb0

// @f4 0x142bd1ef0
namespace f4m_142bd1ef0 {
// src: PC_PDB_2019 0x142a8de20: fWorkshopDirectionalLIghtDimmer. One definition, two functions: its dynamic initializer 0x142a8de20 and its atexit
// destructor 0x142bd1ef0.
SettingT<INISettingCollection> fWorkshopDirectionalLIghtDimmer("fWorkshopDirectionalLIghtDimmer:Interface", 3.0f);
}   // namespace f4m_142bd1ef0

// @f4 0x142bd1f30
namespace f4m_142bd1f30 {
// src: PC_PDB_2019 0x142a8de90: fWorkshopDirectionalLightColorB. One definition, two functions: its dynamic initializer 0x142a8de90 and its atexit
// destructor 0x142bd1f30.
SettingT<INISettingCollection> fWorkshopDirectionalLightColorB("fWorkshopDirectionalLightColorB:Interface", 0.65f);
}   // namespace f4m_142bd1f30

// @f4 0x142bd1f70
namespace f4m_142bd1f70 {
// src: PC_PDB_2019 0x142a8df00: fWorkshopDirectionalLightColorG. One definition, two functions: its dynamic initializer 0x142a8df00 and its atexit
// destructor 0x142bd1f70.
SettingT<INISettingCollection> fWorkshopDirectionalLightColorG("fWorkshopDirectionalLightColorG:Interface", 0.7f);
}   // namespace f4m_142bd1f70

// @f4 0x142bd1fb0
namespace f4m_142bd1fb0 {
// src: PC_PDB_2019 0x142a8df70: fWorkshopDirectionalLightColorR. One definition, two functions: its dynamic initializer 0x142a8df70 and its atexit
// destructor 0x142bd1fb0.
SettingT<INISettingCollection> fWorkshopDirectionalLightColorR("fWorkshopDirectionalLightColorR:Interface", 0.7f);
}   // namespace f4m_142bd1fb0

// @f4 0x142bd1ff0
namespace f4m_142bd1ff0 {
// src: PC_PDB_2019 0x142a8dfe0: fWorkshopDirectionalLightXYAngle. One definition, two functions: its dynamic initializer 0x142a8dfe0 and its atexit
// destructor 0x142bd1ff0.
SettingT<INISettingCollection> fWorkshopDirectionalLightXYAngle("fWorkshopDirectionalLightXYAngle:Interface", -80.0f);
}   // namespace f4m_142bd1ff0
