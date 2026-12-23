// src/f4staging/f4blk_140800000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"

// @f4 0x14080cbc0
namespace f4m_14080cbc0 {
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class BSAnimationGraphManager {
public:
  struct Methods {
    void (*destroy)(BSAnimationGraphManager *, unsigned);
  } *methods;
  long refs;
  void Release() {
    if (!_InterlockedDecrement(&refs))
      methods->destroy(this, 1);
  }
};
class AnimationGraphHolder {
public:
  struct Methods {
    void *other[4];
    bool (*getManager)(AnimationGraphHolder *, BSAnimationGraphManager *&);
  } *methods;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char eventSinks[24];
  AnimationGraphHolder graphHolder;
};
class CFilter {
public:
  unsigned uiFilter;
};
class bhkNPCollisionObject {
public:
  struct Methods {
    void *other[48];
    void (*setFilter)(bhkNPCollisionObject *, unsigned);
  } *methods;
  CFilter GetCollisionFilterInfo() const;
};
class bhkCharacterController : public bhkNPCollisionObject {};
class Actor : public TESObjectREFR {
public:
  char referenceState[0x134 - 0x50];
  unsigned actorState;
  char actorData[0x43c - 0x138];
  unsigned uiFlags;
  bhkCharacterController *GetCharController() const;
};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->Release();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->Release();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &src) { this->iBits = src.iBits; }
};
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
                  NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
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
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

class hknpBSWorld;
extern hknpBSWorld *FUN_141d7f860(const bhkNPCollisionObject *);
extern void FUN_141d6d890(const hknpBSWorld *);
extern void FUN_141d6d8b0(const hknpBSWorld *);
extern void FUN_141d6d8f0(const hknpBSWorld *);
extern __declspec(thread) bool DAT_146a8d539;
class WorldLock {
public:
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock() : world(0), mode(None) {}
  WorldLock(hknpBSWorld *p) : world(p), mode(Write) {
    if (!DAT_146a8d539) {
      if (world)
        FUN_141d6d890(world);
    } else {
      world = 0;
      mode = None;
    }
  }
  void Release() {
    if (world) {
      if (mode == Read)
        FUN_141d6d8f0(world);
      else
        FUN_141d6d8b0(world);
    }
  }
  ~WorldLock() { Release(); }
  void Take(WorldLock &other) {
    if (world != other.world) {
      Release();
      world = other.world;
      mode = other.mode;
      other.world = 0;
    }
  }
};
class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  unsigned data[2];
};
struct ReadGuard {
  BSReadWriteLock *lock;
  ReadGuard(BSReadWriteLock &l) : lock(&l) { lock->LockForRead(); }
  ~ReadGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
struct __declspec(align(16)) CharacterData {
  struct Transform {
    float rotation[3][4], translation[3], scale;
  };
  Transform InitialMarkMS, CurrentOffsetMS, CurrentTransWS, UpdateDelta;
  BSFixedString sEventName;
  ObjectRefHandle hRefr;
  struct : BSTArrayHeapAllocator, BSTArrayBase {
  } DeltaTransformSourceA;
  BSFixedString AnimationName;
  float LastFrameZTranslation, LastFrameZDelta;
  unsigned uiStoredCollisionGroup, CharacterStateType;
  bool bMarkComputed, bLead, bAddedToScene, bRemovedEarly,
      bFlaggedForEarlyRemoval, bForcedTo3rdPerson;
};
struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *ptr;
  explicit BSTArrayIterator(T *p) : ptr(p) {}
  T &operator*() const { return *ptr; }
  bool operator!=(const BSTArrayIterator &rhs) const { return ptr != rhs.ptr; }
  BSTArrayIterator &operator++() {
    ++ptr;
    return *this;
  }
};
template <class T> struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
  BSTArrayIterator<T> begin() const {
    T *first = !size ? 0 : static_cast<T *>(data);
    return BSTArrayIterator<T>(first);
  }
  BSTArrayIterator<T> end() const {
    T *last = !size ? 0 : static_cast<T *>(data) + size;
    return BSTArrayIterator<T>(last);
  }
};
class BGSSynchronizedAnimationInstance {
public:
  char ownership[16];
  SceneArray<CharacterData> CurSceneCharactersA;
  char AllSceneCharactersA[24];
  BSReadWriteLock CharacterALock;
  CharacterData *pLeadCharacter;
  char synchronization[0xa0 - 0x50];
  unsigned uiCurrentNumCharactersInScene, uiCharacterUpdated;
  unsigned __int64 uiStartTime;
  bool AddCharactersToScene();
};
struct ChangeRegistrationForTransformDelta {
  BGSSynchronizedAnimationInstance &rSyncScene;
  Actor &rActor;
  bool bRegisterScene;
};
struct VisitGraph {
  ChangeRegistrationForTransformDelta &operation;
};
extern void FUN_140815450(BSAnimationGraphManager *, VisitGraph &);
extern unsigned __int64 DAT_145b5b6d8;
// src: PC_PDB_2019 0x14080cbc0
bool BGSSynchronizedAnimationInstance::AddCharactersToScene() {
  ReadGuard guard(CharacterALock);
  WorldLock currentWorld;
  pLeadCharacter = static_cast<CharacterData *>(CurSceneCharactersA.data);
  uiStartTime = DAT_145b5b6d8;
  uiCurrentNumCharactersInScene = CurSceneCharactersA.size;
  for (CharacterData &character : CurSceneCharactersA) {
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(character.hRefr, spref);
    Actor *actor =
        spref->cFormType == 0x41 ? static_cast<Actor *>(spref.m_pObject) : 0;
    if (actor) {
      actor->uiFlags |= 1u << 23;
      {
        ChangeRegistrationForTransformDelta operation = {*this, *actor, true};
        VisitGraph visit = {operation};
        BSAnimationGraphManager *manager = 0;
        if (actor->graphHolder.methods->getManager(&actor->graphHolder,
                                                   manager))
          FUN_140815450(manager, visit);
        if (manager)
          manager->Release();
      }
      actor->actorState |= 1u << 21;
      if (&character != pLeadCharacter) {
        bhkCharacterController *controller = actor->GetCharController();
        if (controller) {
          {
            WorldLock next(FUN_141d7f860(controller));
            currentWorld.Take(next);
          }
          CFilter cfilter = controller->GetCollisionFilterInfo();
          cfilter.uiFilter = (cfilter.uiFilter & 0xffff) |
                             (pLeadCharacter->uiStoredCollisionGroup << 16);
          controller->methods->setFilter(controller, cfilter.uiFilter);
        }
      }
    }
    character.bAddedToScene = true;
  }
  return true;
}
}   // namespace f4m_14080cbc0

// @f4 0x14080ce90
namespace f4m_14080ce90 {
class HandleManager;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// The engine's intrusive smart pointer.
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
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}
    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// One slot of the handle manager's table: the handle's age and in-use bits, and the object it stands for.
struct HandleEntry
{
    bool IsInUse() const { return (uiBits >> 26) & 1; }
    unsigned int QAge() const { return uiBits & 0x3e00000; }

    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Looks a handle up; clears the handle and the pointer when the handle is stale. The game compiles this template
    // member out of line in every file that uses it, and the caller depends on its body being visible: the compiler can then see
    // that it keeps no pointer to arSmartPointer, so the caller holds the reference in a register across its calls.
    // The body follows the game's function but is not checked byte for byte here.
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            if (!rEntry.IsInUse() || rEntry.QAge() != uiAge || (static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount >> 11) != uiIndex)
            {
                arHandle.iBits = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

class Actor;

// A read/write lock.
class BSReadWriteLock
{
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();

    unsigned int uiWriterThread;   // 0x0
    volatile unsigned int uiLock;  // 0x4
};

// Holds a lock for reading for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// Holds a lock for writing for its scope.
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    T* operator->() const { return pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

class BGSSynchronizedAnimationInstance
{
public:
    // One character taking part in the scene.  src: PC_PDB_2019 (name, 0x150 bytes); field names reasoned
    struct CharacterData
    {
        char cAnimData[0x108];                 // 0x000
        ObjectRefHandle hRefr;                 // 0x108
        char cTimingData[0x142 - 0x10C];       // 0x10C
        bool bInScene;                         // 0x142
        bool bRemoved;                         // 0x143
        bool bNeedsRevert;                     // 0x144
        char cPad145[0x150 - 0x145];           // 0x145
    };

    // The scene's characters (an array with a 16-byte aligned heap allocator).
    class CharacterArray
    {
    public:
        typedef BSTArrayIterator<CharacterData> iterator;
        iterator begin() { return iterator(uiSize == 0 ? 0 : pData); }
        iterator end() { return iterator(uiSize == 0 ? 0 : pData + uiSize); }

        CharacterData* pData;      // 0x00
        unsigned int uiCapacity;   // 0x08
        unsigned int uiPad0C;      // 0x0C
        unsigned int uiSize;       // 0x10
    };

    bool ContainsCharacterRefr(ObjectRefHandle ahRefr, bool abRemoveFromScene);
    void RevertActorForSyncAnim(Actor& arActor);

    void* pTransformDeltaSinkVtable;         // 0x00 BSTEventSink<BSTransformDeltaEvent>
    unsigned int uiRefCount;                 // 0x08 BSIntrusiveRefCounted
    CharacterArray CurSceneCharactersA;      // 0x10
    char cAllSceneCharactersA[0x18];         // 0x28
    BSReadWriteLock CharacterALock;          // 0x40
};

// src: PC_PDB_2019 0x14080ce90
// Whether the reference is one of the scene's characters; with abRemoveFromScene the character is marked removed and an
// actor's animation state is reverted.
bool BGSSynchronizedAnimationInstance::ContainsCharacterRefr(ObjectRefHandle ahRefr, bool abRemoveFromScene)
{
    bool bFound = false;
    Actor* pActorToRevert = 0;
    {
        BSAutoReadLock kLock(&CharacterALock);
        for (CharacterArray::iterator it = CurSceneCharactersA.begin(), itEnd = CurSceneCharactersA.end(); it != itEnd; ++it)
        {
            bFound = it->bInScene && it->hRefr == ahRefr;
            if (bFound)
            {
                if (abRemoveFromScene)
                {
                    NiPointer<TESObjectREFR> sprefr;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(it->hRefr, sprefr);
                    if (sprefr && sprefr->cFormType == 0x41)
                        pActorToRevert = reinterpret_cast<Actor*>(sprefr.m_pObject);
                    it->bRemoved = true;
                    it->bNeedsRevert = true;
                }
                break;
            }
        }
    }
    if (pActorToRevert)
    {
        BSAutoWriteLock kLock(&CharacterALock);
        RevertActorForSyncAnim(*pActorToRevert);
    }
    return bFound;
}
}   // namespace f4m_14080ce90
