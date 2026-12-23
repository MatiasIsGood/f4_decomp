// src/f4staging/f4blk_142a50000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142a51030
namespace f4m_142a51030 {
// src: PC_PDB_2019 0x142a51030: sWNPCConfirmNewHome. One definition, two functions: its dynamic initializer 0x142a51030 and its atexit
// destructor 0x142bb5b30.
SettingT<GameSettingCollection> sWNPCConfirmNewHome("sWorkshopNPCConfirmNewHome", "Set %s as new home?");
}   // namespace f4m_142a51030

// @f4 0x142a51090
namespace f4m_142a51090 {
// src: PC_PDB_2019 0x142a51090: sWNPCSendTo. One definition, two functions: its dynamic initializer 0x142a51090 and its atexit
// destructor 0x142bb5b70.
SettingT<GameSettingCollection> sWNPCSendTo("sWNPCSendTo", "SEND %s TO");
}   // namespace f4m_142a51090

// @f4 0x142a510f0
namespace f4m_142a510f0 {
// src: PC_PDB_2019 0x142a510f0: sWaitHere. One definition, two functions: its dynamic initializer 0x142a510f0 and its atexit
// destructor 0x142bb5bb0.
SettingT<GameSettingCollection> sWaitHere("sWaitHere", "Wait Here");
}   // namespace f4m_142a510f0

// @f4 0x142a51150
namespace f4m_142a51150 {
// src: PC_PDB_2019 0x142a51150: sWeaponBreak. One definition, two functions: its dynamic initializer 0x142a51150 and its atexit
// destructor 0x142bb5bf0.
SettingT<GameSettingCollection> sWeaponBreak("sWeaponBreak", "Your weapon has broken.");
}   // namespace f4m_142a51150

// @f4 0x142a511b0
namespace f4m_142a511b0 {
// src: PC_PDB_2019 0x142a511b0: sWeaponEnchantments. One definition, two functions: its dynamic initializer 0x142a511b0 and its atexit
// destructor 0x142bb5c30.
SettingT<GameSettingCollection> sWeaponEnchantments("sWeaponEnchantments", "WEAPON ENCHANTMENTS");
}   // namespace f4m_142a511b0

// @f4 0x142a51210
namespace f4m_142a51210 {
// src: PC_PDB_2019 0x142a51210: sWeaponSmithing. One definition, two functions: its dynamic initializer 0x142a51210 and its atexit
// destructor 0x142bb5c70.
SettingT<GameSettingCollection> sWeaponSmithing("sWeaponSmithing", "Weapon Smithing");
}   // namespace f4m_142a51210

// @f4 0x142a51270
namespace f4m_142a51270 {
// src: PC_PDB_2019 0x142a51270: sWeapons. One definition, two functions: its dynamic initializer 0x142a51270 and its atexit
// destructor 0x142bb5cb0.
SettingT<GameSettingCollection> sWeapons("sWeapons", "WEAPONS");
}   // namespace f4m_142a51270

// @f4 0x142a512d0
namespace f4m_142a512d0 {
// src: PC_PDB_2019 0x142a512d0: sWeight. One definition, two functions: its dynamic initializer 0x142a512d0 and its atexit
// destructor 0x142bb5cf0.
SettingT<GameSettingCollection> sWeight("sWeight", "Weight");
}   // namespace f4m_142a512d0

// @f4 0x142a51330
namespace f4m_142a51330 {
// src: PC_PDB_2019 0x142a51330: sWitnessKilled. One definition, two functions: its dynamic initializer 0x142a51330 and its atexit
// destructor 0x142bb5d30.
SettingT<GameSettingCollection> sWitnessKilled("sWitnessKilled", "Last witness killed.");
}   // namespace f4m_142a51330

// @f4 0x142a51390
namespace f4m_142a51390 {
// src: PC_PDB_2019 0x142a51390: sWood. One definition, two functions: its dynamic initializer 0x142a51390 and its atexit
// destructor 0x142bb5d70.
SettingT<GameSettingCollection> sWood("sWood", "WOOD");
}   // namespace f4m_142a51390

// @f4 0x142a513f0
namespace f4m_142a513f0 {
// src: PC_PDB_2019 0x142a513f0: sWorkshopAutExitCanceledMessage. One definition, two functions: its dynamic initializer 0x142a513f0 and its atexit
// destructor 0x142bb5db0.
SettingT<GameSettingCollection> sWorkshopAutExitCanceledMessage("sWorkshopAutExitCanceledMessage", "Workshop auto exit canceled.");
}   // namespace f4m_142a513f0

// @f4 0x142a51450
namespace f4m_142a51450 {
// src: PC_PDB_2019 0x142a51450: sWorkshopCanBuildNoMore. One definition, two functions: its dynamic initializer 0x142a51450 and its atexit
// destructor 0x142bb5df0.
SettingT<GameSettingCollection> sWorkshopCanBuildNoMore("sWorkshopCanBuildNoMore", "Nothing more can be built.");
}   // namespace f4m_142a51450

// @f4 0x142a514b0
namespace f4m_142a514b0 {
// src: PC_PDB_2019 0x142a514b0: sWorkshopLeaveWorkshopModeMessage. One definition, two functions: its dynamic initializer 0x142a514b0 and its atexit
// destructor 0x142bb5e30.
SettingT<GameSettingCollection> sWorkshopLeaveWorkshopModeMessage("sWorkshopLeaveWorkshopModeMessage", "Leaving Workshop mode.");
}   // namespace f4m_142a514b0

// @f4 0x142a51510
namespace f4m_142a51510 {
// src: PC_PDB_2019 0x142a51510: sWorkshopMenuPromptText. One definition, two functions: its dynamic initializer 0x142a51510 and its atexit
// destructor 0x142bb5e70.
SettingT<GameSettingCollection> sWorkshopMenuPromptText("sWorkshopMenuPromptText", "Hold [TogglePOV] to open Workshop menu.");
}   // namespace f4m_142a51510

// @f4 0x142a51570
namespace f4m_142a51570 {
// src: PC_PDB_2019 0x142a51570: sWorkshopNPCCaravanFail. One definition, two functions: its dynamic initializer 0x142a51570 and its atexit
// destructor 0x142bb5eb0.
SettingT<GameSettingCollection> sWorkshopNPCCaravanFail("sWorkshopNPCCaravanFail", "This person cannot be assigned to a caravan.");
}   // namespace f4m_142a51570

// @f4 0x142a515d0
namespace f4m_142a515d0 {
// src: PC_PDB_2019 0x142a515d0: sWorkshopNPCCommandFail. One definition, two functions: its dynamic initializer 0x142a515d0 and its atexit
// destructor 0x142bb5ef0.
SettingT<GameSettingCollection> sWorkshopNPCCommandFail("sWorkshopNPCCommandFail", "This person cannot be commanded by you.");
}   // namespace f4m_142a515d0

// @f4 0x142a51630
namespace f4m_142a51630 {
// src: PC_PDB_2019 0x142a51630: sWorkshopNPCMoveFail. One definition, two functions: its dynamic initializer 0x142a51630 and its atexit
// destructor 0x142bb5f30.
SettingT<GameSettingCollection> sWorkshopNPCMoveFail("sWorkshopNPCMoveFail", "This person cannot be moved from this settlement.");
}   // namespace f4m_142a51630

// @f4 0x142a51690
namespace f4m_142a51690 {
// src: PC_PDB_2019 0x142a51690: sWorkshopNotEnoughCopper. One definition, two functions: its dynamic initializer 0x142a51690 and its atexit
// destructor 0x142bb5f70.
SettingT<GameSettingCollection> sWorkshopNotEnoughCopper("sWorkshopNotEnoughCopper", "You lack the required copper to string wire.");
}   // namespace f4m_142a51690

// @f4 0x142a516f0
namespace f4m_142a516f0 {
// src: PC_PDB_2019 0x142a516f0: sWorkshopOutsideBuildableAreaMessage. One definition, two functions: its dynamic initializer 0x142a516f0 and its atexit
// destructor 0x142bb5fb0.
SettingT<GameSettingCollection> sWorkshopOutsideBuildableAreaMessage("sWorkshopOutsideBuildableAreaMessage", "Outside buildable area. Workshop Auto exit in %.0fs.");
}   // namespace f4m_142a516f0

// @f4 0x142a51750
namespace f4m_142a51750 {
// src: PC_PDB_2019 0x142a51750: sWorkshopThousandsAbbreviation. One definition, two functions: its dynamic initializer 0x142a51750 and its atexit
// destructor 0x142bb5ff0.
SettingT<GameSettingCollection> sWorkshopThousandsAbbreviation("sWorkshopThousandsAbbreviation", "K");
}   // namespace f4m_142a51750

// @f4 0x142a517b0
namespace f4m_142a517b0 {
// src: PC_PDB_2019 0x142a517b0: sYes. One definition, two functions: its dynamic initializer 0x142a517b0 and its atexit
// destructor 0x142bb6030.
SettingT<GameSettingCollection> sYes("sYes", "Yes");
}   // namespace f4m_142a517b0

// @f4 0x142a51810
namespace f4m_142a51810 {
// src: PC_PDB_2019 0x142a51810: sYesRestart. One definition, two functions: its dynamic initializer 0x142a51810 and its atexit
// destructor 0x142bb6070.
SettingT<GameSettingCollection> sYesRestart("sYesRestart", "Yes, restart the game.");
}   // namespace f4m_142a51810

// @f4 0x142a51870
namespace f4m_142a51870 {
// src: PC_PDB_2019 0x142a51870: sYour. One definition, two functions: its dynamic initializer 0x142a51870 and its atexit
// destructor 0x142bb60b0.
SettingT<GameSettingCollection> sYour("sYour", "Your");
}   // namespace f4m_142a51870

// @f4 0x142a518d0
namespace f4m_142a518d0 {
// src: PC_PDB_2019 0x142a518d0: uPerkVaultBoyCooldownTimeMS. One definition, two functions: its dynamic initializer 0x142a518d0 and its atexit
// destructor 0x142bb60f0.
SettingT<GameSettingCollection> uPerkVaultBoyCooldownTimeMS("uPerkVaultBoyCooldownTimeMS:Interface", 1000u);
}   // namespace f4m_142a518d0

// @f4 0x142a51930
namespace f4m_142a51930 {
// src: PC_PDB_2019 0x142a51930: uSPECIALPoints. One definition, two functions: its dynamic initializer 0x142a51930 and its atexit
// destructor 0x142bb6130.
SettingT<GameSettingCollection> uSPECIALPoints("uSPECIALPoints", 35u);
}   // namespace f4m_142a51930

// @f4 0x142a519b0
namespace f4m_142a519b0 {
// A pooled, case-insensitive string handle.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    const char* data;
};

class BShkNonTransformController;
class BGShkPhonemeController;

// Creates objects of one interface.  src: RTTI
template <class Interface>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};

// Creates a Derived as its Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
};

// The registry of creators by name.  src: RTTI
template <class Key, class Interface, int32_t Size>
class BSTCreateFactoryManager;

// The name map inside the creator registry.
struct CreatorMap;

struct CreatorRegistry {
    void* vtable;
    CreatorMap* map;
};

CreatorRegistry* FUN_140667840();
void FUN_140667bb0(void* map, const BSFixedString& name, void* const& creator);

// A creator that registers itself under its name when constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(const BSFixedString& name) {
        void* creator = this;
        FUN_140667bb0(reinterpret_cast<char*>(FUN_140667840()) + 8, name, creator);
    }
};

// The registered creator of one class.  src: RTTI
template <class Object, class Manager>
class AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Object, BShkNonTransformController>, Manager> {
public:
    AutoRegisterCreator(const BSFixedString& name)
        : AutoRegisterFactory<BSTDerivedCreator<Object, BShkNonTransformController>, Manager>(name) {}
};

typedef AutoRegisterCreator<BGShkPhonemeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32> >
    PhonemeControllerCreator;

extern char DAT_1459de448[8];

// Constructs the creator in its static storage.
inline void ConstructCreator(void* storage, const BSFixedString& name) {
    new (storage) PhonemeControllerCreator(name);
}

void FUN_142bb61a0();
void FUN_142936bcc(void (*function)());

// Registers the "hkPhoneme" controller creator at start-up and its destructor for exit.
void FUN_142a519b0() {
    ConstructCreator(DAT_1459de448, BSFixedString("hkPhoneme"));
    FUN_142936bcc(FUN_142bb61a0);
}
}   // namespace f4m_142a519b0

// @f4 0x142a51b80
namespace f4m_142a51b80 {
// src: PC_PDB_2019 0x142a51b80: bBlendPCapEmotions. One definition, two functions: its dynamic initializer 0x142a51b80 and its atexit
// destructor 0x142bb6290.
SettingT<INISettingCollection> bBlendPCapEmotions("bBlendPCapEmotions:Dialogue", false);
}   // namespace f4m_142a51b80
