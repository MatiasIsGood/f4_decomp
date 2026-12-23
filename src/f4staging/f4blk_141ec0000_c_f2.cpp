// src/f4staging/f4blk_141ec0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141ecca80
namespace f4m_141ecca80 {
// A four-component vector, as Havok stores it.
struct hkVector4f
{
    float x;
    float y;
    float z;
    float w;
};

// src: PC_PDB_2019 0x141ecca80 (Havok/Behavior/Behavior/TransitionEffect/Blending/hkbBlendingTransitionEffect.cpp)
class hkbBlendingTransitionEffect
{
public:
    virtual bool isDone();

    uint64_t unk08;                                  // 0x08
    uint64_t unk10;                                  // 0x10
    uint64_t unk18;                                  // 0x18
    uint64_t unk20;                                  // 0x20
    uint64_t unk28;                                  // 0x28
    uint64_t unk30;                                  // 0x30
    uint64_t unk38;                                  // 0x38
    uint64_t unk40;                                  // 0x40
    uint64_t unk48;                                  // 0x48
    uint64_t unk50;                                  // 0x50
    uint64_t unk58;                                  // 0x58
    uint64_t unk60;                                  // 0x60
    uint64_t unk68;                                  // 0x68
    uint64_t unk70;                                  // 0x70
    uint64_t unk78;                                  // 0x78
    uint64_t unk80;                                  // 0x80
    uint64_t unk88;                                  // 0x88
    uint64_t unk90;                                  // 0x90
    uint64_t m_fromGenerator;                        // 0x98
    uint64_t m_toGenerator;                          // 0xa0
    float m_duration;                                // 0xa8
    float m_toGeneratorStartTimeFraction;            // 0xac
    uint16_t m_flags;                                // 0xb0
    int8_t m_endMode;                                // 0xb2
    int8_t m_blendCurve;                             // 0xb3
    int16_t m_alignmentBone;                         // 0xb4
    int16_t unkB6;                                   // 0xb6
    uint64_t unkB8;                                  // 0xb8
    hkVector4f m_fromPos;                            // 0xc0
    hkVector4f m_fromRot;                            // 0xd0
    hkVector4f m_toPos;                              // 0xe0
    hkVector4f m_toRot;                              // 0xf0
    hkVector4f m_lastPos;                            // 0x100
    hkVector4f m_lastRot;                            // 0x110
    uint64_t m_poseItems;                            // 0x120
    uint64_t m_poseSize;                             // 0x128
    float m_timeRemaining;                           // 0x130
    float m_timeInTransition;                        // 0x134
    int8_t m_toGeneratorSelfTransitionMode;          // 0x138
    bool m_initializeCharacterPose;                  // 0x139
    bool m_alignThisFrame;                           // 0x13a
    bool m_alignmentFinished;                        // 0x13b
    int32_t unk13C;                                  // 0x13c
};

// src: PC_PDB_2019 0x141ecca80
bool hkbBlendingTransitionEffect::isDone()
{
    return 0.0f < m_timeInTransition
        && (m_fromGenerator == m_toGenerator || 0.0f >= m_timeRemaining)
        && (m_alignmentFinished || m_alignmentBone == -1);
}
}   // namespace f4m_141ecca80
