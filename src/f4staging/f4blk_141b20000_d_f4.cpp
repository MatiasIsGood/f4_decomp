// src/f4staging/f4blk_141b20000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141b2d300
namespace f4m_141b2d300 {
extern "C" {
void FUN_141b10930(void*);
void FUN_141b10bf0(void*);
void* FUN_141b2d790(void*, int32_t*);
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

struct BSInputEventReceiver {
    virtual void ProcessEvent(void*);
    int32_t iLastEventTime;
};

struct BSInputEventQueue {
    uint64_t singletonBase;
    uint8_t ButtonEventsA[1920];
    uint8_t CharEventsA[720];
    uint8_t MouseEventsA[192];
    uint8_t CursorEventsA[192];
    uint8_t ThumbstickEventsA[432];
    uint8_t ConnectEventsA[144];
    uint8_t KinectEventsA[192];
    BSReadWriteLock InputLock;
    void* pQueueHead;
    void* pQueueTail;
    uint32_t uiEventTimeCounter;
};

// src: PC_PDB_2019 0x141b2d300
void fn_141b2d300(BSInputEventQueue* self, BSInputEventReceiver& arReceiver) {
    BSAutoReadLock guard(&self->InputLock);
    if (arReceiver.iLastEventTime == -1) {
        BSAutoReadLock inner(&self->InputLock);
        arReceiver.iLastEventTime = (int32_t)self->uiEventTimeCounter;
    } else {
        arReceiver.ProcessEvent(FUN_141b2d790(self, &arReceiver.iLastEventTime));
    }
}
}   // namespace f4m_141b2d300
