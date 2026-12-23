// src/f4staging/f4blk_140f00000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSTArray.h"

// @f4 0x140f0b0d0
namespace f4m_140f0b0d0 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & kRefCountMask) == 0)
            DeleteThis();
    }

private:
    enum { kRefCountMask = 0x3FF };
    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    ~NiPointer() {
        if (object)
            object->DecRefCount();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <unsigned IndexBits = 21, unsigned AgeBits = 5>
class BSUntypedPointerHandle {
    uint32_t bits;
};

template <class T, class Handle = BSUntypedPointerHandle<>>
class BSPointerHandle {
    Handle handle;
};

class HandleManager;

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& object);
};

class TESForm {
public:
    virtual ~TESForm();
private:
    uint8_t formFields[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

class Crime {
public:
    uint8_t crimeState[8];
    BSPointerHandle<TESObjectREFR> item;
    BSPointerHandle<Actor> criminal;
};

namespace PackageNS {
enum CRIME_TYPE : int { kLastCrimeType = 7, kCrimeTypeCount };
}

class ProcessLists {
public:
    Crime* GetCrimeinGlobalCrimeList(Actor* criminal, TESObjectREFR* item, PackageNS::CRIME_TYPE type);

private:
    uint8_t processListsState[0xC0];
    BSSimpleList<Crime*>* crimes[PackageNS::kCrimeTypeCount];
};

// src: PC_PDB_2019 0x140f0b0d0
Crime* ProcessLists::GetCrimeinGlobalCrimeList(Actor* criminal, TESObjectREFR* item, PackageNS::CRIME_TYPE type) {
    if (static_cast<unsigned>(type) <= PackageNS::kLastCrimeType) {
        Crime* result = nullptr;
        BSSimpleList<Crime*>* node = crimes[type];
        while (node && node->m_item && !result) {
            Crime* crime = node->m_item;
            node = node->m_pkNext;
            if (crime) {
                const BSPointerHandle<Actor> criminalHandle = crime->criminal;
                NiPointer<Actor> crimeCriminal;
                BSPointerHandleManagerInterface<Actor>::GetSmartPointer(criminalHandle, crimeCriminal);
                const BSPointerHandle<TESObjectREFR> itemHandle = crime->item;
                NiPointer<TESObjectREFR> crimeItem;
                BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer(itemHandle, crimeItem);
                if (crimeCriminal.get() == criminal && crimeItem.get() == item)
                    result = crime;
            }
        }
        return result;
    }
    return nullptr;
}
}   // namespace f4m_140f0b0d0

// @f4 0x140f0b2a0
namespace f4m_140f0b2a0 {
class Actor;
class Crime;
class MemoryManager;
class TESFaction;

extern bool FUN_140f507b0(Crime *self);
extern bool FUN_140f50a50(Crime *self);
extern void FUN_140d87870(Actor *self, bool abFlag);
extern void FUN_1405a55c0(TESFaction *self, bool abVal, bool abClearCrime);
extern void FUN_140f505c0(Crime *self);
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem,
                          bool abAlignmentRequired);
extern bool FUN_1405a5510(TESFaction *self);
extern int FUN_1400431d0(char *apDest, unsigned __int64 auiSize,
                         char const *apFormat, ...);
extern void FUN_140ae1e90(char const *apcMessageA, char const *apcSoundA,
                          bool abThrottle, bool abWarning);
extern void FUN_1400aa840(BSSimpleList<Crime *> *);
extern void FUN_140f501a0(Crime *);
extern unsigned DAT_1438cce00, DAT_145aa4390;
extern char DAT_1438cc980[];
extern const char *DAT_143732200, *DAT_143732218;

struct ActorVTable {
  void *beforeModifyCrimeGold[216];
  void (*ModifyCrimeGold)(Actor *, TESFaction *, bool, int);
};

class Actor : public TESObjectREFR {};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(nullptr) {}
  NiPointer(const NiPointer &aRhs) : m_pObject(aRhs.m_pObject) {
    if (m_pObject) {
      m_pObject->IncRefCount();
    }
  }
  ~NiPointer() {
    if (m_pObject) {
      m_pObject->DecRefCount();
    }
  }

  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject) {
        apObject->IncRefCount();
      }
      m_pObject = apObject;
      if (pOld) {
        pOld->DecRefCount();
      }
    }
    return *this;
  }

  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }

  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}

  unsigned int iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

template <class T> struct BSPointerHandleSmartPointer : NiPointer<T> {
  BSPointerHandleSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> handle) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                       *this);
  }
};
struct FullName {
  struct Table {
    void *baseMethods[8];
    const char *(*GetFullName)(FullName *);
  } *vtable;
};
class TESFaction {
public:
  char form[32];
  FullName fullName;
};
class Crime {
public:
  unsigned iRefCount, ecrime;
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hCrimetarget;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hCriminal;
  char reportedAndStolenItem[24];
  struct {
    void *data;
    unsigned capacity, reserved, size;
  } pActorsknowofCrime;
  char ownershipAndTiming[24];
  unsigned iCrimeGoldAdded;
  TESFaction *pCrimeFaction;
  char removalAndValue[12];
  bool bProcessed;
};

inline void FreeCrimeMemory(void *p) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), p, false);
}
typedef BSSimpleList<Crime *> CrimeList;
class ProcessLists {
  char eventSinkAndSemaphore[24];
  float fCrimeUpdateTimer;
  char processStateAndArrays[164];
  CrimeList *GlobalCrimeListArray[7];

public:
  void UpdateTheCrimeList();
};

// src: PC_PDB_2019 0x140f0b2a0
void ProcessLists::UpdateTheCrimeList() {
  unsigned goldRemoved = 0;
  TESFaction *lastFaction = 0;
  for (auto head : GlobalCrimeListArray) {
    CrimeList *node = head;
    while (node && (node->m_pkNext || node->m_item)) {
      Crime *crime = node->m_item;
      if (crime->bProcessed) {
        if (FUN_140f507b0(crime)) {
          BSPointerHandleSmartPointer<Actor> spcriminal(crime->hCriminal);
          BSPointerHandleSmartPointer<TESObjectREFR> sptarget(
              crime->hCrimetarget);

          TESFaction *faction = crime->pCrimeFaction;
          if (faction) {
            if (spcriminal.m_pObject)
              (*reinterpret_cast<ActorVTable **>(spcriminal.m_pObject))
                  ->ModifyCrimeGold(spcriminal.m_pObject, faction,
                                    FUN_140f50a50(crime),
                                    -static_cast<int>(crime->iCrimeGoldAdded));
            if (sptarget.m_pObject) {
              Actor *actor = sptarget.m_pObject->cFormType == 65
                                 ? static_cast<Actor *>(sptarget.m_pObject)
                                 : 0;
              if (actor)
                FUN_140d87870(actor, false);
            }
            lastFaction = crime->pCrimeFaction;
            if (crime->pActorsknowofCrime.size > 0 || crime->ecrime == 3)
              goldRemoved += crime->iCrimeGoldAdded;
            FUN_1405a55c0(lastFaction, false, false);
          }
          FUN_140f505c0(crime);
          if (head->m_pkNext || head->m_item) {
            CrimeList *node = head;
            for (CrimeList *previous = head; node; node = node->m_pkNext) {
              if (node->m_item == crime) {
                if (node == head) {
                  CrimeList *next = head->m_pkNext;
                  if (next) {
                    head->m_pkNext = next->m_pkNext;
                    head->m_item = next->m_item;
                    next->m_pkNext = 0;
                    FUN_1400aa840(next);
                    FreeCrimeMemory(next);
                  } else
                    head->m_item = 0;
                } else {
                  previous->m_pkNext = node->m_pkNext;
                  node->m_pkNext = 0;
                  FUN_1400aa840(node);
                  FreeCrimeMemory(node);
                }
                break;
              }
              previous = node;
            }
          }
          FUN_140f501a0(crime);
          FreeCrimeMemory(crime);
          node = head;
          continue;
        }
        if (crime->pCrimeFaction && !FUN_1405a5510(crime->pCrimeFaction) &&
            crime->pActorsknowofCrime.size > 0 &&
            crime->hCriminal.iBits == DAT_145aa4390)
          FUN_1405a55c0(crime->pCrimeFaction, true, true);
        node = node->m_pkNext;
      } else {
        node = node->m_pkNext;
      }
    }
  }
  if (goldRemoved) {
    char strTemp[260];
    FUN_1400431d0(strTemp, sizeof(strTemp), "%s %u %s %s", DAT_143732200,
                  goldRemoved, DAT_143732218,
                  lastFaction ? lastFaction->fullName.vtable->GetFullName(
                                    &lastFaction->fullName)
                              : "None");
    FUN_140ae1e90(strTemp, 0, true, true);
  }
  fCrimeUpdateTimer = 1.0f;
}
}   // namespace f4m_140f0b2a0

// @f4 0x140f0b820
namespace f4m_140f0b820 {
class Actor;
class AIProcess;
class ActorPackage;
class CombatController;
class ExtraDataList;
class PackageLocation;
class PackageTarget;
class TESPackage;
class TESObjectREFR;
class HandleManager;

inline bool IsBitSet(unsigned int auiFlags, unsigned int auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
    uint32_t uiRefCount;
};

// src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arOther) { return *this = arOther.m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};

// src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// src: PC_PDB_2019 (BSPointerHandleManager)
template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];
extern ObjectRefHandle DAT_1438cce04;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

// src: PC_PDB_2019 (BSPointerHandleSmartPointer)
template <class T>
class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle, *this);
    }
};

// src: PC_PDB_2019 (BSTArray iterators)
class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
struct BSTArrayIterator : BSTArrayIteratorBase {
    T* pCurrent;
    explicit BSTArrayIterator(T* p) : pCurrent(p) {}
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin()
    {
        return Iterator(!size ? 0 : static_cast<T*>(data));
    }
    Iterator end() { return Iterator(!size ? 0 : static_cast<T*>(data) + size); }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

class ExtraDataList {
public:
    void RemoveFollower(ActorHandle ahActor);
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

class CombatController {
public:
    void RemoveTarget(Actor* apActor);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor : public TESObjectREFR {
public:
    bool IsFleeing();
    void RemoveFleeTarget(TESObjectREFR* apRef);
    ActorHandle GetActorHandle();

    char data30[0x100 - 0x30];
    BSTSmartPointer<ExtraDataList> spExtraList;
    char data108[0x328 - 0x108];
    CombatController* pCombatController;
};

class PlayerCharacter : public Actor {
};
extern PlayerCharacter* DAT_145aa4388;

class ProcessLists {
public:
    void RemoveActorInCombatFollowerFleeTargetLists(Actor* apActor);

    char data00[0xa0];
    BSTArray<ActorHandle>* AllProcessArrays[4];
};

// src: PC_PDB_2019 0x140f0b820
void ProcessLists::RemoveActorInCombatFollowerFleeTargetLists(Actor* apActor)
{
    for (BSTArray<ActorHandle>* pArray : AllProcessArrays) {
        if (pArray) {
            for (ActorHandle hactor : *pArray) {
                NiPointer<Actor> spactor;
                ActorManager::GetSmartPointer(hactor, spactor);
                if (spactor) {
                    if (spactor->IsFleeing())
                        spactor->RemoveFleeTarget(apActor);
                    if (spactor->pCombatController)
                        spactor->pCombatController->RemoveTarget(apActor);
                    if (apActor)
                        spactor->spExtraList->RemoveFollower(apActor->GetActorHandle());
                }
            }
        }
    }
    if (apActor)
        DAT_145aa4388->spExtraList->RemoveFollower(apActor->GetActorHandle());
}
}   // namespace f4m_140f0b820
