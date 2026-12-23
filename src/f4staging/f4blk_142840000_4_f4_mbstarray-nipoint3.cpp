// src/f4staging/f4blk_142840000_4_f4_mbstarray-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiTransform.h"
#include <new>
#include <string.h>
#include <xmmintrin.h>

// @f4 0x142844f40
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_142844f40 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

namespace BSCRC32 {
void GenerateCRC(unsigned &, uint64_t, unsigned);
}
struct BufferTable;
// Rehash receives the table kernel after the hash policy.
extern void FUN_142849b20(BufferTable *);
namespace BSGraphics {
class TriShape;
}
struct NiBound {
  NiPoint3 m_kCenter;
  union {
    float m_fRadius;
    int m_iRadiusAsInt;
  };
};
struct BSLightingShaderMaterialBase {
  char materialData[0xb8];
  float fLookupScale;
};
struct BSShaderProperty {
  char propertyData[0x58];
  BSLightingShaderMaterialBase *pMaterial;
};
class BSTriShape {
public:
  char sceneObject[0x70];
  NiTransform m_kWorld;
  NiBound m_kWorldBound;
  char geometryState[0x138 - 0xc0];
  BSShaderProperty *shaderProperty;
  void *skin;
  BSGraphics::TriShape *pRendererData;
  uint64_t vertexDesc;
  unsigned char ucType;
  char registration[7];
  unsigned TriangleCount;
  unsigned short VertexCount;
};
class BSMeshLODTriShape : public BSTriShape {
public:
  unsigned uiNumPrimitivesA[3];
};
extern void FUN_141b114f0(BSTAlignedHeapArrayAllocatorBase *);
struct GeomAllocator
    : BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator {
  GeomAllocator() { FUN_141b114f0(this); }
};
extern const void *DAT_142c6b140[];
// The aligned array passes the vtable and allocator without resetting the
// vtable.
struct GeomAllocatorFunctor {
  const void **vtable;
  GeomAllocator *allocator;
};
template <class K, class V> struct BSTScatterTableDefaultKVStorage {
  K Key;
  V Value;
  BSTScatterTableDefaultKVStorage(const K &key, const V &value)
      : Key(key), Value(value) {}
};
struct BufferTable {
  typedef BSTScatterTableDefaultKVStorage<BSGraphics::TriShape *, unsigned>
      Storage;
  struct Entry : Storage {
    Entry *pNext;
    Entry(BSGraphics::TriShape *key, unsigned value, Entry *next)
        : Storage(key, value), pNext(next) {}
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *bucket(unsigned value) const {
    return entries + (static_cast<size_t>(value) & (capacity - 1));
  }
  bool GetAt(BSGraphics::TriShape *key, unsigned &index) const {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
    Entry *found = 0;
    Entry *entry = entries ? bucket(crc) : 0;
    if (entry && entry->pNext) {
      do {
        if (entry->Key == key) {
          found = entry;
          break;
        }
        entry = entry->pNext;
      } while (entry && entry != sentinel);
    }
    bool hasEntry = found != 0;
    if (hasEntry)
      index = found->Value;
    return hasEntry;
  }
  __forceinline bool Insert(Entry *cells, unsigned h, BSGraphics::TriShape *key,
                            const unsigned &value) {
    if (!cells)
      return false;
    unsigned mask = capacity - 1;
    Entry *home = bucket(h);
    if (!home->pNext) {
      new (home) Entry(key, value, sentinel);
      --freeCount;
      return true;
    }
    Entry *p = home;
    do {
      if (p->Key == key) {
        p->Value = value;
        return true;
      }
      p = p->pNext;
    } while (p != sentinel);
    Entry *slot = 0;
    unsigned freeEntries = freeCount;
    if (!freeEntries)
      return false;
    do {
      freeIndex = (freeIndex - 1) & mask;
      Entry *entry = cells + freeIndex;
      if (!entry->pNext)
        slot = entry;
    } while (!slot);
    freeCount = freeEntries - 1;
    unsigned crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(home->Key), 0);
    Entry *prev = cells + (size_t(crc) & (capacity - 1));
    if (home == prev) {
      new (slot) Entry(key, value, home->pNext);
      home->pNext = slot;
    } else {
      while (prev->pNext != home)
        prev = prev->pNext;
      memcpy_s(slot, sizeof(Entry), home, sizeof(Entry));
      prev->pNext = slot;
      new (home) Entry(key, value, sentinel);
    }
    return true;
  }
  __forceinline void SetAt(BSGraphics::TriShape *const &key,
                           const unsigned &value) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
    unsigned h = crc;
    while (!Insert(entries, h, key, value))
      FUN_142849b20(this);
  }
};

class BSPackedCombinedGeomDataExtra {
public:
  struct GeomData {
    NiTransform Transform;
    NiBound BoundingObject;
    float LookupScale;
    GeomData() {}
    GeomData(const GeomData &rhs) {
      _mm_store_ps(Transform.m_Rotate.m_pEntry[0].m_pt,
                   _mm_load_ps(rhs.Transform.m_Rotate.m_pEntry[0].m_pt));
      _mm_store_ps(Transform.m_Rotate.m_pEntry[1].m_pt,
                   _mm_load_ps(rhs.Transform.m_Rotate.m_pEntry[1].m_pt));
      _mm_store_ps(Transform.m_Rotate.m_pEntry[2].m_pt,
                   _mm_load_ps(rhs.Transform.m_Rotate.m_pEntry[2].m_pt));
      Transform.m_fScale = 1.0f;
      _mm_store_ps(&Transform.m_Translate.x,
                   _mm_load_ps(&rhs.Transform.m_Translate.x));
      BoundingObject.m_kCenter.x = rhs.BoundingObject.m_kCenter.x;
      BoundingObject.m_kCenter.y = rhs.BoundingObject.m_kCenter.y;
      BoundingObject.m_kCenter.z = rhs.BoundingObject.m_kCenter.z;
      BoundingObject.m_fRadius = rhs.BoundingObject.m_fRadius;
      BoundingObject.m_iRadiusAsInt = rhs.BoundingObject.m_iRadiusAsInt;
      LookupScale = rhs.LookupScale;
    }
  };
  struct GeomDataArray : GeomAllocator, BSTArrayBase {
    static void *operator new(size_t n) {
      return MemoryManager::Instance().Allocate(n, 0, false);
    }
    __forceinline void Add(const GeomData &value) {
      GeomAllocatorFunctor functor = {DAT_142c6b140, this};
      unsigned index = AddUninitialized(
          reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
          iAllocSize, sizeof(GeomData));

      if (index != ~0u)
        new (static_cast<GeomData *>(pBuffer) + index) GeomData(value);
    }
  };
  struct ShapeData {
    GeomDataArray *pGeomDataA;
    unsigned uiPrims[3], uiOffsets[3], uiVerts;
  };
  struct ShapeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    ShapeData *Buffer() { return static_cast<ShapeData *>(data); }
    ShapeData &operator[](unsigned i) { return Buffer()[i]; }
    unsigned AddUninit() {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
      return AddUninitialized(functor, capacity, sizeof(ShapeData));
    }
  };
  char extraData[0x18];
  char DataMap[0x30];
  struct HashPolicy {
    void *policy;
  };
  struct SourceMap : HashPolicy, BufferTable {};
  SourceMap SrcDataMap;
  ShapeArray ShapeDataA;
  uint64_t uiVertexDesc;
  unsigned uiTotalVerts, uiTotalPrims;
  float fExtraLeafAnimDatas[2];
  bool bOwnShapeData;
  void AddShape(BSTriShape *);
};
static_assert(sizeof(BSPackedCombinedGeomDataExtra) == 0xb0,
              "geometry data size");

// src: PC_PDB_2019 0x142844f40
void BSPackedCombinedGeomDataExtra::AddShape(BSTriShape *apShape) {
  bOwnShapeData = false;
  const NiBound &bound = apShape->m_kWorldBound;
  const NiTransform &world = apShape->m_kWorld;
  const NiPoint3 &translation = world.m_Translate;

  BSGraphics::TriShape *key = apShape->pRendererData;
  unsigned index;
  if (!SrcDataMap.GetAt(key, index)) {
    index = ShapeDataA.AddUninit();
    ShapeDataA[index].uiVerts = apShape->VertexCount;
    if (apShape->ucType == 5) {
      BSMeshLODTriShape *lod = static_cast<BSMeshLODTriShape *>(apShape);
      unsigned total = 0;
      for (unsigned i = 0; i < 3; ++i) {
        unsigned prims = lod->uiNumPrimitivesA[i];
        ShapeDataA[index].uiPrims[i] = prims;
        ShapeDataA[index].uiOffsets[i] = total * 3;
        total += prims;
      }
    } else {
      ShapeDataA[index].uiPrims[0] = apShape->TriangleCount;
      ShapeDataA[index].uiOffsets[0] = 0;
      for (unsigned lod = 1; lod < 3; ++lod) {
        ShapeDataA[index].uiPrims[lod] = 0;
        ShapeDataA[index].uiOffsets[lod] = 0;
      }
    }
    ShapeDataA[index].pGeomDataA = new GeomDataArray;
    SrcDataMap.SetAt(key, index);
  }
  GeomData gd;
  gd.BoundingObject.m_fRadius = bound.m_fRadius;
  for (unsigned row = 0; row < 3; ++row) {
    NiPoint4 &dest = gd.Transform.m_Rotate.m_pEntry[row];
    const NiPoint4 &from = world.m_Rotate.m_pEntry[row];
    dest.v.x = from.v.x;
    dest.v.y = from.v.y;
    dest.v.z = from.v.z;
    dest.v.w = from.v.w;
  }
  gd.Transform.m_Translate.x = translation.x;
  gd.Transform.m_Translate.y = translation.y;
  gd.Transform.m_Translate.z = translation.z;
  gd.Transform.m_fScale = world.m_fScale;
  gd.BoundingObject.m_kCenter.x = bound.m_kCenter.x;
  gd.BoundingObject.m_kCenter.y = bound.m_kCenter.y;
  gd.BoundingObject.m_kCenter.z = bound.m_kCenter.z;
  gd.LookupScale = apShape->shaderProperty->pMaterial->fLookupScale;

  ShapeDataA[index].pGeomDataA->Add(gd);
  uiTotalVerts += ShapeDataA[index].uiVerts;
  for (unsigned primCount : ShapeDataA[index].uiPrims)
    uiTotalPrims += primCount;
}
}   // namespace f4m_142844f40
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
