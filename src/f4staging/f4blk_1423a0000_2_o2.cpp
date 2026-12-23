// src/f4staging/f4blk_1423a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423a2080
namespace f4m_1423a2080 {
// src: PC_PDB_2019 0x1423a2080
// Scaleform AS3 thunk for TextField method 82 (int and int arguments, returns a value): unboxes the arguments (defaults
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_text
{
class __multiple_inheritance TextField;
}
}

class Value;

typedef void (Instances::fl_text::TextField::*TextFieldMethod1423a2080)(Value& result, long a0, long a1);
extern TextFieldMethod1423a2080 DAT_1465921f0;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    enum
    {
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Int32(long& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(kNumber);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
};


template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV1<R, A0>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(avm, aresult, argc, argv, da), a1(da.d1)
    {
        if (!avm.IsException() && argc > 1)
            argv[1].Convert2Int32(a1);
    }

    A1 a1;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc2<Instances::fl_text::TextField, 82, const Value, long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_text::TextField* self = reinterpret_cast<Instances::fl_text::TextField*>(obj.GetObject());
    UnboxArgV2<const Value, long, long> args(
        vm, result, argc, argv,
        DefArgs2<long, long>(0, 0));
    if (!vm.IsException())
        (self->*DAT_1465921f0)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_1423a2080

// @f4 0x1423a2130
namespace f4m_1423a2130 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult FUN_142087060(long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextField;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].FUN_142087060(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextField::*DAT_146591f70)(Value& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextField, 42, Value, long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextField* object = static_cast<Instances::fl_text::TextField*>(thisValue.GetObject());
    UnboxArgV1<Value, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146591f70)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423a2130

// @f4 0x1423a21a0
namespace f4m_1423a21a0 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool FUN_142086f10(void* buffer);
extern int32_t DAT_146591ce8;
extern void (*DAT_146591ce0)(uint64_t target, void* context, uint32_t flag);

void FUN_1423a21a0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_146591ce0(target + DAT_146591ce8, context, flag);
}
}   // namespace f4m_1423a21a0

// @f4 0x1423a2200
namespace f4m_1423a2200 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void FUN_142166e80(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_142166ee0(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits);
extern const ClassInfo DAT_142f010f0;
extern const void* const DAT_142f04760[];
extern const void* const DAT_142f046e0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextFormat
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFormat(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f04760;
    }
    static Pickable<TextFormat> MakeClassTraits(VM& vm);
};
}}
namespace InstanceTraits { namespace fl_text {
class TextFormat
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFormat(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f046e0;
    }
};
}}
}}}

// src: Scaleform AS3 ClassInfo at 0x142f010f0 (TypeInfo "TextFormat", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextFormat> ClassTraits::fl_text::TextFormat::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextFormat> ctr(new (mh) TextFormat(vm, DAT_142f010f0));
    Pickable<InstanceTraits::fl_text::TextFormat> itr(new (mh) InstanceTraits::fl_text::TextFormat(vm, DAT_142f010f0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423a2200

// @f4 0x1423a22e0
namespace f4m_1423a22e0 {
extern int DAT_146592338;
extern void (*DAT_146592330)(void*, void*);

void FUN_1423a22e0(void* apA, void* apB, char* apC, void* apD)
{
	DAT_146592330(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592338, apD);
}
}   // namespace f4m_1423a22e0

// @f4 0x1423a2300
namespace f4m_1423a2300 {
extern int DAT_146591f88;
extern void (*DAT_146591f80)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void FUN_1423a2300(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_146591f80(static_cast<long long>(DAT_146591f88) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace f4m_1423a2300

// @f4 0x1423a24b0
namespace f4m_1423a24b0 {
extern void (*DAT_146591cf0)(void* target, void* slot);
extern int32_t DAT_146591cf8;

void FUN_142081480(void* target, void* slot);
void FUN_1421aca00(void* object);

struct RefObject {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            FUN_1421aca00(this);
    }
};

struct Attachment {
    uint8_t pad0[0x40];
    RefObject object;
};

struct Node {
    uint8_t pad0[0x208];
    Attachment* attachment;
};

struct SceneObject {
    uint8_t pad0[0x10];
    Node* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct AnimationContext {
    uint8_t pad0[0x10];
    char* anchor;
};

struct Frame {
    SceneObject* object;
    void* target;
    RefObject* ref;
};

void FUN_1423a24b0(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    DAT_146591cf0(anchor + DAT_146591cf8, &frame.ref);
    if (!frame.object->visible)
        FUN_142081480(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423a24b0

// @f4 0x1423a2660
namespace f4m_1423a2660 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult FUN_142087060(long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextField;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].FUN_142087060(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextField::*DAT_146591f90)(Value& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextField, 44, Value, long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextField* object = static_cast<Instances::fl_text::TextField*>(thisValue.GetObject());
    UnboxArgV1<Value, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146591f90)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423a2660

// @f4 0x1423a27d0
namespace f4m_1423a27d0 {
extern int DAT_146592358;
extern void (*DAT_146592350)(void*, void*);

void FUN_1423a27d0(void* apA, void* apB, char* apC, void* apD)
{
	DAT_146592350(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592358, apD);
}
}   // namespace f4m_1423a27d0

// @f4 0x1423a27f0
namespace f4m_1423a27f0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423a27f0
{
    virtual ~NativeBaseA_1423a27f0();
};

struct NativeBaseB_1423a27f0
{
    virtual ~NativeBaseB_1423a27f0();
};

struct NativeTarget_1423a27f0 : NativeBaseA_1423a27f0, NativeBaseB_1423a27f0
{
};

extern void (NativeTarget_1423a27f0::*DAT_146591fa0)(bool& result);

struct CallState_1423a27f0
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs_1423a27f0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423a27f0* target;  // 0x10
};

struct ResultValue_1423a27f0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423a27f0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423a27f0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423a27f0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423a27f0* state;
    ResultSlot_1423a27f0* out;
    bool result;
};

void FUN_1423a27f0(void* self, CallState_1423a27f0* state, CallArgs_1423a27f0* args, ResultSlot_1423a27f0* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146591fa0)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423a27f0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423a27f0(flag);
    }
}
}   // namespace f4m_1423a27f0

// @f4 0x1423a2860
namespace f4m_1423a2860 {
struct ScriptObject;
struct ScriptNode
{
    void* interface;
    ScriptObject* owner;
    ScriptNode* parent;
    uint32_t references;
};

struct ScriptObject
{
    uint8_t objectState[0x40];
    ScriptNode root;
};

struct MovieState
{
    uint8_t movieState[0x208];
    ScriptObject* scriptObject;
};

struct Movie
{
    uint64_t movieHeader[2];
    MovieState* state;
    uint8_t scriptState[0x90];
    bool suppressResult;
};

struct CallbackTarget
{
    uint64_t targetState[2];
    char* receiver;
};

struct ScriptResult;
struct CallbackBinding;

struct ScriptNodePtr
{
    ScriptNode* node;

    void Acquire(ScriptNode& root)
    {
        node = &root;
        ++node->references;
    }
};

void FUN_142081480(ScriptResult* result, const ScriptNodePtr& node);
void FUN_1421aca00(ScriptNode* node);
extern void (*DAT_146591d10)(void* receiver, ScriptNodePtr& node, CallbackTarget* target, ScriptResult* result);
extern int32_t DAT_146591d18;

struct CallbackInvocation
{
    Movie* movie;
    ScriptResult* result;
    ScriptNodePtr node;

    void Invoke(char* receiver, CallbackTarget* target, ScriptResult* output)
    {

        node.Acquire(movie->state->scriptObject->root);
        DAT_146591d10(receiver + DAT_146591d18, node, target, output);
        if (!movie->suppressResult)
            FUN_142081480(result, node);
        ScriptNode* acquired = node.node;
        if (--acquired->references == 0)
            FUN_1421aca00(acquired);
    }
};

void FUN_1423a2860(CallbackBinding* binding, Movie* movie, CallbackTarget* target, ScriptResult* result)
{
    char* receiver = target->receiver;
    CallbackInvocation invocation;
    invocation.movie = movie;
    invocation.result = result;
    invocation.Invoke(receiver, target, result);
}
}   // namespace f4m_1423a2860

// @f4 0x1423a2a10
namespace f4m_1423a2a10 {
struct Entry {
    char pad[0x10];
    char* data;
};

struct Source {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool FUN_142086f10(Unknown* arg);
extern int DAT_146591fb8;
extern void (*DAT_146591fb0)(char* destination, char* text, bool flag);

void FUN_1423a2a10(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(arg);
    if (!source->locked)
        DAT_146591fb0(data + DAT_146591fb8, text, flag);
}
}   // namespace f4m_1423a2a10

// @f4 0x1423a2b70
namespace f4m_1423a2b70 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void FUN_142246e70(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_142246ea0(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits);
extern const ClassInfo DAT_142f03180;
extern const void* const DAT_142f04420[];
extern const void* const DAT_142f043a0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class StaticText
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    StaticText(VM& vm, const ClassInfo& ci)
    {
        FUN_142246e70(this, vm, ci);
        vtable = DAT_142f04420;
    }
    static Pickable<StaticText> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class StaticText
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    StaticText(VM& vm, const ClassInfo& ci)
    {
        FUN_142246ea0(this, vm, ci);
        vtable = DAT_142f043a0;
    }
};
}}

namespace Classes { namespace fl_text {
class StaticText;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f03180 (TypeInfo "StaticText", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::StaticText> ClassTraits::fl_text::StaticText::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<StaticText> ctr(new (mh) StaticText(vm, DAT_142f03180));
    Pickable<InstanceTraits::fl_text::StaticText> itr(new (mh) InstanceTraits::fl_text::StaticText(vm, DAT_142f03180));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423a2b70

// @f4 0x1423a2c50
namespace f4m_1423a2c50 {
extern int DAT_146592378;
extern void (*DAT_146592370)(void*, void*);

void FUN_1423a2c50(void* apA, void* apB, char* apC, void* apD)
{
	DAT_146592370(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592378, apD);
}
}   // namespace f4m_1423a2c50

// @f4 0x1423a2c70
namespace f4m_1423a2c70 {
extern int DAT_146591fc8;
extern void (*DAT_146591fc0)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void FUN_1423a2c70(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_146591fc0(static_cast<long long>(DAT_146591fc8) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace f4m_1423a2c70

// @f4 0x1423a2ce0
namespace f4m_1423a2ce0 {
extern int DAT_146591c08;
extern void (*DAT_146591c00)(void*, void*);

void FUN_1423a2ce0(void* apA, void* apB, char* apC, void* apD)
{
	DAT_146591c00(*reinterpret_cast<char**>(apC + 0x10) + DAT_146591c08, apD);
}
}   // namespace f4m_1423a2ce0

// @f4 0x1423a2d00
namespace f4m_1423a2d00 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423a2d00
{
    virtual ~NativeBaseA_1423a2d00();
};

struct NativeBaseB_1423a2d00
{
    virtual ~NativeBaseB_1423a2d00();
};

struct NativeTarget_1423a2d00 : NativeBaseA_1423a2d00, NativeBaseB_1423a2d00
{
};

extern void (NativeTarget_1423a2d00::*DAT_146591d30)(bool& result);

struct CallState_1423a2d00
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs_1423a2d00
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423a2d00* target;  // 0x10
};

struct ResultValue_1423a2d00
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423a2d00(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423a2d00
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423a2d00 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423a2d00* state;
    ResultSlot_1423a2d00* out;
    bool result;
};

void FUN_1423a2d00(void* self, CallState_1423a2d00* state, CallArgs_1423a2d00* args, ResultSlot_1423a2d00* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146591d30)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423a2d00* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423a2d00(flag);
    }
}
}   // namespace f4m_1423a2d00

// @f4 0x1423a2d70
namespace f4m_1423a2d70 {
extern void (*DAT_146591c60)(void* target, void* slot);
extern int32_t DAT_146591c68;

void FUN_142081480(void* target, void* slot);
void FUN_1421aca00(void* object);

struct RefObject {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            FUN_1421aca00(this);
    }
};

struct Attachment {
    uint8_t pad0[0x40];
    RefObject object;
};

struct Node {
    uint8_t pad0[0x208];
    Attachment* attachment;
};

struct SceneObject {
    uint8_t pad0[0x10];
    Node* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct AnimationContext {
    uint8_t pad0[0x10];
    char* anchor;
};

struct Frame {
    SceneObject* object;
    void* target;
    RefObject* ref;
};

void FUN_1423a2d70(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    DAT_146591c60(anchor + DAT_146591c68, &frame.ref);
    if (!frame.object->visible)
        FUN_142081480(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423a2d70

// @f4 0x1423a2f20
namespace f4m_1423a2f20 {
extern int DAT_146591fd8;
extern void (*DAT_146591fd0)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void FUN_1423a2f20(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_146591fd0(static_cast<long long>(DAT_146591fd8) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace f4m_1423a2f20

// @f4 0x1423a2f90
namespace f4m_1423a2f90 {
struct Entry {
    char pad[0x10];
    char* data;
};

struct Source {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool FUN_142086f10(Unknown* arg);
extern int DAT_146591d48;
extern void (*DAT_146591d40)(char* destination, char* text, bool flag);

void FUN_1423a2f90(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(arg);
    if (!source->locked)
        DAT_146591d40(data + DAT_146591d48, text, flag);
}
}   // namespace f4m_1423a2f90

// @f4 0x1423a2ff0
namespace f4m_1423a2ff0 {
extern int DAT_146592398;
extern void (*DAT_146592390)(void*, void*);

void FUN_1423a2ff0(void* apA, void* apB, char* apC, void* apD)
{
	DAT_146592390(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592398, apD);
}
}   // namespace f4m_1423a2ff0
