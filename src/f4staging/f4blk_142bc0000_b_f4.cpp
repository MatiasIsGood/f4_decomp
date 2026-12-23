// src/f4staging/f4blk_142bc0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bcb160
namespace f4m_142bcb160 {
// src: PC_PDB_2019 0x142a817d0: fMaxSubtitleWidth. One definition, two functions: its dynamic initializer 0x142a817d0 and its atexit
// destructor 0x142bcb160.
SettingT<INISettingCollection> fMaxSubtitleWidth("fMaxSubtitleWidth:Interface", 1000.0f);
}   // namespace f4m_142bcb160

// @f4 0x142bcb1a0
namespace f4m_142bcb1a0 {
// src: PC_PDB_2019 0x142a81840: uMaxSubtitleFontSize. One definition, two functions: its dynamic initializer 0x142a81840 and its atexit
// destructor 0x142bcb1a0.
SettingT<INISettingCollection> uMaxSubtitleFontSize("uMaxSubtitleFontSize:Interface", 21u);
}   // namespace f4m_142bcb1a0

// @f4 0x142bcb1e0
namespace f4m_142bcb1e0 {
// src: PC_PDB_2019 0x142a818a0: uMidSubtitleFontSize. One definition, two functions: its dynamic initializer 0x142a818a0 and its atexit
// destructor 0x142bcb1e0.
SettingT<INISettingCollection> uMidSubtitleFontSize("uMidSubtitleFontSize:Interface", 21u);
}   // namespace f4m_142bcb1e0

// @f4 0x142bcb220
namespace f4m_142bcb220 {
// src: PC_PDB_2019 0x142a81900: uMinSubtitleFontSize. One definition, two functions: its dynamic initializer 0x142a81900 and its atexit
// destructor 0x142bcb220.
SettingT<INISettingCollection> uMinSubtitleFontSize("uMinSubtitleFontSize:Interface", 12u);
}   // namespace f4m_142bcb220

// @f4 0x142bcb260
namespace f4m_142bcb260 {
// src: PC_PDB_2019 0x142a81960: uSubtitleB. One definition, two functions: its dynamic initializer 0x142a81960 and its atexit
// destructor 0x142bcb260.
SettingT<INISettingCollection> uSubtitleB("uSubtitleB:Interface", 187u);
}   // namespace f4m_142bcb260

// @f4 0x142bcb2a0
namespace f4m_142bcb2a0 {
// src: PC_PDB_2019 0x142a819c0: uSubtitleG. One definition, two functions: its dynamic initializer 0x142a819c0 and its atexit
// destructor 0x142bcb2a0.
SettingT<INISettingCollection> uSubtitleG("uSubtitleG:Interface", 187u);
}   // namespace f4m_142bcb2a0

// @f4 0x142bcb2e0
namespace f4m_142bcb2e0 {
// src: PC_PDB_2019 0x142a81a20: uSubtitleR. One definition, two functions: its dynamic initializer 0x142a81a20 and its atexit
// destructor 0x142bcb2e0.
SettingT<INISettingCollection> uSubtitleR("uSubtitleR:Interface", 187u);
}   // namespace f4m_142bcb2e0

// @f4 0x142bcb3c0
namespace f4m_142bcb3c0 {
// src: PC_PDB_2019 0x142a81c20: iEnemyHealthDisplayAngle. One definition, two functions: its dynamic initializer 0x142a81c20 and its atexit
// destructor 0x142bcb3c0.
SettingT<GameSettingCollection> iEnemyHealthDisplayAngle("iEnemyHealthDisplayAngle:Interface", 90);
}   // namespace f4m_142bcb3c0

// @f4 0x142bcb400
namespace f4m_142bcb400 {
// src: PC_PDB_2019 0x142a81c80: iEnemyHealthDisplayTime. One definition, two functions: its dynamic initializer 0x142a81c80 and its atexit
// destructor 0x142bcb400.
SettingT<GameSettingCollection> iEnemyHealthDisplayTime("iEnemyHealthDisplayTime:Interface", 2000);
}   // namespace f4m_142bcb400

// @f4 0x142bcb5b0
namespace f4m_142bcb5b0 {
// src: PC_PDB_2019 0x142a82090: fLongRangeUICameraFarDistance. One definition, two functions: its dynamic initializer 0x142a82090 and its atexit
// destructor 0x142bcb5b0.
SettingT<INISettingCollection> fLongRangeUICameraFarDistance("fLongRangeUICameraFarDistance:Interface", 25000.0f);
}   // namespace f4m_142bcb5b0

// @f4 0x142bcb5f0
namespace f4m_142bcb5f0 {
// src: PC_PDB_2019 0x142a82100: fLongRangeUICameraNearDistance. One definition, two functions: its dynamic initializer 0x142a82100 and its atexit
// destructor 0x142bcb5f0.
SettingT<INISettingCollection> fLongRangeUICameraNearDistance("fLongRangeUICameraNearDistance:Interface", 100.0f);
}   // namespace f4m_142bcb5f0

// @f4 0x142bcb630
namespace f4m_142bcb630 {
// src: PC_PDB_2019 0x142a82170: fUICameraFarDistance. One definition, two functions: its dynamic initializer 0x142a82170 and its atexit
// destructor 0x142bcb630.
SettingT<INISettingCollection> fUICameraFarDistance("fUICameraFarDistance:Interface", 15000.0f);
}   // namespace f4m_142bcb630

// @f4 0x142bcb670
namespace f4m_142bcb670 {
// src: PC_PDB_2019 0x142a821e0: fUICameraNearDistance. One definition, two functions: its dynamic initializer 0x142a821e0 and its atexit
// destructor 0x142bcb670.
SettingT<INISettingCollection> fUICameraNearDistance("fUICameraNearDistance:Interface", 15.0f);
}   // namespace f4m_142bcb670

// @f4 0x142bcbb90
namespace f4m_142bcbb90 {
// src: PC_PDB_2019 0x142a82da0: fContainer3DItemScreenPosX. One definition, two functions: its dynamic initializer 0x142a82da0 and its atexit
// destructor 0x142bcbb90.
SettingT<INISettingCollection> fContainer3DItemScreenPosX("fContainer3DItemScreenPosX:Interface", 0.5f);
}   // namespace f4m_142bcbb90

// @f4 0x142bcbbd0
namespace f4m_142bcbbd0 {
// src: PC_PDB_2019 0x142a82e10: fContainer3DItemScreenPosY. One definition, two functions: its dynamic initializer 0x142a82e10 and its atexit
// destructor 0x142bcbbd0.
SettingT<INISettingCollection> fContainer3DItemScreenPosY("fContainer3DItemScreenPosY:Interface", 0.35f);
}   // namespace f4m_142bcbbd0

// @f4 0x142bcbc10
namespace f4m_142bcbc10 {
// src: PC_PDB_2019 0x142a82e80: fContainerMenu_MaxZoomDistance. One definition, two functions: its dynamic initializer 0x142a82e80 and its atexit
// destructor 0x142bcbc10.
SettingT<INISettingCollection> fContainerMenu_MaxZoomDistance("fContainerMenu_MaxZoomDistance:Interface", 40.0f);
}   // namespace f4m_142bcbc10

// @f4 0x142bcbc50
namespace f4m_142bcbc50 {
// src: PC_PDB_2019 0x142a82ef0: fContainerMenu_MinZoomDistance. One definition, two functions: its dynamic initializer 0x142a82ef0 and its atexit
// destructor 0x142bcbc50.
SettingT<INISettingCollection> fContainerMenu_MinZoomDistance("fContainerMenu_MinZoomDistance:Interface", -40.0f);
}   // namespace f4m_142bcbc50

// @f4 0x142bcbc90
namespace f4m_142bcbc90 {
// src: PC_PDB_2019 0x142a82f60: fContainerMenu_ThumbstickAxisMin. One definition, two functions: its dynamic initializer 0x142a82f60 and its atexit
// destructor 0x142bcbc90.
SettingT<INISettingCollection> fContainerMenu_ThumbstickAxisMin("fContainerMenu_ThumbstickMin:Interface", 0.35f);
}   // namespace f4m_142bcbc90

// @f4 0x142bcbcd0
namespace f4m_142bcbcd0 {
// src: PC_PDB_2019 0x142a82fd0: fContainerMenu_ThumbstickToZoomSpeed. One definition, two functions: its dynamic initializer 0x142a82fd0 and its atexit
// destructor 0x142bcbcd0.
SettingT<INISettingCollection> fContainerMenu_ThumbstickToZoomSpeed("fContainerMenu_ThumbstickToZoomSpeed:Interface", 35.0f);
}   // namespace f4m_142bcbcd0

// @f4 0x142bcbd10
namespace f4m_142bcbd10 {
// src: PC_PDB_2019 0x142a830c0: fUIHUDGlass_TranslateX. One definition, two functions: its dynamic initializer 0x142a830c0 and its atexit
// destructor 0x142bcbd10.
SettingT<INISettingCollection> fUIHUDGlass_TranslateX("fUIHUDGlass_TranslateX:Interface", 0.0f);
}   // namespace f4m_142bcbd10

// @f4 0x142bcbd50
namespace f4m_142bcbd50 {
// src: PC_PDB_2019 0x142a83130: fUIHUDGlass_TranslateY. One definition, two functions: its dynamic initializer 0x142a83130 and its atexit
// destructor 0x142bcbd50.
SettingT<INISettingCollection> fUIHUDGlass_TranslateY("fUIHUDGlass_TranslateY:Interface", 350.0f);
}   // namespace f4m_142bcbd50

// @f4 0x142bcbd90
namespace f4m_142bcbd90 {
// src: PC_PDB_2019 0x142a831a0: fUIHUDGlass_TranslateZ. One definition, two functions: its dynamic initializer 0x142a831a0 and its atexit
// destructor 0x142bcbd90.
SettingT<INISettingCollection> fUIHUDGlass_TranslateZ("fUIHUDGlass_TranslateZ:Interface", 0.0f);
}   // namespace f4m_142bcbd90

// @f4 0x142bcbdd0
namespace f4m_142bcbdd0 {
// src: PC_PDB_2019 0x142a83210: sHUDGlassMesh_Shadow. One definition, two functions: its dynamic initializer 0x142a83210 and its atexit
// destructor 0x142bcbdd0.
SettingT<INISettingCollection> sHUDGlassMesh_Shadow("sHUDGlassMesh_Shadow:Interface", "HUDShadow");
}   // namespace f4m_142bcbdd0

// @f4 0x142bcbe10
namespace f4m_142bcbe10 {
// src: PC_PDB_2019 0x142a83270: sHUDGlassNif. One definition, two functions: its dynamic initializer 0x142a83270 and its atexit
// destructor 0x142bcbe10.
SettingT<INISettingCollection> sHUDGlassNif("sHUDGlassNif:Interface", "Interface/Objects/HUDGlassFlat.nif");
}   // namespace f4m_142bcbe10
