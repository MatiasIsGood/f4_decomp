// src/f4staging/f4blk_140230000_c_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSScrapArray.h"

// @f4 0x14023cd40
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14023cd40 {
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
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
  BSPointerHandle(const BSPointerHandle &rhs) throw() { value = rhs.value; }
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
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESBoundObject : public TESForm {};
class BGSConstructibleObject : public TESForm {
public:
  char pickupPutdownSounds[0x18];
  char description[0x18];
  void *pRequiredItemA;
};
struct UsedItem {
  TESBoundObject *object;
  unsigned count;
};
struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *p;
  explicit BSTArrayIterator(T *ptr) : p(ptr) {}
  T &operator*() const { return *p; }
  BSTArrayIterator &operator++() {
    ++p;
    return *this;
  }
  bool operator!=(BSTArrayIterator const &other) const { return p != other.p; }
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
  BSTArrayIterator<T> begin() {
    T *p = static_cast<T *>(data);
    if (!size)
      p = 0;
    return BSTArrayIterator<T>(p);
  }
  BSTArrayIterator<T> end() {
    return BSTArrayIterator<T>(size ? static_cast<T *>(data) + size : 0);
  }
};
class TaskQueueInterface;
class IMessageBoxCallback : public NiRefObject {
public:
  virtual void operator()(char) = 0;
};
namespace Workshop {
class RequestRepairCallback : public IMessageBoxCallback {
public:
  virtual void operator()(char acButtonPressed);
  ObjectRefHandle hRepairRef;
  BGSConstructibleObject const *pRecipe;
};
} // namespace Workshop
struct PickRefUpdateEvent {
  ObjectRefHandle Handle;
  bool HasChanged, ActivateDistChange, ConnectionTypeChange;
};
extern ObjectRefHandle DAT_1458dfdbc, DAT_1458dfe3c;
extern TaskQueueInterface *DAT_145ac64f0;
extern bool DAT_1436dc1e8;
extern const char *DAT_1436dc0e0;
extern float DAT_1436dbbe8;
extern void FUN_140d5f230(TaskQueueInterface *self,
                          class TESObjectREFR &arRef) throw();
extern bool FUN_140ea3ba0() throw();
extern bool FUN_1401f3c00() throw();
extern bool FUN_1402e8400(BGSConstructibleObject const *self,
                          class TESObjectREFR &arRef, void *apOutItemA,
                          bool aRepairing) throw();
extern void FUN_140b25af0(void *apRequiredItems, void *aUseItems,
                          class TESObjectREFR &arRefToReceiveComponents,
                          bool aRepairing) throw();
extern int FUN_1400431d0(char *apDest, unsigned __int64 auiSize,
                         char const *apFormat, ...) throw();
extern void FUN_140ae1e90(char const *apcMessageA, char const *apcSoundA,
                          bool abThrottle, bool abWarning) throw();
extern void FUN_140206fa0(class TESBoundObject *apObj,
                          unsigned int auiCount) throw();
extern void FUN_1401f5900() throw();
extern void *FUN_14022a2a0() throw();
extern void FUN_140246cc0(void *self,
                          struct PickRefUpdateEvent const &arEvent) throw();
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;

// src: PC_PDB_2019 0x14023cd40
void Workshop::RequestRepairCallback::operator()(char acButtonPressed) {
  if (acButtonPressed)
    return;
  NiPointer<TESObjectREFR> spworkshop;
  RefManager::GetSmartPointer(DAT_1458dfdbc, spworkshop);
  NiPointer<TESObjectREFR> spRepairRef;
  RefManager::GetSmartPointer(hRepairRef, spRepairRef);
  if (spRepairRef.ptr)
    FUN_140d5f230(DAT_145ac64f0, *spRepairRef.ptr);
  if (spworkshop.ptr && !FUN_140ea3ba0() && !FUN_1401f3c00()) {
    BSScrapArray<UsedItem> useditemsA;
    ObjectRefHandle const sharedHandle(DAT_1458dfe3c);
    NiPointer<TESObjectREFR> spworkshopsharedcont;
    RefManager::GetSmartPointer(sharedHandle, spworkshopsharedcont);
    FUN_1402e8400(pRecipe, *spworkshopsharedcont.ptr, &useditemsA, true);
    FUN_140b25af0(pRecipe->pRequiredItemA, &useditemsA, *spworkshop.ptr, true);
    for (UsedItem &item : useditemsA) {
      const char *prefix;
      if (DAT_1436dc1e8 && (prefix = DAT_1436dc0e0) && *prefix) {
        char message[260];
        FUN_1400431d0(message, sizeof(message), "%s %s %u", prefix,
                      item.object->GetFormEditorID(), item.count);
        FUN_140ae1e90(message, 0, true, true);
      }
      float count = item.count * DAT_1436dbbe8;
      FUN_140206fa0(item.object,
                    static_cast<unsigned>(count >= 1.0f ? count : 1.0f));
    }
    FUN_1401f5900();
  }
  PickRefUpdateEvent tempEvent;
  tempEvent.ActivateDistChange = false;
  tempEvent.ConnectionTypeChange = false;
  tempEvent.HasChanged = true;
  tempEvent.Handle = hRepairRef;
  FUN_140246cc0(FUN_14022a2a0(), tempEvent);
}
}   // namespace f4m_14023cd40
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
