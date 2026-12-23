// src/f4staging/f4blk_1423d0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <math.h>
#include <string.h>

// @f4 0x1423d20f0
namespace f4m_1423d20f0 {
// src: PC_PDB_2019 0x1423d20f0 (function name, parameter names, locals posd, upd and m)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
template <class T>
class Ptr;

// src: PDB 1.10.155 (twips and pixels, the double form)
namespace Render
{
inline double PixelsToTwips(double x) { return x * 20.0; }

template <class T>
class Matrix4x4;
template <class T>
class Matrix2x4;
class TreeNode;

namespace ContextImpl
{
class Context;
}

// src: PDB 1.10.155 (class template Point3, members x, y and z, the constructors, SetPoint, Magnitude, Normalize, the
// difference of two points)
template <class T>
class Point3
{
public:
    Point3() {}
    Point3(T x2, T y2, T z2) { SetPoint(x2, y2, z2); }
    Point3(const Point3& pt) { SetPoint(pt); }

    void SetPoint(T x2, T y2, T z2)
    {
        x = x2;
        y = y2;
        z = z2;
    }
    void SetPoint(const Point3& pt) { SetPoint(pt.x, pt.y, pt.z); }

    T Magnitude() const { return sqrt(x * x + y * y + z * z); }

    void Normalize()
    {
        T length = Magnitude();
        x = x / length;
        y = y / length;
        z = z / length;
    }

    T Dot(const Point3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    void Cross(const Point3& a, const Point3& b)
    {
        x = a.y * b.z - a.z * b.y;
        y = a.z * b.x - a.x * b.z;
        z = a.x * b.y - a.y * b.x;
    }

    const Point3 operator-(const Point3& pt) const { return Point3(x - pt.x, y - pt.y, z - pt.z); }

    T x;
    T y;
    T z;
};

// src: PDB 1.10.155 (class template Matrix3x4, its data base, the constructors without initialisation and from another matrix, the assignment, Set, the elements)
template <class T>
class Matrix3x4Data
{
public:
    T M[3][4];
};

template <>
class Matrix3x4Data<float>
{
public:
    __declspec(align(16)) float M[3][4];
};

template <class T>
class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    using Matrix3x4Data<T>::M;

    enum NoInitType
    {
        NoInit
    };

    Matrix3x4(NoInitType) {}
    Matrix3x4(const Matrix4x4<T>& m);
    Matrix3x4(const Matrix3x4& mat) { *this = mat; }

    const Matrix3x4& operator=(const Matrix3x4& m)
    {
        Set(m);
        return *this;
    }

    void View(const Point3<T>& eyePt, const Point3<T>& zAxis, const Point3<T>& upVec)
    {
        Point3<T> xAxis;
        xAxis.Cross(upVec, zAxis);
        xAxis.Normalize();
        Point3<T> yAxis;
        yAxis.Cross(zAxis, xAxis);

        M[0][0] = xAxis.x;
        M[0][1] = xAxis.y;
        M[0][2] = xAxis.z;
        M[0][3] = -xAxis.Dot(eyePt);

        M[1][0] = yAxis.x;
        M[1][1] = yAxis.y;
        M[1][2] = yAxis.z;
        M[1][3] = -yAxis.Dot(eyePt);

        M[2][0] = zAxis.x;
        M[2][1] = zAxis.y;
        M[2][2] = zAxis.z;
        M[2][3] = -zAxis.Dot(eyePt);
    }

    void Set(const T* pVals, int count) { memcpy(M, pVals, count * sizeof(T)); }
    void Set(const Matrix3x4& mat) { Set(&mat.M[0][0], 12); }
};

typedef Matrix3x4<float> Matrix3F;

// src: PDB 1.10.155 (class template Matrix4x4, its data base, Data, Transpose, Tx, Ty, Tz, the conversion to a 3x4 float matrix)
template <class T>
class Matrix4x4Data
{
public:
    T M[4][4];
};

template <class T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    using Matrix4x4Data<T>::M;

    enum NoInitType
    {
        NoInit
    };

    Matrix4x4(NoInitType) {}

    operator Matrix3F()
    {
        Matrix3F m(Matrix3F::NoInit);
        m.M[0][0] = static_cast<float>(M[0][0]);
        m.M[0][1] = static_cast<float>(M[0][1]);
        m.M[0][2] = static_cast<float>(M[0][2]);
        m.M[0][3] = static_cast<float>(M[0][3]);

        m.M[1][0] = static_cast<float>(M[1][0]);
        m.M[1][1] = static_cast<float>(M[1][1]);
        m.M[1][2] = static_cast<float>(M[1][2]);
        m.M[1][3] = static_cast<float>(M[1][3]);

        m.M[2][0] = static_cast<float>(M[2][0]);
        m.M[2][1] = static_cast<float>(M[2][1]);
        m.M[2][2] = static_cast<float>(M[2][2]);
        m.M[2][3] = static_cast<float>(M[2][3]);
        return m;
    }

    T* Data() { return reinterpret_cast<T*>(M); }
    void Transpose();

    void View(const Point3<T>& eyePt, const Point3<T>& zAxis, const Point3<T>& upVec)
    {
        Matrix3x4<T>* view = new (M) Matrix3x4<T>(NoInit);
        view->View(eyePt, zAxis, upVec);
        M[3][0] = 0;
        M[3][1] = 0;
        M[3][2] = 0;
        M[3][3] = 1;
    }

    void ViewRH(const Point3<T>& eyePt, const Point3<T>& lookAtPt, const Point3<T>& upVec)
    {
        Point3<T> zAxis = (eyePt - lookAtPt);
        zAxis.Normalize();
        View(eyePt, zAxis, upVec);
    }

    T& Tx() { return M[0][3]; }
    T& Ty() { return M[1][3]; }
    T& Tz() { return M[2][3]; }
};

// src: PDB 1.10.155 (the 3x4 matrix's constructor from a 4x4 matrix: the upper three rows)
template <class T>
inline Matrix3x4<T>::Matrix3x4(const Matrix4x4<T>& m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];

    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];

    M[2][0] = m.M[2][0];
    M[2][1] = m.M[2][1];
    M[2][2] = m.M[2][2];
    M[2][3] = m.M[2][3];
}
}

// src: PDB 1.10.155 (class template, member pObject)
template <class T>
class Ptr
{
public:
    T* pObject;
};

namespace GFx
{
class ASStringManager;

// src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
struct ASStringNode
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
        {
            ReleaseNode();
        }
    }
    void ReleaseNode();

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base, GetNode)
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

    ASStringNode* GetNode() const { return pNode; }
};

// src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
};

// src: PDB 1.10.155 (class, the virtual slots up to SetMatrix3D; their classes are named by the slots)
class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();
    virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context&) const = 0;
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
    virtual void SetMatrix(const Render::Matrix2x4<float>&);
    virtual const Render::Matrix3F& GetMatrix3D() const;
    virtual void SetMatrix3D(const Render::Matrix3F&);
};

// src: PDB 1.10.155 (class, base); the members after the base are not used here
class DisplayObject : public DisplayObjectBase
{
};

namespace AS3
{
class Object;
class Traits;
class Multiname;
class AbsoluteIndex;
class CheckResult;

template <int Id>
class RefCountCollector;

// src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots); the collector links before the count are one gap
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

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructor from nothing, the destructor, the kind
// enumerators, GetKind, SetKind, AsNumber, Assign from a number, the weak-reference and kind helpers, Release,
// ReleaseInternal, ReleaseWeakRef)
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kNumber = 4,
        kClassTraits = 9
    };

    Value() : Flags(0), Bonus() {}
    ~Value() { Release(); }

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

    double AsNumber() const { return value.VNumber; }

    void Assign(double v)
    {
        Release();
        SetKind(kNumber);
        value = v;
    }

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        void* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructor from a number)
    union V1U
    {
        ASStringNode* VStr;
        Object* VObj;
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
        VU(double v) { VNumber = v; }

        double VNumber;
        VStruct VS;
    };

    bool IsRefCounted() const { return GetKind() > kClassTraits; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void SetKind(KindType v) { Flags = (Flags & ~0x1fu) | static_cast<unsigned long>(v); }

    void ReleaseInternal();
    void ReleaseWeakRef();

    void Release()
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

// src: PDB 1.10.155 (class, ThrowUninitializedError (the map's name for the call the PDB names ThrowTypeError)); the members are gaps
class VM
{
public:
    // src: PDB 1.10.155 (enumeration, the convert-null-to-object error)
    enum ErrorID
    {
        eConvertNullToObjectError = 0x3f1
    };

    // src: PDB 1.10.155 (class, members ID and Message, the constructor)
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;
        ASString Message;
    };

    void ThrowUninitializedError(const Error& e);

private:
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

// src: PDB 1.10.155 (class, base, member pTraits, GetVM); the dynamic attributes and the user data pointer are one gap
class Object : public GASRefCountBase
{
public:
    VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

    SPtr<Traits> pTraits;

private:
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
// src: PDB 1.10.155 (class, base, members x, y, z and w)
class Vector3D : public fl::Object
{
public:
    double x;
    double y;
    double z;
    double w;
};

// src: PDB 1.10.155 (class, base, members mat4 and pDispObj, pointAt)
class Matrix3D : public fl::Object
{
public:
    void pointAt(const Value& result, Vector3D* pos, Vector3D* at, Vector3D* up);

    Render::Matrix4x4<double> mat4;
    GFx::DisplayObject* pDispObj;
};

// written after the Scaleform GFx 4.3 source: a missing position throws the conversion error; the position, the
// look-at point (default 0, 1, 0) and the up vector (default 0, 0, 1) are taken as double points, the matrix
// becomes the right-handed view matrix for them, and when a display object is attached it is given the matrix as
// a float matrix
void Matrix3D::pointAt(const Value& result, Vector3D* pos, Vector3D* at, Vector3D* up)
{
    if (!pos)
    {
        return GetVM().ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, GetVM()));
    }

    Render::Point3<double> posd(pos->x, pos->y, pos->z);
    Render::Point3<double> atd = at ? Render::Point3<double>(at->x, at->y, at->z) : Render::Point3<double>(0, 1, 0);
    Render::Point3<double> upd = up ? Render::Point3<double>(up->x, up->y, up->z) : Render::Point3<double>(0, 0, 1);

    mat4.ViewRH(posd, atd, upd);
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
}   // namespace f4m_1423d20f0

// @f4 0x1423d25c0
namespace f4m_1423d25c0 {
namespace Scaleform {
class StringDataPtr {
    const char* pData;
    size_t Size;

public:
    template <size_t N> StringDataPtr(const char (&string)[N]) : pData(string), Size(N - 1) {}
};

namespace GFx {
namespace AS3 {
class Value;
extern "C" void FUN_1420c6890(Value* value);

class Value {
    enum KindType {
        kNumber = 4,
        kLastPrimitive = 9,
        KindMask = 0x1f,
        WeakRefShift = 9
    };
    union Payload {
        double Number;
        struct {
            void* First;
            void* Second;
        } Closure;
        explicit Payload(double number) : Number(number) {}
    };
    unsigned Flags;
    void* pWeakProxy;
    Payload Data;

    void ReleaseWeakRef();

public:
    Value(double number) : Flags(kNumber), pWeakProxy(nullptr), Data(number) {}
    ~Value()
    {
        const unsigned flags = Flags;
        if (static_cast<KindType>(flags & KindMask) > kLastPrimitive) {
            const unsigned char refFlags = static_cast<unsigned char>(flags >> WeakRefShift);
            if (refFlags & 1)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
};

class Object;
class Class;
class VMAppDomain;
template <class T> class SPtr {
    T* pObject;
};
class ASVM {
    bool _constructInstance(SPtr<Object>& result, Object* type, unsigned argc, const Value* argv);

public:
    template <class T> bool ConstructInstance(SPtr<T>& result, Class* type, unsigned argc, const Value* argv)
    {
        return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), reinterpret_cast<Object*>(type), argc, argv);
    }
};
class VM : public ASVM {
    char unidentifiedVMState[0x1a0];
    VMAppDomain* pCurrentAppDomain;

public:
    Class* GetClass(const StringDataPtr& name, VMAppDomain& domain);
    VMAppDomain& GetCurrentAppDomain() const { return *pCurrentAppDomain; }
};

namespace InstanceTraits {
class Traits {
    char unidentifiedTraits[0x80];
    VM* pVM;

public:
    VM& GetVM() const { return *pVM; }
};
}

namespace Instances {
namespace fl_geom {
class Vector3D;
class Matrix3D {
    char unidentifiedObjectPrefix[0x28];
    InstanceTraits::Traits* pTraits;
    char unidentifiedObjectSuffix[0x10];
    double Matrix[4][4];

public:
    void positionGet(SPtr<Vector3D>& result);
};

// src: PC_PDB_2019 0x1423d25c0
void Matrix3D::positionGet(SPtr<Vector3D>& result)
{
    const double pixelsPerTwip = 0.05;
    Value args[4] = {
        Matrix[0][3] * pixelsPerTwip,
        Matrix[1][3] * pixelsPerTwip,
        Matrix[2][3] * pixelsPerTwip,
        0.0
    };
    VM& vm = pTraits->GetVM();
    Class* vectorType = vm.GetClass("flash.geom.Vector3D", vm.GetCurrentAppDomain());
    vm.ConstructInstance(result, vectorType, 4, args);
}
}
}
}
}
}
}   // namespace f4m_1423d25c0

// @f4 0x1423d28b0
namespace f4m_1423d28b0 {
// src: PC_PDB_2019 0x1423d28b0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, layouts, base classes, template arguments, virtual slots, enum values)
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

        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix4x4Data
        {
        public:
            T M[4][4];
        };

        // src: PDB 1.10.155 (base, Append, conversion to the float 3x4 form)
        template <class T>
        class Matrix4x4 : public Matrix4x4Data<T>
        {
        public:
            void Prepend(const Matrix4x4& other);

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
        // src: PDB 1.10.155 (members, ReleaseNode, Release)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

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
            // src: PDB 1.10.155 (ErrorID value, Error with members and constructor)
            class VM
            {
            public:
                enum ErrorID
                {
                    eConvertNullToObjectError = 0x3f1
                };

                class Error
                {
                public:
                    Error(ErrorID code, VM& machine);

                    ErrorID ID;
                    ASString Message;
                };

                void ThrowUninitializedError(const Error& error);   // the source calls ThrowTypeError here; the map gives this address the name ThrowUninitializedError
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                Traits* pTraits;
                uint8_t unknown030[0x10];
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
                    // src: PDB 1.10.155 (base, members, GetMatrix3D, prepend)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        Render::Matrix4x4<double>& GetMatrix3D() { return mat4; }
                        void prepend(const Value& result, Matrix3D* lhs);

                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    void Matrix3D::prepend(const Value& result, Matrix3D* lhs)
                    {
                        if (!lhs)
                        {
                            return GetVM().ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, GetVM()));
                        }

                        // fold the other matrix in, then hand the new one to a display object bound to us
                        mat4.Prepend(lhs->GetMatrix3D());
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
}   // namespace f4m_1423d28b0
