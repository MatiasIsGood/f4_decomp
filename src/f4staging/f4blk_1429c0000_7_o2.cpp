// src/f4staging/f4blk_1429c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429c7040
namespace f4m_1429c7040 {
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

extern Setting DAT_1436e5ec8;
void SettingDestructor_fPropModScaleWeapcNumProjectiles();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapcNumProjectiles"
void InitGameSetting_fPropModScaleWeapcNumProjectiles()
{
    GameSettingCollection::Register(&DAT_1436e5ec8, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapcNumProjectiles);
}
}   // namespace f4m_1429c7040

// @f4 0x1429c70b0
namespace f4m_1429c70b0 {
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

extern Setting DAT_1436e59b8;
void SettingDestructor_fPropModScaleWeapeHitBehavior();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapeHitBehavior"
void InitGameSetting_fPropModScaleWeapeHitBehavior()
{
    GameSettingCollection::Register(&DAT_1436e59b8, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapeHitBehavior);
}
}   // namespace f4m_1429c70b0

// @f4 0x1429c7120
namespace f4m_1429c7120 {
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

extern Setting DAT_1436e6168;
void SettingDestructor_fPropModScaleWeapeSoundLevel();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapeSoundLevel"
void InitGameSetting_fPropModScaleWeapeSoundLevel()
{
    GameSettingCollection::Register(&DAT_1436e6168, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapeSoundLevel);
}
}   // namespace f4m_1429c7120

// @f4 0x1429c7200
namespace f4m_1429c7200 {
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

extern Setting DAT_1436e5a78;
void SettingDestructor_fPropModScaleWeapeType();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapeType"
void InitGameSetting_fPropModScaleWeapeType()
{
    GameSettingCollection::Register(&DAT_1436e5a78, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapeType);
}
}   // namespace f4m_1429c7200

// @f4 0x1429c7270
namespace f4m_1429c7270 {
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

extern Setting DAT_1436e5e08;
void SettingDestructor_fPropModScaleWeapfAimModelBaseStability();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelBaseStability"
void InitGameSetting_fPropModScaleWeapfAimModelBaseStability()
{
    GameSettingCollection::Register(&DAT_1436e5e08, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfAimModelBaseStability);
}
}   // namespace f4m_1429c7270

// @f4 0x1429c72e0
namespace f4m_1429c72e0 {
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

extern Setting DAT_1436e5bc8;
void SettingDestructor_fPropModScaleWeapfAimModelConeDecreasePerSec();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelConeDecreasePerSec"
void InitGameSetting_fPropModScaleWeapfAimModelConeDecreasePerSec()
{
    GameSettingCollection::Register(&DAT_1436e5bc8, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfAimModelConeDecreasePerSec);
}
}   // namespace f4m_1429c72e0

// @f4 0x1429c7350
namespace f4m_1429c7350 {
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

extern Setting DAT_1436e5b98;
void SettingDestructor_fPropModScaleWeapfAimModelConeIncreasePerShot();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelConeIncreasePerShot"
void InitGameSetting_fPropModScaleWeapfAimModelConeIncreasePerShot()
{
    GameSettingCollection::Register(&DAT_1436e5b98, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfAimModelConeIncreasePerShot);
}
}   // namespace f4m_1429c7350

// @f4 0x1429c73c0
namespace f4m_1429c73c0 {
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

extern Setting DAT_1436e5dd8;
void SettingDestructor_fPropModScaleWeapfAimModelConeIronSightsMultiplier();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelConeIronSightsMultiplier"
void InitGameSetting_fPropModScaleWeapfAimModelConeIronSightsMultiplier()
{
    GameSettingCollection::Register(&DAT_1436e5dd8, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfAimModelConeIronSightsMultiplier);
}
}   // namespace f4m_1429c73c0

// @f4 0x1429c7430
namespace f4m_1429c7430 {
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

extern Setting DAT_1436e5c28;
void SettingDestructor_fPropModScaleWeapfAimModelConeSneakMultiplier();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelConeSneakMultiplier"
void InitGameSetting_fPropModScaleWeapfAimModelConeSneakMultiplier()
{
    GameSettingCollection::Register(&DAT_1436e5c28, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfAimModelConeSneakMultiplier);
}
}   // namespace f4m_1429c7430

// @f4 0x1429c74a0
namespace f4m_1429c74a0 {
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

extern Setting DAT_1436e5b68;
void SettingDestructor_fPropModScaleWeapfAimModelMaxConeDegrees();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelMaxConeDegrees"
void InitGameSetting_fPropModScaleWeapfAimModelMaxConeDegrees()
{
    GameSettingCollection::Register(&DAT_1436e5b68, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfAimModelMaxConeDegrees);
}
}   // namespace f4m_1429c74a0

// @f4 0x1429c7580
namespace f4m_1429c7580 {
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

extern Setting DAT_1436e5d78;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilArcDeg();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilArcDeg"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilArcDeg()
{
    GameSettingCollection::Register(&DAT_1436e5d78, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfAimModelRecoilArcDeg);
}
}   // namespace f4m_1429c7580

// @f4 0x1429c75f0
namespace f4m_1429c75f0 {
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

extern Setting DAT_1436e5da8;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilArcRotateDeg();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilArcRotateDeg"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilArcRotateDeg()
{
    GameSettingCollection::Register(&DAT_1436e5da8, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfAimModelRecoilArcRotateDeg);
}
}   // namespace f4m_1429c75f0

// @f4 0x1429c7660
namespace f4m_1429c7660 {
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

extern Setting DAT_1436e5c88;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSightsMult();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilDiminishSightsMult"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilDiminishSightsMult()
{
    GameSettingCollection::Register(&DAT_1436e5c88, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSightsMult);
}
}   // namespace f4m_1429c7660

// @f4 0x1429c76d0
namespace f4m_1429c76d0 {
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

extern Setting DAT_1436e5c58;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSpringForce();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilDiminishSpringForce"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilDiminishSpringForce()
{
    GameSettingCollection::Register(&DAT_1436e5c58, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSpringForce);
}
}   // namespace f4m_1429c76d0

// @f4 0x1429c7740
namespace f4m_1429c7740 {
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

extern Setting DAT_1436e5d18;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilHipMult();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilHipMult"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilHipMult()
{
    GameSettingCollection::Register(&DAT_1436e5d18, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfAimModelRecoilHipMult);
}
}   // namespace f4m_1429c7740

// @f4 0x1429c77b0
namespace f4m_1429c77b0 {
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

extern Setting DAT_1436e5cb8;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilMaxDegPerShot();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilMaxDegPerShot"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilMaxDegPerShot()
{
    GameSettingCollection::Register(&DAT_1436e5cb8, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfAimModelRecoilMaxDegPerShot);
}
}   // namespace f4m_1429c77b0

// @f4 0x1429c7820
namespace f4m_1429c7820 {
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

extern Setting DAT_1436e5ce8;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilMinDegPerShot();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilMinDegPerShot"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilMinDegPerShot()
{
    GameSettingCollection::Register(&DAT_1436e5ce8, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfAimModelRecoilMinDegPerShot);
}
}   // namespace f4m_1429c7820

// @f4 0x1429c7890
namespace f4m_1429c7890 {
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

extern Setting DAT_1436e6240;
void SettingDestructor_fPropModScaleWeapfAttackActionPointCost();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAttackActionPointCost"
void InitGameSetting_fPropModScaleWeapfAttackActionPointCost()
{
    GameSettingCollection::Register(&DAT_1436e6240, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfAttackActionPointCost);
}
}   // namespace f4m_1429c7890

// @f4 0x1429c7900
namespace f4m_1429c7900 {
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

extern Setting DAT_1436e58c8;
void SettingDestructor_fPropModScaleWeapfAttackDelaySec();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAttackDelaySec"
void InitGameSetting_fPropModScaleWeapfAttackDelaySec()
{
    GameSettingCollection::Register(&DAT_1436e58c8, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfAttackDelaySec);
}
}   // namespace f4m_1429c7900

// @f4 0x1429c7970
namespace f4m_1429c7970 {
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

extern Setting DAT_1436e6210;
void SettingDestructor_fPropModScaleWeapfAttackSeconds();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAttackSeconds"
void InitGameSetting_fPropModScaleWeapfAttackSeconds()
{
    GameSettingCollection::Register(&DAT_1436e6210, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfAttackSeconds);
}
}   // namespace f4m_1429c7970

// @f4 0x1429c79e0
namespace f4m_1429c79e0 {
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

extern Setting DAT_1436e6300;
void SettingDestructor_fPropModScaleWeapfColorRemappingIndex();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfColorRemappingIndex"
void InitGameSetting_fPropModScaleWeapfColorRemappingIndex()
{
    GameSettingCollection::Register(&DAT_1436e6300, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfColorRemappingIndex);
}
}   // namespace f4m_1429c79e0

// @f4 0x1429c7a50
namespace f4m_1429c7a50 {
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

extern Setting DAT_1436e5988;
void SettingDestructor_fPropModScaleWeapfCriticalChargeBonus();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfCriticalChargeBonus"
void InitGameSetting_fPropModScaleWeapfCriticalChargeBonus()
{
    GameSettingCollection::Register(&DAT_1436e5988, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfCriticalChargeBonus);
}
}   // namespace f4m_1429c7a50

// @f4 0x1429c7ac0
namespace f4m_1429c7ac0 {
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

extern Setting DAT_1436e5a48;
void SettingDestructor_fPropModScaleWeapfCriticalDamageMult();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfCriticalDamageMult"
void InitGameSetting_fPropModScaleWeapfCriticalDamageMult()
{
    GameSettingCollection::Register(&DAT_1436e5a48, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfCriticalDamageMult);
}
}   // namespace f4m_1429c7ac0

// @f4 0x1429c7ba0
namespace f4m_1429c7ba0 {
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

extern Setting DAT_1436e5e38;
void SettingDestructor_fPropModScaleWeapfFOVMult();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfFOVMult"
void InitGameSetting_fPropModScaleWeapfFOVMult()
{
    GameSettingCollection::Register(&DAT_1436e5e38, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfFOVMult);
}
}   // namespace f4m_1429c7ba0

// @f4 0x1429c7c10
namespace f4m_1429c7c10 {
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

extern Setting DAT_1436e5e68;
void SettingDestructor_fPropModScaleWeapfFireSeconds();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfFireSeconds"
void InitGameSetting_fPropModScaleWeapfFireSeconds()
{
    GameSettingCollection::Register(&DAT_1436e5e68, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfFireSeconds);
}
}   // namespace f4m_1429c7c10

// @f4 0x1429c7c80
namespace f4m_1429c7c80 {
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

extern Setting DAT_1436e6270;
void SettingDestructor_fPropModScaleWeapfFullPowerSeconds();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfFullPowerSeconds"
void InitGameSetting_fPropModScaleWeapfFullPowerSeconds()
{
    GameSettingCollection::Register(&DAT_1436e6270, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfFullPowerSeconds);
}
}   // namespace f4m_1429c7c80

// @f4 0x1429c7cf0
namespace f4m_1429c7cf0 {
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

extern Setting DAT_1436e5898;
void SettingDestructor_fPropModScaleWeapfMaxRange();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfMaxRange"
void InitGameSetting_fPropModScaleWeapfMaxRange()
{
    GameSettingCollection::Register(&DAT_1436e5898, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfMaxRange);
}
}   // namespace f4m_1429c7cf0

// @f4 0x1429c7d60
namespace f4m_1429c7d60 {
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

extern Setting DAT_1436e62a0;
void SettingDestructor_fPropModScaleWeapfMinPowerPerShot();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfMinPowerPerShot"
void InitGameSetting_fPropModScaleWeapfMinPowerPerShot()
{
    GameSettingCollection::Register(&DAT_1436e62a0, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfMinPowerPerShot);
}
}   // namespace f4m_1429c7d60

// @f4 0x1429c7dd0
namespace f4m_1429c7dd0 {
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

extern Setting DAT_1436e5868;
void SettingDestructor_fPropModScaleWeapfMinRange();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfMinRange"
void InitGameSetting_fPropModScaleWeapfMinRange()
{
    GameSettingCollection::Register(&DAT_1436e5868, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfMinRange);
}
}   // namespace f4m_1429c7dd0

// @f4 0x1429c7e40
namespace f4m_1429c7e40 {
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

extern Setting DAT_1436e5928;
void SettingDestructor_fPropModScaleWeapfOutOfRangeDamageMult();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfOutOfRangeDamageMult"
void InitGameSetting_fPropModScaleWeapfOutOfRangeDamageMult()
{
    GameSettingCollection::Register(&DAT_1436e5928, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfOutOfRangeDamageMult);
}
}   // namespace f4m_1429c7e40

// @f4 0x1429c7eb0
namespace f4m_1429c7eb0 {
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

extern Setting DAT_1436e5838;
void SettingDestructor_fPropModScaleWeapfReach();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfReach"
void InitGameSetting_fPropModScaleWeapfReach()
{
    GameSettingCollection::Register(&DAT_1436e5838, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfReach);
}
}   // namespace f4m_1429c7eb0

// @f4 0x1429c7f20
namespace f4m_1429c7f20 {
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

extern Setting DAT_1436e5808;
void SettingDestructor_fPropModScaleWeapfReloadSpeed();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPropModScaleWeapfReloadSpeed"
void InitGameSetting_fPropModScaleWeapfReloadSpeed()
{
    GameSettingCollection::Register(&DAT_1436e5808, 1.0f);
    FUN_142936bcc(SettingDestructor_fPropModScaleWeapfReloadSpeed);
}
}   // namespace f4m_1429c7f20
