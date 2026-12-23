// src/f4staging/f4blk_142a90000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a93010
namespace f4m_142a93010 {
extern float DAT_145a69b38;
extern float DAT_145a69b3c;

void FUN_142a93010()
{
    DAT_145a69b3c = DAT_145a69b38;
}
}   // namespace f4m_142a93010

// @f4 0x142a93030
namespace f4m_142a93030 {
extern float DAT_145a69b38;
extern float DAT_145a69b40;

void FUN_142a93030()
{
    DAT_145a69b40 = DAT_145a69b38;
}
}   // namespace f4m_142a93030

// @f4 0x142a93050
namespace f4m_142a93050 {
extern float DAT_145a69b4c;
extern float DAT_145a69bc0;
extern float DAT_145a69bc4;
extern float DAT_145a69bc8;

void FUN_142a93050()
{
	DAT_145a69bc0 = DAT_145a69b4c;
	DAT_145a69bc4 = DAT_145a69b4c;
	DAT_145a69bc8 = DAT_145a69b4c;
}
}   // namespace f4m_142a93050

// @f4 0x142a93080
namespace f4m_142a93080 {
extern float DAT_143785fec;
extern float DAT_145a69bb0;
extern float DAT_145a69bb4;
extern float DAT_145a69bb8;

void FUN_142a93080()
{
	DAT_145a69bb0 = DAT_143785fec;
	DAT_145a69bb4 = DAT_143785fec;
	DAT_145a69bb8 = DAT_143785fec;
}
}   // namespace f4m_142a93080

// @f4 0x142a930b0
namespace f4m_142a930b0 {
class BSFixedString;

extern BSFixedString DAT_145a69c80;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd41b0();

// src: The initializer's string literal supplies the name.
void InitializeIsActiveFixedString()
{
    FUN_141b41d40(&DAT_145a69c80, "IsActive");
    FUN_142936bcc(FUN_142bd41b0);
}
}   // namespace f4m_142a930b0

// @f4 0x142a930e0
namespace f4m_142a930e0 {
class BSFixedString;

extern BSFixedString DAT_145a69c88;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd41c0();

// src: The initializer's string literal supplies the name.
void InitializeCustomDescFixedString()
{
    FUN_141b41d40(&DAT_145a69c88, "CustomDesc");
    FUN_142936bcc(FUN_142bd41c0);
}
}   // namespace f4m_142a930e0

// @f4 0x142a93110
namespace f4m_142a93110 {
class BSFixedString;

extern BSFixedString DAT_145a69c78;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd41d0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a93110()
{
    FUN_141b41d40(&DAT_145a69c78, "Duration");
    FUN_142936bcc(FUN_142bd41d0);
}
}   // namespace f4m_142a93110

// @f4 0x142a93140
namespace f4m_142a93140 {
class BSFixedString;

extern BSFixedString DAT_145a69c68;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd41e0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a93140()
{
    FUN_141b41d40(&DAT_145a69c68, "Name");
    FUN_142936bcc(FUN_142bd41e0);
}
}   // namespace f4m_142a93140

// @f4 0x142a93170
namespace f4m_142a93170 {
class BSFixedString;

extern BSFixedString DAT_145a69c90;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd41f0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a93170()
{
    FUN_141b41d40(&DAT_145a69c90, "ShowAsPercent");
    FUN_142936bcc(FUN_142bd41f0);
}
}   // namespace f4m_142a93170

// @f4 0x142a931a0
namespace f4m_142a931a0 {
class BSFixedString;

extern BSFixedString DAT_145a69c70;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd4200();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a931a0()
{
    FUN_141b41d40(&DAT_145a69c70, "Value");
    FUN_142936bcc(FUN_142bd4200);
}
}   // namespace f4m_142a931a0

// @f4 0x142a931d0
namespace f4m_142a931d0 {
class BSFixedString;

extern BSFixedString DAT_145a69c50;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4210();

// src: The initializer's string literal supplies the name.
void InitializeSourceFixedString()
{
    FUN_141b41d40(&DAT_145a69c50, "Source");
    FUN_142936bcc(FUN_142bd4210);
}
}   // namespace f4m_142a931d0

// @f4 0x142a93200
namespace f4m_142a93200 {
class BSFixedString;

extern BSFixedString DAT_145a69c58;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd4220();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a93200()
{
    FUN_141b41d40(&DAT_145a69c58, "Type");
    FUN_142936bcc(FUN_142bd4220);
}
}   // namespace f4m_142a93200

// @f4 0x142a93230
namespace f4m_142a93230 {
class BSFixedString;

extern BSFixedString DAT_145a69c60;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4230();

// src: The initializer's string literal supplies the name.
void InitializeEffectsFixedString()
{
    FUN_141b41d40(&DAT_145a69c60, "Effects");
    FUN_142936bcc(FUN_142bd4230);
}
}   // namespace f4m_142a93230

// @f4 0x142a93260
namespace f4m_142a93260 {
class BSFixedString;

extern BSFixedString DAT_145a69c48;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4240();

// src: The initializer's string literal supplies the name.
void InitializeActiveEffectsFixedString()
{
    FUN_141b41d40(&DAT_145a69c48, "ActiveEffects");
    FUN_142936bcc(FUN_142bd4240);
}
}   // namespace f4m_142a93260

// @f4 0x142a93290
namespace f4m_142a93290 {
class BSFixedString;

extern BSFixedString DAT_145a69c20;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4250();

// src: The initializer's string literal supplies the name.
void InitializeBodyFlagsFixedString()
{
    FUN_141b41d40(&DAT_145a69c20, "BodyFlags");
    FUN_142936bcc(FUN_142bd4250);
}
}   // namespace f4m_142a93290

// @f4 0x142a932c0
namespace f4m_142a932c0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145a69c40[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bd4260();

void FUN_142a932c0()
{
    FUN_141b41d40(DAT_145a69c40, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bd4260);
}
}   // namespace f4m_142a932c0

// @f4 0x142a93330
namespace f4m_142a93330 {
class BSFixedString;

extern BSFixedString DAT_145a69bf0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd42d0();

// src: The initializer's string literal supplies the name.
void InitializeHeadConditionFixedString()
{
    FUN_141b41d40(&DAT_145a69bf0, "HeadCondition");
    FUN_142936bcc(FUN_142bd42d0);
}
}   // namespace f4m_142a93330

// @f4 0x142a93360
namespace f4m_142a93360 {
class BSFixedString;

extern BSFixedString DAT_145a69c28;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd42e0();

// src: The initializer's string literal supplies the name.
void InitializeHeadFlagsFixedString()
{
    FUN_141b41d40(&DAT_145a69c28, "HeadFlags");
    FUN_142936bcc(FUN_142bd42e0);
}
}   // namespace f4m_142a93360

// @f4 0x142a933e0
namespace f4m_142a933e0 {
class BSFixedString;

extern BSFixedString DAT_145a69c00;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd42f0();

// src: The initializer's string literal supplies the name.
void InitializeLArmConditionFixedString()
{
    FUN_141b41d40(&DAT_145a69c00, "LArmCondition");
    FUN_142936bcc(FUN_142bd42f0);
}
}   // namespace f4m_142a933e0

// @f4 0x142a93410
namespace f4m_142a93410 {
class BSFixedString;

extern BSFixedString DAT_145a69c10;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4300();

// src: The initializer's string literal supplies the name.
void InitializeLLegConditionFixedString()
{
    FUN_141b41d40(&DAT_145a69c10, "LLegCondition");
    FUN_142936bcc(FUN_142bd4300);
}
}   // namespace f4m_142a93410

// @f4 0x142a93470
namespace f4m_142a93470 {
class BSFixedString;

extern BSFixedString DAT_145a69c08;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4340();

// src: The initializer's string literal supplies the name.
void InitializeRArmConditionFixedString()
{
    FUN_141b41d40(&DAT_145a69c08, "RArmCondition");
    FUN_142936bcc(FUN_142bd4340);
}
}   // namespace f4m_142a93470

// @f4 0x142a934a0
namespace f4m_142a934a0 {
class BSFixedString;

extern BSFixedString DAT_145a69c18;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4350();

// src: The initializer's string literal supplies the name.
void InitializeRLegConditionFixedString()
{
    FUN_141b41d40(&DAT_145a69c18, "RLegCondition");
    FUN_142936bcc(FUN_142bd4350);
}
}   // namespace f4m_142a934a0

// @f4 0x142a934d0
namespace f4m_142a934d0 {
class BSFixedString;

extern BSFixedString DAT_145a69c38;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4360();

// src: The initializer's string literal supplies the name.
void InitializeRadawayCountFixedString()
{
    FUN_141b41d40(&DAT_145a69c38, "RadawayCount");
    FUN_142936bcc(FUN_142bd4360);
}
}   // namespace f4m_142a934d0

// @f4 0x142a93500
namespace f4m_142a93500 {
class BSFixedString;

extern BSFixedString DAT_145a69c30;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4370();

// src: The initializer's string literal supplies the name.
void InitializeStimpakCountFixedString()
{
    FUN_141b41d40(&DAT_145a69c30, "StimpakCount");
    FUN_142936bcc(FUN_142bd4370);
}
}   // namespace f4m_142a93500

// @f4 0x142a93530
namespace f4m_142a93530 {
class BSFixedString;

extern BSFixedString DAT_145a69bf8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4380();

// src: The initializer's string literal supplies the name.
void InitializeTorsoConditionFixedString()
{
    FUN_141b41d40(&DAT_145a69bf8, "TorsoCondition");
    FUN_142936bcc(FUN_142bd4380);
}
}   // namespace f4m_142a93530

// @f4 0x142a93560
namespace f4m_142a93560 {
extern float DAT_145a69bd8;
extern float DAT_142c494e8;
extern float DAT_145a69be4;

void FUN_142a93560()
{
	DAT_145a69be4 = DAT_142c494e8 * DAT_145a69bd8;
}
}   // namespace f4m_142a93560

// @f4 0x142a93580
namespace f4m_142a93580 {
extern float DAT_143786070;
extern float DAT_145a69bd8;

void FUN_142a93580()
{
    DAT_145a69bd8 = DAT_143786070;
}
}   // namespace f4m_142a93580

// @f4 0x142a935a0
namespace f4m_142a935a0 {
extern unsigned char DAT_145a69bd0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a935a0()
{
	FUN_1414a5bf0(DAT_145a69bd0, 0);
}
}   // namespace f4m_142a935a0

// @f4 0x142a935b0
namespace f4m_142a935b0 {
extern float DAT_1437860a4;
extern float DAT_145a69bec;

float FUN_142a935b0()
{
    DAT_145a69bec = 1.0f / DAT_1437860a4;
    return 1.0f / DAT_1437860a4;
}
}   // namespace f4m_142a935b0

// @f4 0x142a935d0
namespace f4m_142a935d0 {
extern float DAT_145a69be4;
extern float DAT_145a69be8;

void FUN_142a935d0()
{
    DAT_145a69be8 = DAT_145a69be4;
}
}   // namespace f4m_142a935d0

// @f4 0x142a935f0
namespace f4m_142a935f0 {
extern float DAT_145a69bd8;
extern float DAT_145a69bdc;

void FUN_142a935f0()
{
    DAT_145a69bdc = DAT_145a69bd8;
}
}   // namespace f4m_142a935f0

// @f4 0x142a93610
namespace f4m_142a93610 {
extern float DAT_145a69bd8;
extern float DAT_145a69be0;

void FUN_142a93610()
{
    DAT_145a69be0 = DAT_145a69bd8;
}
}   // namespace f4m_142a93610

// @f4 0x142a93630
namespace f4m_142a93630 {
extern float DAT_145a69bec;
extern float DAT_145a69cb0;
extern float DAT_145a69cb4;
extern float DAT_145a69cb8;

void FUN_142a93630()
{
	DAT_145a69cb0 = DAT_145a69bec;
	DAT_145a69cb4 = DAT_145a69bec;
	DAT_145a69cb8 = DAT_145a69bec;
}
}   // namespace f4m_142a93630

// @f4 0x142a93660
namespace f4m_142a93660 {
extern float DAT_1437860a4;
extern float DAT_145a69ca0;
extern float DAT_145a69ca4;
extern float DAT_145a69ca8;

void FUN_142a93660()
{
	DAT_145a69ca0 = DAT_1437860a4;
	DAT_145a69ca4 = DAT_1437860a4;
	DAT_145a69ca8 = DAT_1437860a4;
}
}   // namespace f4m_142a93660

// @f4 0x142a93690
namespace f4m_142a93690 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd4390();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a93690() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd4390);
}
}   // namespace f4m_142a93690

// @f4 0x142a936c0
namespace f4m_142a936c0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a936c0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a936c0

// @f4 0x142a936d0
namespace f4m_142a936d0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a936d0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a936d0

// @f4 0x142a93720
namespace f4m_142a93720 {
class BSFixedString;

extern BSFixedString DAT_145a69ce0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd43f0();

// src: The initializer's string literal supplies the name.
void InitializeIsDataUnavailableFixedString()
{
    FUN_141b41d40(&DAT_145a69ce0, "IsDataUnavailable");
    FUN_142936bcc(FUN_142bd43f0);
}
}   // namespace f4m_142a93720

// @f4 0x142a93750
namespace f4m_142a93750 {
class BSFixedString;

extern BSFixedString DAT_145a69d10;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4400();

// src: The initializer's string literal supplies the name.
void InitializeIsInAnimationFixedString()
{
    FUN_141b41d40(&DAT_145a69d10, "IsInAnimation");
    FUN_142936bcc(FUN_142bd4400);
}
}   // namespace f4m_142a93750

// @f4 0x142a93780
namespace f4m_142a93780 {
class BSFixedString;

extern BSFixedString DAT_145a69d28;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4410();

// src: The initializer's string literal supplies the name.
void InitializeIsInAutoVanityFixedString()
{
    FUN_141b41d40(&DAT_145a69d28, "IsInAutoVanity");
    FUN_142936bcc(FUN_142bd4410);
}
}   // namespace f4m_142a93780

// @f4 0x142a937b0
namespace f4m_142a937b0 {
class BSFixedString;

extern BSFixedString DAT_145a69d18;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4420();

// src: The initializer's string literal supplies the name.
void InitializeIsInVatsFixedString()
{
    FUN_141b41d40(&DAT_145a69d18, "IsInVats");
    FUN_142936bcc(FUN_142bd4420);
}
}   // namespace f4m_142a937b0

// @f4 0x142a937e0
namespace f4m_142a937e0 {
class BSFixedString;

extern BSFixedString DAT_145a69d20;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4430();

// src: The initializer's string literal supplies the name.
void InitializeIsInVatsPlaybackFixedString()
{
    FUN_141b41d40(&DAT_145a69d20, "IsInVatsPlayback");
    FUN_142936bcc(FUN_142bd4430);
}
}   // namespace f4m_142a937e0

// @f4 0x142a93810
namespace f4m_142a93810 {
class BSFixedString;

extern BSFixedString DAT_145a69ce8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4440();

// src: The initializer's string literal supplies the name.
void InitializeIsLoadingFixedString()
{
    FUN_141b41d40(&DAT_145a69ce8, "IsLoading");
    FUN_142936bcc(FUN_142bd4440);
}
}   // namespace f4m_142a93810

// @f4 0x142a93840
namespace f4m_142a93840 {
class BSFixedString;

extern BSFixedString DAT_145a69d00;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4450();

// src: The initializer's string literal supplies the name.
void InitializeIsMenuOpenFixedString()
{
    FUN_141b41d40(&DAT_145a69d00, "IsMenuOpen");
    FUN_142936bcc(FUN_142bd4450);
}
}   // namespace f4m_142a93840

// @f4 0x142a93870
namespace f4m_142a93870 {
class BSFixedString;

extern BSFixedString DAT_145a69d08;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4460();

// src: The initializer's string literal supplies the name.
void InitializeIsPipboyNotEquippedFixedString()
{
    FUN_141b41d40(&DAT_145a69d08, "IsPipboyNotEquipped");
    FUN_142936bcc(FUN_142bd4460);
}
}   // namespace f4m_142a93870

// @f4 0x142a938a0
namespace f4m_142a938a0 {
class BSFixedString;

extern BSFixedString DAT_145a69cf0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4470();

// src: The initializer's string literal supplies the name.
void InitializeIsPlayerDeadFixedString()
{
    FUN_141b41d40(&DAT_145a69cf0, "IsPlayerDead");
    FUN_142936bcc(FUN_142bd4470);
}
}   // namespace f4m_142a938a0

// @f4 0x142a938d0
namespace f4m_142a938d0 {
class BSFixedString;

extern BSFixedString DAT_145a69cf8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4480();

// src: The initializer's string literal supplies the name.
void InitializeIsPlayerInDialogueFixedString()
{
    FUN_141b41d40(&DAT_145a69cf8, "IsPlayerInDialogue");
    FUN_142936bcc(FUN_142bd4480);
}
}   // namespace f4m_142a938d0

// @f4 0x142a93900
namespace f4m_142a93900 {
class BSFixedString;

extern BSFixedString DAT_145a69d30;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4490();

// src: The initializer's string literal supplies the name.
void InitializeIsPlayerMovementLockedFixedString()
{
    FUN_141b41d40(&DAT_145a69d30, "IsPlayerMovementLocked");
    FUN_142936bcc(FUN_142bd4490);
}
}   // namespace f4m_142a93900

// @f4 0x142a93930
namespace f4m_142a93930 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_145a69d38;
void FUN_141b41d40(FixedString* destination, const char* text);
void FUN_142bd44a0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142a93930()
{
    FUN_141b41d40(&DAT_145a69d38, "IsPlayerPipboyLocked");
    FUN_142936bcc(FUN_142bd44a0);
}
}   // namespace f4m_142a93930

// @f4 0x142a939b0
namespace f4m_142a939b0 {
class BSFixedString;

extern BSFixedString DAT_145a69d48;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4500();

// src: The initializer's string literal supplies the name.
void InitializeMinigameFormIdsFixedString()
{
    FUN_141b41d40(&DAT_145a69d48, "MinigameFormIds");
    FUN_142936bcc(FUN_142bd4500);
}
}   // namespace f4m_142a939b0

// @f4 0x142a939e0
namespace f4m_142a939e0 {
class BSFixedString;

extern BSFixedString DAT_145a69d40;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4510();

// src: The initializer's string literal supplies the name.
void InitializeEffectColorFixedString()
{
    FUN_141b41d40(&DAT_145a69d40, "EffectColor");
    FUN_142936bcc(FUN_142bd4510);
}
}   // namespace f4m_142a939e0

// @f4 0x142a93a10
namespace f4m_142a93a10 {
extern float DAT_145a69ccc;
extern float DAT_142c494e8;
extern float DAT_145a69cd8;

void FUN_142a93a10()
{
	DAT_145a69cd8 = DAT_142c494e8 * DAT_145a69ccc;
}
}   // namespace f4m_142a93a10

// @f4 0x142a93a30
namespace f4m_142a93a30 {
extern float DAT_1437860f0;
extern float DAT_145a69ccc;

void FUN_142a93a30()
{
    DAT_145a69ccc = DAT_1437860f0;
}
}   // namespace f4m_142a93a30

// @f4 0x142a93a50
namespace f4m_142a93a50 {
extern unsigned char DAT_145a69cc0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a93a50()
{
	FUN_1414a5bf0(DAT_145a69cc0, 0);
}
}   // namespace f4m_142a93a50

// @f4 0x142a93a60
namespace f4m_142a93a60 {
extern float DAT_1437860f8;
extern float DAT_145a69cc8;

float FUN_142a93a60()
{
    DAT_145a69cc8 = 1.0f / DAT_1437860f8;
    return 1.0f / DAT_1437860f8;
}
}   // namespace f4m_142a93a60

// @f4 0x142a93a80
namespace f4m_142a93a80 {
extern float DAT_145a69cd8;
extern float DAT_145a69cdc;

void FUN_142a93a80()
{
    DAT_145a69cdc = DAT_145a69cd8;
}
}   // namespace f4m_142a93a80

// @f4 0x142a93aa0
namespace f4m_142a93aa0 {
extern float DAT_145a69ccc;
extern float DAT_145a69cd0;

void FUN_142a93aa0()
{
    DAT_145a69cd0 = DAT_145a69ccc;
}
}   // namespace f4m_142a93aa0

// @f4 0x142a93ac0
namespace f4m_142a93ac0 {
extern float DAT_145a69ccc;
extern float DAT_145a69cd4;

void FUN_142a93ac0()
{
    DAT_145a69cd4 = DAT_145a69ccc;
}
}   // namespace f4m_142a93ac0

// @f4 0x142a93ae0
namespace f4m_142a93ae0 {
extern float DAT_145a69cc8;
extern float DAT_145a69d60;
extern float DAT_145a69d64;
extern float DAT_145a69d68;

void FUN_142a93ae0()
{
	DAT_145a69d60 = DAT_145a69cc8;
	DAT_145a69d64 = DAT_145a69cc8;
	DAT_145a69d68 = DAT_145a69cc8;
}
}   // namespace f4m_142a93ae0

// @f4 0x142a93b10
namespace f4m_142a93b10 {
extern float DAT_1437860f8;
extern float DAT_145a69d50;
extern float DAT_145a69d54;
extern float DAT_145a69d58;

void FUN_142a93b10()
{
	DAT_145a69d50 = DAT_1437860f8;
	DAT_145a69d54 = DAT_1437860f8;
	DAT_145a69d58 = DAT_1437860f8;
}
}   // namespace f4m_142a93b10

// @f4 0x142a93b40
namespace f4m_142a93b40 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd4520();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a93b40() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd4520);
}
}   // namespace f4m_142a93b40

// @f4 0x142a93b70
namespace f4m_142a93b70 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a93b70()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a93b70

// @f4 0x142a93b80
namespace f4m_142a93b80 {
class BSFixedString;

extern BSFixedString DAT_145a69dc0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4580();

// src: The initializer's string literal supplies the name.
void InitializeMapMarkerIDFixedString()
{
    FUN_141b41d40(&DAT_145a69dc0, "mapMarkerID");
    FUN_142936bcc(FUN_142bd4580);
}
}   // namespace f4m_142a93b80

// @f4 0x142a93be0
namespace f4m_142a93be0 {
class BSFixedString;

extern BSFixedString DAT_145a69dd0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd45c0();

// src: The initializer's string literal supplies the name.
void InitializeOwnedFixedString()
{
    FUN_141b41d40(&DAT_145a69dd0, "owned");
    FUN_142936bcc(FUN_142bd45c0);
}
}   // namespace f4m_142a93be0

// @f4 0x142a93c10
namespace f4m_142a93c10 {
class BSFixedString;

extern BSFixedString DAT_145a69db8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd45d0();

// src: The initializer's string literal supplies the name.
void InitializeRaiderFixedString()
{
    FUN_141b41d40(&DAT_145a69db8, "raider");
    FUN_142936bcc(FUN_142bd45d0);
}
}   // namespace f4m_142a93c10

// @f4 0x142a93c40
namespace f4m_142a93c40 {
class BSFixedString;

extern BSFixedString DAT_145a69db0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd45e0();

// src: The initializer's string literal supplies the name.
void InitializeRatingFixedString()
{
    FUN_141b41d40(&DAT_145a69db0, "rating");
    FUN_142936bcc(FUN_142bd45e0);
}
}   // namespace f4m_142a93c40

// @f4 0x142a93c70
namespace f4m_142a93c70 {
class BSFixedString;

extern BSFixedString DAT_145a69da0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd45f0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a93c70()
{
    FUN_141b41d40(&DAT_145a69da0, "text");
    FUN_142936bcc(FUN_142bd45f0);
}
}   // namespace f4m_142a93c70

// @f4 0x142a93ca0
namespace f4m_142a93ca0 {
class BSFixedString;

extern BSFixedString DAT_145a69da8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd4600();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a93ca0()
{
    FUN_141b41d40(&DAT_145a69da8, "value");
    FUN_142936bcc(FUN_142bd4600);
}
}   // namespace f4m_142a93ca0

// @f4 0x142a93cd0
namespace f4m_142a93cd0 {
class BSFixedString;

extern BSFixedString DAT_145a69dc8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4610();

// src: The initializer's string literal supplies the name.
void InitializeWorkshopDataFixedString()
{
    FUN_141b41d40(&DAT_145a69dc8, "workshopData");
    FUN_142936bcc(FUN_142bd4610);
}
}   // namespace f4m_142a93cd0

// @f4 0x142a93d00
namespace f4m_142a93d00 {
extern float DAT_145a69d88;
extern float DAT_142c494e8;
extern float DAT_145a69d94;

void FUN_142a93d00()
{
	DAT_145a69d94 = DAT_142c494e8 * DAT_145a69d88;
}
}   // namespace f4m_142a93d00

// @f4 0x142a93d20
namespace f4m_142a93d20 {
extern float DAT_143786160;
extern float DAT_145a69d88;

void FUN_142a93d20()
{
    DAT_145a69d88 = DAT_143786160;
}
}   // namespace f4m_142a93d20

// @f4 0x142a93d40
namespace f4m_142a93d40 {
extern unsigned char DAT_145a69d80[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a93d40()
{
	FUN_1414a5bf0(DAT_145a69d80, 0);
}
}   // namespace f4m_142a93d40

// @f4 0x142a93d50
namespace f4m_142a93d50 {
extern float DAT_143786194;
extern float DAT_145a69d9c;

float FUN_142a93d50()
{
    DAT_145a69d9c = 1.0f / DAT_143786194;
    return 1.0f / DAT_143786194;
}
}   // namespace f4m_142a93d50

// @f4 0x142a93d70
namespace f4m_142a93d70 {
extern float DAT_145a69d94;
extern float DAT_145a69d98;

void FUN_142a93d70()
{
    DAT_145a69d98 = DAT_145a69d94;
}
}   // namespace f4m_142a93d70

// @f4 0x142a93d90
namespace f4m_142a93d90 {
extern float DAT_145a69d88;
extern float DAT_145a69d8c;

void FUN_142a93d90()
{
    DAT_145a69d8c = DAT_145a69d88;
}
}   // namespace f4m_142a93d90

// @f4 0x142a93db0
namespace f4m_142a93db0 {
extern float DAT_145a69d88;
extern float DAT_145a69d90;

void FUN_142a93db0()
{
    DAT_145a69d90 = DAT_145a69d88;
}
}   // namespace f4m_142a93db0

// @f4 0x142a93dd0
namespace f4m_142a93dd0 {
extern float DAT_145a69d9c;
extern float DAT_145a69df0;
extern float DAT_145a69df4;
extern float DAT_145a69df8;

void FUN_142a93dd0()
{
	DAT_145a69df0 = DAT_145a69d9c;
	DAT_145a69df4 = DAT_145a69d9c;
	DAT_145a69df8 = DAT_145a69d9c;
}
}   // namespace f4m_142a93dd0

// @f4 0x142a93e00
namespace f4m_142a93e00 {
extern float DAT_143786194;
extern float DAT_145a69de0;
extern float DAT_145a69de4;
extern float DAT_145a69de8;

void FUN_142a93e00()
{
	DAT_145a69de0 = DAT_143786194;
	DAT_145a69de4 = DAT_143786194;
	DAT_145a69de8 = DAT_143786194;
}
}   // namespace f4m_142a93e00

// @f4 0x142a93e30
namespace f4m_142a93e30 {
class BSFixedString;

extern BSFixedString DAT_145a69e10;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd4620();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a93e30()
{
    FUN_141b41d40(&DAT_145a69e10, "active");
    FUN_142936bcc(FUN_142bd4620);
}
}   // namespace f4m_142a93e30

// @f4 0x142a93e60
namespace f4m_142a93e60 {
class BSFixedString;

extern BSFixedString DAT_145a69e08;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4630();

// src: The initializer's string literal supplies the name.
void InitializeFrequencyFixedString()
{
    FUN_141b41d40(&DAT_145a69e08, "frequency");
    FUN_142936bcc(FUN_142bd4630);
}
}   // namespace f4m_142a93e60

// @f4 0x142a93e90
namespace f4m_142a93e90 {
class BSFixedString;

extern BSFixedString DAT_145a69e18;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4640();

// src: The initializer's string literal supplies the name.
void InitializeInRangeFixedString()
{
    FUN_141b41d40(&DAT_145a69e18, "inRange");
    FUN_142936bcc(FUN_142bd4640);
}
}   // namespace f4m_142a93e90

// @f4 0x142a93ec0
namespace f4m_142a93ec0 {
class BSFixedString;

extern BSFixedString DAT_145a69e00;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd4650();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a93ec0()
{
    FUN_141b41d40(&DAT_145a69e00, "text");
    FUN_142936bcc(FUN_142bd4650);
}
}   // namespace f4m_142a93ec0

// @f4 0x142a93f80
namespace f4m_142a93f80 {
extern float DAT_145a69e28;
extern float DAT_142c494e8;
extern float DAT_145a69e34;

void FUN_142a93f80()
{
	DAT_145a69e34 = DAT_142c494e8 * DAT_145a69e28;
}
}   // namespace f4m_142a93f80

// @f4 0x142a93fa0
namespace f4m_142a93fa0 {
extern float DAT_143786200;
extern float DAT_145a69e28;

void FUN_142a93fa0()
{
    DAT_145a69e28 = DAT_143786200;
}
}   // namespace f4m_142a93fa0

// @f4 0x142a93fc0
namespace f4m_142a93fc0 {
extern unsigned char DAT_145a69e20[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a93fc0()
{
	FUN_1414a5bf0(DAT_145a69e20, 0);
}
}   // namespace f4m_142a93fc0

// @f4 0x142a93fd0
namespace f4m_142a93fd0 {
// Registrar instance for the ABSORB active effect. // src: PDB 1.10.155
extern unsigned char DAT_145a69e40[];

// AbsorbEffect::Instantiate // src: PDB 1.10.155
extern void FUN_140c4c8c0();

// ValueModifierEffect::CheckTarget // src: PDB 1.10.155
extern void FUN_140c8aa70();

typedef void (*EffectCallback)();

// ActiveEffectFactory::AutoAERegistrar::AutoAERegistrar // src: PDB 1.10.155
extern void* FUN_140c6b080(void* registrar, int effectId,
                           EffectCallback instantiate, void* unused,
                           EffectCallback checkTarget);

// Dynamic initializer for the ABSORB effect registrar. // src: PDB 1.10.155
void* FUN_142a93fd0()
{
    return FUN_140c6b080(&DAT_145a69e40, 4, FUN_140c4c8c0, nullptr,
                         FUN_140c8aa70);
}
}   // namespace f4m_142a93fd0
