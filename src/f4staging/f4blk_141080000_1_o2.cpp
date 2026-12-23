// src/f4staging/f4blk_141080000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141081050
namespace f4m_141081050 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad8128;
extern uint32_t DAT_145ad812c;
extern uint32_t DAT_145ad8320;
extern uint32_t DAT_145ad8324;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141081050()
{
    if ((DAT_145ad8324 & 1) == 0) {
        DAT_145ad8324 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = FUN_14108a550("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad812c & 1) == 0) {
            DAT_145ad812c |= 1;
            DAT_145ad8128 = FUN_14108a550("CombatMagicCasterScript");
        }
        uint32_t value2 = DAT_145ad8128;
        DAT_145ad8320 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8320;
}
}   // namespace f4m_141081050

// @f4 0x141081110
namespace f4m_141081110 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad80d0;
extern uint32_t DAT_145ad80d4;
extern uint32_t DAT_145ad81c0;
extern uint32_t DAT_145ad81c4;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141081110()
{
    if ((DAT_145ad81c4 & 1) == 0) {
        DAT_145ad81c4 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = FUN_14108a550("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad80d4 & 1) == 0) {
            DAT_145ad80d4 |= 1;
            DAT_145ad80d0 = FUN_14108a550("CombatMagicCasterStagger");
        }
        uint32_t value2 = DAT_145ad80d0;
        DAT_145ad81c0 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad81c0;
}
}   // namespace f4m_141081110

// @f4 0x1410811d0
namespace f4m_1410811d0 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad80c8;
extern uint32_t DAT_145ad80cc;
extern uint32_t DAT_145ad81a0;
extern uint32_t DAT_145ad81a4;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_1410811d0()
{
    if ((DAT_145ad81a4 & 1) == 0) {
        DAT_145ad81a4 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = FUN_14108a550("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad80cc & 1) == 0) {
            DAT_145ad80cc |= 1;
            DAT_145ad80c8 = FUN_14108a550("CombatMagicCasterSummon");
        }
        uint32_t value2 = DAT_145ad80c8;
        DAT_145ad81a0 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad81a0;
}
}   // namespace f4m_1410811d0

// @f4 0x141081290
namespace f4m_141081290 {
extern uint32_t DAT_145ad82c4;
extern uint32_t DAT_145ad82c0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad8114;
extern uint32_t DAT_145ad8110;

extern uint32_t FUN_14108a550(const char*);

uint32_t FUN_141081290()
{
    uint32_t fl = DAT_145ad82c4;
    if ((fl & 1) == 0) {
        fl |= 1;
        DAT_145ad82c4 = fl;
        uint32_t h2;
        uint32_t f2 = DAT_145ad80a4;
        if ((f2 & 1) == 0) {
            f2 |= 1;
            DAT_145ad80a4 = f2;
            h2 = FUN_14108a550("CombatInventoryItemPotion");
            DAT_145ad80a0 = h2;
        } else {
            h2 = DAT_145ad80a0;
        }
        uint32_t h3;
        uint32_t f3 = DAT_145ad8114;
        if ((f3 & 1) == 0) {
            f3 |= 1;
            DAT_145ad8114 = f3;
            h3 = FUN_14108a550("CombatMagicCasterTargetEffect");
            DAT_145ad8110 = h3;
        } else {
            h3 = DAT_145ad8110;
        }
        uint32_t r = FUN_14108a550("CombatInventoryItemMagicT");
        r ^= h3;
        r ^= h2;
        DAT_145ad82c0 = r;
        return r;
    }
    return DAT_145ad82c0;
}
}   // namespace f4m_141081290

// @f4 0x141081350
namespace f4m_141081350 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad80b8;
extern uint32_t DAT_145ad80bc;
extern uint32_t DAT_145ad8160;
extern uint32_t DAT_145ad8164;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141081350()
{
    if ((DAT_145ad8164 & 1) == 0) {
        DAT_145ad8164 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = FUN_14108a550("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad80bc & 1) == 0) {
            DAT_145ad80bc |= 1;
            DAT_145ad80b8 = FUN_14108a550("CombatMagicCasterWard");
        }
        uint32_t value2 = DAT_145ad80b8;
        DAT_145ad8160 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8160;
}
}   // namespace f4m_141081350

// @f4 0x141081410
namespace f4m_141081410 {
extern uint32_t DAT_145ad82ac, DAT_145ad82a8;
extern uint32_t DAT_145ad80ac, DAT_145ad80a8;
extern uint32_t DAT_145ad810c, DAT_145ad8108;

uint32_t FUN_14108a550(const char* typeName);

inline uint32_t TypeId(const char* name, uint32_t& guard, uint32_t& cachedId)
{
    if (!(guard & 1))
    {
        guard |= 1;
        const uint32_t id = FUN_14108a550(name);
        cachedId = id;
        return id;
    }
    return cachedId;
}

uint32_t FUN_141081410()
{
    if (!(DAT_145ad82ac & 1))
    {
        DAT_145ad82ac |= 1;
        const uint32_t scroll = TypeId("CombatInventoryItemScroll", DAT_145ad80ac, DAT_145ad80a8);
        const uint32_t armor = TypeId("CombatMagicCasterArmor", DAT_145ad810c, DAT_145ad8108);
        const uint32_t magic = FUN_14108a550("CombatInventoryItemMagicT");
        const uint32_t id = (magic ^ armor) ^ scroll;
        DAT_145ad82a8 = id;
        return id;
    }
    return DAT_145ad82a8;
}
}   // namespace f4m_141081410

// @f4 0x1410814d0
namespace f4m_1410814d0 {
extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad8100;
extern uint32_t DAT_145ad8104;
extern uint32_t DAT_145ad8288;
extern uint32_t DAT_145ad828c;

uint32_t FUN_14108a550(const char* className);

inline uint32_t ScrollClassID()
{
    if (!(DAT_145ad80ac & 1))
    {
        DAT_145ad80ac |= 1;
        return DAT_145ad80a8 = FUN_14108a550("CombatInventoryItemScroll");
    }
    return DAT_145ad80a8;
}

inline uint32_t BoundItemClassID()
{
    if (!(DAT_145ad8104 & 1))
    {
        DAT_145ad8104 |= 1;
        return DAT_145ad8100 = FUN_14108a550("CombatMagicCasterBoundItem");
    }
    return DAT_145ad8100;
}

uint32_t FUN_1410814d0()
{
    if (!(DAT_145ad828c & 1))
    {
        DAT_145ad828c |= 1;
        const uint32_t scroll = ScrollClassID();
        const uint32_t boundItem = BoundItemClassID();
        const uint32_t magicItem = FUN_14108a550("CombatInventoryItemMagicT");
        return DAT_145ad8288 = (magicItem ^ boundItem) ^ scroll;
    }
    return DAT_145ad8288;
}
}   // namespace f4m_1410814d0

// @f4 0x141081590
namespace f4m_141081590 {

extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad80f8;
extern uint32_t DAT_145ad80fc;
extern uint32_t DAT_145ad8268;
extern uint32_t DAT_145ad826c;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141081590()
{
    if ((DAT_145ad826c & 1) == 0) {
        DAT_145ad826c |= 1;
        if ((DAT_145ad80ac & 1) == 0) {
            DAT_145ad80ac |= 1;
            DAT_145ad80a8 = FUN_14108a550("CombatInventoryItemScroll");
        }
        uint32_t value = DAT_145ad80a8;
        if ((DAT_145ad80fc & 1) == 0) {
            DAT_145ad80fc |= 1;
            DAT_145ad80f8 = FUN_14108a550("CombatMagicCasterChameleon");
        }
        uint32_t value2 = DAT_145ad80f8;
        DAT_145ad8268 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8268;
}
}   // namespace f4m_141081590

// @f4 0x141081650
namespace f4m_141081650 {

extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad80e0;
extern uint32_t DAT_145ad80e4;
extern uint32_t DAT_145ad8208;
extern uint32_t DAT_145ad820c;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141081650()
{
    if ((DAT_145ad820c & 1) == 0) {
        DAT_145ad820c |= 1;
        if ((DAT_145ad80ac & 1) == 0) {
            DAT_145ad80ac |= 1;
            DAT_145ad80a8 = FUN_14108a550("CombatInventoryItemScroll");
        }
        uint32_t value = DAT_145ad80a8;
        if ((DAT_145ad80e4 & 1) == 0) {
            DAT_145ad80e4 |= 1;
            DAT_145ad80e0 = FUN_14108a550("CombatMagicCasterCloak");
        }
        uint32_t value2 = DAT_145ad80e0;
        DAT_145ad8208 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8208;
}
}   // namespace f4m_141081650

// @f4 0x141081710
namespace f4m_141081710 {

extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad80d8;
extern uint32_t DAT_145ad80dc;
extern uint32_t DAT_145ad81e8;
extern uint32_t DAT_145ad81ec;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141081710()
{
    if ((DAT_145ad81ec & 1) == 0) {
        DAT_145ad81ec |= 1;
        if ((DAT_145ad80ac & 1) == 0) {
            DAT_145ad80ac |= 1;
            DAT_145ad80a8 = FUN_14108a550("CombatInventoryItemScroll");
        }
        uint32_t value = DAT_145ad80a8;
        if ((DAT_145ad80dc & 1) == 0) {
            DAT_145ad80dc |= 1;
            DAT_145ad80d8 = FUN_14108a550("CombatMagicCasterDisarm");
        }
        uint32_t value2 = DAT_145ad80d8;
        DAT_145ad81e8 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad81e8;
}
}   // namespace f4m_141081710

// @f4 0x1410817d0
namespace f4m_1410817d0 {
uint32_t FUN_14108a550(const char* typeName);

extern uint32_t DAT_145ad80ac;  // guard bit of the scroll type id
extern uint32_t DAT_145ad80a8;  // scroll type id
extern uint32_t DAT_145ad80f4;  // guard bit of the invisibility type id
extern uint32_t DAT_145ad80f0;  // invisibility type id
extern uint32_t DAT_145ad824c;  // guard bit of the combined type id
extern uint32_t DAT_145ad8248;  // combined type id

// Type id of CombatInventoryItemScroll, computed on first use.
inline uint32_t ScrollTypeID()
{
    if (!(DAT_145ad80ac & 1)) {
        DAT_145ad80ac |= 1;
        DAT_145ad80a8 = FUN_14108a550("CombatInventoryItemScroll");
    }
    return DAT_145ad80a8;
}

// Type id of CombatMagicCasterInvisibility, computed on first use.
inline uint32_t InvisibilityTypeID()
{
    if (!(DAT_145ad80f4 & 1)) {
        DAT_145ad80f4 |= 1;
        DAT_145ad80f0 = FUN_14108a550("CombatMagicCasterInvisibility");
    }
    return DAT_145ad80f0;
}

// Type id of CombatInventoryItemMagicT<Scroll, Invisibility>: its own name's id combined with both parameters' ids.
uint32_t FUN_1410817d0()
{
    if (!(DAT_145ad824c & 1)) {
        DAT_145ad824c |= 1;
        uint32_t scroll = ScrollTypeID();
        uint32_t invisibility = InvisibilityTypeID();
        DAT_145ad8248 = FUN_14108a550("CombatInventoryItemMagicT") ^ invisibility ^ scroll;
    }
    return DAT_145ad8248;
}
}   // namespace f4m_1410817d0

// @f4 0x141081890
namespace f4m_141081890 {

extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad80e8;
extern uint32_t DAT_145ad80ec;
extern uint32_t DAT_145ad8228;
extern uint32_t DAT_145ad822c;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141081890()
{
    if ((DAT_145ad822c & 1) == 0) {
        DAT_145ad822c |= 1;
        if ((DAT_145ad80ac & 1) == 0) {
            DAT_145ad80ac |= 1;
            DAT_145ad80a8 = FUN_14108a550("CombatInventoryItemScroll");
        }
        uint32_t value = DAT_145ad80a8;
        if ((DAT_145ad80ec & 1) == 0) {
            DAT_145ad80ec |= 1;
            DAT_145ad80e8 = FUN_14108a550("CombatMagicCasterLight");
        }
        uint32_t value2 = DAT_145ad80e8;
        DAT_145ad8228 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8228;
}
}   // namespace f4m_141081890

// @f4 0x141081950
namespace f4m_141081950 {

extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad80b0;
extern uint32_t DAT_145ad80b4;
extern uint32_t DAT_145ad8148;
extern uint32_t DAT_145ad814c;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141081950()
{
    if ((DAT_145ad814c & 1) == 0) {
        DAT_145ad814c |= 1;
        if ((DAT_145ad80ac & 1) == 0) {
            DAT_145ad80ac |= 1;
            DAT_145ad80a8 = FUN_14108a550("CombatInventoryItemScroll");
        }
        uint32_t value = DAT_145ad80a8;
        if ((DAT_145ad80b4 & 1) == 0) {
            DAT_145ad80b4 |= 1;
            DAT_145ad80b0 = FUN_14108a550("CombatMagicCasterOffensive");
        }
        uint32_t value2 = DAT_145ad80b0;
        DAT_145ad8148 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8148;
}
}   // namespace f4m_141081950

// @f4 0x141081a10
namespace f4m_141081a10 {

extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad8120;
extern uint32_t DAT_145ad8124;
extern uint32_t DAT_145ad8308;
extern uint32_t DAT_145ad830c;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141081a10()
{
    if ((DAT_145ad830c & 1) == 0) {
        DAT_145ad830c |= 1;
        if ((DAT_145ad80ac & 1) == 0) {
            DAT_145ad80ac |= 1;
            DAT_145ad80a8 = FUN_14108a550("CombatInventoryItemScroll");
        }
        uint32_t value = DAT_145ad80a8;
        if ((DAT_145ad8124 & 1) == 0) {
            DAT_145ad8124 |= 1;
            DAT_145ad8120 = FUN_14108a550("CombatMagicCasterParalyze");
        }
        uint32_t value2 = DAT_145ad8120;
        DAT_145ad8308 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8308;
}
}   // namespace f4m_141081a10

// @f4 0x141081ad0
namespace f4m_141081ad0 {

extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad8118;
extern uint32_t DAT_145ad811c;
extern uint32_t DAT_145ad82e8;
extern uint32_t DAT_145ad82ec;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141081ad0()
{
    if ((DAT_145ad82ec & 1) == 0) {
        DAT_145ad82ec |= 1;
        if ((DAT_145ad80ac & 1) == 0) {
            DAT_145ad80ac |= 1;
            DAT_145ad80a8 = FUN_14108a550("CombatInventoryItemScroll");
        }
        uint32_t value = DAT_145ad80a8;
        if ((DAT_145ad811c & 1) == 0) {
            DAT_145ad811c |= 1;
            DAT_145ad8118 = FUN_14108a550("CombatMagicCasterReanimate");
        }
        uint32_t value2 = DAT_145ad8118;
        DAT_145ad82e8 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad82e8;
}
}   // namespace f4m_141081ad0

// @f4 0x141081b90
namespace f4m_141081b90 {
uint32_t FUN_14108a550(const char* name);

extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80c4;
extern uint32_t DAT_145ad80c0;
extern uint32_t DAT_145ad818c;
extern uint32_t DAT_145ad8188;

// Type ID of CombatInventoryItemScroll, computed on first use.
inline uint32_t ScrollTypeID()
{
    if (!(DAT_145ad80ac & 1))
    {
        DAT_145ad80ac |= 1;
        DAT_145ad80a8 = FUN_14108a550("CombatInventoryItemScroll");
    }
    return DAT_145ad80a8;
}

// Type ID of CombatMagicCasterRestore, computed on first use.
inline uint32_t RestoreTypeID()
{
    if (!(DAT_145ad80c4 & 1))
    {
        DAT_145ad80c4 |= 1;
        DAT_145ad80c0 = FUN_14108a550("CombatMagicCasterRestore");
    }
    return DAT_145ad80c0;
}

// Type ID of the scroll's magic item type: its own name hash combined with its two component types.
uint32_t FUN_141081b90()
{
    if (!(DAT_145ad818c & 1))
    {
        DAT_145ad818c |= 1;
        uint32_t scroll = ScrollTypeID();
        uint32_t restore = RestoreTypeID();
        DAT_145ad8188 = FUN_14108a550("CombatInventoryItemMagicT") ^ restore ^ scroll;
    }
    return DAT_145ad8188;
}
}   // namespace f4m_141081b90

// @f4 0x141081c50
namespace f4m_141081c50 {

extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad8128;
extern uint32_t DAT_145ad812c;
extern uint32_t DAT_145ad8328;
extern uint32_t DAT_145ad832c;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141081c50()
{
    if ((DAT_145ad832c & 1) == 0) {
        DAT_145ad832c |= 1;
        if ((DAT_145ad80ac & 1) == 0) {
            DAT_145ad80ac |= 1;
            DAT_145ad80a8 = FUN_14108a550("CombatInventoryItemScroll");
        }
        uint32_t value = DAT_145ad80a8;
        if ((DAT_145ad812c & 1) == 0) {
            DAT_145ad812c |= 1;
            DAT_145ad8128 = FUN_14108a550("CombatMagicCasterScript");
        }
        uint32_t value2 = DAT_145ad8128;
        DAT_145ad8328 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8328;
}
}   // namespace f4m_141081c50

// @f4 0x141081d10
namespace f4m_141081d10 {
uint32_t FUN_14108a550(const char* name);

extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80d4;
extern uint32_t DAT_145ad80d0;
extern uint32_t DAT_145ad81cc;
extern uint32_t DAT_145ad81c8;

// Type ID of CombatInventoryItemScroll, computed on first use.
inline uint32_t ScrollTypeID()
{
    if (!(DAT_145ad80ac & 1))
    {
        DAT_145ad80ac |= 1;
        DAT_145ad80a8 = FUN_14108a550("CombatInventoryItemScroll");
    }
    return DAT_145ad80a8;
}

// Type ID of CombatMagicCasterStagger, computed on first use.
inline uint32_t StaggerTypeID()
{
    if (!(DAT_145ad80d4 & 1))
    {
        DAT_145ad80d4 |= 1;
        DAT_145ad80d0 = FUN_14108a550("CombatMagicCasterStagger");
    }
    return DAT_145ad80d0;
}

// Type ID of the scroll's magic item type: its own name hash combined with its two component types.
uint32_t FUN_141081d10()
{
    if (!(DAT_145ad81cc & 1))
    {
        DAT_145ad81cc |= 1;
        uint32_t scroll = ScrollTypeID();
        uint32_t stagger = StaggerTypeID();
        DAT_145ad81c8 = FUN_14108a550("CombatInventoryItemMagicT") ^ stagger ^ scroll;
    }
    return DAT_145ad81c8;
}
}   // namespace f4m_141081d10

// @f4 0x141081dd0
namespace f4m_141081dd0 {

extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad80c8;
extern uint32_t DAT_145ad80cc;
extern uint32_t DAT_145ad81a8;
extern uint32_t DAT_145ad81ac;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_141081dd0()
{
    if ((DAT_145ad81ac & 1) == 0) {
        DAT_145ad81ac |= 1;
        if ((DAT_145ad80ac & 1) == 0) {
            DAT_145ad80ac |= 1;
            DAT_145ad80a8 = FUN_14108a550("CombatInventoryItemScroll");
        }
        uint32_t value = DAT_145ad80a8;
        if ((DAT_145ad80cc & 1) == 0) {
            DAT_145ad80cc |= 1;
            DAT_145ad80c8 = FUN_14108a550("CombatMagicCasterSummon");
        }
        uint32_t value2 = DAT_145ad80c8;
        DAT_145ad81a8 = FUN_14108a550("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad81a8;
}
}   // namespace f4m_141081dd0

// @f4 0x141081e90
namespace f4m_141081e90 {
extern uint32_t DAT_145ad82c8;
extern uint32_t DAT_145ad82cc;
extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad8110;
extern uint32_t DAT_145ad8114;

uint32_t FUN_14108a550(const char* typeName);

inline uint32_t GetScrollType()
{
    if (!(DAT_145ad80ac & 1))
    {
        DAT_145ad80ac |= 1;
        return DAT_145ad80a8 = FUN_14108a550("CombatInventoryItemScroll");
    }
    return DAT_145ad80a8;
}

inline uint32_t GetTargetEffectType()
{
    if (!(DAT_145ad8114 & 1))
    {
        DAT_145ad8114 |= 1;
        return DAT_145ad8110 = FUN_14108a550("CombatMagicCasterTargetEffect");
    }
    return DAT_145ad8110;
}

uint32_t FUN_141081e90()
{
    if (!(DAT_145ad82cc & 1))
    {
        DAT_145ad82cc |= 1;
        const uint32_t scrollType = GetScrollType();
        const uint32_t targetEffectType = GetTargetEffectType();
        const uint32_t magicItemType = FUN_14108a550("CombatInventoryItemMagicT");
        return DAT_145ad82c8 = magicItemType ^ targetEffectType ^ scrollType;
    }
    return DAT_145ad82c8;
}
}   // namespace f4m_141081e90

// @f4 0x141081f50
namespace f4m_141081f50 {
extern unsigned int FUN_14108a550(const char* aClassName);  // CombatObjectBase::GenerateClassType  // src: PDB 1.10.155

extern const char DAT_142d5cf60[];  // "CombatInventoryItemScroll"
extern const char DAT_142d5d148[];  // "CombatMagicCasterWard"
extern const char DAT_142d63ca0[];  // "CombatInventoryItemMagicT"
extern unsigned DAT_145ad80a8;
extern unsigned DAT_145ad80ac;
extern unsigned DAT_145ad80b8;
extern unsigned DAT_145ad80bc;
extern unsigned DAT_145ad8168;
extern unsigned DAT_145ad816c;

// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterWard>::GetClassType  // src: PDB 1.10.155
unsigned int FUN_141081f50()
{
    if ((DAT_145ad816c & 1u) == 0)
    {
        DAT_145ad816c |= 1u;

        unsigned int itemType;
        if ((DAT_145ad80ac & 1u) == 0)
        {
            DAT_145ad80ac |= 1u;
            itemType = FUN_14108a550(DAT_142d5cf60);
            DAT_145ad80a8 = itemType;
        }
        else
        {
            itemType = DAT_145ad80a8;
        }

        unsigned int casterType;
        if ((DAT_145ad80bc & 1u) == 0)
        {
            DAT_145ad80bc |= 1u;
            casterType = FUN_14108a550(DAT_142d5d148);
            DAT_145ad80b8 = casterType;
        }
        else
        {
            casterType = DAT_145ad80b8;
        }

        unsigned int result = FUN_14108a550(DAT_142d63ca0) ^ casterType ^ itemType;
        DAT_145ad8168 = result;
        return result;
    }
    return DAT_145ad8168;
}
}   // namespace f4m_141081f50
