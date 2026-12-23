// src/f4staging/f4blk_140f50000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include <new>
#include <float.h>

// @f4 0x140f5d3b0
namespace f4m_140f5d3b0 {
class Actor;
class ActorKnowledge;

// The current AI time (bss, runtime-initialized)
extern float DAT_145ac7a08;

// src: PC_PDB_2019 (class AITimeStamp, 4 bytes: fTimeStamp); a private copy for the constructor from a time and
// ElapsedTime, which the shared AITimeStamp.h does not declare yet
class AITimeStamp
{
public:
    AITimeStamp() {}
    AITimeStamp(float afTimeStamp) : fTimeStamp(afTimeStamp) {}
    float ElapsedTime() const { return DAT_145ac7a08 - fTimeStamp; }   // src: PC_PDB_2019 0x14002a890 (kept copy)

    float fTimeStamp;
};

// src: PC_PDB_2019 (enum DETECTION_PRIORITY; 0 = no detection update, a reasoned name)
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_NONE = 0
};

// Per-priority detection timings (8-byte entries indexed by DETECTION_PRIORITY): the delay added to the queued request
// time, then the window within which a recent detection run is reused.  src: reasoned names (table at 0x14379b4b0)
struct DetectionPriorityTimes
{
    float fRequestDelay;    // 0x00
    float fUpdateWindow;    // 0x04
};
extern const DetectionPriorityTimes DAT_14379b4b0[];

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (DetectionListener : NiRefObject, 16 bytes; vtable 0x142d42200)
class DetectionListener : public NiRefObject
{
public:
    virtual DETECTION_PRIORITY DetectionUpdated(ActorKnowledge* apKnowledge) = 0;   // slot 2
    virtual void DetectionListenerAdded(ActorKnowledge* apKnowledge);               // slot 3, 0x140e6c500
    virtual void DetectionListenerRemoved(ActorKnowledge* apKnowledge);             // slot 4, 0x140c5bf30
};

// src: PC_PDB_2019 (DetectionState : NiRefObject, 88 bytes)
class DetectionState : public NiRefObject
{
public:
    NiPoint3 Last360LOSLocation;                // 0x10
    NiPoint3 LastVisibleLocation;               // 0x1c
    NiPoint3 LastDetectedLocation;              // 0x28
    NiPoint3 DetectedEventLocation;             // 0x34
    AITimeStamp fLast360LOSTimeStamp;           // 0x40
    AITimeStamp fLastDetectedTimeStamp;         // 0x44
    AITimeStamp fDetectionRunTimeStamp;         // 0x48
    int DetectionLevel;                         // 0x4c
    uint32_t nDetectionType : 2;                // 0x50
    uint32_t bLOS : 1;
    uint32_t b360LOS : 1;
    uint32_t nLOSLocation : 3;
};

// src: PC_PDB_2019 (DetectionManager, 80 bytes; members used here only)
class DetectionManager
{
    friend class ActorKnowledge;
protected:
    void QueueDetectionRequest(ActorKnowledge* apActorKnowledge, AITimeStamp afTimeStamp);   // 0x140f60810
};

// The DetectionManager singleton (set by DetectionManager::Create 0x140f5fa80; bss, runtime-initialized)
extern DetectionManager* DAT_145ad4930;

// BSTArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator>::Add<DetectionListener*> (0x140f5e550)
uint32_t FUN_140f5e550(BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>* apArray, DetectionListener* apItem);

// The body of the game's kept copy Find<NiPointer<DetectionListener>,BSTArrayHeapAllocator,DetectionListener*> (0x140f5e850)
template <class T, class Allocator, class U>
uint32_t Find(const BSTArray<T, Allocator>& arArray, const U& arValue)
{
    uint32_t uiIndex = static_cast<uint32_t>(-1);
    for (uint32_t ui = 0; ui < arArray.size && uiIndex == static_cast<uint32_t>(-1); ++ui)
    {
        if (static_cast<const T*>(arArray.data)[ui] == arValue)
            uiIndex = ui;
    }
    return uiIndex;
}

// src: PC_PDB_2019 (ActorKnowledge : NiRefObject, 88 bytes)
class ActorKnowledge : public NiRefObject
{
public:
    void AddDetectionListener(DetectionListener* apListener, DETECTION_PRIORITY aePriority);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hOwner;                 // 0x10
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;                // 0x14
    int eFactionFightReaction;                                                      // 0x18
    AITimeStamp fShouldAttackTargetTimeStamp;                                       // 0x1c
    float fDamagePerSecond;                                                         // 0x20
    NiPointer<DetectionState> spDetectionState;                                     // 0x28
    BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator> ListenerArray;    // 0x30
    int iFlags;                                                                     // 0x48
    AITimeStamp fDetectionQueuedTimeStamp;                                          // 0x4c
    BSSpinLock Lock;                                                                // 0x50
};

// src: PC_PDB_2019 0x140f5d3b0
void ActorKnowledge::AddDetectionListener(DetectionListener* apListener, DETECTION_PRIORITY aePriority)
{
    apListener->DetectionListenerAdded(this);
    bool bUpdated = false;
    if (aePriority != DETECTION_PRIORITY_NONE)
    {
        DetectionState* pState = spDetectionState;
        if (pState)
        {
            NiPointer<DetectionState> spState(pState);
            const AITimeStamp kRunTime = spState->fDetectionRunTimeStamp;
            if (!(kRunTime.ElapsedTime() >= DAT_14379b4b0[aePriority].fUpdateWindow))
            {
                NiPointer<ActorKnowledge> spThis(this);
                aePriority = apListener->DetectionUpdated(spThis);
                bUpdated = true;
                if (aePriority == DETECTION_PRIORITY_NONE)
                {
                    apListener->DetectionListenerRemoved(this);
                    return;
                }
            }
        }
    }

    BSAutoLock<BSSpinLock> kLock(Lock);
    if (Find(ListenerArray, apListener) == static_cast<uint32_t>(-1))
        FUN_140f5e550(&ListenerArray, apListener);
    if (bUpdated)
        DAT_145ad4930->QueueDetectionRequest(this, AITimeStamp(DAT_145ac7a08 + DAT_14379b4b0[aePriority].fRequestDelay));
    else
        DAT_145ad4930->QueueDetectionRequest(this, DAT_145ac7a08);   // converted by AITimeStamp(float)
}
}   // namespace f4m_140f5d3b0

// @f4 0x140f5d6a0
namespace f4m_140f5d6a0 {
class ActorKnowledge {
public:
    virtual void Unk_00();
    virtual void DeleteThis();

    static void UpdateQueuedDetectionListeners();

protected:
    void UpdateDetectionListeners();

public:
    volatile long refCount;   // +0x08
};

struct KnowledgePtr_140f5d6a0 {
    void Release()
    {
        ActorKnowledge* object = ptr;
        if (object) {
            const long count = _InterlockedDecrement(&object->refCount);
            if (count == 0) {
                object->DeleteThis();
            }
        }
    }

    ActorKnowledge* ptr;
};

struct KnowledgeArray_140f5d6a0 {
    void Clear()
    {
        KnowledgePtr_140f5d6a0* items = data;
        if (items) {
            const uint32_t count = size;
            if (count) {
                size_t n = count;
                do {
                    items->Release();
                    ++items;
                } while (--n);
            }
            size = 0;
        }
    }

    KnowledgePtr_140f5d6a0* data;   // +0x00
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;                  // +0x10
};

extern BSSpinLock DAT_145ad48e8;
extern KnowledgeArray_140f5d6a0 DAT_145ad48f0;

// src: PC_PDB_2019 0x140f5d6a0
// Updates the detection listeners of every queued knowledge, then drops the queue, under the queue lock.
void ActorKnowledge::UpdateQueuedDetectionListeners()
{
    BSAutoLock<BSSpinLock> guard(DAT_145ad48e8);
    for (uint32_t i = 0; i < DAT_145ad48f0.size; ++i) {
        DAT_145ad48f0.data[i].ptr->UpdateDetectionListeners();
    }
    DAT_145ad48f0.Clear();
}
}   // namespace f4m_140f5d6a0

// @f4 0x140f5d8a0
namespace f4m_140f5d8a0 {
class Actor : public TESObjectREFR {};

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveFormID(const TESForm *apForm, unsigned aiUnusuedMetaDataArg);
  void SaveDataEndian(const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);
  template <class T> void SaveData(const T *apData, unsigned auiSize, unsigned aiUnusuedMetaDataArg = 0) {
    if (auiSize == sizeof(T)) {
      T value = *apData;
      unsigned end = uiBufferPosition + sizeof(T);
      if (end > uiBufferSize)
        ExpandBuffer(end);
      *reinterpret_cast<T *>(pBuffer + uiBufferPosition) = value;
      uiBufferPosition = end;
    } else {
      SaveDataEndian(apData, auiSize, sizeof(T), aiUnusuedMetaDataArg);
    }
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiBufferPosition;
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};
class BGSLoadGameBuffer;

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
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
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class AITimeStamp {
public:
  void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
  float fTime;
};

class DetectionState {
public:
  void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
  void IncRefCount();
  void DecRefCount();
};

class ActorKnowledge : public NiRefObject {
public:
  void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hOwner;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
  char pad18[0x28 - 0x18];
  NiPointer<DetectionState> spDetectionState;
  char pad30[0x48 - 0x30];
  int iFlags;
  AITimeStamp fDetectionQueuedTimeStamp;
};

// src: PC_PDB_2019 0x140f5d8a0
void ActorKnowledge::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
  {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor = hOwner;
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);
    apSaveGameBuffer->SaveFormID(spActor, 0);
  }
  {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor = hTarget;
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);
    apSaveGameBuffer->SaveFormID(spActor, 0);
  }
  apSaveGameBuffer->SaveData(&iFlags, sizeof(iFlags));
  fDetectionQueuedTimeStamp.SaveGame(apSaveGameBuffer);
  bool bdetectionState = spDetectionState != 0;
  apSaveGameBuffer->SaveData(&bdetectionState, sizeof(bdetectionState));
  if (bdetectionState)
    spDetectionState->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140f5d8a0

// @f4 0x140f5db00
namespace f4m_140f5db00 {
// src: reasoned name unknown; kept as the placeholder.
// Appends a counted reference to the object's array while holding its spin lock.

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);   // BSSpinLock::Lock

// Holds a spin lock for its lifetime.
struct AutoLock140f5db00
{
    AutoLock140f5db00(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~AutoLock140f5db00()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct RefObject140f5db00
{
    void* vtbl;
    long refCount;
};

// A counted pointer: taking a copy adds a reference.
struct Ptr140f5db00
{
    Ptr140f5db00(RefObject140f5db00* object) : object(object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }

    RefObject140f5db00* object;
};

// A BSTArray of counted pointers.
struct Array140f5db00
{
    void push_back(RefObject140f5db00* object)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(Ptr140f5db00));
        if (index != (uint32_t)-1)
            new (&((Ptr140f5db00*)allocator.data)[index]) Ptr140f5db00(object);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Owner140f5db00
{
    uint8_t unk00[0x30];
    Array140f5db00 items;
    uint8_t unk48[0x50 - 0x48];
    BSSpinLock lock;

    void FUN_140f5db00(RefObject140f5db00* object);
};

void Owner140f5db00::FUN_140f5db00(RefObject140f5db00* object)
{
    AutoLock140f5db00 guard(&lock);
    items.push_back(object);
}
}   // namespace f4m_140f5db00

// @f4 0x140f5de90
namespace f4m_140f5de90 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

enum FIGHT_REACTION
{
    FIGHT_REACTION_NEUTRAL = 0,
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Actor: a handle-reachable reference, its BSHandleRefObject at 0x20)
class Actor
{
public:
    FIGHT_REACTION CalculateFactionFightReaction(Actor* apTarget, bool abIgnoreCache) throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (ActorKnowledge, 88 bytes: hOwner at 0x10, hTarget at 0x14, eFactionFightReaction at 0x18)
class ActorKnowledge
{
protected:
    FIGHT_REACTION CalculateFightReaction();

public:
    char cKnowledgeData[0x10];
    BSPointerHandle<Actor> hOwner;          // 0x10
    BSPointerHandle<Actor> hTarget;         // 0x14
    FIGHT_REACTION eFactionFightReaction;   // 0x18
};

// Works out and keeps how the owner reacts to the target in a fight.
// src: PC_PDB_2019 0x140f5de90
FIGHT_REACTION ActorKnowledge::CalculateFightReaction()
{
    NiPointer<Actor> spowner;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hOwner, spowner);
    NiPointer<Actor> sptarget;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTarget, sptarget);
    eFactionFightReaction = (spowner && sptarget) ? spowner->CalculateFactionFightReaction(sptarget, false) : FIGHT_REACTION_NEUTRAL;
    return eFactionFightReaction;
}
}   // namespace f4m_140f5de90

// @f4 0x140f5df50
namespace f4m_140f5df50 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

enum FIGHT_REACTION
{
    FIGHT_REACTION_NEUTRAL = 0,
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Actor: a handle-reachable reference, its BSHandleRefObject at 0x20)
class Actor
{
public:
    FIGHT_REACTION CalculateFactionFightReaction(Actor* apTarget, bool abIgnoreCache) throw();
    float CalculateDamagePerSecond(Actor* apTarget) throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (ActorKnowledge, 88 bytes: hOwner at 0x10, hTarget at 0x14, eFactionFightReaction at 0x18)
class ActorKnowledge
{
protected:
    FIGHT_REACTION CalculateFightReaction();
    float CalculateDamagePerSecond();

public:
    char cKnowledgeData[0x10];
    BSPointerHandle<Actor> hOwner;          // 0x10
    BSPointerHandle<Actor> hTarget;         // 0x14
    FIGHT_REACTION eFactionFightReaction;   // 0x18
    float fShouldAttackTargetTimeStamp;     // 0x1c AITimeStamp
    float fDamagePerSecond;                 // 0x20
};

// Works out and keeps the owner's damage per second against the target (the lowest float without both actors).
// src: PC_PDB_2019 0x140f5df50
float ActorKnowledge::CalculateDamagePerSecond()
{
    NiPointer<Actor> spowner;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hOwner, spowner);
    NiPointer<Actor> sptarget;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTarget, sptarget);
    const float fDamage = (spowner && sptarget) ? spowner->CalculateDamagePerSecond(sptarget) : -FLT_MAX;
    fDamagePerSecond = fDamage;
    return fDamage;
}
}   // namespace f4m_140f5df50
