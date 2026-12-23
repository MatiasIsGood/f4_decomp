// src/f4staging/f4blk_1421d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1421d1000
namespace f4m_1421d1000 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    unsigned int m8; // +0x8
    unsigned int mc; // +0xc
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual int vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
};

void FUN_1421d22a0(void*, void*, Object*);
void FUN_1421d3530(void*, void*, void*);

void* FUN_1421d1000(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg1->m0 = 0x7149f2ca;
    apArg1->m4 = 0x7149f2ca;
    apArg1->m8 = 0xf149f2ca;
    apArg1->mc = 0xf149f2ca;
    FUN_1421d22a0(apArg2, apArg3, apArg1);
    if (apArg2->vf3() != 0)
    {
        apArg2->vf7();
        FUN_1421d3530(apArg2, apArg3, apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421d1000

// @f4 0x1421d1230
namespace f4m_1421d1230 {
// src: PC_PDB_2019 0x1421d1230 (function name)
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
        class LinearHeap;

        // src: PDB 1.10.155 (enumerators)
        enum ShapePathType
        {
            Shape_EndShape = 0,
            Shape_NewPath = 1,
            Shape_NewLayer = 2
        };

        struct ShapePosInfo;
        class ShapeDataInterface;

        template <class T>
        class Matrix2x4;

        // src: PDB 1.10.155 (members)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (base, constructor, SetRect, ExpandToPoint, IsNormal)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }

            void SetRect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }

            inline Rect<T>& ExpandToPoint(T x, T y);
            bool IsNormal() const { return (this->x2 >= this->x1) && (this->y2 >= this->y1); }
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

        // src: PDB 1.10.155 (members, GetSize, operator[]): pages of 1 << Shift elements
        template <class T, unsigned int Shift, unsigned int PoolGrowth>
        class ArrayPaged
        {
        public:
            unsigned __int64 GetSize() const { return Size; }
            const T& operator[](unsigned __int64 index) const { return Pages[index >> Shift][index & ((1 << Shift) - 1)]; }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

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

        // src: PDB 1.10.155 (members, accessors): the sorted stroke paths; a path's vertex count keeps flags in its top
        // bits, and a vertex index past the count wraps to the path's start
        class StrokeSorter
        {
        public:
            struct VertexType
            {
                float x;
                float y;
                float Dist;
                unsigned char segType;
                bool snapX;
                bool snapY;
            };

            struct PathType
            {
                unsigned int start;
                unsigned int numVer;
            };

            unsigned int GetPathCount() const { return (unsigned int)OutPaths.GetSize(); }

            unsigned int GetVertexCount(unsigned int pathIndex) const { return OutPaths[pathIndex].numVer & 0x0FFFFFFF; }

            const VertexType& GetVertex(unsigned int pathIndex, unsigned int vertexIndex) const
            {
                const PathType& path = OutPaths[pathIndex];
                unsigned int count = path.numVer & 0x0FFFFFFF;
                return OutVertices[path.start + ((vertexIndex < count) ? vertexIndex : vertexIndex - count)];
            }

            uint8_t unknown000[0x78];
            ArrayPaged<VertexType, 4, 16> OutVertices;
            ArrayPaged<PathType, 4, 16> OutPaths;
            unsigned int LastVertex;
        };

        // src: PDB 1.10.155 (member)
        struct StrokeGenerator
        {
            uint8_t unknown000[0xa8];
            StrokeSorter mStrokeSorter;
        };

        template <class Transformer>
        ShapePathType AddStrokeToSorter(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned int strokeStyleIdx,
                                        const Transformer& trans, StrokeGenerator* gen);

        // The bounds of a stroke with round joins and caps: the bounds of its sorted paths (curves by their end points
        // and turning points) grown by half the stroke width.
        template <class Transformer>
        Rect<float> ComputeBoundsRoundStrokeSorter(const ShapeDataInterface& shape, ShapePosInfo* pos,
                                                   unsigned int strokeStyleIdx, const Transformer& trans, float scaledWidth,
                                                   StrokeGenerator* gen);

        template <>
        Rect<float> ComputeBoundsRoundStrokeSorter<Matrix2x4<float> >(const ShapeDataInterface& shape, ShapePosInfo* pos,
                                                                    unsigned int strokeStyleIdx,
                                                                    const Matrix2x4<float>& trans, float scaledWidth,
                                                                    StrokeGenerator* gen)
        {
            Rect<float> box(1e30f, 1e30f, -1e30f, -1e30f);
            AddStrokeToSorter(shape, pos, strokeStyleIdx, trans, gen);

            unsigned int pathIndex, vertexIndex;
            for (pathIndex = 0; pathIndex < gen->mStrokeSorter.GetPathCount(); ++pathIndex)
            {
                unsigned int count = gen->mStrokeSorter.GetVertexCount(pathIndex);
                float previousX = 0;
                float previousY = 0;
                for (vertexIndex = 0; vertexIndex < count;)
                {
                    const StrokeSorter::VertexType& point1 = gen->mStrokeSorter.GetVertex(pathIndex, vertexIndex++);

                    if (point1.segType == Math2D::Seg_MoveTo || point1.segType == Math2D::Seg_LineTo)
                    {
                        box.ExpandToPoint(previousX = point1.x, previousY = point1.y);
                    }
                    else if (point1.segType == Math2D::Seg_QuadTo)
                    {
                        const StrokeSorter::VertexType& point2 = gen->mStrokeSorter.GetVertex(pathIndex, vertexIndex++);
                        float px, py, param;
                        param = Math2D::QuadCurveExtremum(previousX, point1.x, point2.x);
                        if (param > 0 && param < 1)
                        {
                            Math2D::PointOnQuadCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, param, &px, &py);
                            box.ExpandToPoint(px, py);
                        }
                        param = Math2D::QuadCurveExtremum(previousY, point1.y, point2.y);
                        if (param > 0 && param < 1)
                        {
                            Math2D::PointOnQuadCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, param, &px, &py);
                            box.ExpandToPoint(px, py);
                        }
                        box.ExpandToPoint(point2.x, point2.y);
                        previousX = point2.x;
                        previousY = point2.y;
                    }
                    else if (point1.segType == Math2D::Seg_CubicTo)
                    {
                        const StrokeSorter::VertexType& point2 = gen->mStrokeSorter.GetVertex(pathIndex, vertexIndex++);
                        const StrokeSorter::VertexType& point3 = gen->mStrokeSorter.GetVertex(pathIndex, vertexIndex++);

                        float px, py, t1, t2;
                        Math2D::CubicCurveExtremum(previousX, point1.x, point2.x, point3.x, &t1, &t2);
                        if (t1 > 0 && t1 < 1)
                        {
                            Math2D::PointOnCubicCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, point3.x, point3.y, t1, &px, &py);
                            box.ExpandToPoint(px, py);
                        }
                        if (t2 > 0 && t2 < 1)
                        {
                            Math2D::PointOnCubicCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, point3.x, point3.y, t2, &px, &py);
                            box.ExpandToPoint(px, py);
                        }

                        Math2D::CubicCurveExtremum(previousY, point1.y, point2.y, point3.y, &t1, &t2);
                        if (t1 > 0 && t1 < 1)
                        {
                            Math2D::PointOnCubicCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, point3.x, point3.y, t1, &px, &py);
                            box.ExpandToPoint(px, py);
                        }
                        if (t2 > 0 && t2 < 1)
                        {
                            Math2D::PointOnCubicCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, point3.x, point3.y, t2, &px, &py);
                            box.ExpandToPoint(px, py);
                        }
                        box.ExpandToPoint(point3.x, point3.y);
                        previousX = point3.x;
                        previousY = point3.y;
                    }
                }
            }

            if (box.IsNormal())
            {
                scaledWidth /= 2;
                box.x1 -= scaledWidth;
                box.y1 -= scaledWidth;
                box.x2 += scaledWidth;
                box.y2 += scaledWidth;
            }
            return box;
        }
    }
}
}   // namespace f4m_1421d1230
