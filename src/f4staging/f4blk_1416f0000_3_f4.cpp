// src/f4staging/f4blk_1416f0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x1416f3890
namespace f4m_1416f3890 {
enum IO_TASK_PRIORITY;
class BSFixedString;
struct SubgraphHandle { void* ulHandle; };
struct BSTObjectArenaScrapAlloc;

template <class T, class A, unsigned int N> class BSTObjectArena;

class BSSubBehaviorGraphSingleton
{
public:
    bool LoadSubGraph(BSFixedString const& filename,
                      BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& path,
                      BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& additional,
                      IO_TASK_PRIORITY const& priority, SubgraphHandle& handle);
    void RemoveSubGraph(SubgraphHandle const& handle);
};

struct BehaviorGraphSwapData
{
    void* object;
    uint8_t pad08[0x38];
    uint8_t useCount;
    uint8_t removeFlag;
    uint8_t pad42[6];
};

struct BehaviorGraphSwapDataArray
{
    BehaviorGraphSwapData* entries;
    BehaviorGraphSwapData& At(uint32_t i) { return entries[i]; }
    uint8_t pad08[8];
    uint32_t count;
    uint8_t pad14[4];
    uint8_t listData[0x10];
    BSSpinLock* lock;
};

class BShkbAnimationGraph
{
public:
    uint8_t pad00[0x3a0];
    BehaviorGraphSwapDataArray* swapData;
};

extern BSSubBehaviorGraphSingleton* DAT_145b03590;

class BSBehaviorGraphSwapSingleton
{
public:
    bool InitializeSubGraph(BShkbAnimationGraph& arAnimationGraphC, BSFixedString const& arGraphFilenameC, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& arAnimationPathAC, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& arAddtionalFileToRequestAC, IO_TASK_PRIORITY const& arePriorityC, SubgraphHandle& arHandle);
};

bool FUN_1416f5420(BehaviorGraphSwapData* entry, SubgraphHandle const* handle);
int FUN_1416f6ee0(BehaviorGraphSwapDataArray* array, void* object);
void FUN_1416f56f0(BShkbAnimationGraph* animation, BehaviorGraphSwapDataArray* array, void* field);

static inline uint32_t FindEntry(BehaviorGraphSwapDataArray* array, uint32_t count, SubgraphHandle const& arHandle)
{
    uint32_t index = 0xffffffffu;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (index != 0xffffffffu)
            break;
        BehaviorGraphSwapData* base = array->entries;
        if (FUN_1416f5420(base + i, &arHandle))
            index = i;
    }
    return index;
}

// src: PC_PDB_2019 0x1416f3890
bool BSBehaviorGraphSwapSingleton::InitializeSubGraph(BShkbAnimationGraph& arAnimationGraphC, BSFixedString const& arGraphFilenameC, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& arAnimationPathAC, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& arAddtionalFileToRequestAC, IO_TASK_PRIORITY const& arePriorityC, SubgraphHandle& arHandle)
{
    BehaviorGraphSwapDataArray* array = arAnimationGraphC.swapData;
    bool result = false;
    bool relink = false;

    if (array)
    {
        if (DAT_145b03590->LoadSubGraph(arGraphFilenameC, arAnimationPathAC, arAddtionalFileToRequestAC, arePriorityC, arHandle))
        {
            {
                BSAutoLock<BSSpinLock> guard(*array->lock);

                uint32_t count = array->count;
                uint32_t index = FindEntry(array, count, arHandle);

                if (index == 0xffffffffu)
                {
                    uint32_t j = 0;
                    if (count)
                    {
                        do
                        {
                            if (index != 0xffffffffu)
                                break;
                            BehaviorGraphSwapData* entry = &array->entries[j];
                            if (!(entry->useCount > 0) && entry->removeFlag == 0)
                            {
                                entry->object = arHandle.ulHandle;
                                index = j;
                            }
                            ++j;
                        } while (j < array->count);
                    }
                    if (index == 0xffffffffu)
                        index = FUN_1416f6ee0(array, arHandle.ulHandle);
                }

                if (index < array->count)
                {
                    ++array->entries[index].useCount;
                    if (array->entries[index].removeFlag != 0)
                    {
                        DAT_145b03590->RemoveSubGraph(arHandle);
                        array->entries[index].removeFlag = 0;
                        relink = true;
                    }
                    result = true;
                }
            }

            if (relink)
            {
                BSAutoLock<BSSpinLock> guard(*array->lock);
                FUN_1416f56f0(&arAnimationGraphC, array, &array->listData);
            }
        }
    }
    return result;
}
}   // namespace f4m_1416f3890
