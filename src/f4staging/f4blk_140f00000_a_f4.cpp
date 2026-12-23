// src/f4staging/f4blk_140f00000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <stddef.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x140f0a0e0
namespace f4m_140f0a0e0 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its further members are not used here)
// src: modding-community layout (its own virtual functions fill slots 4a and up of the primary virtual table;
// only IsDead in slot c0 is used here, the others carry their slot numbers)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c(); virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c(); virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf();
    // src: PC_PDB_2019 0x14040f520 (slot c0)
    virtual bool IsDead(bool abNotEssential) const;

    // src: PC_PDB_2019 0x14040f6f0
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abIgnoreBounds, bool abIgnorePortals,
        bool abUseEditorLocation) const;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140d85230
    void WarpActorAndFollowers(TESObjectREFR* apTarget, bool abMatchRotation, bool abResetLoaded, bool abWarpFollowers);
};

// src: RTTI (PlayerCharacter: its Actor base is at 0; its own members are not used here)
class PlayerCharacter : public Actor
{
public:
    // src: PC_PDB_2019 0x140ea2270
    bool IsActorFollowingPlayer(Actor* apActor);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: the element pointer)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator GetFirst()
    {
        T* p = 0;
        if (size != 0)
            p = static_cast<T*>(this->data);
        return iterator(p);
    }
    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator GetPastLast() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};


extern PlayerCharacter* DAT_145aa4388;   // the player

// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the one used here)
class ProcessLists
{
public:
    void MoveFollowersOnToPlayer();

    void* pEventSinkVtbl;                               // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                            // 08  BSTSingletonSDM base
    void* MovementSyncSema;                             // 10
    float fCrimeUpdateTimer;                            // 18
    float fRemoveExcessDeadTimer;                       // 1c
    int iNumberHighActors;                              // 20
    int iNumberFullyEnabledHighActors;                  // 24
    int iCrimeNumber;                                   // 28
    BSPointerHandle<Actor> hStatdetect;                 // 2c
    bool bRunDetection;                                 // 30
    bool bShowDetectionStats;                           // 31
    bool bProcessHigh;                                  // 32
    bool bProcessLow;                                   // 33
    bool bProcessMHigh;                                 // 34
    bool bProcessMLow;                                  // 35
    bool bProcessSche;                                  // 36
    bool bShowSubtitle;                                 // 37
    bool bUpdatingLowList;                              // 38
    float fSecondsPassedNoProcess;                      // 3c
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;   // 40
};

// src: PC_PDB_2019 0x140f0a0e0
// Warps every living follower of the player that is too far away to the player.
void ProcessLists::MoveFollowersOnToPlayer()
{
    // Walk the handles of the high process actors.
    for (auto it = HighActorHandleArray.GetFirst(), itEnd = HighActorHandleArray.GetPastLast(); it != itEnd; ++it)
    {
        // Q14: the element is read through a const reference to the iterator; dereferencing the iterator directly
        // keeps it in a register, where the game keeps it on the stack and reloads it after the release.
        const BSTArray<BSPointerHandle<Actor> >::iterator& itCurrent = it;
        BSPointerHandle<Actor> hactor = *itCurrent;

        // Look the actor up by its handle.
        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
        // handed straight to GetSmartPointer keeps other stack slots and makes the function longer.
        BSScopedHandleRef<Actor> spactor(LookupActorByHandle(hactor));
        if (spactor)
        {
            // A living follower more than 350 units away from the player is warped to the player.
            if (!spactor->IsDead(false) && DAT_145aa4388->IsActorFollowingPlayer(spactor)
                && DAT_145aa4388->GetDistanceSqFromReference(spactor, false, false, true) > 350.0f * 350.0f)
            {
                spactor->WarpActorAndFollowers(DAT_145aa4388, false, false, true);
            }
        }
    }
}
}   // namespace f4m_140f0a0e0

// @f4 0x140f0a200
namespace f4m_140f0a200 {
class HandleManager;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t uiUnknown8;    // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
    void EvaluatePackage(bool abImmediate, bool abResetAI);   // src: PC_PDB_2019 0x140d7f980
};

class PlayerCharacter
{
public:
    bool IsActorFollowingPlayer(Actor* apActor);   // src: PC_PDB_2019 0x140ea2270
};
extern PlayerCharacter* DAT_145aa4388;

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type (0x140023740 for Actor).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator=(const BSTArrayIterator& aRhs) { if (this != &aRhs) pEntry = aRhs.pEntry; return *this; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }
};


class PositionPlayerEvent;
template <class T> class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};
class BSSemaphore
{
public:
    void* hSemaphore;  // name is a guess
};

class ProcessLists : public BSTEventSink<PositionPlayerEvent>,
                     public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    void UpdateFollowersPackages();

    BSSemaphore MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    BSPointerHandle<Actor> hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;
};

// src: PC_PDB_2019 0x140f0a200
void ProcessLists::UpdateFollowersPackages()
{
    BSTArray<BSPointerHandle<Actor> >::iterator current(0);
    BSTArray<BSPointerHandle<Actor> >::iterator last(0);
    for (current = HighActorHandleArray.begin(), last = HighActorHandleArray.end(); current != last; ++current)
    {
        BSPointerHandle<Actor> hactor = *current;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
        if (spactor)
        {
            if (DAT_145aa4388->IsActorFollowingPlayer(spactor))
                spactor->EvaluatePackage(false, false);
        }
    }
}
}   // namespace f4m_140f0a200

// @f4 0x140f0abf0
namespace f4m_140f0abf0 {
struct HandleRef {
  virtual ~HandleRef();
  virtual void DeleteThis();
  long count;
  void release() {
    if (!((_InterlockedDecrement(&count)) & 0x3ff))
      DeleteThis();
  }
};
struct FormHeader {
  virtual ~FormHeader();
  char formData[0x12];
  unsigned char formType;
  char formTail[5];
};
struct WorldReference : FormHeader, HandleRef {};
struct ReferencePtr {
  ~ReferencePtr() { release(); }
  WorldReference *ptr;
  ReferencePtr() : ptr(0) {}
  void release() {
    if (ptr)
      ptr->release();
  }
  void assign(WorldReference *value) {
    if (ptr != value) {
      WorldReference *old = ptr;
      if (value)
        _InterlockedIncrement(&value->count);
      ptr = value;
      if (old)
        old->release();
    }
  }
};
struct ObjectHandle {
  unsigned value;
};
struct ReferenceEntry {
  unsigned state, next;
  HandleRef *object;
};
extern ReferenceEntry DAT_1438cd030[];
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager *, int *);

class Actor : public WorldReference {};
class TESFaction {
public:
  void FUN_1405a55c0(unsigned, bool);
};
void FUN_140d87870(Actor *, bool);
struct Crime {
  unsigned iRefCount, ecrime;
  ObjectHandle hCrimetarget, hCriminal;
  char reportData[0x50];
  TESFaction *pCrimeFaction;
};
typedef BSSimpleList<Crime *> CrimeList;
void FUN_1400aa840(CrimeList *);
static inline void releaseNode(CrimeList *node) {
  node->m_pkNext = 0;
  FUN_1400aa840(node);
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  DAT_1438cc980.Deallocate(node, false);
}
static inline void removeCrime(CrimeList &head, Crime *ref) {
  if (head.m_pkNext || head.m_item) {
    CrimeList *node = &head;
    CrimeList *previous = &head;
    do {
      if (node->m_item == ref) {
        if (node == &head) {
          CrimeList *second = head.m_pkNext;
          if (second) {
            head.m_pkNext = second->m_pkNext;
            head.m_item = second->m_item;
            releaseNode(second);
          } else {
            head.m_item = 0;
          }
        } else {
          previous->m_pkNext = node->m_pkNext;
          releaseNode(node);
        }
        break;
      }
      previous = node;
      node = node->m_pkNext;
    } while (node);
  }
}

struct ProcessLists {
  char processState[0xc0];
  CrimeList *GlobalCrimeListArray[7];
  void RemoveAllCrimesforAnActor(Actor *apActor);
  bool FUN_140f0af10(TESFaction *, Crime *);
};
extern ProcessLists *DAT_1458cee98;
// src: PC_PDB_2019 0x140f0abf0
void ProcessLists::RemoveAllCrimesforAnActor(Actor *apActor) {
  for (auto list : GlobalCrimeListArray) {
    for (CrimeList *it = list; it;) {
      Crime *crime = it->m_item;
      if (!crime)
        break;
      ReferencePtr criminal;
      {
        unsigned raw = crime->hCriminal.value;
        if (raw) {
          unsigned index = raw & 0x1fffff;
          unsigned generation = raw & 0x3e00000;
          ReferenceEntry &entry = DAT_1438cd030[index];
          HandleRef *object = entry.object;
          WorldReference *reference = static_cast<WorldReference *>(object);
          criminal.assign(reference);
          if (!(entry.state & 0x4000000) ||
              (entry.state & 0x3e00000) != generation ||
              (static_cast<unsigned>(criminal.ptr->count) >> 11) != index)
            criminal.assign(0);
        } else {
          criminal.assign(0);
        }
      }

      if (criminal.ptr == apActor) {
        TESFaction *faction = crime->pCrimeFaction;
        if (faction && !DAT_1458cee98->FUN_140f0af10(faction, crime))
          faction->FUN_1405a55c0(0, false);
        ReferencePtr victim;
        {
          unsigned raw = crime->hCrimetarget.value;
          if (raw) {
            unsigned index = raw & 0x1fffff;
            unsigned generation = raw & 0x3e00000;
            ReferenceEntry &entry = DAT_1438cd030[index];
            HandleRef *object = entry.object;
            WorldReference *reference = static_cast<WorldReference *>(object);
            victim.assign(reference);
            if (!(entry.state & 0x4000000) ||
                (entry.state & 0x3e00000) != generation ||
                (static_cast<unsigned>(victim.ptr->count) >> 11) != index)
              victim.assign(0);
          } else {
            victim.assign(0);
          }
        }
        if (victim.ptr) {
          Actor *actor =
              victim.ptr->formType == 65 ? static_cast<Actor *>(victim.ptr) : 0;
          if (actor)
            FUN_140d87870(actor, false);
        }
        removeCrime(*list, crime);
        it = list;
      } else
        it = it->m_pkNext;
    }
  }
}
}   // namespace f4m_140f0abf0

// @f4 0x140f0afb0
namespace f4m_140f0afb0 {
class Actor : public TESObjectREFR
{
};

template <class T> class NiPointer
{
public:
    NiPointer(T* p = 0) : m_pObject(p) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

template <uint32_t A, uint32_t B> class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
};

class HandleManager;

template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

namespace PackageNS { enum CRIME_TYPE { CRIME_TYPE_FIRST = 0 }; }

class Crime
{
public:
    char pad00[0xc];
    BSPointerHandle<Actor> hCriminal;       // 0x0c
};

class ProcessLists
{
public:
    int GetNumberofCrimes(PackageNS::CRIME_TYPE aeType, Actor* apActor);

    char pad00[0xc0];
    BSSimpleList<Crime*>* GlobalCrimeListArray[7];  // 0xc0
};

// src: PC_PDB_2019 0x140f0afb0
int ProcessLists::GetNumberofCrimes(PackageNS::CRIME_TYPE aeType, Actor* apActor)
{
    if ((unsigned int)aeType <= 7)
    {
        int iCount = 0;
        BSSimpleList<Crime*>* pNode = GlobalCrimeListArray[aeType];
        if (pNode)
        {
            if (!apActor)
            {
                do
                {
                    if (pNode->m_item)
                        iCount++;
                    pNode = pNode->m_pkNext;
                } while (pNode);
            }
            else
            {
                do
                {
                    Crime* pCrime = pNode->m_item;
                    if (!pCrime)
                        break;
                    BSPointerHandle<Actor> hCriminal = pCrime->hCriminal;
                    NiPointer<Actor> spcriminal;
                    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCriminal, spcriminal);
                    if (spcriminal.m_pObject == apActor)
                        iCount++;
                    pNode = pNode->m_pkNext;
                } while (pNode);
            }
        }
        return iCount;
    }
    return 0;
}
}   // namespace f4m_140f0afb0
