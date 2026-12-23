// src/f4staging/f4blk_140da0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"

// @f4 0x140da4260
namespace f4m_140da4260 {
struct Crime;
struct Actor;

struct Crime
{
    uint8_t unknown000[0xc];
    int unknown00c;
    uint8_t unknown010[0x50];
    void* unknown060;
};

struct Actor
{
    void AddBackCrime(Crime*);

    uint8_t unknown000[0x100];
    void* unknown100;
};

extern uint64_t DAT_1458cee98;
extern uint64_t DAT_1458d0ac0;
extern uint32_t DAT_145aa4390;
void FUN_1400881a0(void*, Crime*, float);  // ExtraDataList::AddToPlayerCrimeList (src: PDB 1.10.155)
void FUN_1405a55c0(void*, bool, bool);  // TESFaction::SetPCAnEnemy (src: PDB 1.10.155)
float FUN_140d1dae0(uint64_t);  // Calendar::GetHour (src: PDB 1.10.155)
void FUN_140f0a2d0(uint64_t, Crime*);  // ProcessLists::AddtoGlobalCrimeList (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
void Actor::AddBackCrime(Crime* crime)
{
    void* object;
    float amount;

    if (crime->unknown060 != NULL)
    {
        FUN_1405a55c0(crime->unknown060, true, true);
    }
    FUN_140f0a2d0(DAT_1458cee98, crime);
    if (crime->unknown00c == DAT_145aa4390)
    {
        object = this->unknown100;
        amount = FUN_140d1dae0(DAT_1458d0ac0);
        FUN_1400881a0(object, crime, amount);
    }
}
}   // namespace f4m_140da4260

// @f4 0x140da42e0
namespace f4m_140da42e0 {
extern "C" void* FUN_140d7ed10(void* self);
extern "C" bool FUN_1405a56e0(void* a, void* b);

extern "C" bool FUN_140da42e0(void* self, void* other)
{
    void* result = FUN_140d7ed10(self);
    if (result != nullptr) {
        if (result == other) {
            return true;
        }
        return FUN_1405a56e0(result, other);
    }
    return false;
}
}   // namespace f4m_140da42e0

// @f4 0x140da4320
namespace f4m_140da4320 {
struct Obj {
    char m_pad_0x0[0xe0];
    void* m_value;
};

void* FUN_140da4320(Obj* self) { return self->m_value; }
}   // namespace f4m_140da4320

// @f4 0x140da4330
namespace f4m_140da4330 {
struct Result0;

struct Result0
{
	char pad00[0x70];
	unsigned int u70;
};

Result0* FUN_14040bc80();

unsigned char FUN_140da4330()
{
	Result0* r0 = FUN_14040bc80();
	Result0* v0 = r0;
	if (v0)
	{
	unsigned int v1 = v0->u70 >> 5;
	if (((unsigned char)(v1) & 1))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140da4330

// @f4 0x140da4360
namespace f4m_140da4360 {
// addr: 0x140da4360
// src: PC_PDB_2019 0x140da4360
// src: public symbol name, PC_PDB_2019 0x140da4360

// ExtraDataList
struct ExtraDataList_140da4360;

// AIProcess
struct AIProcess_140da4360
{
    char pad000[0xdf];
    unsigned char ucProcessLevel;   // 0xdf
};

// save/load game state
struct SaveLoadGame_140da4360
{
    char pad000[0x360];
    unsigned int iGlobalFlags;      // 0x360
};

// TESBoundObject
struct TESBoundObject_140da4360
{
    char pad000[0x1a];
    unsigned char cFormType;        // 0x1a
};

// Actor
struct Actor_140da4360
{
    char pad000[0x100];
    ExtraDataList_140da4360* spExtraList;     // 0x100
    char pad108[0x1f8];
    AIProcess_140da4360* pCurrentProcess;     // 0x300

    // ShouldQueueEquipObject
    bool FUN_140da4360(TESBoundObject_140da4360* apObject) const;
};

extern "C" {
extern unsigned __int64 DAT_1458d0898;              // UI singleton instance
extern SaveLoadGame_140da4360* DAT_145a73360;       // save/load game state
// ExtraDataList::HasExtra
bool FUN_140023f30(ExtraDataList_140da4360* apList, unsigned char aType);
// ExtraDataList::GetPowerArmorState
unsigned char FUN_140099c90(ExtraDataList_140da4360* apList);
}

bool Actor_140da4360::FUN_140da4360(TESBoundObject_140da4360* apObject) const
{
    bool shouldQueue = true;

    switch (apObject->cFormType)
    {
    case 0x1a:
    case 0x1d:
    case 0x22:
    case 0x2b:
    case 0x2c:
    case 0x33:
        if (pCurrentProcess == nullptr
            || pCurrentProcess->ucProcessLevel > 1
            || *(unsigned int*)((unsigned __int64)DAT_1458d0898 + 0x1e0) > 0
            || ((unsigned char)(DAT_145a73360->iGlobalFlags >> 1) & 1) != 0
            || (FUN_140023f30(spExtraList, 0xbb)
                && FUN_140099c90(spExtraList) != 2))
        {
            shouldQueue = false;
        }
        break;
    case 0x1e:
    case 0x21:
    case 0x30:
        shouldQueue = false;
        break;
    default:
        break;
    }

    return shouldQueue;
}
}   // namespace f4m_140da4360

// @f4 0x140da4430
namespace f4m_140da4430 {
struct Actor;
struct TESBoundObject;
struct ObjectEquipParams;
struct BGSAction;
struct AnimInfo;
struct RefObj;
struct BGSObjectInstance;

struct Actor
{
    uint8_t pad0[0x134];
    uint32_t flags;
    uint8_t pad138[0x1c8];
    void* aiProcess;

    void FUN_140da4430(TESBoundObject* object, ObjectEquipParams& params) throw();
};

struct TESBoundObject
{
    uint8_t pad0[0x1a];
    uint8_t formType;
};

struct BGSAction
{
    uint8_t pad0[0x1a];
    uint8_t formType;
};

struct AnimInfo
{
    uint8_t pad0[0x38];
    uint32_t flags;
};

struct ObjectEquipParams
{
    void* pad0;
    AnimInfo* anim;
};

struct RefObj
{
    virtual void DeleteThis(int) throw();
    volatile long refCount;
};

struct BGSObjectInstance
{
    void* pad0;
    RefObj* ref;
};

extern Actor* DAT_1459d6fd0;
extern BGSAction* DAT_145a014f8;

bool FUN_140da4360(Actor* actor, TESBoundObject* object) throw();
void FUN_140e70bc0(void* aiProcess, Actor* actor, bool queue, TESBoundObject* object, ObjectEquipParams& params) throw();
bool FUN_140e04fb0(Actor* actor, BGSAction* action, void* target) throw();
void FUN_1402f7b50(BGSObjectInstance* instance, TESBoundObject* object, void* data) throw();
void FUN_140dbea80(Actor* actor, const BGSObjectInstance* instance, ObjectEquipParams& params) throw();

void Actor::FUN_140da4430(TESBoundObject* object, ObjectEquipParams& params) throw()
{
    if (aiProcess != nullptr && FUN_140da4360(this, object))
    {
        FUN_140e70bc0(aiProcess, this, true, object, params);
        if (this == DAT_1459d6fd0 && object->formType == 0x2b)
        {
            int32_t keyType = (flags >> 1) & 7u;
            if (keyType >= 3)
            {
                AnimInfo* anim = params.anim;
                if (anim != nullptr)
                {
                    uint8_t shifted = (uint8_t)(anim->flags >> 2);
                    if ((shifted & 1) != 0)
                    {
                        BGSAction* action = DAT_145a014f8;
                        if (action == nullptr || action->formType != 6)
                            action = nullptr;
                        (void)FUN_140e04fb0(this, action, nullptr);
                    }
                }
            }
        }
    }
    else
    {
        BGSObjectInstance instance;
        FUN_1402f7b50(&instance, object, nullptr);
        FUN_140dbea80(this, &instance, params);
        RefObj* ref = instance.ref;
        if (ref != nullptr && _InterlockedDecrement(&ref->refCount) == 0)
            ref->DeleteThis(1);
    }
}
}   // namespace f4m_140da4430

// @f4 0x140da4540
namespace f4m_140da4540 {
class Actor;
class TESBoundObject;

struct ObjectEquipParams
{
    uint32_t uiStackID;
    uint32_t uiNumber;
    void* pEquipSlot;
    void* pSlotBeingReplaced;
    bool bQueueEquip;
    uint8_t pad19[7];
    uint64_t field20;
};

class AIProcess
{
public:
    void AddQueuedItem(Actor* apActor, bool aQueueEquip, TESBoundObject* apObject, ObjectEquipParams& arParams);
};

class Actor
{
public:
    bool ShouldQueueEquipObject(TESBoundObject* apObject) const;
    void QueueUnequipObject(TESBoundObject* apObject, ObjectEquipParams& arParams);
private:
    void UnequipObject(TESBoundObject* apObject, ObjectEquipParams& arParams);
    uint8_t pad0[0x300];
    AIProcess* pCurrentProcess;
};

bool FUN_140da4360(const Actor* apActor, TESBoundObject* apObject);
void FUN_140e70bc0(AIProcess* apProcess, Actor* apActor, bool aQueueEquip, TESBoundObject* apObject, ObjectEquipParams& arParams);
void FUN_140dbf900(Actor* apActor, TESBoundObject* apObject, ObjectEquipParams& arParams);

// src: PC_PDB_2019 0x140da4540
void Actor::QueueUnequipObject(TESBoundObject* apObject, ObjectEquipParams& arParams)
{
    if (pCurrentProcess != 0 && FUN_140da4360(this, apObject))
    {
        FUN_140e70bc0(pCurrentProcess, this, false, apObject, arParams);
    }
    else
    {
        FUN_140dbf900(this, apObject, arParams);
    }
}
}   // namespace f4m_140da4540

// @f4 0x140da45c0
namespace f4m_140da45c0 {
// Locks or unlocks an object's equip state through the reference's version, then tells the actor's combat controller (FUN_14089ef90 with true).
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

class TESBoundObject;

// src: RTTI (CombatController)
class CombatController
{
public:
    void FUN_14089ef90(bool value);
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    void FUN_1403fb720(TESBoundObject* object, bool lock);   // TESObjectREFR::SetEquipStateLocked (src: CommonLibF4 TESObjectREFRs.h, slot 72)
};

// src: RTTI (Actor; TESObjectREFR first), combatController after CommonLibF4 Actor.h
class Actor : public TESObjectREFR
{
public:
    void SetEquipStateLocked(TESBoundObject* object, bool lock);   // src: CommonLibF4 TESObjectREFRs.h (TESObjectREFR slot 72; vtable from the f4decomp symbol map)

    unsigned char unknown008[0x320];
    CombatController* combatController;   // 328
};

void Actor::SetEquipStateLocked(TESBoundObject* object, bool lock)
{
    FUN_1403fb720(object, lock);
    if (combatController)
        combatController->FUN_14089ef90(true);
}
}   // namespace f4m_140da45c0

// @f4 0x140da4600
namespace f4m_140da4600 {
struct ExtraDataList;
struct ExtraInventory;
struct InventoryItem;

struct BaseInventory
{
    void* entries;
    uint32_t flags;

    bool UsesBaseStorage() const
    {
        return (static_cast<uint8_t>(flags >> 5) & 1) ? true : false;
    }
};

struct InventoryOwner
{
    static const size_t InventoryOffset = 0x68;

    BaseInventory* GetInventory()
    {
        char* storage = reinterpret_cast<char*>(this);
        return reinterpret_cast<BaseInventory*>(storage + InventoryOffset);
    }
};

struct InventoryReference
{
    typedef void (*MarkChanged)(InventoryReference*, uint32_t);
    static const size_t MarkChangedSlot = 0x68 / sizeof(MarkChanged);
    static const size_t OwnerOffset = 0xe0;
    static const size_t ExtraListOffset = 0x100;
    const MarkChanged* vtable;

    InventoryOwner* GetOwner()
    {
        char* storage = reinterpret_cast<char*>(this);
        return *reinterpret_cast<InventoryOwner**>(storage + OwnerOffset);
    }

    ExtraDataList* GetExtraList()
    {
        char* storage = reinterpret_cast<char*>(this);
        return *reinterpret_cast<ExtraDataList**>(storage + ExtraListOffset);
    }

    void FUN_140da4600(InventoryItem* item, uint32_t flags);
};

bool FUN_140148a20(BaseInventory* inventory, int32_t index);
void FUN_140149ad0(BaseInventory* inventory, InventoryItem* item, uint8_t option);
ExtraInventory* FUN_140096db0(ExtraDataList* list);
void FUN_140096c10(ExtraDataList* list);
void FUN_1400bd540(ExtraInventory* inventory, InventoryItem* item, uint32_t flags);
void FUN_140da3740(InventoryReference* reference);

void InventoryReference::FUN_140da4600(InventoryItem* item, uint32_t flags)
{
    InventoryOwner* owner = GetOwner();
    if (owner->GetInventory()->UsesBaseStorage() &&
        !FUN_140148a20(owner->GetInventory(), -1))
    {
        FUN_140149ad0(owner->GetInventory(), item, static_cast<uint8_t>(flags));
    }
    else
    {
        vtable[MarkChangedSlot](this, 0x80000000u);
        ExtraInventory* extra = FUN_140096db0(GetExtraList());
        if (!extra)
        {
            FUN_140096c10(GetExtraList());
            extra = FUN_140096db0(GetExtraList());
        }
        if (extra)
            FUN_1400bd540(extra, item, flags);
    }
    return FUN_140da3740(this);
}
}   // namespace f4m_140da4600

// @f4 0x140da46c0
namespace f4m_140da46c0 {
struct Actor;
struct Entry;

struct Actor
{
    bool IsInFaction(void*);

    uint8_t unknown000[0xe0];
    Entry* unknown0e0;
    uint8_t unknown0e8[0x18];
    void* unknown100;
};

struct Entry
{
    uint8_t unknown000[0x68];
    uint8_t unknown068[0x8];
};

void* FUN_140096db0(void*);  // GetFactionChangesExtraData (src: f4decomp symbol map)
bool FUN_1400bd630(void*, void*);  // ExtraFactionChanges::GetIsInFaction (src: PDB 1.10.155)
bool FUN_1400bd680(void*, void*);  // ExtraFactionChanges::GetIsExpelled (src: PDB 1.10.155)
bool FUN_14014a1e0(uint8_t*, void*);  // TESActorBaseData::IsInFaction (src: PDB 1.10.155)
void* FUN_140d7ed10(Actor*);  // Actor::GetCrimeTrackingFaction (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
bool Actor::IsInFaction(void* faction)
{
    bool flag;
    bool found;
    void* object;

    object = FUN_140096db0(this->unknown100);
    flag = FUN_14014a1e0(this->unknown0e0->unknown068, faction);
    if (object != NULL)
    {
        found = FUN_1400bd680(object, faction);
        if (found)
        {
            flag = false;
        }
        else if (!flag)
        {
            found = FUN_1400bd630(object, faction);
            if (found)
            {
                flag = true;
            }
        }
    }
    object = FUN_140d7ed10(this);
    if (object == faction)
    {
        flag = true;
    }
    return flag;
}
}   // namespace f4m_140da46c0

// @f4 0x140da4780
namespace f4m_140da4780 {
// src: PC_PDB_2019 0x140da4780

class BaseFormComponent;
class TESFile;
class TESForm;
class TESFaction;
class TESLevItem;
class TESGlobal;
class BGSVoiceType;
class TESBoundObject;
class ExtraDataList;
class ExtraFactionChanges;

// The actor-base flags of a TESNPC, as the form component stores them.
struct ACTOR_BASE_DATA
{
    int iActorBaseFlags;                 // 0x00
    short sXPValueOffset;                // 0x04
    unsigned short sLevel;               // 0x06
    unsigned short usCalcLevelMin;       // 0x08
    unsigned short usCalcLevelMax;       // 0x0a
    unsigned short usBaseDisposition;    // 0x0c
    unsigned short sTemplateUseFlags;    // 0x0e
    short sBleedoutOverride;             // 0x10
};

// The faction/level component of an actor base (TESActorBaseData).
class TESActorBaseData
{
public:
    uint8_t pad00[8];                    // 0x00  BaseFormComponent
    ACTOR_BASE_DATA actorData;           // 0x08
    int iChangeFlags;                    // 0x1c
    TESLevItem* pDeathItem;              // 0x20
    BGSVoiceType* pVoiceType;            // 0x28
    TESForm* pBaseTemplateForm;          // 0x30
    TESForm** ppTemplateFormA;           // 0x38
    TESGlobal* pLegendChance;            // 0x40
    TESForm* pLegendTemplate;            // 0x48
    uint8_t FactionsA[0x18];             // 0x50

    bool GetUsesLeveledTemplate(unsigned int aCheckFlags) const;
    void SetFactionRank(TESFaction* apFaction, char acRank);
};

// The actor base of a placed actor (TESNPC), trimmed to what this function reads.
class TESNPC
{
public:
    uint8_t pad00[0x68];                 // 0x00  TESBoundAnimObject
    TESActorBaseData actorBaseData;      // 0x68
    uint8_t padD0[0x1f8];                // 0xd0
    TESFaction* pCrimeFaction;           // 0x2c8
};

// The reference data of a placed object (OBJ_REFR).
struct OBJ_REFR
{
    float Angle[4];                      // 0x00
    float Location[4];                   // 0x10
    TESBoundObject* pObjectReference;    // 0x20
    uint8_t pad28[8];                    // 0x28
};

class ExtraDataList
{
public:
    void AddFactionChangesExtra();
    ExtraFactionChanges* GetFactionChangesExtra() const;
    void AddCrimeFaction(TESFaction* apFaction);
};

class ExtraFactionChanges
{
public:
    uint8_t pad00[0x38];                 // 0x00  BSExtraData and the faction array
    TESFaction* pCrimeFaction;           // 0x38

    void ExpelFromFaction(TESFaction* apFaction);
};

// An Actor's interface as the image lays out its vtable.
class Actor
{
public:
    virtual void Unused00();                                             // 0
    virtual void Unused01();                                             // 1
    virtual void Unused02();                                             // 2
    virtual void Unused03();                                             // 3
    virtual void Unused04();                                             // 4
    virtual void Unused05();                                             // 5
    virtual void CopyComponent(BaseFormComponent* apComponent);          // 6
    virtual void InitializeData();                                       // 7
    virtual void ClearData();                                            // 8
    virtual bool Load(TESFile* apFile);                                  // 9
    virtual void Unused10();                                             // 10
    virtual bool LoadEdit(TESFile* apFile);                              // 11
    virtual void Unused12();                                             // 12
    virtual bool AddChange(int aiChangeFlags);                           // 13

    uint8_t pad00[0xb8];                 // 0x08  TESForm, BSHandleRefObject, the sinks
    OBJ_REFR data;                       // 0xc0
    uint8_t padF0[0x10];                 // 0xf0
    ExtraDataList* pExtraList;           // 0x100

    void RemoveFaction(TESFaction* apFaction);
    TESFaction* GetCrimeTrackingFaction() const;
    void UpdateCachedFactionData();
};

void Actor::RemoveFaction(TESFaction* apFaction)
{
    TESNPC* pBase = (TESNPC*)data.pObjectReference;

    bool bOwnFactionRanks = (((unsigned int)pBase->actorBaseData.actorData.iActorBaseFlags >> 5) & 1) != 0;
    if (bOwnFactionRanks &&
        !pBase->actorBaseData.GetUsesLeveledTemplate(0xFFFFFFFF))
    {
        pBase->actorBaseData.SetFactionRank(apFaction, -1);
        if (pBase->pCrimeFaction == apFaction)
            pBase->pCrimeFaction = 0;
    }
    else
    {
        AddChange((int)0x80000000);

        ExtraFactionChanges* pChanges = pExtraList->GetFactionChangesExtra();
        if (!pChanges)
        {
            pExtraList->AddFactionChangesExtra();
            pChanges = pExtraList->GetFactionChangesExtra();
        }

        if (pChanges)
        {
            pChanges->ExpelFromFaction(apFaction);
            if (pChanges->pCrimeFaction == apFaction)
                pChanges->pCrimeFaction = 0;
        }
    }

    if (apFaction == GetCrimeTrackingFaction())
        pExtraList->AddCrimeFaction(0);

    UpdateCachedFactionData();
}
}   // namespace f4m_140da4780

// @f4 0x140da4880
namespace f4m_140da4880 {
class NiAVObject;
class TESRace;
class bhkNPCollisionObject;
class BGSBodyPart;
class BGSBodyPartData;

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_NONE = 0,
        LIMB_HEAD = 1
    };
}

class BGSBodyPart
{
public:
    BSFixedString NodeName;   // 0x0
};

class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};

class TESRace
{
public:
    BGSBodyPartData* GetBodyPartData() const;
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apNode, const BSFixedString& arName, bool abCaseSensitive, bool abLookInChildren);
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
    bool GetLinearVelocity(hkVector4f& arVelocity) const;
};

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

namespace
{
    float GetVelocitySqr(bhkNPCollisionObject* apCollisionObject);
}

extern BGSBodyPartData* DAT_1459da308;
extern BGSBodyPartData* DAT_1459da300;

class TESObjectREFR
{
public:
    virtual void vfunc_000(); virtual void vfunc_008(); virtual void vfunc_010(); virtual void vfunc_018();
    virtual void vfunc_020(); virtual void vfunc_028(); virtual void vfunc_030(); virtual void vfunc_038();
    virtual void vfunc_040(); virtual void vfunc_048(); virtual void vfunc_050(); virtual void vfunc_058();
    virtual void vfunc_060(); virtual void vfunc_068(); virtual void vfunc_070(); virtual void vfunc_078();
    virtual void vfunc_080(); virtual void vfunc_088(); virtual void vfunc_090(); virtual void vfunc_098();
    virtual void vfunc_0a0(); virtual void vfunc_0a8(); virtual void vfunc_0b0(); virtual void vfunc_0b8();
    virtual void vfunc_0c0(); virtual void vfunc_0c8(); virtual void vfunc_0d0(); virtual void vfunc_0d8();
    virtual void vfunc_0e0(); virtual void vfunc_0e8(); virtual void vfunc_0f0(); virtual void vfunc_0f8();
    virtual void vfunc_100(); virtual void vfunc_108(); virtual void vfunc_110(); virtual void vfunc_118();
    virtual void vfunc_120(); virtual void vfunc_128(); virtual void vfunc_130(); virtual void vfunc_138();
    virtual void vfunc_140(); virtual void vfunc_148(); virtual void vfunc_150(); virtual void vfunc_158();
    virtual void vfunc_160(); virtual void vfunc_168(); virtual void vfunc_170(); virtual void vfunc_178();
    virtual void vfunc_180(); virtual void vfunc_188(); virtual void vfunc_190(); virtual void vfunc_198();
    virtual void vfunc_1a0(); virtual void vfunc_1a8(); virtual void vfunc_1b0(); virtual void vfunc_1b8();
    virtual void vfunc_1c0(); virtual void vfunc_1c8(); virtual void vfunc_1d0(); virtual void vfunc_1d8();
    virtual void vfunc_1e0(); virtual void vfunc_1e8(); virtual void vfunc_1f0(); virtual void vfunc_1f8();
    virtual void vfunc_200(); virtual void vfunc_208(); virtual void vfunc_210(); virtual void vfunc_218();
    virtual void vfunc_220(); virtual void vfunc_228(); virtual void vfunc_230(); virtual void vfunc_238();
    virtual void vfunc_240(); virtual void vfunc_248(); virtual void vfunc_250(); virtual void vfunc_258();
    virtual void vfunc_260(); virtual void vfunc_268(); virtual void vfunc_270(); virtual void vfunc_278();
    virtual void vfunc_280(); virtual void vfunc_288(); virtual void vfunc_290(); virtual void vfunc_298();
    virtual void vfunc_2a0(); virtual void vfunc_2a8(); virtual void vfunc_2b0(); virtual void vfunc_2b8();
    virtual void vfunc_2c0(); virtual void vfunc_2c8(); virtual void vfunc_2d0(); virtual void vfunc_2d8();
    virtual void vfunc_2e0(); virtual void vfunc_2e8(); virtual void vfunc_2f0(); virtual void vfunc_2f8();
    virtual void vfunc_300(); virtual void vfunc_308(); virtual void vfunc_310(); virtual void vfunc_318();
    virtual void vfunc_320(); virtual void vfunc_328(); virtual void vfunc_330(); virtual void vfunc_338();
    virtual void vfunc_340(); virtual void vfunc_348(); virtual void vfunc_350(); virtual void vfunc_358();
    virtual void vfunc_360(); virtual void vfunc_368(); virtual void vfunc_370(); virtual void vfunc_378();
    virtual void vfunc_380(); virtual void vfunc_388(); virtual void vfunc_390(); virtual void vfunc_398();
    virtual void vfunc_3a0(); virtual void vfunc_3a8(); virtual void vfunc_3b0(); virtual void vfunc_3b8();
    virtual void vfunc_3c0(); virtual void vfunc_3c8(); virtual void vfunc_3d0(); virtual void vfunc_3d8();
    virtual void vfunc_3e0(); virtual void vfunc_3e8(); virtual void vfunc_3f0(); virtual void vfunc_3f8();
    virtual void vfunc_400(); virtual void vfunc_408(); virtual void vfunc_410(); virtual void vfunc_418();
    virtual void vfunc_420(); virtual void vfunc_428(); virtual void vfunc_430(); virtual void vfunc_438();
    virtual void vfunc_440(); virtual void vfunc_448(); virtual void vfunc_450(); virtual void vfunc_458();
    virtual NiAVObject* Get3D() const;   // +0x460
    virtual void vfunc_468(); virtual void vfunc_470(); virtual void vfunc_478(); virtual void vfunc_480();
    virtual TESRace* GetVisualsRace() const;   // +0x488

private:
    static TESObjectREFR* pPlayerRefr;
    friend class Actor;
};

class Actor : public TESObjectREFR
{
public:
    unsigned char unk08[0x2c8];
    unsigned int m_uFlags;   // 0x2d0

    bool IsRagdollAtRest();
};

// src: PC_PDB_2019 0x140da4880
bool Actor::IsRagdollAtRest()
{
    NiAVObject* pNode3D = Get3D();
    if (pNode3D != nullptr)
    {
        float fRootVelocitySqr = 0.0f;
        float fHeadVelocitySqr = 0.0f;
        BGSBodyPartData* pBodyPartData = nullptr;
        if (DAT_1459da308 != nullptr && this == TESObjectREFR::pPlayerRefr)
            pBodyPartData = DAT_1459da308;
        TESRace* pRace = GetVisualsRace();
        if (pBodyPartData == nullptr)
        {
            if (pRace != nullptr)
                pBodyPartData = pRace->GetBodyPartData();
            if (pBodyPartData == nullptr)
                pBodyPartData = DAT_1459da300;
        }
        if (pBodyPartData != nullptr)
        {
            BGSBodyPart* pBodyPart = pBodyPartData->GetBodyPart(BGSBodyPartDefs::LIMB_HEAD);
            if (pBodyPart != nullptr && pBodyPart->NodeName.QString() != nullptr)
            {
                NiAVObject* pNode = BSUtilities::GetObjectByName(pNode3D, pBodyPart->NodeName, false, true);
                if (pNode != nullptr)
                {
                    bhkNPCollisionObject* pCollisionObject = bhkNPCollisionObject::GetbhkNPCollisionObject(pNode);
                    fHeadVelocitySqr = GetVelocitySqr(pCollisionObject);
                }
            }
        }
        bhkNPCollisionObject* pFirstCollisionObject = bhkUtilFunctions::FindFirstCollisionObject(pNode3D);
        hkVector4f linearVelocity;
        if (pFirstCollisionObject != nullptr)
        {
            if (pFirstCollisionObject->GetLinearVelocity(linearVelocity))
                fRootVelocitySqr = linearVelocity.lengthSquared3().getReal();
            else
                fRootVelocitySqr = 0.0f;   // Q14: mirrors inlined GetVelocitySqr and weights fRootVelocitySqr into xmm6
        }
        if (!(fHeadVelocitySqr > fRootVelocitySqr))
            fHeadVelocitySqr = fRootVelocitySqr;
        bool bAtRest;
        bool bInWater = (((m_uFlags & 0x40000) >> 18) != 0);   // Q14: bool temp keeps shr/test al,1 and separate epilogues
        if (bInWater)
            bAtRest = fHeadVelocitySqr < 0.15f;
        else
            bAtRest = fHeadVelocitySqr < 0.025f;
        return bAtRest;
    }
    return true;
}
}   // namespace f4m_140da4880
