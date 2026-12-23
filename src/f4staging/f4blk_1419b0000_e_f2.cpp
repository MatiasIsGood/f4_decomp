// src/f4staging/f4blk_1419b0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419beb00
namespace f4m_1419beb00 {
class hkaSkeleton;
class hkbGeneratorOutput;

class hkbGeneratorOutputUtils {
public:
  static void blendOutputs(const hkaSkeleton *skeleton, const hkbGeneratorOutput &outputA,
                           const hkbGeneratorOutput &outputB, float weightB, hkbGeneratorOutput &output);
  static void copyGeneratorOutput(const hkbGeneratorOutput &from, hkbGeneratorOutput &to);
};

class hkbGeneratorTransitionEffect {
public:
  enum ChildState { CHILD_FROM_GENERATOR, CHILD_TRANSITION_GENERATOR, CHILD_TO_GENERATOR, CHILD_NONE };
  char m_pad[0xb9];
  signed char m_childState[2];
  char m_pad2;
  float m_timeInTransition;
  float m_duration;
};

class hkbGeneratorTransitionEffectUtils {
public:
  static void generateInternal(const hkbGeneratorTransitionEffect &gen, const hkaSkeleton *skeleton,
                               const hkbGeneratorOutput *activeChildrenOutput[2], hkbGeneratorOutput &output);
  static void getCappedBlendInAndBlendOutDuration(const hkbGeneratorTransitionEffect &gen,
                                                  float &blendInDuration, float &blendOutDuration);
};

static __forceinline float getBlendWeight(const hkbGeneratorTransitionEffect &gen)
{
  float blendIn, blendOut;
  hkbGeneratorTransitionEffectUtils::getCappedBlendInAndBlendOutDuration(gen, blendIn, blendOut);
  float weight;
  switch (gen.m_childState[0]) {
  case hkbGeneratorTransitionEffect::CHILD_FROM_GENERATOR:
    if (blendIn == 0.0f) {
      weight = 1.0f;
    } else {
      weight = hkMath::min2(1.0f, gen.m_timeInTransition / blendIn);
    }
    break;
  case hkbGeneratorTransitionEffect::CHILD_TRANSITION_GENERATOR:
    weight = -1.0f;
    break;
  default: {
    float remaining = hkMath::max2(0.0f, gen.m_duration - gen.m_timeInTransition);
    weight = hkMath::max2(0.0f, blendOut == 0.0f ? 1.0f : remaining / blendOut);
    break;
  }
  }
  return weight;
}

// src: PC_PDB_2019 0x1419beb00
void hkbGeneratorTransitionEffectUtils::generateInternal(const hkbGeneratorTransitionEffect &gen,
                                                         const hkaSkeleton *skeleton,
                                                         const hkbGeneratorOutput *activeChildrenOutput[2],
                                                         hkbGeneratorOutput &output) {
  float weight = getBlendWeight(gen);
  if (weight == -1.0f) {
    if (&output != activeChildrenOutput[0]) {
      hkbGeneratorOutputUtils::copyGeneratorOutput(*activeChildrenOutput[0], output);
    }
  } else {
    hkbGeneratorOutputUtils::blendOutputs(skeleton, *activeChildrenOutput[0], *activeChildrenOutput[1], weight, output);
  }
}
}   // namespace f4m_1419beb00
