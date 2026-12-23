// src/f4staging/f4blk_1423b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x1423bf0c0
namespace f4m_1423bf0c0 {
struct SubObject {
    void* vtable;
};

struct ObjectAllocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual SubObject* Allocate(uint32_t size, uint32_t alignment);
};

struct ConstructionParams {
    uint8_t unknown_00[0x30];
    ObjectAllocator* allocator;
};

// Owning pointer to the object this function builds; returned by value.
struct ObjectHolder {
    explicit ObjectHolder(SubObject* object) : primary(object) {}

    SubObject* primary;
};

extern char DAT_142f09150;
extern char DAT_142f0b4b0;
extern char DAT_142f0b430;
extern char DAT_142f0b510;

void FUN_142166e80(SubObject* object, ConstructionParams* params, void* baseTable);
void FUN_142166ee0(SubObject* object, ConstructionParams* params, void* baseTable);
void FUN_1420cfe40(SubObject* primary, SubObject* secondary);
void FUN_14205f840(SubObject* object, SubObject* primary);

// Builds the primary object and attaches two helper objects to it, all from the caller's allocator.
ObjectHolder FUN_1423bf0c0(ConstructionParams* params)
{
    ObjectAllocator* allocator = params->allocator;

    SubObject* primary = allocator->Allocate(0xd0, 0);
    if (primary) {
        FUN_142166e80(primary, params, &DAT_142f09150);
        primary->vtable = &DAT_142f0b4b0;
    }
    else
        primary = 0;
    ObjectHolder holder(primary);

    SubObject* secondary = allocator->Allocate(0xf0, 0);
    if (secondary) {
        FUN_142166ee0(secondary, params, &DAT_142f09150);
        secondary->vtable = &DAT_142f0b430;
    }
    else
        secondary = 0;
    FUN_1420cfe40(holder.primary, secondary);

    SubObject* detail = allocator->Allocate(0x50, 0);
    if (detail) {
        FUN_14205f840(detail, holder.primary);
        detail->vtable = &DAT_142f0b510;
    }
    return holder;
}
}   // namespace f4m_1423bf0c0

// @f4 0x1423bf2a0
namespace f4m_1423bf2a0 {
extern void (*DAT_146592840)(void* target, void* slot);
extern int32_t DAT_146592848;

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

void FUN_1423bf2a0(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    DAT_146592840(anchor + DAT_146592848, &frame.ref);
    if (!frame.object->visible)
        FUN_142081480(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423bf2a0

// @f4 0x1423bf310
namespace f4m_1423bf310 {
// Bound native method taking one handle argument; the target object derives from two bases, so the stored member
// pointer carries a this adjustment.
struct NativeBaseA_1423bf310
{
    virtual ~NativeBaseA_1423bf310();
};

struct NativeBaseB_1423bf310
{
    virtual ~NativeBaseB_1423bf310();
};

struct NativeTarget_1423bf310 : NativeBaseA_1423bf310, NativeBaseB_1423bf310
{
};

extern void (NativeTarget_1423bf310::*DAT_146592cf0)(bool& result, uint64_t handle);

struct CallState_1423bf310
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

struct CallArgs_1423bf310
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423bf310* target;  // 0x10
};

struct ResultValue_1423bf310
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423bf310(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423bf310
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423bf310 value;  // 0x10
};

// Temporary argument value; releases what it holds when it goes out of scope.
struct ArgValue_1423bf310;
void FUN_1420c6b30(ArgValue_1423bf310* value) throw();
void FUN_1420c6890(ArgValue_1423bf310* value) throw();

struct ArgValue_1423bf310
{
    uint32_t type;
    uint64_t data;
    uint64_t handle;
    uint64_t unknown18;

    ArgValue_1423bf310() : type(0), data(0) {}
    ~ArgValue_1423bf310()
    {
        const uint32_t flags = type;
        if ((int)(flags & 0x1F) > 9)
        {
            if ((char)(flags >> 9) & 1)
                FUN_1420c6b30(this);
            else
                FUN_1420c6890(this);
        }
    }
};

extern const char DAT_142f09060[];
void FUN_1420852c0(CallState_1423bf310* state, const char* name, ArgValue_1423bf310* out, void* extra) throw();

// The call keeps its inputs, the returned flag and the argument together.
struct CallContext_1423bf310
{
    CallState_1423bf310* state;
    ResultSlot_1423bf310* out;
    bool result;
    uint64_t handle;
};

void FUN_1423bf310(void* self, CallState_1423bf310* state, CallArgs_1423bf310* args, ResultSlot_1423bf310* out,
                   uint32_t argCount, void* extra)
{
    NativeTarget_1423bf310* target = args->target;
    CallContext_1423bf310 context = { state, out, false, 0 };
    if (argCount > 0)
    {
        ArgValue_1423bf310 arg;
        FUN_1420852c0(state, DAT_142f09060, &arg, extra);
        context.handle = arg.handle;
    }
    if (!state->failed)
        (target->*DAT_146592cf0)(context.result, context.handle);
    if (!context.state->failed)
    {
        ResultSlot_1423bf310* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423bf310(flag);
    }
}
}   // namespace f4m_1423bf310

// @f4 0x1423bf4f0
namespace f4m_1423bf4f0 {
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
extern const ClassInfo DAT_142f08d88;
extern const void* const DAT_142f0b710[];
extern const void* const DAT_142f0b690[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_geom {
class PerspectiveProjection
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    PerspectiveProjection(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f0b710;
    }
    static Pickable<PerspectiveProjection> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_geom {
class PerspectiveProjection
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    PerspectiveProjection(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f0b690;
    }
};
}}

namespace Classes { namespace fl_geom {
class PerspectiveProjection;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f08d88 (TypeInfo "PerspectiveProjection", package "flash.geom"; its factory slot is this function)
Pickable<ClassTraits::fl_geom::PerspectiveProjection> ClassTraits::fl_geom::PerspectiveProjection::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<PerspectiveProjection> ctr(new (mh) PerspectiveProjection(vm, DAT_142f08d88));
    Pickable<InstanceTraits::fl_geom::PerspectiveProjection> itr(new (mh) InstanceTraits::fl_geom::PerspectiveProjection(vm, DAT_142f08d88));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423bf4f0

// @f4 0x1423bf5d0
namespace f4m_1423bf5d0 {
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

extern LookupFn DAT_146592db0;
extern int32_t DAT_146592db8;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423bf5d0(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_146592db0(holder->unk10 + DAT_146592db8, &l.obj);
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
}   // namespace f4m_1423bf5d0

// @f4 0x1423bf680
namespace f4m_1423bf680 {
struct CallContext;

struct Machine
{
    uint8_t executionState[0xa8];
    bool parsing;
};

struct ObjectValue
{
    uint32_t flags;
    void* reference;
    uint8_t* object;
};

struct Value
{
    uint32_t flags;
    void* reference;
    uint64_t payload;
    uint64_t extra;
};

struct CallArguments
{
    Machine* machine;
    CallContext* context;
    double first;
    double second;
};

extern int32_t DAT_146592d18;
extern void (*DAT_146592d10)(void* object, CallContext* context, double first, double second);

double FUN_1421ae900();
bool* FUN_1420872e0(const Value* value, bool* converted, double* result);

void FUN_1423bf680(void* binding, Machine* machine, const ObjectValue* receiver, CallContext* context,
                   uint32_t argumentCount, const Value* values)
{
    uint8_t* object = receiver->object;
    double defaultSecond = FUN_1421ae900();
    double defaultFirst = FUN_1421ae900();
    CallArguments arguments;
    arguments.machine = machine;
    arguments.context = context;
    arguments.first = defaultFirst;
    if (argumentCount > 0)
    {
        bool parsed;
        FUN_1420872e0(values, &parsed, &arguments.first);
    }

    arguments.second = defaultSecond;
    if (!machine->parsing)
    {
        if (argumentCount > 1)
        {
            bool parsed;
            FUN_1420872e0(values + 1, &parsed, &arguments.second);
            defaultSecond = arguments.second;
        }
        if (!machine->parsing)
            DAT_146592d10(object + DAT_146592d18, arguments.context, arguments.first, defaultSecond);
    }
}
}   // namespace f4m_1423bf680

// @f4 0x1423bf800
namespace f4m_1423bf800 {
extern "C" void FUN_1420852c0(void* manager, void* table, void* out, void* arg);
extern "C" void FUN_1420c6890(void* handle);
extern "C" void FUN_1420c6b30(void* handle);

extern "C" char DAT_142f09120[];
extern "C" int DAT_146592d28;
extern "C" void (*DAT_146592d20)(void*, void*, void*);

// A value handle filled by the lookup: a type tag followed by object pointers.  src: layout of the released handle
struct Handle {
    int type;       // 0x00
    void* ptr08;    // 0x08
    void* ptr10;    // 0x10
    void* ptr18;    // 0x18
};

// The object that owns the lookup table and the dispatch flag.
struct Manager {
    uint64_t f000, f008, f010, f018, f020, f028, f030, f038;
    uint64_t f040, f048, f050, f058, f060, f068, f070, f078;
    uint64_t f080, f088, f090, f098, f0a0;
    uint8_t dispatchFlag;   // 0xa8
};

// The object holding a pointer to the dispatch table.
struct Holder {
    uint64_t f00, f08;
    void* tableBase;        // 0x10
};

// Looks up a handle, releases it when required, then dispatches to the callback.
void FUN_1423bf800(void* unused, Manager* manager, Holder* holder, void* arg4,
                   uint32_t count, void* arg6)
{
    void* base = holder->tableBase;
    Handle handle;
    void* payload = 0;
    if (count > 0) {
        handle.type = 0;
        handle.ptr08 = 0;
        FUN_1420852c0(manager, DAT_142f09120, &handle, arg6);
        int tag = handle.type;
        payload = handle.ptr10;
        if ((tag & 0x1f) > 9) {
            uint8_t releaseFlag = (uint8_t)((uint32_t)tag >> 9);
            if (releaseFlag & 1)
                FUN_1420c6b30(&handle);
            else
                FUN_1420c6890(&handle);
        }
    }
    if (manager->dispatchFlag == 0)
        DAT_146592d20((char*)base + DAT_146592d28, arg4, payload);
}
}   // namespace f4m_1423bf800

// @f4 0x1423bf8b0
namespace f4m_1423bf8b0 {
struct ScriptObject
{
    const void* dispatch;
    uintptr_t collector;
    ScriptObject* next;
    ScriptObject* previous;
    volatile uint32_t referenceState;
};

void FUN_1420c6790(ScriptObject* object);

struct ScriptReference
{
    ScriptObject* object;

    void Release()
    {
        ScriptObject* target = object;
        if (target && !(reinterpret_cast<uintptr_t>(target) & 1))
        {
            const uint32_t state = target->referenceState;
            if (state & 0x3fffff)
            {
                target->referenceState = state - 1;
                FUN_1420c6790(target);
            }
        }
    }

    ScriptReference Copy() const
    {
        ScriptReference copy = { object };
        if (copy.object)
        {
            ++copy.object->referenceState;
            copy.object->referenceState &= 0x8fbfffff;
        }
        return copy;
    }
};

struct LoadState
{
    std::aligned_storage<0xa8, 8>::type state;
    bool cancelled;
};

struct ResultReceiver;

struct ScriptSource
{
    const void* dispatch;
    uint64_t flags;
    char* object;
};

struct ScriptCallbackState
{
    LoadState* load;
    ResultReceiver* receiver;
    ScriptReference result;
};

extern void (*DAT_146592ac0)(void* receiver, ScriptReference* result);
extern int32_t DAT_146592ac8;

void FUN_142081560(ResultReceiver* receiver, ScriptObject* object);

void FUN_1423bf8b0(void* unusedContext, LoadState* load, const ScriptSource* source, ResultReceiver* receiver)
{
    ScriptCallbackState callback = { load, receiver, { 0 } };
    DAT_146592ac0(source->object + DAT_146592ac8, &callback.result);
    if (!callback.load->cancelled)
    {
        ResultReceiver* destination = callback.receiver;
        ScriptReference result = callback.result.Copy();
        FUN_142081560(destination, result.object);
        result.Release();
    }
    callback.result.Release();
}
}   // namespace f4m_1423bf8b0

// @f4 0x1423bf960
namespace f4m_1423bf960 {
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

extern LookupFn DAT_146592dd0;
extern int32_t DAT_146592dd8;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423bf960(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_146592dd0(holder->unk10 + DAT_146592dd8, &l.obj);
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
}   // namespace f4m_1423bf960

// @f4 0x1423bfc00
namespace f4m_1423bfc00 {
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

extern LookupFn DAT_146592de0;
extern int32_t DAT_146592de8;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423bfc00(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_146592de0(holder->unk10 + DAT_146592de8, &l.obj);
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
}   // namespace f4m_1423bfc00

// @f4 0x1423bfda0
namespace f4m_1423bfda0 {
class __multiple_inheritance Listener;

struct MovieContext
{
    void* movieState[21];
    bool blockCallbacks;
};

struct CallbackTarget
{
    void* handler;
    void* movie;
    Listener* listener;
};

struct ActionValue
{
    uint32_t type;
    void* objectInterface;
    double number;
    double auxiliary;
};

union CallbackResult
{
    ActionValue* value;
    double storage;
};

struct CallbackArguments
{
    MovieContext* context;
    CallbackResult result;
    double number;
};

double FUN_1421ae900();
extern void (Listener::*DAT_146592ae0)(double*);

void FUN_1423bfda0(void* handler, MovieContext* context, const CallbackTarget* target,
                  ActionValue* result)
{
    Listener* listener = target->listener;
    CallbackArguments callback;
    callback.context = context;
    callback.result.value = result;
    callback.number = FUN_1421ae900();

    (listener->*DAT_146592ae0)(&callback.number);
    if (!callback.context->blockCallbacks)
    {
        ActionValue* value = callback.result.value;
        const uint32_t type = value->type;
        value->number = callback.number;
        value->type = (type & ~0x1bu) | 4;
        value->auxiliary = callback.result.storage;
    }
}
}   // namespace f4m_1423bfda0

// @f4 0x1423bfe10
namespace f4m_1423bfe10 {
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

extern LookupFn DAT_146592df0;
extern int32_t DAT_146592df8;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423bfe10(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_146592df0(holder->unk10 + DAT_146592df8, &l.obj);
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
}   // namespace f4m_1423bfe10

// @f4 0x1423bfec0
namespace f4m_1423bfec0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423bfec0
{
    virtual ~NativeBaseA_1423bfec0();
};

struct NativeBaseB_1423bfec0
{
    virtual ~NativeBaseB_1423bfec0();
};

struct NativeTarget_1423bfec0 : NativeBaseA_1423bfec0, NativeBaseB_1423bfec0
{
};

extern void (NativeTarget_1423bfec0::*DAT_146592d50)(bool& result);

struct CallState_1423bfec0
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

struct CallArgs_1423bfec0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423bfec0* target;  // 0x10
};

struct ResultValue_1423bfec0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423bfec0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423bfec0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423bfec0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423bfec0* state;
    ResultSlot_1423bfec0* out;
    bool result;
};

void FUN_1423bfec0(void* self, CallState_1423bfec0* state, CallArgs_1423bfec0* args, ResultSlot_1423bfec0* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146592d50)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423bfec0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423bfec0(flag);
    }
}
}   // namespace f4m_1423bfec0

// @f4 0x1423bff30
namespace f4m_1423bff30 {
// The object whose flag decides whether the value is passed on.  src: reasoned
// name (call site; flag byte at +0xA8)
struct SampleTarget {
    uint8_t pad00[0xA8];  // 0x00
    uint8_t enabled;      // 0xA8
};

// The record that carries a byte offset into the hook block.  src: reasoned
// name (call site; pointer-sized offset at +0x10)
struct SampleRecord {
    uint8_t pad00[0x10];  // 0x00
    intptr_t offset;      // 0x10
};

extern "C" double FUN_1421ae900(void* a, void* b, void* c, void* d);
extern "C" void* FUN_1420872e0(void* context, uint32_t* count, double* value);

// Function hook used for the sampled value, with its base offset next to it.
extern "C" void (*DAT_146592af0)(intptr_t address, void* userData, double value);
extern "C" int32_t DAT_146592af8;

// Samples a value and passes it to the engine hook when the target has not
// disabled sampling.  src: reasoned name (call site; hook pair in .data)
void Sample_InvokeHook(void* owner, SampleTarget* target, SampleRecord* record,
                       void* userData, uint32_t count, void* context)
{
    intptr_t offset = record->offset;
    double value = FUN_1421ae900(owner, target, record, userData);
    struct SampleCall {
        SampleTarget* target;  // 0x00
        void* userData;        // 0x08
        double value;          // 0x10
    } call;
    call.target = target;
    call.userData = userData;
    call.value = value;
    if (count > 0)
        FUN_1420872e0(context, &count, &call.value);
    if (target->enabled == 0)
        DAT_146592af0(offset + DAT_146592af8, call.userData, call.value);
}
}   // namespace f4m_1423bff30

// @f4 0x1423bffc0
namespace f4m_1423bffc0 {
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

extern LookupFn DAT_146592a00;
extern int32_t DAT_146592a08;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423bffc0(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_146592a00(holder->unk10 + DAT_146592a08, &l.obj);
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
}   // namespace f4m_1423bffc0
