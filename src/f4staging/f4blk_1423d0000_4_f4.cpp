// src/f4staging/f4blk_1423d0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <string.h>

// @f4 0x1423d4000
namespace f4m_1423d4000 {
// src: PC_PDB_2019 0x1423d4000 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, member M)
        template <class T>
        struct Matrix4x4Data
        {
            T M[4][4];
        };

        // src: PDB 1.10.155 (class template, base, the constructor from nothing, SetIdentity, Clear, operator[], Scaling)
        template <class T>
        class Matrix4x4 : public Matrix4x4Data<T>
        {
        public:
            Matrix4x4() { SetIdentity(); }

            void SetIdentity();

            void Clear() { memset(this->M, 0, sizeof(this->M)); }

            void Set(const T* values, int total) { memcpy(this->M, values, total * sizeof(T)); }
            void Set(const Matrix4x4& other) { Set(&other.M[0][0], 16); }

            const Matrix4x4& operator=(const Matrix4x4& other)
            {
                Set(other);
                return *this;
            }

            T operator[](int place) const { return Data()[place]; }

            static Matrix4x4<T> Scaling(T xScale, T yScale, T zScale);

        private:
            const T* Data() const { return &this->M[0][0]; }
        };

        template <class T>
        inline void Matrix4x4<T>::SetIdentity()
        {
            Clear();

            this->M[0][0] = 1;
            this->M[1][1] = 1;
            this->M[2][2] = 1;
            this->M[3][3] = 1;
        }

        template <class T>
        Matrix4x4<T> Matrix4x4<T>::Scaling(T xScale, T yScale, T zScale)
        {
            Matrix4x4<T> scaled;
            scaled.M[0][0] = xScale;
            scaled.M[1][1] = yScale;
            scaled.M[2][2] = zScale;
            return scaled;
        }

        typedef Matrix4x4<float> Matrix4F;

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

        // src: PDB 1.10.155 (function template TwipsToPixels and its instances); twenty twips to the pixel
        template <typename T>
        T TwipsToPixels(T x)
        {
            return T(x * T(0.05));
        }
    }

    using Render::TwipsToPixels;

    namespace GFx
    {
        struct ASStringNode;

        // src: PDB 1.10.155 (class, member VisibleFrameRect, GetVisibleFrameRectInTwips); the members before it are one gap
        class MovieImpl
        {
        public:
            const Render::RectF& GetVisibleFrameRectInTwips() const { return VisibleFrameRect; }

        private:
            unsigned char unknown000[0xf0];
            Render::RectF VisibleFrameRect;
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

        // src: PDB 1.10.155 (class, members pASRoot and the rest as gaps, GetMovieImpl)
        class DisplayObject
        {
        public:
            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

        private:
            unsigned char unknown000[0x20];
            ASMovieRootBase* pASRoot;
            unsigned char unknown028[0x68];
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class Class;

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            template <int Id>
            class RefCountCollector;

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

            // src: PDB 1.10.155 (class, base)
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

            // src: PDB 1.10.155 (class, member pWeakProxy of the extra word)
            class WeakProxy;

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructor from nothing, the destructor, the kind
            // enumerators, GetKind, SetKind, SetNumber, the weak-reference and kind helpers, Release, ReleaseInternal, ReleaseWeakRef)
            class Value
            {
            public:
                typedef double Number;

                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 0x10,
                    kVTableIndClosure = 0x11
                };

                Value() : Flags(0), Bonus() {}
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                void SetNumber(Number number)
                {
                    Release();
                    SetKind(kNumber);
                    value = number;
                }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}
                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors)
                union V1U
                {
                    bool VBool;
                    long VInt;
                    unsigned long VUInt;
                    ASStringNode* VStr;
                    Object* VObj;
                    Instances::fl::Namespace* VNs;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    VStruct VS;
                };

                void SetKind(KindType kind) { Flags = (Flags & ~0x1fu) | static_cast<unsigned long>(kind); }

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();

                void ReleaseWeakRef();

                // the library declares Release force-inlined
                __forceinline void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                void DoNotCheck() {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, ConstructBuiltinObject over constructBuiltinObject); the members are a gap
            class VM
            {
            public:
                template <class T>
                CheckResult ConstructBuiltinObject(SPtr<T>& object, const char* className, unsigned argCount = 0, const Value* argValues = 0)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(object), className, argCount, argValues);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& object, const char* className, unsigned argCount, const Value* argValues);

                unsigned char unknown000[0x2d0];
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
                    class Matrix3D;

                    // src: PDB 1.10.155 (class, base, members focalLength, fieldOfView and pDispObj, toMatrix3D); the projection center before them is one gap
                    class PerspectiveProjection : public fl::Object
                    {
                    public:
                        void toMatrix3D(SPtr<Matrix3D>& result);

                    private:
                        unsigned char unknown040[0x8];
                        double focalLength;
                        double fieldOfView;
                        GFx::DisplayObject* pDispObj;
                    };

                    // written after the Scaleform GFx 4.3 source's structure (own words): the matrix a perspective projection prints
                    // out in Flash: the focal length (given, or worked out from the display width and the field of view) on the first
                    // two diagonal places, one in the last row's third place and zero in its last place, handed to the script's
                    // Matrix3D as sixteen numbers
                    void PerspectiveProjection::toMatrix3D(SPtr<Matrix3D>& result)
                    {
                        Render::Matrix4F mat4;
                        float widthInPixels;

                        if (pDispObj)
                        {
                            const Render::RectF& frame = pDispObj->GetMovieImpl()->GetVisibleFrameRectInTwips();
                            widthInPixels = TwipsToPixels(fabsf(frame.Width()));
                        }
                        else
                            widthInPixels = 500;

                        float fieldOfViewInRadians = (float)(double(fieldOfView) * (3.14159265358979323846) / (double(180.0)));
                        float halfWidth = widthInPixels * .5f;
                        float viewDistance = (focalLength == 0) ? (halfWidth / tanf(fieldOfViewInRadians / 2.f)) : (float)focalLength;

                        mat4 = Render::Matrix4F::Scaling(viewDistance, viewDistance, 1);
                        mat4.M[3][2] = 1;
                        mat4.M[3][3] = 0;

                        Value args[16];
                        int element;
                        for (element = 0; element < 16; element++)
                            args[element].SetNumber(mat4[element]);

                        GetVM().ConstructBuiltinObject(result, "flash.geom.Matrix3D", 16, args).DoNotCheck();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423d4000
