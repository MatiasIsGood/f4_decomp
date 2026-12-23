// src/f4staging/f4blk_142880000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x142881150
namespace f4m_142881150 {
extern void FUN_1428806f0(void* self, int aiShader);

extern __declspec(thread) unsigned DAT_146a8c9c0;
extern __declspec(thread) int DAT_146a8d564;
extern __declspec(thread) void* DAT_146a8d568;
extern __declspec(thread) bool DAT_146a8d560;

struct RenderHeapScope {
    unsigned previous;
    RenderHeapScope() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 30; }
    ~RenderHeapScope() { DAT_146a8c9c0 = previous; }
};

class NiBound {
public:
    NiPoint3 kCenter;
    float fRadius;
};

class NiCamera {
public:
    char cameraData[0x70];
    NiPoint3 kWorldDirection;
};

static __forceinline float Dot(const NiPoint3& a, const NiPoint3& b)
{
    return a.y * b.y + a.x * b.x + a.z * b.z;
}

class BSBatchRenderer {
public:
    struct GeometryGroup {
        void* pRenderer;
        void* pHead;
        void* pTail;
        float fDepth;
        unsigned int uiPassCount;
        unsigned char ucFlags;
        unsigned char ucGroup;
        unsigned char ucPad[6];

        void ClearPasses(int aiShader) { FUN_1428806f0(this, aiShader); }
    };

    void StartGroupingAlphas(const NiBound& aBound, bool abZPrePass, const NiCamera* apCamera, bool abGetSortByClosestPoint);

    char renderData[0x418];
    unsigned int uiGroupingAlphasGroupCount;
    char pad41C[4];
    GeometryGroup* pGroupingAlphasGroup;
};

// src: PC_PDB_2019 0x142881150
void BSBatchRenderer::StartGroupingAlphas(const NiBound& aBound, bool abZPrePass, const NiCamera* apCamera, bool abGetSortByClosestPoint)
{
    RenderHeapScope heap;
    if (DAT_146a8d564 == 0 && apCamera) {
        unsigned int uiCount = uiGroupingAlphasGroupCount;
        if (uiCount < 0x1ff) {
            unsigned int uiNext = uiCount + 1;
            uiGroupingAlphasGroupCount = uiNext;
            uiCount = uiNext < 0x1ff ? uiNext : 0x1ff;
        }
        GeometryGroup* pGroup = &pGroupingAlphasGroup[uiCount - 1];
        pGroup->ClearPasses(13);
        unsigned int uiZ = abZPrePass;
        NiPoint3 kDir = apCamera->kWorldDirection;
        float fDepth = Dot(aBound.kCenter, kDir);
        pGroup->fDepth = abGetSortByClosestPoint ? fDepth - aBound.fRadius : fDepth;
        if (!uiZ)
            pGroup->ucFlags |= 1;
        else
            pGroup->ucFlags &= 0xfe;
        DAT_146a8d568 = pGroup;
        DAT_146a8d560 = abZPrePass;
    }
    if (apCamera)
        ++DAT_146a8d564;
}
}   // namespace f4m_142881150

// @f4 0x142881290
namespace f4m_142881290 {
// Thread-local state: the current memory context, and the alpha grouping state of the batch renderer.
extern __declspec(thread) int DAT_146a8c9c0;
extern __declspec(thread) int DAT_146a8d564;
extern __declspec(thread) bool DAT_146a8d560;

class BSBatchRenderer {
public:
    class GeometryGroup;

    virtual ~BSBatchRenderer();
    void StopGroupingAlphas();

    uint8_t renderPassData[0x408];
    GeometryGroup* pAlphaGroup;
    unsigned int uiGroupingAlphasGroupCount;
};

extern __declspec(thread) BSBatchRenderer::GeometryGroup* DAT_146a8d568;

namespace BSMTAManager {
bool GetHasAlphaGroup(BSBatchRenderer::GeometryGroup* group);
}

// Switches the thread's memory context for the lifetime of the object.
struct MemoryContextTracker {
    explicit MemoryContextTracker(int context) : savedContext(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextTracker() { DAT_146a8c9c0 = savedContext; }

    int savedContext;
};

// Ends a run of grouped alpha geometry on this thread.  src: PC_PDB_2019 0x142881290
void BSBatchRenderer::StopGroupingAlphas()
{
    MemoryContextTracker tracker(0x1e);
    if (DAT_146a8d564 == 1) {
        if (!BSMTAManager::GetHasAlphaGroup(DAT_146a8d568))
            --uiGroupingAlphasGroupCount;
        DAT_146a8d568 = 0;
        DAT_146a8d560 = false;
    }
    int count = DAT_146a8d564 - 1;
    DAT_146a8d564 = count < 0 ? 0 : count;
}
}   // namespace f4m_142881290
