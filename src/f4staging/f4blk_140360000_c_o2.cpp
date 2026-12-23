// src/f4staging/f4blk_140360000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSReadWriteLock.h"

// @f4 0x14036c040
namespace f4m_14036c040 {
// Does nothing (an empty override or callback).
void FUN_14036c040()
{
}
}   // namespace f4m_14036c040

// @f4 0x14036c050
namespace f4m_14036c050 {
// Does nothing (an empty override or callback).
void FUN_14036c050()
{
}
}   // namespace f4m_14036c050

// @f4 0x14036c060
namespace f4m_14036c060 {
// Does nothing (an empty override or callback).
void FUN_14036c060()
{
}
}   // namespace f4m_14036c060

// @f4 0x14036c070
namespace f4m_14036c070 {
// Does nothing (an empty override or callback).
void FUN_14036c070()
{
}
}   // namespace f4m_14036c070

// @f4 0x14036c080
namespace f4m_14036c080 {
class QueuedCombinedCellModelCollection
{
public:
    void FUN_14036c080();
};

void QueuedCombinedCellModelCollection::FUN_14036c080()
{
}
}   // namespace f4m_14036c080

// @f4 0x14036c090
namespace f4m_14036c090 {
// Reasoned: moves one job from pending (0x12c) to done (0x130), after a full fence.
struct FUN_14036c090_Counters
{
    void FUN_14036c090();

    uint8_t       unk000[0x12c];
    volatile long pending; // 0x12c
    volatile long done;    // 0x130
};

void FUN_14036c090_Counters::FUN_14036c090()
{
    _mm_mfence();
    _InterlockedIncrement(&done);
    _InterlockedDecrement(&pending);
}
}   // namespace f4m_14036c090

// @f4 0x14036c0b0
namespace f4m_14036c0b0 {
struct Record_14036c0b0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned int unk128;
    long referenceCount;
};

void FUN_14036c0b0(Record_14036c0b0* record)
{
    _InterlockedIncrement(&record->referenceCount);
}
}   // namespace f4m_14036c0b0

// @f4 0x14036c0c0
namespace f4m_14036c0c0 {
void* FUN_14036c0c0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_14036c0c0

// @f4 0x14036c0d0
namespace f4m_14036c0d0 {
void* FUN_14036c0d0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_14036c0d0

// @f4 0x14036c0e0
namespace f4m_14036c0e0 {
struct Obj { char m_pad[1]; };
Obj* FUN_14036c0e0(Obj* self) { return (Obj*)((char*)self + 0x300); }
}   // namespace f4m_14036c0e0

// @f4 0x14036c0f0
namespace f4m_14036c0f0 {
void* FUN_14036c0f0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_14036c0f0

// @f4 0x14036c100
namespace f4m_14036c100 {
void* FUN_14036c100(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_14036c100

// @f4 0x14036c110
namespace f4m_14036c110 {
struct Obj { char m_pad[1]; };
Obj* FUN_14036c110(Obj* self) { return (Obj*)((char*)self + 0x300); }
}   // namespace f4m_14036c110

// @f4 0x14036c120
namespace f4m_14036c120 {
void FUN_140371ed0();

void FUN_14036c120(void)
{
    FUN_140371ed0();
    return;
}
}   // namespace f4m_14036c120

// @f4 0x14036c130
namespace f4m_14036c130 {
void FUN_140371fa0();

void FUN_14036c130(void)
{
    FUN_140371fa0();
    return;
}
}   // namespace f4m_14036c130

// @f4 0x14036c140
namespace f4m_14036c140 {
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
bool FUN_14036c140(LockedQueue* queue, QueueNode** out)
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
}   // namespace f4m_14036c140

// @f4 0x14036c1e0
namespace f4m_14036c1e0 {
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
bool FUN_14036c1e0(LockedQueue* queue, QueueNode** out)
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
}   // namespace f4m_14036c1e0

// @f4 0x14036cb80
namespace f4m_14036cb80 {
extern void* DAT_145fff088;

uint8_t FUN_140371740(void*);
void FUN_141ca39b0(void*, void*);

void FUN_14036cb80(void* object)
{
    if (FUN_140371740(object) == 0) {
        FUN_141ca39b0(DAT_145fff088, object);
    }
}
}   // namespace f4m_14036cb80

// @f4 0x14036cbb0
namespace f4m_14036cbb0 {
void FUN_141b109b0(BSReadWriteLock* apLock) throw();
void FUN_141b10c00(BSReadWriteLock* apLock) throw();

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) throw() : pLock(&arLock) { FUN_141b109b0(pLock); }
    ~BSAutoWriteLock() throw() { if (pLock) FUN_141b10c00(pLock); }
    BSReadWriteLock* pLock;
};

struct CursorLevel
{
    void* pPage;
    uint64_t uiIndex;

    CursorLevel() throw() : pPage(0), uiIndex(0) {}
};

struct Cursor
{
    CursorLevel aLevels[3];
    uint32_t aIndices[3];
    uint32_t uiDepth;

    Cursor() throw() : uiDepth(0)
    {
        memset(aIndices, 0, sizeof(aIndices));
    }

    ~Cursor() throw()
    {
        if (uiDepth) {
            uint32_t i = uiDepth - 1;
            for (;;) {
                aLevels[i].uiIndex = 0;
                aIndices[i] = 0;
                uint32_t uiIdx = i;
                --i;
                if (uiIdx == 0)
                    break;
            }
        }
    }
};

struct NOOPFunctor
{
    char pad;
};

struct BPTree
{
    char pad[0x20];
};

void FUN_140360520(BPTree* apTree, Cursor* apCursor, NOOPFunctor* apFunctor) throw();

namespace BSResource {
    namespace Archive2 {
        struct ClearRegistryEvent;
    }
}

enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0
};

namespace BGSCombinedCellGeometryDB {
    class CDX : public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::ClearRegistryEvent& arEvent, BSTEventSource<BSResource::Archive2::ClearRegistryEvent>* apSource);

        unsigned int uiPad08;    // 0x8
        BSReadWriteLock RWLock;  // 0xc
        unsigned int uiPager;    // 0x14
        BPTree Tr;               // 0x18
    };
}

// src: PC_PDB_2019 0x14036cbb0
BSEventNotifyControl BGSCombinedCellGeometryDB::CDX::ProcessEvent(const BSResource::Archive2::ClearRegistryEvent&, BSTEventSource<BSResource::Archive2::ClearRegistryEvent>*)
{
    BSAutoWriteLock lock(RWLock);
    {
        Cursor cursor;
        NOOPFunctor functor;
        FUN_140360520(&Tr, &cursor, &functor);
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_14036cbb0

// @f4 0x14036cfb0
namespace f4m_14036cfb0 {
// StreamRequest node in the RB tree // src: PDB 1.10.155
struct StreamRequest {
    void            *pad_0;          // offset 0x00
    void            *pad_1;          // offset 0x08
    StreamRequest   *pLeft;          // offset 0x10
    StreamRequest   *pRight;         // offset 0x18
    void            *pad_2;          // offset 0x20
    __int64         ParentAndBlack;  // offset 0x28
    void            **ppTableSlot;   // offset 0x30
    void            *pEntry;         // offset 0x38
};

// Ctrl structure inside Entry // src: PDB 1.10.155
struct Ctrl {
    unsigned int Value;          // offset 0x0c within Entry
};

struct Entry {
    char         pad_0[0xc];
    Ctrl         Ctrl;
};

// The Streamer class (template instantiation) // src: PDB 1.10.155
struct Streamer {
    char         pad_0[0x710];
    StreamRequest *pLowest;      // offset 0x710
    void         *pTombstone;    // offset 0x718
    int          TableActive;    // offset 0x720
};

// BSTIntrusiveRBTree::Remove // src: PDB 1.10.155
void FUN_14036e8d0(StreamRequest *node);

// PruneHeadProcessed: remove processed entries from the head of the priority queue // src: PDB 1.10.155
StreamRequest *FUN_14036cfb0(Streamer *pStreamer, StreamRequest **appDeadHead) {
    StreamRequest *pLowest = pStreamer->pLowest;
    StreamRequest *successor = nullptr;
    if (pLowest != nullptr) {
        do {
            Entry *pEntry = (Entry *)pLowest->pEntry;
            if (pEntry != nullptr) {
                unsigned int v6 = pEntry->Ctrl.Value & 0x70000000u;
                if (((v6 - 0x30000000) & 0xCFFFFFFFu) != 0 || v6 == 0x60000000u) {
                    break;
                }
            }
            StreamRequest *pRight = pLowest->pRight;
            __int64 pLowestAddr = (__int64)pLowest;
            successor = nullptr;
            if (pRight != nullptr) {
                successor = pLowest->pRight;
                for (StreamRequest *i = pRight->pLeft; i != nullptr; i = i->pLeft) {
                    successor = i;
                }
            } else {
                __int64 v11 = pLowest->ParentAndBlack & 0xFFFFFFFFFFFFFFFE;
                while (v11 != 0) {
                    if (successor != nullptr) {
                        break;
                    }
                    StreamRequest *pNode = (StreamRequest *)v11;
                    if (pNode->pLeft == (StreamRequest *)pLowestAddr) {
                        successor = pNode;
                    } else {
                        pLowestAddr = v11;
                        v11 = pNode->ParentAndBlack & 0xFFFFFFFFFFFFFFFE;
                    }
                }
            }
            if (pLowest == pStreamer->pLowest) {
                pStreamer->pLowest = successor;
            }
            FUN_14036e8d0(pLowest);
            *pLowest->ppTableSlot = pStreamer->pTombstone;
            pLowest->ppTableSlot = nullptr;
            --pStreamer->TableActive;
            pLowest->pRight = *appDeadHead;
            *appDeadHead = pLowest;
            pLowest = successor;
        } while (successor != nullptr);
    }
    return pLowest;
}
}   // namespace f4m_14036cfb0
