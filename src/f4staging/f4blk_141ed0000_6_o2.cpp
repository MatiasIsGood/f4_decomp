// src/f4staging/f4blk_141ed0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ed6af0
namespace f4m_141ed6af0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x47];
    void* m98; // +0x98
    void* ma0; // +0xa0
    uint8_t pada8[0x140];
    unsigned char m1e8; // +0x1e8
    uint8_t pad1e9[0x9f];
    int m288; // +0x288
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x78];
    Object4* m78; // +0x78
};

struct Object4
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void FUN_141872920(void*, void*, void*);
void FUN_1418a4ec0(void*, void*, void*);

void FUN_141ed6af0(Object* apArg1, void* apArg2, Object2* apArg3)
{
    FUN_1418a4ec0(apArg1, apArg2, apArg3);
    if (apArg1->m98 != apArg1->ma0)
    {
        if (apArg1->m288 > 0)
        {
            FUN_141872920(&apArg1->m50, apArg3->m0->m78->m20, &apArg1->m1e8);
        }
    }
}
}   // namespace f4m_141ed6af0

// @f4 0x141ed6b50
namespace f4m_141ed6b50 {
struct Object;

struct Object
{
    uint8_t pad0[0x2a4];
    unsigned char m2a4; // +0x2a4
};


bool FUN_141ed6b50(Object* apArg1)
{
    return (apArg1->m2a4 != 0);
}
}   // namespace f4m_141ed6b50

// @f4 0x141ed6b70
namespace f4m_141ed6b70 {
// addr: 0x141ed6b70
// src: reasoned

struct Effect_141ed6b70
{
    uint8_t unk000[0x98];
    void* boundObject98;
    void* boundObjectA0;
    uint8_t unkA8[0x130 - 0xA8];
    float unk130;
    float unk134;
    uint8_t unk138[0x2A4 - 0x138];
    uint8_t flag2A4;
};

bool FUN_141ed6b70(Effect_141ed6b70* effect)
{
    if (effect->unk134 <= 0.0f)
        goto LABEL_FALSE;
    if (effect->boundObject98 != effect->boundObjectA0)
    {
        if (!(effect->unk130 <= 0.0f))
            goto LABEL_FALSE;
        if (effect->flag2A4 != 0)
            goto LABEL_FALSE;
    }
    return true;

LABEL_FALSE:
    return false;
}
}   // namespace f4m_141ed6b70

// @f4 0x141ed6cc0
namespace f4m_141ed6cc0 {
// src: PC_PDB_2019 0x141ed6cc0

namespace hkString {
void memCpy(void* dst, const void* value, int count);
}

struct hkbGeneratorSyncInfo {
    char m_storage[168];
};

class hkbNode;

class hkbBehaviorGraph {
public:
    hkbNode* getNodeClone(hkbNode* node) const;
};

class hkbNode {
    char m_pad[0x43];
public:
    char m_tag;
    char m_pad2[0x34];
    hkbGeneratorSyncInfo* m_syncInfo;
};

class hkbExtrapolatingTransitionEffect {
    char m_padBeforeFromGenerator[0x98 - 8];
    hkbNode* m_fromGenerator;
    char m_padBeforeSyncInfo[0x140 - 0xa0];
    hkbGeneratorSyncInfo m_fromGeneratorSyncInfo;
    char m_padBeforeActive[0x2a4 - 0x1e8];
    char m_isFromGeneratorActive;
    char m_padAfterActive[688 - 0x2a5];
protected:
    virtual hkbGeneratorSyncInfo const& getFromGeneratorSyncInfo(hkbBehaviorGraph& behaviorGraph);
};

// src: PC_PDB_2019 0x141ed6cc0
hkbGeneratorSyncInfo const& hkbExtrapolatingTransitionEffect::getFromGeneratorSyncInfo(hkbBehaviorGraph& behaviorGraph)
{
    if (m_isFromGeneratorActive != 0) {
        hkbNode* node = m_fromGenerator;
        unsigned char tag = static_cast<unsigned char>(node->m_tag - '0');
        hkbGeneratorSyncInfo* syncInfo;
        if (tag <= 15)
            syncInfo = node->m_syncInfo;
        else
            syncInfo = behaviorGraph.getNodeClone(node)->m_syncInfo;

        typedef void (*MemSetFn)(void*, const void*, int);
        ((MemSetFn)&hkString::memCpy)(&m_fromGeneratorSyncInfo, syncInfo, sizeof(m_fromGeneratorSyncInfo));
    }
    return m_fromGeneratorSyncInfo;
}
}   // namespace f4m_141ed6cc0

// @f4 0x141ed6d30
namespace f4m_141ed6d30 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    float ma8; // +0xa8
    uint8_t padac[0x1f4];
    float m2a0; // +0x2a0
    unsigned char m2a4; // +0x2a4
};


float FUN_141ed6d30(Object* apArg1)
{
    if (apArg1->m2a4 != 0)
    {
        return apArg1->ma8;
    }
    return apArg1->m2a0;
}
}   // namespace f4m_141ed6d30

// @f4 0x141ed6d50
namespace f4m_141ed6d50 {
// src: PC_PDB_2019 0x141ed6d50 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkVector4f
{
    hkVector4f() : unk00(_mm_setzero_ps()) {}

    __m128 unk00;   // 00
};

struct hkQuaternionf
{
    hkQuaternionf() : unk00(_mm_setzero_ps()) {}

    __m128 unk00;   // 00
};

struct hkVector4f_20
{
    hkVector4f_20() : unk00(_mm_setzero_ps()) {}

    __m128 unk00;   // 00
};

class hkQsTransformf
{
public:
    enum ZeroInitializer {};
    hkQsTransformf(hkQsTransformf::ZeroInitializer);

    hkVector4f m_translation;   // 00 hkVector4f
    hkQuaternionf m_rotation;   // 10 hkQuaternionf
    hkVector4f_20 m_scale;   // 20 hkVector4f
};

hkQsTransformf::hkQsTransformf(hkQsTransformf::ZeroInitializer __formal)
    : m_translation(), m_rotation(), m_scale()
{
}
}   // namespace f4m_141ed6d50

// @f4 0x141ed6d70
namespace f4m_141ed6d70 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141ed6d70(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ed6d70

// @f4 0x141ed6da0
namespace f4m_141ed6da0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ed75e0(uint64_t);

void FUN_141ed6da0(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x180));
  if (value1 == 0) {
    return;
  }
  FUN_141ed75e0((uint64_t)(value1));
  return;
}
}   // namespace f4m_141ed6da0

// @f4 0x141ed6de0
namespace f4m_141ed6de0 {
extern void FUN_1416550a0(void* dst, const void* src, int bytes);
struct hkbGeneratorSyncInfo {
    struct SyncPoint { int m_id; float m_time; };
    struct ActiveInterval { SyncPoint m_syncPoints[2]; float m_fraction; };
    SyncPoint m_syncPoints[16];
    float m_duration, m_localTime, m_playbackSpeed;
    char m_numSyncPoints;
    hkBool m_isCyclic, m_isMirrored, m_isAdditive;
    ActiveInterval m_activeInterval;
    float m_nativePlaybackSpeed;

    void copyFrom(const hkbGeneratorSyncInfo& from) {
        FUN_1416550a0(this, &from, sizeof(*this));
        m_isMirrored = false;
    }
};
struct hkbGeneratorPartitionInfo {
    unsigned m_boneMask[8], m_partitionMask;
    short m_numBones, m_numMaxPartitions;
};
class hkbExtrapolatingTransitionEffectInternalState : public hkReferencedObject {
public:
    hkbGeneratorSyncInfo m_fromGeneratorSyncInfo;
    hkbGeneratorPartitionInfo m_fromGeneratorPartitionInfo;
    hkQsTransformf m_worldFromModel, m_motion;
    hkArray<hkQsTransformf> m_pose, m_additivePose;
    hkArray<float> m_boneWeights;
    float m_toGeneratorDuration;
    hkBool m_isFromGeneratorActive, m_gotPose, m_gotAdditivePose;
};
class hkbExtrapolatingTransitionEffect : public hkReferencedObject {
public:
    char transitionState[304];
    hkbGeneratorSyncInfo m_fromGeneratorSyncInfo;
    hkbGeneratorPartitionInfo m_fromGeneratorPartitionInfo;
    hkQsTransformf m_worldFromModel, m_motion;
    hkArray<hkQsTransformf> m_pose, m_additivePose;
    hkArray<float> m_boneWeights;
    float m_toGeneratorDuration;
    hkBool m_isFromGeneratorActive, m_gotPose, m_gotAdditivePose;
    virtual void getInternalState(hkReferencedObject& internalStateOut) const;
    virtual void setInternalState(const hkReferencedObject& internalStateIn);
};

// src: PC_PDB_2019 0x141ed6de0
void hkbExtrapolatingTransitionEffect::getInternalState(hkReferencedObject& internalStateOut) const
{
    hkbExtrapolatingTransitionEffectInternalState& state = static_cast<hkbExtrapolatingTransitionEffectInternalState&>(internalStateOut);
    state.m_fromGeneratorSyncInfo.copyFrom(m_fromGeneratorSyncInfo);
    state.m_fromGeneratorPartitionInfo = m_fromGeneratorPartitionInfo;
    state.m_worldFromModel = m_worldFromModel;
    state.m_motion = m_motion;
    state.m_pose = m_pose;
    state.m_additivePose = m_additivePose;
    state.m_boneWeights = m_boneWeights;
    state.m_toGeneratorDuration = m_toGeneratorDuration;
    state.m_isFromGeneratorActive = m_isFromGeneratorActive;
    state.m_gotPose = m_gotPose;
    state.m_gotAdditivePose = m_gotAdditivePose;
}
}   // namespace f4m_141ed6de0
