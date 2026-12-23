// src/f4staging/f4blk_1413e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>
#include <cstdlib>

// @f4 0x1413e30c0
namespace f4m_1413e30c0 {
extern uint8_t DAT_145ade770;

// Reference-counted description of a script object type.
struct ObjectType
{
    virtual ~ObjectType();
    long references;
};

inline void ReleaseObjectType(ObjectType* type)
{
    if (type && _InterlockedDecrement(&type->references) == 0)
        delete type;
}

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kObject = 1
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    ScriptType() : encoding(0) {}
    ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other) { encoding = other.encoding; return *this; }
};

struct VirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual bool FindObjectType(const void* name, ObjectType*& type);
};

struct TypeInfo
{
    ScriptType type;
    uint64_t extra;
};

ScriptType FUN_1426fcb40(ObjectType*& type, bool constant);
void FUN_1426ef120(TypeInfo* info, const void* source);

TypeInfo* FUN_1413e30c0(TypeInfo* out, const void* source, VirtualMachine* machine)
{
    ObjectType* type = 0;
    ScriptType result = machine->FindObjectType(&DAT_145ade770, type) ? FUN_1426fcb40(type, false) : ScriptType(ScriptType::kObject);
    ReleaseObjectType(type);
    out->type = result;
    out->extra = 0;
    FUN_1426ef120(out, source);
    return out;
}
}   // namespace f4m_1413e30c0

// @f4 0x1413e3160
namespace f4m_1413e3160 {
void FUN_1413dea00(void* apThis);

void* FUN_1413e3160(void* apThis)
{
	FUN_1413dea00(apThis);
	return apThis;
}
}   // namespace f4m_1413e3160

// @f4 0x1413e3180
namespace f4m_1413e3180 {
void FUN_1426ef310(void*, void*);

void* FUN_1413e3180(void* apArg1, void* apArg2)
{
    FUN_1426ef310(apArg2, apArg1);
    return apArg1;
}
}   // namespace f4m_1413e3180

// @f4 0x1413e31a0
namespace f4m_1413e31a0 {
char* FUN_1426ec110(char*);
extern char* DAT_14671e578;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_1413e31a0(char* arg0)
{
    char* value1 = DAT_14671e578;
    char* value2 = *reinterpret_cast<char**>(value1);
    char* result3 = (*reinterpret_cast<char* (***)(char*)>(value1))[6](value1);
    char* result4 = FUN_1426ec110(arg0);
    bool value5 = result4 != result3;
    return value5;
}
}   // namespace f4m_1413e31a0

// @f4 0x1413e31e0
namespace f4m_1413e31e0 {
struct BSStringPool {
    struct Entry; // src: PDB 1.10.155
};

struct BSStringT_char_1024 { // src: PDB 1.10.155
    char buffer[1024];
    char* pString;
    unsigned int sLen;
    unsigned int sMaxLen;
};

struct CachedErrorMessageImpl_lambda_65ce { // src: PDB 1.10.155
    void* vtable;
    BSStringPool::Entry** Functor; // src: PDB 1.10.155 (offset 0x8, double pointer)
    BSFixedString sCachedValue; // src: PDB 1.10.155 (offset 0x10)
};

// Callee declarations
extern "C" void FUN_141b41d40(BSFixedString* dest, const void* src);
extern "C" void FUN_141b41e70(BSFixedString* dest, const char* src);
extern "C" void FUN_141b41ed0(BSFixedString* dest, const BSFixedString* src);
extern "C" BSStringPool::Entry* FUN_141b41fe0(BSStringPool::Entry* str);
extern "C" void FUN_140550b00(BSStringT_char_1024* dest, const char* format, BSStringPool::Entry* arg);
extern "C" __int64 FUN_142936bcc(void (*func)(void));
extern "C" void FUN_142b57d10(void);

// Globals (from DECLS.txt)
extern const unsigned char DAT_142c4bb83[];
extern unsigned __int64 DAT_1458d4170;
extern unsigned int DAT_1458d4178;

// FUN_1413e31e0: GetErrorMsg // src: PDB 1.10.155
void FUN_1413e31e0(CachedErrorMessageImpl_lambda_65ce* self, BSFixedString* arMessage) {
    const char* pString = (char*)&DAT_142c4bb83;

    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1u;
        FUN_141b41d40((BSFixedString*)&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }

    if (self->sCachedValue.pData == (void*)DAT_1458d4170) {
        BSStringT_char_1024 v6;
        v6.pString = nullptr;
        v6.sLen = 0u;

        BSStringPool::Entry* pTypeName = *self->Functor;
        BSStringPool::Entry* v5 = FUN_141b41fe0(pTypeName);
        FUN_140550b00(&v6, "\"%s\" is not a valid stat, registration ignored", v5);

        if (v6.pString != nullptr)
            pString = v6.pString;

        FUN_141b41e70(&self->sCachedValue, pString);
    }

    FUN_141b41ed0(arMessage, &self->sCachedValue);
}
}   // namespace f4m_1413e31e0

// @f4 0x1413e32b0
namespace f4m_1413e32b0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_1413d6c30(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1413e32b0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_1413d6c30(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1413e32b0

// @f4 0x1413e3330
namespace f4m_1413e3330 {
struct FixedString
{
    const void* entry;
};

struct ErrorSource;
struct CachedErrorMessage
{
    const void* dispatch;
    ErrorSource* source;
    FixedString message;
};

extern uint32_t DAT_1458d4178;
extern FixedString DAT_1458d4170;
extern void DAT_142b57d10();

void FUN_141b41d40(FixedString* destination, const char* text);
int FUN_142936bcc(void (*cleanup)());
void FUN_1413d9800(ErrorSource* source, FixedString* message);
FixedString* FUN_141b41ed0(FixedString* destination, const FixedString* source);

FixedString* FUN_1413e3330(CachedErrorMessage* error, FixedString* result)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        FUN_142936bcc(DAT_142b57d10);
    }

    if (error->message.entry == DAT_1458d4170.entry)
        FUN_1413d9800(error->source, &error->message);
    return FUN_141b41ed0(result, &error->message);
}
}   // namespace f4m_1413e3330

// @f4 0x1413e35a0
namespace f4m_1413e35a0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e35a0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e35a0

// @f4 0x1413e35b0
namespace f4m_1413e35b0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e35b0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e35b0

// @f4 0x1413e35c0
namespace f4m_1413e35c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e35c0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e35c0

// @f4 0x1413e35d0
namespace f4m_1413e35d0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e35d0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e35d0

// @f4 0x1413e35e0
namespace f4m_1413e35e0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e35e0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e35e0

// @f4 0x1413e35f0
namespace f4m_1413e35f0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e35f0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e35f0

// @f4 0x1413e3600
namespace f4m_1413e3600 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e3600(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e3600

// @f4 0x1413e3610
namespace f4m_1413e3610 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e3610(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e3610

// @f4 0x1413e3620
namespace f4m_1413e3620 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e3620(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e3620

// @f4 0x1413e3630
namespace f4m_1413e3630 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e3630(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e3630

// @f4 0x1413e3640
namespace f4m_1413e3640 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e3640(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e3640

// @f4 0x1413e3650
namespace f4m_1413e3650 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e3650(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e3650

// @f4 0x1413e3660
namespace f4m_1413e3660 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e3660(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e3660

// @f4 0x1413e3670
namespace f4m_1413e3670 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e3670(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e3670

// @f4 0x1413e3680
namespace f4m_1413e3680 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e3680(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e3680

// @f4 0x1413e3690
namespace f4m_1413e3690 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e3690(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e3690

// @f4 0x1413e36a0
namespace f4m_1413e36a0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e36a0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e36a0

// @f4 0x1413e36b0
namespace f4m_1413e36b0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e36b0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e36b0

// @f4 0x1413e36c0
namespace f4m_1413e36c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e36c0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e36c0

// @f4 0x1413e36d0
namespace f4m_1413e36d0 {
bool FUN_1413e36d0(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<void *const *>(bytes + 0x50) != nullptr;
}
}   // namespace f4m_1413e36d0

// @f4 0x1413e36e0
namespace f4m_1413e36e0 {
class TESFile {
public:
    bool FUN_1413e36e0();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413e36e0()
{
    return handle != 0;
}
}   // namespace f4m_1413e36e0

// @f4 0x1413e36f0
namespace f4m_1413e36f0 {
class TESFile {
public:
    bool FUN_1413e36f0();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413e36f0()
{
    return handle != 0;
}
}   // namespace f4m_1413e36f0

// @f4 0x1413e3700
namespace f4m_1413e3700 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e3700(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e3700

// @f4 0x1413e3710
namespace f4m_1413e3710 {
class TESFile {
public:
    bool FUN_1413e3710();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413e3710()
{
    return handle != 0;
}
}   // namespace f4m_1413e3710

// @f4 0x1413e3720
namespace f4m_1413e3720 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e3720(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e3720

// @f4 0x1413e3730
namespace f4m_1413e3730 {
namespace BSScript
{
class IComplexType;
class Object;
class Struct;
class Array;

class TypeInfo
{
public:
    enum RawType : unsigned int {
        kNone, kObject, kString, kInt, kFloat, kBool, kVar, kStruct,
        kObjectArray = 11, kStructArray = 17, kArrayEnd
    };

    RawType GetRawType() const;
    bool IsArray() const
    {
        return (rawType >= kObjectArray && rawType <= kStructArray) ||
               (rawType >= kArrayEnd && (bits & 1) != 0);
    }

private:
    union {
        RawType rawType;
        uintptr_t bits;
        IComplexType* complexType;
    };
};

class Variable
{
public:
    bool IsNone() const;

private:
    TypeInfo type;
    union {
        void* pointer;
        Object* object;
        Struct* structure;
        Variable* variable;
        Array* array;
    } value;
};

// src: PC_PDB_2019 0x1413e3730
bool Variable::IsNone() const
{
    const TypeInfo::RawType rawType = type.GetRawType();
    return rawType == TypeInfo::kNone ||
           ((type.IsArray() || rawType == TypeInfo::kObject ||
             rawType == TypeInfo::kVar || rawType == TypeInfo::kStruct) && !value.pointer);
}
}
}   // namespace f4m_1413e3730

// @f4 0x1413e37b0
namespace f4m_1413e37b0 {
namespace BSScript {
class Object;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_1413e1990(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::Object, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413e1990(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BSScript::Object, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413e37b0

// @f4 0x1413e3810
namespace f4m_1413e3810 {
namespace BSScript {
class Object;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_1413e2b40(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::Object, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413e2b40(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BSScript::Object, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413e3810

// @f4 0x1413e3870
namespace f4m_1413e3870 {
struct BSFixedString {
    uint64_t field_00;
};

struct NativeFunctionOwner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* handler;
};

struct ArgumentBlock {
    void* object;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t count;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern void DAT_142b57d10();

void FUN_141b41d40(BSFixedString* name, const char* text);
void FUN_142936bcc(void (*function)());
int32_t FUN_142704000(void* object, ArgumentBlock* block);
void* FUN_142704060(void* object, ArgumentBlock* block, int32_t zero, int32_t value);
void* FUN_1426ef030(void* object);
uint64_t FUN_1413e1820(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t FUN_1413e3870(NativeFunctionOwner* owner, void* first, void* second, int32_t flag, void* last, ArgumentBlock* block)
{
    int32_t value = FUN_142704000(block->object, block);
    BSFixedString* name;
    if (block->count > 0) {
        name = static_cast<BSFixedString*>(FUN_1426ef030(FUN_142704060(block->object, block, 0, value)));
    } else {
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, "");
            FUN_142936bcc(DAT_142b57d10);
        }
        name = &DAT_1458d4170;
    }
    return FUN_1413e1820(first, owner->handler, name, second, flag, last);
}
}   // namespace f4m_1413e3870

// @f4 0x1413e3940
namespace f4m_1413e3940 {
struct BSFixedString {
    uint64_t field_00;
};

struct NativeFunctionOwner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* handler;
};

struct ArgumentBlock {
    void* object;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t count;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern void DAT_142b57d10();

void FUN_141b41d40(BSFixedString* name, const char* text);
void FUN_142936bcc(void (*function)());
int32_t FUN_142704000(void* object, ArgumentBlock* block);
void* FUN_142704060(void* object, ArgumentBlock* block, int32_t zero, int32_t value);
void* FUN_1426ef030(void* object);
uint64_t FUN_1413e1a70(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t FUN_1413e3940(NativeFunctionOwner* owner, void* first, void* second, int32_t flag, void* last, ArgumentBlock* block)
{
    int32_t value = FUN_142704000(block->object, block);
    BSFixedString* name;
    if (block->count > 0) {
        name = static_cast<BSFixedString*>(FUN_1426ef030(FUN_142704060(block->object, block, 0, value)));
    } else {
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, "");
            FUN_142936bcc(DAT_142b57d10);
        }
        name = &DAT_1458d4170;
    }
    return FUN_1413e1a70(first, owner->handler, name, second, flag, last);
}
}   // namespace f4m_1413e3940

// @f4 0x1413e3a10
namespace f4m_1413e3a10 {
namespace BSScript {

class Object;
class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t FUN_1404de1a0(const BSScript::Variable* var);
bool FUN_1413e1ea0(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<BSScript::Object, void, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    uint32_t arg1 = 0 < frame.size ? UnpackUInt(FUN_142704060(frame.parent, &frame, 0, page)) : 0u;
    return FUN_1413e1ea0(baseValue, callback, arg1, vm, stackID, result);
}
}   // namespace f4m_1413e3a10

// @f4 0x1413e3ac0
namespace f4m_1413e3ac0 {
namespace BSScript {

class Object;
class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BSScript::Object** FUN_1426ef0f0(const BSScript::Variable* var);
bool FUN_1413e2160(BSScript::Variable& baseValue, void* callback, BSScript::Object* arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<BSScript::Object, void, BSScript::Object*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    BSScript::Object* arg1 = 0 < frame.size ? *FUN_1426ef0f0(FUN_142704060(frame.parent, &frame, 0, page)) : nullptr;
    return FUN_1413e2160(baseValue, callback, arg1, vm, stackID, result);
}
}   // namespace f4m_1413e3ac0

// @f4 0x1413e3b60
namespace f4m_1413e3b60 {
namespace BSScript {
class Object;
}
class TESForm;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESForm* FUN_14139fc50(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_1413e2770(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::Object, void, TESForm*>::Callback callback, TESForm* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_14139fc50(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_1413e2770(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::Object, void, TESForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413e3b60

// @f4 0x1413e3c00
namespace f4m_1413e3c00 {
struct BSFixedString {
    uint64_t field_00;
};

struct NativeFunctionOwner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* handler;
};

struct ArgumentBlock {
    void* object;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t count;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern void DAT_142b57d10();

void FUN_141b41d40(BSFixedString* name, const char* text);
void FUN_142936bcc(void (*function)());
int32_t FUN_142704000(void* object, ArgumentBlock* block);
void* FUN_142704060(void* object, ArgumentBlock* block, int32_t zero, int32_t value);
void* FUN_1426ef030(void* object);
uint64_t FUN_1413e2c00(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t FUN_1413e3c00(NativeFunctionOwner* owner, void* first, void* second, int32_t flag, void* last, ArgumentBlock* block)
{
    int32_t value = FUN_142704000(block->object, block);
    BSFixedString* name;
    if (block->count > 0) {
        name = static_cast<BSFixedString*>(FUN_1426ef030(FUN_142704060(block->object, block, 0, value)));
    } else {
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, "");
            FUN_142936bcc(DAT_142b57d10);
        }
        name = &DAT_1458d4170;
    }
    return FUN_1413e2c00(first, owner->handler, name, second, flag, last);
}
}   // namespace f4m_1413e3c00

// @f4 0x1413e3cd0
namespace f4m_1413e3cd0 {
struct Context_1413e4970;
struct TextValue_1413e4970;

struct Object_1413e3cd0 {
    uint64_t unk00;                      
};

struct Result_1413e3cd0 {
    uint64_t unk00;                      
    uint32_t value;                      
};

struct Context_1413e3cd0 {
    void* target;                        
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint32_t count;                      
};

struct Source_1413e3cd0 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint64_t unk38;                      
    uint64_t unk40;                      
    uint64_t unk48;                      
    void* value;                         
};

struct Global_1413e3cd0 {
    uint64_t unk00;                      
};

extern TextValue_1413e4970 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern uint8_t DAT_142b57d10;
extern "C" uint32_t FUN_142704000(void*, Context_1413e4970*);
extern "C" void* FUN_142704060(void*, Context_1413e4970*, uint32_t, uint32_t);
extern "C" void* FUN_1426ef030(void*);
uint32_t FUN_1404de1a0(Result_1413e3cd0* result);
extern "C" void FUN_142936bcc(void*);
extern "C" void FUN_141b41d40(TextValue_1413e4970*, const char*);
uint64_t FUN_1413e1b50(void* arg2, void* value, Object_1413e3cd0* name, uint32_t extra, uint64_t arg3, uint32_t arg4, uint64_t arg5);

uint64_t FUN_1413e3cd0(Source_1413e3cd0* source, void* arg2, uint64_t arg3, uint32_t arg4, uint64_t arg5, Context_1413e3cd0* context)
{
    uint32_t index = FUN_142704000(context->target, reinterpret_cast<Context_1413e4970*>(context));
    Object_1413e3cd0* name;

    if (context->count > 0) {
        Result_1413e3cd0* result = reinterpret_cast<Result_1413e3cd0*>(FUN_142704060(context->target, reinterpret_cast<Context_1413e4970*>(context), 0, index));
        name = reinterpret_cast<Object_1413e3cd0*>(FUN_1426ef030(result));
    } else {
        name = reinterpret_cast<Object_1413e3cd0*>(&DAT_1458d4170);
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(reinterpret_cast<TextValue_1413e4970*>(name), reinterpret_cast<const char*>(&DAT_142c4bb83));
            FUN_142936bcc(reinterpret_cast<Global_1413e3cd0*>(&DAT_142b57d10));
        }
    }

    uint32_t extra;
    if (context->count > 1) {
        Result_1413e3cd0* result = reinterpret_cast<Result_1413e3cd0*>(FUN_142704060(context->target, reinterpret_cast<Context_1413e4970*>(context), 1, index));
        if (FUN_1404de1a0(result) == 3) {
            extra = result->value;
        } else {
            extra = 0;
        }
    } else {
        extra = 0;
    }

    return FUN_1413e1b50(arg2, source->value, name, extra, arg3, arg4, arg5);
}
}   // namespace f4m_1413e3cd0

// @f4 0x1413e3de0
namespace f4m_1413e3de0 {
// src: PC_PDB_2019 0x1413e3de0

class BSFixedString
{
public:
    BSFixedString(char const* text);
    ~BSFixedString();

private:
    char const* pData;
};

// Real fixed image locations from the disassembly (pack data_names: DAT_1458d4170 = "BSFixedString empty").
extern "C" BSFixedString DAT_1458d4170;   // the function-local static BSFixedString empty("")
extern "C" unsigned int DAT_1458d4178;    // its lazy-init guard
extern "C" char DAT_142c4bb83[];          // the "" literal
extern "C" void DAT_142b57d10();          // its atexit teardown

namespace BSScript
{

class TypeInfo
{
public:
    enum RawType
    {
        kNone = 0,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool
    };

    union
    {
        void* m_complexType;
        unsigned int m_rawType;
    };

    TypeInfo()
    {
        m_complexType = 0;
        m_rawType = kNone;
    }

    RawType GetRawType() const;
};

class Variable
{
public:
    Variable() : VarType(), uiValue(0) {}
    Variable(Variable const& arOther) : VarType(), uiValue(0) { Assign(arOther); }
    ~Variable() { Cleanup(); }

    BSFixedString const& AsStringReference() const;

private:
    void Assign(Variable const& arOther);
    void Cleanup();

    TypeInfo VarType;
    unsigned __int64 uiValue;
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
};

class StackFrame;

class Stack
{
public:
    unsigned int GetPageForFrame(StackFrame const* apFrame) const;
    Variable& GetStackFrameVariable(StackFrame const* apFrame, unsigned int auiIndex, unsigned int auiPage);
};

class StackFrame
{
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

class Object;

template <class T>
class ArrayWrapper : public Variable
{
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<ArrayWrapper<Variable> >
{
    static ArrayWrapper<Variable> GetFromStackFrame(StackFrame const& arFrame, unsigned int auiIndex,
                                                    unsigned int auiPage, IVirtualMachine& arVM);
};

namespace Internal
{
class VirtualMachine : public IVirtualMachine
{
};
}

} // namespace BSScript

typedef void (*ScriptStub)(BSScript::IVirtualMachine*, unsigned int, BSScript::Object*,
                           BSFixedString const&, BSScript::ArrayWrapper<BSScript::Variable>);

namespace BSScript
{

template <class T1, class T2, class T3, class T4>
class NativeFunction2
{
public:
    struct DummyStruct
    {
    };

    template <class Ret, class A1, class A2, int N, class Dummy>
    struct StubHandler
    {
        static bool CallStub(Variable& arSelf, ScriptStub apStub, A1 a1, A2 a2, Internal::VirtualMachine* apVM,
                             unsigned int auiStackID, Variable& arRetVal);
    };

    unsigned char aucBase[0x50];
    ScriptStub pStub;
};

typedef NativeFunction2<Object, void, BSFixedString const&, ArrayWrapper<Variable> > Function;

} // namespace BSScript

// src: PC_PDB_2019 0x1413e3de0
extern "C" bool FUN_1413e3de0(BSScript::Function const* pThis, BSScript::Variable& arSelf,
                              BSScript::Internal::VirtualMachine& arVM, unsigned int auiStackID,
                              BSScript::Variable& arRetVal, BSScript::StackFrame const& arStackFrame)
{
    using namespace BSScript;

    unsigned int uiPage = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);

    BSFixedString const* p1;
    if (arStackFrame.uiSize > 0)
        p1 = &arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 0, uiPage).AsStringReference();
    else
    {
        if (!(DAT_1458d4178 & 1))
        {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
            atexit(&DAT_142b57d10);
        }
        p1 = &DAT_1458d4170;
    }

    ArrayWrapper<Variable> p2 = TypeTraits<ArrayWrapper<Variable> >::GetFromStackFrame(arStackFrame, 1, uiPage, arVM);

    return Function::StubHandler<void, BSFixedString const&, ArrayWrapper<Variable>, 0, Function::DummyStruct>::CallStub(
        arSelf, pThis->pStub, *p1, p2, &arVM, auiStackID, arRetVal);
}
}   // namespace f4m_1413e3de0
