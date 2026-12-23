// src/f4staging/f4blk_1402b0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1402b7290
namespace f4m_1402b7290 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        T* pEntry;
    };
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class Unknown1402b7290Element;
class Unknown1402b7290Decal;

class Unknown1402b7290Manager {
public:
    uint8_t auiData00[0xF8];
    BSTArray<Unknown1402b7290Element*, BSTArrayHeapAllocator> kArray;  // +0xF8
    BSSpinLock kLock;  // +0x110
};

extern Unknown1402b7290Manager* DAT_1458cee98;

struct Unknown1402b7380Lambda {
    BSContainer::ForEachResult FUN_1402b7380(Unknown1402b7290Element*& arElement) const;

    Unknown1402b7290Decal* pDecal;
    uint64_t uiCapture08;
    uint64_t uiCapture10;
};

struct Unknown1402b7290Lambda {
    BSContainer::ForEachResult operator()(Unknown1402b7290Decal& arDecal) const;

    uint64_t uiCapture00;
    uint64_t uiCapture08;
};

// src: PC_PDB_2019 0x1402b7290
BSContainer::ForEachResult Unknown1402b7290Lambda::operator()(Unknown1402b7290Decal& arDecal) const
{
    Unknown1402b7380Lambda kFunctor = { &arDecal, uiCapture00, uiCapture08 };
    Unknown1402b7290Manager* pManager = DAT_1458cee98;
    BSAutoLock<BSSpinLock> kAutoLock(pManager->kLock);
    for (Unknown1402b7290Element*& rElement : pManager->kArray) {
        if (kFunctor.FUN_1402b7380(rElement) != BSContainer::kContinue)
            break;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1402b7290
