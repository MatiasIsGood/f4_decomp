// src/f4staging/f4blk_1422c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422c0660
namespace f4m_1422c0660 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad[0x18];
    int RefCount;       // 0x18
};

namespace AS3 {

class Value;

namespace ClassTraits {
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const throw();
};
}

class VM
{
public:
    enum ErrorID { eVectorTypeError = 0x40a };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { ASStringNode* node = Message; if (--node->RefCount == 0) node->ReleaseNode(); }
        ErrorID Id;                 // 0x00
        ASStringNode* Message;      // 0x08
    };

    void ThrowUninitializedError(const Error& err) throw();
    const ClassTraits::Traits& GetClassTraits(const Value& v) const throw();
};

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

namespace Impl {
class SparseArray
{
public:
    const Value& At(unsigned long long ind) const throw();
    unsigned long long GetSize() const { return Size; }
    unsigned long long Size;
};
}

namespace Instances { namespace fl {
class Array
{
public:
    char pad00[0x40];
    Impl::SparseArray SA;           // 0x40
};
}}

class ArrayBase
{
public:
    virtual void Dummy();
    CheckResult CheckCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const;

    bool Fixed;                     // 0x08
    VM& VMRef;                      // 0x10
};

// src: PC_PDB_2019 0x1422c0660
CheckResult ArrayBase::CheckCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const
{
    bool result = true;
    for (unsigned int i = 0; i < arr.SA.GetSize(); ++i)
    {
        const Value& v = arr.SA.At(i);
        if (!tr.IsParentTypeOf(VMRef.GetClassTraits(v)))
        {
            VM& vm = VMRef;
            vm.ThrowUninitializedError(VM::Error(VM::eVectorTypeError, vm));
            result = false;
            break;
        }
    }
    return CheckResult(result);
}

}
}
}
}   // namespace f4m_1422c0660

// @f4 0x1422c0850
namespace f4m_1422c0850 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_1422c0850(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_1422c0850

// @f4 0x1422c08b0
namespace f4m_1422c08b0 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_1422c08b0(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_1422c08b0

// @f4 0x1422c0910
namespace f4m_1422c0910 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_1422c0910(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_1422c0910

// @f4 0x1422c0980
namespace f4m_1422c0980 {
namespace Scaleform
{

class String
{
public:
    static int CompareNoCase(const char* pstr1, const char* pstr2);
};

namespace GFx
{

// Reference-counted string node the AS strings point at; its first member is the character data.
class ASStringNode
{
public:
    char* pData;
};

class ASConstString
{
public:
    ASStringNode* pNode;

    const char* ToCStr() const { return pNode->pData; }
    unsigned    GetLength() const;
    int         LocaleCompare_CaseCheck(const char* pstr, size_t len, bool caseCheck) const;
};

class ASString : public ASConstString
{
};

namespace AS3
{
namespace Impl
{

class CompareAsStringInd
{
public:
    const bool Desc;
    const bool CaseInsensitive;
    const bool UseLocale;

private:
    int Compare(const ASString& a, const ASString& b) const;
};

// src: PC_PDB_2019 0x1422c0980
int CompareAsStringInd::Compare(const ASString& a, const ASString& b) const
{
    if (UseLocale)
    {
        // A locale comparison cannot be negated cheaply, so for descending order the two strings are swapped instead.
        if (Desc)
        {
            bool        caseCheck = !CaseInsensitive;
            const char* pstr = a.ToCStr();
            return b.LocaleCompare_CaseCheck(pstr, a.GetLength(), caseCheck);
        }
        bool        caseCheck = !CaseInsensitive;
        const char* pstr = b.ToCStr();
        return a.LocaleCompare_CaseCheck(pstr, b.GetLength(), caseCheck);
    }

    int result;
    if (CaseInsensitive)
        result = String::CompareNoCase(a.ToCStr(), b.ToCStr());
    else
        result = strcmp(a.ToCStr(), b.ToCStr());

    return Desc ? -result : result;
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c0980

// @f4 0x1422c0e20
namespace f4m_1422c0e20 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    unsigned char m0;
};

struct Object2
{
    uint8_t pad0[0x58];
    unsigned char m58;
    uint8_t pad59[0x7];
    unsigned int m60;
};

struct Object3
{
    unsigned char m0;
};

extern "C" void FUN_14208b990(void*, void*, void*);
extern "C" Object* FUN_1420af0d0(void*, void*, void*);
extern "C" void FUN_1422ccc20(void*, unsigned __int64);

void* FUN_1422c0e20(Object2* apArg1, Object3* apArg2, void* apArg3)
{
    unsigned int ind;
    char tmp2;
    Object* check = FUN_1420af0d0(&tmp2, apArg3, &ind);
    if (check->m0 != 0)
    {
        unsigned int index = ind;
        if (index >= apArg1->m60)
        {
            apArg2->m0 = 0;
            return apArg2;
        }
        FUN_1422ccc20(&apArg1->m58, index);
        apArg2->m0 = 1;
        return apArg2;
    }
    FUN_14208b990(apArg1, apArg2, apArg3);
    return apArg2;
}
}   // namespace f4m_1422c0e20

// @f4 0x1422c0ec0
namespace f4m_1422c0ec0 {
namespace Scaleform {

typedef size_t UPInt;
typedef unsigned long UInt32;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH {
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    void* pHeap;
};

template <class ArrayDataType>
class ArrayBase {
public:
    UPInt GetSize() const { return Data.Size; }
    void RemoveAt(UPInt index);

    ArrayDataType Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {};

namespace GFx {
namespace AS3 {

class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

    bool Result;
};

class Multiname;

CheckResult GetVectorInd(const Multiname& prop_name, UInt32& ind);

class Object {
public:
    virtual ~Object();
    virtual CheckResult DeleteProperty(const Multiname& prop_name);

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
};

template <class T>
class VectorBase {
public:
    UInt32 GetSize() const { return static_cast<UInt32>(V.GetSize()); }

    CheckResult RemoveAt(UInt32 ind) {
        if (ind >= GetSize()) {
            return false;
        }
        V.RemoveAt(ind);
        return true;
    }

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    ArrayDH<T> V;
};

namespace Instances {
namespace fl {
class Object : public AS3::Object {};
} // namespace fl

namespace fl_vec {
class Vector_double : public fl::Object {
public:
    virtual CheckResult DeleteProperty(const Multiname& prop_name);

    VectorBase<double> V;
};

// src: PC_PDB_2019 0x1422c0ec0
CheckResult Vector_double::DeleteProperty(const Multiname& prop_name) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind)) {
        return V.RemoveAt(ind);
    }
    return fl::Object::DeleteProperty(prop_name);
}

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c0ec0

// @f4 0x1422c0f60
namespace f4m_1422c0f60 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorDH {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH {
    T* Data;
    uint32_t Size;
    uint32_t Pad;
    size_t Policy;
    void* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    ArrayData Data;

    void RemoveAt(size_t index);
};

namespace GFx {
namespace AS3 {

class Multiname;

class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

class Object {
public:
    virtual CheckResult DeleteProperty(const Multiname& prop_name);

    uint8_t Pad08[56];
};

template <class T>
class VectorBase {
public:
    uint8_t Pad00[24];
    ArrayBase<ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> > V;
};

namespace Instances {

namespace fl {

class Object : public AS3::Object {};

} // namespace fl

namespace fl_vec {

class Vector_int : public fl::Object {
public:
    virtual CheckResult DeleteProperty(const Multiname& prop_name);

    VectorBase<long> V;
};

// src: PC_PDB_2019 0x1422c0f60
CheckResult Vector_int::DeleteProperty(const Multiname& prop_name) {
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind >= V.V.Data.Size) {
            return false;
        }
        V.V.RemoveAt(ind);
        return true;
    }

    return AS3::Object::DeleteProperty(prop_name);
}

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c0f60
