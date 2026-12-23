// src/f4staging/f4blk_1403c0000_4_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1403c47f0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1403c47f0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESObjectCELL;
class TESWorldSpace;
class BGSLocation;
class BGSEncounterZone;

class BSMultiBoundNode;
static inline bool TestFlag(const TESForm *form, unsigned bit) {
  return ((form->iFormFlags >> bit) & 1) != 0;
}
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(const NiPointer &rhs) : ptr(rhs.ptr) { Acquire(ptr); }
  void Acquire(T *value) {
    if (value)
      value->IncRefCount();
    ptr = value;
  }
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
};

// The handle travels by address even as a by-value argument.
struct Handle : BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> {
  Handle() {}
  explicit Handle(unsigned value) { iBits = value; }
  Handle(const Handle &rhs) { iBits = rhs.iBits; }
};

extern unsigned DAT_1438cce04;
extern Handle FUN_14000a8a0(TESObjectREFR *);
// GetHandle takes its return slot after the reference and returns its address.
extern Handle *FUN_140411410(TESObjectREFR *, Handle *);
static inline Handle MakeHandle(TESObjectREFR *ref) {
  if (ref && !(ref->m_uiRefCount & 0x3ff))
    return Handle(DAT_1438cce04);
  return FUN_14000a8a0(ref);
}
// GetMasterRoom also returns its handle through a slot in the second argument.
extern Handle *FUN_1400919e0(ExtraDataList *, Handle *);
extern TESBoundObject *DAT_1459d6ef0, *DAT_1459d6f00;
static inline void *Allocate(size_t bytes) {
  return MemoryManager::Instance().Allocate(bytes, 0, false);
}
struct HandleNode : BSSimpleList<Handle> {
  HandleNode(const Handle &h) {
    m_item = h;
    // Q14: Naming the link keeps its initialization after the handle copy.
    BSSimpleList<Handle> *&link = m_pkNext;
    link = 0;
  }
  __forceinline void Add(const Handle &h) {
    if (h.iBits) {
      if (m_item.iBits) {
        void *storage = Allocate(sizeof(HandleNode));
        HandleNode *entry = storage ? new (storage) HandleNode(m_item) : 0;
        entry->m_pkNext = m_pkNext;
        m_pkNext = entry;
        m_item = h;
      } else {
        m_item = h;
      }
    }
  }
};

class LOADED_CELL_DATA {
public:
  LOADED_CELL_DATA();
  char sceneData[0x198];
  HandleNode activatingRefs;
  char cellData[0x1f0 - 0x1a8];
  BGSEncounterZone *encounterZone;
  char tail[0x218 - 0x1f8];
};

extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContext {
  unsigned previous;

public:
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x67; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class BoundArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  NiPointer<TESObjectREFR> *Items() {
    return static_cast<NiPointer<TESObjectREFR> *>(data);
  }
  ~BoundArray() {
    if (data) {
      unsigned n = size;
      NiPointer<TESObjectREFR> *slot = Items();
      for (unsigned i = 0; i < n; ++i)
        slot[i].~NiPointer<TESObjectREFR>();
      Deallocate();
      size = 0;
    }
  }
  void Push(const NiPointer<TESObjectREFR> &ref) {
    unsigned cap = capacity;
    unsigned index;
    {
      BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
      index = AddUninitialized(functor, cap, sizeof(ref));
    }
    if (index != ~0u)
      new (Items() + index) NiPointer<TESObjectREFR>(ref);
  }
};

class TESObjectCELL : public TESForm {
  char cellHeader[0x40 - sizeof(TESForm)];
  unsigned short sCellFlags;
  char cellState[6];
  BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
  char terrain[0x20];
  struct ReferenceArray : BSTArrayHeapAllocator, BSTArrayBase {};

  ReferenceArray ReferencesA;
  char waterData[0xc0 - 0x88];
  BSSpinLock kSpinLock;
  TESWorldSpace *pWorldSpace;
  LOADED_CELL_DATA *pLoadedData;
  void CellRefLockEnter();
  void CreateLoadedData();

public:
  void AddSkyActorRef(Actor *);
};

class BSMultiBoundNode {
public:
  struct Methods {
    void *base[0x3a];
    void (*AttachChild)(BSMultiBoundNode *, BSMultiBoundNode *, bool);
  };

  Methods *methods;
  void AttachChild(BSMultiBoundNode *child, bool update) {
    methods->AttachChild(this, child, update);
  }
};

extern bool FUN_140481820(TESObjectREFR *);
// AddMultiBoundRef consumes the returned handle directly through its address.
extern BSMultiBoundNode *FUN_1403e26b0(TESObjectCELL *, const Handle &, bool);
extern TESObjectREFR *FUN_140480b00(const TESObjectREFR *);
// GetMultiBoundNode takes a copy of the handle through a temporary.
extern BSMultiBoundNode *FUN_1403e2bd0(TESObjectCELL *, Handle);
extern BSSimpleList<TESObjectREFR *> *FUN_140494370(TESWorldSpace *,
                                                    TESObjectCELL *);
extern BGSEncounterZone *FUN_1400901c0(const ExtraDataList *);
extern BGSLocation *FUN_140090360(const ExtraDataList *);
extern BGSEncounterZone *FUN_14037f080(const BGSLocation *, bool);
extern BGSEncounterZone *FUN_140493450(const TESWorldSpace *);

// src: PC_PDB_2019 0x1403c47f0
void TESObjectCELL::CreateLoadedData() {
  MemoryContext context;
  if (!pLoadedData)
    pLoadedData = new (Allocate(sizeof(LOADED_CELL_DATA))) LOADED_CELL_DATA;
  CellRefLockEnter();
  BoundArray boundChildren;
  for (int i = ReferencesA.size - 1; i >= 0; --i) {
    NiPointer<TESObjectREFR> ref(
        static_cast<NiPointer<TESObjectREFR> *>(ReferencesA.data)[i]);
    if (!ref.ptr || TestFlag(ref.ptr, 5))
      continue;
    if (ref.ptr->data.pObjectReference == DAT_1459d6ef0 ||
        ref.ptr->data.pObjectReference == DAT_1459d6f00) {
      Handle bound, master;
      FUN_1403e26b0(this, *FUN_140411410(ref.ptr, &bound), false);
      if (FUN_140480b00(ref.ptr) &&
          !FUN_1400919e0(ref.ptr->spExtraList.pPtr, &master)->iBits)
        boundChildren.Push(ref);
    } else {
      Handle handle;
      Actor *actor =
          ref.ptr->cFormType == 0x41 ? static_cast<Actor *>(ref.ptr) : 0;
      if (actor && TestFlag(this, 13))
        AddSkyActorRef(actor);
      if (FUN_140481820(ref.ptr))
        pLoadedData->activatingRefs.Add(*FUN_140411410(ref.ptr, &handle));
    }
  }
  kSpinLock.Unlock();
  for (unsigned i = 0; i < boundChildren.size; ++i) {
    NiPointer<TESObjectREFR> child(boundChildren.Items()[i]);
    if (child.ptr) {
      TESObjectREFR *parent = FUN_140480b00(child.ptr);
      BSMultiBoundNode *childNode = FUN_1403e2bd0(this, MakeHandle(child.ptr));
      BSMultiBoundNode *parentNode = FUN_1403e2bd0(this, MakeHandle(parent));
      if (childNode != parentNode && childNode && parentNode)
        parentNode->AttachChild(childNode, true);
    }
  }
  if (!(sCellFlags & 1) && pWorldSpace) {
    for (BSSimpleList<TESObjectREFR *> *n = FUN_140494370(pWorldSpace, this);
         n && (n->m_pkNext || n->m_item); n = n->m_pkNext)
      FUN_1403e26b0(this, MakeHandle(n->m_item), true);
  }
  BGSEncounterZone *zone = FUN_1400901c0(spExtraList.pPtr);
  if (!zone && TestFlag(this, 3)) {
    BGSLocation *loc = FUN_140090360(spExtraList.pPtr);
    if (loc)
      zone = FUN_14037f080(loc, true);
  }
  if (!zone && !(sCellFlags & 1) && pWorldSpace)
    zone = FUN_140493450(pWorldSpace);
  pLoadedData->encounterZone = zone;
}
}   // namespace f4m_1403c47f0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
