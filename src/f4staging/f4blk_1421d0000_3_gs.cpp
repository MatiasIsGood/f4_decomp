// src/f4staging/f4blk_1421d0000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421d33b0
namespace f4m_1421d33b0 {
// src: PC_PDB_2019 0x1421d33b0 (function name)
// src: PDB 1.10.155 (class, struct, member, method, enumerator, parameter and local names, layouts, template
// arguments)
namespace Scaleform
{
    namespace Render
    {
        template <class Element>
        class Matrix2x4;
        template <class Element>
        class Rect;
        struct StrokeGenerator;
        struct ToleranceParams;
        struct FillStyleType;
        struct StrokeStyleType;

        // src: PDB 1.10.155 (enumerators)
        enum ShapePathType
        {
            Shape_EndShape = 0,
            Shape_NewPath = 1,
            Shape_NewLayer = 2
        };

        // src: PDB 1.10.155 (enumerators)
        enum PathEdgeType
        {
            Edge_EndPath = 0,
            Edge_LineTo = 1,
            Edge_QuadTo = 2,
            Edge_CubicTo = 3,
            Edge_MaxCoord = 6
        };

        // src: PDB 1.10.155 (members, constructors and their parameter): a reading position in a shape's data
        struct ShapePosInfo
        {
            unsigned Pos;
            int StartX;
            int StartY;
            int LastX;
            int LastY;
            unsigned FillBase;
            unsigned StrokeBase;
            unsigned NumFillBits;
            unsigned NumStrokeBits;
            unsigned Fill0;
            unsigned Fill1;
            unsigned Stroke;
            float Sfactor;
            bool Initialized;

            ShapePosInfo()
                : Pos(0), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
                  NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            ShapePosInfo(unsigned pos)
                : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
                  NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }
        };

        // src: PDB 1.10.155 (virtual slots 0 to 10 and their names). Its reference-counted base (RefCountBase in the
        // PDB) is not declared: what it adds after the vtable pointer is the untouched range at 0x8.
        class ShapeDataInterface
        {
        public:
            virtual ~ShapeDataInterface();
            virtual bool IsEmpty() const;
            virtual unsigned GetFillStyleCount() const = 0;
            virtual unsigned GetStrokeStyleCount() const = 0;
            virtual void GetFillStyle(unsigned, FillStyleType*) const = 0;
            virtual void GetStrokeStyle(unsigned, StrokeStyleType*) const = 0;
            virtual unsigned GetStartingPos() const = 0;
            virtual void Rewind() const;
            virtual ShapePathType ReadPathInfo(ShapePosInfo*, float*, unsigned*) const = 0;
            virtual PathEdgeType ReadEdge(ShapePosInfo*, float*) const = 0;
            virtual void SkipPathData(ShapePosInfo*) const;

        private:
            uint8_t unknown008[0x8];
        };

        template <class Placement>
        void ExpandBoundsToLayerStrokes(const ShapeDataInterface& shape, ShapePosInfo* pos, const Placement& trans,
                                        StrokeGenerator* gen, const ToleranceParams& tol, Rect<float>* bounds);

        template <class Placement>
        void ExpandBoundsToStrokes(const ShapeDataInterface& shape, const Placement& trans, StrokeGenerator* gen,
                                   const ToleranceParams& tol, Rect<float>* bounds);

        // Expands bounds by the strokes of every layer of shape: each time a layer starts, the position is put back
        // to its start and the layer is measured from there.
        template <>
        void ExpandBoundsToStrokes<Matrix2x4<float> >(const ShapeDataInterface& shape, const Matrix2x4<float>& trans,
                                                      StrokeGenerator* gen, const ToleranceParams& tol,
                                                      Rect<float>* bounds)
        {
            ShapePosInfo pos(shape.GetStartingPos());
            ShapePosInfo layerStart;
            float coord[Edge_MaxCoord];
            unsigned styles[3];

            for (;;)
            {
                layerStart = pos;
                if (shape.ReadPathInfo(&pos, coord, styles) == Shape_EndShape)
                {
                    break;
                }

                pos = layerStart;
                ExpandBoundsToLayerStrokes(shape, &pos, trans, gen, tol, bounds);
            }
        }
    }
}
}   // namespace f4m_1421d33b0

// @f4 0x1421d3530
namespace f4m_1421d3530 {
// src: PC_PDB_2019 0x1421d3530 (function name)
// src: PDB 1.10.155 (class, struct, member, method, enumerator, parameter and local names, layouts, template
// arguments)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (function names and parameters)
        template <class Operand>
        inline const Operand Min(const Operand a, const Operand b)
        {
            return (a < b) ? a : b;
        }

        template <class Operand>
        inline const Operand Max(const Operand a, const Operand b)
        {
            return (b < a) ? a : b;
        }
    }
    namespace Render
    {
        template <class Element>
        class Matrix2x4;
        struct StrokeGenerator;
        struct ToleranceParams;
        struct FillStyleType;
        struct StrokeStyleType;

        // src: PDB 1.10.155 (enumerators)
        enum ShapePathType
        {
            Shape_EndShape = 0,
            Shape_NewPath = 1,
            Shape_NewLayer = 2
        };

        // src: PDB 1.10.155 (enumerators)
        enum PathEdgeType
        {
            Edge_EndPath = 0,
            Edge_LineTo = 1,
            Edge_QuadTo = 2,
            Edge_CubicTo = 3,
            Edge_MaxCoord = 6
        };

        // src: PDB 1.10.155 (members, constructors and their parameter): a reading position in a shape's data
        struct ShapePosInfo
        {
            unsigned Pos;
            int StartX;
            int StartY;
            int LastX;
            int LastY;
            unsigned FillBase;
            unsigned StrokeBase;
            unsigned NumFillBits;
            unsigned NumStrokeBits;
            unsigned Fill0;
            unsigned Fill1;
            unsigned Stroke;
            float Sfactor;
            bool Initialized;

            ShapePosInfo()
                : Pos(0), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
                  NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            ShapePosInfo(unsigned pos)
                : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
                  NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }
        };

        // src: PDB 1.10.155 (virtual slots 0 to 10 and their names). Its reference-counted base (RefCountBase in the
        // PDB) is not declared: what it adds after the vtable pointer is the untouched range at 0x8.
        class ShapeDataInterface
        {
        public:
            virtual ~ShapeDataInterface();
            virtual bool IsEmpty() const;
            virtual unsigned GetFillStyleCount() const = 0;
            virtual unsigned GetStrokeStyleCount() const = 0;
            virtual void GetFillStyle(unsigned, FillStyleType*) const = 0;
            virtual void GetStrokeStyle(unsigned, StrokeStyleType*) const = 0;
            virtual unsigned GetStartingPos() const = 0;
            virtual void Rewind() const;
            virtual ShapePathType ReadPathInfo(ShapePosInfo*, float*, unsigned*) const = 0;
            virtual PathEdgeType ReadEdge(ShapePosInfo*, float*) const = 0;
            virtual void SkipPathData(ShapePosInfo*) const;

        private:
            uint8_t unknown008[0x8];
        };

        template <class Element>
        class RectData;

        // src: PDB 1.10.155 (members). The float form starts on a 16-byte boundary, as the library declares it for its
        // SIMD builds.
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, methods and their parameters)
        template <class Element>
        class Rect : public RectData<Element>
        {
        public:
            bool IsNormal() const { return this->x2 >= this->x1 && this->y2 >= this->y1; }

            Rect& ExpandToPoint(Element x, Element y)
            {
                this->x1 = Alg::Min<Element>(this->x1, x);
                this->y1 = Alg::Min<Element>(this->y1, y);
                this->x2 = Alg::Max<Element>(this->x2, x);
                this->y2 = Alg::Max<Element>(this->y2, y);
                return *this;
            }
        };

        template <class Placement>
        Rect<float> ComputeBoundsRoundStroke(const ShapeDataInterface& shape, const Placement& trans, ShapePosInfo* pos,
                                             float* coord, unsigned* styles);

        template <class Placement>
        void ExpandBoundsToStrokesSimplified(const ShapeDataInterface& shape, const Placement& trans,
                                             Rect<float>* bounds);

        // Expands bounds by the strokes of shape, each path's stroke taken as round (the cheap estimate): a path
        // with a line style adds its round-stroke bounds; a path without one is skipped.
        template <>
        void ExpandBoundsToStrokesSimplified<Matrix2x4<float> >(const ShapeDataInterface& shape,
                                                                const Matrix2x4<float>& trans, Rect<float>* bounds)
        {
            ShapePosInfo pos(shape.GetStartingPos());
            float coord[Edge_MaxCoord];
            unsigned styles[3];

            while (shape.ReadPathInfo(&pos, coord, styles) != Shape_EndShape)
            {
                if (styles[2])
                {
                    Rect<float> b2 = ComputeBoundsRoundStroke(shape, trans, &pos, coord, styles);
                    if (b2.IsNormal())
                    {
                        bounds->ExpandToPoint(b2.x1, b2.y1);
                        bounds->ExpandToPoint(b2.x2, b2.y2);
                    }
                }
                else
                {
                    shape.SkipPathData(&pos);
                }
            }
        }
    }
}
}   // namespace f4m_1421d3530

// @f4 0x1421d36e0
namespace f4m_1421d36e0 {
// src: PC_PDB_2019 0x1421d36e0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter, local and enumerator names, layouts, base classes, template
// arguments)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Swap and its parameters)
        template <typename T>
        inline void Swap(T& a, T& b)
        {
            T saved(a);
            a = b;
            b = saved;
        }
    }

    namespace Render
    {
        // src: PDB 1.10.155 (enumerators)
        enum ShapePathType
        {
            Shape_EndShape = 0,
            Shape_NewPath = 1,
            Shape_NewLayer = 2
        };

        // src: PDB 1.10.155 (enumerators)
        enum PathEdgeType
        {
            Edge_EndPath = 0,
            Edge_LineTo = 1,
            Edge_QuadTo = 2,
            Edge_CubicTo = 3,
            Edge_MaxCoord = 6
        };

        // src: PDB 1.10.155 (members, constructors): a reading position in packed shape data
        struct ShapePosInfo
        {
            ShapePosInfo(unsigned int position)
                : Pos(position), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
                  NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            unsigned int Pos;
            int StartX;
            int StartY;
            int LastX;
            int LastY;
            unsigned int FillBase;
            unsigned int StrokeBase;
            unsigned int NumFillBits;
            unsigned int NumStrokeBits;
            unsigned int Fill0;
            unsigned int Fill1;
            unsigned int Stroke;
            float Sfactor;
            bool Initialized;
        };

        // src: PDB 1.10.155 (members)
        template <class T>
        struct Matrix2x4Data
        {
            T M[2][4];
        };

        // src: PDB 1.10.155 (base, Transform)
        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            inline void Transform(T* x, T* y) const;
        };

        // the point through the matrix: rotation and scale, then translation
        template <class T>
        inline void Matrix2x4<T>::Transform(T* x, T* y) const
        {
            T originalX = *x;
            T originalY = *y;
            *x = this->M[0][0] * originalX + this->M[0][1] * originalY + this->M[0][3];
            *y = this->M[1][0] * originalX + this->M[1][1] * originalY + this->M[1][3];
        }

        struct FillStyleType;
        struct StrokeStyleType;

        // src: PDB 1.10.155 (slots 0 to 10)
        class ShapeDataInterface
        {
        public:
            virtual ~ShapeDataInterface();
            virtual bool IsEmpty() const;
            virtual unsigned int GetFillStyleCount() const = 0;
            virtual unsigned int GetStrokeStyleCount() const = 0;
            virtual void GetFillStyle(unsigned int idx, FillStyleType* p) const = 0;
            virtual void GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const = 0;
            virtual unsigned int GetStartingPos() const = 0;
            virtual void Rewind() const;
            virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned int* styles) const = 0;
            virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const = 0;
            virtual void SkipPathData(ShapePosInfo* pos) const;
        };

        namespace Math2D
        {
            // src: PDB 1.10.155 (CrossProduct and its parameters): positive when (x, y) lies to one side of the line
            // from (x1, y1) to (x2, y2)
            inline float CrossProduct(float x1, float y1, float x2, float y2, float x, float y)
            {
                return (x - x2) * (y2 - y1) - (y - y2) * (x2 - x1);
            }

            int CheckQuadraticIntersection(int styleCount, float x1, float y1, float x2, float y2, float x3, float y3,
                                           float x, float y);
            int CheckCubicIntersection(int styleCount, float x1, float y1, float x2, float y2, float x3, float y3,
                                       float x4, float y4, float x, float y);
        }

        template <class Transformer>
        bool HitTestFill(const ShapeDataInterface& shape, const Transformer& trans, float x, float y);

        // Whether (x, y) is inside a fill of the shape: counts, per layer, the crossings of the outer paths (those
        // with exactly one empty fill side) on one side of the point; an odd count is a hit.
        template <>
        bool HitTestFill<Matrix2x4<float> >(const ShapeDataInterface& shape, const Matrix2x4<float>& trans, float x,
                                            float y)
        {
            ShapePosInfo pos(shape.GetStartingPos());
            ShapePathType pathKind;
            float coord[Edge_MaxCoord];
            unsigned int styles[3];
            int parity = 0;

            while ((pathKind = shape.ReadPathInfo(&pos, coord, styles)) != Shape_EndShape)
            {
                if (pathKind == Shape_NewLayer)
                {
                    if (parity)
                        return true;
                    parity = 0;
                }

                if ((styles[0] == 0) != (styles[1] == 0))
                {
                    trans.Transform(&coord[0], &coord[1]);
                    float previousX = coord[0];
                    float previousY = coord[1];
                    float lowX, lowY, highX, highY;
                    PathEdgeType edgeKind;
                    while ((edgeKind = shape.ReadEdge(&pos, coord)) != Edge_EndPath)
                    {
                        if (edgeKind == Edge_LineTo)
                        {
                            trans.Transform(&coord[0], &coord[1]);
                            lowX = previousX;
                            lowY = previousY;
                            highX = coord[0];
                            highY = coord[1];
                            if (lowY > highY)
                            {
                                Alg::Swap(lowX, highX);
                                Alg::Swap(lowY, highY);
                            }
                            if (y >= lowY && y < highY && Math2D::CrossProduct(lowX, lowY, highX, highY, x, y) > 0)
                            {
                                parity ^= 1;
                            }
                            previousX = coord[0];
                            previousY = coord[1];
                        }
                        else if (edgeKind == Edge_QuadTo)
                        {
                            trans.Transform(&coord[0], &coord[1]);
                            trans.Transform(&coord[2], &coord[3]);
                            parity = Math2D::CheckQuadraticIntersection(parity, previousX, previousY, coord[0],
                                                                            coord[1], coord[2], coord[3], x, y);
                            previousX = coord[2];
                            previousY = coord[3];
                        }
                        else if (edgeKind == Edge_CubicTo)
                        {
                            trans.Transform(&coord[0], &coord[1]);
                            trans.Transform(&coord[2], &coord[3]);
                            trans.Transform(&coord[4], &coord[5]);
                            parity = Math2D::CheckCubicIntersection(parity, previousX, previousY, coord[0],
                                                                        coord[1], coord[2], coord[3], coord[4],
                                                                        coord[5], x, y);
                            previousX = coord[4];
                            previousY = coord[5];
                        }
                    }
                }
                else
                {
                    shape.SkipPathData(&pos);
                }
            }
            return parity != 0;
        }
    }
}
}   // namespace f4m_1421d36e0

// @f4 0x1421d3bd0
namespace f4m_1421d3bd0 {
namespace Scaleform {
namespace Render {
struct ShapePosInfo {
  unsigned Pos;
  int StartX, StartY, LastX, LastY;
  unsigned FillBase, StrokeBase, NumFillBits, NumStrokeBits, Fill0, Fill1,
      Stroke;
  float Sfactor;
  bool Initialized;
  explicit ShapePosInfo(unsigned pos)
      : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0),
        StrokeBase(0), NumFillBits(0), NumStrokeBits(0), Fill0(0), Fill1(0),
        Stroke(0), Sfactor(1.0f), Initialized(false) {}
};
class ShapeDataInterface {
public:
  struct Operations {
    void *styleMethods[6];
    unsigned (*GetStartingPos)(const ShapeDataInterface *);
    void *rewind;
    int (*ReadPathInfo)(const ShapeDataInterface *, ShapePosInfo *, float *,
                        unsigned *);
    int (*ReadEdge)(const ShapeDataInterface *, ShapePosInfo *, float *);
    void (*SkipPathData)(const ShapeDataInterface *, ShapePosInfo *);
  } *methods;
};
class TransformerBase {
public:
  virtual ~TransformerBase();
  virtual void Transform(float *x, float *y) const = 0;
};
namespace Math2D {
int CheckQuadraticIntersection(int, float, float, float, float, float, float,
                               float, float);
int CheckCubicIntersection(int, float, float, float, float, float, float, float,
                           float, float, float);
} // namespace Math2D
template <class Transformer>
bool HitTestFill(const ShapeDataInterface &, const Transformer &, float, float);
// src: PC_PDB_2019 0x1421d3bd0
template <>
bool HitTestFill<TransformerBase>(const ShapeDataInterface &shape,
                                  const TransformerBase &trans, float x,
                                  float y) {
  ShapePosInfo pos(shape.methods->GetStartingPos(&shape));
  unsigned styles[3];
  float coord[6];
  int count = 0;
  while (int path = shape.methods->ReadPathInfo(&shape, &pos, coord, styles)) {
    if (path == 2) {
      if (count)
        return true;
      count = 0;
    }
    if ((!styles[0]) != (!styles[1])) {
      trans.Transform(coord, coord + 1);
      float lastX = coord[0], lastY = coord[1];
      while (int edge = shape.methods->ReadEdge(&shape, &pos, coord)) {
        if (edge == 1) {
          trans.Transform(coord, coord + 1);
          float x1 = lastX, y1 = lastY, x2 = coord[0], y2 = coord[1];
          if (y1 > y2) {
            float t = x1;
            x1 = x2;
            x2 = t;
            t = y1;
            y1 = y2;
            y2 = t;
          }
          if (y >= y1 && y < y2 &&
              (x - x2) * (y2 - y1) - (y - y2) * (x2 - x1) > 0)
            count ^= 1;
          lastX = coord[0];
          lastY = coord[1];
        } else if (edge == 2) {
          trans.Transform(coord, coord + 1);
          trans.Transform(coord + 2, coord + 3);
          count = Math2D::CheckQuadraticIntersection(count, lastX, lastY,
                                                     coord[0], coord[1],
                                                     coord[2], coord[3], x, y);
          lastX = coord[2];
          lastY = coord[3];
        } else if (edge == 3) {
          trans.Transform(coord, coord + 1);
          trans.Transform(coord + 2, coord + 3);
          trans.Transform(coord + 4, coord + 5);
          count = Math2D::CheckCubicIntersection(count, lastX, lastY, coord[0],
                                                 coord[1], coord[2], coord[3],
                                                 coord[4], coord[5], x, y);
          lastX = coord[4];
          lastY = coord[5];
        }
      }
    } else
      shape.methods->SkipPathData(&shape, &pos);
  }
  return count != 0;
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421d3bd0
