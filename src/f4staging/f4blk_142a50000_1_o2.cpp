// src/f4staging/f4blk_142a50000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a51ab0
namespace f4m_142a51ab0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_1459de7c0[];
extern unsigned char DAT_145c08e90[];
void FUN_141ba6400(void*, const char*, void*);

void FUN_142a51ab0()
{
    FUN_141ba6400(DAT_1459de7c0, "BSFaceGenAnimationData", DAT_145c08e90);
}
}   // namespace f4m_142a51ab0

// @f4 0x142a51ad0
namespace f4m_142a51ad0 {
extern float DAT_1459de7a0;
extern float DAT_142c494e8;
extern float DAT_1459de7ac;

void FUN_142a51ad0()
{
	DAT_1459de7ac = DAT_142c494e8 * DAT_1459de7a0;
}
}   // namespace f4m_142a51ad0

// @f4 0x142a51af0
namespace f4m_142a51af0 {
extern float DAT_143733010;
extern float DAT_1459de7a0;

void FUN_142a51af0()
{
    DAT_1459de7a0 = DAT_143733010;
}
}   // namespace f4m_142a51af0

// @f4 0x142a51b10
namespace f4m_142a51b10 {
extern unsigned char DAT_1459de798[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a51b10()
{
	FUN_1414a5bf0(DAT_1459de798, 0);
}
}   // namespace f4m_142a51b10

// @f4 0x142a51b20
namespace f4m_142a51b20 {
class Setting;

// src: RTTI (GameSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern GameSettingCollection* DAT_1458e1030;   // the GameSettingCollection singleton
extern Setting DAT_143733468;   // GameSetting "bAllowBlinksDuringSpeech"
void FUN_1400240b0();   // creates the GameSettingCollection singleton on first use
void FUN_142bb6250();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "bAllowBlinksDuringSpeech": registers it with the GameSettingCollection.
// src: STRING "bAllowBlinksDuringSpeech" (the key of the setting at DAT_143733468)
void InitGameSetting_bAllowBlinksDuringSpeech()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(&DAT_143733468);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bb6250);
}
}   // namespace f4m_142a51b20

// @f4 0x142a51c50
namespace f4m_142a51c50 {
extern float DAT_143733044;
extern float DAT_1459de7b4;

float FUN_142a51c50()
{
    DAT_1459de7b4 = 1.0f / DAT_143733044;
    return 1.0f / DAT_143733044;
}
}   // namespace f4m_142a51c50
