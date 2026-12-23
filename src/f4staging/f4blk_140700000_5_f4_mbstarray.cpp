// src/f4staging/f4blk_140700000_5_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140705ef0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140705ef0 {
#define BSTARRAY_SPECIAL_MEMBERS

class IProcedureTreeItem {
public:
    virtual ~IProcedureTreeItem() {}
};

class TESCondition {
public:
    ~TESCondition();
    struct TESConditionItem* head;
};

class BGSProcedureTreeConditionalItem : public IProcedureTreeItem {
public:
    virtual ~BGSProcedureTreeConditionalItem() {}
    TESCondition Condition;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // Q14: Keep the null-initialized first pointer and the empty-end early return.
    T* begin() {
        T* first = 0;
        if (size) first = static_cast<T*>(this->data);
        return first;
    }
    T* end() {
        if (!size) return 0;
        return static_cast<T*>(this->data) + size;
    }

    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
};

class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    virtual ~BGSProcedureTreeBranch();
    BSTArray<IProcedureTreeItem*, BSTArrayHeapAllocator> ChildrenA;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x140705ef0
BGSProcedureTreeBranch::~BGSProcedureTreeBranch() {
    for (IProcedureTreeItem*& child : ChildrenA) {
        delete child;
        child = 0;
    }
}
}   // namespace f4m_140705ef0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
