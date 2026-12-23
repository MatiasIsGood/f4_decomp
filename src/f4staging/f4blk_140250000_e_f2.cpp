// src/f4staging/f4blk_140250000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14025ea30
namespace f4m_14025ea30 {
struct BSFixedString {};

namespace NVFlex
{

struct DebrisTemplate
{
    uint8_t pad0[0x14];
    float mWeight;
};

struct DebrisList
{
    DebrisTemplate** mData;
    uint64_t mPad8;
    uint32_t mCount;
    uint32_t mPad14;
};

extern DebrisList* DAT_1458e10e8;

uint32_t FUN_14025e6c0(const char*, const BSFixedString&, const char*);
float FUN_141b12e50(float, float);

// src: PC_PDB_2019 0x14025ea30
DebrisTemplate* GetDebris(const char* nifName, const BSFixedString& matName, const char* collideeName, float decalSize)
{
    uint32_t idx = FUN_14025e6c0(nifName, matName, collideeName);
    if (idx == 0x19)
        return 0;

    uint32_t count = DAT_1458e10e8[idx].mCount;
    if (count == 0)
        return 0;

    float maxWeight = 1.0f;
    if (decalSize > 30.0f)
        maxWeight = 2.0f;
    else if (decalSize > 20.0f)
        maxWeight = 1.5f;

    float r = FUN_141b12e50(0.0f, maxWeight);
    DebrisList* arr = &DAT_1458e10e8[idx];
    uint32_t i = 0;
    for (; i < count; ++i)
    {
        r -= arr->mData[i]->mWeight;
        if (r < 0.0f)
            break;
    }
    if (i == count)
        i = count - 1;
    return arr->mData[i];
}

} // namespace NVFlex
}   // namespace f4m_14025ea30

// @f4 0x14025eb80
namespace f4m_14025eb80 {
namespace BSRandom
{
    float Float(float min, float max);
}

namespace NVFlex
{
    struct DebrisTemplate
    {
        char* path;
        void* asset;
        float scale;
        float frequency;
        float normalVelocity;
        float randomVelocity;
        float lifetime;
    };

    enum DebrisType : unsigned int
    {
        DebrisType_Count = 25
    };

    struct DebrisTypeInfo
    {
        DebrisTemplate** templates;
        void* field08;
        unsigned int count;
    };
}

extern NVFlex::DebrisTypeInfo* DAT_1458e10e8;
extern const float DAT_142c48d60;

namespace NVFlex
{

// src: PC_PDB_2019 0x14025eb80
DebrisTemplate* GetDebrisFromType(DebrisType type)
{
    if (type == DebrisType_Count)
        return 0;

    unsigned int count = DAT_1458e10e8[type].count;
    if (!count)
        return 0;

    float chance = BSRandom::Float(0.0f, DAT_142c48d60);
    unsigned int index = 0;
    for (; index < count; ++index)
    {
        chance -= DAT_1458e10e8[type].templates[index]->frequency;
        if (0.0f > chance)
            break;
    }
    if (index == count)
        index = count - 1;
    return DAT_1458e10e8[type].templates[index];
}

}
}   // namespace f4m_14025eb80
