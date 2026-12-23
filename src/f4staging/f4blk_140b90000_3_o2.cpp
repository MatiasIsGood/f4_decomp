// src/f4staging/f4blk_140b90000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "Setting.h"

// @f4 0x140b93020
namespace f4m_140b93020 {
struct PipboyMenu;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object2
{
    void* m0;
    unsigned int m8;
};

struct PipboyMenu
{
    void* __restrict m0;
    uint8_t pad8[0x8];
    void* m10;
    uint8_t pad18[0x8];
    unsigned char m20;
    uint8_t pad21[0x1f];
    unsigned char m40;
    uint8_t pad41[0x17];
    unsigned int m58;
    uint8_t pad5c[0x8];
    unsigned char m64;
    uint8_t pad65[0xb];
    unsigned char m70;
    char pad71[0x7];
    unsigned int m78;
    uint8_t pad7c[0xc];
    void* m88;
    uint8_t pad90[0x50];
    void* me0;
    void* me8;
    unsigned char mf0;
    uint8_t padf1[0x1f];
    unsigned char m110;
    uint8_t pad111[0x1f];
    unsigned char m130;
    bool pad131[0x17];
    unsigned char m148;
    uint8_t pad149[0x17];
    unsigned char m160;
    uint8_t pad161[0x17];
    unsigned char m178;
    uint8_t pad179[0x17];
    unsigned char m190;
    uint8_t pad191[0x17];
    unsigned char m1a8;
    uint8_t pad1a9[0x17];
    unsigned char m1c0;
    uint8_t pad1c1[0x5f];
    unsigned char m220;
    uint8_t pad221[0x1f];
    uint8_t m240;
    uint8_t pad241[0x17];
    unsigned int m258;
    bool m25c;
};

struct Object3
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned char m10;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    uint8_t pad0[0x18];
    unsigned char m18;
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object7
{
    uint8_t pad0[76];
    float m4c;
};

struct Object8
{
    uint8_t pad0[0x738];
    unsigned char m738;
};

struct StackObj50
{
    float m0;
    float m4;
    float m8;
    float mc;
};

struct StackObj60
{
    void* m0;
    void* m8;
};

extern Object5* DAT_1458d0898;
extern Object6* DAT_145a59238;
extern Object7* DAT_145a67210;
extern Object8* DAT_145aa4388;
extern float DAT_143781580;
extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_142d22b18[];
extern unsigned char DAT_142d22bc8[];
extern unsigned char DAT_142d22c18[];
extern unsigned char DAT_142d22c30[];
extern void* DAT_1458ceb28;
extern void* volatile DAT_1458d0af0;
extern void* DAT_1458de410;
extern void* DAT_1459d9dd0;
extern void* DAT_1459da210;
extern void* DAT_145a5f668;
extern "C" bool FUN_14040f230(void*);
void* FUN_1405d12a0(void*, void*);
void* FUN_140a504a0();
void* FUN_140ae1ff0(void*);
void* FUN_140b06da0(void*, void*);
void FUN_140b324e0(void*);
void* FUN_140b326d0(void*, void*, const char*, int);
void* FUN_140b84d30(void*, Object2*, void*);
void* FUN_140b85c30(void*, Object2*, void*);
void* FUN_140b8d590(void*, Object2*, void*);
void* FUN_140b97090(void*, void*);
void* FUN_140b97fe0(void*, void*);
void* FUN_140b987a0(void*, Object2*, void*);
void* FUN_140b99540(void*, Object2*, void*);
void* FUN_140b9b150(void*, Object2*, void*);
void* FUN_140b9c180(void*, Object2*, void*);
void* FUN_140b9db90(void*, Object2*, void*);
void* FUN_140b9e5f0(void*, Object2*, void*);
void* FUN_140ba0420(void*, Object2*, void*);
void* FUN_140c064b0(void*, void*, int);
void* FUN_140c1f7b0(void*, void*, void*, void*);
int FUN_140eb06b0(void*) throw();
void* FUN_14124a850(void*, unsigned char);
int FUN_141b10d80(void*, void*, int, int);
void* FUN_141b285a0(void*, int);
unsigned char FUN_141b2bf40(void*);
void* FUN_142110ad0(void*, void*, void*, const char*, const char*, int, float);

void* FUN_140b93020(PipboyMenu* apThis, void* unusedArg2)
{
    StackObj50 tmp3;
    StackObj50 tmp2;
    void* tmp5;
    FUN_140b324e0(apThis);
    apThis->m0 = DAT_142d22b18;
    apThis->m10 = DAT_142d22bc8;
    apThis->me0 = DAT_142d22c18;
    apThis->me8 = DAT_142d22c30;
    Object2* sub = (Object2*)&apThis->mf0;
    memset(sub, 0, 12);
    FUN_140b9e5f0(&apThis->m110, sub, &apThis->m20);
    FUN_140b9db90(&apThis->m130, sub, &apThis->m20);
    FUN_140b987a0(&apThis->m148, sub, &apThis->m20);
    FUN_140b8d590(&apThis->m160, sub, &apThis->m20);
    FUN_140b99540(&apThis->m178, sub, &apThis->m20);
    FUN_140ba0420(&apThis->m190, sub, &apThis->m20);
    FUN_140b84d30(&apThis->m1a8, sub, &apThis->m20);
    FUN_140b85c30(&apThis->m1c0, sub, &apThis->m20);
    FUN_140b9b150(&apThis->m220, sub, &apThis->m20);
    FUN_140b9c180(&apThis->m240, sub, &apThis->m20);
    apThis->m58 |= 0xa0a101;
    apThis->m258 = 0;
    apThis->m25c = 0;
    if (FUN_141b2bf40(DAT_145a5f668) != 0)
    {
        apThis->m58 |= 0x10000;
    }
    FUN_141b285a0(DAT_1459da210, 1);
    FUN_141b285a0(DAT_1459da210, 2);
    FUN_141b285a0(DAT_1459da210, 3);
    FUN_142110ad0(DAT_1458de410, apThis, &apThis->m40, "PipboyMenu", "root1.Menu_mc", 1, 0.0f);
    FUN_140b06da0(&apThis->m88, &apThis->m20);
    {
      __declspec(align(8)) Object3* sub2 = (Object3*)&apThis->m70;
      unsigned int value20 = apThis->m78;
      StackObj60 tmp;
      void* value21;
      value21 = apThis->m88;
      (&tmp.m0)[0] = DAT_142c4a948;
      tmp.m8 = sub2;
      uint32_t result18 = FUN_141b10d80(&sub2->m10, &tmp, value20, 8);
      void** p = (void**)sub2->m0 + result18;
      if (p != 0)
      {
          *p = value21;
      }
    }
    FUN_140b326d0(apThis, apThis->m88, "ButtonHintBar_mc", 2);
    apThis->m64 = 8;
    FUN_140ae1ff0((FUN_140a504a0()));
    FUN_14124a850(DAT_1458ceb28, 0);
    FUN_1405d12a0(&DAT_1458d0898->m18, &apThis->me0);
    FUN_140b97fe0(&DAT_145a59238->m20, &apThis->me8);
    DAT_145a67210->m4c = DAT_143781580;
    tmp3.m0 = 0.0375f;
    tmp3.m4 = 0.9625f;
    tmp3.m8 = 0.0f;
    tmp3.mc = 1.0f;
    tmp2.m0 = 0.0f;
    tmp2.m4 = 1.0f;
    tmp2.m8 = 0.15f;
    tmp2.mc = 0.85f;
    FUN_140c1f7b0(DAT_1459d9dd0, apThis, &tmp3, &tmp2);
    FUN_140c064b0(DAT_1458d0af0, &apThis->m240, 9);
    apThis->m25c = !FUN_14040f230(DAT_145aa4388) && FUN_140eb06b0(DAT_145aa4388) != 6;
    uint32_t tmp4;
    tmp4 = 0;
    tmp5 = &tmp4;
    FUN_140b97090(&DAT_145aa4388->m738, &tmp5);
    return apThis;
}
}   // namespace f4m_140b93020

// @f4 0x140b933b0
namespace f4m_140b933b0 {
struct PipboyMenu;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct PipboyMenu
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0xc8];
    void* me0; // +0xe0
    void* me8; // +0xe8
    unsigned char mf0; // +0xf0
    uint8_t padf1[0x1f];
    void* m110; // +0x110
    uint8_t pad118[0x18];
    void* m130; // +0x130
    uint8_t pad138[0x10];
    void* m148; // +0x148
    uint8_t pad150[0x10];
    void* m160; // +0x160
    uint8_t pad168[0x10];
    void* m178; // +0x178
    uint8_t pad180[0x10];
    void* m190; // +0x190
    uint8_t pad198[0x10];
    void* m1a8; // +0x1a8
    uint8_t pad1b0[0x10];
    unsigned char m1c0; // +0x1c0
    uint8_t pad1c1[0x5f];
    void* m220; // +0x220
    uint8_t pad228[0x18];
    void* m240; // +0x240
    uint8_t pad248[0x11];
    unsigned char m259; // +0x259
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct Object4
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object5
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

extern Object2* DAT_145a59238;
extern Object3* DAT_1458d0898;
extern Object4* DAT_1459d9dd0;
extern unsigned char DAT_142cb9d28[];
extern unsigned char DAT_142d22028[];
extern unsigned char DAT_142d22af8[];
extern unsigned char DAT_142d22b18[];
extern unsigned char DAT_142d22bc8[];
extern unsigned char DAT_142d22c18[];
extern unsigned char DAT_142d22c30[];
extern void* DAT_1458ceb28;
extern void* DAT_1459da210;
extern void* DAT_145a67210;
void* FUN_1405d3ad0(void*, void*);
void* FUN_140a504a0();
void* FUN_140ae2030(void*);
void FUN_140b325a0(void*);
void* FUN_140b85c80(void*);
void* FUN_140b95f60(void*);
void* FUN_140b984f0(void*, void*);
void* FUN_140b9fa80(void*);
void* FUN_14124a850(void*, unsigned char);
void* FUN_14128c6e0(void*);
void* FUN_141b28690(void*, int);
void* FUN_1420b9c80(void*, Object5*, void*);
void* FUN_142114030(void*);
void* FUN_1421140b0(void*);

void FUN_140b933b0(PipboyMenu* apThis)
{
    apThis->m0 = DAT_142d22b18;
    apThis->m10 = DAT_142d22bc8;
    apThis->me0 = DAT_142d22c18;
    apThis->me8 = DAT_142d22c30;
    FUN_140b95f60(apThis);
    FUN_140b9fa80(&apThis->m110);
    if (DAT_145a67210 != 0)
    {
        FUN_1421140b0(DAT_145a67210);
        if (apThis->m259 != 0)
        {
            FUN_141b28690(DAT_1459da210, 5);
            FUN_142114030(DAT_145a67210);
        }
    }
    if (DAT_145a59238 != 0)
    {
        FUN_140b984f0(&DAT_145a59238->m20, &apThis->me8);
    }
    FUN_1405d3ad0(&DAT_1458d0898->m18, &apThis->me0);
    FUN_14124a850(DAT_1458ceb28, 1);
    FUN_141b28690(DAT_1459da210, 0x17);
    FUN_141b28690(DAT_1459da210, 1);
    FUN_141b28690(DAT_1459da210, 2);
    FUN_141b28690(DAT_1459da210, 3);
    void* result13 = FUN_140a504a0();
    FUN_140ae2030(result13);
    FUN_140b95f60(apThis);
    if (DAT_1459d9dd0 != 0)
    {
        FUN_14128c6e0(&DAT_1459d9dd0->m40);
    }
    apThis->m240 = DAT_142d22028;
    apThis->m220 = DAT_142d22028;
    FUN_140b85c80(&apThis->m1c0);
    apThis->m1a8 = DAT_142d22028;
    apThis->m190 = DAT_142d22028;
    apThis->m178 = DAT_142d22028;
    apThis->m160 = DAT_142d22028;
    apThis->m148 = DAT_142d22028;
    apThis->m130 = DAT_142d22028;
    apThis->m110 = DAT_142d22028;
    Object5* sub = (Object5*)&apThis->mf0;
    if ((((uint8_t)(sub->m8 >> 6) & 1)) != 0)
    {
        FUN_1420b9c80(sub->m0, sub, sub->m10);
        sub->m0 = 0;
    }
    sub->m8 = 0;
    apThis->me8 = DAT_142d22af8;
    apThis->me0 = DAT_142cb9d28;
    FUN_140b325a0(apThis);
}
}   // namespace f4m_140b933b0

// @f4 0x140b93c10
namespace f4m_140b93c10 {
class BSFixedString;

// src: modding community (UI: the menu manager; FUN_142042160 is UI::GetMenuOpen)
class UI {
public:
    bool FUN_142042160(const BSFixedString& menu);
};

extern UI* DAT_1458d0898;  // the UI singleton (modding community: UI::GetSingleton)

// src: reasoned layout from this function: the Pipboy manager (flags at +0x1C6, +0x1C7, a count at +0x1A8)
struct PipboyStateView {
    uint8_t unk000[0x40];
    uint8_t unk040[0x168];   // 40
    uint32_t unk1A8;         // 1A8
    uint8_t unk1AC[0x1a];
    bool unk1C6;             // 1C6
    bool unk1C7;             // 1C7
};

// src: RTTI (.?AVPipboyMenu@@); fields from this function
struct PipboyMenuView {
    uint8_t unk000[0x1c0];
    uint8_t unk1C0[8];       // 1C0
};

extern PipboyStateView* DAT_1459d9dd0;    // the Pipboy manager
const BSFixedString& FUN_14204b130();     // the Pipboy menu's name
void FUN_14128a520(void* value);          // a Pipboy manager update
void FUN_140b878f0(void* value);          // the menu's update

// src: RTTI (slot 5 of PipboyMenu's vtable); the function's name is not known. Unless the Pipboy menu is open with
// the manager idle (both flags clear and no count), updates the manager's +0x40 member and the menu's +0x1C0 member.
void FUN_140b93c10(PipboyMenuView* menu)
{
    UI* ui = DAT_1458d0898;
    bool open = ui->FUN_142042160(FUN_14204b130());
    PipboyStateView* state = DAT_1459d9dd0;
    if (!open || state->unk1C6 || state->unk1C7 || state->unk1A8) {
        FUN_14128a520(state->unk040);
        FUN_140b878f0(menu->unk1C0);
    }
}
}   // namespace f4m_140b93c10

// @f4 0x140b93c80
namespace f4m_140b93c80 {
// A 2D point.  src: PC_PDB_2019 (class name)
class NiPoint2 {
public:
    NiPoint2(float x, float y) : x(x), y(y) {}
    float x;
    float y;
};

// Shows a 3D item in a menu.  src: PC_PDB_2019 (class name)
class Inventory3DManager {
public:
    // src: PC_PDB_2019 (bound name)
    void RotateModel(const NiPoint2& rotation);
};

// The Pip-Boy's manager.  src: PC_PDB_2019 (class name); layout src: reasoned (the item viewer at +40)
class PipboyManager {
public:
    uint8_t pad00[0x40];
    Inventory3DManager inv3DModelManager;   // +40
};
// The Pip-Boy manager.  src: PC_PDB_2019 (PipboyManager* pinstanceS)
extern PipboyManager* DAT_1459d9dd0;

// How fast the Pip-Boy turns an item, per second.  src: PC_PDB_2019 (setting name)
extern SettingT<INISettingCollection> fPipboyItemRotateSpeed;
// The time the last frame took, in seconds.  src: reasoned
extern float DAT_145b5b6d0;

// The Pip-Boy's map page.  src: PC_PDB_2019 (class name)
class PipboyMapMenu {
public:
    // src: PC_PDB_2019 (bound name)
    void CheckForMapTexturesLoaded();
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void ProcessMessage(void* message);
    // src: PC_PDB_2019 (bound name)
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    uint8_t pad08[0x1b8];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The Pip-Boy.  src: PC_PDB_2019 (class name and layout)
class PipboyMenu : public GameMenuBase {
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

    PipboyMapMenu MapMenuObj;     // +1C0
};

// Advances the Pip-Boy: turns the shown item by its speed for this frame, checks the map's textures, advances the
// movie.
// src: PC_PDB_2019 0x140b93c80
void PipboyMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    NiPoint2 rotation(fPipboyItemRotateSpeed.uValue.f * DAT_145b5b6d0, 0.0f);
    DAT_1459d9dd0->inv3DModelManager.RotateModel(rotation);
    MapMenuObj.CheckForMapTexturesLoaded();
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
}
}   // namespace f4m_140b93c80

// @f4 0x140b93d00
namespace f4m_140b93d00 {
uint8_t FUN_140cbce70(uint32_t);
uint8_t FUN_14210f6a0();

bool FUN_140b93d00()
{
    if (FUN_14210f6a0() != 0) {
        if (FUN_140cbce70(1) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140b93d00

// @f4 0x140b93d30
namespace f4m_140b93d30 {
class SWFToCodeFunctionHandler {
public:
    void FUN_142110390(const char* name, unsigned id);
};

class PipboyMenu : public SWFToCodeFunctionHandler {
public:
    void FUN_140b93d30();
};

void PipboyMenu::FUN_140b93d30()
{
    FUN_142110390("PlaySound", 0);
    FUN_142110390("PlaySmallTransition", 1);
    FUN_142110390("PopulatePipboyInfoObj", 2);
    FUN_142110390("onNewPage", 3);
    FUN_142110390("onNewTab", 4);
    FUN_142110390("toggleMovementToDirectional", 40);
    FUN_142110390("UseStimpak", 5);
    FUN_142110390("UseRadaway", 6);
    FUN_142110390("ShowPerksMenu", 7);
    FUN_142110390("PlayPerkSound", 8);
    FUN_142110390("StopPerkSound", 9);
    FUN_142110390("onPerksTabOpen", 10);
    FUN_142110390("onPerksTabClose", 11);
    FUN_142110390("SelectItem", 12);
    FUN_142110390("onInvItemSelection", 13);
    FUN_142110390("updateItem3D", 14);
    FUN_142110390("SetQuickkey", 15);
    FUN_142110390("ItemDrop", 16);
    FUN_142110390("SortItemList", 17);
    FUN_142110390("ExamineItem", 18);
    FUN_142110390("onComponentViewToggle", 19);
    FUN_142110390("ToggleComponentFavorite", 20);
    FUN_142110390("onShowHotKeys", 39);
    FUN_142110390("onQuestSelection", 22);
    FUN_142110390("SetQuestActive", 21);
    FUN_142110390("ShowQuestOnMap", 23);
    FUN_142110390("ShowWorkshopOnMap", 24);
    FUN_142110390("RegisterMap", 25);
    FUN_142110390("UnregisterMap", 26);
    FUN_142110390("FastTravel", 29);
    FUN_142110390("HasSetPlayerMarkerRequest", 32);
    FUN_142110390("SetPlayerMarker", 33);
    FUN_142110390("ClearPlayerMarker", 34);
    FUN_142110390("onSwitchBetweenWorldLocalMap", 35);
    FUN_142110390("CenterMarkerRequest", 36);
    FUN_142110390("onModalOpen", 37);
    FUN_142110390("CheckHardcoreModeFastTravel", 30);
    FUN_142110390("RefreshMapMarkers", 31);
    FUN_142110390("ToggleRadioStationActiveStatus", 38);
}
}   // namespace f4m_140b93d30
