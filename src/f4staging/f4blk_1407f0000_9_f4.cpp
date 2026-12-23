// src/f4staging/f4blk_1407f0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>

// @f4 0x1407f9480
namespace f4m_1407f9480 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern BSSpinLock DAT_145a57ff0;                     // QuestArrayLock

struct ScopedMemoryContext_1407f9480
{
    uint32_t saved;
    ScopedMemoryContext_1407f9480(uint32_t v) throw() { saved = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~ScopedMemoryContext_1407f9480() throw() { DAT_146a8c9c0 = saved; }
};

class TESQuest
{
public:
    void ResetQuest();
    void StartUp();
};

struct QuestArray_1407f9480 : BSTArrayHeapAllocator
{
    BSTArrayBase base;      // 0x10
};

class BGSStoryTeller
{
public:
    void BeginStartUpQuest(TESQuest* apQuest);

    char pad00[0x40];
    QuestArray_1407f9480 QueuedStartQuestsA;    // 0x40
};

// src: PC_PDB_2019 0x1407f9480
void BGSStoryTeller::BeginStartUpQuest(TESQuest* apQuest)
{
    ScopedMemoryContext_1407f9480 scope(0x6c);
    if (apQuest)
    {
        BSAutoLock<BSSpinLock> guard(&DAT_145a57ff0);
        apQuest->ResetQuest();
        apQuest->StartUp();
        QuestArray_1407f9480& arr = QueuedStartQuestsA;
        uint32_t capacity = arr.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arr);
        uint32_t index = arr.base.AddUninitialized(functor, capacity, sizeof(TESQuest*));
        if (index != 0xffffffff)
            new (&((TESQuest**)arr.data)[index]) TESQuest*(apQuest);
    }
}
}   // namespace f4m_1407f9480

// @f4 0x1407f9570
namespace f4m_1407f9570 {
class TESQuest;

struct QuestArr_1407f9570 : public BSTArrayHeapAllocator, public BSTArrayBase {
    TESQuest** Elements() const {
        return reinterpret_cast<TESQuest**>(data);
    }
    uint32_t Find(TESQuest* item) const {
        uint32_t found = 0xffffffffu;
        for (uint32_t i = 0; i < size && found == 0xffffffffu; ++i) {
            if (Elements()[i] == item) {
                found = i;
            }
        }
        return found;
    }
    void RemoveFast(uint32_t idx) {
        uint32_t rem = size - idx - 1;
        uint32_t n = (rem < 1) ? rem : 1;
        MoveItems(data, idx, size - n, n, sizeof(TESQuest*));
        --size;
    }
};

class BGSStoryTeller {
public:
    uint8_t unk00[0x40];
    QuestArr_1407f9570 QueuedStartQuestsA;
    QuestArr_1407f9570 RunningQuestsA;

    void BeginShutDownQuest(TESQuest* apQuest);
};

extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" BSSpinLock DAT_145a57ff0;
extern "C" void FUN_1407fada0(BGSStoryTeller* self, TESQuest* quest);
extern "C" void FUN_1407fd400(QuestArr_1407f9570* arr, uint32_t idx, uint32_t count);

struct AutoMemContext_1407f9570 {
    explicit AutoMemContext_1407f9570(uint32_t id) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = id;
    }
    ~AutoMemContext_1407f9570() {
        DAT_146a8c9c0 = prev;
    }
    uint32_t prev;
};

// src: PC_PDB_2019 0x1407f9570
void BGSStoryTeller::BeginShutDownQuest(TESQuest* apQuest) {
    AutoMemContext_1407f9570 ctx(0x6c);
    if (apQuest) {
        DAT_145a57ff0.Lock();
        FUN_1407fada0(this, apQuest);
        uint32_t found = RunningQuestsA.Find(apQuest);
        if (found != 0xffffffffu) {
            RunningQuestsA.RemoveFast(found);
        } else {
            QuestArr_1407f9570* q = &QueuedStartQuestsA;
            uint32_t found2 = q->Find(apQuest);
            if (found2 != 0xffffffffu) {
                FUN_1407fd400(q, found2, 1);
            }
        }
        DAT_145a57ff0.Unlock();
    }
}
}   // namespace f4m_1407f9570
