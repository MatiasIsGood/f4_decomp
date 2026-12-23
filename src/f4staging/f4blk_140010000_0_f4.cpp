// src/f4staging/f4blk_140010000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140010cf0
namespace f4m_140010cf0 {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(char* buffer, uint32_t* initFence);
void FUN_141b0f2e0(char* buffer, void* ptr, bool aligned);
void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

inline void FreeMemory(void* ptr)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, false);
}

struct BGSPackageFlagOverrides;

class IProcedure
{
public:
    virtual ~IProcedure() {}
};

class BGSProcedureBase : public IProcedure
{
public:
    struct ParameterArray
    {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
        uint64_t extra;

        ~ParameterArray()
        {
            if (allocator.data != 0)
            {
                allocator.Deallocate();
                base.size = 0;
            }
            FUN_141b10fc0(&base);
            FUN_141b11250(&allocator);
        }
    };

    ParameterArray Parameters;
    uint32_t uiFlags;
    BGSPackageFlagOverrides* pFlagOverrides;

    virtual ~BGSProcedureBase();
};

// src: PC_PDB_2019 0x140010cf0
BGSProcedureBase::~BGSProcedureBase()
{
    FreeMemory(pFlagOverrides);
}
}   // namespace f4m_140010cf0
