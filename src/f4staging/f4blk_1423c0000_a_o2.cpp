// src/f4staging/f4blk_1423c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <stdint.h>
#include <new>

// @f4 0x1423ca3f0
namespace f4m_1423ca3f0 {
// src: PC_PDB_2019 0x1423ca3f0

namespace Scaleform {
namespace Render {

template <class T>
class Matrix4x4Data {
public:
    T M[4][4];
};

template <class T>
class Matrix4x4 : public Matrix4x4Data<T> {
public:
    Matrix4x4() {
        SetIdentity();
    }
    void SetIdentity() {
        memset(this->M, 0, sizeof(this->M));
        this->M[0][0] = 1;
        this->M[1][1] = 1;
        this->M[2][2] = 1;
        this->M[3][3] = 1;
    }
    const T* Data() const { return &this->M[0][0]; }
    T* Data() { return &this->M[0][0]; }
};

} // namespace Render

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Object {
public:
    char pad[64];
};
}
namespace fl_geom {

class Matrix3D : public fl::Object {
public:
    Scaleform::Render::Matrix4x4<double> mat4;
    void* pDispObj;

    Scaleform::Render::Matrix4x4<float> GetMatrix3DF() const;
};

Scaleform::Render::Matrix4x4<float> Matrix3D::GetMatrix3DF() const {
    Scaleform::Render::Matrix4x4<float> result;
    for (int i = 0; i < 16; ++i) result.Data()[i] = (float)mat4.Data()[i];
    return result;
}

}
}
}
}
}
}   // namespace f4m_1423ca3f0

// @f4 0x1423ca4d0
namespace f4m_1423ca4d0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
};

struct Object
{
	char pad00[0x40];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
};



Arg1* FUN_1423ca4d0(Object* apThis, Arg1* apArg1)
{
	apArg1->u10 = 0;
	apArg1->u30 = 0;
	apArg1->u0 = apThis->u40;
	apArg1->u20 = apThis->u48;
	apArg1->u8 = apThis->u50;
	apArg1->u28 = apThis->u58;
	apArg1->u18 = apThis->u60;
	apArg1->u38 = apThis->u68;
	return apArg1;
}
}   // namespace f4m_1423ca4d0

// @f4 0x1423ca510
namespace f4m_1423ca510 {
struct Matrix2F
{
	float M[2][4];
};

class DoubleTransform
{
public:
	Matrix2F FUN_1423ca510() const;

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	double   a;      // 40
	double   b;      // 48
	double   c;      // 50
	double   d;      // 58
	double   tx;     // 60
	double   ty;     // 68
};

Matrix2F DoubleTransform::FUN_1423ca510() const
{
	Matrix2F result;
	result.M[0][2] = 0.0f;
	result.M[1][2] = 0.0f;
	result.M[0][0] = (float)a;
	result.M[1][0] = (float)b;
	result.M[0][1] = (float)c;
	result.M[1][1] = (float)d;
	result.M[0][3] = (float)tx;
	result.M[1][3] = (float)ty;
	return result;
}
}   // namespace f4m_1423ca510

// @f4 0x1423ca570
namespace f4m_1423ca570 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix4x4
{
public:
    T M[4][4];

private:
    // Determinant of the 3x3 submatrix of m on rows r0..r2 and columns c0..c2.
    // src: PC_PDB_2019 0x1423ca570
    T GetMinor(const Matrix4x4& m, size_t r0, size_t r1, size_t r2, size_t c0, size_t c1, size_t c2) const
    {
        return m.M[r0][c0] * (m.M[r1][c1] * m.M[r2][c2] - m.M[r2][c1] * m.M[r1][c2]) -
               m.M[r0][c1] * (m.M[r1][c0] * m.M[r2][c2] - m.M[r2][c0] * m.M[r1][c2]) +
               m.M[r0][c2] * (m.M[r1][c0] * m.M[r2][c1] - m.M[r2][c0] * m.M[r1][c1]);
    }
};

template double Matrix4x4<double>::GetMinor(const Matrix4x4<double>& m, size_t r0, size_t r1, size_t r2, size_t c0, size_t c1, size_t c2) const;

}
}
}   // namespace f4m_1423ca570

// @f4 0x1423ca7b0
namespace f4m_1423ca7b0 {
struct Matrix8 {
    double a, b, c, d, e, f, g, h;
    Matrix8(const Matrix8& o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g), h(o.h) {}
};

struct Holder {
    Matrix8 data;
};

Holder* FUN_1423cbd90(Holder* self, Matrix8 value);

Holder* FUN_1423ca7b0(Holder* self) {
    FUN_1423cbd90(self, self->data);
    return self;
}
}   // namespace f4m_1423ca7b0

// @f4 0x1423ca820
namespace f4m_1423ca820 {
// Reasoned: a 128-byte value (copied as a whole).
struct FUN_1423ca820_Value
{
    uint64_t data[16];
};

struct FUN_1423ca820_Object
{
    FUN_1423ca820_Value FUN_1423c9cf0(); // computes the value from the current state
    void                FUN_1423ca820();

    FUN_1423ca820_Value value; // 0x00
};

// Replaces the object with the value it computes.
void FUN_1423ca820_Object::FUN_1423ca820()
{
    value = FUN_1423c9cf0();
}
}   // namespace f4m_1423ca820

// @f4 0x1423ca8f0
namespace f4m_1423ca8f0 {
extern "C" void* FUN_142080150(void* arg);
extern "C" void FUN_142166f40(void* self, void* arg);
extern "C" void* DAT_142f0ac20;

struct Cls_1423ca8f0 {
    uint8_t unk00[0x40];
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

extern "C" void** FUN_1423ca8f0(void** out, void* arg)
{
    void* rbx = FUN_142080150(arg);
    if (rbx != nullptr) {
        FUN_142166f40(rbx, arg);
        void* vtbl = &DAT_142f0ac20;
        *out = rbx;
        *reinterpret_cast<void**>(rbx) = vtbl;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        Cls_1423ca8f0* obj = static_cast<Cls_1423ca8f0*>(rbx);
        obj->unk70 = 0x3ff0000000000000ULL;
        obj->unk60 = 0x3ff0000000000000ULL;
        obj->unk50 = 0x3ff0000000000000ULL;
        obj->unk40 = 0x3ff0000000000000ULL;
        obj->unk78 = 0;
        obj->unk68 = 0;
        obj->unk58 = 0;
        obj->unk48 = 0;
        return out;
    }
    *out = rbx;
    return out;
}
}   // namespace f4m_1423ca8f0

// @f4 0x1423ca990
namespace f4m_1423ca990 {
struct MovieContext;
struct TransformState;

void* FUN_142080150(MovieContext* context);
TransformState* FUN_1423c6a50(void* storage, MovieContext* context);

TransformState** FUN_1423ca990(TransformState** result, MovieContext* context)
{
    void* storage = FUN_142080150(context);
    *result = storage ? FUN_1423c6a50(storage, context) : 0;
    return result;
}
}   // namespace f4m_1423ca990

// @f4 0x1423ca9e0
namespace f4m_1423ca9e0 {
struct TargetObj {
    void* vtable;
    uint8_t unk_08[0x38];
    uint64_t unk_40;
    uint64_t unk_48;
    uint64_t unk_50;
    uint64_t unk_58;
    uint64_t unk_60;
    uint64_t unk_68;
};

struct OutHolder {
    TargetObj* ptr;
    OutHolder(TargetObj* p) : ptr(p) {}
};

extern void* DAT_142f0b210;
TargetObj* FUN_142080150(void* arg);
void FUN_142166f40(TargetObj* obj, void* arg);

OutHolder FUN_1423ca9e0(void* arg) {
    TargetObj* obj = FUN_142080150(arg);
    if (obj) {
        FUN_142166f40(obj, arg);
        obj->vtable = &DAT_142f0b210;
        obj->unk_40 = 0;
        obj->unk_48 = 0;
        obj->unk_50 = 0;
        obj->unk_58 = 0;
        obj->unk_60 = 0;
        obj->unk_68 = 0;
    }
    return OutHolder(obj);
}
}   // namespace f4m_1423ca9e0

// @f4 0x1423caa60
namespace f4m_1423caa60 {
uint64_t FUN_142080150(uint64_t);
uint64_t FUN_142166f40(uint64_t, uint64_t);
double FUN_142937b10(double);

extern unsigned char DAT_142f0b5f0[];
extern double DAT_142f0ba98;
extern double DAT_142f0baa8;

uint64_t FUN_1423caa60(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_142080150(arg2);
    if (!(callResult1 == 0)) {
        FUN_142166f40(callResult1, arg2);
        *reinterpret_cast<uint64_t*>(callResult1 + 0x58) = 0;
        const double value4 = DAT_142f0ba98;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(DAT_142f0b5f0);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x40) = 0x437a0000;
        *reinterpret_cast<uint64_t*>(callResult1 + 0x50) = 0x404b800000000000ULL;
        *reinterpret_cast<uint32_t*>(callResult1 + 0x44) = 0x437a0000;
        const double callResult3 = FUN_142937b10(value4);
        const double value10 = DAT_142f0baa8;
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        *reinterpret_cast<double*>(callResult1 + 0x48) = (value10 / callResult3);
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace f4m_1423caa60

// @f4 0x1423cab10
namespace f4m_1423cab10 {
extern "C" const void* const DAT_142f0b390[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
}

namespace Instances
{
namespace fl
{
class Object
{
public:
protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x38];
};
}
namespace fl_geom
{
class Point : public fl::Object
{
public:
    explicit Point(InstanceTraits::Traits& traits) : fl::Object(traits)
    {
        vtable = DAT_142f0b390;
        x = 0.0;
        y = 0.0;
    }

private:
    double x;
    double y;
};
}
}

namespace InstanceTraits
{
namespace fl_geom
{
class Point : public fl::Object
{
public:
    static Pickable<Instances::fl_geom::Point> MakeInstance(Point& t);
};

// src: PC_PDB_2019 0x1423cab10
Pickable<Instances::fl_geom::Point> Point::MakeInstance(Point& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_geom::Point>(
        storage ? new (storage) Instances::fl_geom::Point(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_1423cab10

// @f4 0x1423cab80
namespace f4m_1423cab80 {
namespace Scaleform {
template <class T>
class Pickable_3cab80
{
public:
    Pickable_3cab80(T* p) : pV(p) {}
    T* pV;
};

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_geom {
class Rectangle;
}
}
namespace InstanceTraits {
namespace fl_geom {
class Rectangle
{
public:
    static Pickable_3cab80<Instances::fl_geom::Rectangle> MakeInstance(Rectangle& t);
    uint8_t pad0[0xf0];
};
}
}
}
}
}

void* FUN_142080150(void* t);
void FUN_142166f40(void* obj, void* t);

extern const uint8_t DAT_142f0b780[];

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
namespace fl_geom {

// src: PC_PDB_2019 0x1423cab80
Pickable_3cab80<Instances::fl_geom::Rectangle> Rectangle::MakeInstance(Rectangle& t)
{
    Instances::fl_geom::Rectangle* instance = (Instances::fl_geom::Rectangle*)FUN_142080150(&t);
    if (instance != 0)
    {
        FUN_142166f40(instance, &t);
        *(const uint8_t**)instance = DAT_142f0b780;
        *(uint64_t*)((uint8_t*)instance + 0x40) = 0;
        *(uint64_t*)((uint8_t*)instance + 0x48) = 0;
        *(uint64_t*)((uint8_t*)instance + 0x50) = 0;
        *(uint64_t*)((uint8_t*)instance + 0x58) = 0;
    }
    return Pickable_3cab80<Instances::fl_geom::Rectangle>(instance);
}

}
}
}
}
}
}   // namespace f4m_1423cab80

// @f4 0x1423cac00
namespace f4m_1423cac00 {
uint64_t FUN_142080150(uint64_t);
uint64_t FUN_142166f40(uint64_t, uint64_t);

extern unsigned char DAT_142f0b910[];

uint64_t FUN_1423cac00(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_142080150(arg2);
    if (!(callResult1 == 0)) {
        FUN_142166f40(callResult1, arg2);
        *reinterpret_cast<uint64_t*>(callResult1 + 0x40) = 0;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(DAT_142f0b910);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace f4m_1423cac00

// @f4 0x1423cac80
namespace f4m_1423cac80 {
extern "C" const void* const DAT_142f0ae30[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
}

namespace Instances
{
namespace fl
{
class Object
{
public:
protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x38];
};
}
namespace fl_geom
{
class Vector3D : public fl::Object
{
public:
    explicit Vector3D(InstanceTraits::Traits& traits) : fl::Object(traits)
    {
        vtable = DAT_142f0ae30;
        x = 0.0;
        y = 0.0;
        z = 0.0;
        w = 0.0;
    }

private:
    double x;
    double y;
    double z;
    double w;
};
}
}

namespace InstanceTraits
{
namespace fl_geom
{
class Vector3D : public fl::Object
{
public:
    static Pickable<Instances::fl_geom::Vector3D> MakeInstance(Vector3D& t);
};

// src: PC_PDB_2019 0x1423cac80
Pickable<Instances::fl_geom::Vector3D> Vector3D::MakeInstance(Vector3D& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_geom::Vector3D>(
        storage ? new (storage) Instances::fl_geom::Vector3D(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_1423cac80

// @f4 0x1423cad00
namespace f4m_1423cad00 {
class ScriptHeap;
class TransformOwner;

// A scale and offset pair; the identity is scale 1, offset 0.
struct LinearMap {
    double scale;
    double offset;
};

struct ColorTransform {
    const void* const* vtable;
    uint8_t unk08[0x38];
    LinearMap red;
    LinearMap green;
    LinearMap blue;
    LinearMap alpha;
};

extern const void* const DAT_142f0ac20[];

ColorTransform* FUN_142080150(ScriptHeap* heap);
void FUN_142166f40(ColorTransform* transform, ScriptHeap* heap);
void FUN_1420be0d0(TransformOwner* owner, ColorTransform* transform);

// Constructs an identity colour transform in memory.
inline ColorTransform* InitIdentity(ColorTransform* transform, ScriptHeap* heap) {
    FUN_142166f40(transform, heap);
    transform->vtable = DAT_142f0ac20;
    transform->alpha.scale = 1.0;
    transform->blue.scale = 1.0;
    transform->green.scale = 1.0;
    transform->red.scale = 1.0;
    transform->alpha.offset = 0.0;
    transform->blue.offset = 0.0;
    transform->green.offset = 0.0;
    transform->red.offset = 0.0;
    return transform;
}

// Creates an identity colour transform on heap and hands it to owner.
void FUN_1423cad00(void* unused, TransformOwner* owner, ScriptHeap* heap) {
    ColorTransform* memory = FUN_142080150(heap);
    ColorTransform* transform = memory ? InitIdentity(memory, heap) : 0;
    FUN_1420be0d0(owner, transform);
}
}   // namespace f4m_1423cad00

// @f4 0x1423cad90
namespace f4m_1423cad90 {
void* FUN_142080150(void* object);
void* FUN_1423c6a50(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_1423cad90(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_1423c6a50(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_1423cad90

// @f4 0x1423cadd0
namespace f4m_1423cadd0 {
extern unsigned char DAT_142f0b210[];

struct CreatedObject
{
    unsigned char* unknown000;
    uint8_t unknown008[0x38];
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
};

CreatedObject* FUN_142080150(void* context);
void FUN_142166f40(CreatedObject* object, void* context);
void* FUN_1420be0d0(void* source, CreatedObject* object);

void* FUN_1423cadd0(void* output, void* source, void* context)
{
    CreatedObject* created = FUN_142080150(context);
    if (created != NULL)
    {
        FUN_142166f40(created, context);
        created->unknown000 = DAT_142f0b210;
        created->unknown040 = 0;
        created->unknown048 = 0;
        created->unknown050 = 0;
        created->unknown058 = 0;
        created->unknown060 = 0;
        created->unknown068 = 0;
    }
    else
    {
        created = NULL;
    }
    return FUN_1420be0d0(source, created);
}
}   // namespace f4m_1423cadd0

// @f4 0x1423cae50
namespace f4m_1423cae50 {
extern "C" void* FUN_142080150(void* self);
extern "C" void FUN_142166f40(void* self, void* a);
extern "C" double FUN_142937b10(double x);
extern "C" void FUN_1420be0d0(void* self, void* a);
extern "C" double DAT_142f0ba98;
extern "C" double DAT_142f0baa8;
extern "C" float DAT_142f0b5f0[];

struct Cls_1423cae50 {
    void* unk00;
    uint8_t unk08[0x38];
    uint32_t unk40;
    uint32_t unk44;
    double unk48;
    uint64_t unk50;
    uint64_t unk58;
};

extern "C" void FUN_1423cae50(void* self, void* a, void* b)
{
    void* rbx = FUN_142080150(b);
    if (rbx != nullptr) {
        FUN_142166f40(rbx, b);
        Cls_1423cae50* obj = static_cast<Cls_1423cae50*>(rbx);
        obj->unk58 = 0;
        double xmm0 = DAT_142f0ba98;
        obj->unk00 = DAT_142f0b5f0;
        obj->unk40 = 0x437a0000U;
        obj->unk50 = 0x404b800000000000ULL;
        obj->unk44 = 0x437a0000U;
        double t = FUN_142937b10(xmm0);
        obj->unk48 = DAT_142f0baa8 / t;
    } else {
        rbx = nullptr;
    }
    FUN_1420be0d0(a, rbx);
}
}   // namespace f4m_1423cae50

// @f4 0x1423caef0
namespace f4m_1423caef0 {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
};

extern char DAT_142f0b390[];
Result0* FUN_142080150(unsigned __int64);
void FUN_142166f40(Result0*, unsigned __int64);
void FUN_1420be0d0(unsigned __int64, Result0*);

void FUN_1423caef0(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = FUN_142080150(auiArg2);
	Result0* v0;
	if (r0)
	{
	FUN_142166f40(r0, auiArg2);
	r0->u40 = 0;
	r0->p0 = DAT_142f0b390;
	r0->u48 = 0;
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	FUN_1420be0d0(auiArg1, v0);
}
}   // namespace f4m_1423caef0

// @f4 0x1423caf60
namespace f4m_1423caf60 {
extern unsigned char DAT_142f0b780[];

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

void* FUN_1423caf60(void* context, void* output, void* source)
{
    CreatedObject* created = FUN_142080150(source);
    if (created != NULL)
    {
        FUN_142166f40(created, source);
        created->unknown000 = &DAT_142f0b780;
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
}   // namespace f4m_1423caf60

// @f4 0x1423cafd0
namespace f4m_1423cafd0 {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x38];
	unsigned __int64 u40;
};

extern char DAT_142f0b910[];
Result0* FUN_142080150(unsigned __int64);
void FUN_142166f40(Result0*, unsigned __int64);
void FUN_1420be0d0(unsigned __int64, Result0*);

void FUN_1423cafd0(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = FUN_142080150(auiArg2);
	Result0* v0;
	if (r0)
	{
	FUN_142166f40(r0, auiArg2);
	r0->u40 = 0;
	r0->p0 = DAT_142f0b910;
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	FUN_1420be0d0(auiArg1, v0);
}
}   // namespace f4m_1423cafd0
