// src/f4staging/f4blk_1429d0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429da2a0
namespace f4m_1429da2a0 {
// src: PC_PDB_2019 0x1429da2a0: fWeatherCloudSpeedMax. One definition, two functions: its dynamic initializer 0x1429da2a0 and its atexit
// destructor 0x142b70910.
SettingT<GameSettingCollection> fWeatherCloudSpeedMax("fWeatherCloudSpeedMax", 0.1f);
}   // namespace f4m_1429da2a0

// @f4 0x1429da4a0
namespace f4m_1429da4a0 {
// src: PC_PDB_2019 0x1429da4a0: fPrecipWindMult. One definition, two functions: its dynamic initializer 0x1429da4a0 and its atexit
// destructor 0x142b70a80.
SettingT<GameSettingCollection> fPrecipWindMult("fPrecipWindMult", 500.0f);
}   // namespace f4m_1429da4a0

// @f4 0x1429da760
namespace f4m_1429da760 {
// src: PC_PDB_2019 0x1429da760: bFogEnabled. One definition, two functions: its dynamic initializer 0x1429da760 and its atexit
// destructor 0x142b70bd0.
SettingT<INISettingCollection> bFogEnabled("bFogEnabled:Weather", true);
}   // namespace f4m_1429da760

// @f4 0x1429da7c0
namespace f4m_1429da7c0 {
// src: PC_PDB_2019 0x1429da7c0: bPrecipitation. One definition, two functions: its dynamic initializer 0x1429da7c0 and its atexit
// destructor 0x142b70c10.
SettingT<INISettingCollection> bPrecipitation("bPrecipitation:Weather", true);
}   // namespace f4m_1429da7c0

// @f4 0x1429da880
namespace f4m_1429da880 {
// src: PC_PDB_2019 0x1429da880: fAuroraFadeIn. One definition, two functions: its dynamic initializer 0x1429da880 and its atexit
// destructor 0x142b70c90.
SettingT<GameSettingCollection> fAuroraFadeIn("fAutoraFadeIn", 20.0f);
}   // namespace f4m_1429da880

// @f4 0x1429da8f0
namespace f4m_1429da8f0 {
// src: PC_PDB_2019 0x1429da8f0: fAuroraFadeInStart. One definition, two functions: its dynamic initializer 0x1429da8f0 and its atexit
// destructor 0x142b70cd0.
SettingT<GameSettingCollection> fAuroraFadeInStart("fAuroraFadeInStart", 19.5f);
}   // namespace f4m_1429da8f0

// @f4 0x1429da960
namespace f4m_1429da960 {
// src: PC_PDB_2019 0x1429da960: fAuroraFadeOut. One definition, two functions: its dynamic initializer 0x1429da960 and its atexit
// destructor 0x142b70d10.
SettingT<GameSettingCollection> fAuroraFadeOut("fAutoraFadeOut", 5.5f);
}   // namespace f4m_1429da960

// @f4 0x1429daa80
namespace f4m_1429daa80 {
// src: PC_PDB_2019 0x1429daa80: fLightingTransitionDuration. One definition, two functions: its dynamic initializer 0x1429daa80 and its atexit
// destructor 0x142b70d90.
SettingT<GameSettingCollection> fLightingTransitionDuration("fRoomLightingTransitionDuration", 3.0f);
}   // namespace f4m_1429daa80

// @f4 0x1429daaf0
namespace f4m_1429daaf0 {
// src: PC_PDB_2019 0x1429daaf0: fMasserAngleFadeEnd. One definition, two functions: its dynamic initializer 0x1429daaf0 and its atexit
// destructor 0x142b70dd0.
SettingT<GameSettingCollection> fMasserAngleFadeEnd("fMasserAngleFadeEnd", 10.0f);
}   // namespace f4m_1429daaf0

// @f4 0x1429dabd0
namespace f4m_1429dabd0 {
// src: PC_PDB_2019 0x1429dabd0: fMasserAngleShadowEarlyFade. One definition, two functions: its dynamic initializer 0x1429dabd0 and its atexit
// destructor 0x142b70e50.
SettingT<GameSettingCollection> fMasserAngleShadowEarlyFade("fMasserAngleShadowEarlyFade", 0.5f);
}   // namespace f4m_1429dabd0

// @f4 0x1429dac40
namespace f4m_1429dac40 {
// src: PC_PDB_2019 0x1429dac40: fMasserSpeed. One definition, two functions: its dynamic initializer 0x1429dac40 and its atexit
// destructor 0x142b70e90.
SettingT<GameSettingCollection> fMasserSpeed("fMasserSpeed", 0.25f);
}   // namespace f4m_1429dac40

// @f4 0x1429dacb0
namespace f4m_1429dacb0 {
// src: PC_PDB_2019 0x1429dacb0: fMasserZOffset. One definition, two functions: its dynamic initializer 0x1429dacb0 and its atexit
// destructor 0x142b70ed0.
SettingT<GameSettingCollection> fMasserZOffset("fMasserZOffset", 35.0f);
}   // namespace f4m_1429dacb0

// @f4 0x1429dad40
namespace f4m_1429dad40 {
// src: PC_PDB_2019 0x1429dad40: fSecondsBetweenWindowUpdate. One definition, two functions: its dynamic initializer 0x1429dad40 and its atexit
// destructor 0x142b70f10.
SettingT<GameSettingCollection> fSecondsBetweenWindowUpdate("fSecondsBetweenWindowUpdate", 10.0f);
}   // namespace f4m_1429dad40

// @f4 0x1429dadb0
namespace f4m_1429dadb0 {
// src: PC_PDB_2019 0x1429dadb0: fSecundaAngleFadeEnd. One definition, two functions: its dynamic initializer 0x1429dadb0 and its atexit
// destructor 0x142b70f50.
SettingT<GameSettingCollection> fSecundaAngleFadeEnd("fSecundaAngleFadeEnd", 10.0f);
}   // namespace f4m_1429dadb0

// @f4 0x1429dae20
namespace f4m_1429dae20 {
// src: PC_PDB_2019 0x1429dae20: fSecundaAngleFadeStart. One definition, two functions: its dynamic initializer 0x1429dae20 and its atexit
// destructor 0x142b70f90.
SettingT<GameSettingCollection> fSecundaAngleFadeStart("fSecundaAngleFadeStart", 5.0f);
}   // namespace f4m_1429dae20

// @f4 0x1429dae90
namespace f4m_1429dae90 {
// src: PC_PDB_2019 0x1429dae90: fSecundaAngleShadowEarlyFade. One definition, two functions: its dynamic initializer 0x1429dae90 and its atexit
// destructor 0x142b70fd0.
SettingT<GameSettingCollection> fSecundaAngleShadowEarlyFade("fSecundaAngleShadowEarlyFade", 0.5f);
}   // namespace f4m_1429dae90

// @f4 0x1429daf00
namespace f4m_1429daf00 {
// src: PC_PDB_2019 0x1429daf00: fSecundaSpeed. One definition, two functions: its dynamic initializer 0x1429daf00 and its atexit
// destructor 0x142b71010.
SettingT<GameSettingCollection> fSecundaSpeed("fSecundaSpeed", 0.3f);
}   // namespace f4m_1429daf00

// @f4 0x1429dafe0
namespace f4m_1429dafe0 {
// src: PC_PDB_2019 0x1429dafe0: fSkyStaticFadeLength. One definition, two functions: its dynamic initializer 0x1429dafe0 and its atexit
// destructor 0x142b71090.
SettingT<INISettingCollection> fSkyStaticFadeLength("fSkyStaticFadeLength:Weather", 1000.0f);
}   // namespace f4m_1429dafe0
