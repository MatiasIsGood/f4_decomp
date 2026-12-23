// src/f4staging/f4blk_142160000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstring>

// @f4 0x142166100
namespace f4m_142166100 {
// An ActionScript 3 value: its kind and flags, then the value itself (Scaleform::GFx::AS3::Value).
struct Value
{
    uint32_t Flags;
    uint8_t pad4[0x4];
    uint64_t Bonus;
    uint64_t Val1;
    uint64_t Val2;
};

// A method body of an ABC file; only the index of its first default value is read here.
struct MethodBodyInfo
{
    uint64_t pad0;
    uint64_t DefaultValueStart;
    uint8_t pad10[0x78];
};

// A paged array of method bodies (64 per page).
struct MethodBodyArray
{
    uint64_t NumPages;
    uint64_t Size;
    uint64_t MaxPages;
    void* pad18;
    MethodBodyInfo** Pages;

    uint64_t GetSize() const { return Size; }
    const MethodBodyInfo& Back() const { return Pages[(Size - 1) >> 6][(Size - 1) & 0x3f]; }
};

struct VMAbcFile
{
    uint8_t pad0[0x88];
    Value* DefaultValues;
    uint64_t NumDefaultValues;
    uint8_t pad98[0x50];
    MethodBodyArray MethodBodies;
};

struct Traits
{
    uint8_t pad0[0x80];
    VMAbcFile* File;
};

// ArrayDH<Value, 2>: data, size, capacity and the heap the data lives in.
struct ValueArrayDH
{
    Value* Data;
    uint64_t Size;
    uint64_t Capacity;
    void* Heap;
};

struct GlobalObject;

struct FunctionAOT
{
    void* vtable;
    char pad8[0x20];
    Traits* pTraits;
    uint8_t pad30[0x18];
    GlobalObject* GO;
    ValueArrayDH StoredScopeStack;

    FunctionAOT* FUN_142166100(Traits& t, const ValueArrayDH& ss, GlobalObject& go);
};

// FunctionAOT's vftable
extern char DAT_142ebedf0[];
// FunctionBase::FunctionBase(InstanceTraits::Traits&)
void* FUN_142166240(void* apThis, Traits* apTraits);
// ArrayDataDH<Value, AllocatorDH<Value, 2>>::ArrayDataDH (copy)
void FUN_14205a1e0(void* apThis, const void* apOther);
// ArrayDataBase<Value, AllocatorDH<Value, 2>>::ResizeNoConstruct
void FUN_1420cbf50(ValueArrayDH* apThis, const void* apHeapAddr, uint64_t auiNewSize);
// Value::AddRefWeakRef and Value::AddRefInternal
void FUN_14207db50(const Value* apValue);
void FUN_14207dae0(const Value* apValue);

// Appends a copy of the value, taking a reference to its object (a weak one when the value is weak).
static inline void PushBack(ValueArrayDH& arArray, const Value* apSrc)
{
    FUN_1420cbf50(&arArray, arArray.Heap, arArray.Size + 1);
    Value* pDst = arArray.Data + arArray.Size - 1;
    if (pDst)
    {
        pDst->Flags = apSrc->Flags;
        pDst->Bonus = apSrc->Bonus;
        pDst->Val1 = apSrc->Val1;
        pDst->Val2 = apSrc->Val2;
        uint32_t uiFlags = apSrc->Flags;
        if ((int)(uiFlags & 0x1f) > 9)
        {
            if (((uint8_t)(uiFlags >> 9) & 1) != 0)
                FUN_14207db50(apSrc);
            else
                FUN_14207dae0(apSrc);
        }
    }
}

// src: PC_PDB_2019 0x142166100 (Scaleform::GFx::AS3::Instances::FunctionAOT::FunctionAOT)
// Builds the function on its traits, keeps the global object and the scope stack, then appends the file's default
// values from the last method body's first one onwards to the stored scope stack.
FunctionAOT* FunctionAOT::FUN_142166100(Traits& t, const ValueArrayDH& ss, GlobalObject& go)
{
    FUN_142166240(this, &t);
    vtable = DAT_142ebedf0;
    GO = &go;
    FUN_14205a1e0(&StoredScopeStack, &ss);

    VMAbcFile* pFile = pTraits->File;
    uint64_t uiNum = pFile->NumDefaultValues;
    for (uint64_t i = (pFile->MethodBodies.GetSize() == 0) ? 0 : pFile->MethodBodies.Back().DefaultValueStart; i < uiNum; ++i)
        PushBack(StoredScopeStack, &pFile->DefaultValues[i]);
    return this;
}
}   // namespace f4m_142166100

// @f4 0x142166240
namespace f4m_142166240 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void** vtable;
    uint8_t pad8[0x20];
    Object5* m28;
    uint8_t pad30[0x10];
    Object4* m40;
};

struct Object5
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20;
};

extern "C" void* DAT_142ebed30[];

extern "C" void FUN_142060270(void*);
Object3* FUN_1420b78a0(void*, void*);
void FUN_1420c6790(void*);

Object* FUN_142166240(Object* apArg1)
{
    __int64 tmp;
    FUN_142060270(apArg1);
    {
        Object*& apArg1_in1 = apArg1;
        (&apArg1_in1->vtable)[0] = DAT_142ebed30;
        (&apArg1_in1->m40)[0] = 0;
    }
    Object5* t = (&apArg1->m28)[0];
    void* vm = (&t->m80)[0];
    Object3* result = FUN_1420b78a0(vm, &tmp);
    void* value10 = result->m0;
    if ((void*)result->m0 != (void*)apArg1->m40)
    {
        void* value9 = result->m0;
        if (apArg1->m40 != 0)
        {
            void* value8;
            if ((((unsigned __int64)apArg1->m40) & 1) != 0)
            {
                void* value3 = result->m0;
                (&apArg1->m40)[0] = (Object4*)((uint8_t*)apArg1->m40 - 1);
                value8 = value3;
            }
            else
            {
                void* value7 = (&result->m0)[0];
                if (((&apArg1->m40->m20)[0] & 0x3fffff) != 0)
                {
                    void* value5 = (&result->m0)[0];
                    void* value4 = (&apArg1->m40)[0];
                    value7 = value5;
                    (&apArg1->m40->m20)[0] = (&apArg1->m40->m20)[0] - 1;
                    FUN_1420c6790(value4);
                }
                value8 = value7;
            }
            value9 = value8;
        }
        (&apArg1->m40)[0] = (Object4*)value9;
        value10 = value9;
    }
    return apArg1;
}
}   // namespace f4m_142166240

// @f4 0x1421662d0
namespace f4m_1421662d0 {
extern uint8_t DAT_142ebe2a0;
extern uint8_t DAT_142ec2ef0;

void FUN_14205ef80(void* self, void* arg, void* vtable);
void* FUN_1420a3b70(void* arg);
void FUN_1420d17d0(void* self, void* arg);
void FUN_1420cbf50(void* self, void* arg, int flag);

struct Source_1421662d0
{
    uint8_t pad[0x1d8];
    void* unk1d8;
};

struct Sub_1421662d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

struct Target_1421662d0
{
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    Sub_1421662d0 unk88;
    Sub_1421662d0 unka8;
};

Target_1421662d0* FUN_1421662d0(Target_1421662d0* self, Source_1421662d0* source)
{
    FUN_14205ef80(self, source, &DAT_142ebe2a0);
    *(void**)self = &DAT_142ec2ef0;
    void* inner = *(void**)((uint8_t*)source->unk1d8 + 0xc8);
    void* result = FUN_1420a3b70(inner);
    FUN_1420d17d0(&self->unk88, result);
    Sub_1421662d0* sub = &self->unka8;
    void* field = sub->unk18;
    FUN_1420cbf50(sub, field, 0);
    return self;
}
}   // namespace f4m_1421662d0

// @f4 0x142166340
namespace f4m_142166340 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec2ce0[];
void FUN_142060270(void*);

void* FUN_142166340(Object* apArg1)
{
    FUN_142060270(apArg1);
    apArg1->m0 = DAT_142ec2ce0;
    return apArg1;
}
}   // namespace f4m_142166340

// @f4 0x142166370
#pragma push_macro("NUMBER_OF")
namespace f4m_142166370 {
#define NUMBER_OF(a) (sizeof(a) / sizeof((a)[0]))

namespace Scaleform
{
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

// The growth policy of Scaleform's arrays: it holds the capacity.
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}

    UPInt Capacity;
};

// An array allocated in the local heap of its owner.
template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH
{
public:
    ArrayLH() : Data(0), Size(0) {}

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace GFx
{
// Number constants of the ActionScript runtime.
class NumberUtil
{
public:
    static double POSITIVE_INFINITY();
    static double FUN_1421ae8c0();   // NEGATIVE_INFINITY
    static double FUN_1421ae900();   // NaN
};

namespace AS3
{
class Class;
class Traits;
class VM;

namespace InstanceTraits
{
class Traits;
}

namespace Instances
{
namespace fl
{
class GlobalObjectCPP;
class Namespace;
}
}

// A strong pointer to a garbage-collected object.
template <class T>
class SPtr
{
public:
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

    T* pObject;
};

// A value of the ActionScript virtual machine (undefined when default-constructed).
class Value
{
public:
    Value() : Flags(0) { Bonus.pWeakProxy = 0; }

    UInt32 Flags;
    union
    {
        void* pWeakProxy;
    } Bonus;
    union
    {
        double VNumber;
        void* VObj;
        struct
        {
            void* p1;
            void* p2;
        } VS;
    } value;
};

// The static description of a built-in type.
struct TypeInfo
{
    enum
    {
        CompileTime = 0x01
    };

    UInt32 Flags;
    UInt16 InstanceSize;
    UInt16 ClassMethodNum;
    UInt16 ClassMemberNum;
    UInt16 InstanceMethodNum;
    UInt16 InstanceMemberNum;
    const char* Name;
    const char* PkgName;
    const TypeInfo* Parent;
    const TypeInfo** Implements;
};

// A native method: its thunk, result type, name and namespace.
struct ThunkInfo
{
    void* Method;
    const TypeInfo** ResultType;
    const char* Name;
    const char* NamespaceName;
    UPInt ArgInfo;
    UPInt Reserved;
};

// A native data member: its name, namespace and its offset and kind.
struct MemberInfo
{
    const char* Name;
    const char* NamespaceName;
    UInt32 OffsetAndKind;
};

// The registration record of a built-in class.
struct ClassInfo
{
    const TypeInfo* Type;
    void* Factory;
    const ThunkInfo* ClassMethod;
    const MemberInfo* ClassMember;
    const ThunkInfo* InstanceMethod;
    const MemberInfo* InstanceMember;
};

// The slots and virtual table of a type.
class Traits
{
    friend class Instances::fl::GlobalObjectCPP;

public:
    virtual ~Traits();

    void AddSlot(const MemberInfo& mi);
    Class& FUN_1420a3b70() const;   // GetConstructor

protected:
    void Add2VT(const ClassInfo& ci, const ThunkInfo& func);

    char cData08[0x80];
    SPtr<Class> pConstructor;
    char cData90[0x38];
};

namespace InstanceTraits
{
class Traits : public AS3::Traits
{
public:
    SPtr<Instances::fl::Namespace> Ns;
};
}

namespace ClassTraits
{
class Traits : public AS3::Traits
{
public:
    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

    SPtr<InstanceTraits::Traits> ITraits;
};
}

// An ActionScript object.
class Object
{
public:
    Traits& GetTraits() const { return *pTraits; }

protected:
    const void* pVTable;   // its virtual functions are not declared here (see GlobalObject)
    char cGCData08[0x20];
    SPtr<Traits> pTraits;
    char cDynAttrs30[0x10];
};

class Instance : public Object
{
public:
    Instance(InstanceTraits::Traits& t);
};

class Class : public Object
{
};

namespace Classes
{
namespace fl
{
class uint : public Class
{
};

class String : public Class
{
};
}
}

// E4X support: XML and XMLList exist only when it is enabled.
class XMLSupport
{
public:
    bool IsEnabled() const { return Enabled; }

    virtual ~XMLSupport();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual InstanceTraits::Traits* GetITraitsXML() const;
    virtual void Unk0C();
    virtual InstanceTraits::Traits* GetITraitsXMLList() const;

    char cData08[0x20];
    bool Enabled;
};

// The ActionScript 3 virtual machine: its built-in class traits.
class VM
{
public:
    virtual ~VM();

    XMLSupport& GetXMLSupport() const { return *XMLSupport_; }

    Class& GetClassClass() const { return TraitsClassClass->GetInstanceTraits().FUN_1420a3b70(); }
    Class& GetClassObject() const { return TraitsObject->GetInstanceTraits().FUN_1420a3b70(); }
    Class& GetClassNamespace() const { return TraitsNamespace->GetInstanceTraits().FUN_1420a3b70(); }
    Class& GetClassFunction() const { return TraitsFunction->GetInstanceTraits().FUN_1420a3b70(); }
    Class& FUN_1420a31d0() const;   // GetClassBoolean
    Class& FUN_1420a32e0() const;   // GetClassNumber
    Class& FUN_1420a33a0() const;   // GetClassSInt
    Classes::fl::uint& GetClassUInt() const;
    Classes::fl::String& GetClassString() const;
    Class& FUN_1420a3190() const;   // GetClassArray
    Class& FUN_1420a3360() const;   // GetClassQName

    char cData08[0x30];
    SPtr<XMLSupport> XMLSupport_;
    char cData40[0x190];
    SPtr<ClassTraits::Traits> TraitsClassClass;
    SPtr<ClassTraits::Traits> TraitsObject;
    SPtr<ClassTraits::Traits> TraitsNamespace;
    SPtr<ClassTraits::Traits> TraitsFunction;
};

namespace Instances
{
namespace fl
{
// A hash of class registrations keyed by constant strings.
template <class T>
class ConstStringHash
{
public:
    ConstStringHash() : pTable(0) {}

    void* pTable;
};

// The base of the global objects (the C++ one below and those of loaded scripts).
class GlobalObject : public Instance
{
public:
    // Q14: the shared symbol map has no name for the virtual table of GlobalObjectCPP, so the derived constructor
    // passes it by address and it is stored here, where the compiler would store it.
    GlobalObject(InstanceTraits::Traits& t, const void* apVTable) : Instance(t) { pVTable = apVTable; }
};

// The global object of the ActionScript 3 runtime: the top-level classes, functions and constants.
class GlobalObjectCPP : public GlobalObject
{
public:
    GlobalObjectCPP(VM& vm, InstanceTraits::Traits& t);

    void AddFixedSlot(Class& c);
    void RegisterClassInfoTable(const ClassInfo* table[]);

    ConstStringHash<const ClassInfo*> CIRegistrationHash;
    const double PositiveInfinity;
    const double NegativeInfinity;
    const double NaN;
    const Value Undefined;   // "undefined" in the original source
    const unsigned long HIDE_NSURI_METHODS;
    const unsigned long INCLUDE_BASES;
    const unsigned long INCLUDE_INTERFACES;
    const unsigned long INCLUDE_VARIABLES;
    const unsigned long INCLUDE_ACCESSORS;
    const unsigned long INCLUDE_METHODS;
    const unsigned long INCLUDE_METADATA;
    const unsigned long INCLUDE_CONSTRUCTOR;
    const unsigned long INCLUDE_TRAITS;
    const unsigned long USE_ITRAITS;
    const unsigned long HIDE_OBJECT;
    const unsigned long FLASH10_FLAGS;
    ArrayLH<Value> Values;
    ArrayLH<SPtr<ClassTraits::Traits> > CTraits;
};
}
}
}
}
}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern const void* const DAT_142ec2e40[];  // the virtual table of GlobalObjectCPP
extern const ClassInfo* DAT_143871b20[];   // the built-in class registrations
extern const ThunkInfo DAT_142ec31a0[13];  // the top-level functions
extern const ThunkInfo DAT_142ec34d0[3];   // flash.net
extern const ThunkInfo DAT_142ec35a8[1];   // flash.system
extern const ThunkInfo DAT_142ec3600[11];  // flash.utils
extern const MemberInfo DAT_143868b10[16]; // the global constants
extern const ThunkInfo DAT_142ec38f0[3];   // avmplus

// src: PC_PDB_2019 0x142166370
Instances::fl::GlobalObjectCPP::GlobalObjectCPP(VM& vm, InstanceTraits::Traits& t)
    : GlobalObject(t, DAT_142ec2e40),
      PositiveInfinity(NumberUtil::POSITIVE_INFINITY()),
      NegativeInfinity(NumberUtil::FUN_1421ae8c0()),
      NaN(NumberUtil::FUN_1421ae900()),
      HIDE_NSURI_METHODS(0x0001),
      INCLUDE_BASES(0x0002),
      INCLUDE_INTERFACES(0x0004),
      INCLUDE_VARIABLES(0x0008),
      INCLUDE_ACCESSORS(0x0010),
      INCLUDE_METHODS(0x0020),
      INCLUDE_METADATA(0x0040),
      INCLUDE_CONSTRUCTOR(0x0080),
      INCLUDE_TRAITS(0x0100),
      USE_ITRAITS(0x0200),
      HIDE_OBJECT(0x0400),
      FLASH10_FLAGS(0x05FF)
{
    RegisterClassInfoTable(DAT_143871b20);

    // The top-level classes, in slot order.
    AddFixedSlot(vm.GetClassObject());
    AddFixedSlot(vm.GetClassClass());
    AddFixedSlot(vm.GetClassNamespace());
    AddFixedSlot(vm.GetClassFunction());
    AddFixedSlot(vm.FUN_1420a31d0());
    AddFixedSlot(vm.FUN_1420a32e0());
    AddFixedSlot(vm.FUN_1420a33a0());
    AddFixedSlot(vm.GetClassUInt());
    AddFixedSlot(vm.GetClassString());
    AddFixedSlot(vm.FUN_1420a3190());
    AddFixedSlot(vm.FUN_1420a3360());

    XMLSupport& xmls = vm.GetXMLSupport();
    if (xmls.IsEnabled())
    {
        AddFixedSlot(xmls.GetITraitsXML()->FUN_1420a3b70());
        AddFixedSlot(xmls.GetITraitsXMLList()->FUN_1420a3b70());
    }

    // The top-level functions and those of the flash.net, flash.system, flash.utils and avmplus packages; the
    // constants are slots of the global object's traits.
    {
        const TypeInfo TInfo = {TypeInfo::CompileTime, 0, 0, 0, 0, 0, "", "", NULL};
        const ClassInfo CInfo = {&TInfo, NULL};
        for (UPInt i = 0; i < NUMBER_OF(DAT_142ec31a0); ++i)
            GetTraits().Add2VT(CInfo, DAT_142ec31a0[i]);
    }
    {
        const TypeInfo TInfo = {TypeInfo::CompileTime, 0, 0, 0, 0, 0, "", "flash.net", NULL};
        const ClassInfo CInfo = {&TInfo, NULL};
        for (UPInt i = 0; i < NUMBER_OF(DAT_142ec34d0); ++i)
            GetTraits().Add2VT(CInfo, DAT_142ec34d0[i]);
    }
    {
        const TypeInfo TInfo = {TypeInfo::CompileTime, 0, 0, 0, 0, 0, "", "flash.system", NULL};
        const ClassInfo CInfo = {&TInfo, NULL};
        for (UPInt i = 0; i < NUMBER_OF(DAT_142ec35a8); ++i)
            GetTraits().Add2VT(CInfo, DAT_142ec35a8[i]);
    }
    {
        const TypeInfo TInfo = {TypeInfo::CompileTime, 0, 0, 0, 0, 0, "", "flash.utils", NULL};
        const ClassInfo CInfo = {&TInfo, NULL};
        for (UPInt i = 0; i < NUMBER_OF(DAT_142ec3600); ++i)
            GetTraits().Add2VT(CInfo, DAT_142ec3600[i]);
    }

    for (UPInt i = 0; i < NUMBER_OF(DAT_143868b10); ++i)
        t.AddSlot(DAT_143868b10[i]);

    {
        const TypeInfo TInfo = {TypeInfo::CompileTime, 0, 0, 0, 0, 0, "", "avmplus", NULL};
        const ClassInfo CInfo = {&TInfo, NULL};
        for (UPInt i = 0; i < NUMBER_OF(DAT_142ec38f0); ++i)
            GetTraits().Add2VT(CInfo, DAT_142ec38f0[i]);
    }
}
}   // namespace f4m_142166370
#pragma pop_macro("NUMBER_OF")

// @f4 0x142166830
namespace f4m_142166830 {
extern char DAT_142ebe2a0[];
extern char DAT_142ec2ef0[];
extern char DAT_142ec2f70[];

struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x80];
    uint8_t m88;
    uint8_t pad89[0x1f];
    uint8_t ma8;
    uint8_t pada9[0x47];
    void* mf0;
    void* mf8;
};

struct Object2
{
    uint8_t pad0[0x1d8];
    Object3* m1d8;
};

struct Object3
{
    uint8_t pad0[0xc8];
    void* mc8;
};

struct Object4
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object5
{
    uint8_t pad0[0x20];
    int m20;
};

void* FUN_14205ef80(void*, void*, void*, void*);
void* FUN_14207e5a0(void*, void*, void*, void*, int);
void* FUN_1420a3b70(void*);
void* FUN_1420cbf50(Object4*, void*, int);
void* FUN_1420d17d0(void*, void*);

extern "C" void* FUN_142166830(Object* apArg1, Object5* apArg2, Object2* apArg3, void* apArg4)
{
    __int64 tmp;
    FUN_14205ef80(apArg1, apArg3, DAT_142ebe2a0, apArg4);
    apArg1->m0 = DAT_142ec2ef0;
    uintptr_t traitsAddr = (uintptr_t)apArg3->m1d8;
    void* classPtr = *(void**)((uint8_t*)traitsAddr + 0xc8);
    void* result2 = FUN_1420a3b70(classPtr);
    FUN_1420d17d0(&apArg1->m88, result2);
    Object4* sub = (Object4*)&apArg1->ma8;
    FUN_1420cbf50(sub, sub->m18, 0);
    apArg1->m0 = DAT_142ec2f70;
    (&apArg1->mf0)[0] = apArg2;
    if (apArg2 != 0)
        apArg2->m20 = (apArg2->m20 + 1) & 0x8fbfffff;
    apArg1->mf8 = apArg4;
    FUN_14207e5a0(apArg1, &tmp, apArg4, apArg2, 0x48);
    return apArg1;
}
}   // namespace f4m_142166830

// @f4 0x142166900
namespace f4m_142166900 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
};

extern unsigned char DAT_142ec2d90[];
void FUN_142060270(void*);

void* FUN_142166900(Object* apArg1)
{
    FUN_142060270(apArg1);
    apArg1->m0 = DAT_142ec2d90;
    apArg1->m40 = 0;
    return apArg1;
}
}   // namespace f4m_142166900

// @f4 0x142166930
namespace f4m_142166930 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eaf930[];
void FUN_142061e40(void*);

void* FUN_142166930(Object* apArg1)
{
    FUN_142061e40(apArg1);
    apArg1->m0 = DAT_142eaf930;
    return apArg1;
}
}   // namespace f4m_142166930

// @f4 0x142166960
namespace f4m_142166960 {
extern uint8_t DAT_142ebecb0[];
extern void FUN_14205ef80(void);

uint64_t * FUN_142166960(uint64_t *argument1)
{
  FUN_14205ef80();
  argument1[0xe] = argument1[0xe] | 4;
  *(uint32_t *)(argument1 + 0xd) = 0x40;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ebecb0);
  return argument1;
}
}   // namespace f4m_142166960

// @f4 0x1421669c0
namespace f4m_1421669c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec17b0[];
void FUN_142064560(void*);

void* FUN_1421669c0(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ec17b0;
    return apArg1;
}
}   // namespace f4m_1421669c0

// @f4 0x1421669f0
namespace f4m_1421669f0 {
extern uint8_t DAT_142ec1810[];
extern void FUN_14205f840(void);

uint64_t * FUN_1421669f0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec1810);
  argument1[10] = 0x40026bb1bbb55516;
  argument1[0xb] = 0x4005bf0a8b145769;
  argument1[0xc] = 0x3fe62e42fefa39ef;
  argument1[0xd] = 0x3fdbcb7b1526e50e;
  argument1[0xe] = 0x3ff71547652b82fe;
  argument1[0xf] = 0x400921fb54442d18;
  argument1[0x10] = 0x3fe6a09e667f3bcd;
  argument1[0x11] = 0x3ff6a09e667f3bcd;
  return argument1;
}
}   // namespace f4m_1421669f0

// @f4 0x142166a90
namespace f4m_142166a90 {
extern uint8_t DAT_142ebde80[];
extern uint8_t DAT_142ebdeb0[];
extern uint8_t DAT_142ebf170[];
extern uint8_t DAT_143869660[];
extern void FUN_14205ef80(uint64_t, uint64_t, uint64_t);
extern void FUN_1420797a0(uint64_t, uint64_t, uint64_t);

uint64_t * FUN_142166a90(uint64_t *argument1,uint64_t argument2)
{
  uint8_t **value1;
  int64_t value2;

  FUN_14205ef80((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(DAT_142ebdeb0));
  *(uint32_t *)(argument1 + 0xf) = 9;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ebf170);
  value1 = (uint8_t **)DAT_143869660;
  value2 = 3;
  do {
    FUN_1420797a0((uint64_t)(argument1), (uint64_t)(DAT_142ebde80), (uint64_t)(value1));
    value1 = value1 + 6;
    value2 = value2 + -1;
  } while (value2 != 0);
  return argument1;
}
}   // namespace f4m_142166a90

// @f4 0x142166b00
namespace f4m_142166b00 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ebf5c0[];
void FUN_142064560(void*);

void* FUN_142166b00(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ebf5c0;
    apArg1->m78 = 6;
    return apArg1;
}
}   // namespace f4m_142166b00

// @f4 0x142166b30
namespace f4m_142166b30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebf620[];
void FUN_14205f840(void*);

void* FUN_142166b30(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ebf620;
    return apArg1;
}
}   // namespace f4m_142166b30

// @f4 0x142166b60
namespace f4m_142166b60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    uint32_t m78; // +0x78
    uint8_t pad7c[116];
    void* mf0; // +0xf0
};

struct Object2
{
    uint8_t pad0[0x30u];
    Object3* m30; // +0x30
};

struct Object3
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
    virtual Object4* vf10(int, int);
};

struct Object4
{
    void* volatile m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
};

extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142ebf540[];
extern unsigned char DAT_142ebffe8[];
int FUN_14205ef80(void*, void*);
void FUN_14210ec90(void*);

void* FUN_142166b60(Object* apArg1, Object2* apArg2)
{
    FUN_14205ef80(apArg1, apArg2);
    apArg1->m0 = DAT_142ebf540;
    (&apArg1->mf0)[0] = 0;
    apArg1->m78 = 6;
    Object4* result2;
    result2 = (Object4*)(apArg2->m30->vf10(0 + 0x20u, 0));
    Object4* value4;
    if (result2)
    {
        result2->m0 = DAT_142d274a0;
        (&result2->m0)[0] = DAT_142ebffe8;
        (&result2->m8)[0] = 1;
        (&result2->m10)[0] = 0;
        result2->m18 = apArg1;
        value4 = result2;
    }
    else
    {
        value4 = 0;
    }
    if (apArg1->mf0 != nullptr)
    {
        FUN_14210ec90(apArg1->mf0);
    }
    (&apArg1->mf0)[0] = value4;
    return apArg1;
}
}   // namespace f4m_142166b60

// @f4 0x142166c00
namespace f4m_142166c00 {
extern const void* DAT_142ebf518[];
namespace Scaleform {
template<class T>class Ptr {public:T* pObject;Ptr():pObject(0){} };
namespace GFx {
class ASStringManager;
struct ASStringNode {
    const char* pData;ASStringManager* pManager;ASStringNode* pLower;unsigned long RefCount,HashFlags;unsigned int Size;
};
class ASStringManager {public:ASStringNode* CreateConstStringNode(const char*,size_t,unsigned long);};
class ASString {
public:ASStringNode* pNode;
    ASString(ASStringManager* manager,const char* text) {
        size_t length=strlen(text);
        pNode=manager->CreateConstStringNode(text,length,0);++pNode->RefCount;
    }
};
namespace AS3 {
class StringManager {public:ASStringNode* Builtins[65];ASStringManager* pStringManager;const char** pStaticStrings;};
template<int Id>class RefCountCollector;
class VM {
public:const void* vtable;bool Initialized,InDestructor,LoadingAbcFile;
    StringManager& StringManagerRef;RefCountCollector<328>* GC;
};
template<int Id>class RefCountBaseGC {
public:
    const void* const* vtable;
    RefCountCollector<Id>* _pRCC;
    const RefCountBaseGC* pNext;const RefCountBaseGC* pPrev;unsigned long RefCount;
    RefCountBaseGC(RefCountCollector<Id>* collector):_pRCC(collector),RefCount(1){}
};
class GASRefCountBase:public RefCountBaseGC<328> {
public:GASRefCountBase(RefCountCollector<328>* collector,const void* const* table):RefCountBaseGC<328>(collector){vtable=table;}
};
class Value {
public:unsigned long Flags;unsigned __int64 Bonus;unsigned __int64 value[2];
    Value():Flags(0),Bonus(0){}
};
class NamespaceInstanceFactory;
namespace Abc {enum NamespaceKind {UnknownNamespace=0};}
namespace Instances {namespace fl {
class Namespace:public GASRefCountBase {
public:
    __int64 Kind:4;unsigned __int64 IsInterface:1;
    VM& VMRef;ASString Uri;Ptr<NamespaceInstanceFactory> pFactory;Value Prefix;
    Namespace(VM& vm,Abc::NamespaceKind kind,const char* uri);
};
// src: PC_PDB_2019 0x142166c00
Namespace::Namespace(VM& vm,Abc::NamespaceKind kind,const char* uri):GASRefCountBase(vm.GC,DAT_142ebf518),Kind(kind),IsInterface(false),VMRef(vm),Uri(vm.StringManagerRef.pStringManager,uri) {

}
} }
} }
}
}   // namespace f4m_142166c00

// @f4 0x142166c80
namespace f4m_142166c80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object2
{
    void* m0;
    void* m8;
    uint8_t pad10[0x10];
    int m20;
    uint8_t pad24[0x4];
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    int m48;
    uint8_t pad4c[0x4];
    void* m50;
    void* m58;
    void* m60;
};

struct Object3
{
    Object4* m0;
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object5
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

extern uint8_t DAT_142ebf518[];
extern "C" void FUN_14207dae0(void*);
extern "C" void FUN_14207db50(void*);
extern "C" void FUN_14210ebf0(void*, Object*, void*, unsigned __int64);

Object2* FUN_142166c80(Object2* apArg1, Object* apArg2, void* apArg3, int apArg4, Object3* apArg5, Object5* apArg6)
{
    void* value = apArg2->m18;
    apArg1->m20 = 1;
    apArg1->m30 = apArg2;
    (&apArg1->m8)[0] = value;
    apArg1->m0 = DAT_142ebf518;
    void* hoist2 = apArg1->m28;
    (*(unsigned __int64*)&apArg1->m28) = ((unsigned __int64)(unsigned int)(apArg4 & 0xf)) | (((unsigned __int64)hoist2) & 0xffffffffffffffe0);
    Object4* hoist0 = apArg5->m0;
    apArg1->m38 = hoist0;
    ++hoist0->m18;
    if (apArg3 != 0)
    {
        FUN_14210ebf0(apArg3, apArg2, apArg3, ((unsigned __int64)(unsigned int)(apArg4 & 0xf)) | (((unsigned __int64)hoist2) & 0xffffffffffffffe0));
    }
    apArg1->m40 = apArg3;
    apArg1->m48 = (int)apArg6->m0;
    apArg1->m50 = apArg6->m8;
    apArg1->m58 = apArg6->m10;
    apArg1->m60 = apArg6->m18;
    uint32_t flags = apArg6->m0;
    if ((int)(flags & 0x1f) > 9)
    {
        if (((uint8_t)(flags >> 9) & 1) != 0)
        {
            FUN_14207db50(apArg6);
            return apArg1;
        }
        FUN_14207dae0(apArg6);
    }
    return apArg1;
}
}   // namespace f4m_142166c80

// @f4 0x142166dc0
namespace f4m_142166dc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ec0070[];
void FUN_142064560(void*);

void* FUN_142166dc0(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ec0070;
    apArg1->m78 = 4;
    return apArg1;
}
}   // namespace f4m_142166dc0

// @f4 0x142166df0
namespace f4m_142166df0 {
struct Object_142166df0
{
    void* vtable;                 
    uint8_t unk08[0x50 - 0x08];
    double unk50;                 
    double unk58;                 
    double unk60;                 
    uint64_t unk68;               
    uint64_t unk70;               
};

void FUN_14205f840(Object_142166df0* self);
double FUN_1421ae900();
double FUN_1421ae8c0();
double FUN_1421ae920();

extern char DAT_142ec00d0;

Object_142166df0* FUN_142166df0(Object_142166df0* self)
{
    FUN_14205f840(self);
    self->vtable = &DAT_142ec00d0;
    self->unk50 = FUN_1421ae900();
    self->unk58 = FUN_1421ae8c0();
    self->unk60 = FUN_1421ae920();
    self->unk68 = 0x10000000000000;
    self->unk70 = 0x7fefffffffffffff;
    return self;
}
}   // namespace f4m_142166df0

// @f4 0x142166e50
namespace f4m_142166e50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ebfff0[];
void FUN_14205ef80(void*);

void* FUN_142166e50(Object* apArg1)
{
    FUN_14205ef80(apArg1);
    apArg1->m0 = DAT_142ebfff0;
    apArg1->m78 = 4;
    return apArg1;
}
}   // namespace f4m_142166e50

// @f4 0x142166e80
namespace f4m_142166e80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebeb80[];
void FUN_142064560(void*);

void* FUN_142166e80(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ebeb80;
    return apArg1;
}
}   // namespace f4m_142166e80

// @f4 0x142166eb0
namespace f4m_142166eb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebebe0[];
void FUN_14205f840(void*);

void* FUN_142166eb0(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ebebe0;
    return apArg1;
}
}   // namespace f4m_142166eb0

// @f4 0x142166ee0
namespace f4m_142166ee0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebeb00[];
void FUN_14205ef80(void*);

void* FUN_142166ee0(Object* apArg1)
{
    FUN_14205ef80(apArg1);
    apArg1->m0 = DAT_142ebeb00;
    return apArg1;
}
}   // namespace f4m_142166ee0

// @f4 0x142166f10
namespace f4m_142166f10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebea60[];
void FUN_142061e40(void*);

void* FUN_142166f10(Object* apArg1)
{
    FUN_142061e40(apArg1);
    apArg1->m0 = DAT_142ebea60;
    return apArg1;
}
}   // namespace f4m_142166f10

// @f4 0x142166f40
namespace f4m_142166f40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebea60[];
void FUN_142060270(void*);

void* FUN_142166f40(Object* apArg1)
{
    FUN_142060270(apArg1);
    apArg1->m0 = DAT_142ebea60;
    return apArg1;
}
}   // namespace f4m_142166f40

// @f4 0x142166f70
namespace f4m_142166f70 {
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
class Date
{
  public:
    // src: PC_PDB_2019 Scaleform::GFx::AS3::Instances::fl::Date::Parser
    struct Parser
    {
        Parser(const char *str);
        bool Valid, HasYear, HasMonth, HasDay, HasTime, HasTZA;
        int Month, Day, Year, DayOfWeek, TZA, Hour, Minute, Sec;

      private:
        // Token values follow the date keyword interpreter.
        enum StringType
        {
            Unknown,
            MonthName,
            WeekdayName,
            GMT,
            UTC,
            AM,
            PM
        };
        static StringType interpretDateString(const char *, __int64, int *);
        static bool isDigit(char character)
        {
            return character >= '0' && character <= '9';
        }
        static const char *skipDelimiters(const char *str)
        {
            char character = *str;
            while (character && (character <= ' ' || character == ',' || (character == '-' && !isDigit(str[1]))))
                character = *++str;
            return str;
        }
        static const char *parseInteger(const char *str, int &value)
        {
            value = 0;
            while (*str >= '0' && *str <= '9')
            {
                value = value * 10 + *str - '0';
                ++str;
            }
            return str;
        }
    };
};

static_assert(sizeof(Date::Parser) == 40, "date parser");
static_assert(offsetof(Date::Parser, Valid) == 0, "Valid");
static_assert(offsetof(Date::Parser, HasYear) == 1, "HasYear");
static_assert(offsetof(Date::Parser, HasMonth) == 2, "HasMonth");
static_assert(offsetof(Date::Parser, HasDay) == 3, "HasDay");
static_assert(offsetof(Date::Parser, HasTime) == 4, "HasTime");
static_assert(offsetof(Date::Parser, HasTZA) == 5, "HasTZA");
static_assert(offsetof(Date::Parser, Month) == 8, "Month");
static_assert(offsetof(Date::Parser, Day) == 12, "Day");
static_assert(offsetof(Date::Parser, Year) == 16, "Year");
static_assert(offsetof(Date::Parser, DayOfWeek) == 20, "DayOfWeek");
static_assert(offsetof(Date::Parser, TZA) == 24, "TZA");
static_assert(offsetof(Date::Parser, Hour) == 28, "Hour");
static_assert(offsetof(Date::Parser, Minute) == 32, "Minute");
static_assert(offsetof(Date::Parser, Sec) == 36, "Sec");

// src: PC_PDB_2019 0x142166f70
Date::Parser::Parser(const char *str)
    : Valid(true), HasYear(false), HasMonth(false), HasDay(false), HasTime(false), HasTZA(false), Month(-1), Day(-1),
      Year(-1), DayOfWeek(-1), TZA(0), Hour(0), Minute(0), Sec(0)
{
    int val;
    while (*str)
    {
        str = skipDelimiters(str);
        if (!*str)
            break;
        if (*str == '-')
        {
            if (HasYear)
            {
                Valid = false;
                return;
            }
            str = parseInteger(str, Year);
            Year = -Year;
            HasYear = true;
            ++str;
        }
        else if (isDigit(*str))
        {
            str = parseInteger(str, val);
            str = skipDelimiters(str);
            if (*str == ':')
            {
                if (HasTime)
                {
                    Valid = false;
                    return;
                }
                HasTime = true;
                Hour = val;
                ++str;
                str = skipDelimiters(str);
                if (isDigit(*str))
                {
                    str = parseInteger(str, Minute);
                    if (*str == ':')
                    {
                        ++str;
                        str = skipDelimiters(str);
                        if (isDigit(*str))
                            str = parseInteger(str, Sec);
                    }
                }
            }
            else if (*str == '/')
            {
                if (HasYear)
                {
                    Valid = false;
                    return;
                }
                Month = val - 1;
                ++str;
                str = skipDelimiters(str);
                if (!isDigit(*str))
                {
                    Valid = false;
                    return;
                }
                str = parseInteger(str, Day);
                str = skipDelimiters(str);
                if (*str != '/')
                {
                    Valid = false;
                    return;
                }
                ++str;
                str = skipDelimiters(str);
                if (!isDigit(*str))
                {
                    Valid = false;
                    return;
                }
                str = parseInteger(str, Year);
                HasYear = HasMonth = HasDay = true;
            }
            else
            {
                if (!HasDay)
                {
                    if (val > 31)
                    {
                        if (!HasYear)
                        {
                            HasYear = true;
                            Year = val;
                        }
                        else
                        {
                            Valid = false;
                            return;
                        }
                    }
                    else
                    {
                        HasDay = true;
                        Day = val;
                    }
                }
                else
                {
                    if (!HasYear)
                    {
                        HasYear = true;
                        Year = val;
                    }
                    else
                    {
                        Valid = false;
                        return;
                    }
                }
            }
        }
        else
        {
            const char *end = str;
            while (*end > ' ' && *end != ',' && *end != '-')
                ++end;
            StringType type = interpretDateString(str, end - str, &val);
            int sign = 1;
            str = end;
            switch (type)
            {
            case Unknown:
                Valid = false;
                return;
            case MonthName:
                if (HasMonth)
                {
                    Valid = false;
                    return;
                }
                HasMonth = true;
                Month = val;
                break;
            case WeekdayName:
                if (DayOfWeek != -1)
                {
                    Valid = false;
                    return;
                }
                DayOfWeek = val;
                break;
            case GMT: {
                if (HasTZA)
                {
                    Valid = false;
                    return;
                }
                if (*str != '+' && *str != '-')
                {
                    Valid = false;
                    return;
                }
                if (*str == '-')
                    sign = -1;
                ++str;
                if (*str < '0' || *str > '9')
                {
                    Valid = false;
                    return;
                }
                str = parseInteger(str, val);
                HasTZA = true;
                TZA = (val / 100 * 60 + val % 100) * sign * 60000;
                break;
            }
            case UTC:
                if (HasTZA)
                {
                    Valid = false;
                    return;
                }
                HasTZA = true;
                break;
            case PM:
                if (!HasTime || Hour > 12)
                {
                    Valid = false;
                    return;
                }
                if (Hour != 12)
                    Hour += 12;
                break;
            case AM:
                if (!HasTime || Hour > 12)
                {
                    Valid = false;
                    return;
                }
                if (Hour == 12)
                    Hour = 0;
                break;
            }
        }
    }
    if (!HasYear || !HasMonth || !HasDay)
        Valid = false;
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142166f70
