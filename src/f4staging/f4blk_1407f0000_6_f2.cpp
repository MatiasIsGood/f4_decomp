// src/f4staging/f4blk_1407f0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x1407f6090
namespace f4m_1407f6090 {
// BGSStoryManagerQuestNode::ResetRunStateForAllChildren: lets every child quest whose reset time has passed run again
// for a new query; returns how many were reset.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned int auiIndex) { return QBuffer()[auiIndex]; }
    unsigned int QSize() const { return size; }
};

class BGSStoryManagerTreeForm : public TESForm
{
public:
    unsigned int uiQueryID;    // 20
};

class TESQuest : public BGSStoryManagerTreeForm
{
public:
    unsigned char QDataFlagsHigh() const { return *(reinterpret_cast<const unsigned char*>(this) + 0xf5); }
    bool QRunOnce() const { return (QDataFlagsHigh() & 1) != 0; }
};

class Calendar
{
public:
    float GetDaysPassedExact() const;
};

extern Calendar* DAT_1458d0ac0;           // the calendar


class BGSStoryManagerQuestNode : public BGSStoryManagerTreeForm
{
public:
    unsigned int ResetRunStateForAllChildren(unsigned int aiQueryID);
    float GetQuestHoursUntilReset(TESQuest* apQuest) const;

    BSTArray<TESQuest*, BSTArrayHeapAllocator>& QChildren() { return *reinterpret_cast<BSTArray<TESQuest*, BSTArrayHeapAllocator>*>(reinterpret_cast<char*>(this) + 0x48); }
    BSTArray<float, BSTArrayHeapAllocator>& QChildrenLastRun() { return *reinterpret_cast<BSTArray<float, BSTArrayHeapAllocator>*>(reinterpret_cast<char*>(this) + 0xc8); }
};

// src: PC_PDB_2019 0x1407f6090
unsigned int BGSStoryManagerQuestNode::ResetRunStateForAllChildren(unsigned int aiQueryID)
{
    unsigned int uiReset = 0;
    const unsigned int uiCount = QChildren().QSize();
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        const float fLastRun = QChildrenLastRun()[i];
        if (fLastRun > 0.0f && !QChildren()[i]->QRunOnce())
        {
            if (GetQuestHoursUntilReset(QChildren()[i]) != 0.0f)
            {
                TESQuest* pQuest = QChildren()[i];
                Calendar* pCalendar = DAT_1458d0ac0;
                const float fResetDays = GetQuestHoursUntilReset(pQuest) * (1.0f / 24.0f);
                if (!(pCalendar->GetDaysPassedExact() - fLastRun >= fResetDays))
                    continue;
            }
            ++uiReset;
            QChildren()[i]->uiQueryID = aiQueryID - 1;
            QChildrenLastRun()[i] = 0.0f;
            AddChange(0x80000000);
        }
    }
    return uiReset;
}
}   // namespace f4m_1407f6090

// @f4 0x1407f61e0
namespace f4m_1407f61e0 {
// An entry held in the owner's slot list: only the fields this function reads.
struct UnkSlotEntry_1407f61e0
{
    void* vtable;                 // 00
    uint64_t unk08;               // 08
    uint64_t unk10;               // 10
    uint64_t unk18;               // 18
    int32_t unk20;                // 20
    int32_t unk24;                // 24
    uint64_t unk28;               // 28
    uint64_t unk30;               // 30
    uint64_t unk38;               // 38
    uint64_t unk40;               // 40
    uint64_t unk48;               // 48
    uint64_t unk50;               // 50
    uint64_t unk58;               // 58
    uint64_t unk60;               // 60
    uint64_t unk68;               // 68
    uint64_t unk70;               // 70
    uint64_t unk78;               // 78
    uint64_t unk80;               // 80
    uint64_t unk88;               // 88
    uint64_t unk90;               // 90
    uint64_t unk98;               // 98
    uint64_t unkA0;               // A0
    uint64_t unkA8;               // A8
    uint64_t unkB0;               // B0
    uint64_t unkB8;               // B8
    uint64_t unkC0;               // C0
    uint64_t unkC8;               // C8
    uint64_t unkD0;               // D0
    uint64_t unkD8;               // D8
    uint64_t unkE0;               // E0
    uint64_t unkE8;               // E8
    uint32_t unkF0;               // F0
    uint8_t unkF4;                // F4
    uint8_t unkF5;                // F5: bit 0 tested below
};

// The object that owns the slots: a list of entries and, per slot, a stored time.
struct UnkSlotOwner_1407f61e0
{
    void* vtable;                 // 00
    uint64_t unk08;               // 08
    uint64_t unk10;               // 10
    uint64_t unk18;               // 18
    uint64_t unk20;               // 20
    uint64_t unk28;               // 28
    uint64_t unk30;               // 30
    uint32_t unk38;               // 38
    uint16_t unk3C;               // 3C
    uint8_t unk3E;                // 3E: bit 0 tested below
    uint8_t unk3F;                // 3F
    uint64_t unk40;               // 40
    UnkSlotEntry_1407f61e0** entries;  // 48
    uint64_t unk50;               // 50
    uint64_t unk58;               // 58
    uint64_t unk60;               // 60
    uint64_t unk68;               // 68
    uint64_t unk70;               // 70
    uint64_t unk78;               // 78
    uint64_t unk80;               // 80
    uint64_t unk88;               // 88
    uint64_t unk90;               // 90
    uint64_t unk98;               // 98
    uint64_t unkA0;               // A0
    uint64_t unkA8;               // A8
    uint64_t unkB0;               // B0
    uint64_t unkB8;               // B8
    uint64_t unkC0;               // C0
    float* slotTimes;             // C8
};

struct UnkFilter_1407f61e0;
struct UnkTimer_1407f61e0;
struct UnkEventQueue_1407f61e0;

extern UnkFilter_1407f61e0* DAT_1458d0778;
extern UnkTimer_1407f61e0* DAT_1458d0ac0;
extern UnkEventQueue_1407f61e0* DAT_1458d32f8;
extern const float DAT_142c67c3c;

bool FUN_1400d9f10(UnkFilter_1407f61e0* filter, UnkSlotEntry_1407f61e0* entry);
float FUN_1407f51b0(UnkSlotOwner_1407f61e0* owner, UnkSlotEntry_1407f61e0* entry);
float FUN_140d1db20(UnkTimer_1407f61e0* timer);
void FUN_1407eebe0(UnkEventQueue_1407f61e0* queue, int32_t eventType, int32_t flags, UnkSlotEntry_1407f61e0* entry,
                   UnkSlotOwner_1407f61e0* owner, bool immediate, float elapsed, float duration);

bool FUN_1407f61e0(UnkSlotOwner_1407f61e0* owner, int32_t value, uint32_t slot)
{
    UnkSlotEntry_1407f61e0* entry = owner->entries[slot];
    if (entry->unk20 == value)
    {
        return false;
    }
    if (FUN_1400d9f10(DAT_1458d0778, entry))
    {
        return false;
    }

    if (FUN_1407f51b0(owner, entry) * DAT_142c67c3c > 0.0f)
    {
        float startTime = owner->slotTimes[slot];
        if (startTime != 0.0f)
        {
            UnkTimer_1407f61e0* timer = DAT_1458d0ac0;
            float limit = FUN_1407f51b0(owner, entry) * DAT_142c67c3c;
            if (FUN_140d1db20(timer) - startTime < limit)
            {
                UnkTimer_1407f61e0* clock = DAT_1458d0ac0;
                UnkEventQueue_1407f61e0* queue = DAT_1458d32f8;
                float duration = FUN_1407f51b0(owner, entry);
                FUN_1407eebe0(queue, 7, 0, entry, owner, false, FUN_140d1db20(clock) - startTime, duration);
                return false;
            }
        }
    }
    else if ((entry->unkF5 & 1) != 0 && owner->slotTimes[slot] > 0.0f)
    {
        FUN_1407eebe0(DAT_1458d32f8, 8, 0, entry, owner, false, 0.0f, 0.0f);
        return false;
    }

    if ((owner->unk3E & 1) != 0)
    {
        float startTime = owner->slotTimes[slot];
        if (startTime > 0.0f)
        {
            UnkTimer_1407f61e0* clock = DAT_1458d0ac0;
            UnkEventQueue_1407f61e0* queue = DAT_1458d32f8;
            float duration = FUN_1407f51b0(owner, entry);
            FUN_1407eebe0(queue, 9, 0, entry, owner, false, FUN_140d1db20(clock) - startTime, duration);
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1407f61e0
