// src/f4staging/f4blk_1405f0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1405fb980
namespace f4m_1405fb980 {
template<class T> struct BSTSmartPointerIntrusiveRefCount {};

class BSIntrusiveRefCounted {
public:
    long uiRefCount;   // PDB: unsigned int; long for the _Interlocked intrinsics
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
};

class BSPathingSolution : public BSIntrusiveRefCounted {
};
extern void FUN_14249c4f0(BSPathingSolution *);   // BSPathingSolution destructor body (not in the PDB mapping)

class TeleportPath {
public:
    char pathData[0x50];
    TeleportPath &operator=(const TeleportPath &aPath);
};

// The request the quest target queued: the listing copies its TeleportPath from +0x140, past the 0x140-byte
// BSPathingRequest base.
class QuestPathingRequest : public BSPathingRequest {
public:
    char requestData[0x130];
    TeleportPath Path;   // 0x140
};

template<class T, template<class> class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

template<> class BSTSmartPointer<BSPathingRequest> {
public:
    BSPathingRequest *pPtr;
    BSTSmartPointer(const BSTSmartPointer &rhs) : pPtr(rhs.pPtr) {
        if (pPtr) _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer() {
        BSPathingRequest *request = pPtr;
        if (request && _InterlockedDecrement(&request->uiRefCount) == 0)
            delete request;
    }
    BSTSmartPointer &operator=(BSPathingRequest *apPtr) {
        if (pPtr != apPtr) {
            BSPathingRequest *old = pPtr;
            pPtr = apPtr;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
                delete old;
        }
        return *this;
    }
    BSPathingRequest *get() const { return pPtr; }
};

template<> class BSTSmartPointer<BSPathingSolution> {
public:
    BSPathingSolution *pPtr;
    ~BSTSmartPointer() {
        BSPathingSolution *solution = pPtr;
        if (solution && _InterlockedDecrement(&solution->uiRefCount) == 0) {
            FUN_14249c4f0(solution);
            MemoryManager::Instance().Deallocate(solution, false);
        }
    }
    BSTSmartPointer &operator=(BSPathingSolution *apPtr) {
        if (pPtr != apPtr) {
            BSPathingSolution *old = pPtr;
            pPtr = apPtr;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0) {
                FUN_14249c4f0(old);
                MemoryManager::Instance().Deallocate(old, false);
            }
        }
        return *this;
    }
};

class BSActorPathingMessage {
public:
    unsigned int eType;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;
    BSActorPathingMessage();
};

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted {
public:
    bool TryPop(BSActorPathingMessage &arMessage);
};
extern void *FUN_14000da30(BSActorPathingMessageQueue *self, unsigned int arg0);  // BSActorPathingMessageQueue::`scalar deleting destructor'

template<> class BSTSmartPointer<BSActorPathingMessageQueue> {
public:
    BSActorPathingMessageQueue *pPtr;
    BSTSmartPointer &operator=(BSActorPathingMessageQueue *apPtr) {
        if (pPtr != apPtr) {
            BSActorPathingMessageQueue *old = pPtr;
            pPtr = apPtr;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
                FUN_14000da30(old, 1);
        }
        return *this;
    }
    BSActorPathingMessageQueue *operator->() const { return pPtr; }
    operator BSActorPathingMessageQueue *() const { return pPtr; }
};

class TESQuestTarget {
public:
    struct REF_DATA {
        TeleportPath _TeleportPath;   // 0x0
        unsigned int hReference;   // 0x50
        BSTSmartPointer<BSActorPathingMessageQueue> spPathMessageQueue;   // 0x58
        bool bForceRebuildQueued;   // 0x60
    };
};

namespace {

// src: PC_PDB_2019 0x1405fb980
bool CheckForDeferredBuildResults(TESQuestTarget::REF_DATA *apRefData)
{
    bool bResult = false;
    if (apRefData && apRefData->spPathMessageQueue) {
        BSActorPathingMessage resultMsg;
        if (apRefData->spPathMessageQueue->TryPop(resultMsg)) {
            // The listing holds its own reference to the request (lock inc into rbx) while it copies the path.
            BSTSmartPointer<BSPathingRequest> spRequest(resultMsg.spRequest);
            if (resultMsg.eType == 0)
                apRefData->_TeleportPath = static_cast<QuestPathingRequest *>(spRequest.get())->Path;
            resultMsg.spRequest = 0;
            resultMsg.spSolution = 0;
            spRequest = 0;
            apRefData->spPathMessageQueue = 0;
            bResult = true;
        }
    }
    return bResult;
}

}  // namespace
}   // namespace f4m_1405fb980
