// src/f4staging/f4blk_140120000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140123f30
namespace f4m_140123f30 {
// addr: 0x140123f30
// src: PC_PDB_2019 0x140123f30
// src: RTTI class BGSStoryManagerBranchNode

void FUN_140151e30(void* self);   // TESForm::TESForm
void FUN_14072aa00(void* self);   // TESCondition::TESCondition
void FUN_141b10fd0(void* self);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void FUN_141b10d00(void* self);   // BSTArrayBase::BSTArrayBase
void FUN_141b10fc0(void* self);   // BSTArrayBase::~BSTArrayBase
void FUN_141b11250(void* self);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
void FUN_1407f1d80(void* self);   // BGSStoryManagerNodeBase::InitializeData
extern void* DAT_142c56748[];     // BGSStoryManagerNodeBase vftable
extern void* DAT_142c569c8[];     // BGSStoryManagerBranchNode vftable

struct TESForm_140123f30
{
    TESForm_140123f30(void** vtbl)
    {
        FUN_140151e30(this);
        vftable = vtbl;
    }
    ~TESForm_140123f30();

    void** vftable;
    uint8_t pad08[0x12];
    uint8_t formType;    // 1A
    uint8_t pad1B[5];
};

struct TESCondition_140123f30
{
    TESCondition_140123f30() { FUN_14072aa00(this); }
    ~TESCondition_140123f30();

    void* head;
};

struct NodeArray_140123f30
{
    NodeArray_140123f30()
    {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
    ~NodeArray_140123f30()
    {
        FUN_141b10fc0(&base);
        FUN_141b11250(&alloc);
    }

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct BGSStoryManagerNodeBase_140123f30 : TESForm_140123f30
{
    BGSStoryManagerNodeBase_140123f30(void** vtbl) : TESForm_140123f30(DAT_142c56748), unk20(0)
    {
        FUN_1407f1d80(this);
        vftable = vtbl;
    }

    uint32_t unk20;
    uint8_t pad24[0x1C];
    TESCondition_140123f30 conditions;   // 40
};

struct BGSStoryManagerBranchNode_140123f30 : BGSStoryManagerNodeBase_140123f30
{
    BGSStoryManagerBranchNode_140123f30();

    NodeArray_140123f30 children;   // 48
};

BGSStoryManagerBranchNode_140123f30::BGSStoryManagerBranchNode_140123f30() : BGSStoryManagerNodeBase_140123f30(DAT_142c569c8)
{
    formType = 0x74;
}
}   // namespace f4m_140123f30
