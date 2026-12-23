// src/f4staging/f4blk_142ac0000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac6010
namespace f4m_142ac6010 {
// src: PC_PDB_2019 0x142ac6010: fTweenCamRotClosingSpeed. One definition, two functions: its dynamic initializer 0x142ac6010 and its atexit
// destructor 0x142bf0160.
SettingT<INISettingCollection> fTweenCamRotClosingSpeed("fTweenCamRotClosingSpeed:Camera", 10.0f);
}   // namespace f4m_142ac6010

// @f4 0x142ac6080
namespace f4m_142ac6080 {
// src: PC_PDB_2019 0x142ac6080: fTweenCamRotSpeed. One definition, two functions: its dynamic initializer 0x142ac6080 and its atexit
// destructor 0x142bf01a0.
SettingT<INISettingCollection> fTweenCamRotSpeed("fTweenCamRotSpeed:Camera", 4.0f);
}   // namespace f4m_142ac6080

// @f4 0x142ac60f0
namespace f4m_142ac60f0 {
// src: PC_PDB_2019 0x142ac60f0: fTweenCamZoomFOVMod. One definition, two functions: its dynamic initializer 0x142ac60f0 and its atexit
// destructor 0x142bf01e0.
SettingT<INISettingCollection> fTweenCamZoomFOVMod("fTweenCamZoomFOVMod:Camera", 10.0f);
}   // namespace f4m_142ac60f0

// @f4 0x142ac6160
namespace f4m_142ac6160 {
// src: PC_PDB_2019 0x142ac6160: fTweenCamZoomSpeed. One definition, two functions: its dynamic initializer 0x142ac6160 and its atexit
// destructor 0x142bf0220.
SettingT<INISettingCollection> fTweenCamZoomSpeed("fTweenCamZoomSpeed:Camera", 25.0f);
}   // namespace f4m_142ac6160

// @f4 0x142ac62c0
namespace f4m_142ac62c0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bf0300();
extern "C" uint8_t DAT_1438054f8[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ac62c0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1438054f8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bf0300);
}
}   // namespace f4m_142ac62c0

// @f4 0x142ac63b0
namespace f4m_142ac63b0 {
// src: PC_PDB_2019 0x142ac63b0: fVATSCameraCasterSpringStrength_G. One definition, two functions: its dynamic initializer 0x142ac63b0 and its atexit
// destructor 0x142bf0340.
SettingT<GameSettingCollection> fVATSCameraCasterSpringStrength_G("fVATSCameraCasterSpringStrength", 10.0f);
}   // namespace f4m_142ac63b0

// @f4 0x142ac6680
namespace f4m_142ac6680 {
// src: PC_PDB_2019 0x142ac6680: fBookDistance. One definition, two functions: its dynamic initializer 0x142ac6680 and its atexit
// destructor 0x142bf04f0.
SettingT<INISettingCollection> fBookDistance("fBookDistance:Interface", 110.0f);
}   // namespace f4m_142ac6680

// @f4 0x142ac66f0
namespace f4m_142ac66f0 {
// src: PC_PDB_2019 0x142ac66f0: fBookMenuLightDiffuseX. One definition, two functions: its dynamic initializer 0x142ac66f0 and its atexit
// destructor 0x142bf0530.
SettingT<INISettingCollection> fBookMenuLightDiffuseX("fBookMenuLightDiffuseX:Interface", 1.0f);
}   // namespace f4m_142ac66f0

// @f4 0x142ac6760
namespace f4m_142ac6760 {
// src: PC_PDB_2019 0x142ac6760: fBookMenuLightDiffuseY. One definition, two functions: its dynamic initializer 0x142ac6760 and its atexit
// destructor 0x142bf0570.
SettingT<INISettingCollection> fBookMenuLightDiffuseY("fBookMenuLightDiffuseY:Interface", 1.0f);
}   // namespace f4m_142ac6760

// @f4 0x142ac67d0
namespace f4m_142ac67d0 {
// src: PC_PDB_2019 0x142ac67d0: fBookMenuLightDiffuseZ. One definition, two functions: its dynamic initializer 0x142ac67d0 and its atexit
// destructor 0x142bf05b0.
SettingT<INISettingCollection> fBookMenuLightDiffuseZ("fBookMenuLightDiffuseZ:Interface", 1.0f);
}   // namespace f4m_142ac67d0

// @f4 0x142ac68b0
namespace f4m_142ac68b0 {
// src: PC_PDB_2019 0x142ac68b0: fBookMenuLightPosX. One definition, two functions: its dynamic initializer 0x142ac68b0 and its atexit
// destructor 0x142bf0630.
SettingT<INISettingCollection> fBookMenuLightPosX("fBookMenuLightPosX:Interface", 0.0f);
}   // namespace f4m_142ac68b0

// @f4 0x142ac6920
namespace f4m_142ac6920 {
// src: PC_PDB_2019 0x142ac6920: fBookMenuLightPosY. One definition, two functions: its dynamic initializer 0x142ac6920 and its atexit
// destructor 0x142bf0670.
SettingT<INISettingCollection> fBookMenuLightPosY("fBookMenuLightPosY:Interface", 0.0f);
}   // namespace f4m_142ac6920

// @f4 0x142ac6990
namespace f4m_142ac6990 {
// src: PC_PDB_2019 0x142ac6990: fBookMenuLightPosZ. One definition, two functions: its dynamic initializer 0x142ac6990 and its atexit
// destructor 0x142bf06b0.
SettingT<INISettingCollection> fBookMenuLightPosZ("fBookMenuLightPosZ:Interface", 80.0f);
}   // namespace f4m_142ac6990

// @f4 0x142ac6a00
namespace f4m_142ac6a00 {
// src: PC_PDB_2019 0x142ac6a00: fBookMenuLightSpecularX. One definition, two functions: its dynamic initializer 0x142ac6a00 and its atexit
// destructor 0x142bf06f0.
SettingT<INISettingCollection> fBookMenuLightSpecularX("fBookMenuLightSpecularX:Interface", 650.0f);
}   // namespace f4m_142ac6a00

// @f4 0x142ac6a70
namespace f4m_142ac6a70 {
// src: PC_PDB_2019 0x142ac6a70: fBookMenuLightSpecularY. One definition, two functions: its dynamic initializer 0x142ac6a70 and its atexit
// destructor 0x142bf0730.
SettingT<INISettingCollection> fBookMenuLightSpecularY("fBookMenuLightSpecularY:Interface", 0.0f);
}   // namespace f4m_142ac6a70

// @f4 0x142ac6ae0
namespace f4m_142ac6ae0 {
// src: PC_PDB_2019 0x142ac6ae0: fBookMenuLightSpecularZ. One definition, two functions: its dynamic initializer 0x142ac6ae0 and its atexit
// destructor 0x142bf0770.
SettingT<INISettingCollection> fBookMenuLightSpecularZ("fBookMenuLightSpecularZ:Interface", 0.0f);
}   // namespace f4m_142ac6ae0

// @f4 0x142ac6b50
namespace f4m_142ac6b50 {
// src: PC_PDB_2019 0x142ac6b50: fBookOpenTime. One definition, two functions: its dynamic initializer 0x142ac6b50 and its atexit
// destructor 0x142bf07b0.
SettingT<INISettingCollection> fBookOpenTime("fBookOpenTime:Interface", 1000.0f);
}   // namespace f4m_142ac6b50

// @f4 0x142ac6bc0
namespace f4m_142ac6bc0 {
// src: PC_PDB_2019 0x142ac6bc0: fBookPosHeightPercentage. One definition, two functions: its dynamic initializer 0x142ac6bc0 and its atexit
// destructor 0x142bf07f0.
SettingT<INISettingCollection> fBookPosHeightPercentage("fBookPosHeightPercentage:Interface", 0.5f);
}   // namespace f4m_142ac6bc0

// @f4 0x142ac6ca0
namespace f4m_142ac6ca0 {
// src: PC_PDB_2019 0x142ac6ca0: fBookXRotation. One definition, two functions: its dynamic initializer 0x142ac6ca0 and its atexit
// destructor 0x142bf0870.
SettingT<INISettingCollection> fBookXRotation("fBookXRotation:Interface", -25.0f);
}   // namespace f4m_142ac6ca0

// @f4 0x142ac6d30
namespace f4m_142ac6d30 {
// src: PC_PDB_2019 0x142ac6d30: fNoteDistance. One definition, two functions: its dynamic initializer 0x142ac6d30 and its atexit
// destructor 0x142bf08b0.
SettingT<INISettingCollection> fNoteDistance("fNoteDistance:Interface", 36.0f);
}   // namespace f4m_142ac6d30
