// src/f4staging/f4blk_1421d0000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421d05c0
namespace f4m_1421d05c0 {
// src: PC_PDB_2019 0x1421d05c0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter, local and enumerator names, layouts, base classes, template
// arguments)
namespace Scaleform
{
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
            ShapePosInfo()
                : Pos(0), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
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

        // src: PDB 1.10.155 (slots 0 to 6)
        class TessBase
        {
        public:
            virtual ~TessBase() {}
            virtual void Clear() = 0;
            virtual float GetLastX() const = 0;
            virtual float GetLastY() const = 0;
            virtual void AddVertex(float x, float y) = 0;
            virtual void ClosePath() = 0;
            virtual void FinalizePath(unsigned int, unsigned int, bool, bool) = 0;
        };

        // src: PDB 1.10.155 (base, methods and their parameters): collects stroke paths for sorting
        class StrokeSorter : public TessBase
        {
        public:
            virtual void Clear();
            virtual float GetLastX() const;
            virtual float GetLastY() const;
            virtual void AddVertex(float x, float y);
            virtual void ClosePath();
            virtual void FinalizePath(unsigned int closeFlag, unsigned int, bool, bool);

            void AddVertexNV(float x, float y, unsigned int segType = 1);
            void AddQuad(float x2, float y2, float x3, float y3);
            void AddCubic(float x2, float y2, float x3, float y3, float x4, float y4);
            void Sort();

            uint8_t unknown008[0xc8];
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

        // Collects into the generator's sorter the paths of one layer drawn with stroke style strokeStyleIdx, transformed;
        // the other paths are skipped. Stops at the end of the shape or at the next layer, leaving pos at its start, and
        // returns the kind of record it stopped at.
        template <>
        ShapePathType AddStrokeToSorter<Matrix2x4<float> >(const ShapeDataInterface& shape, ShapePosInfo* pos,
                                                         unsigned int strokeStyleIdx, const Matrix2x4<float>& trans,
                                                         StrokeGenerator* gen)
        {
            ShapePathType pathKind;
            ShapePosInfo start;
            float coord[Edge_MaxCoord];
            unsigned int styles[3];
            bool firstPath = true;

            gen->mStrokeSorter.Clear();
            for (;;)
            {
                start = *pos;
                pathKind = shape.ReadPathInfo(pos, coord, styles);

                if (pathKind == Shape_EndShape)
                {
                    *pos = start;
                    break;
                }

                if (pathKind == Shape_NewLayer && !firstPath)
                {
                    *pos = start;
                    break;
                }

                if (styles[2] == strokeStyleIdx)
                {
                    trans.Transform(&coord[0], &coord[1]);
                    gen->mStrokeSorter.AddVertexNV(coord[0], coord[1]);
                    PathEdgeType edgeKind;
                    while ((edgeKind = shape.ReadEdge(pos, coord)) != Edge_EndPath)
                    {
                        if (edgeKind == Edge_LineTo)
                        {
                            trans.Transform(&coord[0], &coord[1]);
                            gen->mStrokeSorter.AddVertexNV(coord[0], coord[1]);
                        }
                        else if (edgeKind == Edge_QuadTo)
                        {
                            trans.Transform(&coord[0], &coord[1]);
                            trans.Transform(&coord[2], &coord[3]);
                            gen->mStrokeSorter.AddQuad(coord[0], coord[1], coord[2], coord[3]);
                        }
                        else if (edgeKind == Edge_CubicTo)
                        {
                            trans.Transform(&coord[0], &coord[1]);
                            trans.Transform(&coord[2], &coord[3]);
                            trans.Transform(&coord[4], &coord[5]);
                            gen->mStrokeSorter.AddCubic(coord[0], coord[1], coord[2], coord[3], coord[4], coord[5]);
                        }
                    }
                    gen->mStrokeSorter.FinalizePath(0, 0, false, false);
                }
                else
                {
                    shape.SkipPathData(pos);
                }
                firstPath = false;
            }
            gen->mStrokeSorter.Sort();
            return pathKind;
        }
    }
}
}   // namespace f4m_1421d05c0

// @f4 0x1421d0b40
namespace f4m_1421d0b40 {
// src: PC_PDB_2019 0x1421d0b40 (function name)
// src: PDB 1.10.155 (class, member, method, parameter, local and enumerator names, layouts, base classes, template
// arguments)
namespace Scaleform
{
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
            ShapePosInfo()
                : Pos(0), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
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

        // src: PDB 1.10.155 (slots 0 to 4)
        class TransformerBase
        {
        public:
            virtual ~TransformerBase();
            virtual void Transform(float* x, float* y) const = 0;
            virtual float GetScale() const = 0;
            virtual float GetXScale() const = 0;
            virtual float GetYScale() const = 0;
        };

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

        // src: PDB 1.10.155 (slots 0 to 6)
        class TessBase
        {
        public:
            virtual ~TessBase() {}
            virtual void Clear() = 0;
            virtual float GetLastX() const = 0;
            virtual float GetLastY() const = 0;
            virtual void AddVertex(float x, float y) = 0;
            virtual void ClosePath() = 0;
            virtual void FinalizePath(unsigned int, unsigned int, bool, bool) = 0;
        };

        // src: PDB 1.10.155 (base, methods and their parameters): collects stroke paths for sorting
        class StrokeSorter : public TessBase
        {
        public:
            virtual void Clear();
            virtual float GetLastX() const;
            virtual float GetLastY() const;
            virtual void AddVertex(float x, float y);
            virtual void ClosePath();
            virtual void FinalizePath(unsigned int closeFlag, unsigned int, bool, bool);

            void AddVertexNV(float x, float y, unsigned int segType = 1);
            void AddQuad(float x2, float y2, float x3, float y3);
            void AddCubic(float x2, float y2, float x3, float y3, float x4, float y4);
            void Sort();

            uint8_t unknown008[0xc8];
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

        // Collects into the generator's sorter the paths of one layer drawn with stroke style strokeStyleIdx, transformed;
        // the other paths are skipped. Stops at the end of the shape or at the next layer, leaving pos at its start, and
        // returns the kind of record it stopped at.
        template <>
        ShapePathType AddStrokeToSorter<TransformerBase>(const ShapeDataInterface& shape, ShapePosInfo* pos,
                                                       unsigned int strokeStyleIdx, const TransformerBase& trans,
                                                       StrokeGenerator* gen)
        {
            ShapePathType pathKind;
            ShapePosInfo start;
            float coord[Edge_MaxCoord];
            unsigned int styles[3];
            bool firstPath = true;

            gen->mStrokeSorter.Clear();
            for (;;)
            {
                start = *pos;
                pathKind = shape.ReadPathInfo(pos, coord, styles);

                if (pathKind == Shape_EndShape)
                {
                    *pos = start;
                    break;
                }

                if (pathKind == Shape_NewLayer && !firstPath)
                {
                    *pos = start;
                    break;
                }

                if (styles[2] == strokeStyleIdx)
                {
                    trans.Transform(&coord[0], &coord[1]);
                    gen->mStrokeSorter.AddVertexNV(coord[0], coord[1]);
                    PathEdgeType edgeKind;
                    while ((edgeKind = shape.ReadEdge(pos, coord)) != Edge_EndPath)
                    {
                        if (edgeKind == Edge_LineTo)
                        {
                            trans.Transform(&coord[0], &coord[1]);
                            gen->mStrokeSorter.AddVertexNV(coord[0], coord[1]);
                        }
                        else if (edgeKind == Edge_QuadTo)
                        {
                            trans.Transform(&coord[0], &coord[1]);
                            trans.Transform(&coord[2], &coord[3]);
                            gen->mStrokeSorter.AddQuad(coord[0], coord[1], coord[2], coord[3]);
                        }
                        else if (edgeKind == Edge_CubicTo)
                        {
                            trans.Transform(&coord[0], &coord[1]);
                            trans.Transform(&coord[2], &coord[3]);
                            trans.Transform(&coord[4], &coord[5]);
                            gen->mStrokeSorter.AddCubic(coord[0], coord[1], coord[2], coord[3], coord[4], coord[5]);
                        }
                    }
                    gen->mStrokeSorter.FinalizePath(0, 0, false, false);
                }
                else
                {
                    shape.SkipPathData(pos);
                }
                firstPath = false;
            }
            gen->mStrokeSorter.Sort();
            return pathKind;
        }
    }
}
}   // namespace f4m_1421d0b40
