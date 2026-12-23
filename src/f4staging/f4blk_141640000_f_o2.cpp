// src/f4staging/f4blk_141640000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14164f960
namespace f4m_14164f960 {
uint64_t FUN_14164f960(uint64_t argument1,uint32_t *argument2,uint64_t argument3,int argument4, uint32_t *argument5)
{
  if (argument4 == -1) {
    *argument2 = *argument5;
    return 1;
  }
  return 0;
}
}   // namespace f4m_14164f960

// @f4 0x14164f980
namespace f4m_14164f980 {
class hknpShape {
public:
    virtual ~hknpShape();
};

struct hknpShapeCollector {
    uint8_t pad00[0x50];
    unsigned int m_flags;
    const hknpShape* m_shapeOut;
};

class hknpConvexShape : public hknpShape {
public:
    virtual int getLeafShapes(unsigned int const* keys, int numKeys, hknpShapeCollector* collector) const;
};

// src: PC_PDB_2019 0x14164f980
int hknpConvexShape::getLeafShapes(unsigned int const* keys, int numKeys, hknpShapeCollector* collector) const {
    (void)keys;
    (void)numKeys;
    collector->m_flags &= ~8u;
    collector->m_shapeOut = this;
    return 1;
}
}   // namespace f4m_14164f980
