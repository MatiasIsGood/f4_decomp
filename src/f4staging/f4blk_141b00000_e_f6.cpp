// src/f4staging/f4blk_141b00000_e_f6.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141b0eb00
namespace f4m_141b0eb00 {
class IMemoryHeap;

namespace MemoryManagement
{
    struct PMPEvent
    {
        enum Stage
        {
            kStage_Begin = 0,
            kStage_End = 1
        };

        PMPEvent(Stage aeStage);

        Stage eStage;
    };

    class PMPEventSource;
}

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

namespace MemoryManagement
{
    class PMPEventSource : public BSTEventSource<PMPEvent>, public BSTSingletonImplicit<PMPEventSource>
    {
    };
}

// MemoryManager::ProcessMemoryProblemImpl (protected, not in the shared header)
unsigned int FUN_140d0b250(MemoryManager* apManager, IMemoryHeap* apHeap, int aiMemoryPass, bool* apbAllowSystemAllocs);

extern __declspec(thread) int DAT_146a8c8fc;            // nesting depth of memory-problem processing on this thread
extern __declspec(thread) unsigned int DAT_146a8c908;   // memory pass reached on this thread

// src: PC_PDB_2019 0x141b0eb00 (MemoryManager::ProcessMemoryProblem; MemoryManager.h does not declare it)
unsigned int FUN_141b0eb00(MemoryManager* apManager, IMemoryHeap* apHeap, int aiMemoryPass, bool* apbAllowSystemAllocs, unsigned __int64 aDesiredSize)
{
    int iPass;
    BSTSingletonImplicit<MemoryManagement::PMPEventSource>::QInstance().Notify(MemoryManagement::PMPEvent(MemoryManagement::PMPEvent::kStage_Begin));
    DAT_146a8c8fc++;
    if (DAT_146a8c8fc == 1)
        iPass = aiMemoryPass;
    else
        iPass = DAT_146a8c908;
    DAT_146a8c908 = FUN_140d0b250(apManager, apHeap, iPass, apbAllowSystemAllocs);
    DAT_146a8c8fc--;
    BSTSingletonImplicit<MemoryManagement::PMPEventSource>::QInstance().Notify(MemoryManagement::PMPEvent(MemoryManagement::PMPEvent::kStage_End));
    return DAT_146a8c908;
}
}   // namespace f4m_141b0eb00
