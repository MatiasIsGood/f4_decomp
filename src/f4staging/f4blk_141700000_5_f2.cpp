// src/f4staging/f4blk_141700000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <float.h>

// @f4 0x141705910
namespace f4m_141705910 {
class hkbEventPayload;
class hkbEventProperty
{
public:
    int m_id;
    hkbEventPayload* m_payload;
};

class hkbClipTrigger
{
public:
    float m_localTime;
    hkbEventProperty m_event;
    hkBool m_relativeToEndOfClip;
    hkBool m_acyclic;
    hkBool m_isAnnotation;

    float getTriggerTime(float duration) const
    {
        if (m_acyclic)
            return m_localTime;
        float time = m_relativeToEndOfClip ? duration + m_localTime : m_localTime;
        if (time < 0.0f)
            time = 0.0f;
        if (time > duration)
            time = duration;
        return time;
    }
};

class hkbClipTriggerArray : public hkReferencedObject
{
public:
    hkArray<hkbClipTrigger> m_triggers;
};

class hkaDefaultAnimationControl : public hkReferencedObject
{
public:
    float m_localTime;
};

class hkbNode
{
public:
    enum
    {
        CLIP_GENERATOR = 4
    };
    unsigned char nodeState[0x43];
    unsigned char m_type;
};

struct hkbNodeInfo
{
    hkbNode* m_nodeTemplate;
};

class hkbBehaviorGraph
{
public:
    unsigned char graphState[0xe0];
    hkArray<hkbNodeInfo*>* m_activeNodes;

    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;
};

class hkbClipGenerator : public hkbNode
{
public:
    enum PlaybackMode
    {
        MODE_SINGLE_PLAY,
        MODE_LOOPING,
        MODE_USER_CONTROLLED,
        MODE_PING_PONG
    };

    unsigned char generatorState[0x98 - 0x44];
    hkbClipTriggerArray* m_triggers;
    unsigned int m_userPartitionMask;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    float m_startTime;
    float m_playbackSpeed;
    float m_enforcedDuration;
    float m_userControlledTimeFraction;
    short m_animationBindingIndex;
    hkEnum<PlaybackMode, signed char> m_mode;
    signed char m_flags;
    unsigned char animationData[0x10];
    hkaDefaultAnimationControl* m_animationControl;
    unsigned char playbackState[0x78];
    hkBool m_atEnd;
    hkBool m_ignoreStartTime;
    hkBool m_pingPongBackward;

    float getDurationLocalTime() const;
};

namespace BShkbUtils
{
// src: PC_PDB_2019 0x141705910
float GetTimeUntilEvent(const hkbBehaviorGraph& graph)
{
    const hkArray<hkbNodeInfo*>& nodes = *graph.m_activeNodes;
    float best = FLT_MAX;
    for (int i = 0; i < nodes.getSize(); ++i)
    {
        if (!nodes.begin()[i] || !nodes.begin()[i]->m_nodeTemplate ||
            nodes.begin()[i]->m_nodeTemplate->m_type != hkbNode::CLIP_GENERATOR)
            continue;
        const hkbClipGenerator* clip =
            static_cast<hkbClipGenerator*>(graph.getNodeClone(nodes.begin()[i]->m_nodeTemplate));
        if (!clip || !clip->m_triggers || !clip->m_triggers->m_triggers.getSize())
            continue;

        float speed = clip->m_playbackSpeed;
        float duration = clip->getDurationLocalTime();
        if (clip->m_enforcedDuration > 0.0f)
        {
            speed *= duration / clip->m_enforcedDuration;
            duration = clip->m_enforcedDuration;
        }
        if (clip->m_mode == hkbClipGenerator::MODE_PING_PONG && clip->m_pingPongBackward)
            speed = -speed;
        if (speed == 0.0f || duration <= 0.0f)
            continue;

        float now = clip->m_animationControl->m_localTime;
        float maxAfter = -FLT_MAX;
        float minBefore = FLT_MAX;
        float minAfter = FLT_MAX;
        float maxBefore = -FLT_MAX;
        const hkArray<hkbClipTrigger>& triggers = clip->m_triggers->m_triggers;
        for (int j = 0; j < triggers.getSize(); ++j)
        {
            float time = triggers[j].getTriggerTime(duration);
            if (time < now)
            {
                if (minBefore >= time)
                    minBefore = time;
                if (maxBefore <= time)
                    maxBefore = time;
            }
            else
            {
                if (maxAfter <= time)
                    maxAfter = time;
                if (minAfter >= time)
                    minAfter = time;
            }
        }
        if (speed < 0.0f)
        {
            now = duration - now;
            minBefore = duration - maxAfter;
            minAfter = duration - maxBefore;
            speed = -speed;
        }
        float delay;
        switch (clip->m_mode)
        {
        case hkbClipGenerator::MODE_LOOPING: {
            float direct = (minAfter - now) / speed;
            float wrapped = ((duration - now) + minBefore) / speed;
            delay = direct < wrapped ? direct : wrapped;
            if (delay < best)
                best = delay;
            break;
        }
        default:
            if (duration < minAfter)
                minAfter = duration;
            delay = (minAfter - now) / speed;
            if (delay < best)
                best = delay;
            break;
        }
    }
    return best;
}
}
}   // namespace f4m_141705910
