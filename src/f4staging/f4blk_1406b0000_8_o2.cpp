// src/f4staging/f4blk_1406b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1406b82b0
namespace f4m_1406b82b0 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_1406b82b0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1406b82b0

// @f4 0x1406b82e0
namespace f4m_1406b82e0 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_1406b82e0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1406b82e0

// @f4 0x1406b8310
namespace f4m_1406b8310 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_1406b8310(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1406b8310

// @f4 0x1406b8340
namespace f4m_1406b8340 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_1406b8340(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_1406b8340(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1406b8340

// @f4 0x1406b8380
namespace f4m_1406b8380 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_1406b8380(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_1406b8380(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1406b8380

// @f4 0x1406b83c0
namespace f4m_1406b83c0 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_1406b83c0(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_1406b83c0(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1406b83c0

// @f4 0x1406b8510
namespace f4m_1406b8510 {
extern "C" void* DAT_142cf0158;
extern "C" uint32_t DAT_1438cce04;
extern "C" void FUN_1405a0e50(void* self);

struct BGSProcedureDialogueExecState_1406b8510 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint8_t unk1c;
};

extern "C" BGSProcedureDialogueExecState_1406b8510* FUN_1406b8510(BGSProcedureDialogueExecState_1406b8510* self)
{
    self->unk08 = 0;
    self->vtable = &DAT_142cf0158;
    self->unk0c = DAT_1438cce04;
    self->unk10 = DAT_1438cce04;
    FUN_1405a0e50(&self->unk14);
    self->unk1c = 0;
    return self;
}
}   // namespace f4m_1406b8510

// @f4 0x1406b8610
namespace f4m_1406b8610 {
struct ArrayHeap;
struct ArrayCount;
struct Condition;
void FUN_141b10fd0(ArrayHeap* heap) throw();
void FUN_141b10d00(ArrayCount* count) throw();
void FUN_14072aa00(Condition* condition) throw();

// src: RTTI BGSProcedureTreeConditionalItem
extern void* DAT_142cef788[];
// src: RTTI BGSProcedureTreeBranch
extern void* DAT_142cef828[];

// src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { FUN_141b10fd0(this); }
};

// src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { FUN_141b10d00(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// src: reasoned name
struct Condition {
    void* data;
    Condition() { FUN_14072aa00(this); }
};

// src: RTTI BGSProcedureTreeConditionalItem
struct ConditionalItemHead {
    void** vtable;
    ConditionalItemHead() { vtable = DAT_142cef788; }
};

// src: RTTI BGSProcedureTreeConditionalItem
struct ConditionalItem : ConditionalItemHead {
    Condition condition;
};

// src: RTTI BGSProcedureTreeBranch
struct BranchHead : ConditionalItem {
    BranchHead() { vtable = DAT_142cef828; }
};

// A procedure tree branch.  src: RTTI BGSProcedureTreeBranch
struct Branch : BranchHead {
    Array children;
    uint32_t flags;

    Branch();
};

Branch::Branch()
    : flags(0)
{
}
}   // namespace f4m_1406b8610

// @f4 0x1406b8670
namespace f4m_1406b8670 {
extern void* DAT_142cef788[];
void FUN_14072aa00(void* apThis);

void** FUN_1406b8670(void** apThis)
{
	*apThis = DAT_142cef788;
	FUN_14072aa00(apThis + 1);
	return apThis;
}
}   // namespace f4m_1406b8670

// @f4 0x1406b86c0
namespace f4m_1406b86c0 {
// src: PC_PDB_2019 0x1406b86c0

void FUN_141b10fd0(void* apThis);
void FUN_141b10d00(void* apThis);

class TESCondition
{
public:
    TESCondition();

private:
    uint32_t m_unk00; // +0x00
    uint32_t m_unk04; // +0x04
};

class BGSProcedureTreeConditionalItem
{
public:
    BGSProcedureTreeConditionalItem() {}
    virtual void Unk00();

private:
    TESCondition m_kCondition; // +0x08
};

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&m_kAllocator);
        FUN_141b10d00(&m_kBase);
    }

private:
    BSTArrayHeapAllocator m_kAllocator; // +0x00
    BSTArrayBase m_kBase;               // +0x10
};

class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem
{
public:
    BGSProcedureTreeBranch() {}
    virtual void Unk01();

private:
    BSTArray<void*> m_kChildren; // +0x10
};

class BGSProcedureTreeRandom : public BGSProcedureTreeBranch
{
public:
    BGSProcedureTreeRandom();
    virtual void Unk02();

private:
    int32_t m_iUnk28;               // +0x28
    int32_t m_iUnk2c;               // +0x2c
    bool m_bTryEachBeforeRepeating; // +0x30
};

BGSProcedureTreeRandom::BGSProcedureTreeRandom()
    : m_iUnk28(0)
    , m_bTryEachBeforeRepeating(true)
{
}
}   // namespace f4m_1406b86c0

// @f4 0x1406b87a0
namespace f4m_1406b87a0 {
// The constructor of BGSProcedureTreeSequence: a procedure-tree branch that runs its children one after another.
// src: RTTI (the three vtables it stores)

class TESCondition_1406b87a0 {
public:
    void* head;  // 00
};

void FUN_14072aa00(TESCondition_1406b87a0* a_condition);  // TESCondition's constructor
void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);   // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// The branch's child list: a BSTArray of procedure-tree items.
struct ChildArray_1406b87a0 {
    ChildArray_1406b87a0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ChildArray_1406b87a0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// One item of an AI procedure tree.  src: RTTI
class IProcedureTreeItem {
public:
    virtual void Unk00();
};

// A procedure-tree item with conditions.  src: RTTI
class BGSProcedureTreeConditionalItem : public IProcedureTreeItem {
public:
    BGSProcedureTreeConditionalItem() { FUN_14072aa00(&conditions); }

    TESCondition_1406b87a0 conditions;  // 08
};

// A procedure-tree item with child items.  src: RTTI
class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeBranch() {}

    ChildArray_1406b87a0 children;  // 10
};

// Runs its children in order.  src: RTTI
class BGSProcedureTreeSequence : public BGSProcedureTreeBranch {
public:
    BGSProcedureTreeSequence();

    uint32_t current;  // 28
};

BGSProcedureTreeSequence::BGSProcedureTreeSequence() : current(0)
{
}
}   // namespace f4m_1406b87a0

// @f4 0x1406b8890
namespace f4m_1406b8890 {
// The state's virtual table.  src: reasoned name
extern "C" char DAT_142cefeb8[];

// Initialises the first sub-record.  src: reasoned name
extern "C" void* FUN_141b10fd0(void* aField);

// Initialises the second sub-record.  src: reasoned name
extern "C" void* FUN_141b10d00(void* aField);

// The exec state object.  src: reasoned name
struct Self
{
    void* m_pVtbl;        // 0x00
    char m_a08[0x10];     // 0x08
    char m_a18[0x08];     // 0x18
};

// Initialises the simultaneous exec state.
// src: reasoned name
Self* FUN_1406b8890(Self* self)
{
    self->m_pVtbl = DAT_142cefeb8;
    char* sub = (char*)self + 8;
    FUN_141b10fd0(sub);
    FUN_141b10d00(sub + 0x10);
    return self;
}
}   // namespace f4m_1406b8890

// @f4 0x1406b88d0
namespace f4m_1406b88d0 {
struct ConditionList;
struct ArrayHeap;
struct ArrayCount;
void FUN_14072aa00(ConditionList* list) throw();
void FUN_141b10fd0(ArrayHeap* heap) throw();
void FUN_141b10d00(ArrayCount* count) throw();

// The item's conditions.  src: reasoned name
struct ConditionList {
    void* head;
    ConditionList() { FUN_14072aa00(this); }
};

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { FUN_141b10fd0(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { FUN_141b10d00(this); }
};

// The branch's children.  src: reasoned name
struct ChildArray {
    ArrayHeap heap;
    ArrayCount count;
};

// src: RTTI
class BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeConditionalItem() {}
    virtual ~BGSProcedureTreeConditionalItem();

    ConditionList conditions;
};

// src: RTTI
class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeBranch() {}
    virtual ~BGSProcedureTreeBranch();

    ChildArray children;
};

// src: RTTI
class BGSProcedureTreeStacked : public BGSProcedureTreeBranch {
public:
    BGSProcedureTreeStacked();
    virtual ~BGSProcedureTreeStacked();

    uint32_t unknown028;
};

// src: PC_PDB_2019 0x1406b88d0
BGSProcedureTreeStacked::BGSProcedureTreeStacked()
    : unknown028(0)
{
}
}   // namespace f4m_1406b88d0
