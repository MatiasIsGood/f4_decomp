// src/f4staging/f4blk_141000000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x141004670
namespace f4m_141004670 {
class Actor;
class HandleManager;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
};
template <class T, class Handle> class BSPointerHandle {
public:
  Handle hHandle;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
template <class T> class NiPointer;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
struct BSHandleRefObject {
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  volatile long m_uiRefCount;
  void DecRefCount() {
    if (!(_InterlockedDecrement(&m_uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  char formData8[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
};
extern float FUN_140d86660(const Actor *self) throw();
extern float FUN_140d86590(const Actor *self) throw();
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  void Set(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->m_uiRefCount);
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
};
struct BSHandleEntry {
  unsigned uiEntryData;
  BSHandleRefObject *pPointer;
};
extern BSHandleEntry DAT_1438cd030[];
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  if (aHandle.hHandle.uiHandle) {
    unsigned uiIndex = aHandle.hHandle.uiHandle & 0x1fffff;
    unsigned uiAge = aHandle.hHandle.uiHandle & 0x3e00000;
    BSHandleEntry &rEntry = DAT_1438cd030[uiIndex];
    spSmartPointerOut.Set(static_cast<T *>(rEntry.pPointer));
    if (!(rEntry.uiEntryData & 0x4000000) || (rEntry.uiEntryData & 0x3e00000) != uiAge ||
        (static_cast<unsigned>(spSmartPointerOut.m_pObject->m_uiRefCount) >> 11) != uiIndex)
      spSmartPointerOut.Set(0);
  } else
    spSmartPointerOut.Set(0);
  return spSmartPointerOut.m_pObject != 0;
}

struct ActorPtr {
  NiPointer<Actor> spActor;
  Actor *pActor;
  explicit ActorPtr(ActorHandle ahActor) {
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
    pActor = spActor;
  }
  operator Actor *() const { return pActor; }
};
extern float DAT_1437201b0;
static const float fReservationEpsilon = 0.0001f;


struct BSNavmeshTriangleHandle {
  const void *meshInfo;
  unsigned short triangle;
};
struct BSNavmeshEdgeHandle {
  BSNavmeshTriangleHandle triangle;
  int edge;
};
class CombatCoverEdge {
public:
  BSNavmeshEdgeHandle hEdge;
  NiPoint3 VertexArray[2];
  NiPoint3 Normal;
  NiPoint3 EdgeVector;
  float fLength;
  unsigned int uiCoverKey;
  unsigned short usCoverEdgeIndexArray[2];
};
class CombatCoverEdgeSegment {
public:
  int eType;
  short sIndex;
  short sFlags;
  float fStart[2];
  float fMinOffset;
  float fMaxOffset;
  bool IsFlagSet(int iBit) const {
    return ((static_cast<unsigned int>(sFlags) >> iBit) & 1) != 0;
  }
};
class CombatObject {
public:
  virtual ~CombatObject();
  unsigned int uiRefCount;
};
class CombatCoverLocation : public CombatObject {
public:
  CombatCoverEdge CoverEdge;
  CombatCoverEdgeSegment CoverEdgeSegment;
  NiPoint3 CoverLocation;
  NiPoint3 AttackLocation;
  NiPoint3 ThreatLocation;
  ActorHandle hActor;
  int eActorStance;
  int Flags;
  float fCoverOffset;
  float fAttackOffset;
};

class CombatCoverUtilities {
public:
  static float CalculateReservationWidth(float afActorWidth) throw();
};

struct CombatCoverSegment {
  CombatCoverLocation *pCoverLocation;
  float fStart;
  float fEnd;
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void Add(const T &item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned index = AddUninitialized(functor, capacity, sizeof(T));
    new (static_cast<T *>(data) + index) T(item);
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};

class CombatCoverReservation {
public:
  bool ReserveCover(CombatCoverLocation *apCoverLocation);

protected:
  void ReserveCoverSegment(CombatCoverLocation *apCoverLocation, unsigned int auiSegment, float afWidth) throw();

public:
  CombatCoverEdge CoverEdge;
  BSTArray<CombatCoverSegment> SegmentArray;
};

// src: PC_PDB_2019 0x141004670
bool CombatCoverReservation::ReserveCover(CombatCoverLocation *apCoverLocation) {
  bool bReserved = false;
  ActorPtr spactor(apCoverLocation->hActor);
  if (spactor) {
    float fWidth;
    if (apCoverLocation->CoverEdgeSegment.IsFlagSet(2)) {
      fWidth = apCoverLocation->CoverEdgeSegment.fStart[1] - apCoverLocation->CoverEdgeSegment.fStart[0];
    } else {
      float fLength = FUN_140d86660(spactor) * 2.0f;
      float fDiameter = FUN_140d86590(spactor);
      fWidth = fDiameter > fLength ? fDiameter : fLength;
    }
    fWidth = CombatCoverUtilities::CalculateReservationWidth(fWidth);
    if (SegmentArray.size == 0) {
      CombatCoverSegment segment;
      segment.pCoverLocation = 0;
      segment.fStart = -DAT_1437201b0;
      segment.fEnd = CoverEdge.fLength + DAT_1437201b0;
      SegmentArray.Add(segment);
    }
    for (unsigned int i = 0; i < SegmentArray.size; ++i) {
      CombatCoverSegment &rSegment = SegmentArray[i];
      if (!rSegment.pCoverLocation) {
        float fOffset = apCoverLocation->fCoverOffset;
        float fHalf = fWidth * 0.5f - fReservationEpsilon;
        if (fOffset - fHalf >= rSegment.fStart && !(fHalf + fOffset > rSegment.fEnd)) {
          ReserveCoverSegment(apCoverLocation, i, fWidth);
          bReserved = true;
          break;
        }
      }
    }
  }
  return bReserved;
}
}   // namespace f4m_141004670

// @f4 0x141004ef0
namespace f4m_141004ef0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator *) throw();
extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator *) throw();
extern void FUN_141b107a0(unsigned int &aiCRC, unsigned int auiData,
                          unsigned int aInitialValue) throw();

class BSReadWriteLock {
public:
  void LockForRead() throw();
  void UnlockRead() throw();
  unsigned threadId;
  volatile unsigned lockValue;
};
class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) {
    pLock->LockForRead();
  }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {
    FUN_141b10fd0(this);
    FUN_141b10d00(this);
  }
  ~BSTArray() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
  }
};
template <class T, unsigned N> class BSTSmallArray;

class BSNavmeshInfo;
struct BSNavmeshTriangleHandle {
  const BSNavmeshInfo *meshInfo;
  unsigned short triangle;
  BSNavmeshTriangleHandle(const BSNavmeshTriangleHandle &rhs)
      : meshInfo(rhs.meshInfo), triangle(rhs.triangle) {}
};
struct BSNavmeshEdgeHandle {
  BSNavmeshTriangleHandle triangle;
  int edge;
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};

class CombatCoverEdge {
public:
  BSNavmeshEdgeHandle hEdge;
  NiPoint3 VertexArray[2];
  NiPoint3 Normal;
  NiPoint3 EdgeVector;
  float fLength;
  unsigned int uiCoverKey;
  unsigned short usCoverEdgeIndexArray[2];
};
class CombatCoverEdgeSegment;
class CombatCoverSearch;

class CombatCoverReservation {
public:
  __forceinline CombatCoverReservation(const CombatCoverEdge &arCoverEdge)
      : CoverEdge(arCoverEdge) {}
  bool FindCoverReservations(const CombatCoverEdge &arCoverEdge,
                             const CombatCoverEdgeSegment &arCoverEdgeSegment,
                             const CombatCoverSearch *apCoverSearch,
                             BSTSmallArray<float, 32> &arOffsetArray) const;
  CombatCoverEdge CoverEdge;
  BSTArray<unsigned int> ReservationArray;
};

template <class K, class V> struct BSTHashMapEntry {
  K key;
  V value;
  BSTHashMapEntry *next;
};
template <class K, class V> class BSTHashMap {
public:
  typedef BSTHashMapEntry<K, V> Entry;
  unsigned __int64 pad00;
  unsigned pad08, capacity, freeCount, goodCount;
  Entry *sentinel;
  unsigned __int64 pad20;
  Entry *entries;
  __forceinline Entry *find(K key) const {
    unsigned hash;
    FUN_141b107a0(hash, key, 0);
    Entry *match = 0;
    if (entries) {
      Entry *iter = entries + ((capacity - 1) & hash);
      if (iter && iter->next) {
        do {
          if (iter->key == key) {
            match = iter;
            break;
          }
          iter = iter->next;
        } while (iter && iter != sentinel);
      }
    }
    return match;
  }
  __forceinline bool GetAt(K key, V &out) const {
    Entry *entry = find(key);
    bool found = entry != 0;
    if (found)
      out = entry->value;
    return found;
  }
};

class CombatCoverMap {
public:
  bool FindCoverReservations(const CombatCoverEdge &arCoverEdge,
                             const CombatCoverEdgeSegment &arCoverEdgeSegment,
                             const CombatCoverSearch *apCoverSearch,
                             BSTSmallArray<float, 32> &arOffsetArray) const;
  void *singletonVtbl;
  BSTHashMap<unsigned int, CombatCoverReservation *> CoverMap;
  mutable BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x141004ef0
bool CombatCoverMap::FindCoverReservations(
    const CombatCoverEdge &arCoverEdge,
    const CombatCoverEdgeSegment &arCoverEdgeSegment,
    const CombatCoverSearch *apCoverSearch,
    BSTSmallArray<float, 32> &arOffsetArray) const {
  BSAutoReadLock locker(&Lock);
  CombatCoverReservation *reservation;
  if (CoverMap.GetAt(arCoverEdge.uiCoverKey, reservation))
    return reservation->FindCoverReservations(arCoverEdge, arCoverEdgeSegment,
                                              apCoverSearch, arOffsetArray);
  return CombatCoverReservation(arCoverEdge)
      .FindCoverReservations(arCoverEdge, arCoverEdgeSegment, apCoverSearch,
                             arOffsetArray);
}
}   // namespace f4m_141004ef0
