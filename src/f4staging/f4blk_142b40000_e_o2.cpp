// src/f4staging/f4blk_142b40000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b4e1a0
namespace f4m_142b4e1a0 {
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
extern Setting DAT_1438ca040;   // INISetting "iRenderPassCacheSize:Display"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c0adb0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iRenderPassCacheSize:Display": registers it with the INISettingCollection.
// src: STRING "iRenderPassCacheSize:Display" (the key of the setting at DAT_1438ca040)
void InitINISetting_iRenderPassCacheSize_Display()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438ca040);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c0adb0);
}
}   // namespace f4m_142b4e1a0

// @f4 0x142b4e210
namespace f4m_142b4e210 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146732c90;
extern TypeInfo DAT_145c0a2c0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSFadeNodeCuller type by name.  src: STRING "BSFadeNodeCuller"
void FUN_142b4e210()
{
    FUN_141ba6400(&DAT_146732c90, "BSFadeNodeCuller", &DAT_145c0a2c0);
}
}   // namespace f4m_142b4e210

// @f4 0x142b4e230
namespace f4m_142b4e230 {
void FUN_142936bcc(void (*)());
void FUN_142c0ae00();

void FUN_142b4e230()
{
    FUN_142936bcc(FUN_142c0ae00);
}
}   // namespace f4m_142b4e230

// @f4 0x142b4e240
namespace f4m_142b4e240 {
void FUN_142936bcc(void (*)());
void FUN_142c0ae10();

void FUN_142b4e240()
{
    FUN_142936bcc(FUN_142c0ae10);
}
}   // namespace f4m_142b4e240

// @f4 0x142b4e330
namespace f4m_142b4e330 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146732cb8;
extern TypeInfo DAT_146721890;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDistantTreeShaderProperty type by name.  src: STRING "BSDistantTreeShaderProperty"
void FUN_142b4e330()
{
    FUN_141ba6400(&DAT_146732cb8, "BSDistantTreeShaderProperty", &DAT_146721890);
}
}   // namespace f4m_142b4e330

// @f4 0x142b4e350
namespace f4m_142b4e350 {
// src: reasoned name (thin registration thunk: forwards the address of a
// callback object/function to a registrar)
void FUN_142936bcc(void (*callback)());
void FUN_142c0aea0();

void FUN_142b4e350()
{
    FUN_142936bcc(FUN_142c0aea0);
}
}   // namespace f4m_142b4e350

// @f4 0x142b4e360
namespace f4m_142b4e360 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146732ce0;
extern TypeInfo DAT_145c0a0c8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSCubeMapCamera type by name.  src: STRING "BSCubeMapCamera"
void FUN_142b4e360()
{
    FUN_141ba6400(&DAT_146732ce0, "BSCubeMapCamera", &DAT_145c0a0c8);
}
}   // namespace f4m_142b4e360

// @f4 0x142b4e380
namespace f4m_142b4e380 {
// src: reasoned name (thin registration thunk: forwards the address of a
// callback object/function to a registrar)
void FUN_142936bcc(void (*callback)());
void FUN_142c0aeb0();

void FUN_142b4e380()
{
    FUN_142936bcc(FUN_142c0aeb0);
}
}   // namespace f4m_142b4e380

// @f4 0x142b4e400
namespace f4m_142b4e400 {
extern int DAT_143848cb0;
extern int DAT_143848cb4;
extern int DAT_143848cb8;
extern int DAT_143848cbc;
extern int DAT_146732dc0;
extern int DAT_146732dc4;
extern int DAT_146732dc8;
extern int DAT_146732dcc;

int FUN_142b4e400()
{
    DAT_146732dc0 = DAT_143848cb0;
    DAT_146732dc4 = DAT_143848cb4;
    DAT_146732dc8 = DAT_143848cb8;
    DAT_146732dcc = DAT_143848cbc;
    return DAT_143848cbc;
}
}   // namespace f4m_142b4e400

// @f4 0x142b4e440
namespace f4m_142b4e440 {
extern int DAT_143848cb0;
extern int DAT_143848cb4;
extern int DAT_143848cb8;
extern int DAT_143848cbc;
extern int DAT_146732dd0;
extern int DAT_146732dd4;
extern int DAT_146732dd8;
extern int DAT_146732ddc;

int FUN_142b4e440()
{
    DAT_146732dd0 = DAT_143848cb0;
    DAT_146732dd4 = DAT_143848cb4;
    DAT_146732dd8 = DAT_143848cb8;
    DAT_146732ddc = DAT_143848cbc;
    return DAT_143848cbc;
}
}   // namespace f4m_142b4e440

// @f4 0x142b4e480
namespace f4m_142b4e480 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_146732d90[];
extern unsigned char DAT_146732da0[];
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, int, int);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142c0af00();

void FUN_142b4e480()
{
    FUN_141b10fd0(DAT_146732d90);
    FUN_141b10d00(DAT_146732da0);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = DAT_146732d90;
        FUN_141b10d50(DAT_146732da0, &tmp, 8 + 0x18, 8);
    }
    FUN_142936bcc(FUN_142c0af00);
}
}   // namespace f4m_142b4e480

// @f4 0x142b4e4e0
namespace f4m_142b4e4e0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_146732da8[];
extern unsigned char DAT_146732db8[];
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, int, int);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142c0af60();

void FUN_142b4e4e0()
{
    FUN_141b10fd0(DAT_146732da8);
    FUN_141b10d00(DAT_146732db8);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = DAT_146732da8;
        FUN_141b10d50(DAT_146732db8, &tmp, 8 + 0x18, 8);
    }
    FUN_142936bcc(FUN_142c0af60);
}
}   // namespace f4m_142b4e4e0

// @f4 0x142b4ee80
namespace f4m_142b4ee80 {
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
extern Setting DAT_1438ca500;   // INIPrefSetting "uPipboyTargetWidth:Display"
void FUN_14010a0a0();   // creates the INIPrefSettingCollection singleton on first use
void FUN_142c0b530();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "uPipboyTargetWidth:Display": registers it with the INIPrefSettingCollection.
// src: STRING "uPipboyTargetWidth:Display" (the key of the setting at DAT_1438ca500)
void InitINIPrefSetting_uPipboyTargetWidth_Display()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Add(&DAT_1438ca500);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c0b530);
}
}   // namespace f4m_142b4ee80

// @f4 0x142b4eee0
namespace f4m_142b4eee0 {
struct BlurSample
{
    float offsetX, offsetY;
    float weight;
    float reserved;
};

extern float DAT_1438ca560[7];
extern BlurSample DAT_1438ca590[7][15];

void FUN_142b4eee0()
{
    const float scale1 = 1.0f / DAT_1438ca560[0];
    DAT_1438ca590[0][0].weight = 0.0f * scale1;
    DAT_1438ca590[0][1].weight = 0.0f * scale1;
    DAT_1438ca590[0][2].weight = 0.0f * scale1;
    DAT_1438ca590[0][3].weight = 0.0f * scale1;
    DAT_1438ca590[0][4].weight = 0.0f * scale1;
    DAT_1438ca590[0][5].weight = 0.0f * scale1;
    DAT_1438ca590[0][6].weight = 0.135335f * scale1;
    DAT_1438ca590[0][7].weight = scale1;
    DAT_1438ca590[0][8].weight = 0.135335f * scale1;
    DAT_1438ca590[0][9].weight = 0.0f * scale1;
    DAT_1438ca590[0][10].weight = 0.0f * scale1;
    DAT_1438ca590[0][11].weight = 0.0f * scale1;
    DAT_1438ca590[0][12].weight = 0.0f * scale1;
    DAT_1438ca590[0][13].weight = 0.0f * scale1;
    DAT_1438ca590[0][14].weight = 0.0f * scale1;

    const float scale2 = 1.0f / DAT_1438ca560[1];
    DAT_1438ca590[1][0].weight = 0.0f * scale2;
    DAT_1438ca590[1][1].weight = 0.0f * scale2;
    DAT_1438ca590[1][2].weight = 0.0f * scale2;
    DAT_1438ca590[1][3].weight = 0.0f * scale2;
    DAT_1438ca590[1][4].weight = 0.0f * scale2;
    DAT_1438ca590[1][5].weight = 0.135335f * scale2;
    DAT_1438ca590[1][6].weight = 0.606531f * scale2;
    DAT_1438ca590[1][7].weight = scale2;
    DAT_1438ca590[1][8].weight = 0.606531f * scale2;
    DAT_1438ca590[1][9].weight = 0.135335f * scale2;
    DAT_1438ca590[1][10].weight = 0.0f * scale2;
    DAT_1438ca590[1][11].weight = 0.0f * scale2;
    DAT_1438ca590[1][12].weight = 0.0f * scale2;
    DAT_1438ca590[1][13].weight = 0.0f * scale2;
    DAT_1438ca590[1][14].weight = 0.0f * scale2;

    const float scale3 = 1.0f / DAT_1438ca560[2];
    DAT_1438ca590[2][0].weight = 0.0f * scale3;
    DAT_1438ca590[2][1].weight = 0.0f * scale3;
    DAT_1438ca590[2][2].weight = 0.0f * scale3;
    DAT_1438ca590[2][3].weight = 0.0f * scale3;
    DAT_1438ca590[2][4].weight = 0.135335f * scale3;
    DAT_1438ca590[2][5].weight = 0.411112f * scale3;
    DAT_1438ca590[2][6].weight = 0.800737f * scale3;
    DAT_1438ca590[2][7].weight = scale3;
    DAT_1438ca590[2][8].weight = 0.800737f * scale3;
    DAT_1438ca590[2][9].weight = 0.411112f * scale3;
    DAT_1438ca590[2][10].weight = 0.135335f * scale3;
    DAT_1438ca590[2][11].weight = 0.0f * scale3;
    DAT_1438ca590[2][12].weight = 0.0f * scale3;
    DAT_1438ca590[2][13].weight = 0.0f * scale3;
    DAT_1438ca590[2][14].weight = 0.0f * scale3;

    const float scale4 = 1.0f / DAT_1438ca560[3];
    DAT_1438ca590[3][0].weight = 0.0f * scale4;
    DAT_1438ca590[3][1].weight = 0.0f * scale4;
    DAT_1438ca590[3][2].weight = 0.0f * scale4;
    DAT_1438ca590[3][3].weight = 0.135335f * scale4;
    DAT_1438ca590[3][4].weight = 0.324652f * scale4;
    DAT_1438ca590[3][5].weight = 0.606531f * scale4;
    DAT_1438ca590[3][6].weight = 0.882497f * scale4;
    DAT_1438ca590[3][7].weight = scale4;
    DAT_1438ca590[3][8].weight = 0.882497f * scale4;
    DAT_1438ca590[3][9].weight = 0.606531f * scale4;
    DAT_1438ca590[3][10].weight = 0.324652f * scale4;
    DAT_1438ca590[3][11].weight = 0.135335f * scale4;
    DAT_1438ca590[3][12].weight = 0.0f * scale4;
    DAT_1438ca590[3][13].weight = 0.0f * scale4;
    DAT_1438ca590[3][14].weight = 0.0f * scale4;

    const float scale5 = 1.0f / DAT_1438ca560[4];
    DAT_1438ca590[4][0].weight = 0.0f * scale5;
    DAT_1438ca590[4][1].weight = 0.0f * scale5;
    DAT_1438ca590[4][2].weight = 0.135335f * scale5;
    DAT_1438ca590[4][3].weight = 0.278037f * scale5;
    DAT_1438ca590[4][4].weight = 0.486752f * scale5;
    DAT_1438ca590[4][5].weight = 0.726149f * scale5;
    DAT_1438ca590[4][6].weight = 0.923116f * scale5;
    DAT_1438ca590[4][7].weight = scale5;
    DAT_1438ca590[4][8].weight = 0.923116f * scale5;
    DAT_1438ca590[4][9].weight = 0.726149f * scale5;
    DAT_1438ca590[4][10].weight = 0.486752f * scale5;
    DAT_1438ca590[4][11].weight = 0.278037f * scale5;
    DAT_1438ca590[4][12].weight = 0.135335f * scale5;
    DAT_1438ca590[4][13].weight = 0.0f * scale5;
    DAT_1438ca590[4][14].weight = 0.0f * scale5;

    const float scale6 = 1.0f / DAT_1438ca560[5];
    DAT_1438ca590[5][0].weight = 0.0f * scale6;
    DAT_1438ca590[5][1].weight = 0.135335f * scale6;
    DAT_1438ca590[5][2].weight = 0.249352f * scale6;
    DAT_1438ca590[5][3].weight = 0.411112f * scale6;
    DAT_1438ca590[5][4].weight = 0.606531f * scale6;
    DAT_1438ca590[5][5].weight = 0.800737f * scale6;
    DAT_1438ca590[5][6].weight = 0.945959f * scale6;
    DAT_1438ca590[5][7].weight = scale6;
    DAT_1438ca590[5][8].weight = 0.945959f * scale6;
    DAT_1438ca590[5][9].weight = 0.800737f * scale6;
    DAT_1438ca590[5][10].weight = 0.606531f * scale6;
    DAT_1438ca590[5][11].weight = 0.411112f * scale6;
    DAT_1438ca590[5][12].weight = 0.249352f * scale6;
    DAT_1438ca590[5][13].weight = 0.135335f * scale6;
    DAT_1438ca590[5][14].weight = 0.0f * scale6;

    const float scale7 = 1.0f / DAT_1438ca560[6];
    DAT_1438ca590[6][0].weight = 0.135335f * scale7;
    DAT_1438ca590[6][1].weight = 0.230066f * scale7;
    DAT_1438ca590[6][2].weight = 0.360448f * scale7;
    DAT_1438ca590[6][3].weight = 0.52045f * scale7;
    DAT_1438ca590[6][4].weight = 0.692569f * scale7;
    DAT_1438ca590[6][5].weight = 0.849366f * scale7;
    DAT_1438ca590[6][6].weight = 0.960005f * scale7;
    DAT_1438ca590[6][7].weight = scale7;
    DAT_1438ca590[6][8].weight = 0.960005f * scale7;
    DAT_1438ca590[6][9].weight = 0.849366f * scale7;
    DAT_1438ca590[6][10].weight = 0.692569f * scale7;
    DAT_1438ca590[6][11].weight = 0.52045f * scale7;
    DAT_1438ca590[6][12].weight = 0.360448f * scale7;
    DAT_1438ca590[6][13].weight = 0.230066f * scale7;
    DAT_1438ca590[6][14].weight = 0.135335f * scale7;
}
}   // namespace f4m_142b4eee0
