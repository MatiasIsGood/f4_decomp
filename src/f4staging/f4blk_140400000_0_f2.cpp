// src/f4staging/f4blk_140400000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <functional>

// @f4 0x140400470
namespace f4m_140400470 {
// Stand-ins for the engine types this function touches.  src: PC_PDB_2019 0x140400470
class BGSInventoryList;

class BGSInventoryList {
public:
    class InventoryWeightFunctor {
    public:
        virtual void Visit(const void* item) = 0;
    };

    float GetWeight(InventoryWeightFunctor& functor) const;

    char pad[0x70];
    float cachedWeight;
};

class TESObjectREFR {
public:
    char pad0[0x1a];
    unsigned char formType;
    char pad1[0xc4];
    void* baseForm;
    char pad2[0x10];
    BGSInventoryList* pInventoryList;
    char pad3[0x10];

    float GetWeightInContainer();
    float GetCarryWeight();
};

class Actor : public TESObjectREFR {
public:
    static void InventoryWeightModified(Actor* actor, float first, float weight);
    char pad[0xd80 - 0x110];
    void* contained;
};

class TESContainer {
public:
    float GetContainerWeight() const;
};

struct CalcContainerWeight {
    void* vptr;
    char w0, w1, w2, w3;
    TESObjectREFR* pRef;
    void* pExtra;
    char tail[0x10];
};

extern "C" {
extern Actor* DAT_145aa4388;
extern TESObjectREFR* DAT_1459d6fd0;
extern float DAT_1458d4a60;
extern float DAT_142c5cba8;
extern char DAT_142c89390;
void* FUN_140154b60(void* form, unsigned int code);
}

// src: PC_PDB_2019 0x140400470
float TESObjectREFR::GetWeightInContainer()
{
    if (pInventoryList)
    {
        bool needsUpdate = DAT_142c5cba8 == pInventoryList->cachedWeight;
        CalcContainerWeight functor;
        functor.w0 = functor.w1 = functor.w2 = functor.w3 = 0;
        functor.pRef = this;
        functor.vptr = &DAT_142c89390;
        functor.pExtra = nullptr;
        float calcContainerWeight = pInventoryList->GetWeight(*(BGSInventoryList::InventoryWeightFunctor*)&functor);
        Actor* actor = formType == 0x41 ? (Actor*)this : nullptr;
        if (actor)
        {
            if (actor == DAT_1459d6fd0)
            {
                TESObjectREFR* extra = (TESObjectREFR*)DAT_145aa4388->contained;
                if (extra)
                    calcContainerWeight += extra->GetWeightInContainer();
            }
            if (needsUpdate)
                Actor::InventoryWeightModified(actor, DAT_1458d4a60, calcContainerWeight);
            if (actor != DAT_1459d6fd0)
            {
                float carry = actor->GetCarryWeight();
                if (calcContainerWeight > carry)
                    return carry;
            }
        }
        return calcContainerWeight;
    }
    else
    {
        void* form = baseForm;
        if (form)
        {
            TESContainer* container = (TESContainer*)FUN_140154b60(form, 0x544e4343);
            if (container)
                return container->GetContainerWeight();
        }
        return 0.0f;
    }
}
}   // namespace f4m_140400470

// @f4 0x140400830
namespace f4m_140400830 {
struct ActorValueInfo;
struct ActorValueStorage;
struct TESObjectREFR;
struct ActorValueEventSource;

struct ActorValueChangeEvent
{
    const ActorValueInfo* value;
    TESObjectREFR* reference;
};

struct ReferenceDispatch
{
    void (*formCallbacks[13])();
    void (*addChange)(TESObjectREFR*, uint32_t);
};

struct TESObjectREFR
{
    const ReferenceDispatch* dispatch;

    void AddChange(uint32_t flags) { dispatch->addChange(this, flags); }
};

struct ReferenceActorValueOwner
{
    TESObjectREFR* Reference()
    {
        return reinterpret_cast<TESObjectREFR*>(reinterpret_cast<uint8_t*>(this) - 0x58);
    }

    ActorValueEventSource* Events()
    {
        return reinterpret_cast<ActorValueEventSource*>(reinterpret_cast<uint8_t*>(this) + 8);
    }

    void FUN_140400830(const ActorValueInfo* value, float delta);
};

ActorValueStorage* FUN_140418140(TESObjectREFR* reference);
float FUN_140e25b10(ActorValueStorage* storage, const ActorValueInfo* value);
void FUN_140e25c40(ActorValueStorage* storage, const ActorValueInfo* value, float amount);
void FUN_140412400(TESObjectREFR* reference, const ActorValueInfo* value);
void FUN_14042bfc0(ActorValueEventSource* source, const ActorValueChangeEvent* event);

void ReferenceActorValueOwner::FUN_140400830(const ActorValueInfo* value, float delta)
{
    if (delta != 0.0f)
    {
        TESObjectREFR* reference = Reference();
        ActorValueStorage* storage = FUN_140418140(reference);
        const float amount = FUN_140e25b10(storage, value);
        FUN_140e25c40(storage, value, amount + delta);
        FUN_140412400(reference, value);
        reference->AddChange(0x80000000u);

        const ActorValueChangeEvent event = { value, reference };
        FUN_14042bfc0(Events(), &event);
    }
}
}   // namespace f4m_140400830

// @f4 0x1404008e0
namespace f4m_1404008e0 {
struct TESObjectREFR;
struct ActorValueInfo;
struct ActorValueModifiers;
struct ActorValueEventSource;
struct Actor;

struct TESForm
{
    virtual ~TESForm();
    virtual void InitializeComponent();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void VisitComponent();
    virtual void CopyComponentFrom();
    virtual void CopyComponent();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load();
    virtual bool LoadPartial();
    virtual bool LoadEdit();
    virtual TESForm* CreateDuplicateForm();
    virtual bool AddChange(uint32_t changeFlags);

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formRuntimeData;
};

struct ReferenceInterfaces
{
    const void* handleVtable;
    uint32_t handleReferences;
    const void* inactiveGraphEventVtable;
    const void* animationEventVtable;
    const void* inventoryEventVtable;
    const void* animationGraphManagerVtable;
    const void* keywordFormVtable;
};

struct ActorValueOwner
{
    const void* vtable;
    const void* eventSourceVtable;

    void FUN_1404008e0(int32_t modifier, ActorValueInfo* valueInfo, float delta);
};

struct TESObjectREFR
{
    TESForm form;
    ReferenceInterfaces interfaces;
    ActorValueOwner actorValueOwner;
};

struct ActorValueInfo : TESForm
{
    const void* fullNameVtable;
    const void* fullName;
    const void* descriptionVtable;
    uint64_t descriptionFileData;
    uint64_t descriptionTextData;
    std::function<void(Actor*, ActorValueInfo&, float, float, Actor*)> changeCallback;
    const char* editorName;
    uint64_t editorData;
    ActorValueInfo* dependentValues[15];
    std::function<float(ActorValueOwner*, ActorValueInfo&)> deriveValue;
    uint64_t reserved110;
    uint64_t reserved118;
    uint64_t reserved120;
    uint64_t reserved128;
    uint64_t reserved130;
    uint64_t reserved138;
    uint64_t reserved140;
    uint64_t reserved148;
    uint64_t reserved150;
    uint64_t reserved158;
    uint64_t reserved160;
    uint32_t reserved168;
    uint32_t flags;
};

struct ActorValueChangedEvent
{
    ActorValueInfo* valueInfo;
    TESObjectREFR* reference;
};

ActorValueModifiers* FUN_140418140(TESObjectREFR* reference);
float* FUN_140e25f50(ActorValueModifiers* modifiers, ActorValueInfo* valueInfo);
void FUN_140412400(TESObjectREFR* reference, ActorValueInfo* valueInfo);
void FUN_14042bfc0(ActorValueEventSource* eventSource, const ActorValueChangedEvent* event);

inline float NormalizeModifier(int32_t modifier, const ActorValueInfo* valueInfo, float value)
{
    const int32_t damageModifier = 2;
    if (modifier == damageModifier)
    {
        const bool damageIsPositive =
            (static_cast<uint8_t>(valueInfo->flags >> 26) & uint8_t(1)) == uint8_t(1);
        if (damageIsPositive)
        {
            if (!(value >= 0.0f))
            {
                return 0.0f;
            }
        }
        else if (value > 0.0f)
        {
            return 0.0f;
        }
    }
    if (value != 0.0f && !(fabsf(value) > 0.0001f))
    {
        return 0.0f;
    }
    return value;
}

void ActorValueOwner::FUN_1404008e0(int32_t modifier, ActorValueInfo* valueInfo, float delta)
{
    if (delta != 0.0f)
    {
        TESObjectREFR* reference = reinterpret_cast<TESObjectREFR*>(
            reinterpret_cast<char*>(this) - offsetof(TESObjectREFR, actorValueOwner));
        float* modifiers = FUN_140e25f50(FUN_140418140(reference), valueInfo);
        if (modifiers)
        {
            delta += modifiers[modifier];
            delta = NormalizeModifier(modifier, valueInfo, delta);
            modifiers[modifier] = delta;
            FUN_140412400(reference, valueInfo);
        }
        const uint32_t changeActorValues = 0x80000000u;
        reference->form.AddChange(changeActorValues);
        const ActorValueChangedEvent event = {valueInfo, reference};
        FUN_14042bfc0(reinterpret_cast<ActorValueEventSource*>(&eventSourceVtable),
                      &event);
    }
}
}   // namespace f4m_1404008e0
