// src/f4staging/f4blk_1407d0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1407dd080
namespace f4m_1407dd080 {
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
public:
  static MemoryManager &GetSingleton() {
    if (DAT_1438cce00 != 2)
      UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager *>(DAT_1438cc980);
  }
  void Deallocate(void *mem, bool alignmentRequired) throw();

protected:
  static void UpdateInitState(char *storage, unsigned *state) throw();
};

class BSFixedString {
public:
  ~BSFixedString() throw();
  static void operator delete(void *mem) {
    MemoryManager::GetSingleton().Deallocate(mem, false);
  }
  const char *data;
};

class NiRefObject {
public:
  virtual ~NiRefObject() throw();
  virtual void DeleteThis() throw();
  void DecRefCount() throw() {
    unsigned count = _InterlockedDecrement(&m_uiRefCount);
    if (count == 0)
      DeleteThis();
  }
  long m_uiRefCount;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *rhs) throw() {
    if (m_pObject != rhs) {
      if (rhs)
        _InterlockedIncrement(&rhs->m_uiRefCount);
      T *old = m_pObject;
      m_pObject = rhs;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};

class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray {
public:
  ~BSTArray() throw();
  void *data;
  unsigned capacity;
  char pad[4];
  unsigned size;
  char pad2[4];
};

class NiAVObject : public NiRefObject {};
class NiNode : public NiAVObject {};
class TESWaterObject;
class TESWaterReflections;
class TESWaterNormals;
class TESWaterDisplacement;
class TESWaterForm;
class TESWorldSpace;
class TESObjectCELL;
class Actor;
class WadingWaterData;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle &operator=(unsigned bits) throw() {
    this->value = bits;
    return *this;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

void NiFree(void *p) throw();

class BSPointerAllocator {
public:
  void Deallocate(void *p) throw();
  unsigned m_uiCount;
};
template <class T> class NiTPointerAllocator {};

template <class T> struct NiTListItem {
  NiTListItem *m_pkNext;
  NiTListItem *m_pkPrev;
  T m_element;
};

template <class Allocator, class T> class NiTPointerListBase {
public:
  NiTListItem<T> *m_pkHead;
  NiTListItem<T> *m_pkTail;
  BSPointerAllocator m_kAllocator;
  ~NiTPointerListBase() throw() { RemoveAll(); }
  void DeleteItem(NiTListItem<T> *pkItem) throw() {
    pkItem->m_element = 0;
    m_kAllocator.Deallocate(pkItem);
  }
  void RemoveAll() throw() {
    NiTListItem<T> *pkCurr = m_pkHead;
    while (pkCurr) {
      NiTListItem<T> *pkDel = pkCurr;
      pkCurr = pkCurr->m_pkNext;
      DeleteItem(pkDel);
    }
    m_kAllocator.m_uiCount = 0;
    m_pkHead = 0;
    m_pkTail = 0;
  }
};
template <class T>
class NiTPointerListSingleThread
    : public NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, T> {};

template <class Allocator, class Key, class Val> class NiTMapBase {
public:
  virtual ~NiTMapBase() throw() {
    RemoveAll();
    NiFree(m_ppkHashTable);
  }
  void RemoveAll() throw();
  unsigned m_uiHashSize;
  void **m_ppkHashTable;
  unsigned m_uiCount;
};
template <class Key, class Val>
class NiTPointerMap
    : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, Key, Val> {
public:
  virtual ~NiTPointerMap() throw() { this->RemoveAll(); }
};

class BGSWaterAudio {
public:
  ~BGSWaterAudio() throw();
};
extern BGSWaterAudio *DAT_145a57a20;
static inline void DestroyWaterAudio() {
  if (DAT_145a57a20) {
    DAT_145a57a20->~BGSWaterAudio();
    DAT_145a57a20 = 0;
  }
}

class TESWaterSystem;
extern TESWaterSystem *DAT_1458d0ab0;
struct BSTSingletonSDMOpStaticBuffer;
template <class T, class Policy> class BSTSingletonSDM {
public:
  ~BSTSingletonSDM() throw() { DAT_1458d0ab0 = 0; }
  char padding;
};

class TESWaterSystem
    : public BSTSingletonSDM<TESWaterSystem, BSTSingletonSDMOpStaticBuffer> {
public:
  ~TESWaterSystem();
  bool DisableWaterSystem(bool abFreeMemory, bool abFinal) throw();

  BSFixedString *pTag;
  int iAccumulationCount;
  int iGlobalGetWaterGeometryCount;
  BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator> WaterObjects;
  BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>
      WaterReflections;
  BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator> WaterNormals;
  BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>
      WaterDisplacements;
  float fBlendTimer;
  float fLastDisplaceOffset[2];
  NiPointer<NiNode> spWaterRoot;
  TESWaterForm *pCurrentWaterType;
  unsigned uiNumExteriorReflectionsAllowed;
  unsigned uiNumInteriorReflectionsAllowed;
  TESWorldSpace *pCustomWorldSpace;
  bool bWaterEnabled;
  int iLODWaterObjects;
  bool bUnderWater;
  bool bPartiallyUnderWater;
  bool bWaterVisible;
  unsigned iLastFrameCounter;
  float fCameraWaterHeight;
  bool bForceWaterUpdate;
  bool bDisplayWaterSoundPlacement;
  bool bForceWaterSettings;
  bool bWaterRipplesEnabled;
  bool bClearDisplacementSimulation;
  int iMaxActorDisplacement;
  int iActiveWaterGroups;
  float fTimeSinceLastRipplePlaced;
  NiTPointerMap<ActorHandle, WadingWaterData *> WadingWaterMap;
  NiTPointerListSingleThread<ActorHandle> ActorsInWaterList;
  bool bSkipNextUpdate;
  TESObjectCELL *pLastWaterCell;
  BSSpinLock WaterLock;
  NiPointer<NiAVObject> spDefaultDisplacementWaterObject;
};

// src: PC_PDB_2019 0x1407dd080
TESWaterSystem::~TESWaterSystem() {
  DisableWaterSystem(true, true);
  spDefaultDisplacementWaterObject = 0;
  delete pTag;
  pTag = 0;
  DestroyWaterAudio();
}
}   // namespace f4m_1407dd080
