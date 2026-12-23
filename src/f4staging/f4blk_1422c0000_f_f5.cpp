// src/f4staging/f4blk_1422c0000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1422cf3a0
namespace f4m_1422cf3a0 {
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
    void InsertMultipleAt(size_t pos, size_t count, const typename Storage::ValueType& value)
    {
        typedef typename Storage::ValueType T;
        Data.Resize(Data.Size + count);
        if (pos < Data.Size - count)
            memmove(Data.Data + (pos + count), Data.Data + pos, (Data.Size - pos - count) * sizeof(T));
        for (size_t i = 0; i < count; ++i)
            new (Data.Data + pos + i) T(value);
    }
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
    struct VU {
        union {
            long VInt;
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

// src: PC_PDB_2019 0x1422cf3a0
template<class T>
void VectorBase<T>::Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr)
{
    if (!CheckFixed() || !CheckCorrectType(argc, argv, tr))
        return;
    ValueA.InsertMultipleAt(0, argc, T());
    for (unsigned int i = 0; i < argc; ++i)
        ValueA.Data.Data[i] = argv[i].value.VInt;
}

template void VectorBase<long>::Unshift(unsigned int, const Value* const, const ClassTraits::Traits&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422cf3a0

// @f4 0x1422cf500
namespace f4m_1422cf500 {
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
    void InsertMultipleAt(size_t pos, size_t count, const typename Storage::ValueType& value)
    {
        typedef typename Storage::ValueType T;
        Data.Resize(Data.Size + count);
        if (pos < Data.Size - count)
            memmove(Data.Data + (pos + count), Data.Data + pos, (Data.Size - pos - count) * sizeof(T));
        for (size_t i = 0; i < count; ++i)
            new (Data.Data + pos + i) T(value);
    }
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
    struct VU {
        union {
            long VInt;
            unsigned long VUInt;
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

// src: PC_PDB_2019 0x1422cf500
template<class T>
void VectorBase<T>::Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr)
{
    if (!CheckFixed() || !CheckCorrectType(argc, argv, tr))
        return;
    ValueA.InsertMultipleAt(0, argc, T());
    for (unsigned int i = 0; i < argc; ++i)
        ValueA.Data.Data[i] = argv[i].value.VUInt;
}

template void VectorBase<unsigned long>::Unshift(unsigned int, const Value* const, const ClassTraits::Traits&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422cf500
