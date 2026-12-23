// src/f4staging/f4blk_142880000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1428805c0
namespace f4m_1428805c0 {
// src: PC_PDB_2019 0x1428805c0

extern "C" __declspec(thread) int DAT_146a8c9c0;
extern "C" char DAT_1438cc980[];          // the memory manager's storage
extern "C" unsigned int DAT_1438cce00;    // its initialisation state
extern "C" void FUN_141b0f450(char* apManager, unsigned int* apState);   // MemoryManager::UpdateInitState

struct MemoryContextScope
{
    MemoryContextScope(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

class BSRenderPass
{
public:
    char pad00[0x40];
    BSRenderPass* pPassGroupNext;   // +0x40
};

class BSBatchRenderer
{
public:
    enum GEOMETRY_GROUP_ENUM
    {
        GEOMETRY_GROUP_NONE = -1
    };

    explicit BSBatchRenderer(unsigned int auiInitialSize);
    void RegisterPassGeometryGroup(BSRenderPass* apPass, GEOMETRY_GROUP_ENUM aeGroup, bool abAppendPass);

    void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(auiSize, 0, false);
    }
    void operator delete(void* apMem);

    class GeometryGroup;

    char pad000[0x350];
    bool bAutoClearPasses;   // +0x350
    char pad351[0x480 - 0x351];
};

struct PersistentPassList
{
    void Add(BSRenderPass* apPass)
    {
        if (!pHead) {
            pHead = apPass;
            pTail = apPass;
        }
        else {
            pTail->pPassGroupNext = apPass;
            pTail = apPass;
        }
        apPass->pPassGroupNext = 0;
    }
    void AddHead(BSRenderPass* apPass)
    {
        BSRenderPass* pOldHead = pHead;
        if (!pOldHead)
            pTail = apPass;
        apPass->pPassGroupNext = pOldHead;
        pHead = apPass;
    }

    BSRenderPass* pHead;
    BSRenderPass* pTail;
};

class BSBatchRenderer::GeometryGroup
{
public:
    void RegisterPass(BSRenderPass* apRenderPass, bool abAddToFront, bool abAutoClearPasses);

    BSBatchRenderer* pBatchRenderer;   // +0x00
    PersistentPassList PassList;       // +0x08
    float fDepth;                      // +0x18
    unsigned int uiCount;              // +0x1c
    unsigned char ucFlags;             // +0x20
    unsigned char ucGroup;             // +0x21
};

void BSBatchRenderer::GeometryGroup::RegisterPass(BSRenderPass* apRenderPass, bool abAddToFront, bool abAutoClearPasses)
{
    MemoryContextScope kScope(0x1e);
    if ((ucFlags & 1) > 0) {
        if (abAddToFront)
            PassList.AddHead(apRenderPass);
        else
            PassList.Add(apRenderPass);
    }
    else {
        if (!pBatchRenderer)
            pBatchRenderer = new BSBatchRenderer(100);
        pBatchRenderer->bAutoClearPasses = abAutoClearPasses;
        pBatchRenderer->RegisterPassGeometryGroup(apRenderPass, GEOMETRY_GROUP_NONE, false);
    }
    ++uiCount;
}
}   // namespace f4m_1428805c0
