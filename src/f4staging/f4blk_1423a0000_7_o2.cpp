// src/f4staging/f4blk_1423a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423a7000
namespace f4m_1423a7000 {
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
extern const ClassInfo DAT_142f027d8;
extern const void* const DAT_142f04a20[];
extern const void* const DAT_142f04a80[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextDisplayMode
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextDisplayMode(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f04a20;
    }
    static Pickable<TextDisplayMode> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextDisplayMode;
}}

namespace Classes { namespace fl_text {
class TextDisplayMode
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* CRT;
    const char* DEFAULT;
    const char* LCD;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextDisplayMode(ClassTraits::fl_text::TextDisplayMode& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f04a80;
        CRT = "crt";
        DEFAULT = "default";
        LCD = "lcd";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f027d8 (TypeInfo "TextDisplayMode", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextDisplayMode> ClassTraits::fl_text::TextDisplayMode::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextDisplayMode> ctr(new (mh) TextDisplayMode(vm, DAT_142f027d8));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::TextDisplayMode> itr(static_cast<InstanceTraits::fl_text::TextDisplayMode*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f027d8) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::TextDisplayMode> cl(new (mh) Classes::fl_text::TextDisplayMode(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423a7000

// @f4 0x1423a7110
namespace f4m_1423a7110 {
extern int DAT_146592298;
extern void (*DAT_146592290)(void*, void*);

void FUN_1423a7110(void* apA, void* apB, char* apC, void* apD)
{
	DAT_146592290(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592298, apD);
}
}   // namespace f4m_1423a7110

// @f4 0x1423a7130
namespace f4m_1423a7130 {
extern int DAT_146591ee8;
extern void (*DAT_146591ee0)(long long, unsigned int*);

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
void FUN_1423a7130(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_146591ee0(static_cast<long long>(DAT_146591ee8) + source->offset, &lookup.code);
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
}   // namespace f4m_1423a7130

// @f4 0x1423a71a0
namespace f4m_1423a71a0 {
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

extern "C" void FUN_1422474f0(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_142247520(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits);
extern const ClassInfo DAT_142f03240;
extern const void* const DAT_142f04ca0[];
extern const void* const DAT_142f04c20[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextField
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextField(VM& vm, const ClassInfo& ci)
    {
        FUN_1422474f0(this, vm, ci);
        vtable = DAT_142f04ca0;
    }
    static Pickable<TextField> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextField
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextField(VM& vm, const ClassInfo& ci)
    {
        FUN_142247520(this, vm, ci);
        vtable = DAT_142f04c20;
    }
};
}}

namespace Classes { namespace fl_text {
class TextField;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f03240 (TypeInfo "TextField", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextField> ClassTraits::fl_text::TextField::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextField> ctr(new (mh) TextField(vm, DAT_142f03240));
    Pickable<InstanceTraits::fl_text::TextField> itr(new (mh) InstanceTraits::fl_text::TextField(vm, DAT_142f03240));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423a71a0

// @f4 0x1423a7280
namespace f4m_1423a7280 {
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
extern const ClassInfo DAT_142f02838;
extern const void* const DAT_142f039c0[];
extern const void* const DAT_142f03a20[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class AntiAliasType
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    AntiAliasType(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f039c0;
    }
    static Pickable<AntiAliasType> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class AntiAliasType;
}}

namespace Classes { namespace fl_text {
class AntiAliasType
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* ADVANCED;
    const char* NORMAL;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    AntiAliasType(ClassTraits::fl_text::AntiAliasType& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f03a20;
        ADVANCED = "advanced";
        NORMAL = "normal";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f02838 (TypeInfo "AntiAliasType", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::AntiAliasType> ClassTraits::fl_text::AntiAliasType::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<AntiAliasType> ctr(new (mh) AntiAliasType(vm, DAT_142f02838));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::AntiAliasType> itr(static_cast<InstanceTraits::fl_text::AntiAliasType*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f02838) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::AntiAliasType> cl(new (mh) Classes::fl_text::AntiAliasType(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423a7280

// @f4 0x1423a7630
namespace f4m_1423a7630 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423a7630
{
    virtual ~NativeBaseA_1423a7630();
};

struct NativeBaseB_1423a7630
{
    virtual ~NativeBaseB_1423a7630();
};

struct NativeTarget_1423a7630 : NativeBaseA_1423a7630, NativeBaseB_1423a7630
{
};

extern void (NativeTarget_1423a7630::*DAT_146591ef0)(bool& result);

struct CallState_1423a7630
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

struct CallArgs_1423a7630
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423a7630* target;  // 0x10
};

struct ResultValue_1423a7630
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423a7630(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423a7630
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423a7630 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423a7630* state;
    ResultSlot_1423a7630* out;
    bool result;
};

void FUN_1423a7630(void* self, CallState_1423a7630* state, CallArgs_1423a7630* args, ResultSlot_1423a7630* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146591ef0)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423a7630* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423a7630(flag);
    }
}
}   // namespace f4m_1423a7630

// @f4 0x1423a76a0
namespace f4m_1423a76a0 {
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
extern const ClassInfo DAT_142f016d0;
extern const void* const DAT_142f03c10[];
extern const void* const DAT_142f03b90[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class CSMSettings
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    CSMSettings(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f03c10;
    }
    static Pickable<CSMSettings> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class CSMSettings
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    CSMSettings(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f03b90;
    }
};
}}

namespace Classes { namespace fl_text {
class CSMSettings;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f016d0 (TypeInfo "CSMSettings", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::CSMSettings> ClassTraits::fl_text::CSMSettings::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<CSMSettings> ctr(new (mh) CSMSettings(vm, DAT_142f016d0));
    Pickable<InstanceTraits::fl_text::CSMSettings> itr(new (mh) InstanceTraits::fl_text::CSMSettings(vm, DAT_142f016d0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423a76a0

// @f4 0x1423a7780
namespace f4m_1423a7780 {
struct CheckResult_1423a7780 { bool ok; };
struct RefCount_1423a7780 { uint8_t pad00[0x20]; uint32_t refCount; };
struct Value_1423a7780 { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct VM_1423a7780 { uint8_t pad00[0xa8]; bool exception; };
struct BaseA_1423a7780 { void* a; };
struct BaseB_1423a7780 { void* b; };
struct Obj_1423a7780 : BaseA_1423a7780, BaseB_1423a7780 {};

extern "C" CheckResult_1423a7780* FUN_142087060(const Value_1423a7780* self, CheckResult_1423a7780* outRet, int32_t* outVal);
extern "C" void FUN_142081560(Value_1423a7780* dst, RefCount_1423a7780* obj);
extern "C" void FUN_1420c6790(RefCount_1423a7780* obj);

struct SPtr_1423a7780 {
    RefCount_1423a7780* pObject;
    SPtr_1423a7780() : pObject(nullptr) {}
    void Release() {
        RefCount_1423a7780* p = pObject;
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1u)) {
            uint32_t rc = p->refCount;
            if (rc & 0x3fffffu) {
                p->refCount = rc - 1;
                FUN_1420c6790(p);
            }
        }
    }
};

typedef void (Obj_1423a7780::*Method_1423a7780)(SPtr_1423a7780&, int32_t);
extern "C" Method_1423a7780 DAT_146592180;

struct CallState_1423a7780 {
    VM_1423a7780& vm;
    Value_1423a7780& result;
    SPtr_1423a7780 resVal;
    int32_t a1;
    CallState_1423a7780(VM_1423a7780& v, Value_1423a7780& r) : vm(v), result(r), resVal(), a1(0) {}
};

// Dispatches a 1-argument Scaleform AS3 method returning a smart pointer.
// src: PC_PDB_2019 0x1423a7780
void Func_1423a7780(
    const void* ti,
    VM_1423a7780& vm,
    const Value_1423a7780& selfVal,
    Value_1423a7780& result,
    uint32_t argc,
    const Value_1423a7780* argv)
{
    (void)ti;
    Obj_1423a7780* obj = reinterpret_cast<Obj_1423a7780*>(selfVal.val0);
    CallState_1423a7780 st(vm, result);
    if (argc > 0) {
        CheckResult_1423a7780 cr; FUN_142087060(&argv[0], &cr, &st.a1);
    }
    if (!vm.exception) {
        (obj->*DAT_146592180)(st.resVal, st.a1);
    }
    if (!st.vm.exception) {
        Value_1423a7780* r = &st.result;
        RefCount_1423a7780* p = st.resVal.pObject;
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
}   // namespace f4m_1423a7780

// @f4 0x1423a79a0
namespace f4m_1423a79a0 {
struct ScriptResult;
struct CallbackTarget;

struct ScriptObject
{
    void* dispatch;
    void* owner;
    ScriptObject* prototype;
    uint32_t references;
};

void FUN_1421aca00(ScriptObject* object);

struct CallbackOwner
{
    uint8_t ownerState[0x40];
    ScriptObject object;
};

struct ScriptEnvironment
{
    uint8_t environmentState[0x208];
    CallbackOwner* owner;
};

struct ScriptCall
{
    uint64_t callState;
    uint64_t argumentCount;
    ScriptEnvironment* environment;
    uint8_t argumentState[0x90];
    bool hasExplicitResult;
};

struct CallbackSource
{
    uint64_t sourceState;
    uint64_t callbackState;
    CallbackTarget* target;
};

typedef void (*InvokeCallback)(void*, ScriptObject**);
extern InvokeCallback DAT_1465922b0;
extern int32_t DAT_1465922b8;

void FUN_142081480(ScriptResult* result, ScriptObject** object);

void FUN_1423a79a0(void*, ScriptCall* call, CallbackSource* source, ScriptResult* result)
{
    CallbackTarget* target = source->target;
    struct Context
    {
        ScriptCall* call;
        ScriptResult* result;
        ScriptObject* object;
    };
    Context context;
    context.call = call;
    context.result = result;
    context.object = &context.call->environment->owner->object;
    ++context.object->references;

    DAT_1465922b0(reinterpret_cast<uint8_t*>(target) + DAT_1465922b8, &context.object);
    if (!context.call->hasExplicitResult)
        FUN_142081480(context.result, &context.object);
    ScriptObject* object = context.object;
    if (--object->references == 0)
        FUN_1421aca00(object);
}
}   // namespace f4m_1423a79a0

// @f4 0x1423a7a10
namespace f4m_1423a7a10 {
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
extern int DAT_146591f08;
extern void (*DAT_146591f00)(char* destination, char* text, bool flag);

void FUN_1423a7a10(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(arg);
    if (!source->locked)
        DAT_146591f00(data + DAT_146591f08, text, flag);
}
}   // namespace f4m_1423a7a10

// @f4 0x1423a7a70
namespace f4m_1423a7a70 {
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
extern const ClassInfo DAT_142f02918;
extern const void* const DAT_142f041a0[];
extern const void* const DAT_142f04200[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class GridFitType
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GridFitType(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f041a0;
    }
    static Pickable<GridFitType> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class GridFitType;
}}

namespace Classes { namespace fl_text {
class GridFitType
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* NONE;
    const char* PIXEL;
    const char* SUBPIXEL;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GridFitType(ClassTraits::fl_text::GridFitType& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f04200;
        NONE = "none";
        PIXEL = "pixel";
        SUBPIXEL = "subpixel";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f02918 (TypeInfo "GridFitType", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::GridFitType> ClassTraits::fl_text::GridFitType::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<GridFitType> ctr(new (mh) GridFitType(vm, DAT_142f02918));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::GridFitType> itr(static_cast<InstanceTraits::fl_text::GridFitType*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f02918) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::GridFitType> cl(new (mh) Classes::fl_text::GridFitType(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423a7a70

// @f4 0x1423a7e80
namespace f4m_1423a7e80 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423a7e80
{
    virtual ~NativeBaseA_1423a7e80();
};

struct NativeBaseB_1423a7e80
{
    virtual ~NativeBaseB_1423a7e80();
};

struct NativeTarget_1423a7e80 : NativeBaseA_1423a7e80, NativeBaseB_1423a7e80
{
};

extern void (NativeTarget_1423a7e80::*DAT_146591f10)(bool& result);

struct CallState_1423a7e80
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

struct CallArgs_1423a7e80
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423a7e80* target;  // 0x10
};

struct ResultValue_1423a7e80
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423a7e80(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423a7e80
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423a7e80 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423a7e80* state;
    ResultSlot_1423a7e80* out;
    bool result;
};

void FUN_1423a7e80(void* self, CallState_1423a7e80* state, CallArgs_1423a7e80* args, ResultSlot_1423a7e80* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146591f10)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423a7e80* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423a7e80(flag);
    }
}
}   // namespace f4m_1423a7e80
