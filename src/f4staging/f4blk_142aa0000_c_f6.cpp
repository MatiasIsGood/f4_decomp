// src/f4staging/f4blk_142aa0000_c_f6.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aac160
namespace f4m_142aac160 {
// src: PC_PDB_2019 0x142aac160: fMagnetismFalloffBorderHeight. One definition, two functions: its dynamic initializer 0x142aac160 and its atexit
// destructor 0x142be3c80.
SettingT<INISettingCollection> fMagnetismFalloffBorderHeight("fMagnetismFalloffBorderHeight:Combat", 50.0f);
}   // namespace f4m_142aac160

// @f4 0x142aac1d0
namespace f4m_142aac1d0 {
// src: PC_PDB_2019 0x142aac1d0: fMagnetismFalloffBorderMaxMult. One definition, two functions: its dynamic initializer 0x142aac1d0 and its atexit
// destructor 0x142be3cc0.
SettingT<INISettingCollection> fMagnetismFalloffBorderMaxMult("fMagnetismFalloffBorderMaxMult:Combat", 15.0f);
}   // namespace f4m_142aac1d0

// @f4 0x142aac240
namespace f4m_142aac240 {
// src: PC_PDB_2019 0x142aac240: fMagnetismFalloffBorderMaxRange. One definition, two functions: its dynamic initializer 0x142aac240 and its atexit
// destructor 0x142be3d00.
SettingT<INISettingCollection> fMagnetismFalloffBorderMaxRange("fMagnetismFalloffBorderMaxRange:Combat", 6000.0f);
}   // namespace f4m_142aac240

// @f4 0x142aac2b0
namespace f4m_142aac2b0 {
// src: PC_PDB_2019 0x142aac2b0: fMagnetismFalloffBorderMinMult. One definition, two functions: its dynamic initializer 0x142aac2b0 and its atexit
// destructor 0x142be3d40.
SettingT<INISettingCollection> fMagnetismFalloffBorderMinMult("fMagnetismFalloffBorderMinMult:Combat", 0.05f);
}   // namespace f4m_142aac2b0

// @f4 0x142aac550
namespace f4m_142aac550 {
// src: PC_PDB_2019 0x142aac550: fMagnetismInputRotationTargetMoveYaw. One definition, two functions: its dynamic initializer 0x142aac550 and its atexit
// destructor 0x142be3ec0.
SettingT<INISettingCollection> fMagnetismInputRotationTargetMoveYaw("fMagnetismInputRotationTargetMoveYaw:Combat", 0.4f);
}   // namespace f4m_142aac550
