// src/f4staging/f4blk_1422b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422bf410
namespace f4m_1422bf410 {
namespace Scaleform
{
namespace GFx
{
class ASStringManager;

// src: Type and ReleaseNode from the symbol map. Fields describe string storage and ownership.
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    int RefCount;

    void ReleaseNode(); // src: PC_PDB_2019 0x1421aca00

    void Release() // src: PC_PDB_2019 0x1420c65c0
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    ~ASString()
    {
        pNode->Release();
    }

private:
    ASStringNode* pNode; // src: The string owns a reference to its interned node.
};

namespace AS3
{
class Object;
class Namespace;

namespace ClassTraits
{
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const; // src: PC_PDB_2019 0x1420b4e80
};
}

// src: PC_PDB_2019 Value layout. Union alternatives describe the stored references and scalar values.
class Value
{
    union Extra
    {
        Object* Closure;
        Namespace* Ns;
    };

    union VU
    {
        double Number;
        Object* Obj;
        ASStringNode* Str;
        struct
        {
            void* Method;
            Object* Receiver;
        } Callable;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

class VM
{
public:
    enum ErrorID
    {
        kCheckTypeFailedError = 1034, // src: AS3 type coercion error number.
        kVectorFixedError = 1126     // src: AS3 fixed vector length error number.
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm); // src: PC_PDB_2019 0x14205fb80

    private:
        ErrorID ID;      // src: The constructor receives the error identifier.
        ASString Message; // src: The error owns its formatted message.
    };

    const ClassTraits::Traits& GetClassTraits(const Value& value) const; // src: PC_PDB_2019 0x1420a3550
    void ThrowSecurityError(const Error& error) throw(); // src: PC_PDB_2019 0x1420d87c0
    // Q14: The error is reported through the VM without unwinding.
    void ThrowUninitializedError(const Error& error) throw(); // src: PC_PDB_2019 0x1420d8800
};

// src: CheckResult is the return type of the ArrayBase validation methods.
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}

    operator bool() const { return Result; }

private:
    bool Result; // src: The value records whether validation succeeded.
};

// src: PC_PDB_2019 ArrayBase layout and VectorBase virtual overrides.
class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned long GetArraySize() const = 0;
    virtual void GetValue(unsigned long index, Value& value) const = 0;
    virtual void GetValueUnsafe(unsigned long index, Value& value) const = 0;

    void Append(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr);

protected:
    virtual void PushBackValueUnsafe(const Value& value) = 0;

public:
    bool CanChangeLength() const;
    bool CheckArgumentTypes(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const;

private:
    bool Fixed;
    VM& VMRef;
};

// src: Reports whether changing the vector length is allowed.
inline bool ArrayBase::CanChangeLength() const
{
    if (Fixed)
    {
        VM& vm = VMRef;
        vm.ThrowSecurityError(VM::Error(VM::kVectorFixedError, vm));
    }
    return !Fixed;
}

// src: Validates all arguments against the vector's element type.
__forceinline bool ArrayBase::CheckArgumentTypes(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
{
    for (unsigned int index = 0; index < argc; ++index)
    {
        if (!tr.IsParentTypeOf(VMRef.GetClassTraits(argv[index])))
        {
            VM& vm = VMRef;
            vm.ThrowUninitializedError(VM::Error(VM::kCheckTypeFailedError, vm));
            return false;
        }
    }
    return true;
}

// src: PC_PDB_2019 0x1422bf410
void ArrayBase::Append(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr)
{
    if (CanChangeLength() && CheckResult(CheckArgumentTypes(argc, argv, tr)))
    {
        const Value* arg = argv;
        for (size_t remaining = argc; remaining != 0; --remaining, ++arg)
            PushBackValueUnsafe(*arg);
    }
}
}
}
}
}   // namespace f4m_1422bf410

// @f4 0x1422bf600
namespace f4m_1422bf600 {
struct Value_1422bf600
{
    uint32_t flags;
    uint64_t data;
    uint64_t unk10;
    uint64_t unk18;
};

struct ErrorNode_1422bf600
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Error_1422bf600
{
    void* unk00;
    ErrorNode_1422bf600* node;
};

struct VM_1422bf600
{
};

Error_1422bf600* FUN_14205fb80(Error_1422bf600* error, uint32_t id, VM_1422bf600& vm);
void FUN_1420d87c0(VM_1422bf600* vm, const Error_1422bf600* error);
void FUN_1420d8800(VM_1422bf600* vm, const Error_1422bf600* error);
void FUN_1421aca00(ErrorNode_1422bf600* node);
void FUN_1420c6b30(Value_1422bf600* value);
void FUN_1420c6890(Value_1422bf600* value);

static inline void ReleaseValue_1422bf600(Value_1422bf600* value)
{
    uint32_t flags = value->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        if (((uint8_t)(flags >> 9) & 1) != 0)
            FUN_1420c6b30(value);
        else
            FUN_1420c6890(value);
    }
}

struct Array_1422bf600
{
    virtual void unk00() = 0;
    virtual uint32_t unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20(Value_1422bf600* value) = 0;

    bool fixed;
    VM_1422bf600* vm;
};

struct SourceArray_1422bf600
{
    virtual void unk00() = 0;
    virtual uint32_t unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18(uint32_t index, Value_1422bf600* value) = 0;
};

struct Coercer_1422bf600
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual bool unk58(const Value_1422bf600* input, Value_1422bf600* output) = 0;
};

// src: PC_PDB_2019 0x1422bf600
void FUN_1422bf600(Array_1422bf600* arr, SourceArray_1422bf600* tr, Coercer_1422bf600* coercer)
{
    if (arr->fixed)
    {
        VM_1422bf600* vm = arr->vm;
        Error_1422bf600 error;
        FUN_1420d87c0(vm, FUN_14205fb80(&error, 0x466, *vm));
        ErrorNode_1422bf600* node = error.node;
        if (--node->refCount == 0)
            FUN_1421aca00(node);
    }
    if (!arr->fixed)
    {
        uint32_t count = tr->unk08();
        uint32_t index = 0;
        while (index < count)
        {
            Value_1422bf600 r;
            Value_1422bf600 v;
            r.flags = 0;
            r.data = 0;
            v.flags = 0;
            v.data = 0;
            tr->unk18(index, &v);
            if (!coercer->unk58(&v, &r))
            {
                VM_1422bf600* vm = arr->vm;
                Error_1422bf600 error;
                FUN_1420d8800(vm, FUN_14205fb80(&error, 0x40a, *vm));
                ErrorNode_1422bf600* node = error.node;
                if (--node->refCount == 0)
                    FUN_1421aca00(node);
                ReleaseValue_1422bf600(&v);
                ReleaseValue_1422bf600(&r);
                return;
            }
            arr->unk20(&r);
            ReleaseValue_1422bf600(&v);
            ReleaseValue_1422bf600(&r);
            ++index;
        }
    }
}
}   // namespace f4m_1422bf600

// @f4 0x1422bf930
namespace f4m_1422bf930 {
// src: PC_PDB_2019 0x1422bf930 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, enum values, helpers, template arguments)
namespace Scaleform
{
    template <class T> class Ptr;

    namespace GFx
    {
        struct ASStringNode;

        namespace AS3
        {
            class Object;
            class VM;

            // src: PDB 1.10.155 (enum value)
            enum BuiltinTraitsType
            {
                Traits_Vector_object = 11
            };

            // src: PDB 1.10.155 (members, GetTraitsType, IsClassTraits)
            class Traits
            {
            public:
                BuiltinTraitsType GetTraitsType() const { return TraitsType; }
                bool IsClassTraits() const { return (Flags & 0x20) != 0; }

                uint8_t unknown000[0x70];
                __int64 Flags;
                BuiltinTraitsType TraitsType;
            };

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (base, IsParentTypeOf)
                class Traits : public AS3::Traits
                {
                public:
                    bool IsParentTypeOf(const Traits& other) const;
                };

                namespace fl
                {
                    class Array : public Traits
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_int : public Traits
                    {
                    };

                    class Vector_uint : public Traits
                    {
                    };

                    class Vector_double : public Traits
                    {
                    };

                    class Vector_String : public Traits
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator*)
            template <class T>
            class SPtr
            {
            public:
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (members, GetObject)
            class Value
            {
            public:
                union V1U
                {
                    Object* VObj;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                Object* GetObject() const { return value.VS._1.VObj; }

                unsigned long Flags;
                uint8_t unknown004[0xc];
                VU value;
            };

            // src: PDB 1.10.155 (members, GetClassTraits, class traits getters, IsException)
            class VM
            {
            public:
                const ClassTraits::Traits& GetClassTraits(const Value& value) const;

                const ClassTraits::fl::Array& GetClassTraitsArray() const { return *TraitsArray; }
                const ClassTraits::fl_vec::Vector_int& GetClassTraitsVectorSInt() const { return *TraitsVector_int; }
                const ClassTraits::fl_vec::Vector_uint& GetClassTraitsVectorUInt() const { return *TraitsVector_uint; }
                const ClassTraits::fl_vec::Vector_double& GetClassTraitsVectorNumber() const { return *TraitsVector_Number; }
                const ClassTraits::fl_vec::Vector_String& GetClassTraitsVectorString() const { return *TraitsVector_String; }

                bool IsException() const { return HandleException; }

                uint8_t unknown000[0xa8];
                bool HandleException;
                uint8_t unknown0a9[0x16f];
                SPtr<ClassTraits::fl::Array> TraitsArray;
                uint8_t unknown220[0x18];
                SPtr<ClassTraits::fl_vec::Vector_int> TraitsVector_int;
                SPtr<ClassTraits::fl_vec::Vector_uint> TraitsVector_uint;
                SPtr<ClassTraits::fl_vec::Vector_double> TraitsVector_Number;
                SPtr<ClassTraits::fl_vec::Vector_String> TraitsVector_String;
            };

            // src: PDB 1.10.155 (layout)
            class Object
            {
                uint8_t unknown000[0x40];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    class Array : public Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (slot, members, GetVM, AppendCoerce)
            class ArrayBase
            {
            public:
                virtual ~ArrayBase();

                VM& GetVM() const { return VMRef; }

                bool AppendCoerce(const Value& value, const ClassTraits::Traits& tr);
                void AppendCoerce(const ArrayBase& other, const ClassTraits::Traits& tr);
                void AppendCoerce(const Instances::fl::Array& array, const ClassTraits::Traits& tr);

                bool Fixed;
                VM& VMRef;
            };

            // src: PDB 1.10.155 (base, size)
            template <class T>
            class VectorBase : public ArrayBase
            {
                uint8_t unknown018[0x20];
            };

            namespace Instances
            {
                namespace fl_vec
                {
                    // src: PDB 1.10.155 (base, member V, GetArrayBase)
                    class Vector_int : public fl::Object
                    {
                    public:
                        const ArrayBase& GetArrayBase() const { return V; }

                        VectorBase<long> V;
                    };

                    class Vector_uint : public fl::Object
                    {
                    public:
                        const ArrayBase& GetArrayBase() const { return V; }

                        VectorBase<unsigned long> V;
                    };

                    class Vector_double : public fl::Object
                    {
                    public:
                        const ArrayBase& GetArrayBase() const { return V; }

                        VectorBase<double> V;
                    };

                    class Vector_String : public fl::Object
                    {
                    public:
                        const ArrayBase& GetArrayBase() const { return V; }

                        VectorBase<Ptr<ASStringNode> > V;
                    };

                    class Vector_object : public fl::Object
                    {
                    public:
                        const ArrayBase& GetArrayBase() const { return V; }

                        VectorBase<Value> V;
                    };
                }
            }

            bool ArrayBase::AppendCoerce(const Value& value, const ClassTraits::Traits& tr)
            {
                VM& vm = GetVM();
                const ClassTraits::Traits& valueTraits = vm.GetClassTraits(value);

                if (valueTraits.IsParentTypeOf(vm.GetClassTraitsArray()))
                {
                    // the value is an Array
                    AppendCoerce(*static_cast<Instances::fl::Array*>(value.GetObject()), tr);
                    return !GetVM().IsException();
                }

                // the value is one of the vectors
                const ArrayBase* source = 0;
                if (valueTraits.IsParentTypeOf(vm.GetClassTraitsVectorSInt()))
                {
                    source = &static_cast<Instances::fl_vec::Vector_int*>(value.GetObject())->GetArrayBase();
                }
                else if (valueTraits.IsParentTypeOf(vm.GetClassTraitsVectorUInt()))
                {
                    source = &static_cast<Instances::fl_vec::Vector_uint*>(value.GetObject())->GetArrayBase();
                }
                else if (valueTraits.IsParentTypeOf(vm.GetClassTraitsVectorNumber()))
                {
                    source = &static_cast<Instances::fl_vec::Vector_double*>(value.GetObject())->GetArrayBase();
                }
                else if (valueTraits.IsParentTypeOf(vm.GetClassTraitsVectorString()))
                {
                    source = &static_cast<Instances::fl_vec::Vector_String*>(value.GetObject())->GetArrayBase();
                }
                else if (valueTraits.GetTraitsType() == Traits_Vector_object && valueTraits.IsClassTraits())
                {
                    source = &static_cast<Instances::fl_vec::Vector_object*>(value.GetObject())->GetArrayBase();
                }

                if (source)
                {
                    AppendCoerce(*source, tr);
                    return !vm.IsException();
                }

                return false;
            }
        }
    }
}
}   // namespace f4m_1422bf930

// @f4 0x1422bfaa0
namespace f4m_1422bfaa0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0xd0];
    void* md0; // +0xd0
};

Object2* FUN_1420a3bb0(void*, void*);
void FUN_1422bf930(void*, void*, void*);

void FUN_1422bfaa0(Object* apArg1, void* apArg2)
{
    FUN_1422bf930(&apArg1->m40, apArg2, ((FUN_1420a3bb0(apArg1->m28, apArg2))->m28)->md0);
}
}   // namespace f4m_1422bfaa0

// @f4 0x1422bfb00
namespace f4m_1422bfb00 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    char pad[0x18];
    unsigned long RefCount;
    void ReleaseNode() throw();
    void Release() throw() { if (--RefCount == 0) ReleaseNode(); }
};

namespace AS3 {

class VM;
class Object;

class Value {
public:
    unsigned long Flags;
    unsigned long pad;
    union BonusU
                {
                    struct WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
    Object* pObject;
    void* pad2;

    bool IsUndefined() const { return (Flags & 0x1f) == 0; }
    bool IsObject() const { return (Flags & 0x1f) == 13; }
    bool IsNull() const
    {
        unsigned long kind = Flags & 0x1f;
        return (kind - 12 <= 3 || kind == 10) && pObject == 0;
    }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
};

class Traits {
public:
    char pad[0x100];
};

namespace ClassTraits {
class Traits {
public:
    char pad[0xc8];
    AS3::Traits* pInstanceTraits;
};
}

class Object {
public:
    char pad[0x28];
    ClassTraits::Traits* pTraits;
    char pad2[0x40 - 0x30];
};

class Class : public Object {
public:
    char pad3[0x50 - 0x40];
};

namespace Classes {
namespace fl_vec {
class Vector_uint : public Class {
public:
    char pad4[0x8];
};
}
}

class VM {
public:
    enum ErrorID { eWrongTypeArgCount = 0x468, eTypeAppOfNonType = 0x453 };
    class Error {
    public:
        int ID;
        ASStringNode* Msg;
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { Msg->Release(); }
    };
    void ThrowUninitializedError(const Error& e) throw();
    Classes::fl_vec::Vector_uint& GetClassVectorUInt() const throw();

    char pad[0x1d8];
    ClassTraits::Traits* TraitsObject;
    char pad1[0x1f8 - 0x1e0];
    ClassTraits::Traits* TraitsNumber;
    ClassTraits::Traits* TraitsInt;
    ClassTraits::Traits* TraitsUInt;
    ClassTraits::Traits* TraitsString;
};

class Traits2 { public: char pad[0x80]; VM* pVM; };

namespace Classes {
namespace fl_vec {

class VectorX : public Class {
public:
    // Vector::ApplyTypeArgs (a private class named Vector is refused by Q5)
    Class& FUN_1422bfb00(unsigned int argc, const Value* argv) throw();
    // Vector::Resolve2Vector (a private class named Vector is refused by Q5)
    const ClassTraits::Traits& FUN_1422ce0b0(const ClassTraits::Traits& elem) const throw();
};

}
}
}
}
}

using namespace Scaleform::GFx::AS3;

Class& FUN_1420a3960(VM* vm) throw();
Class& FUN_1420a3920(VM* vm) throw();
Class& FUN_1420a39a0(VM* vm) throw();
Class& FUN_1420a3b70(Traits* t) throw();

struct VMHolder { char pad[0x28]; Traits2* pTraits; };

// src: PC_PDB_2019 0x1422bfb00
Class& Classes::fl_vec::VectorX::FUN_1422bfb00(unsigned int argc, const Value* argv) throw()
{
    if (argc != 1) {
        VM& vm = *((VMHolder*)this)->pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eWrongTypeArgCount, vm));
        return *this;
    }
    const Value& arg = argv[0];
    if (!arg.IsObject() && !arg.IsNullOrUndefined()) {
        VM& vm = *((VMHolder*)this)->pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eTypeAppOfNonType, vm));
        return *this;
    }
    Class* elem;
    if (arg.IsNullOrUndefined())
    {
        Traits* it = ((VMHolder*)this)->pTraits->pVM->TraitsObject->pInstanceTraits;
        elem = &FUN_1420a3b70(it);
    }
    else
        elem = (Class*)arg.pObject;
    ClassTraits::Traits* tr = elem->pTraits;
    VM* v = ((VMHolder*)this)->pTraits->pVM;
    if (tr == v->TraitsInt)
        return FUN_1420a3960(v);
    if (tr == v->TraitsUInt)
        return v->GetClassVectorUInt();
    if (tr == v->TraitsNumber)
        return FUN_1420a3920(v);
    if (tr == v->TraitsString)
        return FUN_1420a39a0(v);
    return FUN_1420a3b70(FUN_1422ce0b0(*tr).pInstanceTraits);
}
}   // namespace f4m_1422bfb00

// @f4 0x1422bfc90
namespace f4m_1422bfc90 {
// src: PC_PDB_2019 0x1422bfc90

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

// The payload of a value; this assignment only writes the low word.
union VU
{
    unsigned int m_uint;
    unsigned __int64 m_words[2];
};

class Value
{
public:
    void AssignUnsafe(unsigned long v);

    unsigned long Flags;       // 0x00
    unsigned char m_unk008[8];  // 0x08
    VU value;                  // 0x10
};

void Value::AssignUnsafe(unsigned long v)
{
    Flags = (Flags & ~0x1dul) | 2ul;

    VU payload;
    payload.m_uint = (unsigned int)v;
    value = payload;
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422bfc90

// @f4 0x1422bfcc0
namespace f4m_1422bfcc0 {
// src: PC_PDB_2019 0x1422bfcc0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

// The payload of a value; this assignment only writes the low word.
union VU
{
    unsigned int m_uint;
    unsigned __int64 m_words[2];
};

class Value
{
public:
    void FUN_1422bfcc0(unsigned long v);

    unsigned long Flags;       // 0x00
    unsigned char m_unk008[8];  // 0x08
    VU value;                  // 0x10
};

void Value::FUN_1422bfcc0(unsigned long v)
{
    Flags = (Flags & ~0x1cul) | 3ul;

    VU payload;
    payload.m_uint = (unsigned int)v;
    value = payload;
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422bfcc0

// @f4 0x1422bfcf0
namespace f4m_1422bfcf0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;     // +0x00
    unsigned __int64 Bonus;  // +0x08

    union VU {
        VU(int v) : m_int(v) {}
        VU(unsigned v) : m_uint(v) {}
        VU(double v) : m_num(v) {}

        int m_int;
        unsigned int m_uint;
        double m_num;
        void* pV;
        unsigned char m_bytes[16];
    } value;   // +0x10

    void AssignUnsafe(double v);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422bfcf0
void Scaleform::GFx::AS3::Value::AssignUnsafe(double v)
{
    Flags = (Flags & ~0x1Bu) | 4u;
    value = v;
}
}   // namespace f4m_1422bfcf0
