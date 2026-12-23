// src/f4staging/f4blk_1423c0000_f_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <string.h>

// @f4 0x1423cf880
namespace f4m_1423cf880 {
extern double FUN_142937b10(double);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    unsigned char rest[24];
};

namespace Instances {
namespace fl_geom {

struct VmObject
{
    unsigned char pad[0x2d0];
    void* root;
};

struct RootObject
{
    unsigned char pad[0x10];
    void* movie;
};

struct MovieVtable
{
    void* slots[18];
    float* (__fastcall* getRect)(void* self, float* rect);
};

struct Movie
{
    MovieVtable* vtable;
};

struct DisplayVtable
{
    void* slots[39];
    void (__fastcall* setFov)(void* self, double fov);
    void* unused;
    void (__fastcall* setFocalLength)(void* self, double length);
};

struct DisplayObject
{
    DisplayVtable* vtable;
};

class PerspectiveProjection
{
public:
    void fieldOfViewSet(const Value& result, double value); // src: PC_PDB_2019 0x1423cf880
private:
    unsigned char base[0x28];
    void* pTraits;
    unsigned char base2[0x18];
    double focalLength;
    double fieldOfView;
    DisplayObject* pDispObj;
};

void PerspectiveProjection::fieldOfViewSet(const Value& result, double value)
{
    (void)result;

    void* object = pTraits;
    fieldOfView = static_cast<float>(value);

    void** vmSlots = static_cast<void**>(object);
    VmObject* vm = static_cast<VmObject*>(vmSlots[0x80 / 8]);
    RootObject* root = static_cast<RootObject*>(vm->root);
    Movie* movie = static_cast<Movie*>(root->movie);

    float rect[4];
    float* bounds = movie->vtable->getRect(movie, rect);

    double halfWidth = static_cast<double>((bounds[2] - bounds[0]) * 0.5f);
    double angle = fieldOfView * 0.5 * 3.141592653589793 / 180.0;
    focalLength = halfWidth / FUN_142937b10(angle);

    DisplayObject* dispObj = pDispObj;
    if (dispObj)
    {
        dispObj->vtable->setFov(dispObj, fieldOfView);
        pDispObj->vtable->setFocalLength(pDispObj, focalLength * 20.0);
    }
}

} // namespace fl_geom
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423cf880

// @f4 0x1423cf970
namespace f4m_1423cf970 {
// src: PC_PDB_2019 0x1423cf970 (Scaleform/GFx/AS3/Obj/Geom/AS3_Obj_Geom_All.cpp)
// PerspectiveProjection::focalLengthSet: stores the focal length, derives the field of view from the visible frame
// width and pushes both to the display object (focal length in twips).

namespace Scaleform {
namespace Render {

// src: Scaleform SDK (Render::Rect<T>)
template <class T>
class Rect
{
public:
    T Width() const { return x2 - x1; }

    T x1, y1, x2, y2;
};

typedef Rect<float> RectF;

} // namespace Render

namespace GFx {

// src: Scaleform SDK (Movie interface, slot 18 GetVisibleFrameRect)
class MovieImpl
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual Render::RectF GetVisibleFrameRect() const;
};

// src: Scaleform SDK (MovieRoot, the movie pointer)
class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }

    void* pVtable;           // 00
    void* pRefCount;         // 08
    MovieImpl* pMovieImpl;   // 10
};

// src: Scaleform SDK (DisplayObject: slots 39 SetFOV, 41 SetFocalLength)
class DisplayObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void SetFOV(double fovAngle);
    virtual void VirtualSlot40();
    virtual void SetFocalLength(double focalLength);
};

namespace AS3 {

class Value;

// src: PC_PDB_2019 (AS3::VM; the AS3 movie root's VM keeps the movie root at 2d0)
class VM
{
public:
    MovieRoot* GetMovieRoot() const { return pMovieRoot; }

    char unk000[0x2d0];
    MovieRoot* pMovieRoot;   // 2d0
};

namespace InstanceTraits {

// src: Scaleform SDK (InstanceTraits::Traits, the VM reference)
class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    char unk00[0x80];
    VM* pVM;   // 80
};

} // namespace InstanceTraits

namespace Instances {
namespace fl {

// src: Scaleform SDK (Instances::fl::Object, the traits pointer)
class Object
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    char unk00[0x28];
    InstanceTraits::Traits* pTraits;   // 28
    char unk30[0x40 - 0x30];
};

} // namespace fl

namespace fl_geom {

// src: PC_PDB_2019
class PerspectiveProjection : public fl::Object
{
public:
    void focalLengthSet(const Value& result, double value);

    float projectionCenter[2];     // 40 Render::Point<float>
    double focalLength;            // 48
    double fieldOfView;            // 50
    DisplayObject* pDispObj;       // 58
};

void PerspectiveProjection::focalLengthSet(const Value& result, double value)
{
    focalLength = (float)value;
    fieldOfView = atan(GetVM().GetMovieRoot()->GetMovieImpl()->GetVisibleFrameRect().Width() / (focalLength * 2)) *
                  (360 / 3.1415926535897932);
    if (pDispObj)
    {
        pDispObj->SetFOV(fieldOfView);
        pDispObj->SetFocalLength(focalLength * 20);
    }
}

} // namespace fl_geom
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423cf970

// @f4 0x1423cfd60
namespace f4m_1423cfd60 {
// src: PC_PDB_2019 0x1423cfd60 (function name)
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

        // src: PDB 1.10.155 (base, SetIdentity, Clear, the conversion to Matrix3x4<float>)
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            void Clear() { memset(this->M, 0, sizeof(this->M)); }

            void SetIdentity()
            {
                Clear();
                this->M[0][0] = 1;
                this->M[1][1] = 1;
                this->M[2][2] = 1;
                this->M[3][3] = 1;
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
                    // src: PDB 1.10.155 (class, base, members, identity and its parameter)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        void identity(const Value& result);

                    private:
                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Matrix3D.identity(): the matrix becomes the identity, and the display object it
                    // belongs to, if any, takes it on.
                    void Matrix3D::identity(const Value& result)
                    {
                        mat4.SetIdentity();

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
}   // namespace f4m_1423cfd60
