// src/f4staging/f4blk_140f10000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140f1e760
namespace f4m_140f1e760 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int*);
class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString&);
    const char* text;
};
class ActionInput {
public:
    virtual ~ActionInput();
protected:
    void CopyTo(ActionInput&) const;
public:
    void* source;
    void* target;
    void* action;
    uint64_t priority;
};
class TESIdleForm;
class ActionOutput {
public:
    BSFixedString animationEvent;
    BSFixedString targetAnimationEvent;
    int result;
    TESIdleForm* animationSequence;
    TESIdleForm* targetAnimationSequence;
    uint32_t sequenceIndex;
    void CopyTo(ActionOutput* output) const {
        output->animationEvent = animationEvent;
        output->result = result;
        uint32_t index = sequenceIndex;
        TESIdleForm* sequence = animationSequence;
        output->animationSequence = sequence;
        output->sequenceIndex = index;
    }
};
class BGSActionData : public ActionInput, public ActionOutput {
protected:
    BGSActionData();
public:
    virtual BGSActionData* CreateCopy() const;
    uint32_t flags;
};
class TESActionData : public BGSActionData {
public:
    virtual BGSActionData* CreateCopy() const;
};
// src: PC_PDB_2019 0x140f1e760
BGSActionData* TESActionData::CreateCopy() const {
    if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(sizeof(TESActionData), 0, false);
    TESActionData* copy = memory ? new (memory) TESActionData : 0;
    ActionInput::CopyTo(*copy);
    ActionOutput::CopyTo(copy);
    return copy;
}
}   // namespace f4m_140f1e760

// @f4 0x140f1ee00
namespace f4m_140f1ee00 {
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}

    uint32_t uiHandle;
};

struct BSTSmartPointerIntrusiveRefCount;

class BSIntrusiveRefCounted
{
public:
    virtual void DeleteThis(uint32_t aFlags);

    void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&uiRefCount) == 0)
            DeleteThis(1);
    }

    uint32_t uiRefCount;
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            arOther.pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRef();
    }
    template <class U>
    BSTSmartPointer& operator=(const BSTSmartPointer<U>& arOther)
    {
        T* pOld = pPtr;
        T* pNew = arOther.pPtr;
        if (pNew)
            pNew->IncRef();
        pPtr = pNew;
        if (pOld)
            pOld->DecRef();
        return *this;
    }
    BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOld = pPtr;
        if (apPtr != pOld)
        {
            if (apPtr)
                apPtr->IncRef();
            pPtr = apPtr;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
};

class TESObjectREFR;

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();

    char pad10[0x140 - 0x10];
};

class PathingRequestFly : public PathingRequest
{
public:
    PathingRequestFly();

    BSPointerHandle<TESObjectREFR> hActor;
    char pad144[0x160 - 0x144];
};

class BSPathingLocation
{
public:
    ~BSPathingLocation();

    char data[0x30];
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const NiPoint3& arLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace);
};

extern Pathing* DAT_1458cd038;

class IMovementPlannerAgent
{
public:
    virtual ~IMovementPlannerAgent();
    virtual bool SetPathingRequest(const BSTSmartPointer<BSPathingRequest>& arRequest) = 0;
};

class MovementControllerNPC : public BSIntrusiveRefCounted
{
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual IMovementPlannerAgent* QueryInterface(const void* apInterfaceID);
};

extern const char DAT_146594830;

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR
{
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;

    uint32_t GetFlyState() const { return (uiActorStateFlags >> 14) & 7; }
    bool IsFlying() const
    {
        uint32_t uiState = GetFlyState();
        return uiState != 0 && uiState != 5;
    }

    char pad00[0x130];
    uint32_t uiActorStateFlags;
};

class ActorMover
{
public:
    virtual ~ActorMover();

    static void BuildRequest(Actor* apActor, const BSTSmartPointer<BSPathingRequest>& arspRequest, const BSPathingLocation& arLocation,
                             float afTargetRadius, BSPathingAvoidNodeArray* apAvoidNodes, bool abFlag);
    bool SetGoal(const NiPoint3& aGoalLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, float afTargetRadius,
                 BSPathingAvoidNodeArray* apAvoidNodes);
    BSTSmartPointer<PathingRequestFly> CreateFlyRequest();

    Actor* pActor;
};

inline void BuildRequestTo(Actor* apActor, const BSTSmartPointer<BSPathingRequest>& arspRequest, const NiPoint3& aGoalLocation,
                           TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, float afTargetRadius, BSPathingAvoidNodeArray* apAvoidNodes)
{
    BSPathingLocation location(DAT_1458cd038->MakePathingLocation(aGoalLocation, apCell, apWorldSpace));
    ActorMover::BuildRequest(apActor, arspRequest, location, afTargetRadius, apAvoidNodes, false);
}

inline bool SubmitRequest(Actor* apActor, const BSTSmartPointer<BSPathingRequest>& arspRequest)
{
    bool bresult = false;
    BSTSmartPointer<MovementControllerNPC> spcontroller(apActor->QMovementControllerNPC());
    if (spcontroller)
    {
        IMovementPlannerAgent* pagent = spcontroller->QueryInterface(&DAT_146594830);
        if (pagent)
            bresult = pagent->SetPathingRequest(arspRequest);
    }
    return bresult;
}

inline BSTSmartPointer<PathingRequestFly> ActorMover::CreateFlyRequest()
{
    BSTSmartPointer<PathingRequestFly> sp(new PathingRequestFly());
    sp->hActor = pActor->GetHandle();
    return sp;
}

// src: PC_PDB_2019 0x140f1ee00
bool ActorMover::SetGoal(const NiPoint3& aGoalLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, float afTargetRadius,
                         BSPathingAvoidNodeArray* apAvoidNodes)
{
    BSTSmartPointer<BSPathingRequest> sprequest;
    if (pActor->IsFlying())
        sprequest = CreateFlyRequest();
    else
        sprequest = new PathingRequest();

    BuildRequestTo(pActor, sprequest, aGoalLocation, apCell, apWorldSpace, afTargetRadius, apAvoidNodes);

    return SubmitRequest(pActor, sprequest);
}
}   // namespace f4m_140f1ee00
