// src/f4staging/f4blk_140690000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1406911d0
namespace f4m_1406911d0 {
namespace BSFaceGenUtils {
    struct BoneData {
        unsigned boneIndex;
        float weight;
        void* bone;
    };

    struct SortFunctor {
        int operator()(const BoneData& value, const BoneData& pivot) const {
            if (value.weight > pivot.weight)
                return -1;
            if (value.weight < pivot.weight)
                return 1;
            return 0;
        }
    };
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(data)[index]; }
};

extern void FUN_141b11260(void * apBuffer1, void * apBuffer2, void * apBufferTemp, unsigned int aiElemSize);
template<class Item, class Order, class Allocator>
unsigned ArrayPartitionRecursive(BSTArray<Item, Allocator>&, const Order&, unsigned, unsigned);

template<>
// src: PC_PDB_2019 0x1406911d0
unsigned ArrayPartitionRecursive(BSTArray<BSFaceGenUtils::BoneData, BSTArrayHeapAllocator>& arArray,
                                 const BSFaceGenUtils::SortFunctor& arFunctor,
                                 unsigned aiLowIndex, unsigned aiHighIndex) {
  typedef BSFaceGenUtils::BoneData Item;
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
}   // namespace f4m_1406911d0
