// src/f4staging/f4blk_142390000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423956d0
namespace f4m_1423956d0 {
namespace Scaleform
{
namespace Render
{

// Shape tessellation target interface; GetLastX/GetLastY are the third and
// fourth virtual slots.  // src: PDB 1.10.155
class TessBase
{
public:
    virtual void dtr_TessBase();
    virtual void Clear();
    virtual float GetLastX();
    virtual float GetLastY();
};

// Curve tolerance settings.  // src: PDB 1.10.155
struct ToleranceParams
{
    float Epsilon;
    float CurveTolerance;
};

// Scaleform::Render::TestQuadCollinearity  // src: PDB 1.10.155
bool FUN_142395a20(TessBase* con, const ToleranceParams* param, float x1, float y1, float x2,
                   float y2, float x3, float y3);

// Scaleform::Render::TessellateQuadRecursively  // src: PDB 1.10.155
void FUN_1423957e0(TessBase* con, float tolerance, float x1, float y1, float x2, float y2,
                   float x3, float y3, int depth);

// TessellateQuadCurve: appends a quadratic curve segment to the tessellation,
// splitting the segment when its chord is not collinear with the end points.
//  // src: PDB 1.10.155
void TessellateQuadCurve(TessBase* con, const ToleranceParams* param, float x2, float y2,
                         float x3, float y3)
{
    float x1 = con->GetLastX();
    float y1 = con->GetLastY();

    if (!FUN_142395a20(con, param, x1, y1, x2, y2, x3, y3))
    {
        float tolerance = param->CurveTolerance * 0.25f;
        FUN_1423957e0(con, tolerance * tolerance, x1, y1, x2, y2, x3, y3, 0);
    }
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_1423956d0

// @f4 0x1423957e0
namespace f4m_1423957e0 {
// Tessellation target for Scaleform curve flattening.
// src: PC_PDB_2019 0x1423957e0
class TessBase
{
public:
    virtual ~TessBase();
    virtual void BeginPrimitive();
    virtual void EndPrimitive();
    virtual void ReserveVertices(unsigned int count);
    virtual void AddVertex(float x, float y);
};

namespace Scaleform
{
namespace Render
{
// Recursively flattens the quadratic segment (x1,y1)-(x2,y2)-(x3,y3) into
// line segments, then emits the shared end point.
void TessellateQuadRecursively(TessBase* con, float toleranceSq,
                               float x1, float y1, float x2, float y2,
                               float x3, float y3, int level)
{
    float cross = (y3 - y1) * (x2 - x3) - (x3 - x1) * (y2 - y3);
    float dist = cross < 0.0f ? -cross : cross;
    while (dist != 0.0f)
    {
        float dx = x3 - x1;
        float dy = y3 - y1;
        if ((dy * dy + dx * dx) * toleranceSq >= dist * dist)
            break;
        if (level >= 12)
            break;
        ++level;
        float xm1 = (x1 + x2) * 0.5f;
        float ym1 = (y1 + y2) * 0.5f;
        float x2m = (x2 + x3) * 0.5f;
        float y2m = (y2 + y3) * 0.5f;
        float ym = (ym1 + y2m) * 0.5f;
        float xm = (xm1 + x2m) * 0.5f;
        TessellateQuadRecursively(con, toleranceSq, x1, y1, xm1, ym1, xm, ym,
                                 level);
        y1 = ym;
        x1 = xm;
        x2 = x2m;
        y2 = y2m;
        dist = (y3 - y1) * (x2 - x3) - (x3 - x1) * (y2 - y3);
        dist = dist < 0.0f ? -dist : dist;
    }
    con->AddVertex(x3, y3);
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423957e0

// @f4 0x142395a20
namespace f4m_142395a20 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TessCurves.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142395a20
extern "C" float sqrtf(float x);

namespace Scaleform { namespace Render {
struct ToleranceParams
{
    float      Epsilon;
    float      CurveTolerance;
    float      CollinearityTolerance;
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
inline CoordType AbsCrossProduct(CoordType x1, CoordType y1,
                                 CoordType x2, CoordType y2,
                                 CoordType x,  CoordType y)
{
    CoordType c = (x - x2)*(y2 - y1) - (y - y2)*(x2 - x1);
    return (c < 0.0f) ? -c : c;
}
inline CoordType Distance(CoordType x1, CoordType y1,
                          CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}
inline CoordType SqDistance(CoordType x1, CoordType y1,
                            CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return dx*dx + dy*dy;
}
}}}
namespace Scaleform { namespace Render {
class TessBase
{
public:
    virtual ~TessBase() ;
    virtual void        Clear() = 0;
    virtual CoordType   GetLastX() const = 0;
    virtual CoordType   GetLastY() const = 0;
    virtual void        AddVertex(CoordType x, CoordType y) = 0;
};
}}
namespace Scaleform { namespace Render {
bool TestQuadCollinearity(TessBase* con, const ToleranceParams& param,
                          CoordType x1, CoordType y1,
                          CoordType x2, CoordType y2,
                          CoordType x3, CoordType y3)
{
    CoordType da = Math2D::SqDistance(x1, y1, x3, y3);
    CoordType d  = Math2D::AbsCrossProduct(x1, y1, x3, y3, x2, y2);
    CoordType collinearityTolerance = param.CollinearityTolerance / 4;
    if(d * d <= collinearityTolerance * collinearityTolerance * da)
    {
        if(da == 0) d = 2;
        else        d = ((x2 - x1)*(x3 - x1) + (y2 - y1)*(y3 - y1)) / da;
        if(d < 0 || d > 1)
        {
            CoordType d1 = Math2D::Distance(x1, y1, x2, y2);
            CoordType d2 = Math2D::Distance(x2, y2, x3, y3) + d1;
            if(d2 != 0)
            {
                CoordType t    = d1 / d2;
                CoordType x12  = x1 + t*(x2 - x1);
                CoordType y12  = y1 + t*(y2 - y1);
                CoordType x23  = x2 + t*(x3 - x2);
                CoordType y23  = y2 + t*(y3 - y2);
                con->AddVertex(x12 + t*(x23 - x12), y12 + t*(y23 - y12));
            }
        }
        con->AddVertex(x3, y3);
        return true;
    }
    return false;
}
}}
}   // namespace f4m_142395a20
