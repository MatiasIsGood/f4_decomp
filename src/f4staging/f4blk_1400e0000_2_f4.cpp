// src/f4staging/f4blk_1400e0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x1400e20c0
namespace f4m_1400e20c0 {
extern __declspec(thread) uint32_t DAT_146a8c6d4;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (((uint32_t)_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
    uint32_t GetHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }
};

class TESObjectCELL;
class TESObjectREFR;
class TESBoundObject;
class TESWorldSpace;
class NiNode;
class NiAVObject;
class QueuedReference;
class IOTask;
class NiPoint3;

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x8];
    uint32_t uiFormFlags;      // 10
    char pad14[0x4];
    uint8_t cInGameFormFlags;  // 18
    char pad19[0x7];
    bool IsDeleted() const { return (uiFormFlags >> 5) & 1; }
    bool IsDisabled() const { return (uiFormFlags >> 11) & 1; }
    bool HasChildRefs() const { uint8_t f = cInGameFormFlags >> 2; return (f & 1) && (f & 1); }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char pad30[0xb8 - 0x30];
    TESObjectCELL* pParentCell;     // b8
    char padc0[0x10];
    float kLocation[3];             // d0
    char paddc[4];
    TESBoundObject* pObjectReference; // e0
    char pade8[0x10a - 0xe8];
    uint8_t cLoadState;             // 10a

    bool GetVisibleDistant() const;
    bool Is3DCritical() const;
    void PostAttach(bool abQueuedAnimations);
    void AttachToParentRef3D();
    void AttachAllChildRef3D();
};

struct SmartPtr_14000ac90 {
    SmartPtr_14000ac90() : pObject(0) {}
    ~SmartPtr_14000ac90()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    SmartPtr_14000ac90& operator=(TESObjectREFR* apObject)
    {
        if (pObject != apObject) {
            TESObjectREFR* pold = pObject;
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    TESObjectREFR* operator->() const { return pObject; }
    operator TESObjectREFR*() const { return pObject; }
    TESObjectREFR* pObject;
};

struct BSHandleEntry {
    uint32_t uiBits;
    BSHandleRefObject* pPointer;
};
extern BSHandleEntry DAT_1438cd030[];

inline bool ResolveHandle_14000ac90(const unsigned int* apHandle, SmartPtr_14000ac90& arSmartPointer)
{
    const uint32_t uiHandle = *apHandle;
    if (uiHandle) {
        const uint32_t uiIndex = uiHandle & 0x1fffff;
        const uint32_t uiAge = uiHandle & 0x3e00000;
        BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
        arSmartPointer = static_cast<TESObjectREFR*>(rEntry.pPointer);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
            || arSmartPointer->GetHandleIndex() != uiIndex) {
            arSmartPointer = 0;
        }
    }
    else {
        arSmartPointer = 0;
    }
    return arSmartPointer.pObject != 0;
}

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& arOther) { this->uiHandle = arOther.uiHandle; }
};

class TESObjectCELL {
public:
    void LoadedVisibleDistantRef(TESObjectREFR* apRef);
    void DecQueuedRefCount();
    void DecCriticalQueuedRefCount();
    void DecQueuedDistantRefCount(TESObjectREFR* apRef);
};

class TES {
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);
    TESWorldSpace* GetWorldSpace() const;
    void AttachModel(TESObjectREFR* apRef, TESObjectCELL* apCell, QueuedReference* apQueued, bool abA, NiAVObject* apB);
};
extern TES* DAT_145aa4288;

class BGSLargeRefData {
public:
    static bool IsLargeRef(TESObjectREFR* apRef);
    static bool ShouldAttachLargeRef(TESObjectREFR* apRef);
};

class IOManager {
public:
    void AddPostProcessTask(IOTask* apTask);
};
extern IOManager* DAT_145fff088;

class ModelLoader {
public:
    class BoundObjectInfo {
    public:
        BoundObjectInfo(TESBoundObject* apObject, TESObjectREFR* apRef, bool abFlag);
        char data[0x18];
    };
    void RemoveReferenceFromMap(BSPointerHandle<TESObjectREFR> ahRef);
    void LoadAddonNodes(TESObjectREFR* apRef, NiNode* apNode);
};
extern ModelLoader* DAT_1458cee90;

uint32_t GetDesiredDegradeLevel(const NiPoint3& arPos, float afDist);

struct ModelEntry {
    char pad00[0xc];
    volatile uint32_t uiState;     // 0c
    bool IsReady() const { uint32_t t = uiState & 0x70000000; return t == 0x30000000 || t == 0x40000000; }
    char pad10[0x10];
    NiNode* pNode;        // 20
};

struct ModelHandle {
    ModelEntry* pEntry;
    char pad08[0x10];
};

class QueuedReference {
protected:
    void DoAttach3D();

public:

    char pad00[0xf];
    uint8_t cPriority;            // 0f
    char pad10[0x30];
    uint32_t uiMemContext;        // 40
    char pad44[0x44];
    int32_t iModelsCapacity;      // 88
    char pad8c[4];
    union {
        ModelHandle* pModelsHeap; // 90
        char cModelsLocal[0x30];
    };
    uint32_t uiModelsSize;        // c0
    char padc4[0xc];
    uint32_t uiModelIndex;        // d0
    char padd4[0x308 - 0xd4];
    BSPointerHandle<TESObjectREFR> hRef; // 308
    char pad30c[0x324 - 0x30c];
    bool bQueuedAnimations;       // 324
};

// src: PC_PDB_2019 0x1400e20c0
void QueuedReference::DoAttach3D()
{
    MemoryContextScope scope(uiMemContext);
    SmartPtr_14000ac90 spref;
    uint32_t handle = hRef.uiHandle;
    ResolveHandle_14000ac90(&handle, spref);
    if (spref) {
        uint32_t prio = cPriority;
        if (!(*(bool (**)(TESObjectREFR*, uint32_t*))(*(int64_t*)spref.pObject + 0x450))(spref, &prio)) {
            DAT_145fff088->AddPostProcessTask((IOTask*)this);
        }
        else {
            uint8_t& state = spref->cLoadState;
            if (state == 1 && !spref->IsDisabled() && !spref->IsDeleted()) {
                TESObjectCELL*& pcell = spref->pParentCell;
                if (DAT_145aa4288->IsCellLoaded(pcell, false)) {
                    uint32_t idx = uiModelIndex;
                    if (idx != 0xffffffff && uiModelsSize != 0) {
                        ModelHandle* models = (iModelsCapacity & 0x80000000) ? (ModelHandle*)cModelsLocal : pModelsHeap;
                        if (models[idx].pEntry != 0 && models[idx].pEntry->IsReady() && models[idx].pEntry->pNode != 0) {
                            uint32_t saved = DAT_146a8c6d4;
                            DAT_146a8c6d4 = GetDesiredDegradeLevel(*(const NiPoint3*)spref->kLocation, 0.0f);
                            ModelLoader::BoundObjectInfo info(spref->pObjectReference, spref, false);
                            DAT_1458cee90->LoadAddonNodes(spref, models[idx].pEntry->pNode);
                            DAT_146a8c6d4 = saved;
                        }
                    }
                    if ((*(int64_t (**)(TESObjectREFR*))(*(int64_t*)spref.pObject + 0x460))(spref) != 0 && BGSLargeRefData::IsLargeRef(spref) && BGSLargeRefData::ShouldAttachLargeRef(spref)) {
                        int64_t* p3d = (int64_t*)(*(uint64_t (**)(TESObjectREFR*))(*(int64_t*)spref.pObject + 0x460))(spref);
                        (*(void (**)(int64_t*, uint64_t))(*p3d + 0x168))(p3d, 0);
                    }
                    DAT_145aa4288->AttachModel(spref, pcell, this, false, 0);
                    spref->PostAttach(bQueuedAnimations);
                }
                if (pcell != 0) {
                    pcell->DecQueuedRefCount();
                    if (spref->Is3DCritical())
                        pcell->DecCriticalQueuedRefCount();
                    if (spref->GetVisibleDistant())
                        pcell->DecQueuedDistantRefCount(spref);
                }
                if ((*(int64_t (**)(TESObjectREFR*))(*(int64_t*)spref.pObject + 0x460))(spref) != 0 && spref->GetVisibleDistant() && DAT_145aa4288->GetWorldSpace() != 0 && pcell != 0) {
                    pcell->LoadedVisibleDistantRef(spref);
                }
                if (spref->HasChildRefs()) {
                    spref->AttachToParentRef3D();
                    spref->AttachAllChildRef3D();
                }
                state = 2;
                DAT_1458cee90->RemoveReferenceFromMap(hRef);
            }
            else {
                (*(void (**)(QueuedReference*))(*(int64_t*)this + 0x68))(this);
            }
        }
    }
}
}   // namespace f4m_1400e20c0

// @f4 0x1400e2410
namespace f4m_1400e2410 {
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

class TESObjectCELL;
class NiAVObject;
class BGSPrimitive;
class ExtraDataList {
public:
  BGSPrimitive *GetPrimitive() const;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual NiAVObject *Get3D() const;
  bool IsMarker() const;
  TESObjectCELL *GetParentCell() const { return parentCell; }
  ExtraDataList *GetExtraList() const { return pExtraList; }
  char pad30[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  char padc0[0xe0 - 0xc0];
  TESForm *pObjectReference;
  char pade8[0x100 - 0xe8];
  ExtraDataList *pExtraList;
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
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}


class TES {
public:
  bool IsCellLoaded(TESObjectCELL *apCell, bool abIgnorebuffered);
  bool CanAttach3D(TESObjectREFR *apRef);
};
extern TES *DAT_145aa4288;
extern TESObjectREFR *DAT_1459d6fd0;

class IOTask {
public:
  virtual ~IOTask();
};

class IOManager {
public:
  struct ProcessQueue {
    void Push(IOTask *apTask);
  };
  void AddPostProcessTask(IOTask *apTask);
};
extern IOManager *DAT_145fff088;

class BSTaskThread;
extern void FUN_141ca2240(BSTaskThread *self);

class BSTaskThread {
public:
  virtual ~BSTaskThread();
  char taskData[0x100 - 8];
  void SignalTask() { FUN_141ca2240(this); }
};

class BackgroundProcessThread : public BSTaskThread {
public:
  IOManager::ProcessQueue ProcessTaskQueue;
};

class ModelLoader {
public:
  char pad0[0x1300];
  BackgroundProcessThread *pBackgroundProcessThread;
};
extern ModelLoader *DAT_1458cee90;

class QueuedFile : public IOTask {
public:
  char fileData[0x88 - 8];
};

class QueuedModel : public QueuedFile {
public:
  struct ModelEntry {
    void *pModel;
    char data[16];
  };
  unsigned int uiModelCapacity;
  union {
    ModelEntry *pModels;
    ModelEntry ModelsLocal[2];
  };
  unsigned int uiModelCount;
  char pad0c4[0xd0 - 0xc4];
  unsigned int uiBaseModelIndex;
  const ModelEntry *GetModels() const { return uiModelCapacity & 0x80000000 ? ModelsLocal : pModels; }
};

class AttachDistant3DTask;

class QueuedReference : public QueuedModel {
public:
  char ProjectToLoadA[560];
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
  NiPointer<NiAVObject> spCloned3D;
  void *spAttachDistant3DTask;
  unsigned int WaitCount;
  bool bQueuedAnimations;
  bool bQueuedSwapTextures;

private:
  bool CreateAnimationGraph(const NiPointer<TESObjectREFR> &aspHolder);
  static void DoTaskFinishedWork(void *apThis);
};

// src: PC_PDB_2019 0x1400e2410
void QueuedReference::DoTaskFinishedWork(void *apThis) {
  QueuedReference *pThis = static_cast<QueuedReference *>(apThis);
  if (pThis && !_InterlockedDecrement(reinterpret_cast<long *>(&pThis->WaitCount))) {
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pThis->hRef, spref);
    if (spref && DAT_145aa4288->IsCellLoaded(spref->GetParentCell(), false)) {
      if (((pThis->uiBaseModelIndex != 0xffffffff && pThis->GetModels()[pThis->uiBaseModelIndex].pModel) ||
           spref->IsMarker() || spref->GetExtraList()->GetPrimitive() || spref->pObjectReference->cFormType == 0x25 ||
           spref->pObjectReference->cFormType == 0x35) &&
          spref != DAT_1459d6fd0 && DAT_145aa4288->CanAttach3D(spref) && !spref->TESObjectREFR::Get3D()) {
        BackgroundProcessThread *pThread = DAT_1458cee90->pBackgroundProcessThread;
        pThread->ProcessTaskQueue.Push(pThis);
        pThread->SignalTask();
      } else {
        pThis->CreateAnimationGraph(spref);
        DAT_145fff088->AddPostProcessTask(pThis);
      }
    }
  }
}
}   // namespace f4m_1400e2410

// @f4 0x1400e2830
namespace f4m_1400e2830 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable.
extern const void *DAT_142c49db8[];
extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
extern bool FUN_141b10d50(BSTArrayBase *, void *, unsigned, unsigned) throw();

class FixedLengthMemoryManagementPol;
template <class CharT, unsigned N, class Pol>
class BSStringT {
public:
    CharT Buffer[N];
    CharT *pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    ~BSStringT() {
        if (pString)
            pString = 0;
    }
    bool Set(const CharT *apString, size_t auiMaxLen) throw();
    const CharT *c_str() const { return pString ? pString : ""; }
    uint32_t GetLength() const { return sLen == 0xffff ? (uint32_t)strlen(pString) : sLen; }
};
template <unsigned N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {
};

class BSScrapArrayAllocator {
public:
    void *heap;
    void *data;
    unsigned capacity;
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate() throw();
};
struct ScrapFunctor {
    const void *const *vtable;
    BSScrapArrayAllocator *allocator;
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() throw() { FUN_141b10d00(this); }
    ~BSScrapArray() throw() {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    void DestructItems(uint32_t auiStart, uint32_t auiCount) throw() {
        T *first = static_cast<T *>(data) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i)
            first[i].~T();
    }
    void reserve(uint32_t auiCount) throw() {
        ScrapFunctor functor = {DAT_142c49db8, this};
        FUN_141b10d50(this, &functor, auiCount, sizeof(T));
    }
    T &operator[](uint32_t i) { return static_cast<T *>(data)[i]; }
};

class NiAVObject;
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    bool HasAnimationGraphManager() const throw();
};
class TESObjectREFRBase {
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual bool GetProjectsToLoad(const NiAVObject *ap3D, BSScrapArray<BSStaticStringT<260> > &arProjects) const;
    char pad08[0x48 - 8];
};
class TESObjectREFR : public TESObjectREFRBase, public IAnimationGraphManagerHolder {
};

class QueuedReference {
public:
    char pad000[0xd8];
    BSStaticStringT<260> ProjectToLoadA[2];

private:
    bool PopulateProjectToLoadArray(const TESObjectREFR &arRefr, const NiAVObject *ap3D);
};

// src: PC_PDB_2019 0x1400e2830
bool QueuedReference::PopulateProjectToLoadArray(const TESObjectREFR &arRefr, const NiAVObject *ap3D) {
    bool bResult = ProjectToLoadA[0].GetLength() != 0;
    if (!bResult && !arRefr.HasAnimationGraphManager()) {
        BSScrapArray<BSStaticStringT<260> > projectA;
        projectA.reserve(2);
        bResult = arRefr.GetProjectsToLoad(ap3D, projectA);
        uint32_t uiCount = projectA.size < 2 ? projectA.size : 2;
        for (uint32_t i = 0; i < uiCount; ++i)
            ProjectToLoadA[i].Set(projectA[i].c_str(), 0);
    }
    return bResult;
}
}   // namespace f4m_1400e2830
