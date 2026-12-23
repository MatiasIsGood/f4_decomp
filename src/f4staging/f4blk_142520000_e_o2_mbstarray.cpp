// src/f4staging/f4blk_142520000_e_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14252e230
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14252e230 {
#define BSTARRAY_SPECIAL_MEMBERS

struct MovementAgent {
    virtual void A0();
    void* data_[2];
};
struct IMovementPathManagerAgent {
    virtual void P0();
};
struct MovementPathManagerAgent : MovementAgent, IMovementPathManagerAgent {
    virtual ~MovementPathManagerAgent() throw();
};
struct IPipelineStageInterface {
    virtual void Stage0();
};
void FUN_1424ef0d0(IPipelineStageInterface* stage) throw();
struct IMovementQueryStaticAvoider : IPipelineStageInterface {
    virtual ~IMovementQueryStaticAvoider() { FUN_1424ef0d0(this); }
    virtual void Q0();
};
struct IMovementSetStaticAvoider : IPipelineStageInterface {
    virtual ~IMovementSetStaticAvoider() { FUN_1424ef0d0(this); }
    virtual void S0();
};
struct MovementErrorTracker {
    ~MovementErrorTracker() throw();
    char state_[56];
};
struct IMovementControllerRegisterInterface {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Unregister(const void* key);
};
struct BSPathingRequest {
    virtual ~BSPathingRequest();
    int refCount;
};
struct BSTSmallArrayHeapAllocatorCore {
    void Deallocate() throw();
    uint32_t capacity;
    uint32_t pad_;
    union {
        void* heapData;
        char localData[40];
    };
};
struct BSPathingAvoidNode {
    char data_[40];
};
struct AvoidNodeArray : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
    ~AvoidNodeArray()
    {
        void* items = (capacity & 0x80000000) ? (void*)localData : heapData;
        if (items) {
            Deallocate();
            size = 0;
        }
    }
};
extern char DAT_146594990[], DAT_146594988[];
void DestroyMovementPathManagerAgent(MovementPathManagerAgent* agent);

struct MovementPathManagerAgentStaticAvoider : MovementPathManagerAgent, IMovementQueryStaticAvoider, IMovementSetStaticAvoider {
    ~MovementPathManagerAgentStaticAvoider() throw();
    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    MovementErrorTracker ErrorTracker;
    AvoidNodeArray AvoidNodes;
    BSPathingRequest* spRequest;
};

// src: PC_PDB_2019 0x14252e230
MovementPathManagerAgentStaticAvoider::~MovementPathManagerAgentStaticAvoider() throw()
{
    if (pRegisterInterface) {
        pRegisterInterface->Unregister(DAT_146594990);
        pRegisterInterface->Unregister(DAT_146594988);
        pRegisterInterface = 0;
    }
    BSPathingRequest* request = spRequest;
    if (request && _InterlockedDecrement((long*)&request->refCount) == 0)
        delete request;
}
}   // namespace f4m_14252e230
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
