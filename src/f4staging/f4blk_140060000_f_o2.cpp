// src/f4staging/f4blk_140060000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14006f530
namespace f4m_14006f530 {
// Public layout reference: CommonLibF4 EffectSetting and TESForm.
class TESForm {
public:
    virtual ~TESForm();
    virtual void ReservedSlot01();
    virtual void ReservedSlot02();
    virtual void ReservedSlot03();
    virtual void ReservedSlot04();
    virtual void ReservedSlot05();
    virtual void ReservedSlot06();
    virtual void ReservedSlot07();
    virtual void ReservedSlot08();
    virtual void ReservedSlot09();
    virtual void ReservedSlot0A();
    virtual void ReservedSlot0B();
    virtual void ReservedSlot0C();
    virtual void ReservedSlot0D();
    virtual void ReservedSlot0E();
    virtual void ReservedSlot0F();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();
    virtual void ReservedSlot13();
    virtual void ReservedSlot14();
    virtual void ReservedSlot15();
    virtual void ReservedSlot16();
    virtual void ReservedSlot17();
    virtual void ReservedSlot18();
    virtual void ReservedSlot19();
    virtual void ReservedSlot1A();
    virtual void ReservedSlot1B();
    virtual void ReservedSlot1C();
    virtual void ReservedSlot1D();
    virtual void ReservedSlot1E();
    virtual void ReservedSlot1F();
    virtual void ReservedSlot20();
    virtual void ReservedSlot21();
    virtual void ReservedSlot22();
    virtual void ReservedSlot23();
    virtual void ReservedSlot24();
    virtual void ReservedSlot25();
    virtual void ReservedSlot26();
    virtual void ReservedSlot27();
    virtual void ReservedSlot28();
    virtual void ReservedSlot29();
    virtual void ReservedSlot2A();
    virtual void ReservedSlot2B();
    virtual void ReservedSlot2C();
    virtual void ReservedSlot2D();
    virtual void ReservedSlot2E();
    virtual void ReservedSlot2F();
    virtual void ReservedSlot30();
    virtual void ReservedSlot31();
    virtual void ReservedSlot32();
    virtual void ReservedSlot33();
    virtual void ReservedSlot34();
    virtual void ReservedSlot35();
    virtual void ReservedSlot36();
    virtual void ReservedSlot37();
    virtual void ReservedSlot38();
    virtual void ReservedSlot39();
    virtual void ReservedSlot3A();
    virtual void ReservedSlot3B();
    virtual void ReservedSlot3C();
    virtual void ReservedSlot3D();
    virtual void ReservedSlot3E();
    virtual void ReservedSlot3F();
    virtual void ReservedSlot40();

    virtual void SetFormID(uint32_t id, bool updateFile);
    uint64_t sourceFiles;
    uint32_t formFlags;
    bool IsTemporary() const { return ((formFlags >> 14) & 1) != 0; }
    uint32_t formID;
    unsigned char formState[8];
};
class ActorValueInfo;
class ActorValueInfo;
class TESObjectLIGH;
class TESEffectShader;
class TESEffectShader;
class ActorValueInfo;
class BGSProjectile;
class BGSExplosion;
class ActorValueInfo;
class BGSArtObject;
class BGSArtObject;
class BGSImpactDataSet;
class BGSDualCastData;
class BGSArtObject;
class BGSReferenceEffect;
class BGSReferenceEffect;
class SpellItem;
class TESImageSpaceModifier;
class BGSPerk;

struct EffectSettingData {
    uint32_t flags;
    float baseCost;
    TESForm* associatedForm;
    ActorValueInfo* associatedSkill;
    ActorValueInfo* resistVariable;
    int16_t numCounterEffects;
    TESObjectLIGH* light;
    float taperWeight;
    TESEffectShader* effectShader;
    TESEffectShader* enchantEffect;
    int32_t minimumSkill;
    int32_t spellmakingArea;
    float spellmakingChargeTime;
    float taperCurve;
    float taperDuration;
    float secondaryAVWeight;
    uint32_t archetype;
    ActorValueInfo* primaryAV;
    BGSProjectile* projectileBase;
    BGSExplosion* explosion;
    uint32_t castingType;
    uint32_t delivery;
    ActorValueInfo* secondaryAV;
    BGSArtObject* castingArt;
    BGSArtObject* hitEffectArt;
    BGSImpactDataSet* impactDataSet;
    float skillUsageMult;
    BGSDualCastData* dualCastData;
    float dualCastScale;
    BGSArtObject* enchantEffectArt;
    BGSReferenceEffect* hitVisuals;
    BGSReferenceEffect* enchantVisuals;
    SpellItem* equipAbility;
    TESImageSpaceModifier* imageSpaceMod;
    BGSPerk* perk;
    int32_t castingSoundLevel;
    float aiScore;
    float aiDelayTime;

};
struct CounterEffects {
    const void* first;
    const void* next;
};
struct BGSLocalizedString {
    const char* text;
    void FUN_141b42850(const BGSLocalizedString&) throw();
};
struct TESCondition {
    void* head;
    void FUN_14072ac20(const TESCondition&, void*) throw();
};
class EffectSetting : public TESForm {
public:
    void Copy(TESForm* form);
    unsigned char components[0x50];
    EffectSettingData data;
    CounterEffects counterEffects;
    unsigned char effectSounds[0x18];
    BGSLocalizedString description;
    uint32_t effectLoadedCount;
    uint32_t associatedItemLoadedCount;
    TESCondition conditions;
};
struct TESDataHandler;
extern TESDataHandler* DAT_1458cf080;
void FUN_140154610(TESForm*, TESForm*) throw();
void FUN_14006c3e0(uint32_t archetype, uint32_t* flags, uint32_t* settings) throw();
void FUN_14006f970(EffectSetting*, const CounterEffects&) throw();
uint32_t FUN_140115740(TESDataHandler*) throw();

static_assert(sizeof(EffectSettingData) == 0x100, "Effect setting data layout");
static_assert(sizeof(EffectSetting) == 0x1b0, "Effect setting layout");

// src: CommonLibF4 EffectSetting and TESForm copy interface.
void EffectSetting::Copy(TESForm* form)
{
    const auto* source = dynamic_cast<EffectSetting*>(form);
    if (!source)
        return;

    FUN_140154610(this, form);
    auto& target = data;
    const auto& from = source->data;
    const uint32_t noDurationOrMagnitude = (1u << 9) | (1u << 10);

    target.flags = from.flags;
    target.baseCost = from.baseCost;

    const float secondaryWeight = from.secondaryAV ? from.secondaryAVWeight : 0.0f;
    target.secondaryAVWeight = target.secondaryAV ? secondaryWeight : 0.0f;

    const uint32_t archetype = from.archetype;
    uint32_t archetypeFlags = 0;
    uint32_t archetypeSettings = 0;
    target.archetype = archetype;
    FUN_14006c3e0(archetype, &archetypeFlags, &archetypeSettings);
    if (archetypeFlags)
        target.flags |= archetypeFlags;

    target.castingType = from.castingType;
    target.delivery = from.delivery;
    const float taperDuration = !(from.flags & noDurationOrMagnitude) ? from.taperDuration : 0.0f;
    if (!(target.flags & noDurationOrMagnitude) && taperDuration >= 0.0f)
        target.taperDuration = taperDuration;

    const float taperWeight = !(from.flags & noDurationOrMagnitude) ? from.taperWeight : 0.0f;
    if (!(target.flags & noDurationOrMagnitude))
        target.taperWeight = taperWeight;

    const float taperCurve = !(from.flags & noDurationOrMagnitude) ? from.taperCurve : 0.0f;
    if (!(target.flags & noDurationOrMagnitude))
        target.taperCurve = taperCurve;

    target.minimumSkill = from.minimumSkill;
    target.spellmakingArea = from.spellmakingArea;
    target.spellmakingChargeTime = from.spellmakingChargeTime;
    target.dualCastScale = from.dualCastScale;
    target.skillUsageMult = from.skillUsageMult;
    target.castingSoundLevel = from.castingSoundLevel;
    target.aiScore = from.aiScore;
    target.aiDelayTime = from.aiDelayTime;
    target.primaryAV = from.primaryAV;
    target.secondaryAV = from.secondaryAV;
    target.resistVariable = from.resistVariable;
    target.associatedSkill = from.associatedSkill;
    target.associatedForm = from.associatedForm;
    target.light = from.light;
    target.effectShader = from.effectShader;
    target.enchantEffect = from.enchantEffect;
    target.projectileBase = from.projectileBase;
    target.explosion = from.explosion;
    target.castingArt = from.castingArt;
    target.hitEffectArt = from.hitEffectArt;
    target.impactDataSet = from.impactDataSet;
    target.dualCastData = from.dualCastData;
    target.enchantEffectArt = from.enchantEffectArt;
    target.hitVisuals = from.hitVisuals;
    target.enchantVisuals = from.enchantVisuals;
    target.equipAbility = from.equipAbility;
    target.perk = from.perk;
    target.imageSpaceMod = from.imageSpaceMod;

    FUN_14006f970(this, source->counterEffects);
    description.FUN_141b42850(source->description);
    conditions.FUN_14072ac20(source->conditions, nullptr);

    if (!IsTemporary() && formID == 0)
        SetFormID(FUN_140115740(DAT_1458cf080), true);
}
}   // namespace f4m_14006f530

// @f4 0x14006f870
namespace f4m_14006f870 {
// Clears a magic effect form's data: frees its effect sounds, then clears its conditions.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
// A BSTArray's layout over the shared headers: its heap block, then its element count.
struct SoundPairArray
{
    // Frees the heap block and empties the array.
    void FreeBlock()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class TESCondition
{
public:
    void FUN_14072aec0();

    void* head;                          // src: CommonLibF4 TESCondition.h
};

// src: RTTI (EffectSetting)
class EffectSetting
{
public:
    void FUN_14006f870();

    unsigned char unknown000[0x180];
    SoundPairArray effectSounds;
    unsigned char unknown198[0x10];
    TESCondition conditions;
};

void EffectSetting::FUN_14006f870()
{
    effectSounds.FreeBlock();
    conditions.FUN_14072aec0();
}
}   // namespace f4m_14006f870

// @f4 0x14006f8c0
namespace f4m_14006f8c0 {
class ActorValueInfo
{
public:
    enum { kDamageIncreasesValue = 1u << 26 };

    unsigned char precedingData[0x16C];
    uint32_t flags;
};

class EffectSetting
{
public:
    enum { kDetrimental = 1u << 2 };

    unsigned char precedingData[0x70];
    uint32_t flags;

    bool ShouldNegateMagnitude(const ActorValueInfo& actorValue);
};

// src: PC_PDB_2019 0x14006f8c0
bool EffectSetting::ShouldNegateMagnitude(const ActorValueInfo& actorValue)
{
    const bool detrimental = (flags & kDetrimental) != 0;
    const bool damageIncreasesValue = (actorValue.flags & ActorValueInfo::kDamageIncreasesValue) != 0;
    return (detrimental && !damageIncreasesValue) || (!detrimental && damageIncreasesValue);
}
}   // namespace f4m_14006f8c0

// @f4 0x14006f8f0
namespace f4m_14006f8f0 {
struct EffectSetting;

struct EffectSetting
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

extern __declspec(thread) int DAT_146a8c9c0;
void FUN_1401b2e60(void*, void*);
unsigned char FUN_1401b3030(void*, void*);

void FUN_14006f8f0(EffectSetting* apThis, void* apEffectName)
{
    if (FUN_1401b3030(&apThis->m28, apEffectName) == 0)
    {
        int value = DAT_146a8c9c0;
        DAT_146a8c9c0 = 0x62;
        FUN_1401b2e60(&apThis->m28, apEffectName);
        DAT_146a8c9c0 = value;
    }
}
}   // namespace f4m_14006f8f0

// @f4 0x14006f970
namespace f4m_14006f970 {
// EffectSetting::SetCounterEffects  // src: PDB 1.10.155
struct BSSimpleList {
    void* m_item;
    BSSimpleList* m_pkNext;
};

struct EffectSetting {
    char pad0[0x90];
    volatile unsigned short iNumCounterEffects;
    char pad1[0xDE];
    BSSimpleList counterEffects;

    void FUN_14006f970(const BSSimpleList* arCounterEffects);
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_140071ee0(void*, void*, void*);
void* FUN_141b0efd0(void*, unsigned int, void*, bool);
void FUN_141b0f2e0(void*, void*, bool);
void FUN_141b0f450(void*, void*);

void EffectSetting::FUN_14006f970(const BSSimpleList* arCounterEffects)
{
    BSSimpleList* node;
    BSSimpleList* next;
    void* item;
    void* mem;
    BSSimpleList* newNode;
    const BSSimpleList* list = arCounterEffects;

    if (counterEffects.m_pkNext != nullptr) {
        do {
            next = counterEffects.m_pkNext->m_pkNext;
            counterEffects.m_pkNext->m_pkNext = nullptr;
            node = counterEffects.m_pkNext;
            if (node != nullptr) {
                FUN_140071ee0(node, nullptr, nullptr);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, node, false);
            }
            counterEffects.m_pkNext = next;
        } while (next != nullptr);
    }

    counterEffects.m_item = nullptr;
    iNumCounterEffects = 0;

    for (; list != nullptr; list = list->m_pkNext) {
        item = list->m_item;
        if (item == nullptr)
            break;
        if (counterEffects.m_item != nullptr) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            mem = FUN_141b0efd0(&DAT_1438cc980, 16, nullptr, false);
            if (mem != nullptr) {
                void* oldTail = counterEffects.m_item;
                newNode = (BSSimpleList*)mem;
                newNode->m_pkNext = nullptr;
                newNode->m_item = oldTail;
            } else {
                newNode = nullptr;
            }
            newNode->m_pkNext = counterEffects.m_pkNext;
            counterEffects.m_pkNext = newNode;
        }
        counterEffects.m_item = item;
        ++iNumCounterEffects;
    }
}
}   // namespace f4m_14006f970

// @f4 0x14006fad0
namespace f4m_14006fad0 {
struct Other {
    char pad[0x20];
    void* field20;
};

struct Self {
    char pad[0x78];
    Other* ptr78;
    char pad2[8];
    void* field88;
    char pad3[0x40];
    int fieldD0;
};

void* FUN_14006fad0(Self* self)
{
    if (self->fieldD0 == 0x2d) {
        Other* o = self->ptr78;
        if (o)
            return o->field20;
        return 0;
    }
    return self->field88;
}
}   // namespace f4m_14006fad0

// @f4 0x14006fb00
namespace f4m_14006fb00 {
// src: PC_PDB_2019 0x14006fb00 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* FUN_14006e5e0(uint8_t*);
uint8_t* FUN_141b0efd0(uint8_t*, uint64_t, uint32_t, bool);
void FUN_141b0f450(uint8_t*, uint8_t*);

uint8_t* FUN_14006fb00()
{
    uint8_t* v0;
    uint8_t* r0;
    uint8_t* r1;
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
    }
    r0 = FUN_141b0efd0(DAT_1438cc980, (uint64_t)0x1b0, 0, false);
    if (((uint64_t)r0 != (uint64_t)0)) {
        r1 = FUN_14006e5e0(r0);
        v0 = r1;
    } else {
        v0 = 0;
    }
    *(uint32_t*)(v0 + 0x70) = 0;
    *(uint64_t*)(v0 + 0x80) = (uint64_t)0;
    return v0;
}
}   // namespace f4m_14006fb00

// @f4 0x14006fb70
namespace f4m_14006fb70 {
struct EffectSetting;

struct EffectForm
{
    const void* methods;
    const void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct EffectName
{
    const void* methods;
    const char* text;
};

struct EffectMenuDisplay
{
    const void* methods;
    const void* displayObject;
};

struct EffectKeywords
{
    const void* methods;
    const void* keywordInterface;
    const void* keywords;
    uint32_t count;
};

struct EffectProperties
{
    uint32_t flags;
    float baseCost;
    const void* associatedForm;
    const void* associatedSkill;
    const void* resistance;
    uint16_t counterEffectCount;
    const void* light;
    float taperWeight;
    const void* effectShader;
    const void* enchantmentShader;
    int32_t minimumSkill;
    int32_t craftingArea;
    float craftingChargeTime;
    float taperCurve;
    float taperDuration;
    float secondaryValueWeight;
    int32_t archetype;
    const void* primaryActorValue;
    const void* projectile;
    const void* explosion;
    int32_t castingType;
    int32_t delivery;
};

struct EffectSetting
{
    EffectForm form;
    EffectName name;
    EffectMenuDisplay menu;
    EffectKeywords keywords;
    bool (*validateFilter)(EffectSetting* candidate, void* context);
    void* filterContext;
    EffectProperties properties;
};

// EffectSetting::FilterCompare (this = the candidate); the low byte of the 0/1 result is returned.
// src: PC_PDB_2019 0x14006fb70
uint8_t FUN_14006fb70(EffectSetting* candidate, const EffectSetting* filter,
                   bool matchAnyFlag, uint32_t excludedFlags)
{
    if (!filter)
        return true;

    uint32_t accepted = 0;
    if (!filter->validateFilter || filter->validateFilter(candidate, filter->filterContext))
    {
        const uint32_t requiredFlags = filter->properties.flags;
        bool flagsMatch = true;
        if (requiredFlags)
        {
            if (matchAnyFlag)
                flagsMatch = (candidate->properties.flags & requiredFlags) != 0;
            else
                flagsMatch = (candidate->properties.flags & requiredFlags) == requiredFlags;
        }

        if (flagsMatch)
        {
            uint32_t passesExclusion = 1;
            if (excludedFlags)
                passesExclusion = (candidate->properties.flags & excludedFlags) != excludedFlags;

            if (passesExclusion)
                accepted = candidate->properties.associatedSkill == filter->properties.associatedSkill &&
                    candidate->properties.castingType == filter->properties.castingType &&
                    candidate->properties.delivery == filter->properties.delivery;
        }
    }
    return static_cast<uint8_t>(accepted);
}
}   // namespace f4m_14006fb70

// @f4 0x14006fc80
namespace f4m_14006fc80 {
extern "C" void FUN_14006c3e0(uint32_t value, uint32_t* flags, uint32_t* secondaryFlags);

// src: reasoned name
void SetValueAndApplyFlags(void* object, uint32_t value)
{
    uint8_t* bytes = static_cast<uint8_t*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0xd0) = value;

    uint32_t flags = 0;
    uint32_t secondaryFlags = 0;
    FUN_14006c3e0(value, &flags, &secondaryFlags);

    if (flags != 0) {
        *reinterpret_cast<uint32_t*>(bytes + 0x70) |= flags;
    }
}
}   // namespace f4m_14006fc80

// @f4 0x14006fcd0
namespace f4m_14006fcd0 {
extern const char* FUN_14006c380(int32_t archetype);

const char* FUN_14006fcd0(const void* effectSetting)
{
    const char* record = static_cast<const char*>(effectSetting);
    const int32_t archetype = *reinterpret_cast<const int32_t*>(record + 0xD0);
    return FUN_14006c380(archetype);
}
}   // namespace f4m_14006fcd0

// @f4 0x14006fcf0
namespace f4m_14006fcf0 {
extern "C" void* FUN_1404ace70(void* a, unsigned int b);

struct Other {
    char pad[0x88];
    void* field88;
};

struct Self {
    char pad[0x110];
    void* field110;
    char pad2[8];
    Other* ptr120;
};

void* FUN_14006fcf0(Self* self, bool useAlt, unsigned int c)
{
    void* result = self->field110;
    if (useAlt) {
        Other* o = self->ptr120;
        if (o) {
            void* alt = o->field88;
            if (alt)
                result = alt;
        }
    }
    if (result)
        return FUN_1404ace70(result, c);
    return 0;
}
}   // namespace f4m_14006fcf0

// @f4 0x14006fd30
namespace f4m_14006fd30 {
struct Other {
    char pad[0x1a];
    unsigned char byte1A;
};

struct Self {
    char pad[0x78];
    Other* ptr78;
};

void* FUN_14006fd30(Self* self)
{
    Other* o = self->ptr78;
    if (o && o->byte1A == 4)
        return o;
    return 0;
}
}   // namespace f4m_14006fd30

// @f4 0x14006fd50
namespace f4m_14006fd50 {
struct PluginFileList;
struct KeywordQueryContext;

struct Form
{
    void** dispatch;
    PluginFileList* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct EffectSetting
{
    const Form* GetAssociatedForm() const
    {
        const size_t associatedFormOffset = 0x30;
        return *reinterpret_cast<const Form* const*>(reinterpret_cast<const char*>(this) + associatedFormOffset);
    }

    int32_t GetArchetype() const
    {
        const size_t archetypeOffset = 0x88;
        return *reinterpret_cast<const int32_t*>(reinterpret_cast<const char*>(this) + archetypeOffset);
    }

    bool FUN_14006fd50(const Form* keyword, const KeywordQueryContext* context) const;
};

bool FUN_140141320(const EffectSetting* effect, const Form* keyword, const KeywordQueryContext* context);
uint32_t FUN_14006c410(int32_t archetype);

bool EffectSetting::FUN_14006fd50(const Form* keyword, const KeywordQueryContext* context) const
{
    bool hasKeyword = FUN_140141320(this, keyword, context);
    if (!hasKeyword && FUN_14006c410(GetArchetype()) == 4 && keyword)
    {
        const Form* associated = GetAssociatedForm();
        if (!associated || associated->type != 4)
            associated = 0;
        hasKeyword = keyword == associated;
    }
    return hasKeyword;
}
}   // namespace f4m_14006fd50

// @f4 0x14006fdd0
namespace f4m_14006fdd0 {
struct Cls_14006fdd0 {
    uint8_t unk00[0x180];
    uint8_t* unk180;
    uint8_t unk188[8];
    uint32_t unk190;
};

extern "C" void* FUN_14006fdd0(Cls_14006fdd0* self, uint32_t key)
{
    uint32_t count = self->unk190;
    void* result = nullptr;
    uint32_t i = 0;
    do {
        if (i >= count) {
            break;
        }
        uint64_t idx = static_cast<uint64_t>(i) + static_cast<uint64_t>(i);
        if (*reinterpret_cast<uint32_t*>(self->unk180 + idx * 8) == key) {
            result = *reinterpret_cast<void**>(self->unk180 + idx * 8 + 8);
        }
        ++i;
    } while (result == nullptr);
    return result;
}
}   // namespace f4m_14006fdd0

// @f4 0x14006fe10
namespace f4m_14006fe10 {
namespace MagicSystem {
enum SoundID { kSoundNone };
}

class BGSSoundDescriptorForm;

template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase {
    T* begin() { return static_cast<T*>(this->data); }
};

struct EffectSettingBase {
    void* formVtable;
    uint64_t formData[3];
    void* fullNameVtable;
    uint64_t fullName;
    void* displayVtable;
    uint64_t displayObject;
    void* keywordVtable;
    uint64_t keywords[3];
    void* pFilterValidationFunction;
    void* pFilterValidationItem;
    uint64_t data[32];
    uint64_t counterEffects[2];
};

class EffectSetting : public EffectSettingBase {
public:
    struct SoundPair {
        MagicSystem::SoundID id;
        BGSSoundDescriptorForm* sound;
    };
    void SetSound(MagicSystem::SoundID aeID, BGSSoundDescriptorForm* apSound);
    BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator> EffectSounds;
};

uint32_t FUN_140070940(void* array, MagicSystem::SoundID id, BGSSoundDescriptorForm* sound);
void FUN_140071e80(void* array, uint32_t index, uint32_t count);

// src: PC_PDB_2019 0x14006fe10
void EffectSetting::SetSound(MagicSystem::SoundID aeID, BGSSoundDescriptorForm* apSound)
{
    uint32_t i = 0;
    bool found = false;
    while (!found && i < EffectSounds.size) {
        if (EffectSounds.begin()[i].id == aeID)
            found = true;
        else
            ++i;
    }
    if (apSound) {
        if (found)
            EffectSounds.begin()[i].sound = apSound;
        else
            FUN_140070940(&EffectSounds, aeID, apSound);
    } else if (found) {
        FUN_140071e80(&EffectSounds, i, 1);
    }
}
}   // namespace f4m_14006fe10

// @f4 0x14006fea0
namespace f4m_14006fea0 {
struct Other {
    char pad[0x68];
    void* field68;
};

struct Self {
    char pad[0xe0];
    void* defaultE0;
    char pad2[0x38];
    Other* ptr120;
};

void* FUN_14006fea0(Self* self, bool useAlt)
{
    void* result = self->defaultE0;
    if (useAlt) {
        Other* o = self->ptr120;
        if (o) {
            void* alt = o->field68;
            if (alt)
                result = alt;
        }
    }
    return result;
}
}   // namespace f4m_14006fea0

// @f4 0x14006fed0
namespace f4m_14006fed0 {
struct Other {
    char pad[0x70];
    void* field70;
};

struct Self {
    char pad[0xe8];
    void* defaultE8;
    char pad2[0x30];
    Other* ptr120;
};

void* FUN_14006fed0(Self* self, bool useAlt)
{
    void* result = self->defaultE8;
    if (useAlt) {
        Other* o = self->ptr120;
        if (o) {
            void* alt = o->field70;
            if (alt)
                result = alt;
        }
    }
    return result;
}
}   // namespace f4m_14006fed0

// @f4 0x14006ff00
namespace f4m_14006ff00 {
struct Holder {
    char pad[0x28];
    void* field28;
};

struct Other {
    char pad[0x78];
    void* field78;
};

struct Self {
    char pad[0xa8];
    void* fieldA8;
    char pad2[0x70];
    Other* ptr120;
    char pad3[0x10];
    Holder* ptr138;
};

void* FUN_14006ff00(Self* self, bool useAlt)
{
    void* result;
    if (self->ptr138)
        result = self->ptr138->field28;
    else
        result = self->fieldA8;
    if (useAlt) {
        Other* o = self->ptr120;
        if (o) {
            void* alt = o->field78;
            if (alt)
                result = alt;
        }
    }
    return result;
}
}   // namespace f4m_14006ff00

// @f4 0x14006ff40
namespace f4m_14006ff40 {
struct Holder {
    char pad[0x20];
    void* field20;
};

struct Other {
    char pad[0x80];
    void* field80;
};

struct Self {
    char pad[0x108];
    void* field108;
    char pad2[0x10];
    Other* ptr120;
    char pad3[0x10];
    Holder* ptr138;
};

void* FUN_14006ff40(Self* self, bool useAlt)
{
    void* result;
    if (self->ptr138)
        result = self->ptr138->field20;
    else
        result = self->field108;
    if (useAlt) {
        Other* o = self->ptr120;
        if (o) {
            void* alt = o->field80;
            if (alt)
                result = alt;
        }
    }
    return result;
}
}   // namespace f4m_14006ff40

// @f4 0x14006ff80
namespace f4m_14006ff80 {
struct Other {
    char pad[0x88];
    void* field88;
};

struct Self {
    char pad[0x110];
    void* field110;
    char pad2[8];
    Other* ptr120;
};

void* FUN_14006ff80(Self* self, bool useAlt)
{
    void* result = self->field110;
    if (useAlt) {
        Other* o = self->ptr120;
        if (o) {
            void* alt = o->field88;
            if (alt)
                result = alt;
        }
    }
    return result;
}
}   // namespace f4m_14006ff80

// @f4 0x14006ffb0
namespace f4m_14006ffb0 {
struct Other {
    char pad[0x134];
    unsigned int flags;
};

struct Self {
    char pad[0xe8];
    Other* ptrE8;
};

bool FUN_14006ffb0(Self* self)
{
    Other* o = self->ptrE8;
    if (o) {
        unsigned int bits = o->flags;
        unsigned char bit = (unsigned char)(bits >> 7);
        if (bit & 1)
            return true;
    }
    return false;
}
}   // namespace f4m_14006ffb0

// @f4 0x14006ffe0
namespace f4m_14006ffe0 {
struct ReferenceState
{
    uint8_t stateHeader[0x80];
    void* activeObject;
    void* auxiliaryObject;
    uint8_t flags;
};

struct ObjectReference
{
    uint8_t referenceHeader[0x120];
    ReferenceState* state;
};

bool FUN_14006ffe0(const ObjectReference* reference)
{
    const ReferenceState* state = reference->state;
    if (state && state->activeObject && !(state->flags & 1))
        return true;
    return false;
}
}   // namespace f4m_14006ffe0
