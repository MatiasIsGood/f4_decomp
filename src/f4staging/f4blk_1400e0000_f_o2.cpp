// src/f4staging/f4blk_1400e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <utility>

// @f4 0x1400ef000
namespace f4m_1400ef000 {
void FUN_141b107a0(int* apOut, int aiA, int aiB);

int FUN_1400ef000(void* apThis, int* apValue)
{
	int iResult;
	FUN_141b107a0(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace f4m_1400ef000

// @f4 0x1400ef070
namespace f4m_1400ef070 {
void FUN_1420414b0(void* settings, void* object);

struct Settings {
    uint32_t unknown000;
    uint8_t unknown004[0x04];
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
};

void FUN_1400ef070(void* object)
{
    Settings settings;
    settings.unknown000 = 0;
    settings.unknown008 = 0x10;
    settings.unknown010 = 0x4000;
    settings.unknown018 = 0x4000;
    settings.unknown020 = 0x40000;
    settings.unknown028 = 0;
    settings.unknown030 = 1;
    settings.unknown038 = 0;
    FUN_1420414b0(&settings, object);
}
}   // namespace f4m_1400ef070

// @f4 0x1400ef0c0
namespace f4m_1400ef0c0 {
void FUN_142040960(void* settings, void* object);

struct Settings {
    uint32_t unknown000;
    uint8_t unknown004[0x04];
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
};

void FUN_1400ef0c0(void* object)
{
    Settings settings;
    settings.unknown000 = 0;
    settings.unknown008 = 0x10;
    settings.unknown010 = 0x4000;
    settings.unknown018 = 0x4000;
    settings.unknown020 = 0x40000;
    settings.unknown028 = 0;
    settings.unknown030 = 1;
    settings.unknown038 = 0;
    FUN_142040960(&settings, object);
}
}   // namespace f4m_1400ef0c0

// @f4 0x1400ef170
namespace f4m_1400ef170 {
namespace BGSCombinedCellGeometryDB { namespace ModelDB { struct DBTraits { struct StorageType {}; }; } }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,
            BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >,
    4096> Traits_1400ef170;

extern "C" const Traits_1400ef170::StreamRequest DAT_1436d4280;

template <>
inline Traits_1400ef170::StreamRequestKey Traits_1400ef170::RBTNodeAccess::GetKey(const Traits_1400ef170::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&DAT_1436d4280);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1400ef170
template <>
void BSTIntrusiveRBTree<
    Traits_1400ef170::StreamRequest,
    Traits_1400ef170::StreamRequestKey,
    Traits_1400ef170::RBTNodeAccess>::Insert(
    Traits_1400ef170::StreamRequest*& arpTreeRoot,
    Traits_1400ef170::StreamRequest* apInsertNode,
    Traits_1400ef170::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_1400ef170::StreamRequest* pparent;
    Traits_1400ef170::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_1400ef170::StreamRequestKey& insertKey = Traits_1400ef170::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_1400ef170::StreamRequestKey& curKey = Traits_1400ef170::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits_1400ef170::StreamRequest* cur = apInsertNode;
        Traits_1400ef170::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_1400ef170::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_1400ef170::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_1400ef170::StreamRequest* grandParent = Traits_1400ef170::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_1400ef170

// @f4 0x1400ef360
namespace f4m_1400ef360 {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class M> class BSTSmartPointer {};
namespace BSFaceGenDB { namespace TRI { class TriData; struct DBTraits {}; } }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>,
            BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> >,
    512> Traits_1400ef360;

extern "C" const Traits_1400ef360::StreamRequest DAT_1436d4200;

template <>
inline Traits_1400ef360::StreamRequestKey Traits_1400ef360::RBTNodeAccess::GetKey(const Traits_1400ef360::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&DAT_1436d4200);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1400ef360
template <>
void BSTIntrusiveRBTree<
    Traits_1400ef360::StreamRequest,
    Traits_1400ef360::StreamRequestKey,
    Traits_1400ef360::RBTNodeAccess>::Insert(
    Traits_1400ef360::StreamRequest*& arpTreeRoot,
    Traits_1400ef360::StreamRequest* apInsertNode,
    Traits_1400ef360::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_1400ef360::StreamRequest* pparent;
    Traits_1400ef360::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_1400ef360::StreamRequestKey& insertKey = Traits_1400ef360::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_1400ef360::StreamRequestKey& curKey = Traits_1400ef360::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits_1400ef360::StreamRequest* cur = apInsertNode;
        Traits_1400ef360::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_1400ef360::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_1400ef360::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_1400ef360::StreamRequest* grandParent = Traits_1400ef360::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_1400ef360

// @f4 0x1400ef550
namespace f4m_1400ef550 {
class NiTexture;
template <class T> class NiPointer {};
namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            NiPointer<NiTexture>,
            BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSTextureDB::DBTraits> >,
    1024> Traits_1400ef550;

extern "C" const Traits_1400ef550::StreamRequest DAT_1436d40c0;

template <>
inline Traits_1400ef550::StreamRequestKey Traits_1400ef550::RBTNodeAccess::GetKey(const Traits_1400ef550::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&DAT_1436d40c0);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1400ef550
template <>
void BSTIntrusiveRBTree<
    Traits_1400ef550::StreamRequest,
    Traits_1400ef550::StreamRequestKey,
    Traits_1400ef550::RBTNodeAccess>::Insert(
    Traits_1400ef550::StreamRequest*& arpTreeRoot,
    Traits_1400ef550::StreamRequest* apInsertNode,
    Traits_1400ef550::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_1400ef550::StreamRequest* pparent;
    Traits_1400ef550::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_1400ef550::StreamRequestKey& insertKey = Traits_1400ef550::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_1400ef550::StreamRequestKey& curKey = Traits_1400ef550::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits_1400ef550::StreamRequest* cur = apInsertNode;
        Traits_1400ef550::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_1400ef550::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_1400ef550::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_1400ef550::StreamRequest* grandParent = Traits_1400ef550::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_1400ef550

// @f4 0x1400ef770
namespace f4m_1400ef770 {
class DispatchInterface1400ef770_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

bool FUN_1400ef770(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1400ef770_c*>(arg1)->Invoke();
    return callResult1 == arg2;
}
}   // namespace f4m_1400ef770

// @f4 0x1400ef790
namespace f4m_1400ef790 {
// Compares the object's identifying value with the expected one.
extern "C" bool FUN_1400ef790(void* expected, void* object)
{
    if (object == 0)
        return false;

    void** vtable = *(void***)object;
    void* value = reinterpret_cast<void*(__fastcall*)(void*)>(vtable[2])(object);
    return value == expected;
}
}   // namespace f4m_1400ef790

// @f4 0x1400efcc0
namespace f4m_1400efcc0 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue_1400efcc0 {
    void* slots[8192];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_1400efcc0(RingQueue_1400efcc0* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x1fff);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x1fff] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_1400efcc0

// @f4 0x1400efd80
namespace f4m_1400efd80 {
struct QueueEntry;

struct QueueCursor
{
    __declspec(align(128)) volatile long index;
};

struct EntryQueue
{
    static const uint32_t capacity = 1024;
    static const uint32_t slotMask = capacity - 1;

    QueueEntry* slots[capacity];
    QueueCursor read;
    QueueCursor retired;
    QueueCursor published;

    QueueEntry* FUN_1400efd80();
};

QueueEntry* EntryQueue::FUN_1400efd80()
{
    long index = read.index;
    for (;;)
    {
        if (index == published.index)
            return 0;
        const long next = static_cast<long>(static_cast<uint32_t>(index) + 1);
        if (_InterlockedCompareExchange(&read.index, next, index) == index)
            break;
        index = read.index;
    }

    QueueEntry* entry = 0;
    std::swap(entry, slots[index & slotMask]);
    long completed = retired.index;
    while (!slots[retired.index & slotMask] && retired.index != read.index &&
           _InterlockedCompareExchange(&retired.index,
               static_cast<long>(static_cast<uint32_t>(completed) + 1), completed) == completed)
    {
        completed = retired.index;
    }
    return entry;
}
}   // namespace f4m_1400efd80

// @f4 0x1400efe40
namespace f4m_1400efe40 {
struct RingQueueCursor {
    __declspec(align(128)) volatile long sequence;
};

struct PointerRingQueue {
    static const uint32_t capacity = 2048;
    void* slots[capacity];
    RingQueueCursor readClaimed;
    RingQueueCursor readCompleted;
    RingQueueCursor writeCompleted;
};

// src: reasoned name from claiming a readable ring slot and advancing the completed reads.
void* PopPointerRingQueue(PointerRingQueue* queue)
{
    const uint32_t slotMask = PointerRingQueue::capacity - 1;
    long claimed = queue->readClaimed.sequence;
    while (claimed != queue->writeCompleted.sequence) {
        const long next = static_cast<long>(static_cast<uint32_t>(claimed) + 1);
        if (_InterlockedCompareExchange(&queue->readClaimed.sequence, next, claimed) == claimed) {
            const uint32_t index = static_cast<uint32_t>(claimed) & slotMask;
            void*& slot = queue->slots[index];
            void* item = slot;
            slot = nullptr;

            long completed = queue->readCompleted.sequence;
            while (!queue->slots[static_cast<uint32_t>(queue->readCompleted.sequence) & slotMask]) {
                if (queue->readCompleted.sequence == queue->readClaimed.sequence) {
                    break;
                }
                const long nextCompleted = static_cast<long>(static_cast<uint32_t>(completed) + 1);
                if (_InterlockedCompareExchange(&queue->readCompleted.sequence, nextCompleted, completed) != completed) {
                    break;
                }
                completed = queue->readCompleted.sequence;
            }
            return item;
        }
        claimed = queue->readClaimed.sequence;
    }

    return nullptr;
}
}   // namespace f4m_1400efe40

// @f4 0x1400eff00
namespace f4m_1400eff00 {
void FUN_1400eff00()
{
}
}   // namespace f4m_1400eff00

// @f4 0x1400eff10
namespace f4m_1400eff10 {
struct Obj { char m_pad[1]; };
Obj* FUN_1400eff10(Obj* self) { return (Obj*)((char*)self + 0xc00); }
}   // namespace f4m_1400eff10

// @f4 0x1400eff20
namespace f4m_1400eff20 {
struct OffsetObjectB
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

void* FUN_1400eff20(OffsetObjectB* self)
{
    return &self->unk30;
}
}   // namespace f4m_1400eff20

// @f4 0x1400eff30
namespace f4m_1400eff30 {
struct Obj { char m_pad[1]; };
Obj* FUN_1400eff30(Obj* self) { return (Obj*)((char*)self + 0xc00); }
}   // namespace f4m_1400eff30

// @f4 0x1400eff40
namespace f4m_1400eff40 {
struct OffsetObject
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

void* FUN_1400eff40(OffsetObject* self)
{
    return &self->unk30;
}
}   // namespace f4m_1400eff40

// @f4 0x1400eff50
namespace f4m_1400eff50 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool FUN_1400eff50(LockedQueue* queue, QueueNode** out)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *out = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace f4m_1400eff50

// @f4 0x1400efff0
namespace f4m_1400efff0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1400efff0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1400efff0 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_1400efff0* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_1400efff0** ppSlot;
    Entry_1400efff0* pEntry;
};

struct LightLock_1400efff0 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_1400efff0 {
    LightLock_1400efff0* pLock;
    explicit AutoLightLock_1400efff0(LightLock_1400efff0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1400efff0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs_1400efff0 {
    uint64_t data[2];
};

} // namespace BSResource

extern "C" {
void __fastcall FUN_1400edd10(void* streamer, BSResource::StreamRequest_1400efff0** appDeadHead);
BSResource::StreamRequest_1400efff0* __fastcall FUN_1400f3960(void* streamer, const BSResource::Entry_1400efff0* entry);
BSResource::Entry_1400efff0* __fastcall FUN_1400ece70(void* streamer, BSResource::StreamRequest_1400efff0* req, BSResource::CArgs_1400efff0* dst);
BSResource::StreamRequest_1400efff0* __fastcall FUN_1400e7680(BSResource::StreamRequest_1400efff0* node);
void __fastcall FUN_1400f2300(BSResource::StreamRequest_1400efff0* node);
void __fastcall FUN_1400f1f00(void* streamer, BSResource::StreamRequest_1400efff0*& arpDeadHead);
}



namespace BSResource {

struct Streamer_1400efff0 {
    uint8_t pad00[0x90400];
    LightLock_1400efff0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1400efff0* pBestNode;
    StreamRequest_1400efff0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1400efff0* PopMatchingEntry(const Entry_1400efff0* apEntry, CArgs_1400efff0& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x1400efff0
Entry_1400efff0* Streamer_1400efff0::PopMatchingEntry(const Entry_1400efff0* apEntry, CArgs_1400efff0& arArgs) {
    Entry_1400efff0* pResult = 0;
    StreamRequest_1400efff0* pDeadHead = 0;
    FUN_1400edd10(this, &pDeadHead);
    {
        AutoLightLock_1400efff0 guard(kLock);
        StreamRequest_1400efff0* pReq = FUN_1400f3960(this, apEntry);
        if (pReq) {
            pResult = FUN_1400ece70(this, pReq, &arArgs);
            if (pReq == pBestNode) {
                pBestNode = FUN_1400e7680(pReq);
            }
            FUN_1400f2300(pReq);
            StreamRequest_1400efff0** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest_1400efff0* pOld = pDeadHead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pDeadHead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    FUN_1400f1f00(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1400efff0
