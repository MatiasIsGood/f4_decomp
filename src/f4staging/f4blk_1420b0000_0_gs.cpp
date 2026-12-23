// src/f4staging/f4blk_1420b0000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420b0330
namespace f4m_1420b0330 {
namespace Scaleform {
namespace Render {

template <class T>
class Rect
{
public:
    bool IsEmpty() const { return x1 >= x2 || y1 >= y2; }

    T x1, y1, x2, y2;
};

}

namespace GFx {

class DisplayObjectBase
{
public:
    Render::Rect<float> GetScale9Grid() const;
    bool HasScale9Grid() const;
};

// src: PC_PDB_2019 0x1420b0330
bool DisplayObjectBase::HasScale9Grid() const
{
    return !GetScale9Grid().IsEmpty();
}

}
}
}   // namespace f4m_1420b0330
