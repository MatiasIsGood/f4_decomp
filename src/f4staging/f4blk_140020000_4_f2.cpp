// src/f4staging/f4blk_140020000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140024de0
namespace f4m_140024de0 {
class MovementParameterStream
{
public:
    virtual ~MovementParameterStream();
    virtual void Serialize(float& parameter);
};

struct RefCountedHeader
{
    const void* vtable;
    int32_t refCount;
};

struct MovementParameters
{
    RefCountedHeader header;
    float blendWeights[3];
    float movementRates[3];
    float turnRate;

    void FUN_140024de0(MovementParameterStream& stream);
};

inline void ClampBlendWeight(float& weight)
{
    if (weight > 1.0f)
    {
        weight = 1.0f;
    }
    else if (weight < 0.0f)
    {
        weight = 0.0f;
    }
}

void MovementParameters::FUN_140024de0(MovementParameterStream& stream)
{
    stream.Serialize(movementRates[0]);
    stream.Serialize(movementRates[1]);
    stream.Serialize(movementRates[2]);
    stream.Serialize(blendWeights[0]);
    stream.Serialize(blendWeights[1]);
    stream.Serialize(blendWeights[2]);

    ClampBlendWeight(blendWeights[0]);
    ClampBlendWeight(blendWeights[1]);
    ClampBlendWeight(blendWeights[2]);
    return stream.Serialize(turnRate);
}
}   // namespace f4m_140024de0
