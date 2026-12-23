// src/f4staging/f4blk_140660000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>

// @f4 0x14066f0e0
namespace f4m_14066f0e0 {
extern void (*DAT_142c176f8)(void *container);
// src: reasoned — initializes empty vector storage and clears its iterator
// ownership.
struct VectorStateStorage {
  std::vector<void *> values;
  uint64_t state;
  VectorStateStorage();
};
VectorStateStorage::VectorStateStorage() : state(0) {
  DAT_142c176f8(&values);
  values.clear();
}
}   // namespace f4m_14066f0e0
