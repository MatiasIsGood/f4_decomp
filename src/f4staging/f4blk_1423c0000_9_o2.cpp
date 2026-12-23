// src/f4staging/f4blk_1423c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <math.h>

// @f4 0x1423c9150
namespace f4m_1423c9150 {
// src: PC_PDB_2019 0x1423c9150
namespace Scaleform { namespace GFx { namespace AS3 {
class CheckResult {
public:
    bool ok;
    CheckResult(bool b) throw() : ok(b) {}
    operator bool() const throw() { return ok; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const throw();
    unsigned long long Flags;
    unsigned long long Bonus;
    unsigned long long v0;
    unsigned long long v1;
};
namespace Instances {
namespace fl {
class Object {
public:
    virtual void vslot0();
    char pad[0x38];
};
}
namespace fl_geom {
class Matrix : public fl::Object {
public:
    double a, b, c, d, tx, ty;
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
};
void Matrix::AS3Constructor(unsigned int argc, const Value* argv)
{
    a = 1.0;
    b = 0.0;
    c = 0.0;
    d = 1.0;
    tx = 0.0;
    ty = 0.0;
    if (argc > 0 && argv[0].Convert2Number(a)
        && argc > 1 && argv[1].Convert2Number(b)
        && argc > 2 && argv[2].Convert2Number(c)
        && argc > 3 && argv[3].Convert2Number(d)
        && argc > 4 && argv[4].Convert2Number(tx)
        && argc > 5)
        argv[5].Convert2Number(ty);
}
}}}}}
}   // namespace f4m_1423c9150

// @f4 0x1423c9270
namespace f4m_1423c9270 {
namespace Scaleform { namespace GFx {
namespace NumberUtil { bool IsNaN(double number); }
namespace AS3 {
class CheckResult {
    bool Result;
public:
    operator bool() const { return Result; }
};
class Value {
    uint64_t Storage[4];
public:
    CheckResult Convert2Number(double& number) const;
};
namespace Instances { namespace fl_geom {
class PerspectiveProjection {
protected:
    virtual void AS3Constructor(unsigned argc, const Value* argv);
private:
    char ObjectState[0x38];
    float ProjectionCenterX;
    float ProjectionCenterY;
    double FocalLength;
    double FieldOfView;
};

// src: reasoned from the registered constructor and its numeric conversions
void PerspectiveProjection::AS3Constructor(unsigned argc, const Value* argv)
{
    if (argc > 0) {
        double number;
        if (argv[0].Convert2Number(number)) {
            if (number != 0.0)
                FieldOfView = number;
            if (argc > 1 && argv[1].Convert2Number(number)) {
                if (number != 0.0)
                    FocalLength = number;
                double y;
                double x;
                if (argc > 2 && argv[2].Convert2Number(x) && argv[3].Convert2Number(y)) {
                    const double centerX = x;
                    if (!NumberUtil::IsNaN(centerX) && !NumberUtil::IsNaN(y)) {
                        ProjectionCenterX = static_cast<float>(centerX);
                        ProjectionCenterY = static_cast<float>(y);
                    }
                }
            }
        }
    }
}
}}}}}
}   // namespace f4m_1423c9270

// @f4 0x1423c9390
namespace f4m_1423c9390 {
struct Slot_1423c9390 {
    uint8_t unk00[0x20];
};

struct Owner_1423c9390 {
    uint8_t unk00[0x40];
    uint64_t value40;
    uint64_t value48;
};

uint8_t* FUN_1420872e0(Slot_1423c9390* slot, uint32_t* scratch, uint64_t* value);

void FUN_1423c9390(Owner_1423c9390* owner, uint32_t count, Slot_1423c9390* slots)
{
    uint32_t scratch;
    if (count == 0)
        return;
    if (!*FUN_1420872e0(&slots[0], &scratch, &owner->value40) || count <= 1)
        return;
    FUN_1420872e0(&slots[1], &scratch, &owner->value48);
}
}   // namespace f4m_1423c9390

// @f4 0x1423c93f0
namespace f4m_1423c93f0 {
struct Slot_1423c93f0 {
    uint8_t unk00[0x20];
};

struct Owner_1423c93f0 {
    uint8_t unk00[0x40];
    uint64_t value40;
    uint64_t value48;
    uint64_t value50;
    uint64_t value58;
};

uint8_t* FUN_1420872e0(Slot_1423c93f0* slot, uint32_t* scratch, uint64_t* value);

void FUN_1423c93f0(Owner_1423c93f0* owner, uint32_t count, Slot_1423c93f0* slots)
{
    uint32_t scratch;
    if (count == 0)
        return;
    if (!*FUN_1420872e0(&slots[0], &scratch, &owner->value50) || count <= 1)
        return;
    if (!*FUN_1420872e0(&slots[1], &scratch, &owner->value58) || count <= 2)
        return;
    if (!*FUN_1420872e0(&slots[2], &scratch, &owner->value48) || count <= 3)
        return;
    FUN_1420872e0(&slots[3], &scratch, &owner->value40);
}
}   // namespace f4m_1423c93f0

// @f4 0x1423c9490
namespace f4m_1423c9490 {
// Does nothing (an empty override or callback).
void FUN_1423c9490()
{
}
}   // namespace f4m_1423c9490

// @f4 0x1423c94a0
namespace f4m_1423c94a0 {
struct Slot_1423c94a0 {
    uint8_t unk00[0x20];
};

struct Owner_1423c94a0 {
    uint8_t unk00[0x40];
    uint64_t value40;
    uint64_t value48;
    uint64_t value50;
    uint64_t value58;
};

uint8_t* FUN_1420872e0(Slot_1423c94a0* slot, uint32_t* scratch, uint64_t* value);

void FUN_1423c94a0(Owner_1423c94a0* owner, uint32_t count, Slot_1423c94a0* slots)
{
    uint32_t scratch;
    if (count == 0)
        return;
    if (!*FUN_1420872e0(&slots[0], &scratch, &owner->value40) || count <= 1)
        return;
    if (!*FUN_1420872e0(&slots[1], &scratch, &owner->value48) || count <= 2)
        return;
    if (!*FUN_1420872e0(&slots[2], &scratch, &owner->value50) || count <= 3)
        return;
    FUN_1420872e0(&slots[3], &scratch, &owner->value58);
}
}   // namespace f4m_1423c94a0

// @f4 0x1423c95d0
namespace f4m_1423c95d0 {
// 0x80-byte value: sixteen named qwords keep the copy unrolled.
struct Src141 {
    uint64_t a;             // +0x00
    uint64_t b;             // +0x08
    uint64_t c;             // +0x10
    uint64_t d;             // +0x18
    uint64_t e;             // +0x20
    uint64_t f;             // +0x28
    uint64_t g;             // +0x30
    uint64_t h;             // +0x38
    uint64_t i;             // +0x40
    uint64_t j;             // +0x48
    uint64_t k;             // +0x50
    uint64_t l;             // +0x58
    uint64_t m;             // +0x60
    uint64_t n;             // +0x68
    uint64_t o;             // +0x70
    uint64_t p;             // +0x78
};

extern void FUN_1423cb0b0(void*, void*, void*);

void FUN_1423c95d0(Src141* src, void* p2)
{
    Src141 local;
    local.a = src->a;
    local.b = src->b;
    local.c = src->c;
    local.d = src->d;
    local.e = src->e;
    local.f = src->f;
    local.g = src->g;
    local.h = src->h;
    local.i = src->i;
    local.j = src->j;
    local.k = src->k;
    local.l = src->l;
    local.m = src->m;
    local.n = src->n;
    local.o = src->o;
    local.p = src->p;
    FUN_1423cb0b0(src, p2, &local);
}
}   // namespace f4m_1423c95d0

// @f4 0x1423c9670
namespace f4m_1423c9670 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    Matrix2x4() {}

    Matrix2x4(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }

    Matrix2x4(T sx, T shx, T tx, T shy, T sy, T ty)
    {
        M[0][0] = sx;
        M[0][1] = shx;
        M[0][2] = 0;
        M[0][3] = tx;
        M[1][0] = shy;
        M[1][1] = sy;
        M[1][2] = 0;
        M[1][3] = ty;
    }

    static Matrix2x4 Scaling(T sx, T sy) { return Matrix2x4(sx, 0, 0, 0, sy, 0); }

    // Multiplies m in before this matrix (this = this * m).
    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        Matrix2x4 t(*this);
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[1][2] = 0;
        M[0][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }

    Matrix2x4& PrependScaling(T sx, T sy)
    {
        return Prepend(Scaling(sx, sy));
    }

    void SetIdentity()
    {
        M[0][0] = 1;
        M[0][1] = 0;
        M[0][2] = 0;
        M[0][3] = 0;
        M[1][0] = 0;
        M[1][1] = 1;
        M[1][2] = 0;
        M[1][3] = 0;
    }

    void SetInverse(const Matrix2x4& m);

    void Invert()
    {
        Matrix2x4 m(*this);
        SetInverse(m);
    }

    Matrix2x4 GetInverse() const
    {
        Matrix2x4 m(*this);
        m.Invert();
        return m;
    }

    static Matrix2x4 Rotation(T angle)
    {
        T cosAngle = cos(angle);
        T sinAngle = sin(angle);
        return Matrix2x4(cosAngle, -sinAngle, 0, sinAngle, cosAngle, 0);
    }

    // Applies m after this matrix (this = m * this).
    Matrix2x4& Append(const Matrix2x4& m)
    {
        Matrix2x4 t(*this);
        M[0][0] = m.M[0][0] * t.M[0][0] + m.M[0][1] * t.M[1][0];
        M[1][0] = m.M[1][0] * t.M[0][0] + m.M[1][1] * t.M[1][0];
        M[0][1] = m.M[0][0] * t.M[0][1] + m.M[0][1] * t.M[1][1];
        M[1][1] = m.M[1][0] * t.M[0][1] + m.M[1][1] * t.M[1][1];
        M[0][2] = 0;
        M[1][2] = 0;
        M[0][3] = m.M[0][0] * t.M[0][3] + m.M[0][1] * t.M[1][3] + m.M[0][3];
        M[1][3] = m.M[1][0] * t.M[0][3] + m.M[1][1] * t.M[1][3] + m.M[1][3];
        return *this;
    }

    // Rotates by angle radians after this matrix.
    // src: PC_PDB_2019 0x1423c9670
    Matrix2x4& AppendRotation(T angle)
    {
        return Append(Rotation(angle));
    }

    T M[2][4];
};

template Matrix2x4<double>& Matrix2x4<double>::AppendRotation(double angle);

}
}
}   // namespace f4m_1423c9670

// @f4 0x1423c9900
namespace f4m_1423c9900 {
// The arc tangent.  src: reasoned name
extern "C" double atan(double aValue);

// The measured object.  src: reasoned name
struct Self
{
    char pad000[0x48];
    double m_d48;  // 0x48
};

// Reports the angle in degrees from the ratio.
// src: reasoned name
double FUN_1423c9900(Self* self, float a2)
{
    return atan((double)a2 / (self->m_d48 * 2.0)) * 114.59155902616465;
}
}   // namespace f4m_1423c9900

// @f4 0x1423c9930
namespace f4m_1423c9930 {
double FUN_142937b10(double radians);

struct Projection
{
    uint8_t projectionState[0x50];
    double fieldOfViewDegrees;

    double FUN_1423c9930(float viewportHeight) const;
};

double Projection::FUN_1423c9930(float viewportHeight) const
{
    const double halfHeight = viewportHeight * 0.5f;
    const double halfAngle = fieldOfViewDegrees * 0.5;
    const double angleRadians = halfAngle * 3.141592653589793 / 180.0;
    return halfHeight / FUN_142937b10(angleRadians);
}
}   // namespace f4m_1423c9930

// @f4 0x1423c9a60
namespace f4m_1423c9a60 {
extern "C" void FUN_1421ad990(void* self);
extern "C" void FUN_1421adc40(void* self);

struct Cls_1423c9a60 {
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
};

struct Src_1423c9a60 {
    uint8_t unk00[0x40];
    double unk40;
    double unk48;
    double unk50;
    double unk58;
    double unk60;
    double unk68;
    double unk70;
    double unk78;
};

extern "C" Cls_1423c9a60* FUN_1423c9a60(Cls_1423c9a60* self, Src_1423c9a60* src)
{
    FUN_1421ad990(self);
    if (src != nullptr) {
        self->unk00 = static_cast<float>(src->unk70);
        self->unk04 = static_cast<float>(src->unk60);
        self->unk08 = static_cast<float>(src->unk50);
        self->unk0c = static_cast<float>(src->unk40);
        self->unk10 = static_cast<float>(src->unk78);
        self->unk14 = static_cast<float>(src->unk68);
        self->unk18 = static_cast<float>(src->unk58);
        self->unk1c = static_cast<float>(src->unk48);
        FUN_1421adc40(self);
    }
    return self;
}
}   // namespace f4m_1423c9a60

// @f4 0x1423c9b00
namespace f4m_1423c9b00 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix4x4
{
public:
    // Determinant, by expansion along the first row.
    // src: PC_PDB_2019 0x1423c9b00
    T GetDeterminant() const
    {
        return M[0][0] * GetMinor(*this, 1, 2, 3, 1, 2, 3) -
               M[0][1] * GetMinor(*this, 1, 2, 3, 0, 2, 3) +
               M[0][2] * GetMinor(*this, 1, 2, 3, 0, 1, 3) -
               M[0][3] * GetMinor(*this, 1, 2, 3, 0, 1, 2);
    }

    T M[4][4];

private:
    // Determinant of the 3x3 submatrix of m on rows r0..r2 and columns c0..c2.
    T GetMinor(const Matrix4x4& m, size_t r0, size_t r1, size_t r2, size_t c0, size_t c1, size_t c2) const
    {
        return m.M[r0][c0] * (m.M[r1][c1] * m.M[r2][c2] - m.M[r2][c1] * m.M[r1][c2]) -
               m.M[r0][c1] * (m.M[r1][c0] * m.M[r2][c2] - m.M[r2][c0] * m.M[r1][c2]) +
               m.M[r0][c2] * (m.M[r1][c0] * m.M[r2][c1] - m.M[r2][c0] * m.M[r1][c1]);
    }
};

template double Matrix4x4<double>::GetDeterminant() const;

}
}
}   // namespace f4m_1423c9b00

// @f4 0x1423c9cf0
namespace f4m_1423c9cf0 {
// src: PC_PDB_2019 0x1423c9cf0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set, SetIdentity, Clear,
        // Tx / Ty / Tz, GetInverse)
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            Matrix4x4() { SetIdentity(); }
            Matrix4x4(const Matrix4x4& mat) { *this = mat; }
            Matrix4x4(Element v1, Element v2, Element v3, Element v4, Element v5, Element v6, Element v7, Element v8,
                      Element v9, Element v10, Element v11, Element v12, Element v13, Element v14, Element v15,
                      Element v16)
            {
                this->M[0][0] = v1;
                this->M[0][1] = v2;
                this->M[0][2] = v3;
                this->M[0][3] = v4;
                this->M[1][0] = v5;
                this->M[1][1] = v6;
                this->M[1][2] = v7;
                this->M[1][3] = v8;
                this->M[2][0] = v9;
                this->M[2][1] = v10;
                this->M[2][2] = v11;
                this->M[2][3] = v12;
                this->M[3][0] = v13;
                this->M[3][1] = v14;
                this->M[3][2] = v15;
                this->M[3][3] = v16;
            }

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

            Element& Tx() { return this->M[0][3]; }
            Element& Ty() { return this->M[1][3]; }
            Element& Tz() { return this->M[2][3]; }
            const Element& Tx() const { return this->M[0][3]; }
            const Element& Ty() const { return this->M[1][3]; }
            const Element& Tz() const { return this->M[2][3]; }

            Matrix4x4 GetInverse() const;
        };

        // The inverse by cofactors: the 2x2 determinants of the lower rows give the first column's cofactors and
        // the determinant; those of other row pairs give the rest. A matrix that cannot be inverted gives the
        // identity with the translation negated.
        template <>
        Matrix4x4<double> Matrix4x4<double>::GetInverse() const
        {
            double a00 = M[0][0], a01 = M[0][1], a02 = M[0][2], a03 = M[0][3];
            double a10 = M[1][0], a11 = M[1][1], a12 = M[1][2], a13 = M[1][3];
            double a20 = M[2][0], a21 = M[2][1], a22 = M[2][2], a23 = M[2][3];
            double a30 = M[3][0], a31 = M[3][1], a32 = M[3][2], a33 = M[3][3];

            double pair0 = a20 * a31 - a21 * a30;
            double pair1 = a20 * a32 - a22 * a30;
            double pair2 = a20 * a33 - a23 * a30;
            double pair3 = a21 * a32 - a22 * a31;
            double pair4 = a21 * a33 - a23 * a31;
            double pair5 = a22 * a33 - a23 * a32;

            double c00 = +(pair5 * a11 - pair4 * a12 + pair3 * a13);
            double c10 = -(pair5 * a10 - pair2 * a12 + pair1 * a13);
            double c20 = +(pair4 * a10 - pair2 * a11 + pair0 * a13);
            double c30 = -(pair3 * a10 - pair1 * a11 + pair0 * a12);

            double determinant = (c00 * a00 + c10 * a01 + c20 * a02 + c30 * a03);
            if (determinant == 0)
            {
                Matrix4x4<double> tmp;
                tmp.Tx() = -Tx();
                tmp.Ty() = -Ty();
                tmp.Tz() = -Tz();
                return tmp;
            }
            double scale = 1 / determinant;

            double r00 = c00 * scale;
            double r10 = c10 * scale;
            double r20 = c20 * scale;
            double r30 = c30 * scale;

            double r01 = -(pair5 * a01 - pair4 * a02 + pair3 * a03) * scale;
            double r11 = +(pair5 * a00 - pair2 * a02 + pair1 * a03) * scale;
            double r21 = -(pair4 * a00 - pair2 * a01 + pair0 * a03) * scale;
            double r31 = +(pair3 * a00 - pair1 * a01 + pair0 * a02) * scale;

            pair0 = a10 * a31 - a11 * a30;
            pair1 = a10 * a32 - a12 * a30;
            pair2 = a10 * a33 - a13 * a30;
            pair3 = a11 * a32 - a12 * a31;
            pair4 = a11 * a33 - a13 * a31;
            pair5 = a12 * a33 - a13 * a32;

            double r02 = +(pair5 * a01 - pair4 * a02 + pair3 * a03) * scale;
            double r12 = -(pair5 * a00 - pair2 * a02 + pair1 * a03) * scale;
            double r22 = +(pair4 * a00 - pair2 * a01 + pair0 * a03) * scale;
            double r32 = -(pair3 * a00 - pair1 * a01 + pair0 * a02) * scale;

            pair0 = a21 * a10 - a20 * a11;
            pair1 = a22 * a10 - a20 * a12;
            pair2 = a23 * a10 - a20 * a13;
            pair3 = a22 * a11 - a21 * a12;
            pair4 = a23 * a11 - a21 * a13;
            pair5 = a23 * a12 - a22 * a13;

            double r03 = -(pair5 * a01 - pair4 * a02 + pair3 * a03) * scale;
            double r13 = +(pair5 * a00 - pair2 * a02 + pair1 * a03) * scale;
            double r23 = -(pair4 * a00 - pair2 * a01 + pair0 * a03) * scale;
            double r33 = +(pair3 * a00 - pair1 * a01 + pair0 * a02) * scale;

            return Matrix4x4<double>(r00, r01, r02, r03, r10, r11, r12, r13, r20, r21, r22, r23, r30, r31, r32, r33);
        }
    }
}
}   // namespace f4m_1423c9cf0
