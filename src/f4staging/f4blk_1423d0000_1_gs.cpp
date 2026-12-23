// src/f4staging/f4blk_1423d0000_1_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1423d1230
namespace f4m_1423d1230 {
// src: PC_PDB_2019 0x1423d1230 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, layouts, virtual slots, template arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (PixelsToTwips<float>): twenty twips to a pixel
        template <class Number>
        Number PixelsToTwips(Number pixels)
        {
            return Number(pixels * Number(20.));
        }

        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity, SetMatrix, Tx, Ty, the scale and rotation getters)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
            }

            // the rows (scale x, shear x, translation x) and (shear y, scale y, translation y)
            void SetMatrix(float scaleX, float shearX, float moveX, float shearY, float scaleY, float moveY)
            {
                M[0][0] = scaleX;
                M[0][1] = shearX;
                M[0][2] = 0;
                M[0][3] = moveX;
                M[1][0] = shearY;
                M[1][1] = scaleY;
                M[1][2] = 0;
                M[1][3] = moveY;
            }

            const float& Tx() const { return M[0][3]; }
            const float& Ty() const { return M[1][3]; }

            double GetXScaleDouble() const
            {
                return sqrt(double(M[0][0]) * double(M[0][0]) + double(M[1][0]) * double(M[1][0]));
            }
            double GetYScaleDouble() const
            {
                return sqrt(double(M[1][1]) * double(M[1][1]) + double(M[0][1]) * double(M[0][1]));
            }
            double GetRotationDouble() const { return atan2(double(M[1][0]), double(M[0][0])); }
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots 3 and 53, the Matrix type, GeomDataType with its members and constructor,
        // GetGeomData, SetGeomData); the slots this function does not call are named by their vtable offsets
        class DisplayObjectBase
        {
        public:
            typedef Render::Matrix2x4<float> Matrix;

            struct GeomDataType
            {
                GeomDataType()
                {
                    X = Y = 0;
                    Rotation = 0;
                    XScale = YScale = 100;
                    Z = XRotation = YRotation = 0;
                    ZScale = 100;
                }

                int X;
                int Y;
                double XScale;
                double YScale;
                double Rotation;
                Matrix OrigMatrix;
                double Z;
                double ZScale;
                double XRotation;
                double YRotation;
            };

            virtual void unknownVirtual000();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void SetMatrix(const Matrix& matrix);
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void unknownVirtual080();
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();
            virtual void unknownVirtual0c0();
            virtual void unknownVirtual0c8();
            virtual void unknownVirtual0d0();
            virtual void unknownVirtual0d8();
            virtual void unknownVirtual0e0();
            virtual void unknownVirtual0e8();
            virtual void unknownVirtual0f0();
            virtual void unknownVirtual0f8();
            virtual void unknownVirtual100();
            virtual void unknownVirtual108();
            virtual void unknownVirtual110();
            virtual void unknownVirtual118();
            virtual void unknownVirtual120();
            virtual void unknownVirtual128();
            virtual void unknownVirtual130();
            virtual void unknownVirtual138();
            virtual void unknownVirtual140();
            virtual void unknownVirtual148();
            virtual void unknownVirtual150();
            virtual void unknownVirtual158();
            virtual void unknownVirtual160();
            virtual void unknownVirtual168();
            virtual void unknownVirtual170();
            virtual void unknownVirtual178();
            virtual void unknownVirtual180();
            virtual void unknownVirtual188();
            virtual void unknownVirtual190();
            virtual void unknownVirtual198();
            virtual void unknownVirtual1a0();
            virtual void SetAcceptAnimMoves(bool accept);

            GeomDataType& GetGeomData(GeomDataType& geomData) const;
            void SetGeomData(const GeomDataType& geomData);
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class; size)
                    class Object
                    {
                    private:
                        uint8_t unknown000[0x40];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members)
                    class Matrix : public fl::Object
                    {
                    public:
                        double a;
                        double b;
                        double c;
                        double d;
                        double tx;
                        double ty;
                    };

                    // src: PDB 1.10.155 (base, member, matrixSet and its parameters)
                    class Transform : public fl::Object
                    {
                    public:
                        void matrixSet(const Value& result, Matrix* value);

                    private:
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Transform.matrix setter: the display object takes the matrix (its translation
                    // converted to twips), and its position, rotation and scales are brought in line with it. The
                    // object stops taking the timeline's moves either way.
                    void Transform::matrixSet(const Value& result, Matrix* value)
                    {
                        if (pDispObj)
                        {
                            if (value)
                            {
                                DisplayObjectBase::Matrix mat;
                                float scaleX = (float)value->a;
                                float shearY = (float)value->b;
                                float shearX = (float)value->c;
                                float scaleY = (float)value->d;
                                float moveX = Render::PixelsToTwips((float)value->tx);
                                float moveY = Render::PixelsToTwips((float)value->ty);

                                mat.SetMatrix(scaleX, shearX, moveX, shearY, scaleY, moveY);
                                pDispObj->SetMatrix(mat);

                                DisplayObjectBase::GeomDataType geomData;
                                pDispObj->GetGeomData(geomData);
                                geomData.X = (int)mat.Tx();
                                geomData.Y = (int)mat.Ty();
                                geomData.Rotation = mat.GetRotationDouble() * 180 / 3.14159265358979323846;
                                geomData.XScale = mat.GetXScaleDouble() * 100;
                                geomData.YScale = mat.GetYScaleDouble() * 100;
                                pDispObj->SetGeomData(geomData);
                            }
                            pDispObj->SetAcceptAnimMoves(false);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423d1230

// @f4 0x1423d1ba0
namespace f4m_1423d1ba0 {
// src: PC_PDB_2019 0x1423d1ba0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y, the constructors, SetPoint, the assignment)
        template <class T>
        class Point
        {
        public:
            Point(T x2, T y2) { SetPoint(x2, y2); }
            Point(const Point& pt) { SetPoint(pt); }

            void SetPoint(T x2, T y2)
            {
                x = x2;
                y = y2;
            }
            void SetPoint(const Point& pt) { SetPoint(pt.x, pt.y); }

            const Point& operator=(const Point& pt)
            {
                SetPoint(pt);
                return *this;
            }

            T x;
            T y;
        };

        typedef Point<float> PointF;

        // src: PDB 1.10.155 (class template, members x, y and z, the constructor from three values, SetPoint)
        template <class T>
        class Point3
        {
        public:
            Point3(T x2, T y2, T z2) { SetPoint(x2, y2, z2); }

            void SetPoint(T x2, T y2, T z2)
            {
                x = x2;
                y = y2;
                z = z2;
            }

            T x;
            T y;
            T z;
        };

        typedef Point3<float> Point3F;

        // src: PDB 1.10.155 (class template RectData, members x1, y1, x2 and y2; the float specialization is aligned to 16)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template <>
        struct RectData<float>
        {
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (class template, base RectData, Width)
        template <class T>
        struct Rect : public RectData<T>
        {
            T Width() const { return this->x2 - this->x1; }
        };

        typedef Rect<float> RectF;

        // the library's pixel to twips conversion (twenty twips to the pixel), for a number and for a point
        template <typename T>
        T PixelsToTwips(T x)
        {
            return T(x * T(20.));
        }

        inline PointF PixelsToTwips(const PointF& pt)
        {
            return PointF(PixelsToTwips(pt.x), PixelsToTwips(pt.y));
        }
    }

    using Render::PixelsToTwips;

    namespace GFx
    {
        class InteractiveObject;

        // src: PDB 1.10.155 (class, the parent pointer, GetParent, Local3DToGlobal, LocalToGlobal, the virtual slots up to
        // SetProjectionCenter); the members and slots in between are gaps and offset names
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void ClearProjectionMatrix3D();
            virtual void unknown048();
            virtual void unknown050();
            virtual void ClearViewMatrix3D();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void SetFOV(double);
            virtual void unknown140();
            virtual void SetFocalLength(double);
            virtual void unknown150();
            virtual void SetProjectionCenter(Render::PointF);

            InteractiveObject* GetParent() const { return pParent; }

            Render::PointF Local3DToGlobal(const Render::Point3F& ptIn) const;

            Render::PointF LocalToGlobal(const Render::PointF& ptIn) const
            {
                return Local3DToGlobal(Render::Point3F(ptIn.x, ptIn.y, 0));
            }

        private:
            unsigned char unknown008d[0x30];
            InteractiveObject* pParent;
            unsigned char unknown040[0x30];
        };

        // src: PDB 1.10.155 (classes, bases)
        class DisplayObject : public DisplayObjectBase
        {
        private:
            unsigned char unknown070[0x20];
        };

        class InteractiveObject : public DisplayObject
        {
        private:
            unsigned char unknown090[0x48];
        };

        // src: PDB 1.10.155 (class, base, the virtual slots up to GetVisibleFrameRect)
        class Movie
        {
        public:
            virtual ~Movie();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual Render::RectF GetVisibleFrameRect() const;
        };

        // src: PDB 1.10.155 (class, base)
        class MovieImpl : public Movie
        {
        };

        // src: PDB 1.10.155 (class, member pMovieImpl after the reference-counting head, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

        private:
            unsigned char unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        namespace AS3
        {
            class Value;
            class Object;
            class Class;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class, base)
            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (class template, base, the first three virtual slots, the reference count word)
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, GetPtr)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class); the members are a gap
            class VM
            {
            private:
                unsigned char unknown000[0x2d0];
            };

            // src: PDB 1.10.155 (class, base, member pMovieRoot, GetMovieImpl)
            class ASVM : public VM
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }

                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members projectionCenter, focalLength, fieldOfView and pDispObj, CalculateFocalLength,
                    // GetProjectionCenter, GetFOV, GetFocalLength, SetFocalLength)
                    class PerspectiveProjection : public fl::Object
                    {
                    public:
                        double CalculateFocalLength(float stageWidth);

                        Render::PointF& GetProjectionCenter() { return projectionCenter; }
                        double GetFOV() const { return fieldOfView; }
                        double GetFocalLength() const { return focalLength; }
                        void SetFocalLength(double f) { focalLength = f; }

                        Render::PointF projectionCenter;
                        double focalLength;
                        double fieldOfView;
                        DisplayObject* pDispObj;
                    };

                    // src: PDB 1.10.155 (class, base, member pDispObj, perspectiveProjectionSet)
                    class Transform : public fl::Object
                    {
                    public:
                        void perspectiveProjectionSet(const Value& result, PerspectiveProjection* value);

                        DisplayObject* pDispObj;
                    };

                    // written after the Scaleform GFx 4.3 source's structure (own words): the focal length that gives the stage width the
                    // given field of view; the library's degrees-to-radians expansion is written out
                    double PerspectiveProjection::CalculateFocalLength(float stageWidth)
                    {
                        return (stageWidth / 2.f) / tan(fieldOfView / 2.f * 3.14159265358979323846 / 180.0);
                    }

                    // written after the Scaleform GFx 4.3 source's structure: with a projection and a display object, the focal length is
                    // recomputed from the visible stage width and the display object takes the focal length, the field of view and the
                    // projection center (in twips, moved to global space when it has a parent); otherwise its projection is reset
                    void Transform::perspectiveProjectionSet(const Value& result, PerspectiveProjection* value)
                    {
                        if (value && pDispObj)
                        {
                            ASVM& machine = static_cast<ASVM&>(GetVM());

                            float visibleWidth = machine.GetMovieImpl()->GetVisibleFrameRect().Width();
                            value->SetFocalLength(value->CalculateFocalLength(visibleWidth));

                            value->pDispObj = pDispObj;

                            pDispObj->SetFocalLength((float)PixelsToTwips(value->GetFocalLength()));
                            pDispObj->SetFOV((float)value->GetFOV());

                            Render::PointF centerInTwips = PixelsToTwips(value->GetProjectionCenter());
                            Render::PointF globalCenter = (pDispObj->GetParent()) ? pDispObj->GetParent()->LocalToGlobal(centerInTwips) : centerInTwips;
                            pDispObj->SetProjectionCenter(globalCenter);
                        }
                        else
                        {
                            pDispObj->SetFocalLength(0.0);
                            pDispObj->SetFOV(0.0);
                            pDispObj->ClearProjectionMatrix3D();
                            pDispObj->ClearViewMatrix3D();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423d1ba0
