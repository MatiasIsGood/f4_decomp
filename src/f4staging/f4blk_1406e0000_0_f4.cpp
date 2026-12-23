// src/f4staging/f4blk_1406e0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1406e06e0
namespace f4m_1406e06e0 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);

struct UnkArray_1406e06e0
{
    UnkArray_1406e06e0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList_1406e06e0
{
    UnkList_1406e06e0() { unk18 = false; }

    UnkArray_1406e06e0 unk00;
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

    UnkList_1406e06e0 unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureFollow : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureFollow();
};

BGSProcedureBase* FUN_1406e06e0()
{
    return new BGSProcedureFollow();
}
}   // namespace f4m_1406e06e0

// @f4 0x1406e0780
namespace f4m_1406e0780 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);


template<class T, class Allocator> class BSTArray {
    Allocator allocator;
    BSTArrayBase arrayBase;
public:
    BSTArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&arrayBase);
    }
};

class BGSPackageFlagOverrides;
class __declspec(novtable) IProcedure {
public:
    virtual ~IProcedure();
};
class BGSProcedureBase : public IProcedure {
    struct ParameterArray {
        struct Parameter;
        BSTArray<Parameter, BSTArrayHeapAllocator> ParametersA;
        bool bPointerMode;
        ParameterArray() : bPointerMode(false) {}
    } Parameters;
    unsigned uiFlags;
    BGSPackageFlagOverrides* pFlagOverrides;
public:
    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();
};
class BGSProcedureFollowTo : public BGSProcedureBase {
    bool bProtectLeader;
public:
    BGSProcedureFollowTo() : bProtectLeader(false) {}
    virtual ~BGSProcedureFollowTo();
};

template<class Base> class IBSTCreator {
public:
    virtual Base* Create() const = 0;
};
template<class Derived, class Base> class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x1406e0780
IProcedure* BSTDerivedCreator<BGSProcedureFollowTo, IProcedure>::Create() const
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(BGSProcedureFollowTo), 0, false);
    return new (storage) BGSProcedureFollowTo;
}
}   // namespace f4m_1406e0780
