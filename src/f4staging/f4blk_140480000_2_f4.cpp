// src/f4staging/f4blk_140480000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "TESForm.h"
#include "NiPoint3.h"

// @f4 0x140482090
namespace f4m_140482090 {
class Actor;
class ExtraDataList;
class MemoryManager;
class TESObjectREFR;

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;
typedef BSSimpleList<ObjectRefHandle> ObjectRefHandleList;

extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *apInstanceBuffer,
                          unsigned *apuiInitFence) throw();
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize,
                           unsigned auiAlignment,
                           bool abAlignmentRequired) throw();
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem,
                          bool abAlignmentRequired) throw();
extern ObjectRefHandleList *FUN_14008c200(ExtraDataList *self) throw();
extern bool FUN_14008c080(const ExtraDataList *self) throw();
extern void FUN_1400b4c40(ObjectRefHandleList *self, void *apDeallocateFn,
                          void *apArg) throw();

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};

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
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class TESForm {
public:
  virtual ~TESForm();
  void *pSourceFiles;
  unsigned iFormFlags;
  unsigned iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
  char pad1b[5];
  bool IsDisabled() const { return (iFormFlags >> 11) & 1; }
  void SetDisabled(bool abDisabled) throw();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0x100 - 0x30];
  ExtraDataList *spExtraList;
  char pad108[0x110 - 0x108];
  void UpdateEnableStateChildrenFlagsRecursive();
};

class AIProcess {
public:
  char data[0xe8];
  AIProcess() throw();
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
  }
};

enum PROCESS_TYPE { PROCESS_TYPE_NONE = -1 };

class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x110];
  AIProcess *currentProcess;
  PROCESS_TYPE GetDesiredProcessLevel() const throw();
  bool ChangeProcessLevel(PROCESS_TYPE aeProcessLevel) throw();
};

static inline void DeleteNode(ObjectRefHandleList *apNode) {
  FUN_1400b4c40(apNode, 0, 0);
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  FUN_141b0f2e0(&DAT_1438cc980, apNode, false);
}

// src: PC_PDB_2019 0x140482090
void TESObjectREFR::UpdateEnableStateChildrenFlagsRecursive() {
  ObjectRefHandleList *pIter = FUN_14008c200(spExtraList);
  while (pIter && (pIter->m_pkNext || pIter->m_item.iBits)) {
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
        pIter->m_item, spref);
    if (spref) {
      bool bDisabled = IsDisabled();
      if (FUN_14008c080(spref->spExtraList))
        bDisabled = !bDisabled;
      if (spref->IsDisabled() != bDisabled) {
        spref->SetDisabled(bDisabled);
        if (!bDisabled) {
          Actor *pActor =
              spref->cFormType == 0x41 ? static_cast<Actor *>(spref.m_pObject) : 0;
          if (pActor && !pActor->currentProcess) {
            pActor->currentProcess = new AIProcess;
            pActor->ChangeProcessLevel(pActor->GetDesiredProcessLevel());
          }
        }
        spref->UpdateEnableStateChildrenFlagsRecursive();
      }
      pIter = pIter->m_pkNext;
    } else {
      ObjectRefHandleList *pNext = pIter->m_pkNext;
      if (pNext) {
        pIter->m_pkNext = pNext->m_pkNext;
        pIter->m_item = pNext->m_item;
        pNext->m_pkNext = 0;
        DeleteNode(pNext);
      } else {
        pIter->m_item.iBits = 0;
      }
    }
  }
}
}   // namespace f4m_140482090

// @f4 0x140482260
namespace f4m_140482260 {
class TESFileArray;
class TESObjectCELL;
class NiNode;
class NiRTTI;
class NiCamera;

class BSFixedString;
class bhkNPCollisionObject;
class hknpBSWorld;
class BGSInventoryList;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();

    unsigned int uiRefCount;  // +08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    // MSVC places the later-declared overload first: const IsNode at 0x18, IsNode at 0x20.
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
public:
    void Update(NiUpdateData& arData);
};

class NiNode : public NiAVObject
{
};

class BSFadeNode : public NiNode
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class TESForm
{
public:
    virtual ~TESForm();
    // Placeholders for TESForm virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual008(), UnknownVirtual010(), UnknownVirtual018(), UnknownVirtual020(), UnknownVirtual028(), UnknownVirtual030();
    virtual void UnknownVirtual038(), UnknownVirtual040(), UnknownVirtual048(), UnknownVirtual050(), UnknownVirtual058(), UnknownVirtual060();
    virtual void UnknownVirtual068(), UnknownVirtual070(), UnknownVirtual078(), UnknownVirtual080(), UnknownVirtual088(), UnknownVirtual090();
    virtual void UnknownVirtual098(), UnknownVirtual0A0(), UnknownVirtual0A8(), UnknownVirtual0B0(), UnknownVirtual0B8(), UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(), UnknownVirtual0D0(), UnknownVirtual0D8(), UnknownVirtual0E0(), UnknownVirtual0E8(), UnknownVirtual0F0();
    virtual void UnknownVirtual0F8(), UnknownVirtual100(), UnknownVirtual108(), UnknownVirtual110(), UnknownVirtual118(), UnknownVirtual120();
    virtual void UnknownVirtual128(), UnknownVirtual130(), UnknownVirtual138(), UnknownVirtual140(), UnknownVirtual148(), UnknownVirtual150();
    virtual void UnknownVirtual158(), UnknownVirtual160(), UnknownVirtual168(), UnknownVirtual170(), UnknownVirtual178(), UnknownVirtual180();
    virtual void UnknownVirtual188(), UnknownVirtual190(), UnknownVirtual198(), UnknownVirtual1A0(), UnknownVirtual1A8(), UnknownVirtual1B0();
    virtual void UnknownVirtual1B8(), UnknownVirtual1C0(), UnknownVirtual1C8(), UnknownVirtual1D0(), UnknownVirtual1D8(), UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(), UnknownVirtual1F0(), UnknownVirtual1F8(), UnknownVirtual200(), UnknownVirtual208(), UnknownVirtual210();
    virtual void UnknownVirtual218(), UnknownVirtual220(), UnknownVirtual228(), UnknownVirtual230(), UnknownVirtual238(), UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

struct OBJ_REFR
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
};

class LOADED_REF_DATA
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    float fUnknown18;       // meaning unknown
    float fUnknown1C;       // meaning unknown
    uint16_t usFlags;       // name is a guess
};

class TESObjectREFR;

class ExtraDataList
{
public:
    void GetAttachRef(NiPointer<TESObjectREFR>& arspAttachRef) const;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // Placeholders for TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual250(), UnknownVirtual258(), UnknownVirtual260(), UnknownVirtual268(), UnknownVirtual270(), UnknownVirtual278();
    virtual void UnknownVirtual280(), UnknownVirtual288(), UnknownVirtual290(), UnknownVirtual298(), UnknownVirtual2A0(), UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(), UnknownVirtual2B8(), UnknownVirtual2C0(), UnknownVirtual2C8(), UnknownVirtual2D0(), UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(), UnknownVirtual2E8(), UnknownVirtual2F0(), UnknownVirtual2F8(), UnknownVirtual300(), UnknownVirtual308();
    virtual void UnknownVirtual310(), UnknownVirtual318(), UnknownVirtual320(), UnknownVirtual328(), UnknownVirtual330(), UnknownVirtual338();
    virtual void UnknownVirtual340(), UnknownVirtual348(), UnknownVirtual350(), UnknownVirtual358(), UnknownVirtual360(), UnknownVirtual368();
    virtual void UnknownVirtual370(), UnknownVirtual378(), UnknownVirtual380(), UnknownVirtual388(), UnknownVirtual390(), UnknownVirtual398();
    virtual void UnknownVirtual3A0(), UnknownVirtual3A8(), UnknownVirtual3B0(), UnknownVirtual3B8(), UnknownVirtual3C0(), UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(), UnknownVirtual3D8(), UnknownVirtual3E0(), UnknownVirtual3E8(), UnknownVirtual3F0(), UnknownVirtual3F8();
    virtual void UnknownVirtual400(), UnknownVirtual408(), UnknownVirtual410(), UnknownVirtual418(), UnknownVirtual420(), UnknownVirtual428();
    virtual void UnknownVirtual430(), UnknownVirtual438(), UnknownVirtual440(), UnknownVirtual448(), UnknownVirtual450();
    // MSVC places the later-declared overload first: Get3D(bool) at 0x458, Get3D() at 0x460.
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abBackground) const;

    bool IsMarker() const;
    void UnregisterFromPrecomputedVisibility() const;
    void AttachToParentRef3D();

    TESObjectCELL* pParentCell;                     // +B8
    OBJ_REFR data;                                  // +C0
    LOADED_REF_DATA* pLoadedData;                   // +F0
    BGSInventoryList* pInventoryList;               // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;     // +100
    unsigned short usRefScale;                      // +108
    unsigned char eModelState;                      // +10A
    bool bPredestroyed;                             // +10B
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestScenegraph, bool abDeep);
};

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

namespace TESObjectREFR_ExtraDataNS
{
    void AttachToParentPhysics(NiAVObject* apChild, NiAVObject* apParent);
}

void ConfigureFadeNodeRange(BSFadeNode& arNode, float afRange, bool abIsLOD);

// Same-unit helpers in an anonymous namespace (pdb names in the comments); the map does not bind them.
void FUN_140483d80(TESObjectREFR* apAttachRef, NiNode* apAttachNode, TESObjectREFR* apParentRef);   // CreateAttachRefController
void FUN_140483650(TESObjectREFR* apAttachRef, NiNode* apAttachNode, TESObjectREFR* apParentRef, NiAVObject* apParent3D);   // AttachRef3DToParent3D
hknpBSWorld* FUN_141d7f860(bhkNPCollisionObject* apCollisionObject);   // bhkNPCollisionObject::AccessWorld
void FUN_141d6d890(hknpBSWorld* apWorld);   // marks the world for write
void FUN_141d6d8b0(hknpBSWorld* apWorld);   // unmarks the world for write
void FUN_141d6d8f0(hknpBSWorld* apWorld);   // unmarks the world for read

extern __declspec(thread) bool DAT_146a8d539;   // thread flag at TLS offset 0x1539: the world is already locked
extern const BSFixedString DAT_1458d4e90;       // name of the attach node; real symbol name unknown

extern SettingT<INISettingCollection> bUseAttachRefController;
extern SettingT<INIPrefSettingCollection> uGridsToLoad;

// src: PC_PDB_2019 0x140482260
void TESObjectREFR::AttachToParentRef3D()
{
    NiPointer<TESObjectREFR> spattach;
    spExtraList.pPtr->GetAttachRef(spattach);
    if (spattach && spattach->Get3D() && Get3D())
    {
        NiAVObject* pAttachObject = BSUtilities::GetObjectByName(spattach->Get3D(), DAT_1458d4e90, true, true);
        NiNode* pAttachNode = pAttachObject ? pAttachObject->IsNode() : 0;

        if (bUseAttachRefController.uValue.b)
        {
            FUN_140483d80(spattach, pAttachNode, this);
            bool bHasPhysics = pLoadedData ? (pLoadedData->usFlags & 1) != 0 : false;   // flag meaning is a guess
            if (bHasPhysics)
            {
                bhkNPCollisionObject* pCollisionObject = bhkUtilFunctions::FindFirstCollisionObject(Get3D());
                hknpBSWorld* pWorld = pCollisionObject ? FUN_141d7f860(pCollisionObject) : 0;
                int eMode = 1;
                if (!DAT_146a8d539)
                {
                    if (pWorld)
                        FUN_141d6d890(pWorld);
                }
                else
                {
                    pWorld = 0;
                    eMode = 2;
                }

                TESObjectREFR_ExtraDataNS::AttachToParentPhysics(spattach->Get3D(), Get3D());

                if (pWorld)
                {
                    if (eMode == 0)
                        FUN_141d6d8f0(pWorld);
                    else
                        FUN_141d6d8b0(pWorld);
                }
            }
        }
        else
        {
            FUN_140483650(spattach, pAttachNode, this, Get3D());
            NiAVObject* pAttach3D = spattach->Get3D();
            NiUpdateData ud;
            pAttach3D->Update(ud);
            ConfigureFadeNodeRange(*static_cast<BSFadeNode*>(pAttach3D), (float)uGridsToLoad.uValue.u, false);
            if (IsMarker() && spattach->pLoadedData)
                spattach->pLoadedData->usFlags |= 0x100;
            if (pLoadedData)
                pLoadedData->usFlags |= 0x2000;
            UnregisterFromPrecomputedVisibility();
        }
    }
}
}   // namespace f4m_140482260

// @f4 0x140482bb0
namespace f4m_140482bb0 {
class ExtraDataList;
class MemoryManager;
class TESObjectREFR;

template <int I, int J> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;
typedef BSSimpleList<ObjectRefHandle> ObjectRefHandleList;

class NiMatrix3 {
public:
  float entry[3][4];
  bool ToEulerAnglesXYZ(float &rfXAngle, float &rfYAngle, float &rfZAngle) const throw();
};
class NiAVObject {
public:
  char pad00[0x70];
  NiMatrix3 worldRotate;
  NiPoint3 worldTranslate;
};

struct LOADED_REF_DATA {
  char pad00[0x20];
  unsigned short usFlags0 : 8;
  unsigned short bChildMarkersUpdated : 1;
  bool GetChildMarkersUpdated() const { return bChildMarkersUpdated; }
};

extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *apInstanceBuffer, unsigned *apuiInitFence) throw();
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();
extern ObjectRefHandleList *FUN_14008c660(const ExtraDataList *self) throw();
extern void FUN_1400b4c40(ObjectRefHandleList *self, void *apDeallocateFn, void *apArg) throw();

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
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
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xf0 - 0x30];
  LOADED_REF_DATA *pLoadedData;
  void *pInventoryList;
  ExtraDataList *spExtraList;

  void UpdateChildMarkerPositions();
  bool GetChildMarkersUpdated() const {
    return pLoadedData ? pLoadedData->GetChildMarkersUpdated() : false;
  }
  bool IsMarker() const throw();
  void SetLocationOnReference(const NiPoint3 &arPoint) throw();
  void SetAngleOnReference(const NiPoint3 &arPoint) throw();
  NiAVObject *Get3D() const {
    typedef NiAVObject *(*Fn)(const TESObjectREFR *);
    return (*reinterpret_cast<Fn *const *>(this))[140](this);
  }
};

static inline void DeleteNode(ObjectRefHandleList *apNode) {
  FUN_1400b4c40(apNode, 0, 0);
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  FUN_141b0f2e0(&DAT_1438cc980, apNode, false);
}

// src: PC_PDB_2019 0x140482bb0
void TESObjectREFR::UpdateChildMarkerPositions() {
  if (!GetChildMarkersUpdated())
    return;
  bool bUpdated = false;
  ObjectRefHandleList *pIter = FUN_14008c660(spExtraList);
  if (pIter) {
    while (pIter && (pIter->m_pkNext || pIter->m_item.iBits)) {
      NiPointer<TESObjectREFR> spref;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
          pIter->m_item, spref);
      if (spref) {
        if (spref->IsMarker() && spref->Get3D()) {
          bUpdated = true;
          spref->SetLocationOnReference(spref->Get3D()->worldTranslate);
          NiPoint3 angle;
          spref->Get3D()->worldRotate.ToEulerAnglesXYZ(angle.x, angle.y, angle.z);
          spref->SetAngleOnReference(angle);
        }
        pIter = pIter->m_pkNext;
      } else {
        ObjectRefHandleList *pNext = pIter->m_pkNext;
        if (pNext) {
          pIter->m_pkNext = pNext->m_pkNext;
          pIter->m_item = pNext->m_item;
          pNext->m_pkNext = 0;
          DeleteNode(pNext);
        } else {
          pIter->m_item.iBits = 0;
        }
      }
    }
  }
  if (!bUpdated && pLoadedData)
    pLoadedData->bChildMarkersUpdated = false;
}
}   // namespace f4m_140482bb0

// @f4 0x140482f90
namespace f4m_140482f90 {
class Actor;
class BGSKeyword;
class HandleManager;
class TBO_InstanceData;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
protected:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCountAndHandle, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};

class TESForm {
protected:
    virtual ~TESForm();

private:
    uint8_t formData[0x18];
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESFurniture {
public:
    BGSKeyword* GetMarkerActorMustHaveKeyword(unsigned int aiIndex);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<Actor> GetMarkerUser(unsigned int aiIndex, bool) const;

    const IKeywordFormBase& GetKeywordForm() const { return keywordForm; }
    TESFurniture* GetFurniture() const { return pBaseObject; }

private:
    uint8_t precedingKeywordForm[0x20];
    IKeywordFormBase keywordForm;
    uint8_t precedingBaseObject[0x88];
    TESFurniture* pBaseObject;
};

class Actor : public TESObjectREFR {};

class ExtraReservedMarkers {
public:
    BSPointerHandle<Actor> GetMarkerReserver(unsigned int aiIndex) const;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface;

template <class T>
class NiPointer {
public:
    explicit NiPointer(const BSPointerHandle<T>& handle) : object(nullptr)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
    }
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }
    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace {

class CalculateFirstFreeMarkerFunctor {
public:
    BSContainer::ForEachResult operator()(unsigned int aiIndex);

private:
    Actor* pActor;
    TESObjectREFR* pFurnitureRef;
    uint32_t uiFirstFreeMarker;
    ExtraReservedMarkers* pReservedMarkers;
};

// src: PC_PDB_2019 0x140482f90
BSContainer::ForEachResult CalculateFirstFreeMarkerFunctor::operator()(unsigned int aiIndex)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    NiPointer<Actor> spuser(pFurnitureRef->GetMarkerUser(aiIndex, true));

    if (spuser.get()) {
        if (spuser.get() == pActor) {
            uiFirstFreeMarker = aiIndex;
            result = BSContainer::kStop;
        }
        return result;
    }

    if (pReservedMarkers) {
        __declspec(align(16)) NiPointer<Actor> spreserver(pReservedMarkers->GetMarkerReserver(aiIndex));
        if (spreserver.get()) {
            if (spreserver.get() == pActor) {
                uiFirstFreeMarker = aiIndex;
                result = BSContainer::kStop;
            }
            return result;
        }
    }

    if (pActor) {
        BGSKeyword* keyword = pFurnitureRef->GetFurniture()->GetMarkerActorMustHaveKeyword(aiIndex);
        if (keyword) {
            if (pActor->GetKeywordForm().HasKeyword(keyword, nullptr)) {
                result = BSContainer::kStop;
                uiFirstFreeMarker = aiIndex;
            }
        } else if (uiFirstFreeMarker == static_cast<uint32_t>(-1)) {
            uiFirstFreeMarker = aiIndex;
        }
    } else {
        result = BSContainer::kStop;
        uiFirstFreeMarker = aiIndex;
    }
    return result;
}

}
}   // namespace f4m_140482f90
