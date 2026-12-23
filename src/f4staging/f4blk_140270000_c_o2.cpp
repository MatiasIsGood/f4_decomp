// src/f4staging/f4blk_140270000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14027cd90
namespace f4m_14027cd90 {
// src: strings (returns the BIPED_PART enum value names P_OTHER..P_ADDONARM, NUMFILTERPARTS)
enum BIPED_PART {
    P_OTHER = 0,
    P_HEAD = 1,
    P_BODY = 2,
    P_SPINE1 = 3,
    P_SPINE2 = 4,
    P_LUPPERARM = 5,
    P_LFOREARM = 6,
    P_LHAND = 7,
    P_LTHIGH = 8,
    P_LCALF = 9,
    P_LFOOT = 10,
    P_RUPPERARM = 11,
    P_RFOREARM = 12,
    P_RHAND = 13,
    P_RTHIGH = 14,
    P_RCALF = 15,
    P_RFOOT = 16,
    P_TAIL = 17,
    P_SHIELD = 18,
    P_QUIVER = 19,
    P_WEAPON = 20,
    P_PONYTAIL = 21,
    P_WING = 22,
    P_PACK = 23,
    P_CHAIN = 24,
    P_ADDONHEAD = 25,
    P_ADDONCHEST = 26,
    P_ADDONLEG = 27,
    P_ADDONARM = 28,
    NUMFILTERPARTS = 32
};
const char* GetBipedPartName(BIPED_PART part)
{
    switch (part) {
    case P_OTHER:
        return "P_OTHER";
    case P_HEAD:
        return "P_HEAD";
    case P_BODY:
        return "P_BODY";
    case P_SPINE1:
        return "P_SPINE1";
    case P_SPINE2:
        return "P_SPINE2";
    case P_LUPPERARM:
        return "P_LUPPERARM";
    case P_LFOREARM:
        return "P_LFOREARM";
    case P_LHAND:
        return "P_LHAND";
    case P_LTHIGH:
        return "P_LTHIGH";
    case P_LCALF:
        return "P_LCALF";
    case P_LFOOT:
        return "P_LFOOT";
    case P_RUPPERARM:
        return "P_RUPPERARM";
    case P_RFOREARM:
        return "P_RFOREARM";
    case P_RHAND:
        return "P_RHAND";
    case P_RTHIGH:
        return "P_RTHIGH";
    case P_RCALF:
        return "P_RCALF";
    case P_RFOOT:
        return "P_RFOOT";
    case P_TAIL:
        return "P_TAIL";
    case P_SHIELD:
        return "P_SHIELD";
    case P_QUIVER:
        return "P_QUIVER";
    case P_WEAPON:
        return "P_WEAPON";
    case P_PONYTAIL:
        return "P_PONYTAIL";
    case P_WING:
        return "P_WING";
    case P_PACK:
        return "P_PACK";
    case P_CHAIN:
        return "P_CHAIN";
    case P_ADDONHEAD:
        return "P_ADDONHEAD";
    case P_ADDONCHEST:
        return "P_ADDONCHEST";
    case P_ADDONLEG:
        return "P_ADDONLEG";
    case P_ADDONARM:
        return "P_ADDONARM";
    case NUMFILTERPARTS:
        return "NUMFILTERPARTS";
    default:
        return "BIPED_PART";
    }
}
}   // namespace f4m_14027cd90

// @f4 0x14027cf40
namespace f4m_14027cf40 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14027cf40(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14027cf40

// @f4 0x14027cf50
namespace f4m_14027cf50 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14027cf50(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14027cf50

// @f4 0x14027cfd0
namespace f4m_14027cfd0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14027cfd0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14027cfd0
