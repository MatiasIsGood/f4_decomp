// src/f4staging/f4blk_1423c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>

// @f4 0x1423cb030
namespace f4m_1423cb030 {
extern unsigned char DAT_142f0ae30[];

struct CreatedObject
{
    void* unknown000;
    uint8_t unknown008[0x38];
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142166f40(CreatedObject* object, void* source);
void* FUN_1420be0d0(void* output, CreatedObject* object);

void* FUN_1423cb030(void* context, void* output, void* source)
{
    CreatedObject* created = FUN_142080150(source);
    if (created != NULL)
    {
        FUN_142166f40(created, source);
        created->unknown000 = &DAT_142f0ae30;
        created->unknown040 = 0;
        created->unknown048 = 0;
        created->unknown050 = 0;
        created->unknown058 = 0;
    }
    else
    {
        created = NULL;
    }
    return FUN_1420be0d0(output, created);
}
}   // namespace f4m_1423cb030

// @f4 0x1423cb0b0
namespace f4m_1423cb0b0 {
// src: PC_PDB_2019 0x1423cb0b0

namespace Scaleform {
namespace Render {

// src: PC_PDB_2019 0x1423cb0b0
template <typename T>
class Matrix4x4Data {
public:
    T M[4][4];
};

// src: PC_PDB_2019 0x1423cb0b0
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T> {
public:
    void MultiplyMatrix_NonOpt(const Matrix4x4<T>& m1, const Matrix4x4<T>& m2);
};

// src: PC_PDB_2019 0x1423cb0b0
template <typename T>
void Matrix4x4<T>::MultiplyMatrix_NonOpt(const Matrix4x4<T>& m1, const Matrix4x4<T>& m2) {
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

template void Matrix4x4<double>::MultiplyMatrix_NonOpt(const Matrix4x4<double>& m1, const Matrix4x4<double>& m2);

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423cb0b0

// @f4 0x1423cb480
namespace f4m_1423cb480 {
double FUN_142937ac8(double, double, double);

double FUN_1423cb480(uint64_t arg1)
{
    const double value111 = *reinterpret_cast<const double*>(arg1);
    const double value201 = *reinterpret_cast<const double*>(arg1 + 0x8);
    const double value371 = *reinterpret_cast<const double*>(arg1 + 0x10);
    const double callResult711 = FUN_142937ac8((((value111 * value111) + (value201 * value201)) + (value371 * value371)), (value201 * value201), (value371 * value371));
    *reinterpret_cast<double*>(arg1) = (value111 / callResult711);
    *reinterpret_cast<double*>(arg1 + 0x8) = (value201 / callResult711);
    *reinterpret_cast<double*>(arg1 + 0x10) = (value371 / callResult711);
    return callResult711;
}
}   // namespace f4m_1423cb480

// @f4 0x1423cb500
namespace f4m_1423cb500 {
// FUN_1423cb500
struct Obj_1423cb500 {
    char pad[0x20];
    uint32_t refs;
};

struct TaggedPtr_1423cb500 {
    uintptr_t value;
};

void FUN_1420c6790(Obj_1423cb500* p);

TaggedPtr_1423cb500* FUN_1423cb500(TaggedPtr_1423cb500* self, TaggedPtr_1423cb500 other)
{
    uintptr_t old = self->value;
    if (other.value == old)
        return self;
    if (old) {
        if (old & 1) {
            self->value = old - 1;
        }
        else {
        Obj_1423cb500* obj = (Obj_1423cb500*)old;
        uint32_t count = obj->refs;
        if (count & 0x3fffff) {
            obj->refs = count - 1;
            FUN_1420c6790(obj);
        }
        }
    }
    self->value = other.value;
    return self;
}
}   // namespace f4m_1423cb500

// @f4 0x1423cb560
namespace f4m_1423cb560 {
struct Object;
struct Localm88;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
};

struct Localm88
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
};

void FUN_1423cb0b0(Object*, void*, unsigned __int64);

void FUN_1423cb560(Object* apThis, unsigned __int64 auiArg1)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = apThis->u0;
	kLocalm88.u8 = apThis->u8;
	kLocalm88.u10 = apThis->u10;
	kLocalm88.u18 = apThis->u18;
	kLocalm88.u20 = apThis->u20;
	kLocalm88.u28 = apThis->u28;
	kLocalm88.u30 = apThis->u30;
	kLocalm88.u38 = apThis->u38;
	kLocalm88.u40 = apThis->u40;
	kLocalm88.u48 = apThis->u48;
	kLocalm88.u50 = apThis->u50;
	kLocalm88.u58 = apThis->u58;
	kLocalm88.u60 = apThis->u60;
	kLocalm88.u68 = apThis->u68;
	kLocalm88.u70 = apThis->u70;
	kLocalm88.u78 = apThis->u78;
	FUN_1423cb0b0(apThis, &kLocalm88, auiArg1);
}
}   // namespace f4m_1423cb560

// @f4 0x1423cb6c0
namespace f4m_1423cb6c0 {
// A 2x4 matrix of doubles.  src: reasoned name
struct Matrix
{
    double m[2][4];
};

// Builds the rotation matrix for the given angle.
extern "C" Matrix* FUN_1423cb6c0(Matrix* result, double angle)
{
    double c = cos(angle);
    double s = sin(angle);
    result->m[0][0] = c;
    result->m[0][1] = -s;
    result->m[0][2] = 0.0;
    result->m[0][3] = 0.0;
    result->m[1][0] = s;
    result->m[1][1] = c;
    result->m[1][2] = 0.0;
    result->m[1][3] = 0.0;
    return result;
}
}   // namespace f4m_1423cb6c0

// @f4 0x1423cb890
namespace f4m_1423cb890 {
// src: PC_PDB_2019 0x1423cb890 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (members)
        template <class T>
        class Point3
        {
        public:
            T x;
            T y;
            T z;
        };

        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix4x4Data
        {
        public:
            T M[4][4];
        };

        template <class T> class Matrix4x4;

        // src: PDB 1.10.155 (base, constructor, Clear, SetIdentity, Rotation)
        template <>
        class Matrix4x4<double> : public Matrix4x4Data<double>
        {
        public:
            Matrix4x4() { SetIdentity(); }

            void Clear() { memset(M, 0, sizeof(M)); }
            void SetIdentity()
            {
                Clear();
                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
                M[3][3] = 1;
            }

            static Matrix4x4 Rotation(double angle, const Point3<double>& axis);
        };

        Matrix4x4<double> Matrix4x4<double>::Rotation(double angle, const Point3<double>& axis)
        {
            Matrix4x4<double> result;

            // the rotation by angle about the unit axis
            double cosine = cosf((float)angle);
            double sine = sinf((float)angle);
            double versine = 1.0f - cosine;
            double xSq = axis.x * axis.x;
            double ySq = axis.y * axis.y;
            double zSq = axis.z * axis.z;
            double xyV = axis.x * axis.y * versine;
            double xzV = axis.x * axis.z * versine;
            double yzV = axis.y * axis.z * versine;
            double xSin = axis.x * sine;
            double ySin = axis.y * sine;
            double zSin = axis.z * sine;

            result.M[0][0] = xSq * versine + cosine;
            result.M[0][1] = xyV - zSin;
            result.M[0][2] = xzV + ySin;
            result.M[1][0] = xyV + zSin;
            result.M[1][1] = ySq * versine + cosine;
            result.M[1][2] = yzV - xSin;
            result.M[2][0] = xzV - ySin;
            result.M[2][1] = yzV + xSin;
            result.M[2][2] = zSq * versine + cosine;

            return result;
        }
    }
}
}   // namespace f4m_1423cb890

// @f4 0x1423cba10
namespace f4m_1423cba10 {
struct Transform128_1423cba10 {
    double x;
    uint8_t unk08[0x20];
    double y;
    uint8_t unk30[0x20];
    double z;
    uint8_t unk58[0x20];
    double scale;
};

Transform128_1423cba10* FUN_1423cba10(Transform128_1423cba10* transform, double x, double y, double z, double w)
{
    memset(transform, 0, 0x80);
    transform->x = x;
    transform->y = y;
    transform->z = z;
    transform->scale = 1.0;
    return transform;
}
}   // namespace f4m_1423cba10

// @f4 0x1423cbb10
namespace f4m_1423cbb10 {
// A reference-counted object: the intrusive counter lives at offset 0x20.
struct RefCounted {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t refCount;
};

// A smart pointer holding one reference-counted object.
struct Handle {
    RefCounted* ptr;
};

// Releases one strong reference held by a RefCounted object.
void FUN_1420c6790(RefCounted* object);

// src: reasoned from intrusive refcount at 0x20 and the release call.
// Rebinds a smart pointer to the object held by another, keeping both
// reference counts consistent. The low bit of a held pointer marks a weak
// reference, which is cleared instead of released.
Handle* RefCountedHandle_Assign(Handle* self, const Handle* other)
{
    if (other != self) {
        RefCounted* incoming = other->ptr;
        if (incoming)
            incoming->refCount = (incoming->refCount + 1) & 0x8fbfffffu;

        RefCounted* held = self->ptr;
        if (held) {
            if ((uintptr_t)held & 1) {
                self->ptr = (RefCounted*)((uintptr_t)held - 1);
            } else if (held->refCount & 0x3fffffu) {
                held->refCount--;
                FUN_1420c6790(held);
            }
        }

        self->ptr = other->ptr;
    }
    return self;
}
}   // namespace f4m_1423cbb10

// @f4 0x1423cbb80
namespace f4m_1423cbb80 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void FUN_1420c6790(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* FUN_1423cbb80(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    FUN_1420c6790(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_1423cbb80

// @f4 0x1423cbbf0
namespace f4m_1423cbbf0 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void FUN_1420c6790(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* FUN_1423cbbf0(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    FUN_1420c6790(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_1423cbbf0

// @f4 0x1423cbc60
namespace f4m_1423cbc60 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void FUN_1420c6790(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* FUN_1423cbc60(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    FUN_1420c6790(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_1423cbc60

// @f4 0x1423cbcd0
namespace f4m_1423cbcd0 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void FUN_1420c6790(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* FUN_1423cbcd0(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    FUN_1420c6790(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_1423cbcd0

// @f4 0x1423cbd50
namespace f4m_1423cbd50 {
uint64_t FUN_142936d38(uint64_t, uint32_t, uint32_t);

uint64_t FUN_1423cbd50(uint64_t arg1)
{
    FUN_142936d38(arg1, 0, 0x80);
    *reinterpret_cast<uint64_t*>(arg1) = 0x3ff0000000000000ULL;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = 0x3ff0000000000000ULL;
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = 0x3ff0000000000000ULL;
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = 0x3ff0000000000000ULL;
    return 0x3ff0000000000000ULL;
}
}   // namespace f4m_1423cbd50

// @f4 0x1423cbd90
namespace f4m_1423cbd90 {
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4 {
public:
    void SetIdentity() {
        M[0][0] = T(1); M[0][1] = T(0); M[0][2] = T(0); M[0][3] = T(0);
        M[1][0] = T(0); M[1][1] = T(1); M[1][2] = T(0); M[1][3] = T(0);
    }
    void SetInverse(const Matrix2x4<T>& m);
    T M[2][4];
};
}}

// src: PC_PDB_2019 0x1423cbd90
template <>
void Scaleform::Render::Matrix2x4<double>::SetInverse(const Matrix2x4<double>& m) {
    double det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
    if (det == 0) {
        SetIdentity();
        M[0][3] = -m.M[0][3];
        M[1][3] = -m.M[1][3];
    } else {
        double invDet = 1.0 / det;
        M[0][0] = m.M[1][1] * invDet;
        M[1][1] = m.M[0][0] * invDet;
        M[0][1] = -m.M[0][1] * invDet;
        M[1][0] = -m.M[1][0] * invDet;
        M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
        M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
    }
}
}   // namespace f4m_1423cbd90

// @f4 0x1423cbfe0
namespace f4m_1423cbfe0 {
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
    // Transforms p as the point (x, y, z, 1).
    // src: PC_PDB_2019 0x1423cbfe0
    Point3<T> Transform(const Point3<T>& p) const
    {
        return Point3<T>(M[0][0] * p.x + M[0][1] * p.y + M[0][2] * p.z + M[0][3],
                         M[1][0] * p.x + M[1][1] * p.y + M[1][2] * p.z + M[1][3],
                         M[2][0] * p.x + M[2][1] * p.y + M[2][2] * p.z + M[2][3]);
    }

    T M[4][4];
};

template Point3<double> Matrix4x4<double>::Transform(const Point3<double>& p) const;

}
}
}   // namespace f4m_1423cbfe0
