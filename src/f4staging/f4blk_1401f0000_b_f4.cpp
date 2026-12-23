// src/f4staging/f4blk_1401f0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1401fb0f0
namespace f4m_1401fb0f0 {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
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


// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// A BSTArray of event sinks on the heap allocator.
struct Unknown1401fb0f0SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
template <class T>
struct BSTEventSource {
    BSSpinLock lock;
    Unknown1401fb0f0SinkArray sinks;
    Unknown1401fb0f0SinkArray pendingRegisters;
    Unknown1401fb0f0SinkArray pendingUnregisters;
    int8_t notifying;
};

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class TESBoundObject;

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class Actor;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};

// src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    // src: f4decomp_symbols.json (TESObjectREFR::IsAshPile)
    static bool IsAshPile(const TESForm& arForm);

    Actor* AsActor();

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};



// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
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

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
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

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
};

// Form type 0x41 is an actor.
inline Actor* TESObjectREFR::AsActor()
{
    return formType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

// The extra data of a reference.  src: PC_PDB_2019 ExtraDataList
class ExtraDataList {
public:
    // src: f4decomp_symbols.json (ExtraDataList::GetAshPileRef)
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAshPileRef();
};

namespace Workshop {
Actor* GetAshpileActor(TESObjectREFR* apItem);
}

// The actor an ash pile was left by, if the item is an ash pile.
// src: PC_PDB_2019 0x1401fb0f0
Actor* Workshop::GetAshpileActor(TESObjectREFR* apItem)
{
    Actor* pActor = nullptr;
    if (apItem && TESObjectREFR::IsAshPile(*apItem)) {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ashpileRefHandle = apItem->spExtraList->GetAshPileRef();
        NiPointer<TESObjectREFR> spashpileRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ashpileRefHandle, spashpileRef);
        pActor = spashpileRef ? spashpileRef->AsActor() : nullptr;
    }
    return pActor;
}
}   // namespace f4m_1401fb0f0

// @f4 0x1401fb7d0
namespace f4m_1401fb7d0 {
struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockCount;
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        FUN_141b10930(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            FUN_141b10bf0(m_lock);
        }
    }
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj1fb7d0 {
    uint8_t unk00[0x100];
    Inner100* inner100;
};

extern void* DAT_1458dff40;
extern Obj1fb7d0* FUN_14008dc80(Inner100* inner, void* key, uint8_t flag);
extern void* FUN_140080680(void* sub, uint8_t key);
extern void* FUN_1401f7950(void* e, Obj1fb7d0* self);

// src: PC_PDB_2019 0x1401fb7d0
bool fn_1401fb7d0(Obj1fb7d0* self) {
    Obj1fb7d0* other = FUN_14008dc80(self->inner100, DAT_1458dff40, 1);
    if (other) {
        Inner100* inner = other->inner100;
        void* e;
        {
            ScopedReadLock guard(&inner->lock20);
            e = FUN_140080680(inner->sub8, 0xbf);
        }
        if (e && FUN_1401f7950(e, self)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1401fb7d0

// @f4 0x1401fbf00
namespace f4m_1401fbf00 {
class NiPoint3 {
public:
  float x, y, z;
  float SquaredLength() const { return x * x + y * y + z * z; }
};
class ExtraDataList {
public:
  bool GetBendableSplineInfo(float *, float *, NiPoint3 *, bool *) const;
};
class RefHandleBase {
public:
  virtual ~RefHandleBase();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    long count = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR {
public:
  char formData[0x20];
  RefHandleBase handle;
  char referenceState[0xd0];
  ExtraDataList *spExtraList;
  bool IsSpline() const;
};
struct ReferenceHandle;
extern bool FUN_14000ab60(ReferenceHandle &, TESObjectREFR *&);
template <class T> class NiPointer {
public:
  T *ptr;
  explicit NiPointer(T *retained) : ptr(retained) {}
  NiPointer(const NiPointer &p) : ptr(p.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->handle.refCount);
  }
  ~NiPointer() {
    if (ptr)
      ptr->handle.Release();
  }
};
struct ReferenceHandle {
  unsigned value;
  ReferenceHandle(const ReferenceHandle &other) : value(other.value) {}
};
inline NiPointer<TESObjectREFR> Resolve(ReferenceHandle &h) {
  TESObjectREFR *result = 0;
  FUN_14000ab60(h, result);
  return NiPointer<TESObjectREFR>(result);
}
extern bool FUN_1402009a0(ReferenceHandle, ReferenceHandle, unsigned);
extern bool DAT_1458df5ea;
extern unsigned char DAT_1458df5ee;
extern unsigned DAT_1458df5fc;
extern ReferenceHandle DAT_1458df96c, DAT_1458dfdb4, DAT_1458dfdb8;
extern float DAT_1436dbd20;
namespace Workshop {
// src: PC_PDB_2019 0x1401fbf00
bool IsSplineValid(const TESObjectREFR *apRefr) {
  DAT_1458df5ee = DAT_1458df5ea ? 3 : 1;
  if (apRefr && apRefr->IsSpline() && !DAT_1458df5ea) {
    const NiPointer<TESObjectREFR> &spcurrentItem = Resolve(DAT_1458df96c);
    bool current = spcurrentItem.ptr && spcurrentItem.ptr == apRefr &&
                   spcurrentItem.ptr->IsSpline();
    if (current && FUN_1402009a0(DAT_1458dfdb4, DAT_1458dfdb8, DAT_1458df5fc)) {
      DAT_1458df5ee = 8;
    } else {
      NiPoint3 pthalfExtents;
      apRefr->spExtraList->GetBendableSplineInfo(0, 0, &pthalfExtents, 0);
      float squaredLength = pthalfExtents.SquaredLength();
      if (4.0f * squaredLength > DAT_1436dbd20 * DAT_1436dbd20) {
        DAT_1458df5ee = 6;
      } else if (current) {
        NiPointer<TESObjectREFR> spfirstWireTarget = Resolve(DAT_1458dfdb4);
        NiPointer<TESObjectREFR> spwireTarget = Resolve(DAT_1458dfdb8);
        if (!spfirstWireTarget.ptr || spfirstWireTarget.ptr == spwireTarget.ptr)
          DAT_1458df5ee = 2;
      }
    }
  }
  return DAT_1458df5ee == 1;
}
} // namespace Workshop
}   // namespace f4m_1401fbf00
