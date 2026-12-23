// src/f4staging/f4blk_1400b0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1400b8810
namespace f4m_1400b8810 {
struct ExtraCmp8810
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
    uint8_t unk13;
    uint32_t unk14;
    float unk18;
};

bool FUN_1400b8810(const ExtraCmp8810* a, const ExtraCmp8810* b)
{
    return b->unk18 != a->unk18;
}
}   // namespace f4m_1400b8810

// @f4 0x1400b8860
namespace f4m_1400b8860 {
struct FloatCmp {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
    uint8_t pad13[5];
    float value18;

    bool compare(const FloatCmp* other) const {
        return other->value18 != value18;
    }
};

bool FUN_1400b8860(FloatCmp* self, FloatCmp* other) {
    return self->compare(other);
}
}   // namespace f4m_1400b8860

// @f4 0x1400b88b0
namespace f4m_1400b88b0 {
struct FloatCmp {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
    uint8_t pad13[5];
    float value18;

    bool compare(const FloatCmp* other) const {
        return other->value18 != value18;
    }
};

bool FUN_1400b88b0(FloatCmp* self, FloatCmp* other) {
    return self->compare(other);
}
}   // namespace f4m_1400b88b0

// @f4 0x1400b8920
namespace f4m_1400b8920 {
struct FloatCmp {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
    uint8_t pad13[5];
    float value18;

    bool compare(const FloatCmp* other) const {
        return other->value18 != value18;
    }
};

bool FUN_1400b8920(FloatCmp* self, FloatCmp* other) {
    return self->compare(other);
}
}   // namespace f4m_1400b8920
