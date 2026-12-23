// src/f4staging/f4blk_142b70000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b70000
namespace f4m_142b70000 {
// src: PC_PDB_2019 0x1429d8df0: sDefaultPlayerAddressFileMale. One definition, two functions: its dynamic initializer 0x1429d8df0 and its atexit
// destructor 0x142b70000.
SettingT<GameSettingCollection> sDefaultPlayerAddressFileMale("sDefaultPlayerAddressFileMale", "Sir");
}   // namespace f4m_142b70000

// @f4 0x142b70070
namespace f4m_142b70070 {
// Destroys the global ConcreteFormFactory<TESTopicInfo, 79>: clears the factory slot of form type 79 (0x4f), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b70070 {
public:
    virtual ~FormFactoryBase_142b70070() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESTopicInfo;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b70070 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESTopicInfo (form type 79).
extern ConcreteFormFactory<TESTopicInfo, 79> DAT_143717ca8;

// Destroys the global factory at shutdown.
void FUN_142b70070()
{
    DAT_143717ca8.ConcreteFormFactory<TESTopicInfo, 79>::~ConcreteFormFactory();
}
}   // namespace f4m_142b70070

// @f4 0x142b70150
namespace f4m_142b70150 {
// src: PC_PDB_2019 0x1429d90f0: fMinSoundVel. One definition, two functions: its dynamic initializer 0x1429d90f0 and its atexit
// destructor 0x142b70150.
SettingT<INISettingCollection> fMinSoundVel("fMinSoundVel:Audio", 30.0f);
}   // namespace f4m_142b70150

// @f4 0x142b70310
namespace f4m_142b70310 {
// src: PC_PDB_2019 0x1429d94e0: bDisableHavokAsserts. One definition, two functions: its dynamic initializer 0x1429d94e0 and its atexit
// destructor 0x142b70310.
SettingT<INISettingCollection> bDisableHavokAsserts("bDisableHavokAsserts:HAVOK", false);
}   // namespace f4m_142b70310

// @f4 0x142b70370
namespace f4m_142b70370 {
// src: PC_PDB_2019 0x1429d9630: fHitCasterSizeLarge. One definition, two functions: its dynamic initializer 0x1429d9630 and its atexit
// destructor 0x142b70370.
SettingT<GameSettingCollection> fHitCasterSizeLarge("fHitCasterSizeLarge", 24.0f);
}   // namespace f4m_142b70370

// @f4 0x142b703b0
namespace f4m_142b703b0 {
// src: PC_PDB_2019 0x1429d96a0: fHitCasterSizeSmall. One definition, two functions: its dynamic initializer 0x1429d96a0 and its atexit
// destructor 0x142b703b0.
SettingT<GameSettingCollection> fHitCasterSizeSmall("fHitCasterSizeSmall", 12.0f);
}   // namespace f4m_142b703b0

// @f4 0x142b70760
namespace f4m_142b70760 {
// src: PC_PDB_2019 0x1429d9f30: fTrapHitEventDelayMS. One definition, two functions: its dynamic initializer 0x1429d9f30 and its atexit
// destructor 0x142b70760.
SettingT<INISettingCollection> fTrapHitEventDelayMS("fTrapHitEventDelayMS:Havok", 500.0f);
}   // namespace f4m_142b70760

// @f4 0x142b707a0
namespace f4m_142b707a0 {
// src: PC_PDB_2019 0x1429d9fa0: fTriggerEventDelayMS. One definition, two functions: its dynamic initializer 0x1429d9fa0 and its atexit
// destructor 0x142b707a0.
SettingT<INISettingCollection> fTriggerEventDelayMS("fTriggerEventDelayMS:Havok", 500.0f);
}   // namespace f4m_142b707a0

// @f4 0x142b70910
namespace f4m_142b70910 {
// src: PC_PDB_2019 0x1429da2a0: fWeatherCloudSpeedMax. One definition, two functions: its dynamic initializer 0x1429da2a0 and its atexit
// destructor 0x142b70910.
SettingT<GameSettingCollection> fWeatherCloudSpeedMax("fWeatherCloudSpeedMax", 0.1f);
}   // namespace f4m_142b70910

// @f4 0x142b70a80
namespace f4m_142b70a80 {
// src: PC_PDB_2019 0x1429da4a0: fPrecipWindMult. One definition, two functions: its dynamic initializer 0x1429da4a0 and its atexit
// destructor 0x142b70a80.
SettingT<GameSettingCollection> fPrecipWindMult("fPrecipWindMult", 500.0f);
}   // namespace f4m_142b70a80

// @f4 0x142b70bd0
namespace f4m_142b70bd0 {
// src: PC_PDB_2019 0x1429da760: bFogEnabled. One definition, two functions: its dynamic initializer 0x1429da760 and its atexit
// destructor 0x142b70bd0.
SettingT<INISettingCollection> bFogEnabled("bFogEnabled:Weather", true);
}   // namespace f4m_142b70bd0

// @f4 0x142b70c10
namespace f4m_142b70c10 {
// src: PC_PDB_2019 0x1429da7c0: bPrecipitation. One definition, two functions: its dynamic initializer 0x1429da7c0 and its atexit
// destructor 0x142b70c10.
SettingT<INISettingCollection> bPrecipitation("bPrecipitation:Weather", true);
}   // namespace f4m_142b70c10

// @f4 0x142b70c90
namespace f4m_142b70c90 {
// src: PC_PDB_2019 0x1429da880: fAuroraFadeIn. One definition, two functions: its dynamic initializer 0x1429da880 and its atexit
// destructor 0x142b70c90.
SettingT<GameSettingCollection> fAuroraFadeIn("fAutoraFadeIn", 20.0f);
}   // namespace f4m_142b70c90

// @f4 0x142b70cd0
namespace f4m_142b70cd0 {
// src: PC_PDB_2019 0x1429da8f0: fAuroraFadeInStart. One definition, two functions: its dynamic initializer 0x1429da8f0 and its atexit
// destructor 0x142b70cd0.
SettingT<GameSettingCollection> fAuroraFadeInStart("fAuroraFadeInStart", 19.5f);
}   // namespace f4m_142b70cd0

// @f4 0x142b70d10
namespace f4m_142b70d10 {
// src: PC_PDB_2019 0x1429da960: fAuroraFadeOut. One definition, two functions: its dynamic initializer 0x1429da960 and its atexit
// destructor 0x142b70d10.
SettingT<GameSettingCollection> fAuroraFadeOut("fAutoraFadeOut", 5.5f);
}   // namespace f4m_142b70d10

// @f4 0x142b70d50
namespace f4m_142b70d50 {
// src: PC_PDB_2019 0x1429da9d0: fAuroraFadeOutStart. One definition, two functions: its dynamic initializer 0x1429da9d0 and its atexit
// destructor 0x142b70d50.
SettingT<GameSettingCollection> fAuroraFadeOutStart("fAuroraFadeOutStart", 5.0f);
}   // namespace f4m_142b70d50

// @f4 0x142b70d90
namespace f4m_142b70d90 {
// src: PC_PDB_2019 0x1429daa80: fLightingTransitionDuration. One definition, two functions: its dynamic initializer 0x1429daa80 and its atexit
// destructor 0x142b70d90.
SettingT<GameSettingCollection> fLightingTransitionDuration("fRoomLightingTransitionDuration", 3.0f);
}   // namespace f4m_142b70d90

// @f4 0x142b70dd0
namespace f4m_142b70dd0 {
// src: PC_PDB_2019 0x1429daaf0: fMasserAngleFadeEnd. One definition, two functions: its dynamic initializer 0x1429daaf0 and its atexit
// destructor 0x142b70dd0.
SettingT<GameSettingCollection> fMasserAngleFadeEnd("fMasserAngleFadeEnd", 10.0f);
}   // namespace f4m_142b70dd0

// @f4 0x142b70e10
namespace f4m_142b70e10 {
// src: PC_PDB_2019 0x1429dab60: fMasserAngleFadeStart. One definition, two functions: its dynamic initializer 0x1429dab60 and its atexit
// destructor 0x142b70e10.
SettingT<GameSettingCollection> fMasserAngleFadeStart("fMasserAngleFadeStart", 5.0f);
}   // namespace f4m_142b70e10

// @f4 0x142b70e50
namespace f4m_142b70e50 {
// src: PC_PDB_2019 0x1429dabd0: fMasserAngleShadowEarlyFade. One definition, two functions: its dynamic initializer 0x1429dabd0 and its atexit
// destructor 0x142b70e50.
SettingT<GameSettingCollection> fMasserAngleShadowEarlyFade("fMasserAngleShadowEarlyFade", 0.5f);
}   // namespace f4m_142b70e50

// @f4 0x142b70e90
namespace f4m_142b70e90 {
// src: PC_PDB_2019 0x1429dac40: fMasserSpeed. One definition, two functions: its dynamic initializer 0x1429dac40 and its atexit
// destructor 0x142b70e90.
SettingT<GameSettingCollection> fMasserSpeed("fMasserSpeed", 0.25f);
}   // namespace f4m_142b70e90

// @f4 0x142b70ed0
namespace f4m_142b70ed0 {
// src: PC_PDB_2019 0x1429dacb0: fMasserZOffset. One definition, two functions: its dynamic initializer 0x1429dacb0 and its atexit
// destructor 0x142b70ed0.
SettingT<GameSettingCollection> fMasserZOffset("fMasserZOffset", 35.0f);
}   // namespace f4m_142b70ed0

// @f4 0x142b70f10
namespace f4m_142b70f10 {
// src: PC_PDB_2019 0x1429dad40: fSecondsBetweenWindowUpdate. One definition, two functions: its dynamic initializer 0x1429dad40 and its atexit
// destructor 0x142b70f10.
SettingT<GameSettingCollection> fSecondsBetweenWindowUpdate("fSecondsBetweenWindowUpdate", 10.0f);
}   // namespace f4m_142b70f10

// @f4 0x142b70f50
namespace f4m_142b70f50 {
// src: PC_PDB_2019 0x1429dadb0: fSecundaAngleFadeEnd. One definition, two functions: its dynamic initializer 0x1429dadb0 and its atexit
// destructor 0x142b70f50.
SettingT<GameSettingCollection> fSecundaAngleFadeEnd("fSecundaAngleFadeEnd", 10.0f);
}   // namespace f4m_142b70f50

// @f4 0x142b70f90
namespace f4m_142b70f90 {
// src: PC_PDB_2019 0x1429dae20: fSecundaAngleFadeStart. One definition, two functions: its dynamic initializer 0x1429dae20 and its atexit
// destructor 0x142b70f90.
SettingT<GameSettingCollection> fSecundaAngleFadeStart("fSecundaAngleFadeStart", 5.0f);
}   // namespace f4m_142b70f90

// @f4 0x142b70fd0
namespace f4m_142b70fd0 {
// src: PC_PDB_2019 0x1429dae90: fSecundaAngleShadowEarlyFade. One definition, two functions: its dynamic initializer 0x1429dae90 and its atexit
// destructor 0x142b70fd0.
SettingT<GameSettingCollection> fSecundaAngleShadowEarlyFade("fSecundaAngleShadowEarlyFade", 0.5f);
}   // namespace f4m_142b70fd0
