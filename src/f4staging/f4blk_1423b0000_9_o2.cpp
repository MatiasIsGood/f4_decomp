// src/f4staging/f4blk_1423b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423b9070
namespace f4m_1423b9070 {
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
extern const ClassInfo DAT_142f068f0;
extern const void* const DAT_142f070e0[];
extern const void* const DAT_142f07060[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class SoundTransform
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundTransform(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f070e0;
    }
    static Pickable<SoundTransform> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class SoundTransform
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundTransform(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f07060;
    }
};
}}

namespace Classes { namespace fl_media {
class SoundTransform;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f068f0 (TypeInfo "SoundTransform", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::SoundTransform> ClassTraits::fl_media::SoundTransform::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<SoundTransform> ctr(new (mh) SoundTransform(vm, DAT_142f068f0));
    Pickable<InstanceTraits::fl_media::SoundTransform> itr(new (mh) InstanceTraits::fl_media::SoundTransform(vm, DAT_142f068f0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423b9070

// @f4 0x1423b9150
namespace f4m_1423b9150 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod DAT_146592670;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423b9150(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146592670)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423b9150

// @f4 0x1423b91c0
namespace f4m_1423b91c0 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double FUN_1421ae900(void* first, Object* object, Source* source);
void FUN_1420872e0(void* context, uint32_t* count, double* amount);
extern int DAT_146592688;
extern void (*DAT_146592680)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423b91c0(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = FUN_1421ae900(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        FUN_1420872e0(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        DAT_146592680(DAT_146592688 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423b91c0

// @f4 0x1423b9250
namespace f4m_1423b9250 {
extern int DAT_1465924e8;
extern void (*DAT_1465924e0)(long long, unsigned int*);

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
void FUN_1423b9250(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_1465924e0(static_cast<long long>(DAT_1465924e8) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe3) | 3;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace f4m_1423b9250

// @f4 0x1423b92c0
namespace f4m_1423b92c0 {
extern int DAT_1465924f8;
extern void (*DAT_1465924f0)(long long, unsigned int*);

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
void FUN_1423b92c0(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_1465924f0(static_cast<long long>(DAT_1465924f8) + source->offset, &lookup.code);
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
}   // namespace f4m_1423b92c0

// @f4 0x1423b9330
namespace f4m_1423b9330 {
struct RefObject_1423b9330
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Holder_1423b9330
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct Context_1423b9330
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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject_1423b9330** out);

extern LookupFn DAT_146592500;
extern int32_t DAT_146592508;

void FUN_142081560(void* target, RefObject_1423b9330* obj);
void FUN_1420c6790(RefObject_1423b9330* obj);

static inline void ReleaseRef(RefObject_1423b9330* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423b9330(void* unused, Context_1423b9330* ctx, Holder_1423b9330* holder, void* target)
{
    struct Locals_1423b9330
    {
        Context_1423b9330* ctx;
        void* target;
        RefObject_1423b9330* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    DAT_146592500(holder->unk10 + DAT_146592508, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject_1423b9330* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        FUN_142081560(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace f4m_1423b9330

// @f4 0x1423b93e0
namespace f4m_1423b93e0 {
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

extern "C" void FUN_142216d90(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_142216df0(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits);
extern const ClassInfo DAT_142f05e30;
extern const void* const DAT_142f07260[];
extern const void* const DAT_142f071e0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class SoundChannel
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundChannel(VM& vm, const ClassInfo& ci)
    {
        FUN_142216d90(this, vm, ci);
        vtable = DAT_142f07260;
    }
    static Pickable<SoundChannel> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class SoundChannel
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundChannel(VM& vm, const ClassInfo& ci)
    {
        FUN_142216df0(this, vm, ci);
        vtable = DAT_142f071e0;
    }
};
}}

namespace Classes { namespace fl_media {
class SoundChannel;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f05e30 (TypeInfo "SoundChannel", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::SoundChannel> ClassTraits::fl_media::SoundChannel::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<SoundChannel> ctr(new (mh) SoundChannel(vm, DAT_142f05e30));
    Pickable<InstanceTraits::fl_media::SoundChannel> itr(new (mh) InstanceTraits::fl_media::SoundChannel(vm, DAT_142f05e30));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423b93e0

// @f4 0x1423b94c0
namespace f4m_1423b94c0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423b94c0
{
    virtual ~NativeBaseA_1423b94c0();
};

struct NativeBaseB_1423b94c0
{
    virtual ~NativeBaseB_1423b94c0();
};

struct NativeTarget_1423b94c0 : NativeBaseA_1423b94c0, NativeBaseB_1423b94c0
{
};

extern void (NativeTarget_1423b94c0::*DAT_146592510)(bool& result);

struct CallState_1423b94c0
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

struct CallArgs_1423b94c0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423b94c0* target;  // 0x10
};

struct ResultValue_1423b94c0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423b94c0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423b94c0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423b94c0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423b94c0* state;
    ResultSlot_1423b94c0* out;
    bool result;
};

void FUN_1423b94c0(void* self, CallState_1423b94c0* state, CallArgs_1423b94c0* args, ResultSlot_1423b94c0* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146592510)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423b94c0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423b94c0(flag);
    }
}
}   // namespace f4m_1423b94c0

// @f4 0x1423b9530
namespace f4m_1423b9530 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod DAT_146592520;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423b9530(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146592520)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423b9530

// @f4 0x1423b95a0
namespace f4m_1423b95a0 {
extern void (*DAT_146592530)(void* target, void* slot);
extern int32_t DAT_146592538;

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

void FUN_1423b95a0(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    DAT_146592530(anchor + DAT_146592538, &frame.ref);
    if (!frame.object->visible)
        FUN_142081480(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423b95a0

// @f4 0x1423b9610
namespace f4m_1423b9610 {
extern int DAT_146592548;
extern void (*DAT_146592540)(void*, void*);

void FUN_1423b9610(void* apA, void* apB, char* apC, void* apD)
{
	DAT_146592540(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592548, apD);
}
}   // namespace f4m_1423b9610

// @f4 0x1423b9630
namespace f4m_1423b9630 {
struct Object
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Source
{
    uint8_t unknown000[0x10];
    uint8_t* unknown010;
};

struct Result
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
};

struct Aux
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void FUN_1423ba6b0(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t DAT_146592558;
extern void (*DAT_146592550)(uint8_t*, uint64_t, uint64_t, uint64_t);

void FUN_1423b9630(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    FUN_1423ba6b0(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    DAT_146592550(data + DAT_146592558, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace f4m_1423b9630

// @f4 0x1423b97f0
namespace f4m_1423b97f0 {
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

extern "C" void FUN_142216d90(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_142216df0(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits);
extern const ClassInfo DAT_142f05fb0;
extern const void* const DAT_142f073e0[];
extern const void* const DAT_142f07360[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class Sound
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Sound(VM& vm, const ClassInfo& ci)
    {
        FUN_142216d90(this, vm, ci);
        vtable = DAT_142f073e0;
    }
    static Pickable<Sound> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class Sound
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Sound(VM& vm, const ClassInfo& ci)
    {
        FUN_142216df0(this, vm, ci);
        vtable = DAT_142f07360;
    }
};
}}

namespace Classes { namespace fl_media {
class Sound;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f05fb0 (TypeInfo "Sound", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::Sound> ClassTraits::fl_media::Sound::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Sound> ctr(new (mh) Sound(vm, DAT_142f05fb0));
    Pickable<InstanceTraits::fl_media::Sound> itr(new (mh) InstanceTraits::fl_media::Sound(vm, DAT_142f05fb0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423b97f0

// @f4 0x1423b98d0
namespace f4m_1423b98d0 {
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

extern "C" void FUN_142216d90(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* FUN_142216df0(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits) throw();
extern const ClassInfo DAT_142f06708;
extern const void* const DAT_142f06be0[];
extern const void* const DAT_142f06c40[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class Camera
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Camera(VM& vm, const ClassInfo& ci)
    {
        FUN_142216d90(this, vm, ci);
        vtable = DAT_142f06be0;
    }
    static Pickable<Camera> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class Camera;
}}

namespace Classes { namespace fl_media {
class Camera
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Camera(ClassTraits::fl_media::Camera& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f06c40;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f06708 (TypeInfo "Camera", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::Camera> ClassTraits::fl_media::Camera::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Camera> ctr(new (mh) Camera(vm, DAT_142f06708));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_media::Camera> itr(static_cast<InstanceTraits::fl_media::Camera*>(itrMemory ? FUN_142216df0(itrMemory, vm, DAT_142f06708) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_media::Camera> cl(new (mh) Classes::fl_media::Camera(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423b98d0

// @f4 0x1423b99c0
namespace f4m_1423b99c0 {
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
extern const ClassInfo DAT_142f06600;
extern const void* const DAT_142f06e30[];
extern const void* const DAT_142f06db0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class ID3Info
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ID3Info(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f06e30;
    }
    static Pickable<ID3Info> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class ID3Info
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ID3Info(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f06db0;
    }
};
}}

namespace Classes { namespace fl_media {
class ID3Info;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f06600 (TypeInfo "ID3Info", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::ID3Info> ClassTraits::fl_media::ID3Info::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ID3Info> ctr(new (mh) ID3Info(vm, DAT_142f06600));
    Pickable<InstanceTraits::fl_media::ID3Info> itr(new (mh) InstanceTraits::fl_media::ID3Info(vm, DAT_142f06600));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423b99c0

// @f4 0x1423b9aa0
namespace f4m_1423b9aa0 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod DAT_146592570;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423b9aa0(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146592570)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423b9aa0

// @f4 0x1423b9b10
namespace f4m_1423b9b10 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod DAT_146592580;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423b9b10(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146592580)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423b9b10

// @f4 0x1423b9b80
namespace f4m_1423b9b80 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod DAT_146592590;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423b9b80(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146592590)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423b9b80

// @f4 0x1423b9bf0
namespace f4m_1423b9bf0 {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct Context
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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn DAT_1465925a0;
extern int32_t DAT_1465925a8;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423b9bf0(void* unused, Context* ctx, Holder* holder, void* target)
{
    struct Locals
    {
        Context* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    DAT_1465925a0(holder->unk10 + DAT_1465925a8, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        FUN_142081560(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace f4m_1423b9bf0

// @f4 0x1423b9ca0
namespace f4m_1423b9ca0 {
struct MovieHeap;
struct MovieLoadContext;
struct ObjectDefinition;
struct MovieRoot
{
    const void* dispatch;
};
struct MovieChild
{
    const void* dispatch;
};
struct MovieWrapper;

struct HeapDispatch
{
    void (*heapOperations[10])();
    void* (*allocate)(MovieHeap*, size_t, const void*);
};

struct MovieHeap
{
    const HeapDispatch* dispatch;

    void* Allocate(size_t bytes)
    {
        return dispatch->allocate(this, bytes, nullptr);
    }
};

struct MovieLoadContext
{
    void* loadStates[6];
    MovieHeap* heap;
};

extern const void* const DAT_142f07560[];
extern const void* const DAT_142f074e0[];
extern const ObjectDefinition DAT_142f06010;

void FUN_142166e80(MovieRoot*, MovieLoadContext*, const ObjectDefinition*);
void FUN_142166ee0(MovieChild*, MovieLoadContext*, const ObjectDefinition*);
void FUN_1420cfe40(MovieRoot*, MovieChild*);
void FUN_14205f840(MovieWrapper*, MovieRoot*);

struct MovieInstance
{
    MovieRoot* root;

    MovieInstance* FUN_1423b9ca0(MovieLoadContext* context);
};

MovieInstance* MovieInstance::FUN_1423b9ca0(MovieLoadContext* context)
{
    MovieHeap* heap = context->heap;
    MovieRoot* newRoot = static_cast<MovieRoot*>(heap->Allocate(0xd0));
    if (newRoot)
    {
        FUN_142166e80(newRoot, context, &DAT_142f06010);
        newRoot->dispatch = DAT_142f07560;
    }
    else
        newRoot = nullptr;
    const HeapDispatch* dispatch = heap->dispatch;
    root = newRoot;
    MovieChild* child = static_cast<MovieChild*>(dispatch->allocate(heap, 0xf0, nullptr));
    if (child)
    {
        FUN_142166ee0(child, context, &DAT_142f06010);
        child->dispatch = DAT_142f074e0;
    }
    else
        child = nullptr;
    FUN_1420cfe40(root, child);

    MovieWrapper* wrapper = static_cast<MovieWrapper*>(heap->Allocate(0x50));
    if (wrapper)
        FUN_14205f840(wrapper, root);
    return this;
}
}   // namespace f4m_1423b9ca0

// @f4 0x1423b9e30
namespace f4m_1423b9e30 {
extern int DAT_1465925c8;
extern void (*DAT_1465925c0)(void*, void*);

void FUN_1423b9e30(void* apA, void* apB, char* apC, void* apD)
{
	DAT_1465925c0(*reinterpret_cast<char**>(apC + 0x10) + DAT_1465925c8, apD);
}
}   // namespace f4m_1423b9e30

// @f4 0x1423b9e50
namespace f4m_1423b9e50 {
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

extern "C" void FUN_142216d90(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* FUN_142216df0(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits) throw();
extern const ClassInfo DAT_142f06890;
extern const void* const DAT_142f06e90[];
extern const void* const DAT_142f06ef0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class Microphone
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Microphone(VM& vm, const ClassInfo& ci)
    {
        FUN_142216d90(this, vm, ci);
        vtable = DAT_142f06e90;
    }
    static Pickable<Microphone> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class Microphone;
}}

namespace Classes { namespace fl_media {
class Microphone
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Microphone(ClassTraits::fl_media::Microphone& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f06ef0;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f06890 (TypeInfo "Microphone", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::Microphone> ClassTraits::fl_media::Microphone::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Microphone> ctr(new (mh) Microphone(vm, DAT_142f06890));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_media::Microphone> itr(static_cast<InstanceTraits::fl_media::Microphone*>(itrMemory ? FUN_142216df0(itrMemory, vm, DAT_142f06890) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_media::Microphone> cl(new (mh) Classes::fl_media::Microphone(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423b9e50

// @f4 0x1423b9f40
namespace f4m_1423b9f40 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod DAT_1465925d0;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423b9f40(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_1465925d0)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423b9f40

// @f4 0x1423b9fb0
namespace f4m_1423b9fb0 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double FUN_1421ae900(void* first, Object* object, Source* source);
void FUN_1420872e0(void* context, uint32_t* count, double* amount);
extern int DAT_1465925e8;
extern void (*DAT_1465925e0)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423b9fb0(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = FUN_1421ae900(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        FUN_1420872e0(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        DAT_1465925e0(DAT_1465925e8 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423b9fb0
