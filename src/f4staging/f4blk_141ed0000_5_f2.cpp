// src/f4staging/f4blk_141ed0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ed5770
namespace f4m_141ed5770 {
class hkbNode;
class hkbGenerator;
struct hkbGeneratorSyncInfo;

struct hkbNodeChildInfo {
    hkbNodeChildInfo()
        : m_node(0)
        , m_syncInfo(0)
        , m_ignoreEvents(false)
        , m_syncToParent(false)
        , m_ignorePose(false)
        , m_pad13(false)
    {}

    hkbNode* m_node;
    hkbGeneratorSyncInfo* m_syncInfo;
    bool m_ignoreEvents;
    bool m_syncToParent;
    bool m_ignorePose;
    bool m_pad13;
};

class hkbNode : public hkReferencedObject {
public:
    struct ChildrenInfo {
        hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>& m_childInfos;
    };

    uint8_t m_nodePad[0x38];
};

class hkbGenerator : public hkbNode {
};

class hkbTransitionEffect : public hkbGenerator {
protected:
    int getEventMode();

public:
    uint8_t m_transPad[0x50];
    hkbGenerator* m_fromGenerator;
    hkbGenerator* m_toGenerator;
};

class hkbBlendingTransitionEffect : public hkbTransitionEffect {
public:
    float m_duration;
    float m_toGeneratorStartTimeFraction;
    uint16_t m_flags;
    uint8_t m_blendPad[0x7E];
    float m_timeRemaining;
    float m_timeInTransition;
    int8_t m_applySelfTransitionMode;
    uint8_t m_blendPad2[0x07];
};

class hkbExtrapolatingTransitionEffect : public hkbBlendingTransitionEffect {
public:
    uint8_t m_extrapPad[0x130];
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_pose;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_additivePose;
    hkArray<float, hkContainerHeapAllocator> m_boneWeights;
    float m_toGeneratorDuration;
    bool m_isFromGeneratorActive;
    bool m_gotPose;
    bool m_gotAdditivePose;

    virtual void getChildren(int flags, hkbNode::ChildrenInfo& childrenInfo);
};

// src: PC_PDB_2019 0x141ed5770
void hkbExtrapolatingTransitionEffect::getChildren(int flags, hkbNode::ChildrenInfo& childrenInfo) {
    if ((flags & 1) == 0) {
        return;
    }

    childrenInfo.m_childInfos.setSize(1);
    childrenInfo.m_childInfos[0].m_node = m_toGenerator;
    childrenInfo.m_childInfos[0].m_syncToParent = (m_applySelfTransitionMode == 2);

    if (m_fromGenerator != m_toGenerator) {
        if (m_additivePose.getSize() == 0 && m_timeRemaining >= 0.0f) {
            childrenInfo.m_childInfos[0].m_node = m_fromGenerator;
        } else if (m_isFromGeneratorActive && m_additivePose.getSize() > 0 && m_timeRemaining > 0.0f) {
            m_toGeneratorDuration = m_duration - m_timeInTransition;
            m_timeInTransition = 0.0f;
            m_timeRemaining = m_toGeneratorDuration;
            m_isFromGeneratorActive = false;
        } else if (m_isFromGeneratorActive && m_timeRemaining <= 0.0f) {
            m_isFromGeneratorActive = false;
        }

        if ((m_flags & 2) != 0) {
            childrenInfo.m_childInfos[0].m_ignorePose = true;
        }
    }

    const int eventMode = getEventMode();
    const bool ignoreFromEvents = (eventMode == 2);
    const bool ignoreToEvents = (eventMode == 3);
    if (ignoreFromEvents || ignoreToEvents) {
        if (m_fromGenerator == m_toGenerator) {
            childrenInfo.m_childInfos[0].m_ignoreEvents = false;
        } else {
            childrenInfo.m_childInfos[0].m_ignoreEvents = m_isFromGeneratorActive ? ignoreFromEvents : ignoreToEvents;
        }
    }
}
}   // namespace f4m_141ed5770
