// src/f4staging/f4blk_141460000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x14146d2a0
namespace f4m_14146d2a0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;

class BSIntrusiveRefCounted {
public:
    volatile uint32_t uiRefCount;
};

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t aOffset, int aSeekMode) const;
    virtual int Read(uint64_t aNumBytes, void* apBytes) const;

    void* upStreamBuffer;
    bool UseStreamBuffer;
};

template <class T>
inline bool ReadValue(const BSStorage& aStorage, T& arValue)
{
    __declspec(align(8)) T value;
    int iError = aStorage.Read(sizeof(T), &value);
    if (iError == 0)
        arValue = value;
    return iError == 0;
}

namespace BSScript {
class IVMSaveLoadInterface;
class IVirtualMachine;
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Manager>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class GreaterThanOperator {
};

class BSTDefaultBinaryHeap {
};

template <class T, class Compare, class Heap>
class BSTPriorityQueue {
public:
    T* pData;
    uint32_t uiCapacity;
    uint32_t uiSize;
    uint64_t unk10;
};

class GameVM {
public:
    unsigned int GetCurrentVMTime() const;
    unsigned int GetCurrentVMMenuModeTime() const;
    unsigned int GetCurrentVMGameTime() const;
};

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

namespace GameScript {
namespace Internal {
class ScriptTimer;
}

// Q14: the timer lock is taken the way the game's code has it here, written out (the shared header's Lock is a call)
inline void LockTimers(BSSpinLock& lock)
{
    DWORD id = GetCurrentThreadId();
    if (lock.owningThread == id) {
        InterlockedIncrement(&lock.lockCount);
    } else {
        uint32_t spins = 0;
        while (InterlockedCompareExchange(&lock.lockCount, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        lock.owningThread = id;
        _mm_mfence();
    }
}

class TimerEventHandler {
public:
    struct WaitingTimer {
        uint64_t unk00;
        uint64_t unk08;
    };
    struct ScriptTimerCompare {
    };
    typedef BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer>, BSTDefaultBinaryHeap> WaitQueue;
    typedef BSTPriorityQueue<BSTSmartPointer<Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>, ScriptTimerCompare, BSTDefaultBinaryHeap> TimerQueueType;

    bool LoadGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSStorage& aStorage, bool& arDataValid);

private:
    bool LoadWaitingTimer(const BSStorage& aStorage, unsigned int auiCurrentTime, unsigned int auiMaxTime, WaitQueue& arQueue);
    bool LoadTimer(const BSStorage& aStorage, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, unsigned int auiCurrentTime, unsigned int auiMaxTime, TimerQueueType& arQueue, bool& arDataValid);

public:
    void* unk00;
    uint64_t unk08;
    GameVM& rGameVM;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    BSSpinLock WaitTimerLock;
    WaitQueue WaitingTimers;
    WaitQueue MenuModeWaitingTimers;
    WaitQueue GameTimeWaitingTimers;
    BSSpinLock TimerLock;
    TimerQueueType TimerQueue;
    TimerQueueType TimerGameTimeQueue;
};

// src: PC_PDB_2019 0x14146d2a0
bool TimerEventHandler::LoadGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSStorage& aStorage, bool& arDataValid)
{
    AutoMemContext kMemContext(0x12);
    unsigned int uiCurrentTime = rGameVM.GetCurrentVMTime();
    unsigned int uiMenuModeTime = rGameVM.GetCurrentVMMenuModeTime();
    unsigned int uiGameTime = rGameVM.GetCurrentVMGameTime();
    bool bResult;
    {
        BSAutoLock<BSSpinLock> kLock(WaitTimerLock);
        unsigned int uiCount = 0;
        bResult = ReadValue(aStorage, uiCount);
        for (unsigned int i = 0; i < uiCount && bResult; ++i)
            bResult = LoadWaitingTimer(aStorage, uiCurrentTime, 86400000, WaitingTimers);
        if (bResult) {
            bResult = ReadValue(aStorage, uiCount);
            for (unsigned int i = 0; i < uiCount && bResult; ++i)
                bResult = LoadWaitingTimer(aStorage, uiMenuModeTime, 86400000, MenuModeWaitingTimers);
        }
        if (bResult) {
            bResult = ReadValue(aStorage, uiCount);
            for (unsigned int i = 0; i < uiCount && bResult; ++i)
                bResult = LoadWaitingTimer(aStorage, uiGameTime, 0, GameTimeWaitingTimers);
        }
    }
    if (bResult) {
        LockTimers(TimerLock);
        unsigned int uiCount = 0;
        bResult = ReadValue(aStorage, uiCount);
        for (unsigned int i = 0; i < uiCount && bResult; ++i)
            bResult = LoadTimer(aStorage, aSaveLoadInterface, uiCurrentTime, 86400000, TimerQueue, arDataValid);
        TimerLock.Unlock();
    }
    if (bResult) {
        LockTimers(TimerLock);
        unsigned int uiCount = 0;
        bResult = ReadValue(aStorage, uiCount);
        for (unsigned int i = 0; i < uiCount && bResult; ++i)
            bResult = LoadTimer(aStorage, aSaveLoadInterface, uiGameTime, 0, TimerGameTimeQueue, arDataValid);
        TimerLock.Unlock();
    }
    return bResult;
}
}
}   // namespace f4m_14146d2a0

// @f4 0x14146df10
namespace f4m_14146df10 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_14146df10
{
    explicit ScopedMemoryContext_14146df10(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14146df10() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

namespace BSScript { class Object; }

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct RemoveTimerItemWithObjectFunctor_14146df10
{
    BSScript::Object* object;
};

void FUN_141470900(void* queue, RemoveTimerItemWithObjectFunctor_14146df10* functor);

namespace GameScript {

class TimerEventHandler
{
public:
    void CancelAllTimers(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject);

    char pad00[0x70];
    BSSpinLock TimerLock;                   // 0x70
    char TimerQueue[0x18];                  // 0x78
};

// src: PC_PDB_2019 0x14146df10
void TimerEventHandler::CancelAllTimers(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject)
{
    if (apObject.pPtr) {
        ScopedMemoryContext_14146df10 memoryContext(0x12);
        BSAutoLock<BSSpinLock> guard(TimerLock);
        RemoveTimerItemWithObjectFunctor_14146df10 kfunctor = { apObject.pPtr };
        FUN_141470900(TimerQueue, &kfunctor);
    }
}

}
}   // namespace f4m_14146df10
