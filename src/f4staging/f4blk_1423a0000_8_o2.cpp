// src/f4staging/f4blk_1423a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423a8100
namespace f4m_1423a8100 {
extern int DAT_1465922d8;
extern void (*DAT_1465922d0)(void*, void*);

void FUN_1423a8100(void* apA, void* apB, char* apC, void* apD)
{
	DAT_1465922d0(*reinterpret_cast<char**>(apC + 0x10) + DAT_1465922d8, apD);
}
}   // namespace f4m_1423a8100

// @f4 0x1423a8120
namespace f4m_1423a8120 {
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
extern int DAT_146591f28;
extern void (*DAT_146591f20)(char* destination, char* text, bool flag);

void FUN_1423a8120(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(arg);
    if (!source->locked)
        DAT_146591f20(data + DAT_146591f28, text, flag);
}
}   // namespace f4m_1423a8120

// @f4 0x1423a8240
namespace f4m_1423a8240 {
struct ThunkInfo;

struct CheckResult
{
    bool result;

    CheckResult(bool r) : result(r) {}
};

struct VM
{
    uint8_t unk00[0xa8];
    bool exceptionPending;

    bool IsException() const { return exceptionPending; }
};

struct InstanceBase0
{
    void* unk00;
};

struct InstanceBase1
{
    void* unk00;
};

struct Instance : InstanceBase0, InstanceBase1
{
};

struct Value
{
    uint32_t flags;
    uint32_t bonus;
    void* extra;
    Instance* object;
    void* unk18;

    CheckResult FUN_142088350(uint32_t& out) const;
};

extern void (Instance::*DAT_1465924c0)(Value& result, uint32_t argument);

struct UnboxArgs0
{
    VM& vm;
    Value& result;

    UnboxArgs0(VM& v, Value& r) : vm(v), result(r) {}
};

struct UnboxArgs1 : UnboxArgs0
{
    uint32_t a0;

    UnboxArgs1(VM& v, Value& r, unsigned argc, const Value* argv, uint32_t defaultA0) : UnboxArgs0(v, r), a0(defaultA0)
    {
        if (argc > 0)
            argv[0].FUN_142088350(a0);
    }
};

// AS3 thunk: unboxes one uint argument (default 0xFFFF00) and calls the bound method.
void FUN_1423a8240(const ThunkInfo& info, VM& vm, const Value& self, Value& result, unsigned argc, const Value* argv)
{
    Instance* object = self.object;
    UnboxArgs1 args(vm, result, argc, argv, 0xffff00);
    if (!vm.IsException())
        (object->*DAT_1465924c0)(args.result, args.a0);
}
}   // namespace f4m_1423a8240

// @f4 0x1423a8400
namespace f4m_1423a8400 {
extern int DAT_146591f38;
extern void (*DAT_146591f30)(long long, unsigned int*);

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
void FUN_1423a8400(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_146591f30(static_cast<long long>(DAT_146591f38) + source->offset, &lookup.code);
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
}   // namespace f4m_1423a8400

// @f4 0x1423a8470
namespace f4m_1423a8470 {
// Scaleform GFx AS3 thunk support types. Only the fields this function touches
// are modeled; layouts follow the PDB class definitions.

struct AS3Value {
    char pad_00[0x10];
    void* pObject;  // +0x10: object payload (obj->value._1)
    char pad_18[0x08];
};
static_assert(sizeof(AS3Value) == 0x20, "AS3Value size");

struct AS3VM {
    char pad_00[0xa8];
    unsigned char HandleException;  // +0xa8
};

// Scaleform::GFx::AS3::RefCountBaseGC keeps refCount at +0x20.
struct AS3GCObject {
    char pad_00[0x20];
    volatile unsigned int refCount;  // +0x20
};

// Unboxed argument/result block passed to the method thunk. Each scalar
// argument occupies an 8-byte slot (object pointer or scalar value).
struct UnboxArgV2 {
    AS3VM* Vm;                        // +0x00
    AS3Value* Result;                 // +0x08
    AS3GCObject* object;              // +0x10: SPtr<TextFormat>::object
    union {
        long a0;
        void* pObject0;
    };                                // +0x18
    union {
        long a1;
        void* pObject1;
    };                                // +0x20
};
static_assert(sizeof(UnboxArgV2) == 0x28, "UnboxArgV2 size");

void FUN_142081560(void* result, void* object);  // Value::AssignUnsafe        // src: PDB 1.10.155
void FUN_142087060(const void* value, int* checkResult, long* out);  // Value::Convert2Int32  // src: PDB 1.10.155
void FUN_1420c6790(void* object);  // RefCountBaseGC<328>::ReleaseInternal       // src: PDB 1.10.155

extern void (*DAT_1465921c0)(void* self, void* outObject, long a0, long a1);  // method thunk entry  // src: PDB 1.10.155
extern int DAT_1465921c8;  // this-adjust delta for the method thunk          // src: PDB 1.10.155

// Scaleform::GFx::AS3::ThunkFunc2<Instances::fl_text::TextField,79,
// SPtr<Instances::fl_text::TextFormat>,long,long>::Func  // src: PDB 1.10.155
void FUN_1423a8470(const void* formal, AS3VM* vm, const AS3Value* obj, AS3Value* result, unsigned int argc, const AS3Value* argv)
{
    AS3GCObject* pObject = nullptr;
    long a1 = -1;
    void* instance = obj->pObject;

    UnboxArgV2 args;
    args.Vm = vm;
    args.Result = result;
    args.object = nullptr;
    args.a0 = -1;

    if (argc > 0) {
        int checkResult;
        FUN_142087060(argv, &checkResult, &args.a0);
        pObject = args.object;
    }

    args.a1 = -1;
    if (vm->HandleException == 0) {
        if (argc > 1) {
            int checkResult;
            FUN_142087060(argv + 1, &checkResult, &args.a1);
            a1 = args.a1;
            pObject = args.object;
        }
        if (vm->HandleException == 0) {
            DAT_1465921c0((char*)instance + DAT_1465921c8, &args.object, args.a0, a1);
            pObject = args.object;
        }
    }

    if (args.Vm->HandleException == 0) {
        AS3Value* out = args.Result;
        if (pObject != nullptr) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFF;
        }
        FUN_142081560(out, pObject);
        if (pObject != nullptr && ((uintptr_t)pObject & 1) == 0) {
            unsigned int refCount = pObject->refCount;
            if ((refCount & 0x3FFFFF) != 0) {
                pObject->refCount = refCount - 1;
                FUN_1420c6790(pObject);
            }
        }
        pObject = args.object;
    }

    if (pObject != nullptr && ((uintptr_t)args.object & 1) == 0) {
        unsigned int refCount = pObject->refCount;
        if ((refCount & 0x3FFFFF) != 0) {
            pObject->refCount = refCount - 1;
            FUN_1420c6790(pObject);
        }
    }
}
}   // namespace f4m_1423a8470

// @f4 0x1423a85b0
namespace f4m_1423a85b0 {
extern int DAT_1465922f8;
extern void (*DAT_1465922f0)(void*, void*);

void FUN_1423a85b0(void* apA, void* apB, char* apC, void* apD)
{
	DAT_1465922f0(*reinterpret_cast<char**>(apC + 0x10) + DAT_1465922f8, apD);
}
}   // namespace f4m_1423a85b0

// @f4 0x1423a85d0
namespace f4m_1423a85d0 {
extern void (*DAT_146591f40)(void* target, void* slot);
extern int32_t DAT_146591f48;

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

void FUN_1423a85d0(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    DAT_146591f40(anchor + DAT_146591f48, &frame.ref);
    if (!frame.object->visible)
        FUN_142081480(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423a85d0

// @f4 0x1423a8640
namespace f4m_1423a8640 {
struct CheckResult_1423a8640 { bool ok; };
struct Value_1423a8640 { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct VM_1423a8640 { uint8_t pad00[0xa8]; bool exception; };
struct BaseA_1423a8640 { void* a; };
struct BaseB_1423a8640 { void* b; };
struct Obj_1423a8640 : BaseA_1423a8640, BaseB_1423a8640 {};

typedef void (Obj_1423a8640::*Method_1423a8640)(const Value_1423a8640&, int32_t, int32_t, bool);
extern "C" Method_1423a8640 DAT_1465924d0;
extern "C" CheckResult_1423a8640* FUN_142087060(const Value_1423a8640* self, CheckResult_1423a8640* outRet, int32_t* outVal);
extern "C" bool FUN_142086f10(const Value_1423a8640* self);

struct CallState_1423a8640 {
    VM_1423a8640& vm;
    Value_1423a8640& result;
    int32_t a1;
    uint32_t pad14;
    int32_t a2;
    uint32_t pad1c;
    bool a3;
    CallState_1423a8640(VM_1423a8640& v, Value_1423a8640& r) : vm(v), result(r), a1(0) {}
};

// Dispatches a 3-argument Scaleform AS3 method with a const Value result reference.
// src: PC_PDB_2019 0x1423a8640
void Func_1423a8640(
    const void* ti,
    VM_1423a8640& vm,
    const Value_1423a8640& selfVal,
    Value_1423a8640& result,
    uint32_t argc,
    const Value_1423a8640* argv)
{
    (void)ti;
    Obj_1423a8640* obj = reinterpret_cast<Obj_1423a8640*>(selfVal.val0);
    CallState_1423a8640 st(vm, result);
    if (argc > 0) {
        CheckResult_1423a8640 cr;
        FUN_142087060(&argv[0], &cr, &st.a1);
    }
    st.a2 = 0;
    if (!vm.exception && argc > 1) {
        CheckResult_1423a8640 cr;
        FUN_142087060(&argv[1], &cr, &st.a2);
    }
    st.a3 = false;
    if (!vm.exception && argc > 2) {
        st.a3 = FUN_142086f10(&argv[2]);
    }
    if (!vm.exception) {
        (obj->*DAT_1465924d0)(st.result, st.a1, st.a2, st.a3);
    }
}
}   // namespace f4m_1423a8640

// @f4 0x1423a8960
namespace f4m_1423a8960 {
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
extern const ClassInfo DAT_142f032a0;
extern const void* const DAT_142f04e20[];
extern const void* const DAT_142f04da0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextLineMetrics
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextLineMetrics(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f04e20;
    }
    static Pickable<TextLineMetrics> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextLineMetrics
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextLineMetrics(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f04da0;
    }
};
}}

namespace Classes { namespace fl_text {
class TextLineMetrics;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f032a0 (TypeInfo "TextLineMetrics", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextLineMetrics> ClassTraits::fl_text::TextLineMetrics::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextLineMetrics> ctr(new (mh) TextLineMetrics(vm, DAT_142f032a0));
    Pickable<InstanceTraits::fl_text::TextLineMetrics> itr(new (mh) InstanceTraits::fl_text::TextLineMetrics(vm, DAT_142f032a0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423a8960

// @f4 0x1423a8b40
namespace f4m_1423a8b40 {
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
extern "C" void* FUN_142166ee0(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits) throw();
extern const ClassInfo DAT_142f03120;
extern const void* const DAT_142f05330[];
extern const void* const DAT_142f05390[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextFormatAlign
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFormatAlign(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f05330;
    }
    static Pickable<TextFormatAlign> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextFormatAlign;
}}

namespace Classes { namespace fl_text {
class TextFormatAlign
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* CENTER;
    const char* JUSTIFY;
    const char* LEFT;
    const char* RIGHT;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFormatAlign(ClassTraits::fl_text::TextFormatAlign& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f05390;
        CENTER = "center";
        JUSTIFY = "justify";
        LEFT = "left";
        RIGHT = "right";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f03120 (TypeInfo "TextFormatAlign", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextFormatAlign> ClassTraits::fl_text::TextFormatAlign::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextFormatAlign> ctr(new (mh) TextFormatAlign(vm, DAT_142f03120));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::TextFormatAlign> itr(static_cast<InstanceTraits::fl_text::TextFormatAlign*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f03120) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::TextFormatAlign> cl(new (mh) Classes::fl_text::TextFormatAlign(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423a8b40

// @f4 0x1423a8c50
namespace f4m_1423a8c50 {
extern int DAT_146592318;
extern void (*DAT_146592310)(void *adjusted, void *value);

void FUN_1423a8c50(void *, void *, void *context, void *value) {
  const char *bytes = static_cast<const char *>(context);
  char *base = *reinterpret_cast<char *const *>(bytes + 0x10);
  DAT_146592310(base + DAT_146592318, value);
}
}   // namespace f4m_1423a8c50

// @f4 0x1423a8df0
namespace f4m_1423a8df0 {
struct MovieVM
{
    uint8_t runtimeState[0xa8];
    bool hasException;
};

struct NativeCallTarget
{
    void* dispatchTable;
    void* method;
    uint8_t* receiver;
};

union ValuePayload
{
    int32_t integer;
    uintptr_t storage[2];
    explicit ValuePayload(int32_t value) : integer(value) {}
};

struct MovieValue
{
    uint32_t flags;
    void* traits;
    ValuePayload payload;
};

inline void SetInteger(MovieValue* result, int32_t integer)
{
    result->flags = (result->flags & ~0x1du) | 2u;
    result->payload = ValuePayload(integer);
}

struct NativeCallState
{
    MovieVM* vm;
    MovieValue* result;
    int32_t integer;
};

extern void (*DAT_146591f60)(void* receiver, int32_t* result);
extern int32_t DAT_146591f68;

void FUN_1423a8df0(const void* binding, MovieVM* vm, NativeCallTarget* target, MovieValue* result)
{
    NativeCallState state = { vm, result, 0 };
    DAT_146591f60(target->receiver + DAT_146591f68, &state.integer);
    if (!state.vm->hasException)
        SetInteger(state.result, state.integer);
}
}   // namespace f4m_1423a8df0

// @f4 0x1423a8e60
namespace f4m_1423a8e60 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423a8e60
{
    virtual ~NativeBaseA_1423a8e60();
};

struct NativeBaseB_1423a8e60
{
    virtual ~NativeBaseB_1423a8e60();
};

struct NativeTarget_1423a8e60 : NativeBaseA_1423a8e60, NativeBaseB_1423a8e60
{
};

extern void (NativeTarget_1423a8e60::*DAT_146591cd0)(bool& result);

struct CallState_1423a8e60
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

struct CallArgs_1423a8e60
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423a8e60* target;  // 0x10
};

struct ResultValue_1423a8e60
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423a8e60(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423a8e60
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423a8e60 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423a8e60* state;
    ResultSlot_1423a8e60* out;
    bool result;
};

void FUN_1423a8e60(void* self, CallState_1423a8e60* state, CallArgs_1423a8e60* args, ResultSlot_1423a8e60* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146591cd0)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423a8e60* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423a8e60(flag);
    }
}
}   // namespace f4m_1423a8e60

// @f4 0x1423a8ed0
namespace f4m_1423a8ed0 {
struct Object;
struct Arg1;

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

struct Arg1
{
	unsigned __int64 u0;
};

void FUN_142081560(Object*, unsigned __int64);

Object* FUN_1423a8ed0(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	FUN_142081560(apThis, apArg1->u0);
	return apThis;
}
}   // namespace f4m_1423a8ed0

// @f4 0x1423a8f00
namespace f4m_1423a8f00 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423a8f00(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423a8f00

// @f4 0x1423a8f20
namespace f4m_1423a8f20 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423a8f20(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423a8f20

// @f4 0x1423a8f40
namespace f4m_1423a8f40 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423a8f40(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423a8f40

// @f4 0x1423a8f60
namespace f4m_1423a8f60 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423a8f60(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423a8f60

// @f4 0x1423a8f80
namespace f4m_1423a8f80 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423a8f80(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423a8f80

// @f4 0x1423a8fa0
namespace f4m_1423a8fa0 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423a8fa0(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423a8fa0

// @f4 0x1423a8fc0
namespace f4m_1423a8fc0 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423a8fc0(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423a8fc0

// @f4 0x1423a8fe0
namespace f4m_1423a8fe0 {
struct Object {
    void FUN_1420be0d0();
    Object* FUN_1423a8fe0();
};

// Runs the shared set-up step on the object and returns the object.
Object* Object::FUN_1423a8fe0()
{
    FUN_1420be0d0();
    return this;
}
}   // namespace f4m_1423a8fe0
