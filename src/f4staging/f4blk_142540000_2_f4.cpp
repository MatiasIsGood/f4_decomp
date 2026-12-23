// src/f4staging/f4blk_142540000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSReadWriteLock.h"
#include "MemoryManager.h"

// @f4 0x142542f70
namespace f4m_142542f70 {
void FUN_141b109b0(BSReadWriteLock* apLock);
void FUN_141b10c00(BSReadWriteLock* apLock);

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { FUN_141b109b0(pLock); }
    ~BSAutoWriteLock() { if (pLock) FUN_141b10c00(pLock); }

    BSReadWriteLock* pLock;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();

    void DecRef() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0)
            delete this;
    }

    unsigned int uiRefCount;
};

class BSPathingSolution;
void FUN_14249c4f0(BSPathingSolution* apSolution);

class BSPathingSolution {
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void DecRef() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0) {
            FUN_14249c4f0(this);
            operator delete(this);
        }
    }

    unsigned int uiRefCount;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* apNew) {
        if (pPtr != apNew) {
            T* pOld = pPtr;
            pPtr = apNew;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }

    T* pPtr;
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    void* pUnknown08;
    void* pUnknown10;
};

class IMovementPlannerAgent { public: virtual ~IMovementPlannerAgent(); };
class IMovementPathManagerAgent { public: virtual ~IMovementPathManagerAgent(); };
class IMovementQueryPathFollowing { public: virtual ~IMovementQueryPathFollowing(); };

class IMovementSetPathFollowing {
public:
    enum STOP_MOVING_PREFERENCE { kStopNow = 0 };
    enum STOP_MOVING_RESULT { kNotStopped = 0, kStopping = 1, kStopped = 2 };

    virtual ~IMovementSetPathFollowing();
    virtual STOP_MOVING_RESULT StopMoving(STOP_MOVING_PREFERENCE aePreference) = 0;
};

class MovementAgentPathFollowerVirtual : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent,
                                         public IMovementQueryPathFollowing, public IMovementSetPathFollowing {
public:
    enum PATH_FOLLOWER_STATE { kState0, kState1, kState2, kStateStopped };

    // src: PDB signature
    virtual STOP_MOVING_RESULT StopMoving(STOP_MOVING_PREFERENCE aePreference);

    BSReadWriteLock Lock;
    PATH_FOLLOWER_STATE eState;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spPath;
    void* pRegisterInterface;
};

IMovementSetPathFollowing::STOP_MOVING_RESULT MovementAgentPathFollowerVirtual::StopMoving(STOP_MOVING_PREFERENCE aePreference)
{
    BSAutoWriteLock kLock(&Lock);
    STOP_MOVING_RESULT eResult = kNotStopped;
    if (aePreference == kStopNow) {
        eState = kStateStopped;
        spRequest = 0;
        spPath = 0;
        eResult = kStopped;
    }
    return eResult;
}
}   // namespace f4m_142542f70
