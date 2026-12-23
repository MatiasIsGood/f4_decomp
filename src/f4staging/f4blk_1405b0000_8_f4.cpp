// src/f4staging/f4blk_1405b0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1405b81b0
namespace f4m_1405b81b0 {
class BaseFormComponent;
class TESForm;
class TESActorBase;
class TESNPC;
class TESRace;
class TESClass;
class TESCombatStyle;
class TESFaction;
class TESFurniture;
class TESLevItem;
class TESObjectARMO;
class BGSVoiceType;
class BGSAttackDataMap;
class BGSOutfit;
class BGSListForm;
struct NPCHeadData;

// Component and form layout from their constructors and secondary vtables.
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm* owner);
    virtual void CopyComponent(BaseFormComponent* source);
    virtual void CopyComponent(BaseFormComponent* source, TESForm* owner);
};

class BSFixedStringCS {
public:
    BSFixedStringCS& operator=(const BSFixedStringCS& source);

private:
    const char* text;
};

class CreatureSounds {
public:
    void Copy(CreatureSounds* source);
};

class BGSSoundTagComponent : public BaseFormComponent {};

namespace BGSMod {
namespace Template {
class Items : public BaseFormComponent {
    uint8_t itemArray[0x18];
};
}
}

class TESForm {
public:
    struct VTable {
        uintptr_t beforeAddChange[0x68 / 8];
        bool (*AddChange)(TESForm*, int32_t);
        uintptr_t beforeObjectTemplateItems[(0x220 - 0x70) / 8];
        BGSMod::Template::Items* (*GetObjectTemplateItems)(TESForm*);
        uintptr_t beforeSoundTag[1];
        BGSSoundTagComponent* (*GetSoundTag)(TESForm*);
        uintptr_t beforeAutoCalc[(0x260 - 0x238) / 8];
        bool (*GetAutoCalc)(TESForm*);
        void (*SetAutoCalc)(TESForm*, bool);
        uintptr_t beforeCombatStyle[(0x340 - 0x270) / 8];
        TESCombatStyle* (*GetCombatStyle)(TESForm*);
        void (*SetCombatStyle)(TESForm*, TESCombatStyle*);
    };

    const VTable* Virtuals() const { return *reinterpret_cast<const VTable* const*>(this); }
    virtual ~TESForm();

    uint64_t sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFlags;
    uint8_t formType;
    uint8_t field1B[5];
};

class TESBoundObject : public TESForm {
public:
    void CopyBoundData(TESBoundObject* source);

    int16_t bounds[2][3];
    BGSMod::Template::Items objectTemplate;
    uint8_t previewTransform[0x10];
    BGSSoundTagComponent soundTag;
};

class TESBoundAnimObject : public TESBoundObject {};

void SetFormComponentWord7(void* data, uint16_t value);
void SetFormComponentWord8(void* data, uint16_t value);
void SetFormComponentWord9(void* data, uint16_t value);
void SetFormComponentWord10(void* data, uint16_t value);

class TESActorBaseData : public BaseFormComponent {
public:
    enum TEMPLATE_USE_FLAG {
        kTraits,
        kStats,
        kFactions,
        kSpellList,
        kAIData,
        kAIPackages,
        kModelAnimation,
        kBaseData,
        kInventory,
        kScript,
        kDefaultPackageList,
        kAttackData,
        kKeywords,
        kTemplateUseFlagCount
    };

    virtual void CopyFromTemplateForms(TESActorBase** templates);
    bool GetUsesTemplate() const;
    bool QCopiedTemplate();
    void SetCopiedTemplate(bool copied);
    bool GetTemplateUseFlag(TEMPLATE_USE_FLAG flag) const;
    static TESForm* GetLeveledTemplateForFlagInHierarchy(TESActorBase* actor, TEMPLATE_USE_FLAG flag);
    void SetTemplateForm(TESForm* form, TEMPLATE_USE_FLAG flag);
    void SetVoiceType(BGSVoiceType* voice);
    void SetFlags(int32_t flags);
    void SetFlagBit(int32_t flag, bool value, bool notify);
    void SetXPValueOffset(int16_t offset);
    void SetLevel(uint16_t value) { SetFormComponentWord7(this, value); }
    void SetCalcLevelMin(uint16_t value) { SetFormComponentWord8(this, value); }
    void SetCalcLevelMax(uint16_t value) { SetFormComponentWord9(this, value); }
    TESActorBaseData& GetActorBaseData() { return *this; }

    uint32_t actorFlags;
    int16_t xpValueOffset;
    uint16_t level;
    uint16_t calcLevelMin;
    uint16_t calcLevelMax;
    uint16_t dispositionBase;
    uint16_t templateUseFlags;
    uint16_t bleedoutOverride;
    uint8_t beforeDeathItem[6];
    TESLevItem* deathItem;
    BGSVoiceType* voiceType;
    uint8_t remainingActorData[0x38];

protected:
    bool HasCreatureSounds() const { return (actorFlags >> 8) & 1; }
    bool UsesPlayerLevel() const { return (actorFlags >> 7) & 1; }
    void CopyFactions(const TESActorBaseData& source);
};

class TESContainer : public BaseFormComponent { uint8_t items[0x10]; };
class TESSpellList : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint64_t spellData;
};
class TESAIForm : public BaseFormComponent {
public:
    void CopyAIData(TESAIForm* source);
    void CopyAIPackageList(TESAIForm* source);
    uint8_t aiAndPackageData[0x20];
};
class TESFullName : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    BSFixedStringCS fullName;
};
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint64_t destructionData;
};
class BGSSkinForm : public BaseFormComponent { public: TESObjectARMO* skin; };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint8_t keywords[0x10];
};
class BGSAttackDataForm : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    void SetAttackDataMap(BGSAttackDataMap* map);
    BGSAttackDataMap* attackDataMap;
};
class BGSPerkRankArray : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint8_t perks[0x10];
};
class BGSPropertySheet : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source, TESForm* owner);
    uint64_t properties;
};

class TESActorBase : public TESBoundAnimObject,
                     public TESActorBaseData,
                     public TESContainer,
                     public TESSpellList,
                     public TESAIForm,
                     public TESFullName,
                     public ActorValueOwner,
                     public BGSDestructibleObjectForm,
                     public BGSSkinForm,
                     public BGSKeywordForm,
                     public BGSAttackDataForm,
                     public BGSPerkRankArray,
                     public BGSPropertySheet {};

class TESRace : public TESForm {
public:
    uint8_t beforeAttackData[0x78];
    BGSAttackDataForm attackData;
};

class TESRaceForm : public BaseFormComponent { public: TESRace* race; };
class BGSOverridePackCollection : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint8_t overridePackages[0x30];
};
class BGSForcedLocRefType : public BaseFormComponent { uint64_t forcedLocRefType; };
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint64_t terminal;
};
class MenuOpenCloseEvent;
template <class Event> class BSTEventSource;
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual uint32_t ProcessEvent(const Event&, BSTEventSource<Event>*);
};

class BGSAttachParentArray : public BaseFormComponent {
    uint8_t attachKeywords[0x10];
};

class TESNPC : public TESActorBase,
               public TESRaceForm,
               public BGSOverridePackCollection,
               public BGSForcedLocRefType,
               public BGSNativeTerminalForm,
               public BSTEventSink<MenuOpenCloseEvent> {
public:
    virtual void CopyFromTemplateForms(TESActorBase** templates);
    void UpdateAttachPointsFromRace(TESRace* oldRace);
    void CopyHeadData(const TESNPC* source, bool copyMorphs);
    void AutoCalcSkillsAttributes();
    TESClass* GetClass() const { return npcClass; }
    void SetClass(TESClass* value)
    {
        npcClass = value;
        Virtuals()->AddChange(this, 0x400);
    }

    BGSAttachParentArray attachParents;
    uint32_t npcData;
    uint16_t npcValue;
    uint8_t inventoryFlags;
    TESClass* npcClass;
    NPCHeadData* headData;
    BGSListForm* aiPackageList;
    TESCombatStyle* combatStyle;
    uint8_t faceData[0x18];
    NiPoint3 weight;
    float heightMin;
    float heightMax;
    union {
        CreatureSounds* creatureSounds;
        TESNPC* soundCreature;
    };
    BSFixedStringCS shortName;
    TESObjectARMO* farSkin;
    TESFurniture* furniture;
    BGSOutfit* defaultOutfit;
    BGSOutfit* sleepingOutfit;
    BGSListForm* defaultPackList;
    TESFaction* crimeFaction;
    uint8_t headPartData[0x19];
    uint8_t traitFlags;

private:
    static void CopyTemplateSkin(TESActorBaseData& data, TESObjectARMO*& skin,
                                 TESObjectARMO*& farSkin, uint16_t& npcValue, const TESNPC& source)
    {
        TESObjectARMO* templateSkin = source.skin;
        const uint16_t disposition = data.dispositionBase;
        skin = templateSkin;
        farSkin = source.farSkin;
        npcValue = source.npcValue;
        SetFormComponentWord10(&data, disposition);
    }

    void RecalculateSkillsIfReady()
    {
        if (Virtuals()->GetAutoCalc(this) && race && GetClass()) {
            if (Virtuals()->GetAutoCalc(this)) {
                AutoCalcSkillsAttributes();
            }
            Virtuals()->AddChange(this, 0x208);
        }
    }

    void SetSoundCreature(TESNPC* source);
    CreatureSounds* GetOrCreateCreatureSounds();
};

struct NPCTemplateResolver {
    TESNPC* npc;
    TESNPC*& source;
    TESActorBase**& templates;

    // Selects the template for the requested flag and resolves its own template if needed.
    TESNPC* FUN_1405c1c30(TESActorBaseData::TEMPLATE_USE_FLAG flag);
};

namespace TESObjectREFR_Events {
void SendResolveNPCTemplatesEvent(uint32_t formID);
}

extern "C" BaseFormComponent* FUN_140154b60(TESForm* form, uint32_t componentType);
extern void* GetInitializedRegistryObject25();
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;  // Current heap context.

class ScopedNPCHeapContext {
public:
    ScopedNPCHeapContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x62; }
    ~ScopedNPCHeapContext() { DAT_146a8c9c0 = previous; }

private:
    uint32_t previous;
};

// src: PC_PDB_2019 0x1405b81b0
void TESNPC::CopyFromTemplateForms(TESActorBase** templates)
{
    ScopedNPCHeapContext heapContext;
    if ((!GetUsesTemplate() && !templates) || QCopiedTemplate()) {
        return;
    }

    TESObjectREFR_Events::SendResolveNPCTemplatesEvent(formID);
    TESNPC* source = 0;
    NPCTemplateResolver resolve = {this, source, templates};

    if ((source = resolve.FUN_1405c1c30(kInventory)) && GetTemplateUseFlag(kInventory)) {
        const uint32_t containerComponent = 'TNCC';
        BaseFormComponent* container = FUN_140154b60(this, containerComponent);
        BaseFormComponent* sourceContainer = FUN_140154b60(source, containerComponent);
        container->CopyComponent(sourceContainer);
        furniture = source->furniture;
        defaultOutfit = source->defaultOutfit;
        sleepingOutfit = source->sleepingOutfit;
        inventoryFlags = source->inventoryFlags;
    }

    if ((source = resolve.FUN_1405c1c30(kBaseData)) && GetTemplateUseFlag(kBaseData)) {
        TESFullName::CopyComponent(static_cast<TESFullName*>(source));
        shortName = source->shortName;
        SetFlags(actorFlags ^ ((source->actorFlags ^ actorFlags) & 0x90284a));
        BGSNativeTerminalForm::CopyComponent(static_cast<BGSNativeTerminalForm*>(source));
    }

    if ((source = resolve.FUN_1405c1c30(kTraits)) && GetTemplateUseFlag(kTraits)) {
        deathItem = source->deathItem;
        SetVoiceType(source->voiceType);
        SetFlagBit(1, (source->actorFlags >> 0) & 1, true);
        SetFlagBit(0x80000, (source->actorFlags >> 19) & 1, true);

        TESRace* oldRace = race;
        race = source->race;
        if (oldRace != race && oldRace && oldRace->attackData.attackDataMap == attackDataMap) {
            SetAttackDataMap(race->attackData.attackDataMap);
        }
        UpdateAttachPointsFromRace(oldRace);

        heightMin = source->heightMin;
        heightMax = source->heightMax;
        weight = source->weight;
        CopyTemplateSkin(GetActorBaseData(), skin, farSkin, npcValue, *source);
        BGSDestructibleObjectForm::CopyComponent(static_cast<BGSDestructibleObjectForm*>(source));

        if (source->HasCreatureSounds() && source->creatureSounds) {
            CreatureSounds* sounds = GetOrCreateCreatureSounds();
            sounds->Copy(source->HasCreatureSounds() ? source->creatureSounds : nullptr);
        } else {
            SetSoundCreature(source->HasCreatureSounds() ? 0 : source->soundCreature);
        }

        traitFlags = source->traitFlags;
        soundTag.CopyComponent(source->Virtuals()->GetSoundTag(source), this);
        CopyBoundData(source);
        CopyHeadData(source, true);
        attachParents.CopyComponent(&source->attachParents, this);
        objectTemplate.CopyComponent(source->Virtuals()->GetObjectTemplateItems(source), this);
    }

    if (!creatureSounds) {
        if (source->HasCreatureSounds() && source->creatureSounds) {
            CreatureSounds* sounds = GetOrCreateCreatureSounds();
            sounds->Copy(source->HasCreatureSounds() ? source->creatureSounds : nullptr);
        } else {
            SetSoundCreature(source->HasCreatureSounds() ? 0 : source->soundCreature);
        }
    }

    if ((source = resolve.FUN_1405c1c30(kKeywords)) && GetTemplateUseFlag(kKeywords)) {
        BGSKeywordForm::CopyComponent(static_cast<BGSKeywordForm*>(source));
    }

    if ((source = resolve.FUN_1405c1c30(kStats)) && GetTemplateUseFlag(kStats)) {
        SetClass(source->GetClass());
        SetLevel(source->level);
        SetFlagBit(0x80, (source->actorFlags >> 7) & 1, true);
        SetCalcLevelMin(source->calcLevelMin);
        SetCalcLevelMax(source->calcLevelMax);
        SetXPValueOffset(source->xpValueOffset);
        BGSPropertySheet::CopyComponent(static_cast<BGSPropertySheet*>(source), this);
        if (UsesPlayerLevel()) {
            Virtuals()->SetAutoCalc(this, true);
        } else {
            Virtuals()->SetAutoCalc(this, source->Virtuals()->GetAutoCalc(source));
        }
        SetFlagBit(0x40000, (source->actorFlags >> 18) & 1, true);
        bleedoutOverride = source->bleedoutOverride;
    }

    if ((source = resolve.FUN_1405c1c30(kFactions)) && GetTemplateUseFlag(kFactions)) {
        CopyFactions(*source);
        crimeFaction = source->crimeFaction;
    }

    if ((source = resolve.FUN_1405c1c30(kSpellList)) && GetTemplateUseFlag(kSpellList)) {
        TESSpellList::CopyComponent(static_cast<TESSpellList*>(source));
        BGSPerkRankArray::CopyComponent(static_cast<BGSPerkRankArray*>(source));
    }

    if ((source = resolve.FUN_1405c1c30(kAIData)) && GetTemplateUseFlag(kAIData)) {
        CopyAIData(source);
        Virtuals()->SetCombatStyle(this, source->Virtuals()->GetCombatStyle(source));
        aiPackageList = source->aiPackageList;
    }

    if ((source = resolve.FUN_1405c1c30(kAIPackages)) && GetTemplateUseFlag(kAIPackages)) {
        CopyAIPackageList(source);
    }

    if ((source = resolve.FUN_1405c1c30(kDefaultPackageList)) && GetTemplateUseFlag(kDefaultPackageList)) {
        defaultPackList = source->defaultPackList;
        BGSOverridePackCollection::CopyComponent(&static_cast<BGSOverridePackCollection&>(*source));
    }

    if ((source = resolve.FUN_1405c1c30(kAttackData)) && GetTemplateUseFlag(kAttackData)) {
        if (source->attackDataMap != source->race->attackData.attackDataMap) {
            BGSAttackDataForm::CopyComponent(&static_cast<BGSAttackDataForm&>(*source));
        } else {
            SetAttackDataMap(source->attackDataMap);
        }
    }
    if (!attackDataMap) {
        SetAttackDataMap(race->attackData.attackDataMap);
    }

    RecalculateSkillsIfReady();

    for (unsigned flagIndex = 0; flagIndex < kTemplateUseFlagCount; ++flagIndex) {
        const TEMPLATE_USE_FLAG flag = static_cast<TEMPLATE_USE_FLAG>(flagIndex);
        if (GetTemplateUseFlag(flag)) {
            if (TESForm* form = GetLeveledTemplateForFlagInHierarchy(this, flag)) {
                SetTemplateForm(form, flag);
            }
        }
    }

    if (!Virtuals()->GetCombatStyle(this)) {
        Virtuals()->SetCombatStyle(this, static_cast<TESCombatStyle*>(GetInitializedRegistryObject25()));
    }
    SetCopiedTemplate(true);
}
}   // namespace f4m_1405b81b0
