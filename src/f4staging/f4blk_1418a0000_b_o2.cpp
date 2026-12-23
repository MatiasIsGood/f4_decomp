// src/f4staging/f4blk_1418a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkbContext.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418ab260
namespace f4m_1418ab260 {
// Havok Behavior / Animation types the shared headers do not carry yet (layouts from the 2019 development symbols).
class hkbClipGenerator;

class hkaDefaultAnimationControlMapperData : public hkReferencedObject
{
};

class hkbClipTriggerArray : public hkReferencedObject
{
};

class hkaAnimationBinding;

class hkaAnimationControl : public hkReferencedObject
{
public:
    void setAnimationBinding(const hkaAnimationBinding* binding);   // 0x1419ab9c0

    hkUint64 unk10;                                             // 0x10
    hkUint64 unk18;                                             // 0x18
    hkUint64 unk20;                                             // 0x20
    hkUint64 unk28;                                             // 0x28
    hkUint64 unk30;                                             // 0x30
    hkRefPtr<const hkaAnimationBinding> m_animationBinding;    // 0x38
};

class hkaDefaultAnimationControl : public hkaAnimationControl
{
};

// The clip loader interface of the animation file manager; virtual slots in the order of the game's table.
class hkbAnimationBindingWithTriggers;

class IAnimationClipLoaderSingleton
{
public:
    virtual ~IAnimationClipLoaderSingleton() {}
    virtual hkbAnimationBindingWithTriggers* getClipGeneratorBinding(const hkbContext& context, hkbClipGenerator& generator) = 0;   // slot 1
    virtual hkbAnimationBindingWithTriggers* getBindingForDynamicClip(const hkbContext& context, hkbClipGenerator& generator) = 0;   // slot 2
    virtual void deactivateDynamicClip(const hkbContext& context, hkbClipGenerator& generator) = 0;   // slot 3
};

extern IAnimationClipLoaderSingleton* DAT_145b06900;

// A sink the clip generator tells about its deactivation; nothing registers one in this build.
class ClipGeneratorDeactivateListenerStandin
{
public:
    virtual ~ClipGeneratorDeactivateListenerStandin() {}
    virtual void clipGeneratorDeactivated(hkbClipGenerator* generator, const hkbContext& context) = 0;   // slot 1
};

extern ClipGeneratorDeactivateListenerStandin* DAT_145b067d0;

class hkbClipGenerator : public hkReferencedObject
{
public:
    enum PlaybackMode
    {
        MODE_SINGLE_PLAY = 0,
        MODE_LOOPING = 1,
        MODE_USER_CONTROLLED = 2,
        MODE_PING_PONG = 3
    };

    virtual void deactivate(const hkbContext& context);

private:
    void deactivateInternal();   // 0x1418ae060

public:
    hkUint64 unk10;                                             // 0x10 (hkbBindable / hkbNode / hkbGenerator base)
    hkUint64 unk18;                                             // 0x18
    hkUint64 unk20;                                             // 0x20
    hkUint64 unk28;                                             // 0x28
    hkUint64 unk30;                                             // 0x30: 4 = clip binding, 8 = dynamic clip (animation file manager)
    hkUint64 unk38;                                             // 0x38
    hkUint64 unk40;                                             // 0x40
    hkUint64 unk48;                                             // 0x48
    hkUint64 unk50;                                             // 0x50
    hkUint64 unk58;                                             // 0x58
    hkUint64 unk60;                                             // 0x60
    hkUint64 unk68;                                             // 0x68
    hkUint64 unk70;                                             // 0x70
    hkUint64 unk78;                                             // 0x78
    hkUint64 unk80;                                             // 0x80
    hkStringPtr m_animationBundleName;                          // 0x88
    hkStringPtr m_animationName;                                // 0x90
    hkRefPtr<hkbClipTriggerArray> m_triggers;                   // 0x98
    hkUint32 m_userPartitionMask;                               // 0xa0
    hkReal m_cropStartAmountLocalTime;                          // 0xa4
    hkReal m_cropEndAmountLocalTime;                            // 0xa8
    hkReal m_startTime;                                         // 0xac
    hkReal m_playbackSpeed;                                     // 0xb0
    hkReal m_enforcedDuration;                                  // 0xb4
    hkReal m_userControlledTimeFraction;                        // 0xb8
    hkInt16 m_animationBindingIndex;                            // 0xbc
    hkEnum<PlaybackMode, hkInt8> m_mode;                        // 0xbe
    hkInt8 m_flags;                                             // 0xbf
    hkArray<hkUint8> m_animDatas;                               // 0xc0 (hkaAnimationSampleOnlyJob::AnimationData)
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;    // 0xd0
    hkRefPtr<hkbClipTriggerArray> m_originalTriggers;           // 0xd8
    hkaDefaultAnimationControlMapperData* m_mapperData;         // 0xe0
    hkaAnimationBinding* m_binding;                             // 0xe8
    int m_numAnimationTracks;                                   // 0xf0
    hkUint32 unkF4;                                             // 0xf4
    hkQsTransformf m_extractedMotion;                           // 0x100
    hkArray<hkVector4f, hkContainerHeapAllocator> m_echos;      // 0x130 (hkbClipGenerator::Echo, 16 bytes)
    hkReal m_localTime;                                         // 0x140
    hkReal m_time;                                              // 0x144
    hkReal m_previousUserControlledTimeFraction;                // 0x148
    int m_bufferSize;                                           // 0x14c
    hkBool m_atEnd;                                             // 0x150
    hkBool m_ignoreStartTime;                                   // 0x151
    hkBool m_pingPongBackward;                                  // 0x152
};

static_assert(sizeof(hkbClipGenerator) == 352, "hkbClipGenerator layout");
static_assert(offsetof(hkbClipGenerator, m_triggers) == 0x98, "layout");
static_assert(offsetof(hkbClipGenerator, m_animationBindingIndex) == 0xbc, "layout");
static_assert(offsetof(hkbClipGenerator, m_animationControl) == 0xd0, "layout");
static_assert(offsetof(hkbClipGenerator, m_originalTriggers) == 0xd8, "layout");
static_assert(offsetof(hkbClipGenerator, m_mapperData) == 0xe0, "layout");
static_assert(offsetof(hkbClipGenerator, m_binding) == 0xe8, "layout");
static_assert(offsetof(hkbClipGenerator, m_echos) == 0x130, "layout");
static_assert(sizeof(hkQsTransformf) == 48, "layout");

// src: PC_PDB_2019 0x1418ab260
void hkbClipGenerator::deactivate(const hkbContext& context)
{
    // Q14: The body runs inside a loop that runs once; its check before the first parameter read keeps the home
    // slots of this and context for the register saves (rbp, rdi), as in the game's frame.
    int once = 1;
    while (once--)
    {
        if (m_animationControl != nullptr && m_animationControl->m_animationBinding != nullptr)
        {
            deactivateInternal();

            m_echos.setSize(0);

            if (m_mapperData != nullptr)
            {
                m_mapperData->removeReference();
                m_mapperData = nullptr;
            }

            if (m_animationBindingIndex == -2)
            {
                m_animationControl->setAnimationBinding(nullptr);
                m_animationBindingIndex = -1;
            }
            else if (m_animationBindingIndex != -1)
            {
                m_animationControl = nullptr;
            }

            m_triggers = m_originalTriggers;
            m_originalTriggers = nullptr;
            m_binding = nullptr;

            if (ClipGeneratorDeactivateListenerStandin* listener = DAT_145b067d0)
            {
                listener->clipGeneratorDeactivated(this, context);
            }

            if (m_animationControl != nullptr)
            {
                m_animationControl->setAnimationBinding(nullptr);
            }

            if (unk30 == 8)
            {
                IAnimationClipLoaderSingleton* loader = DAT_145b06900;
                if (loader != nullptr)
                {
                    loader->deactivateDynamicClip(context, *this);
                }
            }
        }
    }
}
}   // namespace f4m_1418ab260

// @f4 0x1418ab4f0
namespace f4m_1418ab4f0 {
class hkaSkeleton : public hkReferencedObject
{
};

class hkaAnimation : public hkReferencedObject
{
public:
    char m_pad[0x4];
    float m_duration;
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    char m_pad0[0x8];
    hkaAnimation* m_animation;
    hkArray<hkInt16> m_transformTrackToBoneIndices;
    hkArray<hkInt16> m_floatTrackToFloatSlotIndices;
    hkArray<hkInt16> m_partitionIndices;
};

class hkaDefaultAnimationControl : public hkReferencedObject
{
public:
    char m_pad[0x28];
    hkaAnimationBinding* m_binding;
};

class hkaPartitionedAnimationUtility
{
public:
    static bool hasValidPartitions(const hkaAnimationBinding& binding, const hkaSkeleton& skeleton);
};

class hkbCharacterSetup
{
public:
    char m_pad[0x20];
    hkaSkeleton* m_animationSkeleton;
};

class hkbCharacter
{
public:
    char m_pad[0x78];
    hkbCharacterSetup* m_setup;
};

class hkbGeneratorPartitionInfo
{
public:
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

extern const char DAT_142dce500[];
extern const char DAT_142dce528[];
extern const char DAT_142dce540[];
extern const char DAT_142dce570[];
extern const char DAT_142dce5b8[];
extern const char DAT_142dce5f8[];

class hkbClipGenerator
{
public:
    bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
    char m_pad0[0x50];
    hkbGeneratorPartitionInfo m_partitionInfo;
    char m_pad1[0xa0 - 0x50 - sizeof(hkbGeneratorPartitionInfo)];
    hkUint32 m_userPartitionMask;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    char m_pad2[0xbc - 0xac];
    hkInt16 m_animationBindingIndex;
    hkInt8 m_mode;
    char m_pad3[0xd0 - 0xbf];
    hkaDefaultAnimationControl* m_animationControl;
};

// src: PC_PDB_2019 0x1418ab4f0
bool hkbClipGenerator::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    if (m_animationControl == 0 && m_animationBindingIndex == -1)
    {
        errorString = DAT_142dce500;
        return false;
    }

    if ((unsigned char)m_mode <= 4)
    {
    if (m_animationControl != 0)
    {
        const hkaAnimationBinding* binding = m_animationControl->m_binding;
        if (binding != 0)
        {
            if (binding->m_partitionIndices.getSize() > 0)
            {
                int mask = m_userPartitionMask;
                if (mask != 0)
                {
                    for (hkInt16 i = 0; i < 32; i++)
                    {
                        if ((mask & 1) && m_partitionInfo.m_numMaxPartitions > 0)
                        {
                            const long long bit = i;
                            if (!((m_partitionInfo.m_partitionMask[bit >> 5] >> ((int)bit & 31)) & 1))
                            {
                                errorString = DAT_142dce540;
                                return false;
                            }
                        }
                        mask >>= 1;
                    }
                }

                const int count = binding->m_transformTrackToBoneIndices.getSize();
                for (int i = 0; i < count; i++)
                {
                    if (i != binding->m_transformTrackToBoneIndices[i])
                    {
                        errorString = DAT_142dce570;
                        return false;
                    }
                }

                if (character != 0 && character->m_setup != 0 && character->m_setup->m_animationSkeleton != 0)
                {
                    if (!hkaPartitionedAnimationUtility::hasValidPartitions(*binding, *character->m_setup->m_animationSkeleton))
                    {
                        errorString = DAT_142dce5b8;
                        return false;
                    }
                }
            }

            if (!(binding->m_animation->m_duration - (m_cropStartAmountLocalTime + m_cropEndAmountLocalTime) > 0.0f))
            {
                errorString = DAT_142dce5f8;
                return false;
            }
        }
    }
    return true;
    }

    errorString = DAT_142dce528;
    return false;
}
}   // namespace f4m_1418ab4f0

// @f4 0x1418ab6a0
namespace f4m_1418ab6a0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1418aa530(uint64_t, uint64_t);

void FUN_1418ab6a0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x160));
  if (value1 == 0) {
    return;
  }
  FUN_1418aa530((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_1418ab6a0

// @f4 0x1418abdc0
namespace f4m_1418abdc0 {
class hkaAnimation : public hkReferencedObject
{
public:
    int m_type;          // 0x10
    hkReal m_duration;   // 0x14
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    hkStringPtr m_originalSkeletonName;   // 0x10
    hkRefPtr<hkaAnimation> m_animation;   // 0x18
};

class hkaDefaultAnimationControl : public hkReferencedObject
{
public:
    hkReal m_localTime;                                 // 0x10
    hkReal m_weight;                                    // 0x14
    hkArray<hkUint8> m_transformTrackWeights;           // 0x18
    hkArray<hkUint8> m_floatTrackWeights;               // 0x28
    hkRefPtr<const hkaAnimationBinding> m_binding;      // 0x38
    hkUint64 unk40;                                     // 0x40
    hkUint64 unk48;                                     // 0x48
    hkUint64 unk50;                                     // 0x50
    hkUint64 unk58;                                     // 0x58
    hkUint64 unk60;                                     // 0x60
    hkUint64 unk68;                                     // 0x68
    hkUint64 unk70;                                     // 0x70
    hkUint64 unk78;                                     // 0x78
    hkUint64 unk80;                                     // 0x80
    hkUint64 unk88;                                     // 0x88
    hkUint64 unk90;                                     // 0x90
    hkUint32 unk98;                                     // 0x98
    hkReal m_cropStartAmountLocalTime;                  // 0x9c
    hkReal m_cropEndAmountLocalTime;                    // 0xa0

    __forceinline const hkaAnimationBinding* getAnimationBinding() const
    {
        return m_binding;
    }

    __forceinline hkReal getLocalTime() const
    {
        return m_localTime;
    }

    __forceinline void setLocalTime(hkReal t)
    {
        m_localTime = t;
    }

    __forceinline hkReal getCropStartAmountLocalTime() const
    {
        return m_cropStartAmountLocalTime;
    }

    __forceinline void setCropStartAmountLocalTime(hkReal cropStartAmountLocalTime)
    {
        m_cropStartAmountLocalTime = cropStartAmountLocalTime;
        if (m_localTime < m_cropStartAmountLocalTime)
        {
            m_localTime = m_cropStartAmountLocalTime;
        }
    }

    __forceinline void setCropEndAmountLocalTime(hkReal cropEndAmountLocalTime)
    {
        if (m_binding != 0 && m_binding->m_animation != 0)
        {
            m_cropEndAmountLocalTime = cropEndAmountLocalTime;
            m_localTime = hkMath::min2(m_localTime, m_binding->m_animation->m_duration - m_cropEndAmountLocalTime);
        }
    }
};

class hkbClipTriggerArray;
class hkaDefaultAnimationControlMapperData;

class hkbClipGenerator : public hkReferencedObject
{
public:
    enum PlaybackMode
    {
        MODE_SINGLE_PLAY = 0,
        MODE_LOOPING = 1,
        MODE_USER_CONTROLLED = 2,
        MODE_PING_PONG = 3
    };

    enum ClipFlags
    {
        FLAG_CONTINUE_MOTION_AT_END = 1,
        FLAG_SYNC_HALF_CYCLE_IN_PING_PONG_MODE = 2
    };

    virtual void setLocalTime(const hkbContext& context, hkReal seconds);
    hkReal getDurationLocalTime() const;

private:
    hkReal computeSpeed() const;
    hkReal computeStartTime() const;

public:
    hkUint64 unk10;                                             // 0x10 (hkbBindable / hkbNode / hkbGenerator base)
    hkUint64 unk18;                                             // 0x18
    hkUint64 unk20;                                             // 0x20
    hkUint64 unk28;                                             // 0x28
    hkUint64 unk30;                                             // 0x30
    hkUint64 unk38;                                             // 0x38
    hkUint64 unk40;                                             // 0x40
    hkUint64 unk48;                                             // 0x48
    hkUint64 unk50;                                             // 0x50
    hkUint64 unk58;                                             // 0x58
    hkUint64 unk60;                                             // 0x60
    hkUint64 unk68;                                             // 0x68
    hkUint64 unk70;                                             // 0x70
    hkUint64 unk78;                                             // 0x78
    hkUint64 unk80;                                             // 0x80
    hkStringPtr m_animationBundleName;                          // 0x88
    hkStringPtr m_animationName;                                // 0x90
    hkRefPtr<hkbClipTriggerArray> m_triggers;                   // 0x98
    hkUint32 m_userPartitionMask;                               // 0xa0
    hkReal m_cropStartAmountLocalTime;                          // 0xa4
    hkReal m_cropEndAmountLocalTime;                            // 0xa8
    hkReal m_startTime;                                         // 0xac
    hkReal m_playbackSpeed;                                     // 0xb0
    hkReal m_enforcedDuration;                                  // 0xb4
    hkReal m_userControlledTimeFraction;                        // 0xb8
    hkInt16 m_animationBindingIndex;                            // 0xbc
    hkEnum<PlaybackMode, hkInt8> m_mode;                        // 0xbe
    hkInt8 m_flags;                                             // 0xbf
    hkArray<hkUint8> m_animDatas;                               // 0xc0
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;    // 0xd0
    hkRefPtr<hkbClipTriggerArray> m_originalTriggers;           // 0xd8
    hkaDefaultAnimationControlMapperData* m_mapperData;         // 0xe0
    hkaAnimationBinding* m_binding;                             // 0xe8
    int m_numAnimationTracks;                                   // 0xf0
    hkQsTransformf m_extractedMotion;                           // 0x100
    hkArray<hkUint8> m_echos;                                   // 0x130
    hkReal m_localTime;                                         // 0x140
    hkReal m_time;                                              // 0x144
    hkReal m_previousUserControlledTimeFraction;                // 0x148
    int m_bufferSize;                                           // 0x14c
    hkBool m_atEnd;                                             // 0x150
    hkBool m_ignoreStartTime;                                   // 0x151
    hkBool m_pingPongBackward;                                  // 0x152
};

// src: PC_PDB_2019 0x1418abdc0
void hkbClipGenerator::setLocalTime(const hkbContext& context, hkReal seconds)
{
    // Q14: Guard entry with a folded hkBool check so parameter home slots stay reserved during temp
    // packing, placing rdi in [rsp+0x60] and the min2/max2 temps in [rsp+0x78] and [rsp+0x20].
    if (hkBool(false))
        return;

    if (m_animationControl != 0 && m_animationControl->getAnimationBinding() != 0)
    {
        m_animationControl->setCropStartAmountLocalTime(m_cropStartAmountLocalTime);
        m_animationControl->setCropEndAmountLocalTime(m_cropEndAmountLocalTime);

        hkReal localTime = hkMath::fabs(computeSpeed()) * seconds;
        localTime += computeStartTime();

        const bool pingPong = (m_mode == MODE_PING_PONG) && ((m_flags & FLAG_SYNC_HALF_CYCLE_IN_PING_PONG_MODE) == 0);
        m_pingPongBackward = false;

        hkReal duration = getDurationLocalTime();
        if (pingPong)
        {
            duration *= 2.0f;
        }

        if (localTime > duration)
        {
            localTime -= hkMath::floor(localTime / duration) * duration;
        }

        localTime = hkMath::max2(localTime, 0.0f);

        if (pingPong && localTime > duration * 0.5f)
        {
            m_pingPongBackward = true;
            localTime = duration - localTime;
        }

        if (m_playbackSpeed < 0.0f)
        {
            localTime = duration - localTime;
        }

        localTime += m_animationControl->getCropStartAmountLocalTime();
        m_localTime = localTime;
        m_animationControl->setLocalTime(localTime);
        m_ignoreStartTime = true;
    }
}
}   // namespace f4m_1418abdc0
