// src/f4staging/f4blk_141320000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141327600
namespace f4m_141327600 {
struct TESForm
{
    uint8_t pad00[0x1a];
    uint8_t cFormType;
};

extern "C" bool FUN_14014f1f0(uint32_t type);

class GameScript
{
public:
    class InventoryEventHandler
    {
    public:
        bool ValidInventoryFilter(TESForm const* apFilter);
    };
};

// src: PC_PDB_2019 0x141327600
bool GameScript::InventoryEventHandler::ValidInventoryFilter(TESForm const* apFilter)
{
    bool result = (apFilter == nullptr);
    if (!result)
    {
        uint32_t type = apFilter->cFormType;
        result = (type == 0x5e || type == 4 || type == 8 || FUN_14014f1f0(type) != false);
    }
    return result;
}
}   // namespace f4m_141327600
