// src/f4staging/f4blk_1422c0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422c9150
namespace f4m_1422c9150 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t f00[3];
    uint32_t RefCount;
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    __forceinline ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;
    __forceinline CheckResult(bool r) { Result = r; }
    __forceinline operator bool() const { return Result; }
};

class Multiname;

class Value {
public:
    uint64_t f00[4];
    void Assign(ASStringNode* n);
    void Assign(const Value& v);
};

class VM {
public:
    enum ErrorID {
        eOutOfRangeError = 0x465
    };
    class Error {
    public:
        int32_t ID;
        ASString Message;
        Error(ErrorID id, VM& vm);
    };
    void ThrowSecurityError(const Error& e);
};

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

struct InstTraits_GP {
    uint64_t f00[0x10];
    VM* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_GP* pTraits;
    uint64_t f30[2];

    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
};

struct VectorObj_GP : public Object {
    uint64_t vbaseVtable;
    bool Fixed;
    VM* pVM;
    ASStringNode** Data;
    size_t Size;

    CheckResult FUN_1422c9150(const Multiname& prop_name, Value& value);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform



Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorObj_GP::FUN_1422c9150(
    const Multiname& prop_name,
    Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind < static_cast<unsigned long>(Size)) {
            value.Assign(Data[ind]);
            return CheckResult(true);
        }
        VM& vm = *pTraits->pVM;
        vm.ThrowSecurityError(VM::Error(VM::eOutOfRangeError, vm));
        return CheckResult(false);
    }
    return Object::GetProperty(prop_name, value);
}
}   // namespace f4m_1422c9150

// @f4 0x1422c9210
namespace f4m_1422c9210 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t f00[3];
    uint32_t RefCount;
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    __forceinline ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;
    __forceinline CheckResult(bool r) { Result = r; }
    __forceinline operator bool() const { return Result; }
};

class Multiname;

class Value {
public:
    uint64_t f00[4];
    void Assign(ASStringNode* n);
    void Assign(const Value& v);
};

class VM {
public:
    enum ErrorID {
        eOutOfRangeError = 0x465
    };
    class Error {
    public:
        int32_t ID;
        ASString Message;
        Error(ErrorID id, VM& vm);
    };
    void ThrowSecurityError(const Error& e);
};

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

struct InstTraits_GP {
    uint64_t f00[0x10];
    VM* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_GP* pTraits;
    uint64_t f30[2];

    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
};

struct VectorObj_GP : public Object {
    uint64_t vbaseVtable;
    bool Fixed;
    VM* pVM;
    double* Data;
    size_t Size;

    CheckResult FUN_1422c9210(const Multiname& prop_name, Value& value);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" void FUN_142251670(const void* self, unsigned long ind, Scaleform::GFx::AS3::Value& v);

Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorObj_GP::FUN_1422c9210(
    const Multiname& prop_name,
    Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind < static_cast<unsigned long>(Size)) {
            FUN_142251670(this, ind, value);
            return CheckResult(true);
        }
        VM& vm = *pTraits->pVM;
        vm.ThrowSecurityError(VM::Error(VM::eOutOfRangeError, vm));
        return CheckResult(false);
    }
    return Object::GetProperty(prop_name, value);
}
}   // namespace f4m_1422c9210

// @f4 0x1422c92d0
namespace f4m_1422c92d0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t f00[3];
    uint32_t RefCount;
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    __forceinline ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;
    __forceinline CheckResult(bool r) { Result = r; }
    __forceinline operator bool() const { return Result; }
};

class Multiname;

class Value {
public:
    uint64_t f00[4];
    void Assign(ASStringNode* n);
    void Assign(const Value& v);
};

class VM {
public:
    enum ErrorID {
        eOutOfRangeError = 0x465
    };
    class Error {
    public:
        int32_t ID;
        ASString Message;
        Error(ErrorID id, VM& vm);
    };
    void ThrowSecurityError(const Error& e);
};

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

struct InstTraits_GP {
    uint64_t f00[0x10];
    VM* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_GP* pTraits;
    uint64_t f30[2];

    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
};

struct VectorObj_GP : public Object {
    uint64_t vbaseVtable;
    bool Fixed;
    VM* pVM;
    long* Data;
    size_t Size;

    CheckResult FUN_1422c92d0(const Multiname& prop_name, Value& value);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" void FUN_1422516e0(const void* self, unsigned long ind, Scaleform::GFx::AS3::Value& v);

Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorObj_GP::FUN_1422c92d0(
    const Multiname& prop_name,
    Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind < static_cast<unsigned long>(Size)) {
            FUN_1422516e0(this, ind, value);
            return CheckResult(true);
        }
        VM& vm = *pTraits->pVM;
        vm.ThrowSecurityError(VM::Error(VM::eOutOfRangeError, vm));
        return CheckResult(false);
    }
    return Object::GetProperty(prop_name, value);
}
}   // namespace f4m_1422c92d0

// @f4 0x1422c9390
namespace f4m_1422c9390 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t f00[3];
    uint32_t RefCount;
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    __forceinline ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;
    __forceinline CheckResult(bool r) { Result = r; }
    __forceinline operator bool() const { return Result; }
};

class Multiname;

class Value {
public:
    uint64_t f00[4];
    void Assign(ASStringNode* n);
    void Assign(const Value& v);
};

class VM {
public:
    enum ErrorID {
        eOutOfRangeError = 0x465
    };
    class Error {
    public:
        int32_t ID;
        ASString Message;
        Error(ErrorID id, VM& vm);
    };
    void ThrowSecurityError(const Error& e);
};

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

struct InstTraits_GP {
    uint64_t f00[0x10];
    VM* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_GP* pTraits;
    uint64_t f30[2];

    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
};

struct VectorObj_GP : public Object {
    uint64_t vbaseVtable;
    bool Fixed;
    VM* pVM;
    Value* Data;
    size_t Size;

    CheckResult FUN_1422c9390(const Multiname& prop_name, Value& value);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform



Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorObj_GP::FUN_1422c9390(
    const Multiname& prop_name,
    Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind < static_cast<unsigned long>(Size)) {
            value.Assign(Data[ind]);
            return CheckResult(true);
        }
        VM& vm = *pTraits->pVM;
        vm.ThrowSecurityError(VM::Error(VM::eOutOfRangeError, vm));
        return CheckResult(false);
    }
    return Object::GetProperty(prop_name, value);
}
}   // namespace f4m_1422c9390

// @f4 0x1422c9450
namespace f4m_1422c9450 {
// src: PC_PDB_2019 0x1422c9450
//
// Reads one element of a Vector.<uint> by property name. A numeric name inside
// the vector reads the element, one outside it throws, anything else is left to
// the ordinary object property lookup.

namespace Scaleform { namespace GFx {

// The shared block behind a string. The number of strings still pointing at it
// sits at +0x18.
class ASStringNode
{
public:
    char*     pText;      // +0x00
    void*     pPool;      // +0x08
    uintptr_t Size;       // +0x10
    int       RefCount;   // +0x18
    int       Length;     // +0x1c
    void*     pExtra;     // +0x20

    void ReleaseNode();

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

// A string: one counted reference to a shared node.
class ASString
{
public:
    ASStringNode* pNode;   // +0x00

    ~ASString()
    {
        pNode->Release();
    }
};

}}

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;
class Multiname;

// What a property or conversion reports: nothing but a flag.
class CheckResult
{
public:
    bool Result;   // +0x00

    CheckResult(bool result) : Result(result) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
};

class VM;

// The machine an ActionScript program runs on.
class VM
{
public:
    enum ErrorID
    {
        kVectorRangeError = 0x465
    };

    // An error on its way to the handler: the id and the message built from it.
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID                      Code;      // +0x00
        Scaleform::GFx::ASString     Message;   // +0x08
    };

    void ThrowSecurityError(const Error& error);
};

// The runtime's global object; it is the machine's own base.
class Global : public VM
{
};

// The traits of an object: the global object they belong to sits at +0x80.
class Traits
{
public:
    const void* vfptr;    // +0x00
    void*       unk08;
    void*       unk10;
    void*       unk18;
    void*       unk20;
    void*       unk28;
    void*       unk30;
    void*       unk38;
    void*       unk40;
    void*       unk48;
    void*       unk50;
    void*       unk58;
    void*       unk60;
    void*       unk68;
    void*       unk70;
    void*       unk78;
    Global*     pGlobal;  // +0x80
};

// The base of every ActionScript object: a reference count, its traits, and
// the property operations it supports.
class Object
{
public:
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);

    VM& GetVM() const
    {
        return *pTraits->pGlobal;
    }

    void*   unk08;         // +0x08
    void*   unk10;
    void*   unk18;
    void*   unk20;
    Traits* pTraits;       // +0x28
};

// The element index a numeric property name stands for.
CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

namespace Instances {

namespace fl
{
class Object : public Scaleform::GFx::AS3::Object
{
public:
    void* unk30;
    void* unk38;
};
}

namespace fl_vec
{

// The storage of a vector: the elements, how many of them are used, and how
// many fit.
template <class T>
class VectorBase
{
public:
    T* GetData() const
    {
        return pData;
    }

    unsigned GetSize() const
    {
        return Size;
    }

    void*    unk00;
    void*    unk08;
    void*    unk10;
    T*       pData;      // +0x18
    unsigned Size;       // +0x20
    unsigned Capacity;   // +0x24
    void*    unk28;
    void*    unk30;
};

class Vector_uint : public fl::Object
{
public:
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);

    void Get(unsigned long ind, Value& value) const;

    VectorBase<unsigned long> V;   // +0x40
};

CheckResult Vector_uint::GetProperty(const Multiname& prop_name, Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind).Result)
    {
        if (ind < V.GetSize())
        {
            Get(ind, value);
            return CheckResult(true);
        }

        VM& vm = GetVM();
        vm.ThrowSecurityError(VM::Error(VM::kVectorRangeError, vm));
        return CheckResult(false);
    }
    return Object::GetProperty(prop_name, value);
}

}

}

} } }
}   // namespace f4m_1422c9450
