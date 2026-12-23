// src/f4staging/f4blk_140d90000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140d91080
namespace f4m_140d91080 {
class TESAIForm {
public:
    bool HasAnAggroRadius() const;
    unsigned GetAggroRadius(unsigned aggression) const;
};

class TESNPC {
public:
    unsigned char unmodeledActorBase[0xf8];
    TESAIForm aiForm;
};

class TESPackage;

bool HasOptionalByteAt8Offset4B1(const unsigned char* const*);
bool HasOptionalByteAt10Offset575(const unsigned char* const*);

class ActorPackage {
public:
    BSSpinLock packageLock;
    TESPackage* package;
    unsigned char unmodeledPackageState[0x18];
    unsigned short modifiedInterruptFlag;
    bool AllowsAggro() const { return (modifiedInterruptFlag >> 6) & 1; }
};

class AIProcess {
public:
    ActorPackage* GetActorPackageThatIsRunning();

    ActorPackage* GetCurrentActorPackage() {
        return currentPackage.package ? &currentPackage : nullptr;
    }

    bool HasPlayerHostilityOverride() const { return HasOptionalByteAt8Offset4B1(processData); }
    bool HasAggroRadiusOverride() const { return HasOptionalByteAt10Offset575(processData); }

    const unsigned char* processData[3];
    ActorPackage currentPackage;
};

class ActorValueInfo;

class ActorValue {
public:
    ActorValueInfo* unmodeledValues[2];
    ActorValueInfo* aggression;
};

template <class T>
struct BSTSingletonImplicit {
    static T& QInstance();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
};

enum FIGHT_REACTION : int {
    kLastHostileReaction = 1
};

class ActorReferenceState {
public:
    virtual ~ActorReferenceState();
    unsigned char unmodeledReferenceState[0x50];
};

class Actor : public ActorReferenceState, public ActorValueOwner {
public:
    bool GetHostileToActor(Actor* other);
    bool IsInCombatWithActor(Actor* other) const;
    bool GetShouldAttackActor(Actor* other, char aggression);
    FIGHT_REACTION GetFactionFightReaction(Actor* other);

private:
    enum Flag : unsigned char { kCommanded = 1 };

    unsigned char unmodeledFormState[0x80];
    TESNPC* actorBase;
    unsigned char unmodeledActorState[0x218];
    AIProcess* currentProcess;
    unsigned char unmodeledProcessFlags[0x136];
    unsigned char actorFlags;
};

extern Actor* DAT_1459d6fd0;

// src: PC_PDB_2019 0x140d91080
bool Actor::GetHostileToActor(Actor* other) {
    bool hostile = false;
    if (IsInCombatWithActor(other) || GetShouldAttackActor(other, -1)) {
        hostile = true;
    } else if (other == DAT_1459d6fd0 && currentProcess &&
               currentProcess->HasPlayerHostilityOverride()) {
        hostile = true;
    } else if (actorBase->aiForm.HasAnAggroRadius()) {
        const ActorValueInfo& aggression = *BSTSingletonImplicit<ActorValue>::QInstance().aggression;
        if (static_cast<int>(GetActorValue(aggression)) != -1 &&
            (actorBase->aiForm.GetAggroRadius(1) || actorBase->aiForm.GetAggroRadius(2)) &&
            static_cast<unsigned>(GetFactionFightReaction(other)) <= kLastHostileReaction &&
            (!currentProcess || !currentProcess->HasAggroRadiusOverride())) {
            ActorPackage* package = nullptr;
            if (currentProcess) {
                package = currentProcess->GetCurrentActorPackage();
                if (actorFlags & kCommanded) {
                    package = currentProcess->GetActorPackageThatIsRunning();
                }
            }
            if (!package || package->AllowsAggro()) {
                hostile = true;
            }
        }
    }
    return hostile;
}
}   // namespace f4m_140d91080

// @f4 0x140d911d0
namespace f4m_140d911d0 {
char* FUN_140f92990();
void FUN_1400cb5b0(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140d911d0(char* arg0, char* arg1, char* arg2)
{
    char* result1 = FUN_140f92990();
    if (result1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>(result1);
        if (value2 != 0) {
            FUN_1400cb5b0(arg2, result1);
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_140d911d0

// @f4 0x140d91210
namespace f4m_140d91210 {
struct Actor;
struct TrespassPackage;
struct BGSScene;
struct AIProcess;
struct TESPackage;
struct ActorState;

inline bool bit3(unsigned int aFlags) { return ((aFlags >> 3) & 1) != 0; }
inline bool bit4(unsigned int aFlags) { return ((aFlags >> 4) & 1) != 0; }
inline bool bit12(unsigned int aFlags) { return ((aFlags >> 12) & 1) != 0; }

// Slots of the Actor virtual table used here. // src: PDB 1.10.155
struct ActorVTbl
{
	char pad0[0x2e0];
	BGSScene* (*GetCurrentScene)(Actor*);                                   // 0x2e0
	char pad1[0x600 - 0x2e0 - 8];
	bool (*IsDead)(Actor*, bool);                                           // 0x600
	char pad2[0x7d0 - 0x600 - 8];
	bool (*PutCreatedPackage)(Actor*, TrespassPackage*, bool, bool, bool);  // 0x7d0
	char pad3[0x7f0 - 0x7d0 - 8];
	bool (*IsInCombat)(Actor*);                                             // 0x7f0
};

struct ActorStateVTbl
{
	char pad0[0x120];
	int (*DoGetSitSleepState)(ActorState*); // 0x120
};

struct ActorState
{
	void* vtable;
};

struct AIProcess
{
	char pad0[0x20];
	TESPackage* pPackage; // 0x20
};

struct TESPackage
{
	char pad0[0x24];
	unsigned char cPackType; // 0x24
};

struct BGSScene
{
	char pad0[0x28];
	unsigned int Flags; // 0x28
	char pad1[0xb8 - 0x28 - 4];
	unsigned int uiFlags; // 0xb8
};

struct Actor
{
	bool InitiateTresPassPackage(TrespassPackage* apPack); // src: PC_PDB_2019 0x140d91210

	void* vtable; // 0x000
	char pad0[0xb8 - 8];
	void* pParentCell; // 0x0b8
	char pad1[0xe0 - 0xb8 - 8];
	void* pObjectReference; // 0x0e0
	char pad2[0x128 - 0xe0 - 8];
	ActorState actorState; // 0x128
	char pad3[0x2d0 - 0x128 - sizeof(ActorState)];
	unsigned int m_uFlags; // 0x2d0
	char pad4[0x300 - 0x2d0 - 4];
	AIProcess* pCurrentProcess; // 0x300
	char pad5[0x43c - 0x300 - 8];
	unsigned int uiFlags; // 0x43c
};

struct TESForm
{
	char pad0[0x1a];
	unsigned char cFormType; // 0x1a
};

struct TrespassPackage
{
	char pad0[0xd0];
	TESForm* pOwner; // 0x0d0
	char pad1[0xe0 - 0xd0 - 8];
	int iNumberActors; // 0x0e0
};

extern bool FUN_140d97220(Actor*);
extern bool FUN_1403af7b0(void* aCell, Actor* aRefr);
extern bool FUN_140da42e0(Actor* aActor, TESForm* aFaction);
extern void FUN_140e72c50(AIProcess* aProcess, Actor& aActor);
extern void FUN_140e454a0(AIProcess* aProcess, Actor* aActor, bool aValue);
extern TESPackage* FUN_140e2a710(AIProcess* aProcess);
extern void FUN_140d892e0(Actor* aActor, bool aValue);
extern void FUN_140e29120(AIProcess* aProcess);
extern void FUN_140e2bb90(AIProcess* aProcess, Actor* aActor);
extern void FUN_140e2a770(AIProcess* aProcess, int aIndex);
extern bool FUN_14071c7d0(TESPackage* aPackage);

bool Actor::InitiateTresPassPackage(TrespassPackage* apPack) // src: PC_PDB_2019 0x140d91210
{
	Actor* aActor = this;
	if (((ActorVTbl*)aActor->vtable)->IsInCombat(aActor)
		|| ((ActorVTbl*)aActor->vtable)->IsDead(aActor, false)
		|| (aActor->pCurrentProcess != nullptr
			&& aActor->pCurrentProcess->pPackage != nullptr
			&& aActor->pCurrentProcess->pPackage->cPackType == 21)
		|| FUN_140d97220(aActor)
		|| bit12(aActor->uiFlags)
		|| (apPack != nullptr && apPack->iNumberActors > 1))
		return false;

	if (bit3(aActor->m_uFlags))
	{
		BGSScene* scene = ((ActorVTbl*)aActor->vtable)->GetCurrentScene(aActor);
		if (scene == nullptr || !bit4(scene->uiFlags))
			return false;
		scene->Flags |= 0x100000u;
	}

	ActorState* state = &aActor->actorState;
	int sitSleepState = ((ActorStateVTbl*)state->vtable)->DoGetSitSleepState(state);
	if ((unsigned int)sitSleepState > 7)
		return false;
	if ((sitSleepState != 0 && sitSleepState != 3 && sitSleepState != 7) || apPack == nullptr)
		return false;

	TESForm* owner = apPack->pOwner;
	bool result = false;
	if (owner->cFormType == 45 && owner == aActor->pObjectReference)
		result = true;
	else if (FUN_1403af7b0(aActor->pParentCell, aActor))
		result = true;
	else
		result = FUN_140da42e0(aActor, owner);
	if (!result)
		return result;

	FUN_140e72c50(aActor->pCurrentProcess, *aActor);
	FUN_140e454a0(aActor->pCurrentProcess, aActor, true);

	AIProcess* process = aActor->pCurrentProcess;
	if (process != nullptr && FUN_140e2a710(process) != nullptr)
	{
		TESPackage* running = nullptr;
		AIProcess* cur = aActor->pCurrentProcess;
		if (cur != nullptr)
			running = FUN_140e2a710(cur);
		if (FUN_14071c7d0(running))
			FUN_140d892e0(aActor, false);
	}

	FUN_140e29120(aActor->pCurrentProcess);
	FUN_140e2bb90(aActor->pCurrentProcess, aActor);
	((ActorVTbl*)aActor->vtable)->PutCreatedPackage(aActor, apPack, false, false, false);
	++apPack->iNumberActors;
	FUN_140e2a770(aActor->pCurrentProcess, 0);
	return true;
}
}   // namespace f4m_140d91210
