// src/f4staging/f4blk_1421d0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421d6fb0
namespace f4m_1421d6fb0 {
namespace Scaleform {

// RefCountImplCore's destructor has no binding in the shared symbol map.
class RefCountImplCore_FUN_14210ead0 {
public:
    virtual ~RefCountImplCore_FUN_14210ead0();

private:
    int RefCount;
};

class RefCountVImpl : public RefCountImplCore_FUN_14210ead0 {
public:
    void Release();
};

template <class T>
class Ptr {
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

private:
    T* pObject;
};

namespace Render {

template <class T>
class Matrix2x4;

template <class T>
class Rect {
public:
    Rect(T left, T top, T right, T bottom) : x1(left), y1(top), x2(right), y2(bottom) {}

    T x1, y1, x2, y2;
};

struct FillStyleType;
struct StrokeStyleType;
struct StrokeGenerator;
struct ToleranceParams;

struct ShapePosInfo {
    explicit ShapePosInfo(unsigned position)
        : Pos(position), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
          NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
    {}

    unsigned Pos;
    int StartX, StartY, LastX, LastY;
    unsigned FillBase, StrokeBase, NumFillBits, NumStrokeBits, Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};

enum ShapePathType { ShapeEnd, ShapeNewPath, ShapeNewLayer };
enum PathEdgeType { EdgeEnd, EdgeLine, EdgeQuad, EdgeCubic };

class ShapeDataInterface : public RefCountVImpl {
public:
    virtual bool IsEmpty() const;
    virtual unsigned GetFillStyleCount() const;
    virtual unsigned GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned, FillStyleType*) const;
    virtual void GetStrokeStyle(unsigned, StrokeStyleType*) const;
    virtual unsigned GetStartingPos() const;
    virtual void Rewind() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo*, float*, unsigned*) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo*, float*) const;
    virtual void SkipPathData(ShapePosInfo*) const;
};

struct MorphShapeData : public RefCountVImpl {};

class MorphInterpolator : public ShapeDataInterface {
public:
    MorphInterpolator(ShapeDataInterface*, MorphShapeData*, float, const ShapePosInfo&);

private:
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;
    float MorphRatio;
    mutable ShapePosInfo Pos;
    ShapePosInfo StartPos;
};

template <class Transformer>
void ExpandBoundsToPath(const ShapeDataInterface&, const Transformer&, ShapePosInfo*, float*, Rect<float>*);

template <class Transformer>
void ExpandBoundsToStrokes(const ShapeDataInterface&, const Transformer&, StrokeGenerator*, const ToleranceParams&,
                          Rect<float>*);

template <class Transformer>
void ExpandBoundsToStrokesSimplified(const ShapeDataInterface&, const Transformer&, Rect<float>*);

class ShapeMeshProvider {
public:
    virtual Rect<float> GetCorrectBounds(const Matrix2x4<float>&, float, StrokeGenerator*, const ToleranceParams*) const;

private:
    unsigned char ProviderState[0x40];
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;
};

enum BoundEdges { BoundOuterEdges, BoundFillEdges, BoundAllEdges };

template <class Transformer>
inline void ExpandBoundsToFill(const ShapeDataInterface& shape, const Transformer& transform, Rect<float>* bounds,
                               BoundEdges edges)
{
    ShapePosInfo position(shape.GetStartingPos());
    float coordinates[6];
    unsigned styles[3];
    while (shape.ReadPathInfo(&position, coordinates, styles) != ShapeEnd) {
        bool includePath;
        switch (edges) {
        case BoundOuterEdges:
            includePath = (styles[0] == 0) != (styles[1] == 0);
            break;
        case BoundFillEdges:
            includePath = styles[0] != styles[1];
            break;
        case BoundAllEdges:
            includePath = true;
            break;
        default:
            includePath = false;
            break;
        }
        if (includePath)
            ExpandBoundsToPath(shape, transform, &position, coordinates, bounds);
        else
            shape.SkipPathData(&position);
    }
}

template <class Transformer>
inline Rect<float> ComputeBoundsFillAndStrokes(const ShapeDataInterface& shape, const Transformer& transform,
                                              StrokeGenerator* generator, const ToleranceParams& tolerance,
                                              BoundEdges edges)
{
    Rect<float> bounds(1e30f, 1e30f, -1e30f, -1e30f);
    ExpandBoundsToFill(shape, transform, &bounds, edges);
    if (shape.GetStrokeStyleCount()) {
        shape.Rewind();
        ExpandBoundsToStrokes(shape, transform, generator, tolerance, &bounds);
    }
    return bounds;
}

template <class Transformer>
inline Rect<float> ComputeBoundsFillAndStrokesSimplified(const ShapeDataInterface& shape, const Transformer& transform,
                                                        BoundEdges edges)
{
    Rect<float> bounds(1e30f, 1e30f, -1e30f, -1e30f);
    ExpandBoundsToFill(shape, transform, &bounds, edges);
    if (shape.GetStrokeStyleCount()) {
        shape.Rewind();
        ExpandBoundsToStrokesSimplified(shape, transform, &bounds);
    }
    return bounds;
}

// src: PC_PDB_2019 0x1421d6fb0
Rect<float> ShapeMeshProvider::GetCorrectBounds(const Matrix2x4<float>& transform, float morphRatio,
                                               StrokeGenerator* strokeGenerator, const ToleranceParams* tolerance) const
{
    MorphInterpolator interpolator(pShapeData, pMorphData, morphRatio, ShapePosInfo(pShapeData->GetStartingPos()));
    if (strokeGenerator)
        return ComputeBoundsFillAndStrokes(interpolator, transform, strokeGenerator, *tolerance, BoundOuterEdges);
    return ComputeBoundsFillAndStrokesSimplified(interpolator, transform, BoundOuterEdges);
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421d6fb0
