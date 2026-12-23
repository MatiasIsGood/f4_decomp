// src/f4staging/f4blk_141730000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14173e6f0
namespace f4m_14173e6f0 {
extern void FUN_141743060(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_1418d1690(uint64_t, uint64_t);
extern void FUN_1418d16d0(uint64_t, uint64_t);
extern void FUN_1418d1730(uint64_t, uint64_t);

void FUN_14173e6f0(int64_t argument1,int64_t *argument2,uint64_t argument3,char argument4)
{
  int64_t value1;
  int64_t value2;
  uint8_t buffer58 [80];

  if (argument4 != '\0') {
    value1 = argument2[7];
    if (value1 == 0) {
      FUN_1418d1730((uint64_t)(buffer58), (uint64_t)(*(uint64_t *)(*argument2 + 0x78)));
      value2 = argument2[1];
      if (value2 == 0) {
        value2 = *(int64_t *)(*argument2 + 0x80);
      }
      FUN_1418d1690((uint64_t)(buffer58), (uint64_t)(value2));
      FUN_1418d16d0((uint64_t)(buffer58), (uint64_t)(argument2[2]));
      argument2[7] = (int64_t)buffer58;
    }
    FUN_141743060((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(0));
    *(uint8_t *)(argument1 + 0x1ac) = 1;
    argument2[7] = value1;
  }
  return;
}
}   // namespace f4m_14173e6f0

// @f4 0x14173e7a0
namespace f4m_14173e7a0 {
// src: reasoned 0x14173e7a0
struct NodeInfo_x { char pad[0x40]; unsigned short id; };
struct NodeRef_x { char pad[8]; NodeInfo_x* info; };
struct ActiveNodes_x { NodeRef_x** data; int size; };
class hkbBehaviorGraph {
public:
    int computeCheckSumOfActiveNodeIds() const;
    char pad[0xe0];
    ActiveNodes_x* m_activeNodes;
};
int hkbBehaviorGraph::computeCheckSumOfActiveNodeIds() const
{
    int sum = 0;
    ActiveNodes_x* a = m_activeNodes;
    if (a) {
        for (int i = 0; i < a->size; ++i)
            sum += a->data[i]->info->id;
    }
    return sum;
}
}   // namespace f4m_14173e7a0
