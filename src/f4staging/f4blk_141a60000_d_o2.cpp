// src/f4staging/f4blk_141a60000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141a6dfc0
namespace f4m_141a6dfc0 {
extern uint32_t DAT_145b02f18;
extern const char DAT_142e00118[];
extern const char DAT_142c630d0[];
extern void* DAT_142c175d0;

struct hknpBodyId
{
    uint32_t m_value;
};

struct hknpWorld
{
    uint8_t pad0[0x38];
    void* m_solver;
};

struct hknpCharacterProxyInternals
{
    uint8_t pad0[1];
};

struct ProfileScope_141a6dfc0
{
    const char* m_name;
    uint32_t m_ticks;
    uint8_t pad0c[4];
};

struct ProfileContext_141a6dfc0
{
    uint8_t pad0[8];
    ProfileScope_141a6dfc0* m_current;
    uint8_t pad10[8];
    ProfileScope_141a6dfc0* m_end;
};

struct ObjectInteraction_141a6dfc0
{
    hknpBodyId m_bodyId;
    uint8_t pad04[0xc];
    hkVector4f m_impulse;
    hkVector4f m_position;
};

struct hkArrayBaseObjectInteraction
{
    ObjectInteraction_141a6dfc0* m_data;
    int32_t m_count;
    int32_t m_capacity;
};

struct hkArrayObjectInteraction
{
    hkArrayBaseObjectInteraction m_base;
};

void FUN_1414b40e0(hknpWorld* world, hknpBodyId bodyId, const hkVector4f& impulse, const hkVector4f& position);
hknpCharacterProxyInternals* FUN_141a6e260(hknpCharacterProxyInternals* proxy);
void FUN_141a6ebe0(hknpCharacterProxyInternals* internals);

class hknpCharacterProxy
{
public:
    void applyDeferredUpdates(const hkArrayObjectInteraction& objectInteractions);

    uint8_t pad0[0x38];
    hknpWorld* m_world;
};

static inline void* TlsGetValue_141a6dfc0(uint32_t index)
{
    return ((void* (__stdcall *)(uint32_t))DAT_142c175d0)(index);
}

static inline void PushScope_141a6dfc0(ProfileContext_141a6dfc0* context, const char* name)
{
    ProfileScope_141a6dfc0* scope = context->m_current;
    if (scope < context->m_end)
    {
        scope->m_name = name;
        uint64_t ticks = __rdtsc();
        scope->m_ticks = (uint32_t)ticks;
        context->m_current = scope + 1;
    }
}

// src: PC_PDB_2019 0x141a6dfc0
void hknpCharacterProxy::applyDeferredUpdates(const hkArrayObjectInteraction& objectInteractions)
{
    ProfileContext_141a6dfc0* context = (ProfileContext_141a6dfc0*)TlsGetValue_141a6dfc0(DAT_145b02f18);
    PushScope_141a6dfc0(context, DAT_142e00118);

    for (int32_t index = 0; index < objectInteractions.m_base.m_count; ++index)
    {
        ObjectInteraction_141a6dfc0* interaction = &objectInteractions.m_base.m_data[index];
        FUN_1414b40e0(m_world, interaction->m_bodyId, interaction->m_impulse, interaction->m_position);
    }

    hknpCharacterProxyInternals* internals = FUN_141a6e260((hknpCharacterProxyInternals*)this);
    FUN_141a6ebe0(internals);

    context = (ProfileContext_141a6dfc0*)TlsGetValue_141a6dfc0(DAT_145b02f18);
    PushScope_141a6dfc0(context, DAT_142c630d0);
}
}   // namespace f4m_141a6dfc0
