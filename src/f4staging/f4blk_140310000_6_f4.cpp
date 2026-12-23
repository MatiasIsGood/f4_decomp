// src/f4staging/f4blk_140310000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x140316230
namespace f4m_140316230 {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    long uiRefCount;             // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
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
    NiPointer& operator=(const NiPointer& aspObject)
    {
        if (m_pObject != aspObject.m_pObject)
        {
            T* pOld = m_pObject;
            if (aspObject.m_pObject)
                aspObject.m_pObject->IncRefCount();
            m_pObject = aspObject.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class BSIntrusiveRefCounted
{
public:
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class BSAnimationGraphEvent;
class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    bool AddDependentManager(const BSTSmartPointer<BSAnimationGraphManager>& arspManager, bool abFirst);   // param name a guess
    bool RemoveDependentManager(const BSTSmartPointer<BSAnimationGraphManager>& arspManager);
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void UnknownVirtual08();   // placeholder, not used here
    virtual void UnknownVirtual10();   // placeholder, not used here
    virtual void UnknownVirtual18();   // placeholder, not used here
    virtual bool UnknownVirtual20(BSTSmartPointer<BSAnimationGraphManager>& arspGraphManager) const;

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arspGraphManager) const
    {
        return UnknownVirtual20(arspGraphManager);
    }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;      // +08
    unsigned int iFormFlags;           // +10
    unsigned int iFormID;              // +14
    unsigned short sInGameFormFlags;   // +18
    unsigned char cFormType;           // +1A
};

template <int IndexBits, int AgeBits>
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
public:
    BSPointerHandle(const Handle& ahHandle) : Handle(ahHandle) {}
};

extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;   // the null handle (real name unknown)

class Actor;

// Only the bases up to the one this function uses.
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
    BSPointerHandle<Actor> GetMarkerUser(unsigned int auiMarker, bool abCheckPackage) const;   // param names are guesses
};

class Actor : public TESObjectREFR
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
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
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<T>& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
    using NiPointer<T>::operator=;
};

class BSStringPool { public: struct Entry; };

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

class BGSAction;

class ActionInput
{
public:
    enum ACTIONPRIORITY : int;
    struct Data
    {
        Data(float afValue) : fValue(afValue) {}
        float fValue;   // name is a guess
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData);

public:
    NiPointer<TESObjectREFR> spRef;         // +08 name is a guess
    NiPointer<TESObjectREFR> spTargetRef;   // +10 name is a guess
    BGSAction* pAction;                     // +18 name is a guess
    ACTIONPRIORITY ePriority;               // +20 name is a guess
    Data data;                              // +24 name is a guess
};

class ActionOutput
{
public:
    ActionOutput() : uiUnknown10(0), pUnknown18(0), pUnknown20(0), uiUnknown28(0) {}

    BSFixedString strEvent;         // +00 name is a guess
    BSFixedString strSecondEvent;   // +08 name is a guess
    uint32_t uiUnknown10;           // meaning unknown
    void* pUnknown18;               // meaning unknown (zeroed as a pointer)
    void* pUnknown20;               // meaning unknown (zeroed as a pointer)
    uint32_t uiUnknown28;           // meaning unknown
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData)
        : ActionInput(aePriority, apRef, apAction, apTargetRef, aData), uiUnknown58(0)
    {
    }
    virtual ~BGSActionData() {}

    uint32_t uiUnknown58;   // meaning unknown
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData)
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aData)
    {
    }

    virtual bool DoIt();
};

extern BGSAction* DAT_1458e3560;   // the action sent to each other user (real name unknown)
extern BGSAction* DAT_1458e3528;   // the action sent to the lead user (real name unknown)

// The base classes below only place TESFurniture's fields at their real offsets (PC_PDB_2019 layouts of
// TESObjectACTI and TESBoundObject); the members of the small components are not used here.
class TESObject : public TESForm
{
};

namespace BGSMod
{
    namespace Template
    {
        class Template;

        class Items : public BaseFormComponent
        {
        public:
            BSTArray<Template*> Templates;   // +08 name is a guess
        };
    }
}

class BGSPreviewTransform : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
};

class BGSSoundTagComponent : public BaseFormComponent
{
};

class TESBoundObject : public TESObject
{
public:
    struct BOUND_DATA
    {
        uint64_t uiUnknown00;   // meaning unknown
        uint32_t uiUnknown08;   // meaning unknown
    };

    BOUND_DATA BoundData;                     // +20
    BGSMod::Template::Items ObjectTemplate;   // +30
    BGSPreviewTransform PreviewTransform;     // +50
    BGSSoundTagComponent SoundTagComponent;   // +60
};

class TESBoundAnimObject : public TESBoundObject
{
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
};

class TESModel : public BaseFormComponent
{
public:
    BSFixedString cModel;     // +08
    uint64_t uiUnknown10;     // meaning unknown
    uint64_t uiUnknown18;     // meaning unknown
    uint64_t uiUnknown20;     // meaning unknown
    uint32_t uiUnknown28;     // meaning unknown
};

class BGSModelMaterialSwap : public TESModel
{
public:
    uint64_t uiUnknown30;   // meaning unknown
    uint32_t uiUnknown38;   // meaning unknown
};

class TESMagicTargetForm
{
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
};

class BGSOpenCloseForm : public BaseFormComponent
{
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint32_t uiUnknown18;   // meaning unknown
};

class BGSPropertySheet : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
};

class BGSForcedLocRefType : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
};

class BGSNativeTerminalForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
};

class BGSNavmeshableObject
{
};

class BGSSoundDescriptorForm;
class TESWaterForm;

class TESObjectACTI : public TESBoundAnimObject,
                      public TESFullName,
                      public BGSModelMaterialSwap,
                      public TESMagicTargetForm,
                      public BGSDestructibleObjectForm,
                      public BGSOpenCloseForm,
                      public BGSKeywordForm,
                      public BGSPropertySheet,
                      public BGSForcedLocRefType,
                      public BGSNativeTerminalForm,
                      public BGSNavmeshableObject
{
public:
    BGSSoundDescriptorForm* pSoundLoop;       // +128
    BGSSoundDescriptorForm* pSoundActivate;   // +130
    TESWaterForm* pWaterForm;                 // +138
    unsigned short uiFlags;                   // +140
};

template <unsigned int N>
class BGSTypedKeywordValueArray
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint32_t uiUnknown08;   // meaning unknown
};

class BGSAttachParentArray : public BaseFormComponent, public BGSTypedKeywordValueArray<2>
{
};

struct WorkbenchData
{
    uint32_t uiUnknown00;   // meaning unknown
};

struct BSFurnitureMarker;

class TESFurniture : public TESObjectACTI
{
public:
    struct EntryPointData;

    void HandleMultiActorFurniture(TESObjectREFR& arFurnitureRef, TESObjectREFR& arInteractingRefr, bool abEntering) const;

    BSTArray<EntryPointData*> EntryPointDataArray;   // +148 (element type simplified)
    BGSAttachParentArray AttachParents;              // +160
    WorkbenchData WBData;                            // +178
    unsigned int iFurnFlags;                         // +17C
    TESForm* pAssociatedForm;                        // +180
    BSTArray<BSFurnitureMarker*> MarkersArray;       // +188 (element type simplified)
};

static_assert(sizeof(TESObjectACTI) == 0x148, "TESObjectACTI size");
static_assert(offsetof(TESFurniture, iFurnFlags) == 0x17c, "iFurnFlags offset");
static_assert(offsetof(TESFurniture, MarkersArray) == 0x188, "MarkersArray offset");

// src: PC_PDB_2019 0x140316230
void TESFurniture::HandleMultiActorFurniture(TESObjectREFR& arFurnitureRef, TESObjectREFR& arInteractingRefr, bool abEntering) const
{
    if (!((iFurnFlags >> 24) & 1))   // flag bit 24, name unknown: furniture shared by several actors
        return;

    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spleadRefr(DAT_1438cce04);
    BSTSmartPointer<BSAnimationGraphManager> spleadAnimGraphMgr;

    for (unsigned int i = 0; i < MarkersArray.size; ++i)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(arFurnitureRef.GetMarkerUser(i, true));
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(spactor ? spactor->GetHandle() : DAT_1438cce04);
        if (!spref && !abEntering)
            spref = &arInteractingRefr;
        if (spref)
        {
            if (!spleadRefr)
            {
                spleadRefr = spref;
                spref->GetAnimationGraphManager(spleadAnimGraphMgr);
            }
            else
            {
                BSTSmartPointer<BSAnimationGraphManager> spanimGraphMgr;
                if (spleadAnimGraphMgr && spref->GetAnimationGraphManager(spanimGraphMgr))
                {
                    if (abEntering)
                        spleadAnimGraphMgr->AddDependentManager(spanimGraphMgr, false);
                    else
                        spleadAnimGraphMgr->RemoveDependentManager(spanimGraphMgr);
                }
            }

            if (!abEntering && spref != &arInteractingRefr)
            {
                TESActionData actionData(ActionInput::ACTIONPRIORITY(2), spref, DAT_1458e3560, &arFurnitureRef, 0.0f);
                actionData.DoIt();
            }
        }
    }

    if (spleadRefr && abEntering)
    {
        TESActionData actionData(ActionInput::ACTIONPRIORITY(2), spleadRefr, DAT_1458e3528, &arFurnitureRef, 0.0f);
        actionData.DoIt();
    }
}
}   // namespace f4m_140316230

// @f4 0x1403165e0
namespace f4m_1403165e0 {
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long refCount;
};

template <class Event> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}

struct BSTSmartPointerIntrusiveRefCount;

class BSAnimationGraphManager;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    T *pOld = pObject;
    if (pOld && _InterlockedDecrement(&pOld->refCount) == 0)
      delete pOld;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
  T *pObject;
};

class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  long refCount;
  bool AddDependentManager(
      const BSTSmartPointer<BSAnimationGraphManager,
                            BSTSmartPointerIntrusiveRefCount> &aspGraphManager,
      bool abLinkChannelsC);
};

class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual bool NotifyAnimationGraphImpl(const void *arEventName);
  virtual void EventSuccessfullyProcessed();
  virtual void ModifyInitialAnimationState(bool abState);
  virtual bool GetAnimationGraphManagerImpl(
      BSTSmartPointer<BSAnimationGraphManager> &aspGraphManager) const;
  bool GetAnimationGraphManager(
      BSTSmartPointer<BSAnimationGraphManager> &aspGraphManager) const {
    return GetAnimationGraphManagerImpl(aspGraphManager);
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};

extern BSUntypedPointerHandle<21, 5> DAT_1438cce04;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
  BSPointerHandle() { uiHandle = DAT_1438cce04.uiHandle; }
  BSPointerHandle(const BSPointerHandle &arRhs) { uiHandle = arRhs.uiHandle; }
};

class Actor;

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder {
public:
  BSPointerHandle<Actor> GetMarkerUser(unsigned int aiMarkerIndex,
                                       bool abIgnoreReservations) const;
};

class Actor : public TESObjectREFR {};

template <class T> class NiPointer {
public:
  NiPointer() : pObject(0) {}
  ~NiPointer() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(const NiPointer &arRhs) {
    T *pOld = pObject;
    if (pOld != arRhs.pObject) {
      if (arRhs.pObject)
        arRhs.pObject->IncRefCount();
      pObject = arRhs.pObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  void Set(T *value) {
    T *old = pObject;
    if (old != value) {
      if (value)
        value->IncRefCount();
      pObject = value;
      if (old)
        old->DecRefCount();
    }
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
  T *pObject;
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) {
    if (aHandle.uiHandle) {
      unsigned index = aHandle.uiHandle & 0x1fffff;
      unsigned age = aHandle.uiHandle & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(spSmartPointerOut.pObject->refCount) >> 11) != index)
        spSmartPointerOut.Set(0);
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.pObject != 0;
  }
};

struct BSFurnitureMarker;

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  unsigned int size() const { return BSTArrayBase::size; }
};

class TESObjectACTI : public TESForm {
public:
  char actiData[0x148 - 0x20];
};

class TESFurniture : public TESObjectACTI {
public:
  char furnData[0x188 - 0x148];
  BSTArray<BSFurnitureMarker> MarkersArray;
  void HandleMultiActorFurnitureFullOnLoad(TESObjectREFR &arFurnitureRef) const;
};

__forceinline NiPointer<Actor>
ResolveActor(const BSPointerHandle<Actor> &aHandle) {
  NiPointer<Actor> spActor;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      aHandle, spActor);
  return spActor;
}

// src: PC_PDB_2019 0x1403165e0
void TESFurniture::HandleMultiActorFurnitureFullOnLoad(
    TESObjectREFR &arFurnitureRef) const {
  NiPointer<Actor> spleadRefr;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      BSPointerHandle<Actor>(), spleadRefr);
  BSTSmartPointer<BSAnimationGraphManager> spleadAnimGraphMgr;

  for (unsigned int i = 0; i < MarkersArray.size(); ++i) {
    NiPointer<Actor> spactor =
        ResolveActor(arFurnitureRef.GetMarkerUser(i, true));

    if (spactor) {
      if (!spleadRefr) {
        spleadRefr = spactor;
        spactor->GetAnimationGraphManager(spleadAnimGraphMgr);
      } else {
        BSTSmartPointer<BSAnimationGraphManager> spanimGraphMgr;
        if (spleadAnimGraphMgr &&
            spactor->GetAnimationGraphManager(spanimGraphMgr))
          spleadAnimGraphMgr->AddDependentManager(spanimGraphMgr, false);
      }
    }
  }
}
}   // namespace f4m_1403165e0

// @f4 0x140316780
namespace f4m_140316780 {
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long refCount;
};

template <class Event> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}

struct BSTSmartPointerIntrusiveRefCount;

class BSAnimationGraphManager;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    T *pOld = pObject;
    if (pOld && _InterlockedDecrement(&pOld->refCount) == 0)
      delete pOld;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
  T *pObject;
};

class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  long refCount;
  bool RemoveDependentManager(
      const BSTSmartPointer<BSAnimationGraphManager,
                            BSTSmartPointerIntrusiveRefCount> &aspGraphManager);
};

class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual bool NotifyAnimationGraphImpl(const void *arEventName);
  virtual void EventSuccessfullyProcessed();
  virtual void ModifyInitialAnimationState(bool abState);
  virtual bool GetAnimationGraphManagerImpl(
      BSTSmartPointer<BSAnimationGraphManager> &aspGraphManager) const;
  bool GetAnimationGraphManager(
      BSTSmartPointer<BSAnimationGraphManager> &aspGraphManager) const {
    return GetAnimationGraphManagerImpl(aspGraphManager);
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};

extern BSUntypedPointerHandle<21, 5> DAT_1438cce04;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
  BSPointerHandle() { uiHandle = DAT_1438cce04.uiHandle; }
  BSPointerHandle(const BSPointerHandle &arRhs) { uiHandle = arRhs.uiHandle; }
};

class Actor;

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder {
public:
  BSPointerHandle<Actor> GetMarkerUser(unsigned int aiMarkerIndex,
                                       bool abIgnoreReservations) const;
};

class Actor : public TESObjectREFR {};

template <class T> class NiPointer {
public:
  NiPointer() : pObject(0) {}
  ~NiPointer() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(const NiPointer &arRhs) {
    T *pOld = pObject;
    if (pOld != arRhs.pObject) {
      if (arRhs.pObject)
        arRhs.pObject->IncRefCount();
      pObject = arRhs.pObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  void Set(T *value) {
    T *old = pObject;
    if (old != value) {
      if (value)
        value->IncRefCount();
      pObject = value;
      if (old)
        old->DecRefCount();
    }
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
  T *pObject;
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) {
    if (aHandle.uiHandle) {
      unsigned index = aHandle.uiHandle & 0x1fffff;
      unsigned age = aHandle.uiHandle & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(spSmartPointerOut.pObject->refCount) >> 11) != index)
        spSmartPointerOut.Set(0);
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.pObject != 0;
  }
};

struct BSFurnitureMarker;

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  unsigned int size() const { return BSTArrayBase::size; }
};

class TESObjectACTI : public TESForm {
public:
  char actiData[0x148 - 0x20];
};

class TESFurniture : public TESObjectACTI {
public:
  char furnData[0x188 - 0x148];
  BSTArray<BSFurnitureMarker> MarkersArray;
  void HandleMultiActorFurnitureFullRevert(TESObjectREFR &arFurnitureRef) const;
};

__forceinline NiPointer<Actor>
ResolveActor(const BSPointerHandle<Actor> &aHandle) {
  NiPointer<Actor> spActor;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      aHandle, spActor);
  return spActor;
}

// src: PC_PDB_2019 0x140316780
void TESFurniture::HandleMultiActorFurnitureFullRevert(
    TESObjectREFR &arFurnitureRef) const {
  NiPointer<Actor> spleadRefr;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      BSPointerHandle<Actor>(), spleadRefr);
  BSTSmartPointer<BSAnimationGraphManager> spleadAnimGraphMgr;

  for (unsigned int i = 0; i < MarkersArray.size(); ++i) {
    NiPointer<Actor> spactor =
        ResolveActor(arFurnitureRef.GetMarkerUser(i, true));

    if (spactor) {
      if (!spleadRefr) {
        spleadRefr = spactor;
        spactor->GetAnimationGraphManager(spleadAnimGraphMgr);
      } else {
        BSTSmartPointer<BSAnimationGraphManager> spanimGraphMgr;
        if (spleadAnimGraphMgr &&
            spactor->GetAnimationGraphManager(spanimGraphMgr))
          spleadAnimGraphMgr->RemoveDependentManager(spanimGraphMgr);
      }
    }
  }
}
}   // namespace f4m_140316780

// @f4 0x140316b40
namespace f4m_140316b40 {
// TESFurniture::GetOrAddContainer (0x140316b40): the furniture's container, made and filed on first use.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

class TESContainer
{
public:
    TESContainer();

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    char cPad00[0x18];
};

class TESFurniture
{
public:
    TESContainer* GetOrAddContainer();
};

// the containers of furniture that hold items
extern BSTHashMap<TESFurniture*, TESContainer*> DAT_1436e33b8;

// src: PC_PDB_2019 0x140316b40
TESContainer* TESFurniture::GetOrAddContainer()
{
    TESContainer* pcont = 0;
    DAT_1436e33b8.GetValue(this, pcont);
    if (!pcont)
    {
        pcont = new TESContainer;
        DAT_1436e33b8.SetAt(this, pcont);
    }
    return pcont;
}
}   // namespace f4m_140316b40
