// src/f4staging/f4blk_140f20000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"

// @f4 0x140f27500
namespace f4m_140f27500 {
void FUN_141b10d00(BSTArrayBase* p);
void FUN_141b10fd0(BSTArrayHeapAllocator* p);

class MovementControllerAI {
public:
    MovementControllerAI(unsigned int a);
    virtual ~MovementControllerAI() {}
    unsigned char pad[0x118];
};

class IMovementMessageInterface { public: virtual ~IMovementMessageInterface() {} };
class IMovementMotionDrivenControl { public: virtual ~IMovementMotionDrivenControl() {} };
class IMovementSelectIdle { public: virtual ~IMovementSelectIdle() {} };
class IMovementDirectControl { public: virtual ~IMovementDirectControl() {} };
class IMovementPlannerDirectControl { public: virtual ~IMovementPlannerDirectControl() {} };
class IMovementQueryAnimDeltas { public: virtual ~IMovementQueryAnimDeltas() {} };

struct InitSpinLock : BSSpinLock {
    InitSpinLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

struct MovementMessage {};
struct MovementMessagePlayIdle {};
struct OptWarpToMessage {};

template <class T, class Allocator>
struct BSTArray {
    BSTArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    Allocator allocator;
    BSTArrayBase base;
};

enum MOVEMENT_TYPE { MOVEMENT_TYPE_DEFAULT = 2 };
enum QUEUED_MOVEMENT_TYPE_CHANGE { QUEUED_NONE = 0 };

class MovementControllerNPC : public MovementControllerAI,
    public IMovementMessageInterface,
    public IMovementMotionDrivenControl,
    public IMovementSelectIdle,
    public IMovementDirectControl,
    public IMovementPlannerDirectControl,
    public IMovementQueryAnimDeltas
{
public:
    MovementControllerNPC(Actor* apControlledActor); // src: PC_PDB_2019 0x140f27500

private:
    InitSpinLock MessageLock;
    BSTArray<MovementMessage*, BSTArrayHeapAllocator> spMessagesA;
    BSTArray<OptWarpToMessage, BSTArrayHeapAllocator> WarpToMessagesA;
    MovementMessagePlayIdle* spIdleMessage;
    Actor* pActor;
    MOVEMENT_TYPE eMovementType;
    QUEUED_MOVEMENT_TYPE_CHANGE eQueuedChange;
    bool bFlying;
    bool bControlsDriven;
    bool bDirectControl;
    bool bPlannerDirectControl;
    bool bSetLoaded;
    bool bFullSetLoaded;
    bool bStaticPath;
    bool bCurrentlyInSmallDeltaUpdate;
};

MovementControllerNPC::MovementControllerNPC(Actor* apControlledActor)
    : MovementControllerAI(apControlledActor ? apControlledActor->iFormID : 0),
      MessageLock(),
      spMessagesA(),
      WarpToMessagesA(),
      spIdleMessage(nullptr),
      pActor(apControlledActor),
      eMovementType(MOVEMENT_TYPE_DEFAULT),
      eQueuedChange(QUEUED_NONE),
      bFlying(false),
      bControlsDriven(false),
      bDirectControl(false),
      bPlannerDirectControl(false),
      bSetLoaded(false),
      bFullSetLoaded(false),
      bStaticPath(false),
      bCurrentlyInSmallDeltaUpdate(false)
{
}
}   // namespace f4m_140f27500
