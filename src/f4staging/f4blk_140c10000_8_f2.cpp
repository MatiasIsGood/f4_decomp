// src/f4staging/f4blk_140c10000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c18b50
namespace f4m_140c18b50 {
class ScaledObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void OnChanged();

    ScaledObject* FUN_140c18b50(float value);

    uint64_t unk08;
    uint64_t unk10;
    float value;
};

// Stores value and notifies when it changes.
ScaledObject* ScaledObject::FUN_140c18b50(float newValue) {
    if (newValue != value) {
        value = newValue;
        OnChanged();
    }
    return this;
}
}   // namespace f4m_140c18b50
