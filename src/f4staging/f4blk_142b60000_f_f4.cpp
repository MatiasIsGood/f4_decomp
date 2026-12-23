// src/f4staging/f4blk_142b60000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b6f1d0
namespace f4m_142b6f1d0 {
// src: PC_PDB_2019 0x1429d7450: sInvalidTagString. One definition, two functions: its dynamic initializer 0x1429d7450 and its atexit
// destructor 0x142b6f1d0.
SettingT<GameSettingCollection> sInvalidTagString("sInvalidTagString", "[...]");
}   // namespace f4m_142b6f1d0

// @f4 0x142b6f210
namespace f4m_142b6f210 {
// Destroys the global ConcreteFormFactory<TESQuest, 80>: clears the factory slot of form type 80 (0x50), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6f210 {
public:
    virtual ~FormFactoryBase_142b6f210() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESQuest;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6f210 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESQuest (form type 80).
extern ConcreteFormFactory<TESQuest, 80> DAT_143715aa0;

// Destroys the global factory at shutdown.
void FUN_142b6f210()
{
    DAT_143715aa0.ConcreteFormFactory<TESQuest, 80>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6f210

// @f4 0x142b6f5b0
namespace f4m_142b6f5b0 {
// src: PC_PDB_2019 0x1429d7c80: fDefaultActionPoints. One definition, two functions: its dynamic initializer 0x1429d7c80 and its atexit
// destructor 0x142b6f5b0.
SettingT<GameSettingCollection> fDefaultActionPoints("fDefaultActionPoints", 50.0f);
}   // namespace f4m_142b6f5b0

// @f4 0x142b6f5f0
namespace f4m_142b6f5f0 {
// src: PC_PDB_2019 0x1429d7cf0: fDefaultHealth. One definition, two functions: its dynamic initializer 0x1429d7cf0 and its atexit
// destructor 0x142b6f5f0.
SettingT<GameSettingCollection> fDefaultHealth("fDefaultHealth", 50.0f);
}   // namespace f4m_142b6f5f0

// @f4 0x142b6f630
namespace f4m_142b6f630 {
// src: PC_PDB_2019 0x1429d7d60: fDefaultMass. One definition, two functions: its dynamic initializer 0x1429d7d60 and its atexit
// destructor 0x142b6f630.
SettingT<GameSettingCollection> fDefaultMass("fDefaultMass", 1.0f);
}   // namespace f4m_142b6f630

// @f4 0x142b6f670
namespace f4m_142b6f670 {
// src: PC_PDB_2019 0x1429d7dd0: fDefaultStamina. One definition, two functions: its dynamic initializer 0x1429d7dd0 and its atexit
// destructor 0x142b6f670.
SettingT<GameSettingCollection> fDefaultStamina("fDefaultStamina", 50.0f);
}   // namespace f4m_142b6f670

// @f4 0x142b6f6b0
namespace f4m_142b6f6b0 {
// Destroys the global ConcreteFormFactory<TESRace, 17>: clears the factory slot of form type 17 (0x11), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6f6b0 {
public:
    virtual ~FormFactoryBase_142b6f6b0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESRace;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6f6b0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESRace (form type 17).
extern ConcreteFormFactory<TESRace, 17> DAT_143716008;

// Destroys the global factory at shutdown.
void FUN_142b6f6b0()
{
    DAT_143716008.ConcreteFormFactory<TESRace, 17>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6f6b0

// @f4 0x142b6fa30
namespace f4m_142b6fa30 {
// src: PC_PDB_2019 0x1429d84f0: bUseSeparatePlayerAddressTitle. One definition, two functions: its dynamic initializer 0x1429d84f0 and its atexit
// destructor 0x142b6fa30.
SettingT<INISettingCollection> bUseSeparatePlayerAddressTitle("bUseSeparatePlayerAddressTitle:General", false);
}   // namespace f4m_142b6fa30

// @f4 0x142b6fc30
namespace f4m_142b6fc30 {
// src: PC_PDB_2019 0x1429d8770: sTestTopicSetting. One definition, two functions: its dynamic initializer 0x1429d8770 and its atexit
// destructor 0x142b6fc30.
SettingT<GameSettingCollection> sTestTopicSetting("sTestTopicSetting", "");
}   // namespace f4m_142b6fc30

// @f4 0x142b6fc70
namespace f4m_142b6fc70 {
// Destroys the global ConcreteFormFactory<TESTopic, 78>: clears the factory slot of form type 78 (0x4e), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6fc70 {
public:
    virtual ~FormFactoryBase_142b6fc70() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESTopic;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6fc70 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESTopic (form type 78).
extern ConcreteFormFactory<TESTopic, 78> DAT_143717850;

// Destroys the global factory at shutdown.
void FUN_142b6fc70()
{
    DAT_143717850.ConcreteFormFactory<TESTopic, 78>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6fc70

// @f4 0x142b6fe00
namespace f4m_142b6fe00 {
// src: PC_PDB_2019 0x1429d8af0: iSpeechChallengeDifficultyAverage. One definition, two functions: its dynamic initializer 0x1429d8af0 and its atexit
// destructor 0x142b6fe00.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyAverage("iSpeechChallengeDifficultyAverage", 50);
}   // namespace f4m_142b6fe00

// @f4 0x142b6fe40
namespace f4m_142b6fe40 {
// src: PC_PDB_2019 0x1429d8b50: iSpeechChallengeDifficultyEasy. One definition, two functions: its dynamic initializer 0x1429d8b50 and its atexit
// destructor 0x142b6fe40.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyEasy("iSpeechChallengeDifficultyEasy", 25);
}   // namespace f4m_142b6fe40

// @f4 0x142b6fe80
namespace f4m_142b6fe80 {
// src: PC_PDB_2019 0x1429d8bb0: iSpeechChallengeDifficultyHard. One definition, two functions: its dynamic initializer 0x1429d8bb0 and its atexit
// destructor 0x142b6fe80.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyHard("iSpeechChallengeDifficultyHard", 75);
}   // namespace f4m_142b6fe80

// @f4 0x142b6fec0
namespace f4m_142b6fec0 {
// src: PC_PDB_2019 0x1429d8c10: iSpeechChallengeDifficultyVeryEasy. One definition, two functions: its dynamic initializer 0x1429d8c10 and its atexit
// destructor 0x142b6fec0.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyVeryEasy("iSpeechChallengeDifficultyVeryEasy", 0);
}   // namespace f4m_142b6fec0

// @f4 0x142b6ff00
namespace f4m_142b6ff00 {
// src: PC_PDB_2019 0x1429d8c70: iSpeechChallengeDifficultyVeryHard. One definition, two functions: its dynamic initializer 0x1429d8c70 and its atexit
// destructor 0x142b6ff00.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyVeryHard("iSpeechChallengeDifficultyVeryHard", 100);
}   // namespace f4m_142b6ff00

// @f4 0x142b6ff40
namespace f4m_142b6ff40 {
// src: PC_PDB_2019 0x1429d8cd0: sDefaultPlayerAddressDisplayFemale. One definition, two functions: its dynamic initializer 0x1429d8cd0 and its atexit
// destructor 0x142b6ff40.
SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayFemale("sDefaultPlayerAddressDisplayFemale", "Madam");
}   // namespace f4m_142b6ff40

// @f4 0x142b6ff80
namespace f4m_142b6ff80 {
// src: PC_PDB_2019 0x1429d8d30: sDefaultPlayerAddressDisplayMale. One definition, two functions: its dynamic initializer 0x1429d8d30 and its atexit
// destructor 0x142b6ff80.
SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayMale("sDefaultPlayerAddressDisplayMale", "Sir");
}   // namespace f4m_142b6ff80

// @f4 0x142b6ffc0
namespace f4m_142b6ffc0 {
// src: PC_PDB_2019 0x1429d8d90: sDefaultPlayerAddressFileFemale. One definition, two functions: its dynamic initializer 0x1429d8d90 and its atexit
// destructor 0x142b6ffc0.
SettingT<GameSettingCollection> sDefaultPlayerAddressFileFemale("sDefaultPlayerAddressFileFemale", "Madam");
}   // namespace f4m_142b6ffc0
