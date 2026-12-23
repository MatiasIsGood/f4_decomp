// src/f4staging/f4blk_140090000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x140097af0
namespace f4m_140097af0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;      // cbuffer
extern int DAT_1438cce00;       // uiinitFence

struct ScopedMemoryContext_140097af0
{
    explicit ScopedMemoryContext_140097af0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140097af0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();   // MemoryManager::UpdateInitState

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class BSExtraData
{
public:
    BSExtraData(uint8_t t) throw() : pNext(0), flags(0), type(t) {}
    virtual ~BSExtraData() throw();
    BSExtraData* pNext;     // 0x08
    uint16_t flags;         // 0x10
    uint8_t type;           // 0x12
};

class ExtraFavorCost : public BSExtraData
{
public:
    ExtraFavorCost() throw() : BSExtraData(0x97), fCost(0.0f) {}
    virtual ~ExtraFavorCost() throw();

    float fCost;            // 0x18
};

class ExtraDataList
{
public:
    void SetFavorCost(float afCost);
    BSExtraData* GetExtraData(uint8_t type) const throw();
    BSExtraData* AddExtra(BSExtraData* extra) throw();
    bool RemoveExtra(uint8_t type) throw();
};

// src: PC_PDB_2019 0x140097af0
void ExtraDataList::SetFavorCost(float afCost)
{
    ScopedMemoryContext_140097af0 scope(0x5e);
    if (afCost != 0.0f)
    {
        ExtraFavorCost* extra = (ExtraFavorCost*)GetExtraData(0x97);
        if (!extra)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
            extra = memory ? new (memory) ExtraFavorCost() : 0;
            AddExtra(extra);
        }
        extra->fCost = afCost;
    }
    else
    {
        RemoveExtra(0x97);
    }
}
}   // namespace f4m_140097af0
