// src/f4staging/f4blk_142880000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142880030
namespace f4m_142880030 {
struct AnimNode {
    uint8_t unk00[0x40];
    AnimNode* next;
};

bool FUN_14287f770(AnimNode* node, uint32_t mode, bool force);
void FUN_14287f8d0(AnimNode* node, bool force);

class PendingTask {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Finish(uint32_t result);
};

extern PendingTask* DAT_146732c10;
extern uint32_t DAT_146732c18;
extern bool DAT_146732c1c;
extern void* DAT_146732c20;
extern uint8_t DAT_1461e0900;
void FUN_141d0a880(uint8_t* event);

// Applies the update to the node and its siblings, then finishes the pending task.
uint32_t FUN_142880030(void* unused, AnimNode* node, uint32_t mode, bool force) {
    if (FUN_14287f770(node, mode, force)) {
        for (AnimNode* sibling = node->next; sibling; sibling = sibling->next) {
            FUN_14287f8d0(sibling, force);
        }
    }
    if (DAT_146732c10) {
        DAT_146732c10->Finish(DAT_146732c18);
    }
    if (DAT_146732c1c) {
        FUN_141d0a880(&DAT_1461e0900);
    }
    DAT_146732c10 = 0;
    DAT_146732c18 = 0;
    DAT_146732c20 = 0;
    return 0;
}
}   // namespace f4m_142880030

// @f4 0x1428800d0
namespace f4m_1428800d0 {
// src: PC_PDB_2019 0x1428800d0
// BSBatchRenderer::RenderCommandBufferPassesImpl

struct BSRenderPass
{
    void* pDeferredOwner;          // +0x00, passes with an owner are rendered elsewhere
    uint64_t passData[7];
    BSRenderPass* pPassGroupNext;  // +0x40
};

struct BSShader
{
    virtual void v0();
    virtual void v1();
    virtual bool SetupTechnique(uint32_t technique);   // +0x10
    virtual void RestoreTechnique(uint32_t technique); // +0x18
};

struct PassGroup
{
    BSRenderPass* pPassHead;
    uint32_t uiTechniqueID;
};

struct PassGroupArray
{
    PassGroup* pData;
    uint32_t uiCapacity;
    uint32_t uiSize;
    uint64_t allocatorData;
};

struct CommandBufferPassesData
{
    char pBuffer[0x10000];
    char** pCurrentBuffer;          // +0x10000
    CommandBufferPassesData* pNext; // +0x10008
    uint32_t uiFrame;               // +0x10010
    uint32_t OwnerIndex;            // +0x10014
};

struct Renderer;

extern BSShader* DAT_146732c10;   // current shader
extern uint32_t DAT_146732c18;    // current technique
extern bool DAT_146732c1c;        // a debug marker is pushed for the current pass
extern void* DAT_146732c20;       // current pass
extern Renderer DAT_1461e0900;

void FUN_141d0a880(Renderer* renderer);                                  // Renderer::PopDebugMarker
void FUN_141d13a10(Renderer* renderer, char** buffer);                   // Renderer::ProcessCommandBuffer
BSShader* FUN_1427d4dd0(int shader);                                     // BSShaderManager::GetShader
void FUN_14287f8d0(BSRenderPass* pass, bool alphaPass);                  // RenderPassImmediatelySameTechnique

struct BSBatchRenderer
{
    void* vtable;
    PassGroupArray RenderPassA[13]; // +0x08

    void FUN_1428800d0(int aiShaderC, CommandBufferPassesData* apCommandBufferPassesData, unsigned int auiGroupIndexC,
                       bool abAlphaPassC);
};

inline void ClearShaderAndTechnique()
{
    if (DAT_146732c10)
        DAT_146732c10->RestoreTechnique(DAT_146732c18);
    if (DAT_146732c1c)
        FUN_141d0a880(&DAT_1461e0900);
    DAT_146732c10 = 0;
    DAT_146732c18 = 0;
    DAT_146732c20 = 0;
}

void BSBatchRenderer::FUN_1428800d0(int aiShaderC, CommandBufferPassesData* apCommandBufferPassesData,
                                    unsigned int auiGroupIndexC, bool abAlphaPassC)
{
    ClearShaderAndTechnique();
    BSShader* shader = FUN_1427d4dd0(aiShaderC);
    PassGroup& group = RenderPassA[aiShaderC].pData[auiGroupIndexC];
    const uint32_t technique = group.uiTechniqueID;
    if (shader->SetupTechnique(technique))
    {
        DAT_146732c10 = shader;
        DAT_146732c18 = technique;
        *apCommandBufferPassesData->pCurrentBuffer = 0;
        FUN_141d13a10(&DAT_1461e0900, reinterpret_cast<char**>(apCommandBufferPassesData));
        for (BSRenderPass* pass = group.pPassHead; pass; pass = pass->pPassGroupNext)
        {
            if (!pass->pDeferredOwner)
                FUN_14287f8d0(pass, abAlphaPassC);
        }
    }
    else
        DAT_146732c10 = 0;
    apCommandBufferPassesData->uiFrame = 0xffffffff;
}
}   // namespace f4m_1428800d0

// @f4 0x1428801f0
namespace f4m_1428801f0 {
struct RenderPassState {
  unsigned int dirty;
  unsigned char renderBindings[0xa4];
  unsigned int depthMode;
  unsigned int stencilMode;
  unsigned int stencilState;
  unsigned int stencilReference;
  unsigned int rasterState;
  unsigned int cullMode;
  unsigned int depthBias;
  unsigned int rasterOptions;
  unsigned int blendMode;
  unsigned int blendOptions;
  unsigned int writeMode;
};

struct RenderPassContext {
  unsigned char contextData[0x1b70];
  RenderPassState state;
};

extern __declspec(thread) RenderPassContext *DAT_146a8cb20;
extern RenderPassContext *DAT_1461ddc68;

inline RenderPassState &CurrentPassState() {
  return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}

struct ActiveShader {
  virtual void Destroy() = 0;
  virtual void Reload() = 0;
  virtual bool SetupTechnique(unsigned) = 0;
  virtual void RestoreTechnique(unsigned) = 0;
};
struct RenderMaterial {
  char properties[0x30];
  unsigned __int64 flags;
};
struct RenderPass {
  char shaderData[0x10];
  RenderMaterial *material;
  void *geometry;
  char passData[0x20];
  RenderPass *next;
  unsigned technique;
};
struct PassList {
  RenderPass *first;
  RenderPass *last;
};
struct RenderManager;
extern ActiveShader *DAT_146732c10;
extern unsigned DAT_146732c18;
extern bool DAT_146732c1c;
extern void *DAT_146732c20;
extern bool DAT_1438c50a7;
extern RenderManager DAT_1461e0900;
extern void FUN_141d0a880(RenderManager *);
extern void FUN_14287f770(RenderPass *, unsigned, unsigned char);

inline void EndTechnique() {
  if (DAT_146732c10)
    DAT_146732c10->RestoreTechnique(DAT_146732c18);
  if (DAT_146732c1c)
    FUN_141d0a880(&DAT_1461e0900);
  DAT_146732c10 = 0;
  DAT_146732c18 = 0;
  DAT_146732c20 = 0;
}

inline void setDepthMode(unsigned value) {
  RenderPassState &state = CurrentPassState();
  if (state.depthMode != value) {
    state.dirty |= 4;
    state.depthMode = value;
  }
}

inline void setDepthBias(unsigned value) {
  RenderPassState &state = CurrentPassState();
  if (state.depthBias != value) {
    state.dirty |= 8;
    state.depthBias = value;
  }
}

inline void setCullMode(unsigned value) {
  RenderPassState &state = CurrentPassState();
  if (state.cullMode != value) {
    state.dirty |= 8;
    state.cullMode = value;
  }
}

void FUN_1428801f0(PassList *list, unsigned char renderFlags) {
  EndTechnique();
  for (RenderPass *pass = list->first; pass; pass = pass->next) {
    unsigned technique = pass->technique;
    if (pass->geometry) {
      RenderMaterial *material = pass->material;
      bool decal = (material->flags & (1ULL << 26)) > 0 ||
                   (material->flags & (1ULL << 27)) > 0;
      if (decal) {
        setDepthMode(1);
        setDepthBias(DAT_1438c50a7 ? 1 : 0);
      }
      if ((material->flags & (1ULL << 36)) > 0)
        setCullMode(0);
      FUN_14287f770(pass, technique, renderFlags);
      if ((material->flags & (1ULL << 36)) > 0)
        setCullMode(1);
      if (decal) {
        setDepthMode(3);
        setDepthBias(0);
      }
    }
  }
  list->first = 0;
  list->last = 0;
  EndTechnique();
}
}   // namespace f4m_1428801f0

// @f4 0x1428804e0
namespace f4m_1428804e0 {
extern "C" void FUN_1428833d0(void* self, int a, int b);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool a);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* DAT_146732c28;

struct Node_1428804e0 {
    uint8_t unk00[8];
    Node_1428804e0* next;
};

struct List_1428804e0 {
    uint32_t count;
    uint8_t unk04[4];
    Node_1428804e0* head;
};

extern "C" void FUN_1428804e0()
{
    List_1428804e0* list = static_cast<List_1428804e0*>(DAT_146732c28);
    if (list == nullptr) {
        return;
    }
    if (list->head != nullptr) {
        do {
            Node_1428804e0* node = list->head;
            Node_1428804e0* next = node->next;
            node->next = nullptr;
            Node_1428804e0* cur = list->head;
            if (cur != nullptr) {
                FUN_1428833d0(cur, 0, 0);
                if (DAT_1438cce00 != 2U) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, cur, false);
            }
            list->head = next;
            if (next == nullptr) {
                break;
            }
        } while (true);
    }
    list->count = 0;
}
}   // namespace f4m_1428804e0

// @f4 0x142880590
namespace f4m_142880590 {
// A reference-counted object: its first virtual slot releases one reference.
// src: reasoned name (vtable call with a single count argument).
struct CountedObject {
    virtual void Release(uint32_t refCount) = 0;
};

// A owning handle holding one pointer at offset 0.
// src: reasoned name.
struct ObjectHandle {
    CountedObject* object;
};

// Drops the handle's reference and clears it.
void FUN_142880590(ObjectHandle* handle) {
    CountedObject* object = handle->object;
    if (object != nullptr) {
        object->Release(1);
        handle->object = nullptr;
    }
}
}   // namespace f4m_142880590

// @f4 0x1428806f0
namespace f4m_1428806f0 {
// src: PC_PDB_2019 0x1428806f0

extern "C" __declspec(thread) int DAT_146a8c9c0;

struct MemoryContextScope
{
    MemoryContextScope(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

class BSRenderPass;

template <class T>
struct BSTArrayIterator
{
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    T& operator*() const { return *pItem; }
    T* operator->() const { return pItem; }
    T* pItem;
};

struct PassGroup
{
    BSRenderPass* pPass;
    void* pPad08;
};

struct PassGroupArray
{
    typedef BSTArrayIterator<PassGroup> iterator;
    iterator begin() { return iterator(!uiSize ? 0 : pData); }
    iterator end() { return iterator(!uiSize ? 0 : pData + uiSize); }

    PassGroup* pData;          // +0x00
    unsigned int uiCapacity;   // +0x08
    unsigned int uiPad0c;
    unsigned int uiSize;       // +0x10
    unsigned int uiPad14;
};

struct PassRange
{
    unsigned int uiStart;
    unsigned int uiEnd;
};

class BSBatchRenderer
{
public:
    enum { NUM_SHADERS = 13 };

    virtual ~BSBatchRenderer();

    __forceinline void ClearShaderPasses(int aiShader)
    {
        for (PassGroupArray::iterator it = kPassGroups[aiShader].begin(), itEnd = kPassGroups[aiShader].end(); it != itEnd; ++it)
            it->pPass = 0;
        ResetRange(aiShader);
    }

    __forceinline void ResetRange(unsigned int auiShader)
    {
        kRanges[auiShader].uiEnd = 0xFFFF;
        kRanges[auiShader].uiStart = 0xFFFF;
    }

    __forceinline void ClearRenderPasses(int aiShader)
    {
        MemoryContextScope kScope(0x1e);
        if (aiShader == NUM_SHADERS) {
            for (int i = 0; i < NUM_SHADERS; ++i)
                ClearShaderPasses(i);
        }
        else {
            ClearShaderPasses(aiShader);
        }
    }

    class GeometryGroup;

    PassGroupArray kPassGroups[NUM_SHADERS];   // +0x008
    char pad140[0x2e0 - 0x140];
    PassRange kRanges[NUM_SHADERS];            // +0x2e0
};

struct PersistentPassList
{
    void Clear()
    {
        pHead = 0;
        pTail = 0;
    }
    BSRenderPass* pHead;
    BSRenderPass* pTail;
};

class BSBatchRenderer::GeometryGroup
{
public:
    void ClearPasses(int aiShader);

    BSBatchRenderer* pBatchRenderer;   // +0x00
    PersistentPassList PassList;       // +0x08
    float fDepth;                      // +0x18
    unsigned int uiCount;              // +0x1c
    unsigned char ucFlags;             // +0x20
    unsigned char ucGroup;             // +0x21
};

void BSBatchRenderer::GeometryGroup::ClearPasses(int aiShader)
{
    MemoryContextScope kScope(0x1e);
    PassList.Clear();
    if (pBatchRenderer)
        pBatchRenderer->ClearRenderPasses(aiShader);
    uiCount = 0;
}
}   // namespace f4m_1428806f0

// @f4 0x142880830
namespace f4m_142880830 {
extern unsigned DAT_1467347b4;

// Thread-local memory context at .tls + 0x9c0.
extern __declspec(thread) int DAT_146a8c9c0;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(int context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }
    int saved;
};

class BSRenderPass
{
public:
    ~BSRenderPass() throw();
    static void operator delete(void* memory, size_t size) throw();

    char pad00[0x40];
    BSRenderPass* pNext;        // 0x40
    char pad48[0x10];
};

class BSBatchRenderer
{
public:
    void ClearRenderPasses(int aiShader, bool abA, bool abB) throw();
};

struct PersistentPassList
{
    BSRenderPass* pHead;
    BSRenderPass* pTail;
    void Clear() throw() { pHead = nullptr; pTail = nullptr; }
};

// src: PC_PDB_2019 0x142880830
struct GeometryGroup
{
    BSBatchRenderer* pBatchRenderer;    // 0x00
    PersistentPassList PassList;        // 0x08
    float fDepth;                       // 0x18
    uint32_t uiCount;                   // 0x1c

    void ClearAndFreePasses(int aiShader);
};

void GeometryGroup::ClearAndFreePasses(int aiShader)
{
    ScopedMemoryContext scope(0x1e);
    BSRenderPass* pass = PassList.pHead;
    while (pass)
    {
        BSRenderPass* next = pass->pNext;
        delete pass;
        pass = next;
    }
    PassList.Clear();
    if (pBatchRenderer)
        pBatchRenderer->ClearRenderPasses(aiShader, false, true);
    uiCount = 0;
}
}   // namespace f4m_142880830

// @f4 0x1428808f0
namespace f4m_1428808f0 {
struct BSRenderPass;

struct PersistentPassList {
  BSRenderPass* pHead;
  BSRenderPass* pTail;
};

struct BatchLimit {
  unsigned int uiMax;
  unsigned int uiMin;
};

class BSBatchRenderer {
public:
  class GeometryGroup {
  public:
    BSBatchRenderer* pBatchRenderer;
    PersistentPassList PassList;
    float fDepth;
    unsigned int uiCount;
    unsigned char ucFlags;
    unsigned char ucGroup;

    void Render(bool abAlphaPass);
  };

  char pad0[0x2E0];
  BatchLimit limits[13];
  char pad1[0x350 - 0x2E0 - sizeof(BatchLimit) * 13];
  bool bAutoClearPasses;

  void RenderBatches(int aiFirstGroup, bool abAlphaPass, unsigned int auiGroup);
  static void RenderPersistentPassListImpl(PersistentPassList& aList, bool abAlphaPass);
};

// src: PC_PDB_2019 0x1428808f0
void BSBatchRenderer::GeometryGroup::Render(bool abAlphaPass) {
  if ((ucFlags & 1u) > 0u) {
    if (PassList.pHead)
      BSBatchRenderer::RenderPersistentPassListImpl(PassList, abAlphaPass);
  } else if (pBatchRenderer) {
    for (unsigned int i = 0; i < 13; i++)
      pBatchRenderer->RenderBatches(i, false, ucGroup);
  }
  if (pBatchRenderer) {
    if (!pBatchRenderer->bAutoClearPasses)
      return;
    for (unsigned int i = 0; i < 13; ++i) {
      BSBatchRenderer* renderer = pBatchRenderer;
      renderer->limits[i].uiMin = 0xFFFF;
      renderer->limits[i].uiMax = 0xFFFF;
    }
  }
  uiCount = 0;
}
}   // namespace f4m_1428808f0
