// src/f4staging/f4blk_1422c0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422ce8e0
namespace f4m_1422ce8e0 {
namespace Scaleform {

template <class T>
class Ptr
{
};

namespace GFx {

struct ASStringNode;

namespace AS3 {

class Value
{
};

// What a vector operation reports back; large enough to come back through a hidden buffer.
class CheckResult
{
public:
    unsigned char Data[16];
};

namespace ClassTraits {

class Traits
{
};

} // namespace ClassTraits

// The storage every AS3 vector wraps: the element array and the Set operation.
template <class T>
class VectorBase
{
public:
    CheckResult Set(unsigned long index, Value const& value, ClassTraits::Traits const& traits);
};

namespace Instances {
namespace fl_vec {

// The AS3 string vector; the base operation lives at 0x40.
class Vector_String
{
public:
    CheckResult FUN_1422ce8e0(unsigned long index, Value const& value, ClassTraits::Traits const& traits);

private:
    unsigned char Header[0x40];     // 0x00
    Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> > Base;     // 0x40
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422ce8e0
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::FUN_1422ce8e0(
    unsigned long index, Scaleform::GFx::AS3::Value const& value, Scaleform::GFx::AS3::ClassTraits::Traits const& traits)
{
    return Base.Set(index, value, traits);
}
}   // namespace f4m_1422ce8e0

// @f4 0x1422ce910
namespace f4m_1422ce910 {
namespace Scaleform {
namespace GFx {

class ASStringNode;

template <class T>
class Ptr
{
};

namespace AS3 {

class Value
{
};

// What a vector operation reports back; large enough to come back through a hidden buffer.
class CheckResult
{
public:
    unsigned char Data[16];
};

namespace ClassTraits {

class Traits
{
};

} // namespace ClassTraits

// The storage every AS3 vector wraps: the element array and the Set operation.
template <class T>
class VectorBase
{
public:
    CheckResult Set(unsigned long index, Value const& value, ClassTraits::Traits const& traits);
};

namespace Instances {
namespace fl_vec {

// The AS3 double vector; the base operation lives at 0x40.
class Vector_double
{
public:
    CheckResult FUN_1422ce910(unsigned long index, Value const& value, ClassTraits::Traits const& traits);

private:
    unsigned char Header[0x40];                 // 0x00
    Scaleform::GFx::AS3::VectorBase<double> Base;   // 0x40
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422ce910
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::FUN_1422ce910(
    unsigned long index, Scaleform::GFx::AS3::Value const& value, Scaleform::GFx::AS3::ClassTraits::Traits const& traits)
{
    return Base.Set(index, value, traits);
}
}   // namespace f4m_1422ce910

// @f4 0x1422ce940
namespace f4m_1422ce940 {
namespace Scaleform {
namespace GFx {

class ASStringNode;

template <class T>
class Ptr
{
};

namespace AS3 {

class Value
{
};

// What a vector operation reports back; large enough to come back through a hidden buffer.
class CheckResult
{
public:
    unsigned char Data[16];
};

namespace ClassTraits {

class Traits
{
};

} // namespace ClassTraits

// The storage every AS3 vector wraps: the element array and the Set operation.
template <class T>
class VectorBase
{
public:
    CheckResult Set(unsigned long index, Value const& value, ClassTraits::Traits const& traits);
};

namespace Instances {
namespace fl_vec {

// the AS3 int vector; the base operation lives at 0x40.
class Vector_int
{
public:
    CheckResult FUN_1422ce940(unsigned long index, Value const& value, ClassTraits::Traits const& traits);

private:
    unsigned char Header[0x40];                 // 0x00
    Scaleform::GFx::AS3::VectorBase<long> Base;   // 0x40
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422ce940
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::FUN_1422ce940(
    unsigned long index, Scaleform::GFx::AS3::Value const& value, Scaleform::GFx::AS3::ClassTraits::Traits const& traits)
{
    return Base.Set(index, value, traits);
}
}   // namespace f4m_1422ce940

// @f4 0x1422ce970
namespace f4m_1422ce970 {
// src: PC_PDB_2019 0x1422ce970

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value;

class CheckResult
{
public:
    unsigned char m_ok;   // 0x00
};

class ClassTraits
{
public:
    class Traits
    {
    };
};

template<class T>
class VectorBase
{
public:
    CheckResult Set(unsigned long ind, const Value &cons, const ClassTraits::Traits &tr);
};

namespace Instances
{
namespace fl_vec
{

class VectorCommon
{
private:
    __int64 m_unknown00[8];   // 0x00 - 0x3f
};

class Vector_object : public VectorCommon, public VectorBase<Value>
{
public:
    CheckResult Set(unsigned long ind, const Value &cons, const ClassTraits::Traits &tr);
};

CheckResult Vector_object::Set(unsigned long ind, const Value &cons, const ClassTraits::Traits &tr)
{
    return VectorBase<Value>::Set(ind, cons, tr);
}

}   // namespace fl_vec
}   // namespace Instances
}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_1422ce970

// @f4 0x1422ce9b0
namespace f4m_1422ce9b0 {
namespace Scaleform {
template <typename T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
struct ASStringNode;
namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r);
    __forceinline operator bool() const { return Result; }
};

class Multiname;
class Value;

namespace ClassTraits {
class Traits;
}

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

class VM_SP {
public:
    uint64_t f00[66];
    const ClassTraits::Traits* pElemTraits;
};

struct InstTraits_SP {
    uint64_t f00[0x10];
    VM_SP* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_SP* pTraits;
    uint64_t f30[2];

    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
};

template <typename T>
class VectorBase {
public:
    uint64_t vtable;
    CheckResult Set(unsigned long ind, const Value& value, const ClassTraits::Traits& tr);
};

struct VectorObj_SP : public Object {
    VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>> V;

    CheckResult FUN_1422ce9b0(const Multiname& prop_name, const Value& value);
};

CheckResult VectorObj_SP::FUN_1422ce9b0(const Multiname& prop_name, const Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        return V.Set(ind, value, *pTraits->pVM->pElemTraits);
    }
    return Object::SetProperty(prop_name, value);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422ce9b0

// @f4 0x1422cea40
namespace f4m_1422cea40 {
namespace Scaleform {
template <typename T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
struct ASStringNode;
namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r);
    __forceinline operator bool() const { return Result; }
};

class Multiname;
class Value;

namespace ClassTraits {
class Traits;
}

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

class VM_SP {
public:
    uint64_t f00[63];
    const ClassTraits::Traits* pElemTraits;
};

struct InstTraits_SP {
    uint64_t f00[0x10];
    VM_SP* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_SP* pTraits;
    uint64_t f30[2];

    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
};

template <typename T>
class VectorBase {
public:
    uint64_t vtable;
    CheckResult Set(unsigned long ind, const Value& value, const ClassTraits::Traits& tr);
};

struct VectorObj_SP : public Object {
    VectorBase<double> V;

    CheckResult FUN_1422cea40(const Multiname& prop_name, const Value& value);
};

CheckResult VectorObj_SP::FUN_1422cea40(const Multiname& prop_name, const Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        return V.Set(ind, value, *pTraits->pVM->pElemTraits);
    }
    return Object::SetProperty(prop_name, value);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422cea40

// @f4 0x1422cead0
namespace f4m_1422cead0 {
namespace Scaleform {
template <typename T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
struct ASStringNode;
namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r);
    __forceinline operator bool() const { return Result; }
};

class Multiname;
class Value;

namespace ClassTraits {
class Traits;
}

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

class VM_SP {
public:
    uint64_t f00[64];
    const ClassTraits::Traits* pElemTraits;
};

struct InstTraits_SP {
    uint64_t f00[0x10];
    VM_SP* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_SP* pTraits;
    uint64_t f30[2];

    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
};

template <typename T>
class VectorBase {
public:
    uint64_t vtable;
    CheckResult Set(unsigned long ind, const Value& value, const ClassTraits::Traits& tr);
};

struct VectorObj_SP : public Object {
    VectorBase<long> V;

    CheckResult FUN_1422cead0(const Multiname& prop_name, const Value& value);
};

CheckResult VectorObj_SP::FUN_1422cead0(const Multiname& prop_name, const Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        return V.Set(ind, value, *pTraits->pVM->pElemTraits);
    }
    return Object::SetProperty(prop_name, value);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422cead0

// @f4 0x1422ceb60
namespace f4m_1422ceb60 {
struct CheckResult
{
    uint8_t value;
};

struct VMHolder
{
    uint8_t pad0[0x80];
    void* vm;
};

struct TraitsHolder
{
    uint8_t pad0[0xd0];
    void* traits;
};

struct TraitsObject
{
    uint8_t pad0[0x28];
    TraitsHolder* traits;
};

struct RefNode
{
    uint8_t pad0[0x18];
    int refCount;
};

struct ErrorState
{
    uint8_t pad0[0x8];
    RefNode* node;
};

extern "C" {
    CheckResult* FUN_1420af0d0(CheckResult* result, void* prop_name, uint32_t* ind, void* value);
    TraitsObject* FUN_1420a3bb0(void* vm);
    void* FUN_14205fb80(void* error, int id, void* vm);
    void FUN_1420d87d0(void* vm, void* error);
    void FUN_1421aca00(RefNode* node);
    void FUN_1422ce7b0(void* vector, CheckResult* result, uint32_t ind, void* value, void* traits);
}

class Vector_object
{
public:
    CheckResult* FUN_1422ceb60(CheckResult* result, void* prop_name, void* value);

private:
    uint8_t pad0[0x28];
    VMHolder* vm;
    uint8_t pad30[0x10];
    uint8_t V;
};

CheckResult* Vector_object::FUN_1422ceb60(CheckResult* result, void* prop_name, void* value)
{
    CheckResult checkResult;
    uint32_t ind;
    ErrorState errorState;

    CheckResult* check = FUN_1420af0d0(&checkResult, prop_name, &ind, value);
    if (check->value != 0)
    {
        TraitsObject* traitsObject = FUN_1420a3bb0(vm);
        FUN_1422ce7b0(&V, result, ind, value, traitsObject->traits->traits);
        return result;
    }

    void* vmPtr = vm->vm;
    void* error = FUN_14205fb80(&errorState, 0x420, vmPtr);
    FUN_1420d87d0(vmPtr, error);

    RefNode* node = errorState.node;
    if (--node->refCount == 0)
        FUN_1421aca00(node);

    result->value = 0;
    return result;
}
}   // namespace f4m_1422ceb60

// @f4 0x1422cec20
namespace f4m_1422cec20 {
namespace Scaleform {
template <typename T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
struct ASStringNode;
namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r);
    __forceinline operator bool() const { return Result; }
};

class Multiname;
class Value;

namespace ClassTraits {
class Traits;
}

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

class VM_SP {
public:
    uint64_t f00[65];
    const ClassTraits::Traits* pElemTraits;
};

struct InstTraits_SP {
    uint64_t f00[0x10];
    VM_SP* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_SP* pTraits;
    uint64_t f30[2];

    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
};

template <typename T>
class VectorBase {
public:
    uint64_t vtable;
    CheckResult Set(unsigned long ind, const Value& value, const ClassTraits::Traits& tr);
};

struct VectorObj_SP : public Object {
    VectorBase<unsigned long> V;

    CheckResult FUN_1422cec20(const Multiname& prop_name, const Value& value);
};

CheckResult VectorObj_SP::FUN_1422cec20(const Multiname& prop_name, const Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        return V.Set(ind, value, *pTraits->pVM->pElemTraits);
    }
    return Object::SetProperty(prop_name, value);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422cec20

// @f4 0x1422cecb0
namespace f4m_1422cecb0 {
void FUN_1420c6790(void);

uint64_t* FUN_1422cecb0(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_1422cecb0

// @f4 0x1422ced30
namespace f4m_1422ced30 {
void FUN_1420c6790(void);

uint64_t* FUN_1422ced30(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_1422ced30

// @f4 0x1422cedd0
namespace f4m_1422cedd0 {
struct RefCounted_1422cedd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;              
};

struct SlotArray_1422cedd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted_1422cedd0** items;  
};

struct Source_1422cedd0
{
    uint64_t unk00;
    uint64_t unk08;
    RefCounted_1422cedd0* value;   
};

void FUN_1421aca00(RefCounted_1422cedd0* object);

void FUN_1422cedd0(SlotArray_1422cedd0* array, uint32_t index, Source_1422cedd0* source)
{
    RefCounted_1422cedd0* incoming = source->value;
    RefCounted_1422cedd0** slot = &array->items[index];

    if (incoming != 0)
        ++incoming->refCount;

    RefCounted_1422cedd0* previous = *slot;
    if (previous != 0 && --previous->refCount == 0)
        FUN_1421aca00(previous);

    *slot = incoming;
}
}   // namespace f4m_1422cedd0
