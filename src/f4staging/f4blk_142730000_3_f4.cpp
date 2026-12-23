// src/f4staging/f4blk_142730000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <type_traits>
#include <functional>

// @f4 0x142733100
namespace f4m_142733100 {
// BSScript::Internal::VirtualMachine::GetScriptStructTypeNoLoad (0x142733100): the struct type of a name, but only
// when it is already loaded and linked.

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
        entry_type* pEntry = FindImpl(kKey, uiHash);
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

    T* pPtr;
};

namespace BSScript
{
    class StructTypeInfo
    {
    public:
        enum LinkValidState
        {
            kNotLinked = 0,
            kCurrentlyLinking = 1,
            kLinkedInvalid = 2,
            kLinkedValid = 3
        };

        virtual ~StructTypeInfo();

        bool IsLinked() const { return eLinkedValid == kLinkedInvalid || eLinkedValid == kLinkedValid; }

        volatile long uiRefCount;           // 08
        char cPad0c[0x5c];
        LinkValidState eLinkedValid;        // 68
    };

    namespace Internal
    {
        class VirtualMachine
        {
        public:
            virtual bool GetScriptStructTypeNoLoad(const BSFixedString& asStructTypeName, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>& arStructType) const;

            char cPad008[0xb8];
            mutable BSSpinLock kTypeInfoLock;                                                           // c0
            char cPad0c8[0xd0];
            BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> > kStructTypeMap;   // 198
        };
    }
}

// src: PC_PDB_2019 0x142733100
bool BSScript::Internal::VirtualMachine::GetScriptStructTypeNoLoad(const BSFixedString& asStructTypeName, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>& arStructType) const
{
    MemoryContextScope kContext(0x12);
    BSAutoLock<BSSpinLock> kLock(kTypeInfoLock);
    if (!kStructTypeMap.GetAt(asStructTypeName, arStructType) || !arStructType.pPtr || !arStructType.pPtr->IsLinked() || arStructType.pPtr->eLinkedValid != StructTypeInfo::kLinkedValid)
        arStructType.Reset();
    return arStructType.pPtr != 0;
}
}   // namespace f4m_142733100

// @f4 0x1427334b0
namespace f4m_1427334b0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned saved;
  explicit MemoryContext(unsigned aId) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = aId; }
  ~MemoryContext() { DAT_146a8c9c0 = saved; }
};

class BSFixedString;
extern unsigned FUN_142761d40(void *aSelf, const void *aValue);

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer;

namespace BSScript {
class StructTypeInfo {
public:
  virtual ~StructTypeInfo();
  volatile long refCount;
  char pad[0x24];
  unsigned numVars;
};
class Struct;
namespace Internal {
class VirtualMachine;
}
} // namespace BSScript

template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    T *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
  void Reset() {
    T *p = pObject;
    if (p) {
      pObject = 0;
      if (_InterlockedDecrement(&p->refCount) == 0)
        delete p;
    }
  }
  const BSTSmartPointer &operator=(T *apObject);
  T *pObject;
};

namespace BSScript {
typedef BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> StructTypeInfoPointer;
typedef BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount> StructPointer;

class Struct {
public:
  volatile long refCount;
  BSSpinLock StructLock;
  char pad[4];
  StructTypeInfoPointer pType;
  bool bConstructed;
  bool bValid;

  ~Struct();
  static void *operator new(size_t, const StructTypeInfoPointer &aType) {
    unsigned uiVars = aType.pObject->numVars;
    return MemoryManager::Instance().Allocate((static_cast<unsigned __int64>(uiVars) + 2) << 4, 0, false);
  }
  static void operator delete(void *apMem, const StructTypeInfoPointer &) { MemoryManager::Instance().Deallocate(apMem, false); }
  static void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

private:
  friend class Internal::VirtualMachine;
  Struct(const StructTypeInfoPointer &aType);
  void Construct();
};

namespace Internal {
class VirtualMachine {
public:
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual bool GetScriptStructType(const BSFixedString &asName, StructTypeInfoPointer &arType);
  virtual bool CreateStruct(const BSFixedString &asStructTypeName, StructPointer &arNewStruct);

  char pad0[0xbe58 - 8];
  BSSpinLock StructsLock;
  char pad1[8];
  char AllStructs[0x18];
};

// src: PC_PDB_2019 0x1427334b0
bool VirtualMachine::CreateStruct(const BSFixedString &asStructTypeName, StructPointer &arNewStruct) {
  MemoryContext context(0x14);
  arNewStruct.Reset();
  StructTypeInfoPointer pstructType;
  bool bSuccess = GetScriptStructType(asStructTypeName, pstructType);
  if (bSuccess) {
    arNewStruct = new (pstructType) Struct(pstructType);
    if (arNewStruct.pObject) {
      arNewStruct.pObject->Construct();
      BSAutoLock<BSSpinLock> lock(StructsLock);
      FUN_142761d40(&AllStructs, &arNewStruct);
    } else {
      bSuccess = false;
    }
  }
  return bSuccess;
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_1427334b0

// @f4 0x142733670
namespace f4m_142733670 {
namespace BSStringPool { class Entry; }

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apPtr)
    {
        _InterlockedIncrement(&apPtr->iRefCount);
    }

    template <class T>
    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(&apPtr->iRefCount) == 0)
            delete apPtr;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pold = pPtr;
        if (pold)
            RefManager::Release(pold);
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

namespace BSScript {

class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    volatile long iRefCount;
};

class StructTypeInfo
{
public:
    virtual ~StructTypeInfo();

    volatile long iRefCount;
};

class Array;

class TypeInfo
{
public:
    // Value names are guesses; the numbers come from the code.
    enum RawType
    {
        kNone = 0,
        kObject = 1,
        kStruct = 7
    };

    TypeInfo(RawType aeType) : uiRawType(0) { eRawType = aeType; }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& arObjectType, bool abArray);
    TypeInfo(const BSTSmartPointer<StructTypeInfo>& arStructType, bool abArray);

    union
    {
        RawType eRawType;
        uint64_t uiRawType;
    };
};

class IVirtualMachine
{
public:
    // Placeholder slots: this function uses only the two type lookups.
    virtual ~IVirtualMachine();
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual bool GetScriptObjectType(const BSFixedString& asTypeName, BSTSmartPointer<ObjectTypeInfo>& arType);
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    // Name inferred: the slot before GetScriptStructTypeNoLoad, like the GetScriptObjectType pair.
    virtual bool GetScriptStructType(const BSFixedString& asTypeName, BSTSmartPointer<StructTypeInfo>& arType);
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual bool CreateArray(TypeInfo::RawType aeElementType, const BSFixedString& asElementObjectTypeName,
                             unsigned int auiElementCount, BSTSmartPointer<Array>& arNewArray);
};

namespace Internal {

class VirtualMachine : public IVirtualMachine
{
public:
    virtual bool CreateArray(TypeInfo::RawType aeElementType, const BSFixedString& asElementObjectTypeName,
                             unsigned int auiElementCount, BSTSmartPointer<Array>& arNewArray);

private:
    bool CreateArrayImpl(const TypeInfo& akType, unsigned int auiElementCount, BSTSmartPointer<Array>& arNewArray);

    // The bases and the members before kArraysLock (pdb offset 0xbe80) are not modelled here.
    char aUnknown08[0xbe80 - 8];
    BSSpinLock kArraysLock;
};

// src: PC_PDB_2019 0x142733670
bool VirtualMachine::CreateArray(TypeInfo::RawType aeElementType, const BSFixedString& asElementObjectTypeName,
                                 unsigned int auiElementCount, BSTSmartPointer<Array>& arNewArray)
{
    TypeInfo newType(aeElementType);
    bool bResult = true;
    if (aeElementType == TypeInfo::kObject)
    {
        BSTSmartPointer<ObjectTypeInfo> pobjType;
        bResult = GetScriptObjectType(asElementObjectTypeName, pobjType) && pobjType;
        if (bResult)
            newType = TypeInfo(pobjType, false);
    }
    else if (aeElementType == TypeInfo::kStruct)
    {
        BSTSmartPointer<StructTypeInfo> pstructType;
        bResult = GetScriptStructType(asElementObjectTypeName, pstructType) && pstructType;
        if (bResult)
            newType = TypeInfo(pstructType, false);
    }
    if (bResult)
    {
        BSAutoLock<BSSpinLock> kLock(kArraysLock);
        bResult = CreateArrayImpl(newType, auiElementCount, arNewArray);
    }
    return bResult;
}

}
}
}   // namespace f4m_142733670

// @f4 0x142733b30
namespace f4m_142733b30 {
// src: PC_PDB_2019
class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return entry == other.entry; }
    bool operator!=(const BSFixedString& other) const { return !(*this == other); }

    const void* entry; // src: reasoned, interned string identity
};

extern "C"
{
    void FUN_141b41ca0(BSFixedString* string);
    void FUN_141b41d40(BSFixedString* string, const char* text);
    void FUN_141b41e60(BSFixedString* string);
    void FUN_141b41e70(BSFixedString* string, const char* text);
    void FUN_141b41ed0(BSFixedString* string, const BSFixedString* other);
}

extern BSFixedString DAT_14671e9f8;
extern const char DAT_14307e210[];
extern const char DAT_14307e290[];
extern const char DAT_14307e300[];
extern const char DAT_14307e370[];

// src: PC_PDB_2019
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

namespace BSCRC32
{
    // src: PC_PDB_2019
    void GenerateCRC(unsigned int& crc, unsigned __int64 key, unsigned int seed);
}

// src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* pointer)
    {
        _InterlockedIncrement(&pointer->refCount);
    }

    template <class T>
    static void Release(T* pointer)
    {
        if (_InterlockedDecrement(&pointer->refCount) == 0)
            delete pointer;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer // src: PC_PDB_2019
{
public:
    BSTSmartPointer() : pointer(0) {}
    void Release()
    {
        T* value = pointer;
        if (value && _InterlockedDecrement(&value->refCount) == 0)
            delete value;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        if (pointer != other.pointer)
        {
            if (pointer)
                RefCount::Release(pointer);
            pointer = other.pointer;
            if (pointer)
                RefCount::Acquire(pointer);
        }
        return *this;
    }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer; // src: reasoned, managed object
};

namespace BSScript
{
    class IFunction // src: modding community
    {
    public:
        virtual ~IFunction();
        virtual void GetName() const = 0;
        virtual void GetObjectTypeName() const = 0;
        virtual void GetStateName() const = 0;
        virtual void GetReturnType() const = 0;
        virtual void GetParamCount() const = 0;
        virtual void GetParam() const = 0;
        virtual void GetStackFrameSize() const = 0;
        virtual bool GetIsNative() const = 0;
        virtual bool GetIsStatic() const = 0;
        virtual bool GetIsEmpty() const = 0;
        virtual void GetFunctionType() const = 0;
        virtual void GetUserFlags() const = 0;
        virtual void GetDocString() const = 0;
        virtual void InsertLocals() = 0;
        virtual void Call() = 0;
        virtual void GetSourceFilename() const = 0;
        virtual void TranslateIPToLineNumber() const = 0;
        virtual void GetVarNameForStackIndex() const = 0;
        virtual bool CanBeCalledFromTasklets() const = 0;
        virtual void SetCallableFromTasklets(bool callable) = 0;

        long refCount; // src: reasoned, intrusive reference count
    };

    class ObjectTypeInfo // src: PC_PDB_2019
    {
    public:
        virtual ~ObjectTypeInfo();
        bool GetStaticFunction(const BSFixedString& name, BSTSmartPointer<IFunction>& function,
                               bool searchParents) const;
        bool GetStateFunction(const BSFixedString& state, const BSFixedString& name,
                              BSTSmartPointer<IFunction>& function, bool searchParents) const;

        long refCount; // src: reasoned, intrusive reference count
    };

    class ICachedErrorMessage // src: PC_PDB_2019
    {
    public:
        ICachedErrorMessage() throw();
        virtual ~ICachedErrorMessage() throw();
        virtual const BSFixedString& GetErrorMessage() const = 0;
    };

    namespace Internal
    {
        // src: reasoned, lifetime of an interned diagnostic message
        class CachedErrorString : public BSFixedString
        {
        public:
            CachedErrorString() { FUN_141b41ca0(this); }
            ~CachedErrorString() { FUN_141b41e60(this); }
        };

        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage // src: RTTI
        {
        public:
            explicit CachedErrorMessageImpl(T message) : source(message) {}
            virtual const BSFixedString& GetErrorMessage() const;

        private:
            T source; // src: reasoned, source of the cached message
            CachedErrorString cachedMessage; // src: reasoned, interned diagnostic text
        };
    }

    class ErrorLogger // src: PC_PDB_2019
    {
    public:
        enum Severity { Info, Warning, Error }; // src: reasoned, diagnostic levels

        template <class T>
        void PostError(T message, Severity severity)
        {
            const Internal::CachedErrorMessageImpl<T> cached(message);
            PostCachedError(cached, severity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& message, Severity severity) throw(); // Q14: nonthrowing logging call
    };

    namespace Internal
    {
        // src: reasoned, scatter table of interned object type names
        struct ObjectTypeMap
        {
            struct Entry
            {
                BSFixedString key;
                BSTSmartPointer<ObjectTypeInfo> value;
                const Entry* next;
            };

            __forceinline const Entry* FindEntry(const BSFixedString& key) const
            {
                unsigned int crc;
                BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key.entry), 0);
                const Entry* found = 0;
                if (entries)
                {
                    const Entry* entry = &entries[(capacity - 1) & crc];
                    if (entry && entry->next)
                    {
                        do
                        {
                            if (entry->key == key)
                            {
                                found = entry;
                                break;
                            }
                            entry = entry->next;
                        } while (entry && entry != end);
                    }
                }
                return found;
            }

            __forceinline bool GetAt(const BSFixedString& key, BSTSmartPointer<ObjectTypeInfo>& value) const
            {
                const Entry* entry = FindEntry(key);
                bool found = entry != 0;
                if (found)
                    value = entry->value;
                return found;
            }

            size_t allocatorState;
            unsigned int freeCount;
            unsigned int capacity;
            unsigned int lastFree;
            const Entry* end;
            size_t allocatorCapacity;
            const Entry* entries;
        };

    }

    // src: PC_PDB_2019, virtual machine interface bases
    class IVirtualMachine
    {
    protected:
        virtual ~IVirtualMachine();
        long referenceCount; // src: reasoned, intrusive reference count
    };

    class IVMObjectBindInterface { public: virtual ~IVMObjectBindInterface(); };
    class IVMSaveLoadInterface { public: virtual ~IVMSaveLoadInterface(); };
    class IVMDebugInterface { public: virtual ~IVMDebugInterface(); };

    struct StatsEvent; // src: PC_PDB_2019
    class IMemoryPagePolicy;
    class IObjectHandlePolicy;
    class ObjectBindPolicy;
    class IClientVM;
    class IStackCallbackSaveInterface;
    class IProfilePolicy;
    class ISavePatcherInterface;

}

// src: modding community, event sink lists and pending changes
template <class Event>
class BSTEventSource
{
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
    {};

    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    bool notifying;
};

namespace BSScript
{
    namespace Internal
    {
        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface,
                               public IVMSaveLoadInterface, public IVMDebugInterface,
                               public BSTEventSource<StatsEvent> // src: PC_PDB_2019
        {
        public:
            virtual void SetCallableFromTasklets(const char* asObjectName, const char* asStateName,
                                                 const char* asFunctionName, bool abTaskletCallable);

        private:
            ErrorLogger& rkErrorLogger;
            IMemoryPagePolicy& rkMemoryPagePolicy;
            IObjectHandlePolicy& rkHandlePolicy;
            ObjectBindPolicy& rkObjectBindPolicy;
            IClientVM& rkClientVM;
            IStackCallbackSaveInterface& rkStackCallbackSaveInterface;
            IProfilePolicy* pProfilePolicy;
            ISavePatcherInterface& rkSavePatcherInterface;
            BSSpinLock kTypeInfoLock;
            std::aligned_storage<160, 8>::type kLinker; // src: PC_PDB_2019
            ObjectTypeMap kObjectTypeMap;
        };

        // src: PC_PDB_2019 0x142733b30
        void VirtualMachine::SetCallableFromTasklets(const char* asObjectName, const char* asStateName,
                                                     const char* asFunctionName, bool abTaskletCallable)
        {
            BSFixedString sobjFixed;
            FUN_141b41d40(&sobjFixed, asObjectName);
            BSFixedString sstateFixed;
            FUN_141b41ca0(&sstateFixed);
            if (asStateName && *asStateName)
                FUN_141b41e70(&sstateFixed, asStateName);
            else
                FUN_141b41ed0(&sstateFixed, &DAT_14671e9f8);

            BSTSmartPointer<ObjectTypeInfo> objectType;
            {
                BSAutoLock<BSSpinLock> lock(kTypeInfoLock);
                if (kObjectTypeMap.GetAt(sobjFixed, objectType) && objectType.get())
                {
                    BSTSmartPointer<IFunction> pfunc;
                    BSFixedString sfuncFixed;
                    FUN_141b41d40(&sfuncFixed, asFunctionName);
                    if ((sstateFixed == DAT_14671e9f8 &&
                         objectType->GetStaticFunction(sfuncFixed, pfunc, false) && pfunc.get()) ||
                        (objectType->GetStateFunction(sstateFixed, sfuncFixed, pfunc, false) && pfunc.get()))
                    {
                        pfunc->SetCallableFromTasklets(abTaskletCallable);
                    }
                    else
                    {
                        char sbuffer[1024];
                        if (sstateFixed == DAT_14671e9f8)
                            FormatTextBuffer(sbuffer, sizeof(sbuffer), DAT_14307e210, asFunctionName, asObjectName);
                        else
                            FormatTextBuffer(sbuffer, sizeof(sbuffer), DAT_14307e290, asFunctionName,
                                             asStateName, asObjectName);
                        rkErrorLogger.PostError(static_cast<char*>(sbuffer), ErrorLogger::Error);
                    }
                    FUN_141b41e60(&sfuncFixed);
                    pfunc.Release();
                }
                else
                {
                    char sbuffer[1024];
                    if (sstateFixed == DAT_14671e9f8)
                        FormatTextBuffer(sbuffer, sizeof(sbuffer), DAT_14307e300, asObjectName, asFunctionName);
                    else
                        FormatTextBuffer(sbuffer, sizeof(sbuffer), DAT_14307e370, asObjectName,
                                         asFunctionName, asStateName);
                    rkErrorLogger.PostError(static_cast<char*>(sbuffer), ErrorLogger::Error);
                }
            }
            objectType.Release();
            FUN_141b41e60(&sstateFixed);
            FUN_141b41e60(&sobjFixed);
        }
    }
}
}   // namespace f4m_142733b30

// @f4 0x142733eb0
namespace f4m_142733eb0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTThreadScrapFunction: a std::function kept on the thread's scrap heap)
template <class Signature>
class BSTThreadScrapFunction : public std::function<Signature>
{
};

namespace BSScript
{
    // src: PC_PDB_2019 (class BSScript::Object)
    class Object
    {
    public:
        void IncRef();
    };
}

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    const BSTSmartPointer& operator=(T* apObject);

    T* pObject;
};

namespace BSScript
{
    namespace Internal
    {
        // A script attached to a bound object; the low bit of the pointer is a flag.
        // src: PC_PDB_2019 (class BSScript::Internal::AttachedScript)
        class AttachedScript : public BSTSmartPointer<Object>
        {
        public:
            AttachedScript(const AttachedScript& arScript) : BSTSmartPointer<Object>(arScript.GetObject())
            {
                Bits() = arScript.Bits();
            }
            ~AttachedScript();
            void* FUN_142761180(unsigned int auiFlags);   // the scalar deleting destructor; 0 only destroys

            AttachedScript& operator=(const AttachedScript& arScript)
            {
                const unsigned __int64 uiBits = arScript.Bits();
                Bits() &= ~static_cast<unsigned __int64>(1);
                BSTSmartPointer<Object>::operator=(reinterpret_cast<Object*>(uiBits & ~static_cast<unsigned __int64>(1)));
                Bits() = uiBits;
                return *this;
            }

            Object* GetObject() const { return reinterpret_cast<Object*>(Bits() & ~static_cast<unsigned __int64>(1)); }

        private:
            unsigned __int64& Bits() { return *reinterpret_cast<unsigned __int64*>(&pObject); }
            const unsigned __int64& Bits() const { return *reinterpret_cast<const unsigned __int64*>(&pObject); }
        };

        // src: PC_PDB_2019 (BSTSmallSharedArray<T>: one element is kept in place, more are shared)
        template <class T>
        class BSTSmallSharedArray
        {
        public:
            BSTSmallSharedArray() : uiSize(0) {}
            ~BSTSmallSharedArray()
            {
                if (uiSize == 1)
                    Single().FUN_142761180(0);
            }

            BSTSmallSharedArray& operator=(const BSTSmallSharedArray& arArray)
            {
                if (arArray.uiSize == 1)
                {
                    if (uiSize == 1)
                        Single() = arArray.Single();
                    else
                        new (&Single()) T(arArray.Single());
                }
                else
                {
                    if (uiSize == 1)
                        Single().FUN_142761180(0);
                    pData = arArray.pData;
                }
                uiSize = arArray.uiSize;
                return *this;
            }

            unsigned int size() const { return uiSize; }
            const T* data() const { return uiSize > 1 ? pData : &Single(); }

        private:
            T& Single() { return *reinterpret_cast<T*>(&pData); }
            const T& Single() const { return *reinterpret_cast<const T*>(&pData); }

            unsigned int uiSize;   // 0x00
            T* pData;              // 0x08: the shared elements, or the one element itself
        };

        typedef BSTSmallSharedArray<AttachedScript> AttachedScriptArray;

        // src: PC_PDB_2019 (BSTHashMap<VMHandle, BSTSmallSharedArray<AttachedScript>>: the capacity at 0x0c,
        // the end-of-chain entry at 0x18, the entries at 0x28)
        class AttachedScriptMap
        {
        public:
            struct Entry
            {
                unsigned __int64 uiKey;
                AttachedScriptArray kValue;
                Entry* pNext;
            };

            // The entry of the key, or null.
            __forceinline Entry* Find(const unsigned __int64& arKey) const
            {
                unsigned int uiCRC;
                BSCRC32::GenerateCRC(uiCRC, arKey, 0);
                Entry* pFound = 0;
                if (pEntries)
                {
                    Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
                    if (pEntry && pEntry->pNext)
                    {
                        do
                        {
                            if (pEntry->uiKey == arKey)
                            {
                                pFound = pEntry;
                                break;
                            }
                            pEntry = pEntry->pNext;
                        } while (pEntry && pEntry != pSentinel);
                    }
                }
                return pFound;
            }

            // Copies the key's value to arValue; whether the key is in the map.
            __forceinline bool GetAt(const unsigned __int64& arKey, AttachedScriptArray& arValue) const
            {
                Entry* pEntry = Find(arKey);
                const bool bFound = pEntry != 0;
                if (bFound)
                    arValue = pEntry->kValue;
                return bFound;
            }

            char cData00[0x0c];
            unsigned int uiCapacity;   // 0x0c
            unsigned int uiFree;       // 0x10
            char cData14[0x04];
            Entry* pSentinel;          // 0x18
            char cData20[0x08];
            Entry* pEntries;           // 0x28
        };

        // src: PC_PDB_2019 (class BSScript::Internal::VirtualMachine)
        class VirtualMachine
        {
        public:
            virtual void ForEachBoundObject(unsigned __int64 aCObjHandle,
                const BSTThreadScrapFunction<BSContainer::ForEachResult(Object*)>& aFunctor);

            char cData08[0xbdf8 - 0x08];
            BSSpinLock kAttachedScriptsLock;        // 0xbdf8
            AttachedScriptMap kAttachedScripts;     // 0xbe00
        };
    }
}

// Calls the functor on each object bound to the handle until it returns Stop.
// src: PC_PDB_2019 0x142733eb0
void BSScript::Internal::VirtualMachine::ForEachBoundObject(unsigned __int64 aCObjHandle,
    const BSTThreadScrapFunction<BSContainer::ForEachResult(Object*)>& aFunctor)
{
    BSAutoLock<BSSpinLock> kLock(kAttachedScriptsLock);
    AttachedScriptArray attachedList;
    if (kAttachedScripts.GetAt(aCObjHandle, attachedList))
    {
        const AttachedScript* pScripts = attachedList.data();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (unsigned int i = 0; i < attachedList.size() && eResult == BSContainer::Continue; ++i)
            eResult = aFunctor(pScripts[i].GetObject());
    }
}
}   // namespace f4m_142733eb0
