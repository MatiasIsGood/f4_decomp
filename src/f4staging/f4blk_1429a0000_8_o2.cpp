// src/f4staging/f4blk_1429a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429a83e0
namespace f4m_1429a83e0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436d4928;
void DestroyINISetting_fAlphaReduce_Weather();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fAlphaReduce:Weather"
void InitINISetting_fAlphaReduce_Weather()
{
    INISettingCollection::Register(&DAT_1436d4928, 1.0f);
    FUN_142936bcc(DestroyINISetting_fAlphaReduce_Weather);
}
}   // namespace f4m_1429a83e0

// @f4 0x1429a8450
namespace f4m_1429a8450 {
extern float DAT_1436d480c;
extern float DAT_1458d08d0;

// Derives one global setting from another at startup.
void FUN_1429a8450()
{
    DAT_1458d08d0 = 1.0f / DAT_1436d480c;
}
}   // namespace f4m_1429a8450

// @f4 0x1429a8860
namespace f4m_1429a8860 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400240b0();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* DAT_1458e1030;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436d4b20;
void SettingDestructor_fGetMaterialPickHeightOffset();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fGetMaterialPickHeightOffset"
void InitGameSetting_fGetMaterialPickHeightOffset()
{
    GameSettingCollection::Register(&DAT_1436d4b20, 64.0f);
    FUN_142936bcc(SettingDestructor_fGetMaterialPickHeightOffset);
}
}   // namespace f4m_1429a8860

// @f4 0x1429a8b00
namespace f4m_1429a8b00 {
extern float DAT_1458d08e0;
extern float DAT_1458d08e4;

void FUN_1429a8b00()
{
    DAT_1458d08e4 = DAT_1458d08e0;
}
}   // namespace f4m_1429a8b00

// @f4 0x1429a8b20
namespace f4m_1429a8b20 {
extern float DAT_1458d08e0;
extern float DAT_1458d08e8;

void FUN_1429a8b20()
{
    DAT_1458d08e8 = DAT_1458d08e0;
}
}   // namespace f4m_1429a8b20

// @f4 0x1429a8d70
namespace f4m_1429a8d70 {
extern float DAT_1458d08d4;
extern float DAT_1458d08d8;

void FUN_1429a8d70()
{
    DAT_1458d08d8 = DAT_1458d08d4;
}
}   // namespace f4m_1429a8d70

// @f4 0x1429a8d90
namespace f4m_1429a8d90 {
extern float DAT_1458d08d4;
extern float DAT_1458d08dc;

void FUN_1429a8d90()
{
    DAT_1458d08dc = DAT_1458d08d4;
}
}   // namespace f4m_1429a8d90

// @f4 0x1429a8e10
namespace f4m_1429a8e10 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*);
};

extern Object* DAT_145edb528;
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_1436d4888;
extern int DAT_1436d9b50;
extern unsigned char DAT_1436d4880[];
void FUN_140024120();
void FUN_142936bcc(void (*)());
void FUN_142b56070();

void FUN_1429a8e10()
{
    DAT_1436d4888 = ((DAT_1436d9b50 + 4) * DAT_1436d9b50) + 2;
    int value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->vf1(DAT_1436d4880);
    DAT_146a8c9c0 = value;
    FUN_142936bcc(FUN_142b56070);
}
}   // namespace f4m_1429a8e10
