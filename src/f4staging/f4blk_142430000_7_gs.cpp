// src/f4staging/f4blk_142430000_7_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424376b0
namespace f4m_1424376b0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp, GlyphCache::addShapeAutoFit
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphFitter.h, Render_ToleranceParams.h, Render_ShapeDataDefs.h
// src: PC_PDB_2019 0x1424376b0

namespace Scaleform { namespace Render {

typedef size_t UPInt;
typedef short SInt16;
typedef unsigned char UByte;
typedef float CoordType;

class LinearHeapStub { public: char pad[40]; };

template<class T> class ArrayUnsafe
{
public:
    UPInt GetSize() const { return Size; }
    const T& operator [] (UPInt i) const { return Array[i]; }
          T& operator [] (UPInt i)       { return Array[i]; }
    void* pHeap;
    UPInt Size;
    T*    Array;
};

template<class T, int PageShift, int PtrPoolInc> class ArrayPaged
{
public:
    enum { PageSize = 1 << PageShift, PageMask = PageSize - 1 };
    UPInt GetSize() const { return Size; }
    const T& operator [] (UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    T& operator [] (UPInt i) { return Pages[i >> PageShift][i & PageMask]; }
    void* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};

struct ToleranceParams
{
    float      Epsilon;
    float      CurveTolerance;
    float      CollinearityTolerance;
    float      IntersectionEpsilon;
    float      FillLowerScale;
    float      FillUpperScale;
    float      FillAliasedLowerScale;
    float      FillAliasedUpperScale;
    float      StrokeLowerScale;
    float      StrokeUpperScale;
    float      HintedStrokeLowerScale;
    float      HintedStrokeUpperScale;
    float      Scale9LowerScale;
    float      Scale9UpperScale;
    float      EdgeAAScale;
    float      MorphTolerance;
    float      MinDet3D;
    float      MinScale3D;

    ToleranceParams() :
        Epsilon(1e-5f),
        CurveTolerance(1.0f),
        CollinearityTolerance(1.0f),
        IntersectionEpsilon(1e-3f),
        FillLowerScale(0.7071f),
        FillUpperScale(1.4142f),
        FillAliasedLowerScale(0.5f),
        FillAliasedUpperScale(2.0f),
        StrokeLowerScale(0.99f),
        StrokeUpperScale(1.01f),
        HintedStrokeLowerScale(0.999f),
        HintedStrokeUpperScale(1.001f),
        Scale9LowerScale(0.995f),
        Scale9UpperScale(1.005f),
        EdgeAAScale(0.95f),
        MorphTolerance(0.0001f),
        MinDet3D(0.001f),
        MinScale3D(0.05f)
    {}
};

struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;

    ShapePosInfo(unsigned pos) : Pos(pos), StartX(0), StartY(0),
        LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
};

enum ShapePathType { Shape_EndShape = 0, Shape_NewPath = 1, Shape_NewLayer = 2 };
enum PathEdgeType { Edge_EndPath = 0, Edge_LineTo = 1, Edge_QuadTo = 2, Edge_CubicTo = 3, Edge_MaxCoord = 6 };

class ShapeDataInterface
{
public:
    virtual ~ShapeDataInterface();
    virtual bool IsEmpty() const;
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned GetStartingPos() const;
    virtual void v7();
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const;
    virtual void SkipPathData(ShapePosInfo* pos) const;
};

class TessBase
{
public:
    virtual ~TessBase();
    virtual void Clear();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void ClosePath();
};

void TessellateQuadCurve(TessBase* con, const ToleranceParams* param,
                         float x1, float y1, float x2, float y2);

class GlyphFitter : public TessBase
{
public:
    struct VertexType { SInt16 x, y; };
    struct ContourType { unsigned StartVertex; unsigned NumVertices; };

    void SetNominalFontHeight(int height) { NominalFontHeight = height; }
    void MoveTo(float x, float y);
    void LineTo(float x, float y);
    void FitGlyph(int heightInPixels, int widthInPixels, int lowerCaseTop, int upperCaseTop);
    int  GetUnitsPerPixelY() const { return UnitsPerPixelY; }
    UPInt GetNumContours() const { return Contours.GetSize(); }
    const ContourType& GetContour(unsigned i) const { return Contours[i]; }
    const VertexType& GetVertex(const ContourType& c, unsigned i) const
    {
        return Vertices[c.StartVertex + i];
    }
    void SnapVertex(VertexType& v)
    {
        int i;
        i = v.y - MinY;
        if(i >= 0 && i < (int)LerpRampY.GetSize())
        {
            v.y = LerpRampY[i] + MinY;
        }
        i = v.x - MinX;
        if(i >= 0 && i < (int)LerpRampX.GetSize())
        {
            v.x = LerpRampX[i] + MinX;
        }
    }

    int                             NominalFontHeight;
    LinearHeapStub                  LHeap;
    ArrayPaged<ContourType, 2, 4>   Contours;
    ArrayPaged<VertexType, 4, 16>   Vertices;
    ArrayUnsafe<UByte>              Events;
    ArrayPaged<VertexType, 4, 16>   LerpPairs;
    ArrayUnsafe<SInt16>             LerpRampX;
    ArrayUnsafe<SInt16>             LerpRampY;
    SInt16                          MinX;
    SInt16                          MinY;
    SInt16                          MaxX;
    SInt16                          MaxY;
    int                             Direction;
    int                             UnitsPerPixelX;
    int                             UnitsPerPixelY;
    int                             SnappedHeight;
    float                           StartX;
    float                           StartY;
    float                           LastXf;
    float                           LastYf;
};

class Rasterizer
{
public:
    virtual ~Rasterizer();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void ClosePath();
    void MoveTo(float x, float y);
    void LineTo(float x, float y);
    char pad[712];
};

class GlyphCache
{
public:
    void addShapeAutoFit(const ShapeDataInterface* shape, unsigned nomHeight,
                         int lowerCaseTop, int upperCaseTop,
                         float screenSize, float stretch);

    char        pad0[5048];
    GlyphFitter Fitter;
    Rasterizer  Ras;
};

// src: PC_PDB_2019 0x1424376b0
void GlyphCache::addShapeAutoFit(const ShapeDataInterface* shape, unsigned nomHeight,
                                 int lowerCaseTop, int upperCaseTop,
                                 float screenSize, float stretch)
{
    Fitter.Clear();

    if (shape->IsEmpty())
        return;

    int nominalSize = int(screenSize * 64);
    if (nominalSize > 2048)
        nominalSize = 2048;

    Fitter.SetNominalFontHeight(nominalSize);
    float scale = float(nominalSize) / float(nomHeight);

    float tolerance = 0.5f * float(nominalSize) / screenSize;

    ToleranceParams param;
    param.CurveTolerance *= tolerance;
    param.CollinearityTolerance *= tolerance;

    ShapePosInfo pos(shape->GetStartingPos());
    ShapePathType pathType;
    PathEdgeType pathEdge;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    while((pathType = shape->ReadPathInfo(&pos, coord, styles)) != Shape_EndShape)
    {
        if (!first && pathType == Shape_NewLayer)
            break;
        first = false;

        if (styles[0] != styles[1])
        {
            coord[0] *=  scale;
            coord[1] *= -scale;
            Fitter.MoveTo(coord[0], coord[1]);
            while((pathEdge = shape->ReadEdge(&pos, coord)) != Edge_EndPath)
            {
                if (pathEdge == Edge_LineTo)
                {
                    coord[0] *=  scale;
                    coord[1] *= -scale;
                    Fitter.LineTo(coord[0], coord[1]);
                }
                else
                {
                    coord[0] *=  scale;
                    coord[1] *= -scale;
                    coord[2] *=  scale;
                    coord[3] *= -scale;
                    TessellateQuadCurve(&Fitter, &param, coord[0], coord[1], coord[2], coord[3]);
                }
            }
            Fitter.ClosePath();
        }
        else
        {
            shape->SkipPathData(&pos);
        }
    }

    Fitter.FitGlyph(int(screenSize), 0, int(lowerCaseTop * scale), int(upperCaseTop * scale));

    scale = 1.0f / Fitter.GetUnitsPerPixelY();

    unsigned i, j;
    for(i = 0; i < Fitter.GetNumContours(); ++i)
    {
        const GlyphFitter::ContourType& c = Fitter.GetContour(i);
        if(c.NumVertices > 2)
        {
            GlyphFitter::VertexType v = Fitter.GetVertex(c, 0);
            Fitter.SnapVertex(v);

            Ras.MoveTo(v.x * scale * stretch, -v.y * scale);
            for(j = 1; j < c.NumVertices; ++j)
            {
                v = Fitter.GetVertex(c, j);
                Fitter.SnapVertex(v);
                Ras.LineTo(v.x * scale * stretch, -v.y * scale);
            }
            Ras.ClosePath();
        }
    }
    Fitter.Clear();
}

}}
}   // namespace f4m_1424376b0

// @f4 0x142437c00
namespace f4m_142437c00 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp, GlyphCache::addShapeToRasterizer
// src: PC_PDB_2019 0x142437c00

namespace Scaleform { namespace Render {

struct ToleranceParams
{
    float Epsilon;
    float CurveTolerance;
    float CollinearityTolerance;
    float IntersectionEpsilon;
    float FillLowerScale;
    float FillUpperScale;
    float FillAliasedLowerScale;
    float FillAliasedUpperScale;
    float StrokeLowerScale;
    float StrokeUpperScale;
    float HintedStrokeLowerScale;
    float HintedStrokeUpperScale;
    float Scale9LowerScale;
    float Scale9UpperScale;
    float EdgeAAScale;
    float MorphTolerance;
    float MinDet3D;
    float MinScale3D;

    ToleranceParams() :
        Epsilon(1e-5f),
        CurveTolerance(1.0f),
        CollinearityTolerance(1.0f),
        IntersectionEpsilon(1e-3f),
        FillLowerScale(0.7071f),
        FillUpperScale(1.4142f),
        FillAliasedLowerScale(0.5f),
        FillAliasedUpperScale(2.0f),
        StrokeLowerScale(0.99f),
        StrokeUpperScale(1.01f),
        HintedStrokeLowerScale(0.999f),
        HintedStrokeUpperScale(1.001f),
        Scale9LowerScale(0.995f),
        Scale9UpperScale(1.005f),
        EdgeAAScale(0.95f),
        MorphTolerance(0.0001f),
        MinDet3D(0.001f),
        MinScale3D(0.05f)
    {}
};

struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;

    ShapePosInfo(unsigned pos) : Pos(pos), StartX(0), StartY(0),
        LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
};

enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};

enum PathEdgeType
{
    Edge_LineTo  = 1,
    Edge_QuadTo  = 2,
    Edge_CubicTo = 3,
    Edge_EndPath = 0,

    Edge_MaxCoord = 6
};

class ShapeDataInterface
{
public:
    virtual ~ShapeDataInterface();
    virtual bool     IsEmpty() const;
    virtual unsigned GetFillStyleCount() const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;
    virtual void     GetFillStyle(unsigned idx, void* p) const = 0;
    virtual void     GetStrokeStyle(unsigned idx, void* p) const = 0;
    virtual unsigned GetStartingPos() const = 0;
    virtual void     Rewind() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const = 0;
    virtual PathEdgeType  ReadEdge(ShapePosInfo* pos, float* coord) const = 0;
    virtual void     SkipPathData(ShapePosInfo* pos) const;
};

class TessBase
{
public:
    virtual ~TessBase();
};

void TessellateQuadCurve(TessBase* tess, const ToleranceParams* param,
                         float x2, float y2, float x3, float y3);

class Rasterizer : public TessBase
{
public:
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void ClosePath();
    void MoveTo(float x, float y);
    void LineTo(float x, float y);
};

class GlyphCache
{
public:
    void addShapeToRasterizer(const ShapeDataInterface* shape, float scaleX, float scaleY);

private:
    char       pad[0x14d8];
    Rasterizer Ras;
};

void GlyphCache::addShapeToRasterizer(const ShapeDataInterface* shape, float scaleX, float scaleY)
{
    if (shape->IsEmpty())
        return;

    ToleranceParams param;

    ShapePosInfo pos(shape->GetStartingPos());
    ShapePathType pathType;
    PathEdgeType pathEdge;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    while((pathType = shape->ReadPathInfo(&pos, coord, styles)) != Shape_EndShape)
    {
        if (!first && pathType == Shape_NewLayer)
            break;
        first = false;

        if (styles[0] != styles[1])
        {
            coord[0] *= scaleX;
            coord[1] *= scaleY;
            Ras.MoveTo(coord[0], coord[1]);
            while((pathEdge = shape->ReadEdge(&pos, coord)) != Edge_EndPath)
            {
                if (pathEdge == Edge_LineTo)
                {
                    coord[0] *= scaleX;
                    coord[1] *= scaleY;
                    Ras.LineTo(coord[0], coord[1]);
                }
                else
                {
                    coord[0] *= scaleX;
                    coord[1] *= scaleY;
                    coord[2] *= scaleX;
                    coord[3] *= scaleY;
                    TessellateQuadCurve(&Ras, &param, coord[0], coord[1], coord[2], coord[3]);
                }
            }
            Ras.ClosePath();
        }
        else
        {
            shape->SkipPathData(&pos);
        }
    }
}

}}
}   // namespace f4m_142437c00
