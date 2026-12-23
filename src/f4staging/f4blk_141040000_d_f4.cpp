// src/f4staging/f4blk_141040000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14104da10
namespace f4m_14104da10 {
// src: PC_PDB_2019 0x14104da10 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern long DAT_145c08e70;

class NiRefObject
{
public:
    NiRefObject() : unk08(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(BGSObjectInstance const&);
    ~BGSObjectInstance();

    uint8_t data[0x10];
};

struct CombatFlagsT_int
{
    CombatFlagsT_int() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct CombatInventoryItemSlot
{
    CombatInventoryItemSlot() : unk00(0), unk08(0) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

class CombatInventoryItem : public NiRefObject
{
public:
    CombatInventoryItem(BGSObjectInstance const&, float);

    BGSObjectInstance Item;   // 10
    float fScore;   // 20
    CombatFlagsT_int Flags;   // 24 CombatFlagsT<int>
    CombatInventoryItemSlot Slot;   // 28 CombatInventoryItemSlot
};

CombatInventoryItem::CombatInventoryItem(BGSObjectInstance const& arItem, float afScore)
    : Item(arItem), fScore(afScore), Flags(), Slot()
{
}
}   // namespace f4m_14104da10
