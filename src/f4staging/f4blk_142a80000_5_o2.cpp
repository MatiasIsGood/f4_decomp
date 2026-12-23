// src/f4staging/f4blk_142a80000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142a85560
namespace f4m_142a85560 {
extern float DAT_145a6745c;
extern float DAT_145a67478;

void FUN_142a85560()
{
    DAT_145a67478 = DAT_145a6745c;
}
}   // namespace f4m_142a85560

// @f4 0x142a85580
namespace f4m_142a85580 {
extern float DAT_145a6745c;
extern float DAT_145a67464;

void FUN_142a85580()
{
    DAT_145a67464 = DAT_145a6745c;
}
}   // namespace f4m_142a85580

// @f4 0x142a855a0
namespace f4m_142a855a0 {
extern float DAT_145a67460;
extern float DAT_145a67470;

void FUN_142a855a0()
{
    DAT_145a67470 = DAT_145a67460;
}
}   // namespace f4m_142a855a0

// @f4 0x142a855c0
namespace f4m_142a855c0 {
extern float DAT_145a67460;
extern float DAT_145a67474;

void FUN_142a855c0()
{
    DAT_145a67474 = DAT_145a67460;
}
}   // namespace f4m_142a855c0

// @f4 0x142a855e0
namespace f4m_142a855e0 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* FUN_1420419c0(void* p);
extern "C" void FUN_142043cf0(void* p, const char* name, void (*fn)(), int flags);
extern "C" void FUN_140b44bd0();

void FUN_142a855e0()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = FUN_1420419c0(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    FUN_142043cf0(p, "LooksMenu", FUN_140b44bd0, 0);
}
}   // namespace f4m_142a855e0

// @f4 0x142a85620
namespace f4m_142a85620 {
struct BSFixedString;
extern BSFixedString DAT_145a674a0;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bccfb0();
int FUN_142936bcc(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int FUN_142a85620()
{
    FUN_141b41d40(&DAT_145a674a0, "ScriptObject");
    return FUN_142936bcc(FUN_142bccfb0);
}
}   // namespace f4m_142a85620

// @f4 0x142a85650
namespace f4m_142a85650 {
// src: modding community (shared symbol map)
class BSFixedString
{
public:
    BSFixedString(const char* string) throw();

    const char* data;
};

extern BSFixedString DAT_145a67480;

void FUN_142bccfc0();
int FUN_142936bcc(void (*function)());

// Constructs the empty fixed string DAT_145a67480 and schedules its destructor FUN_142bccfc0 for exit.
void FUN_142a85650()
{
    new (&DAT_145a67480) BSFixedString("");
    FUN_142936bcc(FUN_142bccfc0);
}
}   // namespace f4m_142a85650

// @f4 0x142a85740
namespace f4m_142a85740 {
struct BSFixedString;
extern BSFixedString DAT_145a67498;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bcd050();
int FUN_142936bcc(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int FUN_142a85740()
{
    FUN_141b41d40(&DAT_145a67498, "self");
    return FUN_142936bcc(FUN_142bcd050);
}
}   // namespace f4m_142a85740

// @f4 0x142a85770
namespace f4m_142a85770 {
struct BSFixedString;
extern BSFixedString DAT_145a67490;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bcd060();
int FUN_142936bcc(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int FUN_142a85770()
{
    FUN_141b41d40(&DAT_145a67490, "::State");
    return FUN_142936bcc(FUN_142bcd060);
}
}   // namespace f4m_142a85770

// @f4 0x142a857a0
namespace f4m_142a857a0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145a67488[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bcd070();

void FUN_142a857a0()
{
    FUN_141b41d40(DAT_145a67488, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bcd070);
}
}   // namespace f4m_142a857a0

// @f4 0x142a857d0
namespace f4m_142a857d0 {
class BSFixedString;

extern BSFixedString DAT_145a674f0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bcd080();

// src: The initializer's string literal supplies the name.
void InitializeLookAtHeadOnGainFixedString()
{
    FUN_141b41d40(&DAT_145a674f0, "LookAtHead_OnGain");
    FUN_142936bcc(FUN_142bcd080);
}
}   // namespace f4m_142a857d0

// @f4 0x142a85860
namespace f4m_142a85860 {
extern float DAT_145a6747c;
extern float DAT_145a67510;
extern float DAT_145a67514;
extern float DAT_145a67518;

// Fills three global settings from one at startup.
void FUN_142a85860()
{
    DAT_145a67510 = DAT_145a6747c;
    DAT_145a67514 = DAT_145a6747c;
    DAT_145a67518 = DAT_145a6747c;
}
}   // namespace f4m_142a85860

// @f4 0x142a85890
namespace f4m_142a85890 {
extern float DAT_14377e1d0;
extern float DAT_145a67500;
extern float DAT_145a67504;
extern float DAT_145a67508;

// Fills three global settings from one at startup.
void FUN_142a85890()
{
    DAT_145a67500 = DAT_14377e1d0;
    DAT_145a67504 = DAT_14377e1d0;
    DAT_145a67508 = DAT_14377e1d0;
}
}   // namespace f4m_142a85890

// @f4 0x142a858c0
namespace f4m_142a858c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcd0d0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a858c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcd0d0);
}
}   // namespace f4m_142a858c0

// @f4 0x142a858f0
namespace f4m_142a858f0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a858f0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a858f0

// @f4 0x142a85900
namespace f4m_142a85900 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a85900()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a85900

// @f4 0x142a85950
namespace f4m_142a85950 {
void FUN_142936bcc(void (*)());
void FUN_142bcd130();

void FUN_142a85950()
{
    FUN_142936bcc(FUN_142bcd130);
}
}   // namespace f4m_142a85950

// @f4 0x142a85960
namespace f4m_142a85960 {
void FUN_142936bcc(void (*)());
void FUN_142bcd140();

void FUN_142a85960()
{
    FUN_142936bcc(FUN_142bcd140);
}
}   // namespace f4m_142a85960

// @f4 0x142a85970
namespace f4m_142a85970 {
void FUN_142936bcc(void (*)());
void FUN_142bcd150();

void FUN_142a85970()
{
    FUN_142936bcc(FUN_142bcd150);
}
}   // namespace f4m_142a85970

// @f4 0x142a85980
namespace f4m_142a85980 {
extern unsigned char DAT_145a67880[];
void FUN_141b10910(void*);

void FUN_142a85980()
{
    FUN_141b10910(DAT_145a67880);
}
}   // namespace f4m_142a85980

// @f4 0x142a85990
namespace f4m_142a85990 {
extern unsigned char DAT_145a67850[];
extern unsigned char DAT_145a67860[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bcd160();

void FUN_142a85990()
{
    FUN_141b10fd0(DAT_145a67850);
    FUN_141b10d00(DAT_145a67860);
    FUN_142936bcc(FUN_142bcd160);
}
}   // namespace f4m_142a85990

// @f4 0x142a859c0
namespace f4m_142a859c0 {
void FUN_142936bcc(void (*)());
void FUN_142bcd1c0();

void FUN_142a859c0()
{
    FUN_142936bcc(FUN_142bcd1c0);
}
}   // namespace f4m_142a859c0

// @f4 0x142a859d0
namespace f4m_142a859d0 {
void FUN_142936bcc(void (*)());
void FUN_142bcd210();

void FUN_142a859d0()
{
    FUN_142936bcc(FUN_142bcd210);
}
}   // namespace f4m_142a859d0

// @f4 0x142a859e0
namespace f4m_142a859e0 {
struct GlobalObject;
extern GlobalObject DAT_145a67710;
void FUN_14256e890(GlobalObject* object);
void FUN_142bcd260();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a859e0()
{
    FUN_14256e890(&DAT_145a67710);
    return FUN_142936bcc(FUN_142bcd260);
}
}   // namespace f4m_142a859e0

// @f4 0x142a85a00
namespace f4m_142a85a00 {
extern unsigned char DAT_145a675f0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a85a00()
{
	FUN_1414a5bf0(DAT_145a675f0, 0);
}
}   // namespace f4m_142a85a00

// @f4 0x142a85a10
namespace f4m_142a85a10 {
void FUN_142936bcc(void (*)());
void FUN_142bcd270();

void FUN_142a85a10()
{
    FUN_142936bcc(FUN_142bcd270);
}
}   // namespace f4m_142a85a10

// @f4 0x142a85a20
namespace f4m_142a85a20 {
extern unsigned char DAT_145a67888[];
void FUN_141b10910(void*);

void FUN_142a85a20()
{
    FUN_141b10910(DAT_145a67888);
}
}   // namespace f4m_142a85a20

// @f4 0x142a85a30
namespace f4m_142a85a30 {
void FUN_142936bcc(void (*)());
void FUN_142bcd2c0();

void FUN_142a85a30()
{
    FUN_142936bcc(FUN_142bcd2c0);
}
}   // namespace f4m_142a85a30

// @f4 0x142a85a40
namespace f4m_142a85a40 {
void FUN_142936bcc(void (*)());
void FUN_142bcd310();

void FUN_142a85a40()
{
    FUN_142936bcc(FUN_142bcd310);
}
}   // namespace f4m_142a85a40

// @f4 0x142a85a50
namespace f4m_142a85a50 {
extern unsigned char DAT_145a67890[];
extern unsigned char DAT_145a678a0[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bcd360();

void FUN_142a85a50()
{
    FUN_141b10fd0(DAT_145a67890);
    FUN_141b10d00(DAT_145a678a0);
    FUN_142936bcc(FUN_142bcd360);
}
}   // namespace f4m_142a85a50

// @f4 0x142a85a80
namespace f4m_142a85a80 {
extern unsigned char DAT_145a67868[];
extern unsigned char DAT_145a67878[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bcd3c0();

void FUN_142a85a80()
{
    FUN_141b10fd0(DAT_145a67868);
    FUN_141b10d00(DAT_145a67878);
    FUN_142936bcc(FUN_142bcd3c0);
}
}   // namespace f4m_142a85a80

// @f4 0x142a85ab0
namespace f4m_142a85ab0 {
extern unsigned char DAT_145a67838[];
extern unsigned char DAT_145a67848[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bcd420();

void FUN_142a85ab0()
{
    FUN_141b10fd0(DAT_145a67838);
    FUN_141b10d00(DAT_145a67848);
    FUN_142936bcc(FUN_142bcd420);
}
}   // namespace f4m_142a85ab0

// @f4 0x142a85ae0
namespace f4m_142a85ae0 {
extern unsigned char DAT_145a676b8[];
extern unsigned char DAT_145a676c8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bcd480();

void FUN_142a85ae0()
{
    FUN_141b10fd0(DAT_145a676b8);
    FUN_141b10d00(DAT_145a676c8);
    FUN_142936bcc(FUN_142bcd480);
}
}   // namespace f4m_142a85ae0

// @f4 0x142a85b10
namespace f4m_142a85b10 {
extern unsigned char DAT_145a676a0[];
extern unsigned char DAT_145a676b0[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bcd4e0();

void FUN_142a85b10()
{
    FUN_141b10fd0(DAT_145a676a0);
    FUN_141b10d00(DAT_145a676b0);
    FUN_142936bcc(FUN_142bcd4e0);
}
}   // namespace f4m_142a85b10

// @f4 0x142a85c20
namespace f4m_142a85c20 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_140b5d190();

uint64_t FUN_142a85c20()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "CreationClubMenu", (void*)&FUN_140b5d190, 0);
}
}   // namespace f4m_142a85c20

// @f4 0x142a85fc0
namespace f4m_142a85fc0 {
void FUN_142936bcc(void (*)());
void FUN_142bcd810();

void FUN_142a85fc0()
{
    FUN_142936bcc(FUN_142bcd810);
}
}   // namespace f4m_142a85fc0

// @f4 0x142a85fd0
namespace f4m_142a85fd0 {
void FUN_142936bcc(void (*)());
void FUN_142bcd870();

void FUN_142a85fd0()
{
    FUN_142936bcc(FUN_142bcd870);
}
}   // namespace f4m_142a85fd0

// @f4 0x142a85fe0
namespace f4m_142a85fe0 {
void FUN_142936bcc(void (*)());
void FUN_142bcd8d0();

void FUN_142a85fe0()
{
    FUN_142936bcc(FUN_142bcd8d0);
}
}   // namespace f4m_142a85fe0

// @f4 0x142a85ff0
namespace f4m_142a85ff0 {
void FUN_142936bcc(void (*)());
void FUN_142bcd930();

void FUN_142a85ff0()
{
    FUN_142936bcc(FUN_142bcd930);
}
}   // namespace f4m_142a85ff0
