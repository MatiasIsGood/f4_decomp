// src/f4staging/f4blk_1401f0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1401f6290
namespace f4m_1401f6290 {
class ActorValueInfo;
class BGSKeyword;
class BSExtraData;
class TBO_InstanceData;
class TESBoundObject;
class TESObjectREFR;

void* ResolveExtraOrBaseReferenceData(const void*);

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
};

class ExtraDataList {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword*, bool) const;
};

class TESObjectREFR {
private:
    struct VirtualFunctions {
        void* preceding[192];
        bool (*IsDead)(const TESObjectREFR*, bool);
    };

    const VirtualFunctions* functions;
    char precedingFormType[0x12];

public:
    enum { kActor = 0x41 };
    uint8_t formType;

private:
    char precedingKeywordForm[0x35];

public:
    IKeywordFormBase keywords;
    ActorValueOwner actorValues;

private:
    char precedingBaseObject[0x80];

public:
    TESBoundObject* baseObject;

private:
    char precedingExtraList[0x18];

public:
    ExtraDataList* extraList;

    bool IsDead(bool checkPending) const { return functions->IsDead(this, checkPending); }
    bool IsFurniture() const;
    TESBoundObject* GetBaseObject() const
    {
        const TESObjectREFR* actor = formType == kActor ? this : nullptr;
        if (actor) {
            return static_cast<TESBoundObject*>(ResolveExtraOrBaseReferenceData(this));
        }
        return baseObject;
    }
    BSExtraData* GetExtraData(uint8_t) const;
};

class TESFurniture {
public:
    bool CanSleepOn();
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
private:
    char precedingPowerRequired[0x350];

public:
    ActorValueInfo* powerRequired;

private:
    char precedingBed[0x18];

public:
    ActorValueInfo* bed;
};

namespace PowerUtils {
class PowerGrid;
bool ItemInterruptsPower(TESObjectREFR&);
}

extern "C" BGSKeyword* DAT_1459d72a8;
extern "C" BGSKeyword* DAT_1458df800;
extern "C" ActorValueInfo* DAT_1458df838;
extern "C" BGSKeyword* DAT_1458dff40;

void* ResolveType41FormFromExtraData(const void*);

namespace Workshop {
class ExtraData {
public:
    PowerUtils::PowerGrid* GetPowerGrid(TESObjectREFR&);
};

bool ItemNeedsRepair(const TESObjectREFR*);
bool IsPowered(TESObjectREFR&);

// src: PC_PDB_2019 0x1401f6290
bool CanProduce(TESObjectREFR& reference)
{
    bool canSupplyResources;
    bool canProduce = !ItemNeedsRepair(&reference);
    if (canProduce && reference.keywords.HasKeyword(DAT_1459d72a8, nullptr)) {
        const TESObjectREFR* actor = static_cast<const TESObjectREFR*>(ResolveType41FormFromExtraData(reference.extraList));
        canProduce = actor && !actor->IsDead(false);
    }

    bool requiresPower = reference.keywords.HasKeyword(DAT_1458df800, nullptr);
    if (!requiresPower && DAT_1458df838) {
        requiresPower = reference.actorValues.GetActorValue(*DAT_1458df838) != 0.0f;
    }

    if (!(canProduce && (!requiresPower || IsPowered(reference)))) {
        if (!requiresPower) {
            goto cannotProduce;
        }
        const ActorValueInfo& powerRequired = *ActorValue::QInstance().powerRequired;
        if (reference.actorValues.GetBaseActorValue(powerRequired) != 0.0f) {
            goto cannotProduce;
        }
        TESObjectREFR* workshop = reference.extraList->GetLinkedRef(DAT_1458dff40, true);
        if (!workshop) {
            goto cannotProduce;
        }
        const uint8_t kWorkshopExtraData = 0xbf;
        ExtraData* data = reinterpret_cast<ExtraData*>(workshop->GetExtraData(kWorkshopExtraData));
        if (!data || !data->GetPowerGrid(reference) || ItemNeedsRepair(&reference)) {
            goto cannotProduce;
        }
    }
    if (PowerUtils::ItemInterruptsPower(reference)) {
        goto cannotProduce;
    }
    if (reference.IsFurniture()) {
        TESFurniture* furniture = reinterpret_cast<TESFurniture*>(reference.GetBaseObject());
        if (furniture && furniture->CanSleepOn()) {
            const ActorValueInfo& currentBed = *ActorValue::QInstance().bed;
            const ActorValueInfo& baseBed = *ActorValue::QInstance().bed;
            const float current = reference.actorValues.GetActorValue(currentBed);
            const float base = reference.actorValues.GetBaseActorValue(baseBed);
            canSupplyResources = current >= base;
        } else {
            canSupplyResources = true;
        }
    } else {
        canSupplyResources = true;
    }
    return canSupplyResources;

cannotProduce:
    return false;
}
}
}   // namespace f4m_1401f6290

// @f4 0x1401f6490
namespace f4m_1401f6490 {
// src: PC_PDB_2019 0x1401f6490

class ActorValueInfo;

struct ActorValueOwner_1401f6490
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
};

struct ResourceDamageVisitor_1401f6490
{
    float* pResult;
    const ActorValueInfo* pResource;
};

struct WorkshopRef_1401f6490
{
    void* formVtable;                        // +0x00 TESForm
    void* sourceFiles;                       // +0x08
    uint32_t formFlags;                      // +0x10
    uint32_t formID;                         // +0x14
    uint16_t inGameFormFlags;                // +0x18
    uint8_t formType;                        // +0x1a
    void* handleRefVtable;                   // +0x20
    uint32_t handleRefCount;                 // +0x28
    void* activateEventSinkVtable;           // +0x30
    void* deathEventSinkVtable;              // +0x38
    void* stopHitEventSinkVtable;            // +0x40
    void* moveEventSinkVtable;               // +0x48
    void* animGraphHolderVtable;             // +0x50
    ActorValueOwner_1401f6490 actorValues;   // +0x58
    uint8_t referenceState[0xa0];            // +0x60
    void* extraList;                         // +0x100
};

extern void* DAT_1458dff40;
void FUN_140226450(void* apExtraList, ResourceDamageVisitor_1401f6490* apVisitor, void* apKeyword);

// Sums the damage recorded against arResource on the workshop's linked objects.
float FUN_1401f6490(WorkshopRef_1401f6490& arWorkshop, const ActorValueInfo& arResource)
{
    float fresult = 0.0f;
    if (arWorkshop.actorValues.GetActorValue(arResource) != 0.0f)
    {
        ResourceDamageVisitor_1401f6490 visitor;
        visitor.pResult = &fresult;
        visitor.pResource = &arResource;
        FUN_140226450(arWorkshop.extraList, &visitor, DAT_1458dff40);
    }
    return fresult;
}
}   // namespace f4m_1401f6490
