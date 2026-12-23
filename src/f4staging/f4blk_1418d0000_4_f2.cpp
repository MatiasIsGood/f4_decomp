// src/f4staging/f4blk_1418d0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418d4100
namespace f4m_1418d4100 {
class hkbGenerator;
class hkbGeneratorTransitionEffect;

class hkbGeneratorTransitionEffectUtils {
public:
    static void getCappedBlendInAndBlendOutDuration(const hkbGeneratorTransitionEffect& effect, hkReal& blendInDuration, hkReal& blendOutDuration);
};

// The base of the transition effects; its own members are not used here.
class hkbTransitionEffect {
public:
    char unk00[0xB0];
};

// A transition effect that plays a generator between the two states.
class hkbGeneratorTransitionEffect : public hkbTransitionEffect {
public:
    enum Stage {
        STAGE_BLENDING_IN,
        STAGE_PLAYING_TRANSITION_GENERATOR,
        STAGE_BLENDING_OUT
    };

protected:
    void computeStage();

    hkbGenerator* m_fromGenerator;
    int unkB8;
    hkReal m_timeInTransition;
    hkReal m_duration;
    hkReal m_effectiveBlendInDuration;
    hkReal m_effectiveBlendOutDuration;
    hkInt8 m_toGeneratorState;
    hkBool m_echoTransitionGenerator;
    hkBool m_echoToGenerator;
    hkBool m_justActivated;
    hkBool m_updateActiveNodes;
    hkEnum<Stage, hkInt8> m_stage;
};

// src: PC_PDB_2019 0x1418d4100
void hkbGeneratorTransitionEffect::computeStage()
{
    if (m_duration == 0.0f) {
        if (m_effectiveBlendInDuration == 0.0f) {
            m_stage = STAGE_PLAYING_TRANSITION_GENERATOR;
        } else {
            m_stage = STAGE_BLENDING_IN;
        }
        return;
    }

    hkReal blendInDuration;
    hkReal blendOutDuration;
    hkbGeneratorTransitionEffectUtils::getCappedBlendInAndBlendOutDuration(*this, blendInDuration, blendOutDuration);

    hkEnum<Stage, hkInt8> stage;
    if (m_timeInTransition < blendInDuration) {
        stage = STAGE_BLENDING_IN;
    } else if (m_duration - m_timeInTransition < blendOutDuration) {
        stage = STAGE_BLENDING_OUT;
    } else {
        stage = STAGE_PLAYING_TRANSITION_GENERATOR;
    }

    m_stage = hkMath::max2(m_stage, stage);
}
}   // namespace f4m_1418d4100
