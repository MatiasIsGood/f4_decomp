// src/f4staging/f4blk_141320000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"

// @f4 0x141326740
namespace f4m_141326740 {
// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// Scoped write lock.  src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    void IncRefCount() { kHandleRefObject.IncRefCount(); }
    void DecRefCount() { kHandleRefObject.DecRefCount(); }
    bool FUN_1403f4da0() throw();   // whether the reference may keep being the item's original reference

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// The reference a handle points to, or null.
inline NiPointer<TESObjectREFR> GetSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spRef);
    return spRef;
}

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    bool HasExtra(unsigned char aucType) const throw();
    bool RemoveExtra(unsigned char aucType) throw();

    char cData[0x18];
};

// src: PC_PDB_2019 (ExtraDataList: the extra list at 0x08, its lock at 0x20)
class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const throw();

    void* pVTable;
    BaseExtraList kExtraData;    // 0x08
    BSReadWriteLock kExtraRWLock;   // 0x20
};

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem::Stack: its extra data at 0x18)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char cData[0x18];
        ExtraDataList* pExtra;   // 0x18
    };
};

namespace GameScript
{
    namespace
    {
        // Whether the original reference is gone or may not stay the item's original reference.
        inline bool ShouldRemoveOriginal(const NiPointer<TESObjectREFR>& arspOriginal)
        {
            bool bRemove = !arspOriginal;
            if (!bRemove)
                bRemove = !arspOriginal->FUN_1403f4da0();
            return bRemove;
        }

        // src: PC_PDB_2019 (RemoveUniqueIDAndRefrFunctor)
        class RemoveUniqueIDAndRefrFunctor
        {
        protected:
            virtual void WriteDataImpl(TESBoundObject& arBaseObject, BGSInventoryItem::Stack& arStack);
        };

        // Strips the stack's unique ID, and its original reference when that reference is gone or may not stay.
        // src: PC_PDB_2019 0x141326740
        void RemoveUniqueIDAndRefrFunctor::WriteDataImpl(TESBoundObject&, BGSInventoryItem::Stack& arStack)
        {
            ExtraDataList* pExtra = arStack.pExtra;
            {
                BSAutoWriteLock kLock(&pExtra->kExtraRWLock);
                pExtra->kExtraData.RemoveExtra(0x9f);   // the unique ID
            }
            bool bHasOriginal;
            {
                BSAutoReadLock kLock(&pExtra->kExtraRWLock);
                bHasOriginal = pExtra->kExtraData.HasExtra(0x1c);   // the original reference
            }
            if (bHasOriginal)
            {
                NiPointer<TESObjectREFR> spOriginal = GetSmartPointer(pExtra->GetOriginalReferenceHandle());
                if (ShouldRemoveOriginal(spOriginal))
                {
                    BSAutoWriteLock kLock(&pExtra->kExtraRWLock);
                    pExtra->kExtraData.RemoveExtra(0x1c);
                }
            }
        }
    }
}
}   // namespace f4m_141326740

// @f4 0x141326bb0
namespace f4m_141326bb0 {
extern __declspec(thread) int DAT_146a8c9c0;

struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = tag; }
    ~AllocationTagScope() { DAT_146a8c9c0 = previous; }
};

struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { lock->Lock(0); }
    ~AutoLock() { if (lock) lock->Unlock(); }
};

struct FilterEntry {
    void* key;
    void* value;
    FilterEntry* next;
};

struct InventoryEventHandler {
    char pad_00[0x40];
    BSSpinLock filterLock;
    char pad_48[0xc];
    uint32_t count;
    uint32_t freeCount;
    uint32_t freeIndex;
    char pad_60[0x10];
    FilterEntry* entries;
};

void FUN_14132e9f0(FilterEntry* entry, void** value);
void FUN_14132d950(FilterEntry* entry);

void FUN_141326bb0(InventoryEventHandler* handler)
{
    AllocationTagScope tag(0x12);
    AutoLock guard(&handler->filterLock);
    FilterEntry* entry = handler->entries;
    if (entry) {
        uint32_t remaining = handler->count;
        if (remaining) {
            do {
                remaining--;
                if (entry->next) {
                    FUN_14132e9f0(entry, &entry->value);
                    entry->next = 0;
                    FUN_14132d950(entry);
                }
                entry++;
            } while (remaining);
        }
    } else {
        handler->count = 0;
    }
    handler->freeCount = handler->count;
    handler->freeIndex = handler->count;
}
}   // namespace f4m_141326bb0

// @f4 0x141326cb0
namespace f4m_141326cb0 {
namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
struct StreamBuffer {
  void *pStart;
  void *pEnd;
  char *pCurrent;
};
} // namespace BSStorageDefs
class BSIntrusiveRefCounted {
public:
  volatile unsigned int uiRefCount;
};
class BSStorage {
public:
  virtual ~BSStorage();
  virtual void FUN_vslot1();
  virtual void FUN_vslot2();
  virtual void FUN_vslot3();
  virtual void FUN_vslot4();
  virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const void *apData);

  BSStorageDefs::ErrorCode WriteData(unsigned __int64 auiSize, const void *apData) {
    BSStorageDefs::ErrorCode eResult;
    if (UseStreamBuffer && upStreamBuffer) {
      eResult = PrepareStreamBuffer(auiSize);
      if (eResult == BSStorageDefs::kSuccess) {
        BSStorageDefs::StreamBuffer *pBuffer = upStreamBuffer;
        *reinterpret_cast<unsigned int *>(pBuffer->pCurrent) = *static_cast<const unsigned int *>(apData);
        pBuffer->pCurrent += auiSize;
      }
    } else {
      eResult = Write(auiSize, apData);
    }
    return eResult;
  }

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
  BSIntrusiveRefCounted kRefCount;
  BSStorageDefs::StreamBuffer *upStreamBuffer;
  bool UseStreamBuffer;
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pObject;
};
namespace BSScript {
class Object;
class IVirtualMachine;
class IVMSaveLoadInterface {
public:
  virtual ~IVMSaveLoadInterface();
};
} // namespace BSScript

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}
template <class Key, class Value> struct BSTScatterTableEntry {
  Key kKey;
  Value kValue;
  BSTScatterTableEntry *pNext;
};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
struct BSTScatterTableDefaultKVStorage {};
template <class Key, class Value> class BSTScatterTable {
public:
  typedef BSTScatterTableEntry<Key, Value> entry_type;
  class const_iterator {
  public:
    const_iterator(entry_type *apData, unsigned int auiCapacity) : pEntry(0), pEnd(0) {
      if (apData) {
        pEntry = apData;
        pEnd = apData + auiCapacity;
        while (!Done())
          ++pEntry;
      }
    }
    bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
    const_iterator &operator++() {
      do {
        ++pEntry;
      } while (pEntry < pEnd && !pEntry->pNext);
      return *this;
    }
    bool operator!=(const const_iterator &rhs) const { return pEntry != rhs.pEntry; }
    // The end position.
    const_iterator(entry_type *apEntry) : pEntry(apEntry), pEnd(apEntry) {}
    entry_type *pEntry;
    entry_type *pEnd;
  };
  template <class F> __forceinline void ForEach(F &arFunctor) const {
    const_iterator it = begin();
    const_iterator itEnd = end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
      eResult = arFunctor.FUN_141329aa0(it.pEntry->kKey, it.pEntry->kValue);
  }
  const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
  const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
  unsigned int QSize() const { return uiCapacity - uiFree; }

  unsigned int uiPad00;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  entry_type *pSentinel;
  unsigned __int64 uiAllocatorPad;
  entry_type *pEntries;
};
template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTable<Key, Value> {};

template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
struct BSTSingletonSDMBase {};
template <class T, template <class> class Policy>
struct BSTSingletonSDM : public Policy<T>, public BSTSingletonSDMBase {};
struct HolotapeChatterEvent;
struct HolotapePlayEvent;
struct TESContainerChangedEvent;
struct TESEquipEvent;
class GameVM;

namespace GameScript {
class HandlePolicy;
namespace Internal {
class InventoryFilter;
}
class InventoryEventHandler : public BSTEventSink<HolotapeChatterEvent>,
                              public BSTEventSink<HolotapePlayEvent>,
                              public BSTEventSink<TESContainerChangedEvent>,
                              public BSTEventSink<TESEquipEvent>,
                              public BSTSingletonSDM<InventoryEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
  typedef BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<Internal::InventoryFilter> > FilterMap;
  // The SaveGame lambda's captures; its call operator is out of line (a lambda type cannot be named here).
  struct SaveFilterFunctor {
    BSContainer::ForEachResult FUN_141329aa0(const BSTSmartPointer<BSScript::Object> &arObject,
                       const BSTSmartPointer<Internal::InventoryFilter> &arFilter) const;
    bool *pbResult;
    BSStorage *pStorage;
    const BSScript::IVMSaveLoadInterface *pInterface;
  };

  bool SaveGame(const BSScript::IVMSaveLoadInterface &arInterface, BSStorage &arStorage) const;

  GameVM *prGameVM;
  HandlePolicy *prHandlePolicy;
  BSTSmartPointer<BSScript::IVirtualMachine> pVM;
  mutable BSSpinLock InventoryFilterLock;
  FilterMap InventoryFilters;
};

// src: PC_PDB_2019 0x141326cb0
bool InventoryEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface &arInterface, BSStorage &arStorage) const {
  BSAutoLock<BSSpinLock> kLock(InventoryFilterLock);
  unsigned int uiCount = InventoryFilters.QSize();
  bool bResult = arStorage.WriteData(4, &uiCount) == BSStorageDefs::kSuccess;
  if (bResult) {
    SaveFilterFunctor kFunctor = {&bResult, &arStorage, &arInterface};
    InventoryFilters.ForEach(kFunctor);
  }
  return bResult;
}
} // namespace GameScript
}   // namespace f4m_141326cb0
