// src/f4staging/f4blk_1429c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1429ca050
namespace f4m_1429ca050 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e6000[];
void FUN_1400240b0();
void FUN_142b67910();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeappUnEquipSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappUnEquipSound() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e6000);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67910);
}
}   // namespace f4m_1429ca050

// @f4 0x1429ca0b0
namespace f4m_1429ca0b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5be0[];
void FUN_1400240b0();
void FUN_142b67950();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapuAimModelConeDecreaseDelayMs; registers the game setting and its exit handler.
int RegisterSPropModNameWeapuAimModelConeDecreaseDelayMs() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5be0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67950);
}
}   // namespace f4m_1429ca0b0

// @f4 0x1429ca110
namespace f4m_1429ca110 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5d30[];
void FUN_1400240b0();
void FUN_142b67990();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapuAimModelRecoilShotsForRunaway; registers the game setting and its exit handler.
int RegisterSPropModNameWeapuAimModelRecoilShotsForRunaway() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5d30);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67990);
}
}   // namespace f4m_1429ca110

// @f4 0x1429ca170
namespace f4m_1429ca170 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5ac0[];
void FUN_1400240b0();
void FUN_142b679d0();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapuiValue; registers the game setting and its exit handler.
int RegisterSPropModNameWeapuiValue() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5ac0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b679d0);
}
}   // namespace f4m_1429ca170

// @f4 0x1429ca1d0
namespace f4m_1429ca1d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5a00[];
void FUN_1400240b0();
void FUN_142b67a10();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapusAmmoCapacity; registers the game setting and its exit handler.
int RegisterSPropModNameWeapusAmmoCapacity() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5a00);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67a10);
}
}   // namespace f4m_1429ca1d0

// @f4 0x1429ca230
namespace f4m_1429ca230 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5a90[];
void FUN_1400240b0();
void FUN_142b67a50();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapusAttackDamage; registers the game setting and its exit handler.
int RegisterSPropModNameWeapusAttackDamage() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5a90);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67a50);
}
}   // namespace f4m_1429ca230

// @f4 0x1429ca290
namespace f4m_1429ca290 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e59d0[];
void FUN_1400240b0();
void FUN_142b67a90();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapusRank; registers the game setting and its exit handler.
int RegisterSPropModNameWeapusRank() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e59d0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67a90);
}
}   // namespace f4m_1429ca290

// @f4 0x1429ca2f0
namespace f4m_1429ca2f0 {
extern unsigned char DAT_142c817d8[];
extern unsigned char DAT_1436e6318[];
extern void* DAT_1436e6320;
extern void* DAT_1436e6330;
void FUN_140151bd0(unsigned char, void*);
void FUN_142936bcc(void (*)());
void FUN_142b67ad0();

void FUN_1429ca2f0()
{
    FUN_140151bd0(0x2b, &DAT_1436e6320);
    DAT_1436e6320 = DAT_142c817d8;
    DAT_1436e6330 = DAT_1436e6318;
    FUN_142936bcc(FUN_142b67ad0);
}
}   // namespace f4m_1429ca2f0

// @f4 0x1429ca330
namespace f4m_1429ca330 {
extern "C" float DAT_1458e3d80;
extern "C" float DAT_1458e3f00;
extern "C" float DAT_1458e3f04;
extern "C" float DAT_1458e3f08;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ca330()
{
    float v = DAT_1458e3d80;
    DAT_1458e3f00 = v;
    DAT_1458e3f04 = v;
    DAT_1458e3f08 = v;
}
}   // namespace f4m_1429ca330

// @f4 0x1429ca360
namespace f4m_1429ca360 {
extern "C" float DAT_1436e56dc;
extern "C" float DAT_1458e3ef0;
extern "C" float DAT_1458e3ef4;
extern "C" float DAT_1458e3ef8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ca360()
{
    float v = DAT_1436e56dc;
    DAT_1458e3ef0 = v;
    DAT_1458e3ef4 = v;
    DAT_1458e3ef8 = v;
}
}   // namespace f4m_1429ca360

// @f4 0x1429ca390
namespace f4m_1429ca390 {
extern unsigned char DAT_1458e3e20[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b67b10();

void FUN_1429ca390()
{
    void* cur = DAT_1458e3e20;
    int cur2 = 0xc;
    do
    {
        FUN_141b41ca0(cur);
        cur = (uint8_t*)cur + 0x8;
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    FUN_142936bcc(FUN_142b67b10);
}
}   // namespace f4m_1429ca390

// @f4 0x1429ca3d0
namespace f4m_1429ca3d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e7948[];
void FUN_1400240b0();
void FUN_142b67b50();
int FUN_142936bcc(void (*callback)());

// src: string iSoulLevelValueCommon; registers the game setting and its exit handler.
int RegisterISoulLevelValueCommon() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e7948);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67b50);
}
}   // namespace f4m_1429ca3d0

// @f4 0x1429ca430
namespace f4m_1429ca430 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e79a8[];
void FUN_1400240b0();
void FUN_142b67b90();
int FUN_142936bcc(void (*callback)());

// src: string iSoulLevelValueGrand; registers the game setting and its exit handler.
int RegisterISoulLevelValueGrand() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e79a8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67b90);
}
}   // namespace f4m_1429ca430

// @f4 0x1429ca490
namespace f4m_1429ca490 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e7978[];
void FUN_1400240b0();
void FUN_142b67bd0();
int FUN_142936bcc(void (*callback)());

// src: string iSoulLevelValueGreater; registers the game setting and its exit handler.
int RegisterISoulLevelValueGreater() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e7978);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67bd0);
}
}   // namespace f4m_1429ca490

// @f4 0x1429ca4f0
namespace f4m_1429ca4f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e7918[];
void FUN_1400240b0();
void FUN_142b67c10();
int FUN_142936bcc(void (*callback)());

// src: string iSoulLevelValueLesser; registers the game setting and its exit handler.
int RegisterISoulLevelValueLesser() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e7918);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67c10);
}
}   // namespace f4m_1429ca4f0

// @f4 0x1429ca550
namespace f4m_1429ca550 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e78e8[];
void FUN_1400240b0();
void FUN_142b67c50();
int FUN_142936bcc(void (*callback)());

// src: string iSoulLevelValuePetty; registers the game setting and its exit handler.
int RegisterISoulLevelValuePetty() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e78e8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67c50);
}
}   // namespace f4m_1429ca550

// @f4 0x1429ca5b0
namespace f4m_1429ca5b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e7930[];
void FUN_1400240b0();
void FUN_142b67c90();
int FUN_142936bcc(void (*callback)());

// src: string sSoulLevelNameCommon; registers the game setting and its exit handler.
int RegisterSSoulLevelNameCommon() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e7930);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67c90);
}
}   // namespace f4m_1429ca5b0

// @f4 0x1429ca610
namespace f4m_1429ca610 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e7990[];
void FUN_1400240b0();
void FUN_142b67cd0();
int FUN_142936bcc(void (*callback)());

// src: string sSoulLevelNameGrand; registers the game setting and its exit handler.
int RegisterSSoulLevelNameGrand() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e7990);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67cd0);
}
}   // namespace f4m_1429ca610

// @f4 0x1429ca670
namespace f4m_1429ca670 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e7960[];
void FUN_1400240b0();
void FUN_142b67d10();
int FUN_142936bcc(void (*callback)());

// src: string sSoulLevelNameGreater; registers the game setting and its exit handler.
int RegisterSSoulLevelNameGreater() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e7960);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67d10);
}
}   // namespace f4m_1429ca670

// @f4 0x1429ca6d0
namespace f4m_1429ca6d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e7900[];
void FUN_1400240b0();
void FUN_142b67d50();
int FUN_142936bcc(void (*callback)());

// src: string sSoulLevelNameLesser; registers the game setting and its exit handler.
int RegisterSSoulLevelNameLesser() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e7900);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67d50);
}
}   // namespace f4m_1429ca6d0

// @f4 0x1429ca730
namespace f4m_1429ca730 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e78d0[];
void FUN_1400240b0();
void FUN_142b67d90();
int FUN_142936bcc(void (*callback)());

// src: string sSoulLevelNamePetty; registers the game setting and its exit handler.
int RegisterSSoulLevelNamePetty() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e78d0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67d90);
}
}   // namespace f4m_1429ca730

// @f4 0x1429ca790
namespace f4m_1429ca790 {
extern void* DAT_1436e79c0;
extern void* DAT_142c82138[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b67dd0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429ca790()
{
	FUN_140151bd0(0x36, &DAT_1436e79c0);
	DAT_1436e79c0 = DAT_142c82138;
	FUN_142936bcc(FUN_142b67dd0);
}
}   // namespace f4m_1429ca790

// @f4 0x1429ca830
namespace f4m_1429ca830 {
extern unsigned char DAT_1458e3f30[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429ca830()
{
	FUN_1414a5bf0(DAT_1458e3f30, 0);
}
}   // namespace f4m_1429ca830

// @f4 0x1429ca840
namespace f4m_1429ca840 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1436e7a90;   // INISetting "bWarnFinishedCombinationNoCell:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b67e70();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bWarnFinishedCombinationNoCell:General": registers it with the INISettingCollection.
// src: STRING "bWarnFinishedCombinationNoCell:General" (the key of the setting at DAT_1436e7a90)
void InitINISetting_bWarnFinishedCombinationNoCell_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436e7a90);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b67e70);
}
}   // namespace f4m_1429ca840

// @f4 0x1429ca8a0
namespace f4m_1429ca8a0 {
void FUN_142b67ec0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ca8a0()
{
    FUN_142936bcc(FUN_142b67ec0);
}
}   // namespace f4m_1429ca8a0

// @f4 0x1429ca8b0
namespace f4m_1429ca8b0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b67ee0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429ca8b0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b67ee0);
}
}   // namespace f4m_1429ca8b0

// @f4 0x1429ca8e0
namespace f4m_1429ca8e0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_1429ca8e0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_1429ca8e0

// @f4 0x1429ca8f0
namespace f4m_1429ca8f0 {
void FUN_142b67f40();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ca8f0()
{
    FUN_142936bcc(FUN_142b67f40);
}
}   // namespace f4m_1429ca8f0

// @f4 0x1429ca900
namespace f4m_1429ca900 {
void FUN_142b67f50();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ca900()
{
    FUN_142936bcc(FUN_142b67f50);
}
}   // namespace f4m_1429ca900

// @f4 0x1429ca910
namespace f4m_1429ca910 {
void FUN_142b67f60();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ca910()
{
    FUN_142936bcc(FUN_142b67f60);
}
}   // namespace f4m_1429ca910

// @f4 0x1429ca920
namespace f4m_1429ca920 {
void FUN_142b67f70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ca920()
{
    FUN_142936bcc(FUN_142b67f70);
}
}   // namespace f4m_1429ca920

// @f4 0x1429ca930
namespace f4m_1429ca930 {
void FUN_142b67f80();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ca930()
{
    FUN_142936bcc(FUN_142b67f80);
}
}   // namespace f4m_1429ca930

// @f4 0x1429ca940
namespace f4m_1429ca940 {
extern float DAT_1459d6480;
extern float DAT_142c494e8;
extern float DAT_1459d648c;

void FUN_1429ca940()
{
	DAT_1459d648c = DAT_142c494e8 * DAT_1459d6480;
}
}   // namespace f4m_1429ca940

// @f4 0x1429ca960
namespace f4m_1429ca960 {
extern float DAT_1436e8970;
extern float DAT_1459d6480;

void FUN_1429ca960()
{
    DAT_1459d6480 = DAT_1436e8970;
}
}   // namespace f4m_1429ca960

// @f4 0x1429ca980
namespace f4m_1429ca980 {
extern unsigned char DAT_1459d6478[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429ca980()
{
	FUN_1414a5bf0(DAT_1459d6478, 0);
}
}   // namespace f4m_1429ca980

// @f4 0x1429ca990
namespace f4m_1429ca990 {
extern float DAT_142c48d60;
extern float DAT_1436e89a4;
extern float DAT_1459d6494;

// Splits the stored amount by the divisor constant.
void FUN_1429ca990()
{
    DAT_1459d6494 = DAT_142c48d60 / DAT_1436e89a4;
}
}   // namespace f4m_1429ca990

// @f4 0x1429caa20
namespace f4m_1429caa20 {
extern float DAT_1459d648c;
extern float DAT_1459d6490;

void FUN_1429caa20()
{
    DAT_1459d6490 = DAT_1459d648c;
}
}   // namespace f4m_1429caa20

// @f4 0x1429caa40
namespace f4m_1429caa40 {
extern float DAT_1459d6480;
extern float DAT_1459d6484;

void FUN_1429caa40()
{
    DAT_1459d6484 = DAT_1459d6480;
}
}   // namespace f4m_1429caa40

// @f4 0x1429caa60
namespace f4m_1429caa60 {
extern float DAT_1459d6480;
extern float DAT_1459d6488;

void FUN_1429caa60()
{
    DAT_1459d6488 = DAT_1459d6480;
}
}   // namespace f4m_1429caa60

// @f4 0x1429caa80
namespace f4m_1429caa80 {
extern void* DAT_1436e89a8;
extern void* DAT_142c82c18[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b67fd0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429caa80()
{
	FUN_140151bd0(0x6a, &DAT_1436e89a8);
	DAT_1436e89a8 = DAT_142c82c18;
	FUN_142936bcc(FUN_142b67fd0);
}
}   // namespace f4m_1429caa80

// @f4 0x1429caab0
namespace f4m_1429caab0 {
extern "C" float DAT_1459d6494;
extern "C" float DAT_1459d64b0;
extern "C" float DAT_1459d64b4;
extern "C" float DAT_1459d64b8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429caab0()
{
    float v = DAT_1459d6494;
    DAT_1459d64b0 = v;
    DAT_1459d64b4 = v;
    DAT_1459d64b8 = v;
}
}   // namespace f4m_1429caab0

// @f4 0x1429caae0
namespace f4m_1429caae0 {
extern "C" float DAT_1436e89a4;
extern "C" float DAT_1459d64a0;
extern "C" float DAT_1459d64a4;
extern "C" float DAT_1459d64a8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429caae0()
{
    float v = DAT_1436e89a4;
    DAT_1459d64a0 = v;
    DAT_1459d64a4 = v;
    DAT_1459d64a8 = v;
}
}   // namespace f4m_1429caae0

// @f4 0x1429cab10
namespace f4m_1429cab10 {
extern void* DAT_1436e8a78;
extern void* DAT_142c82f48[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b68000();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429cab10()
{
	FUN_140151bd0(0x9d, &DAT_1436e8a78);
	DAT_1436e8a78 = DAT_142c82f48;
	FUN_142936bcc(FUN_142b68000);
}
}   // namespace f4m_1429cab10

// @f4 0x1429cac00
namespace f4m_1429cac00 {
extern unsigned char DAT_1459d64c0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429cac00()
{
	FUN_1414a5bf0(DAT_1459d64c0, 0);
}
}   // namespace f4m_1429cac00

// @f4 0x1429caca0
namespace f4m_1429caca0 {
extern void* DAT_1436e8b80;
extern void* DAT_142c83328[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b68170();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429caca0()
{
	FUN_140151bd0(0x70, &DAT_1436e8b80);
	DAT_1436e8b80 = DAT_142c83328;
	FUN_142936bcc(FUN_142b68170);
}
}   // namespace f4m_1429caca0

// @f4 0x1429cad50
namespace f4m_1429cad50 {
extern unsigned char DAT_1459d64d0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429cad50()
{
	FUN_1414a5bf0(DAT_1459d64d0, 0);
}
}   // namespace f4m_1429cad50

// @f4 0x1429cad60
namespace f4m_1429cad60 {
void FUN_142b68240();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cad60()
{
    FUN_142936bcc(FUN_142b68240);
}
}   // namespace f4m_1429cad60

// @f4 0x1429cad70
namespace f4m_1429cad70 {
extern unsigned char DAT_1438cd038[];
void FUN_142b68250();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429cad70() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b68250);
}
}   // namespace f4m_1429cad70

// @f4 0x1429cada0
namespace f4m_1429cada0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_1429cada0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_1429cada0

// @f4 0x1429cadb0
namespace f4m_1429cadb0 {
void FUN_142b682b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cadb0()
{
    FUN_142936bcc(FUN_142b682b0);
}
}   // namespace f4m_1429cadb0

// @f4 0x1429cadc0
namespace f4m_1429cadc0 {
void FUN_142b682c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cadc0()
{
    FUN_142936bcc(FUN_142b682c0);
}
}   // namespace f4m_1429cadc0

// @f4 0x1429cadd0
namespace f4m_1429cadd0 {
void FUN_142b682d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cadd0()
{
    FUN_142936bcc(FUN_142b682d0);
}
}   // namespace f4m_1429cadd0

// @f4 0x1429cade0
namespace f4m_1429cade0 {
void FUN_142b682e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cade0()
{
    FUN_142936bcc(FUN_142b682e0);
}
}   // namespace f4m_1429cade0

// @f4 0x1429cadf0
namespace f4m_1429cadf0 {
void FUN_142b682f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cadf0()
{
    FUN_142936bcc(FUN_142b682f0);
}
}   // namespace f4m_1429cadf0

// @f4 0x1429cae00
namespace f4m_1429cae00 {
void FUN_142b68300();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cae00()
{
    FUN_142936bcc(FUN_142b68300);
}
}   // namespace f4m_1429cae00

// @f4 0x1429cae10
namespace f4m_1429cae10 {
void FUN_142b68310();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cae10()
{
    FUN_142936bcc(FUN_142b68310);
}
}   // namespace f4m_1429cae10

// @f4 0x1429cae20
namespace f4m_1429cae20 {
void FUN_142b68320();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cae20()
{
    FUN_142936bcc(FUN_142b68320);
}
}   // namespace f4m_1429cae20

// @f4 0x1429cae30
namespace f4m_1429cae30 {
void FUN_142b68330();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cae30()
{
    FUN_142936bcc(FUN_142b68330);
}
}   // namespace f4m_1429cae30

// @f4 0x1429cae40
namespace f4m_1429cae40 {
void FUN_142b68340();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cae40()
{
    FUN_142936bcc(FUN_142b68340);
}
}   // namespace f4m_1429cae40

// @f4 0x1429cae50
namespace f4m_1429cae50 {
extern unsigned char DAT_1459d6500[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b68350();

void FUN_1429cae50()
{
    FUN_1402d1b70(DAT_1459d6500, "BossLocRefTypeList_DO", 0x5e, "LocRefTypes that indicate actor is a boss.");
    FUN_142936bcc(FUN_142b68350);
}
}   // namespace f4m_1429cae50

// @f4 0x1429cae90
namespace f4m_1429cae90 {
extern float DAT_1459d64e8;
extern float DAT_142c494e8;
extern float DAT_1459d64f4;

void FUN_1429cae90()
{
	DAT_1459d64f4 = DAT_142c494e8 * DAT_1459d64e8;
}
}   // namespace f4m_1429cae90

// @f4 0x1429caeb0
namespace f4m_1429caeb0 {
extern float DAT_1436e8c78;
extern float DAT_1459d64e8;

void FUN_1429caeb0()
{
    DAT_1459d64e8 = DAT_1436e8c78;
}
}   // namespace f4m_1429caeb0

// @f4 0x1429caed0
namespace f4m_1429caed0 {
extern unsigned char DAT_1459d64e0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429caed0()
{
	FUN_1414a5bf0(DAT_1459d64e0, 0);
}
}   // namespace f4m_1429caed0

// @f4 0x1429caee0
namespace f4m_1429caee0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_1459d6538[];
void FUN_141b10910(void*);

void FUN_1429caee0()
{
    FUN_141b10910(DAT_1459d6538);
}
}   // namespace f4m_1429caee0

// @f4 0x1429caef0
namespace f4m_1429caef0 {
extern float DAT_1436e8da4;
extern float DAT_1459d64fc;

void FUN_1429caef0()
{
    DAT_1459d64fc = 1.0f / DAT_1436e8da4;
}
}   // namespace f4m_1429caef0

// @f4 0x1429caf10
namespace f4m_1429caf10 {
extern float DAT_1459d64f4;
extern float DAT_1459d64f8;

void FUN_1429caf10()
{
    DAT_1459d64f8 = DAT_1459d64f4;
}
}   // namespace f4m_1429caf10

// @f4 0x1429caf30
namespace f4m_1429caf30 {
extern float DAT_1459d64e8;
extern float DAT_1459d64ec;

void FUN_1429caf30()
{
    DAT_1459d64ec = DAT_1459d64e8;
}
}   // namespace f4m_1429caf30

// @f4 0x1429caf50
namespace f4m_1429caf50 {
extern float DAT_1459d64e8;
extern float DAT_1459d64f0;

void FUN_1429caf50()
{
    DAT_1459d64f0 = DAT_1459d64e8;
}
}   // namespace f4m_1429caf50

// @f4 0x1429caf70
namespace f4m_1429caf70 {
class TESForm_FUN_140151e30;
class BGSLocation;

void FUN_140151bd0(uint8_t formType, void* factory) throw();
void FUN_142b68550();
int FUN_142936bcc(void (*function)());

class __declspec(novtable) FormFactoryBase_FUN_140151bd0
{
public:
    virtual TESForm_FUN_140151e30* Create() = 0;
    FormFactoryBase_FUN_140151bd0(uint8_t formType) throw()
    {
        FUN_140151bd0(formType, this);
    }
};

template <class T, int TypeID, int ClassID, int Flags>
class ConcreteObjectFormFactory : public FormFactoryBase_FUN_140151bd0
{
public:
    ConcreteObjectFormFactory() throw() : FormFactoryBase_FUN_140151bd0(TypeID) {}
    virtual TESForm_FUN_140151e30* Create();
};

extern ConcreteObjectFormFactory<BGSLocation, 107, 71, 7> DAT_1436e8da8;

void FUN_1429caf70()
{
    new (&DAT_1436e8da8) ConcreteObjectFormFactory<BGSLocation, 107, 71, 7>();
    FUN_142936bcc(FUN_142b68550);
}
}   // namespace f4m_1429caf70

// @f4 0x1429cafa0
namespace f4m_1429cafa0 {
extern "C" float DAT_1459d64fc;
extern "C" float DAT_1459d6550;
extern "C" float DAT_1459d6554;
extern "C" float DAT_1459d6558;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429cafa0()
{
    float v = DAT_1459d64fc;
    DAT_1459d6550 = v;
    DAT_1459d6554 = v;
    DAT_1459d6558 = v;
}
}   // namespace f4m_1429cafa0

// @f4 0x1429cafd0
namespace f4m_1429cafd0 {
extern "C" float DAT_1436e8da4;
extern "C" float DAT_1459d6540;
extern "C" float DAT_1459d6544;
extern "C" float DAT_1459d6548;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429cafd0()
{
    float v = DAT_1436e8da4;
    DAT_1459d6540 = v;
    DAT_1459d6544 = v;
    DAT_1459d6548 = v;
}
}   // namespace f4m_1429cafd0
