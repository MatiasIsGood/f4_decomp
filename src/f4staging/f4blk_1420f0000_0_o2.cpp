// src/f4staging/f4blk_1420f0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>

// @f4 0x1420f0190
namespace f4m_1420f0190 {
extern "C" {
extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142eb43c0[];
}

extern "C" void FUN_141b426a0(void*);

struct FunctionHandler
{
    void* volatile vftable;
    uint32_t volatile refCount;
};

struct Value
{
    void* volatile m0;
    uint32_t volatile m8;
    uint64_t volatile m10;
    uint64_t volatile m18;
};

struct BSFixedStringCS
{
    void* m0;
};

struct BSGFxFunctionHandler : FunctionHandler
{
    Value FlashTarget;
    Value OriginalFunctionDefinition;
    BSFixedStringCS FuncName;
    void* volatile pOwner;

    BSGFxFunctionHandler* FUN_1420f0190();
};

BSGFxFunctionHandler* BSGFxFunctionHandler::FUN_1420f0190()
{
    vftable = DAT_142d274a0;
    refCount = 1;
    vftable = DAT_142eb43c0;
    FlashTarget.m0 = 0;
    FlashTarget.m8 = 0;
    OriginalFunctionDefinition.m0 = 0;
    OriginalFunctionDefinition.m8 = 0;
    FUN_141b426a0(&FuncName);
    pOwner = 0;
    return this;
}
}   // namespace f4m_1420f0190

// @f4 0x1420f01f0
namespace f4m_1420f01f0 {
class BSFixedStringCS
{
public:
    ~BSFixedStringCS() throw();
    void* pData;
};

class BSGFxFunctionBase;

namespace Scaleform {

class RefCountVImpl_FUN_14210ead0
{
public:
    virtual ~RefCountVImpl_FUN_14210ead0();
    uint64_t refCount;
};

namespace GFx {

class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* data) throw();
    };

    ~Value() throw()
    {
        if (IsManagedValue())
        {
            pObjectInterface->ObjectRelease(this, mData);
            pObjectInterface = 0;
        }
        Type = 0;
    }

    bool IsManagedValue() const { return ((uint32_t)Type >> 6) & 1; }

    ObjectInterface* pObjectInterface;  // 0x00
    uint32_t Type;                      // 0x08
    void* mData;                        // 0x10
    uint64_t dataAux;                   // 0x18
};

class FunctionHandler : public RefCountVImpl_FUN_14210ead0
{
public:
    virtual ~FunctionHandler() throw() {}
    virtual void Call(void* params);
};

}
}

class BSGFxFunctionHandler : public Scaleform::GFx::FunctionHandler
{
public:
    virtual ~BSGFxFunctionHandler() throw();
    virtual void Call(void* params);

    Scaleform::GFx::Value FlashTarget;                  // 0x10
    Scaleform::GFx::Value OriginalFunctionDefinition;   // 0x30
    BSFixedStringCS FuncName;                           // 0x50
    BSGFxFunctionBase* pOwner;                          // 0x58
};

// src: PC_PDB_2019 0x1420f01f0
BSGFxFunctionHandler::~BSGFxFunctionHandler() throw()
{
}
}   // namespace f4m_1420f01f0

// @f4 0x1420f03c0
namespace f4m_1420f03c0 {
// src: PC_PDB_2019 0x1420f03c0

namespace Scaleform { namespace GFx {

class Value
{
public:
    enum ValueTypeControl
    {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask   = VTC_ConvertBit | 0x0F
    };

    enum ValueType
    {
        VT_Undefined     = 0x00,
        VT_DisplayObject = 0x0A
    };

    union ValueUnion
    {
        int          IValue;
        unsigned int UIValue;
        double       NValue;
        bool         BValue;
        void*        pData;
    };

    class ObjectInterface
    {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    ValueType GetType() const      { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const   { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const    { return ((Type >> 6) & 1) != 0; }

    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }
    void SetUndefined() { ChangeType(VT_Undefined); }

private:
    void ChangeType(ValueType type)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = type;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = nullptr;
    }

    ObjectInterface* pObjectInterface;  // 0x00
    unsigned int     Type;              // 0x08
    ValueUnion       mValue;            // 0x10
    void*            DataAux;           // 0x18
};

// RefCountBase<FunctionHandler>: vtable + refcount.
class FunctionHandler
{
public:
    virtual ~FunctionHandler();
    int RefCount;  // 0x08
};

}} // namespace Scaleform::GFx

class BSFixedStringCS
{
public:
    const char* QString() const;
private:
    void* pData;
};

class BSGFxFunctionBase;

class BSGFxFunctionHandler : public Scaleform::GFx::FunctionHandler
{
public:
    void ClearFunctionHandler();

    Scaleform::GFx::Value FlashTarget;                 // 0x10
    Scaleform::GFx::Value OriginalFunctionDefinition;  // 0x30
    BSFixedStringCS       FuncName;                    // 0x50
    BSGFxFunctionBase*    pOwner;                      // 0x58
};

void BSGFxFunctionHandler::ClearFunctionHandler()
{
    FlashTarget.SetMember(FuncName.QString(), OriginalFunctionDefinition);
    pOwner = nullptr;
    FlashTarget.SetUndefined();
    OriginalFunctionDefinition.SetUndefined();
}
}   // namespace f4m_1420f03c0

// @f4 0x1420f0470
namespace f4m_1420f0470 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x8
};

// An object with an optional part at +0x58.  src: reasoned name
struct Owner {
    char unknown000[0x58];
    Part* part;

    void FUN_1420f0470(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::FUN_1420f0470(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_1420f0470

// @f4 0x1420f0490
namespace f4m_1420f0490 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1420f0490 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_146577eb0;
extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142eb43c0[];
extern uint8_t DAT_142eb43d8[];
void FUN_141b426a0(uint8_t*);
void FUN_141b42770(uint8_t*, uint8_t*);
void FUN_1420f0290(uint8_t*, uint8_t*, uint8_t*, uint8_t*);

struct Vol1420f0490_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

struct Vol1420f0490_0_uint64_t
{
    uint64_t volatile f;
};

uint64_t FUN_1420f0490(uint8_t* a0, uint64_t a1, uint64_t a2, uint64_t a3)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    uint64_t t4;
    *(uint64_t*)(a0) = (uint64_t)DAT_142eb43d8;
    t0 = DAT_146577eb0;
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50))(t0, (0 + 0x60), 0);
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50);
    if ((r2 != (uint64_t)0)) {
        *(uint64_t*)((uint8_t*)(uint8_t*)r2) = (uint64_t)DAT_142d274a0;
        ((Vol1420f0490_8_uint32_t*)((uint8_t*)(uint8_t*)r2))->f = 1;
        ((Vol1420f0490_0_uint64_t*)((uint8_t*)(uint8_t*)r2))->f = (uint64_t)DAT_142eb43c0;
        ((uint64_t*)((uint8_t*)(uint8_t*)r2 + 0x10))[0] = (uint64_t)0;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x18) = 0;
        *(uint64_t*)((uint8_t*)(uint8_t*)r2 + 0x30) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x38) = 0;
        FUN_141b426a0((uint8_t*)(r2 + (uint64_t)0x50));
        *(uint64_t*)((uint8_t*)(uint8_t*)r2 + 0x58) = (uint64_t)0;
        v0 = r2;
    } else {
        v0 = 0;
    }
    *(uint64_t*)(a0 + 0x8) = v0;
    FUN_141b42770((a0 + 0x10), (uint8_t*)a2);
    t4 = *(uint64_t*)(a0 + 0x8);
    *(uint64_t*)(a0 + 0x18) = a1;
    FUN_1420f0290((uint8_t*)t4, a0, (uint8_t*)a2, (uint8_t*)a3);
    return (uint64_t)a0;
}
}   // namespace f4m_1420f0490

// @f4 0x1420f0560
namespace f4m_1420f0560 {
extern "C" void* DAT_142eb43d8;
extern "C" void FUN_1420f03c0(void* self);
extern "C" void FUN_141b427e0(void* self);
extern "C" void FUN_14210ec90(void* self);

struct BSGFxFunctionBase_1420f0560 {
    void* vtable;
    void* unk08;
    uint64_t unk10;
};

extern "C" void FUN_1420f0560(BSGFxFunctionBase_1420f0560* self)
{
    self->vtable = &DAT_142eb43d8;
    FUN_1420f03c0(self->unk08);
    FUN_141b427e0(&self->unk10);
    if (self->unk08 != nullptr) {
        FUN_14210ec90(self->unk08);
    }
}
}   // namespace f4m_1420f0560

// @f4 0x1420f05c0
namespace f4m_1420f05c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_142eb43d8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b427e0(void*);
void* FUN_1420f03c0(void*, int);
void* FUN_14210ec90(void*);

void* FUN_1420f05c0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb43d8;
    FUN_1420f03c0(apArg1->m8, apArg2);
    FUN_141b427e0(&apArg1->m10);
    if (apArg1->m8 != 0)
    {
        FUN_14210ec90(apArg1->m8);
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1420f05c0

// @f4 0x1420f0640
namespace f4m_1420f0640 {
extern "C" void FUN_1420f01f0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_1420f0640(unsigned int flag);
};

void *ObjectStub::FUN_1420f0640(unsigned int flag)
{
    FUN_1420f01f0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_1420f0640

// @f4 0x1420f0690
namespace f4m_1420f0690 {
void FUN_141b42740(void* str, const char* text); // constructs a fixed string

// src: reasoned
struct NamedValue_1420f0690
{
    NamedValue_1420f0690(const char* name, void* object, uint32_t value);

    uint8_t  name[8]; // 0x00
    void*    object;  // 0x08
    uint32_t value;   // 0x10
};

// Constructor.
NamedValue_1420f0690::NamedValue_1420f0690(const char* n, void* o, uint32_t v)
{
    FUN_141b42740(name, n);
    object = o;
    value = v;
}
}   // namespace f4m_1420f0690

// @f4 0x1420f06d0
namespace f4m_1420f06d0 {
// Initialises the array allocator.  src: BSTArray
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* alloc);
// Initialises the array size.  src: BSTArray
extern "C" void FUN_141b10d00(BSTArrayBase* base);

// A dynamic array built from the engine's allocator/base pair.  src: reasoned name
template <class T>
struct DynamicArray
{
    BSTArrayHeapAllocator alloc;   // +0x00
    BSTArrayBase          base;    // +0x10

    DynamicArray()
    {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

// The object owning one array.  src: reasoned name
struct Object
{
    uint64_t      field0;   // +0x00
    uint32_t      field8;   // +0x08
    uint8_t       pad0c[0x14];
    DynamicArray<int> array;   // +0x20

    Object();
};

// Constructs the object and its array.  src: reasoned name
Object::Object() : field0(0), field8(0)
{
}
}   // namespace f4m_1420f06d0

// @f4 0x1420f0710
namespace f4m_1420f0710 {
struct FUN_1420f0710_Params {
    uint8_t base[8];
    void* second;
    uint32_t third;
};

struct FUN_1420f0710_Object {
    void* first;
    uint32_t count;
    uint8_t reserved[0x14];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void* FUN_141b42900(FUN_1420f0710_Params* params);
void FUN_1420ff480(void* owner, FUN_1420f0710_Object* object, void* name, void* second, uint32_t third);
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// Constructor: clears the header, builds the object from the parameters and initialises the trailing array.
FUN_1420f0710_Object* FUN_1420f0710(FUN_1420f0710_Object* object, void* owner, FUN_1420f0710_Params* params)
{
    object->first = 0;
    object->count = 0;
    FUN_1420ff480(owner, object, FUN_141b42900(params), params->second, params->third);
    FUN_141b10fd0(&object->allocator);
    FUN_141b10d00(&object->base);
    return object;
}
}   // namespace f4m_1420f0710

// @f4 0x1420f0780
namespace f4m_1420f0780 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

namespace Scaleform { namespace GFx {

class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectAddRef(Value* value, void* object);
    };

    enum { VTC_ManagedBit = 0x40 };

    union ValueUnion
    {
        int NValue;
        unsigned int UNValue;
        double DNValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue())
            AcquireManagedValue(src);
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

} }

class UsesBSGFXFunctionHandler
{
public:
    UsesBSGFXFunctionHandler() {}

    BSTArrayHeapAllocator_FUN_141b10fd0 allocator;
    BSTArrayBase_FUN_141b10d00 base;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler
{
public:
    BSGFxObject(const Scaleform::GFx::Value& arValue);
};

// src: PC_PDB_2019 0x1420f0780
BSGFxObject::BSGFxObject(const Scaleform::GFx::Value& arValue)
    : Scaleform::GFx::Value(arValue)
{
}
}   // namespace f4m_1420f0780

// @f4 0x1420f0840
namespace f4m_1420f0840 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    ~Value();

private:
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union ValueUnion {
        const char* string;
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};
}
}

extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern "C" void FUN_141b10d00(BSTArrayBase* array);

class BSGFxFunctionBase;

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase base;
};

class UsesBSGFXFunctionHandler {
    BSTArray<std::unique_ptr<BSGFxFunctionBase>, BSTArrayHeapAllocator> functions;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    BSGFxObject(const Scaleform::GFx::Value& arFlashObject, const char* apRelativePathToMember);

protected:
    static Scaleform::GFx::Value AcquireFlashObjectByMemberName(const Scaleform::GFx::Value& arFlashObject,
                                                                const char* apRelativePathToMember);
};

// src: PC_PDB_2019 0x1420f0840
BSGFxObject::BSGFxObject(const Scaleform::GFx::Value& arFlashObject, const char* apRelativePathToMember)
    : Value(AcquireFlashObjectByMemberName(arFlashObject, apRelativePathToMember)) {}
}   // namespace f4m_1420f0840

// @f4 0x1420f0880
namespace f4m_1420f0880 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    explicit Value(const char* text) : pObjectInterface(nullptr) {
        mValue.string = text;
        Type = VT_String;
    }
    ~Value();

private:
    enum ValueType { VT_String = 6 };
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union ValueUnion {
        const char* string;
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};
}
}

extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern "C" void FUN_141b10d00(BSTArrayBase* array);

class BSGFxFunctionBase;

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase base;
};

class UsesBSGFXFunctionHandler {
    BSTArray<std::unique_ptr<BSGFxFunctionBase>, BSTArrayHeapAllocator> functions;
};

class BSFixedStringCS {
public:
    const char* QString() const;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    explicit BSGFxObject(const BSFixedStringCS& text);
};

// src: PC_PDB_2019 0x1420f0880
BSGFxObject::BSGFxObject(const BSFixedStringCS& text) : Value(text.QString()) {}
}   // namespace f4m_1420f0880

// @f4 0x1420f0a60
namespace f4m_1420f0a60 {
void FUN_1420b1d20(void* a, void* b, void* c, void* d, void* e, uint64_t f, bool g);

struct Object_1420f0a60
{
    void FUN_1420f0a60(void* a, void* b, void* c, uint32_t d);

    void*    unk00; // 0x00
    uint32_t flags; // 0x08
    void*    unk10; // 0x10
};

void Object_1420f0a60::FUN_1420f0a60(void* a, void* b, void* c, uint32_t d)
{
    FUN_1420b1d20(unk00, unk10, b, a, c, d, (flags & 0x8f) == 10);
}
}   // namespace f4m_1420f0a60

// @f4 0x1420f0aa0
namespace f4m_1420f0aa0 {
void FUN_1420b1d20(char*, char*, char*, char*, char*, char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1420f0aa0(char* arg0, char* arg1, char* arg2)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
    char* value3 = *reinterpret_cast<char**>(arg0);
    uint32_t value4 = value1 & 0x8f;
    bool value5 = value4 == 0xA;
    FUN_1420b1d20(value3, value2, arg2, arg1, 0, 0, value5);
}
}   // namespace f4m_1420f0aa0

// @f4 0x1420f0ae0
namespace f4m_1420f0ae0 {
void FUN_1420afcb0(void* first, void* second, void* arg, bool kind);

// Reasoned: forwards with whether the masked type (0x08 & 0x8f) is 10.
struct FUN_1420f0ae0_Object
{
    void FUN_1420f0ae0(void* arg);

    void*    first;  // 0x00
    uint32_t flags;  // 0x08
    void*    second; // 0x10
};

void FUN_1420f0ae0_Object::FUN_1420f0ae0(void* arg)
{
    FUN_1420afcb0(first, second, arg, (flags & 0x8f) == 0xa);
}
}   // namespace f4m_1420f0ae0

// @f4 0x1420f0b10
namespace f4m_1420f0b10 {
struct Object {
    void* unknown000;
    uint32_t unknown008;
    uint8_t unknown00c[4];
    void* unknown010;
};

void FUN_1420a8060(void* object, void* target, void* source, void* context, bool condition);

void FUN_1420f0b10(Object* object, void* source, void* context)
{
    uint32_t flags = object->unknown008;
    void* destination = object->unknown010;
    void* target = object->unknown000;
    FUN_1420a8060(target, destination, source, context, (flags & 0x8f) == 0xa);
}
}   // namespace f4m_1420f0b10

// @f4 0x1420f0b50
namespace f4m_1420f0b50 {
struct Object {
    void* unknown000;
    uint32_t unknown008;
    uint8_t unknown00c[4];
    void* unknown010;
};

void FUN_1420d05e0(void* object, void* target, void* source, void* context, bool condition);

void FUN_1420f0b50(Object* object, void* source, void* context)
{
    uint32_t flags = object->unknown008;
    void* destination = object->unknown010;
    void* target = object->unknown000;
    FUN_1420d05e0(target, destination, source, context, (flags & 0x8f) == 0xa);
}
}   // namespace f4m_1420f0b50

// @f4 0x1420f0b90
namespace f4m_1420f0b90 {
struct Object {
    void* unknown000;
    uint32_t unknown008;
    uint8_t unknown00c[4];
    void* unknown010;
};

void FUN_1420d05e0(void* object, void* target, void* source, void* context, bool condition);

void FUN_1420f0b90(Object* object, void* source, void* context)
{
    uint32_t flags = object->unknown008;
    void* destination = object->unknown010;
    void* target = object->unknown000;
    FUN_1420d05e0(target, destination, source, context, (flags & 0x8f) == 0xa);
}
}   // namespace f4m_1420f0b90

// @f4 0x1420f0bd0
namespace f4m_1420f0bd0 {
namespace Scaleform
{
namespace GFx
{

// src: Scaleform GFx 4 SDK (layout and type codes)
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_Int = 0x03,
        VT_Number = 0x05,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A,

        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    class ObjectInterface
    {
    public:
        uint32_t FUN_1420a1e60(void* data) const throw();                                           // GetArraySize
        bool FUN_1420a8060(void* data, const char* name, Value* value, bool isDisplayObject) const throw();   // GetMember
        void FUN_1420b9c80(Value* value, void* data) throw();                                       // ObjectRelease
    };

    union ValueUnion
    {
        int32_t IValue;
        uint32_t UValue;
        double NValue;
        void* pData;
    };

    Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value() throw()
    {
        if (IsManagedValue())
            pObjectInterface->FUN_1420b9c80(this, mValue.pData);
    }

    bool IsManagedValue() const { return ((uint32_t)Type >> 6) & 1; }
    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

    uint32_t GetUInt() const
    {
        ValueType type = GetType();
        if (type == VT_Int)
            return mValue.IValue;
        if (type == VT_Number)
            return (uint32_t)mValue.NValue;
        return mValue.UValue;
    }

    ObjectInterface* pObjectInterface;  // 0x00
    ValueType Type;                     // 0x08
    ValueUnion mValue;                  // 0x10
};

}
}

// The element count of an array value; for other objects, their "length" member.
uint32_t FUN_1420f0bd0(const Scaleform::GFx::Value* value)
{
    using Scaleform::GFx::Value;
    if (value->GetType() == Value::VT_Array)
        return value->pObjectInterface->FUN_1420a1e60(value->mValue.pData);
    else
    {
        Value length;
        value->pObjectInterface->FUN_1420a8060(value->mValue.pData, "length", &length, value->IsDisplayObject());
        return length.GetUInt();
    }
}
}   // namespace f4m_1420f0bd0

// @f4 0x1420f0c80
namespace f4m_1420f0c80 {
struct ScriptValue {
    void* context;
    uint32_t flags;
    void* object;
};

extern const char DAT_142d1af10[];
extern const char DAT_142d1ab60[];
int32_t FUN_1420f0bd0(ScriptValue* value);
void FUN_1420c74f0(void* context, void* object, uint32_t start, int32_t count);
uint32_t FUN_1420f0f90(ScriptValue* value, const char* name);
void FUN_1420f15d0(ScriptValue* value, const char* name, uint32_t start, uint32_t count);

// Empties an array value: arrays are cleared directly, other objects get splice(0, length).
void FUN_1420f0c80(ScriptValue* value) {
    uint32_t kind = value->flags & 0x8f;
    if (kind == 9) {
        if (FUN_1420f0bd0(value)) {
            FUN_1420c74f0(value->context, value->object, 0, -1);
        }
    } else if ((kind == 8 || kind == 9 || kind == 10 || kind == 11) && kind != 9) {
        FUN_1420f15d0(value, DAT_142d1ab60, 0, FUN_1420f0f90(value, DAT_142d1af10));
    }
}
}   // namespace f4m_1420f0c80

// @f4 0x1420f0d00
namespace f4m_1420f0d00 {
class Value;
class ObjectInterface;

void FUN_1420c2970(ObjectInterface* objects, void* data, const Value* value);
void FUN_1420b9c30(ObjectInterface* objects, Value* value, void* data);

// What a value holds: a pointer to its data and one more word.
struct ValueData {
    void* data;
    uint64_t aux;
};

// A value passed between the game and the user-interface scripts.  src: Scaleform SDK naming
class Value {
public:
    enum {
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    Value(const Value& other) : objects(0), type(other.type)
    {
        value = other.value;
        if (other.IsManagedValue()) {
            AcquireManagedValue(other);
        }
    }

    uint32_t GetType() const { return type & VTC_TypeMask; }
    bool IsManagedValue() const { return (type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsObject() const
    {
        return GetType() == VT_Object || GetType() == VT_DisplayObject || GetType() == VT_Closure;
    }

    void AcquireManagedValue(const Value& other)
    {
        objects = other.objects;
        FUN_1420b9c30(objects, this, value.data);
    }

    void FUN_1420f0d00(const Value& item);

    ObjectInterface* objects;
    uint32_t type;
    ValueData value;
};

// Calls a script method of an object with one argument.
void FUN_140ad6140(Value* object, const char* method, Value argument);

// Appends an item: directly for an array, through the script method "push" for other objects.
void Value::FUN_1420f0d00(const Value& item)
{
    if (IsArray()) {
        FUN_1420c2970(objects, value.data, &item);
    } else if (IsObject()) {
        FUN_140ad6140(this, "push", item);
    }
}
}   // namespace f4m_1420f0d00

// @f4 0x1420f0dc0
namespace f4m_1420f0dc0 {
class ObjectInterface;

// A Scaleform value: its interface, its type (low bits 0x8f; 10: display object) and its data.  src: modding community (F4SE GFxValue)
class GFxValue {
public:
    enum {
        kType_Undefined = 0,
        kType_DisplayObject = 10,
        kMask_Type = 0x8F
    };

    uint32_t GetType() const { return type & kMask_Type; }
    bool IsDisplayObject() const { return GetType() == kType_DisplayObject; }

    ObjectInterface* objectInterface;
    uint32_t type;
    uint32_t unk0C;
    void* data;
    void* unk18;
};

void FUN_1420a8060(ObjectInterface* objectInterface, void* data, const char* name, GFxValue* value, bool isDisplayObject);

// Reads a member of a Scaleform object into the child value (undefined first, in case there is none).  src: modding community (F4SE 0.6.23)
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* path)
{
    child.objectInterface = 0;
    child.type = GFxValue::kType_Undefined;
    FUN_1420a8060(parent->objectInterface, parent->data, path, &child, parent->IsDisplayObject());
    return &child;
}
}   // namespace f4m_1420f0dc0

// @f4 0x1420f0e00
namespace f4m_1420f0e00 {
void FUN_1420f13b0(void*, void*);

void* FUN_1420f0e00(void* apArg1, void* apArg2)
{
    FUN_1420f13b0(apArg2, apArg1);
    return apArg2;
}
}   // namespace f4m_1420f0e00

// @f4 0x1420f0ea0
namespace f4m_1420f0ea0 {
struct MovieObjectInterface;

struct MovieValue
{
    MovieObjectInterface* objectInterface;
    uint32_t type;
    union
    {
        bool boolean;
        void* managedData;
    } payload;

    bool IsManaged() const
    {
        return (type >> 6) & 1;
    }
};

void FUN_1420a8060(MovieObjectInterface* objectInterface, void* object, const char* name,
                   MovieValue* result, bool displayObject);
void FUN_1420b9c80(MovieObjectInterface* objectInterface, MovieValue* value, void* managedData);

bool FUN_1420f0ea0(const MovieValue* object, const char* name)
{
    MovieValue result;
    result.objectInterface = 0;
    result.type = 0;
    FUN_1420a8060(object->objectInterface, object->payload.managedData, name, &result,
                  (object->type & 0x8f) == 10);
    bool value = result.payload.boolean;
    if (result.IsManaged())
        FUN_1420b9c80(result.objectInterface, &result, result.payload.managedData);
    return value;
}
}   // namespace f4m_1420f0ea0

// @f4 0x1420f0f10
namespace f4m_1420f0f10 {
struct ObjectInterface;
struct GFxValue;

bool FUN_1420a8060(ObjectInterface* objects, void* data, const char* name, GFxValue* value, bool isDisplayObject) throw();
void FUN_1420b9c80(ObjectInterface* objects, GFxValue* value, void* data) throw();

// Scaleform value (GFx::Value layout): owning interface, type tag, payload.
struct GFxValue
{
    enum
    {
        kTypeMask = 0x8f,
        kInt = 4,
        kNumber = 5,
        kDisplayObject = 10,
        kManagedBit = 0x40
    };

    ObjectInterface* objectInterface;
    uint32_t type;  // 0x08
    union
    {
        int intValue;
        double numberValue;
        void* data;
    } value;        // 0x10

    GFxValue() : objectInterface(0), type(0) {}
    ~GFxValue()
    {
        if (IsManaged())
            FUN_1420b9c80(objectInterface, this, value.data);
    }

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }
    uint32_t GetType() const { return type & kTypeMask; }
    bool IsDisplayObject() const { return GetType() == kDisplayObject; }

    bool GetMember(const char* name, GFxValue* result) const
    {
        return FUN_1420a8060(objectInterface, value.data, name, result, IsDisplayObject());
    }

    int GetInt() const
    {
        uint32_t kind = GetType();
        if (kind == kInt)
            return value.intValue;
        if (kind == kNumber)
            return (int)value.numberValue;
        return value.intValue;
    }
};

// Reads a named member of a Scaleform object as an integer.
int FUN_1420f0f10(const GFxValue* object, const char* name)
{
    GFxValue member;
    object->GetMember(name, &member);
    return member.GetInt();
}
}   // namespace f4m_1420f0f10

// @f4 0x1420f0f90
namespace f4m_1420f0f90 {
struct Source_FUN_1420f0f90 {
    void* owner;
    uint32_t flags;
    uint32_t unk0c;
    void* item;
};

struct Value_FUN_1420f0f90 {
    void* ptr;
    uint32_t type;
    uint32_t unk0c;
    union {
        int32_t i;
        double d;
        void* p;
    } v;
};

void FUN_1420a8060(void* owner, void* item, void* arg, Value_FUN_1420f0f90* out, bool flag);
void FUN_1420b9c80(void* ptr, Value_FUN_1420f0f90* value, void* data);

int32_t FUN_1420f0f90(Source_FUN_1420f0f90* src, void* arg) {
    Value_FUN_1420f0f90 val;
    val.ptr = 0;
    val.type = 0;
    FUN_1420a8060(src->owner, src->item, arg, &val, (src->flags & 0x8f) == 0xa);
    uint32_t t = val.type;
    uint32_t kind = t & 0x8f;
    int32_t result;
    if (kind == 3) {
        result = val.v.i;
    } else if (kind == 5) {
        result = (int32_t)(int64_t)val.v.d;
    } else {
        result = val.v.i;
    }
    if ((bool)((t >> 6) & 1)) {
        FUN_1420b9c80(val.ptr, &val, val.v.p);
    }
    return result;
}
}   // namespace f4m_1420f0f90
