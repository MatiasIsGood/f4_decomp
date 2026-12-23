// src/f4staging/f4blk_140f10000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140f14380
namespace f4m_140f14380 {
// addr: 0x14070dfe0
// src: reasoned; PC_PDB_2019 0x14070dfe0 (lambda operator() in BGSProcedureUseMagic, params __formal, ahRef, local spref)

struct BSHandleRefObject_14070dfe0 {
    virtual void V00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct TESObjectREFR_14070dfe0 {
    char pad00[0x20];
    BSHandleRefObject_14070dfe0 handleRef;
};

template <class T>
struct NiPointer_14070dfe0 {
    T* m_pObject;

    ~NiPointer_14070dfe0() throw() {
        if (m_pObject) {
            BSHandleRefObject_14070dfe0* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct Closure_14070dfe0 {
    void* pOwner;
};

bool FUN_14000ab60(const uint32_t& ahRef, TESObjectREFR_14070dfe0*& aspOut);
int FUN_140f128f0(void* apOwner, TESObjectREFR_14070dfe0* apRef);

int FUN_140f14380(Closure_14070dfe0* apThis, int, const uint32_t& ahRef) {
    TESObjectREFR_14070dfe0* raw = 0;
    FUN_14000ab60(ahRef, raw);
    NiPointer_14070dfe0<TESObjectREFR_14070dfe0> spref;
    spref.m_pObject = raw;
    if (spref.m_pObject) {
        return FUN_140f128f0(apThis->pOwner, spref.m_pObject);
    }
    return 1;
}
}   // namespace f4m_140f14380

// @f4 0x140f14410
namespace f4m_140f14410 {
// addr: 0x14070dfe0
// src: reasoned; PC_PDB_2019 0x14070dfe0 (lambda operator() in BGSProcedureUseMagic, params __formal, ahRef, local spref)

struct BSHandleRefObject_14070dfe0 {
    virtual void V00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct TESObjectREFR_14070dfe0 {
    char pad00[0x20];
    BSHandleRefObject_14070dfe0 handleRef;
};

template <class T>
struct NiPointer_14070dfe0 {
    T* m_pObject;

    ~NiPointer_14070dfe0() throw() {
        if (m_pObject) {
            BSHandleRefObject_14070dfe0* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct Closure_14070dfe0 {
    void* pOwner;
};

bool FUN_14000ab60(const uint32_t& ahRef, TESObjectREFR_14070dfe0*& aspOut);
int FUN_140f12f70(void* apOwner, TESObjectREFR_14070dfe0* apRef);

int FUN_140f14410(Closure_14070dfe0* apThis, int, const uint32_t& ahRef) {
    TESObjectREFR_14070dfe0* raw = 0;
    FUN_14000ab60(ahRef, raw);
    NiPointer_14070dfe0<TESObjectREFR_14070dfe0> spref;
    spref.m_pObject = raw;
    if (spref.m_pObject) {
        return FUN_140f12f70(apThis->pOwner, spref.m_pObject);
    }
    return 1;
}
}   // namespace f4m_140f14410

// @f4 0x140f14d50
namespace f4m_140f14d50 {
struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
};

class SyncQueueObj : public BSIntrusiveRefCounted {
public:
    enum SYNC_STATUS { SYNC_OK, SYNC_WAIT, SYNC_FAIL };
    virtual ~SyncQueueObj();
    virtual SYNC_STATUS QueuedSync() = 0;
};

struct BSTSmartPointerIntrusiveRefCount;

template<class T, class Policy>
class BSTSmartPointer {
public:
    T* pPtr;

    ~BSTSmartPointer() {
        T* object = pPtr;
        if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0)
            delete object;
    }
};

template<class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* current) : pCurrent(current) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : pCurrent(other.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& other) const {
        return pCurrent != other.pCurrent;
    }

protected:
    const T* pCurrent;
};

template<class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
    typedef BSTArrayConstIterator<T> Base;
public:
    explicit BSTArrayIterator(T* current) : Base(current) {}
    BSTArrayIterator(const BSTArrayIterator& other) : Base(other) {}

    const BSTArrayIterator& operator=(const BSTArrayIterator& other) {
        this->pCurrent = other.pCurrent;
        return *this;
    }

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++() {
        ++this->pCurrent;
        return *this;
    }
};

typedef BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> SyncPointer;

namespace BSContainer {
    enum ForEachResult { Stop, Continue, SkipChildren };
}

class ProcessSyncPositionQueuePredicate {
public:
    BSContainer::ForEachResult operator()(SyncPointer& arObj, bool& abRemove) const {
        abRemove = !arObj.pPtr || arObj.pPtr->QueuedSync() != SyncQueueObj::SYNC_WAIT;
        return BSContainer::Continue;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;
    T* items() { return static_cast<T*>(this->data); }
    Iterator begin() {
        return Iterator(size == 0 ? 0 : items());
    }
    Iterator end() {
        return Iterator(size == 0 ? 0 : items() + size);
    }
    void Remove(unsigned index, unsigned count);

    Iterator RemoveAt(Iterator where) {
        unsigned index = static_cast<unsigned>(&*where - items());
        Remove(index, 1);
        if (size == 0)
            return Iterator(0);
        return Iterator(items() + index);
    }

    Iterator RemoveFast(Iterator where) {
        unsigned index = static_cast<unsigned>(&*where - items());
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
    template<class Predicate>
    void ConditionalRemove(const Predicate& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x140f14d50
template<> template<>
void BSTArray<SyncPointer, BSTArrayHeapAllocator>::ConditionalRemove<ProcessSyncPositionQueuePredicate>(
    const ProcessSyncPositionQueuePredicate& aFunctor, bool abRemoveFast) {
    Iterator curr = begin();
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (result == BSContainer::Continue && curr != end()) {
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
}   // namespace f4m_140f14d50
