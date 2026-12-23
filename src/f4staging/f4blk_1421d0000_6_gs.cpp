// src/f4staging/f4blk_1421d0000_6_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <xmmintrin.h>

// @f4 0x1421d6840
namespace f4m_1421d6840 {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);
extern uint64_t DAT_1438cc190;

int FUN_1421d6840(int64_t *argument1,uint64_t argument2)
{
  int value1;
  int value2;
  uint8_t buffer48 [32];
  uint8_t buffer28 [24];
  uint64_t frame10;

  frame10 = DAT_1438cc190 ^ (uint64_t)buffer48;
  value2 = 0;
  value1 = (int32_t)(((Callback3R)(*(uint64_t *)(*argument1 + 0x48)))((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(buffer28)));
  while (value1 != 0) {
    value2 = value2 + 1;
    value1 = (int32_t)(((Callback3R)(*(uint64_t *)(*argument1 + 0x48)))((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(buffer28)));
  }
  return value2;
}
}   // namespace f4m_1421d6840

// @f4 0x1421d6cc0
namespace f4m_1421d6cc0 {
extern __m128 DAT_142ec9990;

namespace Scaleform
{
template <class T>
struct ArrayLHLayout // src: reasoned layout of the local-heap array
{
    T* Data;
    size_t Size;
    size_t Capacity;
};

namespace Render
{
template <class T>
class Matrix2x4; // src: PC_PDB_2019 0x1421d6cc0

template <class T>
struct RectData // src: PC_PDB_2019 0x1421d6cc0
{
    T x1, y1, x2, y2;
};

template <class T>
class Rect : public RectData<T> // src: PC_PDB_2019 0x1421d6cc0
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;

    static T Min(T left, T right) { return left > right ? right : left; }
    static T Max(T left, T right) { return left > right ? left : right; }

    Rect Union(const Rect& other) const
    {
        Rect result;
        const T left = Min(x1, other.x1);
        const T right = Max(x2, other.x2);
        const T top = Min(y1, other.y1);
        const T bottom = Max(y2, other.y2);
        result.x1 = left;
        result.x2 = right;
        result.y1 = top;
        result.y2 = bottom;
        return result;
    }


    void SetBoundsToEmpty()
    {
        _mm_store_ps(&x1, DAT_142ec9990);
    }

};

struct ShapePosInfo // src: reasoned path decoder state
{
    unsigned Pos;
    int StartX, StartY, LastX, LastY;
    unsigned FillBase, StrokeBase, NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Scale;
    bool Initialized;

    explicit ShapePosInfo(unsigned pos)
        : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0),
          NumFillBits(0), NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Scale(1.0f),
          Initialized(false)
    {
    }
};

struct FillStyleType;
struct StrokeStyleType;

enum ShapePathType // src: reasoned path traversal result
{
    Shape_EndShape = 0,
    Shape_NewPath,
    Shape_NewLayer
};

enum PathEdgeType : int;
enum BoundEdges // src: reasoned bounds mode
{
    Bound_OuterEdges = 0,
    Bound_FillEdges,
    Bound_AllEdges
};

class ShapeDataInterface // src: PC_PDB_2019 0x1420b3780
{
public:
    virtual ~ShapeDataInterface();
    virtual bool IsEmpty() const;
    virtual unsigned GetFillStyleCount() const;
    virtual unsigned GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned index, FillStyleType* style) const;
    virtual void GetStrokeStyle(unsigned index, StrokeStyleType* style) const;
    virtual unsigned GetStartingPos() const;
    virtual void Rewind() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const;
    virtual void SkipPathData(ShapePosInfo* pos) const;

private:
    int RefCount;
};

struct ShapeDataFloatLayout : ShapeDataInterface // src: reasoned layout of the morph path stream
{
    ArrayLHLayout<unsigned char> Data;
    ArrayLHLayout<FillStyleType> FillStyles;
    ArrayLHLayout<StrokeStyleType> StrokeStyles;
    size_t PathStart;
    size_t PathCount;
};

struct MorphShapeData // src: PC_PDB_2019 0x1421d52f0
{
    virtual ~MorphShapeData();
    int RefCount;
    ShapeDataInterface* pMorphTo;
    ArrayLHLayout<FillStyleType> FillStyles;
    ArrayLHLayout<StrokeStyleType> StrokeStyles;
    ShapeDataFloatLayout Shape1;
    ShapeDataFloatLayout Shape2;
};

class MeshProvider_KeySupport // src: PC_PDB_2019 0x1421d6cc0
{
protected:
    virtual ~MeshProvider_KeySupport();
    int RefCount;
    class MeshKeySet* pKeySet;
};

class ShapeMeshProvider : public MeshProvider_KeySupport // src: PC_PDB_2019 0x1421d6cc0
{
public:
    virtual Rect<float> GetBounds(const Matrix2x4<float>& m) const;

private:
    struct DrawLayerType;
    ArrayLHLayout<DrawLayerType> DrawLayers;
    ArrayLHLayout<unsigned> FillToStyleTable;
    ShapeDataInterface* pShapeData;
    MorphShapeData* pMorphData;
};

template <class Matrix>
void ExpandBoundsToPath(const ShapeDataInterface& shape, const Matrix& m, ShapePosInfo* pos,
                        float* coord, Rect<float>* bounds); // src: PC_PDB_2019 0x1421d2860

template <class Matrix>
void ExpandBoundsToStrokesSimplified(const ShapeDataInterface& shape, const Matrix& m,
                                     Rect<float>* bounds); // src: PC_PDB_2019 0x1421d3530

template <class Matrix>
Rect<float> ComputeBoundsFillAndStrokesSimplified(const ShapeDataInterface& shape, const Matrix& m,
                                                 BoundEdges edges); // src: PC_PDB_2019 0x1421d1000

// src: PC_PDB_2019 0x1421d22a0
template <class Matrix>
inline void ExpandBoundsToFill(const ShapeDataInterface& shape, const Matrix& m, Rect<float>* bounds,
                               BoundEdges edges)
{
    ShapePosInfo pos(shape.GetStartingPos());
    unsigned styles[3];
    float coord[6];
    while (shape.ReadPathInfo(&pos, coord, styles) != Shape_EndShape) {
        bool isBoundary = (styles[0] == 0) != (styles[1] == 0);
        switch (edges) {
        case Bound_FillEdges:
            isBoundary = styles[0] != styles[1];
            break;
        case Bound_AllEdges:
            isBoundary = true;
            break;
        default:
            break;
        }
        if (isBoundary)
            ExpandBoundsToPath(shape, m, &pos, coord, bounds);
        else
            shape.SkipPathData(&pos);
    }
}

template <class Matrix>
inline Rect<float> ComputeMorphBounds(const ShapeDataFloatLayout& shape, const Matrix& m, BoundEdges edges)
{
    __declspec(align(16)) Rect<float> bounds;
    bounds.SetBoundsToEmpty();
    ExpandBoundsToFill(shape, m, &bounds, edges);
    if (shape.GetStrokeStyleCount()) {
        shape.Rewind();
        ExpandBoundsToStrokesSimplified(shape, m, &bounds);
    }
    return bounds;
}

// src: PC_PDB_2019 0x1421d6cc0
Rect<float> ShapeMeshProvider::GetBounds(const Matrix2x4<float>& m) const
{
    if (pMorphData) {
        Rect<float> b1 = ComputeMorphBounds(pMorphData->Shape1, m, Bound_OuterEdges);
        Rect<float> b2 = ComputeMorphBounds(pMorphData->Shape2, m, Bound_OuterEdges);
        Rect<float> result = b1.Union(b2);
        return result;
    }
    return ComputeBoundsFillAndStrokesSimplified(*pShapeData, m, Bound_OuterEdges);
}
}
}
}   // namespace f4m_1421d6cc0
