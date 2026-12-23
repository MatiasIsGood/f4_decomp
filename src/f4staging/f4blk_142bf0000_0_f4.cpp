// src/f4staging/f4blk_142bf0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bf0020
namespace f4m_142bf0020 {
// src: PC_PDB_2019 0x142ac5d40: fVanityModeMaxDist_G. One definition, two functions: its dynamic initializer 0x142ac5d40 and its atexit
// destructor 0x142bf0020.
SettingT<INISettingCollection> fVanityModeMaxDist_G("fVanityModeMaxDist:Camera", 150.0f);
}   // namespace f4m_142bf0020

// @f4 0x142bf0060
namespace f4m_142bf0060 {
// src: PC_PDB_2019 0x142ac5db0: fVanityModeMinDist_G. One definition, two functions: its dynamic initializer 0x142ac5db0 and its atexit
// destructor 0x142bf0060.
SettingT<INISettingCollection> fVanityModeMinDist_G("fVanityModeMinDist:Camera", 0.0f);
}   // namespace f4m_142bf0060

// @f4 0x142bf00a0
namespace f4m_142bf00a0 {
// src: PC_PDB_2019 0x142ac5e20: fVertibirdVanityModeMaxDist_G. One definition, two functions: its dynamic initializer 0x142ac5e20 and its atexit
// destructor 0x142bf00a0.
SettingT<INISettingCollection> fVertibirdVanityModeMaxDist_G("fVertibirdVanityModeMaxDist:Camera", 2000.0f);
}   // namespace f4m_142bf00a0

// @f4 0x142bf00e0
namespace f4m_142bf00e0 {
// src: PC_PDB_2019 0x142ac5e90: fVertibirdVanityModeMinDist_G. One definition, two functions: its dynamic initializer 0x142ac5e90 and its atexit
// destructor 0x142bf00e0.
SettingT<INISettingCollection> fVertibirdVanityModeMinDist_G("fVertibirdVanityModeMinDist:Camera", 975.0f);
}   // namespace f4m_142bf00e0

// @f4 0x142bf0120
namespace f4m_142bf0120 {
// src: PC_PDB_2019 0x142ac5fa0: fTweenCamRotAngle. One definition, two functions: its dynamic initializer 0x142ac5fa0 and its atexit
// destructor 0x142bf0120.
SettingT<INISettingCollection> fTweenCamRotAngle("fTweenCamRotAngle:Camera", 0.05f);
}   // namespace f4m_142bf0120

// @f4 0x142bf0160
namespace f4m_142bf0160 {
// src: PC_PDB_2019 0x142ac6010: fTweenCamRotClosingSpeed. One definition, two functions: its dynamic initializer 0x142ac6010 and its atexit
// destructor 0x142bf0160.
SettingT<INISettingCollection> fTweenCamRotClosingSpeed("fTweenCamRotClosingSpeed:Camera", 10.0f);
}   // namespace f4m_142bf0160

// @f4 0x142bf01a0
namespace f4m_142bf01a0 {
// src: PC_PDB_2019 0x142ac6080: fTweenCamRotSpeed. One definition, two functions: its dynamic initializer 0x142ac6080 and its atexit
// destructor 0x142bf01a0.
SettingT<INISettingCollection> fTweenCamRotSpeed("fTweenCamRotSpeed:Camera", 4.0f);
}   // namespace f4m_142bf01a0

// @f4 0x142bf01e0
namespace f4m_142bf01e0 {
// src: PC_PDB_2019 0x142ac60f0: fTweenCamZoomFOVMod. One definition, two functions: its dynamic initializer 0x142ac60f0 and its atexit
// destructor 0x142bf01e0.
SettingT<INISettingCollection> fTweenCamZoomFOVMod("fTweenCamZoomFOVMod:Camera", 10.0f);
}   // namespace f4m_142bf01e0

// @f4 0x142bf0220
namespace f4m_142bf0220 {
// src: PC_PDB_2019 0x142ac6160: fTweenCamZoomSpeed. One definition, two functions: its dynamic initializer 0x142ac6160 and its atexit
// destructor 0x142bf0220.
SettingT<INISettingCollection> fTweenCamZoomSpeed("fTweenCamZoomSpeed:Camera", 25.0f);
}   // namespace f4m_142bf0220

// @f4 0x142bf0340
namespace f4m_142bf0340 {
// src: PC_PDB_2019 0x142ac63b0: fVATSCameraCasterSpringStrength_G. One definition, two functions: its dynamic initializer 0x142ac63b0 and its atexit
// destructor 0x142bf0340.
SettingT<GameSettingCollection> fVATSCameraCasterSpringStrength_G("fVATSCameraCasterSpringStrength", 10.0f);
}   // namespace f4m_142bf0340

// @f4 0x142bf04f0
namespace f4m_142bf04f0 {
// src: PC_PDB_2019 0x142ac6680: fBookDistance. One definition, two functions: its dynamic initializer 0x142ac6680 and its atexit
// destructor 0x142bf04f0.
SettingT<INISettingCollection> fBookDistance("fBookDistance:Interface", 110.0f);
}   // namespace f4m_142bf04f0

// @f4 0x142bf0530
namespace f4m_142bf0530 {
// src: PC_PDB_2019 0x142ac66f0: fBookMenuLightDiffuseX. One definition, two functions: its dynamic initializer 0x142ac66f0 and its atexit
// destructor 0x142bf0530.
SettingT<INISettingCollection> fBookMenuLightDiffuseX("fBookMenuLightDiffuseX:Interface", 1.0f);
}   // namespace f4m_142bf0530

// @f4 0x142bf0570
namespace f4m_142bf0570 {
// src: PC_PDB_2019 0x142ac6760: fBookMenuLightDiffuseY. One definition, two functions: its dynamic initializer 0x142ac6760 and its atexit
// destructor 0x142bf0570.
SettingT<INISettingCollection> fBookMenuLightDiffuseY("fBookMenuLightDiffuseY:Interface", 1.0f);
}   // namespace f4m_142bf0570

// @f4 0x142bf05b0
namespace f4m_142bf05b0 {
// src: PC_PDB_2019 0x142ac67d0: fBookMenuLightDiffuseZ. One definition, two functions: its dynamic initializer 0x142ac67d0 and its atexit
// destructor 0x142bf05b0.
SettingT<INISettingCollection> fBookMenuLightDiffuseZ("fBookMenuLightDiffuseZ:Interface", 1.0f);
}   // namespace f4m_142bf05b0

// @f4 0x142bf05f0
namespace f4m_142bf05f0 {
// src: PC_PDB_2019 0x142ac6840: fBookMenuLightDimmerVal. One definition, two functions: its dynamic initializer 0x142ac6840 and its atexit
// destructor 0x142bf05f0.
SettingT<INISettingCollection> fBookMenuLightDimmerVal("fBookMenuLightDimmerVal:Interface", 1.33f);
}   // namespace f4m_142bf05f0

// @f4 0x142bf0630
namespace f4m_142bf0630 {
// src: PC_PDB_2019 0x142ac68b0: fBookMenuLightPosX. One definition, two functions: its dynamic initializer 0x142ac68b0 and its atexit
// destructor 0x142bf0630.
SettingT<INISettingCollection> fBookMenuLightPosX("fBookMenuLightPosX:Interface", 0.0f);
}   // namespace f4m_142bf0630

// @f4 0x142bf0670
namespace f4m_142bf0670 {
// src: PC_PDB_2019 0x142ac6920: fBookMenuLightPosY. One definition, two functions: its dynamic initializer 0x142ac6920 and its atexit
// destructor 0x142bf0670.
SettingT<INISettingCollection> fBookMenuLightPosY("fBookMenuLightPosY:Interface", 0.0f);
}   // namespace f4m_142bf0670

// @f4 0x142bf06b0
namespace f4m_142bf06b0 {
// src: PC_PDB_2019 0x142ac6990: fBookMenuLightPosZ. One definition, two functions: its dynamic initializer 0x142ac6990 and its atexit
// destructor 0x142bf06b0.
SettingT<INISettingCollection> fBookMenuLightPosZ("fBookMenuLightPosZ:Interface", 80.0f);
}   // namespace f4m_142bf06b0

// @f4 0x142bf06f0
namespace f4m_142bf06f0 {
// src: PC_PDB_2019 0x142ac6a00: fBookMenuLightSpecularX. One definition, two functions: its dynamic initializer 0x142ac6a00 and its atexit
// destructor 0x142bf06f0.
SettingT<INISettingCollection> fBookMenuLightSpecularX("fBookMenuLightSpecularX:Interface", 650.0f);
}   // namespace f4m_142bf06f0

// @f4 0x142bf0730
namespace f4m_142bf0730 {
// src: PC_PDB_2019 0x142ac6a70: fBookMenuLightSpecularY. One definition, two functions: its dynamic initializer 0x142ac6a70 and its atexit
// destructor 0x142bf0730.
SettingT<INISettingCollection> fBookMenuLightSpecularY("fBookMenuLightSpecularY:Interface", 0.0f);
}   // namespace f4m_142bf0730

// @f4 0x142bf0770
namespace f4m_142bf0770 {
// src: PC_PDB_2019 0x142ac6ae0: fBookMenuLightSpecularZ. One definition, two functions: its dynamic initializer 0x142ac6ae0 and its atexit
// destructor 0x142bf0770.
SettingT<INISettingCollection> fBookMenuLightSpecularZ("fBookMenuLightSpecularZ:Interface", 0.0f);
}   // namespace f4m_142bf0770

// @f4 0x142bf07b0
namespace f4m_142bf07b0 {
// src: PC_PDB_2019 0x142ac6b50: fBookOpenTime. One definition, two functions: its dynamic initializer 0x142ac6b50 and its atexit
// destructor 0x142bf07b0.
SettingT<INISettingCollection> fBookOpenTime("fBookOpenTime:Interface", 1000.0f);
}   // namespace f4m_142bf07b0

// @f4 0x142bf07f0
namespace f4m_142bf07f0 {
// src: PC_PDB_2019 0x142ac6bc0: fBookPosHeightPercentage. One definition, two functions: its dynamic initializer 0x142ac6bc0 and its atexit
// destructor 0x142bf07f0.
SettingT<INISettingCollection> fBookPosHeightPercentage("fBookPosHeightPercentage:Interface", 0.5f);
}   // namespace f4m_142bf07f0

// @f4 0x142bf0830
namespace f4m_142bf0830 {
// src: PC_PDB_2019 0x142ac6c30: fBookPosWidthPercentage. One definition, two functions: its dynamic initializer 0x142ac6c30 and its atexit
// destructor 0x142bf0830.
SettingT<INISettingCollection> fBookPosWidthPercentage("fBookPosWidthPercentage:Interface", 0.5f);
}   // namespace f4m_142bf0830

// @f4 0x142bf0870
namespace f4m_142bf0870 {
// src: PC_PDB_2019 0x142ac6ca0: fBookXRotation. One definition, two functions: its dynamic initializer 0x142ac6ca0 and its atexit
// destructor 0x142bf0870.
SettingT<INISettingCollection> fBookXRotation("fBookXRotation:Interface", -25.0f);
}   // namespace f4m_142bf0870

// @f4 0x142bf08b0
namespace f4m_142bf08b0 {
// src: PC_PDB_2019 0x142ac6d30: fNoteDistance. One definition, two functions: its dynamic initializer 0x142ac6d30 and its atexit
// destructor 0x142bf08b0.
SettingT<INISettingCollection> fNoteDistance("fNoteDistance:Interface", 36.0f);
}   // namespace f4m_142bf08b0
