// src/f4staging/f4blk_1406b0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1406b8720
namespace f4m_1406b8720 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<unsigned int, BSTArrayHeapAllocator> with an initial reservation.
struct PermutationArray
{
    PermutationArray(uint32_t reserve)
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        FUN_141b10d50(&base, functor, reserve, sizeof(uint32_t));
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcedureTreeOneChildExecState : public IProcedureTreeExecState
{
public:
    BGSProcedureTreeOneChildExecState() : pChildState(0) {}
    virtual ~BGSProcedureTreeOneChildExecState();

    IProcedureTreeExecState* pChildState;  // +0x08
};

template <class T, class Base>
class BGSTypedItem : public Base
{
};

class BGSProcedureTreeRandomExecState : public BGSTypedItem<BGSProcedureTreeRandomExecState, BGSProcedureTreeOneChildExecState>
{
public:
    BGSProcedureTreeRandomExecState();
    virtual ~BGSProcedureTreeRandomExecState();

    unsigned int iPermutationArrayIndex;  // +0x10
    PermutationArray iPermutationA;       // +0x18
};

// src: PC_PDB_2019 0x1406b8720
BGSProcedureTreeRandomExecState::BGSProcedureTreeRandomExecState() : iPermutationArrayIndex(0), iPermutationA(4)
{
}
}   // namespace f4m_1406b8720

// @f4 0x1406b8820
namespace f4m_1406b8820 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class TESCondition
{
public:
    TESCondition();

    void* pHead;
};

class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();
};

class BGSProcedureTreeConditionalItem : public IProcedureTreeItem
{
public:
    virtual ~BGSProcedureTreeConditionalItem();

    TESCondition Conditions;
};

class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem
{
public:
    BGSProcedureTreeBranch() : uiFlags(0) {}
    virtual ~BGSProcedureTreeBranch();

    BSTArray<IProcedureTreeItem*> ChildrenA;
    unsigned int uiFlags;
};

template <class T, class Base>
class BGSTypedItem : public Base
{
};

class BGSPackageFlagOverrides;

class BGSProcedureTreeSimultaneous : public BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch>
{
public:
    BGSProcedureTreeSimultaneous();
    virtual ~BGSProcedureTreeSimultaneous();

    BGSPackageFlagOverrides* pFlagOverrides;
    bool bRequireAllChildrenToComplete;
};

// src: PC_PDB_2019 0x1406b8820
BGSProcedureTreeSimultaneous::BGSProcedureTreeSimultaneous() : pFlagOverrides(0), bRequireAllChildrenToComplete(false)
{
}
}   // namespace f4m_1406b8820
