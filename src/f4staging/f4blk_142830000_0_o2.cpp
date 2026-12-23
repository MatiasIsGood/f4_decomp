// src/f4staging/f4blk_142830000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x142830180
namespace f4m_142830180 {
// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace BSGraphics
{
    class StructuredBuffer;

    // src: PC_PDB_2019 (class name)
    class Renderer
    {
    public:
        // src: PC_PDB_2019 0x141d0e940
        void DecRef(StructuredBuffer* buffer);
    };
}

extern BSGraphics::Renderer DAT_1461e0900;

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}

    bool operator!=(const BSTArrayIterator& other) const { return ptr != other.ptr; }
    BSTArrayIterator& operator++()
    {
        ++ptr;
        return *this;
    }
    T& operator*() const { return *ptr; }

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        if (count == size) {
            if (this->data) {
                for (uint32_t i = 0; i < size; ++i) {
                    (*this)[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                (*this)[index + i].~T();
            }
            MoveItems(this->data, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }
};

class BSTriShape;

// Draws many copies of distant object meshes with one instanced pass per mesh.  src: PC_PDB_2019 (class name)
class BSDistantObjectInstanceRenderer
{
public:
    // One block of instances of a mesh.  src: PC_PDB_2019 (class name)
    struct InstanceBlock
    {
        uint32_t handle;
        uint32_t unk04;
        uint64_t unk08;
        BSGraphics::StructuredBuffer* instanceBuffer;    // src: reasoned name
        BSGraphics::StructuredBuffer* visibilityBuffer;  // src: reasoned name
        void* visibilityData;                            // src: reasoned name
        uint64_t unk28;
    };

    // One mesh and its instance blocks.  src: PC_PDB_2019 (class name)
    struct InstancedGeom
    {
        BSTriShape* geometry;  // src: reasoned name
        uint64_t unk08;
        BSTArray<InstanceBlock, BSTArrayHeapAllocator> blocks;
    };

    void RemoveBlock(uint32_t auiHandle);

    BSTArray<InstancedGeom, BSTArrayHeapAllocator> geoms;
    uint32_t unk18;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t blockCount;  // src: reasoned name
};

// Releases the block with the given handle and removes it from its mesh.
// src: PC_PDB_2019 0x142830180
void BSDistantObjectInstanceRenderer::RemoveBlock(uint32_t auiHandle)
{
    for (auto& geom : geoms) {
        int32_t index = -1;
        for (uint32_t i = 0; i < geom.blocks.size; ++i) {
            if (geom.blocks[i].handle == auiHandle) {
                index = i;
            }
        }
        if (index != -1) {
            DAT_1461e0900.DecRef(geom.blocks[index].instanceBuffer);
            DAT_1461e0900.DecRef(geom.blocks[index].visibilityBuffer);
            void* visibilityData = geom.blocks[index].visibilityData;
            MemoryManager::GetSingleton().Deallocate(visibilityData, false);
            geom.blocks.Remove(index, 1);
            --blockCount;
            return;
        }
    }
}
}   // namespace f4m_142830180

// @f4 0x1428302d0
namespace f4m_1428302d0 {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  struct iterator {
    T *p;
    iterator(T *ap) : p(ap) {}
    T &operator*() const { return *p; }
    iterator &operator++() { ++p; return *this; }
    bool operator!=(const iterator &o) const { return p != o.p; }
  };
  bool empty() const { return size == 0; }
  iterator begin() const { return iterator(empty() ? 0 : static_cast<T *>(data)); }
  iterator end() const { return iterator(empty() ? 0 : static_cast<T *>(data) + size); }
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};
struct __declspec(align(16)) NiMatrix3 {
  float m_pEntry[3][4];
};
class BSTriShape;
class BSRenderPass;
class BSLightingShaderMaterial;
class MemoryManager;
class ScrapHeap;
namespace BSGraphics {
class StructuredBuffer;
class Renderer;
} // namespace BSGraphics
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern ScrapHeap *FUN_141b0e470(MemoryManager *self);
extern void *FUN_141b13f70(ScrapHeap *self, unsigned __int64 aSize,
                           unsigned __int64 aAlignment);
extern void FUN_141b14580(ScrapHeap *self, void *apMem);
extern void FUN_141d0e5d0(BSGraphics::Renderer *self,
                          BSGraphics::StructuredBuffer *apBuffer,
                          void *apSource, unsigned int auiElementSize,
                          unsigned int auiElementCount);
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern BSGraphics::Renderer DAT_1461e0900;

static inline MemoryManager *GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}

class BSDistantObjectInstanceRenderer {
public:
  struct InstanceBlock {
    unsigned uiHandle;
    unsigned uiInstanceCount;
    unsigned uiVisibleCount;
    BSGraphics::StructuredBuffer *pTransforms, *pVisibleIndices;
    unsigned *pInstanceIDs;
    unsigned eState;
  };
  struct InstancedGeom {
    unsigned uiID;
    BSTriShape *spGeom;
    BSTArray<InstanceBlock> Blocks;
  };
  BSTArray<InstancedGeom> ObjectTypes;
  unsigned uiNextHandle;
  BSRenderPass *pPass;
  BSLightingShaderMaterial *pMaterial;
  unsigned uiGeomCount;
  NiPoint3 WorldOffset;
  NiMatrix3 WorldRotate;
  bool bEnabled;
  InstanceBlock *GetBlock(unsigned auiHandle) {
    for (InstancedGeom &object : ObjectTypes) {
      for (unsigned i = 0; i < object.Blocks.size; ++i) {
        if (object.Blocks[i].uiHandle == auiHandle)
          return &object.Blocks[i];
      }
    }
    return 0;
  }
  void UpdateBlockVisibility(unsigned auiHandle, bool (*aCheckFunc)(unsigned));
};

// src: PC_PDB_2019 0x1428302d0
void BSDistantObjectInstanceRenderer::UpdateBlockVisibility(
    unsigned auiHandle, bool (*aCheckFunc)(unsigned)) {
  InstanceBlock *pBlock = GetBlock(auiHandle);
  if (pBlock && pBlock->eState != 2) {
    unsigned uiCount = pBlock->uiInstanceCount;
    pBlock->eState = 0;
    pBlock->uiVisibleCount = 0;
    unsigned *pVisible = static_cast<unsigned *>(FUN_141b13f70(
        FUN_141b0e470(GetMemoryManager()), uiCount * sizeof(unsigned), 8));
    for (unsigned i = 0; i < uiCount; ++i) {
      unsigned uiID = pBlock->pInstanceIDs[i];
      if (aCheckFunc(uiID)) {
        pVisible[pBlock->uiVisibleCount] = i;
        ++pBlock->uiVisibleCount;
      }
    }
    if (pBlock->uiVisibleCount)
      FUN_141d0e5d0(&DAT_1461e0900, pBlock->pVisibleIndices, pVisible,
                    sizeof(unsigned), pBlock->uiVisibleCount);
    FUN_141b14580(FUN_141b0e470(GetMemoryManager()), pVisible);
  }
}
}   // namespace f4m_1428302d0

// @f4 0x142830460
namespace f4m_142830460 {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  struct iterator {
    T *p;
    iterator(T *ap) : p(ap) {}
    T &operator*() const { return *p; }
    iterator &operator++() { ++p; return *this; }
    bool operator!=(const iterator &o) const { return p != o.p; }
  };
  bool empty() const { return size == 0; }
  iterator begin() const { return iterator(empty() ? 0 : static_cast<T *>(data)); }
  iterator end() const { return iterator(empty() ? 0 : static_cast<T *>(data) + size); }
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};
struct __declspec(align(16)) NiMatrix3 {
  float m_pEntry[3][4];
};
class BSTriShape;
class BSRenderPass;
class BSLightingShaderMaterial;
namespace BSGraphics {
class StructuredBuffer;
class Renderer;
} // namespace BSGraphics
extern void *FUN_141b13f70(ScrapHeap *self, unsigned __int64 aSize,
                           unsigned __int64 aAlignment);
extern void FUN_141b14580(ScrapHeap *self, void *apMem);
extern void FUN_141d0e5d0(BSGraphics::Renderer *self,
                          BSGraphics::StructuredBuffer *apBuffer,
                          void *apSource, unsigned int auiElementSize,
                          unsigned int auiElementCount);
extern BSGraphics::Renderer DAT_1461e0900;

class BSDistantObjectInstanceRenderer {
public:
  struct InstanceBlock {
    unsigned uiHandle;
    unsigned uiInstanceCount;
    unsigned uiVisibleCount;
    BSGraphics::StructuredBuffer *pTransforms, *pVisibleIndices;
    unsigned *pInstanceIDs;
    unsigned eState;
  };
  struct InstancedGeom {
    unsigned uiID;
    BSTriShape *spGeom;
    BSTArray<InstanceBlock> Blocks;
  };
  BSTArray<InstancedGeom> ObjectTypes;
  unsigned uiNextHandle;
  BSRenderPass *pPass;
  BSLightingShaderMaterial *pMaterial;
  unsigned uiGeomCount;
  NiPoint3 WorldOffset;
  NiMatrix3 WorldRotate;
  bool bEnabled;
  InstanceBlock *GetBlock(unsigned auiHandle) {
    for (InstancedGeom &object : ObjectTypes) {
      for (unsigned i = 0; i < object.Blocks.size; ++i) {
        if (object.Blocks[i].uiHandle == auiHandle)
          return &object.Blocks[i];
      }
    }
    return 0;
  }
  void ShowAllForBlock(unsigned auiHandle);
};

// src: PC_PDB_2019 0x142830460
void BSDistantObjectInstanceRenderer::ShowAllForBlock(unsigned auiHandle) {
  InstanceBlock *pBlock = GetBlock(auiHandle);
  if (pBlock) {
    unsigned uiCount = pBlock->uiInstanceCount;
    unsigned *pVisible = static_cast<unsigned *>(FUN_141b13f70(
        MemoryManager::Instance().GetThreadScrapHeap(), uiCount * sizeof(unsigned), 8));
    for (unsigned i = 0; i < uiCount; ++i)
      pVisible[i] = i;
    FUN_141d0e5d0(&DAT_1461e0900, pBlock->pVisibleIndices, pVisible,
                  sizeof(unsigned), uiCount);
    FUN_141b14580(MemoryManager::Instance().GetThreadScrapHeap(), pVisible);
    pBlock->uiVisibleCount = pBlock->uiInstanceCount;
    pBlock->eState = 1;
  }
}
}   // namespace f4m_142830460

// @f4 0x1428305c0
namespace f4m_1428305c0 {
struct BlockInstance {
    unsigned int uiHandle;
    unsigned int pad04;
    unsigned int uiCount;
    unsigned int pad0c[7];
    unsigned int uiVisible;
    unsigned int pad2c;
};

struct InstancedGeom {
    void* pGeom;
    void* pad08;
    BlockInstance* pBlocks;
    unsigned int uiCapacity;
    unsigned int pad1c;
    unsigned int uiBlocks;
    unsigned int pad24;
};

struct GeomArray {
    InstancedGeom* data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
    struct iterator { InstancedGeom* p; iterator(InstancedGeom* a) : p(a) {} bool operator!=(const iterator& o) const { return p != o.p; } void operator++() { ++p; } InstancedGeom& operator*() const { return *p; } };
    iterator begin() { return !size ? 0 : data; }
    iterator end() { return !size ? 0 : data + size; }
};

class BSDistantObjectInstanceRenderer {
public:
    void UnCullBlock(unsigned int auiHandle);
    GeomArray ObjectTypes;
};

// src: PC_PDB_2019 0x1428305c0
void BSDistantObjectInstanceRenderer::UnCullBlock(unsigned int auiHandle)
{
    for (InstancedGeom& g : ObjectTypes) { InstancedGeom* it = &g;
        for (unsigned int i = 0; i < it->uiBlocks; ++i) {
            if (it->pBlocks[i].uiHandle == auiHandle) {
                BlockInstance* p = &it->pBlocks[i];
                if (p) {
                    p->uiVisible = 0;
                    p->uiCount = 0;
                }
                return;
            }
        }
    }
}
}   // namespace f4m_1428305c0

// @f4 0x142830640
namespace f4m_142830640 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apCurrent) : pCurrent(apCurrent) {}
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        T& operator*() const { return *pCurrent; }
        T* operator->() const { return pCurrent; }

        T* pCurrent;
    };

    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (BSDistantObjectInstanceRenderer, 128 bytes: ObjectTypes at 0x0, the rest unused here)
class BSDistantObjectInstanceRenderer
{
public:
    // One placed instance (48 bytes; field names assumed).
    struct InstanceData
    {
        unsigned int uiHandle;      // 0x00
        unsigned int uiPad04;
        unsigned int uiCount;       // 0x08
        char cData0C[0x28 - 0x0c];
        unsigned int eState;        // 0x28
        unsigned int uiPad2C;
    };

    // One instanced object type and its instances (40 bytes; field names after 0x10 assumed).
    struct InstancedGeom
    {
        void* pData00;
        void* pData08;
        BSTArray<InstanceData> Instances;   // 0x10

        // Finds the index of the instance with a handle.
        bool FindInstanceIndex(unsigned int auiHandle, unsigned int& aruiIndex) const
        {
            const BSTArray<InstanceData>& rInstances = Instances;
            for (unsigned int i = 0; i < rInstances.GetSize(); ++i)
            {
                if (rInstances[i].uiHandle == auiHandle)
                {
                    aruiIndex = i;
                    return true;
                }
            }
            return false;
        }
    };

    void CullBlock(unsigned int auiHandle);

    BSTArray<InstancedGeom> ObjectTypes;   // 0x00
};

// Marks the instance with a handle culled and empties it.
// src: PC_PDB_2019 0x142830640
void BSDistantObjectInstanceRenderer::CullBlock(unsigned int auiHandle)
{
    for (BSTArray<InstancedGeom>::iterator it = ObjectTypes.begin(), itEnd = ObjectTypes.end(); it != itEnd; ++it)
    {
        unsigned int uiIndex;
        if (it->FindInstanceIndex(auiHandle, uiIndex))
        {
            InstanceData* pInstance = &it->Instances[uiIndex];
            if (pInstance)
            {
                pInstance->eState = 2;
                pInstance->uiCount = 0;
            }
            return;
        }
    }
}
}   // namespace f4m_142830640

// @f4 0x1428306c0
namespace f4m_1428306c0 {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *begin() const { return !size ? 0 : static_cast<T *>(data); }
  T *end() const { return !size ? 0 : static_cast<T *>(data) + size; }
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &v) {
    Set(v.x, v.y, v.z, v.w);
    return *this;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 m_pEntry[3];
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};
class BSShaderProperty;
class BSLightingShaderMaterial;
namespace BSGraphics {
class TriShape;
class StructuredBuffer;
class Renderer;
} // namespace BSGraphics
class BSGeometry {
public:
  char objectAndLocalTransform[0x70];
  NiTransform m_kWorld;
  char boundAndSceneData[0x80];
  BSShaderProperty *spProperties[2];
  void *spSkinInstance;
  BSGraphics::TriShape *pRendererData;
  unsigned __int64 uiVertexDesc;
  char geometryState[8];
  unsigned __int64 GetVertexDesc() const;
};
class BSTriShape : public BSGeometry {
public:
  unsigned TriangleCount, VertexCount;
};
class BSRenderPass {
public:
  void *pCommandBuffer, *pShader;
  BSShaderProperty *pShaderProperty;
  BSGeometry *pGeometry;
  char passState[0x28];
  unsigned uiPassEnum;
};
class BSShader {
public:
  virtual ~BSShader();
  virtual void DeleteThis();
  virtual bool SetupTechnique(unsigned);
  virtual void RestoreTechnique(unsigned);
  virtual void SetupMaterial(BSLightingShaderMaterial *);
  virtual void RestoreMaterial(BSLightingShaderMaterial *);
  virtual void SetupMaterialSecondary(BSLightingShaderMaterial *);
  virtual void SetupGeometry(BSRenderPass *);
};
extern BSShader *FUN_1427d4dd0(int);
extern BSGraphics::Renderer DAT_1461e0900;
extern void FUN_141d0e210(void *, unsigned, void *);
extern void FUN_141d0c3d0(void *, void *, unsigned, unsigned, unsigned,
                          unsigned __int64, void *);
class BSDistantObjectInstanceRenderer {
public:
  struct InstanceBlock {
    unsigned __int64 handle;
    unsigned instanceCount;
    BSGraphics::StructuredBuffer *transforms, *parameters;
    void *data;
    unsigned state;
  };
  struct InstancedGeom {
    unsigned uiID;
    BSTriShape *spGeom;
    BSTArray<InstanceBlock> Blocks;
  };
  BSTArray<InstancedGeom> ObjectTypes;
  unsigned uiNextHandle;
  BSRenderPass *pPass;
  BSLightingShaderMaterial *pMaterial;
  unsigned uiGeomCount;
  NiPoint3 WorldOffset;
  NiMatrix3 WorldRotate;
  bool bEnabled;
  void Render();
};
// src: PC_PDB_2019 0x1428306c0
void BSDistantObjectInstanceRenderer::Render() {
  if (!bEnabled)
    return;
  BSShader *shader = FUN_1427d4dd0(4);
  if (!shader->SetupTechnique(pPass->uiPassEnum))
    return;
  shader->SetupMaterial(pMaterial);
  for (InstancedGeom &object : ObjectTypes) {
    BSTriShape *geom = object.spGeom;
    geom->m_kWorld.translate = WorldOffset;
    geom->m_kWorld.rotate = WorldRotate;
    pPass->pGeometry = geom;
    pPass->pShaderProperty = object.spGeom->spProperties[1];
    shader->SetupGeometry(pPass);
    for (InstanceBlock &block : object.Blocks) {
      if (block.instanceCount > 0 && block.state != 2) {
        FUN_141d0e210(&DAT_1461e0900, 6, block.transforms);
        FUN_141d0e210(&DAT_1461e0900, 7, block.parameters);
        unsigned triangles = object.spGeom->TriangleCount;
        BSGraphics::TriShape *data = object.spGeom->pRendererData;
        FUN_141d0c3d0(&DAT_1461e0900, data, 0, triangles, block.instanceCount,
                      object.spGeom->GetVertexDesc(), 0);
      }
    }
  }
}
}   // namespace f4m_1428306c0

// @f4 0x142830940
namespace f4m_142830940 {
extern char DAT_1461e0900[];
struct Item_142830940 {
    char pad00[0x10];
    void* data;     // 10
    char pad18[8];
    uint32_t size;  // 20
};
void FUN_141d0e040(void* table, uint32_t kind, uint32_t size, bool a, bool b, void* data, bool c, bool d);

// Registers the item's data (kind 0x20) with the table at 0x1461e0900.
void FUN_142830940(void* self, Item_142830940* item)
{
    FUN_141d0e040(DAT_1461e0900, 0x20, item->size, true, false, item->data, false, false);
}
}   // namespace f4m_142830940

// @f4 0x142830980
namespace f4m_142830980 {
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

class ScrapHeap {
public:
    void* Allocate(size_t size, size_t alignment);
    void Deallocate(void* memory);
};

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* storage, unsigned* state);
};

namespace BSGraphics {
class StructuredBuffer;
class Renderer {
public:
    StructuredBuffer* CreateStructuredBuffer(unsigned stride, unsigned count,
                                              bool unorderedAccess, bool readBack,
                                              const void* data, bool cpuWrite, bool reserved);
};
}
extern BSGraphics::Renderer DAT_1461e0900;

class BSDistantObjectInstanceDataBlock {
public:
    unsigned char objectData[0x20];
    unsigned instanceCount;
};

class BSDistantObjectInstanceRenderer {
    BSGraphics::StructuredBuffer* CreateVisibilityBuffer(BSDistantObjectInstanceDataBlock* block);
};

// src: PC_PDB_2019 0x142830980
BSGraphics::StructuredBuffer* BSDistantObjectInstanceRenderer::CreateVisibilityBuffer(
    BSDistantObjectInstanceDataBlock* block) {
    const unsigned count = block->instanceCount;
    MemoryManager* memory = MemoryManager::GetSingleton();
    const size_t bytes = static_cast<size_t>(count) * sizeof(unsigned);
    unsigned* indices = static_cast<unsigned*>(memory->GetThreadScrapHeap()->Allocate(bytes, 8));
    for (unsigned index = 0; index < block->instanceCount; ++index)
        indices[index] = index;

    BSGraphics::StructuredBuffer* buffer = DAT_1461e0900.CreateStructuredBuffer(
        sizeof(unsigned), block->instanceCount, true, true, indices, false, false);
    MemoryManager::GetSingleton()->GetThreadScrapHeap()->Deallocate(indices);
    return buffer;
}
}   // namespace f4m_142830980

// @f4 0x142830a60
namespace f4m_142830a60 {
extern "C" void* FUN_14287d5b0(uint32_t size);
extern "C" void* FUN_14287d2a0(void* ptr);
extern "C" void* DAT_146721d28;
extern "C" void* DAT_146723b88;

struct Cls_142830a60 {
    uint8_t unk00[0x20];
    void* unk20;
};

extern "C" void FUN_142830a60(Cls_142830a60* self)
{
    uint32_t edi = 0x91a;
    if (DAT_146721d28 != nullptr) {
        edi = 0x2000091a;
    }
    void* rax = FUN_14287d5b0(0x58);
    void* rcx;
    if (rax != nullptr) {
        rcx = FUN_14287d2a0(rax);
    } else {
        rcx = nullptr;
    }
    self->unk20 = rcx;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rcx) + 8) = DAT_146723b88;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self->unk20) + 0x48) = edi;
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self->unk20) + 0x4c) = 0;
}
}   // namespace f4m_142830a60

// @f4 0x142830b50
namespace f4m_142830b50 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void FUN_14010d0b0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_142830b50(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_142830b50

// @f4 0x142830be0
namespace f4m_142830be0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_142830be0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142830be0

// @f4 0x142830c00
namespace f4m_142830c00 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_142830c00(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142830c00

// @f4 0x142830c90
namespace f4m_142830c90 {
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(const BSTArray& other);
    template<class P0> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    long refCount;
};
class BSGeometry : public NiRefObject {};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* incoming = other.ptr;
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        ptr = incoming;
    }
};

class BSDistantObjectInstanceRenderer {
public:
    struct InstanceData;
    struct InstancedGeom {
        unsigned id;
        NiPointer<BSGeometry> geometry;
        BSTArray<InstanceData, BSTArrayHeapAllocator> instances;
    };
};

typedef BSTArray<BSDistantObjectInstanceRenderer::InstanceData, BSTArrayHeapAllocator> InstanceArray;
extern void FUN_142830d00(InstanceArray*, const InstanceArray&) throw();
template<> inline InstanceArray::BSTArray(const InstanceArray& other) { FUN_142830d00(this, other); }

typedef BSDistantObjectInstanceRenderer::InstancedGeom Element;

template<> template<>
// src: PC_PDB_2019 0x142830c90
void BSTArray<Element, BSTArrayHeapAllocator>::ConstructItems<const Element&>(
    unsigned aiStartIndex, unsigned aiCount, const Element& aP0)
{
    Element* next = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Element(aP0);
}
}   // namespace f4m_142830c90

// @f4 0x142830d00
namespace f4m_142830d00 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown142830d00Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase,
// BSTArrayBase::InitialReserve)
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown142830d00Functor& functor, uint32_t count, uint32_t itemSize);

class Unknown142830d00Buffer;

// The state of an instance block.  src: PC_PDB_2019 0x142830d00 (layout)
enum Unknown142830d00BlockState {
    kUnknown142830d00BlockState0 = 0
};

// A block of distant object instances.  src: PC_PDB_2019 0x142830d00 (layout of BSDistantObjectInstanceRenderer::InstanceBlock)
struct Unknown142830d00InstanceBlock {
    uint32_t uiHandle;
    uint32_t uiInstanceCount;
    uint32_t uiActiveInstanceCount;
    Unknown142830d00Buffer* pTransforms;
    Unknown142830d00Buffer* pVisibility;
    uint32_t* pIDs;
    Unknown142830d00BlockState State;
};

// A position in the array.
class Unknown142830d00Iterator {
public:
    explicit Unknown142830d00Iterator(const Unknown142830d00InstanceBlock* item) : item(item) {}
    const Unknown142830d00InstanceBlock& operator*() const { return *item; }
    Unknown142830d00Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown142830d00Iterator& other) const { return item != other.item; }

    const Unknown142830d00InstanceBlock* item;
};

// A BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x142830d00
class Unknown142830d00Array {
public:
    Unknown142830d00Iterator begin() const
    {
        const Unknown142830d00InstanceBlock* first = nullptr;
        if (base.size) {
            first = static_cast<const Unknown142830d00InstanceBlock*>(allocator.data);
        }
        return Unknown142830d00Iterator(first);
    }
    Unknown142830d00Iterator end() const
    {
        const Unknown142830d00InstanceBlock* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown142830d00InstanceBlock*>(allocator.data) + base.size;
        }
        return Unknown142830d00Iterator(last);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown142830d00Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(Unknown142830d00InstanceBlock));
    }

    void Add(const Unknown142830d00InstanceBlock& item)
    {
        Unknown142830d00Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown142830d00InstanceBlock));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown142830d00InstanceBlock*>(allocator.data) + index) Unknown142830d00InstanceBlock(item);
        }
    }

    // The copy constructor.
    Unknown142830d00Array* FUN_142830d00(const Unknown142830d00Array& aCopy);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown142830d00Array* Unknown142830d00Array::FUN_142830d00(const Unknown142830d00Array& aCopy)
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace f4m_142830d00

// @f4 0x142830e10
namespace f4m_142830e10 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_142830e10(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_142830e10

// @f4 0x142830e30
namespace f4m_142830e30 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_142830e30: construct the array allocator and base, then return it.
void* FUN_142830e30(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142830e30

// @f4 0x142830e90
namespace f4m_142830e90 {
struct Ref_142830e90 {
    char pad00[8];
    volatile long refCount;  // 08
};
struct Object_142830e90 {
    uint32_t id;          // 00
    char pad04[4];
    Ref_142830e90* ref;   // 08
    char member[8];       // 10
};
void FUN_142830d00(void* member, const void* source);

// Copies the object: its id, a new reference to its object, then the member at +0x10 (FUN_142830d00).
Object_142830e90* FUN_142830e90(Object_142830e90* object, const Object_142830e90* source)
{
    object->id = source->id;
    object->ref = source->ref;
    Ref_142830e90* ref = source->ref;
    if (ref) {
        _InterlockedIncrement(&ref->refCount);
    }
    object->ref = ref;
    FUN_142830d00(object->member, source->member);
    return object;
}
}   // namespace f4m_142830e90

// @f4 0x142830ed0
namespace f4m_142830ed0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace BSDistantObjectInstanceRenderer {
// One geometry drawn many times far away.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class InstancedGeom {
public:
    InstancedGeom();

    uint64_t unknown00;
    void* geometry;
    BSTArray instances;
};

// src: modding community (Buffout 4 PDB)
InstancedGeom::InstancedGeom() : geometry(0)
{
}
}
}   // namespace f4m_142830ed0

// @f4 0x142830f10
namespace f4m_142830f10 {
struct BSDistantObjectInstanceRenderer_InstanceBlock;  // BSDistantObjectInstanceRenderer::InstanceBlock
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>
struct BSDistantObjectInstanceRenderer_InstanceBlockArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_142830f10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSDistantObjectInstanceRenderer_InstanceBlockArray::FUN_142830f10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_142830f10

// @f4 0x142830f50
namespace f4m_142830f50 {
// src: PC_PDB_2019 0x142830f50 (declaration types; members are read and written at byte offsets)

void FUN_141b10fc0(uint8_t*);
void FUN_141b111f0(uint8_t*);
void FUN_141b11250(uint8_t*);

void FUN_142830f50(uint8_t* a0)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    t0 = *(uint64_t*)(a0);
    if ((t0 != (uint64_t)0)) {
        if ((*(uint32_t*)(a0 + 0x10) != 0)) {
            v0 = (t0 + (uint64_t)0x10);
            v1 = (uint64_t)*(uint32_t*)(a0 + 0x10);
            do {
                if ((*(uint64_t*)((uint8_t*)(uint8_t*)v0) != (uint64_t)0)) {
                    FUN_141b111f0((uint8_t*)v0);
                    *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x10) = 0;
                }
                FUN_141b10fc0((uint8_t*)(v0 + (uint64_t)0x10));
                FUN_141b11250((uint8_t*)v0);
                t1 = *(uint64_t*)((uint8_t*)(uint8_t*)v0 - 0x8);
                if ((t1 != (uint64_t)0)) {
                    r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
                    if ((r2 == 0)) {
                        ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
                    }
                }
                v0 = (v0 + (uint64_t)0x28);
                v1 = (v1 - (uint64_t)1);
            } while ((v1 != (uint64_t)0));
            v2 = v0;
        } else {
            v2 = t0;
        }
        FUN_141b111f0(a0);
        *(uint32_t*)(a0 + 0x10) = 0;
        v3 = v2;
    } else {
        v3 = (uint64_t)0;
    }
    FUN_141b10fc0((a0 + 0x10));
    FUN_141b11250(a0);
}
}   // namespace f4m_142830f50
