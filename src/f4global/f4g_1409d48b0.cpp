#include "f4_common.h"
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "Actor.h"

void FUN_141b10d00(BSTArrayBase* apArray);
void FUN_141b10fc0(BSTArrayBase* apArray);

class ActorValueInfo;

// Range-for support of BSTArray.  src: PC_PDB_2019 (BSTArray iterator)
template <class T> class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }

    T* pItem;
};

template <class T, class A> inline BSTArrayIterator<T> begin(BSTArray<T, A>& arArray)
{
    return BSTArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data));
}
template <class T, class A> inline BSTArrayIterator<T> end(BSTArray<T, A>& arArray)
{
    return BSTArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data) + arArray.size);
}

// src: PC_PDB_2019 (BSScrapArray)
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() { FUN_141b10d00(this); }
    ~BSScrapArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }

    void SetSize(uint32_t auiSize)
    {
        if (auiSize && auiSize != this->size && auiSize > this->capacity)
        {
            bool bAllocated = this->capacity == 0 ? this->Allocate(auiSize, sizeof(T)) : this->Reallocate(auiSize, this->size, 0, 0, sizeof(T));
            if (!bAllocated)
                return;
        }
        this->size = auiSize;
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

// src: PC_PDB_2019 (ActorValue)
class ActorValue
{
public:
    enum AVType
    {
        AVTYPE_CONDITION = 5
    };

    static unsigned int GetAVTypeCount(AVType aeType);
    template <class F> static void ForEachActorValue(const F& arFunctor, AVType aeType);

    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    void* unk2F0;
    void* unk2F8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3A0;
    void* unk3A8;
    void* unk3B0;
    void* unk3B8;
    void* unk3C0;
    void* unk3C8;
    void* unk3D0;
    void* unk3D8;
    void* unk3E0;
    void* unk3E8;
    void* unk3F0;
    void* unk3F8;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    BSTArray<ActorValueInfo*, BSTArrayHeapAllocator> ConditionActorValuesA;
};

// src: PC_PDB_2019 (BSTSingletonImplicit)
template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// ActorValueOwner's virtual functions up to ModActorValue.  src: vtable of ActorValueOwner
class ActorValueOwnerInterface
{
public:
    virtual ~ActorValueOwnerInterface();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual void Unk010();
    virtual void Unk018();
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afDelta);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arInfo, float afDelta);
};

// A reference seen with the actor value owner part above, for the slot the shared header leaves unnamed.
class ActorValueOwnerReference : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwnerInterface
{
};

extern void* DAT_1458cf080;
void FUN_1409da510(void* apMap, unsigned int auiKey, void* apFunctor);

// Wraps the caller's functor for the actor value map walk.
template <class F> struct ActorValueOfTypeFunctor
{
    ActorValue::AVType* peType;
    const F* pFunctor;
};

// src: PC_PDB_2019 (ActorValue::ForEachActorValue)
template <class F> void ActorValue::ForEachActorValue(const F& arFunctor, AVType aeType)
{
    if (aeType == AVTYPE_CONDITION)
    {
        for (ActorValueInfo* pInfo : BSTSingletonImplicit<ActorValue>::QInstance().ConditionActorValuesA)
        {
            if (pInfo)
                arFunctor(*pInfo);
        }
    }
    else
    {
        ActorValueOfTypeFunctor<F> kFunctor = { &aeType, &arFunctor };
        FUN_1409da510(DAT_1458cf080, 0x62, &kFunctor);
    }
}

// Second pass: breaks again the condition values that were at zero.
struct RestoreConditionFunctor
{
    BSScrapArray<float>& rValues;
    uint32_t& ri;
    Actor& rActor;

    void operator()(const ActorValueInfo& arInfo) const
    {
        if (!(rValues[ri] > 0.0f))
            reinterpret_cast<ActorValueOwnerReference&>(rActor).ModActorValue(ACTOR_VALUE_MODIFIER(2), arInfo, rValues[ri] - 1.0f);
        ++ri;
    }
};

namespace
{
// src: PC_PDB_2019 0x1409d48b0
void RedoUndoLimbCrippledEffects(Actor& arActor, bool abRedo)
{
    BSScrapArray<float> fPreModifiedConditionValues;
    fPreModifiedConditionValues.SetSize(ActorValue::GetAVTypeCount(ActorValue::AVTYPE_CONDITION));
    uint32_t i = 0;
    for (ActorValueInfo* pInfo : BSTSingletonImplicit<ActorValue>::QInstance().ConditionActorValuesA)
    {
        if (pInfo)
        {
            float fValue = arActor.GetActorValue(*pInfo);
            fPreModifiedConditionValues[i] = fValue;
            if (!(fPreModifiedConditionValues[i] > 0.0f))
                reinterpret_cast<ActorValueOwnerReference&>(arActor).ModActorValue(ACTOR_VALUE_MODIFIER(2), *pInfo, 1.0f - fPreModifiedConditionValues[i]);
            ++i;
        }
    }
    if (abRedo)
    {
        const ActorValueInfo& rIgnoreCrippledLimbs = *BSTSingletonImplicit<ActorValue>::QInstance().pIGNORE_CRIPPLED_LIMBS;
        arActor.SetActorValue(rIgnoreCrippledLimbs, 0.0f);
    }
    else
    {
        const ActorValueInfo& rIgnoreCrippledLimbs = *BSTSingletonImplicit<ActorValue>::QInstance().pIGNORE_CRIPPLED_LIMBS;
        arActor.SetActorValue(rIgnoreCrippledLimbs, 1.0f);
    }
    i = 0;
    RestoreConditionFunctor kRestore = { fPreModifiedConditionValues, i, arActor };
    ActorValue::ForEachActorValue(kRestore, ActorValue::AVTYPE_CONDITION);
}
}
