// src/f4staging/f4blk_140f00000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <float.h>
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "BSSimpleList.h"

// @f4 0x140f04000
namespace f4m_140f04000 {
class Actor;
class AIProcess;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  unsigned short formInfo;
  unsigned char formType;
  char formState[5];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  Actor *AsActor();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() { value = 0; }

  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T* current;
    explicit BSTArrayIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin() {
        T* first = 0;
        if (size) first = static_cast<T*>(data);
        return Iterator(first);
    }
    Iterator end() { return Iterator(!size ? 0 : static_cast<T*>(data) + size); }
};

class TESPackage {
public:
    char packageData[0x24];
    unsigned char packType;
};

class Actor : public TESObjectREFR {
public:
    char referenceData[0x2d0 - 0x30];
    unsigned actorFlags;
    char actorData[0x300 - 0x2d4];
    AIProcess *currentProcess;
    RefHandle GetCurrentPackageTarget();
};
inline Actor *TESObjectREFR::AsActor() {
    return formType == 0x41 ? static_cast<Actor *>(this) : 0;
}
class ProcessLists {
public:
    char processLists[0x168];
    BSTArray<RefHandle> TempShouldMoveArray;
    void UpdateFollowerTempList();
};
extern TESObjectREFR *DAT_145aa4388;
extern TESPackage *FUN_140e2a710(AIProcess *self);
extern void FUN_140e29f90(AIProcess *self, Actor *apActor, TESPackage *apEscort);
extern float FUN_14071e7e0(TESPackage *self, Actor *apMobileObject, bool);
extern void FUN_140da6e40(Actor *self, Actor *apFollower, float afIntendedDistance);

inline bool IsBitSet(unsigned flags, unsigned bit) {
    return ((flags >> bit) & 1) != 0;
}

struct ResolvedRef : NiPointer<TESObjectREFR> {
    explicit ResolvedRef(const RefHandle &h) { RefManager::GetSmartPointer(h, *this); }
};
// src: PC_PDB_2019 0x140f04000
void ProcessLists::UpdateFollowerTempList() {
    for (RefHandle hactor : TempShouldMoveArray) {
        NiPointer<TESObjectREFR> spactor;
        RefManager::GetSmartPointer(hactor, spactor);
        if (!spactor.ptr)
            continue;
        Actor *actor = spactor.ptr->AsActor();
        if (!actor || IsBitSet(actor->actorFlags, 9) || IsBitSet(actor->flags, 21) ||
            !IsBitSet(actor->actorFlags, 1) || !actor->currentProcess ||
            !FUN_140e2a710(actor->currentProcess))
            continue;
        ResolvedRef sptarget(actor->GetCurrentPackageTarget());
        TESPackage *package = FUN_140e2a710(actor->currentProcess);
        if (sptarget.ptr && package) {
            if (package->packType == 2) {
                if (sptarget.ptr->AsActor())
                    FUN_140e29f90(actor->currentProcess, actor, package);
            } else if (sptarget.ptr != DAT_145aa4388) {
                if (Actor *follower = sptarget.ptr->AsActor())
                    FUN_140da6e40(actor, follower, FUN_14071e7e0(package, follower, false));
            }
        }
    }
}
}   // namespace f4m_140f04000

// @f4 0x140f041e0
namespace f4m_140f041e0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &other) : ptr(other.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return current != other.current;
  }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  typedef BSTArrayIterator<T> Iterator;
  Iterator begin() const {
    T *first;
    if (!size)
      first = 0;
    else
      first = static_cast<T *>(data);
    return Iterator(first);
  }
  Iterator end() const {
    T *last;
    if (!size)
      last = nullptr;
    else
      last = static_cast<T *>(data) + size;
    return Iterator(last);
  }
};
class Actor;
class TESObjectREFR;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    RefrHandle;
class BSReadWriteLock {
public:
  void LockForWrite();
  void UnlockWrite();
};
class WriteGuard {
  BSReadWriteLock *lock;

public:
  WriteGuard(BSReadWriteLock *p) : lock(p) { lock->LockForWrite(); }
  WriteGuard(WriteGuard &&other) : lock(other.lock) { other.lock = 0; }
  ~WriteGuard() {
    if (lock)
      lock->UnlockWrite();
  }
};
class ExtraFollower {
public:
  struct FollowerInfo {
    ActorHandle hActor;
    float fIntendedFollowDistance;
  };
  char extraHeader[0x18];
  BSTArray<FollowerInfo> ActorFollowerArray;
};
class ExtraDataList {
public:
  char extraData[0x20];
  BSReadWriteLock lock;
  ExtraFollower *GetFollowerExtra();
  void RemoveFollowerExtra();
  WriteGuard LockForWrite() { return WriteGuard(&lock); }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0xd0];
  ExtraDataList *extraList;
  ExtraDataList *GetExtraDataList() const { return extraList; }
};
class AIProcess;
class Actor : public TESObjectREFR {
public:
    char actorData[0x300 - 0x108];
    AIProcess *currentProcess;
};
class PlayerCharacter : public Actor {
public:
    RefrHandle GetRecentActionObject() const;
};
class Calendar;
extern Calendar *DAT_1458d0ac0;
extern PlayerCharacter *DAT_145aa4388;
extern int DAT_145aa4258;
extern unsigned DAT_145aa4390;
extern float DAT_145b5b6d0, DAT_145ac8e84, DAT_145ac73e4;
extern unsigned DAT_145ac73ec;
extern int DAT_145ac73e8;
extern unsigned char DAT_145ac73e1;
extern float DAT_143797a20, DAT_1437979d8, DAT_143797a08, DAT_1437979f0;
extern long DAT_145ac8ec4;
extern void *DAT_145ac9320;
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class LowListIndex {
public:
    LowListIndex(float, float, bool, float, unsigned);
    ~LowListIndex() {
        _InterlockedDecrement(&DAT_145ac8ec4);
        SetEvent(DAT_145ac9320);
    }
};
class ProcessLists {
    char listState[0x18];
    float fCrimeUpdateTimer;
    char highProcessData[0x58 - 0x1c];
    BSTArray<ActorHandle> LowActorHandleArray;
    char processQueues[0x200 - 0x70];
    float fPlayerActionCommentTimer, fPlayerKnockObjectCommentTimer;
    unsigned iCurrentLowActor, iCurrentMiddleHighActor, iCurrentMiddleLowActor;
    bool bRunSchedules;
public:
    void UpdateProcessLists();
};
extern float FUN_140d1dae0(Calendar const *self);
extern unsigned int FUN_140d1d9f0(Calendar const *self);
extern int FUN_140d1daa0(Calendar const *self);
extern int FUN_140d1dac0(Calendar const *self);
extern int FUN_140eb3370(PlayerCharacter const *self);
extern void FUN_140f11a30(int eAction, class TESObjectREFR * apObject, float & fPlayerActionCommentTimer, float fPlayerKnockObjectCommentTimer);
extern void FUN_140e90d70();
extern void FUN_1400b7ce0(ExtraFollower *self, class Actor & arLeader);

extern int FUN_140d73dd0(Actor const *self);
extern void FUN_140e291d0(AIProcess *self, float afTime, bool aAffectMovement);
extern void FUN_140f04dc0(ProcessLists *self, bool abCheckTime);
extern void FUN_140f11650(ProcessLists *self, bool abCheckTime);
extern void FUN_140f0b2a0(ProcessLists *self);

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
struct RecentReference : NiPointer<TESObjectREFR> {
    explicit RecentReference(const RefrHandle &handle) {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, *this);
    }
};

// src: PC_PDB_2019 0x140f041e0
void ProcessLists::UpdateProcessLists() {
    MemoryContext context(0x70);
    if (!bRunSchedules) return;
    DAT_145ac73e4 = FUN_140d1dae0(DAT_1458d0ac0);
    DAT_145ac73ec = FUN_140d1d9f0(DAT_1458d0ac0);
    DAT_145ac73e8 = FUN_140d1daa0(DAT_1458d0ac0);
    DAT_145ac73e1 = static_cast<unsigned char>(FUN_140d1dac0(DAT_1458d0ac0));
    if (fPlayerActionCommentTimer >= 0) fPlayerActionCommentTimer -= DAT_145b5b6d0;
    if (fPlayerKnockObjectCommentTimer >= 0) fPlayerKnockObjectCommentTimer -= DAT_145b5b6d0;
    if (!DAT_145aa4258) {
        RecentReference sprecent(DAT_145aa4388->GetRecentActionObject());
        if (sprecent.ptr)
            FUN_140f11a30(FUN_140eb3370(DAT_145aa4388), sprecent.ptr, fPlayerActionCommentTimer, fPlayerKnockObjectCommentTimer);
    }
    FUN_140e90d70();
    const float delta = DAT_145b5b6d0;
    DAT_145ac8e84 += delta;
    if (DAT_145ac8e84 > 100000.0f) DAT_145ac8e84 = 0;
    if (_isnan(DAT_145ac8e84) || !_finite(DAT_145ac8e84)) DAT_145ac8e84 = 0;
    {
        WriteGuard guard = DAT_145aa4388->extraList->LockForWrite();
        ExtraFollower *followers = DAT_145aa4388->GetExtraDataList()->GetFollowerExtra();
        if (followers) {
            FUN_1400b7ce0(followers, *DAT_145aa4388);
            if (!followers->ActorFollowerArray.size) DAT_145aa4388->extraList->RemoveFollowerExtra();
            else {
                for (const auto &info : followers->ActorFollowerArray) {
                    if (info.hActor.value == DAT_145aa4390) continue;
                    NiPointer<Actor> sptarget;
                    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(info.hActor, sptarget);
                    if (sptarget.ptr && sptarget.ptr->currentProcess && FUN_140d73dd0(sptarget.ptr) != 0) {
                        AIProcess *process = sptarget.ptr->currentProcess;
                        FUN_140e291d0(process, FUN_140d1dae0(DAT_1458d0ac0) - 1.0f, true);
                    }
                }
            }
        }
    }
    if (!DAT_145aa4258) {
        float fps = delta > 0 ? 1.0f / delta : 0;
        float time = DAT_1437979d8;
        if (!(fps >= DAT_143797a20)) {
            if (!(fps >= DAT_143797a08)) time = DAT_1437979f0;
            else time = (fps / (DAT_143797a08 + DAT_143797a20)) * (DAT_1437979f0 + time);
        }
        unsigned actorCount = LowActorHandleArray.size;
        LowListIndex Indexer(time, FUN_140d1dae0(DAT_1458d0ac0), false, 0, actorCount);
        FUN_140f04dc0(this, true);
        FUN_140f11650(this, true);
        fCrimeUpdateTimer -= delta;
        if (!(fCrimeUpdateTimer > 0)) FUN_140f0b2a0(this);
    }
}
}   // namespace f4m_140f041e0

// @f4 0x140f04650
namespace f4m_140f04650 {
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

inline bool IsHandleValid(ActorHandle aHandle) {
  const unsigned iIndex = aHandle.iBits & 0x1fffff;
  const HandleEntry &rEntry = DAT_1438cd030[iIndex];
  if (!(rEntry.iHandleEntryBits & 0x4000000) ||
      (rEntry.iHandleEntryBits & 0x3e00000) != (aHandle.iBits & 0x3e00000))
    return false;
  return (rEntry.pObject->m_uiRefCount >> 11) == iIndex;
}

enum VisitAction { Stop, Continue };

struct RemoveStaleHandle {
  VisitAction operator()(const ActorHandle &handle, bool &remove) const {
    remove = !IsHandleValid(handle);
    return Continue;
  }
};

struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return current != other.current;
  }
};

// The process lists erase a stale handle by moving the last handle into its slot.
template <class T> class ProcessArray : public BSTArray<T, BSTArrayHeapAllocator> {
public:
  typedef BSTArrayIterator<T> iterator;
  iterator begin() {
    T *first;
    if (!size)
      first = 0;
    else
      first = static_cast<T *>(data);
    return iterator(first);
  }

  iterator end() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(data) + size;
    return iterator(last);
  }

  void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1) {
    uint32_t uiRemain = size - auiIndex - auiCount;
    uint32_t uiMove = uiRemain < auiCount ? uiRemain : auiCount;
    MoveItems(data, auiIndex, size - uiMove, uiMove, sizeof(T));
    size -= auiCount;
  }

  iterator erase(const iterator &aIter) {
    uint32_t uiIndex = static_cast<uint32_t>(aIter.current - static_cast<T *>(data));
    RemoveFast(uiIndex);
    if (!size)
      return iterator(0);
    return iterator(static_cast<T *>(data) + uiIndex);
  }

  template <class Visitor> __forceinline void ConditionalRemove(const Visitor &visit) {
    iterator it = begin();
    VisitAction action = Continue;
    while (it != end() && action == Continue) {
      bool remove = false;
      action = visit(*it, remove);
      if (remove)
        it = erase(it);
      else
        ++it;
    }
  }
};

extern BSSpinLock DAT_145ac8ed0;

class ProcessLists {
public:
  unsigned char processState[0x40];
  ProcessArray<ActorHandle> HighActorHandleArray;
  ProcessArray<ActorHandle> LowActorHandleArray;
  ProcessArray<ActorHandle> MiddleHighActorHandleArray;
  ProcessArray<ActorHandle> MiddleLowActorHandleArray;
  ProcessArray<ActorHandle> *AllProcessArrays[4];
  void RemoveStaleHandles();
};

// src: PC_PDB_2019 0x140f04650
void ProcessLists::RemoveStaleHandles() {
  BSAutoLock<BSSpinLock> locker(DAT_145ac8ed0);
  for (ProcessArray<ActorHandle> *pArray : AllProcessArrays) {
    if (pArray)
      pArray->ConditionalRemove(RemoveStaleHandle());
  }
}
}   // namespace f4m_140f04650

// @f4 0x140f04810
namespace f4m_140f04810 {
class Actor;
class TESObjectREFR;
class HandleManager;
class MovementControllerNPC
{
public:
    void ProcessMessages();
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
typedef BSPointerHandle<Actor> ActorHandle;

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};
class TESFile;
class TESFileContainer
{
public:
    TESFile** pFiles;  // name is a guess
};
class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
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

// A handle table entry. The type and member names are guesses.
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
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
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

namespace BSTLocklessQueue
{
    template <class T, int Count, int Tag> class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T*);
    };
}
extern BSTLocklessQueue::PtrMultiProdCons<ActorHandle, 2048, 0> DAT_145aca380;
extern BSTLocklessQueue::PtrMultiProdCons<ActorHandle, 2048, 0> DAT_145ace580;
extern const ActorHandle DAT_1438cce04;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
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
class PositionPlayerEvent;
class Crime;
class BSTempEffect;
class MuzzleFlash;
class SyncQueueObj;
class ProcessLists : public BSTEventSink<PositionPlayerEvent>,
                     public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    void LowMovementMessages();
    BSSemaphore MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    ActorHandle hStatdetect;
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
    BSTArray<ActorHandle> HighActorHandleArray;
    BSTArray<ActorHandle> LowActorHandleArray;
    BSTArray<ActorHandle> MiddleHighActorHandleArray;
    BSTArray<ActorHandle> MiddleLowActorHandleArray;
    BSTArray<ActorHandle>* AllProcessArrays[4];  // One entry per process level.
    BSSimpleList<Crime*>* GlobalCrimeListArray[7];  // Seven list pointers in the original layout.
    BSTArray<NiPointer<BSTempEffect> > GlobalTempEffectA;
    BSSpinLock GlobalEffectsLock;
    BSTArray<NiPointer<BSTempEffect> > MagicEffectA;
    BSSpinLock MagicEffectsLock;
    BSTArray<NiPointer<BSTempEffect> > InterfaceEffectA;
    BSSpinLock InterfaceEffectsLock;
    BSSimpleList<MuzzleFlash*> ReferenceMuzzleFlashList;
    BSTArray<BSPointerHandle<TESObjectREFR> > TempShouldMoveArray;
    BSSimpleList<ActorHandle> AliveActorList;
    BSSimpleList<ActorHandle> IdleChatterActorList;
    BSSimpleList<ActorHandle> RandomDialogueActorList;
    BSTArray<ActorHandle> InitPackageLocationsQueue;
    BSSpinLock PackageLocationsQueueLock;
    BSTArray<ActorHandle> InitAnimPositionQueue;
    BSTArray<BSTSmartPointer<SyncQueueObj> > SyncPositionQueue;
    float fPlayerActionCommentTimer;
    float fPlayerKnockObjectCommentTimer;
    unsigned int iCurrentLowActor;
    unsigned int iCurrentMiddleHighActor;
    unsigned int iCurrentMiddleLowActor;
    bool bRunSchedules;
};

static_assert(offsetof(ProcessLists, bRunSchedules) == 0x214, "schedule flag offset");

// src: PC_PDB_2019 0x140f04810
void ProcessLists::LowMovementMessages()
{
    if (bRunSchedules)
    {
        while (ActorHandle* handle = DAT_145aca380.Next())
        {
            NiPointer<Actor> spactor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(*handle, spactor);
            if (spactor && spactor->QMovementControllerNPC().pPtr)
                spactor->QMovementControllerNPC().pPtr->ProcessMessages();
            *handle = DAT_1438cce04;
            DAT_145ace580.Add(handle);
        }
    }
}
}   // namespace f4m_140f04810
