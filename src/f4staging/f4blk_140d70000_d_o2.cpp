// src/f4staging/f4blk_140d70000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d7d510
namespace f4m_140d7d510 {
uint32_t FUN_140e448b0(char*);
void FUN_140e48540(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d7d510(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    uint32_t result2 = FUN_140e448b0(value1);
    if (result2 == 0xFFFFFFFF) {
        char* value3 = *reinterpret_cast<char**>((arg0 + 0x300));
        FUN_140e48540(value3);
    }
}
}   // namespace f4m_140d7d510

// @f4 0x140d7d550
namespace f4m_140d7d550 {
extern uint32_t DAT_145aa4258;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d7d550(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_145aa4258;
    if (value1 != 0) {
        *reinterpret_cast<uint32_t*>((arg1 + 0x300)) |= 0x100000;
        return;
    }
    *reinterpret_cast<uint32_t*>((arg1 + 0x300)) &= 0xFFEFFFFF;
}
}   // namespace f4m_140d7d550

// @f4 0x140d7d780
namespace f4m_140d7d780 {
extern bool DAT_143792a90;

class Actor
{
public:
    virtual ~Actor();
    virtual void Unk_001();
    virtual void Unk_002();
    virtual void Unk_003();
    virtual void Unk_004();
    virtual void Unk_005();
    virtual void Unk_006();
    virtual void Unk_007();
    virtual void Unk_008();
    virtual void Unk_009();
    virtual void Unk_00A();
    virtual void Unk_00B();
    virtual void Unk_00C();
    virtual void Unk_00D();
    virtual void Unk_00E();
    virtual void Unk_00F();
    virtual void Unk_010();
    virtual void Unk_011();
    virtual void Unk_012();
    virtual void Unk_013();
    virtual void Unk_014();
    virtual void Unk_015();
    virtual void Unk_016();
    virtual void Unk_017();
    virtual void Unk_018();
    virtual void Unk_019();
    virtual void Unk_01A();
    virtual void Unk_01B();
    virtual void Unk_01C();
    virtual void Unk_01D();
    virtual void Unk_01E();
    virtual void Unk_01F();
    virtual void Unk_020();
    virtual void Unk_021();
    virtual void Unk_022();
    virtual void Unk_023();
    virtual void Unk_024();
    virtual void Unk_025();
    virtual void Unk_026();
    virtual void Unk_027();
    virtual void Unk_028();
    virtual void Unk_029();
    virtual void Unk_02A();
    virtual void Unk_02B();
    virtual void Unk_02C();
    virtual void Unk_02D();
    virtual void Unk_02E();
    virtual void Unk_02F();
    virtual void Unk_030();
    virtual void Unk_031();
    virtual void Unk_032();
    virtual void Unk_033();
    virtual void Unk_034();
    virtual void Unk_035();
    virtual void Unk_036();
    virtual void Unk_037();
    virtual void Unk_038();
    virtual void Unk_039();
    virtual void Unk_03A();
    virtual void Unk_03B();
    virtual void Unk_03C();
    virtual void Unk_03D();
    virtual void Unk_03E();
    virtual void Unk_03F();
    virtual void Unk_040();
    virtual void Unk_041();
    virtual void Unk_042();
    virtual void Unk_043();
    virtual void Unk_044();
    virtual void Unk_045();
    virtual void Unk_046();
    virtual void Unk_047();
    virtual void Unk_048();
    virtual void Unk_049();
    virtual void Unk_04A();
    virtual void Unk_04B();
    virtual void Unk_04C();
    virtual void Unk_04D();
    virtual void Unk_04E();
    virtual void Unk_04F();
    virtual void Unk_050();
    virtual void Unk_051();
    virtual void Unk_052();
    virtual void Unk_053();
    virtual void Unk_054();
    virtual void Unk_055();
    virtual void Unk_056();
    virtual void Unk_057();
    virtual void Unk_058();
    virtual void Unk_059();
    virtual void Unk_05A();
    virtual void Unk_05B();
    virtual void Unk_05C();
    virtual void Unk_05D();
    virtual void Unk_05E();
    virtual void Unk_05F();
    virtual void Unk_060();
    virtual void Unk_061();
    virtual void Unk_062();
    virtual void Unk_063();
    virtual void Unk_064();
    virtual void Unk_065();
    virtual void Unk_066();
    virtual void Unk_067();
    virtual void Unk_068();
    virtual void Unk_069();
    virtual void Unk_06A();
    virtual void Unk_06B();
    virtual void Unk_06C();
    virtual void Unk_06D();
    virtual void Unk_06E();
    virtual void Unk_06F();
    virtual void Unk_070();
    virtual void Unk_071();
    virtual void Unk_072();
    virtual void Unk_073();
    virtual void Unk_074();
    virtual void Unk_075();
    virtual void Unk_076();
    virtual void Unk_077();
    virtual void Unk_078();
    virtual void Unk_079();
    virtual void Unk_07A();
    virtual void Unk_07B();
    virtual void Unk_07C();
    virtual void Unk_07D();
    virtual void Unk_07E();
    virtual void Unk_07F();
    virtual void Unk_080();
    virtual void Unk_081();
    virtual void Unk_082();
    virtual void Unk_083();
    virtual void Unk_084();
    virtual void Unk_085();
    virtual void Unk_086();
    virtual void Unk_087();
    virtual void Unk_088();
    virtual void Unk_089();
    virtual void Unk_08A();
    virtual void Unk_08B();
    virtual void Unk_08C();
    virtual void Unk_08D();
    virtual void Unk_08E();
    virtual void Unk_08F();
    virtual void Unk_090();
    virtual void Unk_091();
    virtual void Unk_092();
    virtual void Unk_093();
    virtual void Unk_094();
    virtual void Unk_095();
    virtual void Unk_096();
    virtual void Unk_097();
    virtual void Unk_098();
    virtual void Unk_099();
    virtual void Unk_09A();
    virtual void Unk_09B();
    virtual void Unk_09C();
    virtual void Unk_09D();
    virtual void Unk_09E();
    virtual void Unk_09F();
    virtual void Unk_0A0();
    virtual void Unk_0A1();
    virtual void Unk_0A2();
    virtual void Unk_0A3();
    virtual void Unk_0A4();
    virtual void Unk_0A5();
    virtual void Unk_0A6();
    virtual void Unk_0A7();
    virtual void Unk_0A8();
    virtual void Unk_0A9();
    virtual void Unk_0AA();
    virtual void Unk_0AB();
    virtual void Unk_0AC();
    virtual void Unk_0AD();
    virtual void Unk_0AE();
    virtual void Unk_0AF();
    virtual void Unk_0B0();
    virtual void Unk_0B1();
    virtual void Unk_0B2();
    virtual void Unk_0B3();
    virtual void Unk_0B4();
    virtual void Unk_0B5();
    virtual void Unk_0B6();
    virtual void Unk_0B7();
    virtual void Unk_0B8();
    virtual void Unk_0B9();
    virtual void Unk_0BA();
    virtual void Unk_0BB();
    virtual void Unk_0BC();
    virtual void Unk_0BD();
    virtual void Unk_0BE();
    virtual void Unk_0BF();
    virtual void Unk_0C0();
    virtual void Unk_0C1();
    virtual void Unk_0C2();
    virtual void Unk_0C3();
    virtual void Unk_0C4();
    virtual void Unk_0C5();
    virtual void Unk_0C6();
    virtual void Unk_0C7();
    virtual void Unk_0C8();
    virtual void Unk_0C9();
    virtual void Unk_0CA();
    virtual void Unk_0CB();
    virtual void Unk_0CC();
    virtual void Unk_0CD();
    virtual void Unk_0CE();
    virtual void Unk_0CF();
    virtual void Unk_0D0();
    virtual void Unk_0D1();
    virtual void Unk_0D2();
    virtual void Unk_0D3();
    virtual void Unk_0D4();
    virtual void Unk_0D5();
    virtual void Unk_0D6();
    virtual void Unk_0D7();
    virtual void Unk_0D8();
    virtual void Unk_0D9();
    virtual void Unk_0DA();
    virtual void Unk_0DB();
    virtual void Unk_0DC();
    virtual void Unk_0DD();
    virtual void Unk_0DE();
    virtual void Unk_0DF();
    virtual void Unk_0E0();
    virtual void Unk_0E1();
    virtual void Unk_0E2();
    virtual void Unk_0E3();
    virtual void Unk_0E4();
    virtual void Unk_0E5();
    virtual void Unk_0E6();
    virtual void Unk_0E7();
    virtual void Unk_0E8();
    virtual void Unk_0E9();
    virtual void Unk_0EA();
    virtual void Unk_0EB();
    virtual void Unk_0EC();
    virtual void Unk_0ED();
    virtual void Unk_0EE();
    virtual void Unk_0EF();
    virtual void Unk_0F0();
    virtual void Unk_0F1();
    virtual void Unk_0F2();
    virtual void Unk_0F3();
    virtual void Unk_0F4();
    virtual void Unk_0F5();
    virtual void Unk_0F6();
    virtual void Unk_0F7();
    virtual void Unk_0F8();
    virtual void Unk_0F9();
    virtual void Unk_0FA();
    virtual void Unk_0FB();
    virtual void Unk_0FC();
    virtual void Unk_0FD();
    virtual void Unk_0FE();
    virtual void Unk_0FF();
    virtual void Unk_100();
    virtual void Unk_101();
    virtual void Unk_102();
    virtual void Unk_103();
    virtual void Unk_104();
    virtual void Unk_105();
    virtual void Unk_106();
    virtual void Unk_107();
    virtual void Unk_108();
    virtual void Unk_109();
    virtual void Unk_10A();
    virtual void Unk_10B();
    virtual void Unk_10C();
    virtual void Unk_10D();
    virtual void Unk_10E();
    virtual void Unk_10F();
    virtual void Unk_110();
    virtual void Unk_111();
    virtual void Unk_112();
    virtual void Unk_113();
    virtual void Unk_114();
    virtual bool IsStateA();
    virtual void Unk_116();
    virtual void Unk_117();
    virtual void Unk_118();
    virtual void Unk_119();
    virtual void Unk_11A();
    virtual void Unk_11B();
    virtual void Unk_11C();
    virtual void Unk_11D();
    virtual void Unk_11E();
    virtual void Unk_11F();
    virtual void Unk_120();
    virtual void Unk_121();
    virtual void Unk_122();
    virtual bool IsStateB();

    bool FUN_140d7d7d0();
    bool FUN_140d7d780();
};

bool Actor::FUN_140d7d780()
{
    return FUN_140d7d7d0() && !IsStateA() && !IsStateB() && DAT_143792a90;
}
}   // namespace f4m_140d7d780

// @f4 0x140d7d7d0
namespace f4m_140d7d7d0 {
extern "C" bool FUN_14081cdb0(void* self);
extern "C" void FUN_140e47b30(void* self, void* a, void* b);
extern "C" void* DAT_145a73360;

struct Cls_140d7d7d0 {
    uint8_t unk00[0x48];
    uint8_t unk48[0xc2];
    uint8_t unk10a;
    uint8_t unk10b[0x1f5];
    void* unk300;
};

extern "C" bool FUN_140d7d7d0(Cls_140d7d7d0* self)
{
    bool b1 = FUN_14081cdb0(&self->unk48);
    uint8_t flag40;
    if (!b1 && self->unk10a == 2) {
        flag40 = 0;
    } else {
        flag40 = 1;
    }
    void* g = DAT_145a73360;
    if (g != nullptr) {
        uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(g) + 0x360);
        bool bit = (v >> 1) & 1;
        if (bit != 0) {
            void* p = self->unk300;
            if (p != nullptr) {
                uint8_t local50 = 0;
                FUN_140e47b30(p, &local50, &flag40);
            }
        }
    }
    uint8_t local48 = 0;
    if (b1) {
        void** vtbl = *reinterpret_cast<void***>(self->unk48);
        reinterpret_cast<void(*)(void*, int, uint8_t*)>(vtbl[0x11])(self->unk48, 5, &flag40);
        void** vtbl2 = *reinterpret_cast<void***>(self->unk48);
        reinterpret_cast<void(*)(void*, int, uint8_t*)>(vtbl2[0x11])(self->unk48, 7, &local48);
    }
    if (flag40 != 0 || local48 != 0) {
        return true;
    }
    return false;
}
}   // namespace f4m_140d7d7d0

// @f4 0x140d7d8a0
namespace f4m_140d7d8a0 {
class BSFixedString;
struct IMovementInterface {
    virtual ~IMovementInterface();
};

class IMovementMotionDrivenControl : public IMovementInterface {
public:
    bool IsMotionDriven() const
    {
        return (*reinterpret_cast<const Dispatch* const*>(this))->isMotionDriven(this);
    }

private:
    struct Dispatch {
        const void* precedingEntries[4];
        bool (*isMotionDriven)(const IMovementMotionDrivenControl*);
    };
};

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface*) = 0;
    virtual IMovementInterface* GetInterface(const BSFixedString&) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const = 0;
    virtual void UnregisterInterface(const BSFixedString&) = 0;
};

class MovementControllerNPC : public IMovementControllerRegisterInterface {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

class AIProcess {
public:
    void GetLastGraphMotionVariables(bool& allowRotation, bool& graphDriven) const;
};

// Interface key initialized from "IMovementMotionDrivenControl".
extern "C" BSFixedString DAT_1465946b8;

class Actor {
public:
    bool GetTransformFromGraph() const;

private:
    bool UsesGraphTransform() const { return ((uiFlags >> 8) & 1) != 0; }
    char beforeCurrentProcess[0x300];
    AIProcess* pCurrentProcess;
    char beforeMovementController[0x318 - 0x308];
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spMovementController;
    char beforeFlags[0x43c - 0x320];
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140d7d8a0
bool Actor::GetTransformFromGraph() const
{
    MovementControllerNPC* controller = spMovementController.get();
    const IMovementMotionDrivenControl* control = controller ?
        static_cast<IMovementMotionDrivenControl*>(controller->GetInterface(DAT_1465946b8)) : 0;
    bool graphDriven = false;
    bool allowRotation = false;
    if (pCurrentProcess)
        pCurrentProcess->GetLastGraphMotionVariables(allowRotation, graphDriven);
    return (graphDriven || (control && !control->IsMotionDriven())) && UsesGraphTransform();
}
}   // namespace f4m_140d7d8a0

// @f4 0x140d7d940
namespace f4m_140d7d940 {
// src: reasoned name (asks the object embedded at offset 0x48, through its virtual slot 17, for item 0x8 and
// returns the bool it writes back, false if it writes nothing).
bool FUN_140d7d940(void* object)
{
    void* member = static_cast<char*>(object) + 0x48;
    bool result = 0;
    typedef void (*Fn)(void*, uint32_t, bool*);
    (*reinterpret_cast<Fn**>(member))[17](member, 0x8, &result);
    return result;
}
}   // namespace f4m_140d7d940

// @f4 0x140d7dac0
namespace f4m_140d7dac0 {
// addr: 0x140d7dac0
// src: Fallout4 PC_PDB_2019 0x140d7dac0

extern float DAT_145b5b6d0;  // frame delta

class Actor_140d7dac0;

float FUN_140e451b0(const float* const* p);  // ReadOptionalFloatAt10Offset230

class AIProcess_140d7dac0
{
public:
	enum FADE_STATE_140d7dac0 { kFadeOut = 2 };
	void FUN_140e3c9c0(Actor_140d7dac0* apActor, bool abForce);  // Update3dModel
	FADE_STATE_140d7dac0 FUN_140e44ad0() const;  // GetFadeState
	void FUN_140e44b20(Actor_140d7dac0* apActor, bool abInstant);  // FadeIn
	void FUN_140e451d0(float afTime);  // SetElevatorFadeTimer
	bool FUN_140e44cd0(Actor_140d7dac0* apActor, float afDelta);  // FadeUpdate
	enum PROCESS_TYPE_140d7dac0 { PROCESS_HIGH_140d7dac0 = 0, PROCESS_NONE_140d7dac0 = 4 };
	uint8_t unk00[0xDF];
	unsigned char cProcessLevel;
	PROCESS_TYPE_140d7dac0 GetProcessLevel() const { return static_cast<PROCESS_TYPE_140d7dac0>(cProcessLevel); }
};

class TESObjectCELL_140d7dac0
{
public:
	uint8_t unk00[0x10];
	unsigned int cellFlags;
	bool IsInterior() const { return (cellFlags >> 4) & 1; }
};

class Actor_140d7dac0
{
public:
	virtual void FUN_140d7dac0(float afDelta);  // UpdateNonRenderSafe
	bool IsFlag21() const { return (uiFlags >> 21) & 1; }
	void FUN_140d7ca90();  // CheckForCellChange
	uint8_t unk08[8];
	unsigned int uiFlags;
	uint8_t unk14[0xA4];
	TESObjectCELL_140d7dac0* parentCell;
	uint8_t unkC0[0x20];
	void* pObjectReference;
	uint8_t unkE8[0x218];
	AIProcess_140d7dac0* currentProcess;
};

void Actor_140d7dac0::FUN_140d7dac0(float)
{
	if (IsFlag21())
		return;
	if (currentProcess) {
		currentProcess->FUN_140e3c9c0(this, false);
		if (parentCell && parentCell->IsInterior() && currentProcess->FUN_140e44ad0() == AIProcess_140d7dac0::kFadeOut) {
			const float fTimer = FUN_140e451b0(reinterpret_cast<const float* const*>(currentProcess));
			if (!(fTimer > 0.0f))
				currentProcess->FUN_140e44b20(this, false);
			else
				currentProcess->FUN_140e451d0(fTimer - DAT_145b5b6d0);
		}
		if ((currentProcess ? currentProcess->GetProcessLevel() : AIProcess_140d7dac0::PROCESS_NONE_140d7dac0) == AIProcess_140d7dac0::PROCESS_HIGH_140d7dac0)
			currentProcess->FUN_140e44cd0(this, 0.0f);
	}
	if (pObjectReference)
		FUN_140d7ca90();
}
}   // namespace f4m_140d7dac0

// @f4 0x140d7dd80
namespace f4m_140d7dd80 {
class BGSSaveLoadGame {
public:
    char precedingFlags[0x360];
    uint32_t flags;

    bool IsSaving() const { return ((flags >> 2) & 1) != 0; }
};
extern BGSSaveLoadGame* DAT_145a73360;

class Actor {
public:
    bool ShouldSaveAnimationData() const;
    typedef bool (*AnimationSaveQuery)(const Actor*);
    struct Dispatch {
        void* precedingSaveQueries[0x4e0 / sizeof(void*)];
        AnimationSaveQuery shouldSaveOutsideSaveGame;
        AnimationSaveQuery shouldSaveAnimationOnSaving;
    };
    const Dispatch* dispatch;
};

// src: PC_PDB_2019 0x140d7dd80
bool Actor::ShouldSaveAnimationData() const
{
    return DAT_145a73360 &&
        ((DAT_145a73360->IsSaving() && dispatch->shouldSaveAnimationOnSaving(this)) ||
         (!DAT_145a73360->IsSaving() && dispatch->shouldSaveOutsideSaveGame(this)));
}
}   // namespace f4m_140d7dd80

// @f4 0x140d7dfe0
namespace f4m_140d7dfe0 {
// Callees of Actor::ClearAnimationStates.
extern "C" void FUN_140e04f00(void* actor, int gunState, bool notify);
extern "C" void FUN_140e7a870(void* process);

// Stand-in for the ActorState subobject; the vtable slot used below is 0x108 / 8 = 33.
struct ActorStateStub
{
    virtual void v00() {}
    virtual void v01() {}
    virtual void v02() {}
    virtual void v03() {}
    virtual void v04() {}
    virtual void v05() {}
    virtual void v06() {}
    virtual void v07() {}
    virtual void v08() {}
    virtual void v09() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void SetWeaponMagicDrawn(bool drawn) {}

    unsigned int meleeAttackState; // +0x08
    unsigned int stanceBits;       // +0x0c
};

struct ActorStub
{
    char pad000[0x128];
    ActorStateStub actorState;          // +0x128
    char pad138[0x2d0 - 0x138];
    unsigned int flags;                 // +0x2d0
    char pad2d4[0x300 - 0x2d4];
    void* pCurrentProcess;              // +0x300
    char pad308[0x43c - 0x308];
    unsigned int uiFlags;               // +0x43c
};

// Actor::ClearAnimationStates  // src: PDB 1.10.155
void FUN_140d7dfe0(ActorStub* actor)
{
    ActorStateStub* state = &actor->actorState;
    state->meleeAttackState &= 0xf1ffffffu;
    FUN_140e04f00(actor, 0, true);
    state->SetWeaponMagicDrawn(false);
    actor->uiFlags &= ~0x4000u;
    actor->flags &= ~0x10u;

    unsigned int packed = state->stanceBits;
    unsigned int stance;
    if ((((packed >> 11) & 7) - 2) <= 3)
        stance = 0;
    else
        stance = (actor->actorState.stanceBits >> 11) & 7;
    state->stanceBits = (packed & 0xffdfc7ffu) | ((stance & 7) << 11);

    void* process = actor->pCurrentProcess;
    if (process != nullptr)
        FUN_140e7a870(process);
}
}   // namespace f4m_140d7dfe0
