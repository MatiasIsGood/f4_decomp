// src/f4staging/f4blk_140e70000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x140e7c040
namespace f4m_140e7c040 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    // The index of the first element equal to the item, or -1.
    uint32_t Find(const T& arItem) const
    {
        uint32_t uiIndex = static_cast<uint32_t>(-1);
        for (uint32_t i = 0; i < size && uiIndex == static_cast<uint32_t>(-1); ++i)
        {
            if (static_cast<const T*>(Allocator::data)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    // Removes elements by moving the last ones into their place (the order is not kept).
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }
};

// src: PC_PDB_2019 (CommandedActorData, 16 bytes: the commanded actor's handle first)
struct CommandedActorData
{
    uint32_t uiActorHandle;   // 0x00
    uint32_t uiPad04;
    void* pCommand;           // 0x08

    bool operator==(const CommandedActorData& arOther) const { return uiActorHandle == arOther.uiActorHandle; }
};

// src: PC_PDB_2019 (MiddleHighProcessData: its commanded actors at 0x108)
struct MiddleHighProcessData
{
    char cData00[0x108];
    BSTArray<CommandedActorData> CommandedActors;   // 0x108
};

// src: PC_PDB_2019 (AIProcess: the middle-high data at 0x08)
class AIProcess
{
private:
    void RemoveCommandedActor(CommandedActorData& arCommandedActorData);

    void* pCachedValues;                       // 0x00
    MiddleHighProcessData* pMiddleHigh;        // 0x08
};

// Removes the actor from the ones this process commands.
// src: PC_PDB_2019 0x140e7c040
void AIProcess::RemoveCommandedActor(CommandedActorData& arCommandedActorData)
{
    if (pMiddleHigh)
    {
        const uint32_t uiIndex = pMiddleHigh->CommandedActors.Find(arCommandedActorData);
        if (uiIndex < pMiddleHigh->CommandedActors.size)
            pMiddleHigh->CommandedActors.RemoveFast(uiIndex);
    }
}
}   // namespace f4m_140e7c040

// @f4 0x140e7c0e0
namespace f4m_140e7c0e0 {
extern "C" void FUN_140c4ede0(void* self, uint32_t flags);
extern "C" void FUN_140e7c040(void* self, void* arg);

extern "C" void FUN_140e7c0e0(void* self, void* arg)
{
    void* inner = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 8);
    if (inner != nullptr) {
        FUN_140c4ede0(inner, 0);
    }
    FUN_140e7c040(self, arg);
}
}   // namespace f4m_140e7c0e0

// @f4 0x140e7c950
namespace f4m_140e7c950 {
extern "C" void FUN_140e6fe70(void* self);
extern "C" void FUN_140e2a800(void* self, void* a, uint32_t b);

extern "C" void FUN_140e7c950(void* self, void* a)
{
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8) != nullptr
        && *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0xBC) == 0) {
        FUN_140e6fe70(self);
    }
    FUN_140e2a800(self, a, 1);
}
}   // namespace f4m_140e7c950

// @f4 0x140e7c9a0
namespace f4m_140e7c9a0 {
struct MiddleHighProcessData;
struct AnimGraphEventInterface;

struct MiddleHighProcessData
{
    uint8_t pad0[0x440];
    float fAnimGraphEventTimeout;
};

struct AnimGraphEventInterface
{
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
    virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34();
    virtual void vf35();
    virtual unsigned int vf36();
};

struct Actor
{
    uint8_t pad0[0x128];
    AnimGraphEventInterface animGraphEventInterface;
};

class AIProcess
{
public:
    uint8_t pad0[8];
    MiddleHighProcessData* pMiddleHigh;
};

extern "C" void FUN_140e0eaa0(Actor*, bool, bool, bool);
extern "C" void FUN_140e0faa0(Actor*);

// src: PC_PDB_2019 0x140e7c9a0  AIProcess::UpdateAnimGraphEventTimeout(Actor&, float)
void FUN_140e7c9a0(AIProcess* self, Actor& arActor, float afDeltaTime)
{
    Actor* actor = &arActor;
    AIProcess* process = self;
    MiddleHighProcessData* data = process->pMiddleHigh;
    if (data)
    {
        float timeout = data->fAnimGraphEventTimeout;
        if (timeout > 0.0f)
        {
            timeout -= afDeltaTime;
            if (!(timeout > 0.0f))
            {
                timeout = 0.0f;
                FUN_140e0faa0(actor);
                int index = (int)(actor->animGraphEventInterface.vf36() - 1);
                if ((unsigned int)index <= 7)
                {
                    switch (index)
                    {
                    case 0: FUN_140e0eaa0(actor, true, true, true); break;
                    case 1: FUN_140e0eaa0(actor, true, true, true); break;
                    case 2: break;
                    case 3: FUN_140e0eaa0(actor, true, true, true); break;
                    case 4: FUN_140e0eaa0(actor, true, true, true); break;
                    case 5: FUN_140e0eaa0(actor, true, true, true); break;
                    case 6: break;
                    case 7: FUN_140e0eaa0(actor, true, true, true); break;
                    }
                }
            }
            process->pMiddleHigh->fAnimGraphEventTimeout = timeout;
        }
    }
}
}   // namespace f4m_140e7c9a0

// @f4 0x140e7cdf0
namespace f4m_140e7cdf0 {
extern unsigned int DAT_145ac7994;
extern unsigned char DAT_145ac79a8;

enum WEAPON_CULL_TYPE {
    WEAPON_CULL_TYPE_REFCOUNT = 0
};

struct MiddleHighProcessData {
    unsigned char pad0[0x498];
    unsigned char ucWeaponCull;
};

class AIProcess {
    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;

    bool AreWeaponsCulled() const {
        return !pMiddleHigh || pMiddleHigh->ucWeaponCull > 0;
    }

    bool CullWeapons(WEAPON_CULL_TYPE aWeaponCullType);
};

// src: PC_PDB_2019 0x140e7cdf0
bool AIProcess::CullWeapons(WEAPON_CULL_TYPE aWeaponCullType) {
    bool bResult = !AreWeaponsCulled();
    if (pMiddleHigh) {
        if (aWeaponCullType == WEAPON_CULL_TYPE_REFCOUNT) {
            unsigned char count = pMiddleHigh->ucWeaponCull >> DAT_145ac7994;
            pMiddleHigh->ucWeaponCull = (unsigned char)((pMiddleHigh->ucWeaponCull & DAT_145ac79a8) | ((unsigned char)(count + 1) << DAT_145ac7994));
        } else {
            pMiddleHigh->ucWeaponCull |= (unsigned char)aWeaponCullType;
        }
        bResult &= (pMiddleHigh->ucWeaponCull > 0);
    }
    return bResult;
}
}   // namespace f4m_140e7cdf0

// @f4 0x140e7ce80
namespace f4m_140e7ce80 {
enum WEAPON_CULL_TYPE { kCountedCull = 0 };
extern unsigned int DAT_145ac7994;
extern uint8_t DAT_145ac79a8;

struct MiddleHighProcessData {
    uint8_t& WeaponCullCode()
    {
        return *(reinterpret_cast<uint8_t*>(this) + 0x498);
    }
};
class AIProcess {
public:
    bool WeaponsCulled() const { return !pMiddleHigh || pMiddleHigh->WeaponCullCode() > 0; }
private:
    bool UncullWeapons(WEAPON_CULL_TYPE type);
    class MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e7ce80
bool AIProcess::UncullWeapons(WEAPON_CULL_TYPE type)
{
    bool changed = WeaponsCulled();
    if (pMiddleHigh) {
        uint8_t& code = pMiddleHigh->WeaponCullCode();
        if (type == kCountedCull) {
            uint8_t count = code >> static_cast<uint8_t>(DAT_145ac7994);
            if (count > 0) {
                --count;
                code = (count << DAT_145ac7994) | (code & DAT_145ac79a8);
            }
        } else {
            code &= ~static_cast<uint8_t>(type);
        }
        changed &= pMiddleHigh->WeaponCullCode() == 0;
    }
    return changed;
}
}   // namespace f4m_140e7ce80

// @f4 0x140e7cf10
namespace f4m_140e7cf10 {
extern float DAT_1437951b8;

void FUN_140e7cf10(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x488);
    if (value2 <= 0) {
        return;
    }
    const float value3 = DAT_1437951b8;
    *reinterpret_cast<float*>(value1 + 0x454) = value3;
    return;
}
}   // namespace f4m_140e7cf10

// @f4 0x140e7cf40
namespace f4m_140e7cf40 {
struct MiddleHigh {
    uint8_t unk00[0x454];
    float timer454;
    uint8_t unk458[0x30];
    uint32_t unk488;
    uint8_t unk48c[0x29];
    uint8_t unk4b5;
};

struct AIProcess {
    uint8_t unk00[8];
    MiddleHigh* middleHigh;
};

struct Actor {
    uint8_t unk00[0x130];
    uint32_t flags130;
};

extern "C" void FUN_140e79ca0(AIProcess* self, uint32_t unk, Actor* actor);

// src: PC_PDB_2019 0x140e7cf40
void target_140e7cf40(AIProcess* self, Actor* actor, float dt) {
    MiddleHigh* mh = self->middleHigh;
    if (!mh || mh->unk488 <= 0) {
        return;
    }
    if ((actor->flags130 & 0x1c000) != 0) {
        return;
    }
    if (mh->unk4b5 != 0) {
        return;
    }
    mh->timer454 -= dt;
    if (self->middleHigh->timer454 <= 0.0f) {
        self->middleHigh->timer454 = 0.0f;
        FUN_140e79ca0(self, 0, actor);
    }
}
}   // namespace f4m_140e7cf40

// @f4 0x140e7cfb0
namespace f4m_140e7cfb0 {
void FUN_140e7cfb0(uint64_t arg1, uint64_t arg2, float arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return;
    }
    const float value2 = *reinterpret_cast<const float*>(value1 + 0x458);
    if (!(value2 > _mm_cvtss_f32(_mm_setzero_ps()))) {
        return;
    }
    *reinterpret_cast<float*>(value1 + 0x458) = (value2 - arg3);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const float value5 = *reinterpret_cast<const float*>(value4 + 0x458);
    if (!(_mm_cvtss_f32(_mm_setzero_ps()) >= value5)) {
        return;
    }
    *reinterpret_cast<uint32_t*>(value4 + 0x458) = 0;
    *reinterpret_cast<uint32_t*>(arg2 + 0x43c) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x43c) & 0xffffbfffu);
    return;
}
}   // namespace f4m_140e7cfb0
