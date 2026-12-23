// src/f4staging/f4blk_1421d0000_2_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421d22a0
namespace f4m_1421d22a0 {
// src: PC_PDB_2019 0x1421d22a0
// Scaleform/Render/Render_ShapeMeshProvider.cpp

extern float DAT_142c48d60;

namespace Scaleform {
namespace Render {

template <class T> class Matrix2x4Data {
public:
    float m[8];
};

template <class T> class Matrix2x4 : public Matrix2x4Data<T> {
};

template <class T> class RectData {
public:
    float left, top, right, bottom;
};

template <class T> class Rect : public RectData<T> {
};

enum BoundEdges {
    BoundEdge_None = 0,
    BoundEdge_Left = 1,
    BoundEdge_Right = 2,
    BoundEdge_Default = 3
};

struct ShapePosInfo {
    uint32_t styles;
    uint32_t f1, f2, f3, f4, f5, f6, f7, f8, f9, f10;
    uint32_t f11;
    float f12;
    uint8_t f13;
    uint8_t pad0[3];
    uint32_t x, y;
    uint32_t pad1[2];
    float coord;
    uint32_t pad2[5];
};

class ShapeDataInterface {
public:
    virtual void vf00() const = 0;
    virtual void vf08() const = 0;
    virtual void vf10() const = 0;
    virtual void vf18() const = 0;
    virtual void vf20() const = 0;
    virtual void vf28() const = 0;
    virtual unsigned GetStylesCount() const = 0;
    virtual void vf38() const = 0;
    virtual int GetPathInfo(ShapePosInfo* pos, float* coord, uint32_t* point) const = 0;
    virtual void vf48() const = 0;
    virtual void NextPath(ShapePosInfo* pos) const = 0;
};

template <class M>
void ExpandBoundsToPath(const ShapeDataInterface& shape, const M& trans,
                        ShapePosInfo* pos, float* coord, Rect<float>* bounds);

void FUN_1421d22a0(const ShapeDataInterface& shape, const Matrix2x4<float>& trans,
                   Rect<float>* bounds, BoundEdges edgesToCheck)
{
    ShapePosInfo pos;

    pos.styles = shape.GetStylesCount();
    pos.f1 = 0; pos.f2 = 0; pos.f3 = 0; pos.f4 = 0; pos.f5 = 0;
    pos.f6 = 0; pos.f7 = 0; pos.f8 = 0; pos.f9 = 0; pos.f10 = 0;
    pos.f11 = 0;
    pos.f12 = DAT_142c48d60;
    pos.f13 = 0;

    while (shape.GetPathInfo(&pos, &pos.coord, &pos.x))
    {
        bool expand;
        switch (edgesToCheck)
        {
        case BoundEdge_None:
            expand = (pos.x == 0) != (pos.y == 0);
            break;
        case BoundEdge_Left:
            expand = pos.x != pos.y;
            break;
        case BoundEdge_Right:
            expand = true;
            break;
        default:
            expand = false;
            break;
        }
        if (expand)
            ExpandBoundsToPath(shape, trans, &pos, &pos.coord, bounds);
        else
            shape.NextPath(&pos);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421d22a0
