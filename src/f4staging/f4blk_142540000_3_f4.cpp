// src/f4staging/f4blk_142540000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142543c00
namespace f4m_142543c00 {
// FUN_142543c00: 240 bytes.
// Real name (PC_PDB_2019): MovementAgentActorAvoider::~MovementAgentActorAvoider
// Declaration: virtual MovementAgentActorAvoider::~MovementAgentActorAvoider()
// Decorated: ??1MovementAgentActorAvoider@@UEAA@XZ
// Original source file: BSPathfinding/MovementAgentActorAvoider.cpp
// Tag it: // src: PC_PDB_2019 0x142543c00   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x142543c00` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// IPipelineStageInterface destructors (two folded copies, not bound yet).
void FUN_1424ef0d0(void* object);
void FUN_1424ef0f0(void* object);

extern char DAT_146594d48[];   // agent registration key

// src: PC_PDB_2019 (BSTArray<AvoidActorInfo,BSTArrayHeapAllocator>)
class AvoidActorInfoArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~AvoidActorInfoArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

// src: PC_PDB_2019 (BSPathingRequest, BSIntrusiveRefCounted at +08)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>)
class BSPathingRequestPtr
{
public:
    ~BSPathingRequestPtr()
    {
        BSPathingRequest* p = pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }

    BSPathingRequest* pObject;
};

// src: PC_PDB_2019 (IMovementControllerRegisterInterface)
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterAgent0();
    virtual void RegisterAgent1();
    virtual void RegisterAgent2();
    virtual void UnregisterAgent(const void* apKey);   // slot 4
};

// src: PC_PDB_2019 (MovementAgent)
class MovementAgent
{
public:
    virtual ~MovementAgent();

    void* pUnk08;
    void* pUnk10;
};

// src: RTTI (IMovementPlannerAgent)
class __declspec(novtable) IMovementPlannerAgent
{
public:
    virtual ~IMovementPlannerAgent() { FUN_1424ef0f0(this); }
};

// src: RTTI (IMovementPathManagerAgent)
class __declspec(novtable) IMovementPathManagerAgent
{
public:
    virtual ~IMovementPathManagerAgent() { FUN_1424ef0f0(this); }
};

// src: RTTI (IMovementQueryActorAvoidance)
class IMovementQueryActorAvoidance
{
public:
    virtual ~IMovementQueryActorAvoidance() { FUN_1424ef0d0(this); }
};

// src: PC_PDB_2019 (MovementAgentActorAvoider)
class MovementAgentActorAvoider : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent,
                                  public IMovementQueryActorAvoidance
{
public:
    virtual ~MovementAgentActorAvoider();

    unsigned int MyID;                                          // 30
    IMovementControllerRegisterInterface* pRegisterInterface;   // 38
    BSPathingRequestPtr spRequest;                              // 40
    AvoidActorInfoArray AvoidActorsA;                           // 48
    int Priority;                                               // 60
    int eState;                                                 // 68
};

// src: PC_PDB_2019 0x142543c00
MovementAgentActorAvoider::~MovementAgentActorAvoider()
{
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterAgent(DAT_146594d48);
        pRegisterInterface = 0;
    }
}
}   // namespace f4m_142543c00
