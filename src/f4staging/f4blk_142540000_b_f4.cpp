// src/f4staging/f4blk_142540000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14254b210
namespace f4m_14254b210 {
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingDoor;
class BSPathingLockData;
class BSPathingSolution;
class IMovementControllerRegisterInterface;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer();

    T* pPtr;   // 0x0
};

// src: PC_PDB_2019 (BSReadWriteLock, bscore/bsreadwritelock.h; uiLock is volatile-qualified in the PDB)
class BSReadWriteLock
{
public:
    BSReadWriteLock();   // 0x141b10910

    unsigned int uiWriterThread;     // 0x0
    volatile unsigned int uiLock;    // 0x4
};

// src: PC_PDB_2019 (BSPathingLocation, bspathfinding/bspathinglocation.h, 0x30)
class BSPathingLocation
{
public:
    BSPathingLocation();   // 0x142488da0

    NiPoint3 Location;                                                    // 0x00
    const BSNavmeshInfo* pNavMesh;                                        // 0x10
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;  // 0x18
    BSTSmartPointer<BSPathingCell> spCell;                                // 0x20
    unsigned short usTriangle;                                            // 0x28
    unsigned char uiFlags;                                                // 0x2a
    unsigned char uiClientData;                                           // 0x2b
};

// src: PC_PDB_2019 (MovementAvoidBoxQuery, 0x40); member names after the location: reasoned
class MovementAvoidBoxQuery
{
public:
    MovementAvoidBoxQuery() : fMaxX(FLT_MAX), fMaxY(FLT_MAX), fMaxZ(FLT_MAX) {}

    BSPathingLocation Location;   // 0x00
    float fMaxX;                  // 0x30
    float fMaxY;                  // 0x34
    float fMaxZ;                  // 0x38
};

// src: PC_PDB_2019 (MovementAvoidBoxResultSignal, 0x18; Set 0x142531d00); member names reasoned
class MovementAvoidBoxResultSignal
{
public:
    enum RESULT_TYPE
    {
        RT_NONE = -1   // src: reasoned name
    };

    // src: PC_PDB_2019 (MovementAvoidBoxResultSignal::Result)
    struct Result
    {
        Result() : eResult(RT_NONE) {}

        RESULT_TYPE eResult;          // 0x00
        BSTSmartPointer<void> spData; // 0x08
    };

    MovementAvoidBoxResultSignal() : iState(0) {}

    Result kResult;         // 0x00
    volatile long iState;   // 0x10; Set (0x142531d00) works on it with lock cmpxchg / xchg. volatile: no PDB citation found yet
};

// src: PC_PDB_2019 (MovementAgent, 0x18)
class MovementAgent
{
public:
    virtual ~MovementAgent();

    unsigned int uiAgentData[4];   // 0x08
};

// src: PC_PDB_2019 (IMovementPathManagerAgent)
struct IMovementPathManagerAgent
{
    virtual ~IMovementPathManagerAgent();
};

// src: PC_PDB_2019 (MovementPathManagerAgent, 0x20)
class MovementPathManagerAgent : public MovementAgent, public IMovementPathManagerAgent
{
public:
    MovementPathManagerAgent();   // 0x1424fee40
};

// src: PC_PDB_2019 (MovementPathManagerAgentAvoidBox, 0xb8)
class MovementPathManagerAgentAvoidBox : public MovementPathManagerAgent
{
public:
    enum STATE
    {
        S_NONE = 0   // src: reasoned name
    };

    MovementPathManagerAgentAvoidBox();
    virtual ~MovementPathManagerAgentAvoidBox();
    virtual void Activate();
    virtual void ClearPath();

    unsigned int MyID;                                           // 0x20
    IMovementControllerRegisterInterface* pRegisterInterface;    // 0x28
    STATE eState;                                                // 0x30
    float fNormalizedDeceleration;                               // 0x34
    MovementAvoidBoxQuery AvoidBoxQuery;                         // 0x38
    MovementAvoidBoxResultSignal AvoidBoxResult;                 // 0x78
    BSReadWriteLock Lock;                                        // 0x90
    BSTSmartPointer<BSPathingDoor> spLastDoor;                   // 0x98
    BSTSmartPointer<BSPathingLockData> spLockData;               // 0xa0
    BSTSmartPointer<BSPathingSolution> spPathingSolution;        // 0xa8
    bool bCanOpenDoors;                                          // 0xb0
};

// src: PC_PDB_2019 0x14254b210
MovementPathManagerAgentAvoidBox::MovementPathManagerAgentAvoidBox()
    : MyID(0)
    , pRegisterInterface(0)
    , eState(S_NONE)
    , fNormalizedDeceleration(0.0f)
{
}
}   // namespace f4m_14254b210

// @f4 0x14254b6d0
namespace f4m_14254b6d0 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pointer, bool aligned);
};

class BSPathingSolution {
public:
    ~BSPathingSolution();
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

    volatile long refCount;
};

#pragma comment(linker, "/alternatename:??1BSPathingSolution@@QEAA@XZ=??1Container14249c4f0@@QEAA@XZ")

class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    volatile long refCount;
};

class MovementAvoidBoxPath {
public:
    virtual ~MovementAvoidBoxPath();
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
    template <class T> static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    ~BSTSmartPointer()
    {
        if (pointer)
            Policy::Release(pointer);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* next = other.pointer;
        T* previous = pointer;
        if (next != previous) {
            if (next)
                Policy::Acquire(next);
            pointer = next;
            if (previous)
                Policy::Release(previous);
        }
        return *this;
    }

    void reset()
    {
        T* previous = pointer;
        if (previous) {
            pointer = nullptr;
            Policy::Release(previous);
        }
    }

private:
    T* pointer;
};

class MovementAvoidBoxResultSignal {
public:
    enum RESULT_TYPE { kNoResult = 0 };

    struct Result {
        RESULT_TYPE type;
        BSTSmartPointer<MovementAvoidBoxPath> path;
    };

    bool TakeResult(Result& output)
    {
        const bool ready = _InterlockedCompareExchange(&signalState, kReading, kComplete) == kComplete;
        if (ready) {
            output = result;
            _InterlockedExchange(&signalState, kEmpty);
        }
        return ready;
    }

private:
    enum { kReading = -1, kEmpty = 0, kComplete = 1 };
    Result result;
    volatile long signalState;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

private:
    unsigned int writerThread;
    volatile unsigned int lockState;
};

template <class T> struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class MovementAvoidBoxManager {
public:
    bool RemoveOperation(unsigned int agentId);
};

extern "C" bool DAT_1438ab6d8;
extern "C" MovementAvoidBoxManager* DAT_145a6bda8;

class MovementAgent {
public:
    virtual ~MovementAgent();

private:
    unsigned int agentFlags;
    const void* movementState;
};

struct IMovementPathManagerAgent {
    virtual ~IMovementPathManagerAgent();
    virtual void ClearPath() = 0;
};

class MovementPathManagerAgent : public MovementAgent, public IMovementPathManagerAgent {
protected:
    unsigned int agentId;
    void* movementController;
};

class MovementPathManagerAgentAvoidBox : public MovementPathManagerAgent {
public:
    virtual void ClearPath();

private:
    enum QueryState { kIdle, kPending };
    QueryState queryState;
    float queryTime;
    unsigned char avoidanceLocation[0x30];
    float stopDistance;
    float stopTime;
    float avoidanceAngle;
    MovementAvoidBoxResultSignal resultSignal;
    BSReadWriteLock pathLock;
    BSTSmartPointer<BSPathingDoor> currentDoor;
    BSTSmartPointer<BSPathingDoor> pendingDoor;
    BSTSmartPointer<BSPathingSolution> alternatePath;
};

// src: PC_PDB_2019 0x14254b6d0
void MovementPathManagerAgentAvoidBox::ClearPath()
{
    if (!DAT_1438ab6d8)
        return;

    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(pathLock);
    if (queryState == kPending) {
        MovementAvoidBoxManager* manager = DAT_145a6bda8;
        if (manager && !manager->RemoveOperation(agentId)) {
            MovementAvoidBoxResultSignal::Result result;
            resultSignal.TakeResult(result);
        }
    }
    queryState = kIdle;
    currentDoor.reset();
    alternatePath.reset();
}
}   // namespace f4m_14254b6d0
