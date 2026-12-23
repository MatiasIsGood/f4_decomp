// src/f4staging/f4blk_142b10000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142b15000
namespace f4m_142b15000 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142b15000()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142b15000

// @f4 0x142b15050
namespace f4m_142b15050 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b15050()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b15050

// @f4 0x142b15090
namespace f4m_142b15090 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1420ee680();
};

extern void (Handler::*DAT_146577cd8)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b15090()
{
    DAT_146577cd8 = &Handler::FUN_1420ee680;
}
}   // namespace f4m_142b15090

// @f4 0x142b150c0
namespace f4m_142b150c0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1420ee610();
};

extern void (Handler::*DAT_146577ce8)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b150c0()
{
    DAT_146577ce8 = &Handler::DAT_1420ee610;
}
}   // namespace f4m_142b150c0

// @f4 0x142b150f0
namespace f4m_142b150f0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1420f0040();
};

extern void (Handler::*DAT_146577cf8)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b150f0()
{
    DAT_146577cf8 = &Handler::FUN_1420f0040;
}
}   // namespace f4m_142b150f0

// @f4 0x142b15120
namespace f4m_142b15120 {
extern const char* DAT_143866658;
extern const void* DAT_143866620;
extern const void* DAT_143866630;

extern "C" void FUN_142175930();
extern "C" void FUN_142178420();

struct ObjectThunkInfo
{
    typedef void (*TThunkFunc)(const ObjectThunkInfo&, void*&, const void*&, void*&, unsigned int, const void*);
    TThunkFunc Method;
    const void* const* ArgType;
    const char* Name;
    const char* NamespaceName;
    uint64_t Flags;
    const void* DefArgValue;
};

extern ObjectThunkInfo DAT_143866690[3];

// src: PC_PDB_2019 0x142b15120
void FUN_142b15120()
{
    DAT_143866690[0].NamespaceName = DAT_143866658;
    memset(&DAT_143866690[0].DefArgValue, 0, sizeof(DAT_143866690[0].DefArgValue));

    DAT_143866690[1].Method = reinterpret_cast<ObjectThunkInfo::TThunkFunc>(&FUN_142175930);
    DAT_143866690[1].ArgType = &DAT_143866620;
    DAT_143866690[1].Name = "hasOwnProperty";
    DAT_143866690[1].NamespaceName = DAT_143866658;
    DAT_143866690[1].Flags = 0x240;
    memset(&DAT_143866690[1].DefArgValue, 0, sizeof(DAT_143866690[1].DefArgValue));

    DAT_143866690[2].Method = reinterpret_cast<ObjectThunkInfo::TThunkFunc>(&FUN_142178420);
    DAT_143866690[2].ArgType = &DAT_143866630;
    DAT_143866690[2].Name = "propertyIsEnumerable";
    DAT_143866690[2].NamespaceName = DAT_143866658;
    DAT_143866690[2].Flags = 0x240;
    memset(&DAT_143866690[2].DefArgValue, 0, sizeof(DAT_143866690[2].DefArgValue));
}
}   // namespace f4m_142b15120

// @f4 0x142b151d0
namespace f4m_142b151d0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142b151d0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142b151d0

// @f4 0x142b15220
namespace f4m_142b15220 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142b15220()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142b15220

// @f4 0x142b15270
namespace f4m_142b15270 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142b15270()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142b15270

// @f4 0x142b152c0
namespace f4m_142b152c0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b152c0()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b152c0

// @f4 0x142b153f0
namespace f4m_142b153f0 {
void FUN_142c01180();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b153f0()
{
    FUN_142936bcc(FUN_142c01180);
}
}   // namespace f4m_142b153f0

// @f4 0x142b15400
namespace f4m_142b15400 {
void FUN_142c011d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b15400()
{
    FUN_142936bcc(FUN_142c011d0);
}
}   // namespace f4m_142b15400

// @f4 0x142b15410
namespace f4m_142b15410 {
class BSFixedString;

extern BSFixedString DAT_146577ed8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c011f0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b15410()
{
    FUN_141b41d40(&DAT_146577ed8, "onCodeObjDestruction");
    FUN_142936bcc(FUN_142c011f0);
}
}   // namespace f4m_142b15410

// @f4 0x142b15440
namespace f4m_142b15440 {
class BSFixedString;

extern BSFixedString DAT_146577ec8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c01200();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b15440()
{
    FUN_141b41d40(&DAT_146577ec8, "BGSCodeObj");
    FUN_142936bcc(FUN_142c01200);
}
}   // namespace f4m_142b15440

// @f4 0x142b15470
namespace f4m_142b15470 {
class BSFixedString;

extern BSFixedString DAT_146577ed0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c01210();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b15470()
{
    FUN_141b41d40(&DAT_146577ed0, "onCodeObjCreate");
    FUN_142936bcc(FUN_142c01210);
}
}   // namespace f4m_142b15470

// @f4 0x142b15b50
namespace f4m_142b15b50 {
void FUN_142c01560();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b15b50()
{
    FUN_142936bcc(FUN_142c01560);
}
}   // namespace f4m_142b15b50

// @f4 0x142b15b60
namespace f4m_142b15b60 {
extern unsigned char DAT_146577f68[];
void FUN_141b6f0e0(void*, const char*);

void FUN_142b15b60()
{
    FUN_141b6f0e0(DAT_146577f68, ".gfx");
}
}   // namespace f4m_142b15b60

// @f4 0x142b15b80
namespace f4m_142b15b80 {
struct FixedString;
extern FixedString DAT_146577f58;

FixedString* FUN_141b6f0e0(FixedString* string, const char* text);

void FUN_142b15b80()
{
    FUN_141b6f0e0(&DAT_146577f58, ".swf");
}
}   // namespace f4m_142b15b80

// @f4 0x142b15ba0
namespace f4m_142b15ba0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142b15ba0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142b15ba0

// @f4 0x142b15bf0
namespace f4m_142b15bf0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146578a18;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the DebugTextExtraData type by name.  src: STRING "DebugTextExtraData"
void FUN_142b15bf0()
{
    FUN_141ba6400(&DAT_146578a18, "DebugTextExtraData", &DAT_145c08e90);
}
}   // namespace f4m_142b15bf0

// @f4 0x142b15d20
namespace f4m_142b15d20 {
extern unsigned char DAT_146578a30[];
void FUN_14211c350(void*);
void FUN_142936bcc(void (*)());
void FUN_142c01600();

void FUN_142b15d20()
{
    void* cur = DAT_146578a30;
    int cur2 = 0xc7;
    do
    {
        FUN_14211c350(cur);
        cur = (uint8_t*)cur + 0x48;
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    FUN_142936bcc(FUN_142c01600);
}
}   // namespace f4m_142b15d20

// @f4 0x142b15dc0
namespace f4m_142b15dc0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b15dc0()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b15dc0

// @f4 0x142b15e00
namespace f4m_142b15e00 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b15e00()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b15e00

// @f4 0x142b15e90
namespace f4m_142b15e90 {
extern float DAT_14657d3f4;
extern float DAT_14657d3bc;

// Derives one global setting from another at startup.
void FUN_142b15e90()
{
    DAT_14657d3bc = DAT_14657d3f4 * 10.0f;
}
}   // namespace f4m_142b15e90

// @f4 0x142b15eb0
namespace f4m_142b15eb0 {
extern float DAT_14657d3f4;
extern float DAT_14657d3a4;

// Derives one global setting from another at startup.
void FUN_142b15eb0()
{
    DAT_14657d3a4 = DAT_14657d3f4 * 120.0f;
}
}   // namespace f4m_142b15eb0

// @f4 0x142b15ed0
namespace f4m_142b15ed0 {
extern float DAT_14657d3f4;
extern float DAT_14657d3d0;

// Derives one global setting from another at startup.
void FUN_142b15ed0()
{
    DAT_14657d3d0 = DAT_14657d3f4 * 135.0f;
}
}   // namespace f4m_142b15ed0

// @f4 0x142b15ef0
namespace f4m_142b15ef0 {
extern float DAT_14657d3f4;
extern float DAT_14657d3d4;

// Derives one global setting from another at startup.
void FUN_142b15ef0()
{
    DAT_14657d3d4 = DAT_14657d3f4 * 150.0f;
}
}   // namespace f4m_142b15ef0

// @f4 0x142b15f10
namespace f4m_142b15f10 {
extern float DAT_14657d3f4;
extern float DAT_14657d3b0;

// Derives one global setting from another at startup.
void FUN_142b15f10()
{
    DAT_14657d3b0 = DAT_14657d3f4 * 15.0f;
}
}   // namespace f4m_142b15f10

// @f4 0x142b15f30
namespace f4m_142b15f30 {
extern float DAT_14657d3f4;
extern float DAT_14657d3b4;

// Derives one global setting from another at startup.
void FUN_142b15f30()
{
    DAT_14657d3b4 = DAT_14657d3f4 * 180.0f;
}
}   // namespace f4m_142b15f30

// @f4 0x142b15f50
namespace f4m_142b15f50 {
extern float DAT_143868028;
extern float DAT_14657d3f4;

void FUN_142b15f50()
{
    DAT_14657d3f4 = DAT_143868028;
}
}   // namespace f4m_142b15f50

// @f4 0x142b15f70
namespace f4m_142b15f70 {
extern float DAT_14657d3f4;
extern float DAT_14657d3b8;

// Derives one global setting from another at startup.
void FUN_142b15f70()
{
    DAT_14657d3b8 = DAT_14657d3f4 * 270.0f;
}
}   // namespace f4m_142b15f70

// @f4 0x142b15f90
namespace f4m_142b15f90 {
extern float DAT_14657d3f4;
extern float DAT_14657d39c;

// Derives one global setting from another at startup.
void FUN_142b15f90()
{
    DAT_14657d39c = DAT_14657d3f4 * 30.0f;
}
}   // namespace f4m_142b15f90

// @f4 0x142b15fb0
namespace f4m_142b15fb0 {
extern float DAT_14657d3f4;
extern float DAT_14657d3c8;

// Derives one global setting from another at startup.
void FUN_142b15fb0()
{
    DAT_14657d3c8 = DAT_14657d3f4 * 360.0f;
}
}   // namespace f4m_142b15fb0

// @f4 0x142b15fd0
namespace f4m_142b15fd0 {
extern float DAT_14657d3f4;
extern float DAT_14657d3a8;

// Derives one global setting from another at startup.
void FUN_142b15fd0()
{
    DAT_14657d3a8 = DAT_14657d3f4 * 45.0f;
}
}   // namespace f4m_142b15fd0

// @f4 0x142b15ff0
namespace f4m_142b15ff0 {
extern float DAT_14657d3f4;
extern float DAT_14657d3a0;

// Derives one global setting from another at startup.
void FUN_142b15ff0()
{
    DAT_14657d3a0 = DAT_14657d3f4 * 5.0f;
}
}   // namespace f4m_142b15ff0
