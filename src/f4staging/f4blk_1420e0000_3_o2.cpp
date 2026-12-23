// src/f4staging/f4blk_1420e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420e31a0
namespace f4m_1420e31a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint32_t m0;
    uint8_t pad4[0x4];
    Object2* m8;
    void* m10;
    void* m18;
};

struct Object2
{
    int32_t m0;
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object*);
};

struct Object4
{
    uint8_t pad0[0x40];
    Object* m40;
};

struct Object5
{
    uint8_t m0;
};

extern Object3* DAT_146577eb0;
extern "C" Object5* FUN_142078590(void*, void*, void*, void*);
extern "C" void FUN_1420ce7d0(void*, uint8_t);
extern "C" void FUN_1420c6890(void*);

void FUN_1420e31a0(Object4* apArg1)
{
    struct Stack
    {
        uint32_t m0;
        uint8_t pad4[0x4];
        Object* m8;
        void* m10;
        void* m18;
        Object* m20;
    };

    Stack stack;
    uint8_t result;
    uint8_t dummy;

    Object* value = apArg1->m40;
    uint32_t flags = value->m0;
    stack.m0 = flags;
    stack.m8 = *(Object**)((uint8_t*)value + 0x8);
    stack.m10 = *(void**)((uint8_t*)value + 0x10);
    stack.m18 = *(void**)((uint8_t*)value + 0x18);
    apArg1->m40 = (Object*)((uint8_t*)value - 0x20);
    stack.m20 = (Object*)((uint8_t*)value - 0x20);

    Object5* check = FUN_142078590(&dummy, &result, (Object*)((uint8_t*)value - 0x20), &stack);
    if (*(uint8_t*)check != 0)
    {
        FUN_1420ce7d0(stack.m20, result);
    }

    uint32_t valueFlags = stack.m0;
    if ((int)(valueFlags & 0x1f) > 9)
    {
        if (((uint8_t)(valueFlags >> 9) & 1) != 0)
        {
            Object* ref = stack.m8;
            if (--ref->m0 != 0)
            {
                return;
            }
            DAT_146577eb0->vf12(ref);
            return;
        }
        FUN_1420c6890(&stack);
    }
}
}   // namespace f4m_1420e31a0

// @f4 0x1420e32f0
namespace f4m_1420e32f0 {
// Minimal stand-ins for the Scaleform types this function touches.
namespace Scaleform {

struct MemoryHeap;

struct ASStringNode {
    char reserved[0x18];
    int refCount;
};

struct ASString {
    ASStringNode* node;
};

struct StringBuffer {
    char* data;
    size_t length;
    char reserved[0x20];
};

namespace GFx {

struct ASStringManager {
    char reserved[0x40];
    ASStringNode builtinNode;
    char reserved2[0x10];

    ASStringNode* CreateStringNode(const char* text, size_t length);
};

struct StringManagerHolder {
    char reserved[0x208];
    ASStringManager* manager;
};

namespace AS3 {

struct ValueStack {
    void* top;
};

struct CheckResult {
    bool Result;
    CheckResult(bool r) : Result(r) {}
    bool operator !() const { return !Result; }
    operator bool() const { return Result; }
};

struct Value {
    char reserved[0x10];
    ASString string;
};

class VM {
public:
    void exec_esc_xattr();

private:
    void* vtable;
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    char reserved0[5];
    StringManagerHolder& StringManagerRef;
    char reserved1[0x28];
    ValueStack OpStack;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" {
void FUN_1420810c0(void* self, const void* str);
bool* FUN_142087920(void* self, void* result, void* str);
void FUN_1421aca00(void* node);
void FUN_142122f90(void* buffer, void* heap);
void FUN_142123710(void* buffer);
void FUN_142185e50(void* buffer, const void* str);
void* FUN_1421ac390(void* manager, const char* text, size_t length);
}

extern Scaleform::MemoryHeap* DAT_146577eb0;
extern const char DAT_142c4bb83[];

// src: PC_PDB_2019 0x1420e32f0
void Scaleform::GFx::AS3::VM::exec_esc_xattr()
{
    CheckResult success(true);
    Scaleform::GFx::AS3::Value* value = static_cast<Scaleform::GFx::AS3::Value*>(OpStack.top);
    Scaleform::GFx::StringManagerHolder& managerRef = StringManagerRef;
    {
        Scaleform::ASString buf;
        buf.node = &managerRef.manager->builtinNode;
        ++buf.node->refCount;
        bool converted;
        bool* result = FUN_142087920(value, &converted, &buf);
        if (*result) {
            FUN_1420810c0(value, &buf);
        } else {
            success = false;
        }
        Scaleform::ASStringNode* bufNode = buf.node;
        if (--bufNode->refCount == 0) FUN_1421aca00(bufNode);
    }
    if (!success) return;

    Scaleform::StringBuffer escaped;
    FUN_142122f90(&escaped, DAT_146577eb0);
    {
        Scaleform::ASString text;
        text.node = value->string.node;
        ++text.node->refCount;
        FUN_142185e50(&escaped, &text);
        Scaleform::ASStringNode* textNode = text.node;
        if (--textNode->refCount == 0) FUN_1421aca00(textNode);
    }
    Scaleform::ASStringNode* node = static_cast<Scaleform::ASStringNode*>(
        FUN_1421ac390(managerRef.manager, escaped.data ? escaped.data : DAT_142c4bb83, escaped.length));
    {
        Scaleform::ASStringNode* wrappedNode = node;
        Scaleform::ASString wrapped;
        wrapped.node = wrappedNode;
        ++wrappedNode->refCount;
        FUN_1420810c0(value, &wrapped);
        if (--wrappedNode->refCount == 0) FUN_1421aca00(wrappedNode);
    }
    FUN_142123710(&escaped);
}
}   // namespace f4m_1420e32f0

// @f4 0x1420e34b0
namespace f4m_1420e34b0 {
class ASStringNode
{
public:
    void FUN_1421aca00();  // ReleaseNode

    uint8_t unk00[0x18];
    int32_t refCount;  // 18
};

struct ASString
{
    ASStringNode* node;

    void Release()
    {
        ASStringNode* current = node;
        if (--current->refCount == 0)
            current->FUN_1421aca00();
    }
};

class VM;

struct Error
{
    int32_t id;       // 00
    ASString message; // 08
};

Error* FUN_14205fb80(Error* error, int32_t id, VM& vm);

struct TypeInfo;
extern TypeInfo DAT_142ebe2d0;

class CheckResult
{
public:
    CheckResult(bool value) : result(value) {}
    bool result;
};

class Callable
{
public:
    virtual ~Callable();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual CheckResult Slot08(VM& vm, void* argument);

    uint8_t unk08[0x20];
    bool enabled;  // 28
};

class VM
{
public:
    void FUN_1420d8400(const Error& error, const TypeInfo& type);  // ThrowError
    void FUN_1420e34b0();

    uint8_t unk00[0x38];
    Callable* callable;  // 38
    void* argument;      // 40
};

void VM::FUN_1420e34b0()
{
    if (!callable->enabled) {
        Error error;
        FUN_1420d8400(*FUN_14205fb80(&error, 1001, *this), DAT_142ebe2d0);
        error.message.Release();
    } else {
        callable->Slot08(*this, argument);
    }
}
}   // namespace f4m_1420e34b0
