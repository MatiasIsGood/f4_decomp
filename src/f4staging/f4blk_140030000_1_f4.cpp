// src/f4staging/f4blk_140030000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140031830
namespace f4m_140031830 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct ObjectList;
void FUN_140035ce0(ObjectList* list, uint32_t first, uint32_t count);

// A heap array whose items need destroying.
struct ObjectList : BSTArrayHeapAllocator, BSTArrayBase {
    ~ObjectList() {
        if (data) {
            FUN_140035ce0(this, 0, size);
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

// A heap array of plain items.
struct PlainList : BSTArrayHeapAllocator, BSTArrayBase {
    ~PlainList() {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

struct ListPair {
    ObjectList objects;
    PlainList plain;
};

struct SmallArrayAllocator;
void FUN_141b11be0(SmallArrayAllocator* allocator);

// The block of a small array: a few items live inside it, more go to the heap.  src: modding community (BSTSmallArrayHeapAllocator)
struct SmallArrayAllocator {
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char inlineItems[8];
    };

    void* GetData() { return local ? static_cast<void*>(inlineItems) : heap; }
};

struct SmallList {
    ~SmallList() {
        if (allocator.GetData()) {
            FUN_141b11be0(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    SmallArrayAllocator allocator;
    BSTArrayBase base;
};

// Ten list pairs and a small list.  src: reasoned name (what it holds)
struct ListTable {
    ~ListTable();

    ListPair pairs[10];
    SmallList small;
};

// The members do all the work: the small list goes first, then the pairs from last to first.
ListTable::~ListTable() {
}
}   // namespace f4m_140031830
