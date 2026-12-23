// src/f4staging/f4blk_1418a0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418abfc0
namespace f4m_1418abfc0 {
class hkbVariableBindingSet;
class hkbNodeInfo;
class hkbGeneratorSyncInfo;
class hkbClipTriggerArray;
class hkaDefaultAnimationControlMapperData;
class hkaAnimatedReferenceFrame;
class hkaAnimationControlListener;
class hkaDefaultAnimationControlListener;

// src: PC_PDB_2019 0x1418abfc0 (layout of the class)
class hkaAnimation : public hkReferencedObject
{
public:
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;
};

// src: PC_PDB_2019 0x1418abfc0 (layout of the class)
class hkaAnimationBinding : public hkReferencedObject
{
public:
    hkStringPtr m_originalSkeletonName;
    hkRefPtr<hkaAnimation> m_animation;
};

// src: PC_PDB_2019 0x1418abfc0 (layout of the class)
class hkaAnimationControl : public hkReferencedObject
{
public:
    float m_localTime;
    float m_weight;
    hkArray<unsigned char> m_transformTrackWeights;
    hkArray<unsigned char> m_floatTrackWeights;
    hkRefPtr<const hkaAnimationBinding> m_binding;
    hkArray<hkaAnimationControlListener*> m_listeners;
    float m_motionTrackWeight;
};

// src: PC_PDB_2019 0x1418abfc0 (layout of the class)
class hkaDefaultAnimationControl : public hkaAnimationControl
{
public:
    float m_masterWeight;
    float m_playbackSpeed;
    unsigned int m_overflowCount;
    unsigned int m_underflowCount;
    int m_maxCycles;
    hkVector4f m_easeInCurve;
    hkVector4f m_easeOutCurve;
    float m_easeInvDuration;
    float m_easeT;
    int m_easeStatus;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    hkArray<hkaDefaultAnimationControlListener*> m_defaultListeners;
    hkaDefaultAnimationControlMapperData* m_mapper;
};

// src: PC_PDB_2019 0x1418abfc0 (layout of the class)
class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

// src: PC_PDB_2019 0x1418abfc0 (layout of the class)
class hkbNode : public hkbBindable
{
public:
    unsigned __int64 m_userData;
    hkStringPtr m_name;
    unsigned short m_id;
    signed char m_cloneState;
    unsigned char m_type;
    hkbNodeInfo* m_nodeInfo;
};

// src: PC_PDB_2019 0x1418abfc0 (layout of the class)
struct hkbGeneratorPartitionInfo
{
    unsigned int m_boneMask[8];
    unsigned int m_partitionMask[1];
    short m_numBones;
    short m_numMaxPartitions;
};

// src: PC_PDB_2019 0x1418abfc0 (layout of the class)
class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkUint32 m_pad;
};

struct hkaAnimationSampleOnlyJob
{
    struct AnimationData;
};

extern signed char DAT_143831ec4; // src: reasoned from the maximum echo count

// src: PC_PDB_2019 0x1418abfc0 (layout of the class)
class hkbClipGenerator : public hkbGenerator
{
public:
    enum PlaybackMode
    {
        MODE_SINGLE_PLAY,
        MODE_LOOPING,
        MODE_USER_CONTROLLED,
        MODE_PING_PONG,
        MODE_COUNT
    };

    struct __declspec(align(16)) Echo
    {
        float m_offsetLocalTime;
        float m_weight;
        float m_dwdt;
    };

    virtual ~hkbClipGenerator();
    virtual void startEcho(float echoDuration);
    float getDurationLocalTime() const; // src: PC_PDB_2019 0x1418ac690

private:
    // src: reasoned from the animation control lookup
    // Q14: Use an optional output for the borrowed control.
    void getAnimationControl(const hkaDefaultAnimationControl** controlOut) const
    {
        if (controlOut)
            *controlOut = m_animationControl;
    }

    float computeStartTime() const; // src: PC_PDB_2019 0x1418ad8f0
    void activateInternal(); // src: PC_PDB_2019 0x1418adea0
    void deactivateInternal(); // src: PC_PDB_2019 0x1418ae060

public:
    hkStringPtr m_animationBundleName;
    hkStringPtr m_animationName;
    hkRefPtr<hkbClipTriggerArray> m_triggers;
    unsigned int m_userPartitionMask;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    float m_startTime;
    float m_playbackSpeed;
    float m_enforcedDuration;
    float m_userControlledTimeFraction;
    short m_animationBindingIndex;
    hkEnum<PlaybackMode, signed char> m_mode;
    char m_flags;
    hkArray<hkaAnimationSampleOnlyJob::AnimationData> m_animDatas;
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;
    hkRefPtr<hkbClipTriggerArray> m_originalTriggers;
    hkaDefaultAnimationControlMapperData* m_mapperData;
    hkaAnimationBinding* m_binding;
    int m_numAnimationTracks;
    hkQsTransformf m_extractedMotion;
    hkArray<Echo> m_echos;
    float m_localTime;
    float m_time;
    float m_previousUserControlledTimeFraction;
    int m_bufferSize;
    hkBool m_atEnd;
    hkBool m_ignoreStartTime;
    hkBool m_pingPongBackward;
};

// src: PC_PDB_2019 0x1418abfc0
void hkbClipGenerator::startEcho(float echoDuration)
{
    static_assert(sizeof(hkbClipGenerator) == 352, "Clip generator size");
    static_assert(offsetof(hkaDefaultAnimationControl, m_cropStartAmountLocalTime) == 0x9c, "Control crop offset");

    const hkaDefaultAnimationControl* control;
    getAnimationControl(&control);
    if (!control)
        return;
    const hkaAnimationBinding* binding = control->m_binding;
    if (!binding)
        return;
    if (m_mode == MODE_USER_CONTROLLED)
        return;

    const float startTime = computeStartTime();
    float offset = m_localTime - (startTime + control->m_cropStartAmountLocalTime);
    if (offset < 0.0f)
    {
        if (binding->m_animation)
            offset += binding->m_animation->m_duration;
        else
            offset = 0.0f;
    }

    deactivateInternal();
    activateInternal();

    if (echoDuration == 0.0f)
    {
        m_echos.setSize(0);
        return;
    }

    // Shift existing echoes to the new start time and find the lightest one.
    const int numEchos = m_echos.getSize();
    int lightestEcho = -1;
    float minWeight = 1.0f;
    float totalWeight = 0.0f;
    const float duration = getDurationLocalTime();
    for (int i = 0; i < numEchos; ++i)
    {
        Echo& echo = m_echos[i];
        echo.m_offsetLocalTime += offset;
        if (echo.m_offsetLocalTime > duration && m_mode == MODE_LOOPING)
            echo.m_offsetLocalTime -= duration;
        totalWeight += echo.m_weight;
        const float weight = m_echos[i].m_weight;
        if (weight < minWeight)
        {
            minWeight = weight;
            lightestEcho = i;
        }
    }

    // At the limit, only replace an echo if the new one has more weight.
    if (numEchos < DAT_143831ec4 || minWeight < 1.0f - totalWeight)
    {
        if (numEchos < DAT_143831ec4)
        {
            m_echos.setSize(numEchos + 1);
            lightestEcho = numEchos;
        }
        Echo& echo = m_echos[lightestEcho];
        echo.m_offsetLocalTime = offset;
        echo.m_weight = 1.0f - totalWeight;
        echo.m_dwdt = -1.0f / echoDuration;
    }
}
}   // namespace f4m_1418abfc0
