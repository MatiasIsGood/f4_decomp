// src/f4staging/f4blk_142a80000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a8e3d0
namespace f4m_142a8e3d0 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_140bffcc0();

uint64_t FUN_142a8e3d0()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "WorkshopMenu", (void*)&FUN_140bffcc0, 0);
}
}   // namespace f4m_142a8e3d0

// @f4 0x142a8e470
namespace f4m_142a8e470 {
void FUN_142936bcc(void (*)());
void FUN_142bd2270();

void FUN_142a8e470()
{
    FUN_142936bcc(FUN_142bd2270);
}
}   // namespace f4m_142a8e470

// @f4 0x142a8e480
namespace f4m_142a8e480 {
class BSFixedString;

extern BSFixedString DAT_145a69160;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd22d0();

// src: The initializer's string literal supplies the name.
void InitializeItemScrappedFixedString()
{
    FUN_141b41d40(&DAT_145a69160, "ItemScrapped");
    FUN_142936bcc(FUN_142bd22d0);
}
}   // namespace f4m_142a8e480

// @f4 0x142a8e4b0
namespace f4m_142a8e4b0 {
class BSFixedString;

extern BSFixedString DAT_145a69170;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd22e0();

// src: The initializer's string literal supplies the name.
void InitializePlacementStatusChangedFixedString()
{
    FUN_141b41d40(&DAT_145a69170, "PlacementStatusChanged");
    FUN_142936bcc(FUN_142bd22e0);
}
}   // namespace f4m_142a8e4b0

// @f4 0x142a8e4e0
namespace f4m_142a8e4e0 {
struct BSFixedString;
extern BSFixedString DAT_145a69158;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bd22f0();
int FUN_142936bcc(void (*function)());

// Builds the global "Update Buttons" string and schedules its release.  src: STRING "Update Buttons"
int FUN_142a8e4e0()
{
    FUN_141b41d40(&DAT_145a69158, "Update Buttons");
    return FUN_142936bcc(FUN_142bd22f0);
}
}   // namespace f4m_142a8e4e0

// @f4 0x142a8e510
namespace f4m_142a8e510 {
class BSFixedString;

extern BSFixedString DAT_145a69168;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2300();

// src: The initializer's string literal supplies the name.
void InitializeWorkshopMenu3DFixedString()
{
    FUN_141b41d40(&DAT_145a69168, "WorkshopMenu3D");
    FUN_142936bcc(FUN_142bd2300);
}
}   // namespace f4m_142a8e510

// @f4 0x142a8e540
namespace f4m_142a8e540 {
extern float DAT_145a6914c;
extern float DAT_145a69190;
extern float DAT_145a69194;
extern float DAT_145a69198;

// Fills three global settings from one at startup.
void FUN_142a8e540()
{
    DAT_145a69190 = DAT_145a6914c;
    DAT_145a69194 = DAT_145a6914c;
    DAT_145a69198 = DAT_145a6914c;
}
}   // namespace f4m_142a8e540

// @f4 0x142a8e570
namespace f4m_142a8e570 {
extern float DAT_143783578;
extern float DAT_145a69180;
extern float DAT_145a69184;
extern float DAT_145a69188;

// Fills three global settings from one at startup.
void FUN_142a8e570()
{
    DAT_145a69180 = DAT_143783578;
    DAT_145a69184 = DAT_143783578;
    DAT_145a69188 = DAT_143783578;
}
}   // namespace f4m_142a8e570

// @f4 0x142a8e5a0
namespace f4m_142a8e5a0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd2310();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a8e5a0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd2310);
}
}   // namespace f4m_142a8e5a0

// @f4 0x142a8e5d0
namespace f4m_142a8e5d0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a8e5d0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a8e5d0

// @f4 0x142a8e5e0
namespace f4m_142a8e5e0 {
struct Matrix34_142a8e5e0
{
    float entry[3][4];
};

extern Matrix34_142a8e5e0 DAT_1458d0810;

// Sets DAT_1458d0810 to the identity rotation.
void FUN_142a8e5e0()
{
    for (int row = 0; row < 3; ++row)
        for (int column = 0; column < 4; ++column)
            DAT_1458d0810.entry[row][column] = 0.0f;
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142a8e5e0

// @f4 0x142a8e630
namespace f4m_142a8e630 {
void FUN_142936bcc(void (*)());
void FUN_142bd2370();

void FUN_142a8e630()
{
    FUN_142936bcc(FUN_142bd2370);
}
}   // namespace f4m_142a8e630

// @f4 0x142a8e640
namespace f4m_142a8e640 {
void FUN_142936bcc(void (*)());
void FUN_142bd2380();

void FUN_142a8e640()
{
    FUN_142936bcc(FUN_142bd2380);
}
}   // namespace f4m_142a8e640

// @f4 0x142a8e650
namespace f4m_142a8e650 {
void FUN_142936bcc(void (*)());
void FUN_142bd2390();

void FUN_142a8e650()
{
    FUN_142936bcc(FUN_142bd2390);
}
}   // namespace f4m_142a8e650

// @f4 0x142a8e660
namespace f4m_142a8e660 {
void FUN_142936bcc(void (*)());
void FUN_142bd23a0();

void FUN_142a8e660()
{
    FUN_142936bcc(FUN_142bd23a0);
}
}   // namespace f4m_142a8e660

// @f4 0x142a8e670
namespace f4m_142a8e670 {
void FUN_142936bcc(void (*)());
void FUN_142bd23b0();

void FUN_142a8e670()
{
    FUN_142936bcc(FUN_142bd23b0);
}
}   // namespace f4m_142a8e670

// @f4 0x142a8e680
namespace f4m_142a8e680 {
extern float DAT_145a69210;
extern float DAT_145a6921c;

// Derives one global setting from another at startup.
void FUN_142a8e680()
{
    DAT_145a6921c = DAT_145a69210 * 15.0f;
}
}   // namespace f4m_142a8e680

// @f4 0x142a8e6a0
namespace f4m_142a8e6a0 {
extern float DAT_143783a18;
extern float DAT_145a69210;

void FUN_142a8e6a0()
{
    DAT_145a69210 = DAT_143783a18;
}
}   // namespace f4m_142a8e6a0

// @f4 0x142a8e6c0
namespace f4m_142a8e6c0 {
extern unsigned char DAT_145a69208[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a8e6c0()
{
	FUN_1414a5bf0(DAT_145a69208, 0);
}
}   // namespace f4m_142a8e6c0

// @f4 0x142a8e6d0
namespace f4m_142a8e6d0 {
extern float DAT_143783a4c;
extern float DAT_145a69224;

// Derives one global setting from another at startup.
void FUN_142a8e6d0()
{
    DAT_145a69224 = 1.0f / DAT_143783a4c;
}
}   // namespace f4m_142a8e6d0

// @f4 0x142a8e6f0
namespace f4m_142a8e6f0 {
extern float DAT_145a6921c;
extern float DAT_145a69220;

void FUN_142a8e6f0()
{
    DAT_145a69220 = DAT_145a6921c;
}
}   // namespace f4m_142a8e6f0

// @f4 0x142a8e710
namespace f4m_142a8e710 {
extern float DAT_145a69210;
extern float DAT_145a69214;

void FUN_142a8e710()
{
    DAT_145a69214 = DAT_145a69210;
}
}   // namespace f4m_142a8e710

// @f4 0x142a8e730
namespace f4m_142a8e730 {
extern float DAT_145a69210;
extern float DAT_145a69218;

void FUN_142a8e730()
{
    DAT_145a69218 = DAT_145a69210;
}
}   // namespace f4m_142a8e730

// @f4 0x142a8e750
namespace f4m_142a8e750 {
struct MenuRegistry;
struct MenuRegistryStorage;
struct CaravanMenu;

extern MenuRegistry* DAT_1458d0898;
extern MenuRegistryStorage DAT_145a66dd0;

MenuRegistry* FUN_1420419c0(MenuRegistryStorage* storage);
CaravanMenu* FUN_140c03f60();
void FUN_142043cf0(MenuRegistry* registry, const char* name, CaravanMenu* (*create)(), void* context);

void FUN_142a8e750()
{
    MenuRegistry* registry = DAT_1458d0898;
    if (!registry)
        DAT_1458d0898 = registry = FUN_1420419c0(&DAT_145a66dd0);

    return FUN_142043cf0(registry, "Workshop_CaravanMenu", FUN_140c03f60, 0);
}
}   // namespace f4m_142a8e750

// @f4 0x142a8e790
namespace f4m_142a8e790 {
struct BSFixedString;
extern BSFixedString DAT_145a69200;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bd23d0();
int FUN_142936bcc(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int FUN_142a8e790()
{
    FUN_141b41d40(&DAT_145a69200, "ScriptObject");
    return FUN_142936bcc(FUN_142bd23d0);
}
}   // namespace f4m_142a8e790

// @f4 0x142a8e7c0
namespace f4m_142a8e7c0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145a691e0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bd23e0();

void FUN_142a8e7c0()
{
    FUN_141b41d40(DAT_145a691e0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bd23e0);
}
}   // namespace f4m_142a8e7c0

// @f4 0x142a8e7f0
namespace f4m_142a8e7f0 {
struct BSFixedString;
extern BSFixedString DAT_145a691f8;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bd23f0();
int FUN_142936bcc(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int FUN_142a8e7f0()
{
    FUN_141b41d40(&DAT_145a691f8, "self");
    return FUN_142936bcc(FUN_142bd23f0);
}
}   // namespace f4m_142a8e7f0

// @f4 0x142a8e820
namespace f4m_142a8e820 {
struct BSFixedString;
extern BSFixedString DAT_145a691f0;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bd2400();
int FUN_142936bcc(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int FUN_142a8e820()
{
    FUN_141b41d40(&DAT_145a691f0, "::State");
    return FUN_142936bcc(FUN_142bd2400);
}
}   // namespace f4m_142a8e820

// @f4 0x142a8e850
namespace f4m_142a8e850 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145a691e8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bd2410();

void FUN_142a8e850()
{
    FUN_141b41d40(DAT_145a691e8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bd2410);
}
}   // namespace f4m_142a8e850

// @f4 0x142a8e880
namespace f4m_142a8e880 {
extern float DAT_145a69224;
extern float DAT_145a69240;
extern float DAT_145a69244;
extern float DAT_145a69248;

void FUN_142a8e880()
{
    const float value = DAT_145a69224;
    DAT_145a69240 = value;
    DAT_145a69244 = value;
    DAT_145a69248 = value;
}
}   // namespace f4m_142a8e880

// @f4 0x142a8e8b0
namespace f4m_142a8e8b0 {
extern float DAT_143783a4c;
extern float DAT_145a69230;
extern float DAT_145a69234;
extern float DAT_145a69238;

// Fills three global settings from one at startup.
void FUN_142a8e8b0()
{
    DAT_145a69230 = DAT_143783a4c;
    DAT_145a69234 = DAT_143783a4c;
    DAT_145a69238 = DAT_143783a4c;
}
}   // namespace f4m_142a8e8b0

// @f4 0x142a8e8e0
namespace f4m_142a8e8e0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd2420();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a8e8e0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd2420);
}
}   // namespace f4m_142a8e8e0

// @f4 0x142a8e910
namespace f4m_142a8e910 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a8e910()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a8e910

// @f4 0x142a8e920
namespace f4m_142a8e920 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8e920()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a8e920

// @f4 0x142a8e970
namespace f4m_142a8e970 {
class BSFixedString;

extern BSFixedString DAT_145a69290;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2480();

// src: The initializer's string literal supplies the name.
void InitializeLogFixedString()
{
    FUN_141b41d40(&DAT_145a69290, "Log");
    FUN_142936bcc(FUN_142bd2480);
}
}   // namespace f4m_142a8e970

// @f4 0x142a8e9a0
namespace f4m_142a8e9a0 {
class BSFixedString;

extern BSFixedString DAT_145a69298;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2490();

// src: The initializer's string literal supplies the name.
void InitializeMapFixedString()
{
    FUN_141b41d40(&DAT_145a69298, "Map");
    FUN_142936bcc(FUN_142bd2490);
}
}   // namespace f4m_142a8e9a0

// @f4 0x142a8ea00
namespace f4m_142a8ea00 {
struct BSFixedString;
extern BSFixedString DAT_145a692d0;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bd24d0();
int FUN_142936bcc(void (*function)());

// Builds the global "Perks" string and schedules its release.  src: STRING "Perks"
int FUN_142a8ea00()
{
    FUN_141b41d40(&DAT_145a692d0, "Perks");
    return FUN_142936bcc(FUN_142bd24d0);
}
}   // namespace f4m_142a8ea00

// @f4 0x142a8ea30
namespace f4m_142a8ea30 {
class BSFixedString;

extern BSFixedString DAT_145a692b8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd24e0();

// src: The initializer's string literal supplies the name.
void InitializePlayerInfoFixedString()
{
    FUN_141b41d40(&DAT_145a692b8, "PlayerInfo");
    FUN_142936bcc(FUN_142bd24e0);
}
}   // namespace f4m_142a8ea30

// @f4 0x142a8ea60
namespace f4m_142a8ea60 {
class BSFixedString;

extern BSFixedString DAT_145a692c0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd24f0();

// src: The initializer's string literal supplies the name.
void InitializeInventoryFixedString()
{
    FUN_141b41d40(&DAT_145a692c0, "Inventory");
    FUN_142936bcc(FUN_142bd24f0);
}
}   // namespace f4m_142a8ea60

// @f4 0x142a8ea90
namespace f4m_142a8ea90 {
struct BSFixedString;
extern BSFixedString DAT_145a692a8;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bd2500();
int FUN_142936bcc(void (*function)());

// Builds the global "Quests" string and schedules its release.  src: STRING "Quests"
int FUN_142a8ea90()
{
    FUN_141b41d40(&DAT_145a692a8, "Quests");
    return FUN_142936bcc(FUN_142bd2500);
}
}   // namespace f4m_142a8ea90

// @f4 0x142a8eac0
namespace f4m_142a8eac0 {
class BSFixedString;

extern BSFixedString DAT_145a692a0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2510();

// src: The initializer's string literal supplies the name.
void InitializeRadioFixedString()
{
    FUN_141b41d40(&DAT_145a692a0, "Radio");
    FUN_142936bcc(FUN_142bd2510);
}
}   // namespace f4m_142a8eac0

// @f4 0x142a8eaf0
namespace f4m_142a8eaf0 {
class BSFixedString;

extern BSFixedString DAT_145a692d8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2520();

// src: The initializer's string literal supplies the name.
void InitializeSpecialFixedString()
{
    FUN_141b41d40(&DAT_145a692d8, "Special");
    FUN_142936bcc(FUN_142bd2520);
}
}   // namespace f4m_142a8eaf0

// @f4 0x142a8eb20
namespace f4m_142a8eb20 {
class BSFixedString;

extern BSFixedString DAT_145a692b0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2530();

// src: The initializer's string literal supplies the name.
void InitializeStatsFixedString()
{
    FUN_141b41d40(&DAT_145a692b0, "Stats");
    FUN_142936bcc(FUN_142bd2530);
}
}   // namespace f4m_142a8eb20

// @f4 0x142a8eb50
namespace f4m_142a8eb50 {
class BSFixedString;

extern BSFixedString DAT_145a692e0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2540();

// src: The initializer's string literal supplies the name.
void InitializeStatusFixedString()
{
    FUN_141b41d40(&DAT_145a692e0, "Status");
    FUN_142936bcc(FUN_142bd2540);
}
}   // namespace f4m_142a8eb50

// @f4 0x142a8eb80
namespace f4m_142a8eb80 {
class BSFixedString;

extern BSFixedString DAT_145a692c8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2550();

// src: The initializer's string literal supplies the name.
void InitializeWorkshopFixedString()
{
    FUN_141b41d40(&DAT_145a692c8, "Workshop");
    FUN_142936bcc(FUN_142bd2550);
}
}   // namespace f4m_142a8eb80

// @f4 0x142a8ebb0
namespace f4m_142a8ebb0 {
extern float DAT_145a69278;
extern float DAT_145a69284;

// Derives one global setting from another at startup.
void FUN_142a8ebb0()
{
    DAT_145a69284 = DAT_145a69278 * 15.0f;
}
}   // namespace f4m_142a8ebb0

// @f4 0x142a8ebd0
namespace f4m_142a8ebd0 {
extern float DAT_143783bd0;
extern float DAT_145a69278;

void FUN_142a8ebd0()
{
    DAT_145a69278 = DAT_143783bd0;
}
}   // namespace f4m_142a8ebd0

// @f4 0x142a8ebf0
namespace f4m_142a8ebf0 {
extern unsigned char DAT_145a69270[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a8ebf0()
{
	FUN_1414a5bf0(DAT_145a69270, 0);
}
}   // namespace f4m_142a8ebf0

// @f4 0x142a8ec00
namespace f4m_142a8ec00 {
extern float DAT_143783c04;
extern float DAT_145a6928c;

// Derives one global setting from another at startup.
void FUN_142a8ec00()
{
    DAT_145a6928c = 1.0f / DAT_143783c04;
}
}   // namespace f4m_142a8ec00

// @f4 0x142a8ec20
namespace f4m_142a8ec20 {
extern float DAT_145a69284;
extern float DAT_145a69288;

void FUN_142a8ec20()
{
    DAT_145a69288 = DAT_145a69284;
}
}   // namespace f4m_142a8ec20

// @f4 0x142a8ec40
namespace f4m_142a8ec40 {
extern float DAT_145a69278;
extern float DAT_145a6927c;

void FUN_142a8ec40()
{
    DAT_145a6927c = DAT_145a69278;
}
}   // namespace f4m_142a8ec40

// @f4 0x142a8ec60
namespace f4m_142a8ec60 {
extern float DAT_145a69278;
extern float DAT_145a69280;

void FUN_142a8ec60()
{
    DAT_145a69280 = DAT_145a69278;
}
}   // namespace f4m_142a8ec60

// @f4 0x142a8ec80
namespace f4m_142a8ec80 {
extern float DAT_145a6928c;
extern float DAT_145a69300;
extern float DAT_145a69304;
extern float DAT_145a69308;

// Fills three global settings from one at startup.
void FUN_142a8ec80()
{
    DAT_145a69300 = DAT_145a6928c;
    DAT_145a69304 = DAT_145a6928c;
    DAT_145a69308 = DAT_145a6928c;
}
}   // namespace f4m_142a8ec80

// @f4 0x142a8ecb0
namespace f4m_142a8ecb0 {
extern float DAT_143783c04;
extern float DAT_145a692f0;
extern float DAT_145a692f4;
extern float DAT_145a692f8;

// Fills three global settings from one at startup.
void FUN_142a8ecb0()
{
    DAT_145a692f0 = DAT_143783c04;
    DAT_145a692f4 = DAT_143783c04;
    DAT_145a692f8 = DAT_143783c04;
}
}   // namespace f4m_142a8ecb0

// @f4 0x142a8ece0
namespace f4m_142a8ece0 {
class BSFixedString;

extern BSFixedString DAT_145a69368;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2560();

// src: The initializer's string literal supplies the name.
void InitializeCanFavoriteFixedString()
{
    FUN_141b41d40(&DAT_145a69368, "canFavorite");
    FUN_142936bcc(FUN_142bd2560);
}
}   // namespace f4m_142a8ece0

// @f4 0x142a8ed10
namespace f4m_142a8ed10 {
class BSFixedString;

extern BSFixedString DAT_145a69370;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2570();

// src: The initializer's string literal supplies the name.
void InitializeComponentFormIDFixedString()
{
    FUN_141b41d40(&DAT_145a69370, "componentFormID");
    FUN_142936bcc(FUN_142bd2570);
}
}   // namespace f4m_142a8ed10

// @f4 0x142a8ed40
namespace f4m_142a8ed40 {
class BSFixedString;

extern BSFixedString DAT_145a693d8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2580();

// src: The initializer's string literal supplies the name.
void InitializeComponentOwnersFixedString()
{
    FUN_141b41d40(&DAT_145a693d8, "componentOwners");
    FUN_142936bcc(FUN_142bd2580);
}
}   // namespace f4m_142a8ed40

// @f4 0x142a8ed70
namespace f4m_142a8ed70 {
class BSFixedString;

extern BSFixedString DAT_145a693d0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2590();

// src: The initializer's string literal supplies the name.
void InitializeComponentsFixedString()
{
    FUN_141b41d40(&DAT_145a693d0, "components");
    FUN_142936bcc(FUN_142bd2590);
}
}   // namespace f4m_142a8ed70

// @f4 0x142a8eda0
namespace f4m_142a8eda0 {
class BSFixedString;

extern BSFixedString DAT_145a69348;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd25a0();

// src: The initializer's string literal supplies the name.
void InitializeCountFixedString()
{
    FUN_141b41d40(&DAT_145a69348, "count");
    FUN_142936bcc(FUN_142bd25a0);
}
}   // namespace f4m_142a8eda0

// @f4 0x142a8edd0
namespace f4m_142a8edd0 {
class BSFixedString;

extern BSFixedString DAT_145a693c0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd25b0();

// src: The initializer's string literal supplies the name.
void InitializeDamageTypeFixedString()
{
    FUN_141b41d40(&DAT_145a693c0, "damageType");
    FUN_142936bcc(FUN_142bd25b0);
}
}   // namespace f4m_142a8edd0

// @f4 0x142a8ee00
namespace f4m_142a8ee00 {
class BSFixedString;

extern BSFixedString DAT_145a69398;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd25c0();

// src: The initializer's string literal supplies the name.
void InitializeDiffRatingFixedString()
{
    FUN_141b41d40(&DAT_145a69398, "diffRating");
    FUN_142936bcc(FUN_142bd25c0);
}
}   // namespace f4m_142a8ee00

// @f4 0x142a8ee30
namespace f4m_142a8ee30 {
class BSFixedString;

extern BSFixedString DAT_145a69390;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd25d0();

// src: The initializer's string literal supplies the name.
void InitializeDifferenceFixedString()
{
    FUN_141b41d40(&DAT_145a69390, "difference");
    FUN_142936bcc(FUN_142bd25d0);
}
}   // namespace f4m_142a8ee30

// @f4 0x142a8ee60
namespace f4m_142a8ee60 {
struct BSFixedString;
extern BSFixedString DAT_145a693a0;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bd25e0();
int FUN_142936bcc(void (*function)());

// Builds the global "duration" string and schedules its release.  src: STRING "duration"
int FUN_142a8ee60()
{
    FUN_141b41d40(&DAT_145a693a0, "duration");
    return FUN_142936bcc(FUN_142bd25e0);
}
}   // namespace f4m_142a8ee60

// @f4 0x142a8ee90
namespace f4m_142a8ee90 {
class BSFixedString;

extern BSFixedString DAT_145a69350;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd25f0();

// src: The initializer's string literal supplies the name.
void InitializeEquipStateFixedString()
{
    FUN_141b41d40(&DAT_145a69350, "equipState");
    FUN_142936bcc(FUN_142bd25f0);
}
}   // namespace f4m_142a8ee90

// @f4 0x142a8eec0
namespace f4m_142a8eec0 {
class BSFixedString;

extern BSFixedString DAT_145a69480;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2600();

// src: The initializer's string literal supplies the name.
void InitializeFavIconTypeFixedString()
{
    FUN_141b41d40(&DAT_145a69480, "favIconType");
    FUN_142936bcc(FUN_142bd2600);
}
}   // namespace f4m_142a8eec0

// @f4 0x142a8eef0
namespace f4m_142a8eef0 {
class BSFixedString;

extern BSFixedString DAT_145a69358;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2610();

// src: The initializer's string literal supplies the name.
void InitializeFavoriteFixedString()
{
    FUN_141b41d40(&DAT_145a69358, "favorite");
    FUN_142936bcc(FUN_142bd2610);
}
}   // namespace f4m_142a8eef0

// @f4 0x142a8ef20
namespace f4m_142a8ef20 {
class BSFixedString;

extern BSFixedString DAT_145a693c8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2620();

// src: The initializer's string literal supplies the name.
void InitializeFilterFlagFixedString()
{
    FUN_141b41d40(&DAT_145a693c8, "filterFlag");
    FUN_142936bcc(FUN_142bd2620);
}
}   // namespace f4m_142a8ef20

// @f4 0x142a8ef50
namespace f4m_142a8ef50 {
struct BSFixedString;
extern BSFixedString DAT_145a69340;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bd2630();
int FUN_142936bcc(void (*function)());

// Builds the global "formID" string and schedules its release.  src: STRING "formID"
int FUN_142a8ef50()
{
    FUN_141b41d40(&DAT_145a69340, "formID");
    return FUN_142936bcc(FUN_142bd2630);
}
}   // namespace f4m_142a8ef50

// @f4 0x142a8ef80
namespace f4m_142a8ef80 {
struct FixedString;
extern FixedString DAT_145a693b8;

void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*cleanup)());
void DAT_142bd2640();

int FUN_142a8ef80()
{
    FUN_141b41d40(&DAT_145a693b8, "CurrentHPGain");
    return FUN_142936bcc(DAT_142bd2640);
}
}   // namespace f4m_142a8ef80

// @f4 0x142a8efe0
namespace f4m_142a8efe0 {
class BSFixedString;

extern BSFixedString DAT_145a69378;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd26b0();

// src: The initializer's string literal supplies the name.
void InitializeHandleIDFixedString()
{
    FUN_141b41d40(&DAT_145a69378, "HandleID");
    FUN_142936bcc(FUN_142bd26b0);
}
}   // namespace f4m_142a8efe0
