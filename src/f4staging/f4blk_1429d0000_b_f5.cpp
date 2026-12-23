// src/f4staging/f4blk_1429d0000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429db100
namespace f4m_1429db100 {
// src: PC_PDB_2019 0x1429db100: fUnderwaterFullDepth. One definition, two functions: its dynamic initializer 0x1429db100 and its atexit
// destructor 0x142b71110.
SettingT<GameSettingCollection> fUnderwaterFullDepth("fUnderwaterFullDepth", 1000.0f);
}   // namespace f4m_1429db100

// @f4 0x1429db170
namespace f4m_1429db170 {
// src: PC_PDB_2019 0x1429db170: fWeatherDurationMax. One definition, two functions: its dynamic initializer 0x1429db170 and its atexit
// destructor 0x142b71150.
SettingT<GameSettingCollection> fWeatherDurationMax("fWeatherDurationMax", 23.0f);
}   // namespace f4m_1429db170

// @f4 0x1429db1e0
namespace f4m_1429db1e0 {
// src: PC_PDB_2019 0x1429db1e0: fWeatherDurationMin. One definition, two functions: its dynamic initializer 0x1429db1e0 and its atexit
// destructor 0x142b71190.
SettingT<GameSettingCollection> fWeatherDurationMin("fWeatherDurationMin", 1.0f);
}   // namespace f4m_1429db1e0

// @f4 0x1429db250
namespace f4m_1429db250 {
// src: PC_PDB_2019 0x1429db250: fWeatherFlashAmbient. One definition, two functions: its dynamic initializer 0x1429db250 and its atexit
// destructor 0x142b711d0.
SettingT<GameSettingCollection> fWeatherFlashAmbient("fWeatherFlashAmbient", 0.3f);
}   // namespace f4m_1429db250

// @f4 0x1429db2c0
namespace f4m_1429db2c0 {
// src: PC_PDB_2019 0x1429db2c0: fWeatherFlashDirectional. One definition, two functions: its dynamic initializer 0x1429db2c0 and its atexit
// destructor 0x142b71210.
SettingT<GameSettingCollection> fWeatherFlashDirectional("fWeatherFlashDirectional", 1.0f);
}   // namespace f4m_1429db2c0

// @f4 0x1429db330
namespace f4m_1429db330 {
// src: PC_PDB_2019 0x1429db330: fWeatherFlashDuration. One definition, two functions: its dynamic initializer 0x1429db330 and its atexit
// destructor 0x142b71250.
SettingT<GameSettingCollection> fWeatherFlashDuration("fWeatherFlashDuration", 0.25f);
}   // namespace f4m_1429db330

// @f4 0x1429db3a0
namespace f4m_1429db3a0 {
// src: PC_PDB_2019 0x1429db3a0: fWeatherTransAccel. One definition, two functions: its dynamic initializer 0x1429db3a0 and its atexit
// destructor 0x142b71290.
SettingT<GameSettingCollection> fWeatherTransAccel("fWeatherTransAccel", 4.0f);
}   // namespace f4m_1429db3a0

// @f4 0x1429db410
namespace f4m_1429db410 {
// src: PC_PDB_2019 0x1429db410: fWeatherTransMax. One definition, two functions: its dynamic initializer 0x1429db410 and its atexit
// destructor 0x142b712d0.
SettingT<GameSettingCollection> fWeatherTransMax("fWeatherTransMax", 1.0f);
}   // namespace f4m_1429db410

// @f4 0x1429db480
namespace f4m_1429db480 {
// src: PC_PDB_2019 0x1429db480: fWeatherTransMin. One definition, two functions: its dynamic initializer 0x1429db480 and its atexit
// destructor 0x142b71310.
SettingT<GameSettingCollection> fWeatherTransMin("fWeatherTransMin", 0.01f);
}   // namespace f4m_1429db480

// @f4 0x1429db4f0
namespace f4m_1429db4f0 {
// src: PC_PDB_2019 0x1429db4f0: fWindHighestFrequency. One definition, two functions: its dynamic initializer 0x1429db4f0 and its atexit
// destructor 0x142b71350.
SettingT<INISettingCollection> fWindHighestFrequency("fWindHighestFrequency:Weather", 4.0f);
}   // namespace f4m_1429db4f0

// @f4 0x1429db560
namespace f4m_1429db560 {
// src: PC_PDB_2019 0x1429db560: fWindInteriorCellSpeed. One definition, two functions: its dynamic initializer 0x1429db560 and its atexit
// destructor 0x142b71390.
SettingT<INISettingCollection> fWindInteriorCellSpeed("fWindInteriorCellSpeed:Weather", 0.1f);
}   // namespace f4m_1429db560

// @f4 0x1429db5d0
namespace f4m_1429db5d0 {
// src: PC_PDB_2019 0x1429db5d0: fWindInteriorCellTurbulence. One definition, two functions: its dynamic initializer 0x1429db5d0 and its atexit
// destructor 0x142b713d0.
SettingT<INISettingCollection> fWindInteriorCellTurbulence("fWindInteriorCellTurbulence:Weather", 0.1f);
}   // namespace f4m_1429db5d0

// @f4 0x1429db640
namespace f4m_1429db640 {
// src: PC_PDB_2019 0x1429db640: fWindLowestFrequency. One definition, two functions: its dynamic initializer 0x1429db640 and its atexit
// destructor 0x142b71410.
SettingT<INISettingCollection> fWindLowestFrequency("fWindLowestFrequency:Weather", 0.5f);
}   // namespace f4m_1429db640

// @f4 0x1429db6b0
namespace f4m_1429db6b0 {
// src: PC_PDB_2019 0x1429db6b0: fWindSpeedHighestHighMultiplier. One definition, two functions: its dynamic initializer 0x1429db6b0 and its atexit
// destructor 0x142b71450.
SettingT<INISettingCollection> fWindSpeedHighestHighMultiplier("fWindSpeedHighestHighMultiplier:Weather", 1.5f);
}   // namespace f4m_1429db6b0

// @f4 0x1429db720
namespace f4m_1429db720 {
// src: PC_PDB_2019 0x1429db720: fWindSpeedLowestLowMultiplier. One definition, two functions: its dynamic initializer 0x1429db720 and its atexit
// destructor 0x142b71490.
SettingT<INISettingCollection> fWindSpeedLowestLowMultiplier("fWindSpeedLowestLowMultiplier:Weather", 0.0f);
}   // namespace f4m_1429db720

// @f4 0x1429db790
namespace f4m_1429db790 {
// src: PC_PDB_2019 0x1429db790: iMasserSize. One definition, two functions: its dynamic initializer 0x1429db790 and its atexit
// destructor 0x142b714d0.
SettingT<GameSettingCollection> iMasserSize("iMasserSize", 94);
}   // namespace f4m_1429db790

// @f4 0x1429db7f0
namespace f4m_1429db7f0 {
// src: PC_PDB_2019 0x1429db7f0: iSecundaSize. One definition, two functions: its dynamic initializer 0x1429db7f0 and its atexit
// destructor 0x142b71510.
SettingT<GameSettingCollection> iSecundaSize("iSecundaSize", 40);
}   // namespace f4m_1429db7f0

// @f4 0x1429db920
namespace f4m_1429db920 {
// src: PC_PDB_2019 0x1429db920: fStarsRotateDays. One definition, two functions: its dynamic initializer 0x1429db920 and its atexit
// destructor 0x142b715d0.
SettingT<GameSettingCollection> fStarsRotateDays("fStarsRotateDays", 4.0f);
}   // namespace f4m_1429db920

// @f4 0x1429db990
namespace f4m_1429db990 {
// src: PC_PDB_2019 0x1429db990: fStarsRotateXAxis. One definition, two functions: its dynamic initializer 0x1429db990 and its atexit
// destructor 0x142b71610.
SettingT<GameSettingCollection> fStarsRotateXAxis("fStarsRotateXAxis", 0.0f);
}   // namespace f4m_1429db990

// @f4 0x1429dba00
namespace f4m_1429dba00 {
// src: PC_PDB_2019 0x1429dba00: fStarsRotateYAxis. One definition, two functions: its dynamic initializer 0x1429dba00 and its atexit
// destructor 0x142b71650.
SettingT<GameSettingCollection> fStarsRotateYAxis("fStarsRotateYAxis", 0.0f);
}   // namespace f4m_1429dba00

// @f4 0x1429dba70
namespace f4m_1429dba70 {
// src: PC_PDB_2019 0x1429dba70: fStarsRotateZAxis. One definition, two functions: its dynamic initializer 0x1429dba70 and its atexit
// destructor 0x142b71690.
SettingT<GameSettingCollection> fStarsRotateZAxis("fStarsRotateZAxis", 1.0f);
}   // namespace f4m_1429dba70

// @f4 0x1429dbfe0
namespace f4m_1429dbfe0 {
// src: PC_PDB_2019 0x1429dbfe0: fSunDirXExtreme. One definition, two functions: its dynamic initializer 0x1429dbfe0 and its atexit
// destructor 0x142b71a50.
SettingT<GameSettingCollection> fSunDirXExtreme("fSunDirXExtreme", 400.0f);
}   // namespace f4m_1429dbfe0
