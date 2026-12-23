// src/f4staging/f4blk_140d70000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d7c740
namespace f4m_140d7c740 {
class AIProcess;
class Actor;
class MovementControllerNPC;
class TESObjectREFR;
class bhkCharacterController;

class VATS {
public:
    char vatsData[0x40];
    int eMode;
    char modeData[0x90 - 0x44];
    Actor *pTarget;
};

extern VATS *DAT_1458e2a30;
extern float DAT_145b5b6d0;
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

enum PROCESS_TYPE { NONE = -1, HIGH = 0 };

class AIProcess {
public:
    char processData[0xdf];
    unsigned char processLevel;
    PROCESS_TYPE GetProcessLevel() const { return static_cast<PROCESS_TYPE>(processLevel); }
};

extern void FUN_140e44890(AIProcess *self, int aeFlag);
extern float FUN_140fe3da0(VATS const *self, TESObjectREFR const *apUpdatingRef);
extern void FUN_140f298f0(MovementControllerNPC *self) throw();
extern bool FUN_140e47960(AIProcess const *self);
extern void FUN_140db7dd0(Actor *self);
extern void FUN_140d7ceb0(Actor *self, float afTimeDelta);
extern void FUN_140d87600(Actor *self);
extern bhkCharacterController *FUN_140e72d50(AIProcess *self);
extern void FUN_140e474d0(AIProcess *self, Actor *apActor);
extern int FUN_140e448b0(AIProcess const *self);
extern void FUN_140e48540(AIProcess *self);

struct ActorMethods {
    void *before[209];
    void (*slot209)(Actor *);
    void (*slot210)(Actor *, bhkCharacterController *);
    void (*slot211)(Actor *);
    void *mid[294 - 212];
    void (*slot294)(Actor *);
    void (*slot295)(Actor *, bhkCharacterController *);
};

class Actor {
public:
    ActorMethods *methods;
    char refrData[0x300 - 8];
    AIProcess *currentProcess;
    char actorData[0x318 - 0x308];
    MovementControllerNPC *movementController;
    char moreData[0x43c - 0x320];
    unsigned boolBits;
    PROCESS_TYPE GetProcessLevel() const { return currentProcess ? currentProcess->GetProcessLevel() : NONE; }
    bool GetBoolBit(unsigned bit) const { return ((boolBits >> bit) & 1) != 0; }
    void UpdateMovement(float afTimeDelta);
};

// src: PC_PDB_2019 0x140d7c740
void Actor::UpdateMovement(float afTimeDelta) {
    if (currentProcess)
        FUN_140e44890(currentProcess, -1);
    if (afTimeDelta == 0 && GetProcessLevel() == HIGH) {
        if (DAT_1458e2a30->eMode == 1 && this == DAT_1458e2a30->pTarget) {
            float fDelta = DAT_145b5b6d0;
            afTimeDelta = FUN_140fe3da0(DAT_1458e2a30, reinterpret_cast<TESObjectREFR *>(this)) * fDelta;
        } else
            afTimeDelta = DAT_145b5b6d0;
    }
    if (movementController) {
        MemoryContext context(0x4c);
        FUN_140f298f0(movementController);
    }
    if (afTimeDelta > 0) {
        methods->slot209(this);
        if (currentProcess && FUN_140e47960(currentProcess))
            FUN_140db7dd0(this);
        FUN_140d7ceb0(this, afTimeDelta);
        methods->slot294(this);
        if (!GetBoolBit(2))
            FUN_140d87600(this);
        bhkCharacterController *pController = currentProcess ? FUN_140e72d50(currentProcess) : 0;
        methods->slot295(this, pController);
        if (pController)
            methods->slot210(this, pController);
        methods->slot211(this);
        if (currentProcess)
            FUN_140e474d0(currentProcess, this);
    }
    if (FUN_140e448b0(currentProcess) == -1)
        FUN_140e48540(currentProcess);
}
}   // namespace f4m_140d7c740
