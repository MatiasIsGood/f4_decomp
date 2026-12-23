// src/f4staging/f4blk_1421a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1421a5260
namespace f4m_1421a5260 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_142174ef0();

void FUN_1421a5260(void)
{
    FUN_142174ef0();
    return;
}
}   // namespace f4m_1421a5260

// @f4 0x1421a5390
namespace f4m_1421a5390 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_142175120();

void FUN_1421a5390(void)
{
    FUN_142175120();
    return;
}
}   // namespace f4m_1421a5390

// @f4 0x1421a53a0
namespace f4m_1421a53a0 {
int FUN_142192b60(void* self);
void FUN_1421a3ec0(void* self, void* unused, double value, double converted);

void FUN_1421a53a0(void* self, double value, double second)
{
    int result = FUN_142192b60(self);
    FUN_1421a3ec0(self, 0, second, (double)result);
}
}   // namespace f4m_1421a53a0

// @f4 0x1421a53e0
namespace f4m_1421a53e0 {
// src: PC_PDB_2019 0x1421a53e0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    static double YearFromTime(double time);

    void fullYearUTCGet(double& result);
};

void Date::fullYearUTCGet(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    result = isNaN ? TimeValue : YearFromTime(TimeValue);
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421a53e0

// @f4 0x1421a5430
#pragma push_macro("F4_DATE_DECL")
namespace f4m_1421a5430 {
#ifndef F4_DATE_DECL
#define F4_DATE_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Date
{
public:
    enum DateEntry { FirstDate = 0 };
    enum TimeEntry { FirstTime = 0 };
    void applyDateArg(DateEntry, double, double);
    void applyTimeArg(TimeEntry, double, double);
};
}}}}}
#endif

void FUN_1421a5430(Scaleform::GFx::AS3::Instances::fl::Date* self, void*, double value)
{
    self->applyDateArg(Scaleform::GFx::AS3::Instances::fl::Date::FirstDate, value, 0.0);
}
}   // namespace f4m_1421a5430
#pragma pop_macro("F4_DATE_DECL")

// @f4 0x1421a5560
namespace f4m_1421a5560 {
// src: PC_PDB_2019 0x1421a5560

namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    char pad[0x18];
    unsigned int RefCount;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;

    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

class Class;

template <class T>
class SPtr {
public:
    T* pObject;
};

class FlashUI {
public:
    enum OutputMessageType {
        Output_Warning = 2
    };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* msg) = 0;
};

class VM {
public:
    enum ErrorID {
        e_ClassNotFoundError = 1014
    };

    class Error {
    public:
        ErrorID ID;
        ASString Message;

        Error(ErrorID id, VM& vm);
    };

    char pad_00[0x20];
    FlashUI* pUI;

    FlashUI& GetUI() const { return *pUI; }
    void ThrowReferenceError(const Error& err) throw();
};

class Traits {
public:
    char pad_00[0x80];
    VM* pVM;

    VM& GetVM() const { return *pVM; }
};

namespace Instances {
namespace fl {

class GlobalObjectCPP {
public:
    char pad_00[0x28];
    Traits* pTraits;

    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return pTraits->GetVM(); }

    void getClassByAlias(SPtr<Class>&, const ASString&);
};

void GlobalObjectCPP::getClassByAlias(SPtr<Class>&, const ASString&)
{
    GetVM().GetUI().Output(FlashUI::Output_Warning, "The method instance::getClassByAlias() is not implemented\n");
    VM& vm = GetVM();
    vm.ThrowReferenceError(VM::Error((VM::ErrorID)0x3f6, vm));
}

} // namespace fl
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421a5560

// @f4 0x1421a5690
namespace f4m_1421a5690 {
// void Scaleform::GFx::AS3::Classes::fl::Error::getErrorMessage(Scaleform::GFx::ASString& result, long index)
// src: PC_PDB_2019 0x1421a5690
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    char pad[0x18];
    int RefCount;
};

class ASConstString
{
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
};

namespace AS3 {

class Value;

class VM
{
public:
    enum ErrorID { eNotImplementedYetError = 1001 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void FUN_1420d83f0(const Error& e) throw(); // VM::ThrowError (records the error in the VM; no C++ exception)
};

class Traits
{
public:
    char pad[0x80];
    VM* pVM;
};

class Class
{
public:
    char pad[0x28];
    Traits* pTraits;
    VM& GetVM() const { return *pTraits->pVM; }
};

namespace Classes { namespace fl {

class Error : public Class
{
public:
    void getErrorMessage(ASString& result, long index);
};

// src: PC_PDB_2019 0x1421a5690
void Error::getErrorMessage(ASString& result, long index)
{
    VM& vm = GetVM();
    vm.FUN_1420d83f0(VM::Error(VM::eNotImplementedYetError, vm));
}

}}}}}
}   // namespace f4m_1421a5690

// @f4 0x1421a5750
namespace f4m_1421a5750 {
namespace Scaleform {
namespace GFx {

class ASStringManager;

// src: RTTI and string node reference counting
struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
    unsigned HashFlags;

    void ReleaseNode();
};

// src: string assignment signature
class ASString {
public:
    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }

private:
    ASStringNode* pNode;
};

namespace AS3 {

class Object;
class VM;
class Value;
class VMAbcFile;

// src: trait virtual methods and superclass lookup
class Traits {
public:
    enum QNameFormat { qnfWithColons };

    virtual ~Traits();
    virtual void ForEachChild_GC() const;
    virtual void Finalize_GC();
    virtual unsigned GetFixedMemSize() const;
    virtual ASString GetName() const;
    virtual ASString GetQualifiedName(QNameFormat format) const;

    // Members preceding the VM and parent are unused here.
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    VM* pVM;
    VMAbcFile* pFile;
    const Traits* pParent;
};

extern "C" const Traits& FUN_1420a7400(const VM* vm, const Value& value);
extern "C" void FUN_1420c6890(Value* value);

// src: value layout and assignment and release signatures
class Value {
public:
    void Assign(const ASString& string) throw();

    void SetNull()
    {
        const unsigned long flags = Flags;
        if (static_cast<int>(flags & KindMask) > LastTrivialKind) {
            if (static_cast<unsigned char>(flags >> WeakRefShift) & 1)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }

        VU nullValue;
        nullValue.pObject = nullptr;
        Flags = (Flags & ~KindMask) | KindObject;
        value = nullValue;
    }

private:
    void ReleaseWeakRef();

    // src: value kind and weak reference flag encoding
    enum {
        KindMask = 0x1f,
        LastTrivialKind = 9,
        KindObject = 12,
        WeakRefShift = 9
    };

    union VU {
        Object* pObject;
        struct {
            const void* pCode;
            Object* pReceiver;
        } closure;
    };

    unsigned long Flags;
    uintptr_t Bonus;
    VU value;
};

namespace Instances {
namespace fl {

// src: global object layout and access to the instance traits
class GlobalObjectCPP {
public:
    void getQualifiedSuperclassName(Value& result, const Value& value);

private:
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    const Traits* pTraits;
};

// src: PC_PDB_2019 0x1421a5750
void GlobalObjectCPP::getQualifiedSuperclassName(Value& result, const Value& value)
{
    const VM* vm = pTraits->pVM;
    const Traits& traits = FUN_1420a7400(vm, value);
    const Traits* parent = traits.pParent;
    if (parent) {
        result.Assign(parent->GetQualifiedName(Traits::qnfWithColons));
        return;
    }
    result.SetNull();
}

}  // namespace fl
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1421a5750

// @f4 0x1421a57f0
namespace f4m_1421a57f0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    uint8_t unknown000[0x18];
    int32_t refCount;

    void ReleaseNode();
};

struct ASString
{
    ASStringNode* node;
};

}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

struct Wrapper
{
    uint8_t unknown000[0x10];
    Scaleform::GFx::ASStringNode* unknown010;
};

struct Source
{
    uint8_t unknown000[0x10];
    Wrapper* unknown010;
};

struct Holder
{
    uint8_t unknown000[0x80];
    Source* unknown080;
};

struct Error
{
    uint8_t unknown000[0x28];
    Holder* unknown028;
};

void FUN_1421a57f0(Error* object, Scaleform::GFx::ASString& text)
{
    Holder* holder = object->unknown028;
    Source* source = holder->unknown080;
    Wrapper* wrapper = source->unknown010;
    Scaleform::GFx::ASStringNode* replacement = wrapper->unknown010;
    ++replacement->refCount;
    Scaleform::GFx::ASStringNode* previous = text.node;
    if (--previous->refCount == 0)
        previous->ReleaseNode();
    text.node = replacement;
}

}}}}}
}   // namespace f4m_1421a57f0

// @f4 0x1421a5840
namespace f4m_1421a5840 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x2d0];
    Object4* m2d0; // +0x2d0
};

struct Object4
{
    uint8_t pad0[0x10];
    Object5* m10; // +0x10
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual int vf11(void*);
};

struct Object6
{
    int m0; // +0x0
};


void FUN_1421a5840(Object* apArg1, Object6* apArg2)
{
    apArg2->m0 = apArg1->m28->m80->m2d0->m10->vf11(apArg2);
}
}   // namespace f4m_1421a5840

// @f4 0x1421a5870
namespace f4m_1421a5870 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl {

class RegExp
{
public:
    void globalGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    bool global;
};

// src: STRING "global" (property getter of the ActionScript class RegExp)
void RegExp::globalGet(bool& result)
{
    result = global;
}

}
}
}
}
}
}   // namespace f4m_1421a5870

// @f4 0x1421a58a0
namespace f4m_1421a58a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1421751a0();

void FUN_1421a58a0(void)
{
    FUN_1421751a0();
    return;
}
}   // namespace f4m_1421a58a0

// @f4 0x1421a58b0
namespace f4m_1421a58b0 {
int FUN_142192b60(void* self);
void FUN_1421a40e0(void* self, void* unused, double value, double converted);

void FUN_1421a58b0(void* self, double value, double second)
{
    int result = FUN_142192b60(self);
    FUN_1421a40e0(self, 0, second, (double)result);
}
}   // namespace f4m_1421a58b0

// @f4 0x1421a58f0
namespace f4m_1421a58f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1421756a0();

void FUN_1421a58f0(void)
{
    FUN_1421756a0();
    return;
}
}   // namespace f4m_1421a58f0

// @f4 0x1421a5900
#pragma push_macro("F4_DATE_DECL")
namespace f4m_1421a5900 {
#ifndef F4_DATE_DECL
#define F4_DATE_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Date
{
public:
    enum DateEntry { FirstDate = 0 };
    enum TimeEntry { FirstTime = 0 };
    void applyDateArg(DateEntry, double, double);
    void applyTimeArg(TimeEntry, double, double);
};
}}}}}
#endif

void FUN_1421a5900(Scaleform::GFx::AS3::Instances::fl::Date* self, void*, double value)
{
    self->applyTimeArg(Scaleform::GFx::AS3::Instances::fl::Date::FirstTime, value, 0.0);
}
}   // namespace f4m_1421a5900
#pragma pop_macro("F4_DATE_DECL")

// @f4 0x1421a5910
namespace f4m_1421a5910 {
struct Record_1421a5910
{
    unsigned char unknown[0x60];
    unsigned char value;
};

void FUN_1421a5910(const Record_1421a5910* self, unsigned char* result)
{
    *result = self->value & 1;
}
}   // namespace f4m_1421a5910

// @f4 0x1421a5930
namespace f4m_1421a5930 {
// src: PC_PDB_2019 0x1421a5930 (function name, class names)
// src: PDB 1.10.155 (parameter names, StringType values, the day and month name tables)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl
                {
                    extern const char* DAT_143868538[7];    // Date::DayNames (src: PDB 1.10.155)
                    extern const char* DAT_143868ab0[12];   // Date::MonthNames (src: PDB 1.10.155)

                    // src: PDB 1.10.155 (Parser, StringType, interpretDateString)
                    class Date
                    {
                    public:
                        class Parser
                        {
                        public:
                            enum StringType
                            {
                                String_Invalid = 0,
                                String_Month = 1,
                                String_WeekDay = 2,
                                String_GMT = 3,
                                String_UTC = 4,
                                String_AM = 5,
                                String_PM = 6
                            };

                        private:
                            static StringType interpretDateString(const char* str, __int64 length, int* index);
                        };
                    };

                    Date::Parser::StringType Date::Parser::interpretDateString(const char* str, __int64 length, int* index)
                    {
                        // "AM" and "PM"
                        if (length == 2)
                        {
                            if (str[1] == 'M')
                            {
                                if (str[0] == 'A')
                                {
                                    return String_AM;
                                }
                                if (str[0] == 'P')
                                {
                                    return String_PM;
                                }
                            }
                        }

                        // every other word is three letters long
                        if (length != 3)
                        {
                            return String_Invalid;
                        }
                        if (!memcmp(str, "GMT", 3))
                        {
                            return String_GMT;
                        }
                        if (!memcmp(str, "UTC", 3))
                        {
                            return String_UTC;
                        }

                        int i;
                        for (i = 0; i < 7; i++)
                        {
                            if (!memcmp(str, DAT_143868538[i], 3))
                            {
                                *index = i;
                                return String_WeekDay;
                            }
                        }
                        for (i = 0; i < 12; i++)
                        {
                            if (!memcmp(str, DAT_143868ab0[i], 3))
                            {
                                *index = i;
                                return String_Month;
                            }
                        }
                        return String_Invalid;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421a5930

// @f4 0x1421a5a60
namespace f4m_1421a5a60 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

// The bits of a floating point number.
inline uint64_t BitsOf(double number)
{
    union
    {
        double asDouble;
        uint64_t asBits;
    };
    asDouble = number;
    return asBits;
}
const uint64_t ExponentMask = 0x7FF0000000000000ui64;
const uint64_t FractionMask = 0x000FFFFFFFFFFFFFui64;

namespace Instances {
namespace fl {

class GlobalObjectCPP
{
public:
    void isFinite(bool& result, double value);
};

// src: STRING "isFinite" (method of the ActionScript class GlobalObjectCPP)
void GlobalObjectCPP::isFinite(bool& result, double value)
{
    result = (BitsOf(value) & ExponentMask) != ExponentMask;
}

}
}
}
}
}
}   // namespace f4m_1421a5a60

// @f4 0x1421a5a90
namespace f4m_1421a5a90 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

// True when the bits of a number stand for "not a number".
inline bool IsNaN(double number)
{
    union
    {
        double asDouble;
        uint64_t asBits;
    };
    asDouble = number;
    return (asBits & 0x7FF0000000000000ui64) == 0x7FF0000000000000ui64 && (asBits & 0x000FFFFFFFFFFFFFui64) != 0;
}

namespace Instances {
namespace fl {

class GlobalObjectCPP
{
public:
    void isNaN(bool& result, double value);
};

// src: STRING "isNaN" (method of the ActionScript class GlobalObjectCPP)
void GlobalObjectCPP::isNaN(bool& result, double value)
{
    result = IsNaN(value);
}

}
}
}
}
}
}   // namespace f4m_1421a5a90

// @f4 0x1421a5d00
namespace f4m_1421a5d00 {
struct Record_1421a5d00
{
    unsigned char unknown[0x5c];
    unsigned value;
};

void FUN_1421a5d00(const Record_1421a5d00* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_1421a5d00

// @f4 0x1421a5d10
namespace f4m_1421a5d10 {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl {

class RegExp
{
public:
    void lastIndexSet(const Value& result, SInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    uint32_t unk58;
    SInt32 lastIndex;
};

// src: STRING "lastIndex" (property setter of the ActionScript class RegExp)
void RegExp::lastIndexSet(const Value&, SInt32 value)
{
    lastIndex = value;
}

}
}
}
}
}
}   // namespace f4m_1421a5d10

// @f4 0x1421a5d20
namespace f4m_1421a5d20 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo {
    void* Method;
    void* Name;
    void* NamespaceName;
    void* Unk18;
    uint64_t Packed;
    unsigned GetArgNum() const
    {
        unsigned n = (unsigned)((Packed >> 9) & 0xfff);
        if (n == 0xfff)
            n = (unsigned)((Packed >> 6) & 7);
        return n;
    }
};

class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kThunk, k6, k7, k8, kNamespace };
    union VU {
        int32_t VInt;
        uint32_t VUInt;
        const ThunkInfo* pThunk;
        struct { void* _1; void* _2; } VS;
    };

    Value(const ThunkInfo& t) : Flags(5), Bonus(0)
    {
        value.pThunk = &t;
    }
    ~Value() { Release(); }

    void SetUInt32(uint32_t v)
    {
        Release();
        Flags = (Flags & ~0x1fu) | 3u;
        VU tmp;
        tmp.VUInt = v;
        value = tmp;
    }

    signed char GetKind() const { return (signed char)(Flags & 0x1f); }
    static bool IsWeakRef(unsigned long f) { return ((f >> 9) & 1) != 0; }
    void Release()
    {
        const unsigned long f = Flags;
        if ((KindType)(f & 0x1f) > kNamespace) {
            if (IsWeakRef(f))
                ReleaseWeakRef();
            else
                FUN_1420c6890();
        }
    }

    unsigned long Flags;
    void* Bonus;
    VU value;

private:
    void ReleaseWeakRef() throw();
    void FUN_1420c6890() throw();
};

namespace Instances {

class ThunkFunction {
public:
    void length(Value& result, unsigned argc, const Value* argv);
    char pad[0x48];
    const ThunkInfo& Thunk;
};

// src: PC_PDB_2019 0x1421a5d20
void ThunkFunction::length(Value& result, unsigned argc, const Value* argv)
{
    Value v(Thunk);
    result.SetUInt32(Thunk.GetArgNum());
}

} } } }
}   // namespace f4m_1421a5d20

// @f4 0x1421a5df0
namespace f4m_1421a5df0 {
// src: PC_PDB_2019 0x1421a5df0
// Scaleform::GFx::AS3::Instances::fl::Array::lengthGet(unsigned long& result)
// The element count is the 32-bit value at offset 0x40 of the object.

void FUN_1421a5df0(char* self, unsigned long& result)
{
    result = *reinterpret_cast<unsigned long*>(self + 0x40);
}
}   // namespace f4m_1421a5df0

// @f4 0x1421a5e00
namespace f4m_1421a5e00 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual int vf22(void*);
};

struct Object2
{
    int m0; // +0x0
};


void FUN_1421a5e00(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf22(apArg2);
}
}   // namespace f4m_1421a5e00

// @f4 0x1421a5e20
namespace f4m_1421a5e20 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421a5e20
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
};
class StringDataPtr
{
protected:
    const char* pStr;
    UPInt       Size;
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
                  class AltHashF = HashF,
                  int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
template<class C>
class ASStringNodeHashFunc
{
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
namespace Abc
{
    enum NamespaceKind
    {
        NS_Undefined = -1,
        NS_Public,
        NS_Protected,
        NS_StaticProtected,
        NS_Private,
        NS_Explicit,
        NS_PackageInternal
    };
    typedef SInt32 SInd;
    class MiInd
    {
    public:
        explicit MiInd(SInd ind = -1) : Ind(ind) {}
    public:
        SInd Get() const
        {
            return Ind;
        }
    private:
        SInd    Ind;
    };
    class MbiInd
    {
    };
}
}}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class GlobalObject;
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
struct ThunkInfo
{
};
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    void SetUInt32(UInt32 v)
    {
        Release();
        SetKind(kUInt);
        value = v;
    }
public:
    Object* GetClosure() const
    {
        return value.VS._2.VObj;
    }
    inline
    const Traits& GetTraits() const
    {
        return value.GetTraits();
    }
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
    Abc::MiInd GetMethodInfoInd() const
    {
        return Abc::MiInd(static_cast<SInt32>(value));
    }
public:
    static bool IsMethodInd(const KindType k) { return k == kMethodInd; }
    bool IsMethodInd() const { return IsMethodInd(GetKind()); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void ReleaseInternal();
    void ReleaseWeakRef();
    inline
    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
private:
    inline
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC() ;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class NamespaceInfo
{
private:
    NamespaceKind   Kind;
    StringDataPtr   NameURI;
};
class NamespaceSetInfo
{
};
enum MultinameKindBits
{
    MN_NS_Mask      = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime   = 0x01,
    MN_NS_Multi     = 0x02,
    MN_NameLate     = 0x04,
    MN_Attr         = 0x08
};
class Multiname
{
};
class StringView
{
};
class ConstPool : public NewOverrideBase<StatMV_VM_AbcConstPool_Mem>
{
public:
    typedef ArrayLH_POD<SInt32, StatMV_VM_AbcConstPool_Mem> IntType;
    typedef ArrayLH_POD<UInt32, StatMV_VM_AbcConstPool_Mem> UIntType;
    typedef ArrayLH<Multiname, StatMV_VM_AbcConstPool_Mem> MultinamesType;
    typedef ArrayLH<StringView, StatMV_VM_AbcConstPool_Mem> StringsType;
    typedef ArrayLH<NamespaceInfo, StatMV_VM_AbcConstPool_Mem> NamespaceType;
    typedef ArrayLH_POD<NamespaceSetInfo, StatMV_VM_AbcConstPool_Mem> NamespaceSetType;
private:
    UInt32              DoubleCount;
    const UInt8*        Doubles;
    IntType             ConstInt;
    UIntType            ConstUInt;
    StringsType         ConstStr;
    NamespaceType       ConstNamespace;
    NamespaceSetType    const_ns_set;
    MultinamesType      const_multiname;
    const NamespaceInfo any_namespace;
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
    class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodBodyInfo;
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    UPInt GetParamCount() const
    {
        return ParamTypes.GetSize();
    }
public:
    UInt8                   Flags;
    SInd                    RetTypeInd;
    SInd                    MethodBodyInfoInd;
    ArrayLH_POD<unsigned, StatMV_VM_AbcFile_Mem>   ParamTypes;
};
class MethodTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    const MethodInfo& Get(Abc::MiInd ind) const
    {
        return *Info[ind.Get()];
    }
private:
    ArrayLH_POD<MethodInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class TraitInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class TraitTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
class Instance : public HasCode
{
};
class StaticInfo : public HasCode
{
};
class ClassInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class ClassTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class MethodBodyTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class File : public NewOverrideBase<StatMV_VM_AbcFile_Mem>, public RefCountImpl
{
public:
    const MethodTable& GetMethods() const
    {
        return Methods;
    }
private:
    UInt32          DataSize;
    String          Source;
    UInt16          MinorVersion;
    ConstPool       Const_Pool;
    MethodTable     Methods;
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class NamespaceSet : public GASRefCountBase
{
};
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
public:
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
private:
    SPtr<Traits>    pTraits;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
};
namespace Instances
{
    namespace fl
    {
        class GlobalObjectScript;
    }
}
class Traits : public GASRefCountBase, public Slots
{
public:
    virtual bool IsGlobal() const;
public:
    enum QNameFormat { qnfWithColons, qnfWithDot };
    virtual ASString GetName() const = 0;
    virtual ASString GetQualifiedName(QNameFormat f = qnfWithColons) const = 0;
public:
    virtual unsigned GetFixedMemSize() const;
public:
    virtual VMAbcFile* GetFilePtr() const;
private:
    enum {
        ArrayLikeOffset = 0,
        ObjectTypeOffset = 1,
        IsInterfaceOffset = 2,
        HasTailOffset = 3,
        IsAbcObjectOffset = 4,
        IsClassOffset = 5,
        IsFinalOffset = 6,
        TmpBitOffset = 7,
    };
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class MethodInd : public CTraits
    {
    public:
        static void lengthGet(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
public:
    typedef Value ValueType;
};
class ValueStack : public VSBase
{
};
class VRFBase
{
};
class ValueRegisterFile : public VRFBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
template<class C, int SID = Stat_Default_Mem>
class AbcMultinameHash
{
};
class VMFile : public GASRefCountBase
{
private:
    typedef HashLH<Abc::MbiInd, SPtr<InstanceTraits::Traits>, FixedSizeHash<Abc::MbiInd>, StatMV_VM_VMAbcFile_Mem> TActivationTraitsCache;
    typedef HashSetUncachedLH<Ptr<ASStringNode>, ASStringNodePtrHashFunc, ASStringNodePtrHashFunc, StatMV_VM_VMAbcFile_Mem> TASStringNodeSet;
    VM& VMRef;
    SPtr<VMAppDomain> AppDomain;
    AbcMultinameHash<SPtr<Instances::fl::Namespace>, StatMV_VM_VMAbcFile_Mem> IntNamespaces;
    ArrayLH<SPtr<NamespaceSet>, StatMV_VM_VMAbcFile_Mem> IntNamespaceSets;
    ArrayLH<SPtr<ASStringNode>, StatMV_VM_VMAbcFile_Mem> IntStrings;
    TActivationTraitsCache ActivationTraitsCache;
    ArrayLH<SPtr<ClassTraits::Traits>, StatMV_VM_VMAbcFile_Mem> LoadedClasses;
    TASStringNodeSet ASStringNodeSet;
};
class VMAbcFile : public VMFile
{
public:
    const Abc::MethodTable&     GetMethods() const    { return File->GetMethods(); }
private:
    Ptr<Abc::File>  File;
};
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class GlobalObject : public Instances::fl::Object
    {
    };
    struct ConstStringKey
    {
    };
    class ConstStringHashFn
    {
    };
}}
namespace InstanceTraits { namespace fl
{
    class GlobalObject : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    void MethodInd::lengthGet(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned , const Value* )
    {
        (ti);(vm);
        const Abc::MiInd ind(_this.GetMethodInfoInd());
        const AS3::Traits& tr = (_this.IsMethodInd() ? _this.GetTraits() : _this.GetClosure()->GetTraits());
        if (tr.GetFilePtr() == 0)
            return;
        const VMAbcFile& file = *tr.GetFilePtr();
        const Abc::MethodInfo& mi = file.GetMethods().Get(ind);
        result.SetUInt32(static_cast<UInt32>(mi.GetParamCount()));
    }
}
}}}
}   // namespace f4m_1421a5e20

// @f4 0x1421a5ed0
namespace f4m_1421a5ed0 {
extern "C" void FUN_1420c6890(void*);
extern "C" void FUN_1420c6b30(void*);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct Blob {
    unsigned char pad[0x20];
    uint64_t length;
};

union VU {
    const Blob* blob;
    uint32_t i;
    unsigned char raw[16];
    struct { uint32_t v; unsigned char rest[12]; } s;
};

struct Value {
    union {
        unsigned long Flags;
        struct {
            unsigned long Type : 5;
            unsigned long Padding : 4;
            unsigned long Weak : 1;
            unsigned long Other : 22;
        } bits;
    };
    unsigned char Extra[8];
    VU value;
};

struct ThunkInfo {
    unsigned char pad[48];
};

struct VM {
    unsigned char pad[720];
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;

void FUN_1421a5ed0(const ThunkInfo& ti, VM& vm, const Value& self, Value& result,
                   unsigned int formal, const Value* args)
{
    uint64_t bits = self.value.blob->length;
    unsigned int n = (unsigned int)((bits >> 9) & 0xfff);
    if (n == 0xfff)
        n = (unsigned int)((bits >> 6) & 7);

    unsigned int flags = result.Flags;
    if ((int)(flags & 0x1fu) > 9) {
        if ((unsigned char)(flags >> 9) & 1u)
            FUN_1420c6b30(&result);
        else
            FUN_1420c6890(&result);
    }
    result.Flags &= ~0x1fu;
    result.Flags |= 3u;

    VU tmp;
    tmp.s.v = n;
    result.value = tmp;
}
}   // namespace f4m_1421a5ed0

// @f4 0x1421a5f50
namespace f4m_1421a5f50 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421a5f50
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
};
class StringDataPtr
{
protected:
    const char* pStr;
    UPInt       Size;
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
                  class AltHashF = HashF,
                  int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
template<class C>
class ASStringNodeHashFunc
{
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
namespace Abc
{
    enum NamespaceKind
    {
        NS_Undefined = -1,
        NS_Public,
        NS_Protected,
        NS_StaticProtected,
        NS_Private,
        NS_Explicit,
        NS_PackageInternal
    };
    typedef SInt32 SInd;
    class MiInd
    {
    public:
        explicit MiInd(SInd ind = -1) : Ind(ind) {}
    public:
        SInd Get() const
        {
            return Ind;
        }
    private:
        SInd    Ind;
    };
    class MbiInd
    {
    };
}
}}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class GlobalObject;
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
struct ThunkInfo
{
};
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    void SetUInt32(UInt32 v)
    {
        Release();
        SetKind(kUInt);
        value = v;
    }
public:
    Object* GetClosure() const
    {
        return value.VS._2.VObj;
    }
    inline
    const Traits& GetTraits() const
    {
        return value.GetTraits();
    }
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
    Abc::MiInd GetMethodInfoInd() const
    {
        return Abc::MiInd(static_cast<SInt32>(value));
    }
    SInt32 GetVTableInd() const
    {
        return value;
    }
public:
    static bool IsVTableInd(const KindType k) { return k == kVTableInd; }
    bool IsVTableInd() const { return IsVTableInd(GetKind()); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void ReleaseInternal();
    void ReleaseWeakRef();
    inline
    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
private:
    inline
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(SPInt ind)
    : Index(ind)
    {
    }
public:
    UInt32 Get() const
    {
        return static_cast<UInt32>(Index);
    }
protected:
    SPInt Index;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC() ;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class NamespaceInfo
{
private:
    NamespaceKind   Kind;
    StringDataPtr   NameURI;
};
class NamespaceSetInfo
{
};
enum MultinameKindBits
{
    MN_NS_Mask      = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime   = 0x01,
    MN_NS_Multi     = 0x02,
    MN_NameLate     = 0x04,
    MN_Attr         = 0x08
};
class Multiname
{
};
class StringView
{
};
class ConstPool : public NewOverrideBase<StatMV_VM_AbcConstPool_Mem>
{
public:
    typedef ArrayLH_POD<SInt32, StatMV_VM_AbcConstPool_Mem> IntType;
    typedef ArrayLH_POD<UInt32, StatMV_VM_AbcConstPool_Mem> UIntType;
    typedef ArrayLH<Multiname, StatMV_VM_AbcConstPool_Mem> MultinamesType;
    typedef ArrayLH<StringView, StatMV_VM_AbcConstPool_Mem> StringsType;
    typedef ArrayLH<NamespaceInfo, StatMV_VM_AbcConstPool_Mem> NamespaceType;
    typedef ArrayLH_POD<NamespaceSetInfo, StatMV_VM_AbcConstPool_Mem> NamespaceSetType;
private:
    UInt32              DoubleCount;
    const UInt8*        Doubles;
    IntType             ConstInt;
    UIntType            ConstUInt;
    StringsType         ConstStr;
    NamespaceType       ConstNamespace;
    NamespaceSetType    const_ns_set;
    MultinamesType      const_multiname;
    const NamespaceInfo any_namespace;
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
    class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodBodyInfo;
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    UPInt GetParamCount() const
    {
        return ParamTypes.GetSize();
    }
public:
    UInt8                   Flags;
    SInd                    RetTypeInd;
    SInd                    MethodBodyInfoInd;
    ArrayLH_POD<unsigned, StatMV_VM_AbcFile_Mem>   ParamTypes;
};
class MethodTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    const MethodInfo& Get(Abc::MiInd ind) const
    {
        return *Info[ind.Get()];
    }
private:
    ArrayLH_POD<MethodInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class TraitInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class TraitTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
class Instance : public HasCode
{
};
class StaticInfo : public HasCode
{
};
class ClassInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class ClassTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class MethodBodyTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class File : public NewOverrideBase<StatMV_VM_AbcFile_Mem>, public RefCountImpl
{
public:
    const MethodTable& GetMethods() const
    {
        return Methods;
    }
private:
    UInt32          DataSize;
    String          Source;
    UInt16          MinorVersion;
    ConstPool       Const_Pool;
    MethodTable     Methods;
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable;
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class NamespaceSet : public GASRefCountBase
{
};
class Object : public GASRefCountBase
{
public:
    Traits& GetTraits()
    {
        return *pTraits;
    }
private:
    SPtr<Traits>    pTraits;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
};
namespace Instances
{
    namespace fl
    {
        class GlobalObjectScript;
    }
}
class Traits : public GASRefCountBase, public Slots
{
public:
    virtual bool IsGlobal() const;
public:
    enum QNameFormat { qnfWithColons, qnfWithDot };
    virtual ASString GetName() const = 0;
    virtual ASString GetQualifiedName(QNameFormat f = qnfWithColons) const = 0;
public:
    virtual unsigned GetFixedMemSize() const;
public:
    VTable& GetVT() const;
    virtual VMAbcFile* GetFilePtr() const;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class VTableInd : public CTraits
    {
    public:
        static void lengthGet(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
};
class ValueStack : public VSBase
{
};
class VRFBase
{
};
class ValueRegisterFile : public VRFBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
template<class C, int SID = Stat_Default_Mem>
class AbcMultinameHash
{
};
class VMFile : public GASRefCountBase
{
private:
    typedef HashLH<Abc::MbiInd, SPtr<InstanceTraits::Traits>, FixedSizeHash<Abc::MbiInd>, StatMV_VM_VMAbcFile_Mem> TActivationTraitsCache;
    typedef HashSetUncachedLH<Ptr<ASStringNode>, ASStringNodePtrHashFunc, ASStringNodePtrHashFunc, StatMV_VM_VMAbcFile_Mem> TASStringNodeSet;
    VM& VMRef;
    SPtr<VMAppDomain> AppDomain;
    AbcMultinameHash<SPtr<Instances::fl::Namespace>, StatMV_VM_VMAbcFile_Mem> IntNamespaces;
    ArrayLH<SPtr<NamespaceSet>, StatMV_VM_VMAbcFile_Mem> IntNamespaceSets;
    ArrayLH<SPtr<ASStringNode>, StatMV_VM_VMAbcFile_Mem> IntStrings;
    TActivationTraitsCache ActivationTraitsCache;
    ArrayLH<SPtr<ClassTraits::Traits>, StatMV_VM_VMAbcFile_Mem> LoadedClasses;
    TASStringNodeSet ASStringNodeSet;
};
class VMAbcFile : public VMFile
{
public:
    const Abc::MethodTable&     GetMethods() const    { return File->GetMethods(); }
private:
    Ptr<Abc::File>  File;
};
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable : public NewOverrideBase<StatMV_VM_VTable_Mem>
{
public:
    const Value& GetRaw(AbsoluteIndex ind) const
    {
        return VTMethods[ind.Get()];
    }
private:
    typedef ArrayLH<Value, StatMV_VM_VTable_Mem>    MethodsT;
    Traits*         pTraits;
    MethodsT        VTMethods;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class GlobalObject : public Instances::fl::Object
    {
    };
    struct ConstStringKey
    {
    };
    class ConstStringHashFn
    {
    };
}}
namespace InstanceTraits { namespace fl
{
    class GlobalObject : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    void VTableInd::lengthGet(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned , const Value* )
    {
        (ti);(vm);
        const SInt32 vt_ind = _this.GetVTableInd();
        const AS3::Traits& tr = (_this.IsVTableInd() ? _this.GetTraits() : _this.GetClosure()->GetTraits());
        const Value& real_value = tr.GetVT().GetRaw(AbsoluteIndex(vt_ind));
        const Abc::MiInd method_ind(real_value.GetMethodInfoInd());
        if (tr.GetFilePtr() == 0)
            return;
        const VMAbcFile& file = *tr.GetFilePtr();
        const Abc::MethodInfo& mi = file.GetMethods().Get(method_ind);
        result.SetUInt32(static_cast<UInt32>(mi.GetParamCount()));
    }
}
}}}
}   // namespace f4m_1421a5f50
