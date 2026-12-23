// src/f4staging/f4blk_1402b0000_4_f4_mnipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include <new>
#include <stdint.h>

// @f4 0x1402b4200
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_1402b4200 {
#define NIPOINT3A_SPECIAL_MEMBERS

struct NiAVObject : NiRefObject {
  BSFixedString name;
};

class BSGeometrySegmentData {
public:
  unsigned int GetSubSegmentCount(unsigned int) const;
  unsigned int GetStartIndex(unsigned int, unsigned int) const;
  unsigned int GetNumPrimitives(unsigned int, unsigned int) const;
  bool GetSegmentEmpty(unsigned int, unsigned int) const;
  bool IsSubSegmentCuttable(unsigned int, unsigned int) const;
};

namespace BSGraphics {
class VertexBuffer;
class IndexBuffer;
class StructuredBuffer;
class Renderer {
public:
  void SetComputeConstants(unsigned char *apData, unsigned int auiBytes);
  void CSSetStructuredBufferUAV(unsigned int auiSlot, StructuredBuffer *apBuffer);
  void CSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer *apBuffer);
  void MarkStructuredBufferForReadBack(StructuredBuffer *apBuffer);
  void ClearBufferUAVSRV(VertexBuffer *apBuffer);
  void ClearBufferUAVSRV(IndexBuffer *apBuffer);
  void ClearComputeShader();
};
} // namespace BSGraphics
extern BSGraphics::Renderer DAT_1461e0900;
extern void FUN_141d0db90(BSGraphics::Renderer *self, BSGraphics::VertexBuffer *apBuffer);
extern void FUN_141d0dca0(BSGraphics::Renderer *self, BSGraphics::IndexBuffer *apBuffer);
extern void FUN_141d0dcc0(BSGraphics::Renderer *self, BSGraphics::IndexBuffer *apBuffer);
extern void FUN_141d0dbb0(BSGraphics::Renderer *self, BSGraphics::VertexBuffer *apBuffer);
extern void FUN_141d0b390(BSGraphics::Renderer *self);
extern void FUN_141d0dc60(BSGraphics::Renderer *self, unsigned int aSlot, BSGraphics::IndexBuffer *apBuffer);
extern void FUN_141d0d980(BSGraphics::Renderer *self, unsigned int aSlot, BSGraphics::VertexBuffer *apBuffer);
extern void FUN_141d0d940(BSGraphics::Renderer *self, unsigned int aSlot, BSGraphics::VertexBuffer *apBuffer);
extern void FUN_141d0dc20(BSGraphics::Renderer *self, unsigned int aSlot, BSGraphics::IndexBuffer *apBuffer);
extern void FUN_141d0b3b0(BSGraphics::Renderer *self);

class Dispatcher {
public:
  virtual void Slot0();
  virtual void Slot1();
  virtual void Dispatch(unsigned int, unsigned int, unsigned int, unsigned int);
};
extern Dispatcher *DAT_146723140;

struct RendererData {
  char state[8];
  BSGraphics::VertexBuffer *vertexBuffer;
  BSGraphics::IndexBuffer *indexBuffer;
};

class BSSubIndexTriShape {
public:
  struct Operations {
    void (*baseOperations[59])();
    BSGeometrySegmentData *(*getSegmentData)(BSSubIndexTriShape *);
    void (*segmentOperation)();
    BSGraphics::IndexBuffer *(*getCustomIndexBuffer)(BSSubIndexTriShape *);
  };
  const Operations *vtable;
  char sceneObjectBoundsAndProperties[0x140 - sizeof(Operations *)];
  void *pSkin;
  RendererData *rendererData;
  BSGeometrySegmentData *GetSegmentData() { return vtable->getSegmentData(this); }
  BSGraphics::IndexBuffer *GetCustomIndexBuffer() { return vtable->getCustomIndexBuffer(this); }
};

struct BSTObjectArenaScrapAllocBase {
  void *heap;
  BSTObjectArenaScrapAllocBase();
};

struct Chunk {
  unsigned int entries[32];
  Chunk *next;
};
struct ChunkQueue_1402a0070 {
  BSTObjectArenaScrapAllocBase allocator;
  Chunk *head, **tailLink, *tail, *freeList;
  unsigned int *write, *read;
  unsigned int count;
  ChunkQueue_1402a0070() : head(0), tailLink(&head), tail(0), freeList(0), write(0), read(0), count(0) {}
  ~ChunkQueue_1402a0070();
};
struct IndexList : ChunkQueue_1402a0070 {};
// The fourth argument receives the matching indices in the chunk queue.
extern void FUN_141b9ce60(const BSGeometrySegmentData *, unsigned int, const BSFixedString &, IndexList *,
                          bool);

struct ArenaIterator {
  unsigned int *p;
  Chunk *chunk;
  unsigned int *end;
  __forceinline ArenaIterator(IndexList &list) : p(list.read), chunk(list.head), end(chunk->entries + 32) {}
  __forceinline unsigned int operator*() const { return *p; }
  __forceinline void operator++() {
    if (++p >= end) {
      chunk = chunk->next;
      if (chunk) {
        p = chunk->entries;
        end = chunk->entries + 32;
      }
    }
  }
};
static __forceinline bool Contains(IndexList &list, unsigned int value) {
  if (list.count == 0)
    return false;
  ArenaIterator it(list);
  bool found = false;
  unsigned int keepGoing = 1;
  for (unsigned int remaining = list.count; remaining; ++it) {
    --remaining;
    if (keepGoing != 1)
      break;
    if (*it == value) {
      found = true;
      keepGoing = 0;
    } else {
      keepGoing = 1;
    }
  }
  return found;
}
class BGSDismembermentManager;
namespace BSDismember {
struct ComputeSegmentData {
  unsigned int range, whole, below, above;
  __forceinline void Set(unsigned int start, unsigned int primitives, unsigned int aWhole,
                         unsigned int aBelow, unsigned int aAbove) {
    range = (start << 16) | (unsigned short)primitives;
    whole = aWhole;
    below = aBelow;
    above = aAbove;
  }
};
struct DismemberCSData {
  NiPoint3A RefPoseBinormal;
  NiPoint3A RefPoseTangent;
  NiTransform RefPose;
  char outputState[0x70];
  unsigned int OriginalStride;
  unsigned int NewStride;
  unsigned __int64 OriginalVertexDesc;
  unsigned __int64 NewVertexDesc;
  unsigned int CreatedVertexBufferSize;
  BSGraphics::VertexBuffer *pNewVertexBuffer;
  unsigned int NewVertexBufferSize;
  BSGraphics::StructuredBuffer *pOutputStructuredBuffer;
  BSGraphics::IndexBuffer *pNewBodyIndexBuffer;
  unsigned int NewBodyIndexBufferSize;
  BSGraphics::IndexBuffer *pNewLimbIndexBuffer;
  unsigned int NewLimbIndexBufferSize;
  unsigned int NewSubsegmentBufferSize;
  BSGraphics::IndexBuffer *pNewStumpIndexBuffer;
  BSGraphics::IndexBuffer *pNewLimbStumpIndexBuffer;
  BSGraphics::IndexBuffer *pNewBodyMeatCuffIndexBuffer;
  BSGraphics::IndexBuffer *pNewLimbMeatCuffIndexBuffer;
  NiTransform SharedXForm;
  NiTransform OriginOffset;
  __m128 CutPos;
  __m128 CutNormal;
  BSSubIndexTriShape *pOriginalTri;
  unsigned int SegmentId;
  // The two cut vectors arrive as aligned copies.
  DismemberCSData(BSSubIndexTriShape *apTri, const __m128 &arCutPos, const __m128 &arCutNormal,
                  const NiTransform &arSharedXForm, const NiTransform &arReferencePose,
                  unsigned int aSegmentId);
};
} // namespace BSDismember

struct DataArray : BSTArrayHeapAllocator, BSTArrayBase {
  __forceinline void Add(BSDismember::DismemberCSData *const &value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int index = AddUninitialized(functor, capacity, sizeof(BSDismember::DismemberCSData *));
    if (index != 0xffffffff) {
      BSDismember::DismemberCSData **slot = static_cast<BSDismember::DismemberCSData **>(data) + index;
      if (slot)
        *slot = value;
    }
  }
};
struct DismemberInfo {
  NiTransform referencePose;
  char poseState[0x10];
  NiAVObject *bone;
  char boneState[0x3c];
  unsigned int segmentId;
  char idState[8];
  DataArray dataA;
};

// The callback receives the captured state first and the shape by reference.
struct Closure {
  NiPoint3A &cutPos;
  NiPoint3A &cutNormal;
  NiTransform &sharedXForm;
  DismemberInfo &info;
  BGSDismembermentManager *manager;
};

template <class T> static inline void AddToBuffer(unsigned char *apBuffer, unsigned int &auiOffset, const T &aValue) {
  *reinterpret_cast<T *>(apBuffer + auiOffset) = aValue;
  auiOffset += sizeof(T);
}

static inline void AlignBuffer(unsigned int &auiOffset) { auiOffset = (auiOffset + 15) & ~15u; }

// The manager arrives first, followed by the source and output arguments.
// @f4-second-body 0x1402b00b0
void FUN_1402b00b0(BGSDismembermentManager *manager, const BSDismember::DismemberCSData &arDismemberData,
                   BSDismember::ComputeSegmentData *const apComputeSegmentData,
                   const unsigned int &numSegments,
                   const unsigned int &aConstantBufferSizeMax,
                   unsigned char *apConstantBuffer) {
  unsigned int uiOffset = 0;
  const unsigned int normalOffset = (unsigned int)((arDismemberData.OriginalVertexDesc >> 14) & 0x3c);
  const unsigned int tangentOffset = (unsigned int)((arDismemberData.OriginalVertexDesc >> 18) & 0x3c);
  const unsigned int texCoordOffset = (unsigned int)((arDismemberData.OriginalVertexDesc >> 6) & 0x3c);
  const unsigned int secondaryTexCoordOffset = (unsigned int)((arDismemberData.OriginalVertexDesc >> 10) & 0x3c);
  const unsigned int colorOffset = (unsigned int)((arDismemberData.OriginalVertexDesc >> 22) & 0x3c);
  const unsigned int skinOffset = (unsigned int)((arDismemberData.OriginalVertexDesc >> 26) & 0x3c);
  const unsigned int newAttributeOffset = (unsigned int)((arDismemberData.NewVertexDesc >> 34) & 0x3c);
  const unsigned int originalStride = arDismemberData.OriginalStride;

  // Each rotation column occupies three floats and one unused lane.
  NiPoint4 tmp;
  tmp.m_pt[0] = arDismemberData.RefPose.m_Rotate.m_pEntry[0].v.x;
  tmp.m_pt[1] = arDismemberData.RefPose.m_Rotate.m_pEntry[1].v.x;
  tmp.m_pt[2] = arDismemberData.RefPose.m_Rotate.m_pEntry[2].v.x;
  AddToBuffer(apConstantBuffer, uiOffset, _mm_load_ps(tmp.m_pt));
  tmp.m_pt[0] = arDismemberData.RefPose.m_Rotate.m_pEntry[0].v.y;
  tmp.m_pt[1] = arDismemberData.RefPose.m_Rotate.m_pEntry[1].v.y;
  tmp.m_pt[2] = arDismemberData.RefPose.m_Rotate.m_pEntry[2].v.y;
  AddToBuffer(apConstantBuffer, uiOffset, _mm_load_ps(tmp.m_pt));
  tmp.m_pt[0] = arDismemberData.RefPose.m_Rotate.m_pEntry[0].v.z;
  tmp.m_pt[1] = arDismemberData.RefPose.m_Rotate.m_pEntry[1].v.z;
  tmp.m_pt[2] = arDismemberData.RefPose.m_Rotate.m_pEntry[2].v.z;
  AddToBuffer(apConstantBuffer, uiOffset, _mm_load_ps(tmp.m_pt));
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.CutPos);
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.CutNormal);
  AddToBuffer(apConstantBuffer, uiOffset, originalStride);
  AddToBuffer(apConstantBuffer, uiOffset, normalOffset);
  AddToBuffer(apConstantBuffer, uiOffset, tangentOffset);
  AddToBuffer(apConstantBuffer, uiOffset, texCoordOffset);
  AddToBuffer(apConstantBuffer, uiOffset, secondaryTexCoordOffset);
  AddToBuffer(apConstantBuffer, uiOffset, colorOffset);
  AddToBuffer(apConstantBuffer, uiOffset, skinOffset);
  AddToBuffer(apConstantBuffer, uiOffset, newAttributeOffset);
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.NewStride);
  AlignBuffer(uiOffset);
  AddToBuffer(apConstantBuffer, uiOffset, 1u);
  AddToBuffer(apConstantBuffer, uiOffset, numSegments);
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.NewBodyIndexBufferSize);
  AlignBuffer(uiOffset);
  for (unsigned int i = 0; i < 12; ++i) {
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].range);
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].whole);
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].below);
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].above);
  }
}

// src: PC_PDB_2019 0x1402b4200
int FUN_1402b4200(Closure *self, BSSubIndexTriShape *const &arShape) {
  BSDismember::DismemberCSData *data;
  void *memory = MemoryManager::Instance().Allocate(sizeof(BSDismember::DismemberCSData), 0, false);
  if (memory) {
    const DismemberInfo &info = self->info;
    BSSubIndexTriShape *tri = arShape;
    data = ::new (memory) BSDismember::DismemberCSData(tri, self->cutPos, self->cutNormal, self->sharedXForm,
                                                       info.referencePose, info.segmentId);
  } else
    data = 0;
  BSGeometrySegmentData *segments = arShape->GetSegmentData();
  BSGraphics::IndexBuffer *indexBuffer = data->pOriginalTri->GetCustomIndexBuffer();
  RendererData *rendererData = data->pOriginalTri->rendererData;
  if (!indexBuffer)
    indexBuffer = rendererData->indexBuffer;
  FUN_141d0db90(&DAT_1461e0900, rendererData->vertexBuffer);
  FUN_141d0dca0(&DAT_1461e0900, indexBuffer);
  FUN_141d0dcc0(&DAT_1461e0900, data->pNewBodyIndexBuffer);
  FUN_141d0dbb0(&DAT_1461e0900, data->pNewVertexBuffer);
  FUN_141d0dcc0(&DAT_1461e0900, data->pNewStumpIndexBuffer);
  FUN_141d0dcc0(&DAT_1461e0900, data->pNewLimbIndexBuffer);
  FUN_141d0dcc0(&DAT_1461e0900, data->pNewLimbStumpIndexBuffer);
  FUN_141d0dcc0(&DAT_1461e0900, data->pNewBodyMeatCuffIndexBuffer);
  FUN_141d0dcc0(&DAT_1461e0900, data->pNewLimbMeatCuffIndexBuffer);

  typedef BSDismember::ComputeSegmentData Segment;
  enum { segmentLimit = 12, segmentBytes = segmentLimit * sizeof(Segment), constantBytes = 0x150 };

  // The final probe can write a thirteenth record. The output reuses its space after the loop.
  __declspec(align(16)) unsigned char scratch[segmentBytes + constantBytes];
  Segment *computeSegmentData = ::new (scratch) Segment[segmentLimit + 1];
  memset(computeSegmentData, 0, segmentBytes);
  const unsigned int subSegmentCount = segments->GetSubSegmentCount(self->info.segmentId);
  unsigned int numSegments;
  const unsigned int limitedCount =
      subSegmentCount < segmentLimit - 1 ? subSegmentCount : segmentLimit - 1;
  if (limitedCount != 0) {
    IndexList subSegsPerBipedPartA;
    FUN_141b9ce60(segments, self->info.segmentId, self->info.bone->name, &subSegsPerBipedPartA, true);
    unsigned int minIndex = ~0u;
    unsigned int maxIndex = ~0u;
    {
      Chunk *chunk = subSegsPerBipedPartA.head;
      unsigned int *p = subSegsPerBipedPartA.read;
      uintptr_t end = reinterpret_cast<uintptr_t>(chunk) + sizeof(chunk->entries);
      unsigned int remaining = subSegsPerBipedPartA.count;
      while (remaining) {
        unsigned int value = *p;
        --remaining;
        if (minIndex == ~0u || value < minIndex)
          minIndex = value;
        if (maxIndex == ~0u || value > maxIndex)
          maxIndex = value;
        if (reinterpret_cast<uintptr_t>(++p) >= end) {
          chunk = chunk->next;
          if (chunk) {
            p = chunk->entries;
            end = reinterpret_cast<uintptr_t>(chunk) + sizeof(chunk->entries);
          }
        }
      }
    }
    for (unsigned int i = 0; segmentLimit >= i; ++i) {
      unsigned int start = segments->GetStartIndex(self->info.segmentId, i);
      unsigned int primitives = segments->GetNumPrimitives(self->info.segmentId, i);
      if (segments->GetSegmentEmpty(self->info.segmentId, i))
        continue;
      if (subSegsPerBipedPartA.count) {
        bool found = Contains(subSegsPerBipedPartA, i);
        if (found && segments->IsSubSegmentCuttable(self->info.segmentId, i)) {
          computeSegmentData[i].Set(start, primitives, 0, 0, 0);
          continue;
        }
        bool below = subSegsPerBipedPartA.count != 0 && i < minIndex;
        bool above = subSegsPerBipedPartA.count != 0 && i > maxIndex;
        if (below || above) {
          computeSegmentData[i].Set(start, primitives, 0, below, above);
        } else {
          computeSegmentData[i].Set(start, primitives, 1, 0, 0);
        }
      } else {
        computeSegmentData[i].Set(start, primitives, 1, 0, 0);
      }
    }
    numSegments = limitedCount;
  } else {
    unsigned int start = segments->GetStartIndex(self->info.segmentId, 0xff);
    unsigned int primitives = segments->GetNumPrimitives(self->info.segmentId, 0xff);
    computeSegmentData[0].Set(start, primitives, 1, 0, 0);
    numSegments = 1;
  }
  unsigned char *constantBuffer = scratch + segmentBytes;
  {
    const unsigned int constantBufferSizeC = constantBytes;
    FUN_1402b00b0(self->manager, *data, computeSegmentData, numSegments, constantBufferSizeC,
                  constantBuffer);
  }
  FUN_141d0b390(&DAT_1461e0900);
  DAT_1461e0900.SetComputeConstants(constantBuffer, constantBytes);
  FUN_141d0dc60(&DAT_1461e0900, 0, indexBuffer);
  FUN_141d0d980(&DAT_1461e0900, 1, rendererData->vertexBuffer);
  DAT_1461e0900.CSSetStructuredBufferUAV(0, data->pOutputStructuredBuffer);
  FUN_141d0d940(&DAT_1461e0900, 1, data->pNewVertexBuffer);
  FUN_141d0dc20(&DAT_1461e0900, 2, data->pNewBodyIndexBuffer);
  FUN_141d0dc20(&DAT_1461e0900, 3, data->pNewStumpIndexBuffer);
  FUN_141d0dc20(&DAT_1461e0900, 4, data->pNewLimbIndexBuffer);
  FUN_141d0dc20(&DAT_1461e0900, 5, data->pNewLimbStumpIndexBuffer);
  FUN_141d0dc20(&DAT_1461e0900, 6, data->pNewBodyMeatCuffIndexBuffer);
  FUN_141d0dc20(&DAT_1461e0900, 7, data->pNewLimbMeatCuffIndexBuffer);
  DAT_146723140->Dispatch(0, 1, 1, 1);
  DAT_1461e0900.MarkStructuredBufferForReadBack(data->pOutputStructuredBuffer);
  DAT_1461e0900.CSSetStructuredBufferSR(0, 0);
  DAT_1461e0900.CSSetStructuredBufferSR(1, 0);
  DAT_1461e0900.CSSetStructuredBufferUAV(0, 0);
  DAT_1461e0900.CSSetStructuredBufferUAV(1, 0);
  DAT_1461e0900.CSSetStructuredBufferUAV(2, 0);
  DAT_1461e0900.CSSetStructuredBufferUAV(3, 0);
  DAT_1461e0900.CSSetStructuredBufferUAV(4, 0);
  DAT_1461e0900.CSSetStructuredBufferUAV(5, 0);
  DAT_1461e0900.CSSetStructuredBufferUAV(6, 0);
  DAT_1461e0900.CSSetStructuredBufferUAV(7, 0);
  DAT_1461e0900.ClearBufferUAVSRV(rendererData->vertexBuffer);
  DAT_1461e0900.ClearBufferUAVSRV(indexBuffer);
  DAT_1461e0900.ClearComputeShader();
  FUN_141d0b3b0(&DAT_1461e0900);

  self->info.dataA.Add(data);
  return 1;
}
}   // namespace f4m_1402b4200
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
