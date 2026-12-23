// src/f4staging/f4blk_140cc0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140cc68b0
namespace f4m_140cc68b0 {
struct RADIO_DATA
{
    float fRadioStation;
    float fMinWeakSignalRange;
    float fMaxWeakSignalRange;
    bool bIgnoreDistanceCheck;
};

struct ReceiverData;

struct PipboyRadioFlagHolder
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint8_t uiFlags;
};

struct PipboyRadioManager
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0;
    PipboyRadioFlagHolder* pHolder;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
public:
    void Deallocate(void* apMemory, bool abAligned);
    friend inline void FreeGameMemory(void* apMemory);
};

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern float DAT_143789548;
extern float DAT_1437895c0;
extern float DAT_142c48d60;
extern ReceiverData* DAT_145a6be30;
extern PipboyRadioManager* DAT_145aa4388;

inline void FreeGameMemory(void* apMemory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Deallocate(apMemory, false);
}

class TeleportPath
{
public:
    uint64_t unk00;
    float ComputeLength();
};

class BSPathingRequest
{
public:
    virtual void DeleteThis(unsigned int flags);

    volatile long uiRefCount;
    uint32_t pad0c;
    uint64_t unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    TeleportPath Path;

    inline void IncRef()
    {
        _InterlockedIncrement(&uiRefCount);
    }

    inline void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteThis(1);
    }
};

class BSPathingSolution
{
public:
    volatile long uiRefCount;

    ~BSPathingSolution();

    inline void IncRef()
    {
        _InterlockedIncrement(&uiRefCount);
    }

    inline void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
        {
            this->~BSPathingSolution();
            FreeGameMemory(this);
        }
    }
};

class BSActorPathingMessageQueue;
void* FUN_14000da30(BSActorPathingMessageQueue* apQueue, unsigned int auiFlags);

class BSActorPathingMessage;

class BSActorPathingMessageQueue
{
public:
    volatile long uiRefCount;

    bool TryPop(BSActorPathingMessage& arMessage);

    inline void IncRef()
    {
        _InterlockedIncrement(&uiRefCount);
    }

    inline void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            FUN_14000da30(this, 1);
    }
};

template <class T>
class BSTSmartPointer
{
public:
    T* pObject;

    inline BSTSmartPointer() : pObject(0) {}
    inline BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    inline BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    inline ~BSTSmartPointer()
    {
        if (pObject)
            pObject->DecRef();
    }

    inline BSTSmartPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            T* pOld = pObject;
            if (apObject)
                apObject->IncRef();
            pObject = apObject;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }

    inline T* operator->() const { return pObject; }
    inline operator T*() const { return pObject; }
};

class BSActorPathingMessage
{
public:
    uint32_t eType;
    uint32_t pad04;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;

    BSActorPathingMessage();
    inline ~BSActorPathingMessage() {}
};

struct RangeInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSTSmartPointer<BSActorPathingMessageQueue> spQueue;
    uint64_t unk20;
    float fDistance;
    float fSignalLevel;
    float fTimer;
    uint32_t unk34;
    uint32_t unk38;
    uint16_t unk3c;
    bool bInRange;
    bool bPrevInRange;
};

float FUN_140cc5dd0(float afDistance, float afMinRange, float afMaxRange);

// src: PC_PDB_2019 0x140cc68b0
bool CheckForDeferredTeleportDoorDistanceResults(const ReceiverData* const apReceiverDataC, const RADIO_DATA& arRadioData, RangeInfo* apCurrRange)
{
    bool bResult = false;
    if (apCurrRange && apCurrRange->spQueue)
    {
        BSActorPathingMessage resultMsg;
        if (apCurrRange->spQueue->TryPop(resultMsg))
        {
            apCurrRange->fTimer = DAT_143789548;
            BSTSmartPointer<BSPathingRequest> spRequest(resultMsg.spRequest);
            if (resultMsg.eType == 0 && spRequest)
            {
                float fDist = spRequest->Path.ComputeLength();
                if (apReceiverDataC == DAT_145a6be30)
                {
                    PipboyRadioManager* pMgr = DAT_145aa4388;
                    if (pMgr && pMgr->pHolder && (pMgr->pHolder->uiFlags & 1))
                    {
                        if (apCurrRange->bPrevInRange && fDist > arRadioData.fMaxWeakSignalRange)
                        {
                            fDist = arRadioData.fMaxWeakSignalRange - DAT_142c48d60;
                        }
                        else if (!apCurrRange->bPrevInRange && !(fDist > arRadioData.fMaxWeakSignalRange))
                        {
                            fDist = arRadioData.fMaxWeakSignalRange + DAT_142c48d60;
                        }
                    }
                }
                apCurrRange->fDistance = fDist;
                apCurrRange->fSignalLevel = FUN_140cc5dd0(fDist, arRadioData.fMinWeakSignalRange, arRadioData.fMaxWeakSignalRange);
                bResult = true;
                apCurrRange->bInRange = !(fDist > arRadioData.fMaxWeakSignalRange);
            }
            else
            {
                apCurrRange->fTimer *= DAT_1437895c0;
            }

            spRequest = 0;
            resultMsg.spRequest = 0;
            resultMsg.spSolution = 0;
            apCurrRange->spQueue = 0;
        }
    }
    return bResult;
}
}   // namespace f4m_140cc68b0
