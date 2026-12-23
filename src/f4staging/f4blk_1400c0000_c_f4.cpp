// src/f4staging/f4blk_1400c0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1400cc220
namespace f4m_1400cc220 {
class TESObjectREFR;
class BGSKeyword;

struct LinkedReference
{
    TESObjectREFR* reference;
    BGSKeyword* keyword;
};

enum VisitResult
{
    kStop = 0,
    kContinue = 1
};

struct RemoveLinkedReference;
VisitResult FUN_1400c96f0(const RemoveLinkedReference* predicate, LinkedReference& item, bool& remove);

struct LinkedReferenceStorage
{
    uint32_t capacity : 31;
    uint32_t usingLocalStorage : 1;
    uint32_t reserveSize;
    union
    {
        LinkedReference* allocation;
        LinkedReference local;
    };

    LinkedReference* Data()
    {
        return usingLocalStorage ? &local : allocation;
    }
};

class LinkedReferenceArray : public LinkedReferenceStorage, public BSTArrayBase
{
public:
    struct iterator
    {
        LinkedReference* entry;

        iterator(LinkedReference* item) : entry(item) {}
        ~iterator() {}
        LinkedReference& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& other) const { return entry != other.entry; }
    };

    iterator begin() { return size == 0 ? 0 : Data(); }
    iterator end() { return size == 0 ? 0 : Data() + size; }

    void Clear()
    {
        if (Data())
            size = 0;
    }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t moveCount = count;
        uint32_t tail = size - index - count;
        if (tail < moveCount)
            moveCount = tail;
        const uint32_t source = size - moveCount;
        MoveItems(Data(), index, source, moveCount, sizeof(LinkedReference));
        size -= count;
    }

    void Remove(uint32_t index, uint32_t count)
    {
        if (count == size)
            Clear();
        else
        {
            const uint32_t moveCount = size - index - count;
            MoveItems(Data(), index, index + count, moveCount, sizeof(LinkedReference));
            size -= count;
        }
    }

    iterator EraseFast(iterator item)
    {
        uint32_t index = static_cast<uint32_t>(item.entry - Data());
        RemoveFast(index, 1);
        return size == 0 ? 0 : Data() + index;
    }

    iterator Erase(iterator item)
    {
        uint32_t index = static_cast<uint32_t>(item.entry - Data());
        Remove(index, 1);
        return size == 0 ? 0 : Data() + index;
    }

    void ConditionalRemove(const RemoveLinkedReference& predicate, bool abRemoveFast);
};

// src: PC_PDB_2019 0x1400cc220
void LinkedReferenceArray::ConditionalRemove(const RemoveLinkedReference& predicate, bool abRemoveFast)
{
    bool remove = false;
    iterator it = begin();
    VisitResult status = kContinue;
    while (it != end() && status == kContinue)
    {
        remove = false;
        status = FUN_1400c96f0(&predicate, *it, remove);
        if (remove)
        {
            if (abRemoveFast)
                it = EraseFast(it);
            else
                it = Erase(it);
        }
        else
        {
            ++it;
        }
    }
}
}   // namespace f4m_1400cc220

// @f4 0x1400cc400
namespace f4m_1400cc400 {
struct BGSRefAliasInstanceData
{
    void* pQuest;
    void* pAlias;
    uint64_t unk10;
};

struct RemoveNullAliasFunctor
{
    bool operator()(const BGSRefAliasInstanceData& arData) const
    {
        return arData.pAlias == 0;
    }
};

template <class T, class TAllocator = BSTArrayHeapAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem = 0) : pItem(apItem) {}
        ~iterator() {}

        T& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }

        T* pItem;
    };

    T* GetData() { return static_cast<T*>(this->data); }

    iterator begin()
    {
        return iterator(this->size == 0 ? 0 : GetData());
    }

    iterator end()
    {
        return iterator(this->size == 0 ? 0 : GetData() + this->size);
    }

    void Clear()
    {
        if (this->data)
            this->size = 0;
    }

    iterator EraseFast(const iterator& aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pItem - GetData());
        uint32_t uiMoveCount = 1;
        uint32_t uiTail = this->size - uiIndex - 1;
        if (uiTail < uiMoveCount)
            uiMoveCount = uiTail;
        MoveItems(this->data, uiIndex, this->size - uiMoveCount, uiMoveCount, sizeof(T));
        --this->size;
        return iterator(this->size == 0 ? 0 : GetData() + uiIndex);
    }

    iterator Erase(const iterator& aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pItem - GetData());
        if (this->size == 1)
        {
            Clear();
        }
        else
        {
            MoveItems(this->data, uiIndex, uiIndex + 1, this->size - uiIndex - 1, sizeof(T));
            --this->size;
        }
        return iterator(this->size == 0 ? 0 : GetData() + uiIndex);
    }

    void ConditionalRemove(const RemoveNullAliasFunctor& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x1400cc400
template <>
void BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::ConditionalRemove(
    const RemoveNullAliasFunctor& aFunctor,
    bool abRemoveFast)
{
    iterator it = begin();
    while (this != 0 && it != end())
    {
        if (aFunctor(*it))
        {
            if (abRemoveFast)
                it = EraseFast(it);
            else
                it = Erase(it);
        }
        else
        {
            ++it;
        }
    }
}
}   // namespace f4m_1400cc400

// @f4 0x1400cc730
namespace f4m_1400cc730 {
// ForEachResult, iterator and the Remove helpers below are reasoned names (only ConditionalRemove and Remove are from the symbols).
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// The engine's pooled string: equal strings share one data pointer, so == compares pointers.
class BSFixedString
{
public:
    ~BSFixedString();
    bool operator==(const BSFixedString& arRhs) const { return pData == arRhs.pData; }

    const char* pData;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// The engine's array template; its iterator has a destructor (the loop test keeps a flag for the end() temporary).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        ~iterator() {}
        bool operator!=(const iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
    iterator IteratorAt(uint32_t auiIndex) { return iterator(size == 0 ? 0 : GetData() + auiIndex); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Destroys the entry and fills its place with the last one.
    void RemoveFast(uint32_t auiIndex)
    {
        uint32_t uiCount = 1;
        uint32_t uiAfter = size - auiIndex - 1;
        if (uiAfter < uiCount)
            uiCount = uiAfter;
        GetData()[auiIndex].~T();
        MoveItems(this->data, auiIndex, size - uiCount, uiCount, sizeof(T));
        --size;
    }

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        RemoveFast(uiIndex);
        return IteratorAt(uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        Remove(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

// Stands in for the caller's lambda (it captures one string by reference): it marks every pair whose second
// string equals that string for removal and never stops the walk.
struct RemovePairsWithValue
{
    const BSFixedString& rValue;

    BSContainer::ForEachResult operator()(BSTTuple<BSFixedString, BSFixedString>& arPair, bool& abRemove) const
    {
        abRemove = arPair.second == rValue;
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1400cc730
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast)
{
    iterator iter = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (iter != end() && eResult == BSContainer::Continue)
    {
        bool bRemove;
        eResult = aFunctor(*iter, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                iter = RemoveFast(iter);
            else
                iter = RemoveAt(iter);
        }
        else
        {
            ++iter;
        }
    }
}

template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::ConditionalRemove<RemovePairsWithValue>(const RemovePairsWithValue& aFunctor, bool abRemoveFast);
}   // namespace f4m_1400cc730

// @f4 0x1400cc8a0
namespace f4m_1400cc8a0 {
class BGSRefAlias;
class TESQuest;

// ForEachResult, the iterator and the Remove helpers below are reasoned names (only ConditionalRemove is from the symbols).
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// Only pAlias (+0x08) is read here; the other two names are reasoned, the size (0x18) is from the code.
struct BGSRefAliasInstanceData
{
    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    void* pInstanceData;
};

// The engine's array template; its iterator has a destructor (the loop test keeps a flag for the end() temporary).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        ~iterator() {}
        bool operator!=(const iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
    iterator IteratorAt(uint32_t auiIndex) { return iterator(size == 0 ? 0 : GetData() + auiIndex); }

    void RemoveFast(uint32_t auiIndex)
    {
        uint32_t uiCount = 1;
        if (size - auiIndex - 1 < uiCount)
            uiCount = size - auiIndex - 1;
        MoveItems(this->data, auiIndex, size - uiCount, uiCount, sizeof(T));
        --size;
    }

    void RemoveAt(uint32_t auiIndex)
    {
        if (size == 1)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        RemoveFast(uiIndex);
        return IteratorAt(uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        RemoveAt(uiIndex);
        return IteratorAt(uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

// Stands in for the caller's lambda (it captures one alias pointer by value): it marks the entry of that alias
// for removal and stops the walk.
struct RemoveAliasFunctor
{
    const BGSRefAlias* pAlias;

    BSContainer::ForEachResult operator()(BGSRefAliasInstanceData& arData, bool& abRemove) const
    {
        abRemove = false;
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (arData.pAlias == pAlias)
        {
            eResult = BSContainer::Stop;
            abRemove = true;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 0x1400cc8a0
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast)
{
    iterator iter = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (iter != end() && eResult == BSContainer::Continue)
    {
        bool bRemove;
        eResult = aFunctor(*iter, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                iter = RemoveFast(iter);
            else
                iter = RemoveAt(iter);
        }
        else
        {
            ++iter;
        }
    }
}

template void BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::ConditionalRemove<RemoveAliasFunctor>(const RemoveAliasFunctor& aFunctor, bool abRemoveFast);
}   // namespace f4m_1400cc8a0

// @f4 0x1400cca70
namespace f4m_1400cca70 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long uiRefCount;

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESFormBase {
public:
    virtual ~TESFormBase();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class Actor : public TESFormBase, public BSHandleRefObject {
public:
    bool IsFollowing(Actor* apOther);
};

template <class T>
class NiPointer {
public:
    T* pObject;

    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject) {
            pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle kHandle;
};

class HandleManager;

struct HandleTableEntry {
    uint32_t iBits;
    BSHandleRefObject* pObject;
};

extern HandleTableEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) {
        const uint32_t iBits = arHandle.kHandle.iBits;
        if (iBits) {
            const uint32_t uiIndex = iBits & 0x1FFFFF;
            const uint32_t uiAge = iBits & 0x3E00000;
            HandleTableEntry& rEntry = DAT_1438cd030[uiIndex];
            BSHandleRefObject* pRefObject = rEntry.pObject;
            arSmartPointer = pRefObject ? reinterpret_cast<T*>(reinterpret_cast<char*>(pRefObject) - 0x20) : 0;
            const uint32_t iEntryBits = rEntry.iBits;
            if ((iEntryBits & 0x4000000) && (iEntryBits & 0x3E00000) == uiAge
                && (static_cast<uint32_t>(arSmartPointer.pObject->uiRefCount) >> 11) == uiIndex) {
                return true;
            }
        }
        arSmartPointer = 0;
        return false;
    }
};

namespace ExtraFollower {
struct FollowerInfo {
    BSPointerHandle<Actor> hActor;
    uint32_t uiFlags;
};
}

struct RemoveNotFollowingFunctor {
    Actor* pTarget;

    bool operator()(const ExtraFollower::FollowerInfo& arInfo) const {
        NiPointer<Actor> spActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arInfo.hActor, spActor);
        return !spActor || !spActor->IsFollowing(pTarget);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator() : pPtr(0) {}
        const_iterator(T* apPtr) : pPtr(apPtr) {}
        const_iterator(const const_iterator& aRhs) : pPtr(aRhs.pPtr) {}
        ~const_iterator() {}

        const_iterator& operator=(const const_iterator& aRhs) { pPtr = aRhs.pPtr; return *this; }
        const T& operator*() const { return *pPtr; }
        const_iterator& operator++() { ++pPtr; return *this; }
        bool operator!=(const const_iterator& aRhs) const { return pPtr != aRhs.pPtr; }

        T* pPtr;
    };

    class iterator : public const_iterator {
    public:
        iterator() : const_iterator(0) {}
        iterator(T* apPtr) : const_iterator(apPtr) {}
        ~iterator() {}

        T& operator*() const { return *this->pPtr; }
        iterator& operator++() { ++this->pPtr; return *this; }
    };

    iterator begin() {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data));
    }

    iterator end() {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + this->size);
    }

    void Clear() {
        if (this->data) {
            this->size = 0;
        }
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount) {
        uint32_t moveCount = auiCount;
        uint32_t tail = this->size - auiIndex - auiCount;
        if (tail < moveCount)
            moveCount = tail;
        this->MoveItems(this->data, auiIndex, this->size - moveCount, moveCount, sizeof(T));
        this->size -= auiCount;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount) {
        if (auiCount == this->size) {
            Clear();
        } else {
            this->MoveItems(this->data, auiIndex, auiIndex + auiCount, this->size - auiIndex - auiCount, sizeof(T));
            this->size -= auiCount;
        }
    }

    iterator EraseFast(const_iterator aIter) {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        RemoveFast(index, 1);
        if (this->size == 0)
            return iterator(0);
        return iterator(static_cast<T*>(this->data) + index);
    }

    iterator Erase(const_iterator aIter) {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        Remove(index, 1);
        if (this->size == 0)
            return iterator(0);
        return iterator(static_cast<T*>(this->data) + index);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x1400cca70
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast) {
    iterator curr = begin();
    while (this != 0 && curr != end()) {
        if (aFunctor(*curr)) {
            if (abRemoveFast)
                curr = EraseFast(curr);
            else
                curr = Erase(curr);
        } else {
            ++curr;
        }
    }
}

template void BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>::ConditionalRemove(const RemoveNotFollowingFunctor& aFunctor, bool abRemoveFast);
}   // namespace f4m_1400cca70
