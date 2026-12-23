// src/f4staging/f4blk_142a70000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a7f1b0
namespace f4m_142a7f1b0 {
struct BSFixedString;
BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
BSFixedString* FUN_141b41d70(BSFixedString* string, const BSFixedString* other);
int FUN_142936bcc(void (*cleanup)());

extern BSFixedString DAT_145a621c0;
extern BSFixedString DAT_145a621d0;
extern BSFixedString DAT_145a62220;
extern BSFixedString DAT_145a62230;
extern BSFixedString DAT_145a62240;
extern BSFixedString DAT_145a62260;
extern BSFixedString DAT_145a62280;
extern BSFixedString DAT_145a62290;
extern BSFixedString DAT_145a622a0;
extern BSFixedString DAT_145a622c0;
extern BSFixedString DAT_145a622d0;
extern BSFixedString DAT_145a62320;
extern BSFixedString DAT_145a62330;
extern BSFixedString DAT_145a62340;
extern BSFixedString DAT_145a62350;
extern BSFixedString DAT_145a62380;
extern BSFixedString DAT_145a62390;
extern BSFixedString DAT_145a623a0;
extern BSFixedString DAT_145a623b0;
extern BSFixedString DAT_145a623c0;
extern BSFixedString DAT_145a623d0;
extern BSFixedString DAT_145a62ab0;
extern BSFixedString DAT_145a62ab8;
extern BSFixedString DAT_145a62ac0;
extern BSFixedString DAT_145a62ac8;
extern BSFixedString DAT_145a62ad0;
extern BSFixedString DAT_145a62ad8;
extern BSFixedString DAT_145a62ae0;
extern BSFixedString DAT_145a62ae8;
extern BSFixedString DAT_145a62af0;
extern BSFixedString DAT_145a62af8;
extern BSFixedString DAT_145a62b00;
extern BSFixedString DAT_145a62b08;
extern BSFixedString DAT_145a62b10;
extern BSFixedString DAT_145a62b18;
extern BSFixedString DAT_145a62b20;
extern BSFixedString DAT_145a62b28;
extern BSFixedString DAT_145a62b30;
extern BSFixedString DAT_145a62b38;
extern BSFixedString DAT_145a62b40;
extern BSFixedString DAT_145a62b48;
extern BSFixedString DAT_145a62b50;
extern const char DAT_142d16da4[];
extern uint32_t DAT_145a621c8;
extern uint32_t DAT_145a621d8;
extern uint32_t DAT_145a62228;
extern uint32_t DAT_145a62238;
extern uint32_t DAT_145a62248;
extern uint32_t DAT_145a62268;
extern uint32_t DAT_145a62288;
extern uint32_t DAT_145a62298;
extern uint32_t DAT_145a622a8;
extern uint32_t DAT_145a622c8;
extern uint32_t DAT_145a622d8;
extern uint32_t DAT_145a62328;
extern uint32_t DAT_145a62338;
extern uint32_t DAT_145a62348;
extern uint32_t DAT_145a62358;
extern uint32_t DAT_145a62388;
extern uint32_t DAT_145a62398;
extern uint32_t DAT_145a623a8;
extern uint32_t DAT_145a623b8;
extern uint32_t DAT_145a623c8;
extern uint32_t DAT_145a623d8;
void FUN_142bc9760();
void FUN_142bc9770();
void FUN_142bc97c0();
void FUN_142bc97d0();
void FUN_142bc97e0();
void FUN_142bc9810();
void FUN_142bc9830();
void FUN_142bc9840();
void FUN_142bc9860();
void FUN_142bc9880();
void FUN_142bc9890();
void FUN_142bc98e0();
void FUN_142bc98f0();
void FUN_142bc9970();
void FUN_142bc9980();
void FUN_142bc99b0();
void FUN_142bc99c0();
void FUN_142bc99d0();
void FUN_142bc99e0();
void FUN_142bc99f0();
void FUN_142bc9a00();
void FUN_142bca060();

static inline void InstallName(BSFixedString& destination, BSFixedString& name,
                               uint32_t& initialized, const char* text, void (*cleanup)())
{
    if (!(initialized & 1)) {
        initialized |= 1;
        FUN_141b41d40(&name, text);
        FUN_142936bcc(cleanup);
    }
    FUN_141b41d70(&destination, &name);
}

int FUN_142a7f1b0()
{
    InstallName(DAT_145a62ab0, DAT_145a621d0, DAT_145a621d8, DAT_142d16da4, FUN_142bc9770);
    InstallName(DAT_145a62ab8, DAT_145a62390, DAT_145a62398, "VATS", FUN_142bc99c0);
    InstallName(DAT_145a62ac0, DAT_145a623a0, DAT_145a623a8, "VATSPlayback", FUN_142bc99d0);
    InstallName(DAT_145a62ac8, DAT_145a621c0, DAT_145a621c8, "ActivateTypeMode", FUN_142bc9760);
    InstallName(DAT_145a62ad0, DAT_145a62350, DAT_145a62358, "SitWaitMode", FUN_142bc9980);
    InstallName(DAT_145a62ad8, DAT_145a623b0, DAT_145a623b8, "VertibirdMode", FUN_142bc99e0);
    InstallName(DAT_145a62ae0, DAT_145a62220, DAT_145a62228, "ContainerMode", FUN_142bc97c0);
    InstallName(DAT_145a62ae8, DAT_145a62240, DAT_145a62248, "DialogueMode", FUN_142bc97e0);
    InstallName(DAT_145a62af0, DAT_145a62230, DAT_145a62238, "DialogueCameraMode", FUN_142bc97d0);
    InstallName(DAT_145a62af8, DAT_145a62280, DAT_145a62288, "InspectMode", FUN_142bc9840);
    InstallName(DAT_145a62b00, DAT_145a622c0, DAT_145a622c8, "LockpickingMode", FUN_142bc9880);
    InstallName(DAT_145a62b08, DAT_145a622d0, DAT_145a622d8, "LooksMenu", FUN_142bc9890);
    InstallName(DAT_145a62b10, DAT_145a62320, DAT_145a62328, "Pipboy", FUN_142bc98e0);
    InstallName(DAT_145a62b18, DAT_145a62380, DAT_145a62388, "TerminalMode", FUN_142bc99b0);
    InstallName(DAT_145a62b20, DAT_145a623c0, DAT_145a623c8, "WorkshopMode", FUN_142bc9a00);
    InstallName(DAT_145a62b28, DAT_145a623d0, DAT_145a623d8, "WorkshopCaravanMode", FUN_142bc99f0);
    InstallName(DAT_145a62b30, DAT_145a62330, DAT_145a62338, "PowerArmor", FUN_142bc98f0);
    InstallName(DAT_145a62b38, DAT_145a622a0, DAT_145a622a8, "IronSights", FUN_142bc9860);
    InstallName(DAT_145a62b40, DAT_145a62340, DAT_145a62348, "ScopeMenu", FUN_142bc9970);
    InstallName(DAT_145a62b48, DAT_145a62260, DAT_145a62268, "FurnitureEnterExit", FUN_142bc9810);
    InstallName(DAT_145a62b50, DAT_145a62290, DAT_145a62298, "InsideMemory", FUN_142bc9830);
    return FUN_142936bcc(FUN_142bca060);
}
}   // namespace f4m_142a7f1b0

// @f4 0x142a7f770
namespace f4m_142a7f770 {
extern int DAT_145a621c8;
extern int DAT_145a621d8;
extern int DAT_145a622a8;
extern int DAT_145a62348;
extern int DAT_145a62358;
extern int DAT_145a623b8;
extern unsigned char DAT_145a621c0[];
extern unsigned char DAT_145a621d0[];
extern unsigned char DAT_145a622a0[];
extern unsigned char DAT_145a62340[];
extern unsigned char DAT_145a62350[];
extern unsigned char DAT_145a623b0[];
extern unsigned char DAT_145a62b58[];
extern unsigned char DAT_145a62b60[];
extern unsigned char DAT_145a62b68[];
extern unsigned char DAT_145a62b70[];
extern unsigned char DAT_145a62b78[];
extern unsigned char DAT_145a62b80[];
void* FUN_141b41d40(void*, const char*);
void* FUN_141b41d70(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142bc9760();
void FUN_142bc9770();
void FUN_142bc9860();
void FUN_142bc9970();
void FUN_142bc9980();
void FUN_142bc99e0();
void FUN_142bca0a0();

void FUN_142a7f770()
{
    if ((DAT_145a621d8 & 1) == 0)
    {
        DAT_145a621d8 = DAT_145a621d8 | 1;
        FUN_141b41d40(DAT_145a621d0, "All");
        FUN_142936bcc(FUN_142bc9770);
    }
    FUN_141b41d70(DAT_145a62b58, DAT_145a621d0);
    if ((DAT_145a621c8 & 1) == 0)
    {
        DAT_145a621c8 = DAT_145a621c8 | 1;
        FUN_141b41d40(DAT_145a621c0, "ActivateTypeMode");
        FUN_142936bcc(FUN_142bc9760);
    }
    FUN_141b41d70(DAT_145a62b60, DAT_145a621c0);
    if ((DAT_145a62358 & 1) == 0)
    {
        DAT_145a62358 = DAT_145a62358 | 1;
        FUN_141b41d40(DAT_145a62350, "SitWaitMode");
        FUN_142936bcc(FUN_142bc9980);
    }
    FUN_141b41d70(DAT_145a62b68, DAT_145a62350);
    if ((DAT_145a623b8 & 1) == 0)
    {
        DAT_145a623b8 = DAT_145a623b8 | 1;
        FUN_141b41d40(DAT_145a623b0, "VertibirdMode");
        FUN_142936bcc(FUN_142bc99e0);
    }
    FUN_141b41d70(DAT_145a62b70, DAT_145a623b0);
    if ((DAT_145a622a8 & 1) == 0)
    {
        DAT_145a622a8 = DAT_145a622a8 | 1;
        FUN_141b41d40(DAT_145a622a0, "IronSights");
        FUN_142936bcc(FUN_142bc9860);
    }
    FUN_141b41d70(DAT_145a62b78, DAT_145a622a0);
    if ((DAT_145a62348 & 1) == 0)
    {
        DAT_145a62348 = DAT_145a62348 | 1;
        FUN_141b41d40(DAT_145a62340, "ScopeMenu");
        FUN_142936bcc(FUN_142bc9970);
    }
    FUN_141b41d70(DAT_145a62b80, DAT_145a62340);
    FUN_142936bcc(FUN_142bca0a0);
}
}   // namespace f4m_142a7f770

// @f4 0x142a7f9f0
namespace f4m_142a7f9f0 {
extern float DAT_145a62f08;
extern float DAT_142c494e8;
extern float DAT_145a62f14;

void FUN_142a7f9f0()
{
	DAT_145a62f14 = DAT_142c494e8 * DAT_145a62f08;
}
}   // namespace f4m_142a7f9f0

// @f4 0x142a7fa10
namespace f4m_142a7fa10 {
extern float DAT_143766e30;
extern float DAT_145a62f08;

void FUN_142a7fa10()
{
    DAT_145a62f08 = DAT_143766e30;
}
}   // namespace f4m_142a7fa10

// @f4 0x142a7fa30
namespace f4m_142a7fa30 {
extern unsigned char DAT_145a62f00[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a7fa30()
{
	FUN_1414a5bf0(DAT_145a62f00, 0);
}
}   // namespace f4m_142a7fa30

// @f4 0x142a7fb00
namespace f4m_142a7fb00 {
extern float DAT_143766e64;
extern float DAT_145a62f1c;

float FUN_142a7fb00()
{
    DAT_145a62f1c = 1.0f / DAT_143766e64;
    return 1.0f / DAT_143766e64;
}
}   // namespace f4m_142a7fb00

// @f4 0x142a7fb20
namespace f4m_142a7fb20 {
extern float DAT_145a62f14;
extern float DAT_145a62f18;

void FUN_142a7fb20()
{
    DAT_145a62f18 = DAT_145a62f14;
}
}   // namespace f4m_142a7fb20

// @f4 0x142a7fb40
namespace f4m_142a7fb40 {
extern float DAT_145a62f08;
extern float DAT_145a62f0c;

void FUN_142a7fb40()
{
    DAT_145a62f0c = DAT_145a62f08;
}
}   // namespace f4m_142a7fb40

// @f4 0x142a7fb60
namespace f4m_142a7fb60 {
extern float DAT_145a62f08;
extern float DAT_145a62f10;

void FUN_142a7fb60()
{
    DAT_145a62f10 = DAT_145a62f08;
}
}   // namespace f4m_142a7fb60

// @f4 0x142a7fc40
namespace f4m_142a7fc40 {
extern float DAT_145a62f1c;
extern float DAT_145a62f30;
extern float DAT_145a62f34;
extern float DAT_145a62f38;

void FUN_142a7fc40()
{
    const float component = DAT_145a62f1c;
    DAT_145a62f30 = component;
    DAT_145a62f34 = component;
    DAT_145a62f38 = component;
}
}   // namespace f4m_142a7fc40

// @f4 0x142a7fc70
namespace f4m_142a7fc70 {
extern float DAT_143766e64;
extern float DAT_145a62f20;
extern float DAT_145a62f24;
extern float DAT_145a62f28;

void FUN_142a7fc70()
{
	DAT_145a62f20 = DAT_143766e64;
	DAT_145a62f24 = DAT_143766e64;
	DAT_145a62f28 = DAT_143766e64;
}
}   // namespace f4m_142a7fc70

// @f4 0x142a7fca0
namespace f4m_142a7fca0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bca270();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a7fca0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bca270);
}
}   // namespace f4m_142a7fca0

// @f4 0x142a7fcd0
namespace f4m_142a7fcd0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a7fcd0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a7fcd0

// @f4 0x142a7fce0
namespace f4m_142a7fce0 {
void FUN_142936bcc(void* object);
extern char DAT_142bca2d0;

void FUN_142a7fce0()
{
    FUN_142936bcc(&DAT_142bca2d0);
}
}   // namespace f4m_142a7fce0

// @f4 0x142a7fcf0
namespace f4m_142a7fcf0 {
void FUN_142936bcc(void* object);
extern char DAT_142bca2e0;

void FUN_142a7fcf0()
{
    FUN_142936bcc(&DAT_142bca2e0);
}
}   // namespace f4m_142a7fcf0

// @f4 0x142a7fd00
namespace f4m_142a7fd00 {
void FUN_142936bcc(void* object);
extern char DAT_142bca2f0;

void FUN_142a7fd00()
{
    FUN_142936bcc(&DAT_142bca2f0);
}
}   // namespace f4m_142a7fd00

// @f4 0x142a7fd10
namespace f4m_142a7fd10 {
extern unsigned char DAT_145a64bd8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a7fd10()
{
	FUN_1414a5bf0(DAT_145a64bd8, 0);
}
}   // namespace f4m_142a7fd10

// @f4 0x142a7fd20
namespace f4m_142a7fd20 {
extern unsigned char DAT_1438cd038[];
void FUN_142bca300();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a7fd20() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bca300);
}
}   // namespace f4m_142a7fd20

// @f4 0x142a7fd50
namespace f4m_142a7fd50 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a7fd50()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a7fd50

// @f4 0x142a7fd60
namespace f4m_142a7fd60 {
union RotationPair
{
    uint64_t packed;
    float component[2];
};

struct RotationBasis
{
    RotationPair xx_xy;
    RotationPair xz_xw;
    RotationPair yx_yy;
    RotationPair yz_yw;
    RotationPair zx_zy;
    RotationPair zz_zw;
};

extern RotationBasis DAT_1458d0810;

void FUN_142a7fd60()
{
    RotationBasis& basis = DAT_1458d0810;
    basis.xx_xy.packed = 0;
    basis.yx_yy.packed = 0;
    basis.zz_zw.packed = 0;
    basis.xx_xy.component[0] = 1.0f;
    basis.yx_yy.component[1] = 1.0f;
    basis.zz_zw.component[0] = 1.0f;
    basis.xz_xw.packed = 0;
    basis.yz_yw.packed = 0;
    basis.zx_zy.packed = 0;
}
}   // namespace f4m_142a7fd60

// @f4 0x142a7fdb0
namespace f4m_142a7fdb0 {
void FUN_142936bcc(void* object);
extern char DAT_142bca360;

void FUN_142a7fdb0()
{
    FUN_142936bcc(&DAT_142bca360);
}
}   // namespace f4m_142a7fdb0

// @f4 0x142a7fdc0
namespace f4m_142a7fdc0 {
void FUN_142936bcc(void* object);
extern char DAT_142bca370;

void FUN_142a7fdc0()
{
    FUN_142936bcc(&DAT_142bca370);
}
}   // namespace f4m_142a7fdc0

// @f4 0x142a7fdd0
namespace f4m_142a7fdd0 {
extern unsigned char DAT_145a64be0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a7fdd0()
{
	FUN_1414a5bf0(DAT_145a64be0, 0);
}
}   // namespace f4m_142a7fdd0
