// src/f4staging/f4blk_140d20000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140d27050
namespace f4m_140d27050 {
class TESObjectREFR;
template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : m_uiBits(0) {}
    uint32_t m_uiBits;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() : Handle() {}
};
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d27050
template <>
ObjQueueBase<
    PtrMultiProdCons<BSPointerHandle<TESObjectREFR>, 4096, 0>,
    BSPointerHandle<TESObjectREFR>,
    2048,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 2048; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_140d27050

// @f4 0x140d27220
namespace f4m_140d27220 {
struct ReferenceQueueItem {
    unsigned int handle;

    ReferenceQueueItem() : handle(0) {}
};

struct ReferencePointerQueue {
    ReferenceQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    ReferencePointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void FUN_140d2bf70(ReferencePointerQueue* queue, ReferenceQueueItem* item);

// src: Reasoned from the ReferenceQueuePolicy caller and the BSTLocklessQueue object layout.
struct ReferenceObjectQueue {
    ReferenceQueueItem data[64];
    ReferencePointerQueue queued;
    ReferencePointerQueue free;

    ReferenceObjectQueue();
};

ReferenceObjectQueue::ReferenceObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        FUN_140d2bf70(&free, &data[i]);
}
}   // namespace f4m_140d27220

// @f4 0x140d27430
namespace f4m_140d27430 {
class BSAnimationGraphManager;
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    T* _p;
};
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d27430
template <>
ObjQueueBase<
    PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager>, 128, 0>,
    BSTSmartPointer<BSAnimationGraphManager>,
    64,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 64; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_140d27430

// @f4 0x140d27640
namespace f4m_140d27640 {
struct BipedAnimQueueItem {
    void* object;

    BipedAnimQueueItem() : object(0) {}
};

struct BipedAnimPointerQueue {
    BipedAnimQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    BipedAnimPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void FUN_140d2c0f0(BipedAnimPointerQueue* queue, BipedAnimQueueItem* item);

// src: Reasoned from the BipedAnimQueuePolicy caller and the BSTLocklessQueue object layout.
struct BipedAnimObjectQueue {
    BipedAnimQueueItem data[64];
    BipedAnimPointerQueue queued;
    BipedAnimPointerQueue free;

    BipedAnimObjectQueue();
};

BipedAnimObjectQueue::BipedAnimObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        FUN_140d2c0f0(&free, &data[i]);
}
}   // namespace f4m_140d27640

// @f4 0x140d27850
namespace f4m_140d27850 {
struct CloneReserverQueueItem {
    void* object;

    CloneReserverQueueItem() : object(0) {}
};

struct CloneReserverPointerQueue {
    CloneReserverQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    CloneReserverPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void FUN_140d2c1b0(CloneReserverPointerQueue* queue, CloneReserverQueueItem* item);

// src: Reasoned from the CloneReserverQueuePolicy caller and the BSTLocklessQueue object layout.
struct CloneReserverObjectQueue {
    CloneReserverQueueItem data[64];
    CloneReserverPointerQueue queued;
    CloneReserverPointerQueue free;

    CloneReserverObjectQueue();
};

CloneReserverObjectQueue::CloneReserverObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        FUN_140d2c1b0(&free, &data[i]);
}
}   // namespace f4m_140d27850

// @f4 0x140d27a60
namespace f4m_140d27a60 {
class BSTempEffect;
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d27a60
template <>
ObjQueueBase<
    PtrMultiProdCons<NiPointer<BSTempEffect>, 4096, 0>,
    NiPointer<BSTempEffect>,
    2048,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 2048; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_140d27a60

// @f4 0x140d27c30
namespace f4m_140d27c30 {
class BSTempEffect;
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d27c30
template <>
ObjQueueBase<
    PtrMultiProdCons<NiPointer<BSTempEffect>, 32, 0>,
    NiPointer<BSTempEffect>,
    16,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 16; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_140d27c30

// @f4 0x140d27e20
namespace f4m_140d27e20 {
struct Actor3DQueueItem {
    void* object;

    Actor3DQueueItem() : object(0) {}
};

struct Actor3DPointerQueue {
    Actor3DQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    Actor3DPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void FUN_140d2c400(Actor3DPointerQueue* queue, Actor3DQueueItem* item);

// src: Reasoned from the Actor3DQueuePolicy caller and the BSTLocklessQueue object layout.
struct Actor3DObjectQueue {
    Actor3DQueueItem data[64];
    Actor3DPointerQueue queued;
    Actor3DPointerQueue free;

    Actor3DObjectQueue();
};

Actor3DObjectQueue::Actor3DObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        FUN_140d2c400(&free, &data[i]);
}
}   // namespace f4m_140d27e20
