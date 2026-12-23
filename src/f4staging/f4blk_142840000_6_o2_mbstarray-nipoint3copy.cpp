// src/f4staging/f4blk_142840000_6_o2_mbstarray-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "NiTransform.h"
#include <new>
#include <string.h>

// @f4 0x142846f10
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_142846f10 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSStaticTriShapeDB {
public:
  struct CpuBuffer {
    const unsigned char *vertices;
    const unsigned short *indices;
  };
};

struct MeshOffsetsEntry {
  const void *source;
  unsigned short offset;
};
struct MeshIndexNode {
  MeshOffsetsEntry keys[4];
  MeshIndexNode *children[5];
  unsigned used;
};
struct MeshInsertResult {
  MeshOffsetsEntry key;
  MeshIndexNode *right;
};
struct MeshInsertCount {
  unsigned short *base;
  unsigned count;
};
struct MeshIndex;
struct BSTObjectArenaScrapAlloc {
  void *arena;
  void *Allocate(unsigned size) const;
};
// Insertion receives the mesh tree node, split accumulator and previous offset
// by reference or address.
extern bool FUN_14283eed0(MeshIndex *, MeshIndexNode *, unsigned &,
                          MeshInsertResult &, const void *const &,
                          const unsigned short &, MeshInsertCount &, bool);
struct MeshIndex : BSTObjectArenaScrapAlloc {
  unsigned size, capacity;
  MeshIndexNode *root;
  MeshIndexNode *freeList;
  MeshIndexNode *allocate() {
    MeshIndexNode *node = freeList;
    if (node)
      freeList = node->children[0];
    else {
      node = static_cast<MeshIndexNode *>(Allocate(128));
      capacity += 4;
    }
    return node;
  }
};

class NiBound {
public:
  NiPoint3 m_kCenter;
  union {
    float m_fRadius;
    int m_iRadiusAsInt;
  };
  // The bound keeps both float and integer views of the radius.
  NiBound(const NiBound &bound) : m_kCenter(bound.m_kCenter) {
    m_fRadius = bound.m_fRadius;
    m_iRadiusAsInt = bound.m_iRadiusAsInt;
  }
  NiBound &operator=(const NiBound &bound) {
    float radius = bound.m_fRadius;
    m_kCenter = bound.m_kCenter;
    m_fRadius = radius;
    return *this;
  }
  void Merge(const NiBound *pBound);
};
typedef BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator
    AlignedAllocator;
typedef BSTArray<NiBound, AlignedAllocator> BoundsArray;
class BSFadeNode {
public:
  unsigned char pad000[0x180];
  BoundsArray MergedGeomBounds;
};
extern const void *DAT_142c6b140[];
extern const void *DAT_142c496c8[];
struct BoundAllocatorFunctor {
  const void **vtable;
  AlignedAllocator *allocator;
};
class BSPackedCombinedGeomDataExtra {
public:
  struct GeomData {
    NiTransform transform;
    NiBound bound;
    float color;
  };
  struct ShapeData {
    const BSTArray<GeomData, AlignedAllocator> *instances;
    unsigned uiLODTris[3], startIndex[3], uiNumVerts;
  };
};
class BSMergeInstancedTriShape {
public:
  struct ShapeData {
    NiTransform transform;
    float color;
  };
};
struct lambda_68707ef3a63e0fe12189b6cce3aa0a0d {
  unsigned &lodIndex;
  MeshIndex &meshOffsets;
  unsigned short &currentShapeIndex;
  unsigned &vertexSize;
  unsigned char *&pvertexBuffer_current;
  unsigned &bestIndexAlignment;
  unsigned short *&pindexBuffer_current;
  unsigned &totalIndexBeingCopied;
  unsigned short *&pCurrentShapeId;
  unsigned &indexOffset;
  bool &firstBoundToMerge;
  NiBound &mergedObjectBounds;
  BSFadeNode *&apFadeNode;
  BSMergeInstancedTriShape::ShapeData *&pshapeDatas;
  bool &doColor;
  unsigned operator()(const BSStaticTriShapeDB::CpuBuffer *,
                      const BSPackedCombinedGeomDataExtra::ShapeData &) const;
};

// src: PC_PDB_2019 0x142846f10
unsigned lambda_68707ef3a63e0fe12189b6cce3aa0a0d::operator()(
    const BSStaticTriShapeDB::CpuBuffer *apRendererData,
    const BSPackedCombinedGeomDataExtra::ShapeData &arShapeData) const {
  if (arShapeData.uiLODTris[lodIndex] > 0) {
    unsigned short currentIndexOffset = 0;
    const unsigned char *vertices = apRendererData->vertices;
    const unsigned short *indices = apRendererData->indices;
    bool added;
    {
      const void *key = apRendererData;
      const unsigned short &value = currentShapeIndex;
      MeshIndex &index = meshOffsets;
      if (!index.root) {
        MeshIndexNode *node = index.allocate();
        node->used = 0;
        index.root = node;
        node->children[0] = 0;
      }
      MeshIndexNode *old = index.root;
      unsigned split;
      MeshInsertResult result;
      MeshInsertCount count;
      result.key.source = 0;
      result.key.offset = 0;
      result.right = 0;
      split = 0;
      count.base = &currentIndexOffset;
      count.count = 1;
      added =
          FUN_14283eed0(&index, old, split, result, key, value, count, true);
      if (split) {
        MeshIndexNode *node = index.allocate();
        node->used = 1;
        node->children[0] = old;
        node->keys[0].source = result.key.source;
        node->keys[0].offset = result.key.offset;
        node->children[1] = result.right;
        index.root = node;
      }
      index.size += count.count;
    }
    bool reused = !added;
    if (!reused)
      currentIndexOffset = currentShapeIndex;

    unsigned numVerts = arShapeData.uiNumVerts;
    if (!reused) {
      unsigned bytes = vertexSize * numVerts;
      memcpy_s(pvertexBuffer_current, bytes, vertices, bytes);
      pvertexBuffer_current += bytes;
      currentShapeIndex += static_cast<unsigned short>(numVerts);
    }
    const BSTArray<BSPackedCombinedGeomDataExtra::GeomData, AlignedAllocator>
        &instances = *arShapeData.instances;
    const unsigned alignment = bestIndexAlignment;
    const unsigned triangles = arShapeData.uiLODTris[lodIndex];
    const unsigned padded = ((triangles - 1) / alignment + 1) * alignment;
    const unsigned indexCount = triangles * 3;
    const unsigned paddedCount = padded * 3;
    for (unsigned i = 0, n = instances.size; i < n; ++i) {
      memset(pindexBuffer_current, 0, paddedCount * sizeof(unsigned short));
      const BSPackedCombinedGeomDataExtra::GeomData &instance =
          static_cast<const BSPackedCombinedGeomDataExtra::GeomData *>(
              instances.pBuffer)[i];
      totalIndexBeingCopied += indexCount;
      unsigned bytes = indexCount * 2;
      memcpy_s(pindexBuffer_current, bytes,
               indices + arShapeData.startIndex[lodIndex], bytes);
      for (unsigned j = 0; j < indexCount; ++j)
        pindexBuffer_current[j] += currentIndexOffset;
      pindexBuffer_current += paddedCount;
      for (unsigned j = 0; j < padded / bestIndexAlignment; ++j) {
        *pCurrentShapeId = static_cast<unsigned short>(indexOffset);
        ++pCurrentShapeId;
      }
      if (!firstBoundToMerge) {
        mergedObjectBounds.Merge(&instance.bound);
      } else {
        mergedObjectBounds = instance.bound;
        firstBoundToMerge = false;
      }
      if (apFadeNode) {
        BoundsArray &bounds = apFadeNode->MergedGeomBounds;
        unsigned slot;
        {
          BoundAllocatorFunctor functor = {DAT_142c6b140, &bounds};
          slot = bounds.AddUninitialized(
              reinterpret_cast<const BSTArrayBase::IAllocatorFunctor &>(
                  functor),
              bounds.iAllocSize, sizeof(NiBound));
          functor.vtable = DAT_142c496c8; // Restore the base allocator functor
                                          // on destruction.
        }
        if (slot != ~0u)
          new (static_cast<NiBound *>(bounds.pBuffer) + slot)
              NiBound(instance.bound);
      }
      NiTransform &dest = pshapeDatas[indexOffset].transform;
      for (unsigned row = 0; row < 3; ++row) {
        const NiPoint4::NiPoint4Struct &entry =
            instance.transform.m_Rotate.m_pEntry[row].v;
        NiPoint4::NiPoint4Struct &target = dest.m_Rotate.m_pEntry[row].v;
        float w = entry.w;
        float z = entry.z;
        float y = entry.y;
        target.x = entry.x;
        target.y = y;
        target.z = z;
        target.w = w;
      }
      dest.m_Translate = instance.transform.m_Translate;
      dest.m_fScale = instance.transform.m_fScale;
      if (doColor)
        pshapeDatas[indexOffset].color = instance.color;
      else
        pshapeDatas[indexOffset].color = 1.0f;
      ++indexOffset;
    }
  }
  return 1;
}
}   // namespace f4m_142846f10
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
