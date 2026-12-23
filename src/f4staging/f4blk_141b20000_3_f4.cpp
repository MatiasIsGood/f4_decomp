// src/f4staging/f4blk_141b20000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTEventSource.h"
#include <stdint.h>

// @f4 0x141b23440
namespace f4m_141b23440 {
class BSInputEnableLayer {
public:
    unsigned int uiLayerID;
    unsigned int uiRefCount;
};

void FUN_1400b3fa0(BSInputEnableLayer* apLayer);

struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(BSInputEnableLayer* p) {
        _InterlockedIncrement(reinterpret_cast<long*>(&p->uiRefCount));
    }
    static void Release(BSInputEnableLayer* p) {
        FUN_1400b3fa0(p);
    }
};

template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;

    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) {
        if (rhs.pPtr != pPtr) {
            T* pOld = pPtr;
            T* pNew = rhs.pPtr;
            if (pNew != nullptr)
                RefPolicy::Acquire(pNew);
            pPtr = pNew;
            RefPolicy::Release(pOld);
        }
        return *this;
    }
};

template <class T>
struct BSTArrayHeap {
    T* pBuffer;
    unsigned __int64 uiReserved;
    unsigned int iSize;
};

namespace UserEvents {
    typedef int SENDER_ID;
}

struct UserEventEnabledEvent {
    int iNewUserEventFlag;
    int iOldUserEventFlag;
    UserEvents::SENDER_ID eSenderID;
    UserEventEnabledEvent(int n, int o, UserEvents::SENDER_ID s)
        : iNewUserEventFlag(n), iOldUserEventFlag(o), eSenderID(s) {}
};

struct OtherEventEnabledEvent {
    int iNewOtherEventFlag;
    int iOldOtherEventFlag;
    UserEvents::SENDER_ID eSenderID;
    OtherEventEnabledEvent(int n, int o, UserEvents::SENDER_ID s)
        : iNewOtherEventFlag(n), iOldOtherEventFlag(o), eSenderID(s) {}
};

struct InputEnableLayerDestroyedEvent {
    unsigned int uiLayerID;
};

class BSInputEnableManager;

class LayerChangedFunctor {
public:
    unsigned int* puiLayerID;
    BSInputEnableManager* pManager;
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>* pNewLayer;

    bool operator()() const;
};

class BSInputEnableManager {
public:
    struct EnableLayer {
        unsigned int uiInputUserEvents;
        unsigned int uiOtherInputEvents;
    };

    void FUN_141b23440(LayerChangedFunctor const& akFunctor, UserEvents::SENDER_ID aeSender);
    void FUN_141b222a0();

    unsigned __int64 uiSingletonBuffer;
    BSTEventSource<UserEventEnabledEvent> kUserEventSource;
    BSTEventSource<OtherEventEnabledEvent> kOtherEventSource;
    BSTEventSource<InputEnableLayerDestroyedEvent> kLayerDestroyedEventSource;
    BSSpinLock kCacheLock;
    unsigned int uiCachedInputUserEventsFlags;
    unsigned int uiCachedOtherInputEventsFlags;
    unsigned int uiForceEnableInputUserEventsFlags;
    unsigned int uiForceOtherInputEventsFlags;
    BSSpinLock kLayerLock;
    BSTArrayHeap<EnableLayer> kLayers;
    BSTArrayHeap<BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> > kLayerWrappers;
    BSTArrayHeap<BSFixedString> kDebugNames;
    bool IsCurrentlyInSaveLoad;
};

void FUN_141b24ad0(BSTEventSource<UserEventEnabledEvent>* apSource, const UserEventEnabledEvent& arEvent);
void FUN_141b247d0(BSTEventSource<OtherEventEnabledEvent>* apSource, const OtherEventEnabledEvent& arEvent);

inline bool LayerChangedFunctor::operator()() const {
    BSInputEnableManager* pMgr = pManager;
    const unsigned int uiLayerID = *puiLayerID;
    if (uiLayerID < pMgr->kLayerWrappers.iSize) {
        const bool bLastRef = (pMgr->kLayerWrappers.pBuffer[uiLayerID].pPtr->uiRefCount <= 1);
        *pNewLayer = pMgr->kLayerWrappers.pBuffer[uiLayerID];
        return bLastRef;
    }
    return false;
}

// src: PC_PDB_2019 0x141b23440
void BSInputEnableManager::FUN_141b23440(LayerChangedFunctor const& akFunctor, UserEvents::SENDER_ID aeSender) {
    unsigned int uiOldUserFlags = 0;
    unsigned int uiNewUserFlags = 0;
    unsigned int uiOldOtherFlags = 0;
    unsigned int uiNewOtherFlags = 0;
    {
        BSAutoLock<BSSpinLock> layerLock(kLayerLock);
        if (akFunctor()) {
            BSAutoLock<BSSpinLock> cacheLock(kCacheLock);
            uiOldUserFlags = uiCachedInputUserEventsFlags;
            uiOldOtherFlags = uiCachedOtherInputEventsFlags;
            FUN_141b222a0();
            uiNewUserFlags = uiCachedInputUserEventsFlags;
            uiNewOtherFlags = uiCachedOtherInputEventsFlags;
        }
    }
    if (uiOldUserFlags != uiNewUserFlags) {
        FUN_141b24ad0(&kUserEventSource, UserEventEnabledEvent(uiNewUserFlags, uiOldUserFlags, aeSender));
    }
    if (uiOldOtherFlags != uiNewOtherFlags) {
        FUN_141b247d0(&kOtherEventSource, OtherEventEnabledEvent(uiNewOtherFlags, uiOldOtherFlags, aeSender));
    }
}
}   // namespace f4m_141b23440

// @f4 0x141b235b0
namespace f4m_141b235b0 {
class UserEventEnabledEvent {
public:
    UserEventEnabledEvent(uint32_t n, uint32_t o, uint32_t a) : newVal(n), oldVal(o), arg(a) {}
    uint32_t newVal;
    uint32_t oldVal;
    uint32_t arg;
};

class OtherEventEnabledEvent {
public:
    OtherEventEnabledEvent(uint32_t n, uint32_t o, uint32_t a) : newVal(n), oldVal(o), arg(a) {}
    uint32_t newVal;
    uint32_t oldVal;
    uint32_t arg;
};

template <typename T>
class BSTEventSource {
public:
    void Notify(const T& ev);
    uint64_t m00[11];
};

class BSInputEnableManager {
    friend void FUN_141b235b0(BSInputEnableManager* self, void* arg1, uint32_t arg2);
    void UpdateCachedResults();
public:
    uint64_t m00;
    BSTEventSource<UserEventEnabledEvent> source008;
    BSTEventSource<OtherEventEnabledEvent> source060;
    uint64_t mB8[11];
    BSSpinLock lock110;
    uint32_t val118;
    uint32_t val11C;
    uint64_t m120;
    BSSpinLock lock128;
};

extern "C" bool FUN_141b227a0(void* arg1);

void FUN_141b235b0(BSInputEnableManager* self, void* arg1, uint32_t arg2) {
    uint32_t oldA = 0, newA = 0, oldB = 0, newB = 0;
    {
        BSAutoLock<BSSpinLock> g1(self->lock128);
        if (FUN_141b227a0(arg1)) {
            BSAutoLock<BSSpinLock> g2(self->lock110);
            oldA = self->val118;
            oldB = self->val11C;
            self->UpdateCachedResults();
            newA = self->val118;
            newB = self->val11C;
        }
    }
    if (oldA != newA) {
        self->source008.Notify(UserEventEnabledEvent(newA, oldA, arg2));
    }
    if (oldB != newB) {
        self->source060.Notify(OtherEventEnabledEvent(newB, oldB, arg2));
    }
}
}   // namespace f4m_141b235b0
