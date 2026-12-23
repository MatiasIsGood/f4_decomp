// src/f4staging/f4blk_1429c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429c8000
namespace f4m_1429c8000 {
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

extern Setting DAT_1436e5e98;
void SettingDestructor_fPropModScaleWeapfSightedTransitionSeconds();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfSightedTransitionSeconds"
void InitGameSetting_fPropModScaleWeapfSightedTransitionSeconds()
{
    GameSettingCollection::Register(&DAT_1436e5e98, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfSightedTransitionSeconds);
}
}   // namespace f4m_1429c8000

// @f4 0x1429c8070
namespace f4m_1429c8070 {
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

extern Setting DAT_1436e61b0;
void SettingDestructor_fPropModScaleWeapfSoundLevelMult();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfSoundLevelMult"
void InitGameSetting_fPropModScaleWeapfSoundLevelMult()
{
    GameSettingCollection::Register(&DAT_1436e61b0, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfSoundLevelMult);
}
}   // namespace f4m_1429c8070

// @f4 0x1429c80e0
namespace f4m_1429c80e0 {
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

extern Setting DAT_1436e57d8;
void SettingDestructor_fPropModScaleWeapfSpeed();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfSpeed"
void InitGameSetting_fPropModScaleWeapfSpeed()
{
    GameSettingCollection::Register(&DAT_1436e57d8, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfSpeed);
}
}   // namespace f4m_1429c80e0

// @f4 0x1429c8150
namespace f4m_1429c8150 {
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

extern Setting DAT_1436e5b08;
void SettingDestructor_fPropModScaleWeapfWeight();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfWeight"
void InitGameSetting_fPropModScaleWeapfWeight()
{
    GameSettingCollection::Register(&DAT_1436e5b08, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfWeight);
}
}   // namespace f4m_1429c8150

// @f4 0x1429c81c0
namespace f4m_1429c81c0 {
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

extern Setting DAT_1436e60a8;
void SettingDestructor_fPropModScaleWeappAmmo();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeappAmmo"
void InitGameSetting_fPropModScaleWeappAmmo()
{
    GameSettingCollection::Register(&DAT_1436e60a8, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeappAmmo);
}
}   // namespace f4m_1429c81c0

// @f4 0x1429c8230
namespace f4m_1429c8230 {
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

extern Setting DAT_1436e5f88;
void SettingDestructor_fPropModScaleWeappAttackFailSound();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeappAttackFailSound"
void InitGameSetting_fPropModScaleWeappAttackFailSound()
{
    GameSettingCollection::Register(&DAT_1436e5f88, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeappAttackFailSound);
}
}   // namespace f4m_1429c8230

// @f4 0x1429c82a0
namespace f4m_1429c82a0 {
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

extern Setting DAT_1436e5f58;
void SettingDestructor_fPropModScaleWeappAttackLoop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeappAttackLoop"
void InitGameSetting_fPropModScaleWeappAttackLoop()
{
    GameSettingCollection::Register(&DAT_1436e5f58, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeappAttackLoop);
}
}   // namespace f4m_1429c82a0

// @f4 0x1429c8310
namespace f4m_1429c8310 {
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

extern Setting DAT_1436e5f28;
void SettingDestructor_fPropModScaleWeappAttackSound2D();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeappAttackSound2D"
void InitGameSetting_fPropModScaleWeappAttackSound2D()
{
    GameSettingCollection::Register(&DAT_1436e5f28, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeappAttackSound2D);
}
}   // namespace f4m_1429c8310

// @f4 0x1429c8380
namespace f4m_1429c8380 {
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

extern Setting DAT_1436e5ef8;
void SettingDestructor_fPropModScaleWeappAttackSound();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeappAttackSound"
void InitGameSetting_fPropModScaleWeappAttackSound()
{
    GameSettingCollection::Register(&DAT_1436e5ef8, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeappAttackSound);
}
}   // namespace f4m_1429c8380

// @f4 0x1429c83f0
namespace f4m_1429c83f0 {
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

extern Setting DAT_1436e6138;
void SettingDestructor_fPropModScaleWeappEffect();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeappEffect"
void InitGameSetting_fPropModScaleWeappEffect()
{
    GameSettingCollection::Register(&DAT_1436e6138, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeappEffect);
}
}   // namespace f4m_1429c83f0

// @f4 0x1429c8460
namespace f4m_1429c8460 {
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

extern Setting DAT_1436e6108;
void SettingDestructor_fPropModScaleWeappEquipSlot();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeappEquipSlot"
void InitGameSetting_fPropModScaleWeappEquipSlot()
{
    GameSettingCollection::Register(&DAT_1436e6108, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeappEquipSlot);
}
}   // namespace f4m_1429c8460

// @f4 0x1429c84d0
namespace f4m_1429c84d0 {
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

extern Setting DAT_1436e5fe8;
void SettingDestructor_fPropModScaleWeappEquipSound();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeappEquipSound"
void InitGameSetting_fPropModScaleWeappEquipSound()
{
    GameSettingCollection::Register(&DAT_1436e5fe8, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeappEquipSound);
}
}   // namespace f4m_1429c84d0

// @f4 0x1429c8540
namespace f4m_1429c8540 {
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

extern Setting DAT_1436e6048;
void SettingDestructor_fPropModScaleWeappFastEquipSound();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeappFastEquipSound"
void InitGameSetting_fPropModScaleWeappFastEquipSound()
{
    GameSettingCollection::Register(&DAT_1436e6048, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeappFastEquipSound);
}
}   // namespace f4m_1429c8540

// @f4 0x1429c85b0
namespace f4m_1429c85b0 {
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

extern Setting DAT_1436e5fb8;
void SettingDestructor_fPropModScaleWeappIdleSound();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeappIdleSound"
void InitGameSetting_fPropModScaleWeappIdleSound()
{
    GameSettingCollection::Register(&DAT_1436e5fb8, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeappIdleSound);
}
}   // namespace f4m_1429c85b0

// @f4 0x1429c8620
namespace f4m_1429c8620 {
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

extern Setting DAT_1436e6078;
void SettingDestructor_fPropModScaleWeappImpactDataSet();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeappImpactDataSet"
void InitGameSetting_fPropModScaleWeappImpactDataSet()
{
    GameSettingCollection::Register(&DAT_1436e6078, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeappImpactDataSet);
}
}   // namespace f4m_1429c8620

// @f4 0x1429c8700
namespace f4m_1429c8700 {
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

extern Setting DAT_1436e6018;
void SettingDestructor_fPropModScaleWeappUnEquipSound();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeappUnEquipSound"
void InitGameSetting_fPropModScaleWeappUnEquipSound()
{
    GameSettingCollection::Register(&DAT_1436e6018, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeappUnEquipSound);
}
}   // namespace f4m_1429c8700

// @f4 0x1429c8770
namespace f4m_1429c8770 {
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

extern Setting DAT_1436e5bf8;
void SettingDestructor_fPropModScaleWeapuAimModelConeDecreaseDelayMs();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapuAimModelConeDecreaseDelayMs"
void InitGameSetting_fPropModScaleWeapuAimModelConeDecreaseDelayMs()
{
    GameSettingCollection::Register(&DAT_1436e5bf8, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapuAimModelConeDecreaseDelayMs);
}
}   // namespace f4m_1429c8770

// @f4 0x1429c87e0
namespace f4m_1429c87e0 {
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

extern Setting DAT_1436e5d48;
void SettingDestructor_fPropModScaleWeapuAimModelRecoilShotsForRunaway();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapuAimModelRecoilShotsForRunaway"
void InitGameSetting_fPropModScaleWeapuAimModelRecoilShotsForRunaway()
{
    GameSettingCollection::Register(&DAT_1436e5d48, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapuAimModelRecoilShotsForRunaway);
}
}   // namespace f4m_1429c87e0

// @f4 0x1429c88c0
namespace f4m_1429c88c0 {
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

extern Setting DAT_1436e5a18;
void SettingDestructor_fPropModScaleWeapusAmmoCapacity();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapusAmmoCapacity"
void InitGameSetting_fPropModScaleWeapusAmmoCapacity()
{
    GameSettingCollection::Register(&DAT_1436e5a18, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapusAmmoCapacity);
}
}   // namespace f4m_1429c88c0

// @f4 0x1429c8930
namespace f4m_1429c8930 {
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

extern Setting DAT_1436e5aa8;
void SettingDestructor_fPropModScaleWeapusAttackDamage();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapusAttackDamage"
void InitGameSetting_fPropModScaleWeapusAttackDamage()
{
    GameSettingCollection::Register(&DAT_1436e5aa8, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapusAttackDamage);
}
}   // namespace f4m_1429c8930

// @f4 0x1429c89a0
namespace f4m_1429c89a0 {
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

extern Setting DAT_1436e59e8;
void SettingDestructor_fPropModScaleWeapusRank();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapusRank"
void InitGameSetting_fPropModScaleWeapusRank()
{
    GameSettingCollection::Register(&DAT_1436e59e8, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapusRank);
}
}   // namespace f4m_1429c89a0

// @f4 0x1429c8a10
namespace f4m_1429c8a10 {
extern float DAT_1458e3d78;
extern float DAT_1458e3d84;

void FUN_1429c8a10()
{
    DAT_1458e3d84 = DAT_1458e3d78;
}
}   // namespace f4m_1429c8a10

// @f4 0x1429c8a30
namespace f4m_1429c8a30 {
extern float DAT_1458e3d78;
extern float DAT_1458e3d90;

void FUN_1429c8a30()
{
    DAT_1458e3d90 = DAT_1458e3d78;
}
}   // namespace f4m_1429c8a30

// @f4 0x1429c8ba0
namespace f4m_1429c8ba0 {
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

extern Setting DAT_1436e6458;
void SettingDestructor_fStaggerDaggerAR();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fStaggerDaggerAR"
void InitGameSetting_fStaggerDaggerAR()
{
    GameSettingCollection::Register(&DAT_1436e6458, 5.0f);
    FUN_142936bcc(SettingDestructor_fStaggerDaggerAR);
}
}   // namespace f4m_1429c8ba0

// @f4 0x1429c8c10
namespace f4m_1429c8c10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e6180[];
void FUN_1400240b0();
void FUN_142b66b90();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapEnchantment; registers the game setting and its exit handler.
int RegisterSPropModNameWeapEnchantment() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e6180);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b66b90);
}
}   // namespace f4m_1429c8c10

// @f4 0x1429c8c70
namespace f4m_1429c8c70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e61c8[];
void FUN_1400240b0();
void FUN_142b66bd0();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapcAccuracyBonus; registers the game setting and its exit handler.
int RegisterSPropModNameWeapcAccuracyBonus() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e61c8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b66bd0);
}
}   // namespace f4m_1429c8c70

// @f4 0x1429c8cd0
namespace f4m_1429c8cd0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5eb0[];
void FUN_1400240b0();
void FUN_142b66c10();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapcNumProjectiles; registers the game setting and its exit handler.
int RegisterSPropModNameWeapcNumProjectiles() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5eb0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b66c10);
}
}   // namespace f4m_1429c8cd0

// @f4 0x1429c8d30
namespace f4m_1429c8d30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e59a0[];
void FUN_1400240b0();
void FUN_142b66c50();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapeHitBehavior; registers the game setting and its exit handler.
int RegisterSPropModNameWeapeHitBehavior() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e59a0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b66c50);
}
}   // namespace f4m_1429c8d30

// @f4 0x1429c8d90
namespace f4m_1429c8d90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e6150[];
void FUN_1400240b0();
void FUN_142b66c90();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapeSoundLevel; registers the game setting and its exit handler.
int RegisterSPropModNameWeapeSoundLevel() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e6150);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b66c90);
}
}   // namespace f4m_1429c8d90

// @f4 0x1429c8df0
namespace f4m_1429c8df0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e62b8[];
void FUN_1400240b0();
void FUN_142b66cd0();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapeStaggerValue; registers the game setting and its exit handler.
int RegisterSPropModNameWeapeStaggerValue() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e62b8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b66cd0);
}
}   // namespace f4m_1429c8df0

// @f4 0x1429c8e50
namespace f4m_1429c8e50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5a60[];
void FUN_1400240b0();
void FUN_142b66d10();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapeType; registers the game setting and its exit handler.
int RegisterSPropModNameWeapeType() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5a60);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b66d10);
}
}   // namespace f4m_1429c8e50

// @f4 0x1429c8eb0
namespace f4m_1429c8eb0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5df0[];
void FUN_1400240b0();
void FUN_142b66d50();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfAimModelBaseStability; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelBaseStability() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5df0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b66d50);
}
}   // namespace f4m_1429c8eb0

// @f4 0x1429c8f10
namespace f4m_1429c8f10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5bb0[];
void FUN_1400240b0();
void FUN_142b66d90();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfAimModelConeDecreasePerSec; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelConeDecreasePerSec() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5bb0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b66d90);
}
}   // namespace f4m_1429c8f10

// @f4 0x1429c8f70
namespace f4m_1429c8f70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5b80[];
void FUN_1400240b0();
void FUN_142b66dd0();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfAimModelConeIncreasePerShot; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelConeIncreasePerShot() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5b80);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b66dd0);
}
}   // namespace f4m_1429c8f70

// @f4 0x1429c8fd0
namespace f4m_1429c8fd0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5dc0[];
void FUN_1400240b0();
void FUN_142b66e10();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfAimModelConeIronSightsMultiplier; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelConeIronSightsMultiplier() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5dc0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b66e10);
}
}   // namespace f4m_1429c8fd0
