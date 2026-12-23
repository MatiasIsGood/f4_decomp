// src/f4staging/f4blk_1427b0000_1_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1427b1420
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1427b1420 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1427b1420
struct BSIntrusiveRefCounted {
    unsigned uiRefCount;

    unsigned IncRef() {
        return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount));
    }
    unsigned DecRef() {
        return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
    }
};

namespace Umbra {
    class Tome;
}

namespace BSPrecomputedVisibility {
    class CellVisibilityData : public BSIntrusiveRefCounted {
        const Umbra::Tome* pUmbraTome;
    };
}

extern "C" void* FUN_140003650(BSPrecomputedVisibility::CellVisibilityData*, unsigned);

class BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer;

template<>
class BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount> {
    typedef BSPrecomputedVisibility::CellVisibilityData T;
    T* pPtr;

public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& rhs) {
        T* next = rhs.pPtr;
        T* old = pPtr;
        if (next != old) {
            if (next)
                next->IncRef();
            pPtr = next;
            if (old && old->DecRef() == 0)
                FUN_140003650(old, 1);
        }
        return *this;
    }
};

namespace BSPrecomputedVisibility {
    struct CellVisibilityDataRecord {
        BSTSmartPointer<CellVisibilityData, BSTSmartPointerIntrusiveRefCount> spVisData;
        unsigned CellID;
    };
}

template<class T>
class BSTArrayConstIterator {
    const T* pCurrent;

public:
    explicit BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++() {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayConstIterator& rhs) const { return pCurrent != rhs.pCurrent; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    const_iterator begin() const {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(QBuffer()));
    }
    const_iterator end() const {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(QBuffer()) + size);
    }
    T& operator[](unsigned i) { return static_cast<T*>(QBuffer())[i]; }
    bool SetAllocSize(unsigned count) {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this),
                                          QAllocSize(), count, sizeof(T));
    }
    bool SetSize(unsigned n);
    unsigned Add(const T& item);
    template<class U, class A> bool CopyTo(BSTArray<U, A>& arDestArray) const;
};

typedef BSPrecomputedVisibility::CellVisibilityDataRecord Record;
typedef BSTArrayHeapAllocator Heap;
typedef BSTArray<Record, Heap> RecordArray;

// src: PC_PDB_2019 0x1427b1420
template<class T, class Allocator>
template<class U, class A>
bool BSTArray<T, Allocator>::CopyTo(BSTArray<U, A>& arDestArray) const {
    bool copied = false;
    if (arDestArray.size >= size) {
        unsigned index = 0;
        for (const T& item : *this)
            arDestArray[index++] = item;
        arDestArray.SetSize(size);
        copied = true;
    } else if (arDestArray.QAllocSize() >= size || arDestArray.SetAllocSize(size)) {
        const unsigned existing = arDestArray.size;
        unsigned index = 0;
        for (const T& item : *this) {
            if (index < existing)
                arDestArray[index++] = item;
            else
                arDestArray.Add(item);
        }
        copied = true;
    }
    return copied;
}
template bool RecordArray::CopyTo(RecordArray&) const;
}   // namespace f4m_1427b1420
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
