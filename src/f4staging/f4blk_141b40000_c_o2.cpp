// src/f4staging/f4blk_141b40000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <Windows.h>
#include "BSTArray.h"
#include "BSReadWriteLock.h"
#include <string.h>

// @f4 0x141b4c090
namespace f4m_141b4c090 {
struct QueueItem;

struct QueueCursor
{
    volatile uint32_t index;
    uint8_t cacheSeparation[124];
};

struct ItemQueue
{
    QueueItem* entries[8192];
    QueueCursor read;
    QueueCursor write;
};

QueueItem* FUN_141b4c090(ItemQueue* queue)
{
    if (queue->read.index == queue->write.index)
        return 0;

    QueueItem* item = queue->entries[queue->read.index];
    queue->read.index = (queue->read.index + 1) & 8191;
    _mm_mfence();
    return item;
}
}   // namespace f4m_141b4c090

// @f4 0x141b4c0d0
namespace f4m_141b4c0d0 {
// src: reasoned; an eight-entry single-consumer ring (items, then read and write positions)
struct Ring_141b4c0d0 {
    void* items[8];                // 00
    char unk40[0x40];
    volatile unsigned int read;    // 80
    char unk84[0x7c];
    volatile unsigned int write;   // 100
};

// src: reasoned; pops the next item, or null when the ring is empty. Name unknown.
void* FUN_141b4c0d0(Ring_141b4c0d0* ring)
{
    if (ring->read == ring->write) {
        return 0;
    }
    void* item = ring->items[ring->read];
    ring->read = (ring->read + 1) & 7;
    _mm_mfence();
    return item;
}
}   // namespace f4m_141b4c0d0

// @f4 0x141b4c110
namespace f4m_141b4c110 {
// Does nothing (an empty override or callback).
void FUN_141b4c110()
{
}
}   // namespace f4m_141b4c110

// @f4 0x141b4c120
namespace f4m_141b4c120 {
struct Object;

struct Object
{
    uint8_t pad0[0x130000];
    unsigned char m130000; // +0x130000
};

void FUN_141b4aab0(void*);

void FUN_141b4c120(Object* apArg1)
{
    FUN_141b4aab0(&apArg1->m130000);
}
}   // namespace f4m_141b4c120

// @f4 0x141b4c130
namespace f4m_141b4c130 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void FUN_141b4ac20(void*);

void FUN_141b4c130(Object* apArg1)
{
    FUN_141b4ac20(&apArg1->m100);
}
}   // namespace f4m_141b4c130

// @f4 0x141b4c140
namespace f4m_141b4c140 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_141b4c140(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_141b4c140

// @f4 0x141b4c150
namespace f4m_141b4c150 {
// src: reasoned layout: two 32-bit positions
struct Queue_141b4c150 {
    char unk00[0x10];
    volatile unsigned int head;   // 10
    unsigned int unk14;  // 14
    volatile unsigned int tail;   // 18
};

// src: reasoned; true when the two positions are equal (empty). Name unknown.
bool FUN_141b4c150(const Queue_141b4c150* queue)
{
    return queue->head == queue->tail;
}
}   // namespace f4m_141b4c150

// @f4 0x141b4c160
namespace f4m_141b4c160 {
// movzx eax, byte ptr [rcx + 0x275]. // src: reasoned name

unsigned char FUN_141b4c160(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x275);
}
}   // namespace f4m_141b4c160

// @f4 0x141b4c170
namespace f4m_141b4c170 {
struct LS { volatile long v; };
extern LS DAT_145be7dd0;
extern "C" {
    extern int DAT_145be8058;
    extern char DAT_145be7de0;
    extern char DAT_142bfdd70;
    void FUN_141b4a180(void*);
    void FUN_142936bcc(void*);
    __declspec(dllimport) void __stdcall Sleep(uint32_t);
}

class Factory {
public:
    void* FUN_141b4c170();
};

void* Factory::FUN_141b4c170()
{
    long state = DAT_145be7dd0.v;
    if (state != 2) {
        long old = _InterlockedCompareExchange(&DAT_145be7dd0.v, 1, 0);
        state = old;
        if (old == 1) {
            for (uint32_t i = 0; ; ) {
                if (i < 10000) { ++i; Sleep(0); }
                else Sleep(1);
                state = DAT_145be7dd0.v;
                if (state != 1) break;
            }
        }
    }
    int flags = DAT_145be8058;
    void* obj = &DAT_145be7de0;
    if (!(flags & 1)) {
        flags |= 1;
        DAT_145be8058 = flags;
        FUN_141b4a180(obj);
        FUN_142936bcc(&DAT_142bfdd70);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145be7dd0.v = 2;
    }
    return obj;
}
}   // namespace f4m_141b4c170

// @f4 0x141b4c460
namespace f4m_141b4c460 {
struct Object;

struct Object
{
	unsigned int u0;
};

unsigned __int64 FUN_141b47850(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_141b4c460(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	unsigned __int64 r0 = FUN_141b47850(apThis, auiArg1, auiArg2, auiArg3, auiArg4);
	unsigned __int64 v0 = r0;
	apThis->u0 = apThis->u0 & 0x80000000;
	apThis->u0 = apThis->u0 | (unsigned int)v0;
}
}   // namespace f4m_141b4c460

// @f4 0x141b4c490
namespace f4m_141b4c490 {
struct Object;

struct Object
{
    void* unknown000;
    uint8_t unknown008[0x8];
    uint8_t unknown010[0x4];
    uint32_t unknown014;
    uint32_t unknown018;
    bool unknown01c;
};

bool FUN_141b4cda0(void*, void*, void*, void*, uint64_t, uint64_t, uint32_t, uint8_t*, uint32_t*, uint8_t*, bool, void*);  // BSSystemFileStreamer::Streamer::Request (src: PDB 1.10.155)
void FUN_141b4eb70(void*, uint8_t*, uint32_t, bool, void*);  // BSSystemFileStreamer::Streamer::WaitOnSignalCount (src: PDB 1.10.155)

bool FUN_141b4c490(void* object, void* entry, void* node, void* item, uint64_t value, uint64_t count, Object* object2)
{
    bool flag;

    flag = FUN_141b4cda0(object, entry, node, item, value, count, object2->unknown014, object2->unknown010, &object2->unknown018, object2->unknown008, object2->unknown01c, object2->unknown000);
    if (flag)
    {
        FUN_141b4eb70(object, object2->unknown010, object2->unknown018, object2->unknown01c, object2->unknown000);
    }
    return flag;
}
}   // namespace f4m_141b4c490

// @f4 0x141b4c540
namespace f4m_141b4c540 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);

class BSSystemFile;

// src: PC_PDB_2019 (class name).  A Win32 event.
class BSEventFlag {
public:
    void Set() { SetEvent(hEvent); }

    void* hEvent;
};

// src: PC_PDB_2019 (namespace, class and member names).  Reasoned layouts.
namespace BSSystemFileStreamer {

    struct ID {
        unsigned int uiValue;
    };

    // How an asynchronous read reports back.
    struct AsyncParams {
        BSEventFlag* pDoneEvent;               // +0x00
        unsigned __int64 uiBytesRead;          // +0x08
        volatile unsigned int uiCompleted;     // +0x10
        unsigned int uiPriority;               // +0x14
        volatile unsigned int uiQueued;        // +0x18
        bool bHighPriority;                    // +0x1c
    };

    class Streamer {
    public:
        virtual ~Streamer();

        bool Request(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 aSize,
                     unsigned __int64 aOffset, unsigned int auiPriority, volatile unsigned int* apCompleted,
                     unsigned int& aruiQueued, unsigned __int64* apBytesRead, bool abHighPriority, BSEventFlag* apDoneEvent);
        bool ReadAtAsync(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 aSize,
                         unsigned __int64 aOffset, AsyncParams& arParams);

        char Unknown08[0x110];
        BSEventFlag ControlHasWork;   // +0x118
    };

    // src: PC_PDB_2019 0x141b4c540
    bool Streamer::ReadAtAsync(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 aSize,
                               unsigned __int64 aOffset, AsyncParams& arParams)
    {
        const bool bResult = Request(apFile, arID, apBuffer, aSize, aOffset, arParams.uiPriority, &arParams.uiCompleted,
                                     const_cast<unsigned int&>(arParams.uiQueued), &arParams.uiBytesRead, arParams.bHighPriority, arParams.pDoneEvent);
        if (bResult && arParams.uiCompleted != arParams.uiQueued) {
            ControlHasWork.Set();
        }
        return bResult;
    }

}  // namespace BSSystemFileStreamer
}   // namespace f4m_141b4c540

// @f4 0x141b4c5f0
namespace f4m_141b4c5f0 {
class BSSystemFile;
class BSEventFlag {public:HANDLE hEvent;void Set(){SetEvent(hEvent);}};
namespace BSSystemFileStreamer {
struct ID {unsigned uiID;};
class Streamer { unsigned __int64 field000; unsigned __int64 field008; unsigned __int64 field010; unsigned __int64 field018; unsigned __int64 field020; unsigned __int64 field028; unsigned __int64 field030; unsigned __int64 field038; unsigned __int64 field040; unsigned __int64 field048; unsigned __int64 field050; unsigned __int64 field058; unsigned __int64 field060; unsigned __int64 field068; unsigned __int64 field070; unsigned __int64 field078; unsigned __int64 field080; unsigned __int64 field088; unsigned __int64 field090; unsigned __int64 field098; unsigned __int64 field0a0; unsigned __int64 field0a8; unsigned __int64 field0b0; unsigned __int64 field0b8; unsigned __int64 field0c0; unsigned __int64 field0c8; unsigned __int64 field0d0; unsigned __int64 field0d8; unsigned __int64 field0e0; unsigned __int64 field0e8; unsigned __int64 field0f0; unsigned __int64 field0f8; unsigned __int64 field100; unsigned __int64 field108; unsigned __int64 field110; public:BSEventFlag ControlHasWork;bool Request(BSSystemFile const* apFile, ID const& arID, void* apBuffer, unsigned __int64 aSize, unsigned __int64 aOffset, unsigned aPriority, volatile unsigned* apSignal, unsigned& arSignalsToWait, unsigned __int64* apRead, bool abCache, BSEventFlag* apEventFlag);bool ReadAtAsync(BSSystemFile const* apFile, ID const& arID, void* apBuffer, unsigned __int64 aSize, unsigned __int64 aOffset, unsigned aPriority, volatile unsigned* apSignal, unsigned& arSignalsToWait, unsigned __int64* apRead, bool abCache, BSEventFlag* apEventFlag);};
// src: PC_PDB_2019 0x141b4c5f0
bool Streamer::ReadAtAsync(BSSystemFile const* apFile, ID const& arID, void* apBuffer, unsigned __int64 aSize, unsigned __int64 aOffset, unsigned aPriority, volatile unsigned* apSignal, unsigned& arSignalsToWait, unsigned __int64* apRead, bool abCache, BSEventFlag* apEventFlag){bool result=Request(apFile,arID,apBuffer,aSize,aOffset,aPriority,apSignal,arSignalsToWait,apRead,abCache,apEventFlag);if(result&&*apSignal!=arSignalsToWait)ControlHasWork.Set();return result;}
}
}   // namespace f4m_141b4c5f0

// @f4 0x141b4c7d0
namespace f4m_141b4c7d0 {
// MemoryManager instance storage and init fence. // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// Key/value storage plus overflow chain of a scatter-table entry. // src: PDB 1.10.155
struct ScatterEntry
{
    unsigned __int64 Key;
    unsigned int Value;
    ScatterEntry* pNext;
};

// Layout of the scatter table up to its table pointer. // src: PDB 1.10.155
struct ScatterTable
{
    char Reserved[4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
    char Gap18[8];
    ScatterEntry* pTable;
};

// MemoryManager helpers. // src: PDB 1.10.155
void* FUN_141b0efd0(void* aBuffer, size_t aSize, int aArg3, bool aArg4);
void FUN_141b0f2e0(void* aBuffer, void* aPtr, bool aArg3);
void FUN_141b0f450(void* aBuffer, void* aFence);

// CRC and insertion helpers. // src: PDB 1.10.155
void FUN_141b10830(unsigned int* aCrcOut, unsigned __int64 aKey, int aArg3);
void FUN_141b4e3b0(void* aSelf, ScatterEntry* aNewTable, unsigned int aCrc, ScatterEntry* aEntry);

// Rehash the scatter table into a larger slot array, reinserting live entries.
// src: PDB 1.10.155
void FUN_141b4c7d0(ScatterTable* aTable)
{
    unsigned int uiSize = aTable->uiSize;
    ScatterEntry* pOldTable = aTable->pTable;
    unsigned int newSize = uiSize ? 2 * uiSize : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScatterEntry* pNewTable =
        (ScatterEntry*)FUN_141b0efd0(&DAT_1438cc980, (unsigned __int64)newSize * 24, 0, false);

    aTable->uiSize = newSize;
    aTable->uiFree = newSize;
    aTable->pTable = pNewTable;
    aTable->uiLastFree = newSize;

    if (pNewTable != nullptr && newSize != 0)
    {
        ScatterEntry** pNext = &pNewTable->pNext;
        do
        {
            *pNext = nullptr;
            pNext += 3;
            --newSize;
        } while (newSize != 0);
    }

    if (pOldTable != nullptr)
    {
        for (ScatterEntry* entry = pOldTable; uiSize != 0; entry += 1)
        {
            --uiSize;
            if (entry->pNext != nullptr)
            {
                unsigned int crc;
                FUN_141b10830(&crc, entry->Key, 0);
                FUN_141b4e3b0(aTable, aTable->pTable, crc, entry);
            }
        }

        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, pOldTable, false);
    }
}
}   // namespace f4m_141b4c7d0

// @f4 0x141b4c8f0
namespace f4m_141b4c8f0 {
extern unsigned char DAT_142c17500[];
__int64 FUN_141b4aab0(__int64, __int64);

__int64 FUN_141b4c8f0(__int64 a0, __int64 a1)
{
    
    __int64 v1005;
    __int64 v1006;
    
    __int64 v1009;
    __int64 v1014;
    unsigned int v1023;
    __int64 v1024;
    __int64 v1004;
    auto t1 = *(__int64*)((char*)((__int64)(a0)) + 472);
    v1004 = (__int64)(t1);
    v1005 = (__int64)((__int64)(a1));
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
    __int64 v1007;
    v1007 = (__int64)(*(__int64*)((char*)(v1006) + 112));
    {
      __int64 v1008;
    v1008 = (__int64)(*(__int64*)((char*)(v1006) + 64));
    v1009 = (__int64)(v1004 + (__int64)1376768);
    v1014 = (__int64)FUN_141b4aab0((__int64)(v1009), (__int64)(v1006));
    if (v1007 != (__int64)0) {
        v1023 = (unsigned int)(*(int*)((char*)(v1007)));
        {
              __int64& v1014_in1 = v1014;
              unsigned int& v1023_in1 = v1023;
              __int64& v1007_in1 = v1007;
              v1014_in1 = (unsigned int)(v1023_in1 + (unsigned int)1);
              *(int*)((char*)(v1007_in1)) = (int)((unsigned int)(v1014_in1));
          }
    }
    if (v1008 != (__int64)0) {
        v1024 = (__int64)(*(__int64*)((char*)(v1008)));
        v1014 = (__int64)((__int64 (*)(__int64))((__int64)(*(__int64*)DAT_142c17500)))((__int64)(v1024));
    }
    }
    *(__int64*)((char*)(v1005)) = (__int64)((__int64)0);
    return (__int64)(v1014);
}
}   // namespace f4m_141b4c8f0

// @f4 0x141b4c950
namespace f4m_141b4c950 {
struct TaggedRBNode_141b4c950 {
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    TaggedRBNode_141b4c950* left;
    TaggedRBNode_141b4c950* right;
    TaggedRBNode_141b4c950** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_141b4c950* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141b4c950*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141b4c950* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool FUN_141b48c20(TaggedRBNode_141b4c950** rootPtr, TaggedRBNode_141b4c950*& x, TaggedRBNode_141b4c950*& xParent);
extern bool FUN_141b48f10(TaggedRBNode_141b4c950** rootPtr, TaggedRBNode_141b4c950*& x, TaggedRBNode_141b4c950*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_141b4c950(TaggedRBNode_141b4c950* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_141b4c950** rootPtr = node->rootPtr;
    TaggedRBNode_141b4c950* x;
    TaggedRBNode_141b4c950* xParent;
    TaggedRBNode_141b4c950* y = node;
    TaggedRBNode_141b4c950* cx;
    TaggedRBNode_141b4c950* cp;

    TaggedRBNode_141b4c950* left = node->left;
    TaggedRBNode_141b4c950* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_141b4c950* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = FUN_141b48c20(rootPtr, x, xParent);
            } else {
                done = FUN_141b48f10(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_141b4c950

// @f4 0x141b4caf0
namespace f4m_141b4caf0 {
struct TaggedRBNode_141b4caf0 {
    TaggedRBNode_141b4caf0* left;
    TaggedRBNode_141b4caf0* right;
    TaggedRBNode_141b4caf0** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_141b4caf0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141b4caf0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141b4caf0* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool FUN_141b48d60(TaggedRBNode_141b4caf0** rootPtr, TaggedRBNode_141b4caf0*& x, TaggedRBNode_141b4caf0*& xParent);
extern bool FUN_141b49050(TaggedRBNode_141b4caf0** rootPtr, TaggedRBNode_141b4caf0*& x, TaggedRBNode_141b4caf0*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_141b4caf0(TaggedRBNode_141b4caf0* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_141b4caf0** rootPtr = node->rootPtr;
    TaggedRBNode_141b4caf0* x;
    TaggedRBNode_141b4caf0* xParent;
    TaggedRBNode_141b4caf0* y = node;
    TaggedRBNode_141b4caf0* cx;
    TaggedRBNode_141b4caf0* cp;

    TaggedRBNode_141b4caf0* left = node->left;
    TaggedRBNode_141b4caf0* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_141b4caf0* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = FUN_141b48d60(rootPtr, x, xParent);
            } else {
                done = FUN_141b49050(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_141b4caf0

// @f4 0x141b4ccb0
namespace f4m_141b4ccb0 {
struct RBNode_141b4ccb0 {
    char pad[0x20];
    RBNode_141b4ccb0* left;
    RBNode_141b4ccb0* right;
    uint64_t pad30;
    uint64_t parentColor;

    bool IsBlack() const { return (parentColor & 1) != 0; }
    RBNode_141b4ccb0* GetParent() const { return (RBNode_141b4ccb0*)(parentColor & ~(uint64_t)1); }
    void SetColor(bool black) {
        uint64_t v = parentColor;
        if (black) v |= 1; else v &= ~(uint64_t)1;
        parentColor = v;
    }
    void SetParent(RBNode_141b4ccb0* p) {
        uint64_t v = parentColor & 1;
        parentColor = v | (uint64_t)p;
    }
};

void FUN_141b4ccb0(RBNode_141b4ccb0** root, RBNode_141b4ccb0* oldNode, RBNode_141b4ccb0* newNode) {
    newNode->SetColor(oldNode->IsBlack());
    RBNode_141b4ccb0* parent = oldNode->GetParent();
    newNode->SetParent(parent);
    if (!parent) {
        *root = newNode;
    } else if (parent->left == oldNode) {
        parent->left = newNode;
    } else {
        parent->right = newNode;
    }
    RBNode_141b4ccb0* l = oldNode->left;
    newNode->left = l;
    if (l) l->SetParent(newNode);
    RBNode_141b4ccb0* r = oldNode->right;
    newNode->right = r;
    if (r) r->SetParent(newNode);
    newNode->pad30 = (uint64_t)root;
}
}   // namespace f4m_141b4ccb0

// @f4 0x141b4cd30
namespace f4m_141b4cd30 {
struct Arg6;

struct Member8_Arg6
{
	char data[0x8];
};

struct Member10_Arg6
{
	char data[0x4];
};

struct Member18_Arg6
{
	char data[0x4];
};

struct Arg6
{
	unsigned __int64 u0;
	Member8_Arg6 k8;
	Member10_Arg6 k10;
	unsigned int u14;
	Member18_Arg6 k18;
	unsigned char u1c;
};

void FUN_141b4cda0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, void*, void*, void*, unsigned char, unsigned __int64);

void FUN_141b4cd30(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, Arg6* apArg6)
{
	FUN_141b4cda0(auiArg0, auiArg1, auiArg2, auiArg3, auiArg4, auiArg5, apArg6->u14, &apArg6->k10, &apArg6->k18, &apArg6->k8, (unsigned char)apArg6->u1c, apArg6->u0);
}
}   // namespace f4m_141b4cd30

// @f4 0x141b4cda0
namespace f4m_141b4cda0 {
class BSSystemFile;
class BSEventFlag;

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock) {
            pLock->UnlockRead();
        }
    }

    BSReadWriteLock* pLock;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

namespace BSSystemFileStreamer
{
    struct ID
    {
        unsigned int uiID;
    };

    struct Entry
    {
        Entry* pLeft;
        Entry* pRight;
        unsigned __int64 uiPageNo;
        unsigned __int64 uiTotalBytes;
        Entry** ppTableSlot;
        void* pBuffer;
        void* pWaiting;
        unsigned __int64 uiFileVersion;
        Entry* pReloadRight;
        unsigned int uiID;
        volatile unsigned int uiBusy;
        long PinCtrl;
        unsigned int Referenced;
        unsigned int IsHot;
        uint8_t unknown054[4];
    };

    class Streamer
    {
    public:
        virtual ~Streamer();

        Entry* AcquirePinnedEntry(const ID& arID, unsigned __int64 aOffset, unsigned __int64 aFileVersion);
        bool Request(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 aSize,
            unsigned __int64 aOffset, unsigned int aPriority, volatile unsigned int* apSignal, unsigned __int64* apRead,
            bool abCache, BSEventFlag* apEventFlag);
        bool Request(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 aSize,
            unsigned __int64 aOffset, unsigned int aPriority, volatile unsigned int* apSignal,
            unsigned int& arSignalsToWait, unsigned __int64* apRead, bool abCache, BSEventFlag* apEventFlag);

        uint8_t unknown008[0x30];
        BSTArray<unsigned __int64, BSTArrayHeapAllocator> FileVersionA;
        BSReadWriteLock FileVersionProtect;
    };
}

using namespace BSSystemFileStreamer;

// src: PC_PDB_2019 0x141b4cda0
bool Streamer::Request(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 aSize,
    unsigned __int64 aOffset, unsigned int aPriority, volatile unsigned int* apSignal, unsigned int& arSignalsToWait,
    unsigned __int64* apRead, bool abCache, BSEventFlag* apEventFlag)
{
    bool bResult = true;
    if (abCache) {
        unsigned __int64 uiCached = 0;
        if (aSize) {
            unsigned int uiID = arID.uiID;
            unsigned __int64 uiOffset = aOffset;
            unsigned __int64 uiOffsetInPage = static_cast<unsigned __int16>(aOffset);
            unsigned __int64 uiRemaining = aSize;
            unsigned __int64 uiChunkSize = aSize;
            if (0x10000 - uiOffsetInPage < aSize) {
                uiChunkSize = 0x10000 - uiOffsetInPage;
            }
            unsigned __int64 uiFileVersion;
            {
                BSAutoReadLock autoLock(&FileVersionProtect);
                uiFileVersion = FileVersionA[uiID];
            }
            char* pBufferCursor = static_cast<char*>(apBuffer);
            do {
                Entry* pEntry = AcquirePinnedEntry(arID, uiOffset, uiFileVersion);
                if (pEntry) {
                    unsigned __int64 uiAvailable = uiOffsetInPage < pEntry->uiTotalBytes ? pEntry->uiTotalBytes - uiOffsetInPage : 0;
                    unsigned __int64 uiCopySize = uiChunkSize < uiAvailable ? uiChunkSize : uiAvailable;
                    if (uiCopySize) {
                        memcpy_s(pBufferCursor, uiCopySize, static_cast<char*>(pEntry->pBuffer) + uiOffsetInPage, uiCopySize);
                        uiCached += uiCopySize;
                        uiRemaining -= uiCopySize;
                        uiOffset += uiCopySize;
                        pBufferCursor += uiCopySize;
                        uiChunkSize = uiRemaining > 0x10000 ? 0x10000 : uiRemaining;
                        uiOffsetInPage = 0;
                    }
                    if (!uiCopySize || (pEntry->uiTotalBytes < 0x10000 && uiCopySize == uiAvailable)) {
                        uiRemaining = 0;
                    }
                    _InterlockedDecrement(&pEntry->PinCtrl);
                } else {
                    bResult = Request(apFile, arID, pBufferCursor, uiChunkSize, uiOffset, aPriority, apSignal, apRead, abCache, apEventFlag);
                    if (bResult) {
                        uiRemaining -= uiChunkSize;
                        uiOffset += uiChunkSize;
                        pBufferCursor += uiChunkSize;
                        uiChunkSize = uiRemaining;
                        if (uiRemaining > 0x10000) {
                            uiChunkSize = 0x10000;
                        }
                        uiOffsetInPage = 0;
                        ++arSignalsToWait;
                    }
                }
            } while (uiRemaining && bResult);
        }
        if (apRead) {
            _InterlockedExchangeAdd64(reinterpret_cast<__int64*>(apRead), static_cast<__int64>(uiCached));
        }
        return bResult;
    }
    bool bPhysicalResult = Request(apFile, arID, apBuffer, aSize, aOffset, aPriority, apSignal, apRead, false, apEventFlag);
    arSignalsToWait += static_cast<unsigned char>(bPhysicalResult);
    return bPhysicalResult;
}
}   // namespace f4m_141b4cda0
