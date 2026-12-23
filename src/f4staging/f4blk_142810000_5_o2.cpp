// src/f4staging/f4blk_142810000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x142815f20
namespace f4m_142815f20 {
struct BSLight;

// One step of the fade list: the light to process, followed by the engine's
// bookkeeping dword pair. Entries are walked in 16-byte steps and the walk
// stops at the first entry whose light is null.
struct FadeEntry
{
    BSLight* light;
    uint64_t unk08;
};

// The fading owner. flags at 0x108, spin lock at 0x140.
struct FadeOwner
{
    uint8_t pad000[0x108];
    uint64_t flags;
    uint8_t pad110[0x30];
    BSSpinLock lock;
};

void FUN_1428b9c00(BSSpinLock* lock);
void FUN_1428b9c10(BSSpinLock* lock, FadeOwner* owner);
bool FUN_14286e560();
bool FUN_14286e570();
void FUN_14286e960(BSLight* light, FadeOwner* owner);
void FUN_14286e9b0(FadeOwner* owner);
// FUN_14285b860 = BSLight::AddFadeNodeLocked
void FUN_14285b860(BSLight* light, FadeOwner* owner);

bool FUN_142815f20(FadeOwner* self, FadeEntry* entries)
{
    FUN_1428b9c00(&self->lock);

    FadeEntry* entry = entries;
    BSLight* light = entry->light;
    while (light)
    {
        if (FUN_14286e560() && FUN_14286e570())
            FUN_14286e960(light, self);
        else
            FUN_14285b860(light, self);

        ++entry;
        light = entry->light;
    }

    if (FUN_14286e560() && FUN_14286e570())
        FUN_14286e9b0(self);
    else
        FUN_1428b9c10(&self->lock, self);

    self->flags |= 0x40000000;
    return true;
}
}   // namespace f4m_142815f20

// @f4 0x142815fe0
namespace f4m_142815fe0 {
struct BSLight;

// One step of the fade list: the light to process, followed by the engine's
// bookkeeping dword pair. Entries are walked in 16-byte steps and the walk
// stops at the first entry whose light is null.
struct FadeEntry
{
    BSLight* light;
    uint64_t unk08;
};

// The fading owner. flags at 0x108, spin lock at 0x140.
struct FadeOwner
{
    uint8_t pad000[0x108];
    uint64_t flags;
    uint8_t pad110[0x30];
    BSSpinLock lock;
};

void FUN_1428b9c00(BSSpinLock* lock);
void FUN_1428b9c10(BSSpinLock* lock, FadeOwner* owner);
bool FUN_14286e560();
bool FUN_14286e570();
void FUN_14286e960(BSLight* light, FadeOwner* owner);
void FUN_14286e9b0(FadeOwner* owner);
// FUN_14285b6b0 = BSLight::AddFadeNodeLocked
void FUN_14285b6b0(BSLight* light, FadeOwner* owner);

bool FUN_142815fe0(FadeOwner* self, FadeEntry* entries)
{
    FUN_1428b9c00(&self->lock);

    FadeEntry* entry = entries;
    BSLight* light = entry->light;
    while (light)
    {
        if (FUN_14286e560() && FUN_14286e570())
            FUN_14286e960(light, self);
        else
            FUN_14285b6b0(light, self);

        ++entry;
        light = entry->light;
    }

    if (FUN_14286e560() && FUN_14286e570())
        FUN_14286e9b0(self);
    else
        FUN_1428b9c10(&self->lock, self);

    self->flags |= 0x40000000;
    return true;
}

}   // namespace f4m_142815fe0
