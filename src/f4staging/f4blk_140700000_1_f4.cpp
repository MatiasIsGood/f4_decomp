// src/f4staging/f4blk_140700000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140701d30
namespace f4m_140701d30 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);

struct UnkArray_140701d30
{
    UnkArray_140701d30()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList_140701d30
{
    UnkList_140701d30() { unk18 = false; }

    UnkArray_140701d30 unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    UnkList_140701d30 unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureSit : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureSit();
};

BGSProcedureBase* FUN_140701d30()
{
    return new BGSProcedureSit();
}
}   // namespace f4m_140701d30

// @f4 0x140701dd0
namespace f4m_140701dd0 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);

struct UnkArray_140701dd0
{
    UnkArray_140701dd0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList_140701dd0
{
    UnkList_140701dd0() { unk18 = false; }

    UnkArray_140701dd0 unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    UnkList_140701dd0 unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureSleep : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureSleep();
};

BGSProcedureBase* FUN_140701dd0()
{
    return new BGSProcedureSleep();
}
}   // namespace f4m_140701dd0
