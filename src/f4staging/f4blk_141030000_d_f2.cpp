// src/f4staging/f4blk_141030000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14103d710
namespace f4m_14103d710 {
// src: PC_PDB_2019 0x14103d710 (declaration types; members are read and written at byte offsets)

extern float DAT_143722b80;

class CombatInventoryItem {
public:
    virtual ~CombatInventoryItem();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual float GetMaxRange();  // 30

    uint8_t unk08[0x20 - 0x08];
    float unk20;    // 20
    uint8_t unk24;  // 24
};

class CombatEquipment {
public:
    bool CheckItemRange(CombatInventoryItem* item) const;

    uint8_t unk00[0x18];
    float unk18;  // 18
    uint8_t unk1c[0x20 - 0x1c];
    float unk20;  // 20
    float unk24;  // 24
};

bool CombatEquipment::CheckItemRange(CombatInventoryItem* item) const
{
    bool result = true;
    float range = item->GetMaxRange();
    if (range > 0.0f && unk18 > 0.0f && range < unk20) {
        if (range < unk24) {
            result = false;
        } else if ((item->unk24 & 0xf) != 0 || unk18 * DAT_143722b80 > item->unk20) {
            result = false;
        }
    }
    return result;
}
}   // namespace f4m_14103d710
