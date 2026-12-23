// src/f4staging/f4blk_1423d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423d1420
namespace f4m_1423d1420 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount; // +0x18
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    ~ASString() {
        ASStringNode* n = pNode;
        if (--n->RefCount == 0) {
            n->ReleaseNode();
        }
    }
};

namespace AS3 {

class VM {
public:
    enum ErrorID {
        eNullPointerError = 0x3f1
    };

    class Error {
    public:
        int ID;
        int pad04;
        ASString Message;

        Error(ErrorID id, VM& vm) throw();
    };

    void ThrowUninitializedError(const Error& e) throw();
};

static inline double Abs_1423d1420(double v) {
    if (v < 0.0) {
        v = -v;
    }
    return v;
}

class Vector3D {
public:
    char pad00[0x28];
    char* pTraits; // +0x28
    char pad30[0x10];
    double x;      // +0x40
    double y;      // +0x48
    double z;      // +0x50
    double w;      // +0x58

    void nearEquals_1423d1420(bool& result, Vector3D* toCompare, double tolerance, bool allFour);
};

void Vector3D::nearEquals_1423d1420(bool& result, Vector3D* toCompare, double tolerance, bool allFour) {
    if (!toCompare) {
        VM* vm = *reinterpret_cast<VM**>(pTraits + 0x80);
        vm->ThrowUninitializedError(VM::Error(VM::eNullPointerError, *vm));
        return;
    }
    result = (Abs_1423d1420(x - toCompare->x) < tolerance) &&
             (Abs_1423d1420(y - toCompare->y) < tolerance) &&
             (Abs_1423d1420(z - toCompare->z) < tolerance);
    if (allFour) {
        result = result && (Abs_1423d1420(w - toCompare->w) < tolerance);
    }
}

}
}
}
}   // namespace f4m_1423d1420

// @f4 0x1423d1520
namespace f4m_1423d1520 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_geom {

class Vector3D
{
public:
    void negate(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double x;
    double y;
    double z;
    double w;
};

// src: STRING "negate" (method of the ActionScript class flash.geom.Vector3D)
void Vector3D::negate(const Value&)
{
    x = -x;
    y = -y;
    z = -z;
}

}
}
}
}
}
}   // namespace f4m_1423d1520

// @f4 0x1423d1560
namespace f4m_1423d1560 {
extern "C" double sqrt(double);

struct VectorState_1423d1560 {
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
};

void FUN_1423d1560(VectorState_1423d1560* state, double reservedA, double scale)
{
    double vx = state->x;
    if (vx == 0.0 && state->y == 0.0)
    {
        state->x = 0.0;
        state->y = 0.0;
        return;
    }

    double vy = state->y;
    double length = sqrt(vx * vx + vy * vy);
    double numerators[2] = { vx * scale, vy * scale };
    double results[2] = { numerators[0] / length, numerators[1] / length };
    state->y = results[1];
    state->x = results[0];
}
}   // namespace f4m_1423d1560

// @f4 0x1423d1610
namespace f4m_1423d1610 {
double FUN_142937ac8(double, double, double);

void FUN_1423d1610(uint64_t arg1, uint64_t arg2)
{
    const double value1 = *reinterpret_cast<const double*>(arg1 + 0x48);
    const double value2 = *reinterpret_cast<const double*>(arg1 + 0x40);
    const double value3 = *reinterpret_cast<const double*>(arg1 + 0x50);
    const double callResult1 = FUN_142937ac8((((value2 * value2) + (value1 * value1)) + (value3 * value3)), (value1 * value1), (value3 * value3));
    *reinterpret_cast<double*>(arg2) = callResult1;
    const double value6 = *reinterpret_cast<const double*>(arg1 + 0x40);
    const double value7 = *reinterpret_cast<const double*>(arg1 + 0x48);
    *reinterpret_cast<double*>(arg1 + 0x40) = (value6 / callResult1);
    const double value9 = *reinterpret_cast<const double*>(arg2);
    const double value10 = *reinterpret_cast<const double*>(arg1 + 0x50);
    *reinterpret_cast<double*>(arg1 + 0x48) = (value7 / value9);
    const double value12 = *reinterpret_cast<const double*>(arg2);
    *reinterpret_cast<double*>(arg1 + 0x50) = (value10 / value12);
    return;
}
}   // namespace f4m_1423d1610

// @f4 0x1423d1690
namespace f4m_1423d1690 {
struct Point_1423d1690 { unsigned char unknown[0x40]; double x, y; };

void FUN_1423d1690(Point_1423d1690* self, void*, double dx, double dy)
{
    self->x += dx;
    self->y += dy;
}
}   // namespace f4m_1423d1690

// @f4 0x1423d16b0
namespace f4m_1423d16b0 {
struct Point_1423d16b0 { unsigned char unknown[0x50]; double x, y; };

void FUN_1423d16b0(Point_1423d16b0* self, void*, double dx, double dy)
{
    self->x += dx;
    self->y += dy;
}
}   // namespace f4m_1423d16b0

// @f4 0x1423d16d0
namespace f4m_1423d16d0 {
struct ScriptVM;

struct ScriptTraits
{
    void* dispatch;
    uint32_t references;
    uint32_t attributes;
    void* collector;
    void* objectType;
    void* baseType;
    void* parentType;
    void* namespaceName;
    void* typeName;
    void* slots;
    void* methods;
    void* interfaces;
    void* constructor;
    void* prototype;
    void* classInfo;
    void* instanceInfo;
    void* applicationDomain;
    ScriptVM* vm;
};

struct ScriptObject
{
    void* methods;
    uint32_t references;
    uint32_t flags;
    void* collector;
    void* propertyTable;
    void* prototype;
    ScriptTraits* traits;
    void* dynamicSlots;
    void* nativeData;
};

struct ScriptPoint : ScriptObject
{
    double x;
    double y;
};

struct StringNode
{
    const char* text;
    void* manager;
    StringNode* lowerCase;
    uint32_t references;
};

struct ScriptError
{
    int32_t code;
    StringNode* message;
};

void FUN_1421aca00(StringNode* message);
ScriptError* FUN_14205fb80(ScriptError* error, int32_t code, ScriptVM* vm);
void FUN_1420d8800(ScriptVM* vm, const ScriptError* error);

struct ScriptPosition : ScriptObject
{
    double width;
    double height;
    double x;
    double y;

    void FUN_1423d16d0(void*, const ScriptPoint* point);
};

void ScriptPosition::FUN_1423d16d0(void*, const ScriptPoint* point)
{
    if (!point)
    {
        ScriptVM* vm = traits->vm;
        ScriptError error;
        FUN_1420d8800(vm, FUN_14205fb80(&error, 1009, vm));
        StringNode* message = error.message;
        if (--message->references == 0)
            FUN_1421aca00(message);
    }
    else
    {
        x = point->x + x;
        y = point->y + y;
    }
}
}   // namespace f4m_1423d16d0

// @f4 0x1423d1750
namespace f4m_1423d1750 {
struct Self;
struct Result;
void FUN_1423d1770(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_1423d1750(Self* self, Result** out)
{
    *out = 0;
    FUN_1423d1770(self, out);
    return out;
}
}   // namespace f4m_1423d1750

// @f4 0x1423d1d50
namespace f4m_1423d1d50 {
struct Self;
struct Result;
void FUN_1423d1d70(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_1423d1d50(Self* self, Result** out)
{
    *out = 0;
    FUN_1423d1d70(self, out);
    return out;
}
}   // namespace f4m_1423d1d50
