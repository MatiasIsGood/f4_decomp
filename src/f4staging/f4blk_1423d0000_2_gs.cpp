// src/f4staging/f4blk_1423d0000_2_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <math.h>

// @f4 0x1423d2710
namespace f4m_1423d2710 {
// src: PC_PDB_2019 0x1423d2710 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix3x4Data
        {
        public:
            T M[3][4];
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, NoInitType, constructors, Set, assignment)
        template <class T>
        class Matrix3x4 : public Matrix3x4Data<T>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            explicit Matrix3x4(NoInitType) {}
            Matrix3x4(const Matrix3x4& other) { *this = other; }

            void Set(const T* values, int length) { memcpy(this->M, values, length * sizeof(T)); }
            void Set(const Matrix3x4& other) { Set(&other.M[0][0], 12); }

            const Matrix3x4& operator=(const Matrix3x4& other)
            {
                Set(other);
                return *this;
            }
        };

        typedef Matrix3x4<float> Matrix3F;

        // twenty twips to the pixel
        inline double PixelsToTwips(double pixels) { return pixels * 20.0; }

        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix4x4Data
        {
        public:
            T M[4][4];
        };

        // src: PDB 1.10.155 (base, Tx, Ty, Tz, conversion to the float 3x4 form)
        template <class T>
        class Matrix4x4 : public Matrix4x4Data<T>
        {
        public:
            T& Tx() { return this->M[0][3]; }
            T& Ty() { return this->M[1][3]; }
            T& Tz() { return this->M[2][3]; }

            // the top three rows, narrowed to float
            operator Matrix3F()
            {
                Matrix3F narrow(Matrix3F::NoInit);
                narrow.M[0][0] = static_cast<float>(this->M[0][0]);
                narrow.M[0][1] = static_cast<float>(this->M[0][1]);
                narrow.M[0][2] = static_cast<float>(this->M[0][2]);
                narrow.M[0][3] = static_cast<float>(this->M[0][3]);
                narrow.M[1][0] = static_cast<float>(this->M[1][0]);
                narrow.M[1][1] = static_cast<float>(this->M[1][1]);
                narrow.M[1][2] = static_cast<float>(this->M[1][2]);
                narrow.M[1][3] = static_cast<float>(this->M[1][3]);
                narrow.M[2][0] = static_cast<float>(this->M[2][0]);
                narrow.M[2][1] = static_cast<float>(this->M[2][1]);
                narrow.M[2][2] = static_cast<float>(this->M[2][2]);
                narrow.M[2][3] = static_cast<float>(this->M[2][3]);
                return narrow;
            }
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slot SetMatrix3D)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void SetMatrix3D(const Render::Matrix3F& matrix);
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (layout)
            class Object
            {
            public:
                uint8_t unknown000[0x40];
            };

            class Value;

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, xGet, yGet, zGet)
                    class Vector3D : public fl::Object
                    {
                    public:
                        void xGet(double& result) { result = x; }
                        void yGet(double& result) { result = y; }
                        void zGet(double& result) { result = z; }

                        double x;
                        double y;
                        double z;
                        double w;
                    };

                    // src: PDB 1.10.155 (base, members, positionSet)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        void positionSet(const Value& result, Vector3D* value);

                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    void Matrix3D::positionSet(const Value& result, Vector3D* value)
                    {
                        // the translation column takes the point in twips
                        double coord;
                        value->xGet(coord);
                        mat4.Tx() = Render::PixelsToTwips(coord);
                        value->yGet(coord);
                        mat4.Ty() = Render::PixelsToTwips(coord);
                        value->zGet(coord);
                        mat4.Tz() = Render::PixelsToTwips(coord);

                        if (pDispObj)
                        {
                            Render::Matrix3F m(mat4);
                            pDispObj->SetMatrix3D(m);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423d2710

// @f4 0x1423d2a90
namespace f4m_1423d2a90 {
// src: PC_PDB_2019 0x1423d2a90 (function name)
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

        // src: PDB 1.10.155 (members, constructors, SetPoint, assignment and their parameters)
        template <class Element>
        class Point3
        {
        public:
            Point3() {}
            Point3(Element x2, Element y2, Element z2) { SetPoint(x2, y2, z2); }
            Point3(const Point3& pt) { SetPoint(pt); }

            void SetPoint(Element x2, Element y2, Element z2)
            {
                x = x2;
                y = y2;
                z = z2;
            }

            void SetPoint(const Point3& pt) { SetPoint(pt.x, pt.y, pt.z); }

            const Point3& operator=(const Point3& pt)
            {
                SetPoint(pt);
                return *this;
            }

            Element x;
            Element y;
            Element z;
        };

        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set, SetIdentity, Clear, Translation,
        // MultiplyMatrix, MultiplyMatrix_NonOpt and its parameters, Rotation and its parameters, Append and Prepend
        // with their parameter and local, the conversion to Matrix3x4<float>)
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            Matrix4x4() { SetIdentity(); }
            Matrix4x4(const Matrix4x4& mat) { *this = mat; }
            Matrix4x4(const Matrix4x4& m1, const Matrix4x4& m2) { MultiplyMatrix(m1, m2); }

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

            // MultiplyMatrix_NonOpt and both Rotations are defined here in the class; the game's code calls their
            // out-of-line copies (src: PC_PDB_2019 0x1423cb0b0, 0x1423cb890, 0x1423cb730).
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

            static Matrix4x4 Rotation(Element angle, const Point3<Element>& axis)
            {
                Matrix4x4 turned;
                Element cosine = cosf((float)angle);
                Element sine = sinf((float)angle);
                Element versine = 1.0f - cosine;
                Element squareX = axis.x * axis.x;
                Element squareY = axis.y * axis.y;
                Element squareZ = axis.z * axis.z;
                Element versineXY = axis.x * axis.y * versine;
                Element versineXZ = axis.x * axis.z * versine;
                Element versineYZ = axis.y * axis.z * versine;
                Element sineX = axis.x * sine;
                Element sineY = axis.y * sine;
                Element sineZ = axis.z * sine;
                turned.M[0][0] = squareX * versine + cosine;
                turned.M[0][1] = versineXY - sineZ;
                turned.M[0][2] = versineXZ + sineY;
                turned.M[1][0] = versineXY + sineZ;
                turned.M[1][1] = squareY * versine + cosine;
                turned.M[1][2] = versineYZ - sineX;
                turned.M[2][0] = versineXZ - sineY;
                turned.M[2][1] = versineYZ + sineX;
                turned.M[2][2] = squareZ * versine + cosine;
                return turned;
            }

            // The rotation by angle about axis through pivot: move pivot to the origin, rotate, move it back.
            static Matrix4x4 Rotation(Element angle, const Point3<Element>& axis, const Point3<Element>& pivot)
            {
                return Matrix4x4(Translation(-pivot.x, -pivot.y, -pivot.z),
                                 Matrix4x4(Rotation(angle, axis), Translation(pivot.x, pivot.y, pivot.z)));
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
                    // src: PDB 1.10.155 (class, base, members)
                    class Vector3D : public fl::Object
                    {
                    public:
                        double x;
                        double y;
                        double z;
                    };

                    // src: PDB 1.10.155 (class, base, members, prependRotation and its parameters)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        void prependRotation(const Value& result, double degrees, Vector3D* axis, Vector3D* pivotPoint);

                    private:
                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Matrix3D.prependRotation(): the rotation by degrees about axis through pivotPoint
                    // (each the origin when not given) is prepended (a point is rotated first, then transformed by the
                    // matrix); the display object the matrix belongs to, if any, takes the new matrix on.
                    void Matrix3D::prependRotation(const Value& result, double degrees, Vector3D* axis,
                                                   Vector3D* pivotPoint)
                    {
                        Render::Point3<double> sfaxis;
                        sfaxis = axis ? Render::Point3<double>(axis->x, axis->y, axis->z)
                                      : Render::Point3<double>(0, 0, 0);

                        Render::Point3<double> sfpivot;
                        sfpivot = pivotPoint ? Render::Point3<double>(pivotPoint->x, pivotPoint->y, pivotPoint->z)
                                             : Render::Point3<double>(0, 0, 0);

                        mat4.Prepend(Render::Matrix4x4<double>::Rotation(degrees * 3.14159265358979323846 / 180.0,
                                                                         sfaxis, sfpivot));

                        if (pDispObj)
                        {
                            Render::Matrix3x4<float> m(mat4);
                            pDispObj->SetMatrix3D(m);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423d2a90

// @f4 0x1423d2d20
namespace f4m_1423d2d20 {
// src: PC_PDB_2019 0x1423d2d20 (function name)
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

        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set, SetIdentity, Clear,
        // MultiplyMatrix, MultiplyMatrix_NonOpt and its parameters, Scaling and its parameters, Append and Prepend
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

            static Matrix4x4 Scaling(Element sX, Element sY, Element sZ)
            {
                Matrix4x4 scaled;
                scaled.M[0][0] = sX;
                scaled.M[1][1] = sY;
                scaled.M[2][2] = sZ;
                return scaled;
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
                    // src: PDB 1.10.155 (class, base, members, prependScale and its parameters)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        void prependScale(const Value& result, double xScale, double yScale, double zScale);

                    private:
                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Matrix3D.prependScale(): the scaling is prepended (a point is scaled first, then
                    // transformed by the matrix); the display object the matrix belongs to, if any, takes the new
                    // matrix on.
                    void Matrix3D::prependScale(const Value& result, double xScale, double yScale, double zScale)
                    {
                        mat4.Prepend(Render::Matrix4x4<double>::Scaling(xScale, yScale, zScale));

                        if (pDispObj)
                        {
                            Render::Matrix3x4<float> m(mat4);
                            pDispObj->SetMatrix3D(m);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423d2d20

// @f4 0x1423d2f80
namespace f4m_1423d2f80 {
// src: PC_PDB_2019 0x1423d2f80 (function name)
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
                    // src: PDB 1.10.155 (class, base, members, prependTranslation and its parameters)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        void prependTranslation(const Value& result, double x, double y, double z);

                    private:
                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Matrix3D.prependTranslation(): the translation is prepended (a point is moved first,
                    // then transformed by the matrix); the display object the matrix belongs to, if any, takes the new
                    // matrix on.
                    void Matrix3D::prependTranslation(const Value& result, double x, double y, double z)
                    {
                        mat4.Prepend(Render::Matrix4x4<double>::Translation(x, y, z));

                        if (pDispObj)
                        {
                            Render::Matrix3x4<float> m(mat4);
                            pDispObj->SetMatrix3D(m);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423d2f80
