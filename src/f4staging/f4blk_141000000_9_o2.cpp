// src/f4staging/f4blk_141000000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141009090
namespace f4m_141009090 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// Array built from its two out-of-line base constructors.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    PointerArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

// Object with three cleared pointers, an array at +0x58 and a cleared pointer after it.
struct ArrayHolder {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    PointerArray unk58;  // +0x58
    void* unk70;         // +0x70

    ArrayHolder();
};

ArrayHolder::ArrayHolder() : unk00(0), unk08(0), unk10(0), unk70(0) {
}
}   // namespace f4m_141009090

// @f4 0x141009ac0
namespace f4m_141009ac0 {
extern "C" uint8_t DAT_14302faf5;

struct Cls_141009ac0 {
    uint8_t unk00[0x29];
    uint8_t unk29;
    uint8_t unk2a;
    uint8_t unk2b;
    uint8_t unk2c;
    uint8_t unk2d;
    uint8_t unk2e;
    uint8_t unk2f;
};

extern "C" uint8_t FUN_141009ac0(Cls_141009ac0* self, int index)
{
    uint8_t r8b = 0xff;
    switch (index - 1) {
    case 0:
        r8b = (self->unk2f < self->unk2e) ? DAT_14302faf5 : 0xff;
        break;
    case 1:
        r8b = self->unk29;
        break;
    case 2:
        r8b = (self->unk29 >= self->unk2a) ? self->unk2a : 0xff;
        break;
    case 3:
        r8b = self->unk2a;
        break;
    case 4:
        r8b = self->unk2c;
        break;
    case 5:
        r8b = self->unk2d;
        break;
    default:
        break;
    }
    return r8b;
}
}   // namespace f4m_141009ac0

// @f4 0x141009b70
namespace f4m_141009b70 {
extern const float DAT_142c49180;   // distance scale for the near band
extern const uint8_t DAT_14302faf5; // the special level

struct Thresholds141009b70 {
    char pad00[0x18];
    float distance;     // 18
    char pad1c[0xc];
    uint8_t low;        // 28
    uint8_t mid;        // 29
    uint8_t midStart;   // 2A
    uint8_t farStart;   // 2B
    uint8_t high;       // 2C
    uint8_t top;        // 2D

    uint32_t FUN_141009b70(uint8_t level, float range) const;
};

// Classify (level, range) into bands 0-6 using the thresholds.
uint32_t Thresholds141009b70::FUN_141009b70(uint8_t level, float range) const
{
    uint32_t band = 0;
    if (range >= distance * DAT_142c49180)
    {
        if (level == DAT_14302faf5)
        {
            band = 1;
        }
        else if (level >= top)
        {
            band = 6;
        }
        else if (level >= high)
        {
            band = 5;
        }
        else if (level >= midStart && level <= mid)
        {
            band = 3;
        }
        else if (level >= midStart)
        {
            band = 4;
        }
        else if (level <= mid && level >= low)
        {
            band = 2;
        }
    }
    else if (range >= distance)
    {
        if (level >= top)
        {
            band = 6;
        }
        else if (level >= farStart)
        {
            band = 5;
        }
    }
    return band;
}
}   // namespace f4m_141009b70

// @f4 0x141009c00
namespace f4m_141009c00 {
extern uint32_t DAT_145ad7508;
extern uint32_t DAT_145ad750c;

enum ACTOR_STANCE {
    kStance_0 = 0,
    kStance_1 = 1,
    kStance_2 = 2,
    kStance_3 = 3,
    kStance_4 = 4,
    kStance_5 = 5
};

enum COVER_TYPE {
    kCover_3 = 3,
    kCover_4 = 4,
    kCover_5 = 5,
    kCover_6 = 6
};

class CombatCoverEdgeSegment {
public:
    COVER_TYPE coverType;
    uint8_t unk04;
    uint8_t height;
    uint16_t pad06;
    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};

class CombatCoverSearchData;
COVER_TYPE FUN_141009b70(const CombatCoverSearchData* self, uint8_t height, float width);

class CombatCoverSearchData {
public:
    uint32_t hActor;
    uint8_t flags[4];

    bool TestFlag(uint32_t bit) const {
        return (flags[bit >> 3] & (1u << (bit & 7))) != 0;
    }

    ACTOR_STANCE GetActorStance(const CombatCoverEdgeSegment& arCoverEdgeSegment, float afCoverOffset) const;
};

// src: PC_PDB_2019 0x141009c00
ACTOR_STANCE CombatCoverSearchData::GetActorStance(const CombatCoverEdgeSegment& arCoverEdgeSegment, float afCoverOffset) const {
    ACTOR_STANCE result = kStance_1;
    COVER_TYPE coverType = arCoverEdgeSegment.coverType;
    if (coverType == kCover_5) {
        if (FUN_141009b70(this, arCoverEdgeSegment.height, arCoverEdgeSegment.fOffsetArray[1] - arCoverEdgeSegment.fOffsetArray[0]) == kCover_4) {
            float offsetCopy = afCoverOffset;
            if ((DAT_145ad750c & 1) == 0) {
                DAT_145ad750c |= 1;
                DAT_145ad7508 = 0;
            }
            if ((reinterpret_cast<const uint8_t*>(&offsetCopy)[DAT_145ad7508] & 2) == 0) {
                coverType = kCover_4;
            }
        }
    }

    switch (coverType) {
        case kCover_3:
            result = TestFlag(16) ? kStance_2 : kStance_1;
            break;
        case kCover_4:
            result = TestFlag(16) ? kStance_3 : kStance_1;
            break;
        case kCover_5:
            result = TestFlag(16) ? kStance_4 : kStance_1;
            break;
        case kCover_6:
            result = TestFlag(16) ? kStance_5 : kStance_0;
            break;
        default:
            break;
    }

    return result;
}
}   // namespace f4m_141009c00

// @f4 0x141009f40
namespace f4m_141009f40 {
// Reasoned: whether flags 1 or 4 (at 0x04) are set and the level is at least 5.
struct FUN_141009f40_Object
{
    bool FUN_141009f40(const int32_t* level) const;

    uint32_t unk00;
    uint8_t  flags; // 0x04
};

bool FUN_141009f40_Object::FUN_141009f40(const int32_t* level) const
{
    if ((flags & 5) && *level >= 5)
        return true;
    return false;
}
}   // namespace f4m_141009f40

// @f4 0x141009f60
namespace f4m_141009f60 {
struct FUN_141009f60_Item
{
    bool IsB() const { return ((uint32_t)(int32_t)flags6 >> 2) & 1; }
    int32_t level;  // 0x00
    uint16_t unk04;
    int16_t flags6; // 0x06
};

// Reasoned: whether the item is allowed: not flagged (bit 2 at 0x06), and below level 5 unless the option (bit 1 at 0x04) is set.
struct FUN_141009f60_Object
{
    bool FUN_141009f60(const FUN_141009f60_Item* item) const;
    bool IsA() const { return a ? true : false; }

    uint32_t unk00;
    uint32_t unkLow : 1;
    uint32_t a      : 1;
    uint32_t unkHigh : 30;
};

bool FUN_141009f60_Object::FUN_141009f60(const FUN_141009f60_Item* item) const
{
    return (IsA() || item->level < 5) && !item->IsB();
}
}   // namespace f4m_141009f60

// @f4 0x141009f90
namespace f4m_141009f90 {
class Obj_141009f90
{
public:
    uint8_t FUN_141009ac0();
    bool FUN_141009f90(int level);
    bool IsHigh() const { return (flags >> 11) & 1; }
    int Ge(int level, int n) const { return level >= n; }
    uint32_t pad;
    uint32_t flags;
};
bool Obj_141009f90::FUN_141009f90(int level)
{
    if (FUN_141009ac0() < 0xff)
    {
        if (IsHigh() ? level >= 6 : ((flags & 5) || level >= 3))
            return true;
    }
    return false;
}
}   // namespace f4m_141009f90
