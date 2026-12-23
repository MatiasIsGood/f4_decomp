// src/f4staging/f4blk_140110000_7_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>

// @f4 0x1401170b0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1401170b0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class ActorValue;
class BGSAddonNode;
class BGSCameraPathManager;
class BGSCreatedObjectManager;
class BGSStoryManager;
class BSLensFlareRenderData;
class ImageSpaceModifierInstance;
class NavMeshInfoMap;
class NavMeshObstacleManager;
class Sky;
class TaskQueueInterface;
class TESFile;
class TESIdleManager;
class TESObjectList;
class TESRegionDataManager;
class TESRegionList;

namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData,
                 unsigned int aInitialValue);
}

// The thread's memory context tag.
extern __declspec(thread) unsigned int DAT_146a8c9c0;

// Sets the memory context for a scope and puts the old one back after it.
struct MemoryContextScope {
  unsigned int uiPrevious;
  explicit MemoryContextScope(unsigned int auiContext)
      : uiPrevious(DAT_146a8c9c0) {
    DAT_146a8c9c0 = auiContext;
  }
  ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
};

// The script machine is used through its table alone here: the release in
// the listing calls slot 0 with no null test, which a delete expression
// would add.
struct IVirtualMachine {
  struct VTable {
    void *(*Delete)(IVirtualMachine *, unsigned int);
    void *pad[52];
    void *(*GetObjectBindPolicy)(IVirtualMachine *);
  };
  VTable *pVTable;
  volatile long iRefCount;
};

struct VirtualMachinePointer {
  IVirtualMachine *pMachine;
  VirtualMachinePointer(const VirtualMachinePointer &arOther) : pMachine(0) {
    if (arOther.pMachine) {
      pMachine = arOther.pMachine;
      _InterlockedIncrement(&pMachine->iRefCount);
    }
  }
  ~VirtualMachinePointer() {
    if (_InterlockedDecrement(&pMachine->iRefCount) == 0)
      pMachine->pVTable->Delete(pMachine, 1);
  }
  IVirtualMachine *operator->() const { return pMachine; }
};

struct GameVM {
  char pad[0xb0];
  VirtualMachinePointer spVM;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  void Reset() {
    T *pold = m_pObject;
    if (pold) {
      m_pObject = 0;
      pold->DecRefCount();
    }
  }
};

class ImageSpaceModifierInstance : public NiRefObject {};

class PlayerCharacter : public TESForm, public BSHandleRefObject {
public:
  void RemovePlayerMapMarker();
};

class TES {
public:
  char pad0[0xa0];
  BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listModifiers;
  char pad1[0x28];
  void *pPendingCell;
  void ClearAllCells(bool abBufferedonly, bool abDoNotSetInterior);
  void ClearTransitionCells();
  NavMeshInfoMap *GetNavMeshInfoMap();
  void SetNavMeshInfoMap(NavMeshInfoMap *apNavMeshInfoMap);
};

// The engine's primitive array (base pointer, capacity, used size, count of
// set entries, growth step).
template <class T> class NiTPrimitiveArray {
public:
  virtual ~NiTPrimitiveArray();
  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
  unsigned short GetSize() const { return m_usSize; }
  void SetSize(unsigned short usMaxSize);
  void RemoveAll() {
    for (unsigned short i = 0; i < m_usSize; i++)
      m_pBase[i] = T(0);
    m_usSize = 0;
    m_usESize = 0;
  }
};

extern void FUN_141b3d920(void *pvMem); // releases an array block

template <class T>
inline void NiTPrimitiveArray<T>::SetSize(unsigned short usMaxSize) {
  if (usMaxSize == m_usMaxSize)
    return;
  unsigned short i;
  if (usMaxSize < m_usSize) {
    for (i = usMaxSize; i < m_usSize; i++) {
      if (m_pBase[i] != T(0)) {
        m_pBase[i] = T(0);
        m_usESize--;
      }
    }
    m_usSize = usMaxSize;
  }
  T *pSaveBase = m_pBase;
  m_usMaxSize = usMaxSize;
  m_pBase = 0;
  FUN_141b3d920(pSaveBase);
}

template <class T>
class FormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *begin() { return !size ? 0 : static_cast<T *>(data); }
  T *end() { return !size ? 0 : static_cast<T *>(data) + size; }
  T &operator[](unsigned int i) { return static_cast<T *>(data)[i]; }
  void clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned int i) { return static_cast<T *>(data)[i]; }
  void Add(const T &arValue) {
    unsigned int i;
    {
      BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
      i = AddUninitialized(functor, capacity, sizeof(T));
    }
    if (i != ~0u)
      new (&(*this)[i]) T(arValue);
  }
};

// The scatter table that maps form IDs to forms.
class FormMap {
public:
  struct Entry {
    unsigned int key;
    TESForm *value;
    Entry *next;
  };
  struct iterator {
    Entry *pEntry;
    Entry *pEnd;
    iterator() : pEntry(0), pEnd(0) {}
    bool IsFree() const { return pEntry < pEnd && !pEntry->next; }
    void SkipFree() {
      while (IsFree())
        ++pEntry;
    }
    iterator &operator++() {
      do
        ++pEntry;
      while (IsFree());
      return *this;
    }
    bool operator!=(const iterator &arOther) const {
      return pEntry != arOther.pEntry;
    }
  };
  void *pPolicy;
  unsigned int uiTraits;
  unsigned int uiCapacity;
  unsigned int uiFreeCount;
  unsigned int uiLastFree;
  Entry *pSentinel;
  void *pAllocator;
  Entry *pEntries;

  iterator begin() {
    iterator it;
    if (pEntries) {
      it.pEntry = pEntries;
      it.pEnd = pEntries + uiCapacity;
      it.SkipFree();
    }
    return it;
  }
  iterator end() {
    iterator it;
    it.pEntry = pEntries ? pEntries + uiCapacity : 0;
    return it;
  }
  // Frees the entry under the iterator and leaves the iterator on the next
  // used one. An entry with a successor takes the successor's place.
  // __forceinline: the game expands the removal inside the loop; without it
  // the compiler keeps it as a call.
  __forceinline void erase(iterator &arIt) {
    Entry *pentry = arIt.pEntry;
    if (pentry) {
      Entry *pnext = pentry->next;
      if (pnext) {
        Entry *pfreed;
        if (pnext == pSentinel) {
          unsigned int hash;
          BSCRC32::GenerateCRC(hash, pentry->key, 0);
          Entry *pprev = &pEntries[hash & (uiCapacity - 1)];
          if (pprev != pentry) {
            while (pprev->next != pentry)
              pprev = pprev->next;
            pprev->next = pSentinel;
          }
          pfreed = pentry;
          ++arIt.pEntry;
        } else {
          pentry->key = pnext->key;
          pentry->value = pnext->value;
          pentry->next = pnext->next;
          pfreed = pnext;
          if (pnext < pentry)
            ++arIt.pEntry;
        }
        pfreed->next = 0;
        ++uiFreeCount;
      }
      arIt.SkipFree();
    }
  }
};

// Forms of type 98 keep a "created in game" bit at the top of this word.
class TemporaryFlagForm : public TESForm {
public:
  char pad[0x14c];
  unsigned int uiOtherFlags : 31;
  unsigned int bTemporary : 1;
};

class BGSDefaultObjectManager : public TESForm {
public:
  void ClearAllData();
};

// Managers reached through their ninth virtual function here.
class NavMeshObstacleCoverManager {
public:
  virtual void V0();
  virtual void V1();
  virtual void V2();
  virtual void V3();
  virtual void V4();
  virtual void V5();
  virtual void V6();
  virtual void V7();
  virtual void ClearData();
};
class BGSObjectVisibilityManager {
public:
  virtual void V0();
  virtual void V1();
  virtual void V2();
  virtual void V3();
  virtual void V4();
  virtual void V5();
  virtual void V6();
  virtual void V7();
  virtual void ClearData();
};

class ProjectileManager;
class MultiCellVisibilityData;

struct MainState {
  char pad[0x26];
  bool bKeepCreatedObjects;
  char pad1[2];
  bool bKeepIdleForms;
};

struct DestroyedOnClear {
  virtual ~DestroyedOnClear();
};

struct NamedEntry {
  char pad[0x20];
  void *pCached;
};

struct TESFileCollection {
  FormArray<TESFile *> files;
  FormArray<TESFile *> smallFiles;
};

class TESDataHandler {
public:
  char eventSource[0x60];
  TESObjectList *pObjectList;
  FormArray<TESForm *> pFormArrayA[159];
  TESRegionList *pRegionList;
  NiTPrimitiveArray<TESForm *> arrayInteriorCells;
  NiTPrimitiveArray<BGSAddonNode *> arrayAddonNodes;
  char listBadForms[0x18];
  unsigned int iNextID;
  TESFile *pActiveFile;
  BSSimpleList<TESFile *> listFiles;
  TESFileCollection CompiledFileCollection;
  FormArray<unsigned int> ReleasedFormIDArray;
  bool bMasterSave;
  bool bBlockSave;
  bool bSaveLoadGame;
  bool bAutoSaving;
  bool bExportingPlugin;
  bool bClearingData;
  bool bHasDesiredFiles;
  bool bCheckingModels;
  bool bLoadingFiles;
  bool bDontRemoveIDs;
  unsigned char ucGameSettingsLoadState;
  TESRegionDataManager *pRegionDataManager;

  bool ClearData();
  void ClearBarterContainer();
  void CleanUpBadForms();
};

extern void FUN_1426e37c0(void *self); // clears the disk-loaded bound info
extern void FUN_140d58160(TaskQueueInterface *self); // flushes the queues
extern void FUN_14010caf0(void *self, void *apDeallocateFn, void *apArg);
extern void FUN_1427adfb0(MultiCellVisibilityData *self);
extern void FUN_140d245d0(); // deferred deleter: delete all
extern void FUN_1405dd3f0(); // quest: destroy the alias test character
extern void FUN_1405dd490(); // quest: clear conditional alias state
extern void FUN_1405c00e0(); // actor base: free the default
extern void FUN_1404c4100(); // texture set: clear the null set
extern BGSDefaultObjectManager &FUN_14006b2a0();
extern void FUN_140fc9740(ProjectileManager *self);
extern void FUN_141ba5b50(bool abTryLock); // object garbage: clear all
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;
extern void FUN_140127fd0(const ObjectRefHandle &aHandle); // destroys it
extern void FUN_140127920(); // clears the relationship map
extern void FUN_140d13a60(BGSCreatedObjectManager *self); // its destructor
extern void FUN_140d13b00(BGSCreatedObjectManager *self); // clears its data
extern void FUN_140381f00(); // location: release the static data
extern Sky *FUN_140128cb0();
extern void FUN_140651ae0(Sky *self); // resets the weather
extern void FUN_1402925f0(TESRegionList *self); // clears the list
extern void FUN_140756d80(NavMeshObstacleManager *self); // clears obstacles
extern NavMeshObstacleCoverManager &FUN_14012adf0();
extern BGSObjectVisibilityManager &FUN_14012ad40();
extern void FUN_1405aa8a0(TESIdleManager *self); // root idle arrays and forms
extern void FUN_1405aa690(TESIdleManager *self); // root idle arrays
extern void FUN_1404a20e0(BGSCameraPathManager *self);
extern void FUN_140072b60(); // effect settings: reset
extern ActorValue &FUN_14006b1f0();
extern void FUN_14069efc0(ActorValue *self); // frees the actor values
extern void FUN_1407ef300(BGSStoryManager *self); // clears its data
extern void FUN_1401395b0(); // destructible data: release the static data
extern void FUN_140329740(); // activator: clear static data
extern void FUN_1405b75e0(); // actor base: clear static data
extern void FUN_1405690b0(); // keyword: clear the typed arrays
extern void FUN_140127a00(BSLensFlareRenderData *self); // clears textures
extern void FUN_140133420(TESFile *self); // leaves the owned-ID map
extern void FUN_140130530(TESFile *self); // clears the compile index
extern void FUN_141c9cd40(); // material cache: clear
extern void FUN_140159ac0(); // full names: clear the sparse ones

extern GameVM *DAT_1458d3308;
extern bool DAT_1437905d8;
extern TaskQueueInterface *DAT_145ac64f0;
extern TES *DAT_145aa4288;
extern MultiCellVisibilityData *DAT_1458d0aa8;
extern NiPointer<PlayerCharacter> DAT_145aa4388;
extern ObjectRefHandle DAT_145aa4390; // the player's handle
extern void *DAT_1459d6470;
extern void *DAT_1459d9690;
extern FormArray<NamedEntry *> *DAT_1458e2e78;
extern ProjectileManager *DAT_1458d32f0;
extern DestroyedOnClear *DAT_1458d3300;
extern MainState *DAT_145aa4278;
extern BGSCreatedObjectManager *DAT_1458d0788;
extern NavMeshObstacleManager *DAT_1458d0af8;
extern TESIdleManager *DAT_1458d0aa0;
extern BGSCameraPathManager *DAT_1459d9850;
extern BGSStoryManager *DAT_1458d32f8;
extern BSLensFlareRenderData *DAT_146722bd0;
extern FormMap *DAT_1458d36c8;
extern void *DAT_1459d9a50;
// Cached default forms, cleared one by one in the listing's order.
extern void *DAT_1459d6ee8;
extern void *DAT_1459d6ef0;
extern void *DAT_1459d6ef8;
extern void *DAT_1459d6f00;
extern void *DAT_1459d6f08;
extern void *DAT_1459d6f10;
extern void *DAT_1459d6f18;
extern void *DAT_1459d6f20;
extern void *DAT_1459d6f30;
extern void *DAT_1459d6f38;
extern void *DAT_1459d6f40;
extern void *DAT_1459d6f48;
extern void *DAT_1459d6f50;
extern void *DAT_1459d6f58;
extern void *DAT_1459d6f60;
extern void *DAT_1459d6f68;
extern void *DAT_1459d6f98;
extern void *DAT_1459d6fa0;
extern void *DAT_1459d6fb0;
extern void *DAT_1459d6fc8;

bool TESDataHandler::ClearData() {
  MemoryContextScope scope(0x62);
  bClearingData = true;
  {
    MemoryContextScope vmScope(0x12);
    VirtualMachinePointer spVM(DAT_1458d3308->spVM);
    FUN_1426e37c0(spVM->pVTable->GetObjectBindPolicy(spVM.pMachine));
  }
  bool bsaved = DAT_1437905d8;
  FUN_140d58160(DAT_145ac64f0);
  DAT_1437905d8 = false;
  ClearBarterContainer();
  CleanUpBadForms();
  {
    MemoryContextScope tesScope(0x56);
    DAT_145aa4288->ClearAllCells(false, false);
    DAT_145aa4288->pPendingCell = 0;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > &list =
        DAT_145aa4288->listModifiers;
    while (list.m_pkNext) {
      BSSimpleList<NiPointer<ImageSpaceModifierInstance> > *pnext =
          list.m_pkNext->m_pkNext;
      list.m_pkNext->m_pkNext = 0;
      BSSimpleList<NiPointer<ImageSpaceModifierInstance> > *pnode =
          list.m_pkNext;
      if (pnode) {
        FUN_14010caf0(pnode, 0, 0);
        pnode->m_item.~NiPointer<ImageSpaceModifierInstance>();
        MemoryManager::Instance().Deallocate(pnode, false);
      }
      list.m_pkNext = pnext;
    }
    list.m_item.Reset();
    DAT_145aa4288->ClearTransitionCells();
    if (DAT_1458d0aa8)
      FUN_1427adfb0(DAT_1458d0aa8);
  }
  FUN_140d245d0();
  DAT_145aa4388.m_pObject->RemovePlayerMapMarker();
  FUN_1405dd3f0();
  FUN_1405dd490();
  FUN_1405c00e0();
  FUN_1404c4100();
  DAT_1459d6470 = 0;
  DAT_1459d9690 = 0;

  int icellCount = arrayInteriorCells.GetSize();
  for (int i = 0; i < icellCount; i++)
    delete arrayInteriorCells.m_pBase[i];
  arrayInteriorCells.SetSize(0);

  FormArray<TESForm *> &cells = pFormArrayA[74];
  {
    // The listing keeps a copy of this iterator in memory, written once
    // before the loop and once after it. A reference to the iterator gives
    // that copy, and starting it from a plain pointer keeps it to those two
    // writes, which is what puts its slot above the saved context pointer.
    TESForm **pfirst = cells.begin();
    TESForm **it = pfirst;
    TESForm **const &rit = it;
    for (TESForm **pend = cells.end(); rit != pend; ++it)
      delete *it;
  }
  cells.clear();

  FUN_14006b2a0().InitializeData();
  if (DAT_1458e2e78) {
    for (unsigned int i = 0; i < DAT_1458e2e78->size; i++)
      (*DAT_1458e2e78)[i]->pCached = 0;
  }
  if (DAT_1458d32f0)
    FUN_140fc9740(DAT_1458d32f0);
  FUN_140d245d0();
  FUN_141ba5b50(false);
  if (DAT_1458d3300) {
    DAT_1458d3300->~DestroyedOnClear();
    DAT_1458d3300 = 0;
  }
  FUN_140127fd0(ObjectRefHandle(DAT_145aa4390));
  DAT_145aa4388.Reset();
  if (!DAT_145aa4278->bKeepCreatedObjects) {
    if (DAT_1458d0788) {
      FUN_140d13a60(DAT_1458d0788);
      DAT_1458d0788 = 0;
    }
  } else {
    FUN_140127920();
    FUN_140d13b00(DAT_1458d0788);
  }
  FUN_140381f00();
  arrayAddonNodes.RemoveAll();
  FUN_140651ae0(FUN_140128cb0());
  FUN_1402925f0(pRegionList);
  if (DAT_1458d0af8)
    FUN_140756d80(DAT_1458d0af8);
  FUN_14012adf0().ClearData();
  FUN_14012ad40().ClearData();
  if (DAT_145aa4288->GetNavMeshInfoMap())
    DAT_145aa4288->SetNavMeshInfoMap(0);
  if (DAT_145aa4278 && DAT_145aa4278->bKeepIdleForms)
    FUN_1405aa8a0(DAT_1458d0aa0);
  else
    FUN_1405aa690(DAT_1458d0aa0);
  FUN_1404a20e0(DAT_1459d9850);
  FUN_140072b60();
  FUN_14069efc0(&FUN_14006b1f0());
  FUN_1407ef300(DAT_1458d32f8);
  FUN_1401395b0();
  FUN_14006b2a0().ClearAllData();
  FUN_140329740();
  FUN_1405b75e0();
  FUN_1405690b0();
  if (DAT_146722bd0) {
    FUN_140127a00(DAT_146722bd0);
    DAT_146722bd0 = 0;
  }

  for (int itype = 0; itype < 159; itype++) {
    FormArray<TESForm *> &forms = pFormArrayA[itype];
    switch (itype) {
    case 3:
    case 21:
    case 61:
    case 78:
    case 111:
    case 119:
    case 126:
      if (forms.size)
        forms.clear();
      break;
    case 98:
      if (pFormArrayA[98].size) {
        for (unsigned int i = 0; i < pFormArrayA[98].size; i++) {
          TESForm *&rpform = pFormArrayA[98][i];
          if (rpform &&
              static_cast<bool>(
                  static_cast<TemporaryFlagForm *>(rpform)->bTemporary))
            rpform = 0;
        }
        FormArray<TESForm *> &temporary = pFormArrayA[98];
        for (TESForm **it = temporary.begin(), **pend = temporary.end();
             it != pend; ++it)
          delete *it;
        temporary.clear();
      }
    default:
      if (forms.size) {
        TESForm **it = forms.begin();
        for (TESForm **pend = it + forms.size; it != pend; ++it)
          delete *it;
        forms.clear();
      }
      break;
    }
  }

  if (DAT_1458d36c8) {
    BSScrapArray<TESForm *> clearformsA;
    TESForm *pform = 0;
    FormMap::iterator it = DAT_1458d36c8->begin();
    for (;;) {
      // The map pointer is read once per pass, as the listing does.
      FormMap *pmap = DAT_1458d36c8;
      if (!(it != pmap->end()))
        break;
      if (it.pEntry)
        pform = it.pEntry->value;
      if (pform) {
        pmap->erase(it);
        switch (pform->cFormType) {
        case 3:
        case 110:
        case 111:
        case 154:
        case 158:
          clearformsA.Add(pform);
          break;
        case 98:
          if (static_cast<bool>(
                  static_cast<TemporaryFlagForm *>(pform)->bTemporary)) {
            pform->SetFormEditorID(0);
            clearformsA.Add(pform);
          }
          break;
        }
      } else
        ++it;
    }
    for (unsigned int i = 0; i < clearformsA.size; i++) {
      TESForm *pclear = clearformsA[i];
      pclear->SourceFiles.pArray = 0;
      pclear->SetFormID(0, true);
    }
  }

  TESFileCollection &collection = CompiledFileCollection;
  for (TESFile **it = collection.files.begin(),
               **pend = collection.files.end();
       it != pend; ++it) {
    TESFile *pfile = *it;
    if (pfile) {
      FUN_140133420(pfile);
      FUN_140130530(pfile);
    }
  }
  for (TESFile **it = collection.smallFiles.begin(),
               **pend = collection.smallFiles.end();
       it != pend; ++it) {
    TESFile *pfile = *it;
    if (pfile) {
      FUN_140133420(pfile);
      FUN_140130530(pfile);
    }
  }
  collection.files.clear();
  collection.smallFiles.clear();
  if (!bSaveLoadGame && pActiveFile)
    iNextID = 0x800;
  FUN_141c9cd40();
  FUN_140159ac0();
  DAT_146a8c9c0 = 0x4b;
  DAT_1459d9a50 = 0;
  FUN_140756d80(DAT_1458d0af8);
  DAT_1459d6ee8 = 0;
  DAT_1437905d8 = bsaved;
  DAT_1459d6f30 = 0;
  DAT_1459d6ef0 = 0;
  DAT_1459d6ef8 = 0;
  DAT_1459d6f00 = 0;
  DAT_1459d6f08 = 0;
  DAT_1459d6f10 = 0;
  DAT_1459d6f18 = 0;
  DAT_1459d6f20 = 0;
  DAT_1459d6f38 = 0;
  DAT_1459d6f40 = 0;
  DAT_1459d6f48 = 0;
  DAT_1459d6f50 = 0;
  DAT_1459d6f58 = 0;
  DAT_1459d6f60 = 0;
  DAT_1459d6f68 = 0;
  DAT_1459d6f98 = 0;
  DAT_1459d6fa0 = 0;
  DAT_1459d6fb0 = 0;
  DAT_1459d6fc8 = 0;
  bClearingData = false;
  return true;
}
}   // namespace f4m_1401170b0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
