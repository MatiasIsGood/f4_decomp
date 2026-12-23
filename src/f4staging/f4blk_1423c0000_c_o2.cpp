// src/f4staging/f4blk_1423c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <math.h>
#include <new>

// @f4 0x1423cc080
namespace f4m_1423cc080 {
struct TransformState_1423cc080 {
    double unk00;
    double unk08;
    double unk10;
    double unk18;
    double unk20;
    double unk28;
    double unk30;
    double unk38;
    double unk40;
    double unk48;
    double unk50;
    double unk58;
    double unk60;
    double unk68;
    double unk70;
    double unk78;
};

TransformState_1423cc080* FUN_1423cc080(TransformState_1423cc080* state, double a, double b, double c)
{
    memset(state, 0, 0x80);
    state->unk18 = a;
    state->unk38 = b;
    state->unk58 = c;
    state->unk00 = 1.0;
    state->unk28 = 1.0;
    state->unk50 = 1.0;
    state->unk78 = 1.0;
    return state;
}
}   // namespace f4m_1423cc080

// @f4 0x1423cc100
namespace f4m_1423cc100 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix4x4
{
public:
    Matrix4x4() {}

    Matrix4x4 GetTranspose() const
    {
        Matrix4x4 m;
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                m.M[j][i] = M[i][j];
            }
        }
        return m;
    }

    // Swaps rows and columns.
    // src: PC_PDB_2019 0x1423cc100
    void Transpose()
    {
        *this = GetTranspose();
    }

    T M[4][4];
};

template void Matrix4x4<double>::Transpose();

}
}
}   // namespace f4m_1423cc100

// @f4 0x1423cc2b0
namespace f4m_1423cc2b0 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Point3
{
public:
    T Dot(const Point3& p) const { return x * p.x + y * p.y + z * p.z; }

    // Sets this point to the cross product a x b.
    void Cross(const Point3& a, const Point3& b)
    {
        x = a.y * b.z - a.z * b.y;
        y = a.z * b.x - a.x * b.z;
        z = a.x * b.y - a.y * b.x;
    }

    void Normalize()
    {
        T length = sqrt(x * x + y * y + z * z);
        x /= length;
        y /= length;
        z /= length;
    }

    T x;
    T y;
    T z;
};

template<typename T>
class Matrix3x4
{
public:
    // View (camera) matrix for a camera at eyePt looking along zAxis, with upVec giving the up direction.
    // src: PC_PDB_2019 0x1423cc2b0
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

    T M[3][4];
};

template void Matrix3x4<double>::View(const Point3<double>& eyePt, const Point3<double>& zAxis, const Point3<double>& upVec);

}
}
}   // namespace f4m_1423cc2b0

// @f4 0x1423cc4a0
namespace f4m_1423cc4a0 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Point3
{
public:
    T x;
    T y;
    T z;
};

template<typename T>
class Matrix4x4;

template<typename T>
class Matrix3x4
{
public:
    Matrix3x4() {}

    Matrix3x4(const Matrix4x4<T>& m)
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

    void View(const Point3<T>& eye, const Point3<T>& lookAt, const Point3<T>& up);

    T M[3][4];
};

template<typename T>
class Matrix4x4
{
public:
    Matrix4x4() {}

    // View (camera) matrix: the 3x4 view transform in the top three rows, then (0, 0, 0, 1).
    // src: PC_PDB_2019 0x1423cc4a0
    void View(const Point3<T>& eye, const Point3<T>& lookAt, const Point3<T>& up)
    {
        // The top three rows are viewed as a Matrix3x4 constructed in place (from an unset matrix; View overwrites them).
        Matrix4x4<T> m;
        Matrix3x4<T>* m34 = new (this) Matrix3x4<T>(m);
        m34->View(eye, lookAt, up);
        M[3][0] = 0;
        M[3][1] = 0;
        M[3][2] = 0;
        M[3][3] = 1;
    }

    T M[4][4];
};

template void Matrix4x4<double>::View(const Point3<double>& eye, const Point3<double>& lookAt, const Point3<double>& up);

}
}
}   // namespace f4m_1423cc4a0

// @f4 0x1423cc560
namespace f4m_1423cc560 {
struct Vec3_1423cc560 {
    double x;
    double y;
    double z;
};

void FUN_1423cc4a0(void* self, const Vec3_1423cc560* point, const Vec3_1423cc560* direction, void* arg);

void FUN_1423cc560(void* self, const Vec3_1423cc560* point, const Vec3_1423cc560* origin, void* arg)
{
    const double* p = &point->x;
    const double* o = &origin->x;

    double d0 = p[0] - o[0];
    double d1 = p[1] - o[1];
    double d2 = p[2] - o[2];

    double sum = d0 * d0;
    sum += d1 * d1;
    sum += d2 * d2;

    double length = sqrt(sum);

    Vec3_1423cc560 direction;
    double* dir = &direction.x;
    dir[0] = d0 / length;
    dir[1] = d1 / length;
    dir[2] = d2 / length;

    FUN_1423cc4a0(self, point, &direction, arg);
}
}   // namespace f4m_1423cc560

// @f4 0x1423cc760
namespace f4m_1423cc760 {
// src: PC_PDB_2019 0x1423cc760

extern "C" char DAT_142f0ae30[];
extern "C" void FUN_142166f40(void* obj, void* traits) throw();

namespace Scaleform {
namespace GFx {

class ASStringNode {
    char pad[0x18];
public:
    unsigned int RefCount;
    void ReleaseNode() throw();
};

class ASString {
public:
    ASStringNode* pNode;
    ~ASString() throw() {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
};

namespace AS3 {

class VM {
public:
    enum ErrorID { eUninitializedVarError = 0x3f1 };
    class Error {
    public:
        char pad[8];
        ASString String;
        Error(ErrorID id, VM& vm) throw();
    };
    void ThrowUninitializedError(const Error& e) throw();
};

template <unsigned int N>
class RefCountBaseGC {
public:
    void* pVTable;              // +0x00
    char pad0[0x18];
    unsigned int RefCount;      // +0x20
private:
    void ReleaseInternal() const throw();
    friend class Vector3D_friend;
public:
    void callReleaseInternal() const throw() { ReleaseInternal(); }
};

class Traits {
public:
    char pad[0x80];
    VM* pVM;                    // +0x80
    void* Alloc() const throw();
};

namespace InstanceTraits {
class Traits : public Scaleform::GFx::AS3::Traits {
};
}

namespace Instances {
namespace fl {

class Object : public RefCountBaseGC<328> {
protected:
    Object(InstanceTraits::Traits& t) throw();
public:
    InstanceTraits::Traits* pTraits;   // +0x28
    char pad1[0x10];                    // +0x30..+0x3f
};

} // namespace fl
} // namespace Instances

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances {
namespace fl_geom {

class Vector3D : public Instances::fl::Object {
public:
    double x;   // +0x40
    double y;   // +0x48
    double z;   // +0x50
    double w;   // +0x58

    void add(SPtr<Vector3D>& result, Vector3D* v);
};

} // namespace fl_geom
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;
using Scaleform::GFx::AS3::Instances::fl_geom::Vector3D;

// src: PC_PDB_2019 0x1423cc760
void Vector3D::add(SPtr<Vector3D>& result, Vector3D* v) throw()
{
    if (!v) {
        VM& vm = *pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eUninitializedVarError, vm));
        return;
    }

    InstanceTraits::Traits* traits = pTraits;
    void* mem = traits->Alloc();
    Vector3D* res;
    if (mem) {
        FUN_142166f40(mem, traits);
        *((void**)mem) = DAT_142f0ae30;
        res = (Vector3D*)mem;
        res->x = 0.0;
        res->y = 0.0;
        res->z = 0.0;
        res->w = 0.0;
    } else
        res = 0;

    res->x = x + v->x;
    res->y = y + v->y;
    res->z = z + v->z;

    if (res != result.pObject) {
        Vector3D* old = result.pObject;
        if (old) {
            if ((size_t)old & 1)
                result.pObject = (Vector3D*)((size_t)old - 1);
            else if ((old->RefCount & 0x3fffff) != 0) {
                --old->RefCount;
                old->callReleaseInternal();
            }
        }
        result.pObject = res;
    }
}
}   // namespace f4m_1423cc760

// @f4 0x1423cc890
namespace f4m_1423cc890 {
struct Vector3d_1423cc890 {
    uint64_t unk00;     
    uint64_t unk08;     
    uint64_t unk10;     
    uint64_t unk18;     
    uint64_t unk20;     
    uint64_t unk28;     
    uint64_t unk30;     
    uint64_t unk38;     
    double x;           
    double y;           
    double z;           
};

void FUN_1423cc890(void* unused, double* result, const Vector3d_1423cc890* a, const Vector3d_1423cc890* b)
{
    double ay = a->y;
    double ax = a->x;
    double az = a->z;
    double by = b->y;
    double bx = b->x;
    double bz = b->z;

    double dot = ay * by + ax * bx + az * bz;
    double lenA = sqrt(ay * ay + ax * ax + az * az);
    double lenB = sqrt(bx * bx + by * by + bz * bz);

    *result = acos(dot / (lenA * lenB));
}
}   // namespace f4m_1423cc890
