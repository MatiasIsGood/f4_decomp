// src/f4staging/f4blk_140630000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140637140
namespace f4m_140637140 {
extern uint64_t DAT_1459db768;
extern uint32_t DAT_1459db778;
extern float DAT_1459db780;
extern float DAT_1459db784;
extern float DAT_1459db788;
extern float DAT_1459db790;
extern float DAT_1459db794;
extern float DAT_1459db798;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void FUN_140639000(uint64_t, uint32_t);
void FUN_141b111f0(uint64_t);

void FUN_140637140(int64_t argument1)

{
  uint32_t value1;
  
  *(uint64_t *)(argument1 + 0x30) = 0;
  value1 = 0;
  do {
    FUN_140639000((uint64_t)(argument1),(uint32_t)(value1));
    value1 = value1 + 1;
  } while (value1 < 6);
  DAT_1459db780 = DAT_145c08da0;
  DAT_1459db784 = DAT_145c08da4;
  DAT_1459db788 = DAT_145c08da8;
  DAT_1459db790 = DAT_145c08da0;
  DAT_1459db794 = DAT_145c08da4;
  DAT_1459db798 = DAT_145c08da8;
  if (DAT_1459db768 != 0) {
    FUN_141b111f0((uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1459db768)));
    DAT_1459db778 = 0;
  }
  return;
}
}   // namespace f4m_140637140

// @f4 0x1406371f0
namespace f4m_1406371f0 {
// addr: 0x1406371f0
// src: reasoned, PC_PDB_2019 0x1406371f0 (LoadedAreaBound::InitSDM, local shapeBuildConfig)

extern __declspec(thread) int DAT_146a8c9c0;

struct MemContextScope_1406371f0
{
    int saved;
    MemContextScope_1406371f0(int ctx) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~MemContextScope_1406371f0() throw() { DAT_146a8c9c0 = saved; }
};

struct hkVector4f_1406371f0
{
    float v[4];
};

struct hkReferencedObject_1406371f0
{
    virtual void unk00() throw();
    virtual void unk08() throw();
    virtual void unk10() throw();
    virtual void deleteThis() throw();

    union
    {
        struct
        {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
        volatile long m_raw;
    };

    void removeReference() throw()
    {
        if (m_memSize == 0)
            return;
        long count;
        long next;
        do
        {
            count = m_raw;
            next = (((count - 1) ^ count) & 0xFFFF) ^ count;
        } while (_InterlockedCompareExchange(&m_raw, next, count) != count);
        if ((uint16_t)next == 0)
            deleteThis();
    }
};

struct hknpConvexShape_1406371f0 : hkReferencedObject_1406371f0
{
};

struct BuildConfig_1406371f0
{
    char pad00[0xc];
    bool m_buildFaces;
    bool m_buildMassProperties;
    char pad0e[0x32];
};

// hknpConvexShape::BuildConfig constructor
BuildConfig_1406371f0* FUN_14164d0f0(BuildConfig_1406371f0* config) throw();
// hknpConvexShape::createFromHalfExtents
hknpConvexShape_1406371f0* FUN_14164de00(const hkVector4f_1406371f0& halfExtents, float radius, const BuildConfig_1406371f0& config) throw();

struct hkRefPtr_1406371f0
{
    hknpConvexShape_1406371f0* m_pntr;

    void operator=(hknpConvexShape_1406371f0* e) throw()
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
};

extern const float DAT_142c4b198;
extern hkVector4f_1406371f0 DAT_143828480;
extern hkRefPtr_1406371f0 DAT_1459db760;

struct LoadedAreaBound_1406371f0
{
    static void FUN_1406371f0();
};

void LoadedAreaBound_1406371f0::FUN_1406371f0()
{
    MemContextScope_1406371f0 scope(0x32);
    BuildConfig_1406371f0 shapeBuildConfig;
    FUN_14164d0f0(&shapeBuildConfig);
    shapeBuildConfig.m_buildFaces = true;
    shapeBuildConfig.m_buildMassProperties = false;
    DAT_1459db760 = FUN_14164de00(DAT_143828480, DAT_142c4b198, shapeBuildConfig);
}
}   // namespace f4m_1406371f0

// @f4 0x140637b80
namespace f4m_140637b80 {
struct ResolvedSource {
    char pad0[0x60];
    void* target;
};

struct DeferredTargetLink {
    char pad0[0x10];
    char payload[0x20];
    void* sourceKey;
    void* target;
};

ResolvedSource* FUN_1403b49a0(void* key);
void FUN_140637bd0(DeferredTargetLink* link, void* payload);

// Resolves the target on first use and applies the payload to it
// src: reasoned name
void FUN_140637b80(DeferredTargetLink* link)
{
    if (!link->target) {
        ResolvedSource* source = FUN_1403b49a0(link->sourceKey);
        link->target = source ? source->target : 0;
    }
    if (link->target) {
        FUN_140637bd0(link, link->payload);
    }
}
}   // namespace f4m_140637b80
