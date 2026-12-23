// src/f4staging/f4blk_140f30000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140f3cb00
namespace f4m_140f3cb00 {
class MemoryManager {
public:void* Allocate(size_t,unsigned int,bool);static MemoryManager* GetSingleton();
protected:static void UpdateInitState(char*,unsigned int*);
};
extern char DAT_1438cc980[];extern unsigned int DAT_1438cce00;
inline MemoryManager* MemoryManager::GetSingleton(){if(DAT_1438cce00!=2)UpdateInitState(DAT_1438cc980,&DAT_1438cce00);return reinterpret_cast<MemoryManager*>(DAT_1438cc980);}
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;BSIntrusiveRefCounted():uiRefCount(0){}};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {
public:T* pPtr;
    BSTSmartPointer(T* value=0):pPtr(value){if(pPtr)_InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));}
    ~BSTSmartPointer();
};
class InitializedSpinLock:public BSSpinLock {public:InitializedSpinLock(){owningThread=0;lockCount=0;}};
void FUN_141b10d00(BSTArrayBase*);
class ArrayCountInit:public BSTArrayBase {public:ArrayCountInit(){FUN_141b10d00(this);}};
template<unsigned int Bytes>class BSTSmallArrayHeapAllocator {
public:unsigned int uiAllocSize;union{void* pBuffer;unsigned char cSmallBuffer[Bytes];};
    BSTSmallArrayHeapAllocator():uiAllocSize(0x80000000){}
};
template<class T,unsigned int Count>class BSTSmallArray:public BSTSmallArrayHeapAllocator<sizeof(T)*Count>,public ArrayCountInit {};
class BSPathingRequest;class BSPathingSolution;
enum PATHING_MESSAGE_TYPE {UnknownPathingMessage=0};
class BSActorPathingMessage {public:PATHING_MESSAGE_TYPE msgType;BSTSmartPointer<BSPathingRequest> spRequest;BSTSmartPointer<BSPathingSolution> spSolution;};
class BSActorPathingMessageQueue:public BSIntrusiveRefCounted {
public:BSTSmallArray<BSActorPathingMessage,1> MessagesA;InitializedSpinLock MessagesALock;
    static void* operator new(size_t size)throw(){return MemoryManager::GetSingleton()->Allocate(size,0,false);}
};
class IMovementState;
class MovementAgent:public BSIntrusiveRefCounted {public:virtual ~MovementAgent();const IMovementState* pMovementState;};
class IMovementPlannerAgent {public:virtual ~IMovementPlannerAgent();};
class MovementPlannerAgent:public MovementAgent,public IMovementPlannerAgent {public:MovementPlannerAgent();};
class IMovementSetWarp {public:virtual ~IMovementSetWarp();};
class BSPathingLocation {public:unsigned char locationState[48];BSPathingLocation();};
class Actor;class IMovementControllerRegisterInterface;
class MovementPlannerAgentWarp:public MovementPlannerAgent,public IMovementSetWarp {
public:
    virtual ~MovementPlannerAgentWarp();
    BSPathingLocation LastFailureLocation,WarpLocation;float fWarpTimer;Actor* pActor;
    BSTSmartPointer<BSActorPathingMessageQueue> spBackwardPathQueue,spForwardPathQueue;
    IMovementControllerRegisterInterface* pRegisterInterface;unsigned int eState,uiPathFailureCount;InitializedSpinLock Lock;
    bool ForceWarpBehavior,DisableWarping;
    MovementPlannerAgentWarp();
};
// src: PC_PDB_2019 0x140f3cb00
MovementPlannerAgentWarp::MovementPlannerAgentWarp():fWarpTimer(0),pActor(0),spBackwardPathQueue(new BSActorPathingMessageQueue),spForwardPathQueue(new BSActorPathingMessageQueue),pRegisterInterface(0),eState(0),uiPathFailureCount(0),ForceWarpBehavior(false),DisableWarping(false){}
}   // namespace f4m_140f3cb00
