// src/f4staging/f4blk_141ec0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x141ecd550
namespace f4m_141ecd550 {
class hkbGeneratorSyncInfo {
public:
  hkbGeneratorSyncInfo() throw();
  static void *operator new(size_t n) throw() {
    return hkMemoryRouter::getInstance().heap().blockAlloc(int(n));
  }
  char m_syncPoints[0x80];
  float m_duration;
  float m_localTime;
  float m_playbackSpeed;
  char m_rest[0x1c];
};
class hkbGenerator {
public:
  virtual ~hkbGenerator();
  char m_nodeData[0x70];
  mutable hkbGeneratorSyncInfo *m_syncInfo;
};
struct hkaSkeleton {
  char m_head[0x28];
  hkArray<char> m_bones;
};
struct hkbCharacterSetupData {
  char pad0[0x34];
  short m_poseOffset;
};
struct hkbCharacterAnimInfo {
  char pad[0x20];
  hkaSkeleton *m_skeleton;
};
struct hkbCharacterData {
  char pad0[0x30];
  hkbCharacterSetupData **m_setup;
  char pad1[0x40];
  hkbCharacterAnimInfo *m_anim;
};
class hkbContext {
public:
  hkbCharacterData *m_character;
};
class hkbBlendingTransitionEffect {
public:
  void update(const hkbContext &context, float timestep,
              const hkbGenerator *generator);
  char m_pad[0x120];
  hkArray<hkQsTransformf> m_characterPoseAtBeginningOfTransition;
  float m_timeRemaining;
  float m_timeInTransition;
  hkBool m_applySelfTransition;
  hkBool m_initializeCharacterPose;
};

// src: PC_PDB_2019 0x141ecd550
void hkbBlendingTransitionEffect::update(const hkbContext &context,
                                         float timestep,
                                         const hkbGenerator *generator) {
  if (!generator->m_syncInfo) {
    generator->m_syncInfo = new hkbGeneratorSyncInfo();
  }
  hkbGeneratorSyncInfo &sync = *generator->m_syncInfo;
  sync.m_localTime += timestep;
  if (sync.m_duration != 0.0f && sync.m_localTime > sync.m_duration) {
    sync.m_localTime -=
        static_cast<float>(static_cast<int>(sync.m_localTime / sync.m_duration)) *
        sync.m_duration;
  }
  m_timeInTransition += timestep;
  m_timeRemaining -= timestep;
  if (m_initializeCharacterPose && m_characterPoseAtBeginningOfTransition.getSize() == 0) {
    int numBones = context.m_character->m_anim->m_skeleton->m_bones.getSize();
    m_characterPoseAtBeginningOfTransition.reserveExactly(numBones);
    m_characterPoseAtBeginningOfTransition.append(
        reinterpret_cast<const hkQsTransformf *>(
            reinterpret_cast<const char *>(*context.m_character->m_setup) +
            (*context.m_character->m_setup)->m_poseOffset),
        numBones);
  }
}
}   // namespace f4m_141ecd550

// @f4 0x141ecd6b0
namespace f4m_141ecd6b0 {
class hkbGeneratorSyncInfo {
public:
    unsigned char m_syncPoints[128];
    float m_duration;
    float m_localTime;
    float m_playbackSpeed;
    char m_numSyncPoints;
    bool m_isCyclic;
    bool m_isMirrored;
    bool m_isAdditive;
    unsigned char m_activeInterval[20];
    float m_nativePlaybackSpeed;
};

class hkbBlendingTransitionEffect {
public:
    enum EndMode {
        END_MODE_NONE = 0,
        END_MODE_TRANSITION_UNTIL_END_OF_FROM_GENERATOR = 1,
        END_MODE_CAP_DURATION_AT_END_OF_FROM_GENERATOR = 2,
    };

    unsigned char pad00[0xb2];
    signed char m_endMode;
    unsigned char padB3[0x130 - 0xb3];
    float m_timeRemaining;
    float m_timeInTransition;

protected:
    void updateTimeRemaining(float transitionDuration, const hkbGeneratorSyncInfo& syncInfo);
};

static inline float hkMathMin2(float a, float b) {
    return _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&a), _mm_load_ss(&b)));
}

// src: PC_PDB_2019 0x141ecd6b0
void hkbBlendingTransitionEffect::updateTimeRemaining(float transitionDuration, const hkbGeneratorSyncInfo& syncInfo) {
    switch (m_endMode) {
    case END_MODE_NONE:
        m_timeRemaining = transitionDuration - m_timeInTransition;
        break;
    case END_MODE_TRANSITION_UNTIL_END_OF_FROM_GENERATOR:
        if (syncInfo.m_duration != 0.0f) {
            m_timeRemaining = syncInfo.m_duration - syncInfo.m_localTime;
        } else {
            m_timeRemaining = 0.0f;
        }
        break;
    case END_MODE_CAP_DURATION_AT_END_OF_FROM_GENERATOR:
        if (syncInfo.m_duration != 0.0f) {
            m_timeRemaining = transitionDuration - m_timeInTransition;
            m_timeRemaining = hkMathMin2(m_timeRemaining, syncInfo.m_duration - syncInfo.m_localTime);
        } else {
            m_timeRemaining = 0.0f;
        }
        break;
    default:
        break;
    }
}
}   // namespace f4m_141ecd6b0

// @f4 0x141ecd770
namespace f4m_141ecd770 {
// src: PC_PDB_2019 0x141ecd770
struct hkbGeneratorSyncInfo_141ecd770
{
    char pad[0x80];
    float m_duration; // +0x80
};

class hkbNode
{
public:
    char pad[0x43];
    unsigned char m_cloneState;        // +0x43
    char pad44[0x34];
    hkbGeneratorSyncInfo_141ecd770* m_syncInfo; // +0x78
    bool isClone() const { return m_cloneState >= 0x30 && m_cloneState <= 0x3f; }
};

class hkbBehaviorGraph
{
public:
    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;
    hkbNode* getClone(hkbNode* node) const { return !node->isClone() ? getNodeClone(node) : node; }
};

class hkbTransitionEffect
{
public:
    virtual ~hkbTransitionEffect();
};

class hkbBlendingTransitionEffect : public hkbTransitionEffect
{
public:
    char pad08[0x90];
    hkbNode* m_fromGenerator; // +0x98
    hkbNode* m_toGenerator;   // +0xa0
protected:
    virtual bool isSyncable(hkbBehaviorGraph& behaviorGraph);
};

bool hkbBlendingTransitionEffect::isSyncable(hkbBehaviorGraph& behaviorGraph)
{
    hkbGeneratorSyncInfo_141ecd770* fromSync;
    if (m_fromGenerator->isClone())
        fromSync = m_fromGenerator->m_syncInfo;
    else
        fromSync = behaviorGraph.getNodeClone(m_fromGenerator)->m_syncInfo;
    hkbGeneratorSyncInfo_141ecd770* toSync;
    if (m_toGenerator->isClone())
        toSync = m_toGenerator->m_syncInfo;
    else
        toSync = behaviorGraph.getNodeClone(m_toGenerator)->m_syncInfo;
    return fromSync->m_duration != 0.0f && toSync->m_duration != 0.0f;
}
}   // namespace f4m_141ecd770

// @f4 0x141ecd810
namespace f4m_141ecd810 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkbBlendingTransitionEffect
{
    uint8_t unknown000[0x134];
    float timeInTransition;
};

bool FUN_141ecd810(const hkbBlendingTransitionEffect* object)
{
    return object->timeInTransition == 0.0f;
}
}   // namespace f4m_141ecd810
