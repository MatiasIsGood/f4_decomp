// src/f4staging/f4blk_1422c0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1422cf250
namespace f4m_1422cf250 {
// src: PC_PDB_2019 0x1422cf250 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots)
namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (members, constructor, destructor, AppendString, operator+=, ToCStr, GetSize)
    class StringBuffer
    {
    public:
        StringBuffer(MemoryHeap* heap);
        ~StringBuffer();

        void AppendString(const char* str, __int64 len = -1);
        void operator+=(const char* str) { AppendString(str); }

        const char* ToCStr() const { return pData ? pData : ""; }
        unsigned __int64 GetSize() const { return Size; }

        char* pData;
        unsigned __int64 Size;
        unsigned __int64 BufferSize;
        unsigned __int64 GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (members; the two-member union at 0x10 as its gap, AddRef)
        struct ASStringNode
        {
            void AddRef() { RefCount++; }

            const char* pData;
            ASStringManager* pManager;
            uint8_t unknown010[0x8];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (CreateStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* chars, unsigned __int64 length);
        };

        // src: PDB 1.10.155 (member, ToCStr)
        class ASConstString
        {
        public:
            const char* ToCStr() const { return pNode->pData; }

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, constructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
        };

        namespace AS3
        {
            enum BuiltinType
            {
            };
        }

        // src: PDB 1.10.155 (the builtin string holders as a gap, pStringManager, pStaticStrings, CreateString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* chars, unsigned __int64 length) const
            {
                return ASString(pStringManager->CreateStringNode(chars, length));
            }

            uint8_t unknown000[0x208];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (base: the builtin string manager with 65 strings)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (member, operator bool)
            class CheckResult
            {
            public:
                operator bool() const { return Result; }

                bool Result;
            };

            class WeakProxy;

            // src: PDB 1.10.155 (members, constructor, destructor, Convert2String, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                Value() : Flags(kUndefined) {}
                ~Value() { Release(); }

                CheckResult Convert2String(StringBuffer& out) const;

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            FUN_1420c6890();
                        }
                    }
                }

                void FUN_1420c6890();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                uint8_t unknown010[0x10];

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (members at 0x10 and 0x30, GetStringManager, GetMemoryHeap)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                MemoryHeap* GetMemoryHeap() const { return MHeap; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
                uint8_t unknown018[0x18];
                MemoryHeap* const MHeap;
            };

            // src: PDB 1.10.155 (members, virtual slots 0-3, GetVM)
            class ArrayBase
            {
            public:
                virtual ~ArrayBase();
                virtual unsigned long GetArraySize() const = 0;
                virtual void GetValue(unsigned long index, Value& value) const = 0;
                virtual void GetValueUnsafe(unsigned long index, Value& value) const = 0;

                VM& GetVM() const { return VMRef; }

                ASString ToString(const ASString& sep) const;

                bool Fixed;
                VM& VMRef;
            };

            // the elements' text joined with the separator between them; a failed conversion ends the join early
            ASString ArrayBase::ToString(const ASString& sep) const
            {
                StringBuffer text(GetVM().GetMemoryHeap());

                const unsigned long count = GetArraySize();
                for (unsigned long index = 0; index < count; ++index)
                {
                    if (index > 0)
                        text += sep.ToCStr();

                    Value element;
                    GetValueUnsafe(index, element);

                    if (!element.Convert2String(text))
                        break;
                }

                return GetVM().GetStringManager().CreateString(text.ToCStr(), text.GetSize());
            }
        }
    }
}
}   // namespace f4m_1422cf250

// @f4 0x1422cf660
namespace f4m_1422cf660 {
namespace Scaleform {

struct ArrayDefaultPolicy;
template<class T, int Stat> struct AllocatorDH;
template<class T, class Alloc, class Policy> struct ArrayDataDH
{
    typedef T ValueType;
    T* Data;
};

template<class Storage> class ArrayBase
{
public:
    void InsertMultipleAt(size_t pos, size_t count, const typename Storage::ValueType& value);
    Storage Data;
};

template<class T, int Stat, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Stat>, Policy> > {};

namespace GFx {

struct ASStringNode
{
    const char* pData;
    class ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;

    void ReleaseNode();
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASConstString
{
public:
    ~ASConstString() { pNode->Release(); }
    ASStringNode* pNode;
};
class ASString : public ASConstString {};

namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    union Extra { void* uiUnknown08; /* meaning unknown */ } Bonus;
    union VU {
        double VNumber;
        // Inferred from the two-pointer representation of a bound callable.
        struct { void* Function; void* Receiver; } Closure;
    } value;
};

namespace ClassTraits {
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const;
};
}

class VM
{
public:
    enum ErrorID { TypeErrorID = 0x40a, FixedVectorErrorID = 0x466 }; // inferred names
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID ID;
        ASString Message;
    };
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void ThrowSecurityError(const Error& error);
    void ThrowUninitializedError(const Error& error);
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class ArrayBase
{
public:
    CheckResult CheckFixed() const
    {
        if (Fixed) {
            VM& vm = VMRef;
            vm.ThrowSecurityError(VM::Error(VM::FixedVectorErrorID, vm));
        }
        return !Fixed;
    }

    CheckResult OfCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        for (unsigned int i = 0; i < argc; ++i)
            if (!tr.IsParentTypeOf(VMRef.GetClassTraits(argv[i])))
                return false;
        return true;
    }

    CheckResult CheckCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        if (OfCorrectType(argc, argv, tr))
            return true;
        VM& vm = VMRef;
        vm.ThrowUninitializedError(VM::Error(VM::TypeErrorID, vm));
        return false;
    }

protected:
    virtual unsigned long GetArraySize() const = 0;
    bool Fixed; // inferred name
    VM& VMRef; // inferred name
};

template<class T>
class VectorBase : public ArrayBase
{
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
public:
    void Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr);
};

// src: PC_PDB_2019 0x1422cf660
template<class T>
void VectorBase<T>::Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr)
{
    if (!CheckFixed() || !CheckCorrectType(argc, argv, tr))
        return;
    ValueA.InsertMultipleAt(0, argc, T());
    for (unsigned int i = 0; i < argc; ++i)
        ValueA.Data.Data[i] = argv[i].value.VNumber;
}

template void VectorBase<double>::Unshift(unsigned int, const Value* const, const ClassTraits::Traits&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422cf660

// @f4 0x1422cf810
namespace f4m_1422cf810 {
namespace Scaleform {

struct ArrayDefaultPolicy;
template<class T, int Stat> struct AllocatorDH;
template<class T, class Alloc, class Policy> struct ArrayDataDH
{
    typedef T ValueType;
    T* Data;
    size_t Size;
    void Resize(size_t);
};

template<class Storage> class ArrayBase
{
public:
    void InsertMultipleAt(size_t pos, size_t count, const typename Storage::ValueType& value);
    Storage Data;
};

template<class T, int Stat, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Stat>, Policy> > {};

template<class C> class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr& operator=(C* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
    C* pObject;
};

namespace GFx {

struct ASStringNode
{
    const char* pData;
    class ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASConstString
{
public:
    ~ASConstString() { pNode->Release(); }
    ASStringNode* pNode;
};
class ASString : public ASConstString {};

namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    union Extra { void* uiUnknown08; /* meaning unknown */ } Bonus;
    struct VU {
        union {
            long VInt;
            ASStringNode* VStr;
            void* Object; // inferred from the object representation
        };
        void* uiUnknown18; // meaning unknown
    } value;
};

namespace ClassTraits {
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const;
};
}

class VM
{
public:
    enum ErrorID { TypeErrorID = 0x40a, FixedVectorErrorID = 0x466 }; // inferred names
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID ID;
        ASString Message;
    };
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void ThrowSecurityError(const Error& error);
    void ThrowUninitializedError(const Error& error);
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class ArrayBase
{
public:
    CheckResult CheckFixed() const
    {
        if (Fixed) {
            VM& vm = VMRef;
            vm.ThrowSecurityError(VM::Error(VM::FixedVectorErrorID, vm));
        }
        return !Fixed;
    }

    CheckResult OfCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        for (unsigned int i = 0; i < argc; ++i)
            if (!tr.IsParentTypeOf(VMRef.GetClassTraits(argv[i])))
                return false;
        return true;
    }

    CheckResult CheckCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        if (OfCorrectType(argc, argv, tr))
            return true;
        VM& vm = VMRef;
        vm.ThrowUninitializedError(VM::Error(VM::TypeErrorID, vm));
        return false;
    }

protected:
    virtual unsigned long GetArraySize() const = 0;
    bool Fixed; // inferred name
    VM& VMRef; // inferred name
};

template<class T>
class VectorBase : public ArrayBase
{
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
public:
    void Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr);
};

// src: PC_PDB_2019 0x1422cf810
template<class T>
void VectorBase<T>::Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr)
{
    if (!CheckFixed() || !CheckCorrectType(argc, argv, tr))
        return;
    ValueA.InsertMultipleAt(0, argc, T());
    for (unsigned int i = 0; i < argc; ++i)
        ValueA.Data.Data[i] = argv[i].value.VStr;
}

template void VectorBase<Ptr<ASStringNode> >::Unshift(unsigned int, const Value* const, const ClassTraits::Traits&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422cf810

// @f4 0x1422cf960
namespace f4m_1422cf960 {
namespace Scaleform
{
namespace GFx
{
class ASStringManager;

// src: reasoned from the string node's release operation
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;

    void ReleaseNode(); // src: PC_PDB_2019 0x1421aca00
};

class ASString
{
public:
    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }

private:
    ASStringNode* pNode; // src: reasoned from the string destructor
};

namespace AS3
{
namespace ClassTraits
{
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const; // src: PC_PDB_2019 0x1420b4e80
};
}

class WeakProxy;
class Object;

// src: PC_PDB_2019 0x1422cf960
class Value
{
public:
    Value() : Flags(0)
    {
        Bonus.pWeakProxy = 0;
    }

    ~Value()
    {
        if (GetKind() > LastPrimitiveKind)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

private:
    enum Kind { LastPrimitiveKind = 9, KindMask = 0x1f };
    enum { WeakRefBit = 9 }; // src: reasoned from the release tests

    Kind GetKind() const { return static_cast<Kind>(Flags & KindMask); }
    bool IsWeakRef() const { return static_cast<unsigned char>(Flags >> WeakRefBit) & 1; }

    void ReleaseInternal(); // src: PC_PDB_2019 0x1420c6890
    void ReleaseWeakRef(); // src: PC_PDB_2019 0x1420c6b30

    unsigned long Flags;
    union Extra
    {
        WeakProxy* pWeakProxy;
    } Bonus;
    union VU
    {
        struct
        {
            Object* pReceiver;
            Object* pFunction;
        } Closure;
        double Number;
        ASStringNode* pString;
    } value;
};

class VM
{
public:
    // src: reasoned from the fixed-vector and type checks
    enum ErrorID
    {
        TypeCheckFailedError = 1034,
        VectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm); // src: PC_PDB_2019 0x14205fb80

    private:
        ErrorID ID;
        ASString Message;
    };

    const ClassTraits::Traits& GetClassTraits(const Value& value) const; // src: PC_PDB_2019 0x1420a3550
    void ThrowSecurityError(const Error& error) throw(); // Q14: exception specification for temporary cleanup. src: PC_PDB_2019 0x1420d87c0
    void ThrowUninitializedError(const Error& error) throw(); // Q14: exception specification for temporary cleanup. src: PC_PDB_2019 0x1420d8800
};

// src: PC_PDB_2019 0x1422c07e0
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}

    operator bool() const { return Result; }

private:
    bool Result;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();

    // src: PC_PDB_2019 0x1422c07e0
    // Q14: This check is inlined into the vector operation.
    __forceinline CheckResult CheckFixed() const
    {
        if (Fixed)
        {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::VectorFixedError, vm));
        }
        return CheckResult(!Fixed);
    }

    // src: PC_PDB_2019 0x1422c0720
    // Q14: This check is inlined into the vector operation.
    __forceinline CheckResult CheckCorrectType(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        for (unsigned index = 0; index < argc; ++index)
        {
            const VM& vm = *pVM;
            const ClassTraits::Traits& valueTraits = vm.GetClassTraits(argv[index]);
            if (!tr.IsParentTypeOf(valueTraits))
            {
                VM& vm = *pVM;
                vm.ThrowUninitializedError(VM::Error(VM::TypeCheckFailedError, vm));
                return CheckResult(false);
            }
        }
        return CheckResult(true);
    }

protected:
    bool Fixed; // src: reasoned from the fixed-vector error
    VM* pVM; // src: reasoned from the VM member calls
};
}
}

class MemoryHeap;

// src: PC_PDB_2019 0x1422ca7c0
struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, int Stat>
struct AllocatorDH;

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH
{
    T* Data;
    size_t Size;
    SizePolicy Policy;
    MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    void InsertMultipleAt(size_t index, size_t count, const GFx::AS3::Value& value) throw(); // Q14: exception specification for temporary cleanup. src: PC_PDB_2019 0x1422ca7c0

protected:
    ArrayData Data;
};

template <class T, int Stat, class SizePolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Stat>, SizePolicy> >
{
};

namespace GFx
{
namespace AS3
{
template <class T>
class VectorBase : public ArrayBase
{
public:
    void Unshift(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr);

protected:
    void SetUnsafe(unsigned long index, const Value& value); // src: PC_PDB_2019 0x1422cee10

private:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA; // src: PC_PDB_2019 0x1422cf960
};

// src: PC_PDB_2019 0x1422cf960
template <>
void VectorBase<Value>::Unshift(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr)
{
    if (CheckFixed() && CheckCorrectType(argc, argv, tr))
    {
        ValueA.InsertMultipleAt(0, argc, Value());

        for (unsigned index = 0; index < argc; ++index)
            SetUnsafe(index, argv[index]);
    }
}
}
}
}
}   // namespace f4m_1422cf960
