// src/f4staging/f4blk_1423c0000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1423cd050
namespace f4m_1423cd050 {
// src: PC_PDB_2019 0x1423cd050 (function name)
// src: PDB 1.10.155 (class, member, method, enumerator, parameter and local names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        template <class Element>
        class Matrix2x4;
        class TreeNode;

        namespace ContextImpl
        {
            class Context;
        }

        template <class Element>
        class Matrix3x4Data;

        // src: PDB 1.10.155 (member). The float form's rows start on a 16-byte boundary, as the library declares it for
        // its SIMD builds.
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set)
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            Matrix3x4(NoInitType) {}
            Matrix3x4(const Matrix3x4& mat) { *this = mat; }

            const Matrix3x4& operator=(const Matrix3x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix3x4& mat) { Set(&mat.M[0][0], 12); }
        };

        // src: PDB 1.10.155 (function name and parameter): one pixel is 20 twips
        template <class Amount>
        Amount PixelsToTwips(Amount x)
        {
            return Amount(x * Amount(20.));
        }

        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set, SetIdentity, Clear,
        // MultiplyMatrix, MultiplyMatrix_NonOpt and its parameters, Translation and its parameters, Append and Prepend
        // with their parameter and local, the conversion to Matrix3x4<float>)
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            Matrix4x4() { SetIdentity(); }
            Matrix4x4(const Matrix4x4& mat) { *this = mat; }

            const Matrix4x4& operator=(const Matrix4x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix4x4& mat) { Set(&mat.M[0][0], 16); }
            void Clear() { memset(this->M, 0, sizeof(this->M)); }

            void SetIdentity()
            {
                Clear();
                this->M[0][0] = 1;
                this->M[1][1] = 1;
                this->M[2][2] = 1;
                this->M[3][3] = 1;
            }

            // MultiplyMatrix_NonOpt is defined here in the class; the game's code calls its out-of-line copy (src:
            // PC_PDB_2019 0x1423cb0b0).
            void MultiplyMatrix(const Matrix4x4& m1, const Matrix4x4& m2) { MultiplyMatrix_NonOpt(m1, m2); }

            // this = m1 * m2
            void MultiplyMatrix_NonOpt(const Matrix4x4& m1, const Matrix4x4& m2)
            {
                this->M[0][0] = m1.M[0][0] * m2.M[0][0] + m1.M[0][1] * m2.M[1][0] + m1.M[0][2] * m2.M[2][0] + m1.M[0][3] * m2.M[3][0];
                this->M[0][1] = m1.M[0][0] * m2.M[0][1] + m1.M[0][1] * m2.M[1][1] + m1.M[0][2] * m2.M[2][1] + m1.M[0][3] * m2.M[3][1];
                this->M[0][2] = m1.M[0][0] * m2.M[0][2] + m1.M[0][1] * m2.M[1][2] + m1.M[0][2] * m2.M[2][2] + m1.M[0][3] * m2.M[3][2];
                this->M[0][3] = m1.M[0][0] * m2.M[0][3] + m1.M[0][1] * m2.M[1][3] + m1.M[0][2] * m2.M[2][3] + m1.M[0][3] * m2.M[3][3];

                this->M[1][0] = m1.M[1][0] * m2.M[0][0] + m1.M[1][1] * m2.M[1][0] + m1.M[1][2] * m2.M[2][0] + m1.M[1][3] * m2.M[3][0];
                this->M[1][1] = m1.M[1][0] * m2.M[0][1] + m1.M[1][1] * m2.M[1][1] + m1.M[1][2] * m2.M[2][1] + m1.M[1][3] * m2.M[3][1];
                this->M[1][2] = m1.M[1][0] * m2.M[0][2] + m1.M[1][1] * m2.M[1][2] + m1.M[1][2] * m2.M[2][2] + m1.M[1][3] * m2.M[3][2];
                this->M[1][3] = m1.M[1][0] * m2.M[0][3] + m1.M[1][1] * m2.M[1][3] + m1.M[1][2] * m2.M[2][3] + m1.M[1][3] * m2.M[3][3];

                this->M[2][0] = m1.M[2][0] * m2.M[0][0] + m1.M[2][1] * m2.M[1][0] + m1.M[2][2] * m2.M[2][0] + m1.M[2][3] * m2.M[3][0];
                this->M[2][1] = m1.M[2][0] * m2.M[0][1] + m1.M[2][1] * m2.M[1][1] + m1.M[2][2] * m2.M[2][1] + m1.M[2][3] * m2.M[3][1];
                this->M[2][2] = m1.M[2][0] * m2.M[0][2] + m1.M[2][1] * m2.M[1][2] + m1.M[2][2] * m2.M[2][2] + m1.M[2][3] * m2.M[3][2];
                this->M[2][3] = m1.M[2][0] * m2.M[0][3] + m1.M[2][1] * m2.M[1][3] + m1.M[2][2] * m2.M[2][3] + m1.M[2][3] * m2.M[3][3];

                this->M[3][0] = m1.M[3][0] * m2.M[0][0] + m1.M[3][1] * m2.M[1][0] + m1.M[3][2] * m2.M[2][0] + m1.M[3][3] * m2.M[3][0];
                this->M[3][1] = m1.M[3][0] * m2.M[0][1] + m1.M[3][1] * m2.M[1][1] + m1.M[3][2] * m2.M[2][1] + m1.M[3][3] * m2.M[3][1];
                this->M[3][2] = m1.M[3][0] * m2.M[0][2] + m1.M[3][1] * m2.M[1][2] + m1.M[3][2] * m2.M[2][2] + m1.M[3][3] * m2.M[3][2];
                this->M[3][3] = m1.M[3][0] * m2.M[0][3] + m1.M[3][1] * m2.M[1][3] + m1.M[3][2] * m2.M[2][3] + m1.M[3][3] * m2.M[3][3];

            }

            static Matrix4x4 Translation(Element tX, Element tY, Element tZ)
            {
                Matrix4x4 shifted;
                shifted.M[0][3] = tX;
                shifted.M[1][3] = tY;
                shifted.M[2][3] = tZ;
                return shifted;
            }

            // this = matrixA * this
            void Append(const Matrix4x4& matrixA)
            {
                Matrix4x4 matrixThis = *this;
                MultiplyMatrix(matrixA, matrixThis);
            }

            // this = this * matrixA
            void Prepend(const Matrix4x4& matrixA)
            {
                Matrix4x4 matrixThis = *this;
                MultiplyMatrix(matrixThis, matrixA);
            }
            // the upper three rows, in float
            operator Matrix3x4<float>()
            {
                Matrix3x4<float> narrowed(Matrix3x4<float>::NoInit);
                narrowed.M[0][0] = (float)this->M[0][0];
                narrowed.M[0][1] = (float)this->M[0][1];
                narrowed.M[0][2] = (float)this->M[0][2];
                narrowed.M[0][3] = (float)this->M[0][3];
                narrowed.M[1][0] = (float)this->M[1][0];
                narrowed.M[1][1] = (float)this->M[1][1];
                narrowed.M[1][2] = (float)this->M[1][2];
                narrowed.M[1][3] = (float)this->M[1][3];
                narrowed.M[2][0] = (float)this->M[2][0];
                narrowed.M[2][1] = (float)this->M[2][1];
                narrowed.M[2][2] = (float)this->M[2][2];
                narrowed.M[2][3] = (float)this->M[2][3];
                return narrowed;

            }
        };
    }

    template <class Element>
    class Ptr;

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots 0 to 5 and their names)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
            virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context&) const = 0;
            virtual const Render::Matrix2x4<float>& GetMatrix() const;
            virtual void SetMatrix(const Render::Matrix2x4<float>&);
            virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
            virtual void SetMatrix3D(const Render::Matrix3x4<float>&);
        };

        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class): only its size is known here
                    class Object
                    {
                    private:
                        uint8_t unknown000[0x40];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members, appendTranslation and its parameters)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        void appendTranslation(const Value& result, double x, double y, double z);

                    private:
                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Matrix3D.appendTranslation(): the translation is appended (a point is transformed
                    // by the matrix first, then moved). A matrix that belongs to a display object works in twips, so
                    // the offsets are converted, and the display object takes the new matrix on.
                    void Matrix3D::appendTranslation(const Value& result, double x, double y, double z)
                    {
                        if (pDispObj)
                        {
                            mat4.Append(Render::Matrix4x4<double>::Translation(
                                Render::PixelsToTwips(x), Render::PixelsToTwips(y), Render::PixelsToTwips(z)));
                            Render::Matrix3x4<float> m(mat4);
                            pDispObj->SetMatrix3D(m);
                        }
                        else
                        {
                            mat4.Append(Render::Matrix4x4<double>::Translation(x, y, z));
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423cd050

// @f4 0x1423cdf60
namespace f4m_1423cdf60 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint64_t DAT_1438cc190;
extern void FUN_1421ad990(uint64_t);
extern void FUN_1421adc40(uint64_t);
extern void FUN_1421e8440(uint64_t, uint64_t);

void FUN_1423cdf60(int64_t argument1,uint64_t argument2,int64_t argument3)
{
  uint8_t buffer58 [32];
  float frame38[8];
  uint64_t frame18;

  frame18 = DAT_1438cc190 ^ (uint64_t)buffer58;
  if (*(int64_t *)(argument1 + 0x40) != 0) {
    FUN_1421ad990((uint64_t)(frame38));
    if (argument3 != 0) {
      frame38[0] = (float)*(double *)(argument3 + 0x70);
      frame38[1] = (float)*(double *)(argument3 + 0x60);
      frame38[2] = (float)*(double *)(argument3 + 0x50);
      frame38[3] = (float)*(double *)(argument3 + 0x40);
      frame38[4] = (float)*(double *)(argument3 + 0x78);
      frame38[5] = (float)*(double *)(argument3 + 0x68);
      frame38[6] = (float)*(double *)(argument3 + 0x58);
      frame38[7] = (float)*(double *)(argument3 + 0x48);
      FUN_1421adc40((uint64_t)(frame38));
    }
    FUN_1421e8440((uint64_t)(*(uint64_t *)(argument1 + 0x40)), (uint64_t)(frame38));
    ((Callback2V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x40) + 0x1a8)))((uint64_t)(*(int64_t **)(argument1 + 0x40)), (uint64_t)(0));
  }
  return;
}
}   // namespace f4m_1423cdf60
