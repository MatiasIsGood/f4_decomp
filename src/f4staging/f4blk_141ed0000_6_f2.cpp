// src/f4staging/f4blk_141ed0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141ed6bb0
namespace f4m_141ed6bb0 {
struct hkbGeneratorSyncInfo
{
    char pad00[0x80];
    float m_syncSpeed;      // 0x80
};

// src: RTTI
class hkbNode
{
public:
    virtual ~hkbNode();
    char pad08[0x43 - 0x8];
    uint8_t m_type;                     // 0x43
    char pad44[0x78 - 0x44];
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
};

// src: RTTI
class hkbBehaviorGraph
{
public:
    hkbNode* getNodeClone(hkbNode* apNode) const throw();
};

class hkbTransitionEffect : public hkbNode
{
public:
    virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5();
    virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10();
    virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20();
    virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25();
    virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29(); virtual void vf30();
    virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34();
    virtual bool isSyncable(hkbBehaviorGraph& behaviorGraph);   // slot 35

    char pad80[0x98 - 0x80];
    hkbNode* m_fromGenerator;           // 0x98
    hkbNode* m_toGenerator;             // 0xa0
    char pada8[0x1c0 - 0xa8];
    float m_toGeneratorDuration;        // 0x1c0
    char pad1c4[0x2a4 - 0x1c4];
    bool m_isFromGeneratorActive;       // 0x2a4
};

// src: RTTI
class hkbExtrapolatingTransitionEffect : public hkbTransitionEffect
{
public:
    virtual bool isSyncable(hkbBehaviorGraph& behaviorGraph);
};

static inline bool HasSyncSpeed(hkbNode* node, hkbBehaviorGraph& graph)
{
    hkbGeneratorSyncInfo* info = (uint8_t)(node->m_type - 0x30) <= 0xf ? node->m_syncInfo : graph.getNodeClone(node)->m_syncInfo;
    return info->m_syncSpeed != 0.0f;
}

// src: PC_PDB_2019 0x141ed6bb0
bool hkbExtrapolatingTransitionEffect::isSyncable(hkbBehaviorGraph& behaviorGraph)
{
    if (m_isFromGeneratorActive)
        return HasSyncSpeed(m_fromGenerator, behaviorGraph);
    return m_toGeneratorDuration != 0.0f && HasSyncSpeed(m_toGenerator, behaviorGraph);
}
}   // namespace f4m_141ed6bb0

// @f4 0x141ed6c60
namespace f4m_141ed6c60 {
uint8_t FUN_141ed6c60(int64_t argument1)
{
  if (((*(float *)(argument1 + 0x134) == 0.0) || (*(int *)(argument1 + 0x288) == 0)) &&
     (*(char *)(argument1 + 0x2a4) == '\0')) {
    return 1;
  }
  return 0;
}
}   // namespace f4m_141ed6c60

// @f4 0x141ed6c90
namespace f4m_141ed6c90 {
uint8_t FUN_141ed6c90(int64_t argument1)
{
  if (((*(char *)(argument1 + 0x2a4) == '\0') && (*(float *)(argument1 + 0x134) != 0.0)) &&
     (*(int *)(argument1 + 0x288) != 0)) {
    return 0;
  }
  return 1;
}
}   // namespace f4m_141ed6c90
