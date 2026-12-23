// src/f4staging/f4blk_1403a0000_f_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "TESForm.h"

// @f4 0x1403af060
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1403af060 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSJobs {
enum SyncType { kSyncNone, kSyncStart, kSyncEnd };
class JobList {
public:
  void InsertSyncPoint(SyncType);
};
} // namespace BSJobs
struct RunAnimationsParams {
  unsigned frame;
  float elapsed;
  BSJobs::JobList *animations, *postRender;
};
template <int I, int J> class BSUntypedPointerHandle {
public:
  unsigned iHandle;
};
template <class T, class U> class BSPointerHandle : public U {
public:
  BSPointerHandle(const BSPointerHandle &h) { iHandle = h.iHandle; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
namespace CELLJobs {
int QueueRef(ObjectRefHandle, const RunAnimationsParams &);
}
class NiRTTI;
extern NiRTTI DAT_1458d4be0;
class NiTimeController;
class NiObjectNET {
public:
  NiTimeController *GetController(const NiRTTI *) const;
};
struct LOADED_REF_DATA {
  char objectAndWaterState[32];
  unsigned short iFlags;
  bool HasFlag(unsigned bit) const { return (iFlags >> bit) & 1; }
};
class TESObjectREFR {
public:
  struct Methods {
    void *preceding[140];
    NiObjectNET *(*Get3D)(TESObjectREFR *);
  } *methods;
  char referenceState[0xe8];
  LOADED_REF_DATA *pLoadedData;
};
class NiTimeController {
public:
  char controllerState[0x90];
  TESObjectREFR *attachedReference;
};
struct AnimatedRefObject {
  ObjectRefHandle handle;
  int nextFrame;
};
struct AttachedRef {
  AnimatedRefObject *animated;
  TESObjectREFR *ref;
};
template <class T> class ArrayIterator {
public:
  T *current;
  ArrayIterator(T *p) : current(p) {}
  ~ArrayIterator() {}
  bool operator!=(const ArrayIterator &rhs) const {
    return current != rhs.current;
  }
  ArrayIterator &operator++() {
    ++current;
    return *this;
  }
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  typedef ArrayIterator<T> iterator;
  template <class Visitor>
  __forceinline void ForEachRemovable(Visitor &visitor) {
    iterator it = begin();
    int result = 1;
    while (it != end() && result == 1) {
      bool remove = false;
      result = visitor(*it.current, remove);
      if (remove)
        it = Remove(it);
      else
        ++it;
    }
  }
  iterator begin() {
    if (!size)
      return iterator(0);
    return iterator(static_cast<T *>(this->data));
  }
  iterator end() {
    if (!size)
      return iterator(0);
    return iterator(static_cast<T *>(this->data) + size);
  }
  iterator Remove(iterator position) {
    unsigned index =
        static_cast<unsigned>(position.current - static_cast<T *>(this->data));
    unsigned count = size - index - 1;
    count = count < 1U ? count : 1U;
    MoveItems(this->data, index, size - count, count, sizeof(T));
    --size;
    if (!size)
      return iterator(0);
    return iterator(static_cast<T *>(this->data) + index);
  }
};
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  void Reserve(unsigned count) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    this->SetAllocSize(allocator, this->capacity, count, sizeof(T));
  }
  ~BSScrapArray() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
  }
};
struct NiNode {
  char nodeState[0x128];
  NiObjectNET **children;
  unsigned short capacity, childCount;
};
struct LOADED_CELL_DATA {
  char referenceState[0xf0];
  BSTArray<AnimatedRefObject, BSTArrayHeapAllocator> AnimatedRefA;
  BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> FlickeringLightA;
  char cell3DState[0xa0];
  NiNode *spCell3D;
};
struct CollectAttachedRefs {
  BSScrapArray<AttachedRef> &attachedRefA;
  const RunAnimationsParams &params;
  int operator()(AnimatedRefObject &, bool &);
};
extern int FUN_1403c9b10(CollectAttachedRefs *, AnimatedRefObject *, bool *);
inline int CollectAttachedRefs::operator()(AnimatedRefObject &ref,
                                           bool &remove) {
  return FUN_1403c9b10(this, &ref, &remove);
}
struct AnimateChild {
  const RunAnimationsParams &params;
};
extern void FUN_1403cefd0(NiObjectNET *, const AnimateChild &);
struct QueueAttachedRef {
  const RunAnimationsParams &params;
  __forceinline int operator()(AttachedRef &attached, bool &remove) const {
    TESObjectREFR *ref = attached.ref;
    if (ref->pLoadedData ? ref->pLoadedData->HasFlag(13) : false) {
      NiTimeController *controller =
          ref->methods->Get3D(ref)->GetController(&DAT_1458d4be0);
      if (controller) {
        attached.ref = controller->attachedReference;
        return 1;
      }
    } else {
      attached.animated->nextFrame =
          CELLJobs::QueueRef(attached.animated->handle, params);
    }
    remove = true;
    return 1;
  }
};
struct AnimateLights {
  const NiPoint3 &position;
  const float &flightDistSq;
  const RunAnimationsParams &params;
};
extern void FUN_1403cda80(BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> *,
                          const AnimateLights &, bool);
class PlayerCharacter {
public:
  char referenceState[0xd0];
  NiPoint3 location;
};
extern PlayerCharacter *DAT_145aa4388;
extern float DAT_1436e9cc0;
class TESObjectCELL : public TESForm {
public:
  char cellFlags[0x24];
  unsigned char cCellState;
  char cellData[0x8b];
  LOADED_CELL_DATA *pLoadedData;
  void RunAnimations(const RunAnimationsParams &arParams) const;
};

// src: PC_PDB_2019 0x1403af060
void TESObjectCELL::RunAnimations(const RunAnimationsParams &arParams) const {
  if (cCellState == 8 && pLoadedData) {
    BSScrapArray<AttachedRef> attachedRefA;
    attachedRefA.Reserve(32);
    {
      CollectAttachedRefs collect = {attachedRefA, arParams};
      pLoadedData->AnimatedRefA.ForEachRemovable(collect);
    }
    if (pLoadedData && pLoadedData->spCell3D) {
      NiNode *node = pLoadedData->spCell3D;
      NiObjectNET *child = 4 < node->childCount ? node->children[4] : 0;
      if (child) {
        AnimateChild animate = {arParams};
        FUN_1403cefd0(child, animate);
      }
    }
    while (attachedRefA.size > 0U) {
      arParams.animations->InsertSyncPoint(BSJobs::kSyncStart);
      arParams.animations->InsertSyncPoint(BSJobs::kSyncEnd);
      arParams.postRender->InsertSyncPoint(BSJobs::kSyncStart);
      arParams.postRender->InsertSyncPoint(BSJobs::kSyncEnd);
      QueueAttachedRef queue = {arParams};
      attachedRefA.ForEachRemovable(queue);
    }
    if (pLoadedData->FlickeringLightA.size) {
      float flightDistSq = DAT_1436e9cc0 * DAT_1436e9cc0;
      AnimateLights lights = {DAT_145aa4388->location, flightDistSq, arParams};
      FUN_1403cda80(&pLoadedData->FlickeringLightA, lights, true);
    }
  }
}
}   // namespace f4m_1403af060
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
