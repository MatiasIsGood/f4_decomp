// src/f4staging/f4blk_1405f0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1405fad80
namespace f4m_1405fad80 {
// src: PDB 1.10.155  TESQuestTarget::~TESQuestTarget

class TESCondition {
public:
    ~TESCondition();
    uint64_t subject;
    uint64_t flags;
    uint64_t extra;
};

namespace BSContainer {

enum ForEachResult { ForEachResult_Continue, ForEachResult_Stop };

template <class T>
struct ArrayElementDeleter {};

}  // namespace BSContainer

void FUN_141b10fc0(void* obj);  // BSTArrayBase::~BSTArrayBase
void FUN_141b11250(void* obj);  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

template <class T, class Alloc>
class BSTArray {
public:
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);

    void clear() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    ~BSTArray() {
        clear();
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    Alloc allocator;
    BSTArrayBase base;
};

class TESQuestTarget {
public:
    struct REF_DATA {
        uint64_t a;
        uint64_t b;
    };

    ~TESQuestTarget();

    void* head;
    TESCondition condition;
    BSTArray<REF_DATA*, BSTArrayHeapAllocator> refs;
};

TESQuestTarget::~TESQuestTarget() {
    BSContainer::ArrayElementDeleter<TESQuestTarget::REF_DATA> deleter;
    this->refs.ForEach(deleter);
    this->refs.clear();
}
}   // namespace f4m_1405fad80
