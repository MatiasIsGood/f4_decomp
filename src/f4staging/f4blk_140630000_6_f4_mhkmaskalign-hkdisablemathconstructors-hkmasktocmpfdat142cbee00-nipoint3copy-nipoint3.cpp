// src/f4staging/f4blk_140630000_6_f4_mhkmaskalign-hkdisablemathconstructors-hkmasktocmpfdat142cbee00-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142cbee00
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"

// @f4 0x1406366a0
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_1406366a0 {
#define HK_MASKTOCMP_F DAT_142cbee00
#define HKMASKALIGN_SPECIAL_MEMBERS
#define g_vectorfConstants DAT_143828450
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned DAT_146a8c9c0; // thread memory context
extern __declspec(thread) bool DAT_146a8d539;     // thread is inside a physics step

struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope(unsigned current) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = current; }
  ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};

struct hknpBodyId {
  hkUint32 m_value;
  bool operator==(const hknpBodyId &o) const { return m_value == o.m_value; }
};

class hknpBody {
public:
  hkTransformf m_transform;
  unsigned m_flags;
  unsigned m_collisionFilterInfo;
  char shapeAndMotion[0x24];
  unsigned m_broadPhaseId;
  char properties[0x20];
};

class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
  void acquireWriteAccess();
  void releaseWriteAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &owner;
  Accessor(hknpThreadSafetyCheck &check) : owner(check) { owner.acquireReadAccess(); }
  ~Accessor() { owner.releaseReadAccess(); }
};
template <> struct hknpThreadSafetyCheck::Accessor<1> {
  hknpThreadSafetyCheck &owner;
  Accessor(hknpThreadSafetyCheck &check) : owner(check) { owner.acquireWriteAccess(); }
  ~Accessor() { owner.releaseWriteAccess(); }
};
struct hknpBodyManager {
  void *m_world;
  void *m_motionManager;
  hkArray<hknpBody> m_bodies;
  char managerState[0x48];
  const hknpBody &getBody(hknpBodyId id) const { return m_bodies[int(id.m_value)]; }
  hknpBody &accessBody(hknpBodyId id) { return m_bodies[int(id.m_value)]; }
  __forceinline hkBool32 isBodyValid(hknpBodyId id) const {
    return id.m_value != 0x7fffffff && id.m_value < (hkUint32)m_bodies.getCapacity() && m_bodies[int(id.m_value)].m_flags & 3;
  }
};

class bhkWorld;
class hknpWorld {
public:
  char header[0x10];
  hknpBodyManager m_bodyManager;
  char simulationState[0x690 - 0x78];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

  __forceinline const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    const hknpBody &body = m_bodyManager.getBody(id);
    return body;
  }
  __forceinline hknpBody &accessBody(hknpBodyId id) {
    hknpThreadSafetyCheck::Accessor<1> access(m_threadSafetyCheck);
    hknpBody &body = m_bodyManager.accessBody(id);
    return body;
  }
  __forceinline hkBool32 isBodyValid(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    return m_bodyManager.isBodyValid(id);
  }
  __forceinline hkBool32 isBodyAdded(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    return isBodyValid(id) && m_bodyManager.m_bodies[int(id.m_value)].m_broadPhaseId + 1 != 0;
  }
  const hkVector4f &getBodyLinearVelocity(hknpBodyId bodyId) const;
};
class hknpBSWorld : public hknpWorld {
public:
  char worldState[0x6d0 - 0x698];
  bhkWorld *m_userData;
  void setBodyVelocity(hknpBodyId bodyId, const hkVector4f &linearVelocity, const hkVector4f &angularVelocity);
};
class bhkWorld {
public:
  char worldState[0x60];
  hknpBSWorld *world;
};

extern void FUN_141d6d890(hknpBSWorld const *self);
extern void FUN_141d6d8f0(hknpBSWorld const *self);
extern void FUN_141d6d8b0(hknpBSWorld const *self);

struct WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock(bhkWorld *owner) : mode(Write) {
    if (!DAT_146a8d539) {
      world = owner ? owner->world : 0;
      if (world)
        FUN_141d6d890(world);
    } else {
      mode = None;
      world = 0;
    }
  }
  WorldLock(hknpBSWorld *apWorld) : world(apWorld), mode(Write) {
    if (!DAT_146a8d539) {
      if (world)
        FUN_141d6d890(world);
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        FUN_141d6d8f0(world);
      else
        FUN_141d6d8b0(world);
    }
  }
};

template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline explicit hkLocalArray(int capacity) : m_initialCapacity(capacity) {
    this->m_data = hkAllocateStack<T>(capacity);
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
  T *m_localMemory;
  int m_initialCapacity;
};

class bhkNPCollisionObject {
public:
  hknpBodyId GetBodyId() const;
  static bhkNPCollisionObject *Getbhk(const hknpBody &arBody);
  bool IsBodyConstrained() const;
  bool IsCompoundBody() const;
};
namespace bhkUtilFunctions {
void GatherAttachedAndConstrainedSystemBodies(const hknpBSWorld &arWorld, hknpBodyId aBodyId,
                                              hkArray<hknpBodyId, hkContainerHeapAllocator> &arAttachedAndConstrainedBodies);
}

class GridCellArray;
class TESObjectCELL {
public:
  bhkWorld *GetbhkWorld() const;
  bool IsInterior() const { return (cellFlags & 1) != 0; }
  char formState[0x40];
  unsigned char cellFlags;
};

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

// The set of body ids queued for warping. Layout of the game's scatter table; only what this function touches.
struct BodyIdSetEntry {
  hknpBodyId Key;
  BodyIdSetEntry *pNext;
};
extern void FUN_14063a6a0(const hknpBodyId &, const hknpBodyId &); // BSTScatterTableKernel<...>::NoOpFunctor
struct BodyIdSet {
  char hashPolicy[0xc];
  unsigned uiSize;
  unsigned uiFree;
  unsigned uiLastFree;
  const BodyIdSetEntry *pEOL;
  char allocatorState[8];
  BodyIdSetEntry *pEntries;

  unsigned Size() const { return uiSize - uiFree; }
  struct iterator {
    BodyIdSetEntry *pEntry;
    BodyIdSetEntry *pEnd;
    iterator() : pEntry(0), pEnd(0) {}
    iterator(BodyIdSetEntry *apEnd) : pEntry(apEnd), pEnd(apEnd) {}
    bool AtEmpty() const { return pEntry < pEnd && pEntry->pNext == 0; }
    iterator(BodyIdSet *owner) : pEntry(0), pEnd(0) {
      BodyIdSetEntry *entries = owner->pEntries;
      if (entries) {
        pEnd = entries + owner->uiSize;
        pEntry = entries;
        while (AtEmpty()) ++pEntry;
      }
    }
    iterator &operator++() {
      do
        ++pEntry;
      while (pEntry < pEnd && !pEntry->pNext);
      return *this;
    }
    bool operator!=(const iterator &o) const { return pEntry != o.pEntry; }
    hknpBodyId &operator*() const { return pEntry->Key; }
  };
  iterator begin() { return iterator(this); }
  iterator end() {
    if (pEntries)
      return iterator(pEntries + uiSize);
    return iterator();
  }
  template <class F> __forceinline void ForEach(F &aFunctor) {
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    iterator it = begin();
    iterator itEnd = end();
    for (; it != itEnd && eResult == BSContainer::Continue; ++it)
      eResult = aFunctor(*it);
  }
  template <class F> __forceinline void ClearWith(F aFunctor) {
    if (pEntries) {
      BodyIdSetEntry *pEntry = pEntries;
      for (unsigned i = uiSize; i;) {
        --i;
        if (pEntry->pNext) {
          aFunctor(pEntry->Key, pEntry->Key);
          pEntry->pNext = 0;
        }
        ++pEntry;
      }
    } else {
      uiSize = 0;
    }
    uiFree = uiSize;
    uiLastFree = uiSize;
  }
  __forceinline void Clear() { ClearWith(&FUN_14063a6a0); }
};

struct BodyIdPair {
  hknpBodyId Body;
  hknpBodyId Bound;
};
struct BodyIdPairArray : BSTArrayHeapAllocator, BSTArrayBase {
  BodyIdPair &operator[](unsigned i) { return static_cast<BodyIdPair *>(data)[i]; }
  void Clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};

extern bhkNPCollisionObject *DAT_1459db700[6]; // the six bound walls
extern BodyIdPairArray DAT_1459db768;          // bodies that touched a bound this frame
extern NiPoint3 DAT_1459db780;                 // loaded area max, game units
extern NiPoint3 DAT_1459db790;                 // loaded area min, game units
extern BodyIdSet DAT_143718750;                // bodies that left the broad phase
extern bool DAT_1458d08b0;
extern const float DAT_1437187b0; // Havok to game scale

static __forceinline void ToNiPoint3(hkVector4f point, NiPoint3 *destination, float scale) {
  const float coordX = point.getComponent(0).getReal();
  destination->x = coordX * scale;
  destination->y = point.getComponent(1).getReal() * scale;
  const float coordZ = point.getComponent(2).getReal();
  destination->z = coordZ * scale;
}

class LoadedAreaBound : public NiRefObject {
public:
  hkAabb LoadedBounds;
  TESObjectCELL *pCurrentCell;
  hknpBSWorld *pWorld;
  bool bRecomputeBounds;

  struct WarpBodyFunctor {
    hkLocalArray<hknpBodyId> *pWarpedBodies;
    LoadedAreaBound *pBound;
    BSContainer::ForEachResult operator()(hknpBodyId aBodyId) const;
  };

  void Update(TESObjectCELL *apCell, GridCellArray *apCellGrid);
  void Clear();

protected:
  bool GetBoundFromCell(TESObjectCELL *apCell, GridCellArray *apCellGrid, hkAabb &arBound);
  void Create(TESObjectCELL &arCell, const hkAabb &arboundAABB);
  void CheckForDynamicBodiesOutsideBound();
  hkVector4f ComputeSpeedReflector(const hknpBodyId &arBoundId) const;
  bool WarpPhysicsBody(const hknpBSWorld &arWorld, hknpBodyId aBodyId, hkLocalArray<hknpBodyId> &arWarpedBodiesA);
};

// src: PC_PDB_2019 0x1406366a0
void LoadedAreaBound::Update(TESObjectCELL *apCell, GridCellArray *apCellGrid) {
  MemoryContextScope memoryContext(0x67);
  bool bSameCell = true;
  if (apCell != pCurrentCell || bRecomputeBounds) {
    if (apCell) {
      hkAabb loadedAreaAABB;
      if (!GetBoundFromCell(apCell, apCellGrid, loadedAreaAABB)) {
        DAT_1459db780 = NiPoint3::ZERO;
        DAT_1459db790 = NiPoint3::ZERO;
        return;
      }
      ToNiPoint3(loadedAreaAABB.m_max, &DAT_1459db780, DAT_1437187b0);
      ToNiPoint3(loadedAreaAABB.m_min, &DAT_1459db790, DAT_1437187b0);
      pWorld = 0;
      Create(*apCell, loadedAreaAABB);
      pCurrentCell = apCell;
      if (!DAT_1458d08b0)
        CheckForDynamicBodiesOutsideBound();
      DAT_1459db768.Clear();
      bRecomputeBounds = false;
      bSameCell = false;
    }
  }
  if (apCell) {
    if (bSameCell && DAT_1459db768.size > 0) {
      bhkWorld *pCellWorld = apCell->GetbhkWorld();
      if (!pWorld)
        pWorld = pCellWorld ? pCellWorld->world : 0;
      hknpBodyId floorId = DAT_1459db700[0]->GetBodyId();
      hkLocalArray<hknpBodyId> processedBodies(50);
      WorldLock lock(pCellWorld);
      for (unsigned i = 0; i < DAT_1459db768.size; ++i) {
        hknpBodyId bodyId = DAT_1459db768[i].Body;
        if (processedBodies.indexOf(bodyId) == -1) {
          if (pWorld->getBody(bodyId).m_flags & 3) {
            hknpBody &body = pWorld->accessBody(bodyId);
            if (!(body.m_flags & 5) || (body.m_collisionFilterInfo & 0x7f) == 30) {
              if (pCurrentCell->IsInterior() || floorId == DAT_1459db768[i].Bound) {
                WarpPhysicsBody(*pWorld, bodyId, processedBodies);
              } else {
                hkVector4f reflector = ComputeSpeedReflector(DAT_1459db768[i].Bound);
                hkVector4f reflected = pWorld->getBodyLinearVelocity(bodyId);
                reflected.mul(reflector);
                pWorld->setBodyVelocity(bodyId, reflected, hkVector4f::getZero());
                bhkNPCollisionObject *pCollisionObject = bhkNPCollisionObject::Getbhk(body);
                if (pCollisionObject && (pCollisionObject->IsBodyConstrained() || pCollisionObject->IsCompoundBody())) {
                  hkLocalArray<hknpBodyId> constrainedBodyIdA(50);
                  bhkUtilFunctions::GatherAttachedAndConstrainedSystemBodies(*pWorld, bodyId, constrainedBodyIdA);
                  for (hknpBodyId *it = constrainedBodyIdA.begin(), *itEnd = constrainedBodyIdA.end(); it != itEnd; ++it) {
                    hknpBodyId constrainedId = *it;
                    if (pWorld->isBodyAdded(constrainedId)) {
                      pWorld->setBodyVelocity(constrainedId, reflected, hkVector4f::getZero());
                      processedBodies.pushBack(constrainedId);
                    }
                  }
                }
                processedBodies.pushBack(bodyId);
              }
            }
          } else {
            processedBodies.pushBack(bodyId);
          }
        }
      }
    }
  } else {
    Clear();
  }
  DAT_1459db768.Clear();
  if (pWorld && DAT_143718750.Size()) {
    WorldLock lock(pWorld);
    hkLocalArray<hknpBodyId> warpedBodies(50);
    WarpBodyFunctor functor = {&warpedBodies, this};
    DAT_143718750.ForEach(functor);
    DAT_143718750.Clear();
  }
}
}   // namespace f4m_1406366a0
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("g_vectorfConstants")
