#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSNonReentrantSpinLock.h"
#include <intrin.h>

extern "C"
{
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
}

struct SpinCounter
{
    unsigned int uiSpins;
};

inline void BSSpinLock::Lock(const char*)
{
    const unsigned long dwThreadId = GetCurrentThreadId();
    if (owningThread == dwThreadId)
    {
        _InterlockedIncrement((long*)&lockCount);
    }
    else
    {
        SpinCounter spinCounter;
        spinCounter.uiSpins = 0;
        while (_InterlockedCompareExchange((long*)&lockCount, 1, 0) != 0)
        {
            if (spinCounter.uiSpins < 10000)
            {
                ++spinCounter.uiSpins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        owningThread = dwThreadId;
        _mm_mfence();
    }
}

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    long uiRefCount; // 0x08
};

struct GraphManagerHandle
{
    BSAnimationGraphManager* pPtr;
};

struct LipSynchHandle
{
    void* pEntry; // 0x00
};

struct NMFM_InternalInstanceData
{
    NMFM_InternalInstanceData* pNext; // 0x00
    GraphManagerHandle spGraphManager; // 0x08
    float* pChannelData; // 0x10
    void* pChannelNames; // 0x18
    LipSynchHandle hAnim; // 0x20
};

struct BSResourceEntryQueue
{
    BSNonReentrantSpinLock lock;
    void* pHead;
    void** ppTail;
};

struct BSResourceEntryBucketQueue
{
    BSResourceEntryQueue buckets[2];
    volatile unsigned int uiStep;
};

struct LipSynchEntryDB
{
    char unknown000[0x2700];
    BSResourceEntryBucketQueue releaseQueue; // 0x2700
};

extern LipSynchEntryDB* DAT_1458d0790;
extern NMFM_InternalInstanceData* DAT_145a5e410;
extern NMFM_InternalInstanceData* DAT_145a5e418;
extern unsigned char DAT_145a5e430[];
extern unsigned char DAT_145a5f430[];
extern BSSpinLock DAT_145a5f438;

void FUN_1409c5210(NMFM_InternalInstanceData* pInstanceData);
bool FUN_141b6e100(void* pEntry);
void FUN_140011ed0(BSResourceEntryQueue* pQueue, void* pEntry);

namespace
{
// src: PC_PDB_2019 0x1409c4ca0
void ReleaseInternalHandleData()
{
    for (NMFM_InternalInstanceData* pInstanceData = DAT_145a5e410; DAT_145a5e410 != nullptr; pInstanceData = DAT_145a5e410)
    {
        DAT_145a5f438.Lock();

        NMFM_InternalInstanceData* pPrevious = nullptr;
        for (NMFM_InternalInstanceData* pCurrent = DAT_145a5e410; pCurrent != nullptr; pPrevious = pCurrent, pCurrent = pCurrent->pNext)
        {
            if (pCurrent == pInstanceData)
            {
                if (pCurrent == DAT_145a5e410)
                    DAT_145a5e410 = DAT_145a5e410->pNext;
                else
                    pPrevious->pNext = pCurrent->pNext;
                break;
            }
        }

        if (pInstanceData < reinterpret_cast<NMFM_InternalInstanceData*>(DAT_145a5e430) || pInstanceData >= reinterpret_cast<NMFM_InternalInstanceData*>(DAT_145a5f430))
        {
            if (pInstanceData != nullptr)
            {
                FUN_1409c5210(pInstanceData);
                MemoryManager::Instance().Deallocate(pInstanceData, false);
            }
        }
        else
        {
            void* pEntry = pInstanceData->hAnim.pEntry;
            if (pEntry != nullptr)
            {
                pInstanceData->hAnim.pEntry = nullptr;
                LipSynchEntryDB* pEntryDB = DAT_1458d0790;
                if (FUN_141b6e100(pEntry))
                {
                    BSResourceEntryBucketQueue* pBucketQueue = &pEntryDB->releaseQueue;
                    uint32_t uiNextStep = pBucketQueue->uiStep + 1;
                    FUN_140011ed0(&pBucketQueue->buckets[static_cast<size_t>(uiNextStep) & 1], pEntry);
                }
            }

            GraphManagerHandle& spGraphManager = pInstanceData->spGraphManager;
            pInstanceData->pNext = DAT_145a5e418;
            BSAnimationGraphManager* pGraphManager = spGraphManager.pPtr;
            if (pGraphManager != nullptr)
            {
                spGraphManager.pPtr = nullptr;
                if (_InterlockedDecrement(&pGraphManager->uiRefCount) == 0)
                    delete pGraphManager;
            }
            DAT_145a5e418 = pInstanceData;
        }

        DAT_145a5f438.Unlock();
    }
}
}
