// src/f4staging/f4blk_140f40000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x140f46280
namespace f4m_140f46280 {
// src: PC_PDB_2019 0x140f46280

// The reference-counted string the event carries.
class BSFixedString {
public:
    BSFixedString(const char* str);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
};

// Raised when a tutorial message is shown.
class TutorialEvent {
public:
    TutorialEvent(const BSFixedString& aText) : text(aText), target(0) {}

    BSFixedString text;      // +0x00
    uintptr_t target;        // +0x08
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& event);
};

enum GUN_STATE : int {
    GUN_STATE_IRONSIGHTS = 6
};

enum DEFAULT_OBJECT : int {
    DEFAULT_OBJECT_ATTACK = 0x21
};

namespace ActionInput {
enum ACTIONPRIORITY : int {
    PRIORITY_NORMAL = 2
};
}

class Actor {
public:
    bool ChangeGunState(GUN_STATE state);

    uint8_t unknown000[0x134];
    uint32_t flags;          // +0x134, bit 4: in iron sights
};

class PlayerCharacter : public Actor {
public:
    bool CanEnterIronSights();
};

class PlayerControls {
public:
    bool DoAction(DEFAULT_OBJECT object, ActionInput::ACTIONPRIORITY priority);
};

// What the game loads so the interface can raise tutorial events.
class UI {
public:
    uint8_t unknown000[0x120];
    BSTEventSource<TutorialEvent> tutorialEvents;   // +0x120
};

// The pending power-attack delays of a weapon.
struct PowerAttackDelayState {
    uint8_t unknown000[0x38];
    int32_t initialized;                                            // +0x38
    const SettingT<INISettingCollection>* initialDelay;             // +0x40
    const SettingT<INISettingCollection>* subsequentDelay;          // +0x48
};

extern UI* DAT_1458d0898;
extern PlayerControls* DAT_1459da218;
extern PlayerCharacter* DAT_145aa4388;

extern SettingT<INISettingCollection> fInitialPowerAttackDelay_G;
extern SettingT<INISettingCollection> fSubsequentPowerAttackDelay_G;

// The handler that toggles iron sights and arms the power-attack delays.
struct PlayerControlsActionHandler {
    bool* pCondition;                        // +0x00
    PowerAttackDelayState* pDelayState;      // +0x08

    void operator()();
};

void PlayerControlsActionHandler::operator()()
{
    if (*pCondition) {
        if (DAT_145aa4388->CanEnterIronSights()) {
            if (DAT_145aa4388->ChangeGunState(GUN_STATE_IRONSIGHTS)) {
                DAT_1458d0898->tutorialEvents.Notify(TutorialEvent(BSFixedString("IronSightsEntered")));
            }
        }
    } else {
        DAT_1459da218->DoAction(DEFAULT_OBJECT_ATTACK, ActionInput::PRIORITY_NORMAL);
        const bool inIronSights = (DAT_145aa4388->flags >> 4) & 1;
        if (!inIronSights) {
            if (!pDelayState->initialized) {
                pDelayState->initialDelay = &fInitialPowerAttackDelay_G;
                pDelayState->subsequentDelay = &fSubsequentPowerAttackDelay_G;
                pDelayState->initialized = 1;
            }
        }
    }
}
}   // namespace f4m_140f46280

// @f4 0x140f46390
namespace f4m_140f46390 {
// src: PDB 1.10.155
struct TESObjectWEAP;

class TBO_InstanceData
{
public:
	virtual void FUN_dtr_TBO_InstanceData(int a_delete);  // vtable slot 0

	volatile long refCount;  // 08
};

// src: PDB 1.10.155
struct BGSObjectInstance
{
	BGSObjectInstance() {}
	BGSObjectInstance(TESObjectWEAP* a_object, TBO_InstanceData* a_instance);
	BGSObjectInstance(const BGSObjectInstance& a_other);
	~BGSObjectInstance();
	BGSObjectInstance& operator=(const BGSObjectInstance& a_other);

	TESObjectWEAP* pObject;            // 00
	TBO_InstanceData* spInstanceData;  // 08
};

void FUN_1402f7b50(BGSObjectInstance* a_this, TESObjectWEAP* a_object, TBO_InstanceData* a_instance);
void FUN_1402f7bf0(BGSObjectInstance* a_this, const BGSObjectInstance* a_other);
BGSObjectInstance* FUN_1402f7c20(BGSObjectInstance* a_this, const BGSObjectInstance* a_other);

inline BGSObjectInstance::BGSObjectInstance(TESObjectWEAP* a_object, TBO_InstanceData* a_instance)
{
	FUN_1402f7b50(this, a_object, a_instance);
}

inline BGSObjectInstance::BGSObjectInstance(const BGSObjectInstance& a_other)
{
	FUN_1402f7bf0(this, &a_other);
}

inline BGSObjectInstance::~BGSObjectInstance()
{
	TBO_InstanceData* data = spInstanceData;
	if (data != nullptr && _InterlockedDecrement(&data->refCount) == 0)
		data->FUN_dtr_TBO_InstanceData(1);
}

inline BGSObjectInstance& BGSObjectInstance::operator=(const BGSObjectInstance& a_other)
{
	FUN_1402f7c20(this, &a_other);
	return *this;
}

// src: PDB 1.10.155
struct EquippedWeapon
{
	BGSObjectInstance item;  // 00
	void* equipSlot;         // 10
	void* data;              // 20
};

// src: PDB 1.10.155 (TESObjectWEAP::InstanceData::eType)
struct TESObjectWEAP
{
	unsigned char unk000[0x2CF];
	unsigned char eType;
};

// src: PC_PDB_2019 0x140f46390
struct ThrowWeaponCapture
{
	BGSObjectInstance* thrownWeapon;  // 00
};

// src: PC_PDB_2019 0x140f46390
unsigned int FUN_140f46390(ThrowWeaponCapture* a_self, const EquippedWeapon& arEquippedWeapon)
{
	unsigned int result = 0;
	unsigned char type = arEquippedWeapon.item.pObject->eType;
	*a_self->thrownWeapon = (unsigned char)(type - 10) <= 1
		? BGSObjectInstance(arEquippedWeapon.item)
		: BGSObjectInstance(nullptr, nullptr);
	result = a_self->thrownWeapon->pObject == nullptr;
	return result;
}
}   // namespace f4m_140f46390
