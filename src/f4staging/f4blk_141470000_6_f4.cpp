// src/f4staging/f4blk_141470000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x141476880
namespace f4m_141476880 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        const uint32_t uiTail = size - uiIndex - 1;
        const uint32_t uiMove = uiTail < 1 ? uiTail : 1;
        static_cast<T*>(Allocator::data)[uiIndex].~T();
        MoveItems(Allocator::data, uiIndex, size - uiMove, uiMove, sizeof(T));
        --size;
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::Object: intrusively counted, freed through the memory manager)
    class Object
    {
    public:
        ~Object();
        unsigned int DecRef();

        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }

    T* pPtr;
};

typedef BSTTuple<BSTSmartPointer<BSScript::Object>, int> TrackedStatTarget;   // a script object and the stat value it waits for

// `anonymous namespace'::DispatchTrackedStatsEvent
void FUN_141475080(const TrackedStatTarget& arTarget, void* apStatData, int aiStatValue, void* apDispatchData);

// The lambda in BGSGameScriptTrackedStatsEventHandler.cpp that sends the event to the targets the stat value has
// reached and drops them (names of the captures assumed).
class lambda_1c5c8b85905ee524e7d7e4692efa3706
{
public:
    BSContainer::ForEachResult operator()(const TrackedStatTarget& arTarget, bool& rbRemove) const
    {
        rbRemove = iStatValue >= arTarget.second;
        if (rbRemove)
            FUN_141475080(arTarget, pStatData, iStatValue, pDispatchData);
        return BSContainer::Continue;
    }

    void* pStatData;
    int iStatValue;
    void* pDispatchData;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x141476880
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSTArrayIterator<T> it = begin();
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<TrackedStatTarget>::ConditionalRemove<lambda_1c5c8b85905ee524e7d7e4692efa3706>(const lambda_1c5c8b85905ee524e7d7e4692efa3706& aFunctor, bool abRemoveFast);
}   // namespace f4m_141476880

// @f4 0x141476c20
namespace f4m_141476c20 {
extern void FUN_1414797b0(void* ptr);
extern void FUN_141b41e60(void* str);

struct FixedStr_141476c20 {
    uint64_t data;
    __forceinline ~FixedStr_141476c20() {
        FUN_141b41e60(this);
    }
};

struct SmartPtr_141476c20 {
    void* ptr;
    __forceinline ~SmartPtr_141476c20() {
        FUN_1414797b0(ptr);
    }
};

struct ScatterEntry_141476c20 {
    FixedStr_141476c20 key;
    SmartPtr_141476c20 value;
    ScatterEntry_141476c20* next;

    __forceinline ~ScatterEntry_141476c20() {
        next = 0;
    }
};

struct AlwaysMatch_141476c20 {};

struct ScatterTable_141476c20 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141476c20* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_141476c20* entries, uint32_t hash, const FixedStr_141476c20* key, AlwaysMatch_141476c20* pred);
};

// src: PC_PDB_2019 0x141476c20
bool ScatterTable_141476c20::ConditionalRemoveAt(ScatterEntry_141476c20* entries, uint32_t hash, const FixedStr_141476c20* key, AlwaysMatch_141476c20* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_141476c20* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_141476c20* prev = 0;
            do {
                if (cur->key.data == key->data) {
                    ScatterEntry_141476c20* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_141476c20();
                    } else {
                        cur->~ScatterEntry_141476c20();
                        memcpy_s(cur, sizeof(ScatterEntry_141476c20), next, sizeof(ScatterEntry_141476c20));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141476c20
