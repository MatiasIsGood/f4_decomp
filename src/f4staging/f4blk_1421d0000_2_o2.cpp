// src/f4staging/f4blk_1421d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1421d2860
namespace f4m_1421d2860 {
// src: PC_PDB_2019 0x1421d2860 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Min, Max); forced inline because the library declares them so
        template <typename T>
        __forceinline const T Min(const T a, const T b)
        {
            return (a < b) ? a : b;
        }

        template <typename T>
        __forceinline const T Max(const T a, const T b)
        {
            return (b < a) ? a : b;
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

        struct ShapePosInfo;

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

        // src: PDB 1.10.155 (enumerators)
        enum PathEdgeType
        {
            Edge_EndPath = 0,
            Edge_LineTo = 1,
            Edge_QuadTo = 2,
            Edge_CubicTo = 3,
            Edge_MaxCoord = 6
        };

        struct FillStyleType;
        struct StrokeStyleType;

        // src: PDB 1.10.155 (slots 0 to 9)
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
        };
        // src: PDB 1.10.155 (members)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (base, constructor, ExpandToPoint)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }

            inline Rect<T>& ExpandToPoint(T x, T y);
        };

        template <class T>
        inline Rect<T>& Rect<T>::ExpandToPoint(T x, T y)
        {
            this->x1 = Alg::Min<T>(this->x1, x);
            this->y1 = Alg::Min<T>(this->y1, y);
            this->x2 = Alg::Max<T>(this->x2, x);
            this->y2 = Alg::Max<T>(this->y2, y);
            return *this;
        }

        namespace Math2D
        {
            // src: PDB 1.10.155 (enumerators)
            enum SegmentType
            {
                Seg_MoveTo = 0,
                Seg_LineTo = 1,
                Seg_QuadTo = 2,
                Seg_CubicTo = 3,
                Seg_EndPath = 4
            };

            // src: PDB 1.10.155 (helpers and their parameters)
            // the parameter of the quadratic's turning point in one coordinate, or -1 when it has none
            inline float QuadCurveExtremum(float x1, float x2, float x3)
            {
                float denominator = 2 * x2 - x1 - x3;
                return (denominator == 0) ? -1 : (x2 - x1) / denominator;
            }

            // the point at parameter t on a quadratic curve (de Casteljau)
            inline void PointOnQuadCurve(float x1, float y1, float x2, float y2, float x3, float y3, float t, float* x,
                                         float* y)
            {
                float ax = x1 + t * (x2 - x1);
                float ay = y1 + t * (y2 - y1);
                float bx = x2 + t * (x3 - x2);
                float by = y2 + t * (y3 - y2);
                *x = ax + t * (bx - ax);
                *y = ay + t * (by - ay);
            }

            // the point at parameter t on a cubic curve (de Casteljau)
            inline void PointOnCubicCurve(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                                          float t, float* x, float* y)
            {
                float ax = x1 + t * (x2 - x1);
                float ay = y1 + t * (y2 - y1);
                float bx = x2 + t * (x3 - x2);
                float by = y2 + t * (y3 - y2);
                float cx = x3 + t * (x4 - x3);
                float cy = y3 + t * (y4 - y3);

                float abx = ax + t * (bx - ax);
                float aby = ay + t * (by - ay);
                float bcx = bx + t * (cx - bx);
                float bcy = by + t * (cy - by);

                *x = abx + t * (bcx - abx);
                *y = aby + t * (bcy - aby);
            }

            // the parameters of the cubic's turning points in one coordinate (-1 where there is none): the roots of
            // its derivative, a quadratic; a nearly vanishing leading term leaves the linear case
            inline void CubicCurveExtremum(float x1, float x2, float x3, float x4, float* t1, float* t2)
            {
                float cubic = x4 - 3 * x3 + 3 * x2 - x1;
                float quadratic = x3 - 2 * x2 + x1;
                float linear = x2 - x1;
                float discriminant;
                float epsilon = 0.001f;
                *t1 = -1;
                *t2 = -1;

                if (fabsf(cubic) > epsilon)
                {
                    discriminant = quadratic * quadratic - cubic * linear;
                    if (discriminant > 0)
                    {
                        discriminant = sqrtf(discriminant);
                        *t1 = -(quadratic - discriminant) / cubic;
                        *t2 = -(quadratic + discriminant) / cubic;
                    }
                    else if (discriminant == 0)
                    {
                        *t1 = -quadratic / cubic;
                    }
                }
                else
                {
                    if (fabsf(quadratic) > epsilon)
                        *t1 = -linear / (2 * quadratic);
                }
            }
        }

        template <class Transformer>
        void ExpandBoundsToPath(const ShapeDataInterface& shape, const Transformer& trans, ShapePosInfo* pos, float* coord,
                                Rect<float>* bounds);

        // Grows bounds to one path of the shape, read from pos on and transformed: its points, and the turning points
        // of its curves.
        template <>
        void ExpandBoundsToPath<Matrix2x4<float> >(const ShapeDataInterface& shape, const Matrix2x4<float>& trans,
                                                   ShapePosInfo* pos, float* coord, Rect<float>* bounds)
        {
            trans.Transform(&coord[0], &coord[1]);
            bounds->ExpandToPoint(coord[0], coord[1]);
            float previousX = coord[0];
            float previousY = coord[1];

            PathEdgeType edgeKind;
            while ((edgeKind = shape.ReadEdge(pos, coord)) != Edge_EndPath)
            {
                if (edgeKind == Edge_LineTo)
                {
                    trans.Transform(&coord[0], &coord[1]);
                    bounds->ExpandToPoint(coord[0], coord[1]);
                    previousX = coord[0];
                    previousY = coord[1];
                }
                else if (edgeKind == Edge_QuadTo)
                {
                    trans.Transform(&coord[0], &coord[1]);
                    trans.Transform(&coord[2], &coord[3]);

                    float px, py, param;
                    param = Math2D::QuadCurveExtremum(previousX, coord[0], coord[2]);
                    if (param > 0 && param < 1)
                    {
                        Math2D::PointOnQuadCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], param, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }
                    param = Math2D::QuadCurveExtremum(previousY, coord[1], coord[3]);
                    if (param > 0 && param < 1)
                    {
                        Math2D::PointOnQuadCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], param, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }
                    bounds->ExpandToPoint(coord[2], coord[3]);
                    previousX = coord[2];
                    previousY = coord[3];
                }
                else if (edgeKind == Edge_CubicTo)
                {
                    trans.Transform(&coord[0], &coord[1]);
                    trans.Transform(&coord[2], &coord[3]);
                    // the game's code transforms coord[3] and coord[4] here (as the library does), not the last point
                    trans.Transform(&coord[3], &coord[4]);

                    float px, py, t1, t2;

                    Math2D::CubicCurveExtremum(previousX, coord[0], coord[2], coord[4], &t1, &t2);
                    if (t1 > 0 && t1 < 1)
                    {
                        Math2D::PointOnCubicCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], coord[4], coord[5],
                                                  t1, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }
                    if (t2 > 0 && t2 < 1)
                    {
                        Math2D::PointOnCubicCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], coord[4], coord[5],
                                                  t2, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }

                    Math2D::CubicCurveExtremum(previousY, coord[1], coord[3], coord[5], &t1, &t2);
                    if (t1 > 0 && t1 < 1)
                    {
                        Math2D::PointOnCubicCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], coord[4], coord[5],
                                                  t1, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }
                    if (t2 > 0 && t2 < 1)
                    {
                        Math2D::PointOnCubicCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], coord[4], coord[5],
                                                  t2, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }

                    bounds->ExpandToPoint(coord[4], coord[5]);
                    previousX = coord[4];
                    previousY = coord[5];
                }
            }
        }    }
}
}   // namespace f4m_1421d2860
