// src/f4staging/f4blk_1412b0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x1412b34c0
namespace f4m_1412b34c0 {
extern "C" const float DAT_142c4caf0;
extern "C" const float DAT_142c48f30[4];

struct SubtitleInfo {
    uint32_t hSpeaker;
    uint8_t pad04[4];
    uint8_t strSubtitleText[8];
    void* pTopicInfo;
    int32_t ePriority;
    float fDistFromPlayer;
};

struct SubtitleManager {
    uint8_t pad00[0x20];
    uint32_t hCurrentSpeaker;
};

// src: PC_PDB_2019 0x1412b34c0
int FUN_1412b34c0(SubtitleManager const* obj, SubtitleInfo const& arInfo1, SubtitleInfo const& arInfo2)
{
    int result = 0;
    int32_t priority1 = arInfo1.ePriority;
    int32_t priority2 = arInfo2.ePriority;

    if (priority1 > priority2) {
        result = -1;
    }
    else if (priority1 < priority2) {
        result = 1;
    }
    else {
        float dist1 = arInfo1.fDistFromPlayer;
        float dist2 = arInfo2.fDistFromPlayer;
        float diff = dist1 - dist2;
        diff = diff < 0.0f ? -diff : diff;

        if (diff > DAT_142c4caf0) {
            if (dist1 < dist2) {
                result = -1;
            }
            else if (dist1 > dist2) {
                result = 1;
            }
        }
        else {
            uint32_t speaker = obj->hCurrentSpeaker;
            if (arInfo1.hSpeaker == speaker) {
                result = -1;
            }
            else if (arInfo2.hSpeaker == speaker) {
                result = 1;
            }
        }
    }

    return result;
}
}   // namespace f4m_1412b34c0

// @f4 0x1412b3e20
namespace f4m_1412b3e20 {
extern const float DAT_142c4caf0;

struct SubtitleInfo {
    unsigned speaker;
    const char* subtitle;
    unsigned displayData[2];
    int priority;
    float distance;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(data)[index]; }
};

template<class T, class Storage> class BSTSingletonSDM { Storage singletonStorage; };
struct BSTSingletonSDMOpStaticBuffer {};
class SubtitleManager : public BSTSingletonSDM<SubtitleManager, BSTSingletonSDMOpStaticBuffer> {
    BSTArray<SubtitleInfo, BSTArrayHeapAllocator> SubtitlePriorityArray;
    unsigned hCurrentSpeaker;
public:
    int operator()(const SubtitleInfo& value, const SubtitleInfo& pivot) const {
        if (value.priority > pivot.priority)
            return -1;
        if (value.priority < pivot.priority)
            return 1;
        if (fabsf(value.distance - pivot.distance) > DAT_142c4caf0) {
            if (value.distance < pivot.distance)
                return -1;
            if (value.distance > pivot.distance)
                return 1;
            return 0;
        }
        if (value.speaker != hCurrentSpeaker && pivot.speaker == hCurrentSpeaker)
            return 1;
        if (value.speaker == hCurrentSpeaker && pivot.speaker != hCurrentSpeaker)
            return -1;
        return 0;
    }
};

extern void FUN_141b11260(void * apBuffer1, void * apBuffer2, void * apBufferTemp, unsigned int aiElemSize);
template<class Item, class Order, class Allocator>
unsigned ArrayPartitionRecursive(BSTArray<Item, Allocator>&, const Order&, unsigned, unsigned);

template<>
// src: PC_PDB_2019 0x1412b3e20
unsigned ArrayPartitionRecursive(BSTArray<SubtitleInfo, BSTArrayHeapAllocator>& arArray,
                                 const SubtitleManager& arFunctor,
                                 unsigned aiLowIndex, unsigned aiHighIndex) {
  typedef SubtitleInfo Item;
  unsigned left = aiLowIndex;
  const Item &pivot = arArray[aiLowIndex];
  unsigned char temporary[sizeof(Item)];
  unsigned last = aiHighIndex;
  while (left < last) {
    while (left < last && arFunctor(arArray[last], pivot) > 0)
      --last;
    while (left < last && arFunctor(arArray[left], pivot) <= 0)
      ++left;
    if (left < last)
      FUN_141b11260(&arArray[left], &arArray[last], temporary,
                    sizeof(temporary));
  }
  FUN_141b11260(&arArray[aiLowIndex], &arArray[last], temporary,
                sizeof(temporary));
  return last;
}
}   // namespace f4m_1412b3e20
