// src/f4staging/f4blk_140c60000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include <intrin.h>

// @f4 0x140c684e0
namespace f4m_140c684e0 {
struct Actor;
struct TESObjectREFR;
struct BGSAttackData;

extern float DAT_1437286b8; // fCombatDistance.uValue.f

extern "C" {
float FUN_1403f8540(Actor* a);
float FUN_14040f620(TESObjectREFR* a, Actor* b, bool c, bool d);
float FUN_140d89a10(Actor* a);
float FUN_1410aea20(Actor* a, Actor* b);
bool FUN_1410b04d0(Actor* a, Actor* b, BGSAttackData* c, float d, float* e, bool f);
float FUN_1410b6b70(Actor* a, Actor* b);
}

struct CasterVtbl {
    void* pad[14];
    TESObjectREFR* (*GetCasterObjectReference)(void* self, Actor** out);
};

struct MagicCaster {
    CasterVtbl* vftable;
    void FUN_140c684e0(Actor* apTarget, Actor** apClosestActor, float* afClosestDelta);
};

// src: PDB 1.10.155
void MagicCaster::FUN_140c684e0(Actor* apTarget, Actor** apClosestActor, float* afClosestDelta)
{
    Actor* pactor = nullptr;
    float reach;
    float fdelta;
    float distance;

    TESObjectREFR* casterRef = vftable->GetCasterObjectReference(this, &pactor);

    if (pactor != nullptr)
        reach = FUN_140d89a10(pactor) * FUN_1403f8540(pactor);
    else
        reach = DAT_1437286b8;

    if (pactor != nullptr) {
        Actor* meleeAttacker = pactor;
        float meleeSq = FUN_1410b6b70(meleeAttacker, apTarget);
        distance = sqrtf(meleeSq - FUN_1410aea20(meleeAttacker, apTarget));
        if (distance <= 0.0f)
            distance = 0.0f;
    } else {
        distance = FUN_14040f620(casterRef, apTarget, false, false);
    }

    if (distance > reach)
        return;

    fdelta = FLT_MAX;
    if (pactor != nullptr && !FUN_1410b04d0(pactor, apTarget, nullptr, 1.0f, &fdelta, false))
        return;

    if (fdelta <= *afClosestDelta) {
        *afClosestDelta = fdelta;
        *apClosestActor = apTarget;
    }
}
}   // namespace f4m_140c684e0

// @f4 0x140c68620
namespace f4m_140c68620 {
// addr: 0x140c68620
// src: RTTI, PC_PDB_2019 0x140c68620

class NiPoint3;
class Actor;
class TESObjectREFR;

template <class T>
class NiPointer;

template <class T>
class BSScrapArray;

class ProcessLists_140c68620
{
public:
    class GetActorsFilter_140c68620
    {
    public:
        virtual bool Check(Actor* apActor);
    };

    void FUN_140f10960(const NiPoint3& arPoint, float afRadius,
        BSScrapArray<NiPointer<TESObjectREFR> >& arActorList, GetActorsFilter_140c68620& arFilter) const;
};

extern float DAT_14372d328;
extern ProcessLists_140c68620* DAT_1458cee98;

class ActorTargetCheck : public ProcessLists_140c68620::GetActorsFilter_140c68620
{
public:
    ActorTargetCheck(const NiPoint3& arLocation, Actor* apCaster, bool abIgnoreLOS)
        : pLocation(&arLocation), pCaster(apCaster), bIgnoreLOS(abIgnoreLOS)
    {
    }

    virtual bool Check(Actor* apActor);

    const NiPoint3* pLocation;
    Actor* pCaster;
    bool bIgnoreLOS;
};

class MagicCaster_140c68620
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V0A();
    virtual void V0B();
    virtual void V0C();
    virtual Actor* GetCasterAsActor() const;

    void FUN_140c68620(BSScrapArray<NiPointer<TESObjectREFR> >& arActorList,
        const NiPoint3& arExplosionLocation, float afRadius, bool abConvertToWorldUnits,
        bool abIgnoreLOS);
};

void MagicCaster_140c68620::FUN_140c68620(BSScrapArray<NiPointer<TESObjectREFR> >& arActorList,
    const NiPoint3& arExplosionLocation, float afRadius, bool abConvertToWorldUnits,
    bool abIgnoreLOS)
{
    if (afRadius != 0.0f)
    {
        if (abConvertToWorldUnits)
            afRadius *= DAT_14372d328;

        ActorTargetCheck filter(arExplosionLocation, GetCasterAsActor(), abIgnoreLOS);
        DAT_1458cee98->FUN_140f10960(arExplosionLocation, afRadius, arActorList, filter);
    }
}
}   // namespace f4m_140c68620

// @f4 0x140c68b00
namespace f4m_140c68b00 {
struct SharedObject {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct PlacedRef {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void SetTarget(void* target);
    uint8_t unknown_08[0x38];
    SharedObject* sharedData;
    uint8_t unknown_48[0x38];
    float scale;
    uint32_t flags;
};

struct CasterSource {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual SharedObject* GetSharedData();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual bool GetFlag();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Apply(PlacedRef* placed, float amount, bool flag);
    uint8_t unknown_08[0x34];
    float scale;
};

struct CasterState {
    uint8_t unknown_00[0x260];
    uint64_t stateFlags;
    bool IsBit28() const { return (stateFlags >> 28) & 1; }
};

extern void* DAT_1459d6fd0;
void FUN_140c4f380(PlacedRef* placed, bool flag);

struct MagicCaster {
    struct PostCreationCallback {
        virtual void Slot0();
        virtual void Run(PlacedRef* placed);

        CasterSource* caster;
        uint8_t unknown_10[0x10];
        void* target;
        CasterState* state;
        float amount;
        void* data;
        bool option;
        bool flag;
        bool setTarget;
    };
};

void MagicCaster::PostCreationCallback::Run(PlacedRef* placed)
{
    if (!placed) {
        return;
    }
    if (!state) {
        if (caster->GetFlag()) {
            placed->flags |= 0x1000;
        } else {
            placed->flags &= ~0x1000u;
        }
        float scale = caster->scale;
        if (scale != 0.0f) {
            placed->scale = scale;
        }
        SharedObject* newData = caster->GetSharedData();
        SharedObject* oldData = placed->sharedData;
        if (oldData != newData) {
            if (newData) {
                _InterlockedIncrement(reinterpret_cast<long*>(&newData->refCount));
            }
            placed->sharedData = newData;
            if (oldData) {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&oldData->refCount)) == 0) {
                    oldData->DeleteThis();
                }
            }
        }
    } else if (state->IsBit28()) {
        placed->flags |= 0x1000;
    } else {
        placed->flags &= ~0x1000u;
    }
    if (option) {
        FUN_140c4f380(placed, true);
    }
    caster->Apply(placed, amount, flag);
    if (setTarget && target && target == DAT_1459d6fd0) {
        placed->SetTarget(data);
    }
}
}   // namespace f4m_140c68b00

// @f4 0x140c68da0
namespace f4m_140c68da0 {
class MagicItem;
class ActorValueInfo;

class EffectSetting {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint32_t flags, unk74;
    uint64_t unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint64_t unkB8, unkC0, unkC8, unkD0;
    ActorValueInfo* actorValue;
};

class ActorValue {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0;
    ActorValueInfo* unkD8;
};

template<class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;
    float GetMagnitude() const;
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    MagicItem* spell;
    uint64_t unk50, unk58, unk60, unk68, unk70;
    uint32_t unk78;
    float duration;
};

class lambda_6aec5a6bf2d22970d151ad3a3efaefd2 {
    MagicItem*& spell;
    float& total;
public:
    int operator()(ActiveEffect* const& arspEffect) const;
};

// src: PC_PDB_2019 0x140c68da0
int lambda_6aec5a6bf2d22970d151ad3a3efaefd2::operator()(ActiveEffect* const& arspEffect) const
{
    if (arspEffect && arspEffect->spell == spell) {
        ActorValueInfo* actorValue = arspEffect->QEffectSetting()->actorValue;
        if (BSTSingletonImplicit<ActorValue>::QInstance().unkD8 != actorValue ||
            !(static_cast<uint8_t>(arspEffect->QEffectSetting()->flags >> 2) & 1) ||
            (static_cast<uint8_t>(arspEffect->QEffectSetting()->flags >> 1) & 1))
            return 1;
        float magnitude = arspEffect->GetMagnitude();
        float duration = arspEffect->duration;
        // Q14: normalize duration before testing it, then clamp the multiplier.
        duration = duration <= 0.0f ? 0.0f : duration;
        if (duration != 0.0f) {
            float bounded = duration < 0.0f ? 0.0f : duration;
            magnitude *= bounded > 4.0f ? 4.0f : bounded;
        }
        total += magnitude;
    }
    return 1;
}
}   // namespace f4m_140c68da0
