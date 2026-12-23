// src/f4staging/f4blk_1429c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429c11b0
namespace f4m_1429c11b0 {
extern void* DAT_1436e1680;
extern void* DAT_142c6f6f8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b62970();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c11b0()
{
	FUN_140151bd0(0x35, &DAT_1436e1680);
	DAT_1436e1680 = DAT_142c6f6f8;
	FUN_142936bcc(FUN_142b62970);
}
}   // namespace f4m_1429c11b0

// @f4 0x1429c1260
namespace f4m_1429c1260 {
extern unsigned char DAT_1458e2ed0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b62a40();

void FUN_1429c1260()
{
    FUN_1402d1b70(DAT_1458e2ed0, "CraftedItemDLC03_DO", 4, "Keyword to designate an item that can be crafted in Far Harbor.");
    FUN_142936bcc(FUN_142b62a40);
}
}   // namespace f4m_1429c1260

// @f4 0x1429c12a0
namespace f4m_1429c12a0 {
extern float DAT_1458e2eb8;
extern float DAT_142c494e8;
extern float DAT_1458e2ec4;

void FUN_1429c12a0()
{
	DAT_1458e2ec4 = DAT_142c494e8 * DAT_1458e2eb8;
}
}   // namespace f4m_1429c12a0

// @f4 0x1429c12c0
namespace f4m_1429c12c0 {
extern float DAT_1436e1788;
extern float DAT_1458e2eb8;

void FUN_1429c12c0()
{
    DAT_1458e2eb8 = DAT_1436e1788;
}
}   // namespace f4m_1429c12c0

// @f4 0x1429c12e0
namespace f4m_1429c12e0 {
extern unsigned char DAT_1458e2eb0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c12e0()
{
	FUN_1414a5bf0(DAT_1458e2eb0, 0);
}
}   // namespace f4m_1429c12e0

// @f4 0x1429c12f0
namespace f4m_1429c12f0 {
extern unsigned char DAT_1458e2f08[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b62a50();

void FUN_1429c12f0()
{
    FUN_1402d1b70(DAT_1458e2f08, "NukaColaRecipe_DO", 4, "Keyword designating a recipe for a Nuka Cola flavor");
    FUN_142936bcc(FUN_142b62a50);
}
}   // namespace f4m_1429c12f0

// @f4 0x1429c1330
namespace f4m_1429c1330 {
extern uint8_t DAT_142b62a60;
void* FUN_142936bcc(void*);

void* FUN_1429c1330(void) {
    return FUN_142936bcc(&DAT_142b62a60);
}
}   // namespace f4m_1429c1330

// @f4 0x1429c1340
namespace f4m_1429c1340 {
extern float DAT_1436e17c4;
extern float DAT_1458e2ecc;

float FUN_1429c1340()
{
    DAT_1458e2ecc = 1.0f / DAT_1436e17c4;
    return 1.0f / DAT_1436e17c4;
}
}   // namespace f4m_1429c1340

// @f4 0x1429c1360
namespace f4m_1429c1360 {
extern float DAT_1458e2ec4;
extern float DAT_1458e2ec8;

void FUN_1429c1360()
{
    DAT_1458e2ec8 = DAT_1458e2ec4;
}
}   // namespace f4m_1429c1360

// @f4 0x1429c1380
namespace f4m_1429c1380 {
extern float DAT_1458e2eb8;
extern float DAT_1458e2ebc;

void FUN_1429c1380()
{
    DAT_1458e2ebc = DAT_1458e2eb8;
}
}   // namespace f4m_1429c1380

// @f4 0x1429c13a0
namespace f4m_1429c13a0 {
extern float DAT_1458e2eb8;
extern float DAT_1458e2ec0;

void FUN_1429c13a0()
{
    DAT_1458e2ec0 = DAT_1458e2eb8;
}
}   // namespace f4m_1429c13a0

// @f4 0x1429c13c0
namespace f4m_1429c13c0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e17d8[];
void FUN_1400240b0();
void FUN_142b62a70();
int FUN_142936bcc(void (*callback)());

// src: string iCraftingAptitudeComponentPrimary; registers the game setting and its exit handler.
int RegisterICraftingAptitudeComponentPrimary() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e17d8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b62a70);
}
}   // namespace f4m_1429c13c0

// @f4 0x1429c1420
namespace f4m_1429c1420 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e17f0[];
void FUN_1400240b0();
void FUN_142b62ab0();
int FUN_142936bcc(void (*callback)());

// src: string iCraftingAptitudeComponentSecondary; registers the game setting and its exit handler.
int RegisterICraftingAptitudeComponentSecondary() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e17f0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b62ab0);
}
}   // namespace f4m_1429c1420

// @f4 0x1429c1480
namespace f4m_1429c1480 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e1808[];
void FUN_1400240b0();
void FUN_142b62af0();
int FUN_142936bcc(void (*callback)());

// src: string iCraftingAptitudeComponentTertiary; registers the game setting and its exit handler.
int RegisterICraftingAptitudeComponentTertiary() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e1808);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b62af0);
}
}   // namespace f4m_1429c1480

// @f4 0x1429c14e0
namespace f4m_1429c14e0 {
extern void* DAT_1436e17c8;
extern void* DAT_142c6fbc8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b62b30();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c14e0()
{
	FUN_140151bd0(0x8f, &DAT_1436e17c8);
	DAT_1436e17c8 = DAT_142c6fbc8;
	FUN_142936bcc(FUN_142b62b30);
}
}   // namespace f4m_1429c14e0

// @f4 0x1429c1510
namespace f4m_1429c1510 {
extern "C" float DAT_1458e2ecc;
extern "C" float DAT_1458e2f50;
extern "C" float DAT_1458e2f54;
extern "C" float DAT_1458e2f58;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c1510()
{
    float v = DAT_1458e2ecc;
    DAT_1458e2f50 = v;
    DAT_1458e2f54 = v;
    DAT_1458e2f58 = v;
}
}   // namespace f4m_1429c1510

// @f4 0x1429c1540
namespace f4m_1429c1540 {
extern "C" float DAT_1436e17c4;
extern "C" float DAT_1458e2f40;
extern "C" float DAT_1458e2f44;
extern "C" float DAT_1458e2f48;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c1540()
{
    float v = DAT_1436e17c4;
    DAT_1458e2f40 = v;
    DAT_1458e2f44 = v;
    DAT_1458e2f48 = v;
}
}   // namespace f4m_1429c1540

// @f4 0x1429c1570
namespace f4m_1429c1570 {
extern uint8_t DAT_142b62b60;
void* FUN_142936bcc(void*);

void* FUN_1429c1570(void) {
    return FUN_142936bcc(&DAT_142b62b60);
}
}   // namespace f4m_1429c1570

// @f4 0x1429c1580
namespace f4m_1429c1580 {
extern uint8_t DAT_142b62b70;
void* FUN_142936bcc(void*);

void* FUN_1429c1580(void) {
    return FUN_142936bcc(&DAT_142b62b70);
}
}   // namespace f4m_1429c1580

// @f4 0x1429c1590
namespace f4m_1429c1590 {
extern uint8_t DAT_142b62b80;
void* FUN_142936bcc(void*);

void* FUN_1429c1590(void) {
    return FUN_142936bcc(&DAT_142b62b80);
}
}   // namespace f4m_1429c1590

// @f4 0x1429c15a0
namespace f4m_1429c15a0 {
extern uint8_t DAT_142b62b90;
void* FUN_142936bcc(void*);

void* FUN_1429c15a0(void) {
    return FUN_142936bcc(&DAT_142b62b90);
}
}   // namespace f4m_1429c15a0

// @f4 0x1429c15b0
namespace f4m_1429c15b0 {
extern unsigned char DAT_1458e2f60[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c15b0()
{
	FUN_1414a5bf0(DAT_1458e2f60, 0);
}
}   // namespace f4m_1429c15b0

// @f4 0x1429c15c0
namespace f4m_1429c15c0 {
extern void* DAT_1436e1940;
extern void* DAT_142c700a8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b62ba0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c15c0()
{
	FUN_140151bd0(0x5b, &DAT_1436e1940);
	DAT_1436e1940 = DAT_142c700a8;
	FUN_142936bcc(FUN_142b62ba0);
}
}   // namespace f4m_1429c15c0

// @f4 0x1429c1620
namespace f4m_1429c1620 {
extern unsigned char DAT_1458e2f68[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c1620()
{
	FUN_1414a5bf0(DAT_1458e2f68, 0);
}
}   // namespace f4m_1429c1620

// @f4 0x1429c1630
namespace f4m_1429c1630 {
extern void* DAT_1436e1a10;
extern void* DAT_142c70618[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b62c00();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c1630()
{
	FUN_140151bd0(0x5a, &DAT_1436e1a10);
	DAT_1436e1a10 = DAT_142c70618;
	FUN_142936bcc(FUN_142b62c00);
}
}   // namespace f4m_1429c1630

// @f4 0x1429c1690
namespace f4m_1429c1690 {
extern unsigned char DAT_1458e2f70[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c1690()
{
	FUN_1414a5bf0(DAT_1458e2f70, 0);
}
}   // namespace f4m_1429c1690

// @f4 0x1429c1780
namespace f4m_1429c1780 {
extern void* DAT_1436e1ab8;
extern void* DAT_142c70b38[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b62ce0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c1780()
{
	FUN_140151bd0(0x34, &DAT_1436e1ab8);
	DAT_1436e1ab8 = DAT_142c70b38;
	FUN_142936bcc(FUN_142b62ce0);
}
}   // namespace f4m_1429c1780

// @f4 0x1429c17b0
namespace f4m_1429c17b0 {
extern void* DAT_1436e1bb0;
extern void* DAT_142c70e88[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b62d10();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c17b0()
{
	FUN_140151bd0(0x9b, &DAT_1436e1bb0);
	DAT_1436e1bb0 = DAT_142c70e88;
	FUN_142936bcc(FUN_142b62d10);
}
}   // namespace f4m_1429c17b0

// @f4 0x1429c17f0
namespace f4m_1429c17f0 {
extern unsigned char DAT_1458e2fb0[];
void FUN_140151e10(void*, unsigned char, void (*)());
void FUN_1402f11c0();

void FUN_1429c17f0()
{
    FUN_140151e10(DAT_1458e2fb0, 0x26, FUN_1402f11c0);
}
}   // namespace f4m_1429c17f0

// @f4 0x1429c1810
namespace f4m_1429c1810 {
extern unsigned char DAT_1458e2f78[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b62d50();

void FUN_1429c1810()
{
    FUN_1402d1b70(DAT_1458e2f78, "ExplodableCar_DO", 4, "Keyword indicating explodable cars.");
    FUN_142936bcc(FUN_142b62d50);
}
}   // namespace f4m_1429c1810

// @f4 0x1429c1850
namespace f4m_1429c1850 {
extern void* DAT_1436e1e08;
extern void* DAT_142c714a8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b62d60();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c1850()
{
	FUN_140151bd0(0x26, &DAT_1436e1e08);
	DAT_1436e1e08 = DAT_142c714a8;
	FUN_142936bcc(FUN_142b62d60);
}
}   // namespace f4m_1429c1850

// @f4 0x1429c18b0
namespace f4m_1429c18b0 {
extern uint8_t DAT_142b62dc0;
void* FUN_142936bcc(void*);

void* FUN_1429c18b0(void) {
    return FUN_142936bcc(&DAT_142b62dc0);
}
}   // namespace f4m_1429c18b0

// @f4 0x1429c18c0
namespace f4m_1429c18c0 {
extern uint8_t DAT_142b62dd0;
void* FUN_142936bcc(void*);

void* FUN_1429c18c0(void) {
    return FUN_142936bcc(&DAT_142b62dd0);
}
}   // namespace f4m_1429c18c0

// @f4 0x1429c18d0
namespace f4m_1429c18d0 {
extern unsigned char DAT_1458e2fb8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c18d0()
{
	FUN_1414a5bf0(DAT_1458e2fb8, 0);
}
}   // namespace f4m_1429c18d0

// @f4 0x1429c18e0
namespace f4m_1429c18e0 {
class BSFixedString;

extern BSFixedString DAT_1458e3068;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b62de0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429c18e0()
{
    FUN_141b41d40(&DAT_1458e3068, "_1st");
    FUN_142936bcc(FUN_142b62de0);
}
}   // namespace f4m_1429c18e0

// @f4 0x1429c1910
namespace f4m_1429c1910 {
extern unsigned char DAT_1458e3070[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b62df0();

void FUN_1429c1910()
{
    FUN_141b41d40(DAT_1458e3070, "_1");
    FUN_142936bcc(FUN_142b62df0);
}
}   // namespace f4m_1429c1910

// @f4 0x1429c1940
namespace f4m_1429c1940 {
extern char DAT_1458e2fc0;
extern char DAT_142c71850;
extern char DAT_142b62e00;

void FUN_1402d1b70(void* owner, const char* name, unsigned char flag, void* handler);
void FUN_142936bcc(void* object);

void FUN_1429c1940(void)
{
    FUN_1402d1b70(&DAT_1458e2fc0, "InspectMenu_NullMod_DO", 4, &DAT_142c71850);
    return FUN_142936bcc(&DAT_142b62e00);
}
}   // namespace f4m_1429c1940

// @f4 0x1429c1980
namespace f4m_1429c1980 {
extern unsigned char DAT_1458e3030[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b62e10();

void FUN_1429c1980()
{
    FUN_1402d1b70(DAT_1458e3030, "ModCreationSkillGlobalList_DO", 0x5e, "This form list should contain the same number of items as ModCreationSkillKeywordList_DO. If a mod/object has the keyword in the other list, the matching global in this list is added to the created mod rank.");
    FUN_142936bcc(FUN_142b62e10);
}
}   // namespace f4m_1429c1980

// @f4 0x1429c19c0
namespace f4m_1429c19c0 {
extern unsigned char DAT_1458e2ff8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b62e20();

void FUN_1429c19c0()
{
    FUN_1402d1b70(DAT_1458e2ff8, "ModCreationSkillKeywordList_DO", 0x5e, "This form list should contain the same number of items as ModCreationSkillGlobalList_DO. If a mod/object has the keyword in the list, the matching global in the other list is added to the created mod rank.");
    FUN_142936bcc(FUN_142b62e20);
}
}   // namespace f4m_1429c19c0

// @f4 0x1429c1a00
namespace f4m_1429c1a00 {
extern unsigned char DAT_1458e3078[];
void FUN_140151e10(void*, unsigned char, void (*)());
void FUN_1402f1720();

void FUN_1429c1a00()
{
    FUN_140151e10(DAT_1458e3078, 0x90, FUN_1402f1720);
}
}   // namespace f4m_1429c1a00

// @f4 0x1429c1a20
namespace f4m_1429c1a20 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e2170[];
void FUN_1400240b0();
void FUN_142b62e30();
int FUN_142936bcc(void (*callback)());

// src: string iDefaultObjectModKeywordChance; registers the game setting and its exit handler.
int RegisterIDefaultObjectModKeywordChance() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e2170);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b62e30);
}
}   // namespace f4m_1429c1a20

// @f4 0x1429c1a80
namespace f4m_1429c1a80 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e1fc0[];
void FUN_1400240b0();
void FUN_142b62e70();
int FUN_142936bcc(void (*callback)());

// src: string iLootJoyEpicTiersAllowedBelow; registers the game setting and its exit handler.
int RegisterILootJoyEpicTiersAllowedBelow() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e1fc0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b62e70);
}
}   // namespace f4m_1429c1a80

// @f4 0x1429c1ae0
namespace f4m_1429c1ae0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e1f78[];
void FUN_1400240b0();
void FUN_142b62eb0();
int FUN_142936bcc(void (*callback)());

// src: string iLootJoyLevelsPerTier; registers the game setting and its exit handler.
int RegisterILootJoyLevelsPerTier() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e1f78);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b62eb0);
}
}   // namespace f4m_1429c1ae0

// @f4 0x1429c1b40
namespace f4m_1429c1b40 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e1f90[];
void FUN_1400240b0();
void FUN_142b62ef0();
int FUN_142936bcc(void (*callback)());

// src: string iLootJoyLvlsPerTierScaledOffset; registers the game setting and its exit handler.
int RegisterILootJoyLvlsPerTierScaledOffset() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e1f90);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b62ef0);
}
}   // namespace f4m_1429c1b40

// @f4 0x1429c1ba0
namespace f4m_1429c1ba0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e1fd8[];
void FUN_1400240b0();
void FUN_142b62f30();
int FUN_142936bcc(void (*callback)());

// src: string iLootJoyMaxRankDefault; registers the game setting and its exit handler.
int RegisterILootJoyMaxRankDefault() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e1fd8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b62f30);
}
}   // namespace f4m_1429c1ba0

// @f4 0x1429c1c00
namespace f4m_1429c1c00 {
struct GameSetting;
struct GameSettingCollection
{
    virtual void Destroy();
    virtual void Add(GameSetting* setting);
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern GameSetting DAT_1436e1fa8;
extern GameSettingCollection* DAT_1458e1030;
void FUN_1400240b0();
void FUN_142b62f70();
int FUN_142936bcc(void (*cleanup)());

int FUN_1429c1c00()
{
    int32_t* context = &DAT_146a8c9c0;
    const int32_t previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(&DAT_1436e1fa8);
    *context = previous;
    return FUN_142936bcc(FUN_142b62f70);
}
}   // namespace f4m_1429c1c00

// @f4 0x1429c1c60
namespace f4m_1429c1c60 {
extern void* DAT_1436e2188;
extern void* DAT_142c71cf8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b62fb0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c1c60()
{
	FUN_140151bd0(0x90, &DAT_1436e2188);
	DAT_1436e2188 = DAT_142c71cf8;
	FUN_142936bcc(FUN_142b62fb0);
}
}   // namespace f4m_1429c1c60

// @f4 0x1429c1c90
namespace f4m_1429c1c90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e1ff0[];
void FUN_1400240b0();
void FUN_142b62fe0();
int FUN_142936bcc(void (*callback)());

// src: string sRankSuffix00; registers the game setting and its exit handler.
int RegisterSRankSuffix00() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e1ff0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b62fe0);
}
}   // namespace f4m_1429c1c90

// @f4 0x1429c1cf0
namespace f4m_1429c1cf0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e2008[];
void FUN_1400240b0();
void FUN_142b63020();
int FUN_142936bcc(void (*callback)());

// src: string sRankSuffix01; registers the game setting and its exit handler.
int RegisterSRankSuffix01() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e2008);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b63020);
}
}   // namespace f4m_1429c1cf0

// @f4 0x1429c1d50
namespace f4m_1429c1d50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e2020[];
void FUN_1400240b0();
void FUN_142b63060();
int FUN_142936bcc(void (*callback)());

// src: string sRankSuffix02; registers the game setting and its exit handler.
int RegisterSRankSuffix02() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e2020);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b63060);
}
}   // namespace f4m_1429c1d50

// @f4 0x1429c1db0
namespace f4m_1429c1db0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e2038[];
void FUN_1400240b0();
void FUN_142b630a0();
int FUN_142936bcc(void (*callback)());

// src: string sRankSuffix03; registers the game setting and its exit handler.
int RegisterSRankSuffix03() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e2038);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b630a0);
}
}   // namespace f4m_1429c1db0

// @f4 0x1429c1e10
namespace f4m_1429c1e10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e2050[];
void FUN_1400240b0();
void FUN_142b630e0();
int FUN_142936bcc(void (*callback)());

// src: string sRankSuffix04; registers the game setting and its exit handler.
int RegisterSRankSuffix04() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e2050);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b630e0);
}
}   // namespace f4m_1429c1e10

// @f4 0x1429c1e70
namespace f4m_1429c1e70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e2068[];
void FUN_1400240b0();
void FUN_142b63120();
int FUN_142936bcc(void (*callback)());

// src: string sRankSuffix05; registers the game setting and its exit handler.
int RegisterSRankSuffix05() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e2068);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b63120);
}
}   // namespace f4m_1429c1e70

// @f4 0x1429c1ed0
namespace f4m_1429c1ed0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e2080[];
void FUN_1400240b0();
void FUN_142b63160();
int FUN_142936bcc(void (*callback)());

// src: string sRankSuffix06; registers the game setting and its exit handler.
int RegisterSRankSuffix06() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e2080);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b63160);
}
}   // namespace f4m_1429c1ed0

// @f4 0x1429c1f30
namespace f4m_1429c1f30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e2098[];
void FUN_1400240b0();
void FUN_142b631a0();
int FUN_142936bcc(void (*callback)());

// src: string sRankSuffix07; registers the game setting and its exit handler.
int RegisterSRankSuffix07() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e2098);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b631a0);
}
}   // namespace f4m_1429c1f30

// @f4 0x1429c1f90
namespace f4m_1429c1f90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e20b0[];
void FUN_1400240b0();
void FUN_142b631e0();
int FUN_142936bcc(void (*callback)());

// src: string sRankSuffix08; registers the game setting and its exit handler.
int RegisterSRankSuffix08() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e20b0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b631e0);
}
}   // namespace f4m_1429c1f90

// @f4 0x1429c1ff0
namespace f4m_1429c1ff0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e20c8[];
void FUN_1400240b0();
void FUN_142b63220();
int FUN_142936bcc(void (*callback)());

// src: string sRankSuffix09; registers the game setting and its exit handler.
int RegisterSRankSuffix09() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e20c8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b63220);
}
}   // namespace f4m_1429c1ff0
