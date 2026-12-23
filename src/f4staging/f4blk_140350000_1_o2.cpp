// src/f4staging/f4blk_140350000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140351070
namespace f4m_140351070 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelRecoilMaxDegPerShot" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilMaxDegPerShotProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    if (data->aimModel)
        FUN_1402e4ec0(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.recoilMaxDegPerShot);
    return true;
}
}   // namespace f4m_140351070

// @f4 0x1403510d0
namespace f4m_1403510d0 {
struct AimModelData
{
    float minConeDegrees;
    float maxConeDegrees;
    float coneIncreasePerShot;
    float coneDecreasePerSecond;
    uint32_t coneDecreaseDelayMs;
    float coneSneakMultiplier;
    float recoilDiminishSpringForce;
    float recoilDiminishSightsMultiplier;
    float recoilMaxDegreesPerShot;
    float recoilMinDegreesPerShot;
    float recoilHipMultiplier;
    uint32_t recoilShotsForRunaway;
    float recoilArcDegrees;
    float recoilArcRotateDegrees;
    float coneIronSightsMultiplier;
    float baseStability;
};

struct AimModel
{
    void* dispatch;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint32_t formTail;
    AimModelData data;
};

struct Weapon;
struct WeaponAimData;
struct PropertyModifier;

AimModelData* FUN_1402e4dd0(AimModelData* settings);
AimModelData* FUN_1402e4ec0(AimModelData* settings, const AimModelData* source);
AimModel* FUN_14034f070(WeaponAimData* weapon);
float FUN_1402fbc50(const PropertyModifier* modifier, float current, float base, uint8_t rank);

void FUN_1403510d0(WeaponAimData* weapon, const PropertyModifier* modifier,
                   const Weapon* baseWeapon, uint8_t rank)
{
    AimModelData baseSettings;
    FUN_1402e4dd0(&baseSettings);
    if (baseWeapon)
    {
        const size_t aimModelOffset = 0x220;
        const unsigned char* storage = reinterpret_cast<const unsigned char*>(baseWeapon);
        AimModel* baseModel = *reinterpret_cast<AimModel* const*>(storage + aimModelOffset);
        if (baseModel)
            FUN_1402e4ec0(&baseSettings, &baseModel->data);
    }

    AimModel* model = FUN_14034f070(weapon);
    AimModelData settings;
    FUN_1402e4dd0(&settings);
    FUN_1402e4ec0(&settings, &model->data);
    settings.recoilMinDegreesPerShot = FUN_1402fbc50(modifier, settings.recoilMinDegreesPerShot,
                                                    baseSettings.recoilMinDegreesPerShot, rank);
    FUN_1402e4ec0(&model->data, &settings);
}
}   // namespace f4m_1403510d0

// @f4 0x140351190
namespace f4m_140351190 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelRecoilMinDegPerShot" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilMinDegPerShotProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    if (data->aimModel)
        FUN_1402e4ec0(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.recoilMinDegPerShot);
    return true;
}
}   // namespace f4m_140351190

// @f4 0x1403511f0
namespace f4m_1403511f0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* FUN_14034f070(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilHipMult" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilHipMultProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    FUN_1402e4dd0(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        FUN_1402e4ec0(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = FUN_14034f070(data);
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    FUN_1402e4ec0(&aimData, &aimModel->data);
    aimData.recoilHipMult = FUN_1402fbc50(mod, aimData.recoilHipMult, baseData.recoilHipMult, rank);
    FUN_1402e4ec0(&aimModel->data, &aimData);
}
}   // namespace f4m_1403511f0

// @f4 0x1403512b0
namespace f4m_1403512b0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelRecoilHipMult" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilHipMultProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    if (data->aimModel)
        FUN_1402e4ec0(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.recoilHipMult);
    return true;
}
}   // namespace f4m_1403512b0

// @f4 0x140351310
namespace f4m_140351310 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* FUN_14034f070(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to an integer value (set, multiply-add or add, scaled by rank).
unsigned int FUN_1402fbcc0(const BGSModPropertyMod* mod, unsigned int value, unsigned int baseValue, unsigned char rank);

// src: reasoned name. Setter of the "uAimModelRecoilShotsForRunaway" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilShotsForRunawayProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    FUN_1402e4dd0(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        FUN_1402e4ec0(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = FUN_14034f070(data);
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    FUN_1402e4ec0(&aimData, &aimModel->data);
    aimData.recoilShotsForRunaway = FUN_1402fbcc0(mod, aimData.recoilShotsForRunaway, baseData.recoilShotsForRunaway, rank);
    FUN_1402e4ec0(&aimModel->data, &aimData);
}
}   // namespace f4m_140351310

// @f4 0x1403513d0
namespace f4m_1403513d0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "uAimModelRecoilShotsForRunaway" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilShotsForRunawayProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    if (data->aimModel)
        FUN_1402e4ec0(&aimData, &data->aimModel->data);
    value->SetInt(aimData.recoilShotsForRunaway);
    return true;
}
}   // namespace f4m_1403513d0

// @f4 0x140351430
namespace f4m_140351430 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* FUN_14034f070(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilArcDeg" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilArcDegProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    FUN_1402e4dd0(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        FUN_1402e4ec0(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = FUN_14034f070(data);
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    FUN_1402e4ec0(&aimData, &aimModel->data);
    aimData.recoilArcDeg = FUN_1402fbc50(mod, aimData.recoilArcDeg, baseData.recoilArcDeg, rank);
    FUN_1402e4ec0(&aimModel->data, &aimData);
}
}   // namespace f4m_140351430

// @f4 0x1403514f0
namespace f4m_1403514f0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelRecoilArcDeg" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilArcDegProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    if (data->aimModel)
        FUN_1402e4ec0(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.recoilArcDeg);
    return true;
}
}   // namespace f4m_1403514f0

// @f4 0x140351550
namespace f4m_140351550 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* FUN_14034f070(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilArcRotateDeg" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilArcRotateDegProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    FUN_1402e4dd0(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        FUN_1402e4ec0(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = FUN_14034f070(data);
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    FUN_1402e4ec0(&aimData, &aimModel->data);
    aimData.recoilArcRotateDeg = FUN_1402fbc50(mod, aimData.recoilArcRotateDeg, baseData.recoilArcRotateDeg, rank);
    FUN_1402e4ec0(&aimModel->data, &aimData);
}
}   // namespace f4m_140351550

// @f4 0x140351610
namespace f4m_140351610 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelRecoilArcRotateDeg" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilArcRotateDegProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    if (data->aimModel)
        FUN_1402e4ec0(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.recoilArcRotateDeg);
    return true;
}
}   // namespace f4m_140351610

// @f4 0x140351670
namespace f4m_140351670 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* FUN_14034f070(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelConeIronSightsMultiplier" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelConeIronSightsMultiplierProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    FUN_1402e4dd0(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        FUN_1402e4ec0(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = FUN_14034f070(data);
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    FUN_1402e4ec0(&aimData, &aimModel->data);
    aimData.coneIronSightsMultiplier = FUN_1402fbc50(mod, aimData.coneIronSightsMultiplier, baseData.coneIronSightsMultiplier, rank);
    FUN_1402e4ec0(&aimModel->data, &aimData);
}
}   // namespace f4m_140351670

// @f4 0x140351730
namespace f4m_140351730 {
struct AimModelData
{
    float minConeDegrees;
    float maxConeDegrees;
    float coneIncreasePerShot;
    float coneDecreasePerSecond;
    uint32_t coneDecreaseDelayMs;
    float coneSneakMultiplier;
    float recoilDiminishSpringForce;
    float recoilDiminishSightsMultiplier;
    float recoilMaxDegreesPerShot;
    float recoilMinDegreesPerShot;
    float recoilHipMultiplier;
    uint32_t recoilShotsForRunaway;
    float recoilArcDegrees;
    float recoilArcRotateDegrees;
    float coneIronSightsMultiplier;
    float baseStability;
};

// Field names and offsets follow CommonLibF4's BGSAimModel and TESObjectWEAP::InstanceData.
struct AimModel
{
    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint32_t formTail;
    AimModelData data;
};

struct SoundDescriptor;
struct BlockBashData;
struct ImpactDataSet;
struct LeveledItem;
struct Ammo;
struct EquipSlot;
struct Spell;
struct KeywordForm;

struct WeaponInstanceData
{
    void* vtable;
    uint32_t referenceCount;
    uint32_t instanceFlags;
    SoundDescriptor* attackSound;
    SoundDescriptor* attackSound2D;
    SoundDescriptor* attackLoop;
    SoundDescriptor* attackFailSound;
    SoundDescriptor* idleSound;
    SoundDescriptor* equipSound;
    SoundDescriptor* unequipSound;
    SoundDescriptor* fastEquipSound;
    BlockBashData* blockBashData;
    ImpactDataSet* impactDataSet;
    LeveledItem* npcAddAmmoList;
    Ammo* ammo;
    EquipSlot* equipSlot;
    Spell* effect;
    KeywordForm* keywords;
    AimModel* aimModel;
};

struct AimModelQueryResult
{
    uint32_t status;
    uint32_t flags;
    float coneIronSightsMultiplier;
};

AimModelData* FUN_1402e4dd0(AimModelData* settings);
AimModelData* FUN_1402e4ec0(AimModelData* settings, const AimModelData* overrides);

bool FUN_140351730(const WeaponInstanceData* weapon, AimModelQueryResult* result)
{
    AimModelData settings;
    FUN_1402e4dd0(&settings);
    if (weapon->aimModel)
        FUN_1402e4ec0(&settings, &weapon->aimModel->data);

    result->status = 0;
    result->coneIronSightsMultiplier = settings.coneIronSightsMultiplier;
    return true;
}
}   // namespace f4m_140351730

// @f4 0x140351790
namespace f4m_140351790 {
extern "C" void FUN_1402e4dd0(void* self);
extern "C" void FUN_1402e4ec0(void* dst, void* src);
extern "C" void* FUN_14034f070(void* self);
extern "C" float FUN_1402fbc50(void* self, float a, float b, uint8_t c);

struct Cls_140351790 {
    uint8_t unk00[0x220];
    void* unk220;
};

extern "C" void FUN_140351790(Cls_140351790* self, void* a2, Cls_140351790* a3, uint8_t a4)
{
    uint8_t buf60[0x40];
    uint8_t buf20[0x40];
    FUN_1402e4dd0(buf60);
    if (a3 != nullptr) {
        void* p = a3->unk220;
        if (p != nullptr) {
            FUN_1402e4ec0(buf60, reinterpret_cast<uint8_t*>(p) + 0x20);
        }
    }
    void* rbx = FUN_14034f070(self);
    FUN_1402e4dd0(buf20);
    FUN_1402e4ec0(buf20, reinterpret_cast<uint8_t*>(rbx) + 0x20);
    float f1 = *reinterpret_cast<float*>(buf60 + 0x3c);
    float f2 = *reinterpret_cast<float*>(buf20 + 0x3c);
    float r = FUN_1402fbc50(a2, f2, f1, a4);
    *reinterpret_cast<float*>(buf20 + 0x3c) = r;
    FUN_1402e4ec0(reinterpret_cast<uint8_t*>(rbx) + 0x20, buf20);
}
}   // namespace f4m_140351790

// @f4 0x140351850
namespace f4m_140351850 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelBaseStability" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelBaseStabilityProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    if (data->aimModel)
        FUN_1402e4ec0(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.baseStability);
    return true;
}
}   // namespace f4m_140351850

// @f4 0x1403518b0
namespace f4m_1403518b0 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    TESForm* zoomData;  // +0x90
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "pzZoomData" weapon instance property (the string sits next to it in the property table).
bool GetWeaponZoomDataProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->zoomData ? data->zoomData->formID : 0);
    return true;
}
}   // namespace f4m_1403518b0

// @f4 0x1403518e0
namespace f4m_1403518e0 {
void FUN_140309ec0(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class ScaleBlock140309e40
{
public:
    ScaleBlock140309e40() throw();
    ~ScaleBlock140309e40() throw() { FUN_140309ec0(this); }

    float fovMult;              // +0x00
    unsigned int overlay;       // +0x04
    unsigned int imageSpaceID;  // +0x08
    float cameraOffsetX;        // +0x0c
    float cameraOffsetY;        // +0x10
    float cameraOffsetZ;        // +0x14
};

// Copies one zoom data record into another.
ScaleBlock140309e40* FUN_140309e90(ScaleBlock140309e40* zoomData, const ScaleBlock140309e40* other) throw();

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    ScaleBlock140309e40 data;   // +0x20
};

class TESObjectWEAP
{
public:
    char m_pad[0x228];
    BGSZoomData* zoomData;  // +0x228
};

class TBO_InstanceData;
class BGSModPropertyMod;

// Returns the instance's own zoom data, cloning the shared one first when needed.
BGSZoomData* FUN_14034eb20(TBO_InstanceData* data) throw();

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank) throw();

// src: reasoned name. Setter of the "fZoomDataFOVMult" weapon instance property (the string sits next to it
// in the property table): mods the instance's zoom FOV multiplier, using the base weapon's zoom data for multiplied mods.
void SetWeaponZoomDataFOVMultProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    ScaleBlock140309e40 baseData;
    if (baseWeapon && baseWeapon->zoomData)
        FUN_140309e90(&baseData, &baseWeapon->zoomData->data);
    BGSZoomData* zoomData = FUN_14034eb20(data);
    zoomData->data.fovMult = FUN_1402fbc50(mod, zoomData->data.fovMult, baseData.fovMult, rank);
}
}   // namespace f4m_1403518e0

// @f4 0x140351980
namespace f4m_140351980 {
// A temporary scale block (name bound in the shared symbol map).
struct ScaleBlock140309e40 {
    ScaleBlock140309e40();
    float scale;       // 00
    char pad04[0x1c];
};
// Its destructor.
void FUN_140309ec0(ScaleBlock140309e40* block);

struct ScaleSource140351980 {
    char pad00[0x20];
    float scale;  // 20
};

struct ScaleResult140351980 {
    void SetFloat(float value)
    {
        type = 0;
        scale = value;
    }

    uint32_t type;  // 00
    char pad04[4];
    float scale;    // 08
};

struct Object140351980 {
    char pad00[0x90];
    ScaleSource140351980* scaleSource;  // 90

    bool FUN_140351980(ScaleResult140351980* result);
};

// The object's scale: from its scale source, or from a default scale block.
bool Object140351980::FUN_140351980(ScaleResult140351980* result)
{
    ScaleSource140351980* source = scaleSource;
    if (source != NULL)
    {
        result->SetFloat(source->scale);
        return true;
    }
    ScaleBlock140309e40 block;
    result->SetFloat(block.scale);
    FUN_140309ec0(&block);
    return true;
}
}   // namespace f4m_140351980

// @f4 0x1403519e0
namespace f4m_1403519e0 {
extern bool FUN_1402fbdb0(void* stream, bool value, unsigned int mode, void* context);

void FUN_1403519e0(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 21;
    if (FUN_1402fbdb0(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_1403519e0

// @f4 0x140351a30
namespace f4m_140351a30 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 21 = has scope
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bHasScope" weapon instance property (the string sits next to it in the property table).
bool GetWeaponHasScopeProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x200000) != 0);
    return true;
}
}   // namespace f4m_140351a30

// @f4 0x140351a50
namespace f4m_140351a50 {
class BGSProjectile;

// Firing settings of a weapon instance (0x30 bytes).
struct WeaponFiringData
{
    BGSProjectile* projectileOverride;   // +0x00
    float fireSeconds;                   // +0x08
    float firingRumbleLeftMotorStrength; // +0x0c
    float firingRumbleRightMotorStrength;// +0x10
    float firingRumbleDuration;          // +0x14
    float reloadSpeed;                   // +0x18
    float boltChargeSeconds;             // +0x1c
    float sightedTransitionSeconds;      // +0x20
    unsigned int rumblePeriodMs;         // +0x24
    unsigned int overrideDamage;         // +0x28
    unsigned char numProjectiles;        // +0x2c
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    WeaponFiringData* firingData;  // +0x98
};


// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// Returns the instance's own firing data, creating it with the defaults first when needed.
WeaponFiringData* FUN_14034f160(TBO_InstanceData* data);

// src: reasoned name. Setter of the "fFireSeconds" weapon instance property (the string sits next to it
// in the property table): mods the instance's fire time, using the base object's for multiplied mods.
void SetWeaponFireSecondsProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseValue = 0.0f;
    if (baseObject)
    {
        WeaponFiringData* baseFiring = baseObject->GetBaseInstanceData()->firingData;
        if (baseFiring)
        {
            WeaponFiringData firing = *baseFiring;
            baseValue = firing.fireSeconds;
        }
    }
    WeaponFiringData* firing = FUN_14034f160(data);
    firing->fireSeconds = FUN_1402fbc50(mod, firing->fireSeconds, baseValue, rank);
}
}   // namespace f4m_140351a50

// @f4 0x140351b10
namespace f4m_140351b10 {
// Firing settings an instance gets when a mod sets its fire time.
struct WeaponFiringData
{
    char m_pad[0x8];
    float fireSeconds;  // +0x08
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    WeaponFiringData* firingData;  // +0x98
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fFireSeconds" weapon instance property (the string sits next to it
// in the property table): 0 when the instance has no firing data.
bool GetWeaponFireSecondsProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->firingData ? data->firingData->fireSeconds : 0.0f);
    return true;
}
}   // namespace f4m_140351b10

// @f4 0x140351b50
namespace f4m_140351b50 {
class BGSProjectile;

// Firing settings of a weapon instance (0x30 bytes).
struct WeaponFiringData
{
    BGSProjectile* projectileOverride;   // +0x00
    float fireSeconds;                   // +0x08
    float firingRumbleLeftMotorStrength; // +0x0c
    float firingRumbleRightMotorStrength;// +0x10
    float firingRumbleDuration;          // +0x14
    float reloadSpeed;                   // +0x18
    float boltChargeSeconds;             // +0x1c
    float sightedTransitionSeconds;      // +0x20
    unsigned int rumblePeriodMs;         // +0x24
    unsigned int overrideDamage;         // +0x28
    unsigned char numProjectiles;        // +0x2c
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    WeaponFiringData* firingData;  // +0x98
};


// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// Returns the instance's own firing data, creating it with the defaults first when needed.
WeaponFiringData* FUN_14034f160(TBO_InstanceData* data);

// Default sighted transition time (0.25 s), used when the base object has no firing data.
extern const float DAT_142c5fdb0;

// src: reasoned name. Setter of the "fSightedTransitionSeconds" weapon instance property (the string sits next to it
// in the property table): mods the instance's sighted transition time, using the base object's for multiplied mods.
void SetWeaponSightedTransitionSecondsProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseValue = DAT_142c5fdb0;
    if (baseObject)
    {
        WeaponFiringData* baseFiring = baseObject->GetBaseInstanceData()->firingData;
        if (baseFiring)
        {
            WeaponFiringData firing = *baseFiring;
            baseValue = firing.sightedTransitionSeconds;
        }
    }
    WeaponFiringData* firing = FUN_14034f160(data);
    firing->sightedTransitionSeconds = FUN_1402fbc50(mod, firing->sightedTransitionSeconds, baseValue, rank);
}
}   // namespace f4m_140351b50

// @f4 0x140351c10
namespace f4m_140351c10 {
// Firing settings of a weapon instance (fire time, sighted transition time).
struct WeaponFiringData
{
    char m_pad[0x20];
    float sightedTransitionSeconds;  // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    WeaponFiringData* firingData;  // +0x98
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fSightedTransitionSeconds" weapon instance property (the string sits next to it
// in the property table): 0 when the instance has no firing data.
bool GetWeaponSightedTransitionSecondsProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->firingData ? data->firingData->sightedTransitionSeconds : 0.0f);
    return true;
}
}   // namespace f4m_140351c10

// @f4 0x140351c50
namespace f4m_140351c50 {
class BGSProjectile;

// Firing settings of a weapon instance (0x30 bytes).
struct WeaponFiringData
{
    BGSProjectile* projectileOverride;   // +0x00
    float fireSeconds;                   // +0x08
    float firingRumbleLeftMotorStrength; // +0x0c
    float firingRumbleRightMotorStrength;// +0x10
    float firingRumbleDuration;          // +0x14
    float reloadSpeed;                   // +0x18
    float boltChargeSeconds;             // +0x1c
    float sightedTransitionSeconds;      // +0x20
    unsigned int rumblePeriodMs;         // +0x24
    unsigned int overrideDamage;         // +0x28
    unsigned char numProjectiles;        // +0x2c
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    WeaponFiringData* firingData;  // +0x98
};


// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class BGSModPropertyMod;

// Applies one property mod to an integer value (set, multiply-add or add, scaled by rank).
unsigned int FUN_1402fbcc0(const BGSModPropertyMod* mod, unsigned int value, unsigned int baseValue, unsigned char rank);

// Returns the instance's own firing data, creating it with the defaults first when needed.
WeaponFiringData* FUN_14034f160(TBO_InstanceData* data);

// src: reasoned name. Setter of the "uNumProjectiles" weapon instance property (the string sits next to it
// in the property table): mods the instance's projectile count, using the base object's for multiplied mods.
void SetWeaponNumProjectilesProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    unsigned char baseValue = 1;
    if (baseObject)
    {
        WeaponFiringData* baseFiring = baseObject->GetBaseInstanceData()->firingData;
        if (baseFiring)
        {
            WeaponFiringData firing = *baseFiring;
            baseValue = firing.numProjectiles;
        }
    }
    WeaponFiringData* firing = FUN_14034f160(data);
    firing->numProjectiles = (unsigned char)FUN_1402fbcc0(mod, firing->numProjectiles, baseValue, rank);
}
}   // namespace f4m_140351c50

// @f4 0x140351d10
namespace f4m_140351d10 {
// Firing settings of a weapon instance (fire time, projectile count).
struct WeaponFiringData
{
    char m_pad[0x2c];
    unsigned char numProjectiles;  // +0x2c
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    WeaponFiringData* firingData;  // +0x98
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "uNumProjectiles" weapon instance property (the string sits next to it
// in the property table): 0 when the instance has no firing data.
bool GetWeaponNumProjectilesProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->firingData ? data->firingData->numProjectiles : 0);
    return true;
}
}   // namespace f4m_140351d10

// @f4 0x140351d40
namespace f4m_140351d40 {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x10];
    BGSSoundDescriptorForm* attackSound;  // +0x10
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psAttackSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponAttackSoundProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->attackSound = mod->value.form;
}
}   // namespace f4m_140351d40

// @f4 0x140351d60
namespace f4m_140351d60 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x10];
    TESForm* attackSound;  // +0x10
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psAttackSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackSoundProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->attackSound ? data->attackSound->formID : 0);
    return true;
}
}   // namespace f4m_140351d60

// @f4 0x140351d90
namespace f4m_140351d90 {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x18];
    BGSSoundDescriptorForm* attackSound2D;  // +0x18
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psAttackSound2D" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponAttackSound2DProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->attackSound2D = mod->value.form;
}
}   // namespace f4m_140351d90

// @f4 0x140351db0
namespace f4m_140351db0 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x18];
    TESForm* attackSound2D;  // +0x18
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psAttackSound2D" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackSound2DProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->attackSound2D ? data->attackSound2D->formID : 0);
    return true;
}
}   // namespace f4m_140351db0

// @f4 0x140351de0
namespace f4m_140351de0 {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x20];
    BGSSoundDescriptorForm* attackLoop;  // +0x20
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psAttackLoop" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponAttackLoopProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->attackLoop = mod->value.form;
}
}   // namespace f4m_140351de0

// @f4 0x140351e00
namespace f4m_140351e00 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x20];
    TESForm* attackLoop;  // +0x20
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psAttackLoop" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackLoopProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->attackLoop ? data->attackLoop->formID : 0);
    return true;
}
}   // namespace f4m_140351e00

// @f4 0x140351e30
namespace f4m_140351e30 {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x28];
    BGSSoundDescriptorForm* attackFailSound;  // +0x28
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psAttackFailSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponAttackFailSoundProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->attackFailSound = mod->value.form;
}
}   // namespace f4m_140351e30

// @f4 0x140351e50
namespace f4m_140351e50 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x28];
    TESForm* attackFailSound;  // +0x28
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psAttackFailSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackFailSoundProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->attackFailSound ? data->attackFailSound->formID : 0);
    return true;
}
}   // namespace f4m_140351e50

// @f4 0x140351e80
namespace f4m_140351e80 {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x30];
    BGSSoundDescriptorForm* idleSound;  // +0x30
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psIdleSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponIdleSoundProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->idleSound = mod->value.form;
}
}   // namespace f4m_140351e80

// @f4 0x140351ea0
namespace f4m_140351ea0 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x30];
    TESForm* idleSound;  // +0x30
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psIdleSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponIdleSoundProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->idleSound ? data->idleSound->formID : 0);
    return true;
}
}   // namespace f4m_140351ea0

// @f4 0x140351ed0
namespace f4m_140351ed0 {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x38];
    BGSSoundDescriptorForm* equipSound;  // +0x38
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psEquipSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponEquipSoundProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->equipSound = mod->value.form;
}
}   // namespace f4m_140351ed0

// @f4 0x140351ef0
namespace f4m_140351ef0 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x38];
    TESForm* equipSound;  // +0x38
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psEquipSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponEquipSoundProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->equipSound ? data->equipSound->formID : 0);
    return true;
}
}   // namespace f4m_140351ef0

// @f4 0x140351f20
namespace f4m_140351f20 {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x40];
    BGSSoundDescriptorForm* unEquipSound;  // +0x40
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psUnEquipSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponUnEquipSoundProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->unEquipSound = mod->value.form;
}
}   // namespace f4m_140351f20

// @f4 0x140351f40
namespace f4m_140351f40 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x40];
    TESForm* unEquipSound;  // +0x40
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psUnEquipSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponUnEquipSoundProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->unEquipSound ? data->unEquipSound->formID : 0);
    return true;
}
}   // namespace f4m_140351f40

// @f4 0x140351f70
namespace f4m_140351f70 {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x48];
    BGSSoundDescriptorForm* fastEquipSound;  // +0x48
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psFastEquipSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponFastEquipSoundProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->fastEquipSound = mod->value.form;
}
}   // namespace f4m_140351f70

// @f4 0x140351f90
namespace f4m_140351f90 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x48];
    TESForm* fastEquipSound;  // +0x48
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psFastEquipSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponFastEquipSoundProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->fastEquipSound ? data->fastEquipSound->formID : 0);
    return true;
}
}   // namespace f4m_140351f90

// @f4 0x140351fc0
namespace f4m_140351fc0 {
class TESBoundObject;
class BGSImpactDataSet;

class TBO_InstanceData
{
public:
    char m_pad[0x58];
    BGSImpactDataSet* impactDataSet;  // +0x58
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSImpactDataSet* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "piImpactDataSet" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponImpactDataSetProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->impactDataSet = mod->value.form;
}
}   // namespace f4m_140351fc0

// @f4 0x140351fe0
namespace f4m_140351fe0 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x58];
    TESForm* impactDataSet;  // +0x58
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "piImpactDataSet" weapon instance property (the string sits next to it in the property table).
bool GetWeaponImpactDataSetProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->impactDataSet ? data->impactDataSet->formID : 0);
    return true;
}
}   // namespace f4m_140351fe0
