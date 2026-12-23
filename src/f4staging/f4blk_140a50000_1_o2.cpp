// src/f4staging/f4blk_140a50000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x140a510c0
namespace f4m_140a510c0 {
struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

struct GameUIModelLayout
{
    char prefix[0x60];
    NiColorA faderColor;
    bool faderValid;
    char reserved[7];
    mutable BSSpinLock faderLock;
};

struct FaderState
{
    NiColorA color;
    bool valid;
};

bool FUN_140a510c0(const GameUIModelLayout* self, NiColorA& arFaderColor)
{
    FaderState state;
    FaderState* const p = &state;
    {
        BSAutoLock<BSSpinLock> lock(self->faderLock);
        p->valid = false;
        if (self->faderValid)
        {
            p->color = self->faderColor;
            p->valid = true;
        }
    }
    if (p->valid)
        arFaderColor = p->color;
    return p->valid;
}
}   // namespace f4m_140a510c0

// @f4 0x140a51170
namespace f4m_140a51170 {
uint64_t FUN_141b2d300(uint64_t, uint64_t);

extern uint8_t DAT_145aa425d;
extern uint64_t DAT_145aa4278;
extern uint64_t DAT_145a60a30;
extern uint64_t DAT_145a5fa60;

void FUN_140a51170()
{
    const uint8_t value1 = DAT_145aa425d;
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = DAT_145aa4278;
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x28);
    if (value3 == 0) {
        return;
    }
    const uint64_t value4 = DAT_145a60a30;
    if (value4 == 0) {
        return;
    }
    const uint64_t value5 = DAT_145a5fa60;
    FUN_141b2d300(value5, value4);
    return;
}
}   // namespace f4m_140a51170

// @f4 0x140a511b0
namespace f4m_140a511b0 {
// src: reasoned name. The clock: its current stamp at +0x220.
struct StampClock {
    char unk000[0x220];
    uint64_t now;  // 220
};

extern StampClock* DAT_1458d0898;  // the clock

// src: reasoned name. A delayed step: its part at +0x30, a blocked flag at +0x84, a due stamp at +0x90 and a pending
// flag at +0x98.
struct DelayedStep {
    char unk00[0x30];
    char part[0x54];  // 30
    bool blocked;     // 84
    char unk85[0xb];
    uint64_t due;     // 90
    bool pending;     // 98
};

void FUN_140a5c9c0(void* part);  // runs the step on the part

// src: reasoned name. Runs the pending step once it is due and not blocked.
void FUN_140a511b0(DelayedStep* step)
{
    if (step->pending && DAT_1458d0898->now >= step->due && !step->blocked) {
        step->pending = false;
        FUN_140a5c9c0(step->part);
    }
}
}   // namespace f4m_140a511b0

// @f4 0x140a51200
namespace f4m_140a51200 {
struct Clock_140a51200 {
	uint8_t unk000[0x220];
	uint64_t now; // 220
};

struct Mode_140a51200 {
	uint8_t unk00[0x28];
	uint8_t active; // 28
};

struct Timer_140a51200 {
	uint8_t unk00[0x30];
	uint8_t sub30[0x54];
	uint8_t unk84;     // 84
	uint8_t unk85[0xb];
	uint64_t deadline; // 90
	uint8_t unk98;     // 98
	uint8_t unk99[7];
	int32_t counter;   // a0
};

extern Clock_140a51200* DAT_1458d0898;
extern uint8_t DAT_145aa425d;
extern Mode_140a51200* DAT_145aa4278;
extern void* DAT_145a60a30;
extern uint8_t DAT_1458d08b3;
extern void* DAT_1458d0ae8;
extern const char DAT_142c4bb83[];

void FUN_140a5c9c0(void* sub);
void FUN_140a51b60(void* target);
void FUN_1412ada10(void* sink, const char* title, const char* text, uint32_t unk, int32_t length, bool flag);

void FUN_140a51200(Timer_140a51200* self)
{
	if (self->unk98 && DAT_1458d0898->now >= self->deadline && !self->unk84) {
		self->unk98 = 0;
		FUN_140a5c9c0(self->sub30);
	}
	if (DAT_145aa425d && DAT_145aa4278->active && DAT_145a60a30) {
		int32_t counter = self->counter;
		if (counter > 0 && !DAT_1458d08b3) {
			self->counter = --counter;
			if (counter == 0)
				FUN_1412ada10(DAT_1458d0ae8, DAT_142c4bb83, "$SurvivalBumpDownMessage", 0, 20, false);
		}
		FUN_140a51b60(DAT_145a60a30);
	}
}
}   // namespace f4m_140a51200

// @f4 0x140a512d0
namespace f4m_140a512d0 {
// src: PC_PDB_2019 0x140a512d0

enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

class SaveLoadMessageTypeEvent {
public:
    int type;
    unsigned char valid;
};

template <class T> class BSTEventSource {};

extern "C" void FUN_141b42740(void* out, const char* text);
extern "C" void FUN_141b41d40(void* out, const char* text);
extern "C" void FUN_141b41e60(void* obj);
extern "C" void FUN_141b427e0(void* obj);
extern "C" void FUN_140a627d0(void* source, void* value);

extern "C" const char* DAT_14372eb58;
extern "C" const char* DAT_14372eac8;
extern "C" const char* DAT_14372eb28;
extern "C" const char* DAT_14372eab0;

struct UIObject {
    unsigned char pad[0x220];
    unsigned __int64 m220;
};
extern "C" UIObject* DAT_1458d0898;
extern "C" unsigned int DAT_143766e88;

struct MessageData {
    unsigned char m0[8];
    unsigned char m8[8];
};

struct GameUIModel {
    unsigned char gap00[0x10];
    unsigned char SaveLoadMessage[0x50];
    int eSaveLoadMessageType;
    unsigned char flag6c;
    unsigned char gap6d[3];
    unsigned __int64 timerStart;
    unsigned __int64 timerEnd;
    unsigned char timerActive;
    unsigned char gap81[0x47];

    virtual BSEventNotifyControl ProcessEvent(const SaveLoadMessageTypeEvent& arEvent,
                                              BSTEventSource<SaveLoadMessageTypeEvent>* source);
};

BSEventNotifyControl GameUIModel::ProcessEvent(const SaveLoadMessageTypeEvent& arEvent,
                                               BSTEventSource<SaveLoadMessageTypeEvent>* source)
{
    if (arEvent.valid != 0) {
        int msgType = arEvent.type;
        eSaveLoadMessageType = msgType;
        if (flag6c == 0)
            flag6c = 1;

        MessageData d0, d1, d5, d6;
        switch (msgType) {
        case 0: {
            FUN_141b42740(&d0.m0, DAT_14372eb58);
            FUN_141b41d40(&d0.m8, 0);
            FUN_140a627d0(&SaveLoadMessage, &d0);
            FUN_141b41e60(&d0.m8);
            FUN_141b427e0(&d0.m0);
            unsigned int count = DAT_143766e88;
            timerStart = DAT_1458d0898->m220;
            timerEnd = DAT_1458d0898->m220 + count;
            (&timerActive)[0] = 1;
            return BSEventNotifyControl_Continue;
        }
        case 1: {
            FUN_141b42740(&d1.m0, DAT_14372eac8);
            FUN_141b41d40(&d1.m8, 0);
            FUN_140a627d0(&SaveLoadMessage, &d1);
            FUN_141b41e60(&d1.m8);
            FUN_141b427e0(&d1.m0);
            unsigned int count = DAT_143766e88;
            timerStart = DAT_1458d0898->m220;
            timerEnd = DAT_1458d0898->m220 + count;
            timerActive = 1;
            return BSEventNotifyControl_Continue;
        }
        case 2: msgType = msgType; break;
        case 3: msgType = msgType; break;
        case 4: msgType = msgType; break;
        case 5: {
            FUN_141b42740(&d5.m0, DAT_14372eb28);
            FUN_141b41d40(&d5.m8, "UIMenuCancel");
            FUN_140a627d0(&SaveLoadMessage, &d5);
            FUN_141b41e60(&d5.m8);
            FUN_141b427e0(&d5.m0);
            unsigned int count = DAT_143766e88;
            timerStart = DAT_1458d0898->m220;
            timerEnd = DAT_1458d0898->m220 + count;
            timerActive = 1;
            break;
        }
        case 6: {
            FUN_141b42740(&d6.m0, DAT_14372eab0);
            FUN_141b41d40(&d6.m8, 0);
            FUN_140a627d0(&SaveLoadMessage, &d6);
            FUN_141b41e60(&d6.m8);
            FUN_141b427e0(&d6.m0);
            unsigned int count = DAT_143766e88;
            timerStart = DAT_1458d0898->m220;
            timerEnd = DAT_1458d0898->m220 + count;
            timerActive = 1;
            break;
        }
        case 7: msgType = msgType; break;
        case 8: msgType = msgType; break;
        default:
            return BSEventNotifyControl_Continue;
        }
        if (flag6c != 0)
            flag6c = 0;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a512d0

// @f4 0x140a514c0
namespace f4m_140a514c0 {
void FUN_140a51580();

int FUN_140a514c0()
{
    FUN_140a51580();
    return 0;
}
}   // namespace f4m_140a514c0

// @f4 0x140a514e0
namespace f4m_140a514e0 {
uint64_t FUN_140a51910(uint64_t);
class DispatchInterface140a514e0_15 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t DAT_145a60a30;
extern unsigned char DAT_145a62f50[];

uint32_t FUN_140a514e0()
{
    const uint64_t value1 = DAT_145a60a30;
    if (value1 == 0) {
        const uint64_t callResult1 = FUN_140a51910(reinterpret_cast<uintptr_t>(DAT_145a62f50));
        DAT_145a60a30 = callResult1;
        return 0;
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140a514e0_15*>(value1)->Invoke(0);
    DAT_145a60a30 = 0;
    const uint64_t callResult2 = FUN_140a51910(reinterpret_cast<uintptr_t>(DAT_145a62f50));
    DAT_145a60a30 = callResult2;
    return 0;
}
}   // namespace f4m_140a514e0

// @f4 0x140a51530
namespace f4m_140a51530 {
struct LazyStatic;
struct LazyResult;

LazyResult* FUN_140a51910(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a62f50;   // the static object
extern LazyResult* DAT_145a60a30;  // the cached result

// src: reasoned name. Sets up the static object the first time; reports success (0).
uint32_t FUN_140a51530()
{
    if (!DAT_145a60a30) {
        DAT_145a60a30 = FUN_140a51910(&DAT_145a62f50);
    }
    return 0;
}
}   // namespace f4m_140a51530

// @f4 0x140a51560
namespace f4m_140a51560 {
// src: reasoned name. The fields this function touches.
struct Record_140a51560 {
    char unk0[0x80];
    uint32_t value;  // 80
};

extern uint32_t DAT_143766ea0;  // the default value

// src: reasoned name. Resets the value at +0x80 to the default and returns 0.
uint32_t FUN_140a51560(Record_140a51560* record)
{
    record->value = DAT_143766ea0;
    return 0;
}
}   // namespace f4m_140a51560

// @f4 0x140a51580
namespace f4m_140a51580 {
// src: PC_PDB_2019 0x140a51580

class NiColor
{
public:
    float r;
    float g;
    float b;
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
};

struct GameColorData
{
    NiColor GameplayHUDColor;
    NiColor PlayerSetColor;
    NiColor PowerArmorHUDColor;
    NiColor HUDWarningColor;
    NiColor HUDAltWarningColor;
    NiColor PlayerSetBackgroundColor;
    NiColor PowerArmorBackgroundColor;
    NiColor GameplayHUDBackgroundColor;
};

namespace HUDMenuUtils
{
    NiColor GetPlayerSetColor();
    NiColor GetPowerArmorHUDColor();
    NiColor GetGameplayHUDColor();
    NiColor GetHUDWarningColor();
    NiColor GetHUDAltWarningColor();
    NiColor GetPlayerSetBackgroundColor();
    NiColor GetPowerArmorBackgroundColor();
    NiColor GetGameplayHUDBackgroundColor();
}

class ImageSpaceEffectVatsTarget
{
public:
    static void SetVatsEffectColor(const NiColor& arColor);
};

class BSGFxShaderFXTarget
{
public:
    static void SetGameColors(const GameColorData& arColors);
};

class GameUIModel
{
    void SetGameColors() const;
};

void GameUIModel::SetGameColors() const
{
    GameColorData nextGameColors;

    nextGameColors.PlayerSetColor = HUDMenuUtils::GetPlayerSetColor();
    nextGameColors.PowerArmorHUDColor = HUDMenuUtils::GetPowerArmorHUDColor();
    nextGameColors.GameplayHUDColor = HUDMenuUtils::GetGameplayHUDColor();
    nextGameColors.HUDWarningColor = HUDMenuUtils::GetHUDWarningColor();
    nextGameColors.HUDAltWarningColor = HUDMenuUtils::GetHUDAltWarningColor();
    nextGameColors.PlayerSetBackgroundColor = HUDMenuUtils::GetPlayerSetBackgroundColor();
    nextGameColors.PowerArmorBackgroundColor = HUDMenuUtils::GetPowerArmorBackgroundColor();
    nextGameColors.GameplayHUDBackgroundColor = HUDMenuUtils::GetGameplayHUDBackgroundColor();

    ImageSpaceEffectVatsTarget::SetVatsEffectColor(nextGameColors.GameplayHUDColor);
    BSGFxShaderFXTarget::SetGameColors(nextGameColors);
}
}   // namespace f4m_140a51580

// @f4 0x140a51700
namespace f4m_140a51700 {
// src: reasoned name. A singleton released through virtual slot 1.
class ReplacedSingleton700 {
public:
    virtual void Unk00();
    virtual void Release(uint32_t flags);  // 01 (reasoned name)
};

struct LazyResult;
extern LazyResult* DAT_145a60a30;  // the cached result
struct LazyStatic;
extern LazyStatic DAT_145a62f50;  // what the new one is made from

LazyResult* FUN_140a51910(LazyStatic* source);  // makes the new singleton

// src: reasoned name. Releases the current singleton and replaces it with a new one.
void FUN_140a51700()
{
    if (DAT_145a60a30) {
        reinterpret_cast<ReplacedSingleton700*>(DAT_145a60a30)->Release(0);
        DAT_145a60a30 = 0;
    }
    DAT_145a60a30 = FUN_140a51910(&DAT_145a62f50);
}
}   // namespace f4m_140a51700

// @f4 0x140a51910
namespace f4m_140a51910 {
class HUDDataModel;
class InputEvent;
extern "C" HUDDataModel* DAT_145a60a30;

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Policy> struct BSTSDMTraits { typedef Policy Storage; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Storage {};
template <class T, template <class> class Policy> class BSTSingletonSDM
    : BSTSingletonSDMBase<BSTSDMTraits<T, Policy<T>>> {
protected:
    BSTSingletonSDM() { Instance() = static_cast<T*>(this); }

private:
    static T*& Instance();
};

template <> inline HUDDataModel*& BSTSingletonSDM<HUDDataModel, BSTSingletonSDMOpStaticBuffer>::Instance()
{
    return DAT_145a60a30;
}

class BSInputEventReceiver {
public:
    virtual void PerformInputProcessing(const InputEvent* queueHead) = 0;

protected:
    BSInputEventReceiver() : currInputTimeCount(~0u) {}

private:
    unsigned currInputTimeCount;
};

class HUDRolloverModel {
public:
    HUDRolloverModel();

private:
    uint64_t storage[0x5a8 / 8];
};

class VATSCommandTargetEvent;
class PlayerAutoAimActorEvent;
class PlayerActivatePickRefEvent;
class VATSForcedEnemyHealthPercentEvent;
class HUDEnemyHealthDisplayEvent;
class PlayerAmmoCountEvent;
class ConditionBoyEvent;

template <class Event> class BSTValueEventSink {
public:
    BSTValueEventSink();

private:
    uint64_t storage[4];
};

template <class Event> class BSTValueEventSource {
public:
    BSTValueEventSource();

private:
    uint64_t storage[4];
};

template <> class BSTValueEventSource<HUDEnemyHealthDisplayEvent> {
public:
    BSTValueEventSource();

private:
    uint64_t storage[6];
};

template <class T> class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}

private:
    T value;
    bool hasValue;
};

class HUDTargetHealthModel {
public:
    HUDTargetHealthModel() : targetKind(kNoTarget) {}

private:
    enum TargetKind { kNoTarget = 3 };
    struct TargetTimer {
        TargetTimer() : startTime(0), endTime(0) {}
        uint64_t startTime;
        uint64_t endTime;
    };
    BSTValueEventSink<VATSCommandTargetEvent> commandTarget;
    BSTValueEventSink<PlayerAutoAimActorEvent> autoAimActor;
    BSTValueEventSink<PlayerActivatePickRefEvent> activatePickRef;
    BSTValueEventSink<VATSForcedEnemyHealthPercentEvent> forcedHealthPercent;
    BSTOptional<TargetTimer> targetLossTimer;
    BSTOptional<float> lastHealthPercent;
    TargetKind targetKind;
    BSTValueEventSource<HUDEnemyHealthDisplayEvent> enemyHealthDisplay;
};

class HUDRadiationModel {
public:
    HUDRadiationModel();

private:
    uint64_t storage[0x278 / 8];
};

class HUDExplosivesDataModel {
public:
    HUDExplosivesDataModel();

private:
    uint64_t storage[0x58 / 8];
};

class HUDDirectionalHitIndicatorDataModel {
public:
    HUDDirectionalHitIndicatorDataModel();

private:
    uint64_t storage[0x78 / 8];
};

class HUDAmmoCountModel {
    BSTValueEventSource<PlayerAmmoCountEvent> ammoCount;
    uint64_t ammoState;
};

class HUDMessagesModel {
public:
    HUDMessagesModel();

private:
    uint64_t storage[0x160 / 8];
};

class HUDPerkVaultBoyModel {
public:
    HUDPerkVaultBoyModel();

private:
    uint64_t storage[0xd8 / 8];
};

class HUDNotificationsModel {
public:
    HUDNotificationsModel();

private:
    uint64_t storage[0x280 / 8];
};

class HUDActiveEffectsModel {
public:
    HUDActiveEffectsModel();

private:
    uint64_t storage[0x460 / 8];
};

class CalculateCompassMarkersFunctor {
public:
    CalculateCompassMarkersFunctor();

private:
    uint64_t storage[0x58 / 8];
};

struct InitializedSpinLock : BSSpinLock {
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

class HUDDataModel : public BSTSingletonSDM<HUDDataModel, BSTSingletonSDMOpStaticBuffer>, public BSInputEventReceiver {
public:
    HUDDataModel();
    void PerformInputProcessing(const InputEvent* queueHead) override;

private:
    HUDRolloverModel RolloverModel;
    HUDTargetHealthModel TargetHealthModel;
    HUDRadiationModel RadiationModel;
    HUDExplosivesDataModel ExplosivesDataModel;
    HUDDirectionalHitIndicatorDataModel DirectionalHitIndicatorDataModel;
    HUDAmmoCountModel AmmoCountModel;
    HUDMessagesModel MessagesModel;
    HUDPerkVaultBoyModel PerkVaultBoyModel;
    HUDNotificationsModel NotificationsModel;
    HUDActiveEffectsModel ActiveEffectsModel;
    BSTValueEventSource<ConditionBoyEvent> ConditionBoy;
    CalculateCompassMarkersFunctor CompassMarkerFunctor;
    InitializedSpinLock CompassMarkerArrayLock;
};

// src: PC_PDB_2019 0x140a51910
HUDDataModel::HUDDataModel() : CompassMarkerArrayLock(InitializedSpinLock())
{
    static_assert(sizeof(HUDDataModel) == 5024, "HUD model layout");
}
}   // namespace f4m_140a51910

// @f4 0x140a51b60
namespace f4m_140a51b60 {
struct Object;
struct Local8;

struct Member5c0_Object
{
	char data[0xd8];
};

struct Member698_Object
{
	char data[0x278];
};

struct Member910_Object
{
	char data[0x58];
};

struct Member968_Object
{
	char data[0x78];
};

struct Member9e0_Object
{
	char data[0x28];
};

struct Membera08_Object
{
	char data[0x160];
};

struct Memberb68_Object
{
	char data[0xd8];
};

struct Memberc40_Object
{
	char data[0x280];
};

struct Memberec0_Object
{
	char data[0x460];
};

struct Member1320_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x5c0];
	Member5c0_Object k5c0;
	Member698_Object k698;
	Member910_Object k910;
	Member968_Object k968;
	Member9e0_Object k9e0;
	Membera08_Object ka08;
	Memberb68_Object kb68;
	Memberc40_Object kc40;
	Memberec0_Object kec0;
	Member1320_Object k1320;
};

struct Local8
{
	char pad00[0x8];
};

void FUN_140ad9b30(void*);
void FUN_140aaa390(void*);
void FUN_140a30ba0(void*);
void FUN_140a26f60(void*);
void FUN_140a19bf0(void*);
void FUN_140a48bf0(void*);
void FUN_140a7aee0(void*);
void FUN_140a65430(void*);
void FUN_140a0a2c0(void*);
void FUN_140bc4880(void*);
void FUN_140a628e0(void*, void*);
void FUN_140a51c40(Object*);

void FUN_140a51b60(Object* apThis)
{
	Local8 kLocal8;
	FUN_140ad9b30(&apThis->k5c0);
	FUN_140aaa390(&apThis->k698);
	FUN_140a30ba0(&apThis->k910);
	FUN_140a26f60(&apThis->k968);
	FUN_140a19bf0(&apThis->k9e0);
	FUN_140a48bf0(&apThis->ka08);
	FUN_140a7aee0(&apThis->kb68);
	FUN_140a65430(&apThis->kc40);
	FUN_140a0a2c0(&apThis->kec0);
	FUN_140bc4880(&kLocal8);
	FUN_140a628e0(&apThis->k1320, &kLocal8);
	FUN_140a51c40(apThis);
}
}   // namespace f4m_140a51b60

// @f4 0x140a51c10
namespace f4m_140a51c10 {
// src: reasoned name. The fields this function touches.
struct Record_140a51c10 {
    char unk0[0x18];
    void* part;  // 18
};

void FUN_140ab6aa0(void* part);  // first step
void FUN_140ab66a0(void* part);  // second step

// src: reasoned name. Runs both steps on the part at +0x18.
void FUN_140a51c10(Record_140a51c10* record)
{
    FUN_140ab6aa0(&record->part);
    FUN_140ab66a0(&record->part);
}
}   // namespace f4m_140a51c10

// @f4 0x140a51dc0
namespace f4m_140a51dc0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a51dc0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a51dc0

// @f4 0x140a51e40
namespace f4m_140a51e40 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a51e40(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a51e40

// @f4 0x140a51ed0
namespace f4m_140a51ed0 {
// Object whose top flag bits hold its state.
struct StatefulObject
{
    uint8_t header[0xc];
    volatile uint32_t flags;  // 0x0c
};

struct ObjectQueue;

// Manager singleton with a pending-object queue at 0x100.
struct ObjectManager
{
    uint8_t header[0x100];
    uint8_t queue[0x8];  // 0x100
};

extern ObjectManager* DAT_1438ccfd0;

void FUN_1400041b0(void* queue, StatefulObject* object);

// Returns the state stored in bits 28-30 of the flags.
inline uint32_t GetState(StatefulObject* object)
{
    return object->flags & 0x70000000;
}

// Visitor: queues every object in state 1 or 2; always continues.
bool FUN_140a51ed0(void* context, StatefulObject** objectSlot)
{
    StatefulObject* object = *objectSlot;
    ObjectManager* manager = DAT_1438ccfd0;
    uint32_t state = GetState(object);
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->queue, object);
        GetState(object);  // reads the state back after queuing
    }
    return true;
}
}   // namespace f4m_140a51ed0

// @f4 0x140a51f20
namespace f4m_140a51f20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a51f20(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a51f20

// @f4 0x140a51fa0
namespace f4m_140a51fa0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a51fa0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a51fa0

// @f4 0x140a51fc0
namespace f4m_140a51fc0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a51fc0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a51fc0

// @f4 0x140a51ff0
namespace f4m_140a51ff0 {
void FUN_140a62750(void* first, void* second, uint32_t mode);  // the mode-0 step
bool FUN_140a628e0(void* first, void* second, uint32_t mode);  // every other mode

// src: reasoned name (one instance of a template). Mode 0 runs 0x140a62750 and succeeds; other modes go to 0x140a628e0.
bool FUN_140a51ff0(void* first, void* second, uint32_t mode)
{
    if (mode == 0) {
        FUN_140a62750(first, second, mode);
        return true;
    }
    return FUN_140a628e0(first, second, mode);
}
}   // namespace f4m_140a51ff0
