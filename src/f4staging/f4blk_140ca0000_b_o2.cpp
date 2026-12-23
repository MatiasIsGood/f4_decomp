// src/f4staging/f4blk_140ca0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140cab290
namespace f4m_140cab290 {

// src: PC_PDB_2019 0x140cab290

namespace {
class DeletableView { public: virtual ~DeletableView(); };
class FaceGenView { public: long refCount; };
struct EntryQueueView { void* a; void* b; void* c; };
struct EntryDBView {
    char pad[0x22700];
    EntryQueueView kReleaseQueues[64];
    // Q14: the cursor is advanced by the streaming worker, so it is read volatile
    volatile unsigned int uiQueueIndex;
};
}

// BSTArrayHeapAllocator (data +0, capacity +8) followed by BSTArrayBase (size at +0x10).
struct BSTArrayCompact {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
struct BSTEventSourceView {
    BSSpinLock kLock;
    BSTArrayCompact kSinks;
    BSTArrayCompact kPendingRegisters;
    BSTArrayCompact kPendingUnregisters;
    bool bNotifying;
    char padEventSource[0x68 - (0x8 + 3 * 0x18 + 1)];
};

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern EntryDBView* DAT_1458d0800;
    void FUN_141b0f450(char*, unsigned int*) throw();
    void FUN_141b0f2e0(char*, void*, bool) throw();
    void FUN_141b10fc0(void*) throw();
    void FUN_141b111f0(void*) throw();
    void FUN_141b11250(void*) throw();
    void FUN_140cac870(void*) throw();
    void FUN_14067d160(void*) throw();
    bool FUN_141b6e100(void*) throw();
    void FUN_1400f06c0(EntryQueueView*, void*) throw();

    void FUN_140cb7070(void*) throw();
    void FUN_1405cc030(void*) throw();
    void FUN_1402aa9c0(void*) throw();
    void FUN_140cb7430(void*) throw();
    void FUN_140cb7370(void*) throw();
    void FUN_140b44190(void*) throw();
    void FUN_140cb71f0(void*) throw();
    void FUN_140cb7130(void*) throw();
    void FUN_140b02850(void*) throw();
    void FUN_140034fd0(void*) throw();
    void FUN_140cb72b0(void*) throw();
    void FUN_140cb6d60(void*) throw();
}

static inline void DestroyArray(BSTArrayCompact* p, unsigned int zero) {
    if (p->allocator.data) {
        FUN_141b111f0(p);
        p->base.size = zero;
    }
    FUN_141b10fc0(&p->base);
    FUN_141b11250(&p->allocator);
}

class BGSChargenUtils {
public:
    // src: PC_PDB_2019 0x140cab290
    ~BGSChargenUtils() throw();
private:
    BSTEventSourceView kEventSource;
    DeletableView* pCacheNPC;
    char rest[0x540 - 0x70];
    FaceGenView* face;
    char tail[0x1352 - 0x548];
};

BGSChargenUtils::~BGSChargenUtils() throw()
{
    char* base = (char*)this;
    if (pCacheNPC)
        delete pCacheNPC;
    FUN_140cac870(this);

    void** pSlot = (void**)&face;
    FaceGenView* pFace = *(FaceGenView**)pSlot;
    if (pFace) {
        if (_InterlockedDecrement(&pFace->refCount) == 0) {
            FUN_14067d160(pFace);
            MemoryManager& mm = *(MemoryManager*)DAT_1438cc980;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450((char*)&mm, &DAT_1438cce00);
                FUN_141b0f2e0((char*)&mm, pFace, false);
        }
    }

    for (int i = 3; i >= 0; --i) {
        void* pEntry = *--pSlot;
        if (pEntry) {
            EntryDBView* db = DAT_1458d0800;
            if (FUN_141b6e100(pEntry)) {
                unsigned int step = db->uiQueueIndex + 0x3f;
                FUN_1400f06c0(&db->kReleaseQueues[(unsigned __int64)step & 0x3f], pEntry);
            }
        }
    }

    FUN_140cb7070(base + 0x4e8);
    FUN_1405cc030(base + 0x4b8);
    unsigned int zero = 0;
    FUN_1402aa9c0(base + 0x498); DestroyArray((BSTArrayCompact*)(base + 0x498), zero);
    FUN_1405cc030(base + 0x448);
    FUN_1402aa9c0(base + 0x428); DestroyArray((BSTArrayCompact*)(base + 0x428), zero);
    FUN_1405cc030(base + 0x3d8);
    FUN_1402aa9c0(base + 0x3b8); DestroyArray((BSTArrayCompact*)(base + 0x3b8), zero);
    DestroyArray((BSTArrayCompact*)(base + 0x370), zero);
    DestroyArray((BSTArrayCompact*)(base + 0x358), zero);
    DestroyArray((BSTArrayCompact*)(base + 0x338), zero);
    DestroyArray((BSTArrayCompact*)(base + 0x320), zero);
    FUN_140cb7430(base + 0x2f8);
    DestroyArray((BSTArrayCompact*)(base + 0x2d8), zero);
    FUN_140cb7370(base + 0x2b0);
    FUN_140b44190(base + 0x280);
    FUN_140cb71f0(base + 0x250);
    FUN_140cb7130(base + 0x220);
    FUN_140b02850(base + 0x1f0);
    FUN_140034fd0(base + 0x1c0);
    FUN_140cb72b0(base + 0x190);

    BSTArrayCompact* pArray = (BSTArrayCompact*)(base + 0x188);
    for (int i = 9; i >= 0; --i) {
        pArray = (BSTArrayCompact*)((char*)pArray - 0x18);
        DestroyArray(pArray, zero);
    }
    DestroyArray((BSTArrayCompact*)(base + 0x78), zero);
    FUN_140cb6d60(this);
}
}   // namespace f4m_140cab290
