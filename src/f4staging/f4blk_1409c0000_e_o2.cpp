// src/f4staging/f4blk_1409c0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1409ce320
namespace f4m_1409ce320 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESBoundObject;
class TESObjectARMO;
class ExtraDataList;
class TESObjectREFR;
class BSTSmallArrayHeapAllocatorCore;

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw() {
    if (aHandle.value) {
      unsigned index = aHandle.value & 0x1fffff;
      unsigned age = aHandle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != index) {
        spSmartPointerOut.Set(0);
      }
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;
extern const ObjectRefHandle DAT_1438cce04;

extern void FUN_141b10d00(BSTArrayBase *self) throw();
extern void FUN_141b10fc0(BSTArrayBase *self) throw();
extern void FUN_141b11be0(BSTSmallArrayHeapAllocatorCore *self) throw();

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    char buffer[Bytes];
  };
  void Deallocate() throw() { FUN_141b11be0(reinterpret_cast<BSTSmallArrayHeapAllocatorCore *>(this)); }
};
struct SmallArray {
  BSTSmallArrayHeapAllocator<16> alloc;
  BSTArrayBase base;
  SmallArray() throw() {
    alloc.capacity = 0;
    alloc.local = 1;
    FUN_141b10d00(&base);
  }
  ~SmallArray() throw() {
    if (alloc.local || alloc.heap) {
      alloc.Deallocate();
      base.size = 0;
    }
    FUN_141b10fc0(&base);
  }
};
struct RemoveItemData {
  SmallArray stackData;
  TESBoundObject *object;
  int count;
  int reason;
  TESObjectREFR *otherContainer;
  void *dropLoc;
  void *rotate;
  RemoveItemData(TESBoundObject *apObject, int aiCount, int aeReason, TESObjectREFR *apOther) throw()
      : object(apObject), count(aiCount), reason(aeReason), otherContainer(apOther), dropLoc(0), rotate(0) {}
};

class BSReadWriteLock {
public:
  unsigned state[2];
};
class BaseExtraList {
public:
  void *entries[3];
};
extern void FUN_141b109b0(BSReadWriteLock *self) throw();
extern void FUN_141b10c00(BSReadWriteLock *self) throw();
extern bool FUN_1400804c0(BaseExtraList *self, unsigned char acType) throw();
struct WriteGuard {
  BSReadWriteLock *lock;
  explicit WriteGuard(BSReadWriteLock &r) throw() : lock(&r) { FUN_141b109b0(lock); }
  ~WriteGuard() throw() {
    if (lock)
      FUN_141b10c00(lock);
  }
};
class ExtraDataList {
public:
  void *references;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  void Remove(unsigned char type) throw() {
    WriteGuard write(ExtraRWLock);
    FUN_1400804c0(&ExtraData, type);
  }
};
extern bool FUN_140099b90(const ExtraDataList *self, ObjectRefHandle &arPowerArmorFurnitureHandle) throw();

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
  virtual void v49();
  virtual void v50();
  virtual void v51();
  virtual void v52();
  virtual void v53();
  virtual void v54();
  virtual void v55();
  virtual void v56();
  virtual void v57();
  virtual void v58();
  virtual void v59();
  virtual void v60();
  virtual void v61();
  virtual void v62();
  virtual void v63();
  virtual void v64();
  virtual void v65();
  virtual void v66();
  virtual void v67();
  virtual void v68();
  virtual void v69();
  virtual void v70();
  virtual void v71();
  virtual void v72();
  virtual void v73();
  virtual void v74();
  virtual void v75();
  virtual void v76();
  virtual void v77();
  virtual void v78();
  virtual void v79();
  virtual void v80();
  virtual void v81();
  virtual void v82();
  virtual void v83();
  virtual void v84();
  virtual void v85();
  virtual void v86();
  virtual void v87();
  virtual void v88();
  virtual void v89();
  virtual void v90();
  virtual void v91();
  virtual void v92();
  virtual void v93();
  virtual void v94();
  virtual void v95();
  virtual void v96();
  virtual void v97();
  virtual void v98();
  virtual void v99();
  virtual void v100();
  virtual void v101();
  virtual void v102();
  virtual void v103();
  virtual void v104();
  virtual void v105();
  virtual void v106();
  virtual void v107();
  virtual void v108();
  virtual ObjectRefHandle RemoveItem(RemoveItemData &arData);
  virtual void v110();
  virtual void v111();
  virtual void v112();
  virtual void v113();
  virtual void SetEquipStateLocked(TESBoundObject *apObject, bool abLock);
  virtual void v115();
  virtual void v116();
  virtual void v117();
  virtual void v118();
  virtual void v119();
  virtual void v120();
  virtual void v121();
  virtual void v122();
  virtual void v123();
  virtual void v124();
  virtual void v125();
  virtual void v126();
  virtual void v127();
  virtual void v128();
  virtual void v129();
  virtual void v130();
  virtual void v131();
  virtual void v132();
  virtual void v133();
  virtual void v134();
  virtual void v135();
  virtual void v136();
  virtual void v137();
  virtual void v138();
  virtual void v139();
  virtual void v140();
  virtual void v141();
  virtual void v142();
  virtual void v143();
  virtual void v144();
  virtual void v145();
  virtual void v146();
  virtual void v147();
  virtual void v148();
  virtual void v149();
  virtual void v150();
  virtual void v151();
  virtual void v152();
  virtual void v153();
  virtual void v154();
  virtual void v155();
  virtual void v156();
  virtual void v157();
  virtual void v158();
  virtual void v159();
  virtual void v160();
  virtual void v161();
  virtual void v162();
  virtual void v163();
  virtual void v164();
  virtual void v165();
  virtual void v166();
  virtual void v167();
  virtual void v168();
  virtual void v169();
  virtual void v170();
  virtual void v171();
  virtual void v172();
  virtual void v173();
  virtual void v174();
  virtual void v175();
  virtual void v176();
  virtual void ResetInventory(bool abLeveledOnly);
  char pad30[0x100 - 0x30];
  ExtraDataList *spExtraList; // 0x100
  void Enable(bool aResetInventory) throw();
  ObjectRefHandle DoRemoveItem(RemoveItemData &arData) throw() { return RemoveItem(arData); }
  void DoSetEquipStateLocked(TESBoundObject *apObject, bool abLock) throw() { SetEquipStateLocked(apObject, abLock); }
  void DoResetInventory(bool abLeveledOnly) throw() { ResetInventory(abLeveledOnly); }
};
class Actor : public TESObjectREFR {};

namespace PowerArmor {
TESObjectARMO *GetPowerArmorArmorObject(Actor &arForActor, bool abIgnoreInArmor) throw();
}
extern void FUN_1409d0f70(TESObjectREFR *apArmorFurniture, Actor &arWearer, TESObjectARMO &arPowerArmorObject) throw();

namespace PowerArmor {
// src: PC_PDB_2019 0x1409ce320
void ResetActorInPowerArmor(Actor &arWearer, bool abRemoveItems) {
  ObjectRefHandle harmorfurniture(DAT_1438cce04);
  FUN_140099b90(arWearer.spExtraList, harmorfurniture);
  NiPointer<TESObjectREFR> spfurnref;
  RefManager::GetSmartPointer(harmorfurniture, spfurnref);
  if (spfurnref.ptr) {
    spfurnref.ptr->spExtraList->Remove(0x35);
    spfurnref.ptr->Enable(true);
    spfurnref.ptr->DoResetInventory(false);
  }
  if (abRemoveItems) {
    TESObjectARMO *armor = GetPowerArmorArmorObject(arWearer, false);
    arWearer.DoSetEquipStateLocked(reinterpret_cast<TESBoundObject *>(armor), false);
    RemoveItemData data(reinterpret_cast<TESBoundObject *>(armor), 1, 0, 0);
    arWearer.DoRemoveItem(data);
    FUN_1409d0f70(0, arWearer, *armor);
  }
  arWearer.spExtraList->Remove(0xbb);
}
} // namespace PowerArmor
}   // namespace f4m_1409ce320
