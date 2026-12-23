// src/f4staging/f4blk_140660000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1406617f0
namespace f4m_1406617f0 {
struct TBO_InstanceData {
    virtual ~TBO_InstanceData();

    int32_t refCount;
    uint8_t pad0C[0xEC];
    float chargeTime;
    uint8_t padFC[0x14];
    uint32_t flags;
};

struct TESObjectWEAP {
    uint8_t pad00[0x290];
    float chargeTime;
    uint8_t pad294[0x14];
    uint32_t flags;
    uint8_t pad2AC[0x23];
    uint8_t weaponType;
};

struct BGSObjectInstance {
    TESObjectWEAP* object;
    TBO_InstanceData* instanceData;

    ~BGSObjectInstance() {
        TBO_InstanceData* ptr = instanceData;
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->refCount)) == 0) {
            delete ptr;
        }
    }

    float GetChargeTime() const {
        return instanceData ? instanceData->chargeTime : object->chargeTime;
    }

    bool HasChargingAttack() const {
        return (instanceData ? static_cast<uint8_t>((instanceData->flags >> 11) & 1)
                             : static_cast<uint8_t>((object->flags >> 11) & 1)) != 0;
    }
};

struct WeaponChargeState {
    uint8_t pad00[0x94];
    float chargeElapsedMs;
};

struct EquippedWeaponData {
    uint8_t pad00[0x20];
    WeaponChargeState* chargeState;
};

struct EquippedItem {
    uint8_t pad00[0x18];
    uint32_t equipIndex;
    uint8_t pad1C[0x04];
    EquippedWeaponData* data;
};

struct Actor;

struct CombatModeState {
    uint8_t pad00[0x40];
    int32_t mode;
};

extern CombatModeState* DAT_1458e2a30;
extern Actor* DAT_1459d6fd0;
extern uint32_t DAT_1458e2998;
extern void* DAT_145aa4388;
extern void* DAT_1459da218;

extern BGSObjectInstance FUN_1402f7bf0(const EquippedItem* equippedItem);
extern int32_t FUN_140d8ea40(void* manager, uint32_t actionId);
extern float FUN_140f43c40(void* controls);
extern float FUN_140f43c10(void* controls);
extern float FUN_14065fa90(void* manager, const BGSObjectInstance* instance, uint32_t equipIndex);
extern float FUN_140660720(float heldTime, float maxTime);

// Computes the normalized weapon charge progress in [0.0, 1.0].  // src: reasoned name
float GetEquippedWeaponChargeProgress(const EquippedItem* equippedItem, const Actor* actor,
                                      bool useAltTimer) {
    float chargeProgress = 1.0f;
    BGSObjectInstance instance = FUN_1402f7bf0(equippedItem);

    if (instance.object &&
        (instance.object->weaponType == 7 || instance.GetChargeTime() > 0.0f) &&
        DAT_1458e2a30->mode != 1) {
        float chargeTime = instance.GetChargeTime();
        if (actor == DAT_1459d6fd0 && instance.HasChargingAttack()) {
            chargeProgress = 0.0f;
            if (FUN_140d8ea40(DAT_145aa4388, DAT_1458e2998)) {
                float heldTime = useAltTimer ? FUN_140f43c40(DAT_1459da218)
                                             : FUN_140f43c10(DAT_1459da218);
                if (instance.object->weaponType == 7) {
                    float maxTime =
                        FUN_14065fa90(DAT_145aa4388, &instance, equippedItem->equipIndex);
                    chargeProgress = FUN_140660720(heldTime, maxTime);
                } else if (chargeTime > 0.0f) {
                    chargeProgress = heldTime / chargeTime;
                }
            }
        } else {
            WeaponChargeState* chargeState = equippedItem->data->chargeState;
            if (chargeState && chargeTime > 0.0f) {
                chargeProgress = chargeState->chargeElapsedMs / (chargeTime * 1000.0f);
            }
        }
    }

    return (chargeProgress > 1.0f) ? 1.0f : (chargeProgress >= 0.0f ? chargeProgress : 0.0f);
}
}   // namespace f4m_1406617f0
