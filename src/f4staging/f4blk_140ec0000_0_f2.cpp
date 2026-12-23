// src/f4staging/f4blk_140ec0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <math.h>
#include <type_traits>

// @f4 0x140ec07c0
namespace f4m_140ec07c0 {
extern "C" long _InterlockedDecrement(volatile long*);

class Actor;
class ActorValueInfo;
class BGSSoundDescriptorForm;
class PlayerCharacter;
class TESObjectCELL;

// src: reasoned names for the currently opaque parts of the object layouts
template <size_t Size, size_t Alignment = 8>
struct OpaqueLayout {
    typename std::aligned_storage<Size, Alignment>::type storage;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : pointer(nullptr) {}
    void Release()
    {
        if (pointer) {
            BSHandleRefObject* handle = &pointer->handleRefObject;
            if ((_InterlockedDecrement(&handle->refCount) & 0x3ff) == 0)
                handle->DeleteThis();
        }
    }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

// src: PC_PDB_2019
class BGSEquipIndex {
    uint32_t index;
};

extern const BGSEquipIndex DAT_1436e000c;

// src: PDB 1.10.155
struct ActorVTable {
    OpaqueLayout<0x470> precedingSlots;
    bool (*Is3rdPersonVisible)(const Actor*);
};

class Actor {
public:
    bool GetControllingActor(NiPointer<Actor>& actor);
    bool GetWantSprinting() const;
    bool CanRun() const;
    bool UseScreenSpaceMovement() const;
    const ActorValueInfo& GetActionCostActorValue() const;
    bool IsOverEncumbered() const;
    bool IsAttacking(BGSEquipIndex equipIndex) const;
    bool IsFalling();

protected:
    const ActorVTable* actorVTable;
    OpaqueLayout<0x18> formData;
public:
    BSHandleRefObject handleRefObject;
protected:
    OpaqueLayout<0x28> referenceEventSources;
    ActorValueOwner actorValueOwner;
    OpaqueLayout<0x70> referenceDataBeforeLocation;
    NiPoint3 location;
    OpaqueLayout<0x58, 4> referenceAndActorState;
    unsigned int : 11;
    unsigned int nStance : 3;
    unsigned int : 18;
    OpaqueLayout<0x358> remainingActorData;
};

class PlayerCharacter : public Actor {
protected:
    void UpdateControllerSprint();

private:
    OpaqueLayout<0x970> playerData;
    unsigned char : 3;
    unsigned char bSprintToggled : 1;
    unsigned char : 4;
};

enum DEFAULT_OBJECT {
    kSprintStart = 0x36,
    kSprintStop = 0x37
};

namespace ActionInput {
enum ACTIONPRIORITY {
    kTry = 2
};
}

// src: PDB 1.10.155
class PlayerControls {
public:
    bool DoAction(DEFAULT_OBJECT action, ActionInput::ACTIONPRIORITY priority);

    OpaqueLayout<0x44, 4> controlsBeforeMoveInput;
    float moveX;
    float moveY;
};

class TES {
public:
    OpaqueLayout<0x58> worldData;
    TESObjectCELL* interiorCell;
};

// src: reasoned name for the visitor that captures the player
struct SprintCellVisitor {
    PlayerCharacter* player;
};

extern PlayerControls* DAT_1459da218;
extern TES* DAT_145aa4288;
extern const float DAT_143795a0c;
extern SettingT<INISettingCollection> fSprintStopSpeedPercentageThreshold_G;
extern SettingT<INISettingCollection> fSprintStopDirectionThresholdDegrees_G;
extern float DAT_143795d38;

namespace PowerArmor {
bool QActorInPowerArmor(const Actor& actor);
void PlaySoundAtPlayer(BGSSoundDescriptorForm& sound);
}

BGSSoundDescriptorForm* FUN_1401e2b70();
BGSSoundDescriptorForm* FUN_1401e2b50();
void FUN_140ed0a20(TES* tes, const SprintCellVisitor& visitor, const NiPoint3& center, float radius);

// src: PC_PDB_2019 0x140ec07c0
void PlayerCharacter::UpdateControllerSprint()
{
    NiPointer<Actor> spactor;
    if (GetControllingActor(spactor)) {
        const bool wasSprinting = spactor->GetWantSprinting();
        PlayerControls* controls = DAT_1459da218;
        const bool canSprint =
            CanRun() && static_cast<float>(sqrt(controls->moveX * controls->moveX + controls->moveY * controls->moveY)) >
                            fSprintStopSpeedPercentageThreshold_G.uValue.f;

        const float pi = 3.1415927f;
        const float twoPi = 6.2831855f;
        float direction;
        if (actorVTable->Is3rdPersonVisible(this) && UseScreenSpaceMovement()) {
            direction = 0.0f;
        } else {
            direction = atan2f(controls->moveX, controls->moveY);
            if (direction > pi)
                direction = fmodf(direction - -pi, twoPi) - pi;
            else if (!(direction >= -pi))
                direction = fmodf(direction - -pi, twoPi) + pi;
        }

        const ActorValueInfo& actionCost = GetActionCostActorValue();
        const bool hasActionPoints = actorValueOwner.GetActorValue(actionCost) > 0.0f;
        bSprintToggled = bSprintToggled && canSprint && !spactor->IsOverEncumbered() &&
                         !(static_cast<float>(fabs(direction)) >=
                           fSprintStopDirectionThresholdDegrees_G.uValue.f * DAT_143795a0c) &&
                         nStance != 1 && !spactor->IsAttacking(DAT_1436e000c) && hasActionPoints;

        if (bSprintToggled && !DAT_145aa4288->interiorCell && DAT_143795d38 > 0.0f) {
            SprintCellVisitor visitor = {this};
            FUN_140ed0a20(DAT_145aa4288, visitor, location, DAT_143795d38);
        }

        const bool sprinting = bSprintToggled && !spactor->IsFalling();
        if (wasSprinting != sprinting) {
            if (sprinting) {
                if (PowerArmor::QActorInPowerArmor(*this) && FUN_1401e2b70())
                    PowerArmor::PlaySoundAtPlayer(*FUN_1401e2b70());
                DAT_1459da218->DoAction(kSprintStart, ActionInput::kTry);
            } else {
                if (PowerArmor::QActorInPowerArmor(*this) && FUN_1401e2b50())
                    PowerArmor::PlaySoundAtPlayer(*FUN_1401e2b50());
                DAT_1459da218->DoAction(kSprintStop, ActionInput::kTry);
            }
        }
    }
    spactor.Release();
}
}   // namespace f4m_140ec07c0
