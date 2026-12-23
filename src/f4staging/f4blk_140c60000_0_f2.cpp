// src/f4staging/f4blk_140c60000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "BSTEventSink.h"

// @f4 0x140c60210
namespace f4m_140c60210 {
// src: PC_PDB_2019 0x140c60210

class ActorValueInfo;

class ActorValue {
public:
    uint8_t unk000[0x108];
    ActorValueInfo* pInvisibility;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValueOwner {
public:
    virtual void V00();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
};

class Actor {
public:
    virtual void V000();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V090();
    virtual void V091();
    virtual void V092();
    virtual void V093();
    virtual void V094();
    virtual void V095();
    virtual void V096();
    virtual void V097();
    virtual void V098();
    virtual void V099();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V176();
    virtual void V177();
    virtual void V178();
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void V183();
    virtual void V184();
    virtual void V185();
    virtual void V186();
    virtual void V187();
    virtual void V188();
    virtual void V189();
    virtual void V190();
    virtual void V191();
    virtual void V192();
    virtual void V193();
    virtual void V194();
    virtual void V195();
    virtual void V196();
    virtual void V197();
    virtual void V198();
    virtual void V199();
    virtual void V200();
    virtual void V201();
    virtual void V202();
    virtual void V203();
    virtual void V204();
    virtual void V205();
    virtual void V206();
    virtual void V207();
    virtual void V208();
    virtual void V209();
    virtual void V210();
    virtual void V211();
    virtual void V212();
    virtual void V213();
    virtual void V214();
    virtual void V215();
    virtual void V216();
    virtual void V217();
    virtual void V218();
    virtual void V219();
    virtual void V220();
    virtual void V221();
    virtual void V222();
    virtual void V223();
    virtual void V224();
    virtual void V225();
    virtual void V226();
    virtual void V227();
    virtual void V228();
    virtual void V229();
    virtual void V230();
    virtual void V231();
    virtual void SetRefraction(bool abEnable, float afRefraction);
    virtual void V233();
    virtual void V234();
    virtual void V235();
    virtual void V236();
    virtual void V237();
    virtual void V238();
    virtual void V239();
    virtual void V240();
    virtual void V241();
    virtual void V242();
    virtual void V243();
    virtual void V244();
    virtual void V245();
    virtual void V246();
    virtual void V247();
    virtual void V248();
    virtual void V249();
    virtual void V250();
    virtual void UpdateRefraction();

    uint8_t unk008[0x58 - 0x08];
    ActorValueOwner ValueOwner;
};

class MagicTarget {
public:
    Actor* GetTargetAsActor();
};

namespace MagicSystem {
float GetInvisibilityMaxRefraction();
float GetInvisibilityMinRefraction();
}

class ValueModifierEffect {
public:
    virtual void V00();
protected:
    virtual void Finish();
public:
    uint8_t unk08[0x58 - 0x08];
    MagicTarget* pTarget;
};

class InvisibilityEffect : public ValueModifierEffect {
protected:
    virtual void Finish();
};

// Limits a value to [low, high].
inline float Clamp140c60210(float value, float low, float high)
{
    if (value < low) {
        value = low;
    } else if (value > high) {
        return high;
    }
    return value;
}

// After the value change is undone, sets the refraction from the invisibility the target still has.
void InvisibilityEffect::Finish()
{
    ValueModifierEffect::Finish();
    if (!pTarget)
        return;
    Actor* pActor = pTarget->GetTargetAsActor();
    if (!pActor)
        return;
    const ActorValueInfo& rInvisibility = *BSTSingletonImplicit<ActorValue>::QInstance().pInvisibility;
    float fInvisibility = pActor->ValueOwner.GetActorValue(rInvisibility) * 0.01f;
    fInvisibility = Clamp140c60210(fInvisibility, 0.0f, 1.0f);
    if (fInvisibility > 0.0f) {
        float fMax = MagicSystem::GetInvisibilityMaxRefraction();
        float fMin = MagicSystem::GetInvisibilityMinRefraction();
        pActor->SetRefraction(true, (1.0f - fInvisibility * 0.01f) * (fMax - fMin) + fMin);
    } else {
        pActor->SetRefraction(true, 0.0f);
        pActor->UpdateRefraction();
    }
}
}   // namespace f4m_140c60210

// @f4 0x140c60970
namespace f4m_140c60970 {
class ActorValueInfo;
class MenuModeChangeEvent;

// The base of every input event.
class InputEvent
{
public:
    virtual ~InputEvent();
    int eDevice;                         // 0x04
    int deviceID;                        // 0x08
    int eEventType;                      // 0x0C
    InputEvent* pNext;                   // 0x18
    unsigned int uiTimeCode;             // 0x20
    mutable int eHandled;                // 0x24
};

class IDEvent : public InputEvent
{
public:
    void* userEvent;                     // 0x28
    int iIDCode;                         // 0x30
    bool bDisabled;                      // 0x34
};

class ButtonEvent : public IDEvent
{
public:
    float fValue;                        // 0x38
    float fHeldDownSecs;                 // 0x3C

    // pressed this frame / released this frame
    bool IsPressed() const { return fValue != 0.0f && fHeldDownSecs == 0.0f; }
    bool IsUp() const { return fValue == 0.0f && fHeldDownSecs >= 0.0f; }
};

// Owner of an object's actor values (the player's sits at Actor + 0x58).
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(ActorValueInfo const& arInfo) const;            // slot 1
    virtual float GetPermanentActorValue(ActorValueInfo const& arInfo) const;   // slot 2
};

// The part of a referenceable form that precedes the actor value owner (0x00..0x58).
class TESObjectREFRHead
{
public:
    virtual void QDeleteThis();
    void* unk008;                       // 0x008
    void* unk010;                       // 0x010
    void* unk018;                       // 0x018
    void* unk020;                       // 0x020
    void* unk028;                       // 0x028
    void* unk030;                       // 0x030
    void* unk038;                       // 0x038
    void* unk040;                       // 0x040
    void* unk048;                       // 0x048
    void* unk050;                       // 0x050
};

class TESObjectREFR : public TESObjectREFRHead, public ActorValueOwner
{
public:
    virtual void QDeleteThis();
    ActorValueOwner* GetActorValueOwner() { return this; }
};

class Actor : public TESObjectREFR
{
public:
    bool FUN_140d72930() const;           // Actor::IsJumping
    bool FUN_140d729f0() const;           // Actor::IsFalling

    void* unk060;                       // 0x060
    void* unk068;                       // 0x068
    void* unk070;                       // 0x070
    void* unk078;                       // 0x078
    void* unk080;                       // 0x080
    void* unk088;                       // 0x088
    void* unk090;                       // 0x090
    void* unk098;                       // 0x098
    void* unk0a0;                       // 0x0A0
    void* unk0a8;                       // 0x0A8
    void* unk0b0;                       // 0x0B0
    void* unk0b8;                       // 0x0B8
    void* unk0c0;                       // 0x0C0
    void* unk0c8;                       // 0x0C8
    void* unk0d0;                       // 0x0D0
    void* unk0d8;                       // 0x0D8
    void* unk0e0;                       // 0x0E0
    void* unk0e8;                       // 0x0E8
    void* unk0f0;                       // 0x0F0
    void* unk0f8;                       // 0x0F8
    void* unk100;                       // 0x100
    void* unk108;                       // 0x108
    void* unk110;                       // 0x110
    void* unk118;                       // 0x118
    void* unk120;                       // 0x120
    void* unk128;                       // 0x128
    void* unk130;                       // 0x130
    void* unk138;                       // 0x138
    void* unk140;                       // 0x140
    void* unk148;                       // 0x148
    void* unk150;                       // 0x150
    void* unk158;                       // 0x158
    void* unk160;                       // 0x160
    void* unk168;                       // 0x168
    void* unk170;                       // 0x170
    void* unk178;                       // 0x178
    void* unk180;                       // 0x180
    void* unk188;                       // 0x188
    void* unk190;                       // 0x190
    void* unk198;                       // 0x198
    void* unk1a0;                       // 0x1A0
    void* unk1a8;                       // 0x1A8
    void* unk1b0;                       // 0x1B0
    void* unk1b8;                       // 0x1B8
    void* unk1c0;                       // 0x1C0
    void* unk1c8;                       // 0x1C8
    void* unk1d0;                       // 0x1D0
    void* unk1d8;                       // 0x1D8
    void* unk1e0;                       // 0x1E0
    void* unk1e8;                       // 0x1E8
    void* unk1f0;                       // 0x1F0
    void* unk1f8;                       // 0x1F8
    void* unk200;                       // 0x200
    void* unk208;                       // 0x208
    void* unk210;                       // 0x210
    void* unk218;                       // 0x218
    void* unk220;                       // 0x220
    void* unk228;                       // 0x228
    void* unk230;                       // 0x230
    void* unk238;                       // 0x238
    void* unk240;                       // 0x240
    void* unk248;                       // 0x248
    void* unk250;                       // 0x250
    void* unk258;                       // 0x258
    void* unk260;                       // 0x260
    void* unk268;                       // 0x268
    void* unk270;                       // 0x270
    void* unk278;                       // 0x278
    void* unk280;                       // 0x280
    void* unk288;                       // 0x288
    void* unk290;                       // 0x290
    void* unk298;                       // 0x298
    void* unk2a0;                       // 0x2A0
    void* unk2a8;                       // 0x2A8
    void* unk2b0;                       // 0x2B0
    void* unk2b8;                       // 0x2B8
    void* unk2c0;                       // 0x2C0
    void* unk2c8;                       // 0x2C8
    void* unk2d0;                       // 0x2D0
    void* unk2d8;                       // 0x2D8
    void* unk2e0;                       // 0x2E0
    void* unk2e8;                       // 0x2E8
    void* unk2f0;                       // 0x2F0
    void* unk2f8;                       // 0x2F8
    void* unk300;                       // 0x300
    void* unk308;                       // 0x308
    void* unk310;                       // 0x310
    void* unk318;                       // 0x318
    void* unk320;                       // 0x320
    void* unk328;                       // 0x328
    void* unk330;                       // 0x330
    void* unk338;                       // 0x338
    void* unk340;                       // 0x340
    void* unk348;                       // 0x348
    void* unk350;                       // 0x350
    void* unk358;                       // 0x358
    void* unk360;                       // 0x360
    void* unk368;                       // 0x368
    void* unk370;                       // 0x370
    void* unk378;                       // 0x378
    void* unk380;                       // 0x380
    void* unk388;                       // 0x388
    void* unk390;                       // 0x390
    void* unk398;                       // 0x398
    void* unk3a0;                       // 0x3A0
    void* unk3a8;                       // 0x3A8
    void* unk3b0;                       // 0x3B0
    void* unk3b8;                       // 0x3B8
    void* unk3c0;                       // 0x3C0
    void* unk3c8;                       // 0x3C8
    void* unk3d0;                       // 0x3D0
    void* unk3d8;                       // 0x3D8
    void* unk3e0;                       // 0x3E0
    void* unk3e8;                       // 0x3E8
    void* unk3f0;                       // 0x3F0
    void* unk3f8;                       // 0x3F8
    void* unk400;                       // 0x400
    void* unk408;                       // 0x408
    void* unk410;                       // 0x410
    void* unk418;                       // 0x418
    void* unk420;                       // 0x420
    void* unk428;                       // 0x428
    void* unk430;                       // 0x430
    unsigned int unk438;                   // 0x438
    unsigned int uiFlags;                   // 0x43C
};

// The player's form.
class PlayerCharacter : public Actor
{
};

// Reference-count policy of BSTSmartPointer: the object carries the count itself.
class BSTSmartPointerIntrusiveRefCount {};

// A smart pointer whose pointee holds the reference count.
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const
    {
        return pData;
    }

    T* pData;                       // 0x00
};

extern SettingT<GameSettingCollection> fJetpackMinFuelRequired;

extern BSTSmartPointer<PlayerCharacter, BSTSmartPointerIntrusiveRefCount> DAT_145aa4388;   // the player

// Receives input events.
class BSInputEventReceiver
{
public:
    virtual ~BSInputEventReceiver();
    void* pNextReceiver;                // 0x08
};

// Handles input events of one user.
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(InputEvent const* apEvent);
    virtual void HandleEvent(ButtonEvent const* apEvent);

    bool InputEventHandlingEnabled;     // 0x08
};

class BSInputEventSingleUser : public BSInputEventReceiver, public BSInputEventUser
{
};

// An effect that modifies an actor value.
class ValueModifierEffect
{
public:
    virtual ~ValueModifierEffect();
    void* unk008;                       // 0x008
    void* unk010;                       // 0x010
    void* unk018;                       // 0x018
    void* unk020;                       // 0x020
    void* unk028;                       // 0x028
    void* unk030;                       // 0x030
    void* unk038;                       // 0x038
    void* unk040;                       // 0x040
    void* unk048;                       // 0x048
    void* unk050;                       // 0x050
    void* unk058;                       // 0x058
    void* unk060;                       // 0x060
    void* unk068;                       // 0x068
    void* unk070;                       // 0x070
    void* unk078;                       // 0x078
    void* unk080;                       // 0x080
    void* unk088;                       // 0x088
    void* unk090;                       // 0x090

    ActorValueInfo const* pWhichActorValue;   // 0x98
    float fLastAVDelta;                  // 0xA0
    unsigned int unkA4;                  // 0xA4
};

// src: PC_PDB_2019 0x140c60970 (JetpackEffect: ValueModifierEffect, BSInputEventSingleUser at 0xA8,
// BSTEventSink<MenuModeChangeEvent> at 0xC8)
class JetpackEffect : public ValueModifierEffect, public BSInputEventSingleUser,
                     public BSTEventSink<MenuModeChangeEvent>
{
public:
    virtual void HandleEvent(ButtonEvent const* apEvent);
    void FUN_140c60aa0();                 // JetpackStart
    void FUN_140c60d10();                 // JetpackStop

    float fVelocityModAccumulated;      // 0xD0
    float fJetpackActiveTime;           // 0xD4
    bool bJetpackThrustActive;          // 0xD8
    void* JetpackThrustSound;           // 0xE0
};

inline bool IsFlag31Set(unsigned int auiFlags) { return (auiFlags >> 31) & 1; }

// The Jump button: pressed while the player is jumping or falling (and not held back by actor flag 31), it starts
// the jetpack when the fuel actor value is above fJetpackMinFuelRequired percent of its permanent value; let go,
// it stops a running jetpack. The event is always marked handled.
// src: PC_PDB_2019 0x140c60970
void JetpackEffect::HandleEvent(ButtonEvent const* apEvent)
{
    if (apEvent->IsPressed())
    {
        if (DAT_145aa4388->FUN_140d72930() || DAT_145aa4388->FUN_140d729f0())
        {
            if (!IsFlag31Set(DAT_145aa4388->uiFlags))
            {
                ActorValueOwner* pOwner = DAT_145aa4388->GetActorValueOwner();
                const ActorValueInfo* pAV = pWhichActorValue;
                const float fMinFuelRequired = fJetpackMinFuelRequired.uValue.f;
                const float fFuel = pOwner->GetActorValue(*pAV);
                if (fFuel > pOwner->GetPermanentActorValue(*pAV) * 0.01f * fMinFuelRequired)
                {
                    FUN_140c60aa0();
                }
            }
        }
    }
    else if (apEvent->IsUp() && bJetpackThrustActive)
    {
        FUN_140c60d10();
    }
    apEvent->eHandled = 1;
}
}   // namespace f4m_140c60970

// @f4 0x140c60eb0
namespace f4m_140c60eb0 {
class JetpackController;
class JetpackTargetActor;
class JetpackSinkSource;

// src: reasoned layout from this function: the character controller (its state at +0x2A0)
struct JetpackControllerView {
    uint8_t unk000[0x2a0];
    uint8_t state[8];   // 2A0
};

// src: RTTI (.?AVJetpackEffect@@, an ActiveEffect); fields from this function
struct JetpackEffectUpdateView {
    uint8_t unk00[0xa8];
    uint8_t sinkA8[0x2c];   // A8 (its event-sink base)
    float unkD4;            // D4 (time left)
    bool unkD8;             // D8
};

extern JetpackSinkSource* DAT_145a5fa60;                              // the event source
JetpackTargetActor* FUN_140c8ac50(JetpackEffectUpdateView* effect);   // the effect's target actor
JetpackControllerView* FUN_140d73a00(JetpackTargetActor* actor);      // the actor's character controller
void FUN_141b2d300(JetpackSinkSource* source, void* sink);            // registers the effect's sink
int32_t FUN_1416a60d0(void* state);                                   // the controller's state
void FUN_140c61110(JetpackEffectUpdateView* effect, float* time);     // the in-flight update
void FUN_140c60d10(JetpackEffectUpdateView* effect);                  // the step when +0xD8 is set

// src: RTTI (slot 5 of JetpackEffect's vtable); the function's name is not known. Registers the effect's sink, then
// runs the in-flight update in controller state 6, or (on the ground, state 0, with time left) ends the boost.
void FUN_140c60eb0(JetpackEffectUpdateView* effect, float time)
{
    JetpackControllerView* controller = FUN_140c8ac50(effect) ? FUN_140d73a00(FUN_140c8ac50(effect)) : 0;
    FUN_141b2d300(DAT_145a5fa60, effect ? effect->sinkA8 : 0);
    if (!controller) {
        return;
    }
    if (FUN_1416a60d0(controller->state) == 6) {
        FUN_140c61110(effect, &time);
        return;
    }
    if (FUN_1416a60d0(controller->state) == 0 && 0.0f < effect->unkD4) {
        if (effect->unkD8) {
            FUN_140c60d10(effect);
        }
        effect->unkD4 = 0.0f;
    }
}
}   // namespace f4m_140c60eb0
