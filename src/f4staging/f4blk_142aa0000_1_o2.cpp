// src/f4staging/f4blk_142aa0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142aa1350
namespace f4m_142aa1350 {
extern float DAT_145aa42c8;
extern float DAT_145aa42cc;

void FUN_142aa1350()
{
    DAT_145aa42cc = DAT_145aa42c8;
}
}   // namespace f4m_142aa1350

// @f4 0x142aa1370
namespace f4m_142aa1370 {
extern float DAT_145aa42c8;
extern float DAT_145aa42d0;

void FUN_142aa1370()
{
    DAT_145aa42d0 = DAT_145aa42c8;
}
}   // namespace f4m_142aa1370

// @f4 0x142aa1550
namespace f4m_142aa1550 {
extern float DAT_145aa42bc;
extern float DAT_145aa42c0;

void FUN_142aa1550()
{
    DAT_145aa42c0 = DAT_145aa42bc;
}
}   // namespace f4m_142aa1550

// @f4 0x142aa1570
namespace f4m_142aa1570 {
extern float DAT_145aa42bc;
extern float DAT_145aa42c4;

void FUN_142aa1570()
{
    DAT_145aa42c4 = DAT_145aa42bc;
}
}   // namespace f4m_142aa1570

// @f4 0x142aa1930
namespace f4m_142aa1930 {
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
extern Setting DAT_14378ee68;   // INISetting "iFileLogging:MESSAGES"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdaf70();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iFileLogging:MESSAGES": registers it with the INISettingCollection.
// src: STRING "iFileLogging:MESSAGES" (the key of the setting at DAT_14378ee68)
void InitINISetting_iFileLogging_MESSAGES()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14378ee68);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdaf70);
}
}   // namespace f4m_142aa1930

// @f4 0x142aa1cf0
namespace f4m_142aa1cf0 {
void DAT_142bdb200();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378f2a0 is statically initialised with the MovementAvoidBoxEventAdapter vtable)
// Registers the exit-time destructor of that MovementAvoidBoxEventAdapter object.
int RegisterExitDestructor_MovementAvoidBoxEventAdapter()
{
    return FUN_142936bcc(DAT_142bdb200);
}
}   // namespace f4m_142aa1cf0

// @f4 0x142aa1ee0
namespace f4m_142aa1ee0 {
void FUN_142bdb350();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa1ee0()
{
    FUN_142936bcc(FUN_142bdb350);
}
}   // namespace f4m_142aa1ee0
