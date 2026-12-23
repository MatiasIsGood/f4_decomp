// src/f4staging/f4blk_142ac0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x142acd760
namespace f4m_142acd760 {
extern float DAT_145adbed4;
extern float DAT_145adbed8;

void FUN_142acd760()
{
    DAT_145adbed8 = DAT_145adbed4;
}
}   // namespace f4m_142acd760

// @f4 0x142acd8d0
namespace f4m_142acd8d0 {
extern float DAT_145adbec8;
extern float DAT_145adbecc;

void FUN_142acd8d0()
{
    DAT_145adbecc = DAT_145adbec8;
}
}   // namespace f4m_142acd8d0

// @f4 0x142acd8f0
namespace f4m_142acd8f0 {
extern float DAT_145adbec8;
extern float DAT_145adbed0;

void FUN_142acd8f0()
{
    DAT_145adbed0 = DAT_145adbec8;
}
}   // namespace f4m_142acd8f0

// @f4 0x142acd980
namespace f4m_142acd980 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_14129f5f0();

uint64_t FUN_142acd980()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "LockpickingMenu", (void*)&FUN_14129f5f0, 0);
}
}   // namespace f4m_142acd980

// @f4 0x142acd9c0
namespace f4m_142acd9c0 {
class BSFixedString;

extern BSFixedString DAT_145adbf00;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf4780();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142acd9c0()
{
    FUN_141b41d40(&DAT_145adbf00, "DebugMode");
    FUN_142936bcc(FUN_142bf4780);
}
}   // namespace f4m_142acd9c0

// @f4 0x142acd9f0
namespace f4m_142acd9f0 {
class BSFixedString;

extern BSFixedString DAT_145adbef8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf4790();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142acd9f0()
{
    FUN_141b41d40(&DAT_145adbef8, "ForceLock");
    FUN_142936bcc(FUN_142bf4790);
}
}   // namespace f4m_142acd9f0

// @f4 0x142acda20
namespace f4m_142acda20 {
class BSFixedString;

extern BSFixedString DAT_145adbef0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf47a0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142acda20()
{
    FUN_141b41d40(&DAT_145adbef0, "RotateLock");
    FUN_142936bcc(FUN_142bf47a0);
}
}   // namespace f4m_142acda20

// @f4 0x142acda50
namespace f4m_142acda50 {
class BSFixedString;

extern BSFixedString DAT_145adbee8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf47b0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142acda50()
{
    FUN_141b41d40(&DAT_145adbee8, "RotatePick");
    FUN_142936bcc(FUN_142bf47b0);
}
}   // namespace f4m_142acda50

// @f4 0x142acda80
namespace f4m_142acda80 {
extern float DAT_145adbedc;
extern float DAT_145adbf20;
extern float DAT_145adbf24;
extern float DAT_145adbf28;

void FUN_142acda80()
{
	DAT_145adbf20 = DAT_145adbedc;
	DAT_145adbf24 = DAT_145adbedc;
	DAT_145adbf28 = DAT_145adbedc;
}
}   // namespace f4m_142acda80

// @f4 0x142acdab0
namespace f4m_142acdab0 {
extern float DAT_14380876c;
extern float DAT_145adbf10;
extern float DAT_145adbf14;
extern float DAT_145adbf18;

void FUN_142acdab0()
{
	DAT_145adbf10 = DAT_14380876c;
	DAT_145adbf14 = DAT_14380876c;
	DAT_145adbf18 = DAT_14380876c;
}
}   // namespace f4m_142acdab0

// @f4 0x142acdae0
namespace f4m_142acdae0 {
struct HandleObject;

struct ObjectHandleSlot {
    HandleObject* object;
    uint32_t generation;
    uint32_t nextFreeSlot;
};

const int32_t HandleSlotCount = 1 << 21;
extern ObjectHandleSlot DAT_1438cd038[HandleSlotCount];
void FUN_142bf47c0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142acdae0()
{
    int32_t remaining = HandleSlotCount - 1;
    ObjectHandleSlot* slot = DAT_1438cd038;
    do {
        --remaining;
        slot->object = nullptr;
        ++slot;
    } while (remaining >= 0);

    FUN_142936bcc(FUN_142bf47c0);
}
}   // namespace f4m_142acdae0

// @f4 0x142acdb10
namespace f4m_142acdb10 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142acdb10()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142acdb10

// @f4 0x142acdb20
namespace f4m_142acdb20 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142acdb20()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142acdb20

// @f4 0x142acdb70
namespace f4m_142acdb70 {
class BSFixedString;

extern BSFixedString DAT_145adbfd8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf4820();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142acdb70()
{
    FUN_141b41d40(&DAT_145adbfd8, "LaunchDurangoUserSignIn");
    FUN_142936bcc(FUN_142bf4820);
}
}   // namespace f4m_142acdb70

// @f4 0x142acdba0
namespace f4m_142acdba0 {
// FUN_142acdba0: static initialiser for the "LoadSaveListFinishedFS" node name string; schedules its
// release at exit.

extern BSFixedString DAT_145adbfe8;

BSFixedString* FUN_141b41d40(BSFixedString* a_string, const char* a_text);
void FUN_142bf4830();
int FUN_142936bcc(void (*a_function)());

int FUN_142acdba0()
{
    FUN_141b41d40(&DAT_145adbfe8, "LoadSaveListFinishedFS");
    return FUN_142936bcc(FUN_142bf4830);
}
}   // namespace f4m_142acdba0

// @f4 0x142acdc00
namespace f4m_142acdc00 {
class BSFixedString;

extern BSFixedString DAT_145adbfd0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf4870();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142acdc00()
{
    FUN_141b41d40(&DAT_145adbfd0, "RefreshUserNameAndIconFS");
    FUN_142936bcc(FUN_142bf4870);
}
}   // namespace f4m_142acdc00

// @f4 0x142acdc30
namespace f4m_142acdc30 {
class BSFixedString;

extern BSFixedString DAT_145adbfc8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf4880();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142acdc30()
{
    FUN_141b41d40(&DAT_145adbfc8, "UserSignEventFS");
    FUN_142936bcc(FUN_142bf4880);
}
}   // namespace f4m_142acdc30

// @f4 0x142acdc60
namespace f4m_142acdc60 {
class BSFixedString;

extern BSFixedString DAT_145adbfe0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf4890();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142acdc60()
{
    FUN_141b41d40(&DAT_145adbfe0, "ValidateUserFinishedFS");
    FUN_142936bcc(FUN_142bf4890);
}
}   // namespace f4m_142acdc60

// @f4 0x142acdc90
namespace f4m_142acdc90 {
extern float DAT_145adbfb0;
extern float DAT_142c494e8;
extern float DAT_145adbfbc;

void FUN_142acdc90()
{
	DAT_145adbfbc = DAT_142c494e8 * DAT_145adbfb0;
}
}   // namespace f4m_142acdc90

// @f4 0x142acdcb0
namespace f4m_142acdcb0 {
extern float DAT_1438089bc;
extern float DAT_145adbfb0;

void FUN_142acdcb0()
{
    DAT_145adbfb0 = DAT_1438089bc;
}
}   // namespace f4m_142acdcb0

// @f4 0x142acdcd0
namespace f4m_142acdcd0 {
extern unsigned char DAT_145adbfa8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142acdcd0()
{
	FUN_1414a5bf0(DAT_145adbfa8, 0);
}
}   // namespace f4m_142acdcd0

// @f4 0x142acdce0
namespace f4m_142acdce0 {
void FUN_142bf48a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142acdce0()
{
    FUN_142936bcc(FUN_142bf48a0);
}
}   // namespace f4m_142acdce0

// @f4 0x142acdcf0
namespace f4m_142acdcf0 {
void FUN_142bf48f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142acdcf0()
{
    FUN_142936bcc(FUN_142bf48f0);
}
}   // namespace f4m_142acdcf0

// @f4 0x142acdd00
namespace f4m_142acdd00 {
extern unsigned char DAT_145adc160[];
extern unsigned char DAT_145adc170[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bf4940();

void FUN_142acdd00()
{
    FUN_141b10fd0(DAT_145adc160);
    FUN_141b10d00(DAT_145adc170);
    FUN_142936bcc(FUN_142bf4940);
}
}   // namespace f4m_142acdd00

// @f4 0x142acdd30
namespace f4m_142acdd30 {
extern unsigned char DAT_145adc148[];
extern unsigned char DAT_145adc158[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bf49a0();

void FUN_142acdd30()
{
    FUN_141b10fd0(DAT_145adc148);
    FUN_141b10d00(DAT_145adc158);
    FUN_142936bcc(FUN_142bf49a0);
}
}   // namespace f4m_142acdd30

// @f4 0x142acdee0
namespace f4m_142acdee0 {
extern float DAT_1438089f0;
extern float DAT_145adbfc4;

float FUN_142acdee0()
{
    DAT_145adbfc4 = 1.0f / DAT_1438089f0;
    return 1.0f / DAT_1438089f0;
}
}   // namespace f4m_142acdee0

// @f4 0x142acdf00
namespace f4m_142acdf00 {
extern float DAT_145adbfbc;
extern float DAT_145adbfc0;

void FUN_142acdf00()
{
    DAT_145adbfc0 = DAT_145adbfbc;
}
}   // namespace f4m_142acdf00

// @f4 0x142acdf20
namespace f4m_142acdf20 {
extern float DAT_145adbfb0;
extern float DAT_145adbfb4;

void FUN_142acdf20()
{
    DAT_145adbfb4 = DAT_145adbfb0;
}
}   // namespace f4m_142acdf20

// @f4 0x142acdf40
namespace f4m_142acdf40 {
extern float DAT_145adbfb0;
extern float DAT_145adbfb8;

void FUN_142acdf40()
{
    DAT_145adbfb8 = DAT_145adbfb0;
}
}   // namespace f4m_142acdf40

// @f4 0x142acdf60
namespace f4m_142acdf60 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_1412a6bc0();

uint64_t FUN_142acdf60()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "MainMenu", (void*)&FUN_1412a6bc0, 0);
}
}   // namespace f4m_142acdf60
