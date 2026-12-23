// src/f4staging/f4blk_141db0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <new>

// @f4 0x141db5430
namespace f4m_141db5430 {
// Minimal stand-ins for the Havok/BS types this object is built from.
struct hkaNpRagdollRaycastInterface {
    virtual ~hkaNpRagdollRaycastInterface() {}
};

struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
    unsigned int uiPadding;
};

struct ConstrainedSystem;

// The array's allocator and base subobjects are destroyed by these out-of-line
// helpers; the declarations in BSTArray.h leave them as free-function calls.
extern void FUN_141b10fc0(BSTArrayBase* pBase);
extern void FUN_141b11250(BSTArrayHeapAllocator* pAllocator);

// ActiveSystems: the heap allocator subobject precedes the array base.
struct ActiveSystemsArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~ActiveSystemsArray() {
        if (data != 0) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

class bhkRagdollPenetrationUtil : public hkaNpRagdollRaycastInterface,
                                 public BSIntrusiveRefCounted {
public:
    virtual ~bhkRagdollPenetrationUtil();

    void Clear();

    ActiveSystemsArray ActiveSystems;
    const void* pWorld;
};

// src: PC_PDB_2019 0x141db5430
bhkRagdollPenetrationUtil::~bhkRagdollPenetrationUtil() {
    Clear();
}
}   // namespace f4m_141db5430

// @f4 0x141db5490
namespace f4m_141db5490 {
struct ScopedMemoryContext {
  uint32_t saved;
  explicit ScopedMemoryContext(uint32_t context) : saved(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~ScopedMemoryContext() { DAT_146a8c9c0 = saved; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
  T *begin() { return static_cast<T *>(data); }
  unsigned QSize() const { return size; }
};

struct BSTObjectArenaScrapAllocBase {
  void *pScrapHeap;
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};
template <class T, class Allocator, int PageSize>
class BSTObjectArena : private Allocator {
public:
  struct Page {
    char buffer[sizeof(T) * PageSize];
    Page *pNext;
  };

  struct const_iterator {
    const T *pPos;
    const Page *pPage;

    const_iterator(const T *apPos, const Page *apPage)
        : pPos(apPos), pPage(apPage) {}
    const_iterator(const const_iterator &aRhs)
        : pPos(aRhs.pPos), pPage(aRhs.pPage) {}

    const T &operator*() const { return *pPos; }
    bool operator!=(const const_iterator &aRhs) const {
      return pPos != aRhs.pPos;
    }
    const_iterator &operator++() {
      ++pPos;
      if (reinterpret_cast<const char *>(pPos) >=
          pPage->buffer + sizeof(pPage->buffer)) {
        pPage = pPage->pNext;
        if (pPage)
          pPos = reinterpret_cast<const T *>(pPage);
      }
      return *this;
    }
  };

  BSTObjectArena()
      : pHead(0), ppNext(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0),
        uiSize(0) {}
  ~BSTObjectArena();

  bool empty() const { return uiSize == 0; }

  unsigned FindIndex(const T &value) const {
    unsigned index = 0;
    for (const_iterator it = begin(), last = end(); it != last; ++index, ++it)
      if (*it == value)
        return index;
    return ~0u;
  }

  const_iterator end() const {
    const T *pPos = pEnd;
    if (pTail &&
        reinterpret_cast<const char *>(pEnd) >=
            pTail->buffer + sizeof(pTail->buffer) &&
        pTail->pNext)
      pPos = reinterpret_cast<const T *>(pTail->pNext);
    return const_iterator(pPos, 0);
  }
  const_iterator begin() const {
    return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead);
  }

  template <class ArrayAllocator>
  bool CopyTo(BSTArray<T, ArrayAllocator> &arDestArray) const;

private:
  Page *AllocatePage() {
    Page *pPage = pFree;
    if (pPage)
      pFree = pPage->pNext;
    else
      pPage = static_cast<Page *>(this->Allocate(sizeof(Page)));
    if (pPage) {
      pPage->pNext = 0;
      *ppNext = pPage;
      ppNext = &pPage->pNext;
      return pPage;
    } else {
      return 0;
    }
  }

public:
  void push_back(const T &arItem) {
    if (!pTail || reinterpret_cast<char *>(pEnd) ==
                      pTail->buffer + sizeof(pTail->buffer)) {
      Page *pPage = AllocatePage();
      if (pPage)
        pTail = pPage;
      else
        pTail = 0;
      if (!pBegin)
        pBegin = reinterpret_cast<T *>(pPage);
      pEnd = reinterpret_cast<T *>(pPage);
    }
    ++uiSize;
    T *pItem = pEnd++;
    if (pItem)
      new (pItem) T(arItem);
  }

private:
  Page *pHead;
  Page **ppNext;
  Page *pTail;
  Page *pFree;
  T *pEnd;
  T *pBegin;
  unsigned uiSize;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer &operator=(T *pObject) {
    T *pOld = m_pObject;
    if (pOld != pObject) {
      if (pObject)
        pObject->IncRefCount();
      m_pObject = pObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
};

class NiAVObject;
class hkaSkeleton;
class bhkRagdollSystem : public NiRefObject {
public:
  const hkaSkeleton *GetSkeleton() const;
};

class hkaNpRagdollRaycastInterface {
public:
  virtual ~hkaNpRagdollRaycastInterface();
  virtual hkBool castRay(const hkVector4f &arFromWS, const hkVector4f &arToWS,
                         hkVector4f &arHitPointWS, hkVector4f &arHitNormalWS);
};

class hkaNpRagdollPenetrationDetector : public hkReferencedObject {
public:
  struct Setup {
    const hkaSkeleton *m_ragdollSkeleton;
    hkaNpRagdollRaycastInterface *m_raycastInterface;
    Setup();
  };
  struct Output {
    hkArray<int> m_penetrations;
  };
  enum BonePenetrationStatus { HK_NOP, HK_YESP };
  hkaNpRagdollPenetrationDetector(const Setup &setup);
  void resetBoneStates();

  Setup m_setup;
  hkUint32 m_numBonesInAabb;
  hkArray<BonePenetrationStatus> m_boneStates;
  hkBool m_ragdollIsOut;
};

extern float DAT_143845850;
class BSPrecisionTimer {
public:
  __int64 iStartTime;
  __int64 iTargetTime;
  static __int64 GetTimer();
  void Start(float afMilliseconds) {
    iStartTime = GetTimer();
    iTargetTime = static_cast<__int64>(afMilliseconds * DAT_143845850);
  }
};

extern Setting DAT_143853b48;

class hknpBSWorld;
class bhkRagdollPenetrationUtil : public hkaNpRagdollRaycastInterface {
public:
  struct ConstrainedSystem {
    NiAVObject *pRoot3d;
    NiPointer<bhkRagdollSystem> spRagdollSystem;
    hkaNpRagdollPenetrationDetector *pDetectionUtil;
    hkaNpRagdollPenetrationDetector::Output PenetratedBones;
    bool bPenetrating;

    ConstrainedSystem() : pRoot3d(0), pDetectionUtil(0), bPenetrating(true) {}
    ~ConstrainedSystem();
    void ClearRagdollBodyCollideFlags();
    static void *operator new(size_t size) {
      return MemoryManager::Instance().Allocate(size, 0, false);
    }
    static void operator delete(void *memory) {
      MemoryManager::Instance().Deallocate(memory, false);
    }
  };

  bool Initialize(NiAVObject *apRoot, int aiGroup);

  unsigned int uiRefCount;
  BSTArray<ConstrainedSystem *> ActiveSystems;
  const hknpBSWorld *pWorld;
  BSPrecisionTimer DetectionTimer;
  int iGroup;
  unsigned int uiInitAttempts;
  bool bAttemptToInitializeNextUpdate;
};

typedef BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>
    RagdollSystemArena;
typedef BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32> RootArena;
typedef BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,
                       BSTObjectArenaScrapAlloc, 32>
    ConstrainedSystemArena;

struct RagdollSystemCollector {
  RagdollSystemArena &systemA;
  RootArena &rootA;
};
extern int FUN_141db7520(NiAVObject *apRoot,
                         const RagdollSystemCollector &arFunctor);

// src: PC_PDB_2019 0x141db5490
bool bhkRagdollPenetrationUtil::Initialize(NiAVObject *apRoot, int aiGroup) {
  ScopedMemoryContext context(0x38);
  iGroup = aiGroup;
  RagdollSystemArena systemA;
  RootArena rootA;
  RagdollSystemCollector collector = {systemA, rootA};
  FUN_141db7520(apRoot, collector);
  ConstrainedSystemArena newSystemA;
  const bool bNoSystems = systemA.empty();
  RootArena::const_iterator root = rootA.begin();
  for (RagdollSystemArena::const_iterator system = systemA.begin();
       system != systemA.end(); ++system, ++root) {
    ConstrainedSystem *pNewSystem = new ConstrainedSystem;
    pNewSystem->pRoot3d = *root;
    pNewSystem->spRagdollSystem = *system;
    newSystemA.push_back(pNewSystem);
    hkaNpRagdollPenetrationDetector::Setup setup;
    setup.m_ragdollSkeleton = (*system)->GetSkeleton();
    setup.m_raycastInterface = this;
    pNewSystem->pDetectionUtil = new hkaNpRagdollPenetrationDetector(setup);
    pNewSystem->pDetectionUtil->resetBoneStates();
    DetectionTimer.Start(DAT_143853b48.uValue.f * 1000.0f);
  }
  for (unsigned i = 0; i < ActiveSystems.QSize(); ++i) {
    ConstrainedSystem **pSystems = ActiveSystems.begin();
    if (newSystemA.FindIndex(pSystems[i]) == ~0u)
      delete pSystems[i];
  }
  newSystemA.CopyTo(ActiveSystems);
  const bool bInitialized = ActiveSystems.QSize() != 0;
  bAttemptToInitializeNextUpdate = !bInitialized && bNoSystems;
  if (bAttemptToInitializeNextUpdate) {
    if (++uiInitAttempts > 5) {
      bAttemptToInitializeNextUpdate = false;
      uiInitAttempts = 0;
    }
  } else {
    uiInitAttempts = 0;
  }
  for (unsigned i = 0; i < ActiveSystems.QSize(); ++i)
    ActiveSystems[i]->ClearRagdollBodyCollideFlags();
  return bInitialized;
}
}   // namespace f4m_141db5490

// @f4 0x141db5aa0
namespace f4m_141db5aa0 {
class hknpBSWorld;
struct hknpBodyId {
  unsigned value;
};
class hknpPhysicsSystem {
public:
  char systemState[0x18];
  hknpBSWorld *m_world;
  hkArray<hknpBodyId> m_bodyIds;
};
class bhkWorld {
public:
  char worldState[0x60];
  const hknpBSWorld *world;
};
class bhkPhysicsSystem {
public:
  char referencedState[0x18];
  hknpPhysicsSystem *spSystemInstance;
  hknpBSWorld *GetInstanceWorld() const { return spSystemInstance->m_world; }
  const bhkWorld *getBhkWorld() const;
  const hknpBSWorld *getWorld() const;
};
class hkaSkeleton {
public:
  char skeletonData[0x28];
  hkArray<void *> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
  char referenceFloats[0x10];
  hkArray<void *> m_floatSlots;
  static int Aligned(int count) { return (count + 3) & ~3; }
  int GetPoseSize() const {
    return Aligned(m_bones.getSize()) * 100 +
           Aligned(m_floatSlots.getSize()) * 4;
  }
};
class hkaPose {
public:
  const hkaSkeleton *m_skeleton;
  hkArray<hkQsTransformf> m_localPose, m_modelPose;
  hkArray<unsigned> m_boneFlags;
  hkBool m_modelInSync, m_localInSync;
  hkArray<float> m_floatSlotValues;
  hkaPose(const hkaSkeleton *skel, void *buffer)
      : m_skeleton(skel),
        m_localPose((hkQsTransformf *)buffer, skel->m_bones.getSize(),
                    skel->m_bones.getSize()),
        m_modelPose(m_localPose.begin() + skel->m_bones.getSize(),
                    skel->m_bones.getSize(), skel->m_bones.getSize()),
        m_boneFlags((unsigned *)(m_modelPose.begin() + skel->m_bones.getSize()),
                    skel->m_bones.getSize(), skel->m_bones.getSize()),
        m_modelInSync(false), m_localInSync(false),
        m_floatSlotValues(
            (float *)(m_boneFlags.begin() + skel->m_bones.getSize()),
            skel->m_floatSlots.getSize(),
            hkaSkeleton::Aligned(skel->m_floatSlots.getSize())) {
    setPoseLocalSpace(skel->m_referencePose);
  }
  void setPoseLocalSpace(const hkArrayBase<hkQsTransformf> &);
  ~hkaPose();
};
class bhkRagdollSystem : public bhkPhysicsSystem {
public:
  const hkaSkeleton *GetSkeleton() const;
  bool GetPoseWorldSpace(hkaPose &) const;
};
class bhkNPCollisionObject;
extern bhkNPCollisionObject *FUN_141d7f280(const hknpBSWorld *,
                                           const hknpBodyId &);
extern bool FUN_141d80cd0(const bhkNPCollisionObject *);
extern void FUN_141d6d8d0(const hknpBSWorld *);
extern void FUN_141d6d8f0(const hknpBSWorld *);
extern void FUN_141d6d890(const hknpBSWorld *);
extern void FUN_141d6d8b0(const hknpBSWorld *);
extern __declspec(thread) unsigned char DAT_146a8d539;
struct WorldLock {
  enum Mode { Read, Write, Disabled };
  const hknpBSWorld *world;
  Mode mode;
  WorldLock(const bhkWorld *owner, Mode requested) : mode(requested) {
    if (!DAT_146a8d539) {
      world = owner ? owner->world : 0;
      if (world) {
        if (requested == Read)
          FUN_141d6d8d0(world);
        else
          FUN_141d6d890(world);
      }
    } else {
      mode = Disabled;
      world = 0;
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
class hkaNpRagdollPenetrationDetector {
public:
  struct Output {
    hkArray<int> hits;
  };
  char settings[0x28];
  enum BonePenetrationStatus { Clear, Penetrating };
  hkArray<BonePenetrationStatus> m_boneStates;
  const hkArray<BonePenetrationStatus> &getBoneStates() const {
    return m_boneStates;
  }
  void resetBoneStates();
  hkBool detectPenetration(const hkaPose &, Output &);
};
class BSPrecisionTimer {
public:
  __int64 iStartTime, iTargetTime;
  static __int64 GetTimer();
  __int64 Remaining() const {
    const __int64 now = GetTimer();
    return (iTargetTime - now) + iStartTime;
  }
};
extern float DAT_143845854;
template <class T> class NiPointer {
  T *ptr;

public:
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
};
class bhkRagdollPenetrationUtil {
public:
  struct ConstrainedSystem {
    void *pRoot3d;
    NiPointer<bhkRagdollSystem> spRagdollSystem;
    hkaNpRagdollPenetrationDetector *pDetectionUtil;
    hkaNpRagdollPenetrationDetector::Output PenetratedBones;
    bool bPenetrating;
    void ClearRagdollBodyCollideFlags();
  };
  void *raycastInterface;
  unsigned references;
  struct Systems : BSTArrayHeapAllocator, BSTArrayBase {
    ConstrainedSystem *&operator[](unsigned index) const {
      return static_cast<ConstrainedSystem **>(data)[index];
    }
  } ActiveSystems;
  const hknpBSWorld *pWorld;
  BSPrecisionTimer DetectionTimer;
  int iGroup;
  unsigned uiInitAttempts;
  bool bAttemptToInitializeNextUpdate;
  void Clear();
  void Update();
};
struct PoseVisitor {
  const hkaSkeleton *&skeleton;
  hkaPose &pose;
};
struct PenetrationVisitor {
  const hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus> &states;
  bhkRagdollPenetrationUtil *owner;
  unsigned &index;
  const hknpBSWorld *&world;
};
extern void FUN_141db7400(bhkRagdollSystem *, bool,
                          const PoseVisitor &);
extern void FUN_141db72e0(bhkRagdollSystem *, bool,
                          const PenetrationVisitor &);

static __forceinline void UpdateBoneCollisions(bhkRagdollSystem *system, const hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus> &states, bhkRagdollPenetrationUtil *owner, unsigned &ui, const hknpBSWorld *&pnpWorld) {
  PenetrationVisitor update = {states, owner, ui, pnpWorld};
  FUN_141db72e0(system, false, update);
}

// src: PC_PDB_2019 0x141db5aa0
void bhkRagdollPenetrationUtil::Update() {
  if (!ActiveSystems.size)
    return;
  if (DetectionTimer.Remaining() * DAT_143845854 > 0.0f) {
    for (unsigned ui = 0; ui < ActiveSystems.size; ++ui) {
      bool isStatic = false;
      bhkRagdollSystem *system = ActiveSystems[ui]->spRagdollSystem;
      hknpPhysicsSystem *instance = system->spSystemInstance;
      if (instance) {
        int keepGoing = 1;
        for (int i = 0; i < instance->m_bodyIds.getSize() && keepGoing == 1;
             ++i) {
          bhkNPCollisionObject *obj =
              FUN_141d7f280(system->GetInstanceWorld(), instance->m_bodyIds[i]);
          if (obj) {
            isStatic = FUN_141d80cd0(obj);
            keepGoing = !isStatic;
          }
        }
      }
      if (ActiveSystems[ui]->spRagdollSystem->getBhkWorld() && !isStatic &&
          ActiveSystems[ui]->bPenetrating) {
        ActiveSystems[ui]->pDetectionUtil->resetBoneStates();
        const hkaSkeleton *pragdollSkeleton =
            ActiveSystems[ui]->spRagdollSystem->GetSkeleton();
        MemoryManager::AutoScrapBuffer scrapBuff(
            pragdollSkeleton->GetPoseSize(), 16);
        hkaPose ragdollPoseWS(pragdollSkeleton, scrapBuff.pPtr);
        ActiveSystems[ui]->spRagdollSystem->GetPoseWorldSpace(ragdollPoseWS);
        PoseVisitor buildPose = {pragdollSkeleton, ragdollPoseWS};
        FUN_141db7400(ActiveSystems[ui]->spRagdollSystem, false, buildPose);
        const bool wasPenetrating = ActiveSystems[ui]->bPenetrating;
        {
          WorldLock lock(ActiveSystems[ui]->spRagdollSystem->getBhkWorld(),
                         WorldLock::Read);
          pWorld = ActiveSystems[ui]->spRagdollSystem->getWorld();
          ActiveSystems[ui]->bPenetrating =
              ActiveSystems[ui]->pDetectionUtil->detectPenetration(
                  ragdollPoseWS, ActiveSystems[ui]->PenetratedBones);
          pWorld = 0;
        }
        const hknpBSWorld *pnpWorld =
            ActiveSystems[ui]->spRagdollSystem->getWorld();
        if (ActiveSystems[ui]->bPenetrating) {
          const hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus>
              &states = ActiveSystems[ui]->pDetectionUtil->getBoneStates();
          WorldLock lock(ActiveSystems[ui]->spRagdollSystem->getBhkWorld(),
                         WorldLock::Write);
          UpdateBoneCollisions(ActiveSystems[ui]->spRagdollSystem, states, this, ui, pnpWorld);
        } else if (wasPenetrating) {
          ActiveSystems[ui]->pDetectionUtil->resetBoneStates();
          ActiveSystems[ui]->ClearRagdollBodyCollideFlags();
        }
      } else if (ActiveSystems[ui]->spRagdollSystem->getWorld())
        ActiveSystems[ui]->pDetectionUtil->resetBoneStates();
    }
  } else {
    for (unsigned ui = 0; ui < ActiveSystems.size; ++ui) {
      ActiveSystems[ui]->pDetectionUtil->resetBoneStates();
      ActiveSystems[ui]->ClearRagdollBodyCollideFlags();
    }
    Clear();
    iGroup = 0;
    uiInitAttempts = 0;
    bAttemptToInitializeNextUpdate = false;
  }
}
}   // namespace f4m_141db5aa0
