// src/f4staging/f4blk_1412b0000_4_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x1412b4030
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1412b4030 {
#define BSTARRAY_SPECIAL_MEMBERS


class TESTopicInfo;

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
};

template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > SpeakerHandle;
class HandleManager;
template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const SpeakerHandle&, NiPointer<T>&);
};

class BSFixedStringCS {
public:
    BSStringPool::Entry* pData;
    ~BSFixedStringCS();
};

struct SubtitleInfo {
    SpeakerHandle hSpeaker;
    BSFixedStringCS strSubtitleText;
    TESTopicInfo* pTopicInfo;
    int ePriority;
    float fDistFromPlayer;
};

namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

struct HideSubtitlePredicate {
    const SpeakerHandle& hhideCaller;
    BSContainer::ForEachResult operator()(const SubtitleInfo& arInfo, bool& abRemove) const {
        abRemove = arInfo.hSpeaker.value == hhideCaller.value;
        if (!abRemove) {
            NiPointer<TESObjectREFR> speaker;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arInfo.hSpeaker, speaker);
            abRemove = !speaker.ptr;
        }
        return BSContainer::kContinue;
    }
};

template<class T>
class BSTArrayConstIterator {
public:
    const T* pCurrent;
    BSTArrayConstIterator(const T* p) : pCurrent(p) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : pCurrent(other.pCurrent) {}

    ~BSTArrayConstIterator() {}
    bool operator!=(const BSTArrayConstIterator& other) const {
        return pCurrent != other.pCurrent;
    }
};

template<class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    ~BSTArrayIterator() {}
    BSTArrayIterator(T* p) : BSTArrayConstIterator<T>(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : BSTArrayConstIterator<T>(other) {}
    const BSTArrayIterator& operator=(const BSTArrayIterator& other) {
        this->pCurrent = other.pCurrent;
        return *this;
    }
    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++() { ++this->pCurrent; return *this; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;
    T* items() { return static_cast<T*>(this->data); }
    Iterator begin() { return Iterator(size == 0 ? 0 : items()); }
    Iterator end() { return Iterator(size == 0 ? 0 : items() + size); }
public:
    void Remove(unsigned index, unsigned count);
    Iterator RemoveAt(Iterator where) {
        unsigned index = static_cast<unsigned>(where.pCurrent - items());
        Remove(index, 1);
        if (size == 0)
            return Iterator(0);
        return Iterator(items() + index);
    }
    Iterator RemoveFast(Iterator where) {
        unsigned index = static_cast<unsigned>(where.pCurrent - items());
        unsigned remaining = size - index - 1;
        unsigned moveCount = remaining < 1 ? remaining : 1;
        items()[index].~T();
        MoveItems(items(), index, size - moveCount, moveCount, sizeof(T));
        --size;
        if (size == 0)
            return Iterator(0);
        return Iterator(items() + index);
    }
public:
    template<class F> void ConditionalRemove(const F&, bool);
};

// src: PC_PDB_2019 0x1412b4030
template<> template<>
void BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::ConditionalRemove(
    const HideSubtitlePredicate& aFunctor, bool abRemoveFast) {
    Iterator curr = begin();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (result == BSContainer::kContinue && curr != end()) {
        bool remove = false;
        result = aFunctor(*curr, remove);
        if (remove) {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        } else {
            ++curr;
        }
    }
}



}   // namespace f4m_1412b4030
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
