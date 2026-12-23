// src/f4staging/f4blk_1418d0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1418d12f0
namespace f4m_1418d12f0 {
extern const float DAT_142c48d60;   // 1.0f
extern const float DAT_142c4b1b0;   // 3.0f
extern const float DAT_142c49180;   // 2.0f
struct hkbBlenderGeneratorChild {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    float m_weight;   // 40
};
template <class T> struct hkArrayBase { T* m_data; int m_size; int m_capacityAndFlags; const T& operator[](int i) const { return m_data[i]; } };
class hkbBlenderGenerator {
public:
    enum { FLAG_SMOOTH_GENERATOR_WEIGHTS = 4, FLAG_PARAMETRIC_BLEND = 16 };
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint16_t unk98;
    uint16_t m_flags;                                   // 9a
    uint32_t unk9c;
    hkArrayBase<hkbBlenderGeneratorChild*> m_children;   // a0
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    float m_endIntervalWeight;                          // d0
    int m_numActiveChildren;
    int16_t m_beginIntervalIndex;                       // d8
    int16_t m_endIntervalIndex;                         // da
};
class hkbBlenderGeneratorUtils {
public:
    static float getGeneratorWeight(const hkbBlenderGenerator& gen, int generatorIndex);
};

// src: PC_PDB_2019 0x1418d12f0
float hkbBlenderGeneratorUtils::getGeneratorWeight(const hkbBlenderGenerator& gen, int generatorIndex) {
    if (gen.m_flags & hkbBlenderGenerator::FLAG_PARAMETRIC_BLEND) {
        if (generatorIndex == gen.m_endIntervalIndex)
            return gen.m_endIntervalWeight;
        else if (generatorIndex == gen.m_beginIntervalIndex)
            return DAT_142c48d60 - gen.m_endIntervalWeight;
        else
            return 0.0f;
    }
    float w = gen.m_children[generatorIndex]->m_weight;
    if (w < 0.0f)
        w = 0.0f;
    else if (w > DAT_142c48d60)
        w = DAT_142c48d60;
    if (gen.m_flags & hkbBlenderGenerator::FLAG_SMOOTH_GENERATOR_WEIGHTS)
        return (w * w) * (DAT_142c4b1b0 - (w + w));
    return w;
}
}   // namespace f4m_1418d12f0
