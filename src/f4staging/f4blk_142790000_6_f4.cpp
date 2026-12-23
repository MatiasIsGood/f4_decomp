// src/f4staging/f4blk_142790000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1427962a0
namespace f4m_1427962a0 {
// The reference count shared by the engine's intrusively counted classes.
class BSIntrusiveRefCounted {
public:
    void IncRef() { _InterlockedIncrement(&iRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&iRefCount); }

    volatile long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (object->DecRef() == 0)
            delete object;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            RefManager::Release(object);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) { return *this = rhs.pPtr; }
    BSTSmartPointer& operator=(T* object)
    {
        T* old = pPtr;
        if (object != old) {
            if (object)
                RefManager::Acquire(object);
            pPtr = object;
            if (old)
                RefManager::Release(old);
        }
        return *this;
    }
    void Reset()
    {
        T* old = pPtr;
        if (old) {
            pPtr = 0;
            RefManager::Release(old);
        }
    }

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace BSScript {

// src: PC_PDB_2019 (vtable, then BSIntrusiveRefCounted at 8)
class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

// src: PC_PDB_2019 (vtable, BSIntrusiveRefCounted at 8, name, parent type)
class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();

    ObjectTypeInfo* GetParent() const { return pParentTypeInfo; }
    bool GetStateFunction(const BSFixedString& asStateName, const BSFixedString& asFunctionName,
                          BSTSmartPointer<IFunction>& arFunction, bool abAllowParentStates) const;

    BSFixedString sName;
    ObjectTypeInfo* pParentTypeInfo;
};

}  // namespace BSScript

extern const BSFixedString DAT_14671eb68;   // the empty state's name

namespace BSScript {
namespace Internal {
namespace {

// Finds the type in apSourceType's ancestry, topmost first, that defines asFunctionName.
// src: PC_PDB_2019 0x1427962a0
bool FindTypeForFunctionDefinition(const BSTSmartPointer<ObjectTypeInfo>& apSourceType, const BSFixedString& asFunctionName,
                                   BSTSmartPointer<ObjectTypeInfo>& arOutType)
{
    bool found = false;
    arOutType.Reset();
    if (apSourceType) {
        BSTSmartPointer<ObjectTypeInfo> pparentType;
        pparentType = apSourceType->GetParent();
        if (pparentType && FindTypeForFunctionDefinition(pparentType, asFunctionName, arOutType)) {
            found = true;
        } else {
            BSTSmartPointer<IFunction> pdummy;
            found = apSourceType->GetStateFunction(DAT_14671eb68, asFunctionName, pdummy, true);
            if (found)
                arOutType = apSourceType;
        }
    }
    return found;
}

}  // namespace
}  // namespace Internal
}  // namespace BSScript
}   // namespace f4m_1427962a0

// @f4 0x142796b60
namespace f4m_142796b60 {
// src: modding community (the engine's pooled string handle)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* text);
    const char* QString() const;

    void* pData;
};

class FixedLengthMemoryManagementPol {};

// A string in a fixed buffer of N characters.  src: PC_PDB_2019 (BSStringT<char,1024,FixedLengthMemoryManagementPol>)
template <class T, int N, class MemoryPolicy>
class BSStringT : public MemoryPolicy {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() { pString = 0; }

    int SPrintF(const char* format, ...);
    const T* QString() const { return pString ? pString : ""; }

private:
    T fixedBuffer[N];
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

template <class T> class BSTSmartPointer;

namespace BSScript {

class Object {
public:
    void CastToString(char* buffer, uint32_t bufferSize, bool quoteStrings) const;
};

// src: modding community (vtable order: ConvertHandleToString is slot 15)
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Unknown0C();
    virtual void Unknown0D();
    virtual void Unknown0E();
    virtual void ConvertHandleToString(uint64_t handle, BSFixedString& name) const = 0;
};

// src: modding community (vtable order: GetObjectHandlePolicy is slot 52); the earlier slots are not modelled yet
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Unknown0C();
    virtual void Unknown0D();
    virtual void Unknown0E();
    virtual void Unknown0F();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown1A();
    virtual void Unknown1B();
    virtual void Unknown1C();
    virtual void Unknown1D();
    virtual void Unknown1E();
    virtual void Unknown1F();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown2A();
    virtual void Unknown2B();
    virtual void Unknown2C();
    virtual void Unknown2D();
    virtual void Unknown2E();
    virtual void Unknown2F();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual IObjectHandlePolicy& GetObjectHandlePolicy() const = 0;
};

}  // namespace BSScript

template <class T>
class BSTSmartPointer {
public:
    T* pPtr;
};

// The lambda in BSScript/BSScriptInternalEventRelay.cpp that describes one registration: what it captures, in order.
class lambda_3a5d9d4ffdb182da59eac70a88bd4d9a {
public:
    void operator()(BSFixedString& arMessage) const;

private:
    const char* pPrefix;
    uint64_t aEventSource;
    const BSTSmartPointer<BSScript::Object>& spobject;
    const BSFixedString& aEventName;
    BSScript::IVirtualMachine& arVM;
};

// src: PC_PDB_2019 0x142796b60
void lambda_3a5d9d4ffdb182da59eac70a88bd4d9a::operator()(BSFixedString& arMessage) const
{
    char buffer[1024];
    spobject.pPtr->CastToString(buffer, 1024, false);

    BSFixedString objectName;
    arVM.GetObjectHandlePolicy().ConvertHandleToString(aEventSource, objectName);

    BSStringT<char, 1024, FixedLengthMemoryManagementPol> sourceObjString;
    sourceObjString.SPrintF("%s%s registered for %s from %s", pPrefix, buffer, aEventName.QString(), objectName.QString());
    arMessage = sourceObjString.QString();
}
}   // namespace f4m_142796b60

// @f4 0x142796f30
namespace f4m_142796f30 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSStringPool
{
class Entry;
}

// src: PC_PDB_2019 (BSFixedString: the pooled string entry; assignment bound in the symbol map)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arRHS);

    BSStringPool::Entry* pData;
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer; assignment bound in the symbol map)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS);
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTScatterTable building blocks: an entry is the key/value storage, then the chain pointer)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    ~BSTScatterTableDefaultKVStorage();

    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTSetKeyValuePolicy
{
    Key key;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >
{
    unsigned int operator()(const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pPtr), 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct AlwaysMatchFunctor
    {
    };

    unsigned int QSize() const { return uiCapacity - uiFree; }

    // src: reasoned name (an empty slot below the end)
    static bool IsUnoccupied(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }
    // the first occupied slot at or after apEntry (kept copy e.g. 0x141735b20)
    // Q14: the condition in an inline call keeps the game's top-tested loop
    static Entry* GetOccupied(Entry* apEntry, const Entry* apEnd)
    {
        while (IsUnoccupied(apEntry, apEnd))
            ++apEntry;
        return apEntry;
    }
    static void DestructEntry(Entry* apEntry) { apEntry->~Entry(); }

    template <class Functor>
    bool ConditionalRemoveAt(Entry* apTable, unsigned int auiHashValue, const Key& akKey, Functor& aFunctor);

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    Entry* pSentinel;           // 0x10
};

// src: reasoned name (the iterators' common base with a user destructor)
// Q14: the destructor keeps the iterator in its home slot through the optimizer, as the game's code does (the remove
// path keeps its null test of the current entry)
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Key Key;
    typedef typename Kernel::Entry Entry;

    // src: PC_PDB_2019 (BSTScatterTableBase<>::Iterator: the current slot and the end of the table)
    struct Iterator : public BSTIteratorBase
    {
        Iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        // Q14: member-wise assignment (the implicit one copies the removal result through a stack temporary)
        Iterator& operator=(const Iterator& arOther)
        {
            pEntry = arOther.pEntry;
            pEnd = arOther.pEnd;
            return *this;
        }
        Iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const Iterator& arOther) const { return pEntry != arOther.pEntry; }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    Iterator begin()
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (pTable)
        {
            pEntry = pTable;
            pEnd = pTable + this->uiCapacity;
            pEntry = Kernel::GetOccupied(pEntry, pEnd);
        }
        return Iterator(pEntry, pEnd);
    }
    Iterator end()
    {
        Entry* pEnd = pTable ? pTable + this->uiCapacity : 0;
        return Iterator(pEnd, pEnd);
    }

    bool RemoveImpl(const Key& akKey)
    {
        typename Kernel::AlwaysMatchFunctor kMatch;
        return Kernel::ConditionalRemoveAt(pTable, (*this)(akKey), akKey, kMatch);
    }

protected:
    // kept copies e.g. 0x14131ae90
    Iterator RemoveAtImpl(const Iterator& aIter)
    {
        Entry* pEntry = aIter.pEntry;
        if (pEntry)
        {
            Entry* pNext = pEntry->pNext;
            if (pNext)
            {
                if (pNext == this->pSentinel)
                {
                    Entry* pHome = &pTable[(*this)(pEntry->key) & (this->uiCapacity - 1)];
                    if (pHome != pEntry)
                    {
                        while (pHome->pNext != pEntry)
                            pHome = pHome->pNext;
                        pHome->pNext = this->pSentinel;
                    }
                    pNext = pEntry;
                    ++pEntry;
                }
                else
                {
                    pEntry->key = pNext->key;
                    pEntry->value = pNext->value;
                    pEntry->pNext = pNext->pNext;
                    if (pNext < pEntry)
                        ++pEntry;
                }
                Kernel::DestructEntry(pNext);
                ++this->uiFree;
            }
            pEntry = Kernel::GetOccupied(pEntry, aIter.pEnd);
        }
        return Iterator(pEntry, aIter.pEnd);
    }

    template <class Functor>
    void ConditionalRemoveImpl(Functor& aFunctor)
    {
        Iterator curr = begin();
        const Iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != last && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(curr->key, curr->value, bshouldDelete);
            if (bshouldDelete)
                curr = RemoveAtImpl(curr);
            else
                ++curr;
        }
    }

public:
    void* pAllocatorPad;        // 0x18
    Entry* pTable;              // 0x20
};

namespace BSScript
{
class Object;
}
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

// src: PC_PDB_2019 (a set of object pointers: BSTSetKeyValuePolicy entries)
typedef BSTScatterTableBase<BSTScatterTableTraits<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ObjectPtr>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy> >, 8> > ObjectSet;

namespace BSScript
{
namespace Internal
{
namespace EventRelay
{
// src: PC_PDB_2019 (TargetList: a reference count, then the set of target objects at +0x10)
class TargetList
{
public:
    bool IsEmpty() const { return kObjects.QSize() == 0; }

    long uiRefCount;        // 0x00
    unsigned int uiPad04;   // 0x04
    void* pPad08;           // 0x08
    ObjectSet kObjects;     // 0x10
};

typedef BSTSmartPointer<TargetList, BSTSmartPointerIntrusiveRefCount> TargetListPtr;

// src: PC_PDB_2019 (RemoveObjectFunctor: pTargetObj at +0)
class RemoveObjectFunctor
{
public:
    BSContainer::ForEachResult operator()(const BSFixedString&, TargetListPtr& aspTargets, bool& abshouldDelete) const
    {
        abshouldDelete = !aspTargets;
        if (!abshouldDelete)
        {
            aspTargets->kObjects.RemoveImpl(pTargetObj);
            abshouldDelete = aspTargets->IsEmpty();
        }
        return BSContainer::kContinue;
    }

    ObjectPtr pTargetObj;
};
}
}
}

typedef BSTScatterTableTraits<BSFixedString, BSScript::Internal::EventRelay::TargetListPtr, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Internal::EventRelay::TargetListPtr, BSTScatterTableDefaultKVStorage> >, 8>
    TargetTableTraits;

// src: PC_PDB_2019 0x142796f30
template void BSTScatterTableBase<TargetTableTraits>::ConditionalRemoveImpl<BSScript::Internal::EventRelay::RemoveObjectFunctor>(
    BSScript::Internal::EventRelay::RemoveObjectFunctor& aFunctor);
}   // namespace f4m_142796f30
