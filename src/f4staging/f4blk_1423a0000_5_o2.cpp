// src/f4staging/f4blk_1423a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423a5130
namespace f4m_1423a5130 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423a5130
{
    virtual ~NativeBaseA_1423a5130();
};

struct NativeBaseB_1423a5130
{
    virtual ~NativeBaseB_1423a5130();
};

struct NativeTarget_1423a5130 : NativeBaseA_1423a5130, NativeBaseB_1423a5130
{
};

extern void (NativeTarget_1423a5130::*DAT_146591e20)(bool& result);

struct CallState_1423a5130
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

struct CallArgs_1423a5130
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423a5130* target;  // 0x10
};

struct ResultValue_1423a5130
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423a5130(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423a5130
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423a5130 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423a5130* state;
    ResultSlot_1423a5130* out;
    bool result;
};

void FUN_1423a5130(void* self, CallState_1423a5130* state, CallArgs_1423a5130* args, ResultSlot_1423a5130* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146591e20)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423a5130* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423a5130(flag);
    }
}
}   // namespace f4m_1423a5130

// @f4 0x1423a51a0
namespace f4m_1423a51a0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423a51a0
{
    virtual ~NativeBaseA_1423a51a0();
};

struct NativeBaseB_1423a51a0
{
    virtual ~NativeBaseB_1423a51a0();
};

struct NativeTarget_1423a51a0 : NativeBaseA_1423a51a0, NativeBaseB_1423a51a0
{
};

extern void (NativeTarget_1423a51a0::*DAT_1465920c0)(bool& result);

struct CallState_1423a51a0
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

struct CallArgs_1423a51a0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423a51a0* target;  // 0x10
};

struct ResultValue_1423a51a0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423a51a0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423a51a0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423a51a0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423a51a0* state;
    ResultSlot_1423a51a0* out;
    bool result;
};

void FUN_1423a51a0(void* self, CallState_1423a51a0* state, CallArgs_1423a51a0* args, ResultSlot_1423a51a0* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_1465920c0)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423a51a0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423a51a0(flag);
    }
}
}   // namespace f4m_1423a51a0

// @f4 0x1423a5210
namespace f4m_1423a5210 {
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
extern int DAT_146591e38;
extern void (*DAT_146591e30)(char* destination, char* text, bool flag);

void FUN_1423a5210(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(arg);
    if (!source->locked)
        DAT_146591e30(data + DAT_146591e38, text, flag);
}
}   // namespace f4m_1423a5210

// @f4 0x1423a5270
namespace f4m_1423a5270 {
struct CheckResult_1423a5270 { bool ok; };
struct RefCount_1423a5270 { uint8_t pad00[0x20]; uint32_t refCount; };
struct Value_1423a5270 { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct VM_1423a5270 { uint8_t pad00[0xa8]; bool exception; };
struct BaseA_1423a5270 { void* a; };
struct BaseB_1423a5270 { void* b; };
struct Obj_1423a5270 : BaseA_1423a5270, BaseB_1423a5270 {};

extern "C" bool FUN_142086f10(const Value_1423a5270* self);
extern "C" void FUN_142081560(Value_1423a5270* dst, RefCount_1423a5270* obj);
extern "C" void FUN_1420c6790(RefCount_1423a5270* obj);

struct SPtr_1423a5270 {
    RefCount_1423a5270* pObject;
    SPtr_1423a5270() : pObject(nullptr) {}
    void Release() {
        RefCount_1423a5270* p = pObject;
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1u)) {
            uint32_t rc = p->refCount;
            if (rc & 0x3fffffu) {
                p->refCount = rc - 1;
                FUN_1420c6790(p);
            }
        }
    }
};

typedef void (Obj_1423a5270::*Method_1423a5270)(SPtr_1423a5270&, bool);
extern "C" Method_1423a5270 DAT_146591c40;

struct CallState_1423a5270 {
    VM_1423a5270& vm;
    Value_1423a5270& result;
    SPtr_1423a5270 resVal;
    bool a1;
    CallState_1423a5270(VM_1423a5270& v, Value_1423a5270& r) : vm(v), result(r), resVal(), a1(false) {}
};

// Dispatches a 1-argument Scaleform AS3 method returning a smart pointer.
// src: PC_PDB_2019 0x1423a5270
void Func_1423a5270(
    const void* ti,
    VM_1423a5270& vm,
    const Value_1423a5270& selfVal,
    Value_1423a5270& result,
    uint32_t argc,
    const Value_1423a5270* argv)
{
    (void)ti;
    Obj_1423a5270* obj = reinterpret_cast<Obj_1423a5270*>(selfVal.val0);
    CallState_1423a5270 st(vm, result);
    if (argc > 0) {
        st.a1 = FUN_142086f10(&argv[0]);
    }
    if (!vm.exception) {
        (obj->*DAT_146591c40)(st.resVal, st.a1);
    }
    if (!st.vm.exception) {
        Value_1423a5270* r = &st.result;
        RefCount_1423a5270* p = st.resVal.pObject;
        if (p) {
            p->refCount++;
            p->refCount &= 0x8fbfffffu;
        }
        FUN_142081560(r, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1u)) {
            uint32_t rc = p->refCount;
            if (rc & 0x3fffffu) {
                p->refCount = rc - 1;
                FUN_1420c6790(p);
            }
        }
    }
    st.resVal.Release();
}
}   // namespace f4m_1423a5270

// @f4 0x1423a5360
namespace f4m_1423a5360 {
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
extern const ClassInfo DAT_142f00fa0;
extern const void* const DAT_142f056b0[];
extern const void* const DAT_142f05630[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextSnapshot
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextSnapshot(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f056b0;
    }
    static Pickable<TextSnapshot> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextSnapshot
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextSnapshot(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f05630;
    }
};
}}

namespace Classes { namespace fl_text {
class TextSnapshot;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f00fa0 (TypeInfo "TextSnapshot", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextSnapshot> ClassTraits::fl_text::TextSnapshot::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextSnapshot> ctr(new (mh) TextSnapshot(vm, DAT_142f00fa0));
    Pickable<InstanceTraits::fl_text::TextSnapshot> itr(new (mh) InstanceTraits::fl_text::TextSnapshot(vm, DAT_142f00fa0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423a5360

// @f4 0x1423a5440
namespace f4m_1423a5440 {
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
extern int DAT_1465920d8;
extern void (*DAT_1465920d0)(char* destination, char* text, bool flag);

void FUN_1423a5440(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(arg);
    if (!source->locked)
        DAT_1465920d0(data + DAT_1465920d8, text, flag);
}
}   // namespace f4m_1423a5440

// @f4 0x1423a54a0
namespace f4m_1423a54a0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423a54a0
{
    virtual ~NativeBaseA_1423a54a0();
};

struct NativeBaseB_1423a54a0
{
    virtual ~NativeBaseB_1423a54a0();
};

struct NativeTarget_1423a54a0 : NativeBaseA_1423a54a0, NativeBaseB_1423a54a0
{
};

extern void (NativeTarget_1423a54a0::*DAT_146591e40)(bool& result);

struct CallState_1423a54a0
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

struct CallArgs_1423a54a0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423a54a0* target;  // 0x10
};

struct ResultValue_1423a54a0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423a54a0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423a54a0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423a54a0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423a54a0* state;
    ResultSlot_1423a54a0* out;
    bool result;
};

void FUN_1423a54a0(void* self, CallState_1423a54a0* state, CallArgs_1423a54a0* args, ResultSlot_1423a54a0* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146591e40)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423a54a0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423a54a0(flag);
    }
}
}   // namespace f4m_1423a54a0

// @f4 0x1423a55c0
namespace f4m_1423a55c0 {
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
extern const ClassInfo DAT_142f01090;
extern const void* const DAT_142f045e0[];
extern const void* const DAT_142f04560[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class StyleSheet
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    StyleSheet(VM& vm, const ClassInfo& ci)
    {
        FUN_142216d90(this, vm, ci);
        vtable = DAT_142f045e0;
    }
    static Pickable<StyleSheet> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class StyleSheet
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    StyleSheet(VM& vm, const ClassInfo& ci)
    {
        FUN_142216df0(this, vm, ci);
        vtable = DAT_142f04560;
    }
};
}}

namespace Classes { namespace fl_text {
class StyleSheet;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f01090 (TypeInfo "StyleSheet", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::StyleSheet> ClassTraits::fl_text::StyleSheet::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<StyleSheet> ctr(new (mh) StyleSheet(vm, DAT_142f01090));
    Pickable<InstanceTraits::fl_text::StyleSheet> itr(new (mh) InstanceTraits::fl_text::StyleSheet(vm, DAT_142f01090));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423a55c0

// @f4 0x1423a56a0
namespace f4m_1423a56a0 {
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
    bool boolean;
    uintptr_t storage[2];
};

struct MovieValue
{
    uint32_t flags;
    void* traits;
    ValuePayload payload;

};

inline void SetBoolean(bool boolean, MovieValue* result)
{
    ValuePayload value;

    result->flags = (result->flags & ~0x1eu) | 1u;
    value.boolean = boolean;
    result->payload = value;
}

struct NativeCallState
{
    MovieVM* vm;
    MovieValue* result;
    bool boolean;
};

extern void (*DAT_1465920e0)(void* receiver, bool* result);
extern int32_t DAT_1465920e8;

void FUN_1423a56a0(const void* binding, MovieVM* vm, NativeCallTarget* target, MovieValue* result)
{
    NativeCallState state = { vm, result, 0 };
    DAT_1465920e0(target->receiver + DAT_1465920e8, &state.boolean);
    if (!state.vm->hasException)
        SetBoolean(state.boolean, state.result);
}
}   // namespace f4m_1423a56a0

// @f4 0x1423a5710
namespace f4m_1423a5710 {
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

extern char DAT_142f01150;
extern char DAT_142f03da0;
extern char DAT_142f03d20;
extern char DAT_142f03e00;

void FUN_142166e80(SubObject* object, ConstructionParams* params, void* baseTable);
void FUN_142166ee0(SubObject* object, ConstructionParams* params, void* baseTable);
void FUN_1420cfe40(SubObject* primary, SubObject* secondary);
void FUN_14205f840(SubObject* object, SubObject* primary);

// Builds the primary object and attaches two helper objects to it, all from the caller's allocator.
ObjectHolder FUN_1423a5710(ConstructionParams* params)
{
    ObjectAllocator* allocator = params->allocator;

    SubObject* primary = allocator->Allocate(0xd0, 0);
    if (primary) {
        FUN_142166e80(primary, params, &DAT_142f01150);
        primary->vtable = &DAT_142f03da0;
    }
    else
        primary = 0;
    ObjectHolder holder(primary);

    SubObject* secondary = allocator->Allocate(0xf0, 0);
    if (secondary) {
        FUN_142166ee0(secondary, params, &DAT_142f01150);
        secondary->vtable = &DAT_142f03d20;
    }
    else
        secondary = 0;
    FUN_1420cfe40(holder.primary, secondary);

    SubObject* detail = allocator->Allocate(0x50, 0);
    if (detail) {
        FUN_14205f840(detail, holder.primary);
        detail->vtable = &DAT_142f03e00;
    }
    return holder;
}
}   // namespace f4m_1423a5710

// @f4 0x1423a5800
namespace f4m_1423a5800 {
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
extern int DAT_146591e58;
extern void (*DAT_146591e50)(char* destination, char* text, bool flag);

void FUN_1423a5800(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(arg);
    if (!source->locked)
        DAT_146591e50(data + DAT_146591e58, text, flag);
}
}   // namespace f4m_1423a5800

// @f4 0x1423a5860
namespace f4m_1423a5860 {
extern void (*DAT_146592210)(void* target, void* slot);
extern int32_t DAT_146592218;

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

void FUN_1423a5860(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    DAT_146592210(anchor + DAT_146592218, &frame.ref);
    if (!frame.object->visible)
        FUN_142081480(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423a5860

// @f4 0x1423a58d0
namespace f4m_1423a58d0 {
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
extern int DAT_1465920f8;
extern void (*DAT_1465920f0)(char* destination, char* text, bool flag);

void FUN_1423a58d0(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(arg);
    if (!source->locked)
        DAT_1465920f0(data + DAT_1465920f8, text, flag);
}
}   // namespace f4m_1423a58d0

// @f4 0x1423a5930
namespace f4m_1423a5930 {
extern void (*DAT_146591e60)(void* target, void* slot);
extern int32_t DAT_146591e68;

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

void FUN_1423a5930(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    DAT_146591e60(anchor + DAT_146591e68, &frame.ref);
    if (!frame.object->visible)
        FUN_142081480(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423a5930

// @f4 0x1423a5ba0
namespace f4m_1423a5ba0 {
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
extern const ClassInfo DAT_142f015b0;
extern const void* const DAT_142f03f40[];
extern const void* const DAT_142f03fa0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class FontStyle
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FontStyle(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f03f40;
    }
    static Pickable<FontStyle> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class FontStyle;
}}

namespace Classes { namespace fl_text {
class FontStyle
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* BOLD;
    const char* BOLD_ITALIC;
    const char* ITALIC;
    const char* REGULAR;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FontStyle(ClassTraits::fl_text::FontStyle& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f03fa0;
        BOLD = "bold";
        BOLD_ITALIC = "boldItalic";
        ITALIC = "italic";
        REGULAR = "regular";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f015b0 (TypeInfo "FontStyle", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::FontStyle> ClassTraits::fl_text::FontStyle::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<FontStyle> ctr(new (mh) FontStyle(vm, DAT_142f015b0));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::FontStyle> itr(static_cast<InstanceTraits::fl_text::FontStyle*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f015b0) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::FontStyle> cl(new (mh) Classes::fl_text::FontStyle(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423a5ba0

// @f4 0x1423a5db0
namespace f4m_1423a5db0 {
extern int DAT_146592238;
extern void (*DAT_146592230)(void*, void*);

void FUN_1423a5db0(void* apA, void* apB, char* apC, void* apD)
{
	DAT_146592230(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592238, apD);
}
}   // namespace f4m_1423a5db0

// @f4 0x1423a5dd0
namespace f4m_1423a5dd0 {
// Scaleform GFx AS3 value thunk for TextField slot 68: unboxes one long
// argument, calls the engine method that returns an SPtr<Rectangle> and
// stores the returned reference into the destination value.

// ActionScript value: type flags followed by a 16-byte payload. // src: PDB 1.10.155
struct AS3Value
{
    char pad00[0x10];
    void* pObject; // +0x10
    char pad18[0x08];
};

// The virtual machine sets HandleException while a script exception is pending. // src: PDB 1.10.155
struct AS3VM
{
    char pad00[0xa8];
    unsigned char HandleException; // +0xa8
};

// Garbage-collected object: the low 22 bits of RefCount are the reference count. // src: PDB 1.10.155
struct AS3GCObject
{
    char pad00[0x20];
    volatile unsigned int RefCount; // +0x20
};

// Storage the method thunk writes its result into. // src: PDB 1.10.155
struct UnboxArgV0
{
    AS3VM* Vm;        // +0x00
    AS3Value* Result; // +0x08
    AS3GCObject* r;   // +0x10
};

struct UnboxArgV1 : UnboxArgV0
{
    long a0; // +0x18
};

extern "C" {
extern void FUN_142087060(const AS3Value* value, int* checkResult, long* out); // src: PDB 1.10.155 Value::Convert2Int32
extern void FUN_142081560(AS3Value* result, AS3GCObject* object);              // src: PDB 1.10.155 Value::AssignUnsafe
extern void FUN_1420c6790(AS3GCObject* object);                                // src: PDB 1.10.155 RefCountBaseGC<328>::ReleaseInternal

extern void (*DAT_146592110)(void* instance, AS3GCObject** outObject, long arg0); // method thunk entry
extern int DAT_146592118;                                                        // this-adjust delta for the method thunk
}

// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,68,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,long>::Func
// src: PC_PDB_2019 0x1423a5dd0
void FUN_1423a5dd0(const void* formal, AS3VM* vm, const AS3Value* obj, AS3Value* result,
                   unsigned int argc, const AS3Value* argv)
{
    void* instancePtr = obj->pObject;
    AS3GCObject* pObject = nullptr;

    UnboxArgV1 args;
    args.Vm = vm;
    args.Result = result;
    args.r = nullptr;
    long a0 = 0;
    args.a0 = 0;

    if (argc > 0)
    {
        int checkResult;
        FUN_142087060(argv, &checkResult, &args.a0);
        a0 = (unsigned int)args.a0;
        pObject = args.r;
    }

    if (!vm->HandleException)
    {
        DAT_146592110((char*)instancePtr + DAT_146592118, &args.r, a0);
        pObject = args.r;
    }

    if (!args.Vm->HandleException)
    {
        AS3Value* out = args.Result;
        if (pObject != nullptr)
        {
            ++pObject->RefCount;
            pObject->RefCount &= 0x8FBFFFFF;
        }
        FUN_142081560(out, pObject);
        if (pObject != nullptr && ((uintptr_t)pObject & 1) == 0)
        {
            unsigned int refCount = pObject->RefCount;
            if ((refCount & 0x3FFFFF) != 0)
            {
                pObject->RefCount = refCount - 1;
                FUN_1420c6790(pObject);
            }
        }
        pObject = args.r;
    }

    if (pObject != nullptr && ((uintptr_t)args.r & 1) == 0)
    {
        unsigned int refCount = pObject->RefCount;
        if ((refCount & 0x3FFFFF) != 0)
        {
            pObject->RefCount = refCount - 1;
            FUN_1420c6790(pObject);
        }
    }
}
}   // namespace f4m_1423a5dd0

// @f4 0x1423a5ed0
namespace f4m_1423a5ed0 {
extern void (*DAT_146591e80)(void* target, void* slot);
extern int32_t DAT_146591e88;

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

void FUN_1423a5ed0(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    DAT_146591e80(anchor + DAT_146591e88, &frame.ref);
    if (!frame.object->visible)
        FUN_142081480(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423a5ed0
