// src/f4staging/f4blk_142290000_3_f1.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422931a0
namespace f4m_1422931a0 {
namespace Scaleform {
namespace Render {

template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Matrix2x4
{
public:
    T M[2][4];
    void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const;
    Rect<T> EncloseTransform(const Rect<T>& r) const
    {
        Rect<T> out;
        EncloseTransform(&out, r);
        return out;
    }
};

namespace Text {
class DocView
{
public:
    const Rect<float>& GetViewRect();
};
}
}

namespace GFx {

class DisplayObjectBase
{
public:
    virtual void vf0();
};

class InteractiveObject : public DisplayObjectBase
{
public:
    char pad[0xe0 - 8];
};

class TextField : public InteractiveObject
{
public:
    virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& t) const;
    Render::Text::DocView* pDocument;
};

// src: PC_PDB_2019 0x1422931a0
Render::Rect<float> TextField::GetBounds(const Render::Matrix2x4<float>& t) const
{
    return t.EncloseTransform(pDocument->GetViewRect());
}

}
}
}   // namespace f4m_1422931a0
