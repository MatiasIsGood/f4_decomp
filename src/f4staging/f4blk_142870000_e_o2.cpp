// src/f4staging/f4blk_142870000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14287eb60
namespace f4m_14287eb60 {
extern void FUN_141b10fc0(BSTArrayBase*) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator*) throw();
extern void FUN_141b16b20(void*) throw();
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct RenderHeapScope {
    unsigned previous;
    RenderHeapScope() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 30; }
    ~RenderHeapScope() { DAT_146a8c9c0 = previous; }
};
class BSRenderPass {
public:
  ~BSRenderPass() throw();
  static void operator delete(void *apPtr, unsigned __int64) throw();
  char passData[0x40];
  BSRenderPass *pNext;
  char passTail[0x10];
};
struct PassGroup {
  BSRenderPass *passHead;
  unsigned passEnum;
  unsigned short nextPassGroup, commandBufferPasses;
};
template<class T> struct PassIterator {
  T *ptr;
  PassIterator(T *p) : ptr(p) {}
  T &operator*() const { return *ptr; }
  PassIterator &operator++() { ++ptr; return *this; }
  bool operator!=(const PassIterator &other) const { return ptr != other.ptr; }
};
template<class T> struct PassArray {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  bool empty() const { return count.size == 0; }
  PassIterator<T> begin() const { return empty() ? 0 : static_cast<T*>(storage.data); }
  PassIterator<T> end() const { return empty() ? 0 : static_cast<T*>(storage.data) + count.size; }
};
struct PassRange { unsigned first, last; };
class BSBatchRenderer {
public:
  virtual ~BSBatchRenderer() throw();
  PassArray<PassGroup> RenderPassA[13];
  char RenderPassMap[416];
  PassRange kActivePassIndexListA[13];
  void ClearRenderPasses(int aiShader, bool abReportUnrendered, bool abFreePasses);
  __forceinline void ClearPassGroup(int aiIndex, bool abFreePasses) {
    for (PassGroup &group : RenderPassA[aiIndex]) {
      if (abFreePasses) {
        BSRenderPass *ppass = group.passHead;
        while (ppass) {
          BSRenderPass *pnext = ppass->pNext;
          delete ppass;
          ppass = pnext;
        }
      }
      group.passHead = 0;
    }
    ResetActivePassIndexList(aiIndex);
  }
  __forceinline void ResetActivePassIndexList(unsigned int auiIndex) {
    kActivePassIndexListA[auiIndex].last = 0xffff;
    kActivePassIndexListA[auiIndex].first = 0xffff;
  }
};

// src: PC_PDB_2019 0x14287eb60
void BSBatchRenderer::ClearRenderPasses(int aiShader, bool abReportUnrendered, bool abFreePasses) {
  RenderHeapScope heap;
  if (aiShader == 13) {
    for (int i = 0; i < 13; ++i)
      ClearPassGroup(i, abFreePasses);
  } else {
    ClearPassGroup(aiShader, abFreePasses);
  }
}
}   // namespace f4m_14287eb60

// @f4 0x14287ed20
namespace f4m_14287ed20 {
extern __declspec(thread) int32_t DAT_146a8c9c0; // current allocation context of this thread
extern uint32_t DAT_143845978;                    // shared empty-table sentinel

struct BSTSmallIndexScatterTableUtil
{
    static void InitializeToUnoccupied(uint32_t* apTable, uint32_t auiSize);
};

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

struct PassGroupArray
{
    void* pData;
    uint32_t uiCapacity;
    uint32_t uiAllocatorPadding;
    uint32_t uiSize;

    void clear()
    {
        if (pData)
        {
            uiSize = 0;
        }
    }
};

struct PassGroupMap
{
    void* pArray;
    uint32_t* pTable;
    uint32_t uiTableSize;
    uint32_t uiReserved;
    uint32_t uiFree;
    uint32_t uiLast;

    void Clear()
    {
        if (pTable != &DAT_143845978)
        {
            BSTSmallIndexScatterTableUtil::InitializeToUnoccupied(pTable, uiTableSize);
            uiFree = uiTableSize;
            uiLast = uiTableSize - 1;
        }
    }
};

class BSBatchRenderer
{
public:
    virtual ~BSBatchRenderer();

    void ClearPassGroups();

    PassGroupArray RenderPassA[13];
    PassGroupMap RenderPassMap[13];
};

// src: PC_PDB_2019 0x14287ed20
void BSBatchRenderer::ClearPassGroups()
{
    AllocationContextScope kContext;
    kContext.Enter(30);
    for (uint32_t i = 0; i < 13; ++i)
    {
        RenderPassMap[i].Clear();
        RenderPassA[i].clear();
    }
    kContext.Leave();
}
}   // namespace f4m_14287ed20

// @f4 0x14287ede0
namespace f4m_14287ede0 {
struct RendererData;
struct VertexBuffer;
struct SkinInstance;
struct DrawGroup;
struct DrawGroupList;

template <class Field, class Object>
static inline Field& GeometryField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct BufferRange {
    void* data;
    uint32_t size;
};

struct GeometryCountSource {
    const void* methods;

    uint16_t GetCount()
    {
        typedef uint16_t (*Method)(GeometryCountSource*);
        return static_cast<const Method*>(methods)[41](this);
    }
};

struct DrawItem {
    uint8_t GetVisible() { return GeometryField<uint8_t>(this, 0x50); }
    uint32_t GetStart() { return GeometryField<uint32_t>(this, 0x4c); }
    void* GetData() { return GeometryField<void*>(this, 0x40); }
};

struct RenderGeometry {
    const void* methods;

    SkinInstance* GetSkin()
    {
        typedef SkinInstance* (*Method)(RenderGeometry*);
        return static_cast<const Method*>(methods)[63](this);
    }

    VertexBuffer* GetBuffer() { return GeometryField<VertexBuffer*>(this, 0x148); }
    uint8_t GetType() { return GeometryField<uint8_t>(this, 0x158); }
    GeometryCountSource* GetCountSource() { return GeometryField<GeometryCountSource*>(this, 0x160); }
    uint32_t GetCount() { return GeometryField<uint32_t>(this, 0x160); }
    uint16_t GetShortCount() { return GeometryField<uint16_t>(this, 0x160); }
    uint16_t GetIndexCount() { return GeometryField<uint16_t>(this, 0x164); }
    uint32_t GetDataSize() { return GeometryField<uint32_t>(this, 0x170); }
    void* GetData() { return GeometryField<void*>(this, 0x170); }
    DrawItem** GetItems() { return GeometryField<DrawItem**>(this, 0x170); }
    uint32_t& GetFrame() { return GeometryField<uint32_t>(this, 0x174); }
    uint32_t GetDataCount() { return GeometryField<uint32_t>(this, 0x178); }
    uint32_t GetItemCount() { return GeometryField<uint32_t>(this, 0x180); }
    BufferRange* GetRange() { return &GeometryField<BufferRange>(this, 0x1a0); }
    void* GetSecondTexture() { return GeometryField<void*>(this, 0x1e0); }
    void* GetFirstTexture() { return GeometryField<void*>(this, 0x1e8); }
};

struct PassShader {
    uint32_t GetKind() { return GeometryField<uint32_t>(this, 0x18); }
};

struct DrawPass {
    void FUN_14287ede0();

    PassShader* GetShader() { return GeometryField<PassShader*>(this, 0x8); }
    RenderGeometry* GetGeometry() { return GeometryField<RenderGeometry*>(this, 0x18); }
    DrawGroup* GetGroup() { return GeometryField<DrawGroup*>(this, 0x20); }
    DrawGroupList* GetGroupList() { return GeometryField<DrawGroupList*>(this, 0x28); }
    uint8_t GetMode() { return GeometryField<uint8_t>(this, 0x4c); }
    uint8_t GetLevel() { return GeometryField<uint8_t>(this, 0x4e); }
};

extern RendererData DAT_1461e0900;
extern uint32_t DAT_146541f88;

void FUN_142835ba0(DrawGroupList* list);
void FUN_1428a20e0(DrawGroup* group);
VertexBuffer* FUN_141d0c7f0(RendererData* renderer);
void* FUN_141d0c960(RendererData* renderer, RenderGeometry* geometry, VertexBuffer* buffer, BufferRange* range, uint32_t size);
void FUN_141d24ad0(uint32_t count, RenderGeometry* geometry, void* target);
void FUN_141d0ca80(RendererData* renderer, VertexBuffer* buffer, BufferRange* range);
void FUN_141d0cac0(RendererData* renderer, VertexBuffer* buffer, BufferRange* range, uint32_t start, uint32_t count, void* extra);
void FUN_141d00cf0(RenderGeometry* geometry);
void FUN_141d0e210(RendererData* renderer, uint32_t slot, void* texture);
void FUN_141d0e2c0(RendererData* renderer, uint32_t slot, void* texture);
void FUN_141d0c2a0(RendererData* renderer, VertexBuffer* buffer, uint32_t start, uint32_t count);
void FUN_141d0bfb0(RendererData* renderer, VertexBuffer* buffer, uint32_t start, uint32_t count);
void FUN_141d0cfd0(RendererData* renderer, VertexBuffer* buffer, uint32_t count);
void* FUN_141bc3460(RenderGeometry* geometry);
void FUN_141bc3490(RenderGeometry* geometry);
void FUN_1428820e0(RenderGeometry* geometry, DrawPass* pass, BufferRange* range);
void* FUN_141d0d290(RendererData* renderer, VertexBuffer* buffer, uint32_t flags);
void* FUN_142976db0(RenderGeometry* geometry);
void FUN_141d0d2d0(RendererData* renderer, VertexBuffer* buffer);
void FUN_141d0d320(RendererData* renderer, VertexBuffer* buffer, uint32_t start, uint32_t count);
void FUN_142976de0(RenderGeometry* geometry);
void FUN_141d0cc10(RendererData* renderer, void* indices, uint32_t count);
uint32_t FUN_141cd8040(SkinInstance* skin, uint8_t level);
uint32_t FUN_141cd7fb0(SkinInstance* skin, uint8_t level);
uint32_t FUN_1428bd270(RenderGeometry* geometry, uint8_t level);
uint32_t FUN_1428bd160(RenderGeometry* geometry, uint8_t level);
uint32_t FUN_1428dd640(RenderGeometry* geometry, uint8_t level, uint32_t all);
uint32_t FUN_1428dd5a0(RenderGeometry* geometry, uint8_t level, uint32_t all);
void FUN_141d0c160(RendererData* renderer, VertexBuffer* buffer, uint32_t start, uint32_t count, void* data);
void* FUN_141bb1620(RenderGeometry* geometry);
void FUN_141d0c3d0(RendererData* renderer, VertexBuffer* buffer, uint32_t base, uint32_t count, uint32_t start, void* bones, void* data);

void DrawPass::FUN_14287ede0()
{
    RenderGeometry* geometry = GetGeometry();
    if (GetGroupList()) {
        FUN_142835ba0(GetGroupList());
        return;
    }
    if (GetGroup()) {
        FUN_1428a20e0(GetGroup());
        return;
    }

    switch (geometry->GetType()) {
    case 1: {
        uint32_t count = geometry->GetCountSource()->GetCount();
        if (count) {
            VertexBuffer* buffer = FUN_141d0c7f0(&DAT_1461e0900);
            BufferRange range;
            range.data = 0;
            range.size = 0;
            void* target = FUN_141d0c960(&DAT_1461e0900, 0, buffer, &range, count << 6);
            if (target) {
                FUN_141d24ad0(count, geometry, target);
                FUN_141d0ca80(&DAT_1461e0900, buffer, &range);
            }
            FUN_141d0cac0(&DAT_1461e0900, buffer, &range, 0, count * 2, 0);
        }
        break;
    }
    case 15: {
        int32_t kind = GetShader()->GetKind();
        uint32_t first = 0;
        uint32_t second = 0;
        switch (kind) {
        case 1:
            first = 5;
            second = 6;
            break;
        case 4:
            first = 4;
            second = 6;
            break;
        case 6:
            first = 10;
            second = 11;
            break;
        }
        if (GetShader()->GetKind() == 4)
            FUN_141d00cf0(geometry);
        FUN_141d0e210(&DAT_1461e0900, first, geometry->GetFirstTexture());
        FUN_141d0e210(&DAT_1461e0900, second, geometry->GetSecondTexture());
        FUN_141d0e2c0(&DAT_1461e0900, first, geometry->GetFirstTexture());
        FUN_141d0e2c0(&DAT_1461e0900, second, geometry->GetSecondTexture());
        FUN_141d0c2a0(&DAT_1461e0900, geometry->GetBuffer(), 0, geometry->GetCount());
        FUN_141d0e210(&DAT_1461e0900, first, 0);
        FUN_141d0e210(&DAT_1461e0900, second, 0);
        FUN_141d0e2c0(&DAT_1461e0900, first, 0);
        break;
    }
    case 3:
        FUN_141d0bfb0(&DAT_1461e0900, geometry->GetBuffer(), 0, geometry->GetCount());
        break;
    case 12:
        FUN_141d0cfd0(&DAT_1461e0900, geometry->GetBuffer(), geometry->GetShortCount());
        break;
    case 4: {
        uint32_t frame = DAT_146541f88;
        VertexBuffer* buffer = geometry->GetBuffer();
        if (geometry->GetFrame() != frame) {
            geometry->GetFrame() = frame;
            void* target = FUN_141d0c960(&DAT_1461e0900, geometry, buffer, geometry->GetRange(), 0);
            uint32_t size = geometry->GetDataSize();
            memcpy_s(target, size, FUN_141bc3460(geometry), size);
            FUN_141bc3490(geometry);
            FUN_141d0ca80(&DAT_1461e0900, buffer, geometry->GetRange());
        }
        FUN_1428820e0(geometry, this, geometry->GetRange());
        break;
    }
    case 13: {
        VertexBuffer* buffer = geometry->GetBuffer();
        void* target = FUN_141d0d290(&DAT_1461e0900, buffer, 0);
        uint32_t size = geometry->GetDataSize();
        memcpy_s(target, size, FUN_142976db0(geometry), size);
        FUN_141d0d2d0(&DAT_1461e0900, buffer);
        FUN_141d0d320(&DAT_1461e0900, buffer, 0, geometry->GetShortCount());
        FUN_142976de0(geometry);
        break;
    }
    case 11: {
        uint32_t count = geometry->GetIndexCount();
        FUN_141d0cc10(&DAT_1461e0900, FUN_141bc3460(geometry), count);
        FUN_141bc3490(geometry);
        break;
    }
    case 5: {
        SkinInstance* skin = geometry->GetSkin();
        uint32_t count;
        uint32_t start;
        if (skin) {
            count = FUN_141cd8040(skin, GetLevel());
            start = FUN_141cd7fb0(skin, GetLevel());
        } else {
            count = FUN_1428bd270(geometry, GetLevel());
            start = FUN_1428bd160(geometry, GetLevel());
        }
        if (count)
            FUN_141d0bfb0(&DAT_1461e0900, geometry->GetBuffer(), start, count);
        break;
    }
    case 6:
        if (GetMode() == 0xc) {
            void* data = geometry->GetData();
            VertexBuffer* buffer = geometry->GetBuffer();
            uint32_t count = FUN_1428dd640(geometry, GetLevel(), 1);
            uint32_t start = FUN_1428dd5a0(geometry, GetLevel(), 1);
            FUN_141d0c160(&DAT_1461e0900, buffer, start, count, data);
        } else {
            VertexBuffer* buffer = geometry->GetBuffer();
            uint32_t count = FUN_1428dd640(geometry, GetLevel(), 0);
            uint32_t start = FUN_1428dd5a0(geometry, GetLevel(), 0);
            FUN_141d0bfb0(&DAT_1461e0900, buffer, start, count);
        }
        break;
    case 7:
        if (GetMode() == 0xc)
            FUN_141d0c160(&DAT_1461e0900, geometry->GetBuffer(), 0, geometry->GetDataCount(), geometry->GetData());
        else
            FUN_141d0bfb0(&DAT_1461e0900, geometry->GetBuffer(), 0, geometry->GetCount());
        break;
    case 8:
        FUN_1428820e0(geometry, this, 0);
        break;
    case 10: {
        uint32_t itemCount = geometry->GetItemCount();
        uint32_t count = geometry->GetCount();
        for (uint32_t i = 0; i < itemCount; ++i) {
            DrawItem* item = geometry->GetItems()[i];
            if (item && item->GetVisible()) {
                VertexBuffer* buffer = geometry->GetBuffer();
                void* bones = FUN_141bb1620(geometry);
                FUN_141d0c3d0(&DAT_1461e0900, buffer, 0, count, item->GetStart(), bones, item->GetData());
            }
        }
        break;
    }
    }
}
}   // namespace f4m_14287ede0
