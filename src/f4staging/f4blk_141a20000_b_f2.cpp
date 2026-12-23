// src/f4staging/f4blk_141a20000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cmath>

// @f4 0x141a2b480
namespace f4m_141a2b480 {
// src: PC_PDB_2019 0x141a2b480
extern const float DAT_142c4c1a0;
extern const char DAT_142df82b0[];
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
  void setJumpTarget(unsigned int pc, int destination);
protected:
  unsigned int& getTopFunInst(unsigned int pc) const;
  void signalError(const char* msg);
};
void CodeGenerator::setJumpTarget(unsigned int pc, int destination)
{
  unsigned int& inst = getTopFunInst(pc);
  int offset = destination - pc - 1;
  if (std::fabs((float)offset) > DAT_142c4c1a0)
    signalError(DAT_142df82b0);
  inst = (inst & 0xfe0000ff) | ((unsigned int)(((unsigned long long)(unsigned int)(offset + 0xffff) << 8)) & 0x1ffff00);
}
}
}
}   // namespace f4m_141a2b480
