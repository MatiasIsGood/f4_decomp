// src/f4staging/f4blk_140240000_7_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140247bd0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140247bd0 {
enum EXTRA_FLAGS_ENUM { PowerConnection = 0x40 };
class ExtraDataList {
public:
  bool GetExtraFlag(EXTRA_FLAGS_ENUM) const throw();
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x100 - 0x30];
  ExtraDataList *spExtraList;
  ExtraDataList &GetExtraList() const { return *spExtraList; }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  template <class H> explicit NiPointer(H &handle) throw();
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &rhs) { value = rhs.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

template <class T>
template <class H>
NiPointer<T>::NiPointer(H &handle) throw() : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                     *this);
}

#define BSTARRAY_SPECIAL_MEMBERS
class TESBoundObject;
template <class A, class B> struct BSTTuple {
  A first;
  B second;
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  void Clear() throw() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
  }
  ~BSTArray() throw() { Clear(); }
  static void operator delete(void *pointer) {
    MemoryManager::Instance().Deallocate(pointer, false);
  }
};
namespace ExamineConfirmMenu {
class ICallback {
public:
  virtual ~ICallback();
  virtual void OnAccept();
  unsigned uiRefCount;
};
} // namespace ExamineConfirmMenu
class Actor;
namespace Workshop {
struct ContextData {
  ContextData(const Actor &) throw();
  char context[48];
};
class PlacementItemData {
public:
  void Clear() throw();
};
class RequestScrapCallback : public ExamineConfirmMenu::ICallback {
public:
  virtual void OnAccept();
  ObjectRefHandle hScrapRef;
  BSTArray<BSTTuple<TESBoundObject *, unsigned>> *pRewardsA;
  const ContextData Context;
};
} // namespace Workshop
extern ObjectRefHandle DAT_1458dfdbc;
extern unsigned DAT_1438cce04, DAT_1458df96c;
extern bool DAT_1458df5f0, DAT_1436dba81;
extern unsigned short DAT_1458df5dc;
extern Workshop::PlacementItemData DAT_1458dfe60;
extern Actor *DAT_145aa4388;
extern void FUN_141b41d40(BSFixedString *, const char *) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
class BSExtraData;
class TESObjectREFR;
extern bool FUN_140153cc0(TESForm const *self) throw();
extern bool FUN_1402011b0(class TESObjectREFR const &arRefr) throw();
extern class BSExtraData *FUN_140045ee0(TESObjectREFR const *self,
                                        unsigned char aType) throw();
extern void FUN_14020da30(void *arExtra,
                          class TESObjectREFR &arConnection) throw();
extern void FUN_14020b6e0(const void *arContext) throw();
extern void FUN_1402084c0(const void *arContext, void *arspScrapRef,
                          void *apRewardsA) throw();
extern class BSFixedString const &FUN_14204ca50() throw();
extern void FUN_14204f6a0(class BSFixedString const &arMenuName, int aeType,
                          class BSFixedString const &arFixedString) throw();
extern void FUN_1412be320(char const *apSoundNameA) throw();
extern void *FUN_1401f8cd0(unsigned int auiRow,
                           unsigned int &auiColumn) throw();
extern bool FUN_14020d7f0(unsigned int &auiTotalAvailable, unsigned int auiRow,
                          unsigned int auiColumn) throw();
extern void FUN_14020b0a0(const void *arContext) throw();

// src: PC_PDB_2019 0x140247bd0
void Workshop::RequestScrapCallback::OnAccept() {
  NiPointer<TESObjectREFR> spscrapRef(hScrapRef);
  if (!spscrapRef.ptr)
    return;
  if (!FUN_140153cc0(spscrapRef.ptr) && FUN_1402011b0(*spscrapRef.ptr) &&
      !spscrapRef.ptr->GetExtraList().GetExtraFlag(PowerConnection)) {
    NiPointer<TESObjectREFR> spworkshop(DAT_1458dfdbc);
    if (spworkshop.ptr) {
      BSExtraData *extra = FUN_140045ee0(spworkshop.ptr, 0xbf);
      if (extra)
        FUN_14020da30(extra, *spscrapRef.ptr);
    }
  }
  if (DAT_1458df96c != DAT_1438cce04 && DAT_1458df5f0)
    FUN_14020b6e0(&Context);
  FUN_1402084c0(&Context, &spscrapRef, pRewardsA);
  if (pRewardsA) {
    pRewardsA->Clear();
    delete pRewardsA;
  }
  BSFixedString strItemScrapped;
  FUN_141b41d40(&strItemScrapped, "ItemScrapped");
  FUN_14204f6a0(FUN_14204ca50(), 6, strItemScrapped);
  FUN_1412be320("UIWorkshopModeItemScrapGeneric");
  if (DAT_1458df5f0) {
    DAT_1458dfe60.Clear();
    DAT_1436dba81 = false;
    DAT_1458df96c = DAT_1438cce04;
    DAT_1458df5f0 = false;
  }
  unsigned column = 0, total = 0;
  if (FUN_1401f8cd0(DAT_1458df5dc, column) &&
      FUN_14020d7f0(total, DAT_1458df5dc, column) && total &&
      !(DAT_1458df96c != DAT_1438cce04 && DAT_1458df5f0)) {
    ContextData workshopContext(*DAT_145aa4388);
    FUN_14020b0a0(&workshopContext);
  }
  FUN_141b41e60(&strItemScrapped);
}
}   // namespace f4m_140247bd0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
