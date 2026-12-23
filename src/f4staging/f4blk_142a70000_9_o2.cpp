// src/f4staging/f4blk_142a70000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x142a79000
namespace f4m_142a79000 {
extern float DAT_145a60b88;
extern float DAT_145a60b90;

void FUN_142a79000()
{
    DAT_145a60b90 = DAT_145a60b88;
}
}   // namespace f4m_142a79000

// @f4 0x142a79020
namespace f4m_142a79020 {
extern float DAT_145a60b9c;
extern float DAT_145a60bb0;
extern float DAT_145a60bb4;
extern float DAT_145a60bb8;

void FUN_142a79020()
{
	DAT_145a60bb0 = DAT_145a60b9c;
	DAT_145a60bb4 = DAT_145a60b9c;
	DAT_145a60bb8 = DAT_145a60b9c;
}
}   // namespace f4m_142a79020

// @f4 0x142a79050
namespace f4m_142a79050 {
extern float DAT_14375fda4;
extern float DAT_145a60ba0;
extern float DAT_145a60ba4;
extern float DAT_145a60ba8;

void FUN_142a79050()
{
	DAT_145a60ba0 = DAT_14375fda4;
	DAT_145a60ba4 = DAT_14375fda4;
	DAT_145a60ba8 = DAT_14375fda4;
}
}   // namespace f4m_142a79050

// @f4 0x142a79080
namespace f4m_142a79080 {
class BSFixedString;

extern BSFixedString DAT_145a60c38;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc84a0();

// src: The initializer's string literal supplies the name.
void InitializeHdtFlashMeterFixedString()
{
    FUN_141b41d40(&DAT_145a60c38, "HDT_FLASH_METER");
    FUN_142936bcc(FUN_142bc84a0);
}
}   // namespace f4m_142a79080

// @f4 0x142a790b0
namespace f4m_142a790b0 {
class BSFixedString;

extern BSFixedString DAT_145a60c28;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc84b0();

// src: The initializer's string literal supplies the name.
void InitializeHdtHideMeterFixedString()
{
    FUN_141b41d40(&DAT_145a60c28, "HDT_HIDE_METER");
    FUN_142936bcc(FUN_142bc84b0);
}
}   // namespace f4m_142a790b0

// @f4 0x142a790e0
namespace f4m_142a790e0 {
class BSFixedString;

extern BSFixedString DAT_145a60c58;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc84c0();

// src: The initializer's string literal supplies the name.
void InitializeHdtHideStealthMeterFixedString()
{
    FUN_141b41d40(&DAT_145a60c58, "HDT_HIDE_STEALTH_METER");
    FUN_142936bcc(FUN_142bc84c0);
}
}   // namespace f4m_142a790e0

// @f4 0x142a79110
namespace f4m_142a79110 {
class BSFixedString;

extern BSFixedString DAT_145a60c08;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc84d0();

// src: The initializer's string literal supplies the name.
void InitializeHdtHideSubtitleFixedString()
{
    FUN_141b41d40(&DAT_145a60c08, "HDT_HIDE_SUBTITLE");
    FUN_142936bcc(FUN_142bc84d0);
}
}   // namespace f4m_142a79110

// @f4 0x142a79140
namespace f4m_142a79140 {
extern unsigned char DAT_145a60bc0[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc84e0();

void FUN_142a79140()
{
    FUN_141b41ca0(DAT_145a60bc0);
    FUN_142936bcc(FUN_142bc84e0);
}
}   // namespace f4m_142a79140

// @f4 0x142a79160
namespace f4m_142a79160 {
class BSFixedString;

extern BSFixedString DAT_145a60c40;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc84f0();

// src: The initializer's string literal supplies the name.
void InitializeHdtLocationDiscoveredFixedString()
{
    FUN_141b41d40(&DAT_145a60c40, "HDT_LOCATION_DISCOVERED");
    FUN_142936bcc(FUN_142bc84f0);
}
}   // namespace f4m_142a79160

// @f4 0x142a79190
namespace f4m_142a79190 {
class BSFixedString;

extern BSFixedString DAT_145a60be0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc8500();

// src: The initializer's string literal supplies the name.
void InitializeHdtObjectiveAddedFixedString()
{
    FUN_141b41d40(&DAT_145a60be0, "HDT_OBJECTIVE_ADDED");
    FUN_142936bcc(FUN_142bc8500);
}
}   // namespace f4m_142a79190

// @f4 0x142a791c0
namespace f4m_142a791c0 {
class BSFixedString;

extern BSFixedString DAT_145a60be8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc8510();

// src: The initializer's string literal supplies the name.
void InitializeHdtObjectiveCompletedFixedString()
{
    FUN_141b41d40(&DAT_145a60be8, "HDT_OBJECTIVE_COMPLETED");
    FUN_142936bcc(FUN_142bc8510);
}
}   // namespace f4m_142a791c0

// @f4 0x142a791f0
namespace f4m_142a791f0 {
class BSFixedString;

extern BSFixedString DAT_145a60bf0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc8520();

// src: The initializer's string literal supplies the name.
void InitializeHdtObjectiveFailedFixedString()
{
    FUN_141b41d40(&DAT_145a60bf0, "HDT_OBJECTIVE_FAILED");
    FUN_142936bcc(FUN_142bc8520);
}
}   // namespace f4m_142a791f0

// @f4 0x142a79220
namespace f4m_142a79220 {
class BSFixedString;

extern BSFixedString DAT_145a60bc8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc8530();

// src: The initializer's string literal supplies the name.
void InitializeHdtQuestAddedFixedString()
{
    FUN_141b41d40(&DAT_145a60bc8, "HDT_QUEST_ADDED");
    FUN_142936bcc(FUN_142bc8530);
}
}   // namespace f4m_142a79220

// @f4 0x142a79250
namespace f4m_142a79250 {
class BSFixedString;

extern BSFixedString DAT_145a60bd0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc8540();

// src: The initializer's string literal supplies the name.
void InitializeHdtQuestCompletedFixedString()
{
    FUN_141b41d40(&DAT_145a60bd0, "HDT_QUEST_COMPLETED");
    FUN_142936bcc(FUN_142bc8540);
}
}   // namespace f4m_142a79250

// @f4 0x142a79280
namespace f4m_142a79280 {
struct FixedString { const char* text; };
extern FixedString DAT_145a60bd8;
void FUN_141b41d40(FixedString* string, const char* text);

void FUN_142bc8550();
int FUN_142936bcc(void (*cleanup)());

int FUN_142a79280()
{
    FUN_141b41d40(&DAT_145a60bd8, "HDT_QUEST_FAILED");
    return FUN_142936bcc(FUN_142bc8550);
}
}   // namespace f4m_142a79280

// @f4 0x142a792b0
namespace f4m_142a792b0 {
class BSFixedString;

extern BSFixedString DAT_145a60c30;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc8560();

// src: The initializer's string literal supplies the name.
void InitializeHdtRefreshMetersFixedString()
{
    FUN_141b41d40(&DAT_145a60c30, "HDT_REFRESH_METERS");
    FUN_142936bcc(FUN_142bc8560);
}
}   // namespace f4m_142a792b0

// @f4 0x142a792e0
namespace f4m_142a792e0 {
class BSFixedString;

extern BSFixedString DAT_145a60c20;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc8570();

// src: The initializer's string literal supplies the name.
void InitializeHdtSetForceShowMeterFixedString()
{
    FUN_141b41d40(&DAT_145a60c20, "HDT_SET_FORCE_SHOW_METER");
    FUN_142936bcc(FUN_142bc8570);
}
}   // namespace f4m_142a792e0

// @f4 0x142a79310
namespace f4m_142a79310 {
class BSFixedString;

extern BSFixedString DAT_145a60bf8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc8580();

// src: The initializer's string literal supplies the name.
void InitializeHdtSetModeFixedString()
{
    FUN_141b41d40(&DAT_145a60bf8, "HDT_SET_MODE");
    FUN_142936bcc(FUN_142bc8580);
}
}   // namespace f4m_142a79310

// @f4 0x142a79340
namespace f4m_142a79340 {
class BSFixedString;

extern BSFixedString DAT_145a60c18;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc8590();

// src: The initializer's string literal supplies the name.
void InitializeHdtShowHitMarkerFixedString()
{
    FUN_141b41d40(&DAT_145a60c18, "HDT_SHOW_HIT_MARKER");
    FUN_142936bcc(FUN_142bc8590);
}
}   // namespace f4m_142a79340

// @f4 0x142a79370
namespace f4m_142a79370 {
class BSFixedString;

extern BSFixedString DAT_145a60c48;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc85a0();

// src: The initializer's string literal supplies the name.
void InitializeHdtShowLocationFixedString()
{
    FUN_141b41d40(&DAT_145a60c48, "HDT_SHOW_LOCATION");
    FUN_142936bcc(FUN_142bc85a0);
}
}   // namespace f4m_142a79370

// @f4 0x142a793a0
namespace f4m_142a793a0 {
class BSFixedString;

extern BSFixedString DAT_145a60c50;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc85b0();

// src: The initializer's string literal supplies the name.
void InitializeHdtShowStealthMeterFixedString()
{
    FUN_141b41d40(&DAT_145a60c50, "HDT_SHOW_STEALTH_METER");
    FUN_142936bcc(FUN_142bc85b0);
}
}   // namespace f4m_142a793a0

// @f4 0x142a793d0
namespace f4m_142a793d0 {
class BSFixedString;

extern BSFixedString DAT_145a60c00;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc85c0();

// src: The initializer's string literal supplies the name.
void InitializeHdtShowSubtitleFixedString()
{
    FUN_141b41d40(&DAT_145a60c00, "HDT_SHOW_SUBTITLE");
    FUN_142936bcc(FUN_142bc85c0);
}
}   // namespace f4m_142a793d0

// @f4 0x142a79400
namespace f4m_142a79400 {
class BSFixedString;

extern BSFixedString DAT_145a60c10;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc85d0();

// src: The initializer's string literal supplies the name.
void InitializeHdtUpdateHudOpacityFixedString()
{
    FUN_141b41d40(&DAT_145a60c10, "HDT_UPDATE_HUD_OPACITY");
    FUN_142936bcc(FUN_142bc85d0);
}
}   // namespace f4m_142a79400

// @f4 0x142a794f0
namespace f4m_142a794f0 {
extern float DAT_145a60c68;
extern float DAT_142c494e8;
extern float DAT_145a60c74;

void FUN_142a794f0()
{
	DAT_145a60c74 = DAT_142c494e8 * DAT_145a60c68;
}
}   // namespace f4m_142a794f0

// @f4 0x142a79510
namespace f4m_142a79510 {
extern float DAT_14375fdd8;
extern float DAT_145a60c68;

void FUN_142a79510()
{
    DAT_145a60c68 = DAT_14375fdd8;
}
}   // namespace f4m_142a79510

// @f4 0x142a79530
namespace f4m_142a79530 {
extern unsigned char DAT_145a60c60[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a79530()
{
	FUN_1414a5bf0(DAT_145a60c60, 0);
}
}   // namespace f4m_142a79530

// @f4 0x142a79540
namespace f4m_142a79540 {
extern float DAT_14375fe0c;
extern float DAT_145a60c7c;

float FUN_142a79540()
{
    DAT_145a60c7c = 1.0f / DAT_14375fe0c;
    return 1.0f / DAT_14375fe0c;
}
}   // namespace f4m_142a79540

// @f4 0x142a79560
namespace f4m_142a79560 {
extern float DAT_145a60c74;
extern float DAT_145a60c78;

void FUN_142a79560()
{
    DAT_145a60c78 = DAT_145a60c74;
}
}   // namespace f4m_142a79560

// @f4 0x142a79580
namespace f4m_142a79580 {
extern float DAT_145a60c68;
extern float DAT_145a60c6c;

void FUN_142a79580()
{
    DAT_145a60c6c = DAT_145a60c68;
}
}   // namespace f4m_142a79580

// @f4 0x142a795a0
namespace f4m_142a795a0 {
extern float DAT_145a60c68;
extern float DAT_145a60c70;

void FUN_142a795a0()
{
    DAT_145a60c70 = DAT_145a60c68;
}
}   // namespace f4m_142a795a0

// @f4 0x142a795c0
namespace f4m_142a795c0 {
extern float DAT_145a60c7c;
extern float DAT_145a60c90;
extern float DAT_145a60c94;
extern float DAT_145a60c98;

void FUN_142a795c0()
{
	DAT_145a60c90 = DAT_145a60c7c;
	DAT_145a60c94 = DAT_145a60c7c;
	DAT_145a60c98 = DAT_145a60c7c;
}
}   // namespace f4m_142a795c0

// @f4 0x142a795f0
namespace f4m_142a795f0 {
extern const float DAT_14375fe0c;

extern NiPoint3 DAT_145a60c80;

// src: reasoned name (static initializer: sets all three components of a global point to one constant)
void InitUniformPointGlobal()
{
    DAT_145a60c80.x = DAT_14375fe0c;
    DAT_145a60c80.y = DAT_14375fe0c;
    DAT_145a60c80.z = DAT_14375fe0c;
}
}   // namespace f4m_142a795f0

// @f4 0x142a79620
namespace f4m_142a79620 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc8670();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a79620() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc8670);
}
}   // namespace f4m_142a79620

// @f4 0x142a79650
namespace f4m_142a79650 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a79650()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a79650

// @f4 0x142a79660
namespace f4m_142a79660 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a79660()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a79660

// @f4 0x142a796b0
namespace f4m_142a796b0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc86d0;

void FUN_142a796b0()
{
    FUN_142936bcc(&DAT_142bc86d0);
}
}   // namespace f4m_142a796b0

// @f4 0x142a796c0
namespace f4m_142a796c0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc86e0;

void FUN_142a796c0()
{
    FUN_142936bcc(&DAT_142bc86e0);
}
}   // namespace f4m_142a796c0

// @f4 0x142a796d0
namespace f4m_142a796d0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc86f0;

void FUN_142a796d0()
{
    FUN_142936bcc(&DAT_142bc86f0);
}
}   // namespace f4m_142a796d0

// @f4 0x142a796e0
namespace f4m_142a796e0 {
extern float DAT_145a60ca8;
extern float DAT_142c494e8;
extern float DAT_145a60cb4;

void FUN_142a796e0()
{
	DAT_145a60cb4 = DAT_142c494e8 * DAT_145a60ca8;
}
}   // namespace f4m_142a796e0

// @f4 0x142a79700
namespace f4m_142a79700 {
extern float DAT_14375fe54;
extern float DAT_145a60ca8;

void FUN_142a79700()
{
    DAT_145a60ca8 = DAT_14375fe54;
}
}   // namespace f4m_142a79700

// @f4 0x142a79720
namespace f4m_142a79720 {
extern unsigned char DAT_145a60ca0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a79720()
{
	FUN_1414a5bf0(DAT_145a60ca0, 0);
}
}   // namespace f4m_142a79720

// @f4 0x142a79730
namespace f4m_142a79730 {
extern float DAT_14375fe88;
extern float DAT_145a60cbc;

float FUN_142a79730()
{
    DAT_145a60cbc = 1.0f / DAT_14375fe88;
    return 1.0f / DAT_14375fe88;
}
}   // namespace f4m_142a79730

// @f4 0x142a797c0
namespace f4m_142a797c0 {
extern float DAT_145a60cb4;
extern float DAT_145a60cb8;

void FUN_142a797c0()
{
    DAT_145a60cb8 = DAT_145a60cb4;
}
}   // namespace f4m_142a797c0

// @f4 0x142a797e0
namespace f4m_142a797e0 {
extern float DAT_145a60ca8;
extern float DAT_145a60cac;

void FUN_142a797e0()
{
    DAT_145a60cac = DAT_145a60ca8;
}
}   // namespace f4m_142a797e0

// @f4 0x142a79800
namespace f4m_142a79800 {
extern float DAT_145a60ca8;
extern float DAT_145a60cb0;

void FUN_142a79800()
{
    DAT_145a60cb0 = DAT_145a60ca8;
}
}   // namespace f4m_142a79800

// @f4 0x142a79820
namespace f4m_142a79820 {
extern float DAT_145a60cbc;
extern float DAT_145a60cd0;
extern float DAT_145a60cd4;
extern float DAT_145a60cd8;

void FUN_142a79820()
{
	DAT_145a60cd0 = DAT_145a60cbc;
	DAT_145a60cd4 = DAT_145a60cbc;
	DAT_145a60cd8 = DAT_145a60cbc;
}
}   // namespace f4m_142a79820

// @f4 0x142a79850
namespace f4m_142a79850 {
extern float DAT_14375fe88;
extern float DAT_145a60cc0;
extern float DAT_145a60cc4;
extern float DAT_145a60cc8;

void FUN_142a79850()
{
	DAT_145a60cc0 = DAT_14375fe88;
	DAT_145a60cc4 = DAT_14375fe88;
	DAT_145a60cc8 = DAT_14375fe88;
}
}   // namespace f4m_142a79850

// @f4 0x142a79880
namespace f4m_142a79880 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc87a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a79880() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc87a0);
}
}   // namespace f4m_142a79880

// @f4 0x142a798b0
namespace f4m_142a798b0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a798b0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a798b0

// @f4 0x142a798c0
namespace f4m_142a798c0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a798c0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a798c0

// @f4 0x142a79910
namespace f4m_142a79910 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8800;

void FUN_142a79910()
{
    FUN_142936bcc(&DAT_142bc8800);
}
}   // namespace f4m_142a79910

// @f4 0x142a79920
namespace f4m_142a79920 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8810;

void FUN_142a79920()
{
    FUN_142936bcc(&DAT_142bc8810);
}
}   // namespace f4m_142a79920

// @f4 0x142a79930
namespace f4m_142a79930 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8820;

void FUN_142a79930()
{
    FUN_142936bcc(&DAT_142bc8820);
}
}   // namespace f4m_142a79930

// @f4 0x142a79940
namespace f4m_142a79940 {
extern float DAT_145a60e3c;
extern float DAT_142c494e8;
extern float DAT_145a60e48;

void FUN_142a79940()
{
	DAT_145a60e48 = DAT_142c494e8 * DAT_145a60e3c;
}
}   // namespace f4m_142a79940

// @f4 0x142a79960
namespace f4m_142a79960 {
extern float DAT_1437606f0;
extern float DAT_145a60e3c;

void FUN_142a79960()
{
    DAT_145a60e3c = DAT_1437606f0;
}
}   // namespace f4m_142a79960

// @f4 0x142a79980
namespace f4m_142a79980 {
extern unsigned char DAT_145a60e30[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a79980()
{
	FUN_1414a5bf0(DAT_145a60e30, 0);
}
}   // namespace f4m_142a79980

// @f4 0x142a79990
namespace f4m_142a79990 {
extern float DAT_1437606f8;
extern float DAT_145a60e38;

float FUN_142a79990()
{
    DAT_145a60e38 = 1.0f / DAT_1437606f8;
    return 1.0f / DAT_1437606f8;
}
}   // namespace f4m_142a79990

// @f4 0x142a799b0
namespace f4m_142a799b0 {
extern float DAT_145a60e48;
extern float DAT_145a60e4c;

void FUN_142a799b0()
{
    DAT_145a60e4c = DAT_145a60e48;
}
}   // namespace f4m_142a799b0

// @f4 0x142a799d0
namespace f4m_142a799d0 {
extern float DAT_145a60e3c;
extern float DAT_145a60e40;

void FUN_142a799d0()
{
    DAT_145a60e40 = DAT_145a60e3c;
}
}   // namespace f4m_142a799d0

// @f4 0x142a799f0
namespace f4m_142a799f0 {
extern float DAT_145a60e3c;
extern float DAT_145a60e44;

void FUN_142a799f0()
{
    DAT_145a60e44 = DAT_145a60e3c;
}
}   // namespace f4m_142a799f0

// @f4 0x142a79a70
namespace f4m_142a79a70 {
extern float DAT_145a60e38;
extern float DAT_145a60e60;
extern float DAT_145a60e64;
extern float DAT_145a60e68;

void FUN_142a79a70()
{
	DAT_145a60e60 = DAT_145a60e38;
	DAT_145a60e64 = DAT_145a60e38;
	DAT_145a60e68 = DAT_145a60e38;
}
}   // namespace f4m_142a79a70

// @f4 0x142a79aa0
namespace f4m_142a79aa0 {
extern float DAT_1437606f8;
extern float DAT_145a60e50;
extern float DAT_145a60e54;
extern float DAT_145a60e58;

void FUN_142a79aa0()
{
	DAT_145a60e50 = DAT_1437606f8;
	DAT_145a60e54 = DAT_1437606f8;
	DAT_145a60e58 = DAT_1437606f8;
}
}   // namespace f4m_142a79aa0

// @f4 0x142a79ad0
namespace f4m_142a79ad0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc8870();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a79ad0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc8870);
}
}   // namespace f4m_142a79ad0

// @f4 0x142a79b00
namespace f4m_142a79b00 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a79b00()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a79b00

// @f4 0x142a79b10
namespace f4m_142a79b10 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a79b10()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a79b10

// @f4 0x142a79b60
namespace f4m_142a79b60 {
void FUN_142936bcc(void* object);
extern char DAT_142bc88d0;

void FUN_142a79b60()
{
    FUN_142936bcc(&DAT_142bc88d0);
}
}   // namespace f4m_142a79b60

// @f4 0x142a79b70
namespace f4m_142a79b70 {
void FUN_142936bcc(void* object);
extern char DAT_142bc88e0;

void FUN_142a79b70()
{
    FUN_142936bcc(&DAT_142bc88e0);
}
}   // namespace f4m_142a79b70

// @f4 0x142a79b80
namespace f4m_142a79b80 {
extern unsigned char DAT_145a60fd8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a79b80()
{
	FUN_1414a5bf0(DAT_145a60fd8, 0);
}
}   // namespace f4m_142a79b80

// @f4 0x142a79cb0
namespace f4m_142a79cb0 {
extern unsigned char DAT_145a610c8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a79cb0()
{
	FUN_1414a5bf0(DAT_145a610c8, 0);
}
}   // namespace f4m_142a79cb0

// @f4 0x142a79de0
namespace f4m_142a79de0 {
extern float DAT_145a610d8;
extern float DAT_142c494e8;
extern float DAT_145a610e4;

void FUN_142a79de0()
{
	DAT_145a610e4 = DAT_142c494e8 * DAT_145a610d8;
}
}   // namespace f4m_142a79de0

// @f4 0x142a79e00
namespace f4m_142a79e00 {
extern float DAT_143761c38;
extern float DAT_145a610d8;

void FUN_142a79e00()
{
    DAT_145a610d8 = DAT_143761c38;
}
}   // namespace f4m_142a79e00

// @f4 0x142a79e20
namespace f4m_142a79e20 {
extern unsigned char DAT_145a610d0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a79e20()
{
	FUN_1414a5bf0(DAT_145a610d0, 0);
}
}   // namespace f4m_142a79e20

// @f4 0x142a79e90
namespace f4m_142a79e90 {
extern float DAT_143761c6c;
extern float DAT_145a610ec;

float FUN_142a79e90()
{
    DAT_145a610ec = 1.0f / DAT_143761c6c;
    return 1.0f / DAT_143761c6c;
}
}   // namespace f4m_142a79e90

// @f4 0x142a79eb0
namespace f4m_142a79eb0 {
extern float DAT_145a610e4;
extern float DAT_145a610e8;

void FUN_142a79eb0()
{
    DAT_145a610e8 = DAT_145a610e4;
}
}   // namespace f4m_142a79eb0

// @f4 0x142a79ed0
namespace f4m_142a79ed0 {
extern float DAT_145a610d8;
extern float DAT_145a610dc;

void FUN_142a79ed0()
{
    DAT_145a610dc = DAT_145a610d8;
}
}   // namespace f4m_142a79ed0

// @f4 0x142a79ef0
namespace f4m_142a79ef0 {
extern float DAT_145a610d8;
extern float DAT_145a610e0;

void FUN_142a79ef0()
{
    DAT_145a610e0 = DAT_145a610d8;
}
}   // namespace f4m_142a79ef0

// @f4 0x142a79f10
namespace f4m_142a79f10 {
extern float DAT_145a610ec;
extern float DAT_145a61100;
extern float DAT_145a61104;
extern float DAT_145a61108;

void FUN_142a79f10()
{
	DAT_145a61100 = DAT_145a610ec;
	DAT_145a61104 = DAT_145a610ec;
	DAT_145a61108 = DAT_145a610ec;
}
}   // namespace f4m_142a79f10

// @f4 0x142a79f40
namespace f4m_142a79f40 {
extern float DAT_143761c6c;
extern float DAT_145a610f0;
extern float DAT_145a610f4;
extern float DAT_145a610f8;

void FUN_142a79f40()
{
	DAT_145a610f0 = DAT_143761c6c;
	DAT_145a610f4 = DAT_143761c6c;
	DAT_145a610f8 = DAT_143761c6c;
}
}   // namespace f4m_142a79f40

// @f4 0x142a79f70
namespace f4m_142a79f70 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc8ac0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a79f70() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc8ac0);
}
}   // namespace f4m_142a79f70

// @f4 0x142a79fa0
namespace f4m_142a79fa0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a79fa0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a79fa0

// @f4 0x142a79fb0
namespace f4m_142a79fb0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a79fb0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a79fb0
