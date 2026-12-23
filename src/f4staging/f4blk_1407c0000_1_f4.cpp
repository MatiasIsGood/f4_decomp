// src/f4staging/f4blk_1407c0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1407c1640
namespace f4m_1407c1640 {
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    long refCount;
};

extern NiAVObject *DAT_145a544d8, *DAT_145a544d0, *DAT_145a544c8;
extern void* DAT_1458d0aa8;
extern void FUN_1427af590(void* self, NiAVObject* ap3D);
class BGSTerrainManager;
extern BGSTerrainManager* DAT_145a54488;
extern void FUN_1407c2490(BGSTerrainManager* self, bool abUnloadStaticData, bool abShutdown);
extern void FUN_1407c39e0(BGSTerrainManager* self);
extern void FUN_141b10fc0(BSTArrayBase*);
extern void FUN_141b11250(BSTArrayHeapAllocator*);
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned* apuiInitFence);

class BGSTerrainNode {
public:
    ~BGSTerrainNode();
    static void operator delete(void* block) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(block, false);
    }
};

template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~BSTArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

class TESWorldSpace;
class BGSTerrainManager {
    bool bMapMode;
    TESWorldSpace* pWorld;
    BGSTerrainNode* pRootNode;
    char terrainSettings[0x50];
    BSTArray<BGSTerrainNode*> UpdateNodes;
    unsigned uiNextUpdateNode;
    BSTArray<BGSTerrainNode*> ImmediateUpdates;
    BSSpinLock ImmediateUpdateLock;
    bool bLockedLOD;
    unsigned uiLockedTerrainLOD, uiLockedObjectLOD, uiTotalChildNodes;
    unsigned char *pChildNodeBufferStart, *pChildNodeBufferCurr, *pChildNodeBufferEnd;
    unsigned uiNodeCount, LoadedRectUpdateDelay;
    float InteriorAdjustedOffset[3];
    BSTArray<BGSTerrainNode*> FadeNodeA;
public:
    ~BGSTerrainManager();
};

// src: PC_PDB_2019 0x1407c1640
BGSTerrainManager::~BGSTerrainManager() {
    MemoryContext context(0x51);
    if (DAT_1458d0aa8) {
        if (DAT_145a544d8)
            FUN_1427af590(DAT_1458d0aa8, DAT_145a544d8);
        if (DAT_145a544d0)
            FUN_1427af590(DAT_1458d0aa8, DAT_145a544d0);
    }
    FUN_1407c2490(this, true, true);
    DAT_145a54488 = this == DAT_145a54488 ? 0 : DAT_145a54488;
    unsigned char* root = reinterpret_cast<unsigned char*>(pRootNode);
    if (root < pChildNodeBufferStart || root >= pChildNodeBufferEnd)
        delete pRootNode;
    FUN_1407c39e0(this);
    NiAVObject* old = DAT_145a544c8;
    if (old) {
        DAT_145a544c8 = 0;
        unsigned remaining = _InterlockedDecrement(&old->refCount);
        if (remaining == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_1407c1640
