// src/f4staging/f4blk_140830000_1_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140831260
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140831260 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item = 0) : current(item) {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
private:
    T* current;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(data) + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

namespace {
struct KeywordStringSearchNode {
    BSTArray<KeywordStringSearchNode*, BSTArrayHeapAllocator> children;

    static void operator delete(void* memory) {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};
}

void FUN_140831c60(KeywordStringSearchNode* node);

struct ClearChildFunctor {
    BSContainer::ForEachResult operator()(KeywordStringSearchNode* node) const {
        FUN_140831c60(node);
        delete node;
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140831260
template<> template<>
BSContainer::ForEachResult BSTArray<KeywordStringSearchNode*>::ForEach(const ClearChildFunctor& functor) {
    for (auto& element : *this) {
        if (functor(element) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140831260
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
