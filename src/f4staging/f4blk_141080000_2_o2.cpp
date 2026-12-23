// src/f4staging/f4blk_141080000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141082010
namespace f4m_141082010 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad8108;
extern uint32_t DAT_145ad810c;
extern uint32_t DAT_145ad8298;
extern uint32_t DAT_145ad829c;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141082010()
{
    if ((DAT_145ad829c & 1) == 0) {
        DAT_145ad829c |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = FUN_14108a550("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad810c & 1) == 0) {
            DAT_145ad810c |= 1;
            DAT_145ad8108 = FUN_14108a550("CombatMagicCasterArmor");
        }
        uint32_t value2 = DAT_145ad8108;
        DAT_145ad8298 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8298;
}
}   // namespace f4m_141082010

// @f4 0x1410820d0
namespace f4m_1410820d0 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad8100;
extern uint32_t DAT_145ad8104;
extern uint32_t DAT_145ad8278;
extern uint32_t DAT_145ad827c;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_1410820d0()
{
    if ((DAT_145ad827c & 1) == 0) {
        DAT_145ad827c |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = FUN_14108a550("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad8104 & 1) == 0) {
            DAT_145ad8104 |= 1;
            DAT_145ad8100 = FUN_14108a550("CombatMagicCasterBoundItem");
        }
        uint32_t value2 = DAT_145ad8100;
        DAT_145ad8278 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8278;
}
}   // namespace f4m_1410820d0

// @f4 0x141082190
namespace f4m_141082190 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad80f8;
extern uint32_t DAT_145ad80fc;
extern uint32_t DAT_145ad8258;
extern uint32_t DAT_145ad825c;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141082190()
{
    if ((DAT_145ad825c & 1) == 0) {
        DAT_145ad825c |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = FUN_14108a550("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad80fc & 1) == 0) {
            DAT_145ad80fc |= 1;
            DAT_145ad80f8 = FUN_14108a550("CombatMagicCasterChameleon");
        }
        uint32_t value2 = DAT_145ad80f8;
        DAT_145ad8258 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8258;
}
}   // namespace f4m_141082190

// @f4 0x141082250
namespace f4m_141082250 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad80e0;
extern uint32_t DAT_145ad80e4;
extern uint32_t DAT_145ad81f8;
extern uint32_t DAT_145ad81fc;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141082250()
{
    if ((DAT_145ad81fc & 1) == 0) {
        DAT_145ad81fc |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = FUN_14108a550("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad80e4 & 1) == 0) {
            DAT_145ad80e4 |= 1;
            DAT_145ad80e0 = FUN_14108a550("CombatMagicCasterCloak");
        }
        uint32_t value2 = DAT_145ad80e0;
        DAT_145ad81f8 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad81f8;
}
}   // namespace f4m_141082250

// @f4 0x141082310
namespace f4m_141082310 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad80d8;
extern uint32_t DAT_145ad80dc;
extern uint32_t DAT_145ad81d8;
extern uint32_t DAT_145ad81dc;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141082310()
{
    if ((DAT_145ad81dc & 1) == 0) {
        DAT_145ad81dc |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = FUN_14108a550("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad80dc & 1) == 0) {
            DAT_145ad80dc |= 1;
            DAT_145ad80d8 = FUN_14108a550("CombatMagicCasterDisarm");
        }
        uint32_t value2 = DAT_145ad80d8;
        DAT_145ad81d8 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad81d8;
}
}   // namespace f4m_141082310

// @f4 0x1410823d0
namespace f4m_1410823d0 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad80f0;
extern uint32_t DAT_145ad80f4;
extern uint32_t DAT_145ad8238;
extern uint32_t DAT_145ad823c;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_1410823d0()
{
    if ((DAT_145ad823c & 1) == 0) {
        DAT_145ad823c |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = FUN_14108a550("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad80f4 & 1) == 0) {
            DAT_145ad80f4 |= 1;
            DAT_145ad80f0 = FUN_14108a550("CombatMagicCasterInvisibility");
        }
        uint32_t value2 = DAT_145ad80f0;
        DAT_145ad8238 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8238;
}
}   // namespace f4m_1410823d0

// @f4 0x141082490
namespace f4m_141082490 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad80e8;
extern uint32_t DAT_145ad80ec;
extern uint32_t DAT_145ad8218;
extern uint32_t DAT_145ad821c;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141082490()
{
    if ((DAT_145ad821c & 1) == 0) {
        DAT_145ad821c |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = FUN_14108a550("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad80ec & 1) == 0) {
            DAT_145ad80ec |= 1;
            DAT_145ad80e8 = FUN_14108a550("CombatMagicCasterLight");
        }
        uint32_t value2 = DAT_145ad80e8;
        DAT_145ad8218 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8218;
}
}   // namespace f4m_141082490

// @f4 0x141082550
namespace f4m_141082550 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad80b0;
extern uint32_t DAT_145ad80b4;
extern uint32_t DAT_145ad8138;
extern uint32_t DAT_145ad813c;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141082550()
{
    if ((DAT_145ad813c & 1) == 0) {
        DAT_145ad813c |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = FUN_14108a550("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad80b4 & 1) == 0) {
            DAT_145ad80b4 |= 1;
            DAT_145ad80b0 = FUN_14108a550("CombatMagicCasterOffensive");
        }
        uint32_t value2 = DAT_145ad80b0;
        DAT_145ad8138 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8138;
}
}   // namespace f4m_141082550

// @f4 0x141082610
namespace f4m_141082610 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad8120;
extern uint32_t DAT_145ad8124;
extern uint32_t DAT_145ad82f8;
extern uint32_t DAT_145ad82fc;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141082610()
{
    if ((DAT_145ad82fc & 1) == 0) {
        DAT_145ad82fc |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = FUN_14108a550("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad8124 & 1) == 0) {
            DAT_145ad8124 |= 1;
            DAT_145ad8120 = FUN_14108a550("CombatMagicCasterParalyze");
        }
        uint32_t value2 = DAT_145ad8120;
        DAT_145ad82f8 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad82f8;
}
}   // namespace f4m_141082610

// @f4 0x1410826d0
namespace f4m_1410826d0 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad8118;
extern uint32_t DAT_145ad811c;
extern uint32_t DAT_145ad82d8;
extern uint32_t DAT_145ad82dc;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_1410826d0()
{
    if ((DAT_145ad82dc & 1) == 0) {
        DAT_145ad82dc |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = FUN_14108a550("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad811c & 1) == 0) {
            DAT_145ad811c |= 1;
            DAT_145ad8118 = FUN_14108a550("CombatMagicCasterReanimate");
        }
        uint32_t value2 = DAT_145ad8118;
        DAT_145ad82d8 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad82d8;
}
}   // namespace f4m_1410826d0

// @f4 0x141082790
namespace f4m_141082790 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad80c0;
extern uint32_t DAT_145ad80c4;
extern uint32_t DAT_145ad8178;
extern uint32_t DAT_145ad817c;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141082790()
{
    if ((DAT_145ad817c & 1) == 0) {
        DAT_145ad817c |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = FUN_14108a550("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad80c4 & 1) == 0) {
            DAT_145ad80c4 |= 1;
            DAT_145ad80c0 = FUN_14108a550("CombatMagicCasterRestore");
        }
        uint32_t value2 = DAT_145ad80c0;
        DAT_145ad8178 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8178;
}
}   // namespace f4m_141082790

// @f4 0x141082850
namespace f4m_141082850 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad8128;
extern uint32_t DAT_145ad812c;
extern uint32_t DAT_145ad8318;
extern uint32_t DAT_145ad831c;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141082850()
{
    if ((DAT_145ad831c & 1) == 0) {
        DAT_145ad831c |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = FUN_14108a550("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad812c & 1) == 0) {
            DAT_145ad812c |= 1;
            DAT_145ad8128 = FUN_14108a550("CombatMagicCasterScript");
        }
        uint32_t value2 = DAT_145ad8128;
        DAT_145ad8318 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8318;
}
}   // namespace f4m_141082850

// @f4 0x141082910
namespace f4m_141082910 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad80d0;
extern uint32_t DAT_145ad80d4;
extern uint32_t DAT_145ad81b8;
extern uint32_t DAT_145ad81bc;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141082910()
{
    if ((DAT_145ad81bc & 1) == 0) {
        DAT_145ad81bc |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = FUN_14108a550("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad80d4 & 1) == 0) {
            DAT_145ad80d4 |= 1;
            DAT_145ad80d0 = FUN_14108a550("CombatMagicCasterStagger");
        }
        uint32_t value2 = DAT_145ad80d0;
        DAT_145ad81b8 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad81b8;
}
}   // namespace f4m_141082910

// @f4 0x1410829d0
namespace f4m_1410829d0 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad80c8;
extern uint32_t DAT_145ad80cc;
extern uint32_t DAT_145ad8198;
extern uint32_t DAT_145ad819c;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_1410829d0()
{
    if ((DAT_145ad819c & 1) == 0) {
        DAT_145ad819c |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = FUN_14108a550("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad80cc & 1) == 0) {
            DAT_145ad80cc |= 1;
            DAT_145ad80c8 = FUN_14108a550("CombatMagicCasterSummon");
        }
        uint32_t value2 = DAT_145ad80c8;
        DAT_145ad8198 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8198;
}
}   // namespace f4m_1410829d0

// @f4 0x141082a90
namespace f4m_141082a90 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad8110;
extern uint32_t DAT_145ad8114;
extern uint32_t DAT_145ad82b8;
extern uint32_t DAT_145ad82bc;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141082a90()
{
    if ((DAT_145ad82bc & 1) == 0) {
        DAT_145ad82bc |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = FUN_14108a550("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad8114 & 1) == 0) {
            DAT_145ad8114 |= 1;
            DAT_145ad8110 = FUN_14108a550("CombatMagicCasterTargetEffect");
        }
        uint32_t value2 = DAT_145ad8110;
        DAT_145ad82b8 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad82b8;
}
}   // namespace f4m_141082a90

// @f4 0x141082b50
namespace f4m_141082b50 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad80b8;
extern uint32_t DAT_145ad80bc;
extern uint32_t DAT_145ad8158;
extern uint32_t DAT_145ad815c;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141082b50()
{
    if ((DAT_145ad815c & 1) == 0) {
        DAT_145ad815c |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = FUN_14108a550("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad80bc & 1) == 0) {
            DAT_145ad80bc |= 1;
            DAT_145ad80b8 = FUN_14108a550("CombatMagicCasterWard");
        }
        uint32_t value2 = DAT_145ad80b8;
        DAT_145ad8158 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8158;
}
}   // namespace f4m_141082b50

// @f4 0x141082c10
namespace f4m_141082c10 {
extern uint32_t DAT_145ad8094, DAT_145ad8090;
extern const char DAT_142d5ccc0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatInventoryItemMagic; caches the registered type ID.
uint32_t FUN_141082c10() {
    if (!(DAT_145ad8094 & 1)) {
        DAT_145ad8094 |= 1;
        return DAT_145ad8090 = FUN_14108a550(DAT_142d5ccc0);
    }
    return DAT_145ad8090;
}
}   // namespace f4m_141082c10

// @f4 0x141082c50
namespace f4m_141082c50 {
extern uint32_t DAT_145ad80a4, DAT_145ad80a0;
extern const char DAT_142d5ce80[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatInventoryItemPotion; caches the registered type ID.
uint32_t FUN_141082c50() {
    if (!(DAT_145ad80a4 & 1)) {
        DAT_145ad80a4 |= 1;
        return DAT_145ad80a0 = FUN_14108a550(DAT_142d5ce80);
    }
    return DAT_145ad80a0;
}
}   // namespace f4m_141082c50

// @f4 0x141082c90
namespace f4m_141082c90 {
extern uint32_t DAT_145ad80ac, DAT_145ad80a8;
extern const char DAT_142d5cf60[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatInventoryItemScroll; caches the registered type ID.
uint32_t FUN_141082c90() {
    if (!(DAT_145ad80ac & 1)) {
        DAT_145ad80ac |= 1;
        return DAT_145ad80a8 = FUN_14108a550(DAT_142d5cf60);
    }
    return DAT_145ad80a8;
}
}   // namespace f4m_141082c90

// @f4 0x141082cd0
namespace f4m_141082cd0 {
extern uint32_t DAT_145ad809c, DAT_145ad8098;
extern const char DAT_142d5cda0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatInventoryItemStaff; caches the registered type ID.
uint32_t FUN_141082cd0() {
    if (!(DAT_145ad809c & 1)) {
        DAT_145ad809c |= 1;
        return DAT_145ad8098 = FUN_14108a550(DAT_142d5cda0);
    }
    return DAT_145ad8098;
}
}   // namespace f4m_141082cd0

// @f4 0x141082d10
namespace f4m_141082d10 {
extern uint32_t DAT_145ad810c, DAT_145ad8108;
extern const char DAT_142d5d738[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterArmor; caches the registered type ID.
uint32_t FUN_141082d10() {
    if (!(DAT_145ad810c & 1)) {
        DAT_145ad810c |= 1;
        return DAT_145ad8108 = FUN_14108a550(DAT_142d5d738);
    }
    return DAT_145ad8108;
}
}   // namespace f4m_141082d10

// @f4 0x141082d50
namespace f4m_141082d50 {
extern uint32_t DAT_145ad8104, DAT_145ad8100;
extern const char DAT_142d5d698[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterBoundItem; caches the registered type ID.
uint32_t FUN_141082d50() {
    if (!(DAT_145ad8104 & 1)) {
        DAT_145ad8104 |= 1;
        return DAT_145ad8100 = FUN_14108a550(DAT_142d5d698);
    }
    return DAT_145ad8100;
}
}   // namespace f4m_141082d50

// @f4 0x141082d90
namespace f4m_141082d90 {
extern uint32_t DAT_145ad80fc, DAT_145ad80f8;
extern const char DAT_142d5d5f8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterChameleon; caches the registered type ID.
uint32_t FUN_141082d90() {
    if (!(DAT_145ad80fc & 1)) {
        DAT_145ad80fc |= 1;
        return DAT_145ad80f8 = FUN_14108a550(DAT_142d5d5f8);
    }
    return DAT_145ad80f8;
}
}   // namespace f4m_141082d90

// @f4 0x141082dd0
namespace f4m_141082dd0 {
extern uint32_t DAT_145ad80e4, DAT_145ad80e0;
extern const char DAT_142d5d438[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterCloak; caches the registered type ID.
uint32_t FUN_141082dd0() {
    if (!(DAT_145ad80e4 & 1)) {
        DAT_145ad80e4 |= 1;
        return DAT_145ad80e0 = FUN_14108a550(DAT_142d5d438);
    }
    return DAT_145ad80e0;
}
}   // namespace f4m_141082dd0

// @f4 0x141082e10
namespace f4m_141082e10 {
extern uint32_t DAT_145ad80dc, DAT_145ad80d8;
extern const char DAT_142d5d3a8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterDisarm; caches the registered type ID.
uint32_t FUN_141082e10() {
    if (!(DAT_145ad80dc & 1)) {
        DAT_145ad80dc |= 1;
        return DAT_145ad80d8 = FUN_14108a550(DAT_142d5d3a8);
    }
    return DAT_145ad80d8;
}
}   // namespace f4m_141082e10

// @f4 0x141082e50
namespace f4m_141082e50 {
extern uint32_t DAT_145ad80f4, DAT_145ad80f0;
extern const char DAT_142d5d558[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterInvisibility; caches the registered type ID.
uint32_t FUN_141082e50() {
    if (!(DAT_145ad80f4 & 1)) {
        DAT_145ad80f4 |= 1;
        return DAT_145ad80f0 = FUN_14108a550(DAT_142d5d558);
    }
    return DAT_145ad80f0;
}
}   // namespace f4m_141082e50

// @f4 0x141082e90
namespace f4m_141082e90 {
extern uint32_t DAT_145ad80ec, DAT_145ad80e8;
extern const char DAT_142d5d4c8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterLight; caches the registered type ID.
uint32_t FUN_141082e90() {
    if (!(DAT_145ad80ec & 1)) {
        DAT_145ad80ec |= 1;
        return DAT_145ad80e8 = FUN_14108a550(DAT_142d5d4c8);
    }
    return DAT_145ad80e8;
}
}   // namespace f4m_141082e90

// @f4 0x141082ed0
namespace f4m_141082ed0 {
extern uint32_t DAT_145ad80b4, DAT_145ad80b0;
extern const char DAT_142d5d0a8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterOffensive; caches the registered type ID.
uint32_t FUN_141082ed0() {
    if (!(DAT_145ad80b4 & 1)) {
        DAT_145ad80b4 |= 1;
        return DAT_145ad80b0 = FUN_14108a550(DAT_142d5d0a8);
    }
    return DAT_145ad80b0;
}
}   // namespace f4m_141082ed0

// @f4 0x141082f10
namespace f4m_141082f10 {
extern uint32_t DAT_145ad8124, DAT_145ad8120;
extern const char DAT_142d5d908[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterParalyze; caches the registered type ID.
uint32_t FUN_141082f10() {
    if (!(DAT_145ad8124 & 1)) {
        DAT_145ad8124 |= 1;
        return DAT_145ad8120 = FUN_14108a550(DAT_142d5d908);
    }
    return DAT_145ad8120;
}
}   // namespace f4m_141082f10

// @f4 0x141082f50
namespace f4m_141082f50 {
extern uint32_t DAT_145ad811c, DAT_145ad8118;
extern const char DAT_142d5d868[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterReanimate; caches the registered type ID.
uint32_t FUN_141082f50() {
    if (!(DAT_145ad811c & 1)) {
        DAT_145ad811c |= 1;
        return DAT_145ad8118 = FUN_14108a550(DAT_142d5d868);
    }
    return DAT_145ad8118;
}
}   // namespace f4m_141082f50

// @f4 0x141082f90
namespace f4m_141082f90 {
extern uint32_t DAT_145ad80c4, DAT_145ad80c0;
extern const char DAT_142d5d1d8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterRestore; caches the registered type ID.
uint32_t FUN_141082f90() {
    if (!(DAT_145ad80c4 & 1)) {
        DAT_145ad80c4 |= 1;
        return DAT_145ad80c0 = FUN_14108a550(DAT_142d5d1d8);
    }
    return DAT_145ad80c0;
}
}   // namespace f4m_141082f90

// @f4 0x141082fd0
namespace f4m_141082fd0 {
extern uint32_t DAT_145ad812c, DAT_145ad8128;
extern const char DAT_142d5d9a8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterScript; caches the registered type ID.
uint32_t FUN_141082fd0() {
    if (!(DAT_145ad812c & 1)) {
        DAT_145ad812c |= 1;
        return DAT_145ad8128 = FUN_14108a550(DAT_142d5d9a8);
    }
    return DAT_145ad8128;
}
}   // namespace f4m_141082fd0
