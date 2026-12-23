// src/f4staging/f4blk_141080000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141080090
namespace f4m_141080090 {

extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad80e8;
extern uint32_t DAT_145ad80ec;
extern uint32_t DAT_145ad8210;
extern uint32_t DAT_145ad8214;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141080090()
{
    if ((DAT_145ad8214 & 1) == 0) {
        DAT_145ad8214 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = FUN_14108a550("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad80ec & 1) == 0) {
            DAT_145ad80ec |= 1;
            DAT_145ad80e8 = FUN_14108a550("CombatMagicCasterLight");
        }
        uint32_t value2 = DAT_145ad80e8;
        DAT_145ad8210 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8210;
}
}   // namespace f4m_141080090

// @f4 0x141080150
namespace f4m_141080150 {
// CombatObjectBase::GenerateClassType  // src: PDB 1.10.155
extern unsigned int FUN_14108a550(const char* className);

// Class-type id and init guard of CombatInventoryItemMagic::GetClassType.  // src: PDB 1.10.155
extern unsigned int DAT_145ad8090;
extern unsigned int DAT_145ad8094;

// Class-type id and init guard of CombatMagicCasterOffensive::GetClassType.  // src: PDB 1.10.155
extern unsigned int DAT_145ad80b0;
extern unsigned int DAT_145ad80b4;

// Class-type id and init guard of this instantiation.  // src: PDB 1.10.155
extern unsigned int DAT_145ad8130;
extern unsigned int DAT_145ad8134;

class CombatInventoryItemMagic;
class CombatMagicCasterOffensive;

template <class Inventory, class Caster>
class CombatInventoryItemMagicT
{
public:
    static unsigned int GetClassType();
};

// Combines the class-type ids of the inventory item and the caster classes with
// this instantiation's own id, initializing each once.  // src: PDB 1.10.155
template <>
unsigned int CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>::GetClassType()
{
    unsigned int inventoryClassType;
    unsigned int casterClassType;
    unsigned int classType;

    if ((DAT_145ad8134 & 1) == 0)
    {
        DAT_145ad8134 |= 1;

        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = inventoryClassType = FUN_14108a550("CombatInventoryItemMagic");
        } else {
            inventoryClassType = DAT_145ad8090;
        }

        if ((DAT_145ad80b4 & 1) == 0) {
            DAT_145ad80b4 |= 1;
            DAT_145ad80b0 = casterClassType = FUN_14108a550("CombatMagicCasterOffensive");
        } else {
            casterClassType = DAT_145ad80b0;
        }

        classType = inventoryClassType ^ casterClassType ^ FUN_14108a550("CombatInventoryItemMagicT");
        DAT_145ad8130 = classType;
        return classType;
    }

    return DAT_145ad8130;
}
}   // namespace f4m_141080150

// @f4 0x141080210
namespace f4m_141080210 {

extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad8120;
extern uint32_t DAT_145ad8124;
extern uint32_t DAT_145ad82f0;
extern uint32_t DAT_145ad82f4;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141080210()
{
    if ((DAT_145ad82f4 & 1) == 0) {
        DAT_145ad82f4 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = FUN_14108a550("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad8124 & 1) == 0) {
            DAT_145ad8124 |= 1;
            DAT_145ad8120 = FUN_14108a550("CombatMagicCasterParalyze");
        }
        uint32_t value2 = DAT_145ad8120;
        DAT_145ad82f0 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad82f0;
}
}   // namespace f4m_141080210

// @f4 0x1410802d0
namespace f4m_1410802d0 {

extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad8118;
extern uint32_t DAT_145ad811c;
extern uint32_t DAT_145ad82d0;
extern uint32_t DAT_145ad82d4;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_1410802d0()
{
    if ((DAT_145ad82d4 & 1) == 0) {
        DAT_145ad82d4 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = FUN_14108a550("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad811c & 1) == 0) {
            DAT_145ad811c |= 1;
            DAT_145ad8118 = FUN_14108a550("CombatMagicCasterReanimate");
        }
        uint32_t value2 = DAT_145ad8118;
        DAT_145ad82d0 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad82d0;
}
}   // namespace f4m_1410802d0

// @f4 0x141080390
namespace f4m_141080390 {

extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad80c0;
extern uint32_t DAT_145ad80c4;
extern uint32_t DAT_145ad8170;
extern uint32_t DAT_145ad8174;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141080390()
{
    if ((DAT_145ad8174 & 1) == 0) {
        DAT_145ad8174 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = FUN_14108a550("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad80c4 & 1) == 0) {
            DAT_145ad80c4 |= 1;
            DAT_145ad80c0 = FUN_14108a550("CombatMagicCasterRestore");
        }
        uint32_t value2 = DAT_145ad80c0;
        DAT_145ad8170 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8170;
}
}   // namespace f4m_141080390

// @f4 0x141080450
namespace f4m_141080450 {

extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad8128;
extern uint32_t DAT_145ad812c;
extern uint32_t DAT_145ad8310;
extern uint32_t DAT_145ad8314;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141080450()
{
    if ((DAT_145ad8314 & 1) == 0) {
        DAT_145ad8314 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = FUN_14108a550("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad812c & 1) == 0) {
            DAT_145ad812c |= 1;
            DAT_145ad8128 = FUN_14108a550("CombatMagicCasterScript");
        }
        uint32_t value2 = DAT_145ad8128;
        DAT_145ad8310 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8310;
}
}   // namespace f4m_141080450

// @f4 0x141080510
namespace f4m_141080510 {

extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad80d0;
extern uint32_t DAT_145ad80d4;
extern uint32_t DAT_145ad81b0;
extern uint32_t DAT_145ad81b4;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141080510()
{
    if ((DAT_145ad81b4 & 1) == 0) {
        DAT_145ad81b4 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = FUN_14108a550("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad80d4 & 1) == 0) {
            DAT_145ad80d4 |= 1;
            DAT_145ad80d0 = FUN_14108a550("CombatMagicCasterStagger");
        }
        uint32_t value2 = DAT_145ad80d0;
        DAT_145ad81b0 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad81b0;
}
}   // namespace f4m_141080510

// @f4 0x1410805d0
namespace f4m_1410805d0 {

extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad80c8;
extern uint32_t DAT_145ad80cc;
extern uint32_t DAT_145ad8190;
extern uint32_t DAT_145ad8194;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_1410805d0()
{
    if ((DAT_145ad8194 & 1) == 0) {
        DAT_145ad8194 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = FUN_14108a550("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad80cc & 1) == 0) {
            DAT_145ad80cc |= 1;
            DAT_145ad80c8 = FUN_14108a550("CombatMagicCasterSummon");
        }
        uint32_t value2 = DAT_145ad80c8;
        DAT_145ad8190 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8190;
}
}   // namespace f4m_1410805d0

// @f4 0x141080690
namespace f4m_141080690 {

extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad8110;
extern uint32_t DAT_145ad8114;
extern uint32_t DAT_145ad82b0;
extern uint32_t DAT_145ad82b4;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141080690()
{
    if ((DAT_145ad82b4 & 1) == 0) {
        DAT_145ad82b4 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = FUN_14108a550("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad8114 & 1) == 0) {
            DAT_145ad8114 |= 1;
            DAT_145ad8110 = FUN_14108a550("CombatMagicCasterTargetEffect");
        }
        uint32_t value2 = DAT_145ad8110;
        DAT_145ad82b0 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad82b0;
}
}   // namespace f4m_141080690

// @f4 0x141080750
namespace f4m_141080750 {

extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad80b8;
extern uint32_t DAT_145ad80bc;
extern uint32_t DAT_145ad8150;
extern uint32_t DAT_145ad8154;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141080750()
{
    if ((DAT_145ad8154 & 1) == 0) {
        DAT_145ad8154 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = FUN_14108a550("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad80bc & 1) == 0) {
            DAT_145ad80bc |= 1;
            DAT_145ad80b8 = FUN_14108a550("CombatMagicCasterWard");
        }
        uint32_t value2 = DAT_145ad80b8;
        DAT_145ad8150 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8150;
}
}   // namespace f4m_141080750

// @f4 0x141080810
namespace f4m_141080810 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad8108;
extern uint32_t DAT_145ad810c;
extern uint32_t DAT_145ad82a0;
extern uint32_t DAT_145ad82a4;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141080810()
{
    if ((DAT_145ad82a4 & 1) == 0) {
        DAT_145ad82a4 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = FUN_14108a550("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad810c & 1) == 0) {
            DAT_145ad810c |= 1;
            DAT_145ad8108 = FUN_14108a550("CombatMagicCasterArmor");
        }
        uint32_t value2 = DAT_145ad8108;
        DAT_145ad82a0 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad82a0;
}
}   // namespace f4m_141080810

// @f4 0x1410808d0
namespace f4m_1410808d0 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad8100;
extern uint32_t DAT_145ad8104;
extern uint32_t DAT_145ad8280;
extern uint32_t DAT_145ad8284;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_1410808d0()
{
    if ((DAT_145ad8284 & 1) == 0) {
        DAT_145ad8284 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = FUN_14108a550("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad8104 & 1) == 0) {
            DAT_145ad8104 |= 1;
            DAT_145ad8100 = FUN_14108a550("CombatMagicCasterBoundItem");
        }
        uint32_t value2 = DAT_145ad8100;
        DAT_145ad8280 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8280;
}
}   // namespace f4m_1410808d0

// @f4 0x141080990
namespace f4m_141080990 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad80f8;
extern uint32_t DAT_145ad80fc;
extern uint32_t DAT_145ad8260;
extern uint32_t DAT_145ad8264;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141080990()
{
    if ((DAT_145ad8264 & 1) == 0) {
        DAT_145ad8264 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = FUN_14108a550("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad80fc & 1) == 0) {
            DAT_145ad80fc |= 1;
            DAT_145ad80f8 = FUN_14108a550("CombatMagicCasterChameleon");
        }
        uint32_t value2 = DAT_145ad80f8;
        DAT_145ad8260 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8260;
}
}   // namespace f4m_141080990

// @f4 0x141080a50
namespace f4m_141080a50 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad80e0;
extern uint32_t DAT_145ad80e4;
extern uint32_t DAT_145ad8200;
extern uint32_t DAT_145ad8204;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141080a50()
{
    if ((DAT_145ad8204 & 1) == 0) {
        DAT_145ad8204 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = FUN_14108a550("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad80e4 & 1) == 0) {
            DAT_145ad80e4 |= 1;
            DAT_145ad80e0 = FUN_14108a550("CombatMagicCasterCloak");
        }
        uint32_t value2 = DAT_145ad80e0;
        DAT_145ad8200 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8200;
}
}   // namespace f4m_141080a50

// @f4 0x141080b10
namespace f4m_141080b10 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad80d8;
extern uint32_t DAT_145ad80dc;
extern uint32_t DAT_145ad81e0;
extern uint32_t DAT_145ad81e4;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141080b10()
{
    if ((DAT_145ad81e4 & 1) == 0) {
        DAT_145ad81e4 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = FUN_14108a550("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad80dc & 1) == 0) {
            DAT_145ad80dc |= 1;
            DAT_145ad80d8 = FUN_14108a550("CombatMagicCasterDisarm");
        }
        uint32_t value2 = DAT_145ad80d8;
        DAT_145ad81e0 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad81e0;
}
}   // namespace f4m_141080b10

// @f4 0x141080bd0
namespace f4m_141080bd0 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad80f0;
extern uint32_t DAT_145ad80f4;
extern uint32_t DAT_145ad8240;
extern uint32_t DAT_145ad8244;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141080bd0()
{
    if ((DAT_145ad8244 & 1) == 0) {
        DAT_145ad8244 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = FUN_14108a550("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad80f4 & 1) == 0) {
            DAT_145ad80f4 |= 1;
            DAT_145ad80f0 = FUN_14108a550("CombatMagicCasterInvisibility");
        }
        uint32_t value2 = DAT_145ad80f0;
        DAT_145ad8240 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8240;
}
}   // namespace f4m_141080bd0

// @f4 0x141080c90
namespace f4m_141080c90 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad80e8;
extern uint32_t DAT_145ad80ec;
extern uint32_t DAT_145ad8220;
extern uint32_t DAT_145ad8224;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141080c90()
{
    if ((DAT_145ad8224 & 1) == 0) {
        DAT_145ad8224 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = FUN_14108a550("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad80ec & 1) == 0) {
            DAT_145ad80ec |= 1;
            DAT_145ad80e8 = FUN_14108a550("CombatMagicCasterLight");
        }
        uint32_t value2 = DAT_145ad80e8;
        DAT_145ad8220 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8220;
}
}   // namespace f4m_141080c90

// @f4 0x141080d50
namespace f4m_141080d50 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad80b0;
extern uint32_t DAT_145ad80b4;
extern uint32_t DAT_145ad8140;
extern uint32_t DAT_145ad8144;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141080d50()
{
    if ((DAT_145ad8144 & 1) == 0) {
        DAT_145ad8144 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = FUN_14108a550("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad80b4 & 1) == 0) {
            DAT_145ad80b4 |= 1;
            DAT_145ad80b0 = FUN_14108a550("CombatMagicCasterOffensive");
        }
        uint32_t value2 = DAT_145ad80b0;
        DAT_145ad8140 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8140;
}
}   // namespace f4m_141080d50

// @f4 0x141080e10
namespace f4m_141080e10 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad8120;
extern uint32_t DAT_145ad8124;
extern uint32_t DAT_145ad8300;
extern uint32_t DAT_145ad8304;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141080e10()
{
    if ((DAT_145ad8304 & 1) == 0) {
        DAT_145ad8304 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = FUN_14108a550("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad8124 & 1) == 0) {
            DAT_145ad8124 |= 1;
            DAT_145ad8120 = FUN_14108a550("CombatMagicCasterParalyze");
        }
        uint32_t value2 = DAT_145ad8120;
        DAT_145ad8300 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8300;
}
}   // namespace f4m_141080e10

// @f4 0x141080ed0
namespace f4m_141080ed0 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad8118;
extern uint32_t DAT_145ad811c;
extern uint32_t DAT_145ad82e0;
extern uint32_t DAT_145ad82e4;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141080ed0()
{
    if ((DAT_145ad82e4 & 1) == 0) {
        DAT_145ad82e4 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = FUN_14108a550("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad811c & 1) == 0) {
            DAT_145ad811c |= 1;
            DAT_145ad8118 = FUN_14108a550("CombatMagicCasterReanimate");
        }
        uint32_t value2 = DAT_145ad8118;
        DAT_145ad82e0 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad82e0;
}
}   // namespace f4m_141080ed0

// @f4 0x141080f90
namespace f4m_141080f90 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad80c0;
extern uint32_t DAT_145ad80c4;
extern uint32_t DAT_145ad8180;
extern uint32_t DAT_145ad8184;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141080f90()
{
    if ((DAT_145ad8184 & 1) == 0) {
        DAT_145ad8184 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = FUN_14108a550("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad80c4 & 1) == 0) {
            DAT_145ad80c4 |= 1;
            DAT_145ad80c0 = FUN_14108a550("CombatMagicCasterRestore");
        }
        uint32_t value2 = DAT_145ad80c0;
        DAT_145ad8180 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8180;
}
}   // namespace f4m_141080f90
