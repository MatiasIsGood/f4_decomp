// src/f4staging/f4blk_140f20000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>

// @f4 0x140f28150
namespace f4m_140f28150 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};
class TESObjectREFR;
class BGSAction;
class TESIdleForm;
class ActionInput {
public:
    enum ACTIONPRIORITY { kNormal = 2 };
    struct Data { float fData; Data(float value) : fData(value) {} };
protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data);
public:
    virtual ~ActionInput();
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    ACTIONPRIORITY ePriority;
    Data actionData;
};
class ActionOutput {
public:
    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    int iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned int uiSequenceIndex;
    ActionOutput() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
    BGSActionData(TESObjectREFR* ref, BGSAction* action, const Data& data)
        : ActionInput(kNormal, ref, action, 0, data), uiFlags(0) {}
    virtual ~BGSActionData() {}
    unsigned int uiFlags;
};
class TESActionData : public BGSActionData {
public:
    TESActionData(TESObjectREFR* ref, BGSAction* action, const Data& data) : BGSActionData(ref, action, data) {}
    virtual bool DoIt();
};
class IAnimationGraphManagerHolder {
public:
    bool SetGraphVariable(const BSFixedString&, float);
};
class BGSDefaultObjectManager {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    BGSAction* pObjectArray[394];
};
class MovementControllerNPC {
public:
    virtual bool StopIdle(float afIdleStopTime) const;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    TESObjectREFR* actor;
};
extern BSFixedString DAT_1458d5418;
template <class T> class BSTSingletonImplicit { public: static T& QInstance(); };

// src: PC_PDB_2019 0x140f28150
bool MovementControllerNPC::StopIdle(float afIdleStopTime) const
{
    if (actor) {
        IAnimationGraphManagerHolder* holder = (IAnimationGraphManagerHolder*)((char*)actor + 0x48);
        holder->SetGraphVariable(DAT_1458d5418, afIdleStopTime);
        TESActionData action(actor, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pObjectArray[70], ActionInput::Data(0.0f));
        return action.DoIt();
    }
    return false;
}
}   // namespace f4m_140f28150

// @f4 0x140f28620
namespace f4m_140f28620 {
class BSFixedString {
    const char* value;
public:
    BSFixedString(const char*);
    ~BSFixedString();
};

struct IMovementInterface {
    virtual ~IMovementInterface();
};

class IMovementSetSprinting : public IMovementInterface {
public:
    virtual void SetSprinting(bool) = 0;
    virtual bool GetSprinting() const = 0;
};

extern BSFixedString DAT_145ad3030;
extern unsigned int DAT_145ad3038;
void DAT_142be5170();

class MovementControllerAI {
public:
    virtual ~MovementControllerAI();
    virtual void UnknownMovementSlot1();
    virtual IMovementInterface* GetInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
};

class MovementControllerNPC : public MovementControllerAI {
public:
    bool GetSprinting() const;
};

// src: PC_PDB_2019 0x140f28620
bool MovementControllerNPC::GetSprinting() const {
    if (!(DAT_145ad3038 & 1)) {
        DAT_145ad3038 |= 1;
        new (&DAT_145ad3030) BSFixedString("IMovementSetSprinting");
        atexit(DAT_142be5170);
    }
    bool bResult = false;
    const IMovementSetSprinting* sprinting = static_cast<const IMovementSetSprinting*>(GetInterface(DAT_145ad3030));
    if (sprinting) {
        bResult = sprinting->GetSprinting();
    }
    return bResult;
}
}   // namespace f4m_140f28620

// @f4 0x140f28c40
namespace f4m_140f28c40 {
typedef uint64_t vfunc_t(...);

class MovementControllerNPC;
class MovementControllerNPC {
public:
    void SetAIDriven();
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140f28c40
void MovementControllerNPC::SetAIDriven()
{
    uint8_t *self = (uint8_t *)this;
    char v2;
    uint8_t *v4;

    MemoryContextScope ctx0(0x4c);
    if (self[0x1a1] != (uint8_t)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(self + 0x130) + 0x28)))((self + 0x130));
        self[0x1a1] = (uint8_t)0x0;
        v4 = self + 0x128;
        v2 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 0x20)))(v4));
        if (v2 != '\0') {
            (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 0x10)))(v4);
            return;
        }
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 8)))(v4);
    }
    return;
}
}   // namespace f4m_140f28c40

// @f4 0x140f28ce0
namespace f4m_140f28ce0 {
typedef uint64_t vfunc_t(...);

class MovementControllerNPC;
class MovementControllerNPC {
public:
    void SetControlsDriven();
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140f28ce0
void MovementControllerNPC::SetControlsDriven()
{
    uint8_t *self = (uint8_t *)this;
    char v2;
    uint8_t *v4;

    MemoryContextScope ctx0(0x4c);
    if (self[0x1a1] != (uint8_t)0x1) {
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(self + 0x130) + 0x28)))((self + 0x130));
        self[0x1a1] = (uint8_t)0x1;
        v4 = self + 0x128;
        v2 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 0x20)))(v4));
        if (v2 != '\0') {
            (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 0x10)))(v4);
            return;
        }
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 8)))(v4);
    }
    return;
}
}   // namespace f4m_140f28ce0

// @f4 0x140f28e20
namespace f4m_140f28e20 {
// src: PC_PDB_2019 0x140f28e20 (MovementControllerNPC::SetFlying, Game/AI/Movement/MovementControllerNPC.cpp)
// Runs in the AI memory context (0x4c). When the flying flag changes and the controller is motion driven, the
// motion-driven controls are set up again.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiSaved; }

    uint32_t uiSaved;
};

// src: RTTI (IMovementMotionDrivenControl); slot names from the MovementControllerNPC vtable for this interface
class IMovementMotionDrivenControl
{
public:
    virtual ~IMovementMotionDrivenControl();
    virtual void SetAnimationDriven();   // 01
    virtual void SetMotionDriven();      // 02
    virtual void Unk03();                // 03
    virtual bool IsMotionDriven();       // 04  reasoned: true for the motion-driven movement types
};

// src: PC_PDB_2019 (MovementControllerNPC: MovementControllerAI at 0, interfaces from 0x120)
class MovementControllerNPC
{
public:
    void SetFlying(bool abFlying);

    char MovementControllerAIBase[0x128];                     // 000 MovementControllerAI + IMovementMessageInterface
    IMovementMotionDrivenControl MotionDrivenControl;         // 128
    char OtherInterfaces[0x1a0 - 0x130];
    bool bFlying;                                             // 1a0
};

void MovementControllerNPC::SetFlying(bool abFlying)
{
    MemoryContextScope scope(0x4c);
    if (abFlying != bFlying)
    {
        bFlying = abFlying;
        if (MotionDrivenControl.IsMotionDriven())
            MotionDrivenControl.SetMotionDriven();
    }
}
}   // namespace f4m_140f28e20
