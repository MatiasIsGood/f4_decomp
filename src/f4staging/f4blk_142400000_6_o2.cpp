// src/f4staging/f4blk_142400000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1424061b0
namespace f4m_1424061b0 {
// State object consulted by the query at 0x142101950.
struct QueryTarget {
    uint64_t unk00;
    uint64_t unk08;
    void* state;                // +0x10
};

// A record whose +0x2d0 slot holds the query target.
struct QueryRecord {
    uint8_t reserved[0x2d0];
    QueryTarget* target;        // +0x2d0
};

// An intermediate holder whose +0x80 slot holds the record.
struct QueryHolder {
    uint8_t reserved[0x80];
    QueryRecord* record;        // +0x80
};

// The receiver: its +0x28 slot holds the holder.
struct QueryOwner {
    uint8_t reserved[0x28];
    QueryHolder* holder;        // +0x28
};

extern "C" int FUN_142101950(void* state);

// FUN_1424061b0: asks the state query whether the owner's current state is active.
void FUN_1424061b0(QueryOwner* self, bool* out)
{
    QueryHolder* holder = self->holder;
    QueryRecord* record = holder->record;
    QueryTarget* target = record->target;
    void* state = target->state;
    *out = FUN_142101950(state) != 0;
}
}   // namespace f4m_1424061b0

// @f4 0x1424061f0
namespace f4m_1424061f0 {
extern "C" int FUN_142101290(void* self);

struct Obj_1424061f0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

struct Inner_1424061f0 {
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
    void* unk80;
};

struct Sub_1424061f0 {
    uint8_t unk00[0x2d0];
    void* unk2d0;
};

extern "C" void FUN_1424061f0(Obj_1424061f0* self, uint8_t* out)
{
    Inner_1424061f0* inner = static_cast<Inner_1424061f0*>(self->unk28);
    Sub_1424061f0* sub = static_cast<Sub_1424061f0*>(inner->unk80);
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(sub->unk2d0) + 0x10);
    int result = FUN_142101290(target);
    *out = result != 0 ? 1 : 0;
}
}   // namespace f4m_1424061f0

// @f4 0x142406380
namespace f4m_142406380 {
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
extern int DAT_146593658;
extern void (*DAT_146593650)(char* destination, char* text, bool flag);

void FUN_142406380(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(arg);
    if (!source->locked)
        DAT_146593650(data + DAT_146593658, text, flag);
}
}   // namespace f4m_142406380

// @f4 0x1424063e0
namespace f4m_1424063e0 {
struct RefCountedMember { char pad0[0x18]; int32_t refCount; };
struct SubsystemBlock { char pad0[0x40]; RefCountedMember member; };
struct Subsystem { char pad0[0x208]; SubsystemBlock* block; };
struct OwnerNode { char pad0[0x10]; Subsystem* subsystem; char pad1[0x90]; uint8_t suppressed; };
struct ContextNode { char pad0[0x10]; char* base; };
extern int32_t DAT_146593b48;
extern void (*DAT_146593b40)(void* adjusted, RefCountedMember** holder);
void FUN_142081480(void* target, RefCountedMember** holder);
void FUN_1421aca00(RefCountedMember* holder);
struct CallFrame {
    OwnerNode* owner;
    void* target;
    RefCountedMember* holder;
};

void FUN_1424063e0(void*, OwnerNode* owner, ContextNode* context, void* target)
{
    char* base = context->base;
    CallFrame frame;
    frame.owner = owner;
    frame.target = target;
    OwnerNode* node = frame.owner;
    frame.holder = &node->subsystem->block->member;
    frame.holder->refCount++;
    DAT_146593b40(base + DAT_146593b48, &frame.holder);
    if (frame.owner->suppressed == 0) {
        FUN_142081480(frame.target, &frame.holder);
    }
    RefCountedMember* holder = frame.holder;
    if (--holder->refCount == 0) {
        FUN_1421aca00(holder);
    }
}
}   // namespace f4m_1424063e0

// @f4 0x142406450
namespace f4m_142406450 {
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
extern int DAT_1465936d8;
extern void (*DAT_1465936d0)(char* destination, char* text, bool flag);

void FUN_142406450(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(arg);
    if (!source->locked)
        DAT_1465936d0(data + DAT_1465936d8, text, flag);
}
}   // namespace f4m_142406450

// @f4 0x142406600
namespace f4m_142406600 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_142406600
{
    virtual ~NativeBaseA_142406600();
};

struct NativeBaseB_142406600
{
    virtual ~NativeBaseB_142406600();
};

struct NativeTarget_142406600 : NativeBaseA_142406600, NativeBaseB_142406600
{
};

extern void (NativeTarget_142406600::*DAT_1465936e0)(bool& result);

struct CallState_142406600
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

struct CallArgs_142406600
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_142406600* target;  // 0x10
};

struct ResultValue_142406600
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_142406600(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_142406600
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_142406600 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_142406600* state;
    ResultSlot_142406600* out;
    bool result;
};

void FUN_142406600(void* self, CallState_142406600* state, CallArgs_142406600* args, ResultSlot_142406600* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_1465936e0)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_142406600* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_142406600(flag);
    }
}
}   // namespace f4m_142406600

// @f4 0x142406670
namespace f4m_142406670 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_142406670
{
    virtual ~NativeBaseA_142406670();
};

struct NativeBaseB_142406670
{
    virtual ~NativeBaseB_142406670();
};

struct NativeTarget_142406670 : NativeBaseA_142406670, NativeBaseB_142406670
{
};

extern void (NativeTarget_142406670::*DAT_146593660)(bool& result);

struct CallState_142406670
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

struct CallArgs_142406670
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_142406670* target;  // 0x10
};

struct ResultValue_142406670
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_142406670(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_142406670
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_142406670 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_142406670* state;
    ResultSlot_142406670* out;
    bool result;
};

void FUN_142406670(void* self, CallState_142406670* state, CallArgs_142406670* args, ResultSlot_142406670* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146593660)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_142406670* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_142406670(flag);
    }
}
}   // namespace f4m_142406670

// @f4 0x142406790
namespace f4m_142406790 {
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
extern const ClassInfo DAT_142f145b0;
extern const void* const DAT_142f17110[];
extern const void* const DAT_142f17170[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class Extensions
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Extensions(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f17110;
    }
    static Pickable<Extensions> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class Extensions;
}}

namespace Classes { namespace fl_gfx {
class Extensions
{
public:
    const void* const* vtable;
    char pad08[0x48];
    uint32_t EDGEAA_INHERIT;
    uint32_t EDGEAA_ON;
    uint32_t EDGEAA_OFF;
    uint32_t EDGEAA_DISABLE;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Extensions(ClassTraits::fl_gfx::Extensions& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f17170;
        EDGEAA_INHERIT = 0;
        EDGEAA_ON = 1;
        EDGEAA_OFF = 2;
        EDGEAA_DISABLE = 3;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f145b0 (TypeInfo "Extensions", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::Extensions> ClassTraits::fl_gfx::Extensions::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Extensions> ctr(new (mh) Extensions(vm, DAT_142f145b0));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::Extensions> itr(static_cast<InstanceTraits::fl_gfx::Extensions*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f145b0) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::Extensions> cl(new (mh) Classes::fl_gfx::Extensions(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142406790

// @f4 0x142406880
namespace f4m_142406880 {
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
extern int DAT_1465936f8;
extern void (*DAT_1465936f0)(char* destination, char* text, bool flag);

void FUN_142406880(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(arg);
    if (!source->locked)
        DAT_1465936f0(data + DAT_1465936f8, text, flag);
}
}   // namespace f4m_142406880

// @f4 0x1424068e0
namespace f4m_1424068e0 {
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
extern int DAT_146593678;
extern void (*DAT_146593670)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1424068e0(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        DAT_146593670(DAT_146593678 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1424068e0

// @f4 0x142406a60
namespace f4m_142406a60 {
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

extern "C" void FUN_142217550(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_1422175c0(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits);
extern const ClassInfo DAT_142f16190;
extern const void* const DAT_142f17c90[];
extern const void* const DAT_142f17c10[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class KeyboardEventEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    KeyboardEventEx(VM& vm, const ClassInfo& ci)
    {
        FUN_142217550(this, vm, ci);
        vtable = DAT_142f17c90;
    }
    static Pickable<KeyboardEventEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class KeyboardEventEx
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    KeyboardEventEx(VM& vm, const ClassInfo& ci)
    {
        FUN_1422175c0(this, vm, ci);
        vtable = DAT_142f17c10;
    }
};
}}

namespace Classes { namespace fl_gfx {
class KeyboardEventEx;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f16190 (TypeInfo "KeyboardEventEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::KeyboardEventEx> ClassTraits::fl_gfx::KeyboardEventEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<KeyboardEventEx> ctr(new (mh) KeyboardEventEx(vm, DAT_142f16190));
    Pickable<InstanceTraits::fl_gfx::KeyboardEventEx> itr(new (mh) InstanceTraits::fl_gfx::KeyboardEventEx(vm, DAT_142f16190));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_142406a60

// @f4 0x142406b40
namespace f4m_142406b40 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_142406b40
{
    virtual ~NativeBaseA_142406b40();
};

struct NativeBaseB_142406b40
{
    virtual ~NativeBaseB_142406b40();
};

struct NativeTarget_142406b40 : NativeBaseA_142406b40, NativeBaseB_142406b40
{
};

extern void (NativeTarget_142406b40::*DAT_146593700)(bool& result);

struct CallState_142406b40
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

struct CallArgs_142406b40
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_142406b40* target;  // 0x10
};

struct ResultValue_142406b40
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_142406b40(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_142406b40
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_142406b40 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_142406b40* state;
    ResultSlot_142406b40* out;
    bool result;
};

void FUN_142406b40(void* self, CallState_142406b40* state, CallArgs_142406b40* args, ResultSlot_142406b40* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146593700)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_142406b40* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_142406b40(flag);
    }
}
}   // namespace f4m_142406b40

// @f4 0x142406bb0
namespace f4m_142406bb0 {
extern void (*DAT_146593680)(void* target, void* slot);
extern int32_t DAT_146593688;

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

void FUN_142406bb0(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    DAT_146593680(anchor + DAT_146593688, &frame.ref);
    if (!frame.object->visible)
        FUN_142081480(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_142406bb0

// @f4 0x142406d20
namespace f4m_142406d20 {
struct StringManager;
struct MovieValue;
struct Movie;
struct CallbackContext;

struct StringNode
{
    char* text;
    StringManager* manager;
    StringNode* link;
    uint32_t references;
};

struct MovieString
{
    StringNode* node;
};

struct CallbackArguments
{
    void* callback;
    MovieValue* arguments;
    Movie* movie;

    bool HasException() const
    {
        const size_t exceptionOffset = 0xa8;
        return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + exceptionOffset);
    }
};

struct CallbackTarget
{
    void* vtable;
    void* binding;
    char* target;
};

void FUN_142081480(MovieValue* result, const MovieString* value);
void FUN_1421aca00(StringNode* node);

extern int32_t DAT_146593698;
extern void (*DAT_146593690)(void* object, MovieString* result);

inline StringNode* EmptyString(Movie* movie)
{
    const size_t stringManagerOffset = 0x208;
    const size_t emptyStringOffset = 0x40;
    StringManager* manager = *reinterpret_cast<StringManager**>(
        reinterpret_cast<char*>(movie) + stringManagerOffset);
    return reinterpret_cast<StringNode*>(reinterpret_cast<char*>(manager) + emptyStringOffset);
}

void FUN_142406d20(CallbackContext*, CallbackArguments* arguments, CallbackTarget* target, MovieValue* result)
{
    struct Invocation
    {
        CallbackArguments* arguments;
        MovieValue* result;
        MovieString value;
    };

    char* object = target->target;
    Invocation invocation;
    invocation.arguments = arguments;
    invocation.result = result;
    invocation.value.node = EmptyString(invocation.arguments->movie);
    ++invocation.value.node->references;
    DAT_146593690(object + DAT_146593698, &invocation.value);
    if (!invocation.arguments->HasException())
        FUN_142081480(invocation.result, &invocation.value);

    StringNode* node = invocation.value.node;
    if (--node->references == 0)
        FUN_1421aca00(node);
}
}   // namespace f4m_142406d20

// @f4 0x142406d90
namespace f4m_142406d90 {
extern "C" {
void FUN_1420852c0(void* object, void* key, void* result, void* context);
bool FUN_142086f10(void* value);
void FUN_1420c6890(void* value);
void FUN_1420c6b30(void* value);
extern void* DAT_142ed5d90;
extern int DAT_146593908;
extern void (*DAT_146593900)(void* target, void* context, void* data, bool truthy);
}

// A temporary script value whose reference is released when the value goes out of scope.
struct ScriptValue {
    int32_t type;
    int32_t reserved;
    void* ref;
    void* data;
    uint64_t extra;

    ScriptValue() : type(0), ref(nullptr) {}

    ~ScriptValue()
    {
        if ((type & 0x1f) > 9) {
            uint8_t flags = (uint8_t)((uint32_t)type >> 9);
            if ((flags & 1) != 0)
                FUN_1420c6b30(this);
            else
                FUN_1420c6890(this);
        }
    }
};

struct Owner {
    char reserved[0xa8];
    bool skipDispatch;
};

struct Holder {
    char reserved[0x10];
    void* table;
};

struct Context {
    char reserved[0x20];
    uint32_t testValue;
};

// Looks up a script value for the given context, then dispatches it unless the owner suppresses dispatch.
extern "C" void FUN_142406d90(void* arg1, Owner* owner, Holder* holder, void* context, uint32_t count, Context* extra)
{
    void* table = holder->table;
    Context* extraPtr = extra;
    void* data = nullptr;
    void* contextPtr = context;
    Owner* ownerPtr = owner;

    if (count > 0) {
        ScriptValue value;
        FUN_1420852c0(ownerPtr, &DAT_142ed5d90, &value, extraPtr);
        data = value.data;
    }

    bool truthy = false;
    if (!ownerPtr->skipDispatch && count > 1)
        truthy = FUN_142086f10(&extraPtr->testValue);

    if (!ownerPtr->skipDispatch)
        DAT_146593900((char*)table + DAT_146593908, contextPtr, data, truthy);
}
}   // namespace f4m_142406d90

// @f4 0x142406fb0
namespace f4m_142406fb0 {
extern int DAT_146593878;
extern void (*DAT_146593870)(long long, unsigned int*);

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
void FUN_142406fb0(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_146593870(static_cast<long long>(DAT_146593878) + source->offset, &lookup.code);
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
}   // namespace f4m_142406fb0
