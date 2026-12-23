// src/f4staging/f4blk_142820000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x14282f480
namespace f4m_14282f480 {
class BSShader;
class BSShaderProperty;
class BSGeometry;
class BSLight;

class BSRenderPass
{
public:
    BSRenderPass(BSShader* apShader, BSShaderProperty* apProperty, BSGeometry* apGeometry, unsigned int auiPassEnum,
                 unsigned char aucLODMode, BSLight** appLights);
    ~BSRenderPass();

    char pad00[0x48];
    uint32_t uiPassEnum;    // 0x48
    char pad4c[0x14];
};

namespace BSGraphics {
enum SetRenderTargetMode { SRTM_DEFAULT };
class RenderTargetManager
{
public:
    void SetCurrentDepthStencilTarget(int aiTarget, SetRenderTargetMode aeMode, int aiIndex, bool abCopy);
};
}

class BSBatchRenderer
{
public:
    static bool RenderPassImmediately(BSRenderPass* apPass, unsigned int auiPassEnum, bool abAlphaTest);
    static void EndPass();
};

struct ShaderManagerLike
{
    char pad[0x40];
    BSGeometry* pGeometry;
};

struct RenderStateLike
{
    uint32_t dirtyFlags;
    char pad[0xa4];
    uint32_t mode;
};

struct RenderContextLike
{
    char pad[0x1b70];
    RenderStateLike state;
};

extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern ShaderManagerLike* DAT_1467220e8;
extern BSShader* DAT_1467331b0;
extern __declspec(thread) RenderContextLike* DAT_146a8cb20;
extern RenderContextLike* DAT_1461ddc68;

class BSShaderAccumulator
{
public:
    void RenderStencilAboveWater();
};

// src: PC_PDB_2019 0x14282f480
void BSShaderAccumulator::RenderStencilAboveWater()
{
    DAT_14384fd30.SetCurrentDepthStencilTarget(1, (BSGraphics::SetRenderTargetMode)2, 0, false);
    BSRenderPass temppass(DAT_1467331b0, 0, DAT_1467220e8->pGeometry, 0x1202, 0, 0);
    BSBatchRenderer::RenderPassImmediately(&temppass, temppass.uiPassEnum, false);
    BSBatchRenderer::EndPass();
    RenderStateLike& s = DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
    if (s.mode != 3) {
        s.dirtyFlags |= 4;
        s.mode = 3;
    }
}
}   // namespace f4m_14282f480

// @f4 0x14282fd80
namespace f4m_14282fd80 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);

extern void FUN_141b10fc0(BSTArrayBase *);
extern void FUN_141b11250(BSTArrayHeapAllocator *);

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;

  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};

class BSTriShape : public NiRefObject {};

template <class T> class NiPointer {
  T *m_pObject;

public:
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    T *object = rhs.m_pObject;
    if (object)
      _InterlockedIncrement(&object->m_uiRefCount);
    m_pObject = object;
  }
  void operator=(T *object) {
    T *old = m_pObject;
    if (old != object) {
      if (object)
        _InterlockedIncrement(&object->m_uiRefCount);

      m_pObject = object;
      if (old)
        old->DecRefCount();
    }
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};

extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {
    FUN_141b10fd0(this);
    FUN_141b10d00(this);
  }
  BSTArray(const BSTArray &);
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    T *current;
    Iterator(T *p) : current(p) {}
    T &operator*() const { return *current; }
    Iterator &operator++() {
      ++current;
      return *this;
    }
    bool operator!=(const Iterator &other) const {
      return current != other.current;
    }
  };
  Iterator begin() {
    return Iterator(!size ? 0 : static_cast<T *>(this->data));
  }
  Iterator end() {
    return Iterator(!size ? 0 : static_cast<T *>(this->data) + size);
  }
  void Add(const T &value) {
    struct Functor {
      const void *const *vtable;
      Allocator *owner;
    };
    Functor alloc = {DAT_142c4a948, this};
    unsigned i = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(alloc),
                                  this->capacity, sizeof(T));
    if (i != -1)
      new (static_cast<T *>(this->data) + i) T(value);
  }
  ~BSTArray() {
    if (this->data) {
      this->Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
  }

  void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
class BSDistantObjectInstanceDataBlock {
public:
  void *objectInfo[2];
  void *pData;
  unsigned *pIDs;
  unsigned uiInstanceCount, uiObject;
};
namespace BSGraphics {
class StructuredBuffer;
class Renderer {
public:
  StructuredBuffer *CreateStructuredBuffer(unsigned, unsigned, bool, bool,
                                           const void *, bool, bool);
};
extern Renderer DAT_1461e0900;
} // namespace BSGraphics
class BSDistantObjectInstanceRenderer {
public:
  struct ID {
    unsigned value;
    static void *operator new[](size_t n) {
      if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
      return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), n,
                           0, false);
    }
  };
  struct InstanceBlock {
    unsigned uiHandle, uiInstanceCount, uiActiveInstanceCount;
    BSGraphics::StructuredBuffer *pTransforms, *pVisibility;
    ID *pIDs;
    unsigned State;
  };
  struct InstancedGeom {
    unsigned uiID;
    NiPointer<BSTriShape> spGeom;
    BSTArray<InstanceBlock, BSTArrayHeapAllocator> Blocks;
  };
  BSTArray<InstancedGeom, BSTArrayHeapAllocator> ObjectTypes;
  unsigned uiNextHandle;
  void *pPass;
  void *pMaterial;
  unsigned uiGeomCount;
  unsigned AddBlock(BSTriShape *, BSDistantObjectInstanceDataBlock *);

private:
  BSGraphics::StructuredBuffer *
  CreateVisibilityBuffer(BSDistantObjectInstanceDataBlock *);
};
// src: PC_PDB_2019 0x14282fd80
unsigned BSDistantObjectInstanceRenderer::AddBlock(
    BSTriShape *apGeometry, BSDistantObjectInstanceDataBlock *apInstanceData) {
  ++uiGeomCount;
  for (InstancedGeom &ig : ObjectTypes) {
    if (ig.uiID == apInstanceData->uiObject) {
      InstanceBlock block;
      block.uiHandle = uiNextHandle++;
      block.pTransforms = BSGraphics::DAT_1461e0900.CreateStructuredBuffer(
          32, apInstanceData->uiInstanceCount, true, false,
          apInstanceData->pData, false, false);
      block.pVisibility = CreateVisibilityBuffer(apInstanceData);
      block.uiInstanceCount = apInstanceData->uiInstanceCount;
      block.uiActiveInstanceCount = block.uiInstanceCount;
      block.pIDs = new ID[block.uiInstanceCount];
      memcpy_s(block.pIDs, sizeof(ID) * block.uiInstanceCount,
               apInstanceData->pIDs, sizeof(ID) * block.uiInstanceCount);
      block.State = 1;
      ig.Blocks.Add(block);
      return block.uiHandle;
    }
  }
  InstancedGeom ig;
  ig.uiID = apInstanceData->uiObject;
  ig.spGeom = apGeometry;
  InstanceBlock block;
  block.uiHandle = uiNextHandle++;
  block.pTransforms = BSGraphics::DAT_1461e0900.CreateStructuredBuffer(
      32, apInstanceData->uiInstanceCount, true, false, apInstanceData->pData,
      false, false);
  block.pVisibility = CreateVisibilityBuffer(apInstanceData);
  block.uiInstanceCount = apInstanceData->uiInstanceCount;
  block.uiActiveInstanceCount = block.uiInstanceCount;
  block.pIDs = new ID[block.uiInstanceCount];
  memcpy_s(block.pIDs, sizeof(ID) * block.uiInstanceCount, apInstanceData->pIDs,
           sizeof(ID) * block.uiInstanceCount);
  block.State = 1;
  ig.Blocks.Add(block);
  struct Functor {
    const void *const *vtable;
    BSTArrayHeapAllocator *allocator;
  } alloc = {DAT_142c4a948, &ObjectTypes};
  unsigned idx = ObjectTypes.AddUninitialized(
      reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(alloc),
      ObjectTypes.capacity, sizeof(ig));
  alloc.vtable = DAT_142c496c8;
  if (idx != -1)
    new (static_cast<InstancedGeom *>(ObjectTypes.data) + idx)
        InstancedGeom(ig);
  return block.uiHandle;
}
}   // namespace f4m_14282fd80
