// src/f4staging/f4blk_1412f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1412f1010
namespace f4m_1412f1010 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412f1010(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412f1010

// @f4 0x1412f1090
namespace f4m_1412f1090 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412f1090(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412f1090

// @f4 0x1412f1100
namespace f4m_1412f1100 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* FUN_141b41fe0(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* FUN_1426fcb40(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* FUN_1426fcb80(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* FUN_1426fcc40(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t FUN_1426ed210(Object* object);
// Destroys the object's contents.
void FUN_1426ebfa0(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(ObjectPool* pool, int32_t* initState);
void FUN_141b0f2e0(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && FUN_1426ed210(object) == 0)
        {
            FUN_1426ebfa0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void FUN_1426f0960(Variable* variable);
// Stores an object in the variable.
void FUN_1426ef120(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void FUN_1412f2590(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable FUN_1412f1100(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x40, typeInfo))
                source = FUN_1426fcb40(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = FUN_1426fcc40(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = FUN_141b41fe0(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            FUN_1412f2590(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = FUN_1426fcb80(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            FUN_1426f0960(&previous);
            FUN_1426ef120(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_1412f1100

// @f4 0x1412f19e0
namespace f4m_1412f19e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1412f19e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412f19e0

// @f4 0x1412f1a00
namespace f4m_1412f1a00 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1412f1a00(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412f1a00

// @f4 0x1412f1a30
namespace f4m_1412f1a30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412f1a30(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1412f1a30

// @f4 0x1412f1a80
namespace f4m_1412f1a80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412f1a80(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1412f1a80

// @f4 0x1412f1b00
namespace f4m_1412f1b00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412f1b00(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1412f1b00

// @f4 0x1412f1b50
namespace f4m_1412f1b50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412f1b50(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1412f1b50

// @f4 0x1412f1be0
namespace f4m_1412f1be0 {
struct Source_1412f1be0;

bool FUN_1412ef0f0(Source_1412f1be0* source, void** value) throw();
bool FUN_1412ed110(void* target, void* a, void* b, void* c) throw();
bool FUN_1412ed1f0(void* c) throw();

// Closure body: captures the success flag and the values it serializes.
struct Closure_1412f1be0
{
    int operator()(void** value, void** target);
    int FUN_1412f1be0(void** value, void** target);

    char* ok;                    // 0x00
    Source_1412f1be0* source;   // 0x08
    void* capture10;            // 0x10
    void* capture18;            // 0x18
    void* capture20;            // 0x20
};

int Closure_1412f1be0::FUN_1412f1be0(void** value, void** target)
{
    *ok = (*ok && FUN_1412ef0f0(source, value)) ? 1 : 0;
    void* object = *target;
    if (object)
        *ok = (*ok && FUN_1412ed110(object, capture10, capture18, capture20)) ? 1 : 0;
    else
        *ok = (*ok && FUN_1412ed1f0(capture20)) ? 1 : 0;
    return *ok != 0;
}
}   // namespace f4m_1412f1be0

// @f4 0x1412f1ca0
namespace f4m_1412f1ca0 {
void FUN_1412ed410(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1412f1ca0(char* arg0, char* arg1, char* arg2, char* arg3)
{
    *reinterpret_cast<uint8_t*>(arg3) = 0;
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        FUN_1412ed410(value1, value2);
        char* value4 = *reinterpret_cast<char**>(arg2);
        uint32_t value5 = *reinterpret_cast<uint32_t*>((value4 + 0x18));
        bool value6 = value5 == 0;
        *reinterpret_cast<uint8_t*>(arg3) = value6;
    }
    return 1;
}
}   // namespace f4m_1412f1ca0

// @f4 0x1412f1d90
namespace f4m_1412f1d90 {
bool FUN_1412efa10(void* a);
bool FUN_1412eddb0(void* a, void* b, void* c, void* d);
bool FUN_1412ede80(void* a);

struct ValidationVisitor
{
    uint8_t* result;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

uint32_t FUN_1412f1d90(ValidationVisitor* visitor, void* unused, void** item)
{
    *visitor->result = (*visitor->result != 0 && FUN_1412efa10(visitor->unk08)) ? 1 : 0;
    if (*item) {
        *visitor->result = (*visitor->result != 0 && FUN_1412eddb0(*item, visitor->unk10, visitor->unk18, visitor->unk20)) ? 1 : 0;
    } else {
        *visitor->result = (*visitor->result != 0 && FUN_1412ede80(visitor->unk20)) ? 1 : 0;
    }
    return *visitor->result != 0;
}
}   // namespace f4m_1412f1d90

// @f4 0x1412f1e50
namespace f4m_1412f1e50 {
void FUN_1412ee0c0(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1412f1e50(char* arg0, char* arg1, char* arg2, char* arg3)
{
    *reinterpret_cast<uint8_t*>(arg3) = 0;
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        FUN_1412ee0c0(value1, value2);
        char* value4 = *reinterpret_cast<char**>(arg2);
        uint32_t value5 = *reinterpret_cast<uint32_t*>((value4 + 0x18));
        bool value6 = value5 == 0;
        *reinterpret_cast<uint8_t*>(arg3) = value6;
    }
    return 1;
}
}   // namespace f4m_1412f1e50

// @f4 0x1412f1f40
namespace f4m_1412f1f40 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object2* m0;
    Object4* m8;
    void* m10;
    void* m18;
    void* m20;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    Object5* m0;
    void* m8;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual unsigned char vf2(void*, void*);
};

struct Object6
{
    Object7* m0;
};

struct Object7
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

unsigned char FUN_1412fb4c0(void*, void*, void*, void*, void*, void*);
unsigned char FUN_14135bf30(void*);

unsigned int FUN_1412f1f40(Object* apArg1, Object3* apArg2, Object6* apArg3)
{
    StackObj30 tmp;
    __int64 tmp2;
    int value;
    int value6;
    void* value2;
    void* value3;
    void* value4;
    void* value5;
    int value7;
    if (apArg1->m0->m0 != 0)
    {
        if ((apArg1->m8->m0->vf2(apArg1->m8->m8, apArg2->m0)) != 0)
        {
            value = 0 + 1;
            goto L_47;
        }
    }
    value = 0;
    L_47: ;
    value2 = apArg1->m0;
    apArg1->m0->m0 = value;
    if (apArg3->m0 != 0)
    {
        if (apArg1->m0->m0 != 0)
        {
            value3 = &apArg3->m0->m8;
            value4 = apArg1->m10;
            value5 = apArg1->m18;
            tmp.m0 = apArg1->m20;
            tmp.m8 = value4;
            if ((FUN_1412fb4c0(value3, &tmp2, &tmp, value4, value5, apArg1->m20)) != 0)
            {
                value6 = 0 + 1;
                goto L_95;
            }
        }
        value6 = 0;
        L_95: ;
        apArg1->m0->m0 = value6;
    }
    else
    {
        value7 = 0 + 1;
        if (apArg1->m0->m0 == 0 || FUN_14135bf30(apArg1->m20) == 0)
        {
            value7 = 0;
        }
        apArg1->m0->m0 = value7;
    }
    return (apArg1->m0->m0 != 0);
}
}   // namespace f4m_1412f1f40
