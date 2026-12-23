// src/f4staging/f4blk_1421e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1421eb410
namespace f4m_1421eb410 {

namespace Scaleform {
namespace Render { class TreeNode; }
namespace GFx {
class InteractiveObject;
class MovieImpl {
public:
    struct Methods {
        void* preceding[70];
        bool (MovieImpl::*GetMovieFlagBit0)() const;
    };
    const Methods* methods;
};
class ASMovieRootBase {
public:
    void* vtable;
    int refCount;
    MovieImpl* movieImpl;
    void* asSupport;
    unsigned char avmVersion;
};
class DisplayObjectBase {
public:
    struct GeomDataType {
        int X, Y;
        double XScale, YScale, Rotation;
        float originalMatrix[2][4];
        double Z, ZScale, XRotation, YRotation;
    };
    struct Methods {
        void* beforeTransform[13];
        void (DisplayObjectBase::*UpdateTransform3D)();
        void* beforeAnimation[39];
        void (DisplayObjectBase::*SetAcceptAnimMoves)(bool);
    };
    struct Dispatch { const Methods* methods; };
    int refCount;
    void* weakProxy;
    void* logVTable;
    ASMovieRootBase* pASRoot;
    unsigned Id;
    int Depth;
    unsigned CreateFrame;
    InteractiveObject* pParent;
    float LastHitTestX, LastHitTestY;
    Render::TreeNode* pRenNode;
    GeomDataType* pGeomData;

    void EnsureGeomDataCreated();
    virtual void SetYRotation(double rotation);
};

union RotationBits { double number; uint64_t bits; };
static inline bool IsNaN(double value)
{
    RotationBits rep = { value };
    const uint64_t exponent = 0x7ff0000000000000ULL & rep.bits;
    const uint64_t fraction = rep.bits & 0xfffffffffffffULL;
    if (0x7ff0000000000000ULL == exponent)
        return fraction != 0;
    return false;
}

// src: PC_PDB_2019 0x1421eb410
void DisplayObjectBase::SetYRotation(double rotation)
{
    if (IsNaN(rotation))
        return;

    const Dispatch* dispatch = reinterpret_cast<const Dispatch*>(this);
    if (pASRoot && (pASRoot->movieImpl->*pASRoot->movieImpl->methods->GetMovieFlagBit0)())
        EnsureGeomDataCreated();
    else
        (this->*dispatch->methods->SetAcceptAnimMoves)(false);

    if (pASRoot->avmVersion == 1) {
        double angle = fmod(rotation, 360.0);
        if (angle > 180.0)
            angle -= 360.0;
        else if (angle < -180.0)
            angle += 360.0;
        pGeomData->YRotation = angle;
    } else {
        pGeomData->YRotation = rotation;
    }
    (this->*dispatch->methods->UpdateTransform3D)();
}
}
}
}   // namespace f4m_1421eb410

// @f4 0x1421eb7a0
namespace f4m_1421eb7a0 {
namespace Scaleform {
namespace GFx {

class MovieImpl {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual bool IsAS3();
};

class ASMovieRootBase {
public:
    uint8_t pad00[0x10];
    MovieImpl* pMovieImpl;
};

class DisplayObjectBase {
public:
    struct GeomDataType {
        uint8_t pad00[0x40];
        double Z;
    };

    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void UpdateViewAndPerspective();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void SetAcceptAnimMoves(bool accept);
    virtual void SetZ(double z);

    void EnsureGeomDataCreated();

    uint8_t pad08[0x18];
    ASMovieRootBase* pASRoot;
    uint8_t pad28[0x28];
    GeomDataType* pGeomData;
};

static inline bool IsNaN(double v) {
    union {
        double d;
        uint64_t u;
    } bits;
    bits.d = v;
    return ((bits.u & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL) &&
           ((bits.u & 0x000fffffffffffffULL) != 0);
}

static inline bool IsNEGATIVE_INFINITY(double v) {
    union {
        double d;
        uint64_t u;
    } bits;
    bits.d = v;
    return bits.u == 0xfff0000000000000ULL;
}

static inline bool IsPOSITIVE_INFINITY(double v) {
    union {
        double d;
        uint64_t u;
    } bits;
    bits.d = v;
    return bits.u == 0x7ff0000000000000ULL;
}

// src: PC_PDB_2019 0x1421eb7a0
void DisplayObjectBase::SetZ(double z) {
    if (IsNaN(z)) {
        return;
    }
    if (IsNEGATIVE_INFINITY(z) || IsPOSITIVE_INFINITY(z)) {
        z = 0.0;
    }
    if (pASRoot && pASRoot->pMovieImpl->IsAS3()) {
        EnsureGeomDataCreated();
    } else {
        SetAcceptAnimMoves(false);
    }
    pGeomData->Z = z;
    UpdateViewAndPerspective();
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421eb7a0

// @f4 0x1421eb860
namespace f4m_1421eb860 {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void OnTransformChanged();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void SetPerspectiveEnabled(bool enabled);
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void Dummy66();
    virtual void Dummy67();
    virtual void Dummy68();
    virtual void Dummy69();
    virtual bool IsAvm2Enabled();
};

struct ASMovieRootBase
{
    char pad[0x10];
    MovieImpl* pMovieImpl;
};

struct GeomDataType
{
    char pad[0x48];
    double ZScale;
};

class DisplayObjectBase
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void OnTransformChanged();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void SetPerspectiveEnabled(bool enabled);
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void Dummy66();
    virtual void Dummy67();
    virtual void Dummy68();
    virtual void Dummy69();
    virtual void SetZScale(double zscale);
    void EnsureGeomDataCreated();

    char pad08[0x18];
    ASMovieRootBase* pASRoot;       // 0x20
    char pad28[0x28];
    GeomDataType* pGeomData;        // 0x50
};

union DoubleBits { double d; unsigned long long i; };
static inline bool IsNaN(double v)
{
    DoubleBits u; u.d = v;
    return (u.i & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (u.i & 0xfffffffffffffULL) != 0;
}
static inline bool IsNegInf(double v) { DoubleBits u; u.d = v; return u.i == 0xfff0000000000000ULL; }
static inline bool IsPosInf(double v) { DoubleBits u; u.d = v; return u.i == 0x7ff0000000000000ULL; }

// src: PC_PDB_2019 0x1421eb860
void DisplayObjectBase::SetZScale(double zscale)
{
    if (IsNaN(zscale) || IsNegInf(zscale) || IsPosInf(zscale))
        return;
    if (pASRoot && pASRoot->pMovieImpl->IsAvm2Enabled())
        EnsureGeomDataCreated();
    else
        SetPerspectiveEnabled(false);
    pGeomData->ZScale = zscale;
    OnTransformChanged();
}

}}
}   // namespace f4m_1421eb860

// @f4 0x1421eb960
namespace f4m_1421eb960 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Point3
{
public:
    Point3(T x0, T y0, T z0) : x(x0), y(y0), z(z0) {}

    T x;
    T y;
    T z;
};

template<typename T>
class Matrix4x4
{
public:
    // Transforms p as (x, y, z, 1) and divides by the resulting w.
    // src: PC_PDB_2019 0x1421eb960
    Point3<T> TransformHomogeneous(const Point3<T>& p) const
    {
        T w = M[3][0] * p.x + M[3][1] * p.y + M[3][2] * p.z + M[3][3];
        return Point3<T>((M[0][0] * p.x + M[0][1] * p.y + M[0][2] * p.z + M[0][3]) / w,
                         (M[1][0] * p.x + M[1][1] * p.y + M[1][2] * p.z + M[1][3]) / w,
                         (M[2][0] * p.x + M[2][1] * p.y + M[2][2] * p.z + M[2][3]) / w);
    }

    T M[4][4];
};

template Point3<float> Matrix4x4<float>::TransformHomogeneous(const Point3<float>& p) const;

}
}
}   // namespace f4m_1421eb960
