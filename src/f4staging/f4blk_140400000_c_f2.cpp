// src/f4staging/f4blk_140400000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"

// @f4 0x14040c060
namespace f4m_14040c060 {
class TESObjectREFR;
class TESWorldSpace;
extern bool FUN_140495160(TESObjectREFR *apRef);
extern void FUN_140495410(TESWorldSpace *self, TESObjectREFR *apRef);
extern void FUN_1403f88e0(TESObjectREFR *self);
extern void FUN_1404951e0(TESWorldSpace *self, TESObjectREFR *apRef);

class NiPoint3 {
public:
    float x, y, z;
    bool operator!=(const NiPoint3& rhs) const {
        return x != rhs.x || y != rhs.y || z != rhs.z;
    }
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};

struct TESObjectCELL {
    unsigned char components[0x40];
    unsigned char cellFlags;
    unsigned char cellData[0x87];
    TESWorldSpace* worldSpace;
};
struct LOADED_REF_DATA {
    unsigned char loadedObjects[0x20];
    unsigned short flags;
};
struct OBJ_REFR {
    unsigned char rotation[16];
    NiPoint3 location;
    unsigned char boundAndBase[20];
};
struct ReferenceMethods {
    void* formMethods[13];
    bool (*AddChange)(TESObjectREFR*, unsigned);
    void* referenceMethods[176];
    TESObjectCELL* (*GetSaveParentCell)(TESObjectREFR*);
};
class TESObjectREFR {
    ReferenceMethods* methods;
    void* sourceFiles;
    unsigned formFlags;
    unsigned char formAndEventData[164];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    TESWorldSpace* GetWorldSpace() {
        TESWorldSpace* world = 0;
        TESObjectCELL* cell = pParentCell;
        if (!cell) cell = methods->GetSaveParentCell(this);
        if (cell) world = (cell->cellFlags & 1) ? 0 : cell->worldSpace;
        return world;
    }
public:
    void SetLocationOnReference(const NiPoint3& arPoint);
};

// src: PC_PDB_2019 0x14040c060
void TESObjectREFR::SetLocationOnReference(const NiPoint3& arPoint)
{
    TESWorldSpace* pworld = 0;
    if ((static_cast<unsigned char>(formFlags >> 10) & 1) && FUN_140495160(this) && (pworld = GetWorldSpace()) != 0) {
        FUN_140495410(pworld, this);
    }
    if (data.location != arPoint) {
        FUN_1403f88e0(this);
        data.location = arPoint;
        if (!pLoadedData) {
            methods->AddChange(this, 2);
        } else if (!(static_cast<unsigned char>(pLoadedData->flags >> 4) & 1)) {
            if (methods->AddChange(this, 2)) pLoadedData->flags |= 0x10;
        }
    }
    if (pworld) FUN_1404951e0(pworld, this);
}
}   // namespace f4m_14040c060

// @f4 0x14040cf00
namespace f4m_14040cf00 {
class Actor;
class TESObjectREFR;
class TESNPC;
class TBO_InstanceData;
class BGSKeyword;
class BGSDialogueBranch;
class ActorValueInfo;

enum COMMAND_REFUSAL_TYPE { AllowCommand, RefuseCommand };
class ActorValue {
public:
    char precedingValues[0x80];
    ActorValueInfo* pCARRY_WEIGHT;
    char attributes[0xd0];
    ActorValueInfo* pMORALITY;
};
template<class T> class BSTSingletonImplicit { public: static T& QInstance(); };
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
};
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};
enum DIALOGUE_TYPE { CommandDialogue = 4 };
enum DIALOGUE_SUBTYPE { RefuseAction = 20 };
enum COMMAND_TYPE : int;
enum FIGHT_REACTION : int;
class AIProcess {
public:
    bool ProcessGreet(Actor*, DIALOGUE_TYPE, DIALOGUE_SUBTYPE, TESObjectREFR*, BGSDialogueBranch*, bool, bool, bool, bool);
    void SetPCapLineFired(bool);
    COMMAND_TYPE QCommandType();
};
class ExtraDataList {
public:
    bool HasQuestObjectAlias() const;
    TBO_InstanceData* GetInstanceData() const;
};
class TESBoundObject {
public:
    struct VTable {
        void* precedingMethods[97];
        COMMAND_REFUSAL_TYPE (*CalculateDoFavor)(TESBoundObject*, Actor*, bool, TESObjectREFR*, float);
    };
    const VTable* methods;
};
class TESObjectREFR : public TESForm {
public:
    char handleAndEventSinks[0x30];
    IKeywordFormBase keywords;
    ActorValueOwner actorValues;
    char referenceState[0x80];
    TESBoundObject* pObjectReference;
    char loadedState[0x18];
    ExtraDataList* spExtraList;
    bool IsAnOwner(const Actor*, bool, bool) const;
    bool HasQuestObject() const;
    float GetWeightInContainer();
    COMMAND_REFUSAL_TYPE CalculateWouldDoFavor(Actor*);
};
class Actor : public TESObjectREFR {
public:
    char actorState[0x300 - 0x108];
    AIProcess* pCurrentProcess;
    char processState[0x43c - 0x308];
    unsigned uiFlags;
    bool TestFlag(unsigned bit) const { return (uiFlags >> bit) & 1; }
    bool IsInCombatWithActor(Actor*) const;
    bool GetShouldAttackActor(Actor*, char);
    FIGHT_REACTION GetFactionFightReaction(Actor*);
    TESNPC* GetNPC() const;
};
class BGSRelationship {
public:
    enum RELATIONSHIP_LEVEL : int;
    static RELATIONSHIP_LEVEL GetRelationshipLevel(const TESNPC*, const TESNPC*);
};
extern Actor* DAT_145aa4388;
extern BGSKeyword* DAT_1459d7190;

// src: PC_PDB_2019 0x14040cf00
COMMAND_REFUSAL_TYPE TESObjectREFR::CalculateWouldDoFavor(Actor* apActor) {
    COMMAND_REFUSAL_TYPE result = AllowCommand;
    bool ownedByOther = !IsAnOwner(apActor, true, false);
    if (ownedByOther && IsAnOwner(DAT_145aa4388, true, false))
        ownedByOther = false;
    const ActorValueInfo& moralityValue = *BSTSingletonImplicit<ActorValue>::QInstance().pMORALITY;
    float morality = apActor->actorValues.GetActorValue(moralityValue);
    Actor* target = cFormType == 0x41 ? static_cast<Actor*>(this) : 0;
    if (target) {
        if (target->TestFlag(1) || target == apActor || apActor->IsInCombatWithActor(target) ||
            target->GetShouldAttackActor(DAT_145aa4388, -1))
            goto done;
        int reaction = apActor->GetFactionFightReaction(target);
        if (reaction > 1) {
            apActor->pCurrentProcess->ProcessGreet(apActor, CommandDialogue, RefuseAction, DAT_145aa4388, 0, false, false, true, false);
            result = RefuseCommand;
            apActor->pCurrentProcess->SetPCapLineFired(false);
            goto checkCarry;
        } else if (morality == 1.0f) {
            int relationship = BGSRelationship::GetRelationshipLevel(apActor->GetNPC(), target->GetNPC());
            if (reaction == 1 || relationship > 4)
                morality = 0.0f;
        }
    } else if (spExtraList->HasQuestObjectAlias() || HasQuestObject()) {
        result = RefuseCommand;
        goto done;
    }
    result = pObjectReference->methods->CalculateDoFavor(pObjectReference, apActor, ownedByOther, this, morality);
checkCarry:
    if (result && target && target->pCurrentProcess && target->pCurrentProcess->QCommandType() == 6) {
        BGSKeyword* keyword = DAT_1459d7190;
        if (!keyword) goto done;
        TBO_InstanceData* instance = spExtraList->GetInstanceData();
        if (keywords.HasKeyword(keyword, instance)) goto done;
        const ActorValueInfo& carryWeight = *BSTSingletonImplicit<ActorValue>::QInstance().pCARRY_WEIGHT;
        float capacity = target->actorValues.GetActorValue(carryWeight);
        result = target->GetWeightInContainer() >= capacity ? AllowCommand : result;
    }
done:
    return result;
}
}   // namespace f4m_14040cf00
