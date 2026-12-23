// src/f4staging/f4blk_140af0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x140afa220
namespace f4m_140afa220 {
class TESForm;
class TESContainer;
class Actor;
class TESObjectREFR;
class BarterMenu;
class BSReadWriteLock;
extern void FUN_141b10930(BSReadWriteLock *) throw();
extern void FUN_141b10bf0(BSReadWriteLock *) throw();
class BSReadWriteLock {
public:
  void Lock() { FUN_141b10930(this); }
  void Unlock() { FUN_141b10bf0(this); }
  unsigned thread, count;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void IncRef() { _InterlockedIncrement(&refCount); }
  void DecRef() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      DeleteThis();
  }
};
template <int Bits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
  BSUntypedPointerHandle(unsigned n) : handle(n) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : protected H {
public:
  BSPointerHandle(unsigned n) : H(n) {}
  BSPointerHandle(const BSPointerHandle &other) : H(other.handle) {}
  template <class U>
  BSPointerHandle(const BSPointerHandle<U, H> &other) : H(other.id()) {}
  unsigned id() const { return this->handle; }
};
typedef BSPointerHandle<TESObjectREFR> ObjectHandle;
class BGSInventoryItem {
public:
  TESForm *object;
  void *stackData;
};
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}
struct StackVisitor {
  int &capsOwedByPlayer;
  unsigned &stackID;
};
extern BSContainer::ForEachResult FUN_140b013b0(BGSInventoryItem *,
                                                const StackVisitor &) throw();

template <class Visitor> struct BaseInventoryVisitor {
  BGSInventoryItem &scratch;
  Visitor &visit;
};
extern BSContainer::ForEachResult FUN_140b00540(TESContainer *,
                                                const void *) throw();
extern BGSInventoryItem &FUN_1401a5f80() throw();
extern TESContainer *FUN_1404011f0(const TESObjectREFR *) throw();
struct BGSInventoryItemIterator {
  BGSInventoryItem *current;
  BGSInventoryItemIterator(BGSInventoryItem *item) : current(item) {}
  BGSInventoryItem &operator*() const { return *current; }
  BGSInventoryItemIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BGSInventoryItemIterator &other) const {
    return current != other.current;
  }
};
struct BGSInventoryList {
  char events[0x58];
  struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    BGSInventoryItem *begin() const {
      BGSInventoryItem *first = 0;
      if (size)
        first = static_cast<BGSInventoryItem *>(data);
      return first;
    }
    BGSInventoryItem *end() const {
      BGSInventoryItem *last = 0;
      if (size)
        last = static_cast<BGSInventoryItem *>(data) + size;
      return last;
    }
  } data;
  unsigned owner, flags;
  BSReadWriteLock lock;
  template <class Visitor> __forceinline void ForEach(Visitor &visit) {
    BSAutoLock<BSReadWriteLock> guard(lock);
    BGSInventoryItemIterator first = data.begin();
    BGSInventoryItemIterator last = data.end();
    for (; first != last; ++first) {
      if (visit(*first) != BSContainer::kContinue)
        break;
    }
  }
};
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0xf8 - 0x30];
  BGSInventoryList *inventoryList;
  ObjectHandle GetHandle() throw();
  void SetItemOriginalReference(ObjectHandle, bool, TESForm *) throw();
  template <class Visitor>
  __forceinline void ForEachInventoryItem(const Visitor &visit,
                                          bool useBase = true) const throw() {
    BGSInventoryList *list = inventoryList;
    if (list) {
      list->ForEach(visit);
    } else if (useBase) {
      TESContainer *container = FUN_1404011f0(this);
      if (container) {
        BaseInventoryVisitor<const Visitor> visitor = {FUN_1401a5f80(), visit};
        FUN_140b00540(container, &visitor);
      }
    }
  }
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  explicit NiPointer(T *p) : ptr(p) {
    if (ptr)
      ptr->IncRef();
  }
  ~NiPointer() {
    if (ptr)
      ptr->DecRef();
  }
};
class PlayerCharacter : public Actor {
public:
  class ScopedInventoryChangeMessageContext {
    bool suppressMessages, suppressAudio;

  public:
    ScopedInventoryChangeMessageContext(bool, bool) throw();
    ~ScopedInventoryChangeMessageContext() throw();
  };
};
class TESDataHandler {
public:
  ObjectHandle CreateBarterContainer(TESObjectREFR *) throw();
};
extern bool FUN_14000ac90(const ObjectHandle &, TESObjectREFR *&) throw();
extern bool FUN_140023740(BSPointerHandle<Actor> &, NiPointer<Actor> &) throw();
extern int FUN_140afc3c0(const BarterMenu *) throw();
extern TESForm *FUN_140152c90(unsigned) throw();
extern void FUN_1403fa9c0(TESObjectREFR *, TESObjectREFR *, int) throw();
extern void FUN_140af9fc0(BarterMenu *) throw();
extern unsigned FUN_140afc450(const BarterMenu *) throw();
extern void FUN_1412be320(const char *) throw();
extern PlayerCharacter *DAT_145aa4388;
extern TESObjectREFR *DAT_1458d31b8;
extern bool DAT_145adc590;
extern unsigned DAT_1438cce04;
extern TESDataHandler *DAT_1458cf080;

struct GFxValue;
extern bool FUN_1420b1d20(void *, void *, GFxValue *, const char *,
                          const GFxValue *, size_t, bool) throw();
extern bool FUN_1420d05e0(void *, void *, const char *, const GFxValue &,
                          bool) throw();
extern void FUN_1420b9c80(void *, GFxValue *, void *) throw();
struct GFxValue {
  void *objectInterface;
  unsigned type;
  union {
    void *ptr;
    bool boolean;
  } value;
  void *auxiliary;
  GFxValue(bool b) : objectInterface(0), type(2) { value.boolean = b; }
  bool IsDisplayObject() const { return (type & 0x8f) == 10; }
  bool IsManaged(unsigned bit) const { return ((type >> bit) & 1) != 0; }
  ~GFxValue() {
    if (IsManaged(6)) {
      FUN_1420b9c80(objectInterface, this, value.ptr);
      objectInterface = 0;
    }
    type = 0;
  }
};
class ContainerMenuBase {
protected:
  struct Methods {
    void *inherited[32];
    void (*UpdateTentativeList)(ContainerMenuBase *, bool) throw();
  } *methods;
  char menuBase[0x18];
  GFxValue menuObj;
  char inventory[0x428 - 0x40];
  ObjectHandle hContainerRef;
  void SetContainerRef(ObjectHandle) throw();
};
struct ItemBarterData;
struct BarterEntry {
  unsigned key;
  ItemBarterData *value;
  BarterEntry *next;
};
struct TradeVisitor {
  NiPointer<Actor> &vendor;
  NiPointer<TESObjectREFR> &barterContainer;
  NiPointer<TESObjectREFR> &vendorContainer;
};
extern BSContainer::ForEachResult
FUN_140afd800(const TradeVisitor *, const unsigned &, ItemBarterData *) throw();
struct BarterIterator {
  enum Position { First, End };
  BarterIterator(BarterEntry *entries, unsigned capacity, Position position);
  BarterEntry *entry;
  BarterEntry *limit;
  bool atOccupiedOrEnd() const { return entry >= limit || entry->next != 0; }
  void skip() {
    while (!atOccupiedOrEnd()) {
      ++entry;
    }
  }
  BarterIterator &operator++() {
    do {
      ++entry;
    } while (entry < limit && !entry->next);
    return *this;
  }
  BarterEntry *operator->() const { return entry; }
  bool operator!=(const BarterIterator &other) const {
    return entry != other.entry;
  }
};
inline BarterIterator::BarterIterator(BarterEntry *table, unsigned cap,
                                      Position position)
    : entry(0), limit(0) {
  if (position == First) {
    if (table) {
      limit = table + cap;
      entry = table;
      skip();
    }
  } else {
    entry = table ? table + cap : 0;
    limit = entry;
  }
}

struct BarterMap {
  void *mapState;
  unsigned flags, capacity, freeCount, freeIndex;
  void *sentinel;
  void *allocator;
  BarterEntry *entries;
  __forceinline void ForEach(const TradeVisitor &visit) const {
    BarterIterator entry(entries, capacity, BarterIterator::First);
    BarterIterator end(entries, capacity, BarterIterator::End);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != end && result == BSContainer::kContinue) {
      result = FUN_140afd800(&visit, entry->key, entry->value);
      ++entry;
    }
  }
};
class BarterMenu : public ContainerMenuBase {
  BarterMap BarteredItems;
  void *pCapsTransferInfo_mc;
  void *pCapsTransferBackground_mc;
  ObjectHandle hVendorChestRef;
  BSPointerHandle<Actor> hVendorActor;
  __forceinline ObjectHandle GetVendorContainer() const throw() {
    TESObjectREFR *resolved = 0;
    FUN_14000ac90(hVendorChestRef, resolved);
    NiPointer<TESObjectREFR> spchest;
    spchest.ptr = resolved;
    return spchest.ptr ? spchest.ptr->GetHandle() : ObjectHandle(hVendorActor);
  }

public:
  void CompleteTrade() throw();
};

// src: PC_PDB_2019 0x140afa220
void BarterMenu::CompleteTrade() throw() {
  PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(
      true, false);
  ObjectHandle vendorHandle = GetVendorContainer();
  NiPointer<TESObjectREFR> spvendorContainer;
  FUN_14000ac90(vendorHandle, spvendorContainer.ptr);
  NiPointer<TESObjectREFR> spbarterContainer;
  FUN_14000ac90(hContainerRef, spbarterContainer.ptr);
  NiPointer<Actor> spvendor;
  FUN_140023740(hVendorActor, spvendor);
  DAT_145adc590 = true;
  TradeVisitor transfer = {spvendor, spbarterContainer, spvendorContainer};
  BarteredItems.ForEach(transfer);
  int capsOwedByPlayer = FUN_140afc3c0(this);
  TESForm *pgoldForm = FUN_140152c90(15);
  if (capsOwedByPlayer > 0) {
    FUN_1403fa9c0(DAT_145aa4388, spvendorContainer.ptr, capsOwedByPlayer);
  } else {
    NiPointer<TESObjectREFR> container(DAT_1458d31b8);
    container.ptr->ForEachInventoryItem(
        [&](BGSInventoryItem &item) -> BSContainer::ForEachResult {
          if (item.object == pgoldForm) {
            unsigned stackID = 0;
            StackVisitor stacks = {capsOwedByPlayer, stackID};
            FUN_140b013b0(&item, stacks);
          }
          return BSContainer::kContinue;
        });
    FUN_1403fa9c0(spvendorContainer.ptr, DAT_145aa4388, -capsOwedByPlayer);
  }
  DAT_145aa4388->SetItemOriginalReference(ObjectHandle(DAT_1438cce04), true,
                                          pgoldForm);
  FUN_140af9fc0(this);
  ObjectHandle hbarterContainer =
      DAT_1458cf080->CreateBarterContainer(spvendor.ptr);
  SetContainerRef(hbarterContainer);
  methods->UpdateTentativeList(this, true);
  FUN_1420b1d20(menuObj.objectInterface, menuObj.value.ptr, 0,
                "InvalidateLists", 0, 0, menuObj.IsDisplayObject());
  {
    GFxValue canInvest(FUN_140afc450(this) != 0);
    FUN_1420d05e0(menuObj.objectInterface, menuObj.value.ptr, "canInvest",
                  canInvest, menuObj.IsDisplayObject());
  }
  FUN_1412be320("ITMBarter");
}
}   // namespace f4m_140afa220

// @f4 0x140afa6e0
namespace f4m_140afa6e0 {
class TESObjectREFR;
class Actor;
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() throw() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
template <int Bits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
  BSUntypedPointerHandle(unsigned n) : handle(n) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned n) : H(n) {}
  BSPointerHandle(const BSPointerHandle &other) : H(other.handle) {}
  template <class U>
  BSPointerHandle(const BSPointerHandle<U, H> &other) : H(other.id()) {}
  unsigned id() const { return this->handle; }
};
typedef BSPointerHandle<TESObjectREFR> ObjectHandle;
class ExtraDataList {
public:
  void AddExtraInvestedGold(unsigned) throw();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x100 - 0x30];
  ExtraDataList *extraList;
  ObjectHandle GetHandle() throw();
  void PayGoldToContainer(TESObjectREFR *, int) throw();
};

class Actor : public TESObjectREFR {};

class PlayerCharacter : public Actor {};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer &operator=(T *obj) {
    T *old = ptr;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      ptr = obj;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer() : ptr(0) {}
  ~NiPointer() { Release(); }
  T *operator->() const { return ptr; }
  void reset() {
    if (ptr) {
      NiPointer<T> previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  void Release() {
    if (ptr)
      ptr->DecRefCount();
  }
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  volatile long refCount;
  void DecRef() {
    if (_InterlockedDecrement(&refCount) == 0)
      delete this;
  }
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  BGSObjectInstance(TESForm *apObject,
                    TBO_InstanceData *apInstanceData) throw();
  static void Release(TBO_InstanceData *apData) {
    if (apData)
      apData->DecRef();
  }
  ~BGSObjectInstance() {
    TBO_InstanceData *p = pInstanceData;
    if (p)
      p->DecRef();
  }
};

class TESDataHandler {
public:
  ObjectHandle CreateBarterContainer(TESObjectREFR *) throw();
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};

// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.handle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.ptr);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex) {
      aHandle.handle = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.ptr != 0;
}
// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.handle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.ptr);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.ptr != 0;
}
extern char const *DAT_143730da8;
extern PlayerCharacter *DAT_145aa4388;
extern TESDataHandler *DAT_1458cf080;
struct GFxValue;
extern bool FUN_1420b1d20(void *, void *, GFxValue *, const char *,
                          const GFxValue *, size_t, bool) throw();
extern bool FUN_1420d05e0(void *, void *, const char *, const GFxValue &,
                          bool) throw();
extern void FUN_1420b9c80(void *, GFxValue *, void *) throw();
struct GFxValue {
  void *objectInterface;
  unsigned type;
  union {
    void *ptr;
    bool boolean;
  } value;
  void *auxiliary;
  GFxValue(bool b) : objectInterface(0), type(2) { value.boolean = b; }
  bool IsDisplayObject() const { return (type & 0x8f) == 10; }
  bool IsManaged(unsigned bit) const { return ((type >> bit) & 1) != 0; }
  ~GFxValue() {
    if (IsManaged(6)) {
      FUN_1420b9c80(objectInterface, this, value.ptr);
    }
  }
};
class ContainerMenuBase {
protected:
  struct Methods {
    void *inherited[30];
    void (*UpdateEncumbranceAndCaps)(ContainerMenuBase *, bool, bool) throw();
    void *listMethods[1];
    void (*UpdateTentativeList)(ContainerMenuBase *, bool) throw();
  } *methods;
  char menuBase[0x18];
  GFxValue menuObj;
  char inventory[0x428 - 0x40];
  ObjectHandle hContainerRef;
  void SetContainerRef(ObjectHandle) throw();
};
class BarterMenu : public ContainerMenuBase {
  char BarteredItems[0x30];
  void *pCapsTransferInfo_mc;
  void *pCapsTransferBackground_mc;
  ObjectHandle hVendorChestRef;
  BSPointerHandle<Actor> hVendorActor;
  __forceinline ObjectHandle GetVendorContainer() const throw() {
    NiPointer<TESObjectREFR> spchest;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(hVendorChestRef,
                                                       spchest);
    return spchest.ptr ? spchest.ptr->GetHandle() : ObjectHandle(hVendorActor);
  }

public:
private:
  unsigned GetInvestableCaps() const throw();
public:
  void CompleteInvestment(unsigned) throw();
};

namespace InvestmentMade {
void NotifyOfInvestmentMade() throw();
}
namespace SendHUDMessage {
void ShowHUDMessage(const char *, const char *, bool, bool) throw();
}

// src: PC_PDB_2019 0x140afa6e0
void BarterMenu::CompleteInvestment(unsigned aNumCaps) throw() {
  NiPointer<Actor> spvendorActor;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      hVendorActor, spvendorActor);
  if (spvendorActor.ptr) {
    BGSObjectInstance playerInstance(DAT_145aa4388, 0);
    BGSObjectInstance vendorInstance(spvendorActor.ptr, 0);
    const ObjectHandle vendorHandle = GetVendorContainer();
    NiPointer<TESObjectREFR> spvendorContainer;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(vendorHandle,
                                                       spvendorContainer);
    SendHUDMessage::ShowHUDMessage(DAT_143730da8, 0, true, true);
    DAT_145aa4388->PayGoldToContainer(spvendorContainer.ptr, aNumCaps);
    spvendorContainer->extraList->AddExtraInvestedGold(aNumCaps);
    spvendorContainer->AddChange(0x80000000);
    InvestmentMade::NotifyOfInvestmentMade();
    ObjectHandle hbarterContainer =
        DAT_1458cf080->CreateBarterContainer(spvendorActor.ptr);
    SetContainerRef(hbarterContainer);
    methods->UpdateTentativeList(this, true);
    FUN_1420b1d20(menuObj.objectInterface, menuObj.value.ptr, 0,
                  "InvalidateLists", 0, 0, menuObj.IsDisplayObject());
    methods->UpdateEncumbranceAndCaps(this, false, false);
    methods->UpdateEncumbranceAndCaps(this, true, false);
    GFxValue canInvest(GetInvestableCaps() != 0);
    FUN_1420d05e0(menuObj.objectInterface, menuObj.value.ptr, "canInvest",
                  canInvest, menuObj.IsDisplayObject());
  }
}
}   // namespace f4m_140afa6e0
