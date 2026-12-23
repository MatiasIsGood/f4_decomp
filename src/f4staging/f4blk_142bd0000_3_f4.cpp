// src/f4staging/f4blk_142bd0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bd3020
namespace f4m_142bd3020 {
// src: PC_PDB_2019 0x142a905a0: fPipboyMouseAdjust. One definition, two functions: its dynamic initializer 0x142a905a0 and its atexit
// destructor 0x142bd3020.
SettingT<INISettingCollection> fPipboyMouseAdjust("fPipboyMouseAdjust:Pipboy", 0.1f);
}   // namespace f4m_142bd3020

// @f4 0x142bd3060
namespace f4m_142bd3060 {
// src: PC_PDB_2019 0x142a90610: fPipboyMouseRotateSpeed. One definition, two functions: its dynamic initializer 0x142a90610 and its atexit
// destructor 0x142bd3060.
SettingT<INISettingCollection> fPipboyMouseRotateSpeed("fPipboyMouseRotateSpeed:Pipboy", 0.000125f);
}   // namespace f4m_142bd3060

// @f4 0x142bd30a0
namespace f4m_142bd30a0 {
// src: PC_PDB_2019 0x142a90680: fPipboyPulseIntensity. One definition, two functions: its dynamic initializer 0x142a90680 and its atexit
// destructor 0x142bd30a0.
SettingT<INISettingCollection> fPipboyPulseIntensity("fPipboyPulseIntensity:Pipboy", 0.5f);
}   // namespace f4m_142bd30a0

// @f4 0x142bd30e0
namespace f4m_142bd30e0 {
// src: PC_PDB_2019 0x142a906f0: fPipboyPulseRate. One definition, two functions: its dynamic initializer 0x142a906f0 and its atexit
// destructor 0x142bd30e0.
SettingT<INISettingCollection> fPipboyPulseRate("fPipboyPulseRate:Pipboy", 0.5f);
}   // namespace f4m_142bd30e0

// @f4 0x142bd3120
namespace f4m_142bd3120 {
// src: PC_PDB_2019 0x142a90760: fPipboyRotateFollowSpeed. One definition, two functions: its dynamic initializer 0x142a90760 and its atexit
// destructor 0x142bd3120.
SettingT<INISettingCollection> fPipboyRotateFollowSpeed("fPipboyRotateFollowSpeed:Pipboy", 1.1f);
}   // namespace f4m_142bd3120

// @f4 0x142bd3160
namespace f4m_142bd3160 {
// src: PC_PDB_2019 0x142a907d0: fPipboyRotateSpeed. One definition, two functions: its dynamic initializer 0x142a907d0 and its atexit
// destructor 0x142bd3160.
SettingT<INISettingCollection> fPipboyRotateSpeed("fPipboyRotateSpeed:Pipboy", 0.5f);
}   // namespace f4m_142bd3160

// @f4 0x142bd31a0
namespace f4m_142bd31a0 {
// src: PC_PDB_2019 0x142a90840: fPipboyScanlineFrequency. One definition, two functions: its dynamic initializer 0x142a90840 and its atexit
// destructor 0x142bd31a0.
SettingT<INISettingCollection> fPipboyScanlineFrequency("fScanlineFrequency:Pipboy", 200.0f);
}   // namespace f4m_142bd31a0

// @f4 0x142bd31e0
namespace f4m_142bd31e0 {
// src: PC_PDB_2019 0x142a908b0: fPipboyScreenDiffuseIntensity. One definition, two functions: its dynamic initializer 0x142a908b0 and its atexit
// destructor 0x142bd31e0.
SettingT<INISettingCollection> fPipboyScreenDiffuseIntensity("fPipboyScreenDiffuseIntensity:Display", 0.15f);
}   // namespace f4m_142bd31e0

// @f4 0x142bd3220
namespace f4m_142bd3220 {
// src: PC_PDB_2019 0x142a90920: fPipboyScreenDiffuseIntensityPA. One definition, two functions: its dynamic initializer 0x142a90920 and its atexit
// destructor 0x142bd3220.
SettingT<INISettingCollection> fPipboyScreenDiffuseIntensityPA("fPipboyScreenDiffuseIntensityPA:Display", 1.0f);
}   // namespace f4m_142bd3220

// @f4 0x142bd3260
namespace f4m_142bd3260 {
// src: PC_PDB_2019 0x142a90990: fPipboyScreenEmitIntensity. One definition, two functions: its dynamic initializer 0x142a90990 and its atexit
// destructor 0x142bd3260.
SettingT<INISettingCollection> fPipboyScreenEmitIntensity("fPipboyScreenEmitIntensity:Display", 1.25f);
}   // namespace f4m_142bd3260

// @f4 0x142bd32a0
namespace f4m_142bd32a0 {
// src: PC_PDB_2019 0x142a90a00: fPipboyScreenEmitIntensityPA. One definition, two functions: its dynamic initializer 0x142a90a00 and its atexit
// destructor 0x142bd32a0.
SettingT<INISettingCollection> fPipboyScreenEmitIntensityPA("fPipboyScreenEmitIntensityPA:Display", 3.0f);
}   // namespace f4m_142bd32a0

// @f4 0x142bd32e0
namespace f4m_142bd32e0 {
// src: PC_PDB_2019 0x142a90a70: fPipboyShudderDuration. One definition, two functions: its dynamic initializer 0x142a90a70 and its atexit
// destructor 0x142bd32e0.
SettingT<INISettingCollection> fPipboyShudderDuration("fPipboyShudderDuration:Pipboy", 16.0f);
}   // namespace f4m_142bd32e0

// @f4 0x142bd3320
namespace f4m_142bd3320 {
// src: PC_PDB_2019 0x142a90ae0: fPipboyShudderIntensity. One definition, two functions: its dynamic initializer 0x142a90ae0 and its atexit
// destructor 0x142bd3320.
SettingT<INISettingCollection> fPipboyShudderIntensity("fPipboyShudderIntensity:Pipboy", 0.2f);
}   // namespace f4m_142bd3320

// @f4 0x142bd3360
namespace f4m_142bd3360 {
// src: PC_PDB_2019 0x142a90b50: fPipboySmallBurstFadeRate. One definition, two functions: its dynamic initializer 0x142a90b50 and its atexit
// destructor 0x142bd3360.
SettingT<INISettingCollection> fPipboySmallBurstFadeRate("fPipboySmallBurstFadeRate:Pipboy", 2.0f);
}   // namespace f4m_142bd3360

// @f4 0x142bd33a0
namespace f4m_142bd33a0 {
// src: PC_PDB_2019 0x142a90bc0: fPipboySmallBurstIntensity. One definition, two functions: its dynamic initializer 0x142a90bc0 and its atexit
// destructor 0x142bd33a0.
SettingT<INISettingCollection> fPipboySmallBurstIntensity("fPipboySmallBurstIntensity:Pipboy", 0.25f);
}   // namespace f4m_142bd33a0

// @f4 0x142bd33e0
namespace f4m_142bd33e0 {
// src: PC_PDB_2019 0x142a90c30: fPipboyVerticalHoldCount. One definition, two functions: its dynamic initializer 0x142a90c30 and its atexit
// destructor 0x142bd33e0.
SettingT<INISettingCollection> fPipboyVerticalHoldCount("fPipboyVerticalHoldCount:Pipboy", 3.0f);
}   // namespace f4m_142bd33e0

// @f4 0x142bd3420
namespace f4m_142bd3420 {
// src: PC_PDB_2019 0x142a90ca0: fPipboyVerticalHoldRate. One definition, two functions: its dynamic initializer 0x142a90ca0 and its atexit
// destructor 0x142bd3420.
SettingT<INISettingCollection> fPipboyVerticalHoldRate("fPipboyVerticalHoldRate:Pipboy", 8.0f);
}   // namespace f4m_142bd3420

// @f4 0x142bd3460
namespace f4m_142bd3460 {
// src: PC_PDB_2019 0x142a90d10: fPipboyVerticalScanDelayMax. One definition, two functions: its dynamic initializer 0x142a90d10 and its atexit
// destructor 0x142bd3460.
SettingT<INISettingCollection> fPipboyVerticalScanDelayMax("fPipboyVerticalScanDelayMax:Pipboy", 10.0f);
}   // namespace f4m_142bd3460

// @f4 0x142bd34a0
namespace f4m_142bd34a0 {
// src: PC_PDB_2019 0x142a90d80: fPipboyVerticalScanDelayMin. One definition, two functions: its dynamic initializer 0x142a90d80 and its atexit
// destructor 0x142bd34a0.
SettingT<INISettingCollection> fPipboyVerticalScanDelayMin("fPipboyVerticalScanDelayMin:Pipboy", 3.0f);
}   // namespace f4m_142bd34a0

// @f4 0x142bd34e0
namespace f4m_142bd34e0 {
// src: PC_PDB_2019 0x142a90df0: fPipboyVerticalScanRate. One definition, two functions: its dynamic initializer 0x142a90df0 and its atexit
// destructor 0x142bd34e0.
SettingT<INISettingCollection> fPipboyVerticalScanRate("fPipboyVerticalScanRate:Pipboy", 0.5f);
}   // namespace f4m_142bd34e0

// @f4 0x142bd3630
namespace f4m_142bd3630 {
// src: PC_PDB_2019 0x142a91110: uPipboyConstraintHeight. One definition, two functions: its dynamic initializer 0x142a91110 and its atexit
// destructor 0x142bd3630.
SettingT<INISettingCollection> uPipboyConstraintHeight("uPipboyConstraintHeight:Pipboy", 510u);
}   // namespace f4m_142bd3630

// @f4 0x142bd3670
namespace f4m_142bd3670 {
// src: PC_PDB_2019 0x142a91170: uPipboyConstraintHeight_PowerArmor. One definition, two functions: its dynamic initializer 0x142a91170 and its atexit
// destructor 0x142bd3670.
SettingT<INISettingCollection> uPipboyConstraintHeight_PowerArmor("uPipboyConstraintHeight_PowerArmor:Pipboy", 380u);
}   // namespace f4m_142bd3670

// @f4 0x142bd36b0
namespace f4m_142bd36b0 {
// src: PC_PDB_2019 0x142a911d0: uPipboyConstraintTLX. One definition, two functions: its dynamic initializer 0x142a911d0 and its atexit
// destructor 0x142bd36b0.
SettingT<INISettingCollection> uPipboyConstraintTLX("uPipboyConstraintTLX:Pipboy", 75u);
}   // namespace f4m_142bd36b0

// @f4 0x142bd36f0
namespace f4m_142bd36f0 {
// src: PC_PDB_2019 0x142a91230: uPipboyConstraintTLX_PowerArmor. One definition, two functions: its dynamic initializer 0x142a91230 and its atexit
// destructor 0x142bd36f0.
SettingT<INISettingCollection> uPipboyConstraintTLX_PowerArmor("uPipboyConstraintTLX_PowerArmor:Pipboy", 160u);
}   // namespace f4m_142bd36f0

// @f4 0x142bd3730
namespace f4m_142bd3730 {
// src: PC_PDB_2019 0x142a91290: uPipboyConstraintTLY. One definition, two functions: its dynamic initializer 0x142a91290 and its atexit
// destructor 0x142bd3730.
SettingT<INISettingCollection> uPipboyConstraintTLY("uPipboyConstraintTLY:Pipboy", 95u);
}   // namespace f4m_142bd3730

// @f4 0x142bd3770
namespace f4m_142bd3770 {
// src: PC_PDB_2019 0x142a912f0: uPipboyConstraintTLY_PowerArmor. One definition, two functions: its dynamic initializer 0x142a912f0 and its atexit
// destructor 0x142bd3770.
SettingT<INISettingCollection> uPipboyConstraintTLY_PowerArmor("uPipboyConstraintTLY_PowerArmor:Pipboy", 160u);
}   // namespace f4m_142bd3770

// @f4 0x142bd37b0
namespace f4m_142bd37b0 {
// src: PC_PDB_2019 0x142a91350: uPipboyConstraintWidth. One definition, two functions: its dynamic initializer 0x142a91350 and its atexit
// destructor 0x142bd37b0.
SettingT<INISettingCollection> uPipboyConstraintWidth("uPipboyConstraintWidth:Pipboy", 725u);
}   // namespace f4m_142bd37b0

// @f4 0x142bd37f0
namespace f4m_142bd37f0 {
// src: PC_PDB_2019 0x142a913b0: uPipboyConstraintWidth_PowerArmor. One definition, two functions: its dynamic initializer 0x142a913b0 and its atexit
// destructor 0x142bd37f0.
SettingT<INISettingCollection> uPipboyConstraintWidth_PowerArmor("uPipboyConstraintWidth_PowerArmor:Pipboy", 555u);
}   // namespace f4m_142bd37f0
