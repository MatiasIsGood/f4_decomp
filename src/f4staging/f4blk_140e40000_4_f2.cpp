// src/f4staging/f4blk_140e40000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x140e44810
namespace f4m_140e44810 {
extern float DAT_145ac7a08;
extern float DAT_142c4b1f4;
extern float DAT_14371c3f8;

struct Inner_140e44810 {
    char pad0[0x2c0];
    union {
        float lastTime;
        uint32_t lastBits;
    };
    int pad2c4;
    int index;
};

union FloatBits_140e44810 {
    float f;
    uint32_t u;
};

struct Obj_140e44810 {
    char pad0[0x10];
    Inner_140e44810* inner;
};

void FUN_140d80dc0(void* a, void* b, uint64_t c, uint64_t d);

void FUN_140e44810(Obj_140e44810* self, void* a, void* b)
{
    Inner_140e44810* inner = self->inner;
    if (inner) {
        if (inner->index != -1) {
            float last = inner->lastTime;
            float now = DAT_145ac7a08;
            if (last == DAT_142c4b1f4) {
                inner->lastTime = now;
                return;
            }
            if (now - last >= DAT_14371c3f8)
                FUN_140d80dc0(a, b, 0, 0);
        } else {
            FloatBits_140e44810 bits;
            bits.f = DAT_142c4b1f4;
            inner->lastBits = bits.u;
        }
    }
}
}   // namespace f4m_140e44810

// @f4 0x140e44b80
namespace f4m_140e44b80 {
// The object that owns the actor.  src: reasoned name
struct ActorOwner {
    char pad00[0x10];
    void* actor;  // +0x10
};

// The part of the actor this routine touches.  src: reasoned name
struct ActorState {
    char pad00[0x220];
    uint32_t mode;    // +0x220
    float value;      // +0x224
    void* target;     // +0x228
};

// Updates the actor's mode and its target, clamping the value.
// src: reasoned name
void FUN_140e44b80(ActorOwner* self, void* unused, void* target, bool alternate)
{
    if (self->actor == NULL)
        return;

    uint32_t mode = static_cast<ActorState*>(self->actor)->mode;
    if (mode - 5 <= 1)
        return;

    static_cast<ActorState*>(self->actor)->mode = alternate ? 4 : 2;

    if (target != NULL)
        static_cast<ActorState*>(self->actor)->target = target;

    if (!(0.0F < static_cast<ActorState*>(self->actor)->value))
        static_cast<ActorState*>(self->actor)->value = 1.0F;
}
}   // namespace f4m_140e44b80

// @f4 0x140e44bf0
namespace f4m_140e44bf0 {
extern "C" void FUN_140daeda0(void* self, float value);
extern "C" float DAT_142c48d60;

struct Cls_140e44bf0 {
    uint8_t unk00[0x10];
    uint8_t* ptr10;
};

struct Sub_140e44bf0 {
    uint8_t unk00[0x220];
    int32_t field220;
    float field224;
    uint64_t field228;
};

extern "C" void FUN_140e44bf0(Cls_140e44bf0* self, void* arg)
{
    uint8_t* p = self->ptr10;
    if (p == nullptr) {
        return;
    }
    Sub_140e44bf0* sub = reinterpret_cast<Sub_140e44bf0*>(p);
    sub->field220 = 5;
    sub = reinterpret_cast<Sub_140e44bf0*>(self->ptr10);
    sub->field228 = 0;
    sub = reinterpret_cast<Sub_140e44bf0*>(self->ptr10);
    if (!(0.0f < sub->field224)) {
        sub->field224 = 1.0f;
    }
    FUN_140daeda0(arg, DAT_142c48d60);
}
}   // namespace f4m_140e44bf0

// @f4 0x140e44c50
namespace f4m_140e44c50 {
extern "C" void FUN_140daeda0(void* self, float value);
extern "C" float DAT_142c48d60;

struct Cls_140e44c50 {
    uint8_t unk00[0x10];
    void* unk10;
};

struct Obj_140e44c50 {
    uint8_t unk00[0x220];
    int32_t unk220;
    float unk224;
    uint64_t unk228;
};

extern "C" void FUN_140e44c50(Cls_140e44c50* self, void* obj)
{
    Obj_140e44c50* p = static_cast<Obj_140e44c50*>(self->unk10);
    if (p != nullptr) {
        p->unk220 = 6;
        p = static_cast<Obj_140e44c50*>(self->unk10);
        p->unk228 = 0;
        p = static_cast<Obj_140e44c50*>(self->unk10);
        if (!(0.0f < p->unk224)) {
            p->unk224 = 1.0f;
        }
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*)>(vtbl[0x100])(obj);
        FUN_140daeda0(obj, DAT_142c48d60);
    }
}
}   // namespace f4m_140e44c50

// @f4 0x140e44cd0
namespace f4m_140e44cd0 {
class NiAVObject;
class TESBoundObject;
class Actor;

enum PROCESS_TYPE {
    kHighProcess = 0,
};

class TESObjectREFR {
public:
    bool ActivateRef(TESObjectREFR* activator, TESBoundObject* object, int count, bool defaultProcessing,
                     bool fromScript, bool allowOffLimits);
};

struct ActorVirtualFunctions {
    void (*formMethods[0x140 / sizeof(void*)])();
    void (*SetDelete)(TESObjectREFR*, bool);
    void (*referenceMethods[(0x440 - 0x148) / sizeof(void*)])();
    void (*Set3D)(Actor*, NiAVObject*, bool);
    void (*sceneMethods[(0x460 - 0x448) / sizeof(void*)])();
    NiAVObject* (*Get3D)(const TESObjectREFR*);
    void (*actorMethods[(0x7d8 - 0x468) / sizeof(void*)])();
    void (*UpdateAlpha)(Actor*);
};

class Actor : public TESObjectREFR {
public:
    const ActorVirtualFunctions* virtualFunctions;
    void ClearMovementBlockedPackage();
    PROCESS_TYPE GetDesiredProcessLevel() const;
};

class Script {
public:
    static void AddPendingDisabledReference(TESObjectREFR* reference, bool enable);
};

extern Actor* DAT_145aa4388;
extern float DAT_145b5b6d0;
extern uint32_t DAT_1438cce04;
extern SettingT<GameSettingCollection> fActorTeleportFadeSeconds;
extern SettingT<GameSettingCollection> fPlayerTeleportFadeSeconds;
extern SettingT<GameSettingCollection> fSummonedCreatureFadeOutSeconds;

bool HasOptionalByteAt8Offset4A1(const unsigned char* const* process);
bool FUN_1403f4da0(const TESObjectREFR* reference);  // Tests whether the reference is persistent.
void SetReferenceWantsDelete(TESObjectREFR* reference, bool wantsDelete);

class AIProcess {
public:
    enum FADE_STATE {
        kNoFade,
        kFadeIn,
        kFadeOut,
        kTeleportFadeIn,
        kTeleportFadeOut,
        kFadeAndDisable,
        kFadeAndDelete,
    };

    bool FadeUpdate(Actor* actor, float fadeSeconds);

private:
    struct MiddleHighProcessData {
        uint8_t packageData[0x178];
        uint32_t activationTimestamp;
        uint8_t animationData[0x220 - 0x17c];
        FADE_STATE fadeState;
        float fadeAlpha;
        TESObjectREFR* fadeActivateRef;
        uint8_t processData[0x374 - 0x230];
        float renderedAlpha;
    };

    bool DoesFadeProhibitAction() const
    {
        bool prohibited = false;
        if (middleHigh) {
            switch (middleHigh->fadeState) {
            case kTeleportFadeIn:
            case kTeleportFadeOut:
            case kFadeAndDisable:
            case kFadeAndDelete:
                prohibited = true;
                break;
            }
        }
        return prohibited;
    }

    uint8_t processPrefix[0x10];
    MiddleHighProcessData* middleHigh;
};

// src: PC_PDB_2019 0x140e44cd0
bool AIProcess::FadeUpdate(Actor* actor, float fadeSeconds)
{
    if (middleHigh) {
        if (middleHigh->fadeState == kNoFade) {
            if (middleHigh->fadeAlpha >= 1.0f) {
                if (middleHigh->renderedAlpha != 1.0f) {
                    actor->virtualFunctions->UpdateAlpha(actor);
                }
                return false;
            }
            middleHigh->fadeAlpha = 1.0f;
            actor->virtualFunctions->UpdateAlpha(actor);
            return false;
        }

        float alphaStep;
        if (fadeSeconds != 0.0f) {
            alphaStep = DAT_145b5b6d0 / fadeSeconds;
        } else if (actor == DAT_145aa4388) {
            alphaStep = DAT_145b5b6d0 / fPlayerTeleportFadeSeconds.uValue.f;
        } else if (HasOptionalByteAt8Offset4A1(reinterpret_cast<const unsigned char* const*>(this)) &&
                   middleHigh->fadeState == kFadeAndDelete) {
            alphaStep = DAT_145b5b6d0 / fSummonedCreatureFadeOutSeconds.uValue.f;
        } else {
            alphaStep = DAT_145b5b6d0 / fActorTeleportFadeSeconds.uValue.f;
        }

        const FADE_STATE fadeState = middleHigh->fadeState;
        if (fadeState == kFadeIn || fadeState == kTeleportFadeIn) {
            middleHigh->fadeAlpha += alphaStep;
            if (middleHigh->fadeAlpha > 1.0f) {
                middleHigh->fadeAlpha = 1.0f;
                middleHigh->fadeState = kNoFade;
            }
        } else if (fadeState == kFadeOut) {
            if (middleHigh->fadeAlpha > 0.0f) {
                middleHigh->fadeAlpha -= alphaStep;
                if (middleHigh->fadeAlpha < 0.0f) {
                    middleHigh->fadeAlpha = 0.0f;
                    middleHigh->fadeActivateRef = nullptr;
                }
            }
        } else if (fadeState == kTeleportFadeOut) {
            if (actor == DAT_145aa4388) {
                middleHigh->fadeAlpha = 1.0f;
                TESObjectREFR* reference = middleHigh->fadeActivateRef;
                middleHigh->fadeActivateRef = nullptr;
                if (reference) {
                    reference->ActivateRef(actor, nullptr, 1, false, false, false);
                }
                middleHigh->fadeState = kNoFade;
                return true;
            }
            middleHigh->fadeAlpha -= alphaStep;
            if (middleHigh->fadeAlpha < 0.0f) {
                middleHigh->fadeAlpha = 0.0f;
                TESObjectREFR* reference = middleHigh->fadeActivateRef;
                middleHigh->fadeActivateRef = nullptr;
                if (reference) {
                    middleHigh->activationTimestamp = DAT_1438cce04;
                    actor->ClearMovementBlockedPackage();
                    reference->ActivateRef(actor, nullptr, 1, false, false, false);
                }
                if (actor != DAT_145aa4388 && actor->GetDesiredProcessLevel() != kHighProcess) {
                    if (middleHigh) {
                        middleHigh->fadeState = kNoFade;
                    }
                    return true;
                }
                if (middleHigh && middleHigh->fadeState != kFadeAndDisable &&
                    middleHigh->fadeState != kFadeAndDelete) {
                    middleHigh->fadeState = kTeleportFadeIn;
                    middleHigh->fadeActivateRef = nullptr;
                    if (middleHigh->fadeAlpha >= 1.0f) {
                        middleHigh->fadeAlpha = 0.0f;
                    }
                }
            }
        } else if (fadeState == kFadeAndDelete) {
            middleHigh->fadeAlpha -= alphaStep;
            if (middleHigh->fadeAlpha < 0.0f && actor->virtualFunctions->Get3D(actor)) {
                middleHigh->fadeAlpha = 0.0f;
                actor->virtualFunctions->Set3D(actor, nullptr, true);
                actor->virtualFunctions->SetDelete(actor, true);
                if (FUN_1403f4da0(actor)) {
                    SetReferenceWantsDelete(actor, true);
                }
            }
        } else if (fadeState == kFadeAndDisable) {
            middleHigh->fadeAlpha -= alphaStep;
            if (middleHigh->fadeAlpha < 0.0f) {
                middleHigh->fadeAlpha = 0.0f;
                Script::AddPendingDisabledReference(actor, false);
            }
        }
        actor->virtualFunctions->UpdateAlpha(actor);
    }
    return DoesFadeProhibitAction();
}
}   // namespace f4m_140e44cd0
