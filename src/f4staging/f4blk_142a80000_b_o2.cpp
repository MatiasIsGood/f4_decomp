// src/f4staging/f4blk_142a80000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a8b030
namespace f4m_142a8b030 {
void FUN_142936bcc(void (*)());
void FUN_142bd0440();

void FUN_142a8b030()
{
    FUN_142936bcc(FUN_142bd0440);
}
}   // namespace f4m_142a8b030

// @f4 0x142a8b040
namespace f4m_142a8b040 {
void FUN_142936bcc(void (*)());
void FUN_142bd0450();

void FUN_142a8b040()
{
    FUN_142936bcc(FUN_142bd0450);
}
}   // namespace f4m_142a8b040

// @f4 0x142a8b050
namespace f4m_142a8b050 {
void FUN_142936bcc(void (*)());
void FUN_142bd0460();

void FUN_142a8b050()
{
    FUN_142936bcc(FUN_142bd0460);
}
}   // namespace f4m_142a8b050

// @f4 0x142a8b060
namespace f4m_142a8b060 {
extern float DAT_145a68b58;
extern float DAT_145a68b64;

// Derives one global setting from another at startup.
void FUN_142a8b060()
{
    DAT_145a68b64 = DAT_145a68b58 * 15.0f;
}
}   // namespace f4m_142a8b060

// @f4 0x142a8b080
namespace f4m_142a8b080 {
extern float DAT_143782548;
extern float DAT_145a68b58;

void FUN_142a8b080()
{
    DAT_145a68b58 = DAT_143782548;
}
}   // namespace f4m_142a8b080

// @f4 0x142a8b0a0
namespace f4m_142a8b0a0 {
extern unsigned char DAT_145a68b50[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a8b0a0()
{
	FUN_1414a5bf0(DAT_145a68b50, 0);
}
}   // namespace f4m_142a8b0a0

// @f4 0x142a8b0b0
namespace f4m_142a8b0b0 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INIPrefSettingCollection* DAT_145b5be58;   // the INIPrefSettingCollection singleton
extern Setting DAT_143782758;   // INIPrefSetting "bCrosshairEnabled"
void FUN_14010a0a0();   // creates the INIPrefSettingCollection singleton on first use
void FUN_142bd0470();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "bCrosshairEnabled": registers it with the INIPrefSettingCollection.
// src: STRING "bCrosshairEnabled" (the key of the setting at DAT_143782758)
void InitINIPrefSetting_bCrosshairEnabled()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Add(&DAT_143782758);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bd0470);
}
}   // namespace f4m_142a8b0b0

// @f4 0x142a8b490
namespace f4m_142a8b490 {
extern float DAT_14378257c;
extern float DAT_145a68b6c;

// Derives one global setting from another at startup.
void FUN_142a8b490()
{
    DAT_145a68b6c = 1.0f / DAT_14378257c;
}
}   // namespace f4m_142a8b490

// @f4 0x142a8b7c0
namespace f4m_142a8b7c0 {
extern float DAT_145a68b64;
extern float DAT_145a68b68;

void FUN_142a8b7c0()
{
    DAT_145a68b68 = DAT_145a68b64;
}
}   // namespace f4m_142a8b7c0

// @f4 0x142a8ba80
namespace f4m_142a8ba80 {
extern float DAT_145a68b58;
extern float DAT_145a68b5c;

void FUN_142a8ba80()
{
    DAT_145a68b5c = DAT_145a68b58;
}
}   // namespace f4m_142a8ba80

// @f4 0x142a8baa0
namespace f4m_142a8baa0 {
extern float DAT_145a68b58;
extern float DAT_145a68b60;

void FUN_142a8baa0()
{
    DAT_145a68b60 = DAT_145a68b58;
}
}   // namespace f4m_142a8baa0

// @f4 0x142a8bba0
namespace f4m_142a8bba0 {
extern float DAT_145a68b6c;
extern float DAT_145a68b80;
extern float DAT_145a68b84;
extern float DAT_145a68b88;

// Fills three global settings from one at startup.
void FUN_142a8bba0()
{
    DAT_145a68b80 = DAT_145a68b6c;
    DAT_145a68b84 = DAT_145a68b6c;
    DAT_145a68b88 = DAT_145a68b6c;
}
}   // namespace f4m_142a8bba0

// @f4 0x142a8bbd0
namespace f4m_142a8bbd0 {
extern float DAT_14378257c;
extern float DAT_145a68b70;
extern float DAT_145a68b74;
extern float DAT_145a68b78;

// Fills three global settings from one at startup.
void FUN_142a8bbd0()
{
    DAT_145a68b70 = DAT_14378257c;
    DAT_145a68b74 = DAT_14378257c;
    DAT_145a68b78 = DAT_14378257c;
}
}   // namespace f4m_142a8bbd0

// @f4 0x142a8bc00
namespace f4m_142a8bc00 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd0ab0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a8bc00() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd0ab0);
}
}   // namespace f4m_142a8bc00

// @f4 0x142a8bc30
namespace f4m_142a8bc30 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a8bc30()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a8bc30

// @f4 0x142a8bc40
namespace f4m_142a8bc40 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8bc40()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a8bc40

// @f4 0x142a8bc90
namespace f4m_142a8bc90 {
void FUN_142936bcc(void (*)());
void FUN_142bd0b10();

void FUN_142a8bc90()
{
    FUN_142936bcc(FUN_142bd0b10);
}
}   // namespace f4m_142a8bc90

// @f4 0x142a8bca0
namespace f4m_142a8bca0 {
void FUN_142936bcc(void (*)());
void FUN_142bd0b20();

void FUN_142a8bca0()
{
    FUN_142936bcc(FUN_142bd0b20);
}
}   // namespace f4m_142a8bca0

// @f4 0x142a8bcb0
namespace f4m_142a8bcb0 {
void FUN_142936bcc(void (*)());
void FUN_142bd0b30();

void FUN_142a8bcb0()
{
    FUN_142936bcc(FUN_142bd0b30);
}
}   // namespace f4m_142a8bcb0

// @f4 0x142a8bcc0
namespace f4m_142a8bcc0 {
void FUN_142936bcc(void (*)());
void FUN_142bd0b40();

void FUN_142a8bcc0()
{
    FUN_142936bcc(FUN_142bd0b40);
}
}   // namespace f4m_142a8bcc0

// @f4 0x142a8bcd0
namespace f4m_142a8bcd0 {
extern float DAT_145a68b98;
extern float DAT_145a68ba4;

// Derives one global setting from another at startup.
void FUN_142a8bcd0()
{
    DAT_145a68ba4 = DAT_145a68b98 * 15.0f;
}
}   // namespace f4m_142a8bcd0

// @f4 0x142a8bcf0
namespace f4m_142a8bcf0 {
extern float DAT_143782800;
extern float DAT_145a68b98;

void FUN_142a8bcf0()
{
    DAT_145a68b98 = DAT_143782800;
}
}   // namespace f4m_142a8bcf0

// @f4 0x142a8bd10
namespace f4m_142a8bd10 {
extern unsigned char DAT_145a68b90[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a8bd10()
{
	FUN_1414a5bf0(DAT_145a68b90, 0);
}
}   // namespace f4m_142a8bd10

// @f4 0x142a8bd20
namespace f4m_142a8bd20 {
extern float DAT_143782834;
extern float DAT_145a68bac;

// Derives one global setting from another at startup.
void FUN_142a8bd20()
{
    DAT_145a68bac = 1.0f / DAT_143782834;
}
}   // namespace f4m_142a8bd20

// @f4 0x142a8bd40
namespace f4m_142a8bd40 {
extern float DAT_145a68ba4;
extern float DAT_145a68ba8;

void FUN_142a8bd40()
{
    DAT_145a68ba8 = DAT_145a68ba4;
}
}   // namespace f4m_142a8bd40

// @f4 0x142a8bd60
namespace f4m_142a8bd60 {
extern float DAT_145a68b98;
extern float DAT_145a68b9c;

void FUN_142a8bd60()
{
    DAT_145a68b9c = DAT_145a68b98;
}
}   // namespace f4m_142a8bd60

// @f4 0x142a8bd80
namespace f4m_142a8bd80 {
extern float DAT_145a68b98;
extern float DAT_145a68ba0;

void FUN_142a8bd80()
{
    DAT_145a68ba0 = DAT_145a68b98;
}
}   // namespace f4m_142a8bd80

// @f4 0x142a8bda0
namespace f4m_142a8bda0 {
extern float DAT_145a68bac;
extern float DAT_145a68bc0;
extern float DAT_145a68bc4;
extern float DAT_145a68bc8;

// Fills three global settings from one at startup.
void FUN_142a8bda0()
{
    DAT_145a68bc0 = DAT_145a68bac;
    DAT_145a68bc4 = DAT_145a68bac;
    DAT_145a68bc8 = DAT_145a68bac;
}
}   // namespace f4m_142a8bda0

// @f4 0x142a8bdd0
namespace f4m_142a8bdd0 {
extern float DAT_143782834;
extern float DAT_145a68bb0;
extern float DAT_145a68bb4;
extern float DAT_145a68bb8;

// Fills three global settings from one at startup.
void FUN_142a8bdd0()
{
    DAT_145a68bb0 = DAT_143782834;
    DAT_145a68bb4 = DAT_143782834;
    DAT_145a68bb8 = DAT_143782834;
}
}   // namespace f4m_142a8bdd0

// @f4 0x142a8be00
namespace f4m_142a8be00 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd0b50();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a8be00() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd0b50);
}
}   // namespace f4m_142a8be00

// @f4 0x142a8be30
namespace f4m_142a8be30 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a8be30()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a8be30

// @f4 0x142a8be40
namespace f4m_142a8be40 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8be40()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a8be40

// @f4 0x142a8be90
namespace f4m_142a8be90 {
void FUN_142936bcc(void (*)());
void FUN_142bd0bb0();

void FUN_142a8be90()
{
    FUN_142936bcc(FUN_142bd0bb0);
}
}   // namespace f4m_142a8be90

// @f4 0x142a8bea0
namespace f4m_142a8bea0 {
void FUN_142936bcc(void (*)());
void FUN_142bd0bc0();

void FUN_142a8bea0()
{
    FUN_142936bcc(FUN_142bd0bc0);
}
}   // namespace f4m_142a8bea0

// @f4 0x142a8beb0
namespace f4m_142a8beb0 {
class BSFixedString;

extern BSFixedString DAT_145a68c28;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd0bd0();

// src: The initializer's string literal supplies the name.
void InitializeMsgFinishedPreLoadingVideoFixedString()
{
    FUN_141b41d40(&DAT_145a68c28, "MsgFinishedPreLoadingVideo");
    FUN_142936bcc(FUN_142bd0bd0);
}
}   // namespace f4m_142a8beb0

// @f4 0x142a8bee0
namespace f4m_142a8bee0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145a68c08[];
void FUN_140044040(void*, void*, int);
void FUN_142936bcc(void (*)());
void FUN_142bd0be0();

void FUN_142a8bee0()
{
    FUN_140044040(DAT_145a68c08, DAT_142c4bb83, 0);
    FUN_142936bcc(FUN_142bd0be0);
}
}   // namespace f4m_142a8bee0

// @f4 0x142a8bf10
namespace f4m_142a8bf10 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145a68c18[];
void FUN_140044040(void*, void*, int);
void FUN_142936bcc(void (*)());
void FUN_142bd0c40();

void FUN_142a8bf10()
{
    FUN_140044040(DAT_145a68c18, DAT_142c4bb83, 0);
    FUN_142936bcc(FUN_142bd0c40);
}
}   // namespace f4m_142a8bf10

// @f4 0x142a8bf40
namespace f4m_142a8bf40 {
extern unsigned char DAT_145a68bf8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a8bf40()
{
	FUN_1414a5bf0(DAT_145a68bf8, 0);
}
}   // namespace f4m_142a8bf40

// @f4 0x142a8bfb0
namespace f4m_142a8bfb0 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_140bc6b80();

uint64_t FUN_142a8bfb0()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "StreamingInstallMenu", (void*)&FUN_140bc6b80, 0);
}
}   // namespace f4m_142a8bfb0
