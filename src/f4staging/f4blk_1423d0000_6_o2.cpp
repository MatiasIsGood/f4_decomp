// src/f4staging/f4blk_1423d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1423d60b0
namespace f4m_1423d60b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x10];
    double m40;
    double m48;
    double m50;
    double m58;
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    uint32_t m18;
};

struct Object4
{
    uint8_t pad0[0x40];
    double m40;
    double m48;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

extern "C" void* FUN_14205fb80(void*, int, void*);
extern "C" void FUN_1420d8800(void*, void*);
void FUN_1421aca00(Object3*);

void FUN_1423d60b0(Object* apArg1, void* apArg2, Object4* apArg3)
{
    StackObj20 tmp;
    if (apArg3 == nullptr)
    {
        void* vm = apArg1->m28->m80;
        FUN_1420d8800(vm, FUN_14205fb80(&tmp, 0x3f1, vm));
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            FUN_1421aca00(node);
        }
        return;
    }
    apArg1->m48 = apArg1->m50 - apArg3->m40 + apArg1->m48;
    apArg1->m40 = apArg1->m58 - apArg3->m48 + apArg1->m40;
    apArg1->m50 = apArg3->m40;
    apArg1->m58 = apArg3->m48;
}
}   // namespace f4m_1423d60b0

// @f4 0x1423d6140
namespace f4m_1423d6140 {
struct Bounds_1423d6140 { unsigned char unknown[0x40]; double extent; double unknown2[2]; double position; };

void FUN_1423d6140(Bounds_1423d6140* self, void*, double position)
{
    double old = self->position;
    self->position = position;
    self->extent += old - position;
}
}   // namespace f4m_1423d6140

// @f4 0x1423d6160
namespace f4m_1423d6160 {
struct Self;
struct Result;
void FUN_1423d6180(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_1423d6160(Self* self, Result** out)
{
    *out = 0;
    FUN_1423d6180(self, out);
    return out;
}
}   // namespace f4m_1423d6160

// @f4 0x1423d6180
namespace f4m_1423d6180 {
class VM;

// Script value: kind in the low 5 bits of flags, weak-reference bit 9.
class Value {
public:
    uint32_t flags;
    void* bonus;
    double number;
    void* unk18;

    Value(double v) : flags(4), bonus(0), number(v) {}
    void Release()
    {
        if (GetKind() > 9) {
            if (IsWeakRef())
                FUN_1420c6b30();
            else
                FUN_1420c6890();
        }
    }
    int GetKind() const { return flags & 0x1f; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }
    void FUN_1420c6b30();
    void FUN_1420c6890();
};

// Shared string node released when its count drops to zero.
struct ASStringNode {
    const char* data;
    void* manager;
    void* next;
    int32_t refCount;
    void FUN_1421aca00();
};

struct ASString {
    ASStringNode* node;
    void Release()
    {
        ASStringNode* current = node;
        if (--current->refCount == 0)
            current->FUN_1421aca00();
    }
};

class VMError {
public:
    int32_t id;
    ASString message;
};
VMError* FUN_14205fb80(VMError* error, int32_t id, VM* vm);

class CheckResult {
public:
    bool result;
    CheckResult(bool r) : result(r) {}
};

class PointInstance {
public:
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* traits;
    void* unk30;
    void* unk38;
    double x;
    double y;
};

class VM {
public:
    void FUN_1420d8800(const VMError& error);
    CheckResult FUN_1420dc340(void* result, const char* className, uint32_t argc, Value* argv);
};

class Traits;

class MatrixInstance {
public:
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* traits;
    void* unk30;
    void* unk38;
    double a;
    double b;
    double c;
    double d;
    double tx;
    double ty;

    VM& GetVM() const { return **reinterpret_cast<VM**>(reinterpret_cast<uint8_t*>(traits) + 0x80); }
    void FUN_1423d6180(void* result, PointInstance* point);
};

void MatrixInstance::FUN_1423d6180(void* result, PointInstance* point)
{
    if (point == 0) {
        VM& vm = GetVM();
        VMError error;
        vm.FUN_1420d8800(*FUN_14205fb80(&error, 0x3f1, &vm));
        error.message.Release();
        return;
    }
    double x = point->x;
    double y = point->y;
    Value argv[2] = { Value(a * x + c * y + tx), Value(b * x + d * y + ty) };
    GetVM().FUN_1420dc340(result, "flash.geom.Point", 2, argv);
    Value* item = argv + 2;
    for (int i = 1; i >= 0; --i) {
        --item;
        item->Release();
    }
}
}   // namespace f4m_1423d6180

// @f4 0x1423d62c0
namespace f4m_1423d62c0 {
struct Self;
struct Result;
void FUN_1423d62e0(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_1423d62c0(Self* self, Result** out)
{
    *out = 0;
    FUN_1423d62e0(self, out);
    return out;
}
}   // namespace f4m_1423d62c0

// @f4 0x1423d62e0
namespace f4m_1423d62e0 {
struct VM_1423d62e0;
struct Object_1423d62e0;

// Reference-counted string node.
struct StringNode_1423d62e0
{
    const char* pData;
    void* pManager;
    StringNode_1423d62e0* pNextAlloc;
    int32_t RefCount;   // 18

    void Release();
};

// Error raised by the script machine: an id and its message.
struct Error_1423d62e0
{
    int32_t ID;
    StringNode_1423d62e0* Message;
};

void* FUN_142080150(void*);
Error_1423d62e0* FUN_14205fb80(Error_1423d62e0* self, int32_t id, VM_1423d62e0* vm);
void FUN_1420d8800(VM_1423d62e0* vm, const Error_1423d62e0& e);
void FUN_1421aca00(StringNode_1423d62e0* node);
void FUN_142166f40(void* self, Object_1423d62e0* traits);
void FUN_1420c6790(void* self);

extern const char DAT_142f0ae30;

inline void StringNode_1423d62e0::Release()
{
    if (--RefCount == 0) {
        FUN_1421aca00(this);
    }
}

struct TraitsHeader_1423d62e0
{
    char pad00[0x80];
    VM_1423d62e0* pVM;   // 80
};

// Script object carrying a 3-D vector.
struct Vector3D_1423d62e0
{
    const void* vtbl;
    char pad08[0x18];
    uint32_t RefCount;   // 20
    char pad24[4];
    Object_1423d62e0* pTraits;   // 28
    char pad30[0x10];
    double x;   // 40
    double y;   // 48
    double z;   // 50
    double w;   // 58

    Vector3D_1423d62e0(Object_1423d62e0* t) throw()
    {
        FUN_142166f40(this, t);
        vtbl = &DAT_142f0ae30;
        x = 0;
        y = 0;
        z = 0;
        w = 0;
    }

    void Release()
    {
        if ((RefCount & 0x3FFFFF) == 0) {
            return;
        }
        --RefCount;
        FUN_1420c6790(this);
    }
};

// Script-side strong pointer; a set low bit marks a pointer that holds no reference.
struct Object2_1423d62e0
{
    Vector3D_1423d62e0* pObject;

    void Set(Vector3D_1423d62e0* p)
    {
        if (p != pObject) {
            if (pObject) {
                if (reinterpret_cast<uintptr_t>(pObject) & 1) {
                    pObject = reinterpret_cast<Vector3D_1423d62e0*>(reinterpret_cast<uintptr_t>(pObject) - 1);
                } else {
                    pObject->Release();
                }
            }
            pObject = p;
        }
    }
};

struct Matrix3D_1423d62e0
{
    const void* vtbl;
    char pad08[0x20];
    TraitsHeader_1423d62e0* pTraits;   // 28
    char pad30[0x10];
    double mat4[4][4];   // 40
    void* pDispObj;   // c0
};

// Transforms v by the matrix (rotation, scale and translation) into a new vector object.
void FUN_1423d62e0(Matrix3D_1423d62e0* self, Object2_1423d62e0& result, Vector3D_1423d62e0* v)
{
    if (!v) {
        VM_1423d62e0* vm = self->pTraits->pVM;
        Error_1423d62e0 err;
        FUN_1420d8800(vm, *FUN_14205fb80(&err, 1009, vm));
        err.Message->Release();
        return;
    }
    const double (*m)[4] = self->mat4;
    const double x = v->x;
    const double y = v->y;
    const double z = v->z;
    double nx = m[0][0] * x + m[0][1] * y + m[0][2] * z + m[0][3];
    double ny = m[1][0] * x + m[1][1] * y + m[1][2] * z + m[1][3];
    double nz = m[2][0] * x + m[2][1] * y + m[2][2] * z + m[2][3];
    Object_1423d62e0* tr = v->pTraits;
    Vector3D_1423d62e0* res = ::new (FUN_142080150(tr)) Vector3D_1423d62e0(tr);
    res->x = nx;
    res->y = ny;
    res->z = nz;
    result.Set(res);
}
}   // namespace f4m_1423d62e0

// @f4 0x1423d6490
namespace f4m_1423d6490 {
struct Value;
struct VM;
struct Traits;
struct VectorBase;
struct Vector_double;
struct ArrayData;
struct RangeError;
struct StringNode;

struct CheckResult {
    bool Result;
    explicit CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
};

extern "C" {
RangeError* FUN_14205fb80(RangeError*, int, VM*);
void FUN_1420c6890(Value*);
void FUN_1420c6b30(Value*);
void FUN_1420d87c0(VM*, const RangeError*);
void FUN_1421aca00(StringNode*);
void FUN_1422cd7e0(ArrayData*, size_t);
void FUN_1422cfb50(Vector_double*, int*);
}

// Value, Matrix3D, Vector_double and member names: src: PDB 1.10.155
struct Value {
    enum Kind { Number = 4, LastPrimitive = 9, KindMask = 31 };
    unsigned int Flags;
    void* Bonus;
    union Payload {
        double number;
        struct {
            double number;
            void* auxiliary;
        } pair;
    } data;

    Value() : Flags(0), Bonus(0) {}
    explicit Value(double number) : Flags(Number), Bonus(0)
    {
        data.number = number;
    }

    __forceinline void Release()
    {
        const unsigned int flags = Flags;
        if (static_cast<Kind>(flags & KindMask) > LastPrimitive) {
            if (static_cast<unsigned char>(flags >> 9) & 1)
                FUN_1420c6b30(this);
            else
                FUN_1420c6890(this);
        }
    }

    __forceinline ~Value()
    {
        Release();
    }

    __forceinline void AssignNumber(double number)
    {
        Payload source;
        source.number = number;
        unsigned int flags = Flags;
        if (static_cast<Kind>(flags & KindMask) > LastPrimitive) {
            if (static_cast<unsigned char>(flags >> 9) & 1)
                FUN_1420c6b30(this);
            else
                FUN_1420c6890(this);
            flags = Flags;
        }
        flags &= ~(KindMask ^ Number);
        data = source;
        Flags = flags | Number;
    }

    CheckResult FUN_1420872e0(double& number) const;
};

struct VM {
    char prefix[0x1f8];
    const Traits* TraitsNumber;
};

struct InstanceTraits {
    char prefix[0x80];
    VM* pVM;
};

struct Instance {
    char prefix[0x28];
    const InstanceTraits* pTraits;
    char suffix[0x10];
};

struct StringNode {
    char prefix[0x18];
    unsigned int RefCount;
};

struct RangeError {
    int ID;
    StringNode* Message;

    __forceinline ~RangeError()
    {
        StringNode* node = Message;
        if (--node->RefCount == 0)
            FUN_1421aca00(node);
    }
};

struct ArrayData {
    double* Data;
    size_t Size;
    size_t Capacity;
    const void* Heap;

    __forceinline void Resize(size_t size)
    {
        const size_t oldSize = Size;
        FUN_1422cd7e0(this, size);
        for (size_t index = oldSize; index < size; ++index)
            Data[index] = 0.0;
    }

};

struct VectorBase {
    void* vtable;
    bool Fixed;
    VM* VMRef;
    ArrayData ValueA;

    CheckResult FUN_1422c05e0(const Traits*, const Value&, Value&) const;
    CheckResult FUN_1422c07e0() const;

    __forceinline void GetValue(unsigned int index, Value& value) const
    {
        if (index < static_cast<unsigned int>(ValueA.Size))
            value.AssignNumber(ValueA.Data[index]);
    }

    __forceinline bool Resize(size_t size)
    {
        if (!FUN_1422c07e0())
            return false;
        ValueA.Resize(size);
        return true;
    }

    __forceinline bool SetValue(unsigned int index, const Traits* traits, const Value& value)
    {
        const int invalidIndex = 1125;
        if (Fixed && index >= static_cast<unsigned int>(ValueA.Size)) {
            RangeError error;
            VM* vm = VMRef;
            FUN_1420d87c0(vm, FUN_14205fb80(&error, invalidIndex, vm));
            return false;
        }
        const unsigned int size = static_cast<unsigned int>(ValueA.Size);
        if (index > size) {
            RangeError error;
            VM* vm = VMRef;
            FUN_1420d87c0(vm, FUN_14205fb80(&error, invalidIndex, vm));
            return false;
        }
        if (index == size && !Resize(index + 1))
            return false;
        Value coerced;
        if (!FUN_1422c05e0(traits, value, coerced))
            return false;
        ValueA.Data[index] = coerced.data.number;
        return true;
    }
};

struct Vector_double : Instance {
    VectorBase V;
};

struct Point3 {
    double x;
    double y;
    double z;
};

struct Matrix3D : Instance {
    struct {
        double M[4][4];
    } mat4;

    __forceinline Point3 TransformPoint(const Point3& point) const
    {
        const double (&m)[4][4] = mat4.M;
        Point3 result;
        result.x = point.x * m[0][0];
        result.x += point.y * m[0][1];
        result.x += point.z * m[0][2];
        result.x += m[0][3];
        result.y = point.x * m[1][0];
        result.y += point.y * m[1][1];
        result.y += point.z * m[1][2];
        result.y += m[1][3];
        result.z = point.x * m[2][0];
        result.z += point.y * m[2][1];
        result.z += point.z * m[2][2];
        result.z += m[2][3];
        return result;
    }
};

// Matrix3D::transformVectors // src: PDB 1.10.155
extern "C" void FUN_1423d6490(const Matrix3D* matrix, const Value*, Vector_double* vin,
                             Vector_double* vout)
{
    Value xValue, yValue, zValue;
    int length;
    FUN_1422cfb50(vin, &length);
    const Traits* numberTraits = vout->pTraits->pVM->TraitsNumber;
    for (unsigned int index = 0; static_cast<int>(index) < length; index += 3) {
        double x, z, y;
        vin->V.GetValue(index, xValue);
        if (!xValue.FUN_1420872e0(x))
            x = 0.0;
        const unsigned int yIndex = index + 1;
        vin->V.GetValue(yIndex, yValue);
        if (!yValue.FUN_1420872e0(y))
            y = 0.0;
        const unsigned int zIndex = index + 2;
        vin->V.GetValue(zIndex, zValue);
        if (!zValue.FUN_1420872e0(z))
            z = 0.0;

        const Point3 point = {x, y, z};
        const Point3 out = matrix->TransformPoint(point);
        {
            const Value output(out.x);
            vout->V.SetValue(index, numberTraits, output);
        }
        {
            const Value output(out.y);
            vout->V.SetValue(yIndex, numberTraits, output);
        }
        {
            const Value output(out.z);
            vout->V.SetValue(zIndex, numberTraits, output);
        }
    }
}
}   // namespace f4m_1423d6490

// @f4 0x1423d6d60
namespace f4m_1423d6d60 {
struct Point_1423d6d60 { double x, y; void move(double dx, double dy) { x += dx; y += dy; } };
struct Entry_1423d6d60 { unsigned char unknown[0x60]; Point_1423d6d60 position; };
void FUN_1423d6d60(Entry_1423d6d60* self, void*, double dx, double dy)
{
    Point_1423d6d60 p = {self->position.x, self->position.y};
    p.x += dx; p.y += dy;
    self->position.x = p.x; self->position.y = p.y;
}
}   // namespace f4m_1423d6d60
