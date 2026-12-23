// src/f4staging/f4blk_142aa0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x142aa5010
namespace f4m_142aa5010 {
extern __m128 DAT_142d411f0;
extern __m128 DAT_145ac6720;

// src: REASONED; Copies the static scalar value.
void FUN_142aa5010() {
    DAT_145ac6720 = DAT_142d411f0;
}
}   // namespace f4m_142aa5010

// @f4 0x142aa5020
namespace f4m_142aa5020 {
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
extern Setting DAT_143792650;   // INISetting "bActorSelfShadowing:Display"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdd130();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bActorSelfShadowing:Display": registers it with the INISettingCollection.
// src: STRING "bActorSelfShadowing:Display" (the key of the setting at DAT_143792650)
void InitINISetting_bActorSelfShadowing_Display()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143792650);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdd130);
}
}   // namespace f4m_142aa5020

// @f4 0x142aa5080
namespace f4m_142aa5080 {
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
extern Setting DAT_143792a88;   // INISetting "bAllowGraphDriven:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdd170();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAllowGraphDriven:Animation": registers it with the INISettingCollection.
// src: STRING "bAllowGraphDriven:Animation" (the key of the setting at DAT_143792a88)
void InitINISetting_bAllowGraphDriven_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143792a88);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdd170);
}
}   // namespace f4m_142aa5080

// @f4 0x142aa50e0
namespace f4m_142aa50e0 {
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
extern Setting DAT_143792a40;   // INISetting "bAnimInterpEnable:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdd1b0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAnimInterpEnable:Animation": registers it with the INISettingCollection.
// src: STRING "bAnimInterpEnable:Animation" (the key of the setting at DAT_143792a40)
void InitINISetting_bAnimInterpEnable_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143792a40);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdd1b0);
}
}   // namespace f4m_142aa50e0

// @f4 0x142aa5140
namespace f4m_142aa5140 {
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
extern Setting DAT_143792b48;   // INISetting "bAssertOnBadMovementAngle:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdd1f0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAssertOnBadMovementAngle:Animation": registers it with the INISettingCollection.
// src: STRING "bAssertOnBadMovementAngle:Animation" (the key of the setting at DAT_143792b48)
void InitINISetting_bAssertOnBadMovementAngle_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143792b48);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdd1f0);
}
}   // namespace f4m_142aa5140

// @f4 0x142aa53e0
namespace f4m_142aa53e0 {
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
extern Setting DAT_143792788;   // INISetting "bDismemberRedressLimb:GamePlay"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdd3b0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDismemberRedressLimb:GamePlay": registers it with the INISettingCollection.
// src: STRING "bDismemberRedressLimb:GamePlay" (the key of the setting at DAT_143792788)
void InitINISetting_bDismemberRedressLimb_GamePlay()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143792788);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdd3b0);
}
}   // namespace f4m_142aa53e0

// @f4 0x142aa5440
namespace f4m_142aa5440 {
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
extern Setting DAT_143792a58;   // INISetting "bFeedbackToGraphFromCharacterController:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdd3f0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFeedbackToGraphFromCharacterController:Animation": registers it with the INISettingCollection.
// src: STRING "bFeedbackToGraphFromCharacterController:Animation" (the key of the setting at DAT_143792a58)
void InitINISetting_bFeedbackToGraphFromCharacterController_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143792a58);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdd3f0);
}
}   // namespace f4m_142aa5440

// @f4 0x142aa54a0
namespace f4m_142aa54a0 {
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
extern Setting DAT_143792710;   // INISetting "bForceJumpingFromGraph:HAVOK"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdd430();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceJumpingFromGraph:HAVOK": registers it with the INISettingCollection.
// src: STRING "bForceJumpingFromGraph:HAVOK" (the key of the setting at DAT_143792710)
void InitINISetting_bForceJumpingFromGraph_HAVOK()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143792710);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdd430);
}
}   // namespace f4m_142aa54a0

// @f4 0x142aa5500
namespace f4m_142aa5500 {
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
extern Setting DAT_143792a70;   // INISetting "bHumanoidFootIKEnable:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdd470();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bHumanoidFootIKEnable:Animation": registers it with the INISettingCollection.
// src: STRING "bHumanoidFootIKEnable:Animation" (the key of the setting at DAT_143792a70)
void InitINISetting_bHumanoidFootIKEnable_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143792a70);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdd470);
}
}   // namespace f4m_142aa5500

// @f4 0x142aa56e0
namespace f4m_142aa56e0 {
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
extern Setting DAT_143792b60;   // INISetting "bUseAnimationBoneLOD:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdd5b0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseAnimationBoneLOD:Animation": registers it with the INISettingCollection.
// src: STRING "bUseAnimationBoneLOD:Animation" (the key of the setting at DAT_143792b60)
void InitINISetting_bUseAnimationBoneLOD_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143792b60);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdd5b0);
}
}   // namespace f4m_142aa56e0

// @f4 0x142aa5860
namespace f4m_142aa5860 {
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
extern Setting DAT_143792bc0;   // INISetting "bUseNavMeshForMovement:Actor"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdd6b0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseNavMeshForMovement:Actor": registers it with the INISettingCollection.
// src: STRING "bUseNavMeshForMovement:Actor" (the key of the setting at DAT_143792bc0)
void InitINISetting_bUseNavMeshForMovement_Actor()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143792bc0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdd6b0);
}
}   // namespace f4m_142aa5860

// @f4 0x142aa59e0
namespace f4m_142aa59e0 {
extern float DAT_143792610;
extern float DAT_145ac66f4;

float FUN_142aa59e0()
{
    DAT_145ac66f4 = 1.0f / DAT_143792610;
    return 1.0f / DAT_143792610;
}
}   // namespace f4m_142aa59e0

// @f4 0x142aa5a70
namespace f4m_142aa5a70 {
extern float DAT_145ac6708;
extern float DAT_145ac670c;
extern float DAT_145ac67e0;
extern float DAT_145ac67e4;
extern float DAT_145ac67ec;

void FUN_142aa5a70()
{
    DAT_145ac67e0 = DAT_145ac6708;
    DAT_145ac67e4 = -DAT_145ac6708;
    DAT_145ac67ec = DAT_145ac670c;
}
}   // namespace f4m_142aa5a70

// @f4 0x142aa5f00
namespace f4m_142aa5f00 {
extern float DAT_145ac66ec;
extern float DAT_145ac66f0;

void FUN_142aa5f00()
{
    DAT_145ac66f0 = DAT_145ac66ec;
}
}   // namespace f4m_142aa5f00

// @f4 0x142aa5f20
namespace f4m_142aa5f20 {
extern float DAT_145ac66ec;
extern float DAT_145ac66f8;

void FUN_142aa5f20()
{
    DAT_145ac66f8 = DAT_145ac66ec;
}
}   // namespace f4m_142aa5f20
