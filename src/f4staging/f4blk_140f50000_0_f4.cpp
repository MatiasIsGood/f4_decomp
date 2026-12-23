// src/f4staging/f4blk_140f50000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140f50410
namespace f4m_140f50410 {
// src: PC_PDB_2019 0x140f50410

struct BSReadWriteLock {
    void LockForWrite();
    void UnlockWrite();
};

struct BSWriteLocker {
    BSWriteLocker(BSReadWriteLock* lock) : lock(lock) { lock->LockForWrite(); }
    ~BSWriteLocker() { if (lock) lock->UnlockWrite(); }
    BSReadWriteLock* lock;
};

template <unsigned B, unsigned S> class BSUntypedPointerHandle { public: uint32_t bits; };
template <class T, class H> class BSPointerHandle { public: uint32_t bits; };

class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct PendingArrayView : BSTArrayHeapAllocator, BSTArrayBase {};

struct Registry {
    uint32_t iRefCount;
    uint8_t unk04[0x24];
    PendingArrayView pendingArray;
    uint8_t unk40[0x3c];
    BSReadWriteLock lock;
};

void AddtoActorKnowList(Registry* registry, const ActorHandle& handle)
{
    BSWriteLocker locker(&registry->lock);

    PendingArrayView* array = &registry->pendingArray;
    const uint32_t count = array->size;
    uint32_t found = UINT32_MAX;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (found != UINT32_MAX)
            break;
        if (static_cast<ActorHandle*>(array->data)[index].bits == handle.bits)
            found = index;
    }

    if (found == UINT32_MAX)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
        uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(ActorHandle));
        if (index != UINT32_MAX)
        {
            ActorHandle* slot = static_cast<ActorHandle*>(array->data) + index;
            if (slot)
                slot->bits = handle.bits;
        }
        ++registry->iRefCount;
    }
}
}   // namespace f4m_140f50410

// @f4 0x140f504f0
namespace f4m_140f504f0 {
// Removes an actor from the list of actors that know about a crime.

// src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 0x141b109b0
    void LockForWrite();
    // src: PC_PDB_2019 0x141b10c00
    void UnlockWrite();

    uint32_t unk00;
    uint32_t unk04;
};

// src: PC_PDB_2019 (class name)
template <class T>
struct BSAutoLockWriteLockPolicy {
    // src: PC_PDB_2019 0x14000af90
    static void Lock(T& lock) { lock.LockForWrite(); }
    // src: PC_PDB_2019 0x14000b190
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

// src: PC_PDB_2019 (class name)
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    // The engine's handle has a user copy constructor; the game's code for passing handles depends on it.
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

class Actor;

// src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    bool operator==(const BSPointerHandle& other) const { return handle.handle == other.handle.handle; }

    Handle handle;
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return static_cast<T*>(this->data); }

    uint32_t Find(const T& item)
    {
        uint32_t count = size;
        uint32_t found = 0xFFFFFFFF;
        for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
            if (begin()[i] == item) {
                found = i;
            }
        }
        return found;
    }

    void RemoveAt(uint32_t index)
    {
        if (size == 1) {
            if (this->data) {
                size = 0;
            }
        } else {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

// src: PC_PDB_2019 (class name)
class Crime {
public:
    void RemoveActorKnowList(BSPointerHandle<Actor> actor);

    uint32_t knowCount;  // src: reasoned name
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    BSTArray<BSPointerHandle<Actor> > actorKnowList;  // src: reasoned name
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint32_t unk78;
    BSReadWriteLock lock;  // src: reasoned name
};

// src: PC_PDB_2019 0x140f504f0
void Crime::RemoveActorKnowList(BSPointerHandle<Actor> actor)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> guard(lock);
    uint32_t found = actorKnowList.Find(actor);
    if (found != 0xFFFFFFFF) {
        actorKnowList.RemoveAt(found);
        --knowCount;
    }
}
}   // namespace f4m_140f504f0

// @f4 0x140f507b0
namespace f4m_140f507b0 {
// Alarm package crime record: decides whether a crime has expired and can be dropped.
// src: PC_PDB_2019 0x140f507b0

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;
};

class Crime;
class TESForm;
class TESFaction;

class AIProcess {
public:
    uint8_t processData[1];
};

Crime* FUN_140e47a90(AIProcess* process);

class TESObjectREFR;
class Actor;

// The reference's virtual table: only the slot this code calls is named.
struct ActorVirtualTable {
    void* precedingSlots[192];
    bool (*IsInCombatOrAlarmState)(Actor* actor, bool abCheckProcess);
};

class TESObjectREFR {
public:
    void IncRefCount() { handleRefObject.IncRefCount(); }
    void DecRefCount() { handleRefObject.DecRefCount(); }

    ActorVirtualTable* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint32_t formState;
    BSHandleRefObject handleRefObject;
};

class Actor : public TESObjectREFR {
public:
    uint8_t actorData[0x300 - sizeof(TESObjectREFR)];
    AIProcess* pCurrentProcess;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject) {
            if (pObject)
                pObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int BITS, int GEN>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle handle;
};

struct BSHandleEntry {
    uint32_t uiHandleBits;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern BSHandleEntry DAT_1438cd030[];

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arPointer)
    {
        const uint32_t uiBits = arHandle.handle.uiHandle;
        if (uiBits) {
            const uint32_t uiIndex = uiBits & 0x1fffff;
            BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arPointer = rEntry.pObject ? reinterpret_cast<T*>(reinterpret_cast<char*>(rEntry.pObject) - 0x20) : 0;
            if ((rEntry.uiHandleBits & 0x4000000) == 0 || (rEntry.uiHandleBits & 0x3e00000) != (uiBits & 0x3e00000)
                || (static_cast<uint32_t>(arPointer.m_pObject->handleRefObject.uiRefCount) >> 11) != uiIndex)
                arPointer = 0;
        } else {
            arPointer = 0;
        }
        return arPointer.m_pObject != 0;
    }
};

struct BSReadWriteLock {
    volatile long lockState;
    uint32_t ownerThread;
};

void FUN_141b10930(BSReadWriteLock* lock);
void FUN_141b10bf0(BSReadWriteLock* lock);

struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { FUN_141b10930(pLock); }
    ~BSAutoReadLock()
    {
        if (pLock)
            FUN_141b10bf0(pLock);
    }

    BSReadWriteLock* pLock;
};

struct BGSCrimeGoldEvent {
    TESObjectREFR* pVictim;
    TESObjectREFR* pCriminal;
    TESForm* pFaction;
    uint32_t uiGoldAmount;
    uint32_t uiCrimeType;
};

void FUN_1407e7c20(BGSCrimeGoldEvent* event, TESObjectREFR* victim, TESObjectREFR* criminal, TESForm* faction, uint32_t goldAmount, uint32_t crimeType);

class BGSStoryEventManager;
BGSStoryEventManager* FUN_14038ad70();
uint32_t FUN_1407ed840(BGSStoryEventManager* manager, uint32_t eventIndex, const void* eventData);

class Calendar;
uint32_t FUN_140d1db00(const Calendar* calendar);

struct PlayerCharacter {
    uint8_t playerData[0xcf8];
    Crime* pCurrentCrime;
    uint8_t stateData[0xdff - 0xd00];
    uint8_t crimeFlags;
};

extern PlayerCharacter* DAT_145aa4388;
extern Calendar* DAT_1458d0ac0;
extern float DAT_145ac7a08;
extern const float DAT_142c48d60;
extern float DAT_14371ba98;
extern uint32_t DAT_14371c4d0;
extern uint32_t DAT_14374ab40;

class Crime {
public:
    bool FUN_140f507b0();

    uint32_t iRefCount;
    uint32_t ecrime;
    BSPointerHandle<TESObjectREFR> hCrimetarget;
    BSPointerHandle<Actor> hCriminal;
    bool breported;
    void* pObjectStolen;
    uint32_t iNumberstolen;
    BSPointerHandle<Actor>* pActorsknowofCrimeData;
    uint32_t uiActorsknowofCrimeCapacity;
    uint32_t uiActorsknowofCrimeAllocatorPad;
    uint32_t uiActorsknowofCrimeSize;
    TESForm* pOwnership;
    uint32_t iCrimeNumber;
    bool bguardrespond;
    uint32_t iCrimeStamp;
    float fCrimeTimeStamp;
    uint32_t iCrimeGoldAdded;
    TESForm* pCrimeFaction;
    bool bCanNotRemove;
    uint16_t iNumberComments;
    uint32_t iValue;
    float fWeight;
    bool bProcessed;
    uint32_t iCrimeDay;
    BSReadWriteLock Lock;
};

bool Crime::FUN_140f507b0()
{
    bool bRemove = false;
    const float fElapsed = DAT_145ac7a08 - fCrimeTimeStamp;
    if (fElapsed > DAT_142c48d60) {
        PlayerCharacter* pPlayer = DAT_145aa4388;
        if (this == pPlayer->pCurrentCrime && (pPlayer->crimeFlags & 4)) {
            bCanNotRemove = true;
        } else if (bCanNotRemove || fElapsed >= DAT_14371ba98) {
            if (!bCanNotRemove) {
                bCanNotRemove = true;
                NiPointer<Actor> spcriminal;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCriminal, spcriminal);
                NiPointer<TESObjectREFR> sptarget;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCrimetarget, sptarget);
                BGSCrimeGoldEvent CrimeGoldActorEvent;
                FUN_1407e7c20(&CrimeGoldActorEvent, sptarget, spcriminal, pCrimeFaction, iCrimeGoldAdded, ecrime);
                FUN_1407ed840(FUN_14038ad70(), DAT_14374ab40, &CrimeGoldActorEvent);
            } else {
                const uint32_t uiCrimeDay = iCrimeDay;
                const uint32_t uiDaysToExpire = DAT_14371c4d0;
                if (uiCrimeDay + uiDaysToExpire <= FUN_140d1db00(DAT_1458d0ac0))
                    bRemove = true;
            }
        } else if (uiActorsknowofCrimeSize < 1) {
            bRemove = true;
        } else {
            bool bNoneReacting = true;
            BSAutoReadLock locker(&Lock);
            for (uint32_t i = 0; i < uiActorsknowofCrimeSize && bNoneReacting; ++i) {
                NiPointer<Actor> spact;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pActorsknowofCrimeData[i], spact);
                if (!spact || !spact->vtable->IsInCombatOrAlarmState(spact, true)
                    || (spact->pCurrentProcess && FUN_140e47a90(spact->pCurrentProcess) == this))
                    bNoneReacting = false;
            }
            if (bNoneReacting)
                bRemove = true;
        }
    }
    return bRemove;
}
}   // namespace f4m_140f507b0

// @f4 0x140f50a70
namespace f4m_140f50a70 {
class TESForm {
public:
  virtual ~TESForm();
  void *SourceFiles;
  unsigned iFormFlags, iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long iRefCount;
  void DecRefCount() {
    long count = _InterlockedDecrement(&iRefCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
class TESBoundObject : public TESForm {};
class TESFaction : public TESForm {};
class BGSSaveGameBuffer;
class AITimeStamp {
  float fTimeStamp;
};
extern void FUN_140d0a110(BGSSaveGameBuffer *self, unsigned auiMinSize);
extern void FUN_140d09eb0(BGSSaveGameBuffer *self, const void *apData,
                          unsigned auiSize, unsigned auiElementSize,
                          unsigned aiUnusuedMetaDataArg);
extern void FUN_140e8f180(const AITimeStamp *self,
                          BGSSaveGameBuffer *apSaveGameBuffer);
extern bool FUN_14000ab60(void *aHandle, void *spSmartPointerOut);
extern bool FUN_140023740(void *aHandle, void *spSmartPointerOut);
extern void FUN_140d09aa0(BGSSaveGameBuffer *self, const TESForm *apForm,
                          unsigned aiUnusuedMetaDataArg);
extern void FUN_140d09c70(BGSSaveGameBuffer *self, unsigned aiVariableValue);
template <class T> struct HeldForm {
  T *form;
  explicit HeldForm(T *value) : form(value) {}
  ~HeldForm() {
    if (form)
      form->DecRefCount();
  }
};
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *Buffer;
  unsigned iBufferSize, iBufferPosition;
  template <class T>
  void Save(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes != sizeof(T)) {
      FUN_140d09eb0(this, source, bytes, sizeof(T), flags);
      return;
    }
    T value = *source;
    unsigned end = iBufferPosition + sizeof(T);
    if (end > iBufferSize)
      FUN_140d0a110(this, end);
    *reinterpret_cast<T *>(Buffer + iBufferPosition) = value;
    iBufferPosition = end;
  }
  template <class T>
  void SaveHandle(unsigned handle, bool (*resolve)(void *, void *)) {
    T *held = 0;
    resolve(&handle, &held);
    HeldForm<T> owned(held);
    FUN_140d09aa0(this, owned.form, 0);
  }
};
struct WitnessArray : BSTArrayHeapAllocator, BSTArrayBase {};
class Crime {
public:
  unsigned iRefCount, ecrime, hCrimetarget, hCriminal;
  bool breported;
  TESBoundObject *pObjectStolen;
  unsigned iNumberstolen;
  WitnessArray pActorsknowofCrime;
  TESForm *pOwnership;
  unsigned iCrimeNumber;
  bool bguardrespond;
  unsigned iCrimeStamp;
  AITimeStamp fCrimeTimeStamp;
  unsigned iCrimeGoldAdded;
  TESFaction *pCrimeFaction;
  bool bCanNotRemove;
  unsigned short iNumberComments;
  unsigned iValue;
  float fWeight;
  bool bProcessed;
  unsigned iCrimeDay;
  void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer);
};

// src: PC_PDB_2019 0x140f50a70
void Crime::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) {
  apSaveGameBuffer->Save(&iRefCount, sizeof(iRefCount));
  FUN_140d09eb0(apSaveGameBuffer, &ecrime, sizeof(ecrime), sizeof(ecrime), 0);
  apSaveGameBuffer->Save(&breported, sizeof(breported));
  apSaveGameBuffer->Save(&iNumberstolen, sizeof(iNumberstolen));
  apSaveGameBuffer->Save(&iCrimeNumber, sizeof(iCrimeNumber));
  apSaveGameBuffer->Save(&bguardrespond, sizeof(bguardrespond));
  apSaveGameBuffer->Save(&iCrimeStamp, sizeof(iCrimeStamp));
  FUN_140e8f180(&fCrimeTimeStamp, apSaveGameBuffer);
  apSaveGameBuffer->SaveHandle<TESObjectREFR>(hCrimetarget, FUN_14000ab60);
  apSaveGameBuffer->SaveHandle<Actor>(hCriminal, FUN_140023740);
  FUN_140d09aa0(apSaveGameBuffer, pObjectStolen, 0);
  FUN_140d09aa0(apSaveGameBuffer, pOwnership, 0);
  WitnessArray *witnesses = &pActorsknowofCrime;
  unsigned count = witnesses ? pActorsknowofCrime.size : 0;
  FUN_140d09c70(apSaveGameBuffer, count);
  for (unsigned i = 0; i < count; ++i)
    apSaveGameBuffer->SaveHandle<Actor>(
        static_cast<unsigned *>(witnesses->data)[static_cast<int>(i)],
        FUN_140023740);
  apSaveGameBuffer->Save(&iCrimeGoldAdded, sizeof(iCrimeGoldAdded));
  FUN_140d09aa0(apSaveGameBuffer, pCrimeFaction, 0);
  apSaveGameBuffer->Save(&bCanNotRemove, sizeof(bCanNotRemove));
  apSaveGameBuffer->Save(&iNumberComments, sizeof(iNumberComments));
  apSaveGameBuffer->Save(&bProcessed, sizeof(bProcessed));
  apSaveGameBuffer->Save(&iCrimeDay, sizeof(iCrimeDay));
}
}   // namespace f4m_140f50a70
