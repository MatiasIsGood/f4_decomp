// src/f4staging/f4blk_142320000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142320070
namespace f4m_142320070 {
// src: PC_PDB_2019 0x142320070
namespace Scaleform { namespace Render {

template <class T> class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T> class Matrix2x4
{
public:
    Matrix2x4() { SetIdentity(); }
    void SetIdentity()
    {
        M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
        M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0;
    }
    __declspec(align(16)) T M[2][4];
};

class StrokeGenerator;
class ToleranceParams;

class ShapeMeshProvider
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6();
    virtual Rect<float> GetBounds(const Matrix2x4<float>& m, float morphRatio, StrokeGenerator* gen, const ToleranceParams* tol) const; // slot 7
};

} 

namespace GFx {

struct ShapeData_x
{
    char pad[0x10];
    Render::ShapeMeshProvider Provider; // 0x10
};

class MorphCharacterDef
{
public:
    virtual Render::Rect<float> GetBoundsLocal(float morphRatio) const;
    char pad[0x18];
    ShapeData_x* pShape; // 0x20
};

Render::Rect<float> MorphCharacterDef::GetBoundsLocal(float morphRatio) const
{
    return pShape->Provider.GetBounds(Render::Matrix2x4<float>(), morphRatio, 0, 0);
}

} }
}   // namespace f4m_142320070
