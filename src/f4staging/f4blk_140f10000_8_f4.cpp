// src/f4staging/f4blk_140f10000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140f18090
namespace f4m_140f18090 {
class Actor;
template<unsigned FreeListBits, unsigned AgeShift>
class BSUntypedPointerHandle {
    unsigned handle;
public:
    BSUntypedPointerHandle() : handle(0) {}
    ~BSUntypedPointerHandle() { handle = 0; }
};

template<class T, class Handle>
class BSPointerHandle {
    Handle handle;
};
extern void FUN_140f19ec0(void* self, void* apElement);

namespace BSTLocklessQueue {
template<class T, int Capacity, int Mode>
class PtrMultiProdCons {
    T* QueueA[Capacity];
    volatile unsigned uiQueueStart;
    char startIsolation[124];
    volatile unsigned uiQueueFetched;
    char fetchedIsolation[124];
    volatile unsigned uiQueueEnd;
    char endIsolation[124];
    volatile unsigned uiQueueAlloced;
    char allocationIsolation[124];

public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
};
template<class Queue, class T, int Count, int Mode> class ObjQueueBase {
    T ObjectA[Count];
    Queue Queued, Free;
    ObjQueueBase();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef PtrMultiProdCons<ActorHandle, 2048, 0> HandleQueue;

// src: PC_PDB_2019 0x140f18090
template <> ObjQueueBase<HandleQueue, ActorHandle, 1024, 0>::ObjQueueBase() {
    for (unsigned i = 0; i < 1024; ++i)
        FUN_140f19ec0(&Free, &ObjectA[i]);
}
}
}   // namespace f4m_140f18090
