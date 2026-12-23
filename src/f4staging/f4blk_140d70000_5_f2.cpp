// src/f4staging/f4blk_140d70000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d75b80
namespace f4m_140d75b80 {
typedef uint64_t vfunc_t(...);

class AIProcess;
class Actor;
class NiPoint3;
class TES;
class TESObjectCELL;
class TESObjectREFR;
class bhkCharacterController;
class hknpCharacterContext;
namespace hknpCharacterState {
enum hknpCharacterStateType {};
}
namespace Workshop { bool IsMovingItem(TESObjectREFR &); }
class AIProcess {
public:
    bhkCharacterController * GetCharController();
};
class Actor {
public:
    virtual void SetParentCell(TESObjectCELL * apCell);
};
class TES {
public:
    float GetWaterHeight(NiPoint3 const &);
};
class TESObjectCELL {
public:
    bool IsLastLockListActorLeaving(Actor &);
    void SetWarnToLeave(bool);
};
class TESObjectREFR {
public:
    virtual void SetParentCell(TESObjectCELL *);
    float GetRelevantWaterHeight() const;
};
class hknpCharacterContext {
public:
    hknpCharacterState::hknpCharacterStateType getState() const;
};

extern int64_t DAT_145a73360;
extern uint8_t * DAT_145aa4288;
extern float DAT_145ac66f4;
extern uint8_t DAT_145c08da0;
extern __declspec(thread) char DAT_146a8c6f9;

bool FUN_1403b4d90(uint8_t *, uint8_t *, float *, uint8_t *);

bool FUN_1403ba850(uint8_t *, uint8_t *, float, uint8_t *, float, vfunc_t *, int64_t);

bool FUN_140e28030(uint8_t *, int64_t);

inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }
inline bool HasFlag0(int64_t p) { return p != 0 && (*(uint8_t *)(p + 0x20) & 1) != 0; }
inline bool bit_7(uint32_t f) { return (f >> 7) & 1; }

// src: PC_PDB_2019 0x140d75b80
void Actor::SetParentCell(TESObjectCELL * apCell)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apCell;
    uint8_t *this_00;
    bool v1;
    uint32_t v2;
    uint8_t *v3;
    int64_t v4;
    float v5;

    this_00 = *(uint8_t **)(self + 0xb8);
    if (a1 != this_00) {
        if ((!bit_1(*(uint32_t *)(DAT_145a73360 + 0x360))) && (DAT_146a8c6f9 == '\0')) {
            if ((this_00 != (uint8_t *)0x0) && ((((uint8_t)this_00[0x40] & 1) != 0 && (v1 = ((TESObjectCELL *)(this_00))->IsLastLockListActorLeaving(*(Actor *)(self)), v1)))) {
                FUN_1403ba850 (this_00,(uint8_t *)&DAT_145c08da0,3.402823466e+38f,(uint8_t *)&DAT_145c08da0, 3.402823466e+38f,(vfunc_t (__cdecl *))(FUN_140e28030),(int64_t)self);
                ((TESObjectCELL *)(this_00))->SetWarnToLeave(false);
            }
            *(uint64_t *)(self + 0x330) = 0;
        }
        ((TESObjectREFR *)((uint8_t *)self))->TESObjectREFR::SetParentCell((TESObjectCELL *)(a1));
        if (a1 != (uint8_t *)0x0) {
            if (!((*(uint8_t **)(self + 0x300) == (uint8_t *)0x0) || (v3 = ((uint8_t *)(((AIProcess *)(*(uint8_t **)(self + 0x300)))->GetCharController())), v3 == (uint8_t *)0x0))) {
                v5 = ((TESObjectREFR *)((uint8_t *)self))->GetRelevantWaterHeight();
                *(float *)(v3 + 800) = DAT_145ac66f4 * v5;
                if (((bit_7(*(uint32_t *)(*(int64_t *)(self + 0x418) + 0x1a0))) && (v2 = ((uint32_t)(((hknpCharacterContext *)((uint8_t *)(v3 + 0x2a0)))->getState())), v2 == 5)) && ((v5 = ((TESObjectREFR *)((uint8_t *)self))->GetRelevantWaterHeight(), v5 == -3.402823466e+38f && (*(int64_t *)(self + 0xf0) != 0)))) {
                    if (*(uint8_t **)(self + 0xb8) != (uint8_t *)0x0) {
                        FUN_1403b4d90(*(uint8_t **)(self + 0xb8),(uint8_t *)(self + 0xd0), (float *)(*(int64_t *)(self + 0xf0) + 0x18), (uint8_t *)0x0);
                    }
                    else {
                        v5 = ((TES *)(DAT_145aa4288))->GetWaterHeight(*(NiPoint3 const *)((uint8_t *)(self + 0xd0)));
                        *(float *)(*(int64_t *)(self + 0xf0) + 0x18) = v5;
                    }
                }
            }
            else {
                if (((!(*(int64_t *)(self + 0xf0) != 0 ? (bool)(*(uint8_t *)(*(int64_t *)(self + 0xf0) + 0x20) & 1) : false)) && (v4 = (*(int64_t (**)(uint8_t *))(*(int64_t *)self + 0x460))(self), v4 != 0)) && ((((this_00 == (uint8_t *)0x0 || (1 < (uint8_t)((char)this_00[0x44] - 7U))) && ((uint8_t)((char)a1[0x44] - 7U) <= 1)) && (v1 = Workshop::IsMovingItem(*(TESObjectREFR *)((uint8_t *)self)), !v1)))) {
                    (*(void (**)(uint8_t *))(*(int64_t *)self + 0x428))(self);
                }
            }
        }
    }
    return;
}
}   // namespace f4m_140d75b80
