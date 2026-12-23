// src/f4staging/f4blk_142a60000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a6c140
namespace f4m_142a6c140 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bc2690();
extern "C" uint8_t DAT_14374b450[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a6c140() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14374b450);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bc2690);
}
}   // namespace f4m_142a6c140

// @f4 0x142a6c780
namespace f4m_142a6c780 {
// src: PC_PDB_2019 0x142a6c780: fMaxTimeToMarkSecS. One definition, two functions: its dynamic initializer 0x142a6c780 and its atexit
// destructor 0x142bc2a00.
SettingT<INISettingCollection> fMaxTimeToMarkSecS("fMaxTimeToMarkSec:Animation", 3.0f);
}   // namespace f4m_142a6c780

// @f4 0x142a6ccc0
namespace f4m_142a6ccc0 {
// src: PC_PDB_2019 0x142a6ccc0: fActorFadeOutBoundMax. One definition, two functions: its dynamic initializer 0x142a6ccc0 and its atexit
// destructor 0x142bc2c60.
SettingT<INISettingCollection> fActorFadeOutBoundMax("fActorFadeOutBoundMax:Camera", 100.0f);
}   // namespace f4m_142a6ccc0

// @f4 0x142a6cd30
namespace f4m_142a6cd30 {
// src: PC_PDB_2019 0x142a6cd30: fActorFadeOutLimit_G. One definition, two functions: its dynamic initializer 0x142a6cd30 and its atexit
// destructor 0x142bc2ca0.
SettingT<INISettingCollection> fActorFadeOutLimit_G("fActorFadeOutLimit:Camera", 30.0f);
}   // namespace f4m_142a6cd30

// @f4 0x142a6cdc0
namespace f4m_142a6cdc0 {
// src: PC_PDB_2019 0x142a6cdc0: fCameraCasterFadeSittingRadius. One definition, two functions: its dynamic initializer 0x142a6cdc0 and its atexit
// destructor 0x142bc2ce0.
SettingT<INISettingCollection> fCameraCasterFadeSittingRadius("fCameraCasterFadeSittingRadius:HAVOK", 45.0f);
}   // namespace f4m_142a6cdc0

// @f4 0x142a6ce30
namespace f4m_142a6ce30 {
// src: PC_PDB_2019 0x142a6ce30: fCameraCollisionRigCastLength. One definition, two functions: its dynamic initializer 0x142a6ce30 and its atexit
// destructor 0x142bc2d20.
SettingT<INISettingCollection> fCameraCollisionRigCastLength("fCameraCollisionRigCastLength:Camera", 150.0f);
}   // namespace f4m_142a6ce30

// @f4 0x142a6cea0
namespace f4m_142a6cea0 {
// src: PC_PDB_2019 0x142a6cea0: fCameraCollisionRigSphereRadius. One definition, two functions: its dynamic initializer 0x142a6cea0 and its atexit
// destructor 0x142bc2d60.
SettingT<INISettingCollection> fCameraCollisionRigSphereRadius("fCameraCollisionRigSphereRadius:Camera", 12.0f);
}   // namespace f4m_142a6cea0

// @f4 0x142a6cf10
namespace f4m_142a6cf10 {
// src: PC_PDB_2019 0x142a6cf10: fCameraCollisionRigSpring. One definition, two functions: its dynamic initializer 0x142a6cf10 and its atexit
// destructor 0x142bc2da0.
SettingT<INISettingCollection> fCameraCollisionRigSpring("fCameraCollisionRigSpring:Camera", 30.0f);
}   // namespace f4m_142a6cf10
