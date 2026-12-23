// src/f4staging/f4blk_140df0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140df6010
namespace f4m_140df6010 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140df6010(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140df6010

// @f4 0x140df6060
namespace f4m_140df6060 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140df6060 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140df6060 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140df6060* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140df6060* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140df6060(void* context, Entry140df6060** item)
{
    EntryManager140df6060* manager = DAT_1458cd0a0;
    Entry140df6060* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140df6060

// @f4 0x140df60e0
namespace f4m_140df60e0 {
struct Object;
struct Owner;
Owner* FUN_140df96a0(Object* object);
void FUN_140dfc410(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140df60e0(Object* object)
{
    FUN_140dfc410(FUN_140df96a0(object), object);
}
}   // namespace f4m_140df60e0

// @f4 0x140df6110
namespace f4m_140df6110 {
struct Object;
struct Owner;
Owner* FUN_140df96a0(Object* object);
void FUN_140dfc6a0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140df6110(Object* object)
{
    FUN_140dfc6a0(FUN_140df96a0(object), object);
}
}   // namespace f4m_140df6110

// @f4 0x140df6140
namespace f4m_140df6140 {
struct ActorValueInfo;

// Actor values exposed by the actor-value singleton. // src: PDB 1.10.155
struct ActorValue
{
    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* pAGGRESSION;
    ActorValueInfo* pAGILITY;
    ActorValueInfo* pAIM_STABILITY;
    ActorValueInfo* pALCHEMY;
    ActorValueInfo* pANIMATION_MULT;
    ActorValueInfo* pARMOR_PERKS;
    ActorValueInfo* pASSISTANCE;
    ActorValueInfo* pATTACK_DAMAGE_MULT;
    ActorValueInfo* pBLINDNESS;
    ActorValueInfo* pBLOCK;
    ActorValueInfo* pBLOODY_MESS;
    ActorValueInfo* pBOW_SPEED_BONUS;
    ActorValueInfo* pBOW_STAGGER_BONUS;
    ActorValueInfo* pBRAIN_CONDITION;
    ActorValueInfo* pCARRY_WEIGHT;
    ActorValueInfo* pCHARISMA;
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
    ActorValueInfo* pCONFIDENCE;
    ActorValueInfo* pCRITICAL_CHANCE;
    ActorValueInfo* pDAMAGE_RESISTANCE;
    ActorValueInfo* pDEAFNESS;
    ActorValueInfo* pENCHANTING;
    ActorValueInfo* pENDURANCE;
    ActorValueInfo* pENDURANCE_CONDITION;
    ActorValueInfo* pEXPERIENCE;
    ActorValueInfo* pHEALTH;
    ActorValueInfo* pHEAL_RATE_MULT;
    ActorValueInfo* pIDLE_CHATTER_TIME_MIN;
    ActorValueInfo* pIDLE_CHATTER_TIME_MAX;
    ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
    ActorValueInfo* pINTELLIGENCE;
    ActorValueInfo* pINVISIBILITY;
    ActorValueInfo* pKARMA;
    ActorValueInfo* pLEFT_ATTACK_CONDITION;
    ActorValueInfo* pLEFT_ITEM_CHARGE;
    ActorValueInfo* pLEFT_MOBILITY_CONDITION;
    ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;
    ActorValueInfo* pLOCKPICKING;
    ActorValueInfo* pLUCK;
    ActorValueInfo* pMASS;
    ActorValueInfo* pMELEE_DAMAGE;
    ActorValueInfo* pMORALITY;
    ActorValueInfo* pMOVEMENT_NOISE_MULT;
    ActorValueInfo* pNIGHT_EYE_BONUS;
    ActorValueInfo* pPERCEPTION;
    ActorValueInfo* pPERCEPTION_CONDITION;
    ActorValueInfo* pPICKPOCKET;
    ActorValueInfo* pPOISON_RESISTANCE;
    ActorValueInfo* pPOWER_ARMOR_BATTERY;
    ActorValueInfo* pPOWER_ARMOR_HEAD_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_TORSO_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_LEG_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_LEG_CONDITION;
    ActorValueInfo* pRAD_HEALTH_MAX;
    ActorValueInfo* pRADS;
    ActorValueInfo* pFATIGUE_AP_MAX;
    ActorValueInfo* pFATIGUE;
    ActorValueInfo* pREFLECT_DAMAGE;
    ActorValueInfo* pRESTORE_CONDITION_RATE;
    ActorValueInfo* pRIGHT_ATTACK_CONDITION;
    ActorValueInfo* pRIGHT_ITEM_CHARGE;
    ActorValueInfo* pRIGHT_MOBILITY_CONDITION;
    ActorValueInfo* pROTATION_SPEED_CONDITION;
    ActorValueInfo* pSHIELD_PERKS;
    ActorValueInfo* pSHOUT_RECOVERY_MULT;
    ActorValueInfo* pSNEAK;
    ActorValueInfo* pSPEECHCRAFT;
    ActorValueInfo* pSPEED_MULT;
    ActorValueInfo* pSTAMINA;
};

extern "C" ActorValue* FUN_14006b1f0(); // src: PDB 1.10.155 - QInstance

// Damage flags cached by the current AI process. // src: PDB 1.10.155
struct CachedValues
{
    unsigned char pad0[0x2c];
    union
    {
        unsigned int iFlags; // +0x2c
        unsigned char flagBytes[4];
    };
};

// src: PDB 1.10.155
struct AIProcess
{
    unsigned char pad0[0x58];
    CachedValues* pCachedValues; // +0x58
};

// src: PDB 1.10.155
struct ActorValueOwner
{
    virtual void slot0();
    virtual float GetActorValue(const ActorValueInfo* arInfo); // src: PDB 1.10.155
    virtual float GetPermanentActorValue(const ActorValueInfo* arInfo); // src: PDB 1.10.155
};

// src: PDB 1.10.155
struct Actor
{
    unsigned char pad0[0x58];
    ActorValueOwner actorValueOwner; // +0x58
    unsigned char pad1[0x2a0];
    AIProcess* pCurrentProcess; // +0x300
};

// Actor::IsActorValueDamaged // src: PDB 1.10.155
bool FUN_140df6140(Actor* apActor, const ActorValueInfo* arInfo)
{
    bool damaged = false;
    if (apActor->pCurrentProcess != nullptr)
    {
        if (arInfo == FUN_14006b1f0()->pHEALTH)
        {
            CachedValues* cached = apActor->pCurrentProcess->pCachedValues;
            if (cached == nullptr)
                goto noCachedValues;
            return ((cached->iFlags >> 0x15) & 1) ? true : false;
        }
        if (arInfo == FUN_14006b1f0()->pACTION_POINTS)
        {
            CachedValues* cached = apActor->pCurrentProcess->pCachedValues;
            if (cached == nullptr)
                goto noCachedValues;
            return ((cached->iFlags >> 0x16) & 1) ? true : false;
        }
        if (arInfo == FUN_14006b1f0()->pSTAMINA)
        {
            CachedValues* cached = apActor->pCurrentProcess->pCachedValues;
            if (cached == nullptr)
                goto noCachedValues;
            return ((cached->iFlags >> 0x17) & 1) ? true : false;
        }
        if (arInfo == FUN_14006b1f0()->pRADS)
        {
            CachedValues* cached = apActor->pCurrentProcess->pCachedValues;
            if (cached != nullptr)
                return (cached->flagBytes[3] & 1) ? true : false;
        }
        else
        {
            goto floatValues;
        }
    noCachedValues:
        return false;
    floatValues:
        float current = apActor->actorValueOwner.GetActorValue(arInfo);
        float permanent = apActor->actorValueOwner.GetPermanentActorValue(arInfo);
        damaged = (permanent > current) ? true : false;
    }
    return damaged;
}
}   // namespace f4m_140df6140

// @f4 0x140df6450
namespace f4m_140df6450 {
// src: PC_PDB_2019 0x140df6450 (declaration types; members are read and written at byte offsets)

class ActorValueInfo;

class ActorValue {
public:
    uint8_t unk000[0x240];
    ActorValueInfo* stamina;  // 240
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class Data140df6450 {
public:
    uint8_t unk00[0x2c];
    uint32_t unk2c_0 : 22;      // 2C
    uint32_t regenAP : 1;       // 2C bit 22
    uint32_t regenStamina : 1;  // 2C bit 23
    uint32_t regenRads : 1;     // 2C bit 24
    uint32_t unk2c_25 : 7;
};

class Process140df6450 {
public:
    uint8_t unk00[0x58];
    Data140df6450* data;  // 58

    bool GetRegenStamina() const { return data ? data->regenStamina : false; }
};

class ActorState140df6450 {
public:
    virtual ~ActorState140df6450();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool UnkF8();  // F8
};

class Settings140df6450 {
public:
    uint8_t unk000[0x1a5];
    bool unk1a5;  // 1A5
};

class Actor;
extern Actor* DAT_1459d6fd0;
extern Settings140df6450* DAT_1458ceb28;

class Actor {
public:
    void RestoreStamina(float delta);
    bool UpdateRegenDelay(const ActorValueInfo& info, float delta);
    void HandleRestoreActorValue(const ActorValueInfo& info, float delta);
    bool IsOnMount() const;

    uint8_t unk000[0x128];
    ActorState140df6450 actorState;  // 128
    uint8_t unk130[0x300 - 0x130];
    Process140df6450* currentProcess;  // 300
};

void Actor::RestoreStamina(float delta)
{
    bool delayed = UpdateRegenDelay(*BSTSingletonImplicit<ActorValue>::QInstance().stamina, delta);
    if (currentProcess && currentProcess->GetRegenStamina() && !delayed) {
        if (!actorState.UnkF8() || IsOnMount()) {
            if (this != DAT_1459d6fd0 || !DAT_1458ceb28->unk1a5) {
                HandleRestoreActorValue(*BSTSingletonImplicit<ActorValue>::QInstance().stamina, delta);
            }
        }
    }
}
}   // namespace f4m_140df6450

// @f4 0x140df6500
namespace f4m_140df6500 {
// src: PC_PDB_2019 0x140df6500 (declaration types; members are read and written at byte offsets)

class ActorValueInfo;

class ActorValue {
public:
    uint8_t unk000[0x8];
    ActorValueInfo* actionPoints;  // 08
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class Data140df6500 {
public:
    uint8_t unk00[0x2c];
    uint32_t unk2c_0 : 22;      // 2C
    uint32_t regenAP : 1;       // 2C bit 22
    uint32_t regenStamina : 1;  // 2C bit 23
    uint32_t regenRads : 1;     // 2C bit 24
    uint32_t unk2c_25 : 7;
};

class Process140df6500 {
public:
    uint8_t unk00[0x58];
    Data140df6500* data;  // 58

    bool GetRegenAP() const { return data ? data->regenAP : false; }
};

class ActorValueOwner140df6500 {
public:
    virtual ~ActorValueOwner140df6500();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void RestoreActorValue(const ActorValueInfo& info, float amount);  // 40
};

class Actor {
public:
    void RestoreActionPoints(float delta);
    bool UpdateRegenDelay(const ActorValueInfo& info, float delta);
    float GetRestoreActorValueRate(const ActorValueInfo& info);

    uint8_t unk000[0x58];
    ActorValueOwner140df6500 actorValueOwner;  // 58
    uint8_t unk060[0x300 - 0x60];
    Process140df6500* currentProcess;  // 300
};

void Actor::RestoreActionPoints(float delta)
{
    // Q14: the delay check takes the value through a named reference (keeps the process pointer in rcx)
    const ActorValueInfo& delayInfo = *BSTSingletonImplicit<ActorValue>::QInstance().actionPoints;
    bool delayed = UpdateRegenDelay(delayInfo, delta);
    if (currentProcess && currentProcess->GetRegenAP() && !delayed) {
        const ActorValueInfo& info = *BSTSingletonImplicit<ActorValue>::QInstance().actionPoints;
        float rate = GetRestoreActorValueRate(info);
        if (rate > 0.0f) {
            actorValueOwner.RestoreActorValue(info, rate * delta);
        }
    }
}
}   // namespace f4m_140df6500

// @f4 0x140df65a0
namespace f4m_140df65a0 {
// src: PC_PDB_2019 0x140df65a0 (declaration types; members are read and written at byte offsets)

class ActorValueInfo;

class ActorValue {
public:
    uint8_t unk000[0x1d0];
    ActorValueInfo* rads;  // 1D0
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class Data140df65a0 {
public:
    uint8_t unk00[0x2c];
    uint32_t unk2c_0 : 22;      // 2C
    uint32_t regenAP : 1;       // 2C bit 22
    uint32_t regenStamina : 1;  // 2C bit 23
    uint32_t regenRads : 1;     // 2C bit 24
    uint32_t unk2c_25 : 7;
};

class Process140df65a0 {
public:
    uint8_t unk00[0x58];
    Data140df65a0* data;  // 58

    bool GetRegenRads() const { return data ? data->regenRads : false; }
};

class ActorValueOwner140df65a0 {
public:
    virtual ~ActorValueOwner140df65a0();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void RestoreActorValue(const ActorValueInfo& info, float amount);  // 40
};

class Actor {
public:
    void RestoreRads(float delta);
    bool UpdateRegenDelay(const ActorValueInfo& info, float delta);
    float GetRestoreActorValueRate(const ActorValueInfo& info);

    uint8_t unk000[0x58];
    ActorValueOwner140df65a0 actorValueOwner;  // 58
    uint8_t unk060[0x300 - 0x60];
    Process140df65a0* currentProcess;  // 300
};

void Actor::RestoreRads(float delta)
{
    // Q14: the delay check takes the value through a named reference (keeps the process pointer in rcx)
    const ActorValueInfo& delayInfo = *BSTSingletonImplicit<ActorValue>::QInstance().rads;
    bool delayed = UpdateRegenDelay(delayInfo, delta);
    if (currentProcess && currentProcess->GetRegenRads() && !delayed) {
        const ActorValueInfo& info = *BSTSingletonImplicit<ActorValue>::QInstance().rads;
        float rate = GetRestoreActorValueRate(info);
        if (rate > 0.0f) {
            actorValueOwner.RestoreActorValue(info, rate * delta);
        }
    }
}
}   // namespace f4m_140df65a0

// @f4 0x140df6670
namespace f4m_140df6670 {
struct Target;

class Effect {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Apply(Target* target, float amount);
};

struct EffectOwner {
    void FUN_140df6670(Target* target, float scale);
    float FUN_140df66c0(Target* target, float scale);

    uint8_t unk00[0x58];
    Effect effect;
};

// Applies the scaled strength when positive.
void EffectOwner::FUN_140df6670(Target* target, float scale) {
    float strength = FUN_140df66c0(target, scale);
    if (strength > 0.0f) {
        effect.Apply(target, strength * scale);
    }
}
}   // namespace f4m_140df6670

// @f4 0x140df6b20
namespace f4m_140df6b20 {
class ActorValueInfo;

class AIProcess {
public:
    float GetRegenDelay(const ActorValueInfo& arInfo) const;
    void UpdateRegenDelay(const ActorValueInfo& arInfo, float afDelay);
};

class Actor {
public:
    virtual ~Actor();

    bool UpdateRegenDelay(const ActorValueInfo& arInfo, float afSecondsElapsed);

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    void* pUnknown208;
    void* pUnknown210;
    void* pUnknown218;
    void* pUnknown220;
    void* pUnknown228;
    void* pUnknown230;
    void* pUnknown238;
    void* pUnknown240;
    void* pUnknown248;
    void* pUnknown250;
    void* pUnknown258;
    void* pUnknown260;
    void* pUnknown268;
    void* pUnknown270;
    void* pUnknown278;
    void* pUnknown280;
    void* pUnknown288;
    void* pUnknown290;
    void* pUnknown298;
    void* pUnknown2A0;
    void* pUnknown2A8;
    void* pUnknown2B0;
    void* pUnknown2B8;
    void* pUnknown2C0;
    void* pUnknown2C8;
    void* pUnknown2D0;
    void* pUnknown2D8;
    void* pUnknown2E0;
    void* pUnknown2E8;
    void* pUnknown2F0;
    void* pUnknown2F8;
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140df6b20
bool Actor::UpdateRegenDelay(const ActorValueInfo& arInfo, float afSecondsElapsed) {
    if (pCurrentProcess) {
        float fDelay = pCurrentProcess->GetRegenDelay(arInfo);
        if (fDelay > 0.0f) {
            fDelay -= afSecondsElapsed;
            if (!(fDelay >= 0.0f)) {
                fDelay = 0.0f;
            }
            pCurrentProcess->UpdateRegenDelay(arInfo, fDelay);
            const bool bStillDelayed = fDelay > 0.0f;
            return bStillDelayed;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_140df6b20

// @f4 0x140df6bc0
namespace f4m_140df6bc0 {
class PlayerCharacter
{
public:
    void CheckOverEncumbered(bool abOverEncumbered);
};

class Actor
{
public:
    static void InventoryWeightModified(Actor* apActor, float afOriginalValue, float afNewValue);
    void ForceUpdateCachedMovementType();
    float GetMaxCarryWeight();
};

struct GameSettings_145a73360
{
    char pad00[0x360];
    uint32_t flags;                     // 0x360
    bool IsMovementTypeCached() const { return ((flags >> 1) & 1) == 1; }
};

extern GameSettings_145a73360* DAT_145a73360;
extern Actor* DAT_1459d6fd0;            // player
extern PlayerCharacter* DAT_145aa4388;  // player singleton

// src: PC_PDB_2019 0x140df6bc0
void Actor::InventoryWeightModified(Actor* apActor, float afOriginalValue, float afNewValue)
{
    if (!DAT_145a73360->IsMovementTypeCached())
        apActor->ForceUpdateCachedMovementType();
    if (apActor == DAT_1459d6fd0 && afNewValue > afOriginalValue)
    {
        uint32_t carryWeight = (uint32_t)apActor->GetMaxCarryWeight();
        if ((uint32_t)afOriginalValue <= carryWeight && (uint32_t)afNewValue > carryWeight)
            DAT_145aa4388->CheckOverEncumbered(true);
    }
}
}   // namespace f4m_140df6bc0

// @f4 0x140df6dd0
namespace f4m_140df6dd0 {
class ActorValueInfo {
public:
    bool CanCache() const { return (uFlags >> 5) & 1; }
    bool IsClamped() const { return (uFlags >> 6) & 1; }
    float ClampActorValue(float value) const;

private:
    char valueInfoData[0x16c];
    unsigned int uFlags;
};

struct Modifiers {
    float permanent;
    float temporary;
    float damage;
};

class ActorValueStorage {
public:
    const Modifiers* GetModifiers(const ActorValueInfo& info) const;

private:
    char storageData[0x38];
};

class CachedValues {
public:
    bool GetCachedPermanentActorValue(const ActorValueInfo& info, float& result);
    void SetCachedPermanentActorValue(const ActorValueInfo& info, float value);
};

class AIProcess {
public:
    char processData[0x58];
    CachedValues* pCachedValues;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& info) const;
    virtual float GetBaseActorValue(const ActorValueInfo& info) const;
};

class TESForm {
public:
    virtual ~TESForm();

private:
    char formData[0x18];
};

class TESObjectREFRPrimary : public TESForm {
    char referenceInterfaces[0x38];
};

class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {
    char referenceData[0xb0];
};

class Actor : public TESObjectREFR {
public:
    virtual float GetPermanentActorValue(const ActorValueInfo& info) const override;

protected:
    float ReadBaseActorValue(const ActorValueInfo& info) const
    {
        return GetBaseActorValue(info);
    }

    Modifiers* GetLocalModifiers(const ActorValueInfo& info) const;
    float GetPermanentModifier(const ActorValueInfo& info, float defaultValue) const
    {
        const Modifiers* modifiers = GetLocalModifiers(info);
        if (modifiers)
            return modifiers->permanent;
        modifiers = AVStorage.GetModifiers(info);
        if (modifiers)
            return modifiers->permanent;
        return defaultValue;
    }

private:
    char actorState[0x1f0];
    AIProcess* pCurrentProcess;
    char processAndCombatData[0x30];
    ActorValueStorage AVStorage;
};

// src: PC_PDB_2019 0x140df6dd0
float Actor::GetPermanentActorValue(const ActorValueInfo& info) const
{
    const bool useCache = info.CanCache() ? pCurrentProcess && pCurrentProcess->pCachedValues : false;
    float value = 0.0f;
    float cachedValue = 0.0f;
    bool foundInCache = false;
    if (useCache) {
        CachedValues* cache = pCurrentProcess->pCachedValues;
        foundInCache = cache->GetCachedPermanentActorValue(info, cachedValue);
    }
    if (!foundInCache) {
        const float baseValue = ReadBaseActorValue(info);
        value = GetPermanentModifier(info, value) + baseValue;
        if (useCache)
            pCurrentProcess->pCachedValues->SetCachedPermanentActorValue(info, value);
    } else {
        value = cachedValue;
    }
    return info.IsClamped() ? info.ClampActorValue(value) : value;
}
}   // namespace f4m_140df6dd0

// @f4 0x140df6ef0
namespace f4m_140df6ef0 {
class CallbackQueryContext {};
class CallbackQueryArgument {
public:
    virtual ~CallbackQueryArgument();
};

class ActorValueInfo : public CallbackQueryContext {
public:
    bool HasImplicitBaseValue(float& value) const;
    bool AllowsNPCBaseQuery() const { return (uFlags >> 15) & 1; }
    bool IsClamped() const { return (uFlags >> 6) & 1; }
    float ClampActorValue(float value) const;

private:
    char valueInfoData[0x16c];
    unsigned int uFlags;
};

bool EvaluateOptionalQueryCallback(CallbackQueryContext* context, CallbackQueryArgument* argument, float* result);

class ActorValueStorage {
public:
    bool GetBaseValueAt(const ActorValueInfo& info, float& value) const;
    void SetBaseActorValue(const ActorValueInfo& info, float value);

private:
    char storageData[0x38];
};

class ActorValueOwner : public CallbackQueryArgument {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& info) const;
    virtual float GetBaseActorValue(const ActorValueInfo& info) const;
};

class TESForm {
public:
    virtual ~TESForm();

private:
    char formData[0x18];
};

class TESObjectREFRPrimary : public TESForm {
    char referenceInterfaces[0x38];
};

class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {
    char referenceData[0xb0];
};

class TESActorBasePrimary : public TESForm {
    char actorBaseComponents[0x130 - 0x20];
};

class TESActorBase : public TESActorBasePrimary, public ActorValueOwner {};

class Actor : public TESObjectREFR {
public:
    virtual float GetBaseActorValue(const ActorValueInfo& info) const override;
    TESActorBase* GetActorBase() const;

private:
    char actorData[0x338 - 0x110];
    mutable ActorValueStorage AVStorage;
};

class BGSSaveLoadGame {
public:
    bool IsLoading() const { return (flags >> 1) & 1; }

private:
    char precedingFlags[0x360];
    unsigned int flags;
};

extern "C" BGSSaveLoadGame* DAT_145a73360;
extern "C" Actor* DAT_1459d6fd0;

// src: PC_PDB_2019 0x140df6ef0
float Actor::GetBaseActorValue(const ActorValueInfo& info) const
{
    float baseValue = 0.0f;
    float initialValue = 0.0f;
    if (!AVStorage.GetBaseValueAt(info, baseValue)) {
        if (GetActorBase())
            initialValue = GetActorBase()->GetActorValue(info);
        float implicitValue = 0.0f;
        if (!info.HasImplicitBaseValue(implicitValue) && (info.AllowsNPCBaseQuery() || this == DAT_1459d6fd0)) {
            EvaluateOptionalQueryCallback(const_cast<ActorValueInfo*>(&info), const_cast<Actor*>(this), &implicitValue);
        }
        baseValue = implicitValue + initialValue;
        if (!DAT_145a73360->IsLoading())
            AVStorage.SetBaseActorValue(info, baseValue);
    }
    if (info.IsClamped())
        baseValue = info.ClampActorValue(baseValue);
    return baseValue;
}
}   // namespace f4m_140df6ef0
