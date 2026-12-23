// src/f4staging/f4blk_142150000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14215b470
namespace f4m_14215b470 {
struct Object_14215b470
{
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct VirtualThing_14215b470
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* unk40();
    virtual void* unk48();
    virtual void* unk50();
    virtual void* unk58();
    virtual void* unk60();
    virtual void* unk68();
};

struct RefSlot_14215b470
{
    Object_14215b470* object;
};

struct Context_14215b470
{
    uint8_t unk00[0x10];
    RefSlot_14215b470* field10;
    uint8_t unk18[0x20];
    VirtualThing_14215b470* field38;
};

struct Value_14215b470
{
    uint32_t flags;
    uint8_t unk04[0x0c];
    void* field10;

    bool IsObject() const
    {
        uint32_t t = flags & 0x1f;
        return t == 12 || t == 13 || t == 14 || t == 15;
    }
};

struct Scratch_14215b470
{
    void* unk00;
    void* object;
};

struct ASString
{
    Object_14215b470* node;
    ASString(const RefSlot_14215b470& s)
    {
        node = s.object;
        ++node->refCount;
    }
};

extern "C" void* FUN_1420a3b70(void*);
extern "C" void* FUN_1420aab10(void*);
extern "C" bool FUN_1420b5f70(void*);
extern "C" void FUN_14217e7f0(void*, ASString*);
extern "C" void FUN_1420810c0(void*, const void*);
extern "C" void* FUN_14205fb80(Scratch_14215b470*, uint32_t, Context_14215b470*);
extern "C" void FUN_1420d8800(Context_14215b470*, void*);
extern "C" void FUN_1421aca00(Object_14215b470*);

void FUN_14215b470(void* unused, Context_14215b470* context, Value_14215b470* value, void* sink)
{
    if (value->IsObject())
    {
        void* p = context->field38->unk68();
        void* q = FUN_1420a3b70(p);
        void* held = value->field10;
        void* r = FUN_1420aab10(q);
        if (held == r)
        {
            FUN_1420810c0(sink, context->field10);
            return;
        }
    }

    Object_14215b470* object;
    if (value->IsObject() && FUN_1420b5f70(value->field10))
    {
        RefSlot_14215b470* slot = context->field10;
        void* arg = (&value->field10)[0];
        ASString str(*slot);
        FUN_14217e7f0(arg, &str);
        FUN_1420810c0(sink, &str);
        object = str.node;
    }
    else
    {
        Scratch_14215b470 scratch;
        void* result = FUN_14205fb80(&scratch, 0x3ec, context);
        FUN_1420d8800(context, result);
        object = (Object_14215b470*)scratch.object;
    }

    if (--object->refCount == 0)
        FUN_1421aca00(object);
}
}   // namespace f4m_14215b470

// @f4 0x14215bdb0
namespace f4m_14215bdb0 {
namespace Scaleform { namespace GFx { namespace AS3 {
struct ThunkInfo;
class CheckResult { public: bool ok; };
class Value {
public:
    CheckResult Convert2UInt32(unsigned long& v) const;
    unsigned long Flags; void* bonus; void* pad0; Value* v;
};
class VM { public: char pad[0xa8]; bool HandleException; bool IsException() const { return HandleException; } };
namespace Instances { namespace fl { class Array { public: char pad[8]; }; } }
}}}
using namespace Scaleform::GFx::AS3;

extern void (*DAT_14657da90)(void* self, Value& result, unsigned long a0);
extern int DAT_14657da98;

namespace Scaleform { namespace GFx { namespace AS3 {
template <class T, unsigned N, class R, class A0> struct ThunkFunc1 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
// src: PC_PDB_2019 0x14215bdb0
template <> void ThunkFunc1<Instances::fl::Array, 1, const Value, unsigned long>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    char* self = (char*)(*(void**)((char*)&obj + 0x10));
    struct Args { VM& vm; Value& result; unsigned long a0; Args(VM& v, Value& r) : vm(v), result(r), a0(0) {} } args(vm, result);
    if (argc > 0)
        argv[0].Convert2UInt32(args.a0);
    if (!vm.IsException())
        DAT_14657da90(self + DAT_14657da98, args.result, args.a0);
}
}}}
}   // namespace f4m_14215bdb0

// @f4 0x14215bf20
namespace f4m_14215bf20 {
struct Value_14215bf20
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
};

struct ThunkInfo_14215bf20
{
    uint64_t Method;
    uint64_t ArgType;
    uint64_t Name;
    uint64_t NamespaceName;
    uint64_t Flags;
    uint64_t DefArgValue;
};

struct VM_14215bf20
{
    uint8_t pad0[0x720];
};

struct ASStringNode_14215bf20
{
    uint8_t pad0[0x18];
    uint32_t refCount;
};

struct VMError_14215bf20
{
    uint8_t pad0[0x08];
    ASStringNode_14215bf20* node;
};

enum ErrorID_14215bf20 : int
{
    ERROR_ID_3EC = 0x3ec
};

VMError_14215bf20* FUN_14205fb80(VMError_14215bf20* error, ErrorID_14215bf20 id, VM_14215bf20& vm);
void FUN_1420d8800(VM_14215bf20& vm, const VMError_14215bf20& error);
void FUN_1421aca00(ASStringNode_14215bf20* node);
void FUN_142080fd0(Value_14215bf20& result, const Value_14215bf20& value);

// src: PC_PDB_2019 0x14215bf20
void FUN_14215bf20(const ThunkInfo_14215bf20& ti, VM_14215bf20& vm, const Value_14215bf20& _this, Value_14215bf20& result, unsigned int argc, const Value_14215bf20* argv)
{
    unsigned int flags = *(const unsigned int*)&_this;
    if ((flags & 0x1f) != 0xb)
    {
        VMError_14215bf20 error;
        VMError_14215bf20* created = FUN_14205fb80(&error, ERROR_ID_3EC, vm);
        FUN_1420d8800(vm, *created);
        ASStringNode_14215bf20* node = error.node;
        if (--node->refCount == 0)
            FUN_1421aca00(node);
        return;
    }

    const Value_14215bf20* source = *(const Value_14215bf20**)((const uint8_t*)&_this + 0x10);
    FUN_142080fd0(result, *(const Value_14215bf20*)((const uint8_t*)source + 0x48));
}
}   // namespace f4m_14215bf20
