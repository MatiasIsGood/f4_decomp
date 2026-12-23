// src/f4staging/f4blk_140080000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1400875f0
namespace f4m_1400875f0 {
struct MemoryManager;
struct ExtraDataList;

// Sound settings a creature plays when it wakes up.
struct AwakeSound
{
    int32_t soundFormID;
    uint32_t unk04;
    uint32_t unk08;
    float volume;
    uint32_t flags;
};

// Common header of every extra-data record.
struct BSExtraData
{
    BSExtraData(uint8_t recordType) : next(0), linkFlags(0), type(recordType) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t linkFlags;
    uint8_t type;
};

// Extra-data record of type 0x79 holding the creature's awake sound.
struct ExtraCreatureAwakeSound : BSExtraData
{
    ExtraCreatureAwakeSound(const AwakeSound& value) : BSExtraData(0x79), sound(value) {}
    virtual ~ExtraCreatureAwakeSound();

    AwakeSound sound;
};

extern __declspec(thread) int32_t DAT_146a8c9c0; // current allocation context of this thread
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern const float DAT_142c48d60; // default awake sound volume

ExtraCreatureAwakeSound* FUN_1400436a0(ExtraDataList* list, uint8_t type);
void FUN_140043ea0(ExtraDataList* list, uint8_t type);
void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

// Stores the awake sound in the list's type-0x79 record, creating the record when missing; a missing or default
// sound removes it.
void FUN_1400875f0(ExtraDataList* list, const AwakeSound* sound)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    if (sound && (sound->soundFormID != -1 || DAT_142c48d60 != sound->volume || sound->flags != 0))
    {
        ExtraCreatureAwakeSound* extra = FUN_1400436a0(list, 0x79);
        if (extra)
        {
            extra->sound = *sound;
        }
        else
        {
            void* memory = AllocateExtra(sizeof(ExtraCreatureAwakeSound));
            FUN_140042fa0(list, memory ? new (memory) ExtraCreatureAwakeSound(*sound) : 0);
        }
    }
    else
    {
        FUN_140043ea0(list, 0x79);
    }
    scope.Leave();
}
}   // namespace f4m_1400875f0
