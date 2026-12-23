// src/f4staging/f4blk_142150000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421573b0
namespace f4m_1421573b0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;
class VM;
class MemoryHeap;
class StringManager;
class FlashUI;

namespace Classes {
namespace fl {
class Math;
}
}

class CheckResult {
public:
    ~CheckResult() {}
};

class Value {
public:
    struct Extra {
        void* ptr;
    };
    struct VU {
        union {
            void* object;
            double number;
        };
        double tail;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    CheckResult Convert2Number(double& out) const;
};

class GCGuard {
public:
    void* state;
};

template <typename T>
class SPtr {
public:
    T* ptr;
};

class ValueStack {
public:
    void* storage[4];
};

class ValueRegisterFile {
public:
    void* storage[5];
};

class ScopeStackStorage {
public:
    void* storage[4];
};

class VM {
public:
    virtual ~VM() {}

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    SPtr<VM> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ScopeStackStorage ScopeStack;
    bool HandleException;
};

template <typename C, int N, typename R, typename A1>
class ThunkFunc1 {
public:
    static void Func(const ThunkInfo& info, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

double FUN_1421ae900();

extern void (*DAT_14657d9d0)(Scaleform::GFx::AS3::Classes::fl::Math*, double*, double);
extern int DAT_14657d9d8;

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <>
// src: PC_PDB_2019 0x1421573b0
void ThunkFunc1<Classes::fl::Math, 7, double, double>::Func(const ThunkInfo& info, VM& vm, const Value& obj,
                                                             Value& result, unsigned int argc, const Value* argv)
{
    struct ThunkArgs {
        VM* vm;
        union {
            Value* result;
            double resultBits;
        };
        double res;
        double converted;
    };
    void* self = obj.value.object;
    double arg = FUN_1421ae900();
    ThunkArgs args;
    args.vm = &vm;
    args.result = &result;
    args.res = FUN_1421ae900();
    args.converted = arg;
    if (argc > 0) {
        argv->Convert2Number(args.converted);
        arg = args.converted;
    }
    if (!vm.HandleException) {
        DAT_14657d9d0(reinterpret_cast<Classes::fl::Math*>(reinterpret_cast<char*>(self) + DAT_14657d9d8),
                      &args.res, arg);
    }
    if (!args.vm->HandleException) {
        Value* out = args.result;
        out->value.number = args.res;
        out->Flags = (out->Flags & 0xffffffe4u) | 4u;
        out->value.tail = args.resultBits;
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1421573b0

// @f4 0x142157b20
namespace f4m_142157b20 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    uint8_t pad00[0x18];
    int32_t refCount;
};

struct ASString
{
    ASStringNode* pNode;
};

namespace AS3 {

struct Object;
struct Class;

struct Value
{
    unsigned long flags;
    uint8_t pad08[8];
    Object* object;
    uint8_t pad18[0x10];
};

struct StringManager
{
    ASString builtins[1];
};

struct XMLSupportVTable
{
    uint8_t pad00[0x58];
    void* (*getITraits)(void*);
};

struct XMLSupport
{
    XMLSupportVTable* vtable;
};

struct Error
{
    uint8_t pad00[8];
    ASString message;
};

struct VM
{
    uint8_t pad00[0x10];
    StringManager* stringManager;
    uint8_t pad18[0x20];
    XMLSupport* xmlSupport;
};

struct ThunkInfo;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

void* FUN_1420a3b70(void* traits);
Object* FUN_1420aab10(Class* cls);
bool FUN_1420b5fe0(Object* obj);
void FUN_14217e740(Object* obj, ASString* str);
void FUN_1420810c0(Value* result, const ASString& str);
Error* FUN_14205fb80(Error* err, int code, VM* vm);
void FUN_1420d8800(VM* vm, const Error* err);
void FUN_1421aca00(ASStringNode* node);

// src: PC_PDB_2019 0x142157b20
// Scaleform::GFx::AS3::InstanceTraits::fl::XML::toStringProto
void FUN_142157b20(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    unsigned int type = _this.flags & 0x1f;
    if (type >= 12 && type <= 15)
    {
        XMLSupport* support = vm.xmlSupport;
        void* traits = support->vtable->getITraits(support);
        Class* cls = (Class*)FUN_1420a3b70(traits);
        Object* object = _this.object;
        if (object == FUN_1420aab10(cls))
        {
            FUN_1420810c0(&result, vm.stringManager->builtins[0]);
            return;
        }
    }

    {
        type = _this.flags & 0x1f;
        ASString str;
        ASStringNode* node;
        if (type >= 12 && type <= 15 && FUN_1420b5fe0(_this.object))
        {
            Object* xmlObj = _this.object;
            str.pNode = vm.stringManager->builtins[0].pNode;
            ++str.pNode->refCount;
            FUN_14217e740(xmlObj, &str);
            FUN_1420810c0(&result, str);
            node = str.pNode;
        }
        else
        {
            Error err;
            Error* e = FUN_14205fb80(&err, 1004, &vm);
            FUN_1420d8800(&vm, e);
            node = err.message.pNode;
        }
        if (--node->refCount == 0)
            FUN_1421aca00(node);
    }
}
}   // namespace f4m_142157b20

// @f4 0x142157dd0
namespace f4m_142157dd0 {
struct Object;
struct Object2;
struct Node;
struct Vtbl;

struct Object
{
    uint32_t m0;
    uint8_t pad4[0xc];
    void* m10;

    bool IsObject() const
    {
        uint32_t t = m0 & 0x1f;
        return t == 12 || t == 13 || t == 14 || t == 15;
    }
};

struct Object2
{
    uint8_t pad0[0x38];
    Vtbl* m38;
};

struct Node
{
    uint8_t pad0[0x18];
    int m18;
};

struct ErrorLocal
{
    uint8_t pad0[0x8];
    Node* node;
};

struct Vtbl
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
    virtual void* vf11();
};

extern "C" void FUN_1421aca00(void*);
extern "C" void* FUN_1420a3b70(void*);
extern "C" void* FUN_1420aab10(void*);
extern "C" bool FUN_1420b5fe0(void*);
extern "C" void* FUN_14205fb80(void*, int, void*);
extern "C" void FUN_1420d8800(void*, void*);
extern "C" void FUN_142178420(void*, void*, void*, void*, int, void*);
extern "C" void FUN_142178760(void*, void*, int, void*);

static inline void ReleaseNode(Node* node)
{
    if (--node->m18 == 0)
    {
        FUN_1421aca00(node);
    }
}

void FUN_142157dd0(void* apArg1, Object2* apArg2, Object* apArg3, void* apArg4, int apArg5, void* apArg6)
{
    if (apArg3->IsObject())
    {
        void* r1 = apArg2->m38->vf11();
        void* r2 = FUN_1420a3b70(r1);
        void* t10 = apArg3->m10;
        void* proto = FUN_1420aab10(r2);
        if (t10 == proto)
        {
            FUN_142178420(apArg1, apArg2, apArg3, apArg4, apArg5, apArg6);
            return;
        }
    }
    if (apArg3->IsObject())
    {
        if (FUN_1420b5fe0(apArg3->m10))
        {
            FUN_142178760(apArg3->m10, apArg4, apArg5, apArg6);
            return;
        }
    }
    ErrorLocal tmp;
    void* err = FUN_14205fb80(&tmp, 0x3ec, apArg2);
    FUN_1420d8800(apArg2, err);
    ReleaseNode(tmp.node);
}
}   // namespace f4m_142157dd0
