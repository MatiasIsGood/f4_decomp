// src/f4staging/f4blk_1418a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x1418ad040
namespace f4m_1418ad040 {
class hkbEventPayload;
class hkbVariableBindingSet;
class hkbGeneratorSyncInfo;
struct hkbNodeInfo;
class hkbGeneratorOutput;
class hkbCharacterSetup;
class hkbVariableInfo;
class hkbBehaviorGraphStringData;
class hkbVariableValueSet;
class hkaAnimationBinding;
class hkaAnimationControlListener;

class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

struct hkbGeneratorPartitionInfo
{
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode
{
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbEventBase
{
public:
    int getId() const { return m_id; }
    hkbEventBase(int id, hkbEventPayload* payload) : m_id(id), m_payload(payload) {}
    void setId(int id) { m_id = id; }

protected:
    int m_id;
    hkbEventPayload* m_payload;
};

class hkbEvent : public hkbEventBase
{
public:
    hkbEvent(int id, hkbEventPayload* payload, hkbNode* sender)
        : hkbEventBase(id, payload), m_sender(sender)
    {
    }

private:
    hkbNode* m_sender;
};

class hkbEventProperty
{
public:
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

template <class T>
class hkQueue
{
public:
    void enqueue(const T& value);

private:
    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_size;
};

class hkbEventQueue : public hkQueue<hkbEvent>
{};

class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int internalId) const;
    virtual int getInternal(int externalId) const;
};

class hkbEventInfo
{
public:
    enum Flags
    {
        FLAG_SILENT = 1
    };

    hkbEventInfo() : m_flags(0) {}

    hkFlags<Flags, hkUint32> m_flags;
};

class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    hkbEventInfo getEventInfo(int eventId) const
    {
        if (eventId < m_eventInfos.getSize()) {
            return m_eventInfos[eventId];
        }
        return hkbEventInfo();
    }

private:
    hkArray<hkReal> m_attributeDefaults;
    hkArray<hkbVariableInfo> m_variableInfos;
    hkArray<hkbVariableInfo> m_characterPropertyInfos;
    hkArray<hkbEventInfo> m_eventInfos;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkbNode* getNodeTemplate(const hkbNode* node) const;
    const hkbBehaviorGraphData* getData() const { return m_data.val(); }
    const hkbSymbolIdMap* getEventIdMap() const { return m_eventIdMap; }

private:
    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    void* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    void* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    const hkbBehaviorGraph* m_template;
    hkbGenerator* m_rootGeneratorClone;
    void* m_activeNodes;
    void* m_globalTransitionData;
    const hkbSymbolIdMap* m_eventIdMap;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkbBehaviorGraph* getBehaviorGraph() const { return m_behaviorGraph.val(); }

private:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUlong m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    void* m_ragdollDriver;
    void* m_ragdollInterface;
    void* m_characterControllerDriver;
    void* m_footIkDriver;
    void* m_handIkDriver;
    void* m_dockingDriver;
    void* m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

class hkbContext
{
public:
    hkbBehaviorGraph* getBehavior() const { return m_behavior; }
    __forceinline hkbBehaviorGraph* getRootBehavior() const
    {
        return m_rootBehavior ? m_rootBehavior : m_character->getBehaviorGraph();
    }

private:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
};

class hkaAnimationControl : public hkReferencedObject
{
    hkReal m_localTime;
    hkReal m_weight;
    hkArray<hkUint8> m_transformTrackWeights;
    hkArray<hkUint8> m_floatTrackWeights;
    hkRefPtr<const hkaAnimationBinding> m_binding;
    hkArray<hkaAnimationControlListener*> m_listeners;
    hkReal m_motionTrackWeight;
};

class hkaDefaultAnimationControl : public hkaAnimationControl
{
public:
    hkReal getCropStartAmountLocalTime() const { return m_cropStartAmountLocalTime; }

private:
    char m_playbackAndEaseState[0x44];
    hkReal m_cropStartAmountLocalTime;
};

class hkbClipTrigger
{
public:
    hkReal getTriggerTime(hkReal duration) const
    {
        if (m_acyclic) {
            return m_localTime;
        }

        hkReal time = m_relativeToEndOfClip ? duration + m_localTime : m_localTime;
        if (!(time >= 0.0f)) {
            time = 0.0f;
        }
        if (time > duration) {
            time = duration;
        }
        return time;
    }

    hkReal m_localTime;
    hkbEventProperty m_event;
    hkBool m_relativeToEndOfClip;
    hkBool m_acyclic;
    hkBool m_isAnnotation;
};

class hkbClipTriggerArray : public hkReferencedObject
{
public:
    hkArray<hkbClipTrigger> m_triggers;
};

class hkbClipGenerator : public hkbGenerator
{
public:
    hkReal getDurationLocalTime() const;

private:
    enum Mode
    {
        MODE_SINGLE_PLAY,
        MODE_LOOPING,
        MODE_USER_CONTROLLED,
        MODE_PING_PONG
    };

    void processCyclicTriggersNoLoop(hkReal startTime, hkReal endTime, bool includeEnd,
                                     hkbEventQueue& eventQueue, const hkbContext& context);

    hkStringPtr m_animationBundleName;
    hkStringPtr m_animationName;
    hkRefPtr<hkbClipTriggerArray> m_triggers;
    hkUint32 m_userPartitionMask;
    hkReal m_cropStartAmountLocalTime;
    hkReal m_cropEndAmountLocalTime;
    hkReal m_startTime;
    hkReal m_playbackSpeed;
    hkReal m_enforcedDuration;
    hkReal m_userControlledTimeFraction;
    hkInt16 m_animationBindingIndex;
    hkEnum<Mode, hkUint8> m_mode;
    hkUint8 m_flags;
    char m_animDatas[0x10];
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;
};

static_assert(sizeof(hkbGenerator) == 0x88, "Generator layout");
static_assert(sizeof(hkbClipTrigger) == 0x20, "Clip trigger stride");
static_assert(sizeof(hkbEvent) == 0x18, "Behavior event layout");

// src: shared decorated symbol
void hkbClipGenerator::processCyclicTriggersNoLoop(hkReal startTime, hkReal endTime, bool includeEnd,
                                                   hkbEventQueue& eventQueue, const hkbContext& context)
{
    if (startTime > endTime) {
        const hkReal previousStart = startTime;
        startTime = endTime;
        endTime = previousStart;
    }

    const hkReal duration = getDurationLocalTime();
    const hkReal cropStart = m_animationControl->getCropStartAmountLocalTime();
    hkReal startInClip = startTime - cropStart;
    hkReal endInClip = endTime - cropStart;

    hkReal timeScale = 1.0f;
    if (m_enforcedDuration > 0.0f) {
        timeScale = m_enforcedDuration / duration;
        startInClip *= timeScale;
        endInClip *= timeScale;
    }

    if (m_triggers) {
        const int triggerCount = m_triggers->m_triggers.getSize();
        const hkbBehaviorGraphData* behaviorData = context.getBehavior()->getData();
        for (int index = 0; index < triggerCount; ++index) {
            const hkbClipTrigger& trigger = m_triggers->m_triggers[index];
            const int eventId = trigger.m_event.m_id;
            if (behaviorData) {
                const hkbEventInfo eventInfo = behaviorData->getEventInfo(eventId);
                if (eventInfo.m_flags.anyIsSet(hkbEventInfo::FLAG_SILENT)) {
                    continue;
                }
            }

            // Converting to the clip timeline and back preserves the original rounding at the endpoints.
            const hkReal triggerTime =
                (trigger.getTriggerTime(duration) * timeScale + m_cropStartAmountLocalTime) - m_cropStartAmountLocalTime;
            if (trigger.m_acyclic || startInClip > triggerTime) {
                continue;
            }
            if ((includeEnd && endInClip >= triggerTime) || (!includeEnd && endInClip > triggerTime)) {
                const hkbSymbolIdMap* eventIdMap = context.getBehavior()->getEventIdMap();
                hkbNode* sender = context.getRootBehavior()->getNodeTemplate(this);
                hkbEvent event(trigger.m_event.m_id, trigger.m_event.m_payload.val(), sender);
                if (eventIdMap) {
                    event.setId(eventIdMap->getExternal(event.getId()));
                }
                eventQueue.enqueue(event);
            }
        }
    }
}
}   // namespace f4m_1418ad040

// @f4 0x1418ad2b0
namespace f4m_1418ad2b0 {
class hkaAnimation;

class hkaAnimationBinding : public hkReferencedObject
{
private:
    unsigned char m_unmodeledSkeletonName[8];

public:
    const hkaAnimation* m_animation;
};

class hkaAnimationControl : public hkReferencedObject
{
public:
    virtual void update(float timestep) = 0;
    virtual void getFutureTime(float timestep, float& localTime, int& loopCount) const = 0;

    float getLocalTime() const { return m_localTime; }
    const hkaAnimationBinding* getBinding() const { return m_binding; }

private:
    float m_localTime;
    unsigned char m_unmodeledControlState[0x24];
    const hkaAnimationBinding* m_binding;
};

class hkaDefaultAnimationControl : public hkaAnimationControl
{
public:
    void setPlaybackSpeed(float speed) { m_playbackSpeed = speed; }
    float getPlaybackSpeed() const { return m_playbackSpeed; }
    float getCropStartAmountLocalTime() const { return m_cropStartAmountLocalTime; }

private:
    unsigned char m_unmodeledControllerState[0x1c];
    float m_playbackSpeed;
    unsigned char m_unmodeledLoopState[0x3c];
    float m_cropStartAmountLocalTime;
};

class hkbClipGenerator : public hkReferencedObject
{
public:
    float getDurationLocalTime() const;

private:
    enum PlaybackMode : unsigned char
    {
        MODE_SINGLE_PLAY,
        MODE_LOOPING,
        MODE_USER_CONTROLLED,
        MODE_PING_PONG
    };

    enum ClipFlags
    {
        FLAG_CONTINUE_MOTION_AT_END = 1
    };

    float computeSpeed() const;
    void computeFinalFrameTimes(float timestep, unsigned int playingForward, float& beginMotionLocalTime,
                                float& endLocalTime) const;
    void computeBeginAndEndLocalTime(float timestep, float& beginLocalTime, float& beginMotionLocalTime,
                                     float& endLocalTime, int& loopCount, bool& atEnd) const;

    unsigned char m_unmodeledGeneratorState[0x94];
    float m_cropStartAmountLocalTime;
    unsigned char m_unmodeledPlaybackSettings[0x10];
    float m_userControlledTimeFraction;
    unsigned char m_unmodeledAnimationIndex[2];
    PlaybackMode m_mode;
    unsigned char m_flags;
    unsigned char m_unmodeledAnimationState[0x10];
    hkaDefaultAnimationControl* m_control;
    unsigned char m_unmodeledSamplingState[0x68];
    float m_localTime;
    unsigned char m_unmodeledTimeState[4];
    float m_previousUserControlledTimeFraction;
    unsigned char m_unmodeledMotionState[4];
    unsigned char m_atEnd;
};

// src: stock symbol map, 0x1418ad2b0
void hkbClipGenerator::computeBeginAndEndLocalTime(float timestep, float& beginLocalTime, float& beginMotionLocalTime,
                                                   float& endLocalTime, int& loopCount, bool& atEnd) const
{
    atEnd = m_atEnd != 0;
    if (m_mode == MODE_USER_CONTROLLED) {
        const float duration = getDurationLocalTime();
        beginMotionLocalTime = duration * m_previousUserControlledTimeFraction + m_cropStartAmountLocalTime;
        endLocalTime = duration * m_userControlledTimeFraction + m_cropStartAmountLocalTime;
        beginLocalTime = beginMotionLocalTime;
        loopCount = 0;
        return;
    }

    const float localTime = m_localTime;
    beginMotionLocalTime = localTime;
    beginLocalTime = localTime;
    const float speed = computeSpeed();
    m_control->setPlaybackSpeed(speed);

    if (!m_atEnd) {
        const float localTimestep = timestep * m_control->getPlaybackSpeed();
        const hkaAnimationBinding* const binding = m_control->getBinding();
        if (binding && binding->m_animation) {
            m_control->getFutureTime(timestep, endLocalTime, loopCount);
        } else {
            endLocalTime = m_control->getLocalTime();
            loopCount = 0;
        }

        if (m_mode == MODE_SINGLE_PLAY) {
            const float cropStart = m_control->getCropStartAmountLocalTime();
            const float duration = getDurationLocalTime();
            const float predictedTime = beginLocalTime + localTimestep;
            const float cropEnd = duration + cropStart;
            const float timeAfterEnd = predictedTime - cropEnd;
            const float timeBeforeStart = cropStart - predictedTime;
            if (timeAfterEnd >= 0.0f) {
                if ((m_flags & FLAG_CONTINUE_MOTION_AT_END) && timeAfterEnd > 0.0f) {
                    computeFinalFrameTimes(timestep, 1, beginMotionLocalTime, endLocalTime);
                } else {
                    endLocalTime = cropEnd;
                }
                atEnd = true;
                loopCount = 0;
            } else if (timeBeforeStart >= 0.0f) {
                if ((m_flags & FLAG_CONTINUE_MOTION_AT_END) && timeBeforeStart > 0.0f) {
                    computeFinalFrameTimes(timestep, 0, beginMotionLocalTime, endLocalTime);
                } else {
                    endLocalTime = cropStart;
                }
                atEnd = true;
                loopCount = 0;
            }
        } else if (m_mode == MODE_PING_PONG && (loopCount & 1)) {
            const float duration = getDurationLocalTime();
            endLocalTime = 2.0f * m_control->getCropStartAmountLocalTime() + (duration - endLocalTime);
        }
    } else if (m_flags & FLAG_CONTINUE_MOTION_AT_END) {
        computeFinalFrameTimes(timestep, speed > 0.0f, beginMotionLocalTime, endLocalTime);
        beginLocalTime = beginMotionLocalTime;
        loopCount = 0;
    } else {
        beginMotionLocalTime = 0.0f;
        endLocalTime = 0.0f;
        beginLocalTime = 0.0f;
        loopCount = 0;
    }
}
}   // namespace f4m_1418ad2b0

// @f4 0x1418ad570
namespace f4m_1418ad570 {
typedef int8_t hkInt8;
typedef uint8_t hkUint8;
typedef int16_t hkInt16;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

class hkBool
{
public:
    char m_bool;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

template<typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE m_storage;
};

template<typename T>
class hkRefPtr
{
public:
    T* m_pntr;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbVariableBindingSet;
class hkbNodeInfo;
class hkbGeneratorSyncInfo;
class hkbEventPayload;
class hkbCustomIdSelector;
class hkbTransitionEffect;
class hkbCondition;
class hkbStateListener;
class hkbStateMachineEventPropertyArray;
enum hkbNodeType {};

class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    enum CloneState {};

    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkEnum<CloneState, hkInt8> m_cloneState;
    hkEnum<hkbNodeType, hkUint8> m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGeneratorPartitionInfo
{
public:
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[4]; // the Havok header's own member
};

class hkbClipTriggerArray;
class hkaDefaultAnimationControlListener;
class hkaDefaultAnimationControlMapperData;
class hkaAnimationBinding;
class hkaAnimationControlListener;

class hkVector4f
{
public:
    __m128 m_quad;
};

namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline float max2(float x, float y) { return _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&y))); }
    __forceinline float min2(float x, float y) { return _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&x), _mm_load_ss(&y))); }
}

class hkaAnimationControl : public hkReferencedObject
{
public:
    float m_localTime;
    float m_weight;
    hkArray<hkUint8, hkContainerHeapAllocator> m_transformTrackWeights;
    hkArray<hkUint8, hkContainerHeapAllocator> m_floatTrackWeights;
    hkRefPtr<const hkaAnimationBinding> m_binding;
    hkArray<hkaAnimationControlListener*, hkContainerHeapAllocator> m_listeners;
    float m_motionTrackWeight;
};

class hkaDefaultAnimationControl : public hkaAnimationControl
{
public:
    enum EaseStatus {};

    float m_masterWeight;
    float m_playbackSpeed;
    hkUint32 m_overflowCount;
    hkUint32 m_underflowCount;
    int m_maxCycles;
    hkVector4f m_easeInCurve;
    hkVector4f m_easeOutCurve;
    float m_easeInvDuration;
    float m_easeT;
    EaseStatus m_easeStatus;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    hkArray<hkaDefaultAnimationControlListener*, hkContainerHeapAllocator> m_defaultListeners;
    hkaDefaultAnimationControlMapperData* m_mapper;
};

struct hkaAnimationSampleOnlyJob
{
    struct AnimationData;
};

class hkbClipGenerator : public hkbGenerator
{
public:
    enum PlaybackMode {};

    float getDurationLocalTime() const;

private:
    void computeFinalFrameTimes(float timestep, hkUint32 lastFrame, float& beginAnimLocalTime, float& endAnimLocalTime) const;

public:
    hkStringPtr m_animationBundleName;
    hkStringPtr m_animationName;
    hkRefPtr<hkbClipTriggerArray> m_triggers;
    hkUint32 m_userPartitionMask;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    float m_startTime;
    float m_playbackSpeed;
    float m_enforcedDuration;
    float m_userControlledTimeFraction;
    hkInt16 m_animationBindingIndex;
    hkEnum<PlaybackMode, hkInt8> m_mode;
    char m_flags;
    hkArray<hkaAnimationSampleOnlyJob::AnimationData, hkContainerHeapAllocator> m_animDatas;
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;
};

// The local-time window of the final frame: the clip's end going back by timestep when playing the last frame,
// otherwise its (cropped) start going forward.
// src: PC_PDB_2019 0x1418ad570
void hkbClipGenerator::computeFinalFrameTimes(float timestep, hkUint32 lastFrame, float& beginAnimLocalTime, float& endAnimLocalTime) const
{
    const float startTime = m_animationControl.m_pntr->m_cropStartAmountLocalTime;
    const float endTime = getDurationLocalTime() + startTime;
    if (lastFrame)
    {
        endAnimLocalTime = endTime;
        beginAnimLocalTime = hkMath::max2(endTime - timestep, startTime);
    }
    else
    {
        endAnimLocalTime = startTime;
        beginAnimLocalTime = hkMath::min2(startTime + timestep, endTime);
    }
}
}   // namespace f4m_1418ad570

// @f4 0x1418ad890
namespace f4m_1418ad890 {
extern float DAT_142c48d60;
extern uint32_t DAT_142c49190;

float FUN_1418ac690(void* self);

struct ScaleObject_1418ad890
{
    uint8_t unk00[0xb0];
    float scale;              
    float divisor;            
    uint8_t unkB8[0xbe - 0xb8];
    uint8_t mode;             
    uint8_t unkBF[0x152 - 0xbf];
    uint8_t negate;           
};

float FUN_1418ad890(ScaleObject_1418ad890* self)
{
    float ratio = FUN_1418ac690(self);
    if (ratio > 0.0f && self->divisor > 0.0f)
        ratio /= self->divisor;
    else
        ratio = DAT_142c48d60;

    float result = ratio * self->scale;

    if (self->mode == 3 && self->negate != 0)
        result = -result;

    return result;
}
}   // namespace f4m_1418ad890

// @f4 0x1418ad8f0
namespace f4m_1418ad8f0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkbClipGenerator
{
public:
    float getDurationLocalTime(void) const;
    float FUN_1418ad8f0(void) const;

    uint8_t unknown000[0xac];
    float unknown0ac;
    uint8_t unknown0b0[0x04];
    float unknown0b4;
};

float hkbClipGenerator::FUN_1418ad8f0(void) const
{
    float duration = getDurationLocalTime();
    float startTime;
    if (unknown0b4 > 0.0f)
        startTime = unknown0ac / unknown0b4 * duration;
    else
        startTime = unknown0ac;
    if (startTime > duration)
        startTime = duration;
    return startTime;
}
}   // namespace f4m_1418ad8f0

// @f4 0x1418ad940
namespace f4m_1418ad940 {
class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int m_id;
    hkbEventPayload* m_payload;
};

class hkbEventProperty : public hkbEventBase
{
public:
    __forceinline hkbEventProperty() { m_id = -1; m_payload = 0; }
    __forceinline hkbEventProperty(const hkbEventProperty& e) throw()
    {
        m_id = e.m_id;
        m_payload = 0;
        setPayload(e.m_payload);
    }
    __forceinline ~hkbEventProperty() throw() { setPayload(0); }
    __forceinline void setPayload(hkbEventPayload* payload) throw()
    {
        if (payload) payload->addReference();
        if (m_payload) m_payload->removeReference();
        m_payload = payload;
    }
};

class hkbClipTrigger
{
public:
    __forceinline hkbClipTrigger() : m_localTime(0.0f), m_relativeToEndOfClip(false), m_acyclic(false), m_isAnnotation(false) {}
    hkbClipTrigger& operator=(const hkbClipTrigger& t) throw();
    __forceinline void assign(const hkbClipTrigger& t) throw()
    {
        m_localTime = t.m_localTime;
        m_event.m_id = t.m_event.m_id;
        m_event.setPayload(t.m_event.m_payload);
        m_relativeToEndOfClip = t.m_relativeToEndOfClip;
        m_acyclic = t.m_acyclic;
        m_isAnnotation = t.m_isAnnotation;
    }
    float m_localTime;
    hkbEventProperty m_event;
    hkBool m_relativeToEndOfClip;
    hkBool m_acyclic;
    hkBool m_isAnnotation;
};

class hkbClipTriggerArray : public hkReferencedObject
{
public:
    hkArray<hkbClipTrigger> m_triggers;
};

class hkbClipGenerator
{
public:
    float getDurationLocalTime() const throw();

private:
    void sortTriggers();
    char m_pad[0x98];
    hkRefPtr<hkbClipTriggerArray> m_triggers;
    char m_pad2[0xb4 - 0xa0];
    float m_enforcedDuration;
};

template <class T> class hkFixedArray {
protected:
  hkPadSpu<T *> m_data;
  hkPadSpu<int> m_size;
  __forceinline hkFixedArray() {}

public:
  __forceinline T *begin() { return m_data; }
  __forceinline T &operator[](int i) { return m_data.val()[i]; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
public:
  __forceinline hkLocalBuffer(int n) throw() { this->m_data = hkAllocateStack<T>(n); this->m_size = n; }
  __forceinline ~hkLocalBuffer() throw() { hkDeallocateStack(this->m_data.val(), this->m_size); }
};

// src: PC_PDB_2019 0x1418ad940
void hkbClipGenerator::sortTriggers()
{
    if (m_triggers.val())
    {
        int numTriggers = m_triggers->m_triggers.getSize();
        if (numTriggers > 1)
        {
            float duration = m_enforcedDuration;
            if (!(duration > 0.0f))
                duration = getDurationLocalTime();
            hkLocalBuffer<float> times(numTriggers);
            for (int i = 0; i < numTriggers; i++)
            {
                const hkbClipTrigger& trigger = m_triggers->m_triggers[i];
                float t;
                if (trigger.m_acyclic)
                {
                    t = trigger.m_localTime;
                }
                else
                {
                    if (trigger.m_relativeToEndOfClip)
                        t = duration + trigger.m_localTime;
                    else
                        t = trigger.m_localTime;
                    if (!(t >= 0.0f)) t = 0.0f;
                    if (t > duration) t = duration;
                }
                times[i] = t;
            }
            numTriggers--;
            bool swapped = true;
            for (int pass = 0; pass < numTriggers; pass++)
            {
                if (!swapped)
                    break;
                swapped = false;
                const int last = numTriggers - pass;
                for (int j = 0; j < last; j++)
                {
                    if (!(times[j + 1] >= times[j]))
                    {
                        hkbClipTrigger temp = m_triggers->m_triggers[j];
                        m_triggers->m_triggers[j] = m_triggers->m_triggers[j + 1];
                        m_triggers->m_triggers[j + 1].assign(temp);
                        swapped = true;
                        const float t = times[j];
                        times[j] = times[j + 1];
                        times[j + 1] = t;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1418ad940
