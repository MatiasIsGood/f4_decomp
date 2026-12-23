// src/f4staging/f4blk_142a80000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a87260
namespace f4m_142a87260 {
// src: PC_PDB_2019 0x142a87260: fLocalCompanionMapLoadedAreaRadius. One definition, two functions: its dynamic initializer 0x142a87260 and its atexit
// destructor 0x142bcea30.
SettingT<INISettingCollection> fLocalCompanionMapLoadedAreaRadius("fLocalCompanionMapLoadedAreaRadius:MapMenu", 4096.0f);
}   // namespace f4m_142a87260

// @f4 0x142a872d0
namespace f4m_142a872d0 {
// src: PC_PDB_2019 0x142a872d0: fLocalCompanionMapLoadedAreaRadius_Interior. One definition, two functions: its dynamic initializer 0x142a872d0 and its atexit
// destructor 0x142bcea70.
SettingT<INISettingCollection> fLocalCompanionMapLoadedAreaRadius_Interior("fLocalCompanionMapLoadedAreaRadius_Interior:MapMenu", 4096.0f);
}   // namespace f4m_142a872d0

// @f4 0x142a87340
namespace f4m_142a87340 {
// src: PC_PDB_2019 0x142a87340: fLocalCompanionMapMinFrustumWidth_G. One definition, two functions: its dynamic initializer 0x142a87340 and its atexit
// destructor 0x142bceab0.
SettingT<INISettingCollection> fLocalCompanionMapMinFrustumWidth_G("fLocalCompanionMapMinFrustumWidth:MapMenu", 4096.0f);
}   // namespace f4m_142a87340

// @f4 0x142a873b0
namespace f4m_142a873b0 {
// src: PC_PDB_2019 0x142a873b0: fLocalCompanionMapMinFrustumWidth_Interior_G. One definition, two functions: its dynamic initializer 0x142a873b0 and its atexit
// destructor 0x142bceaf0.
SettingT<INISettingCollection> fLocalCompanionMapMinFrustumWidth_Interior_G("fLocalCompanionMapMinFrustumWidth_Interior:MapMenu", 4096.0f);
}   // namespace f4m_142a873b0

// @f4 0x142a87420
namespace f4m_142a87420 {
// src: PC_PDB_2019 0x142a87420: fLocalCompanionMapRatio. One definition, two functions: its dynamic initializer 0x142a87420 and its atexit
// destructor 0x142bceb30.
SettingT<INISettingCollection> fLocalCompanionMapRatio("fLocalCompanionMapRatio:MapMenu", 0.63f);
}   // namespace f4m_142a87420

// @f4 0x142a87490
namespace f4m_142a87490 {
// src: PC_PDB_2019 0x142a87490: fLocalMapLoadedAreaRadius. One definition, two functions: its dynamic initializer 0x142a87490 and its atexit
// destructor 0x142bceb70.
SettingT<INISettingCollection> fLocalMapLoadedAreaRadius("fLocalMapLoadedAreaRadius:MapMenu", 4096.0f);
}   // namespace f4m_142a87490

// @f4 0x142a87500
namespace f4m_142a87500 {
// src: PC_PDB_2019 0x142a87500: fLocalMapLoadedAreaRadius_Interior. One definition, two functions: its dynamic initializer 0x142a87500 and its atexit
// destructor 0x142bcebb0.
SettingT<INISettingCollection> fLocalMapLoadedAreaRadius_Interior("fLocalMapLoadedAreaRadius_Interior:MapMenu", 4096.0f);
}   // namespace f4m_142a87500

// @f4 0x142a87570
namespace f4m_142a87570 {
// src: PC_PDB_2019 0x142a87570: fLocalMapMinFrustumWidth_G. One definition, two functions: its dynamic initializer 0x142a87570 and its atexit
// destructor 0x142bcebf0.
SettingT<INISettingCollection> fLocalMapMinFrustumWidth_G("fLocalMapMinFrustumWidth:MapMenu", 4096.0f);
}   // namespace f4m_142a87570

// @f4 0x142a875e0
namespace f4m_142a875e0 {
// src: PC_PDB_2019 0x142a875e0: fLocalMapMinFrustumWidth_Interior_G. One definition, two functions: its dynamic initializer 0x142a875e0 and its atexit
// destructor 0x142bcec30.
SettingT<INISettingCollection> fLocalMapMinFrustumWidth_Interior_G("fLocalMapMinFrustumWidth_Interior:MapMenu", 4096.0f);
}   // namespace f4m_142a875e0

// @f4 0x142a87650
namespace f4m_142a87650 {
// src: PC_PDB_2019 0x142a87650: fMapMoveSpeedMult_G. One definition, two functions: its dynamic initializer 0x142a87650 and its atexit
// destructor 0x142bcec70.
SettingT<INISettingCollection> fMapMoveSpeedMult_G("fMapMoveSpeedMult_G:MapMenu", 65.0f);
}   // namespace f4m_142a87650
