// src/f4staging/f4blk_142870000_f_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x14287f4e0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14287f4e0 {
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor built for the insertion).
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14287f4e0 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, bases, layouts, virtual slots and
//      template arguments of the stand-in types; template parameter names are ours)

class BSShaderMaterial;
class BSRenderPass;

// src: PDB 1.10.155 (base, members, the primary vtable and its slots, the size 0x118)
class BSShader
{
public:
    virtual ~BSShader();
    virtual void DeleteThis();
    virtual bool SetupTechnique(unsigned int) = 0;
    virtual void RestoreTechnique(unsigned int) = 0;
    virtual void SetupMaterial(const BSShaderMaterial*);
    virtual void RestoreMaterial(const BSShaderMaterial*);
    virtual void SetupMaterialSecondary(const BSShaderMaterial*);
    virtual void SetupGeometry(BSRenderPass*) = 0;
    virtual void RestoreGeometry(void*);
    virtual void GetTechniqueName(unsigned int, char*, unsigned int);
    virtual void RecreateRendererData();
    virtual void ReloadShaders(bool);
    virtual unsigned int GetBonesVertexConstant() const;

    unsigned char unknown008[0x110];
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the constructor, the destructor, QSize,
//      operator[], InitialReserve, InsertUninitialized and Insert with their parameters); the inline
//      members with their bodies as the template defines them
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray(unsigned int auiInitialCapacity)
    {
        InitialReserve(BSTArrayAllocatorFunctor<TAllocator>(this), auiInitialCapacity, sizeof(T));
    }

    ~BSTArray()
    {
        if (data)
        {
            TAllocator::Deallocate();
            size = 0;
        }
    }

    unsigned int QSize() const { return size; }

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(data)[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(data)[aiIndex]; }

    bool Insert(unsigned int aiIndex, const T& aValue)
    {
        if (!InsertUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), data, capacity, aiIndex, sizeof(T)))
            return false;
        new (static_cast<T*>(data) + aiIndex) T(aValue);
        return true;
    }
};

// src: PDB 1.10.155 (the base, size 0x20)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(unsigned int auiInitialCapacity) : BSTArray<T, BSScrapArrayAllocator>(auiInitialCapacity) {}
};

// src: PDB 1.10.155 (members at their offsets, the size 0x58)
class BSRenderPass
{
public:
    char* pCommandBuffer;
    BSShader* pShader;
    unsigned char unknown010[0x28];
    BSRenderPass* pNext;
    BSRenderPass* pPassGroupNext;
    unsigned char unknown048[0x10];
};

namespace BSGraphics
{
    // src: PDB 1.10.155 (members, the size 0x25d0)
    class Renderer
    {
    public:
        // BSGraphics::Renderer::PopDebugMarker (src: PDB 1.10.155), which the shared map does not name at its address.
        void FUN_141d0a880();

        bool bSkipNextPresent;
        unsigned char unknown001[0x7];
        void (*ResetRenderTargets)();
        unsigned char unknown010[0x25b8];
    };

    // src: PDB 1.10.155 (the renderer object)
    extern Renderer gRenderer;
}

// src: PDB 1.10.155 (enum BATCHRENDERER_CREATION_MODE)
enum BATCHRENDERER_CREATION_MODE
{
    BRCM_NORMAL = 0x63
};

// BSBatchRenderer::pLastShader (src: PDB 1.10.155 static member; the shared map does not name its address)
extern BSShader* DAT_146732c10;
// BSBatchRenderer::uiLastPass (src: PDB 1.10.155 static member; the shared map does not name its address)
extern unsigned int DAT_146732c18;
// BSBatchRenderer::bPIXEventStarted (src: PDB 1.10.155 static member; the shared map does not name its address)
extern bool DAT_146732c1c;
// BSBatchRenderer::pLastMaterial (src: PDB 1.10.155 static member; the shared map does not name its address)
extern const BSShaderMaterial* DAT_146732c20;

// src: PDB 1.10.155 (class, the nested pass group, members at their offsets, the statics, the size 0x480, the
//      primary vtable)
class BSBatchRenderer
{
public:
    // src: PDB 1.10.155 (members at their offsets, the size 0x10)
    class PassGroup
    {
    public:
        BSRenderPass* pPassHead;
        unsigned int uiPassEnum;
        unsigned short usNextPassGroup;
        unsigned short usCommandBufferPasses;
    };

    class GeometryGroup;
    struct CommandBufferPassesData;
    struct CommandBufferPassesDataEntry;
    struct SimpleListCache;

    BSBatchRenderer(BATCHRENDERER_CREATION_MODE);
    virtual ~BSBatchRenderer();

    void RenderBatchesInOrder(int aiShader, bool abAlphaPass);
    static bool RenderPassImmediately(BSRenderPass* apRenderpass, unsigned int uicurrentPass, bool abAlphaPass);
    static void RenderPassImmediatelySameTechnique(BSRenderPass* apRenderpass, bool abAlphaPass);

    static const unsigned int usNextPassGroupNullC = 0xffff;
    static bool bRegisterCommandBuffers;
    static SimpleListCache CacheInfo;
    static int iGroupingAlphas;
    static bool bAlphaGroupZPrePass;
    static GeometryGroup* pCurrentAlphaGroup;
    static const unsigned int uiGroupingAlphasGroupMax;

    BSTArray<PassGroup, BSTArrayHeapAllocator> RenderPassA[13];
    unsigned char unknown140[0x1a0];
    unsigned int kActivePassIndexListA[13][2];
    unsigned int uiCurrentFirstPass;
    unsigned int uiCurrentLastPass;
    bool bAutoClearPasses;
    unsigned char unknown351[0x480 - 0x351];
};

void BSBatchRenderer::RenderBatchesInOrder(int aiShader, bool abAlphaPass)
{
    unsigned int uiPassCount = RenderPassA[aiShader].size; // Q14: the pass count, kept for the bytes (650 B with it, 650 B without but the two allocator table pointers swap registers; the PDB lists no such local)
    bool bAutoClear = bAutoClearPasses; // Q14: the auto-clear flag, kept for the bytes (650 B with it, 646 B without; the PDB lists no such local)
    BSScrapArray<unsigned int> orderA(uiPassCount);

    for (unsigned int uiPassGroupIndex = kActivePassIndexListA[aiShader][0]; uiPassGroupIndex != usNextPassGroupNullC; uiPassGroupIndex = RenderPassA[aiShader][uiPassGroupIndex].usNextPassGroup)
    {
        unsigned int uiPassEnum = RenderPassA[aiShader][uiPassGroupIndex].uiPassEnum;
        unsigned int uiInsertIndex = 0;
        if (orderA.size)
        {
            for (unsigned int* pOrder = &orderA[0]; uiInsertIndex < orderA.size; ++uiInsertIndex, ++pOrder)
            {
                if (RenderPassA[aiShader][*pOrder].uiPassEnum > uiPassEnum)
                    break;
            }
        }
        orderA.Insert(uiInsertIndex, uiPassGroupIndex);
    }

    for (unsigned int uiOrderIndex = 0; uiOrderIndex < orderA.size; ++uiOrderIndex)
    {
        unsigned int uiPassGroupIndex = orderA[uiOrderIndex]; // Q14: the ordered group index, kept for the bytes (650 B with it, 660 B without; the PDB lists no such local)
        BSRenderPass* pRenderPass = RenderPassA[aiShader][uiPassGroupIndex].pPassHead;
        if (pRenderPass)
        {
            if (RenderPassImmediately(pRenderPass, RenderPassA[aiShader][uiPassGroupIndex].uiPassEnum, abAlphaPass))
            {
                for (BSRenderPass* pNextPass = pRenderPass->pPassGroupNext; pNextPass; pNextPass = pNextPass->pPassGroupNext)
                    RenderPassImmediatelySameTechnique(pNextPass, abAlphaPass);
            }
            if (DAT_146732c10)
                DAT_146732c10->RestoreTechnique(DAT_146732c18);
            if (DAT_146732c1c)
                BSGraphics::gRenderer.FUN_141d0a880();
            DAT_146732c10 = 0;
            DAT_146732c18 = 0;
            DAT_146732c20 = 0;
        }
        if (bAutoClear)
            RenderPassA[aiShader][uiPassGroupIndex].pPassHead = 0;
    }

    if (bAutoClear)
        kActivePassIndexListA[(unsigned int)aiShader][0] = kActivePassIndexListA[(unsigned int)aiShader][1] = usNextPassGroupNullC;
}
}   // namespace f4m_14287f4e0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
