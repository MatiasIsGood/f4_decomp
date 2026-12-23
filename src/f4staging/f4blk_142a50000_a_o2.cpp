// src/f4staging/f4blk_142a50000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142a5a010
namespace f4m_142a5a010 {
extern unsigned char DAT_1458cd150[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9d80();

void FUN_142a5a010()
{
    FUN_141b41ca0(DAT_1458cd150);
    FUN_142936bcc(FUN_142bb9d80);
}
}   // namespace f4m_142a5a010

// @f4 0x142a5a030
namespace f4m_142a5a030 {
extern float DAT_145a05234;
extern float DAT_142c494e8;
extern float DAT_145a05230;

void FUN_142a5a030()
{
	DAT_145a05230 = DAT_142c494e8 * DAT_145a05234;
}
}   // namespace f4m_142a5a030

// @f4 0x142a5a050
namespace f4m_142a5a050 {
extern float DAT_14373d018;
extern float DAT_145a05234;

void FUN_142a5a050()
{
    DAT_145a05234 = DAT_14373d018;
}
}   // namespace f4m_142a5a050

// @f4 0x142a5a070
namespace f4m_142a5a070 {
extern unsigned char DAT_145a05240[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a5a070()
{
	FUN_1414a5bf0(DAT_145a05240, 0);
}
}   // namespace f4m_142a5a070

// @f4 0x142a5a080
namespace f4m_142a5a080 {
extern float DAT_14373d0e4;
extern float DAT_145a05250;

float FUN_142a5a080()
{
    DAT_145a05250 = 1.0f / DAT_14373d0e4;
    return 1.0f / DAT_14373d0e4;
}
}   // namespace f4m_142a5a080

// @f4 0x142a5a0a0
namespace f4m_142a5a0a0 {
extern float DAT_145a05230;
extern float DAT_145a0524c;

void FUN_142a5a0a0()
{
    DAT_145a0524c = DAT_145a05230;
}
}   // namespace f4m_142a5a0a0

// @f4 0x142a5a0c0
namespace f4m_142a5a0c0 {
extern float DAT_145a05230;
extern float DAT_145a05238;

void FUN_142a5a0c0()
{
    DAT_145a05238 = DAT_145a05230;
}
}   // namespace f4m_142a5a0c0

// @f4 0x142a5a0e0
namespace f4m_142a5a0e0 {
extern float DAT_145a05234;
extern float DAT_145a0523c;

void FUN_142a5a0e0()
{
    DAT_145a0523c = DAT_145a05234;
}
}   // namespace f4m_142a5a0e0

// @f4 0x142a5a100
namespace f4m_142a5a100 {
extern float DAT_145a05234;
extern float DAT_145a05248;

void FUN_142a5a100()
{
    DAT_145a05248 = DAT_145a05234;
}
}   // namespace f4m_142a5a100

// @f4 0x142a5a120
namespace f4m_142a5a120 {
extern const char* DAT_14373d038;
extern const char* DAT_14373d050;
extern const char* DAT_14373d068;
extern const char* DAT_14373d080;
extern const char* DAT_14373d098;
extern int DAT_1458cd1c0;
extern int DAT_1458cea88;
extern int DAT_145a05138;
extern int DAT_145a05298;
extern unsigned char DAT_142c49cc8[];
extern unsigned char DAT_142c4a2e0[];
extern unsigned char DAT_142cf2de8[];
extern unsigned char DAT_142cf3c10[];
extern unsigned char DAT_14373d030;
extern unsigned char DAT_14373d048;
extern unsigned char DAT_14373d060;
extern unsigned char DAT_14373d078;
extern unsigned char DAT_14373d090;
extern unsigned char DAT_14373d0a8;
extern void* DAT_14373d028;
extern void* DAT_14373d040;
extern void* DAT_14373d058;
extern void* DAT_14373d070;
extern void* DAT_14373d088;
extern void* DAT_14373d0a0;
extern void* DAT_1458cd1b8;
extern void* DAT_1458cea80;
extern void* DAT_145a05130;
extern void* DAT_145a05290;
void* FUN_142936bcc(void (*)());
void FUN_142b519d0();
void FUN_142b51ba0();
void FUN_142bb9860();
void FUN_142bb9d90();

void FUN_142a5a120()
{
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05138 = DAT_145a05138 | 1;
        DAT_145a05130 = DAT_142cf2de8;
        FUN_142936bcc(FUN_142bb9860);
    }
    DAT_14373d030 = 1;
    DAT_14373d028 = &DAT_145a05130;
    DAT_14373d038 = "TargetSelector";
    if ((DAT_1458cea88 & 1) == 0)
    {
        DAT_1458cea88 = DAT_1458cea88 | 1;
        DAT_1458cea80 = DAT_142c4a2e0;
        FUN_142936bcc(FUN_142b51ba0);
    }
    DAT_14373d048 = 1;
    DAT_14373d040 = &DAT_1458cea80;
    DAT_14373d050 = "ObjectList";
    if ((DAT_145a05298 & 1) == 0)
    {
        DAT_145a05298 = DAT_145a05298 | 1;
        DAT_145a05290 = DAT_142cf3c10;
        FUN_142936bcc(FUN_142bb9d90);
    }
    DAT_14373d060 = 0;
    DAT_14373d058 = &DAT_145a05290;
    DAT_14373d068 = "SearchOwnInventory";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_14373d078 = 0;
    DAT_14373d070 = &DAT_1458cd1b8;
    DAT_14373d080 = "RandomizeList";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_14373d088 = &DAT_1458cd1b8;
    DAT_14373d090 = 0;
    DAT_14373d098 = "UseOwnedOnly";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_14373d0a0 = &DAT_1458cd1b8;
    DAT_14373d0a8 = 0;
}
}   // namespace f4m_142a5a120

// @f4 0x142a5a2f0
namespace f4m_142a5a2f0 {
extern float DAT_145a05250;
extern float DAT_145a05270;
extern float DAT_145a05274;
extern float DAT_145a05278;

void FUN_142a5a2f0()
{
	DAT_145a05270 = DAT_145a05250;
	DAT_145a05274 = DAT_145a05250;
	DAT_145a05278 = DAT_145a05250;
}
}   // namespace f4m_142a5a2f0

// @f4 0x142a5a320
namespace f4m_142a5a320 {
extern float DAT_14373d0e4;
extern float DAT_145a05260;
extern float DAT_145a05264;
extern float DAT_145a05268;

void FUN_142a5a320()
{
	DAT_145a05260 = DAT_14373d0e4;
	DAT_145a05264 = DAT_14373d0e4;
	DAT_145a05268 = DAT_14373d0e4;
}
}   // namespace f4m_142a5a320

// @f4 0x142a5a350
namespace f4m_142a5a350 {
extern unsigned char DAT_1438cd038[];
void FUN_142bb9db0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a5a350() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bb9db0);
}
}   // namespace f4m_142a5a350

// @f4 0x142a5a380
namespace f4m_142a5a380 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a5a380(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a5a380

// @f4 0x142a5a390
namespace f4m_142a5a390 {
extern uint8_t DAT_142bb9e10;
void* FUN_142936bcc(void*);

void* FUN_142a5a390(void) {
    return FUN_142936bcc(&DAT_142bb9e10);
}
}   // namespace f4m_142a5a390

// @f4 0x142a5a3a0
namespace f4m_142a5a3a0 {
extern uint8_t DAT_142bb9e20;
void* FUN_142936bcc(void*);

void* FUN_142a5a3a0(void) {
    return FUN_142936bcc(&DAT_142bb9e20);
}
}   // namespace f4m_142a5a3a0

// @f4 0x142a5a3b0
namespace f4m_142a5a3b0 {
extern uint8_t DAT_142bb9e30;
void* FUN_142936bcc(void*);

void* FUN_142a5a3b0(void) {
    return FUN_142936bcc(&DAT_142bb9e30);
}
}   // namespace f4m_142a5a3b0

// @f4 0x142a5a3c0
namespace f4m_142a5a3c0 {
extern uint8_t DAT_142bb9e40;
void* FUN_142936bcc(void*);

void* FUN_142a5a3c0(void) {
    return FUN_142936bcc(&DAT_142bb9e40);
}
}   // namespace f4m_142a5a3c0

// @f4 0x142a5a3d0
namespace f4m_142a5a3d0 {
extern uint8_t DAT_142bb9e50;
void* FUN_142936bcc(void*);

void* FUN_142a5a3d0(void) {
    return FUN_142936bcc(&DAT_142bb9e50);
}
}   // namespace f4m_142a5a3d0

// @f4 0x142a5a3e0
namespace f4m_142a5a3e0 {
extern uint8_t DAT_142bb9e60;
void* FUN_142936bcc(void*);

void* FUN_142a5a3e0(void) {
    return FUN_142936bcc(&DAT_142bb9e60);
}
}   // namespace f4m_142a5a3e0

// @f4 0x142a5a3f0
namespace f4m_142a5a3f0 {
extern unsigned char DAT_1458cd128[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9e70();

void FUN_142a5a3f0()
{
    FUN_141b41ca0(DAT_1458cd128);
    FUN_142936bcc(FUN_142bb9e70);
}
}   // namespace f4m_142a5a3f0

// @f4 0x142a5a410
namespace f4m_142a5a410 {
extern unsigned char DAT_145a03110[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9e80();

void FUN_142a5a410()
{
    FUN_141b41ca0(DAT_145a03110);
    FUN_142936bcc(FUN_142bb9e80);
}
}   // namespace f4m_142a5a410

// @f4 0x142a5a430
namespace f4m_142a5a430 {
extern unsigned char DAT_1458ceba0[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9e90();

void FUN_142a5a430()
{
    FUN_141b41ca0(DAT_1458ceba0);
    FUN_142936bcc(FUN_142bb9e90);
}
}   // namespace f4m_142a5a430

// @f4 0x142a5a450
namespace f4m_142a5a450 {
extern unsigned char DAT_1458cd120[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9ea0();

void FUN_142a5a450()
{
    FUN_141b41ca0(DAT_1458cd120);
    FUN_142936bcc(FUN_142bb9ea0);
}
}   // namespace f4m_142a5a450

// @f4 0x142a5a470
namespace f4m_142a5a470 {
extern unsigned char DAT_145a03118[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9eb0();

void FUN_142a5a470()
{
    FUN_141b41ca0(DAT_145a03118);
    FUN_142936bcc(FUN_142bb9eb0);
}
}   // namespace f4m_142a5a470

// @f4 0x142a5a490
namespace f4m_142a5a490 {
extern unsigned char DAT_1458ceba8[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9ec0();

void FUN_142a5a490()
{
    FUN_141b41ca0(DAT_1458ceba8);
    FUN_142936bcc(FUN_142bb9ec0);
}
}   // namespace f4m_142a5a490

// @f4 0x142a5a4b0
namespace f4m_142a5a4b0 {
extern unsigned char DAT_1458cd130[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9ed0();

void FUN_142a5a4b0()
{
    FUN_141b41ca0(DAT_1458cd130);
    FUN_142936bcc(FUN_142bb9ed0);
}
}   // namespace f4m_142a5a4b0

// @f4 0x142a5a4d0
namespace f4m_142a5a4d0 {
extern unsigned char DAT_1458cd168[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9ee0();

void FUN_142a5a4d0()
{
    FUN_141b41ca0(DAT_1458cd168);
    FUN_142936bcc(FUN_142bb9ee0);
}
}   // namespace f4m_142a5a4d0

// @f4 0x142a5a4f0
namespace f4m_142a5a4f0 {
extern unsigned char DAT_1458cd170[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9ef0();

void FUN_142a5a4f0()
{
    FUN_141b41ca0(DAT_1458cd170);
    FUN_142936bcc(FUN_142bb9ef0);
}
}   // namespace f4m_142a5a4f0

// @f4 0x142a5a510
namespace f4m_142a5a510 {
extern unsigned char DAT_1458cd138[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9f00();

void FUN_142a5a510()
{
    FUN_141b41ca0(DAT_1458cd138);
    FUN_142936bcc(FUN_142bb9f00);
}
}   // namespace f4m_142a5a510

// @f4 0x142a5a530
namespace f4m_142a5a530 {
extern unsigned char DAT_1458cd140[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9f10();

void FUN_142a5a530()
{
    FUN_141b41ca0(DAT_1458cd140);
    FUN_142936bcc(FUN_142bb9f10);
}
}   // namespace f4m_142a5a530

// @f4 0x142a5a550
namespace f4m_142a5a550 {
extern unsigned char DAT_1458cd158[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9f20();

void FUN_142a5a550()
{
    FUN_141b41ca0(DAT_1458cd158);
    FUN_142936bcc(FUN_142bb9f20);
}
}   // namespace f4m_142a5a550

// @f4 0x142a5a570
namespace f4m_142a5a570 {
extern unsigned char DAT_1458cd160[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9f30();

void FUN_142a5a570()
{
    FUN_141b41ca0(DAT_1458cd160);
    FUN_142936bcc(FUN_142bb9f30);
}
}   // namespace f4m_142a5a570

// @f4 0x142a5a590
namespace f4m_142a5a590 {
extern unsigned char DAT_1458cd148[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9f40();

void FUN_142a5a590()
{
    FUN_141b41ca0(DAT_1458cd148);
    FUN_142936bcc(FUN_142bb9f40);
}
}   // namespace f4m_142a5a590

// @f4 0x142a5a5b0
namespace f4m_142a5a5b0 {
struct StaticObject_1458cd150;
extern StaticObject_1458cd150 DAT_1458cd150;

void FUN_141b41ca0(StaticObject_1458cd150* object); // its constructor
void FUN_142bb9f50();                                // its exit-time destructor
int  FUN_142936bcc(void (*function)());              // atexit

// Start-up initialiser: constructs a static object and registers its destructor to run at exit.
void FUN_142a5a5b0()
{
    FUN_141b41ca0(&DAT_1458cd150);
    FUN_142936bcc(FUN_142bb9f50);
}
}   // namespace f4m_142a5a5b0

// @f4 0x142a5a5d0
namespace f4m_142a5a5d0 {
extern float DAT_145a052ac;
extern float DAT_142c494e8;
extern float DAT_145a052a8;

void FUN_142a5a5d0()
{
	DAT_145a052a8 = DAT_142c494e8 * DAT_145a052ac;
}
}   // namespace f4m_142a5a5d0

// @f4 0x142a5a5f0
namespace f4m_142a5a5f0 {
extern float DAT_14373d364;
extern float DAT_145a052ac;

void FUN_142a5a5f0()
{
    DAT_145a052ac = DAT_14373d364;
}
}   // namespace f4m_142a5a5f0

// @f4 0x142a5a610
namespace f4m_142a5a610 {
extern unsigned char DAT_145a052b8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a5a610()
{
	FUN_1414a5bf0(DAT_145a052b8, 0);
}
}   // namespace f4m_142a5a610

// @f4 0x142a5a620
namespace f4m_142a5a620 {
extern float DAT_14373d4a8;
extern float DAT_145a052c8;

float FUN_142a5a620()
{
    DAT_145a052c8 = 1.0f / DAT_14373d4a8;
    return 1.0f / DAT_14373d4a8;
}
}   // namespace f4m_142a5a620

// @f4 0x142a5a640
namespace f4m_142a5a640 {
extern float DAT_145a052a8;
extern float DAT_145a052c4;

void FUN_142a5a640()
{
    DAT_145a052c4 = DAT_145a052a8;
}
}   // namespace f4m_142a5a640

// @f4 0x142a5a660
namespace f4m_142a5a660 {
extern float DAT_145a052a8;
extern float DAT_145a052b0;

void FUN_142a5a660()
{
    DAT_145a052b0 = DAT_145a052a8;
}
}   // namespace f4m_142a5a660

// @f4 0x142a5a680
namespace f4m_142a5a680 {
extern float DAT_145a052ac;
extern float DAT_145a052b4;

void FUN_142a5a680()
{
    DAT_145a052b4 = DAT_145a052ac;
}
}   // namespace f4m_142a5a680

// @f4 0x142a5a6a0
namespace f4m_142a5a6a0 {
extern float DAT_145a052ac;
extern float DAT_145a052c0;

void FUN_142a5a6a0()
{
    DAT_145a052c0 = DAT_145a052ac;
}
}   // namespace f4m_142a5a6a0

// @f4 0x142a5a6c0
namespace f4m_142a5a6c0 {
class BGSPackageDataBool;
class BGSPackageDataFloat;
class BGSPackageDataObjectList;
class BGSPackageDataLocation;
class IAITarget;
class IPackageDataAIWorldLocationHandle;


class PackageTypeInfo;
class IPackageDataTypeCheck {
public:
    virtual ~IPackageDataTypeCheck();
    virtual const PackageTypeInfo* GetInputType() const = 0;
    virtual const PackageTypeInfo* GetStorageType() const = 0;
};

template<class Input, class Storage>
class BGSPackageDataTypeCheck : public IPackageDataTypeCheck {
public:
    virtual const PackageTypeInfo* GetInputType() const;
    virtual const PackageTypeInfo* GetStorageType() const;
};

struct PackageParameter {
    const char* name;
    const IPackageDataTypeCheck* checker;
    bool required;
};

extern int FUN_142936bcc(void (*cleanup)());
extern PackageParameter DAT_14373d370[];

typedef BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList> TargetListCheck;
extern TargetListCheck DAT_1458cebc0;
extern unsigned DAT_1458cebc8;
extern void FUN_142b52430();

typedef BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation> LocationCheck;
extern LocationCheck DAT_145a05130;
extern unsigned DAT_145a05138;
extern void FUN_142bb9860();

typedef BGSPackageDataTypeCheck<BGSPackageDataFloat, BGSPackageDataFloat> FloatTypeCheck;
extern FloatTypeCheck DAT_1458cd1c8;
extern unsigned DAT_1458cd1d0;
extern void FUN_142b519e0();

typedef BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool> BoolTypeCheck;
extern BoolTypeCheck DAT_1458cd1b8;
extern unsigned DAT_1458cd1c0;
extern void FUN_142b519d0();


template<class Checker>
inline Checker* getPackageChecker(Checker& instance, unsigned& initialized, void (*cleanup)())
{
    if (!(initialized & 1)) {
        initialized |= 1;
        new (&instance) Checker;
        FUN_142936bcc(cleanup);
    }
    return &instance;
}

void FUN_142a5a6c0()
{
    DAT_14373d370[0].checker = getPackageChecker(DAT_1458cebc0, DAT_1458cebc8, FUN_142b52430);
    DAT_14373d370[0].required = false;
    DAT_14373d370[1].name = "FleeTo";
    DAT_14373d370[1].checker = getPackageChecker(DAT_145a05130, DAT_145a05138, FUN_142bb9860);
    DAT_14373d370[1].required = false;
    DAT_14373d370[2].name = "UseDynamicGoalInstead";
    DAT_14373d370[2].checker = getPackageChecker(DAT_1458cd1b8, DAT_1458cd1c0, FUN_142b519d0);
    DAT_14373d370[2].required = true;
    DAT_14373d370[3].name = "GoalRadius";
    DAT_14373d370[3].checker = getPackageChecker(DAT_1458cd1c8, DAT_1458cd1d0, FUN_142b519e0);
    DAT_14373d370[3].required = true;
    DAT_14373d370[4].name = "AvoidNodeRadius";
    DAT_14373d370[4].checker = getPackageChecker(DAT_1458cd1c8, DAT_1458cd1d0, FUN_142b519e0);
    DAT_14373d370[4].required = true;
    DAT_14373d370[5].name = "FleeDist";
    DAT_14373d370[5].checker = getPackageChecker(DAT_1458cd1c8, DAT_1458cd1d0, FUN_142b519e0);
    DAT_14373d370[5].required = true;
    DAT_14373d370[6].name = "RideHorseIfPossible";
    DAT_14373d370[6].checker = getPackageChecker(DAT_1458cd1b8, DAT_1458cd1c0, FUN_142b519d0);
    DAT_14373d370[6].required = false;
    DAT_14373d370[7].name = "ForgetDeadThreats";
    DAT_14373d370[7].checker = getPackageChecker(DAT_1458cd1b8, DAT_1458cd1c0, FUN_142b519d0);
    DAT_14373d370[7].required = false;
    DAT_14373d370[8].name = "Quiet";
    DAT_14373d370[8].checker = getPackageChecker(DAT_1458cd1b8, DAT_1458cd1c0, FUN_142b519d0);
    DAT_14373d370[8].required = false;
    DAT_14373d370[9].name = "CountsAsIsFleeing";
    DAT_14373d370[9].checker = getPackageChecker(DAT_1458cd1b8, DAT_1458cd1c0, FUN_142b519d0);
    DAT_14373d370[9].required = false;
    DAT_14373d370[10].name = "FaceFleeTarget";
    DAT_14373d370[10].checker = getPackageChecker(DAT_1458cd1b8, DAT_1458cd1c0, FUN_142b519d0);
    DAT_14373d370[10].required = false;
}
}   // namespace f4m_142a5a6c0

// @f4 0x142a5aa00
namespace f4m_142a5aa00 {
extern uint8_t DAT_142bb9f70;
void* FUN_142936bcc(void*);

void* FUN_142a5aa00(void) {
    return FUN_142936bcc(&DAT_142bb9f70);
}
}   // namespace f4m_142a5aa00

// @f4 0x142a5aa10
namespace f4m_142a5aa10 {
extern float DAT_145a052c8;
extern float DAT_145a052f0;
extern float DAT_145a052f4;
extern float DAT_145a052f8;

void FUN_142a5aa10()
{
	DAT_145a052f0 = DAT_145a052c8;
	DAT_145a052f4 = DAT_145a052c8;
	DAT_145a052f8 = DAT_145a052c8;
}
}   // namespace f4m_142a5aa10

// @f4 0x142a5aa40
namespace f4m_142a5aa40 {
extern float DAT_14373d4a8;
extern float DAT_145a052e0;
extern float DAT_145a052e4;
extern float DAT_145a052e8;

void FUN_142a5aa40()
{
	DAT_145a052e0 = DAT_14373d4a8;
	DAT_145a052e4 = DAT_14373d4a8;
	DAT_145a052e8 = DAT_14373d4a8;
}
}   // namespace f4m_142a5aa40

// @f4 0x142a5aa70
namespace f4m_142a5aa70 {
extern unsigned char DAT_1438cd038[];
void FUN_142bb9fa0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a5aa70() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bb9fa0);
}
}   // namespace f4m_142a5aa70

// @f4 0x142a5aaa0
namespace f4m_142a5aaa0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a5aaa0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a5aaa0

// @f4 0x142a5aab0
namespace f4m_142a5aab0 {
extern uint8_t DAT_142bba000;
void* FUN_142936bcc(void*);

void* FUN_142a5aab0(void) {
    return FUN_142936bcc(&DAT_142bba000);
}
}   // namespace f4m_142a5aab0

// @f4 0x142a5aac0
namespace f4m_142a5aac0 {
extern uint8_t DAT_142bba010;
void* FUN_142936bcc(void*);

void* FUN_142a5aac0(void) {
    return FUN_142936bcc(&DAT_142bba010);
}
}   // namespace f4m_142a5aac0

// @f4 0x142a5aad0
namespace f4m_142a5aad0 {
extern uint8_t DAT_142bba020;
void* FUN_142936bcc(void*);

void* FUN_142a5aad0(void) {
    return FUN_142936bcc(&DAT_142bba020);
}
}   // namespace f4m_142a5aad0

// @f4 0x142a5aae0
namespace f4m_142a5aae0 {
extern uint8_t DAT_142bba030;
void* FUN_142936bcc(void*);

void* FUN_142a5aae0(void) {
    return FUN_142936bcc(&DAT_142bba030);
}
}   // namespace f4m_142a5aae0

// @f4 0x142a5aaf0
namespace f4m_142a5aaf0 {
extern unsigned char DAT_1458cd128[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba040();

void FUN_142a5aaf0()
{
    FUN_141b41ca0(DAT_1458cd128);
    FUN_142936bcc(FUN_142bba040);
}
}   // namespace f4m_142a5aaf0

// @f4 0x142a5ab10
namespace f4m_142a5ab10 {
extern unsigned char DAT_145a03120[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba050();

void FUN_142a5ab10()
{
    FUN_141b41ca0(DAT_145a03120);
    FUN_142936bcc(FUN_142bba050);
}
}   // namespace f4m_142a5ab10

// @f4 0x142a5ab30
namespace f4m_142a5ab30 {
extern unsigned char DAT_1458cd120[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba060();

void FUN_142a5ab30()
{
    FUN_141b41ca0(DAT_1458cd120);
    FUN_142936bcc(FUN_142bba060);
}
}   // namespace f4m_142a5ab30

// @f4 0x142a5ab50
namespace f4m_142a5ab50 {
extern unsigned char DAT_145a03128[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba070();

void FUN_142a5ab50()
{
    FUN_141b41ca0(DAT_145a03128);
    FUN_142936bcc(FUN_142bba070);
}
}   // namespace f4m_142a5ab50

// @f4 0x142a5ab70
namespace f4m_142a5ab70 {
extern unsigned char DAT_1458cd130[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba080();

void FUN_142a5ab70()
{
    FUN_141b41ca0(DAT_1458cd130);
    FUN_142936bcc(FUN_142bba080);
}
}   // namespace f4m_142a5ab70

// @f4 0x142a5ab90
namespace f4m_142a5ab90 {
extern unsigned char DAT_1458cd168[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba090();

void FUN_142a5ab90()
{
    FUN_141b41ca0(DAT_1458cd168);
    FUN_142936bcc(FUN_142bba090);
}
}   // namespace f4m_142a5ab90

// @f4 0x142a5abb0
namespace f4m_142a5abb0 {
extern unsigned char DAT_1458cd170[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba0a0();

void FUN_142a5abb0()
{
    FUN_141b41ca0(DAT_1458cd170);
    FUN_142936bcc(FUN_142bba0a0);
}
}   // namespace f4m_142a5abb0

// @f4 0x142a5abd0
namespace f4m_142a5abd0 {
extern unsigned char DAT_1458cd138[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba0b0();

void FUN_142a5abd0()
{
    FUN_141b41ca0(DAT_1458cd138);
    FUN_142936bcc(FUN_142bba0b0);
}
}   // namespace f4m_142a5abd0

// @f4 0x142a5abf0
namespace f4m_142a5abf0 {
extern unsigned char DAT_1458cd140[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba0c0();

void FUN_142a5abf0()
{
    FUN_141b41ca0(DAT_1458cd140);
    FUN_142936bcc(FUN_142bba0c0);
}
}   // namespace f4m_142a5abf0

// @f4 0x142a5ac10
namespace f4m_142a5ac10 {
extern unsigned char DAT_1458cd158[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba0d0();

void FUN_142a5ac10()
{
    FUN_141b41ca0(DAT_1458cd158);
    FUN_142936bcc(FUN_142bba0d0);
}
}   // namespace f4m_142a5ac10

// @f4 0x142a5ac30
namespace f4m_142a5ac30 {
extern unsigned char DAT_1458cd160[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba0e0();

void FUN_142a5ac30()
{
    FUN_141b41ca0(DAT_1458cd160);
    FUN_142936bcc(FUN_142bba0e0);
}
}   // namespace f4m_142a5ac30

// @f4 0x142a5ac50
namespace f4m_142a5ac50 {
extern unsigned char DAT_1458cd148[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba0f0();

void FUN_142a5ac50()
{
    FUN_141b41ca0(DAT_1458cd148);
    FUN_142936bcc(FUN_142bba0f0);
}
}   // namespace f4m_142a5ac50

// @f4 0x142a5ac70
namespace f4m_142a5ac70 {
extern unsigned char DAT_1458cd150[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba100();

void FUN_142a5ac70()
{
    FUN_141b41ca0(DAT_1458cd150);
    FUN_142936bcc(FUN_142bba100);
}
}   // namespace f4m_142a5ac70

// @f4 0x142a5ac90
namespace f4m_142a5ac90 {
extern float DAT_145a05314;
extern float DAT_142c494e8;
extern float DAT_145a05310;

void FUN_142a5ac90()
{
	DAT_145a05310 = DAT_142c494e8 * DAT_145a05314;
}
}   // namespace f4m_142a5ac90

// @f4 0x142a5acb0
namespace f4m_142a5acb0 {
extern float DAT_14373d774;
extern float DAT_145a05314;

void FUN_142a5acb0()
{
    DAT_145a05314 = DAT_14373d774;
}
}   // namespace f4m_142a5acb0

// @f4 0x142a5acd0
namespace f4m_142a5acd0 {
extern unsigned char DAT_145a05320[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a5acd0()
{
	FUN_1414a5bf0(DAT_145a05320, 0);
}
}   // namespace f4m_142a5acd0

// @f4 0x142a5ace0
namespace f4m_142a5ace0 {
extern float DAT_14373d7d8;
extern float DAT_145a05330;

float FUN_142a5ace0()
{
    DAT_145a05330 = 1.0f / DAT_14373d7d8;
    return 1.0f / DAT_14373d7d8;
}
}   // namespace f4m_142a5ace0

// @f4 0x142a5ad00
namespace f4m_142a5ad00 {
extern float DAT_145a05310;
extern float DAT_145a0532c;

void FUN_142a5ad00()
{
    DAT_145a0532c = DAT_145a05310;
}
}   // namespace f4m_142a5ad00

// @f4 0x142a5ad20
namespace f4m_142a5ad20 {
extern float DAT_145a05310;
extern float DAT_145a05318;

void FUN_142a5ad20()
{
    DAT_145a05318 = DAT_145a05310;
}
}   // namespace f4m_142a5ad20

// @f4 0x142a5ad40
namespace f4m_142a5ad40 {
extern float DAT_145a05314;
extern float DAT_145a0531c;

void FUN_142a5ad40()
{
    DAT_145a0531c = DAT_145a05314;
}
}   // namespace f4m_142a5ad40

// @f4 0x142a5ad60
namespace f4m_142a5ad60 {
extern float DAT_145a05314;
extern float DAT_145a05328;

void FUN_142a5ad60()
{
    DAT_145a05328 = DAT_145a05314;
}
}   // namespace f4m_142a5ad60

// @f4 0x142a5ad80
namespace f4m_142a5ad80 {
int FUN_142936bcc(void (*func)());

struct PackageDataTypeCheck
{
    const void* const* vtable;
};

extern uint32_t DAT_1458cd1b0;
extern PackageDataTypeCheck DAT_1458cd1a8;
extern const void* DAT_142c49c98[];
void FUN_142b519f0();

extern uint32_t DAT_1458cd1c0;
extern PackageDataTypeCheck DAT_1458cd1b8;
extern const void* DAT_142c49cc8[];
void FUN_142b519d0();

extern PackageDataTypeCheck* DAT_14373d780;
extern bool DAT_14373d788;
extern const char* DAT_14373d790;
extern PackageDataTypeCheck* DAT_14373d798;
extern bool DAT_14373d7a0;

void FUN_142a5ad80()
{
    if (!(DAT_1458cd1b0 & 1))
    {
        DAT_1458cd1b0 |= 1;
        DAT_1458cd1a8.vtable = DAT_142c49c98;
        FUN_142936bcc(FUN_142b519f0);
    }
    DAT_14373d788 = true;
    DAT_14373d780 = &DAT_1458cd1a8;
    DAT_14373d790 = "DisableCollisionChecks";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = DAT_142c49cc8;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_14373d7a0 = true;
    DAT_14373d798 = &DAT_1458cd1b8;
}
}   // namespace f4m_142a5ad80

// @f4 0x142a5ae20
namespace f4m_142a5ae20 {
extern float DAT_145a05330;
extern float DAT_145a05350;
extern float DAT_145a05354;
extern float DAT_145a05358;

void FUN_142a5ae20()
{
	DAT_145a05350 = DAT_145a05330;
	DAT_145a05354 = DAT_145a05330;
	DAT_145a05358 = DAT_145a05330;
}
}   // namespace f4m_142a5ae20

// @f4 0x142a5ae50
namespace f4m_142a5ae50 {
extern float DAT_14373d7d8;
extern float DAT_145a05340;
extern float DAT_145a05344;
extern float DAT_145a05348;

void FUN_142a5ae50()
{
	DAT_145a05340 = DAT_14373d7d8;
	DAT_145a05344 = DAT_14373d7d8;
	DAT_145a05348 = DAT_14373d7d8;
}
}   // namespace f4m_142a5ae50

// @f4 0x142a5ae80
namespace f4m_142a5ae80 {
extern unsigned char DAT_1438cd038[];
void FUN_142bba120();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a5ae80() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bba120);
}
}   // namespace f4m_142a5ae80

// @f4 0x142a5aeb0
namespace f4m_142a5aeb0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a5aeb0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a5aeb0

// @f4 0x142a5aec0
namespace f4m_142a5aec0 {
extern uint8_t DAT_142bba180;
void* FUN_142936bcc(void*);

void* FUN_142a5aec0(void) {
    return FUN_142936bcc(&DAT_142bba180);
}
}   // namespace f4m_142a5aec0

// @f4 0x142a5aed0
namespace f4m_142a5aed0 {
extern uint8_t DAT_142bba190;
void* FUN_142936bcc(void*);

void* FUN_142a5aed0(void) {
    return FUN_142936bcc(&DAT_142bba190);
}
}   // namespace f4m_142a5aed0

// @f4 0x142a5aee0
namespace f4m_142a5aee0 {
extern uint8_t DAT_142bba1a0;
void* FUN_142936bcc(void*);

void* FUN_142a5aee0(void) {
    return FUN_142936bcc(&DAT_142bba1a0);
}
}   // namespace f4m_142a5aee0

// @f4 0x142a5aef0
namespace f4m_142a5aef0 {
extern uint8_t DAT_142bba1b0;
void* FUN_142936bcc(void*);

void* FUN_142a5aef0(void) {
    return FUN_142936bcc(&DAT_142bba1b0);
}
}   // namespace f4m_142a5aef0

// @f4 0x142a5af00
namespace f4m_142a5af00 {
extern uint8_t DAT_142bba1c0;
void* FUN_142936bcc(void*);

void* FUN_142a5af00(void) {
    return FUN_142936bcc(&DAT_142bba1c0);
}
}   // namespace f4m_142a5af00

// @f4 0x142a5af10
namespace f4m_142a5af10 {
extern uint8_t DAT_142bba1d0;
void* FUN_142936bcc(void*);

void* FUN_142a5af10(void) {
    return FUN_142936bcc(&DAT_142bba1d0);
}
}   // namespace f4m_142a5af10

// @f4 0x142a5af20
namespace f4m_142a5af20 {
extern unsigned char DAT_1458cd128[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba1e0();

void FUN_142a5af20()
{
    FUN_141b41ca0(DAT_1458cd128);
    FUN_142936bcc(FUN_142bba1e0);
}
}   // namespace f4m_142a5af20

// @f4 0x142a5af40
namespace f4m_142a5af40 {
extern unsigned char DAT_145a03130[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba1f0();

void FUN_142a5af40()
{
    FUN_141b41ca0(DAT_145a03130);
    FUN_142936bcc(FUN_142bba1f0);
}
}   // namespace f4m_142a5af40

// @f4 0x142a5af60
namespace f4m_142a5af60 {
extern unsigned char DAT_145a03138[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba200();

void FUN_142a5af60()
{
    FUN_141b41ca0(DAT_145a03138);
    FUN_142936bcc(FUN_142bba200);
}
}   // namespace f4m_142a5af60

// @f4 0x142a5af80
namespace f4m_142a5af80 {
extern unsigned char DAT_1458cd050[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba210();

void FUN_142a5af80()
{
    FUN_141b41ca0(DAT_1458cd050);
    FUN_142936bcc(FUN_142bba210);
}
}   // namespace f4m_142a5af80

// @f4 0x142a5afa0
namespace f4m_142a5afa0 {
extern unsigned char DAT_1458cd120[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba220();

void FUN_142a5afa0()
{
    FUN_141b41ca0(DAT_1458cd120);
    FUN_142936bcc(FUN_142bba220);
}
}   // namespace f4m_142a5afa0

// @f4 0x142a5afc0
namespace f4m_142a5afc0 {
extern unsigned char DAT_145a03140[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba230();

void FUN_142a5afc0()
{
    FUN_141b41ca0(DAT_145a03140);
    FUN_142936bcc(FUN_142bba230);
}
}   // namespace f4m_142a5afc0

// @f4 0x142a5afe0
namespace f4m_142a5afe0 {
extern unsigned char DAT_1458cd130[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba240();

void FUN_142a5afe0()
{
    FUN_141b41ca0(DAT_1458cd130);
    FUN_142936bcc(FUN_142bba240);
}
}   // namespace f4m_142a5afe0
