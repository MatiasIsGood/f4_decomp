// src/f4staging/f4blk_142b40000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <new>

// @f4 0x142b4a580
namespace f4m_142b4a580 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1438c4e98;   // INISetting "iFadeNodeMinNearDistance:LOD"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c08590();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iFadeNodeMinNearDistance:LOD": registers it with the INISettingCollection.
// src: STRING "iFadeNodeMinNearDistance:LOD" (the key of the setting at DAT_1438c4e98)
void InitINISetting_iFadeNodeMinNearDistance_LOD()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438c4e98);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c08590);
}
}   // namespace f4m_142b4a580

// @f4 0x142b4a5e0
namespace f4m_142b4a5e0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146721a10;
extern TypeInfo DAT_145c08ec0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSFadeNode type by name.  src: STRING "BSFadeNode"
void FUN_142b4a5e0()
{
    FUN_141ba6400(&DAT_146721a10, "BSFadeNode", &DAT_145c08ec0);
}
}   // namespace f4m_142b4a5e0

// @f4 0x142b4a600
namespace f4m_142b4a600 {
void FUN_142936bcc(void (*)());
void FUN_142c085d0();

void FUN_142b4a600()
{
    FUN_142936bcc(FUN_142c085d0);
}
}   // namespace f4m_142b4a600

// @f4 0x142b4a610
namespace f4m_142b4a610 {
void FUN_142936bcc(void (*)());
void FUN_142c085f0();

void FUN_142b4a610()
{
    FUN_142936bcc(FUN_142c085f0);
}
}   // namespace f4m_142b4a610

// @f4 0x142b4a620
namespace f4m_142b4a620 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1438c4fb8;   // INISetting "bMeshLODRenderAllLevels:LOD"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c08610();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bMeshLODRenderAllLevels:LOD": registers it with the INISettingCollection.
// src: STRING "bMeshLODRenderAllLevels:LOD" (the key of the setting at DAT_1438c4fb8)
void InitINISetting_bMeshLODRenderAllLevels_LOD()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438c4fb8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c08610);
}
}   // namespace f4m_142b4a620

// @f4 0x142b4a760
namespace f4m_142b4a760 {
extern float DAT_142c49180;
extern float DAT_142c48d60;
extern float DAT_146721a30;

// Stores 1 / ln of the constant at 0x142c49180.
void FUN_142b4a760()
{
    DAT_146721a30 = DAT_142c48d60 / logf(DAT_142c49180);
}
}   // namespace f4m_142b4a760

// @f4 0x142b4ab80
namespace f4m_142b4ab80 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146721a38;
extern TypeInfo DAT_145c08ec0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLeafAnimNode type by name.  src: STRING "BSLeafAnimNode"
void FUN_142b4ab80()
{
    FUN_141ba6400(&DAT_146721a38, "BSLeafAnimNode", &DAT_145c08ec0);
}
}   // namespace f4m_142b4ab80

// @f4 0x142b4ad60
namespace f4m_142b4ad60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146721a48;
extern TypeInfo DAT_145c08ec0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTreeNode type by name.  src: STRING "BSTreeNode"
void FUN_142b4ad60()
{
    FUN_141ba6400(&DAT_146721a48, "BSTreeNode", &DAT_145c08ec0);
}
}   // namespace f4m_142b4ad60

// @f4 0x142b4ad80
namespace f4m_142b4ad80 {
struct NiColor {
    float r, g, b;
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
};
__declspec(align(16)) extern NiColor DAT_146722030[6];
void FUN_142b4ad80() {
    for (int i = 0; i < 6; ++i) {
        new (&DAT_146722030[i]) NiColor();
    }
}
}   // namespace f4m_142b4ad80

// @f4 0x142b4adb0
namespace f4m_142b4adb0 {
extern unsigned char DAT_146721b58[];
extern unsigned char DAT_146721b68[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142c08a10();

void FUN_142b4adb0()
{
    FUN_141b10fd0(DAT_146721b58);
    FUN_141b10d00(DAT_146721b68);
    FUN_142936bcc(FUN_142c08a10);
}
}   // namespace f4m_142b4adb0

// @f4 0x142b4ade0
namespace f4m_142b4ade0 {
void FUN_142936bcc(void (*)());
void FUN_142c08a70();

void FUN_142b4ade0()
{
    FUN_142936bcc(FUN_142c08a70);
}
}   // namespace f4m_142b4ade0

// @f4 0x142b4adf0
namespace f4m_142b4adf0 {
extern unsigned char DAT_146721b39[];
void FUN_1427d7350(void*);

void FUN_142b4adf0()
{
    FUN_1427d7350(DAT_146721b39);
}
}   // namespace f4m_142b4adf0

// @f4 0x142b4ae00
namespace f4m_142b4ae00 {
extern unsigned char DAT_146721b40[];
extern unsigned char DAT_146721b50[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142c08a80();

void FUN_142b4ae00()
{
    FUN_141b10fd0(DAT_146721b40);
    FUN_141b10d00(DAT_146721b50);
    FUN_142936bcc(FUN_142c08a80);
}
}   // namespace f4m_142b4ae00

// @f4 0x142b4ae30
namespace f4m_142b4ae30 {
struct NiColor {
    float r, g, b;
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
};
__declspec(align(16)) extern NiColor DAT_146722080[6];
void FUN_142b4ae30() {
    for (int i = 0; i < 6; ++i) {
        new (&DAT_146722080[i]) NiColor();
    }
}
}   // namespace f4m_142b4ae30

// @f4 0x142b4ae60
namespace f4m_142b4ae60 {
void FUN_142936bcc(void (*)());
void FUN_142c08b00();

void FUN_142b4ae60()
{
    FUN_142936bcc(FUN_142c08b00);
}
}   // namespace f4m_142b4ae60

// @f4 0x142b4ae70
namespace f4m_142b4ae70 {
void FUN_142936bcc(void (*)());
void FUN_142c08b10();

void FUN_142b4ae70()
{
    FUN_142936bcc(FUN_142c08b10);
}
}   // namespace f4m_142b4ae70

// @f4 0x142b4ae80
namespace f4m_142b4ae80 {
struct GlobalObject;
extern GlobalObject DAT_146721b70;
void FUN_1427d5ef0(GlobalObject* object);
void FUN_142c08b20();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142b4ae80()
{
    FUN_1427d5ef0(&DAT_146721b70);
    return FUN_142936bcc(FUN_142c08b20);
}
}   // namespace f4m_142b4ae80

// @f4 0x142b4aea0
namespace f4m_142b4aea0 {
extern int DAT_143848cb0;
extern int DAT_143848cb4;
extern int DAT_143848cb8;
extern int DAT_143848cbc;
extern int DAT_146722020;
extern int DAT_146722024;
extern int DAT_146722028;
extern int DAT_14672202c;

int FUN_142b4aea0()
{
    DAT_146722020 = DAT_143848cb0;
    DAT_146722024 = DAT_143848cb4;
    DAT_146722028 = DAT_143848cb8;
    DAT_14672202c = DAT_143848cbc;
    return DAT_143848cbc;
}
}   // namespace f4m_142b4aea0

// @f4 0x142b4aee0
namespace f4m_142b4aee0 {
extern int DAT_145c0a048;
extern int DAT_145c0a04c;
extern int DAT_145c0a050;
extern int DAT_146722010;
extern int DAT_146722014;
extern int DAT_146722018;

int FUN_142b4aee0()
{
    DAT_146722010 = DAT_145c0a048;
    DAT_146722014 = DAT_145c0a04c;
    DAT_146722018 = DAT_145c0a050;
    return DAT_145c0a050;
}
}   // namespace f4m_142b4aee0

// @f4 0x142b4af10
namespace f4m_142b4af10 {
struct Block_142b4af10
{
    uint64_t words[13];
};

extern Block_142b4af10 DAT_146721f60;

void FUN_142c08b70();
int FUN_142936bcc(void (*function)());

// Clears DAT_146721f60 and schedules FUN_142c08b70 for exit.
void FUN_142b4af10()
{
    for (int i = 0; i < 13; ++i)
        DAT_146721f60.words[i] = 0;
    FUN_142936bcc(FUN_142c08b70);
}
}   // namespace f4m_142b4af10

// @f4 0x142b4af40
namespace f4m_142b4af40 {
void FUN_142936bcc(void (*)());
void FUN_142c08bc0();

void FUN_142b4af40()
{
    FUN_142936bcc(FUN_142c08bc0);
}
}   // namespace f4m_142b4af40
