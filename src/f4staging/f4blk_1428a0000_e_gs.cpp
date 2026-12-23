// src/f4staging/f4blk_1428a0000_e_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1428ae240
namespace f4m_1428ae240 {
namespace Umbra
{
class StackAlloc;
class ImpTome;
class Tome;
void FUN_142902b40(StackAlloc* allocator, void* buffer, int size);
void FUN_142902d70(StackAlloc* allocator);
ImpTome* FUN_142904af0(StackAlloc* allocator, const Tome* tome, int size);
int FUN_1428a4c60(const ImpTome* tome);
size_t FUN_14290e060(const ImpTome* tome);

class StackAlloc
{
 public:
    StackAlloc(void* buffer, int size)
    {
        FUN_142902b40(this, buffer, size);
    }

    ~StackAlloc()
    {
        FUN_142902d70(this);
    }

 private:
    unsigned char m_state[0x28];
};

class QueryExt
{
 public:
    enum QueryType
    {
        QUERYTYPE_PATH = 0
    };

    static size_t getMemoryRequirement(QueryType type, const Tome* tome);
};

// src: PDB 1.10.155 0x1428ae240 (Umbra::QueryExt::getMemoryRequirement); shape from the CK twin 0x142bd5da0
size_t QueryExt::getMemoryRequirement(QueryType type, const Tome* tome)
{
    if (type != QUERYTYPE_PATH)
        return 0;
    if (!tome)
        return 0;
    unsigned char buffer[0x170];
    StackAlloc allocator(buffer, sizeof(buffer));
    ImpTome* imp = FUN_142904af0(&allocator, tome, 0x150);
    size_t result;
    if (FUN_1428a4c60(imp))
        result = 0;
    else
        result = FUN_14290e060(imp);
    return result;
}
}
}   // namespace f4m_1428ae240
