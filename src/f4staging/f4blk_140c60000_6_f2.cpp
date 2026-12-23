// src/f4staging/f4blk_140c60000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140c662d0
namespace f4m_140c662d0 {
// The cost of the caster's current item: the stored cost, or, while that still holds 1.0 and an item is set, the
// item's cost calculated for what the caster's slot 13 returns.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; field names are our own words.
class MagicItem;   // src: RTTI (the callee calls its slot 0x80, CommonLibF4 MagicItem GetData)

extern float DAT_142c48d60;   // 1.0, the cost before it is calculated

// src: RTTI (MagicCaster; ActorMagicCaster's slot 1 in its MagicCaster vtable calls this, shared symbol map)
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void* unknown068();

    float FUN_140c662d0();

    uint8_t unknown008[0x20];
    MagicItem* item;            // 28
    uint8_t unknown030[0x8];
    float cost;                 // 38
};

// The item's cost for the object the caster's slot 13 returns.
float FUN_140078da0(MagicItem* item, void* caster);

float MagicCaster::FUN_140c662d0()
{
    if (cost == DAT_142c48d60) {
        MagicItem* current = item;
        if (current) {
            return FUN_140078da0(current, unknown068());
        }
    }
    return cost;
}
}   // namespace f4m_140c662d0
