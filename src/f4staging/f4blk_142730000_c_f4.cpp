// src/f4staging/f4blk_142730000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <string.h>
#include <intrin.h>
#include <stddef.h>

// @f4 0x14273c3b0
namespace f4m_14273c3b0 {
namespace BSScript { class Object; namespace Internal { class VirtualMachine; } }

class MemoryManager {
    friend class BSScript::Object;

protected:
    static void UpdateInitState(char* a_manager, uint32_t* a_state);

public:
    void Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

namespace BSScript {
class Object {
public:
    ~Object();
    uint32_t DecRef();
    void operator delete(void* a_memory)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(a_memory, false);
    }

};
}

struct BSTSmartPointerIntrusiveRefCount;
struct BSTScatterTableDefaultKVStorage;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class S> struct BSTScatterTableEntry;
template <class E> struct BSTScatterTableHeapAllocator;
template <class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    void Reset()
    {
        T* old = ptr;
        if (old) {
            ptr = 0;
            if (old->DecRef() == 0) {
                delete old;
            }
        }
    }

    T* ptr;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr_14273c3b0;

template <class Traits>
class BSTScatterTableBase {
    friend class BSScript::Internal::VirtualMachine;

protected:
    bool GetAtImpl(const unsigned __int64& a_key, ObjectPtr_14273c3b0& a_value) const;

public:
    uint8_t unk00[0x30];
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, ObjectPtr_14273c3b0, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ObjectPtr_14273c3b0, BSTScatterTableDefaultKVStorage> >, 8> > ObjectTable_14273c3b0;

namespace BSScript { namespace Internal {
class VirtualMachine {
public:
    virtual bool GetObjectBySaveHandle(unsigned __int64 auiHandle, ObjectPtr_14273c3b0& arObj) const;

    uint8_t unk0008[0xbeb0 - 8];
    mutable BSSpinLock objectLock;                 // +0xbeb0
    uint8_t unkbeb8[0xbec0 - 0xbeb8];
    ObjectTable_14273c3b0 objects;         // +0xbec0
};
} }

// src: PC_PDB_2019 0x14273c3b0
// Looks the object up by its save handle (the result is cleared first), under the object lock.
bool BSScript::Internal::VirtualMachine::GetObjectBySaveHandle(unsigned __int64 auiHandle, ObjectPtr_14273c3b0& arObj) const
{
    BSAutoLock<BSSpinLock> guard(objectLock);
    arObj.Reset();
    return objects.GetAtImpl(auiHandle, arObj);
}
}   // namespace f4m_14273c3b0

// @f4 0x14273c490
namespace f4m_14273c490 {
namespace BSStringPool {
class Entry;
}
class BSFixedString {
public:
  BSStringPool::Entry *pData;
  BSFixedString();
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  const char *QString() const;
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, uint64_t, unsigned);
}
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *object = ptr;
    if (object && !object->DecRef())
      delete object;
  }
  const BSTSmartPointer &operator=(const BSTSmartPointer &);
};
namespace BSScript {
class Object {
public:
  unsigned DecRef();
  ~Object();
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
};
class ObjectTypeInfo {
public:
  uint64_t referenceData[2];
  BSFixedString name;
};
class TypeInfo {
public:
  enum RawType { None, ObjectType };
  RawType GetRawType() const;
  ObjectTypeInfo *GetObjectTypeInfo() const;
};
class IObjectHandlePolicy {
public:
  struct Methods {
    void *beforeEmptyHandle[6];
    uint64_t (*EmptyHandle)(const IObjectHandlePolicy *);
  } *methods;
};
class ICachedErrorMessage;
typedef BSTSmartPointer<Object> ObjectPtr;
class IVirtualMachine {
public:
  virtual ~IVirtualMachine();
  uint64_t refCount;
  virtual void vmSlot1() = 0;
  virtual void vmSlot2() = 0;
  virtual void vmSlot3() = 0;
  virtual void vmSlot4() = 0;
  virtual void vmSlot5() = 0;
  virtual void vmSlot6() = 0;
  virtual void vmSlot7() = 0;
  virtual void vmSlot8() = 0;
  virtual void vmSlot9() = 0;
  virtual void vmSlot10() = 0;
  virtual void vmSlot11() = 0;
  virtual void vmSlot12() = 0;
  virtual void vmSlot13() = 0;
  virtual void vmSlot14() = 0;
  virtual void vmSlot15() = 0;
  virtual void vmSlot16() = 0;
  virtual void vmSlot17() = 0;
  virtual void vmSlot18() = 0;
  virtual void vmSlot19() = 0;
  virtual void vmSlot20() = 0;
  virtual void vmSlot21() = 0;
  virtual void vmSlot22() = 0;
  virtual void vmSlot23() = 0;
  virtual void vmSlot24() = 0;
  virtual void vmSlot25() = 0;
  virtual void vmSlot26() = 0;
  virtual void vmSlot27() = 0;
  virtual void vmSlot28() = 0;
  virtual void vmSlot29() = 0;
  virtual void vmSlot30() = 0;
  virtual bool FindBoundObject(uint64_t, const char *, bool, ObjectPtr &,
                               bool) const = 0;
  virtual void vmSlot32() = 0;
  virtual void vmSlot33() = 0;
  virtual void vmSlot34() = 0;
  virtual void vmSlot35() = 0;
  virtual void vmSlot36() = 0;
  virtual void vmSlot37() = 0;
  virtual void vmSlot38() = 0;
  virtual void vmSlot39() = 0;
  virtual void vmSlot40() = 0;
  virtual void vmSlot41() = 0;
  virtual void vmSlot42() = 0;
  virtual void vmSlot43() = 0;
  virtual void vmSlot44() = 0;
  virtual void vmSlot45() = 0;
  virtual void vmSlot46() = 0;
  virtual void vmSlot47() = 0;
  virtual void vmSlot48() = 0;
  virtual void vmSlot49() = 0;
  virtual void vmSlot50() = 0;
  virtual void vmSlot51() = 0;
  virtual void vmSlot52() = 0;
  virtual void vmSlot53() = 0;
  virtual void vmSlot54() = 0;
  virtual void vmSlot55() = 0;
  virtual void vmSlot56() = 0;
  virtual void vmSlot57() = 0;
  virtual void vmSlot58() = 0;
  virtual void vmSlot59() = 0;
  virtual void vmSlot60() = 0;
  virtual void PostCachedErrorToLogger(const ICachedErrorMessage &,
                                       int) const = 0;
};
class IVMObjectBindInterface {
public:
  virtual ~IVMObjectBindInterface();
};
class IVMSaveLoadInterface {
public:
  virtual ~IVMSaveLoadInterface();
  virtual void saveSlot1() = 0;
  virtual void saveSlot2() = 0;
  virtual void saveSlot3() = 0;
  virtual void saveSlot4() = 0;
  virtual void saveSlot5() = 0;
  virtual void saveSlot6() = 0;
  virtual void saveSlot7() = 0;
  virtual void saveSlot8() = 0;
  virtual void saveSlot9() = 0;
  virtual bool GetObjectBySaveHandle(uint64_t, ObjectPtr &) const = 0;
  virtual bool GetObjectBySaveHandle(uint64_t, const TypeInfo &,
                                     ObjectPtr &) const = 0;
};
extern void FUN_14270a140(ICachedErrorMessage *);
class ICachedErrorMessage {
public:
  const void *vtable;
  ICachedErrorMessage();

  ~ICachedErrorMessage() { FUN_14270a140(this); }
};
namespace Internal {
class VirtualMachine;
struct SubstitutedObjectMessage {
  const VirtualMachine *vm;
  const uint64_t *objectHandle, *saveHandle;
  const BSFixedString *typeName;
};
extern const char DAT_14307f860;
class SubstitutionMessageBase : public ICachedErrorMessage {
public:
  SubstitutionMessageBase() { vtable = &DAT_14307f860; }
};
class CachedSubstitutionMessage : public SubstitutionMessageBase {
public:
  const SubstitutedObjectMessage *message;
  BSFixedString cache;
  CachedSubstitutionMessage(const SubstitutedObjectMessage &m) : message(&m) {}
};

struct SaveHandleTable {
  struct Entry {
    uint64_t key, value;
    Entry *next;
  };
  char hashPolicy[12];
  unsigned capacity, free, good;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool GetAt(const uint64_t &key, uint64_t &out) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *slot = entries + (hash & (capacity - 1));
      if (slot && slot->next) {
        do {
          if (slot->key == key) {
            found = slot;
            break;
          }
          slot = slot->next;
        } while (slot && slot != sentinel);
      }
    }
    Entry *result = 0;
    if (found)
      result = found;
    bool exists = result != 0;
    if (exists)
      out = result->value;
    return exists;
  }
};
class VirtualMachine : public IVirtualMachine,
                       public IVMObjectBindInterface,
                       public IVMSaveLoadInterface {
public:
  char runtimeInterfaces[0x90 - 0x20];
  IObjectHandlePolicy &rkHandlePolicy;
  char runtimeState[0xbec8 - 0x98];
  mutable BSSpinLock LoadTableLock;
  char LoadTable[0x30];
  SaveHandleTable LoadHandlesTable;
  bool GetObjectBySaveHandle(uint64_t, const TypeInfo &, ObjectPtr &) const;
  using IVMSaveLoadInterface::GetObjectBySaveHandle;
};
// src: PC_PDB_2019 0x14273c490
bool VirtualMachine::GetObjectBySaveHandle(uint64_t aHandle,
                                           const TypeInfo &aDesiredType,
                                           ObjectPtr &arObj) const {
  bool found = GetObjectBySaveHandle(aHandle, arObj);
  if (!found && aDesiredType.GetRawType() == TypeInfo::ObjectType) {
    ObjectTypeInfo *type = aDesiredType.GetObjectTypeInfo();
    if (type) {
      uint64_t empty = rkHandlePolicy.methods->EmptyHandle(&rkHandlePolicy);
      uint64_t cobjHandle = empty;
      {
        BSAutoLock<BSSpinLock> lock(LoadTableLock);
        LoadHandlesTable.GetAt(aHandle, cobjHandle);
      }
      if (cobjHandle != empty) {
        BSFixedString typeName(type->name);
        ObjectPtr spsubstituteObj;
        const char *name = typeName.QString();
        if (FindBoundObject(cobjHandle, name, false, spsubstituteObj, false)) {
          found = true;
          arObj = spsubstituteObj;
          SubstitutedObjectMessage message = {this, &cobjHandle, &aHandle,
                                              &typeName};
          CachedSubstitutionMessage error(message);
          PostCachedErrorToLogger(error, 1);
        }
      }
    }
  }
  return found;
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_14273c490

// @f4 0x14273c740
namespace f4m_14273c740 {
namespace BSScript { class Struct; namespace Internal { class VirtualMachine; } }

class MemoryManager {
    friend class BSScript::Struct;

protected:
    static void UpdateInitState(char* a_manager, uint32_t* a_state);

public:
    void Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

namespace BSScript {
class Struct {
public:
    ~Struct();
    void operator delete(void* a_memory)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(a_memory, false);
    }

    volatile long refCount;
};
}

struct BSTSmartPointerIntrusiveRefCount;
struct BSTScatterTableDefaultKVStorage;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class S> struct BSTScatterTableEntry;
template <class E> struct BSTScatterTableHeapAllocator;
template <class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    void Reset()
    {
        T* old = ptr;
        if (old) {
            ptr = 0;
            if (_InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
    }

    T* ptr;
};

typedef BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount> StructPtr_14273c740;

template <class Traits>
class BSTScatterTableBase {
    friend class BSScript::Internal::VirtualMachine;

protected:
    bool GetAtImpl(const unsigned __int64& a_key, StructPtr_14273c740& a_value) const;

public:
    uint8_t unk00[0x30];
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, StructPtr_14273c740, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, StructPtr_14273c740, BSTScatterTableDefaultKVStorage> >, 8> > StructTable_14273c740;

namespace BSScript { namespace Internal {
class VirtualMachine {
public:
    virtual bool GetStructBySaveHandle(unsigned __int64 auiHandle, StructPtr_14273c740& arpStruct) const;

    uint8_t unk0008[0xbeb0 - 8];
    mutable BSSpinLock structLock;                 // +0xbeb0
    uint8_t unkbeb8[0xbf20 - 0xbeb8];
    StructTable_14273c740 structs;         // +0xbf20
};
} }

// src: PC_PDB_2019 0x14273c740
// Looks the struct up by its handle (the result is cleared first), under the struct lock.
bool BSScript::Internal::VirtualMachine::GetStructBySaveHandle(unsigned __int64 auiHandle, StructPtr_14273c740& arpStruct) const
{
    BSAutoLock<BSSpinLock> guard(structLock);
    arpStruct.Reset();
    return structs.GetAtImpl(auiHandle, arpStruct);
}
}   // namespace f4m_14273c740

// @f4 0x14273c830
namespace f4m_14273c830 {
// BSScript::Internal::VirtualMachine::GetArrayBySaveHandle (0x14273c830): finds an array loaded from a save by its
// save handle.

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    unsigned int uiPrevious;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <>
struct BSTScatterTableDefaultHashPolicy<unsigned int>
{
    unsigned int operator()(const unsigned int& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    entry_type* FindIn(entry_type* apEntries, unsigned int uiHash, const key_type& kKey) const
    {
        entry_type* pFound = 0;
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindIn(pEntries, uiHash, kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    // Lets go of the object, deleting it with its last reference.
    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            if (!_InterlockedDecrement(&pOld->uiRefCount))
                delete pOld;
        }
    }

    BSTSmartPointer() : pPtr(0) {}
    __forceinline ~BSTSmartPointer()
    {
        if (pPtr && !pPtr->DecRef())
            delete pPtr;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pNew = arRhs.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
                delete pOld;
        }
        return *this;
    }

    T* pPtr;
};

namespace BSScript
{
    class Array
    {
    public:
        ~Array();
        long DecRef() { return _InterlockedDecrement(&uiRefCount); }

        void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

        volatile long uiRefCount;   // 00
    };

    namespace Internal
    {
        class VirtualMachine
        {
        public:
            // An array read from a save, waiting to be linked.
            struct LoadedArrayEntry
            {
                LoadedArrayEntry() : uiCount(0) {}

                BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount> spArray;  // 00
                unsigned int uiCount;                                               // 08
            };

            virtual bool GetArrayBySaveHandle(unsigned __int64 auiHandle, BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& arArray) const;

            char cPad0008[0xbea8];
            mutable BSSpinLock LoadTableLock;                                       // beb0
            char cPadbeb8[0x90];
            BSTHashMap<unsigned __int64, LoadedArrayEntry> ArrayLoadTable;          // bf48 (table at bf50)
        };
    }
}

// src: PC_PDB_2019 0x14273c830
bool BSScript::Internal::VirtualMachine::GetArrayBySaveHandle(unsigned __int64 auiHandle, BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& arArray) const
{
    BSAutoLock<BSSpinLock> kLock(LoadTableLock);
    LoadedArrayEntry arrayEntry;
    const bool bFound = ArrayLoadTable.GetValue(auiHandle, arrayEntry);
    arArray = arrayEntry.spArray;
    return bFound;
}
}   // namespace f4m_14273c830

// @f4 0x14273c9e0
namespace f4m_14273c9e0 {
namespace BSScript { class Stack; namespace Internal { class VirtualMachine; } }

class MemoryManager {
    friend class BSScript::Stack;

protected:
    static void UpdateInitState(char* a_manager, uint32_t* a_state);

public:
    void Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

namespace BSScript {
class Stack {
public:
    ~Stack();
    void operator delete(void* a_memory)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(a_memory, false);
    }

    volatile long refCount;
};
}

struct BSTSmartPointerIntrusiveRefCount;
struct BSTScatterTableDefaultKVStorage;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class S> struct BSTScatterTableEntry;
template <class E> struct BSTScatterTableHeapAllocator;
template <class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    void Reset()
    {
        T* old = ptr;
        if (old) {
            ptr = 0;
            if (_InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
    }

    T* ptr;
};

typedef BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> StackPtr_14273c9e0;

template <class Traits>
class BSTScatterTableBase {
    friend class BSScript::Internal::VirtualMachine;

protected:
    bool GetAtImpl(const unsigned int& a_key, StackPtr_14273c9e0& a_value) const;

public:
    uint8_t unk00[0x30];
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, StackPtr_14273c9e0, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, StackPtr_14273c9e0, BSTScatterTableDefaultKVStorage> >, 8> > StackTable_14273c9e0;

namespace BSScript { namespace Internal {
class VirtualMachine {
public:
    virtual bool GetStackByID(unsigned int auiStackID, StackPtr_14273c9e0& arStack) const;

    uint8_t unk0008[0xbd40 - 8];
    mutable BSSpinLock stackLock;                 // +0xbd40
    uint8_t unkbd48[0xbd50 - 0xbd48];
    StackTable_14273c9e0 stacks;         // +0xbd50
};
} }

// src: PC_PDB_2019 0x14273c9e0
// Looks the struct up by its handle (the result is cleared first), under the struct lock.
bool BSScript::Internal::VirtualMachine::GetStackByID(unsigned int auiStackID, StackPtr_14273c9e0& arStack) const
{
    BSAutoLock<BSSpinLock> guard(stackLock);
    arStack.Reset();
    return stacks.GetAtImpl(auiStackID, arStack);
}
}   // namespace f4m_14273c9e0

// @f4 0x14273cb10
namespace f4m_14273cb10 {
extern __declspec(thread) int DAT_146a8c9c0;
struct Context { int previous;Context(int value):previous(DAT_146a8c9c0){DAT_146a8c9c0=value;}~Context(){DAT_146a8c9c0=previous;} };

extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;

struct Created_FUN_14276e230 {virtual void Destroy(unsigned);long count;char rest[0x44];Created_FUN_14276e230(void*,void*,void*);static void* operator new(size_t size){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0(size,0,false);}};
struct Owner_FUN_14273cb10 {char first[0x68];void* context;bool FUN_14273cb10(void*,Created_FUN_14276e230**);};
bool Owner_FUN_14273cb10::FUN_14273cb10(void* arg,Created_FUN_14276e230** output){Context scope(0x13);Created_FUN_14276e230* result=new Created_FUN_14276e230(arg,reinterpret_cast<char*>(this)-0x18,context);Created_FUN_14276e230* old=*output;if(result!=old){if(result)_InterlockedIncrement(&result->count);*output=result;if(old && !_InterlockedDecrement(&old->count))old->Destroy(1);}return true;}
}   // namespace f4m_14273cb10
