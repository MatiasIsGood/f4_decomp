// src/f4staging/f4blk_140f60000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <stdlib.h>

// @f4 0x140f6c060
namespace f4m_140f6c060 {
struct Arg1;

struct Arg1
{
	char pad00[0x134];
	unsigned int u134;
};

extern unsigned __int64 DAT_1458ceb28;
void FUN_14124b320(unsigned __int64, unsigned char);
void FUN_140f6bfc0(unsigned __int64, Arg1*, unsigned __int64);

void FUN_140f6c060(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2)
{
	if ((apArg1->u134 & 0xc0000) == 0x40000)
	{
	FUN_14124b320(DAT_1458ceb28, 1);
	}
	FUN_140f6bfc0(auiArg0, apArg1, auiArg2);
}
}   // namespace f4m_140f6c060

// @f4 0x140f6c0c0
namespace f4m_140f6c0c0 {
struct Source_140f6c0c0 {
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual bool Unk23(uint32_t flags);
	virtual uint32_t Unk24();
	};

struct Owner_140f6c0c0;

struct Actor_140f6c0c0 {
	uint8_t unk000[0x128];
	Source_140f6c0c0 source; // 128
	uint8_t unk130[0x1d0];
	Owner_140f6c0c0* owner; // 300
};

uint32_t FUN_140f70350(Actor_140f6c0c0* actor);
int FUN_140db8920(Actor_140f6c0c0* actor);
void FUN_140e749c0(Owner_140f6c0c0* owner, Actor_140f6c0c0* actor, uint32_t flags);

bool FUN_140f6c0c0(void* handler, Actor_140f6c0c0* actor)
{
	uint32_t mode = actor->source.Unk24();
	FUN_140f70350(actor);
	if (mode - 1 <= 7) {
		bool result = true;
		Owner_140f6c0c0* owner = actor->owner;
		if (owner && FUN_140db8920(actor) <= 1)
			FUN_140e749c0(owner, actor, 0);
		else
			result = actor->source.Unk23(0);
		return result;
	}
	return false;
}
}   // namespace f4m_140f6c0c0

// @f4 0x140f6c190
namespace f4m_140f6c190 {
class BSFixedString;
class Actor;

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_WANT_TO_SIT = 5,
    SIT_SLEEP_STATE_WANT_TO_WAKE = 8
};

class AIProcess
{
public:
    void SetSitSleepState(Actor* apActor, SIT_SLEEP_STATE aeState);
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    char pad08[0x18 - 0x08];
};

class ActorState
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual bool SetSitSleepState(SIT_SLEEP_STATE aeState);    // slot 35 (0x118)
    virtual SIT_SLEEP_STATE GetSitSleepState() const;         // slot 36 (0x120)
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    char pad130[0x300 - 0x130];
    AIProcess* pCurrentProcess;     // 0x300
};

int FUN_140db8920(Actor* apActor);  // Actor::GetProcessLevel

class IHandlerFunctor
{
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(Actor& arActor, const BSFixedString&) = 0;
};

class BedFurnitureExitHandler : public IHandlerFunctor
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6c190
bool BedFurnitureExitHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    SIT_SLEEP_STATE eState = arActor.GetSitSleepState();
    if (eState >= SIT_SLEEP_STATE_WANT_TO_SIT && eState <= SIT_SLEEP_STATE_WANT_TO_WAKE)
    {
        bool bResult = true;
        AIProcess* pProcess = arActor.pCurrentProcess;
        if (pProcess && FUN_140db8920(&arActor) <= 1)
            pProcess->SetSitSleepState(&arActor, SIT_SLEEP_STATE_NORMAL);
        else
            bResult = arActor.SetSitSleepState(SIT_SLEEP_STATE_NORMAL);
        return bResult;
    }
    return false;
}
}   // namespace f4m_140f6c190

// @f4 0x140f6c250
namespace f4m_140f6c250 {
struct BSPointerHandle_140f6c250;
struct HandleSource_140f6c250;
struct TESObjectREFR_140f6c250;
struct UI_140f6c250;
struct BSFixedString_140f6c250;
struct PlayerCamera_140f6c250;
struct TESCameraState_140f6c250;
struct Actor_140f6c250;

extern uint32_t DAT_1438cce04;
extern UI_140f6c250* DAT_1458d0898;
extern PlayerCamera_140f6c250* DAT_1458ceb28;

uint32_t* FUN_140e753a0(HandleSource_140f6c250* source, uint32_t* out);
bool FUN_14000ac90(const BSPointerHandle_140f6c250& handle, TESObjectREFR_140f6c250*& pointer);
void FUN_1403f7650(TESObjectREFR_140f6c250* object);
bool FUN_1403152e0(TESObjectREFR_140f6c250* object);
const BSFixedString_140f6c250& FUN_14204bd90();
bool FUN_142042160(UI_140f6c250* ui, const BSFixedString_140f6c250& name);
TESCameraState_140f6c250* FUN_14124e930(PlayerCamera_140f6c250* camera);
void FUN_14082e930(PlayerCamera_140f6c250* camera, TESCameraState_140f6c250* state);
void FUN_14124b320(PlayerCamera_140f6c250* camera, bool flag);
void FUN_1412c0e20(TESObjectREFR_140f6c250* ref);
void FUN_140f70350(Actor_140f6c250* actor);
int FUN_140db8920(Actor_140f6c250* actor);
void FUN_140e749c0(HandleSource_140f6c250* source, Actor_140f6c250* actor, int mode);

struct PlayerFurnitureExitHandler {
    bool executeHandler(Actor_140f6c250& actor, const BSFixedString_140f6c250& unused);

    uint64_t unk00;                   
};

struct BSPointerHandle_140f6c250 {
    uint32_t handle;                  
};

struct HandleSource_140f6c250 {
    uint64_t unk00;                   
};

struct BSFixedString_140f6c250 {
    uint64_t unk00;                   
};

struct HandleRef_140f6c250 {
    virtual void unk00();
    virtual void Release();
    long refCount;                    
};

struct TESObjectREFR_140f6c250 {
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    HandleRef_140f6c250 refObj;       
};

struct UI_140f6c250 {
    uint64_t unk00;                   
};

struct TESCameraState_140f6c250 {
    uint64_t unk00;                   
};

struct PlayerCamera_140f6c250 {
    uint64_t unk000;                  
    uint64_t unk008;                  
    uint64_t unk010;                  
    uint64_t unk018;                  
    uint64_t unk020;                  
    uint64_t unk028;                  
    uint64_t unk030;                  
    uint64_t unk038;                  
    uint64_t unk040;                  
    uint64_t unk048;                  
    uint64_t unk050;                  
    uint64_t unk058;                  
    uint64_t unk060;                  
    uint64_t unk068;                  
    uint64_t unk070;                  
    uint64_t unk078;                  
    uint64_t unk080;                  
    uint64_t unk088;                  
    uint64_t unk090;                  
    uint64_t unk098;                  
    uint64_t unk0a0;                  
    uint64_t unk0a8;                  
    uint64_t unk0b0;                  
    uint64_t unk0b8;                  
    uint64_t unk0c0;                  
    uint64_t unk0c8;                  
    uint64_t unk0d0;                  
    uint64_t unk0d8;                  
    uint64_t unk0e0;                  
    uint64_t unk0e8;                  
    uint64_t unk0f0;                  
    uint64_t unk0f8;                  
    uint64_t unk100;                  
    uint64_t unk108;                  
    uint64_t unk110;                  
    uint64_t unk118;                  
    uint64_t unk120;                  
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
    uint64_t unk1a0;                  
    uint8_t unk1a8;                   
    uint8_t unk1a9;                   
    uint8_t unk1aa;                   
    uint8_t flag1ab;                  
};

struct ExitHandler_140f6c250 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual bool unk118(bool flag);
};

struct Actor_140f6c250 {
    uint64_t unk000;                  
    uint64_t unk008;                  
    uint64_t unk010;                  
    uint64_t unk018;                  
    uint64_t unk020;                  
    uint64_t unk028;                  
    uint64_t unk030;                  
    uint64_t unk038;                  
    uint64_t unk040;                  
    uint64_t unk048;                  
    uint64_t unk050;                  
    uint64_t unk058;                  
    uint64_t unk060;                  
    uint64_t unk068;                  
    uint64_t unk070;                  
    uint64_t unk078;                  
    uint64_t unk080;                  
    uint64_t unk088;                  
    uint64_t unk090;                  
    uint64_t unk098;                  
    uint64_t unk0a0;                  
    uint64_t unk0a8;                  
    uint64_t unk0b0;                  
    uint64_t unk0b8;                  
    uint64_t unk0c0;                  
    uint64_t unk0c8;                  
    uint64_t unk0d0;                  
    uint64_t unk0d8;                  
    uint64_t unk0e0;                  
    uint64_t unk0e8;                  
    uint64_t unk0f0;                  
    uint64_t unk0f8;                  
    uint64_t unk100;                  
    uint64_t unk108;                  
    uint64_t unk110;                  
    uint64_t unk118;                  
    uint64_t unk120;                  
    ExitHandler_140f6c250 unk128;     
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
    uint64_t unk1a0;                  
    uint64_t unk1a8;                  
    uint64_t unk1b0;                  
    uint64_t unk1b8;                  
    uint64_t unk1c0;                  
    uint64_t unk1c8;                  
    uint64_t unk1d0;                  
    uint64_t unk1d8;                  
    uint64_t unk1e0;                  
    uint64_t unk1e8;                  
    uint64_t unk1f0;                  
    uint64_t unk1f8;                  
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
    uint64_t unk2a0;                  
    uint64_t unk2a8;                  
    uint64_t unk2b0;                  
    uint64_t unk2b8;                  
    uint64_t unk2c0;                  
    uint64_t unk2c8;                  
    uint64_t unk2d0;                  
    uint64_t unk2d8;                  
    uint64_t unk2e0;                  
    uint64_t unk2e8;                  
    uint64_t unk2f0;                  
    uint64_t unk2f8;                  
    HandleSource_140f6c250* unk300;   
};


struct RefWrap_140f6c250 { TESObjectREFR_140f6c250* p; };
// src: PC_PDB_2019 0x140f6c250
bool PlayerFurnitureExitHandler::executeHandler(Actor_140f6c250& actor, const BSFixedString_140f6c250& unused)
{
    uint32_t actorHandle;
    uint32_t defaultHandle;
    uint32_t* selectedHandle;
    if (actor.unk300 != 0) {
        uint32_t scratch;
        actorHandle = *FUN_140e753a0(actor.unk300, &scratch);
        selectedHandle = &actorHandle;
    } else {
        defaultHandle = DAT_1438cce04;
        selectedHandle = &defaultHandle;
    }

    BSPointerHandle_140f6c250 pointerHandle;
    pointerHandle.handle = *selectedHandle;
    RefWrap_140f6c250 refrOut = { 0 };
    FUN_14000ac90(pointerHandle, (TESObjectREFR_140f6c250*&)refrOut.p);
    RefWrap_140f6c250 refr = refrOut;

    if (refr.p != 0) {
        FUN_1403f7650(refr.p);
        if (FUN_1403152e0(refr.p)) {
            UI_140f6c250* ui = DAT_1458d0898;
            const BSFixedString_140f6c250& menuName = FUN_14204bd90();
            if (!FUN_142042160(ui, menuName)) {
                PlayerCamera_140f6c250* camera = DAT_1458ceb28;
                TESCameraState_140f6c250* state = FUN_14124e930(camera);
                FUN_14082e930(camera, state);
            } else {
                DAT_1458ceb28->flag1ab = 1;
            }
        }
    }
    FUN_14124b320(DAT_1458ceb28, false);
    FUN_1412c0e20(0);

    FUN_140f70350(&actor);
    HandleSource_140f6c250* source = actor.unk300;
    bool result = true;
    if (source != 0 && FUN_140db8920(&actor) <= 1)
        FUN_140e749c0(source, &actor, 0);
    else
        result = actor.unk128.unk118(false);

    if (refr.p != 0) {
        HandleRef_140f6c250* ref = &refr.p->refObj;
        long decrementedCount = _InterlockedDecrement(&ref->refCount);
        if ((decrementedCount & 0x3ff) == 0)
            ref->Release();
    }
    return result;
}
}   // namespace f4m_140f6c250

// @f4 0x140f6c3b0
namespace f4m_140f6c3b0 {
struct Actor;
struct Process;
void* FUN_140ca6be0(Actor* actor);
bool FUN_140e03ea0(Actor* actor);
void FUN_140e79d20(Process* process);
void FUN_140d78330(Actor* actor, void* target, float delay, bool force, bool hasTarget);

struct ActorAccess {
    uint8_t unk00[0x300];
    Process* process;
};

struct ResetHandler {
    bool FUN_140f6c3b0(Actor* actor);
};

// Resets the actor's current target.
bool ResetHandler::FUN_140f6c3b0(Actor* actor) {
    void* target = FUN_140ca6be0(actor);
    if (FUN_140e03ea0(actor)) {
        Process* process = reinterpret_cast<ActorAccess*>(actor)->process;
        if (process) {
            FUN_140e79d20(process);
        }
    }
    FUN_140d78330(actor, target, 0.0f, true, target != 0);
    return true;
}
}   // namespace f4m_140f6c3b0

// @f4 0x140f6c420
namespace f4m_140f6c420 {
class Actor;

class BSFixedString;

class HeadTrackingOnHandler;

// src: RTTI (.?AVActor@@); fields from this function
struct HeadTrackingOnHandlerActorView {
    uint8_t unk000[0x130];
    uint32_t flags130;   // 130
};

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI (HeadTrackingOnHandler). It
// sets bit 0x80000000 of the actor's +0x130 flags and reports the event handled.
bool ExecuteHandler(HeadTrackingOnHandler* handler, Actor& actor, const BSFixedString& tag)
{
    reinterpret_cast<HeadTrackingOnHandlerActorView*>(&actor)->flags130 |= 0x80000000u;
    return true;
}
}   // namespace f4m_140f6c420

// @f4 0x140f6c440
namespace f4m_140f6c440 {
class Actor;

class BSFixedString;

class HeadTrackingOffHandler;

void FUN_140dadf50(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (HeadTrackingOffHandler). The animation-event handler calls FUN_140dadf50 on the actor and reports the event handled.
bool ExecuteHandler(HeadTrackingOffHandler* handler, Actor& actor, const BSFixedString& tag)
{
    FUN_140dadf50(&actor);
    return true;
}
}   // namespace f4m_140f6c440

// @f4 0x140f6c460
namespace f4m_140f6c460 {
class Actor;

class BSFixedString;

class HeadTrackingRotationOnHandler;

// src: RTTI (.?AVActor@@); fields from this function
struct HeadTrackingRotationOnHandlerActorView {
    uint8_t unk000[0x134];
    uint32_t flags134;   // 134
};

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI (HeadTrackingRotationOnHandler). It
// sets bit 0x100000 of the actor's +0x134 flags and reports the event handled.
bool ExecuteHandler(HeadTrackingRotationOnHandler* handler, Actor& actor, const BSFixedString& tag)
{
    reinterpret_cast<HeadTrackingRotationOnHandlerActorView*>(&actor)->flags134 |= 0x100000u;
    return true;
}
}   // namespace f4m_140f6c460

// @f4 0x140f6c480
namespace f4m_140f6c480 {
class Actor;

class BSFixedString;

class HeadTrackingRotationOffHandler;

// src: RTTI (.?AVActor@@); fields from this function
struct HeadTrackingRotationOffHandlerActorView {
    uint8_t unk000[0x134];
    uint32_t flags134;   // 134
};

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI (HeadTrackingRotationOffHandler). It
// clears bit 0x100000 of the actor's +0x134 flags and reports the event handled.
bool ExecuteHandler(HeadTrackingRotationOffHandler* handler, Actor& actor, const BSFixedString& tag)
{
    reinterpret_cast<HeadTrackingRotationOffHandlerActorView*>(&actor)->flags134 &= ~0x100000u;
    return true;
}
}   // namespace f4m_140f6c480

// @f4 0x140f6c4a0
namespace f4m_140f6c4a0 {
uint64_t FUN_140d5ce60(uint64_t, uint64_t, uint32_t);

extern uint64_t DAT_145ac64f0;

uint8_t FUN_140f6c4a0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = DAT_145ac64f0;
    FUN_140d5ce60(value1, arg2, 1);
    return 1;
}
}   // namespace f4m_140f6c4a0

// @f4 0x140f6c4d0
namespace f4m_140f6c4d0 {
uint64_t FUN_140d5ce60(uint64_t, uint64_t, uint32_t);

extern uint64_t DAT_145ac64f0;

uint8_t FUN_140f6c4d0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = DAT_145ac64f0;
    FUN_140d5ce60(value1, arg2, 2);
    return 1;
}
}   // namespace f4m_140f6c4d0

// @f4 0x140f6c500
namespace f4m_140f6c500 {
uint64_t FUN_140d5ce60(uint64_t, uint64_t, uint32_t);

extern uint64_t DAT_145ac64f0;

uint8_t FUN_140f6c500(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = DAT_145ac64f0;
    FUN_140d5ce60(value1, arg2, 3);
    return 1;
}
}   // namespace f4m_140f6c500

// @f4 0x140f6c530
namespace f4m_140f6c530 {
uint64_t FUN_140d5ce60(uint64_t, uint64_t, uint32_t);

extern uint64_t DAT_145ac64f0;

uint8_t FUN_140f6c530(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = DAT_145ac64f0;
    FUN_140d5ce60(value1, arg2, 4);
    return 1;
}
}   // namespace f4m_140f6c530

// @f4 0x140f6c560
namespace f4m_140f6c560 {
uint64_t FUN_140d5ce60(uint64_t, uint64_t, uint32_t);

extern uint64_t DAT_145ac64f0;

uint8_t FUN_140f6c560(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = DAT_145ac64f0;
    FUN_140d5ce60(value1, arg2, 5);
    return 1;
}
}   // namespace f4m_140f6c560

// @f4 0x140f6c590
namespace f4m_140f6c590 {
class Actor;

class BSFixedString;

class FlightLandHandler;

class HandlerTargetManager;
extern HandlerTargetManager* DAT_145ac64f0;                                        // the manager told about the actor
void FUN_140d5ce60(HandlerTargetManager* manager, Actor* actor, uint32_t flags);     // hands the actor to it

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI (FlightLandHandler). Hands
// the actor to DAT_145ac64f0 through FUN_140d5ce60 and reports the event handled.
bool ExecuteHandler(FlightLandHandler* handler, Actor& actor, const BSFixedString& tag)
{
    FUN_140d5ce60(DAT_145ac64f0, &actor, 0);
    return true;
}
}   // namespace f4m_140f6c590

// @f4 0x140f6c5b0
namespace f4m_140f6c5b0 {
void FUN_140e03e80(void*, int);

bool FUN_140f6c5b0(void*, void* object)
{
    FUN_140e03e80(object, 0);
    return true;
}
}   // namespace f4m_140f6c5b0

// @f4 0x140f6c5d0
namespace f4m_140f6c5d0 {
uint64_t FUN_140d5a8c0(uint64_t, uint64_t, uint8_t);
uint64_t FUN_140d5ce60(uint64_t, uint64_t, uint32_t);

extern uint64_t DAT_145ac64f0;

uint8_t FUN_140f6c5d0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = DAT_145ac64f0;
    FUN_140d5a8c0(value1, arg2, 1);
    const uint64_t value3 = DAT_145ac64f0;
    FUN_140d5ce60(value3, arg2, 6);
    return 1;
}
}   // namespace f4m_140f6c5d0

// @f4 0x140f6c610
namespace f4m_140f6c610 {
class Actor;

class BSFixedString;

class FlightActionEntryEndHandler;

void FUN_140dacb70(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (FlightActionEntryEndHandler). The animation-event handler calls FUN_140dacb70 on the actor and reports the event handled.
bool ExecuteHandler(FlightActionEntryEndHandler* handler, Actor& actor, const BSFixedString& tag)
{
    FUN_140dacb70(&actor);
    return true;
}
}   // namespace f4m_140f6c610

// @f4 0x140f6c630
namespace f4m_140f6c630 {
class Actor;

class BSFixedString;

class FlightActionEndHandler;

class HandlerTargetManager;
extern HandlerTargetManager* DAT_145ac64f0;                                        // the manager told about the actor
void FUN_140d5a8c0(HandlerTargetManager* manager, Actor* actor, uint32_t flags);     // hands the actor to it

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI (FlightActionEndHandler). Hands
// the actor to DAT_145ac64f0 through FUN_140d5a8c0 and reports the event handled.
bool ExecuteHandler(FlightActionEndHandler* handler, Actor& actor, const BSFixedString& tag)
{
    FUN_140d5a8c0(DAT_145ac64f0, &actor, 0);
    return true;
}
}   // namespace f4m_140f6c630

// @f4 0x140f6c650
namespace f4m_140f6c650 {
void FUN_140f704b0(void*, void*, unsigned char);

void FUN_140f6c650(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140f704b0(apArg2, apArg3, 1);
}
}   // namespace f4m_140f6c650

// @f4 0x140f6c670
namespace f4m_140f6c670 {
void FUN_140f704b0(void*, void*, int);

void FUN_140f6c670(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140f704b0(apArg2, apArg3, 0);
}
}   // namespace f4m_140f6c670

// @f4 0x140f6c8e0
namespace f4m_140f6c8e0 {
class BSFixedString
{
public:
    unsigned int QLength() const;
    // Q14: declared throw() for the bytes, for the same reason as Actor::GetWeaponEquipIndex below.
    const char* QString() const throw();

    const char* pString;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

// A reference-counted pointer: the object is deleted when its count drops to zero.
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        Release(pObject);
    }

    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }

    T* pObject;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESObjectWEAP : public TESForm
{
};

// Which equipped item an attack uses.
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0) {}
    explicit BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}

    unsigned int uiIndex;
};

// Attack states (names as in the modding community's Fallout 4 headers).
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0,
    ATTACK_STATE_DRAW = 1,
    ATTACK_STATE_SWING = 2,
    ATTACK_STATE_HIT = 3,
    ATTACK_STATE_NEXT_ATTACK = 4,
    ATTACK_STATE_FOLLOW_THROUGH = 5,
    ATTACK_STATE_BASH = 6,
    ATTACK_STATE_BOW_DRAW = 8,
    ATTACK_STATE_BOW_ATTACHED = 9,
    ATTACK_STATE_BOW_DRAWN = 10,
    ATTACK_STATE_BOW_FOLLOW_THROUGH = 14
};

class Actor
{
public:
    // Q14: declared throw() for the bytes: the game function has no exception frame although a temporary with a
    // destructor is alive across this call, which under /EHsc means the call could not throw.
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& akWeapon) const throw();
    void SetAttackState(BGSEquipIndex aeEquipIndex, ATTACK_STATE_ENUM aeState);
};

class BowDrawnHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// src: PC_PDB_2019 0x140f6c8e0
bool BowDrawnHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    BGSEquipIndex equipIndex = arPayload.QLength() == 0 ? arActor.GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0))
                                                        : BGSEquipIndex(atoi(arPayload.QString()));
    arActor.SetAttackState(equipIndex, ATTACK_STATE_BOW_DRAWN);
    return true;
}
}   // namespace f4m_140f6c8e0

// @f4 0x140f6c9a0
namespace f4m_140f6c9a0 {
extern "C" {
int FUN_141b42170(void* aPayload);                       // BSFixedString::QLength
const char* FUN_141b41fe0(void* aPayload);               // BSFixedString::QString
__declspec(dllimport) int atoi(const char* aString);     // msvcr110.dll!atoi
}

struct BGSEquipIndex {
    unsigned int uiIndex;
};

struct TBO_InstanceData;

struct BGSObjectInstance {
    void* base;
    TBO_InstanceData* spInstanceData;
};

struct TBO_InstanceData {
    void** vtable;
    volatile long refCount;
};

struct Actor;

extern "C" {
void FUN_1402f7b50(BGSObjectInstance* aInstance, void* aForm, void* aExtra); // BGSObjectInstance constructor
BGSEquipIndex* FUN_140dffdd0(Actor* aActor, BGSEquipIndex* aOut, const BGSObjectInstance* aInstance); // Actor::GetWeaponEquipIndex
void FUN_140e00870(Actor* aActor, BGSEquipIndex aState, unsigned int aAttackState); // Actor::SetAttackState
}

char FUN_140f6c9a0(void* aThis, Actor* arActor, void* arPayload) // BowReleaseHandler::executeHandler  // src: PDB 1.10.155
{
    int fromPayload = 0;
    int payloadEquipIndex = 0;
    BGSEquipIndex defaultEquipIndex;
    BGSObjectInstance defaultInstance;
    BGSEquipIndex* weaponEquipIndex;

    if (FUN_141b42170(arPayload) == 0)
    {
        FUN_1402f7b50(&defaultInstance, nullptr, nullptr);
        fromPayload = 1;
        weaponEquipIndex = FUN_140dffdd0(arActor, &defaultEquipIndex, &defaultInstance);
    }
    else
    {
        const char* payloadString = FUN_141b41fe0(arPayload);
        payloadEquipIndex = atoi(payloadString);
        weaponEquipIndex = (BGSEquipIndex*)&payloadEquipIndex;
    }

    BGSEquipIndex equipState = *weaponEquipIndex;
    if ((fromPayload & 1) != 0)
    {
        TBO_InstanceData* instanceData = defaultInstance.spInstanceData;
        if (instanceData != nullptr)
        {
            if (_InterlockedDecrement(&instanceData->refCount) == 0)
            {
                ((void(__fastcall*)(TBO_InstanceData*, int))instanceData->vtable[0])(instanceData, 1);
            }
        }
    }
    FUN_140e00870(arActor, equipState, 0xBu);
    return 1;
}
}   // namespace f4m_140f6c9a0

// @f4 0x140f6ca60
namespace f4m_140f6ca60 {
class BSFixedString
{
public:
    unsigned int QLength() const;
    // Q14: declared throw() for the bytes, for the same reason as Actor::GetWeaponEquipIndex below.
    const char* QString() const throw();

    const char* pString;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

// Release policy of the game's intrusively counted objects: the object is deleted when its count drops to zero.
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        RefManager::Release(pObject);
    }

    T* pObject;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESObjectWEAP : public TESForm
{
};

class BipedAnim;

// Which equipped item an attack uses.
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0) {}
    explicit BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}

    unsigned int uiIndex;
};

// Attack states (names as in the modding community's Fallout 4 headers).
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0,
    ATTACK_STATE_DRAW = 1,
    ATTACK_STATE_SWING = 2,
    ATTACK_STATE_HIT = 3,
    ATTACK_STATE_NEXT_ATTACK = 4,
    ATTACK_STATE_FOLLOW_THROUGH = 5,
    ATTACK_STATE_BASH = 6,
    ATTACK_STATE_BOW_DRAW = 8,
    ATTACK_STATE_BOW_ATTACHED = 9,
    ATTACK_STATE_BOW_DRAWN = 10,
    ATTACK_STATE_BOW_FOLLOW_THROUGH = 14
};

class Actor
{
public:
    virtual ~Actor();
    // Slots 1 to 236 are not called here, except 162.
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual const BSTSmartPointer<BipedAnim>& FUN_140d88810() const; // slot 162: the biped (TESObjectREFR has an empty one)
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    virtual void VirtualSlot192();
    virtual void VirtualSlot193();
    virtual void VirtualSlot194();
    virtual void VirtualSlot195();
    virtual void VirtualSlot196();
    virtual void VirtualSlot197();
    virtual void VirtualSlot198();
    virtual void VirtualSlot199();
    virtual void VirtualSlot200();
    virtual void VirtualSlot201();
    virtual void VirtualSlot202();
    virtual void VirtualSlot203();
    virtual void VirtualSlot204();
    virtual void VirtualSlot205();
    virtual void VirtualSlot206();
    virtual void VirtualSlot207();
    virtual void VirtualSlot208();
    virtual void VirtualSlot209();
    virtual void VirtualSlot210();
    virtual void VirtualSlot211();
    virtual void VirtualSlot212();
    virtual void VirtualSlot213();
    virtual void VirtualSlot214();
    virtual void VirtualSlot215();
    virtual void VirtualSlot216();
    virtual void VirtualSlot217();
    virtual void VirtualSlot218();
    virtual void VirtualSlot219();
    virtual void VirtualSlot220();
    virtual void VirtualSlot221();
    virtual void VirtualSlot222();
    virtual void VirtualSlot223();
    virtual void VirtualSlot224();
    virtual void VirtualSlot225();
    virtual void VirtualSlot226();
    virtual void VirtualSlot227();
    virtual void VirtualSlot228();
    virtual void VirtualSlot229();
    virtual void VirtualSlot230();
    virtual void VirtualSlot231();
    virtual void VirtualSlot232();
    virtual void VirtualSlot233();
    virtual void VirtualSlot234();
    virtual void VirtualSlot235();
    virtual void VirtualSlot236();
    virtual void AttachArrow(const BSTSmartPointer<BipedAnim>& arBiped, BGSEquipIndex aeEquipIndex); // slot 237

    // Q14: declared throw() for the bytes: the game function has no exception frame although a temporary with a
    // destructor is alive across this call, which under /EHsc means the call could not throw.
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& akWeapon) const throw();
    void SetAttackState(BGSEquipIndex aeEquipIndex, ATTACK_STATE_ENUM aeState);
};

class ArrowAttachHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// src: PC_PDB_2019 0x140f6ca60
bool ArrowAttachHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    BGSEquipIndex equipIndex = arPayload.QLength() == 0 ? arActor.GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0))
                                                        : BGSEquipIndex(atoi(arPayload.QString()));
    arActor.AttachArrow(arActor.FUN_140d88810(), equipIndex);
    arActor.SetAttackState(equipIndex, ATTACK_STATE_BOW_ATTACHED);
    return true;
}
}   // namespace f4m_140f6ca60

// @f4 0x140f6cb30
namespace f4m_140f6cb30 {
class BSFixedString
{
public:
    unsigned int QLength() const;
    // Q14: declared throw() for the bytes, for the same reason as Actor::GetWeaponEquipIndex below.
    const char* QString() const throw();

    const char* pString;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

// Release policy of the game's intrusively counted objects: the object is deleted when its count drops to zero.
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        RefManager::Release(pObject);
    }

    T* pObject;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESObjectWEAP : public TESForm
{
};

class BipedAnim;

// Which equipped item an attack uses.
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0) {}
    explicit BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}

    unsigned int uiIndex;
};

// Attack states (names as in the modding community's Fallout 4 headers).
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0,
    ATTACK_STATE_DRAW = 1,
    ATTACK_STATE_SWING = 2,
    ATTACK_STATE_HIT = 3,
    ATTACK_STATE_NEXT_ATTACK = 4,
    ATTACK_STATE_FOLLOW_THROUGH = 5,
    ATTACK_STATE_BASH = 6,
    ATTACK_STATE_BOW_DRAW = 8,
    ATTACK_STATE_BOW_ATTACHED = 9,
    ATTACK_STATE_BOW_DRAWN = 10,
    ATTACK_STATE_BOW_FOLLOW_THROUGH = 14
};

class Actor
{
public:
    virtual ~Actor();
    // Slots 1 to 236 are not called here, except 162.
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual const BSTSmartPointer<BipedAnim>& FUN_140d88810() const; // slot 162: the biped (TESObjectREFR has an empty one)
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    virtual void VirtualSlot192();
    virtual void VirtualSlot193();
    virtual void VirtualSlot194();
    virtual void VirtualSlot195();
    virtual void VirtualSlot196();
    virtual void VirtualSlot197();
    virtual void VirtualSlot198();
    virtual void VirtualSlot199();
    virtual void VirtualSlot200();
    virtual void VirtualSlot201();
    virtual void VirtualSlot202();
    virtual void VirtualSlot203();
    virtual void VirtualSlot204();
    virtual void VirtualSlot205();
    virtual void VirtualSlot206();
    virtual void VirtualSlot207();
    virtual void VirtualSlot208();
    virtual void VirtualSlot209();
    virtual void VirtualSlot210();
    virtual void VirtualSlot211();
    virtual void VirtualSlot212();
    virtual void VirtualSlot213();
    virtual void VirtualSlot214();
    virtual void VirtualSlot215();
    virtual void VirtualSlot216();
    virtual void VirtualSlot217();
    virtual void VirtualSlot218();
    virtual void VirtualSlot219();
    virtual void VirtualSlot220();
    virtual void VirtualSlot221();
    virtual void VirtualSlot222();
    virtual void VirtualSlot223();
    virtual void VirtualSlot224();
    virtual void VirtualSlot225();
    virtual void VirtualSlot226();
    virtual void VirtualSlot227();
    virtual void VirtualSlot228();
    virtual void VirtualSlot229();
    virtual void VirtualSlot230();
    virtual void VirtualSlot231();
    virtual void VirtualSlot232();
    virtual void VirtualSlot233();
    virtual void VirtualSlot234();
    virtual void VirtualSlot235();
    virtual void VirtualSlot236();
    virtual void AttachArrow(const BSTSmartPointer<BipedAnim>& arBiped, BGSEquipIndex aeEquipIndex); // slot 237
    virtual void DetachArrow(const BSTSmartPointer<BipedAnim>& arBiped, BGSEquipIndex aeEquipIndex); // slot 238

    // Q14: declared throw() for the bytes: the game function has no exception frame although a temporary with a
    // destructor is alive across this call, which under /EHsc means the call could not throw.
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& akWeapon) const throw();
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aeEquipIndex) const;
    void SetAttackState(BGSEquipIndex aeEquipIndex, ATTACK_STATE_ENUM aeState);
};

class ArrowDetachHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// src: PC_PDB_2019 0x140f6cb30
bool ArrowDetachHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    BGSEquipIndex equipIndex = arPayload.QLength() == 0 ? arActor.GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0))
                                                        : BGSEquipIndex(atoi(arPayload.QString()));
    if (arActor.GetAttackState(equipIndex) >= ATTACK_STATE_BOW_ATTACHED)
    {
        arActor.DetachArrow(arActor.FUN_140d88810(), equipIndex);
        arActor.SetAttackState(equipIndex, ATTACK_STATE_NONE);
    }
    return true;
}
}   // namespace f4m_140f6cb30

// @f4 0x140f6cdd0
namespace f4m_140f6cdd0 {
uint64_t FUN_140e13670(uint64_t, uint8_t);

uint8_t FUN_140f6cdd0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x134);
    FUN_140e13670(arg2, ((~static_cast<uint8_t>((value1 >> 9))) & 1));
    return 1;
}
}   // namespace f4m_140f6cdd0

// @f4 0x140f6ce00
namespace f4m_140f6ce00 {
class Actor;

class BSFixedString;

class EndSummonAnimationHandler;

void FUN_140e14e30(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (EndSummonAnimationHandler). The animation-event handler calls FUN_140e14e30 on the actor and reports the event handled.
bool ExecuteHandler(EndSummonAnimationHandler* handler, Actor& actor, const BSFixedString& tag)
{
    FUN_140e14e30(&actor);
    return true;
}
}   // namespace f4m_140f6ce00

// @f4 0x140f6cfb0
namespace f4m_140f6cfb0 {
struct AnimationState_140f6cfb0;
struct AnimationManager_140f6cfb0;

struct AnimationEventSource_140f6cfb0 {
    char unknown[0x300];
    AnimationState_140f6cfb0* state;
};

extern AnimationManager_140f6cfb0* DAT_1458ceb30;
void FUN_140e35da0(AnimationState_140f6cfb0*);
bool FUN_140e35dd0(AnimationState_140f6cfb0*);
bool FUN_140e35df0(AnimationState_140f6cfb0*);
void FUN_140ca2e30(AnimationManager_140f6cfb0*, unsigned action);

struct DoNotInterruptAnimationHandler {
    bool FUN_140f6cfb0(const AnimationEventSource_140f6cfb0& source);
};

bool DoNotInterruptAnimationHandler::FUN_140f6cfb0(const AnimationEventSource_140f6cfb0& source)
{
    if (source.state) {
        FUN_140e35da0(source.state);
        if (!FUN_140e35dd0(source.state) && FUN_140e35df0(source.state)) {
            FUN_140ca2e30(DAT_1458ceb30, 0x71);
        }
    }
    return true;
}
}   // namespace f4m_140f6cfb0
