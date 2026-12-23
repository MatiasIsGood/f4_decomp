// src/f4staging/f4blk_1420d0000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <math.h>

// @f4 0x1420d0380
namespace f4m_1420d0380 {
// src: PC_PDB_2019 0x1420d0380 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, virtual slots, base
// classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (class)
    template <int Id>
    class NewOverrideBase
    {
    };

    // src: PDB 1.10.155 (member, the conversion to a pointer)
    template <class Element>
    class Ptr
    {
    public:
        operator Element*() const { return pObject; }

    private:
        Element* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (function name and parameter): a pixel is 20 twips
        template <class Amount>
        Amount PixelsToTwips(Amount x)
        {
            return Amount(x * Amount(20.));
        }

        template <class Element>
        class Matrix2x4Data;

        // src: PDB 1.10.155 (member). The float form starts on a 16-byte boundary, as the library declares it for its
        // SIMD builds.
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity): a 2D transform, two rows
        template <class Element>
        class Matrix2x4 : public Matrix2x4Data<Element>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                this->M[0][0] = 1;
                this->M[0][1] = 0;
                this->M[0][2] = 0;
                this->M[0][3] = 0;
                this->M[1][0] = 0;
                this->M[1][1] = 1;
                this->M[1][2] = 0;
                this->M[1][3] = 0;
            }
        };

        template <class Element>
        class Matrix3x4Data;

        // src: PDB 1.10.155 (member), aligned as the library declares it
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, copy constructor, assignment, Set overloads, Tx / Ty / Tz, IsValid, GetZScale,
        // GetRotation, GetEulerAngles): a 3D transform, three rows; the translation is the last column
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            Matrix3x4(const Matrix3x4& other) { *this = other; }

            const Matrix3x4& operator=(const Matrix3x4& other)
            {
                Set(other);
                return *this;
            }

            void Set(const Element* values, int count) { memcpy(this->M, values, count * sizeof(Element)); }
            void Set(const Matrix3x4& other) { Set(&other.M[0][0], 12); }

            Element& Tx() { return this->M[0][3]; }
            Element& Ty() { return this->M[1][3]; }
            Element& Tz() { return this->M[2][3]; }
            const Element& Tz() const { return this->M[2][3]; }

            bool IsValid() const;

            // the length of the third column
            Element GetZScale() const
            {
                return sqrtf(this->M[0][2] * this->M[0][2] + this->M[1][2] * this->M[1][2] +
                             this->M[2][2] * this->M[2][2]);
            }

            // the rotation about each axis, in radians
            void GetRotation(Element* eX, Element* eY, Element* eZ) const { GetEulerAngles(eX, eY, eZ); }

        private:
            void GetEulerAngles(Element* eX, Element* eY, Element* eZ) const;
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots 0 and 5 with their names, GeomDataType with its members and constructor,
        // GetGeomData, SetGeomData and their parameters); the slots this function does not call are named by their
        // vtable offsets
        class DisplayObjectBase
        {
        public:
            // the display object's position (in twips), scales (in percent) and rotations (in degrees)
            struct GeomDataType : public NewOverrideBase<322>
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
                Render::Matrix2x4<float> OrigMatrix;
                double Z;
                double ZScale;
                double XRotation;
                double YRotation;
            };

            virtual ~DisplayObjectBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void SetMatrix3D(const Render::Matrix3x4<float>& m);

            GeomDataType& GetGeomData(GeomDataType& geomData) const;
            void SetGeomData(const GeomDataType& gd);
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (enumeration, the enumerators used here)
            enum BuiltinTraitsType
            {
                Traits_DisplayObject_Begin = 0x11,
                Traits_DisplayObject_End = 0x1d
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

            private:
                uint8_t unknown008[0x18];
                unsigned long RefCount;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, the conversion to a pointer)
            template <class T>
            class SPtr
            {
            public:
                operator T*() const { return pObject; }

            private:
                T* pObject;
            };

            // src: PDB 1.10.155 (base, members, GetTraitsType, IsInstanceTraits)
            class Traits : public GASRefCountBase
            {
            public:
                BuiltinTraitsType GetTraitsType() const { return TraitsType; }

                // traits of instances, not of a class object
                bool IsInstanceTraits() const { return (Flags & classTraitsFlag) == 0; }

            private:
                enum
                {
                    classTraitsFlag = 0x20
                };

                uint8_t unknown028[0x48];
                __int64 Flags;
                BuiltinTraitsType TraitsType;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetTraitsType)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                BuiltinTraitsType GetTraitsType() const { return GetTraits().GetTraitsType(); }

            private:
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (function name and parameter): an instance of a display object class
            inline bool AreDisplayObjectTraits(Object* obj)
            {
                const BuiltinTraitsType kind = obj->GetTraitsType();
                return ((unsigned)(kind - Traits_DisplayObject_Begin) <
                            (unsigned)(Traits_DisplayObject_End - Traits_DisplayObject_Begin) &&
                        obj->GetTraits().IsInstanceTraits());
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base; size)
                    class Object : public AS3::Object
                    {
                    private:
                        uint8_t unknown030[0x10];
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (base; size)
                    class EventDispatcher : public fl::Object
                    {
                    private:
                        uint8_t unknown040[0x18];
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, member)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    private:
                        uint8_t unknown058[0x8];

                    public:
                        Ptr<GFx::DisplayObject> pDispObj;
                    };
                }
            }
        }

        // src: PDB 1.10.155 (ObjectInterface, SetMatrix3D and its parameters)
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                bool SetMatrix3D(void* pdata, const Render::Matrix3x4<float>& mat);
            };
        };

        // Gives the display object behind an ActionScript object the 3D matrix mat (its translation turned into
        // twips) and updates its depth, depth scale (in percent) and x / y rotations (in degrees) to match. False
        // for an object that is not a display object or a matrix with a value that is not finite.
        bool Value::ObjectInterface::SetMatrix3D(void* pdata, const Render::Matrix3x4<float>& mat)
        {
            AS3::Object* object = static_cast<AS3::Object*>(pdata);
            if (!AS3::AreDisplayObjectTraits(object))
            {
                return false;
            }
            DisplayObject* displayObject = static_cast<AS3::Instances::fl_display::DisplayObject*>(object)->pDispObj;

            if (!mat.IsValid())
            {
                return false;
            }

            Render::Matrix3x4<float> m = mat;
            m.Tx() = Render::PixelsToTwips(m.Tx());
            m.Ty() = Render::PixelsToTwips(m.Ty());
            m.Tz() = Render::PixelsToTwips(m.Tz());
            displayObject->SetMatrix3D(m);

            DisplayObjectBase::GeomDataType geomData;
            displayObject->GetGeomData(geomData);
            geomData.Z = mat.Tz();
            geomData.ZScale = mat.GetZScale() * (double)100.;

            float xr, yr;
            mat.GetRotation(&xr, &yr, 0);
            geomData.XRotation = double(xr) * 180.0 / 3.14159265358979323846;
            geomData.YRotation = double(yr) * 180.0 / 3.14159265358979323846;

            displayObject->SetGeomData(geomData);
            return true;
        }
    }
}
}   // namespace f4m_1420d0380
