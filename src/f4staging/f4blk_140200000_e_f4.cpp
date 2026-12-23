// src/f4staging/f4blk_140200000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <new>

// @f4 0x14020e1f0
namespace f4m_14020e1f0 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

class TESObjectCELL;
class TESBoundObject;
class ExtraDataList;
class BGSInventoryList;
struct LOADED_REF_DATA;

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T>
struct Unknown14020e1f0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>
template <class T>
class Unknown14020e1f0SmartPointer {
public:
    T* operator->() const { return pObj; }
    operator T*() const { return pObj; }

    T* pObj;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // event sinks and interfaces
    const void* const* activeGraphSinkVtable;
    const void* const* animationGraphSinkVtable;
    const void* const* inventoryListSinkVtable;
    const void* const* animationGraphHolderVtable;
    const void* const* keywordFormBaseVtable;
    const void* const* actorValueOwnerVtable;
    // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
    BSSpinLock actorValueSourceLock;
    Unknown14020e1f0Array<void*> actorValueSinks;
    Unknown14020e1f0Array<void*> actorValuePendingRegisters;
    Unknown14020e1f0Array<void*> actorValuePendingUnregisters;
    int8_t actorValueNotifying;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    Unknown14020e1f0SmartPointer<ExtraDataList> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle gives nothing and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// The container that workshop items share.
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1458dfe3c;

// src: f4decomp_symbols.json (SetReferenceWantsDelete)
void SetReferenceWantsDelete(TESObjectREFR* apRef, bool abWantsDelete);

// Deletes objects when it is safe to.  src: f4decomp_symbols.json (DeferredDeleter::Add)
namespace DeferredDeleter {
void Add(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahRef);
}

namespace Workshop {
void DestroySharedWorkshopContainer();
}

// Marks the shared workshop container for deletion and queues it for the deferred deleter.
// src: PC_PDB_2019 0x14020e1f0
void Workshop::DestroySharedWorkshopContainer()
{
    NiPointer<TESObjectREFR> spcontainer;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458dfe3c, spcontainer);
    if (spcontainer) {
        SetReferenceWantsDelete(spcontainer, true);
        DeferredDeleter::Add(DAT_1458dfe3c);
    }
}
}   // namespace f4m_14020e1f0

// @f4 0x14020e390
namespace f4m_14020e390 {
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  uint32_t formFlags;
  uint32_t formID;
  uint16_t inGameFormFlags;
  uint8_t formType;
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  uint32_t uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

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

class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() {}
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  struct iterator : BSTArrayIteratorBase {
    iterator(T *apCurrent) : pCurrent(apCurrent) {}
    T &operator*() const { return *pCurrent; }
    iterator &operator++() {
      ++pCurrent;
      return *this;
    }
    bool operator!=(const iterator &arRhs) const { return pCurrent != arRhs.pCurrent; }
    T *pCurrent;
  };
  iterator begin() {
    T *first;
    if (!size)
      first = 0;
    else
      first = static_cast<T *>(this->data);
    return iterator(first);
  }
  iterator end() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(this->data) + size;
    return iterator(last);
  }
  void Clear() {
    if (this->data) {
      this->Deallocate();
      size = 0;
    }
  }
};

class BSReadWriteLock {
public:
  void LockForWrite();
  void UnlockWrite();
};

extern BSReadWriteLock DAT_1458e0770;
extern BSTArray<ObjectRefHandle> DAT_1458e0778;
extern float DAT_1458df618;
extern float DAT_145b5b6d0;
extern ObjectRefHandle DAT_1458dfe4c;
extern ObjectRefHandle DAT_1438cce04;

namespace Workshop {
void RecalculateResources(TESObjectREFR &arWorkshop);

// src: PC_PDB_2019 0x14020e390
void ProcessResourceRecalculations() {
  DAT_1458e0770.LockForWrite();
  if (DAT_1458e0778.size) {
    if (DAT_1458df618 > 0.0f) {
      DAT_1458df618 -= DAT_145b5b6d0;
      DAT_1458e0770.UnlockWrite();
      return;
    }
    for (ObjectRefHandle &rHandle : DAT_1458e0778) {
      NiPointer<TESObjectREFR> spworkshop;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rHandle, spworkshop);
      if (spworkshop) {
        DAT_1458dfe4c = rHandle;
        RecalculateResources(*spworkshop);
        DAT_1458dfe4c = DAT_1438cce04;
      }
    }
    DAT_1458e0778.Clear();
    DAT_1458df618 = 0.0f;
  }
  DAT_1458e0770.UnlockWrite();
}
} // namespace Workshop
}   // namespace f4m_14020e390

// @f4 0x14020e5d0
namespace f4m_14020e5d0 {
class TESObjectREFR;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
  BSUntypedPointerHandle() : handle(0) {}
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &o) : Handle(o) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

class BSHandleRefObject : public NiRefObject {
public:
    void ReleaseHandleRef() {
        long remaining = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(remaining & 0x3ff)) DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xd0 - 0x30];
    NiPoint3 location;
    RefHandle GetHandle() throw();
};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer& operator=(T* other) {
        if (ptr != other) {
            T* old = ptr;
            if (other) other->IncRefCount();
            ptr = other;
            if (old) old->ReleaseHandleRef();
        }
        return *this;
    }
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->ReleaseHandleRef(); }
};
class HandleManager;
template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T,BSUntypedPointerHandle<21,5> >&, NiPointer<T>&) throw();
};
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject* pointer;
};
extern HandleEntry DAT_1438cd030[];
// @f4-second-body 0x14000ab60
template<class T,class Manager>
bool BSPointerHandleManagerInterface<T,Manager>::GetSmartPointer(BSPointerHandle<T,BSUntypedPointerHandle<21,5>>& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    unsigned bits = aHandle.handle;
    if (bits) {
        unsigned index = bits & 0x1fffff;
        unsigned age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        spSmartPointerOut = static_cast<T*>(entry.pointer);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index) {
            aHandle.handle = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.ptr != 0;
}
class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() throw() {}
};

template <class T> class BSTArrayIterator : public BSTArrayIteratorBase {
public:
  T *p;
  BSTArrayIterator(T *a) throw() : p(a) {}
  bool operator!=(const BSTArrayIterator &o) const throw() { return p != o.p; }
  BSTArrayIterator &operator++() throw() {
    ++p;
    return *this;
  }
  T &operator*() const throw() { return *p; }
};

template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T* buffer() const { return static_cast<T*>(this->data); }
    BSTArrayIterator<T> begin() const { T* p = buffer(); if (!size) p = 0; return p; }
    BSTArrayIterator<T> end() const { T* p = 0; if (size) p = buffer() + size; return p; }
    unsigned Find(const T& value) const {
        unsigned found = ~0u;
        unsigned i = 0;
        if (size) {
            const T* cursor = buffer();
            do {
                if (found != ~0u) break;
                if (cursor->handle == value.handle) found = i;
                ++cursor;
            } while (++i < size);
        }
        return found;
    }
    void Add(const T& value) {
        BSTArrayAllocatorFunctor<A> alloc(this);
        unsigned index = AddUninitialized(alloc, this->capacity, sizeof(T));
        new (buffer() + index) T(value);
    }
    void Insert(unsigned index, const T& value) {
        BSTArrayAllocatorFunctor<A> alloc(this);
        if (InsertUninitialized(alloc, buffer(), this->capacity, index, sizeof(T)))
            new (buffer() + index) T(value);
    }
};
extern BSSpinLock DAT_1458e0790;
extern BSTArray<RefHandle,BSTArrayHeapAllocator> DAT_1458e0798;
namespace Workshop {
// src: PC_PDB_2019 0x14020e5d0
void QueueDropUnsupportedItem(TESObjectREFR& arChild) {
    BSAutoLock<BSSpinLock> guard(DAT_1458e0790);
    if (DAT_1458e0798.size && DAT_1458e0798.Find(arChild.GetHandle()) == -1) {
        float height = arChild.location.z;
        unsigned index = 0;
        for (RefHandle& item : DAT_1458e0798) {
            NiPointer<TESObjectREFR> spitem;
            BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer(item, spitem);
            if (spitem.ptr && !(height > spitem.ptr->location.z)) {
                DAT_1458e0798.Insert(index, arChild.GetHandle());
                return;
            }
            ++index;
        }
    }
    DAT_1458e0798.Add(arChild.GetHandle());
}
}
}   // namespace f4m_14020e5d0

// @f4 0x14020eb30
namespace f4m_14020eb30 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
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
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &h) : value(h.value) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  void SetAngleOnReference(const NiPoint3 &arPoint);
  void SetLocationOnReference(const NiPoint3 &arPoint);
  void SetAngleOnReferenceZ(float afz);
  BSPointerHandle<TESObjectREFR> GetHandle();
  void Enable(bool aResetInventory);
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  T *operator->() const { return ptr; }
  T &operator*() const { return *ptr; }
  operator T *() const { return ptr; }
  NiPointer &operator=(T *apObject) {
    T *pold = ptr;
    if (pold != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->refCount);
      ptr = apObject;
      if (pold)
        pold->Release();
    }
    return *this;
  }
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
      aHandle.value = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return current != other.current;
  }
};
template <class T> struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
  typedef BSTArrayIterator<T> Iterator;
  Iterator begin() const {
    T *first = static_cast<T *>(data);
    if (!size)
      first = nullptr;
    return Iterator(first);
  }
  Iterator end() const {
    T *last;
    if (!size)
      last = nullptr;
    else
      last = static_cast<T *>(data) + size;
    return Iterator(last);
  }
  void Clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
struct MovingStackedItem {
  NiPoint3 location;
  NiPoint3 angle;
  char itemData[0x48];
  RefHandle hItem;
  char pad[0xc];
};
extern HeapArray<MovingStackedItem> DAT_1458e07b0;
extern HeapArray<RefHandle> DAT_1458e07c8;
extern HeapArray<RefHandle> DAT_1458df758;
extern unsigned FUN_14021f080(HeapArray<RefHandle> &arArray, const RefHandle &arValue);

namespace Workshop {
void SetFurnitureUsed(TESObjectREFR &arFurniture, bool aUsed);
void RevertMovingStackedItems();
}

// src: PC_PDB_2019 0x14020eb30
void Workshop::RevertMovingStackedItems() {
  for (MovingStackedItem &item : DAT_1458e07b0) {
    NiPointer<TESObjectREFR> spitemRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(item.hItem, spitemRef);
    if (spitemRef) {
      spitemRef->SetAngleOnReference(item.angle);
      float fz = item.angle.z;
      spitemRef->SetLocationOnReference(item.location);
      spitemRef->SetAngleOnReferenceZ(fz);
      FUN_14021f080(DAT_1458df758, spitemRef->GetHandle());
      SetFurnitureUsed(*spitemRef, false);
    }
  }
  DAT_1458e07b0.Clear();
  for (RefHandle &handle : DAT_1458e07c8) {
    NiPointer<TESObjectREFR> spitem;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spitem);
    if (spitem)
      spitem->Enable(true);
  }
  DAT_1458e07c8.Clear();
}
}   // namespace f4m_14020eb30
