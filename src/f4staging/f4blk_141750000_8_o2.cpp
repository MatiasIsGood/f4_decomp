// src/f4staging/f4blk_141750000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"
#include "havok_base.h"
#include <windows.h>

// @f4 0x1417587d0
namespace f4m_1417587d0 {
struct hknpBodyId {
  int m_value;
  operator int() const { return m_value; }
};
struct hknpMotion {
  char state[128];
};
struct hknpMaterial {
  char m_identity[12];
  unsigned m_flags;
  char m_properties[64];
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const void *m_shape;
  char m_boundsAndIds[24];
  unsigned m_motionId, m_broadPhaseId;
  hkBool32 isAddedToWorld() const { return m_broadPhaseId + 1; }
  unsigned short m_materialId;
  char m_qualityAndProperties[30];
};
struct hknpWorld {
  char m_bodyManagerState[32];
  hknpBody *m_bodies;
  char m_managerState[0xe0 - 40];
  hknpMotion *m_motions;
  char m_simulationState[0x170 - 0xe8];
  const void *m_spaceSplitter;
  char m_broadPhaseState[0x1e0 - 0x178];
  hkSimdFloat32 m_collisionTolerance;
  char m_solverState[0x330 - 0x1f0];
  hknpSolverInfo m_solverInfo;
};
struct hknpCdBodyBase {
  const hknpBody *m_body;
  const void *m_quality;
  const hknpMotion *m_motion;
  const void *m_rootShape;
  const hknpMaterial *m_material;
  unsigned m_shapeKey;
};
struct hknpCollisionCache {
  hknpBodyId m_bodyA, m_bodyB;
  unsigned char m_type, m_sizeDiv16, m_scratch, m_properties;
  unsigned short m_linearTim;
  enum QualityFlag { DEACTIVATED = 0x4000 };
  hkFlags<QualityFlag, unsigned short> m_qualityFlags;
  int getSizeInBytes() const { return m_sizeDiv16 * 16; }
};
struct hknpManifoldCollisionCache : hknpCollisionCache {
  char m_contactData[24];
  void *m_contactJacobianBlock;
  unsigned short m_contactJacobianOffset;
};
class hknpSimulationThreadContext;
struct hknpModifierSharedData {
  const void *m_collisionFilter;
  const void *m_spaceSplitter;
  const void *m_intSpaceUtil;
  const hknpSolverInfo *m_solverInfo;
  hkSimdFloat32 m_collisionTolerance;
};
class hkThreadLocalBlockStreamAllocator;
namespace hkBlockStreamBase {
class Stream {
public:
  void *m_allocator;
  int m_numTotalElements;
};
class Writer {
public:
  Stream *m_blockStream;
  struct Block {
    char header[32], data[4064];
  } *m_currentBlock;
  int m_currentByteLocation, m_currentBlockNumElems;
  hkThreadLocalBlockStreamAllocator *m_tlAllocator;
  hkBool m_finalized;
  int m_accessSize;
  Writer() : m_blockStream(0) {}
  void setToEndOfStream(hkThreadLocalBlockStreamAllocator *, Stream *);
  void finalize();
  void *reserve(int bytes) {
    return m_currentByteLocation + bytes <= 4064
               ? m_currentBlock->data + m_currentByteLocation
               : allocateAndAccessNewBlock();
  }
  void advance(int bytes) {
    m_currentByteLocation += bytes;
    ++m_currentBlockNumElems;
  }

protected:
  void *allocateAndAccessNewBlock();
};
class Range {
public:
  Writer::Block *m_startBlock;
  unsigned short m_startByteLocation, m_startBlockNumElements;
  int m_numElements;
  Range() : m_numElements(0) {}
  void setStartPoint(const Writer *__restrict writer) {
    Writer::Block *block = writer->m_currentBlock;
    unsigned short location = (unsigned short)writer->m_currentByteLocation;
    unsigned short count = (unsigned short)writer->m_currentBlockNumElems;
    int numElements = -(writer->m_blockStream->m_numTotalElements +
                        writer->m_currentBlockNumElems);
    m_startBlock = block;
    m_startByteLocation = location;
    m_startBlockNumElements = count;
    m_numElements = numElements;
  }
  void setEndPoint(const Writer *__restrict);
};
class Reader {
public:
  const Writer::Block *m_currentBlock;
  const char *m_currentByteLocation;
  int m_numElementsToReadInOtherBlocks, m_numElementsToReadInThisBlock;
  void setToRange(const Range *);
  const void *advance(int bytes) {
    if (--m_numElementsToReadInThisBlock > 0) {
      const char *next = m_currentByteLocation + bytes;
      m_currentByteLocation = next;
      return next;
    }
    return advanceToNewBlock();
  }

protected:
  const void *advanceToNewBlock();
};
} // namespace hkBlockStreamBase
class hknpCollisionCacheStream : public hkBlockStreamBase::Stream {};
class hknpCollisionCacheRange : public hkBlockStreamBase::Range {};
class hknpCollisionCacheWriter : public hkBlockStreamBase::Writer {};
class hknpCollisionDetector {
public:
  virtual ~hknpCollisionDetector();
  virtual void createCache();
  virtual void destruct(const hknpSimulationThreadContext &,
                        const hknpModifierSharedData &,
                        const hknpCollisionCache *, hknpCollisionCacheStream &,
                        void *, const hknpCdBodyBase &, const hknpCdBodyBase &,
                        int);
  virtual void collide();
  virtual void moveCache();
  virtual void moveAndConsumeChildCaches(const hknpSimulationThreadContext &,
                                         hknpCollisionCache *,
                                         hknpCollisionCacheStream &, void *,
                                         hknpCollisionCacheWriter &);
  int m_childCacheType;
};
class hknpModifier {
public:
  virtual ~hknpModifier();
  virtual void callback1();
  virtual void callback2();
  virtual void callback3();
  virtual void callback4();
  virtual void callback5();
  virtual void callback6();
  virtual void callback7();
  virtual void callback8();
  virtual void callback9();
  virtual void callback10();
  virtual void callback11();
  virtual void callback12();
  virtual void cacheReactivatedCallback(const hknpSimulationThreadContext &,
                                        const hknpModifierSharedData &,
                                        const hknpCdBodyBase &,
                                        const hknpCdBodyBase &,
                                        const hknpCollisionCache *);
};
struct hknpModifierManager {
  struct ModifierEntry {
    unsigned m_flags;
    hknpModifier *m_modifier;
  };
  struct ModifierList {
    unsigned m_combinedFlags;
    int m_numModifiers;
    ModifierEntry m_modifiers[8];
  };
  ModifierList m_modifiersPerFunction[10];
  char m_solverState[0x5a8 - 0x550];
  hknpCollisionDetector *m_collisionDetectors[8];
  void *m_collisionFilter;
  unsigned m_globalBodyFlags;
  void fireCacheReactivated(const hknpSimulationThreadContext &tl,
                            const hknpModifierSharedData &shared,
                            const hknpCdBodyBase &cdBodyA,
                            const hknpCdBodyBase &cdBodyB,
                            const hknpCollisionCache *cache) const {
    enum ModifierFlag { NONE = 0 };
    const hkFlags<ModifierFlag, unsigned> enabled(
        m_globalBodyFlags | cdBodyB.m_material->m_flags |
        cdBodyA.m_material->m_flags | cdBodyB.m_body->m_flags |
        cdBodyA.m_body->m_flags);
    const hknpModifierManager::ModifierList &list = m_modifiersPerFunction[9];
    if (enabled.anyIsSet(list.m_combinedFlags)) {
      int i = 0;
      do {
        const hknpModifierManager::ModifierEntry &entry = list.m_modifiers[i];
        if (enabled.anyIsSet(entry.m_flags))
          entry.m_modifier->cacheReactivatedCallback(tl, shared, cdBodyA,
                                                     cdBodyB, cache);
      } while (++i < list.m_numModifiers);
    }
  }
};
class hknpSimulationThreadContext {
public:
  hknpWorld *m_world;
  char worldState[16];
  hknpMaterial *m_materials;
  char materialState[16];
  hknpModifierManager *m_modifierManager;
  char m_contextState[0x278 - 0x38];
  hkThreadLocalBlockStreamAllocator *m_heapAllocator;
};
void FUN_1417587d0(const hknpSimulationThreadContext &tl,
                   const hknpCollisionCacheRange &range,
                   hknpCollisionCacheStream *inactiveChildCacheStream,
                   hknpCollisionCacheStream *activatedCacheStreamOut,
                   hknpCollisionCacheStream *activatedChildCacheStreamOut,
                   hkArray<hknpCollisionCacheRange> *rangesOut) {
  if (!range.m_numElements)
    return;
  hkBlockStreamBase::Reader reader;
  reader.setToRange(&range);
  hknpCollisionCacheWriter writer;
  writer.setToEndOfStream(tl.m_heapAllocator, activatedCacheStreamOut);
  hknpWorld *world = tl.m_world;
  hknpModifierSharedData shared;
  shared.m_spaceSplitter = world->m_spaceSplitter;
  shared.m_solverInfo = &world->m_solverInfo;
  shared.m_collisionTolerance = world->m_collisionTolerance;
  const hkQuadFloat32 *srcQuad =
      reinterpret_cast<const hkQuadFloat32 *>(reader.m_currentByteLocation);
  const hknpCollisionCache *cache =
      reinterpret_cast<const hknpCollisionCache *>(srcQuad);
  hknpCollisionCacheWriter childWriter;
  childWriter.setToEndOfStream(tl.m_heapAllocator,
                               activatedChildCacheStreamOut);
  for (; cache; cache = static_cast<const hknpCollisionCache *>(
                    reader.advance(cache->getSizeInBytes()))) {
    if (cache->m_bodyA == 0x7fffffff || cache->m_bodyB == 0x7fffffff)
      continue;
    const hknpBody &a = world->m_bodies[cache->m_bodyA];
    const hknpBody &b = world->m_bodies[cache->m_bodyB];
    bool deleteCache = false;
    enum DestructionReason {
      NONE,
      BODY_REMOVED = 2,
      COLLISION_DISABLED = 6,
      BOTH_STATIC = 8
    };
    DestructionReason reason = NONE;
    if (!a.isAddedToWorld() || !b.isAddedToWorld()) {
      reason = BODY_REMOVED;
      deleteCache = true;
    }
    if ((a.m_flags | b.m_flags) & 0x400) {
      reason = COLLISION_DISABLED;
      deleteCache = true;
    }
    if ((a.m_flags & 1) && (b.m_flags & 1)) {
      reason = BOTH_STATIC;
      deleteCache = true;
    }
    const hknpMotion *motions = world->m_motions;
    hknpCdBodyBase cdBodyA, cdBodyB;
    cdBodyA.m_body = &a;
    cdBodyA.m_rootShape = a.m_shape;
    cdBodyA.m_motion = a.m_motionId != 0x7fffffff ? &motions[a.m_motionId] : 0;
    cdBodyA.m_material = &tl.m_materials[a.m_materialId];
    cdBodyA.m_shapeKey = ~0u;
    cdBodyB.m_body = &b;
    cdBodyB.m_rootShape = b.m_shape;
    cdBodyB.m_motion = b.m_motionId != 0x7fffffff ? &motions[b.m_motionId] : 0;
    cdBodyB.m_material = &tl.m_materials[b.m_materialId];
    cdBodyB.m_shapeKey = ~0u;
    if (cache->m_type == 1)
      cdBodyB.m_shapeKey = cache->m_bodyA;
    else if (cache->m_type == 2)
      cdBodyA.m_shapeKey = cache->m_bodyA;
    if (deleteCache) {
      hknpCollisionCache *mutableCache =
          const_cast<hknpCollisionCache *>(cache);
      if (cache->m_type == 1)
        mutableCache->m_qualityFlags.orWith(hknpCollisionCache::DEACTIVATED);
      tl.m_modifierManager->m_collisionDetectors[cache->m_type]->destruct(
          tl, shared, cache, *inactiveChildCacheStream,
          inactiveChildCacheStream, cdBodyA, cdBodyB, reason);
      mutableCache->m_qualityFlags.clear(hknpCollisionCache::DEACTIVATED);
    } else {
      const hknpModifierManager &manager = *tl.m_modifierManager;
      manager.fireCacheReactivated(tl, shared, cdBodyA, cdBodyB, cache);
      hknpCollisionCacheRange *outRange = 0;
      if (rangesOut) {
        outRange = &rangesOut->expandOne();
        outRange->setStartPoint(&writer);
      }
      hknpCollisionCache *dest = static_cast<hknpCollisionCache *>(
          writer.reserve(cache->getSizeInBytes()));
      srcQuad = reinterpret_cast<const hkQuadFloat32 *>(cache);
      hkQuadFloat32 *dstQuad = reinterpret_cast<hkQuadFloat32 *>(dest);
      int numQuads = cache->getSizeInBytes() >> 4;
      do {
        *dstQuad++ = *srcQuad++;
      } while (--numQuads > 0);
      hknpCollisionDetector *detector =
          tl.m_modifierManager->m_collisionDetectors[dest->m_type];
      if (dest->m_type == 1 && dest->m_sizeDiv16 > 2) {
        hknpManifoldCollisionCache *manifold =
            static_cast<hknpManifoldCollisionCache *>(dest);
        manifold->m_contactJacobianBlock = 0;
        manifold->m_contactJacobianOffset = 0;
      }
      if (detector->m_childCacheType)
        detector->moveAndConsumeChildCaches(tl, dest, *inactiveChildCacheStream,
                                            inactiveChildCacheStream,
                                            childWriter);
      writer.advance(dest->getSizeInBytes());
      if (rangesOut)
        outRange->setEndPoint(&writer);
    }
  }
  childWriter.finalize();
  writer.finalize();
}
}   // namespace f4m_1417587d0

// @f4 0x141758d20
namespace f4m_141758d20 {
struct Range { int start; int count; };
struct RangeTable { Range* data; int size; };
struct Chunk { int* ptr; long long unk08; };
struct Source { char unk00[0x30]; Chunk* chunks; };
struct Elem { int value; };
// src: PC_PDB_2019 0x141758d20
Elem* FUN_141758d20(Elem* pOut, int idx, bool bSearch, Source* pSource, RangeTable* pTable)
{
    if (!bSearch)
    {
        pOut->value = (*(int**)pSource->chunks)[idx];
        return pOut;
    }
    int hi = pTable->size;
    int lo = 0;
    hi--;
    int mid;
    for (;;)
    {
        if (lo > hi)
        {
            mid = -1;
            break;
        }
        mid = (lo + hi) / 2;
        Range& r = pTable->data[mid];
        if (r.start > idx)
            hi = mid - 1;
        else if (idx < r.start + r.count)
            break;
        else
            lo = mid + 1;
    }
    pOut->value = pSource->chunks[mid].ptr[idx - pTable->data[mid].start];
    return pOut;
}
}   // namespace f4m_141758d20

// @f4 0x141758f70
namespace f4m_141758f70 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t DAT_145b02960;

class ChunkAllocator
{
public:
    virtual void unknown000();
    virtual int* unknown008(int size);
};

struct ThreadLocalStorage
{
    uint8_t unknown000[0x58];
    ChunkAllocator* unknown058;
};

int* FUN_141758f70(int numberOfObjects, int cl)
{
    ThreadLocalStorage* storage = (ThreadLocalStorage*)TlsGetValue(DAT_145b02960);
    return storage->unknown058->unknown008(numberOfObjects * 4);
}
}   // namespace f4m_141758f70

// @f4 0x141758fa0
namespace f4m_141758fa0 {
extern uint32_t DAT_145b02960;

class Allocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(int* address, uint32_t size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    Allocator* allocator;
};

void FUN_141758fa0(int* address, int count, int alignment)
{
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Allocator* allocator = data->allocator;
    allocator->unknown010(address, count * 4);
}
}   // namespace f4m_141758fa0
