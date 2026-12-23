// src/f4staging/f4blk_1422e0000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422ec000
namespace f4m_1422ec000 {
namespace Scaleform {

class MemoryHeap;

template <class T>
struct Ptr
{
    T* pObject;
};

namespace Render {

template <class T>
class RectData
{
public:
    T x1;
    T y1;
    T x2;
    T y2;

    RectData(T left, T top, T right, T bottom)
        : x1(left)
        , y1(top)
        , x2(right)
        , y2(bottom)
    {
    }
};

template <class T>
class Rect : public RectData<T>
{
public:
    Rect(T left, T top, T right, T bottom)
        : RectData<T>(left, top, right, bottom)
    {
    }
};

class TreeText;

}

namespace GFx {

class DrawTextManager;

class DrawText
{
public:
    virtual ~DrawText();
    uint64_t RefCount;
};

class DrawTextImpl : public DrawText
{
public:
    Ptr<DrawTextManager> pDrawTextCtxt;
    Ptr<Render::TreeText> pTextNode;
    MemoryHeap* pHeap;

    virtual Render::Rect<float> GetRect() const;
};

}
}

extern Scaleform::Render::Rect<float>* FUN_1423f2100(Scaleform::Render::TreeText* textNode, Scaleform::Render::Rect<float>* outRect);

// src: PC_PDB_2019 0x1422ec000
Scaleform::Render::Rect<float> Scaleform::GFx::DrawTextImpl::GetRect() const
{
    float boundsBuf[4];
    Scaleform::Render::Rect<float>* r = FUN_1423f2100(pTextNode.pObject, reinterpret_cast<Scaleform::Render::Rect<float>*>(boundsBuf));
    return Scaleform::Render::Rect<float>(r->x1 * 0.05f, r->y1 * 0.05f, r->x2 * 0.05f, r->y2 * 0.05f);
}
}   // namespace f4m_1422ec000
