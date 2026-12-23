// src/f4staging/f4blk_1410f0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <float.h>

// @f4 0x1410f22e0
namespace f4m_1410f22e0 {
class CombatBehaviorContextBlock
{
public:
    bool CheckStopBlocking() const;
};

// One entry of the thread's context stack (names are guesses).
struct CombatBehaviorContextEntry
{
    void* pNode;          // +00 meaning unknown
    uint32_t uiOffset;    // +08 offset of the context in the stack buffer
};

// The thread's context stack: one buffer that holds the contexts, and the entries that locate them.
// Names are guesses; the entry array keeps a small local buffer (flag in the top bit of its capacity).
class CombatBehaviorContextStack
{
public:
    char* pBuffer;                       // +00
    uint64_t uiUnknown08;                // meaning unknown
    uint32_t uiEntryCapacity;            // +10 top bit set: entries are in the local buffer
    uint32_t uiUnknown14;                // meaning unknown
    union
    {
        CombatBehaviorContextEntry* pHeapEntries;      // +18
        CombatBehaviorContextEntry kLocalEntries[1];   // +18
    };

    const CombatBehaviorContextEntry* GetEntries() const
    {
        return (uiEntryCapacity & 0x80000000) ? kLocalEntries : pHeapEntries;
    }

    template <class T>
    T* GetAt(uint32_t auiIndex) const
    {
        return (T*)(pBuffer + GetEntries()[auiIndex].uiOffset);
    }
};

// The current context: the stack that holds it and its entry index (names are guesses).
struct CombatBehaviorContextRef
{
    CombatBehaviorContextStack* pStack;  // +00
    uint32_t uiIndex;                    // +08

    template <class T>
    T* Get() const
    {
        return pStack->GetAt<T>(uiIndex);
    }
};

class CombatBehaviorThread
{
public:
    uint64_t uiUnknown0;  // meaning unknown
    uint64_t uiUnknown8;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    uint64_t uiUnknown98;  // meaning unknown
    uint64_t uiUnknownA0;  // meaning unknown
    uint64_t uiUnknownA8;  // meaning unknown
    uint64_t uiUnknownB0;  // meaning unknown
    uint64_t uiUnknownB8;  // meaning unknown
    uint64_t uiUnknownC0;  // meaning unknown
    uint64_t uiUnknownC8;  // meaning unknown
    uint64_t uiUnknownD0;  // meaning unknown
    uint64_t uiUnknownD8;  // meaning unknown
    uint64_t uiUnknownE0;  // meaning unknown
    uint64_t uiUnknownE8;  // meaning unknown
    uint64_t uiUnknownF0;  // meaning unknown
    uint64_t uiUnknownF8;  // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
    uint64_t uiUnknown108;  // meaning unknown
    uint64_t uiUnknown110;  // meaning unknown
    uint64_t uiUnknown118;  // meaning unknown
    uint64_t uiUnknown120;  // meaning unknown
    CombatBehaviorContextRef kContext;              // +128

    void Ascend();

    template <class T>
    T* GetCurrentContext() const
    {
        CombatBehaviorContextRef kRef = kContext;
        return kRef.Get<T>();
    }
};

// The behavior thread that is updating on this thread (name is a guess).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

namespace BSRandom
{
    float Float(float afMin, float afMax);
}

extern SettingT<GameSettingCollection> fCombatBlockThreatUpdateTime;
extern SettingT<GameSettingCollection> fCombatBlockThreatCooldownTimeMin;
extern SettingT<GameSettingCollection> fCombatBlockThreatCooldownTimeMax;

// Current AI time in seconds (name is a guess).
extern float DAT_145ac7a08;

// A countdown measured on the AI clock (member names are guesses).
class AITimer
{
public:
    float fStartTime;  // +00
    float fDuration;   // +04

    void Start(float afDuration)
    {
        fStartTime = DAT_145ac7a08;
        fDuration = afDuration;
    }

    void Stop()
    {
        fStartTime = -FLT_MAX;
        fDuration = -FLT_MAX;
    }

    bool IsStarted() const
    {
        return fDuration > -FLT_MAX;
    }

    bool IsExpired() const
    {
        return DAT_145ac7a08 - fStartTime >= fDuration;
    }
};

class CombatBehaviorAction
{
};

template <class Context, class Action>
class CombatBehaviorContextChild
{
public:
    Context* GetContext() const
    {
        return DAT_146a8c8f0->GetCurrentContext<Context>();
    }
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction>
{
};

class CombatBehaviorBlockThreat : public CombatBehaviorContextAction<CombatBehaviorContextBlock>
{
public:
    AITimer UpdateTimer;    // +00
    AITimer CooldownTimer;  // +08

    void Update();
};

// src: PC_PDB_2019 0x1410f22e0
void CombatBehaviorBlockThreat::Update()
{
    if (UpdateTimer.IsExpired())
    {
        if (!GetContext()->CheckStopBlocking())
        {
            CooldownTimer.Stop();
        }
        else if (!CooldownTimer.IsStarted())
        {
            CooldownTimer.Start(BSRandom::Float(fCombatBlockThreatCooldownTimeMin.uValue.f,
                                                fCombatBlockThreatCooldownTimeMax.uValue.f));
        }

        UpdateTimer.Start(fCombatBlockThreatUpdateTime.uValue.f);
    }
    else if (CooldownTimer.IsStarted() && CooldownTimer.IsExpired())
    {
        if (GetContext()->CheckStopBlocking())
        {
            DAT_146a8c8f0->Ascend();
        }
        else
        {
            CooldownTimer.Stop();
        }
    }
}
}   // namespace f4m_1410f22e0
