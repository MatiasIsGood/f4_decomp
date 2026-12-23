// src/f4staging/f4blk_141340000_2_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"

// @f4 0x141342e30
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_141342e30 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BSLog;
class BSTDefaultScatterTable;

namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

template <class TFirst, class TSecond>
struct BSTTuple {
    TFirst First;
    TSecond Second;
};

template <class T>
class BSTArrayConstIterator {
public:
    BSTArrayConstIterator() : pCurrent(0) {}
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& arOther) : pCurrent(arOther.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }

protected:
    const T* pCurrent;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
    template <class TElement, class TAllocator>
    friend class BSTArray;

public:
    BSTArrayIterator() : BSTArrayConstIterator<T>(0) {}
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : BSTArrayConstIterator<T>(arOther) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++() { ++this->pCurrent; return *this; }

protected:
    using BSTArrayConstIterator<T>::pCurrent;
};

template <class T, class TAllocator = BSTArrayHeapAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()));
    }

    iterator end() {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size);
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    iterator RemoveAt(iterator aIter) {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - static_cast<T*>(this->QBuffer()));
        Remove(uiIndex, 1);
        if (size == 0) {
            return iterator(0);
        }
        return iterator(static_cast<T*>(this->QBuffer()) + uiIndex);
    }
};

template <class TKey, class TValue, class TTable = BSTDefaultScatterTable>
struct BSTHashMap {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct BSTimer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

namespace BSScript {
    class IProfilePolicy {
    public:
        void* vftable;
    };
}

namespace GameScript {
    class Profiler : public BSScript::IProfilePolicy {
    public:
        void UnregisterStackRootForProfile(const BSFixedString& aScriptName, unsigned __int64 aObject);

        BSSpinLock kDataLock;
        BSLog* pGlobalProfilingLog;
        BSTHashMap<unsigned int, BSLog*, BSTDefaultScatterTable> kWatchedStacks;
        BSTHashMap<BSFixedString, BSLog*, BSTDefaultScatterTable> kWatchedScripts;
        BSTHashMap<unsigned __int64, BSLog*, BSTDefaultScatterTable> kWatchedObjects;
        BSTArray<BSTTuple<BSFixedString, unsigned __int64>, BSTArrayHeapAllocator> WatchedStackRoots;
        BSTimer ktimer;
    };
}

// src: PC_PDB_2019 0x141342e30
void GameScript::Profiler::UnregisterStackRootForProfile(const BSFixedString& aScriptName, unsigned __int64 aObject) {
    BSAutoLock<BSSpinLock> lock(kDataLock);
    // Q14: inlined BSTArray::ConditionalRemove loop with its lambda predicate
    auto pred = [&](const BSTTuple<BSFixedString, unsigned __int64>& item, bool& bRemove) -> BSContainer::ForEachResult {
        bRemove = (item.First.pData == aScriptName.pData && item.Second == aObject);
        return bRemove ? BSContainer::Stop : BSContainer::Continue;
    };
    BSTArrayIterator<BSTTuple<BSFixedString, unsigned __int64> > iter = WatchedStackRoots.begin();
    BSContainer::ForEachResult eContinue = BSContainer::Continue;
    while (iter != WatchedStackRoots.end() && eContinue == BSContainer::Continue) {
        bool bRemove = false;
        eContinue = pred(*iter, bRemove);
        if (bRemove) {
            iter = WatchedStackRoots.RemoveAt(iter);
        } else {
            ++iter;
        }
    }
}
}   // namespace f4m_141342e30
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
