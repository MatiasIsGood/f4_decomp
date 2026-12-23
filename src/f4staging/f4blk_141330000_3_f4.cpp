// src/f4staging/f4blk_141330000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1413334e0
namespace f4m_1413334e0 {
namespace GameScript {
namespace Internal {

class LOSEventData {
public:
    virtual ~LOSEventData();

    volatile long iRefCount;
    void* pObject;
    uint64_t ViewerHandle;
    uint64_t TargetHandle;
};

}
}

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apObject) throw()
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() throw() { RefCount::Release(pObject); }

    T* operator->() const { return pObject; }

    T* pObject;
};

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() throw() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase {
public:
    explicit BSTArrayIterator(T* apCurrent) throw() : pCurrent(apCurrent) {}
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex) throw()
    {
        if (!arArray.size)
            pCurrent = 0;
        else
            pCurrent = arArray.QData() + auiIndex;
    }

    T& operator*() const throw() { return *pCurrent; }
    BSTArrayIterator& operator++() throw()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const throw() { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    T* QData() { return static_cast<T*>(data); }

    __forceinline iterator begin()
    {
        T* first;
        if (!size)
            first = 0;
        else
            first = QData();
        return iterator(first);
    }

    __forceinline iterator end()
    {
        T* last;
        if (!size)
            last = 0;
        else
            last = QData() + size;
        return iterator(last);
    }

    __forceinline iterator IteratorAt(uint32_t auiIndex)
    {
        return iterator(*this, auiIndex);
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    __forceinline void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiAvailable = size - auiIndex - 1;
        if (uiAvailable < auiCount)
            auiCount = uiAvailable;
        QData()[auiIndex].~T();
        MoveItems(data, auiIndex, size - auiCount, auiCount, sizeof(T));
        --size;
    }

    __forceinline iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - QData());
        RemoveFast(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    __forceinline iterator Remove(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - QData());
        Remove(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

struct lambda_280dec2acf1189e614205bf97350180a {
    uint64_t uiHandle;

    bool operator()(const BSTSmartPointer<GameScript::Internal::LOSEventData>& arData) const throw()
    {
        return arData.pObject && (arData->ViewerHandle == uiHandle || arData->TargetHandle == uiHandle);
    }
};

// src: PC_PDB_2019 0x1413334e0
template <>
template <>
void BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConditionalRemove<lambda_280dec2acf1189e614205bf97350180a>(const lambda_280dec2acf1189e614205bf97350180a& aFunctor, bool abRemoveFast)
{
    for (iterator curr = begin(); true && curr != end();) {
        if (aFunctor(*curr)) {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = Remove(curr);
        } else {
            ++curr;
        }
    }
}
}   // namespace f4m_1413334e0

// @f4 0x141333890
namespace f4m_141333890 {
namespace GameScript
{
namespace Internal
{

// Line-of-sight registration entry held by the script LOS event handler.
class LOSEventData
{
public:
    virtual ~LOSEventData();

    volatile long iRefCount;
    uint64_t uiObject;
    uint64_t ViewerHandle;
    uint64_t TargetHandle;
};

}
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
        {
            delete apObject;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        RefCount::Release(pObject);
    }

    T* operator->() const
    {
        return pObject;
    }

    T* pObject;
};

typedef BSTSmartPointer<GameScript::Internal::LOSEventData> LOSEventPointer;

// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData>>::Remove(uint32_t, uint32_t)
extern "C" void FUN_141335c80(void* apArray, uint32_t auiIndex, uint32_t auiCount);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator() : pCurrent(nullptr) {}
        const_iterator(T* apCurrent) : pCurrent(apCurrent) {}
        const_iterator(const const_iterator& arOther) : pCurrent(arOther.pCurrent) {}
        ~const_iterator() {}

        const_iterator& operator=(const const_iterator& arOther)
        {
            pCurrent = arOther.pCurrent;
            return *this;
        }

        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++() { ++pCurrent; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }

        T* pCurrent;
    };

    class iterator : public const_iterator
    {
    public:
        iterator() : const_iterator(nullptr) {}
        iterator(T* apCurrent) : const_iterator(apCurrent) {}

        T& operator*() const { return *this->pCurrent; }
        iterator& operator++() { ++this->pCurrent; return *this; }
    };

    T* QData() { return static_cast<T*>(this->data); }

    iterator begin()
    {
        if (this->size == 0)
            return iterator(nullptr);
        return iterator(QData());
    }

    iterator end()
    {
        T* pEnd;
        if (!this->size)
            pEnd = nullptr;
        else
            pEnd = QData() + this->size;
        return iterator(pEnd);
    }

    iterator RemoveFast(const_iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - QData());
        uint32_t uiCount = 1;
        uint32_t uiRemaining = this->size - uiIndex - 1;
        if (uiRemaining < uiCount)
            uiCount = uiRemaining;
        QData()[uiIndex].~T();
        this->MoveItems(this->data, uiIndex, this->size - uiCount, uiCount, sizeof(T));
        this->size -= 1;
        if (this->size == 0)
            return iterator(nullptr);
        return iterator(QData() + uiIndex);
    }

    iterator Remove(const_iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - QData());
        FUN_141335c80(this, uiIndex, 1);
        if (this->size == 0)
            return iterator(nullptr);
        return iterator(QData() + uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

// Matches a LOS event registration by owning script object, viewer handle, and target handle.
struct LOSEventMatchFunctor
{
    const uint64_t& uiObject;
    const uint64_t& uiViewer;
    const uint64_t& uiTarget;

    bool operator()(const LOSEventPointer& arData) const
    {
        return arData->uiObject == uiObject &&
               arData->ViewerHandle == uiViewer &&
               arData->TargetHandle == uiTarget;
    }
};

// Removes the first matching LOS event entry from the array, either by swap-with-last or in-order shift.
// src: PC_PDB_2019 0x141333890
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast)
{
    iterator curr = begin();
    BSContainer::ForEachResult eContinue = BSContainer::kContinue;
    while (curr != end() && eContinue == BSContainer::kContinue)
    {
        bool bRemove = aFunctor(*curr);
        eContinue = bRemove ? BSContainer::kStop : BSContainer::kContinue;
        if (bRemove)
        {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = Remove(curr);
        }
        else
        {
            ++curr;
        }
    }
}

template void BSTArray<LOSEventPointer, BSTArrayHeapAllocator>::ConditionalRemove(const LOSEventMatchFunctor& aFunctor, bool abRemoveFast);
}   // namespace f4m_141333890

// @f4 0x141333c80
namespace f4m_141333c80 {
namespace GameScript {
namespace Internal {

class LOSEventData {
public:
    virtual ~LOSEventData();

    volatile long iRefCount;
    uint64_t uiObject;
    uint64_t ViewerHandle;
    uint64_t TargetHandle;
};

}
}

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apObject) throw()
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() throw() { RefCount::Release(pObject); }

    T* operator->() const { return pObject; }

    T* pObject;
};

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() throw() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase {
public:
    explicit BSTArrayIterator(T* apCurrent) throw() : pCurrent(apCurrent) {}
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex) throw()
    {
        if (!arArray.size)
            pCurrent = 0;
        else
            pCurrent = arArray.QData() + auiIndex;
    }

    T& operator*() const throw() { return *pCurrent; }
    BSTArrayIterator& operator++() throw()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const throw() { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    T* QData() { return static_cast<T*>(data); }

    __forceinline iterator begin()
    {
        T* first;
        if (!size)
            first = 0;
        else
            first = QData();
        return iterator(first);
    }

    __forceinline iterator end()
    {
        T* last;
        if (!size)
            last = 0;
        else
            last = QData() + size;
        return iterator(last);
    }

    __forceinline iterator IteratorAt(uint32_t auiIndex)
    {
        return iterator(*this, auiIndex);
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    __forceinline void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiAvailable = size - auiIndex - 1;
        if (uiAvailable < auiCount)
            auiCount = uiAvailable;
        QData()[auiIndex].~T();
        MoveItems(data, auiIndex, size - auiCount, auiCount, sizeof(T));
        --size;
    }

    __forceinline iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - QData());
        RemoveFast(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    __forceinline iterator Remove(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - QData());
        Remove(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

struct lambda_f551695a0412a81b75ba7d092da7d804 {
    const uint64_t& uiObject;

    bool operator()(const BSTSmartPointer<GameScript::Internal::LOSEventData>& arData) const throw()
    {
        return arData->uiObject == uiObject;
    }
};

// src: PC_PDB_2019 0x141333c80
template <>
template <>
void BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConditionalRemove<lambda_f551695a0412a81b75ba7d092da7d804>(const lambda_f551695a0412a81b75ba7d092da7d804& aFunctor, bool abRemoveFast)
{
    for (iterator curr = begin(); true && curr != end();) {
        if (aFunctor(*curr)) {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = Remove(curr);
        } else {
            ++curr;
        }
    }
}
}   // namespace f4m_141333c80
