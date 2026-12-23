// src/f4staging/f4blk_140df0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140dfe680
namespace f4m_140dfe680 {
extern const float DAT_142c4b1f4;

struct CachedValue {
    float FUN_140f5df50();
    float GetValue() const { return *reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(this) + 0x20); }
};

struct ValueSource;

struct Actor {
    float FUN_140dc5c10();
    CachedValue* FUN_140daa2e0(ValueSource* source);
    float FUN_140dfe6f0(ValueSource* source);
    float FUN_140dfe680(ValueSource* source);
};

// Returns the actor's value for the source: the cached value when set, otherwise it is computed.
float Actor::FUN_140dfe680(ValueSource* source)
{
    float value;
    if (source) {
        CachedValue* cached = FUN_140daa2e0(source);
        if (cached) {
            value = cached->GetValue();
            if (value == DAT_142c4b1f4) {
                value = cached->FUN_140f5df50();
            }
        } else {
            value = FUN_140dfe6f0(source);
        }
    } else {
        value = FUN_140dc5c10();
    }
    return value;
}
}   // namespace f4m_140dfe680

// @f4 0x140dfea20
namespace f4m_140dfea20 {
struct Item_140dfea20
{
    char pad00[0x20];
    float value;                // 0x20
};

struct Source_140dfea20
{
    char pad00[0xd8];
    uint64_t handle;            // 0xd8
};

class Curve_140dfea20
{
public:
    virtual void Slot0();
    virtual float Evaluate(uint64_t handle);
};

class Owner_140dfea20
{
public:
    float FUN_140dfea20(void* key);

    Item_140dfea20* FUN_140daa2e0(void* key);
    float FUN_140dfe6f0(void* key);
    float FUN_140dc5c10();

    char pad00[0x58];
    Curve_140dfea20 curve;      // 0x58
};

extern float DAT_142c4b1f4;
Source_140dfea20* FUN_14006b1f0();
float FUN_140f5df50(Item_140dfea20* item);

float Owner_140dfea20::FUN_140dfea20(void* key)
{
    float base;
    if (key)
    {
        Item_140dfea20* item = FUN_140daa2e0(key);
        if (item)
        {
            base = item->value;
            if (base == DAT_142c4b1f4)
                base = FUN_140f5df50(item);
        }
        else
        {
            base = FUN_140dfe6f0(key);
        }
    }
    else
    {
        base = FUN_140dc5c10();
    }
    Source_140dfea20* src = FUN_14006b1f0();
    return curve.Evaluate(src->handle) * base;
}
}   // namespace f4m_140dfea20
