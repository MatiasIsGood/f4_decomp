// src/f4staging/f4blk_140e10000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x140e11710
namespace f4m_140e11710 {
extern int DAT_1458e2998;
void FUN_1403fe4f0(void*, int);

void FUN_140e11710(void* apArg1)
{
    FUN_1403fe4f0(apArg1, DAT_1458e2998);
}
}   // namespace f4m_140e11710

// @f4 0x140e11730
namespace f4m_140e11730 {
// src: reasoned — constant 1
int FUN_140e11730()
{
    return 1;
}
}   // namespace f4m_140e11730

// @f4 0x140e11740
namespace f4m_140e11740 {
// Returns the fixed value 0x1; what the value means is not known yet.
int FUN_140e11740()
{
    return 0x1;
}
}   // namespace f4m_140e11740

// @f4 0x140e117f0
namespace f4m_140e117f0 {
// src: reasoned layout from this function: the owner (a table of pointers at +0x3C8; slot 4 means none)
struct SlotTableOwner {
    uint8_t unk000[0x3c8];
    void* slots[4];   // 3C8
};

// src: the function's name is not known. Returns the pointer in the slot, or null for slot 4.
void* FUN_140e117f0(SlotTableOwner* owner, int32_t slot)
{
    if (slot != 4) {
        return owner->slots[slot];
    }
    return 0;
}
}   // namespace f4m_140e117f0

// @f4 0x140e118e0
namespace f4m_140e118e0 {
extern "C" float FUN_140c73be0(void* self);
extern "C" void FUN_140e11ac0(void* self, void* other, float value);
extern "C" void* DAT_1459d6fd0;

struct Cls_140e118e0 {
    void* vtable;
};

extern "C" void FUN_140e118e0(void* self, Cls_140e118e0* other)
{
    if (other == nullptr) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(other);
    int type = reinterpret_cast<int (*)(void*)>(vtbl[0x338 / 8])(other);
    if (type == 2 || self == DAT_1459d6fd0) {
        float f = FUN_140c73be0(other);
        FUN_140e11ac0(self, other, f);
    }
}
}   // namespace f4m_140e118e0

// @f4 0x140e11940
namespace f4m_140e11940 {
class ActorValueInfo;
class TESBoundObject;
class TESObjectREFR { public: bool WearingObject(TESBoundObject* o, unsigned* p) const; };
class ActorValueOwner { public: virtual void v0(); virtual float GetValue(const ActorValueInfo* av) const; };
class EffectSetting
{
public:
    char unk00[0xf0];
    int unkf0;
    int unkf4;
    const ActorValueInfo* GetResistanceVariable() const;
};
class EffectItem
{
public:
    char unk00[0x10];
    EffectSetting* pEffectSetting;
    float GetMagnitude() const;
};
class MagicItem
{
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044();
    virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
    virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064();
    virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074();
    virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084();
    virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094();
    virtual void v095(); virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102();
    virtual int GetType() const;
    virtual void w000(); virtual void w001(); virtual void w002(); virtual void w003(); virtual void w004();
    virtual void w005(); virtual void w006(); virtual void w007(); virtual void w008();
    virtual bool IsFoodOrPoison() const;
};
namespace MagicUtilities { const ActorValueInfo* GetSpellResistance(const MagicItem& s); }
struct CombatFormulas { static float CalcResistedPercentage(const ActorValueInfo& av, float mag, float cur); };
extern const float DAT_142c48d60;
class MagicTargetBase
{
public:
    float FUN_140e11940(const MagicItem* apSpell, EffectItem* apEffect, TESBoundObject* apSource) const;
};
// src: PC_PDB_2019 0x140e11940
float MagicTargetBase::FUN_140e11940(const MagicItem* apSpell, EffectItem* apEffect, TESBoundObject* apSource) const
{
    if (apSpell && apEffect)
    {
        if (apSpell->GetType() == 6)
        {
            EffectSetting* es = apEffect->pEffectSetting;
            if (es && es->unkf0 == 0 && es->unkf4 == 0 && apSource && ((const TESObjectREFR*)((const char*)this - 0x110))->WearingObject(apSource, 0))
                return DAT_142c48d60;
        }
        if (apSpell->GetType() != 8 || !apSpell->IsFoodOrPoison())
        {
            const ActorValueInfo* av = MagicUtilities::GetSpellResistance(*apSpell);
            const float one = DAT_142c48d60;
            float a;
            if (av)
            {
                float cur = ((const ActorValueOwner*)((const char*)this - 0xb8))->GetValue(av);
                a = CombatFormulas::CalcResistedPercentage(*av, apEffect->GetMagnitude(), cur);
            }
            else
                a = one;
            float b = one;
            const ActorValueInfo* av2 = apEffect->pEffectSetting->GetResistanceVariable();
            if (av2)
            {
                float cur = ((const ActorValueOwner*)((const char*)this - 0xb8))->GetValue(av2);
                b = CombatFormulas::CalcResistedPercentage(*av2, apEffect->GetMagnitude(), cur);
            }
            return b * a;
        }
    }
    return DAT_142c48d60;
}
}   // namespace f4m_140e11940

// @f4 0x140e11bd0
namespace f4m_140e11bd0 {
// Reacts to a magic effect being added to an actor: refreshes the AI process flare flags the effect affects and
// triggers a pain reaction for hostile effects.

class EffectSetting;
class ActiveEffectList;

namespace MagicSystem {
    // src: PC_PDB_2019 (enum name)
    enum FlareType {
        kNoFlare
    };

    // src: PC_PDB_2019 0x14007bdb0
    FlareType CheckEffectFlares(const EffectSetting* effect);
    // src: PC_PDB_2019 0x14007bdc0
    FlareType CheckEffectTriggersFlare(const EffectSetting* effect);
}

// The base effect of a magic effect.  src: PC_PDB_2019 (class name)
class EffectSetting {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    // The Painless flag (bit 26, as in the Skyrim effect flags).  src: reasoned name
    bool IsPainless() const { return (flags >> 26) & 1; }

    uint32_t flags;
};

// One effect entry of a magic item.  src: PC_PDB_2019 (class name)
class Effect {
public:
    // src: PC_PDB_2019 0x14006d2f0
    uint32_t GetHostileFlag() const;
};

// The spell or other magic item an active effect comes from.  src: reasoned name
class MagicItem {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual int Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual bool Unk_71();
};

// src: PC_PDB_2019 (class name)
class ActiveEffect {
public:
    // src: PC_PDB_2019 0x140c4eb80
    EffectSetting* QEffectSetting() const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    MagicItem* spell;
    Effect* effect;
};

// src: PC_PDB_2019 (class name)
class AIProcess {
public:
    // src: PC_PDB_2019 0x140e78030
    bool ShouldCheckFlare(ActiveEffectList* effects, MagicSystem::FlareType flare);
    // src: PC_PDB_2019 0x140e78100
    void SetRefreshFlareFlags();
};

// src: PC_PDB_2019 (class name)
class TESForm {
public:
    virtual ~TESForm();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// src: PC_PDB_2019 (class name)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    uint32_t refCount;
    uint32_t unk0C;
};

// Receives events of one type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

namespace BGSInventoryListEvent {
    struct Event;
}

// src: PC_PDB_2019 (class name)
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: PC_PDB_2019 (class name)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder {
public:
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
};

// Something magic effects can be applied to.  src: PC_PDB_2019 (class name)
class MagicTarget {
public:
    virtual ~MagicTarget();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual ActiveEffectList* GetActiveEffectList();

protected:
    virtual void EffectAdded(ActiveEffect* effect);

public:
    uint64_t unk08;
    uint64_t unk10;
};

// src: PC_PDB_2019 (class name)
class Actor : public TESObjectREFR, public MagicTarget {
public:
    // src: PC_PDB_2019 0x140da2350
    void TriggerPain(bool hit, bool force);

protected:
    void EffectAdded(ActiveEffect* effect);

public:
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    AIProcess* currentProcess;
};

// src: PC_PDB_2019 0x140e11bd0
void Actor::EffectAdded(ActiveEffect* effect)
{
    if (!effect || !currentProcess) {
        return;
    }
    MagicSystem::FlareType flare = MagicSystem::CheckEffectFlares(effect->QEffectSetting());
    if (flare && !currentProcess->ShouldCheckFlare(GetActiveEffectList(), flare)) {
        currentProcess->SetRefreshFlareFlags();
    }
    flare = MagicSystem::CheckEffectTriggersFlare(effect->QEffectSetting());
    if (flare) {
        currentProcess->ShouldCheckFlare(GetActiveEffectList(), flare);
    }
    if (static_cast<uint8_t>(effect->effect->GetHostileFlag()) && effect->spell->Unk_67() != 4 && !effect->QEffectSetting()->IsPainless()
        && !effect->spell->Unk_71()) {
        TriggerPain(true, true);
    }
}
}   // namespace f4m_140e11bd0

// @f4 0x140e11ce0
namespace f4m_140e11ce0 {
extern "C" void* FUN_140c4eb80(void* self);
extern "C" int FUN_14007bdb0(void* self);
extern "C" void FUN_140e78100(void* self);

struct Cls_140e11ce0 {
    uint8_t unk00[0x1f0];
    void* ptr1f0;
};

extern "C" void FUN_140e11ce0(Cls_140e11ce0* self, void* arg)
{
    if (arg == nullptr) {
        return;
    }
    if (self->ptr1f0 != nullptr) {
        void* p = FUN_140c4eb80(arg);
        if (FUN_14007bdb0(p) != 0) {
            FUN_140e78100(self->ptr1f0);
        }
    }
}
}   // namespace f4m_140e11ce0

// @f4 0x140e11d30
namespace f4m_140e11d30 {
class Actor;
class MagicItem;
class EffectItem;
class ActorValueInfo;
class NiAVObject;
class ModelReferenceEffect;

extern SettingT<GameSettingCollection> fMagicAbsorbVisualTimer;

namespace BSRandom {
unsigned int UnsignedInt(unsigned int maximum);
}

float GetAdjustedNonnegativeAmount(const void* effect, void* target);

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    ActorValueInfo* absorbChance;
    ActorValueInfo* actionPoints;
};

enum ACTOR_VALUE_MODIFIER { kDamageModifier = 2 };

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& value) const;
    virtual float GetBaseActorValue(const ActorValueInfo& value) const;
    virtual void SetBaseActorValue(const ActorValueInfo& value, float amount);
    virtual void ModBaseActorValue(const ActorValueInfo& value, float amount);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER modifier, const ActorValueInfo& value, float amount);
};

class TESObjectREFRPrimary {
public:
    virtual ~TESObjectREFRPrimary();

private:
    unsigned char formAndReferenceInterfaces[0x50];
};

class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {
    unsigned char referenceState[0xb0];
};

class MagicTarget {
protected:
    virtual bool CheckAbsorb(Actor* caster, MagicItem* spell, const EffectItem* effect);

private:
    unsigned char magicTargetState[0x10];
};

class AIProcess {
public:
    float GetAbsorbTimer() const;
    void SetAbsorbTimer(float duration);
};

enum PROCESS_TYPE { kHighProcess = 0 };
extern "C" PROCESS_TYPE FUN_140db8920(const Actor* actor);

class TESForm {
public:
    bool IsArtObject() const { return formType == 0x81; }

private:
    unsigned char formData[0x1a];
    unsigned char formType;
};

class BGSArtObject : public TESForm {};

class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager> {
    unsigned char beforeAbsorbArt[0x7c8];
public:
    TESForm* absorbArt;
};

class ReferenceEffect {
public:
    template <class Art, class Effect>
    static Effect* InstantiateTransientHitEffect(TESObjectREFR* target, Art* art, float duration, TESObjectREFR* facing,
                                                  bool attachToCamera, bool inheritRotation, NiAVObject* node, bool useRoot);
};

class Actor : public TESObjectREFR, public MagicTarget {
public:
    float GetActorValue(const ActorValueInfo& value) const override;
    void ModActorValue(ACTOR_VALUE_MODIFIER modifier, const ActorValueInfo& value, float amount) override;

protected:
    bool CheckAbsorb(Actor* caster, MagicItem* spell, const EffectItem* effect) override;

private:
    unsigned char actorState[0x300 - 0x128];
    AIProcess* currentProcess;
};

// src: PC_PDB_2019 0x140e11d30
bool Actor::CheckAbsorb(Actor* caster, MagicItem*, const EffectItem* effect) {
    const int roll = static_cast<int>(BSRandom::UnsignedInt(0xffffffff) % 100);
    const ActorValueInfo& absorbChance = *ActorValue::QInstance().absorbChance;
    const int chance = static_cast<int>(GetActorValue(absorbChance));
    if (roll < chance) {
        const ActorValueInfo& actionPoints = *ActorValue::QInstance().actionPoints;
        ModActorValue(kDamageModifier, actionPoints, GetAdjustedNonnegativeAmount(effect, 0));
        if (FUN_140db8920(this) == kHighProcess && !(currentProcess->GetAbsorbTimer() > 0.0f)) {
            TESForm* form = BGSDefaultObjectManager::QInstance().absorbArt;
            if (form && form->IsArtObject()) {
                const float duration = fMagicAbsorbVisualTimer.uValue.f;
                ReferenceEffect::InstantiateTransientHitEffect<BGSArtObject, ModelReferenceEffect>(
                    this, static_cast<BGSArtObject*>(form), duration, caster, false, true, 0, false);
                currentProcess->SetAbsorbTimer(duration);
                return true;
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140e11d30

// @f4 0x140e11e80
namespace f4m_140e11e80 {
struct FUN_140e11e80_Node
{
    void*               item; // 0x00
    uint64_t            unk08;
    FUN_140e11e80_Node* next; // 0x10
};

// Reasoned: whether the list (0x408) contains the item.
struct FUN_140e11e80_Object
{
    bool FUN_140e11e80(void* item) const;

    uint8_t             unk00[0x408];
    FUN_140e11e80_Node* list; // 0x408
};

bool FUN_140e11e80_Object::FUN_140e11e80(void* item) const
{
    bool found = false;
    for (const FUN_140e11e80_Node* node = list; node && !found; node = node->next)
        found = node->item == item;
    return found;
}
}   // namespace f4m_140e11e80

// @f4 0x140e11eb0
namespace f4m_140e11eb0 {
class BGSSaveFormBuffer;
class TESForm;

class BGSSaveLoadBuffer
{
public:
    uint8_t* data;
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* source, uint32_t size, uint32_t elementSize, uint32_t flags);

    template <class T>
    void SaveData(T value)
    {
        const uint32_t nextPosition = iBufferPosition + sizeof(T);
        if (nextPosition > iBufferSize)
            ExpandBuffer(nextPosition);
        *reinterpret_cast<T*>(Buffer.data + iBufferPosition) = value;
        iBufferPosition = nextPosition;
    }

    void SaveData(const void* source, uint32_t size)
    {
        if (size == 4)
            SaveData(*static_cast<const uint32_t*>(source));
        else if (size == 2)
            SaveData(*static_cast<const uint16_t*>(source));
        else
            SaveDataEndian(source, size, size, 0);
    }

protected:
    void ExpandBuffer(uint32_t newSize);

private:
    BGSSaveLoadBuffer Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint64_t Header[2];
    TESForm* pForm;
};

// One power being cast, kept in a singly linked list.
class CastPowerItem
{
public:
    uint32_t ItemsInList() const
    {
        uint32_t uiCount = 1;
        for (const CastPowerItem* pItem = pNext; pItem; pItem = pItem->pNext)
            ++uiCount;
        return uiCount;
    }

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    TESForm* pPower;
    float fTimer;
    CastPowerItem* pNext;
};

class Actor
{
public:
    void SaveCastPowers(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t uiReferenceData[0x408];
    CastPowerItem* pCastPowerItems;
};

// src: PC_PDB_2019 0x140e11eb0
void Actor::SaveCastPowers(BGSSaveFormBuffer* apSaveGameBuffer)
{
    uint32_t icount;
    if (pCastPowerItems)
    {
        icount = pCastPowerItems->ItemsInList();
        apSaveGameBuffer->SaveData(&icount, sizeof icount);
        pCastPowerItems->SaveGame(apSaveGameBuffer);
    }
    else
    {
        icount = 0;
        apSaveGameBuffer->SaveData(&icount, sizeof icount);
    }
}
}   // namespace f4m_140e11eb0

// @f4 0x140e11f70
namespace f4m_140e11f70 {
struct Object_140e11f70;
struct Object2_140e11f70;

void FUN_140d06e20(void* reader, uint32_t* out, uint32_t count, uint32_t itemSize);
void FUN_140d06bc0(void* reader, uint32_t* out);
Object2_140e11f70* FUN_140152c90(uint32_t formId);
void FUN_140e11ac0(void* target, Object_140e11f70* spell, float magnitude);

extern void* DAT_1436cec50;
extern void* DAT_1436cb140;

void FUN_140e11f70(void* target, void* reader)
{
    uint32_t count;
    FUN_140d06e20(reader, &count, 4, 4);
    if (count != 0)
    {
        do
        {
            --count;
            uint32_t formId = 0;
            FUN_140d06bc0(reader, &formId);
            Object2_140e11f70* form = FUN_140152c90(formId);
            Object_140e11f70* spell = (Object_140e11f70*)__RTDynamicCast(
                form, 0, &DAT_1436cb140, &DAT_1436cec50, 0);
            float magnitude;
            FUN_140d06e20(reader, (uint32_t*)&magnitude, 4, 4);
            FUN_140e11ac0(target, spell, magnitude);
        } while (count != 0);
    }
}
}   // namespace f4m_140e11f70
