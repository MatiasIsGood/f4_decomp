// src/f4staging/f4blk_1421d0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421db890
namespace f4m_1421db890 {
namespace Scaleform {

class RefCountImplCore_FUN_14210ead0 {
public:
    virtual ~RefCountImplCore_FUN_14210ead0();

private:
    long RefCount;
};

typedef RefCountImplCore_FUN_14210ead0 RefCountImplCore;

class RefCountVImpl : public RefCountImplCore {
public:
    void Release();
};

template <class T>
class Ptr {
public:
    Ptr() : pObject(nullptr) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    T* pObject;
};

namespace Render {

struct ToleranceParams;
struct StrokeStyleType;
class ComplexFill : public RefCountVImpl {};

struct FillStyleType {
    unsigned Color;
    Ptr<ComplexFill> pFill;
};

struct ShapePosInfo {
    explicit ShapePosInfo(unsigned pos)
        : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0),
          NumFillBits(0), NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Scale(1.0f), Initialized(false)
    {}

    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Scale;
    bool Initialized;
};

enum ShapePathType { Shape_EndShape, Shape_NewPath, Shape_NewLayer };
enum PathEdgeType { Edge_EndPath, Edge_LineTo, Edge_QuadTo, Edge_CubicTo };

class ShapeDataInterface : public RefCountVImpl {
public:
    virtual bool IsEmpty() const;
    virtual unsigned GetFillStyleCount() const;
    virtual unsigned GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned index, FillStyleType* style) const;
    virtual void GetStrokeStyle(unsigned index, StrokeStyleType* style) const;
    virtual unsigned GetStartingPos() const;
    virtual void Rewind() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coordinates, unsigned* styles) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coordinates) const;
    virtual void SkipPathData(ShapePosInfo* pos) const;
};

class ShapeDataFloat : public ShapeDataInterface {
    unsigned char FloatShapeState[0x58];
};

struct MorphShapeData : RefCountVImpl {
    unsigned char MorphState[0x38];
    ShapeDataFloat Shape1;
    ShapeDataFloat Shape2;
};

class MorphInterpolator : public ShapeDataInterface {
public:
    MorphInterpolator(ShapeDataInterface* shape, MorphShapeData* morph, float ratio, const ShapePosInfo& pos);

    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coordinates, unsigned* styles) const
    {
        if (!pMorphData.GetPtr())
            return pShapeData->ReadPathInfo(pos, coordinates, styles);

        float target[6];
        unsigned targetStyles[3];
        ShapePathType path = pMorphData->Shape1.ReadPathInfo(pos, coordinates, styles);
        pMorphData->Shape2.ReadPathInfo(&Pos2, target, targetStyles);
        if (path != Shape_EndShape) {
            coordinates[0] += (target[0] - coordinates[0]) * MorphRatio;
            coordinates[1] += (target[1] - coordinates[1]) * MorphRatio;
        }
        return path;
    }

    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coordinates) const
    {
        if (!pMorphData.GetPtr())
            return pShapeData->ReadEdge(pos, coordinates);

        float target[6];
        PathEdgeType edge = pMorphData->Shape1.ReadEdge(pos, coordinates);
        pMorphData->Shape2.ReadEdge(&Pos2, target);
        if (edge != Edge_EndPath) {
            coordinates[0] += (target[0] - coordinates[0]) * MorphRatio;
            coordinates[1] += (target[1] - coordinates[1]) * MorphRatio;
            if (edge == Edge_QuadTo || edge == Edge_CubicTo) {
                coordinates[2] += (target[2] - coordinates[2]) * MorphRatio;
                coordinates[3] += (target[3] - coordinates[3]) * MorphRatio;
                if (edge == Edge_CubicTo) {
                    coordinates[4] += (target[4] - coordinates[4]) * MorphRatio;
                    coordinates[5] += (target[5] - coordinates[5]) * MorphRatio;
                }
            }
        }
        return edge;
    }

    virtual void SkipPathData(ShapePosInfo* pos) const
    {
        if (!pMorphData.GetPtr()) {
            pShapeData->SkipPathData(pos);
        } else {
            pMorphData->Shape1.SkipPathData(pos);
            pMorphData->Shape2.SkipPathData(&Pos2);
        }
    }

private:
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;
    float MorphRatio;
    mutable ShapePosInfo Pos2;
    mutable ShapePosInfo SavedPos2;
};

class TransformerBase {
public:
    virtual ~TransformerBase();
    virtual void Transform(float* x, float* y) const;
};

class TessBase {
public:
    virtual ~TessBase();
    virtual void Clear();
    virtual float GetLastX() const;
    virtual float GetLastY() const;
    virtual void AddVertex(float x, float y);
    virtual void ClosePath();
    virtual void FinalizePath(unsigned left, unsigned right, bool leftComplex, bool rightComplex);
};

class Tessellator : public TessBase {
    unsigned char TessellatorState[0x560];
};

struct MeshGenerator {
    unsigned char LinearHeapState[0xa0];
    Tessellator mTess;
};

void TessellateQuadCurve(TessBase* tess, const ToleranceParams* tolerance, float cx, float cy, float ax, float ay);
void TessellateCubicCurve(TessBase* tess, const ToleranceParams& tolerance,
                          float cx1, float cy1, float cx2, float cy2, float ax, float ay);

class ShapeMeshProvider {
    void addFill(MeshGenerator* gen, const ToleranceParams& tolerance, const TransformerBase* transformer,
                 unsigned startPos, float morphRatio);

    static bool hasComplexFill(const ShapeDataInterface* shape, unsigned style)
    {
        if (style) {
            FillStyleType fill;
            shape->GetFillStyle(style, &fill);
            return fill.pFill.GetPtr() != nullptr;
        }
        return false;
    }

    unsigned char MeshProviderState[0x58];
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;
};

// src: PC_PDB_2019 0x1421db890
void ShapeMeshProvider::addFill(MeshGenerator* gen, const ToleranceParams& tolerance,
                                const TransformerBase* transformer, unsigned startPos, float morphRatio)
{
    ShapePosInfo pos(startPos);
    ShapePosInfo morphPos(startPos);
    bool first = true;
    MorphInterpolator shape(pShapeData.GetPtr(), pMorphData.GetPtr(), morphRatio, morphPos);
    float coordinates[6];
    unsigned styles[3];
    ShapePathType path;
    while ((path = shape.ReadPathInfo(&pos, coordinates, styles)) != Shape_EndShape) {
        if (!first && path == Shape_NewLayer)
            break;
        first = false;
        if (styles[0] != styles[1]) {
            transformer->Transform(&coordinates[0], &coordinates[1]);
            TessBase* tess = &gen->mTess;
            tess->AddVertex(coordinates[0], coordinates[1]);

            PathEdgeType edge;
            while ((edge = shape.ReadEdge(&pos, coordinates)) != Edge_EndPath) {
                if (edge == Edge_LineTo) {
                    transformer->Transform(&coordinates[0], &coordinates[1]);
                    tess->AddVertex(coordinates[0], coordinates[1]);
                } else if (edge == Edge_QuadTo) {
                    transformer->Transform(&coordinates[0], &coordinates[1]);
                    transformer->Transform(&coordinates[2], &coordinates[3]);
                    TessellateQuadCurve(tess, &tolerance, coordinates[0], coordinates[1], coordinates[2], coordinates[3]);
                } else if (edge == Edge_CubicTo) {
                    transformer->Transform(&coordinates[0], &coordinates[1]);
                    transformer->Transform(&coordinates[2], &coordinates[3]);
                    transformer->Transform(&coordinates[4], &coordinates[5]);
                    TessellateCubicCurve(tess, tolerance, coordinates[0], coordinates[1], coordinates[2],
                                         coordinates[3], coordinates[4], coordinates[5]);
                }
            }

            tess->FinalizePath(styles[0], styles[1], hasComplexFill(pShapeData.GetPtr(), styles[0]),
                               hasComplexFill(pShapeData.GetPtr(), styles[1]));
        } else {
            shape.SkipPathData(&pos);
        }
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421db890
