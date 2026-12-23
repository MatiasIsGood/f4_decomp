// src/f4staging/f4blk_142ab0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ab9010
namespace f4m_142ab9010 {
extern unsigned char DAT_1438cd038[];
void FUN_142bea510();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab9010() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bea510);
}
}   // namespace f4m_142ab9010

// @f4 0x142ab9040
namespace f4m_142ab9040 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab9040()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab9040

// @f4 0x142ab9050
namespace f4m_142ab9050 {
void FUN_142936bcc(void (*)());
void FUN_142bea570();

void FUN_142ab9050()
{
    FUN_142936bcc(FUN_142bea570);
}
}   // namespace f4m_142ab9050

// @f4 0x142ab9060
namespace f4m_142ab9060 {
void FUN_142936bcc(void (*)());
void FUN_142bea580();

void FUN_142ab9060()
{
    FUN_142936bcc(FUN_142bea580);
}
}   // namespace f4m_142ab9060

// @f4 0x142ab9070
namespace f4m_142ab9070 {
void FUN_142936bcc(void (*)());
void FUN_142bea590();

void FUN_142ab9070()
{
    FUN_142936bcc(FUN_142bea590);
}
}   // namespace f4m_142ab9070

// @f4 0x142ab9080
namespace f4m_142ab9080 {
void FUN_142936bcc(void (*)());
void FUN_142bea5a0();

void FUN_142ab9080()
{
    FUN_142936bcc(FUN_142bea5a0);
}
}   // namespace f4m_142ab9080

// @f4 0x142ab9090
namespace f4m_142ab9090 {
extern float DAT_145ad7738;
extern float DAT_145ad7744;

// Derives one global setting from another at startup.
void FUN_142ab9090()
{
    DAT_145ad7744 = DAT_145ad7738 * 15.0f;
}
}   // namespace f4m_142ab9090

// @f4 0x142ab90b0
namespace f4m_142ab90b0 {
extern float DAT_1437b8834;
extern float DAT_145ad7738;

void FUN_142ab90b0()
{
    DAT_145ad7738 = DAT_1437b8834;
}
}   // namespace f4m_142ab90b0

// @f4 0x142ab90d0
namespace f4m_142ab90d0 {
extern unsigned char DAT_145ad7730[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab90d0()
{
	FUN_1414a5bf0(DAT_145ad7730, 0);
}
}   // namespace f4m_142ab90d0

// @f4 0x142ab90e0
namespace f4m_142ab90e0 {
extern const float DAT_142c48d60;
extern float DAT_1437b8868;
extern float DAT_145ad774c;

void FUN_142ab90e0(void)
{
	DAT_145ad774c = DAT_142c48d60 / DAT_1437b8868;
}
}   // namespace f4m_142ab90e0

// @f4 0x142ab9100
namespace f4m_142ab9100 {
extern float DAT_145ad7744;
extern float DAT_145ad7748;

void FUN_142ab9100()
{
    DAT_145ad7748 = DAT_145ad7744;
}
}   // namespace f4m_142ab9100

// @f4 0x142ab9120
namespace f4m_142ab9120 {
extern float DAT_145ad7744;
extern float DAT_145ad7750;

void FUN_142ab9120()
{
    DAT_145ad7750 = DAT_145ad7744;
}
}   // namespace f4m_142ab9120

// @f4 0x142ab9140
namespace f4m_142ab9140 {
extern float DAT_145ad7738;
extern float DAT_145ad773c;

void FUN_142ab9140()
{
    DAT_145ad773c = DAT_145ad7738;
}
}   // namespace f4m_142ab9140

// @f4 0x142ab9160
namespace f4m_142ab9160 {
extern float DAT_145ad7738;
extern float DAT_145ad7740;

void FUN_142ab9160()
{
    DAT_145ad7740 = DAT_145ad7738;
}
}   // namespace f4m_142ab9160

// @f4 0x142ab9180
namespace f4m_142ab9180 {
extern float DAT_145ad774c;
extern float DAT_145ad7770;
extern float DAT_145ad7774;
extern float DAT_145ad7778;

void FUN_142ab9180()
{
	DAT_145ad7770 = DAT_145ad774c;
	DAT_145ad7774 = DAT_145ad774c;
	DAT_145ad7778 = DAT_145ad774c;
}
}   // namespace f4m_142ab9180

// @f4 0x142ab91b0
namespace f4m_142ab91b0 {
extern float DAT_1437b8868;
extern float DAT_145ad7760;
extern float DAT_145ad7764;
extern float DAT_145ad7768;

void FUN_142ab91b0()
{
	DAT_145ad7760 = DAT_1437b8868;
	DAT_145ad7764 = DAT_1437b8868;
	DAT_145ad7768 = DAT_1437b8868;
}
}   // namespace f4m_142ab91b0

// @f4 0x142ab91e0
namespace f4m_142ab91e0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bea5b0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab91e0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bea5b0);
}
}   // namespace f4m_142ab91e0

// @f4 0x142ab9210
namespace f4m_142ab9210 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab9210()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab9210

// @f4 0x142ab9220
namespace f4m_142ab9220 {
void FUN_142936bcc(void (*)());
void FUN_142bea610();

void FUN_142ab9220()
{
    FUN_142936bcc(FUN_142bea610);
}
}   // namespace f4m_142ab9220

// @f4 0x142ab9230
namespace f4m_142ab9230 {
void FUN_142936bcc(void (*)());
void FUN_142bea620();

void FUN_142ab9230()
{
    FUN_142936bcc(FUN_142bea620);
}
}   // namespace f4m_142ab9230

// @f4 0x142ab9240
namespace f4m_142ab9240 {
void FUN_142936bcc(void (*)());
void FUN_142bea630();

void FUN_142ab9240()
{
    FUN_142936bcc(FUN_142bea630);
}
}   // namespace f4m_142ab9240

// @f4 0x142ab9250
namespace f4m_142ab9250 {
void FUN_142936bcc(void (*)());
void FUN_142bea640();

void FUN_142ab9250()
{
    FUN_142936bcc(FUN_142bea640);
}
}   // namespace f4m_142ab9250

// @f4 0x142ab9260
namespace f4m_142ab9260 {
void FUN_142936bcc(void (*)());
void FUN_142bea650();

void FUN_142ab9260()
{
    FUN_142936bcc(FUN_142bea650);
}
}   // namespace f4m_142ab9260

// @f4 0x142ab9270
namespace f4m_142ab9270 {
extern float DAT_145ad7788;
extern float DAT_145ad7794;

// Derives one global setting from another at startup.
void FUN_142ab9270()
{
    DAT_145ad7794 = DAT_145ad7788 * 15.0f;
}
}   // namespace f4m_142ab9270

// @f4 0x142ab9290
namespace f4m_142ab9290 {
extern float DAT_1437b8a28;
extern float DAT_145ad7788;

void FUN_142ab9290()
{
    DAT_145ad7788 = DAT_1437b8a28;
}
}   // namespace f4m_142ab9290

// @f4 0x142ab92b0
namespace f4m_142ab92b0 {
extern unsigned char DAT_145ad7780[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab92b0()
{
	FUN_1414a5bf0(DAT_145ad7780, 0);
}
}   // namespace f4m_142ab92b0

// @f4 0x142ab92c0
namespace f4m_142ab92c0 {
extern float DAT_1437b8a5c;
extern float DAT_145ad779c;

// Derives one global setting from another at startup.
void FUN_142ab92c0()
{
    DAT_145ad779c = 1.0f / DAT_1437b8a5c;
}
}   // namespace f4m_142ab92c0

// @f4 0x142ab92e0
namespace f4m_142ab92e0 {
extern float DAT_145ad7794;
extern float DAT_145ad7798;

void FUN_142ab92e0()
{
    DAT_145ad7798 = DAT_145ad7794;
}
}   // namespace f4m_142ab92e0

// @f4 0x142ab9300
namespace f4m_142ab9300 {
extern float DAT_145ad7794;
extern float DAT_145ad77a0;

void FUN_142ab9300()
{
    DAT_145ad77a0 = DAT_145ad7794;
}
}   // namespace f4m_142ab9300

// @f4 0x142ab9320
namespace f4m_142ab9320 {
extern float DAT_145ad7788;
extern float DAT_145ad778c;

void FUN_142ab9320()
{
    DAT_145ad778c = DAT_145ad7788;
}
}   // namespace f4m_142ab9320

// @f4 0x142ab9340
namespace f4m_142ab9340 {
extern float DAT_145ad7788;
extern float DAT_145ad7790;

void FUN_142ab9340()
{
    DAT_145ad7790 = DAT_145ad7788;
}
}   // namespace f4m_142ab9340

// @f4 0x142ab9360
namespace f4m_142ab9360 {
struct GlobalObject;
extern GlobalObject DAT_145ad77b8;
void FUN_141051030(GlobalObject* object);
void FUN_142bea660();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab9360()
{
    FUN_141051030(&DAT_145ad77b8);
    return FUN_142936bcc(FUN_142bea660);
}
}   // namespace f4m_142ab9360

// @f4 0x142ab9380
namespace f4m_142ab9380 {
struct GlobalObject;
extern GlobalObject DAT_145ad77a8;
void FUN_141051120(GlobalObject* object);
void FUN_142bea670();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab9380()
{
    FUN_141051120(&DAT_145ad77a8);
    return FUN_142936bcc(FUN_142bea670);
}
}   // namespace f4m_142ab9380

// @f4 0x142ab93a0
namespace f4m_142ab93a0 {
struct GlobalObject;
extern GlobalObject DAT_145ad77d0;
void FUN_141051210(GlobalObject* object);
void FUN_142bea680();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab93a0()
{
    FUN_141051210(&DAT_145ad77d0);
    return FUN_142936bcc(FUN_142bea680);
}
}   // namespace f4m_142ab93a0

// @f4 0x142ab93c0
namespace f4m_142ab93c0 {
struct GlobalObject;
extern GlobalObject DAT_145ad77b0;
void FUN_141051300(GlobalObject* object);
void FUN_142bea690();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab93c0()
{
    FUN_141051300(&DAT_145ad77b0);
    return FUN_142936bcc(FUN_142bea690);
}
}   // namespace f4m_142ab93c0

// @f4 0x142ab93e0
namespace f4m_142ab93e0 {
struct GlobalObject;
extern GlobalObject DAT_145ad77c8;
void FUN_1410513f0(GlobalObject* object);
void FUN_142bea6a0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab93e0()
{
    FUN_1410513f0(&DAT_145ad77c8);
    return FUN_142936bcc(FUN_142bea6a0);
}
}   // namespace f4m_142ab93e0

// @f4 0x142ab9400
namespace f4m_142ab9400 {
struct GlobalObject;
extern GlobalObject DAT_145ad77c0;
void FUN_1410514e0(GlobalObject* object);
void FUN_142bea6b0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab9400()
{
    FUN_1410514e0(&DAT_145ad77c0);
    return FUN_142936bcc(FUN_142bea6b0);
}
}   // namespace f4m_142ab9400

// @f4 0x142ab9420
namespace f4m_142ab9420 {
struct GlobalObject;
extern GlobalObject DAT_145ad77d8;
void FUN_1410515d0(GlobalObject* object);
void FUN_142bea6c0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab9420()
{
    FUN_1410515d0(&DAT_145ad77d8);
    return FUN_142936bcc(FUN_142bea6c0);
}
}   // namespace f4m_142ab9420

// @f4 0x142ab9440
namespace f4m_142ab9440 {
extern float DAT_145ad779c;
extern float DAT_145ad77f0;
extern float DAT_145ad77f4;
extern float DAT_145ad77f8;

void FUN_142ab9440()
{
	DAT_145ad77f0 = DAT_145ad779c;
	DAT_145ad77f4 = DAT_145ad779c;
	DAT_145ad77f8 = DAT_145ad779c;
}
}   // namespace f4m_142ab9440

// @f4 0x142ab9470
namespace f4m_142ab9470 {
extern float DAT_1437b8a5c;
extern float DAT_145ad77e0;
extern float DAT_145ad77e4;
extern float DAT_145ad77e8;

void FUN_142ab9470()
{
	DAT_145ad77e0 = DAT_1437b8a5c;
	DAT_145ad77e4 = DAT_1437b8a5c;
	DAT_145ad77e8 = DAT_1437b8a5c;
}
}   // namespace f4m_142ab9470

// @f4 0x142ab94a0
namespace f4m_142ab94a0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bea6d0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab94a0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bea6d0);
}
}   // namespace f4m_142ab94a0

// @f4 0x142ab94d0
namespace f4m_142ab94d0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab94d0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab94d0

// @f4 0x142ab94e0
namespace f4m_142ab94e0 {
void FUN_142936bcc(void (*)());
void FUN_142bea730();

void FUN_142ab94e0()
{
    FUN_142936bcc(FUN_142bea730);
}
}   // namespace f4m_142ab94e0

// @f4 0x142ab94f0
namespace f4m_142ab94f0 {
void FUN_142936bcc(void (*)());
void FUN_142bea740();

void FUN_142ab94f0()
{
    FUN_142936bcc(FUN_142bea740);
}
}   // namespace f4m_142ab94f0

// @f4 0x142ab9500
namespace f4m_142ab9500 {
void FUN_142936bcc(void (*)());
void FUN_142bea750();

void FUN_142ab9500()
{
    FUN_142936bcc(FUN_142bea750);
}
}   // namespace f4m_142ab9500

// @f4 0x142ab9510
namespace f4m_142ab9510 {
void FUN_142936bcc(void (*)());
void FUN_142bea760();

void FUN_142ab9510()
{
    FUN_142936bcc(FUN_142bea760);
}
}   // namespace f4m_142ab9510

// @f4 0x142ab9520
namespace f4m_142ab9520 {
void FUN_142936bcc(void (*)());
void FUN_142bea770();

void FUN_142ab9520()
{
    FUN_142936bcc(FUN_142bea770);
}
}   // namespace f4m_142ab9520

// @f4 0x142ab9530
namespace f4m_142ab9530 {
struct Setting;
struct ActorValueInfo {
    void* dispatch;
    void* sourceFiles;
    unsigned flags;
    unsigned formId;
};
extern ActorValueInfo** FUN_14006b1f0();

struct CombatMagicRule {
    unsigned kind;
    unsigned formId;
    bool inverted;
    bool enabled;
    float scale;
    Setting* minimumCastTime;
    void (*evaluate)();
    void (*begin)();
    void (*end)();
};
extern CombatMagicRule DAT_145ad7b80[];
extern Setting DAT_143721f30;  // fCombatMagicOffensiveMinCastTime
extern void FUN_141059d50();
extern void FUN_141059d70();
extern void FUN_14105b740();
extern void FUN_141059e00();
extern Setting DAT_143721cd8;  // fCombatMagicDefaultMinCastTime
extern void FUN_14105bfb0();
extern Setting DAT_1437221e8;  // fCombatMagicTargetEffectMinCastTime
extern void FUN_14105b230();
extern void FUN_14105c310();
extern void FUN_141059d60();
extern void FUN_14105be00();
extern void FUN_141059eb0();
extern Setting DAT_143722248;  // fCombatMagicParalyzeMinCastTime
extern void FUN_14105b8f0();
extern void FUN_14105bc50();
extern Setting DAT_143721f48;  // fCombatMagicWardMinCastTime
extern void FUN_14105c4c0();
extern Setting DAT_143721fd8;  // fCombatMagicSummonMinCastTime
extern void FUN_14105c160();
extern Setting DAT_1437220e0;  // fCombatMagicCloakMinCastTime
extern void FUN_14105b080();
extern Setting DAT_143722128;  // fCombatMagicLightMinCastTime
extern void FUN_14105b590();
extern Setting DAT_143722140;  // fCombatMagicInvisibilityMinCastTime
extern void FUN_14105b3e0();
extern Setting DAT_143722170;  // fCombatMagicChameleonMinCastTime
extern void FUN_14105aed0();
extern void FUN_14105ad20();
extern Setting DAT_143722200;  // fCombatMagicReanimateMinCastTime
extern Setting DAT_1437221a0;  // fCombatMagicArmorMinCastTime
extern void FUN_14105ab70();
extern void FUN_14105baa0();

void FUN_142ab9530() {
    DAT_145ad7b80[0].formId = FUN_14006b1f0()[27]->formId;
    DAT_145ad7b80[0].inverted = false;
    DAT_145ad7b80[0].enabled = true;
    DAT_145ad7b80[0].scale = 1.0f;
    DAT_145ad7b80[0].minimumCastTime = &DAT_143721f30;
    DAT_145ad7b80[0].evaluate = FUN_14105b740;
    DAT_145ad7b80[0].begin = FUN_141059d50;
    DAT_145ad7b80[0].end = FUN_141059d70;

    DAT_145ad7b80[1].kind = 0;
    DAT_145ad7b80[1].formId = FUN_14006b1f0()[1]->formId;
    DAT_145ad7b80[1].inverted = false;
    DAT_145ad7b80[1].enabled = true;
    DAT_145ad7b80[1].scale = 0.5f;
    DAT_145ad7b80[1].minimumCastTime = &DAT_143721f30;
    DAT_145ad7b80[1].evaluate = 0;
    DAT_145ad7b80[1].begin = FUN_141059d50;
    DAT_145ad7b80[1].end = FUN_141059e00;

    DAT_145ad7b80[2].kind = 0;
    DAT_145ad7b80[2].formId = FUN_14006b1f0()[72]->formId;
    DAT_145ad7b80[2].inverted = false;
    DAT_145ad7b80[2].enabled = true;
    DAT_145ad7b80[2].scale = 0.33f;
    DAT_145ad7b80[2].minimumCastTime = &DAT_143721f30;
    DAT_145ad7b80[2].evaluate = 0;
    DAT_145ad7b80[2].begin = FUN_141059d50;
    DAT_145ad7b80[2].end = FUN_141059e00;

    DAT_145ad7b80[3].kind = 0x21;
    DAT_145ad7b80[3].formId = 0;
    DAT_145ad7b80[3].inverted = false;
    DAT_145ad7b80[3].enabled = true;
    DAT_145ad7b80[3].scale = 1e+01f;
    DAT_145ad7b80[3].minimumCastTime = &DAT_143721cd8;
    DAT_145ad7b80[3].evaluate = FUN_14105bfb0;
    DAT_145ad7b80[3].begin = FUN_141059d50;
    DAT_145ad7b80[3].end = FUN_141059d70;

    DAT_145ad7b80[4].kind = 0x21;
    DAT_145ad7b80[4].formId = 0;
    DAT_145ad7b80[4].inverted = true;
    DAT_145ad7b80[4].enabled = true;
    DAT_145ad7b80[4].scale = 1e+01f;
    DAT_145ad7b80[4].minimumCastTime = &DAT_143721cd8;
    DAT_145ad7b80[4].evaluate = FUN_14105bfb0;
    DAT_145ad7b80[4].begin = FUN_141059d50;
    DAT_145ad7b80[4].end = FUN_141059d70;

    DAT_145ad7b80[5].kind = 9;
    DAT_145ad7b80[5].formId = 0;
    DAT_145ad7b80[5].inverted = false;
    DAT_145ad7b80[5].enabled = true;
    DAT_145ad7b80[5].scale = 1e+01f;
    DAT_145ad7b80[5].minimumCastTime = &DAT_143721cd8;
    DAT_145ad7b80[5].evaluate = FUN_14105b230;
    DAT_145ad7b80[5].begin = FUN_141059d50;
    DAT_145ad7b80[5].end = FUN_141059d70;

    DAT_145ad7b80[6].kind = 0xa;
    DAT_145ad7b80[6].formId = 0;
    DAT_145ad7b80[6].inverted = false;
    DAT_145ad7b80[6].enabled = true;
    DAT_145ad7b80[6].scale = 1e+01f;
    DAT_145ad7b80[6].minimumCastTime = &DAT_1437221e8;
    DAT_145ad7b80[6].evaluate = FUN_14105c310;
    DAT_145ad7b80[6].begin = FUN_141059d50;
    DAT_145ad7b80[6].end = FUN_141059d70;

    DAT_145ad7b80[7].kind = 0x2a;
    DAT_145ad7b80[7].formId = FUN_14006b1f0()[19]->formId;
    DAT_145ad7b80[7].inverted = false;
    DAT_145ad7b80[7].enabled = true;
    DAT_145ad7b80[7].scale = 5.0f;
    DAT_145ad7b80[7].minimumCastTime = &DAT_1437221e8;
    DAT_145ad7b80[7].evaluate = FUN_14105c310;
    DAT_145ad7b80[7].begin = FUN_141059d50;
    DAT_145ad7b80[7].end = FUN_141059d70;

    DAT_145ad7b80[8].kind = 0x18;
    DAT_145ad7b80[8].formId = FUN_14006b1f0()[19]->formId;
    DAT_145ad7b80[8].inverted = false;
    DAT_145ad7b80[8].enabled = true;
    DAT_145ad7b80[8].scale = 3.0f;
    DAT_145ad7b80[8].minimumCastTime = &DAT_1437221e8;
    DAT_145ad7b80[8].evaluate = FUN_14105c310;
    DAT_145ad7b80[8].begin = FUN_141059d50;
    DAT_145ad7b80[8].end = FUN_141059d70;

    DAT_145ad7b80[9].kind = 0x15;
    DAT_145ad7b80[9].formId = FUN_14006b1f0()[100]->formId;
    DAT_145ad7b80[9].inverted = false;
    DAT_145ad7b80[9].enabled = true;
    DAT_145ad7b80[9].scale = 2e+01f;
    DAT_145ad7b80[9].minimumCastTime = &DAT_143722248;
    DAT_145ad7b80[9].evaluate = FUN_14105b8f0;
    DAT_145ad7b80[9].begin = FUN_141059d60;
    DAT_145ad7b80[9].end = FUN_141059d70;

    DAT_145ad7b80[10].kind = 1;
    DAT_145ad7b80[10].formId = 0;
    DAT_145ad7b80[10].inverted = false;
    DAT_145ad7b80[10].enabled = true;
    DAT_145ad7b80[10].scale = 1.0f;
    DAT_145ad7b80[10].minimumCastTime = &DAT_143721cd8;
    DAT_145ad7b80[10].evaluate = FUN_14105be00;
    DAT_145ad7b80[10].begin = FUN_141059d60;
    DAT_145ad7b80[10].end = FUN_141059eb0;

    DAT_145ad7b80[11].kind = 0;
    DAT_145ad7b80[11].formId = FUN_14006b1f0()[27]->formId;
    DAT_145ad7b80[11].inverted = true;
    DAT_145ad7b80[11].enabled = false;
    DAT_145ad7b80[11].scale = 1.0f;
    DAT_145ad7b80[11].minimumCastTime = &DAT_143721cd8;
    DAT_145ad7b80[11].evaluate = FUN_14105bc50;
    DAT_145ad7b80[11].begin = FUN_141059d50;
    DAT_145ad7b80[11].end = FUN_141059d70;

    DAT_145ad7b80[12].kind = 0;
    DAT_145ad7b80[12].formId = FUN_14006b1f0()[1]->formId;
    DAT_145ad7b80[12].inverted = true;
    DAT_145ad7b80[12].enabled = false;
    DAT_145ad7b80[12].scale = 0.33f;
    DAT_145ad7b80[12].minimumCastTime = &DAT_143721cd8;
    DAT_145ad7b80[12].evaluate = FUN_14105bc50;
    DAT_145ad7b80[12].begin = FUN_141059d50;
    DAT_145ad7b80[12].end = FUN_141059d70;

    DAT_145ad7b80[13].kind = 0;
    DAT_145ad7b80[13].formId = FUN_14006b1f0()[72]->formId;
    DAT_145ad7b80[13].inverted = true;
    DAT_145ad7b80[13].enabled = false;
    DAT_145ad7b80[13].scale = 0.1f;
    DAT_145ad7b80[13].minimumCastTime = &DAT_143721cd8;
    DAT_145ad7b80[13].evaluate = 0;
    DAT_145ad7b80[13].begin = FUN_141059d50;
    DAT_145ad7b80[13].end = FUN_141059d70;

    DAT_145ad7b80[14].kind = 0;
    DAT_145ad7b80[14].formId = FUN_14006b1f0()[78]->formId;
    DAT_145ad7b80[14].inverted = true;
    DAT_145ad7b80[14].enabled = false;
    DAT_145ad7b80[14].scale = 1.0f;
    DAT_145ad7b80[14].minimumCastTime = &DAT_143721f48;
    DAT_145ad7b80[14].evaluate = FUN_14105c4c0;
    DAT_145ad7b80[14].begin = FUN_141059d50;
    DAT_145ad7b80[14].end = FUN_141059d70;

    DAT_145ad7b80[15].kind = 0x1f;
    DAT_145ad7b80[15].formId = FUN_14006b1f0()[27]->formId;
    DAT_145ad7b80[15].inverted = true;
    DAT_145ad7b80[15].enabled = false;
    DAT_145ad7b80[15].scale = 1.0f;
    DAT_145ad7b80[15].minimumCastTime = &DAT_143721cd8;
    DAT_145ad7b80[15].evaluate = FUN_14105bc50;
    DAT_145ad7b80[15].begin = FUN_141059d50;
    DAT_145ad7b80[15].end = FUN_141059d70;

    DAT_145ad7b80[16].kind = 0x12;
    DAT_145ad7b80[16].formId = 0;
    DAT_145ad7b80[16].inverted = true;
    DAT_145ad7b80[16].enabled = false;
    DAT_145ad7b80[16].scale = 1.0f;
    DAT_145ad7b80[16].minimumCastTime = &DAT_143721fd8;
    DAT_145ad7b80[16].evaluate = FUN_14105c160;
    DAT_145ad7b80[16].begin = FUN_141059d60;
    DAT_145ad7b80[16].end = FUN_141059d70;

    DAT_145ad7b80[17].kind = 0x12;
    DAT_145ad7b80[17].formId = 0;
    DAT_145ad7b80[17].inverted = false;
    DAT_145ad7b80[17].enabled = false;
    DAT_145ad7b80[17].scale = 1.0f;
    DAT_145ad7b80[17].minimumCastTime = &DAT_143721fd8;
    DAT_145ad7b80[17].evaluate = FUN_14105c160;
    DAT_145ad7b80[17].begin = FUN_141059d60;
    DAT_145ad7b80[17].end = FUN_141059d70;

    DAT_145ad7b80[18].kind = 0x23;
    DAT_145ad7b80[18].formId = 0;
    DAT_145ad7b80[18].inverted = true;
    DAT_145ad7b80[18].enabled = false;
    DAT_145ad7b80[18].scale = 1.0f;
    DAT_145ad7b80[18].minimumCastTime = &DAT_1437220e0;
    DAT_145ad7b80[18].evaluate = FUN_14105b080;
    DAT_145ad7b80[18].begin = FUN_141059d50;
    DAT_145ad7b80[18].end = FUN_141059d70;

    DAT_145ad7b80[19].kind = 0xc;
    DAT_145ad7b80[19].formId = 0;
    DAT_145ad7b80[19].inverted = true;
    DAT_145ad7b80[19].enabled = false;
    DAT_145ad7b80[19].scale = 1.0f;
    DAT_145ad7b80[19].minimumCastTime = &DAT_143722128;
    DAT_145ad7b80[19].evaluate = FUN_14105b590;
    DAT_145ad7b80[19].begin = FUN_141059d50;
    DAT_145ad7b80[19].end = FUN_141059d70;

    DAT_145ad7b80[20].kind = 0xb;
    DAT_145ad7b80[20].formId = FUN_14006b1f0()[33]->formId;
    DAT_145ad7b80[20].inverted = true;
    DAT_145ad7b80[20].enabled = false;
    DAT_145ad7b80[20].scale = 1.0f;
    DAT_145ad7b80[20].minimumCastTime = &DAT_143722140;
    DAT_145ad7b80[20].evaluate = FUN_14105b3e0;
    DAT_145ad7b80[20].begin = FUN_141059d60;
    DAT_145ad7b80[20].end = FUN_141059d70;

    DAT_145ad7b80[21].kind = 0x31;
    DAT_145ad7b80[21].formId = FUN_14006b1f0()[33]->formId;
    DAT_145ad7b80[21].inverted = true;
    DAT_145ad7b80[21].enabled = false;
    DAT_145ad7b80[21].scale = 1.0f;
    DAT_145ad7b80[21].minimumCastTime = &DAT_143722170;
    DAT_145ad7b80[21].evaluate = FUN_14105aed0;
    DAT_145ad7b80[21].begin = FUN_141059d50;
    DAT_145ad7b80[21].end = FUN_141059d70;

    DAT_145ad7b80[22].kind = 0x11;
    DAT_145ad7b80[22].formId = 0;
    DAT_145ad7b80[22].inverted = true;
    DAT_145ad7b80[22].enabled = false;
    DAT_145ad7b80[22].scale = 1.0f;
    DAT_145ad7b80[22].minimumCastTime = &DAT_143721cd8;
    DAT_145ad7b80[22].evaluate = FUN_14105ad20;
    DAT_145ad7b80[22].begin = FUN_141059d60;
    DAT_145ad7b80[22].end = FUN_141059d70;

    DAT_145ad7b80[23].kind = 0;
    DAT_145ad7b80[23].formId = FUN_14006b1f0()[21]->formId;
    DAT_145ad7b80[23].inverted = true;
    DAT_145ad7b80[23].enabled = false;
    DAT_145ad7b80[23].scale = 1.0f;
    DAT_145ad7b80[23].minimumCastTime = &DAT_1437221a0;
    DAT_145ad7b80[23].evaluate = FUN_14105ab70;
    DAT_145ad7b80[23].begin = FUN_141059d50;
    DAT_145ad7b80[23].end = FUN_141059d70;

    DAT_145ad7b80[24].kind = 0x16;
    DAT_145ad7b80[24].formId = 0;
    DAT_145ad7b80[24].inverted = false;
    DAT_145ad7b80[24].enabled = false;
    DAT_145ad7b80[24].scale = 1e+01f;
    DAT_145ad7b80[24].minimumCastTime = &DAT_143722200;
    DAT_145ad7b80[24].evaluate = FUN_14105baa0;
    DAT_145ad7b80[24].begin = FUN_141059d50;
    DAT_145ad7b80[24].end = FUN_141059d70;

    DAT_145ad7b80[25].kind = 0x2f;
    DAT_145ad7b80[25].formId = 0;
    DAT_145ad7b80[25].inverted = true;
    DAT_145ad7b80[25].enabled = false;
    DAT_145ad7b80[25].scale = 1e+01f;
    DAT_145ad7b80[25].minimumCastTime = &DAT_143722200;
    DAT_145ad7b80[25].evaluate = FUN_14105baa0;
    DAT_145ad7b80[25].begin = FUN_141059d50;
    DAT_145ad7b80[25].end = FUN_141059d70;

    DAT_145ad7b80[26].kind = 1;
    DAT_145ad7b80[26].formId = 0;
    DAT_145ad7b80[26].inverted = true;
    DAT_145ad7b80[26].enabled = false;
    DAT_145ad7b80[26].scale = 1.0f;
    DAT_145ad7b80[26].minimumCastTime = &DAT_143721cd8;
    DAT_145ad7b80[26].evaluate = FUN_14105be00;
    DAT_145ad7b80[26].begin = FUN_141059d60;
    DAT_145ad7b80[26].end = FUN_141059eb0;

}
}   // namespace f4m_142ab9530

// @f4 0x142ab9d80
namespace f4m_142ab9d80 {
extern float DAT_145ad7848;
extern float DAT_145ad7864;

// Derives one global setting from another at startup.
void FUN_142ab9d80()
{
    DAT_145ad7864 = DAT_145ad7848 * 120.0f;
}
}   // namespace f4m_142ab9d80

// @f4 0x142ab9da0
namespace f4m_142ab9da0 {
extern float DAT_145ad7848;
extern float DAT_145ad7854;

// Derives one global setting from another at startup.
void FUN_142ab9da0()
{
    DAT_145ad7854 = DAT_145ad7848 * 15.0f;
}
}   // namespace f4m_142ab9da0

// @f4 0x142ab9dc0
namespace f4m_142ab9dc0 {
extern float DAT_1437b9b04;
extern float DAT_145ad7848;

void FUN_142ab9dc0()
{
    DAT_145ad7848 = DAT_1437b9b04;
}
}   // namespace f4m_142ab9dc0

// @f4 0x142ab9de0
namespace f4m_142ab9de0 {
extern float DAT_145ad7848;
extern float DAT_145ad7ae8;

// Derives one global setting from another at startup.
void FUN_142ab9de0()
{
    DAT_145ad7ae8 = DAT_145ad7848 * 90.0f;
}
}   // namespace f4m_142ab9de0

// @f4 0x142ab9e00
namespace f4m_142ab9e00 {
extern unsigned char DAT_145ad7840[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab9e00()
{
	FUN_1414a5bf0(DAT_145ad7840, 0);
}
}   // namespace f4m_142ab9e00

// @f4 0x142ab9e10
namespace f4m_142ab9e10 {

extern char DAT_142d60c20;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7b20;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bea780();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142ab9e10() {
    FUN_141001360(&DAT_145ad7b20, &DAT_142d60c20);
    DAT_145ad7b20.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad7b20);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bea780);
}

}   // namespace f4m_142ab9e10

// @f4 0x142ab9e90
namespace f4m_142ab9e90 {

extern char DAT_142d60c60;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7b40;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bea790();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142ab9e90() {
    FUN_141001360(&DAT_145ad7b40, &DAT_142d60c60);
    DAT_145ad7b40.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad7b40);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bea790);
}

}   // namespace f4m_142ab9e90

// @f4 0x142ab9f10
namespace f4m_142ab9f10 {

extern char DAT_142d60c40;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7b30;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bea7a0();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142ab9f10() {
    FUN_141001360(&DAT_145ad7b30, &DAT_142d60c40);
    DAT_145ad7b30.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad7b30);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bea7a0);
}

}   // namespace f4m_142ab9f10

// @f4 0x142ab9f90
namespace f4m_142ab9f90 {

extern char DAT_142d60bc0;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7af0;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bea7b0();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142ab9f90() {
    FUN_141001360(&DAT_145ad7af0, &DAT_142d60bc0);
    DAT_145ad7af0.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad7af0);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bea7b0);
}

}   // namespace f4m_142ab9f90
