// src/f4staging/f4blk_140750000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>

// @f4 0x140757d30
namespace f4m_140757d30 {
class BSPathManager;
class BSReadWriteLock;
class NavMeshObstacleManager;
class BSPathManager {
public:
    static BSPathManager * QInstance();
    void RequestPause();
    bool QPaused();
    void Resume();
};
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};
class NavMeshObstacleManager {
public:
    void Update();
private:
    void ProcessLostCollisionObjects();
    void ProcessNewReferences();
    void ProcessRemovedReferences();
    void ProcessActivatedObstacles();
    void ProcessDeactivatedObstacles();
    void ProcessAllObstacles();
    void ProcessAllClosedDoors();
    void ProcessMovingReferences();
    void QueueTasks();
    bool SwapNavmeshes();
    bool DeleteCurrentTasks();
    void ProcessOpenDoors();
    void ProcessClosedDoors();
    void ProcessRemovedDoors();
    unsigned int GetBackgroundTaskCount();
    unsigned int GetProcessedTaskCount();
};

extern uint8_t DAT_145a06010;
extern float DAT_145b5b6d0;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140757d30
void NavMeshObstacleManager::Update()
{
    uint8_t *self = (uint8_t *)this;
    uint32_t v5;
    uint32_t v6;

    MemoryContextScope ctx0(0x4b);
    ((BSReadWriteLock *)((uint8_t *)&DAT_145a06010))->LockForWrite();
    *(float *)(self + 0x2b0) = *(float *)(self + 0x2b0) - DAT_145b5b6d0;
    switch (*(int *)(self + 0x2a8)) {
    case 3:
        if (self[0x2ac] != 0) {
            ((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->Resume();
            self[0x2ac] = 0;
        }
        break;
    case 2:
        if (((NavMeshObstacleManager *)(self))->GetBackgroundTaskCount() != 0) {
            v5 = ((NavMeshObstacleManager *)(self))->GetProcessedTaskCount();
            v6 = ((NavMeshObstacleManager *)(self))->GetBackgroundTaskCount();
            if (v5 != v6) break;
            if (self[0x2ac] == 0) {
                ((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->RequestPause();
                self[0x2ac] = 1;
            }
            if (!((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->QPaused()) break;
            ((NavMeshObstacleManager *)(self))->SwapNavmeshes();
            ((NavMeshObstacleManager *)(self))->DeleteCurrentTasks();
            if (self[0x2ac] != 0) {
                ((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->Resume();
                self[0x2ac] = 0;
            }
        } else {
            ((NavMeshObstacleManager *)(self))->QueueTasks();
            if (((NavMeshObstacleManager *)(self))->GetBackgroundTaskCount() == 0) {
                *(uint32_t *)(self + 0x2a8) = 3;
            }
        }
        break;
    case 1:
        if (((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->QPaused()) {
            ((NavMeshObstacleManager *)(self))->GetProcessedTaskCount();
            if (((NavMeshObstacleManager *)(self))->GetBackgroundTaskCount() != 0) {
                ((NavMeshObstacleManager *)(self))->SwapNavmeshes();
                ((NavMeshObstacleManager *)(self))->DeleteCurrentTasks();
            }
            ((NavMeshObstacleManager *)(self))->QueueTasks();
            if (self[0x2ac] != 0) {
                ((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->Resume();
                self[0x2ac] = 0;
            }
            *(uint32_t *)(self + 0x2a8) = 0;
            *(uint32_t *)(self + 0x2b0) = 0x3f000000;
        }
        break;
    case 0:
        ((NavMeshObstacleManager *)(self))->ProcessLostCollisionObjects();
        ((NavMeshObstacleManager *)(self))->ProcessRemovedReferences();
        ((NavMeshObstacleManager *)(self))->ProcessNewReferences();
        ((NavMeshObstacleManager *)(self))->ProcessOpenDoors();
        ((NavMeshObstacleManager *)(self))->ProcessClosedDoors();
        ((NavMeshObstacleManager *)(self))->ProcessRemovedDoors();
        if (self[1] != 0) {
            ((NavMeshObstacleManager *)(self))->ProcessAllObstacles();
            ((NavMeshObstacleManager *)(self))->ProcessAllClosedDoors();
            self[1] = 0;
        } else {
            ((NavMeshObstacleManager *)(self))->ProcessDeactivatedObstacles();
            ((NavMeshObstacleManager *)(self))->ProcessActivatedObstacles();
        }
        ((NavMeshObstacleManager *)(self))->ProcessMovingReferences();
        v5 = ((NavMeshObstacleManager *)(self))->GetProcessedTaskCount();
        v6 = ((NavMeshObstacleManager *)(self))->GetBackgroundTaskCount();
        if ((int)(*(uint32_t *)(self + 0x24c) - *(uint32_t *)(self + 0x250)) != 0) {
            if (v6 != 0) goto chk;
            goto ready;
        } else {
            if (v6 == 0) break;
        }
    chk:
        if (v6 != v5) break;
    ready:
        if (0.0f >= *(float *)(self + 0x2b0)) {
            if (self[0x2ac] == 0) {
                ((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->RequestPause();
                self[0x2ac] = 1;
            }
            *(uint32_t *)(self + 0x2a8) = 1;
        }
        break;
    }
    ((BSReadWriteLock *)((uint8_t *)&DAT_145a06010))->UnlockWrite();
}
}   // namespace f4m_140757d30

// @f4 0x140757fe0
namespace f4m_140757fe0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = DAT_146a8c9c0;
        DAT_146a8c9c0 = aiContext;
    }
    ~MemoryContextScope() { DAT_146a8c9c0 = iPrevious; }

    int32_t iPrevious;
};

// Counts the turns of a wait loop: yields the time slice for the first 10000 turns, then sleeps 1 ms per turn
struct BSSpinCount {
    BSSpinCount() : uiCount(0) {}
    void Yield()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    uint32_t uiCount;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

extern BSReadWriteLock DAT_145a06010;

class BSPathManager;

extern uint32_t DAT_1458cd0c8;
extern BSPathManager DAT_1458cd0a8;
void FUN_142b51850();

class BSPathManager {
public:
    BSPathManager();

    // Q14: the function-local static "instance" written out by hand, because the shared symbol map has no names for
    // it or its guard yet
    static BSPathManager* QInstance()
    {
        if (!(DAT_1458cd0c8 & 1)) {
            DAT_1458cd0c8 |= 1;
            new (&DAT_1458cd0a8) BSPathManager;
            atexit(FUN_142b51850);
        }
        return &DAT_1458cd0a8;
    }

    void Pause();
    void Resume();

    void* pImpl;
    __int64 iStartTime;
    __int64 iTimeLimit;
    bool bUnk18;
    bool bUnk19;
};

struct Unk40 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

struct Unk200 {
    Unk40 unk000;
    Unk40 unk040;
    Unk40 unk080;
    Unk40 unk0C0;
    Unk40 unk100;
    Unk40 unk140;
    Unk40 unk180;
    Unk40 unk1C0;
};

class NavMeshObstacleManager {
public:
    enum OBSTACLE_MANAGER_BACKGROUND_STATE {
        kIdle
    };

    void ForceUpdateAllObstacles();

private:
    void ProcessNewReferences();
    void ProcessRemovedReferences();
    void ProcessAllObstacles();
    void ProcessMovingReferences();
    void QueueTasks();
    bool SwapNavmeshes();
    bool DeleteCurrentTasks();
    void ProcessOpenDoors();
    void ProcessClosedDoors();
    void ProcessRemovedDoors();
    uint32_t GetBackgroundTaskCount();
    uint32_t GetProcessedTaskCount();

    // Blocks until the background tasks have all been processed
    __forceinline void WaitForTasks()
    {
        BSSpinCount spin;
        while (GetProcessedTaskCount() != GetBackgroundTaskCount())
            spin.Yield();
    }

    // Queues the pending tasks, waits for them and swaps in their results
    __forceinline void FlushTasks()
    {
        QueueTasks();
        uint32_t uiProcessed = GetProcessedTaskCount();
        BSSpinCount spin;
        while (uiProcessed != GetBackgroundTaskCount()) {
            spin.Yield();
            uiProcessed = GetProcessedTaskCount();
        }
        SwapNavmeshes();
        DeleteCurrentTasks();
    }

    Unk200 unk000;
    Unk40 unk200;
    Unk40 unk240;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    OBSTACLE_MANAGER_BACKGROUND_STATE eState;
    bool bRequestedPathManagerPause;
    float fTimeToNextSwap;
};

// src: PC_PDB_2019 0x140757fe0
void NavMeshObstacleManager::ForceUpdateAllObstacles()
{
    MemoryContextScope scope(0x4b);
    BSAutoWriteLock lock(DAT_145a06010);
    WaitForTasks();
    BSPathManager::QInstance()->Pause();
    SwapNavmeshes();
    DeleteCurrentTasks();
    FlushTasks();
    ProcessRemovedReferences();
    ProcessNewReferences();
    ProcessAllObstacles();
    ProcessMovingReferences();
    ProcessOpenDoors();
    ProcessClosedDoors();
    ProcessRemovedDoors();
    FlushTasks();
    if (bRequestedPathManagerPause) {
        BSPathManager::QInstance()->Resume();
        bRequestedPathManagerPause = false;
    }
    eState = kIdle;
    fTimeToNextSwap = 0.5f;
    BSPathManager::QInstance()->Resume();
}
}   // namespace f4m_140757fe0
