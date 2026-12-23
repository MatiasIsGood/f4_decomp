// src/f4staging/f4blk_142500000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x142505860
namespace f4m_142505860 {
// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 0x141b109b0
    void LockForWrite();
    // src: PC_PDB_2019 0x141b10c00
    void UnlockWrite();

    uint32_t threadID;
    long lockCount;
};

// Holds a write lock for its lifetime.  src: PC_PDB_2019 (class name)
class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock) {
            lock->UnlockWrite();
        }
    }

    BSReadWriteLock* lock;
};

// A reference-counted object freed through its virtual destructor.  src: reasoned name
class RefCountedObject {
public:
    virtual ~RefCountedObject();

    long refCount;
};

// src: PC_PDB_2019 (class name)
class Container14249c4f0 {
public:
    // src: PC_PDB_2019 0x14249c4f0
    ~Container14249c4f0();

    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    long refCount;
};

// An owning pointer to an intrusively reference-counted object.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    void reset()
    {
        T* old = ptr;
        if (old) {
            ptr = 0;
            if (_InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
    }

    T* ptr;
};

// src: PC_PDB_2019 (class name)
class MovementAgent {
public:
    virtual ~MovementAgent();

    uint64_t unk08;
    uint64_t unk10;
};

// src: PC_PDB_2019 (class name)
class IMovementPlannerAgent {
public:
    virtual ~IMovementPlannerAgent();
};

// src: PC_PDB_2019 (class name)
class IMovementPathManagerAgent {
public:
    virtual ~IMovementPathManagerAgent();
    virtual void ClearPath() = 0;
};

// src: PC_PDB_2019 (class name)
class IMovementQueryPathFollowing {
public:
    virtual ~IMovementQueryPathFollowing();
};

// src: PC_PDB_2019 (class name)
class IMovementSetPathFollowing {
public:
    virtual ~IMovementSetPathFollowing();
};

// src: PC_PDB_2019 (class name)
class IMovementPlayIdleResult {
public:
    virtual ~IMovementPlayIdleResult();
};

// src: PC_PDB_2019 (class name)
class IMovementHandlerAgent {
public:
    virtual ~IMovementHandlerAgent();
};

// src: PC_PDB_2019 (class name)
class IMovementTweenerAgent {
public:
    virtual ~IMovementTweenerAgent();
};

// src: PC_PDB_2019 (class name)
class MovementAgentPathFollowerStandard : public MovementAgent,
                                          public IMovementPlannerAgent,
                                          public IMovementPathManagerAgent,
                                          public IMovementQueryPathFollowing,
                                          public IMovementSetPathFollowing,
                                          public IMovementPlayIdleResult,
                                          public IMovementHandlerAgent,
                                          public IMovementTweenerAgent {
public:
    virtual void ClearPath();

private:
    void FlushStoredIdle();

public:
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint32_t unk190;
    uint32_t unk194;
    uint64_t unk198;
    BSReadWriteLock pathLock;
    int32_t state;
    uint32_t unk1AC;
    BSTSmartPointer<RefCountedObject> unk1B0;
    BSTSmartPointer<Container14249c4f0> unk1B8;
};

// src: PC_PDB_2019 0x142505860
void MovementAgentPathFollowerStandard::ClearPath()
{
    BSAutoWriteLock guard(&pathLock);
    unk1B0.reset();
    unk1B8.reset();
    unk190 = 0;
    switch (state) {
    case 0:
    case 5:
    case 9:
        return;
    case 2:
    case 6:
    case 13:
    case 14:
        FlushStoredIdle();
        // falls through
    case 1:
    case 3:
    case 4:
    case 7:
    case 8:
    case 10:
    case 11:
    case 15:
    case 16:
    case 17:
        state = 9;
        break;
    case 12:
        state = 0;
        break;
    }
}
}   // namespace f4m_142505860

// @f4 0x142505c60
namespace f4m_142505c60 {
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
void FUN_14000d7d0(void* source, void* destination);

struct LockedSlot_142505c60 {
    uint8_t unk00[0x178];
    uint8_t lock[0x18];
    uint8_t unk190[0x8];
};

struct ReadGuard_142505c60 {
    void* lock;
    explicit ReadGuard_142505c60(void* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadGuard_142505c60() { if (lock) FUN_141b10bf0(lock); }
};

bool FUN_142505c60(LockedSlot_142505c60* self, void* source)
{
    ReadGuard_142505c60 guard(self->lock);
    FUN_14000d7d0(source, self->unk190);
    return *(void**)self->unk190 != 0;
}
}   // namespace f4m_142505c60

// @f4 0x142505cd0
namespace f4m_142505cd0 {
// src: PC_PDB_2019 0x142505cd0 (function name, declaration and parameters)
// src: PDB 1.10.155 (class, enumeration, member, method and parameter names and layouts of the stand-in types)

class BSFixedString;
class BSPathingLocation;
class BSPathingNode;
class BSPathingRequest;
class BSPathingSolution;
class MovementMessage;
struct PathFollowerStateUpdateData;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (the class template, from its instance, the getPtr accessor and the smart pointer member)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 0x141b10930, 0x141b10bf0; src: PDB 1.10.155 (its members)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PDB 1.10.155 (the read-lock policy, its two static members)
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PDB 1.10.155 (the class template, from its instance, the size accessor and the element access)
template <class T, class TAllocator>
class BSTArray
{
public:
    unsigned int QSize() const { return iSize; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(pBuffer)[auiIndex]; }

    void* pBuffer;
    unsigned int iAllocSize;
    unsigned int unknown00c;
    unsigned int iSize;
    unsigned int unknown014;
};

class BSTArrayHeapAllocator;

// src: PDB 1.10.155 (the class, its members, the size)
class BSPathingLocation
{
public:
    NiPoint3 Location;
    uint8_t unknown00c[4];
    const void* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<class BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
    uint8_t unknown02c[4];
};

// src: PDB 1.10.155 (the class, its members, the size)
class BSPathingNode
{
public:
    bool IsTeleportDoorNode() const;

    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;
    NiPoint3 Tangent;
    uint8_t unknown044[4];
};

// src: PDB 1.10.155 (the class template, from its instance, the size accessor; the size, 0x80)
template <class T>
class BSTSmallArray
{
public:
    unsigned int QSize() const { return iSize; }

    uint8_t unknown000[0x78];
    unsigned int iSize;
    uint8_t unknown07c[4];
};

class BSVirtualPathingNode;

// src: PDB 1.10.155 (the class, its members, the size, the methods used)
class BSPathingSolution
{
public:
    bool FindPointOnPath(float afFirstParameter, float afDistance, bool abUseSplineLength, float& arfRetParameter,
                         NiPoint3A& arRetPoint, float afTolerance) const;
    bool FindTangentOnPath(float afParameter, NiPoint3& arRetTangent) const;
    float ComputeDistanceBetweenParameters(float afFirstParameter, float afSecondParameter) const;
    const BSPathingNode* GetLastNode() const
    {
        return CurrentPathingNodes.QSize() != 0 ? &CurrentPathingNodes[CurrentPathingNodes.QSize() - 1] : 0;
    }

    uint8_t unknown000[0x8];
    BSTSmallArray<BSVirtualPathingNode> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
    uint8_t unknown0ae[2];
};

// src: PDB 1.10.155 (the class, its members, the size)
class BSPathingGoal
{
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// src: PDB 1.10.155 (the class, its members, the size)
class BSPathingRequest
{
public:
    uint8_t unknown000[0x48];
    BSPathingGoal Goal;
    uint8_t unknown098[0xa8];
};

class MovementAgent
{
public:
    virtual ~MovementAgent();

    uint8_t unknown008[0x10];
};

struct IMovementPlannerAgent
{
    virtual ~IMovementPlannerAgent();
};

struct IMovementPathManagerAgent
{
    virtual ~IMovementPathManagerAgent();
};

class IMovementQueryPathFollowing
{
public:
    struct INodeVisitor;

    virtual ~IMovementQueryPathFollowing();
    virtual bool FindPointOnPath(float afDistance, NiPoint3A& arRetPoint, NiPoint3A& arRetTangent, float& arParameter) const;
    virtual bool GetCurrentGoalAndRadius(NiPoint3& arRetGoal, float& arfRetRadius) const;
    virtual bool IterateOverNextNodes(IMovementQueryPathFollowing::INodeVisitor& arVisitor) const;

    struct INodeVisitor
    {
        virtual ~INodeVisitor();
        virtual BSContainer::ForEachResult operator()(const BSPathingNode& arNode, float afParameter, float afDistance);
    };
};

struct IMovementSetPathFollowing
{
    virtual ~IMovementSetPathFollowing();
};

struct IMovementPlayIdleResult
{
    virtual ~IMovementPlayIdleResult();
};

struct IMovementHandlerAgent
{
    virtual ~IMovementHandlerAgent();
};

struct IMovementTweenerAgent
{
    virtual ~IMovementTweenerAgent();
};

// src: PC_PDB_2019 0x142506540; src: PDB 1.10.155 (the class, the enumeration, its members, the size)
class MovementAgentPathFollowerStandard : public MovementAgent, public IMovementPlannerAgent,
                                          public IMovementPathManagerAgent, public IMovementQueryPathFollowing,
                                          public IMovementSetPathFollowing, public IMovementPlayIdleResult,
                                          public IMovementHandlerAgent, public IMovementTweenerAgent
{
public:
    enum PATH_FOLLOWER_STATE
    {
        IDLE = 0,
        PATH_START = 1,
        PLAYING_START_IDLE = 2,
        ROTATE_BEFORE_MOVING = 3,
        FOLLOWING_PATH_FIRST_HALF = 4,
        UNUSED_WAS_PICK_END_IDLE = 5,
        PLAYING_END_IDLE = 6,
        ROTATE_AFTER_MOVING = 7,
        WAITING_FOR_FULL_STOP = 8,
        PATH_INTERRUPTED = 9,
        LOADED_PATH_COMPLETE = 10,
        WAITING_FOR_PATH_UPDATE = 11,
        PATH_COMPLETE = 12,
        FOLLOWING_PATH_SECOND_HALF = 13,
        WAITING_TO_PLAY_PATH_START_IDLE = 14,
        DOING_SHORTCUT = 15,
        ROTATE_WHILE_MOVING_FIRST_HALF = 16,
        ROTATE_WHILE_MOVING_SECOND_HALF = 17
    };

    virtual bool FindPointOnPath(float afDistance, NiPoint3A& arRetPoint, NiPoint3A& arRetTangent, float& arParameter) const;
    virtual bool GetCurrentGoalAndRadius(NiPoint3& arRetGoal, float& arfRetRadius) const;

    uint8_t unknown050[0x140];
    float fLastParameter;
    unsigned int MyID;
    void* pRegisterInterface;
    mutable BSReadWriteLock Lock;
    PATH_FOLLOWER_STATE eState;
    uint8_t unknown1ac[4];
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;

    // src: reasoned (an inline check of the path and its node count; the bytes keep its pointer apart from the later use)
    bool HasPathNodes() const { return spPath.GetPtr() && spPath->CurrentPathingNodes.QSize() != 0; }
    uint8_t unknown1c0[0x40];
};

// src: PC_PDB_2019 0x142505cd0
bool MovementAgentPathFollowerStandard::GetCurrentGoalAndRadius(NiPoint3& arRetGoal, float& arfRetRadius) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(Lock);
    bool bResult = false;
    if ((eState == PATH_START || eState == PLAYING_START_IDLE || eState == ROTATE_BEFORE_MOVING ||
         eState == FOLLOWING_PATH_FIRST_HALF || eState == PLAYING_END_IDLE || eState == ROTATE_AFTER_MOVING ||
         eState == WAITING_FOR_FULL_STOP || eState == FOLLOWING_PATH_SECOND_HALF || eState == DOING_SHORTCUT ||
         eState == ROTATE_WHILE_MOVING_FIRST_HALF || eState == ROTATE_WHILE_MOVING_SECOND_HALF) &&
        HasPathNodes())
    {
        const BSPathingNode* pLastNode = spPath->GetLastNode();
        if (pLastNode && (spPath->bIncompletePath ||
                          spPath->iLastLoadedVirtualNodeIndex !=
                              static_cast<int>(spPath->VirtualPathingNodes.QSize()) - 1 ||
                          pLastNode->IsTeleportDoorNode() || spPath->bRequestGoalUnused ||
                          (spRequest->Goal.Location.uiFlags & 2u) > 0u))
        {
            arRetGoal = pLastNode->Location.Location;
            arfRetRadius = 10.0f;
        }
        else
        {
            const BSPathingRequest* pRequest = spRequest.GetPtr();
            const BSPathingSolution* pPath = spPath.GetPtr();
            arRetGoal = pRequest->Goal.Location.Location;
            arfRetRadius = pPath->fGoalRadius >= 0.0f ? pPath->fGoalRadius : pRequest->Goal.fGoalRadius;
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_142505cd0

// @f4 0x142505e40
namespace f4m_142505e40 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

struct BSPathingNode {
    bool IsTeleportDoorNode() const;

    uint64_t data[9];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t size() const { return BSTArrayBase::size; }
    bool empty() const { return BSTArrayBase::size == 0; }
    const T* data() const { return static_cast<const T*>(Allocator::data); }
    const T& operator[](uint32_t index) const { return data()[index]; }
};

class BSPathingSolution {
public:
    const BSPathingNode* GetLastNode() const {
        uint32_t count = Nodes.size();
        if (count == 0) {
            return 0;
        }
        return &Nodes[count - 1];
    }

    uint64_t pad00[16];
    uint32_t uiSimplePathCount;
    uint32_t pad84;
    uint32_t pad88;
    uint32_t uiCurrentNodeIndex;
    BSTArray<BSPathingNode> Nodes;
    uint32_t padA8;
    bool bHasGoalAngle;
};

class BSPathingRequest {
public:
    bool HasGoalAngle() const {
        return (ucFlags & 0x0c) != 0;
    }

    uint8_t pad00[0x83];
    uint8_t ucFlags;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;

    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    uint64_t pad08[2];
};

class IMovementPlannerAgent {
public:
    virtual ~IMovementPlannerAgent();
};

class IMovementPathManagerAgent {
public:
    virtual ~IMovementPathManagerAgent();
};

class IMovementQueryPathFollowing {
public:
    virtual ~IMovementQueryPathFollowing();
    virtual bool HasCurrentGoalAngle() const = 0;
};

class IMovementSetPathFollowing {
public:
    virtual ~IMovementSetPathFollowing();
};

class IMovementPlayIdleResult {
public:
    virtual ~IMovementPlayIdleResult();
};

class IMovementHandlerAgent {
public:
    virtual ~IMovementHandlerAgent();
};

class IMovementTweenerAgent {
public:
    virtual ~IMovementTweenerAgent();
};

class MovementAgentPathFollowerStandard
    : public MovementAgent,
      public IMovementPlannerAgent,
      public IMovementPathManagerAgent,
      public IMovementQueryPathFollowing,
      public IMovementSetPathFollowing,
      public IMovementPlayIdleResult,
      public IMovementHandlerAgent,
      public IMovementTweenerAgent {
public:
    enum PATH_FOLLOWER_STATE {
        kState0 = 0,
        kState1 = 1,
        kState2 = 2,
        kState3 = 3,
        kState4 = 4,
        kState5 = 5,
        kState6 = 6,
        kState7 = 7,
        kState8 = 8,
        kState9 = 9,
        kState10 = 10,
        kState11 = 11,
        kState12 = 12,
        kState13 = 13,
        kState14 = 14,
        kState15 = 15,
        kState16 = 16,
        kState17 = 17
    };

    virtual bool HasCurrentGoalAngle() const;

    static bool IsFollowingPathState(PATH_FOLLOWER_STATE state) {
        return state == kState1 || state == kState2 || state == kState3 || state == kState4 ||
               state == kState6 || state == kState7 || state == kState8 || state == kState13 ||
               state == kState15 || state == kState16 || state == kState17;
    }

    bool HasCurrentPath() const {
        return IsFollowingPathState(eState) && spPath && !spPath->Nodes.empty();
    }

    uint64_t statesAndFunctors[41];
    void* pRegisterInterface;
    mutable BSReadWriteLock Lock;
    PATH_FOLLOWER_STATE eState;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spPath;
};

// src: PC_PDB_2019 0x142505e40
bool MovementAgentPathFollowerStandard::HasCurrentGoalAngle() const {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autoLock(Lock);

    bool bHasGoalAngle = false;
    if (HasCurrentPath()) {
        const BSPathingNode* pLastNode = spPath->GetLastNode();
        if (pLastNode && (spPath->bHasGoalAngle || (spPath->uiCurrentNodeIndex != spPath->uiSimplePathCount - 1 && pLastNode->IsTeleportDoorNode()))) {
            bHasGoalAngle = true;
        } else {
            bHasGoalAngle = false;
        }
    }
    if (!bHasGoalAngle && spRequest) {
        bHasGoalAngle = spRequest->HasGoalAngle();
    }
    return bHasGoalAngle;
}
}   // namespace f4m_142505e40

// @f4 0x142505ff0
namespace f4m_142505ff0 {
extern "C" {
void FUN_141b10930(void*);
void FUN_141b10bf0(void*);
void FUN_14249e9d0(const void*, float, float, float&, void*);
bool FUN_14249e0b0(const void*, float, void*);
}

struct BSReadWriteLock {
    uint32_t writerThread;
    volatile uint32_t lock;
};

struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) { FUN_141b10930(lock); }
    ~BSAutoReadLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct SpeedProvider {
    virtual ~SpeedProvider();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual float GetSpeed();
};

struct PathingData {
    uint8_t m00[0xa0];
    uint32_t sizeA0;
};

struct PathingOwner {
    uint8_t m00[0x168];
    float dist168;
    uint8_t m16c[12];
    BSReadWriteLock lock178;
    uint32_t state180;
    uint8_t m184[12];
    PathingData* path190;
    SpeedProvider* GetSpeedProvider() const { return *(SpeedProvider* const*)((const char*)this - 0x18); }
};

// src: PC_PDB_2019 0x142505ff0
bool fn_142505ff0(const PathingOwner* self, float afTime, void* arPos, void* arTan) {
    BSAutoReadLock guard((BSReadWriteLock*)&self->lock178);
    bool res = false;
    uint32_t s = self->state180;
    if ((s == 1 || s == 2 || s == 3 || s == 4 || s == 6 || s == 7 || s == 8 || s == 13 || s == 15 || s == 16 || s == 17)
        && self->path190 && self->path190->sizeA0) {
        float d = self->GetSpeedProvider()->GetSpeed() * afTime;
        float dist = self->dist168;
        FUN_14249e9d0(self->path190, dist, d, dist, arPos);
        res = FUN_14249e0b0(self->path190, dist, arTan);
    }
    return res;
}
}   // namespace f4m_142505ff0
