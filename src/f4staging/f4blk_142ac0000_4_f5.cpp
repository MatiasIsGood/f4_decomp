// src/f4staging/f4blk_142ac0000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac4020
namespace f4m_142ac4020 {
// src: PC_PDB_2019 0x142ac4020: fOverShoulderHorseAddY_G. One definition, two functions: its dynamic initializer 0x142ac4020 and its atexit
// destructor 0x142bef0c0.
SettingT<INISettingCollection> fOverShoulderHorseAddY_G("fOverShoulderHorseAddY:Camera", -300.0f);
}   // namespace f4m_142ac4020

// @f4 0x142ac4090
namespace f4m_142ac4090 {
// src: PC_PDB_2019 0x142ac4090: fOverShoulderHorsePosX_G. One definition, two functions: its dynamic initializer 0x142ac4090 and its atexit
// destructor 0x142bef100.
SettingT<INISettingCollection> fOverShoulderHorsePosX_G("fOverShoulderHorsePosX:Camera", 0.0f);
}   // namespace f4m_142ac4090

// @f4 0x142ac4100
namespace f4m_142ac4100 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bef140();
extern "C" uint8_t DAT_143804a98[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ac4100() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143804a98);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bef140);
}
}   // namespace f4m_142ac4100

// @f4 0x142ac4170
namespace f4m_142ac4170 {
// src: PC_PDB_2019 0x142ac4170: fOverShoulderRangedMountedAddY_G. One definition, two functions: its dynamic initializer 0x142ac4170 and its atexit
// destructor 0x142bef180.
SettingT<GameSettingCollection> fOverShoulderRangedMountedAddY_G("fOverShoulderRangedMountedAddY", -150.0f);
}   // namespace f4m_142ac4170

// @f4 0x142ac41e0
namespace f4m_142ac41e0 {
// src: PC_PDB_2019 0x142ac41e0: fOverShoulderRangedMountedPosX_G. One definition, two functions: its dynamic initializer 0x142ac41e0 and its atexit
// destructor 0x142bef1c0.
SettingT<GameSettingCollection> fOverShoulderRangedMountedPosX_G("fOverShoulderRangedMountedPosX", 0.0f);
}   // namespace f4m_142ac41e0

// @f4 0x142ac4250
namespace f4m_142ac4250 {
// src: PC_PDB_2019 0x142ac4250: fOverShoulderRangedMountedPosZ_G. One definition, two functions: its dynamic initializer 0x142ac4250 and its atexit
// destructor 0x142bef200.
SettingT<GameSettingCollection> fOverShoulderRangedMountedPosZ_G("fOverShoulderRangedMountedPosZ", 90.0f);
}   // namespace f4m_142ac4250

// @f4 0x142ac4720
namespace f4m_142ac4720 {
// src: PC_PDB_2019 0x142ac4720: fCameraCasterBleedOutSize_G. One definition, two functions: its dynamic initializer 0x142ac4720 and its atexit
// destructor 0x142bef410.
SettingT<INISettingCollection> fCameraCasterBleedOutSize_G("fCameraCasterBleedOutSize:Camera", 17.0f);
}   // namespace f4m_142ac4720

// @f4 0x142ac4790
namespace f4m_142ac4790 {
// src: PC_PDB_2019 0x142ac4790: fCameraCasterDialogueSize_G. One definition, two functions: its dynamic initializer 0x142ac4790 and its atexit
// destructor 0x142bef450.
SettingT<INISettingCollection> fCameraCasterDialogueSize_G("fCameraCasterDialogueSize:Camera", 3.0f);
}   // namespace f4m_142ac4790

// @f4 0x142ac4800
namespace f4m_142ac4800 {
// src: PC_PDB_2019 0x142ac4800: fCameraCasterSize_G. One definition, two functions: its dynamic initializer 0x142ac4800 and its atexit
// destructor 0x142bef490.
SettingT<INISettingCollection> fCameraCasterSize_G("fCameraCasterSize:Camera", 15.0f);
}   // namespace f4m_142ac4800

// @f4 0x142ac4870
namespace f4m_142ac4870 {
// src: PC_PDB_2019 0x142ac4870: fCameraCasterTargetFurnitureSize_G. One definition, two functions: its dynamic initializer 0x142ac4870 and its atexit
// destructor 0x142bef4d0.
SettingT<INISettingCollection> fCameraCasterTargetFurnitureSize_G("fCameraCasterTargetFurnitureSize:Camera", 40.0f);
}   // namespace f4m_142ac4870

// @f4 0x142ac48e0
namespace f4m_142ac48e0 {
// src: PC_PDB_2019 0x142ac48e0: fCameraCasterTargetPASize_G. One definition, two functions: its dynamic initializer 0x142ac48e0 and its atexit
// destructor 0x142bef510.
SettingT<INISettingCollection> fCameraCasterTargetPASize_G("fCameraCasterTargetPASize:Camera", 15.0f);
}   // namespace f4m_142ac48e0

// @f4 0x142ac4950
namespace f4m_142ac4950 {
// src: PC_PDB_2019 0x142ac4950: fCameraCasterTargetSize_G. One definition, two functions: its dynamic initializer 0x142ac4950 and its atexit
// destructor 0x142bef550.
SettingT<INISettingCollection> fCameraCasterTargetSize_G("fCameraCasterTargetSize:Camera", 8.0f);
}   // namespace f4m_142ac4950

// @f4 0x142ac49c0
namespace f4m_142ac49c0 {
// src: PC_PDB_2019 0x142ac49c0: fCharControllerCheckHeightOffset_G. One definition, two functions: its dynamic initializer 0x142ac49c0 and its atexit
// destructor 0x142bef590.
SettingT<INISettingCollection> fCharControllerCheckHeightOffset_G("fCharControllerCheckHeightOffset:Camera", 124.0f);
}   // namespace f4m_142ac49c0

// @f4 0x142ac4a30
namespace f4m_142ac4a30 {
// src: PC_PDB_2019 0x142ac4a30: fDefaultEyeHeightSC. One definition, two functions: its dynamic initializer 0x142ac4a30 and its atexit
// destructor 0x142bef5d0.
SettingT<INISettingCollection> fDefaultEyeHeightSC("fDefaultEyeHeight:Camera", 120.0f);
}   // namespace f4m_142ac4a30

// @f4 0x142ac4aa0
namespace f4m_142ac4aa0 {
// src: PC_PDB_2019 0x142ac4aa0: fHorseDismountYawCorrection. One definition, two functions: its dynamic initializer 0x142ac4aa0 and its atexit
// destructor 0x142bef610.
SettingT<INISettingCollection> fHorseDismountYawCorrection("fHorseDismountYawCorrection:Camera", 0.32f);
}   // namespace f4m_142ac4aa0

// @f4 0x142ac4bc0
namespace f4m_142ac4bc0 {
// src: PC_PDB_2019 0x142ac4bc0: fMinTimeInvisible_G. One definition, two functions: its dynamic initializer 0x142ac4bc0 and its atexit
// destructor 0x142bef690.
SettingT<INISettingCollection> fMinTimeInvisible_G("fMinTimeInvisible:Camera", 0.05f);
}   // namespace f4m_142ac4bc0

// @f4 0x142ac4c30
namespace f4m_142ac4c30 {
// src: PC_PDB_2019 0x142ac4c30: fPitchZeroBlendTime_G. One definition, two functions: its dynamic initializer 0x142ac4c30 and its atexit
// destructor 0x142bef6d0.
SettingT<INISettingCollection> fPitchZeroBlendTime_G("fPitchZeroBlendTime:Camera", 0.75f);
}   // namespace f4m_142ac4c30
