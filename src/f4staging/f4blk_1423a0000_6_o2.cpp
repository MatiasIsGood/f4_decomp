// src/f4staging/f4blk_1423a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423a62b0
namespace f4m_1423a62b0 {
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
extern const ClassInfo DAT_142f01670;
extern const void* const DAT_142f048e0[];
extern const void* const DAT_142f04940[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextColorType
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextColorType(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f048e0;
    }
    static Pickable<TextColorType> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextColorType;
}}

namespace Classes { namespace fl_text {
class TextColorType
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* DARK;
    const char* LIGHT;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextColorType(ClassTraits::fl_text::TextColorType& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f04940;
        DARK = "dark";
        LIGHT = "light";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f01670 (TypeInfo "TextColorType", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextColorType> ClassTraits::fl_text::TextColorType::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextColorType> ctr(new (mh) TextColorType(vm, DAT_142f01670));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::TextColorType> itr(static_cast<InstanceTraits::fl_text::TextColorType*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f01670) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::TextColorType> cl(new (mh) Classes::fl_text::TextColorType(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423a62b0

// @f4 0x1423a63b0
namespace f4m_1423a63b0 {
extern int DAT_146592258;
extern void (*DAT_146592250)(void*, void*);

void FUN_1423a63b0(void* apA, void* apB, char* apC, void* apD)
{
	DAT_146592250(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592258, apD);
}
}   // namespace f4m_1423a63b0

// @f4 0x1423a6490
namespace f4m_1423a6490 {
extern int DAT_146591ea8;
extern void (*DAT_146591ea0)(long long, unsigned int*);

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
void FUN_1423a6490(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_146591ea0(static_cast<long long>(DAT_146591ea8) + source->offset, &lookup.code);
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
}   // namespace f4m_1423a6490

// @f4 0x1423a6640
namespace f4m_1423a6640 {
extern int DAT_146592458;
extern void (*DAT_146592450)(long long, unsigned int*);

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
void FUN_1423a6640(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_146592450(static_cast<long long>(DAT_146592458) + source->offset, &lookup.code);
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
}   // namespace f4m_1423a6640

// @f4 0x1423a66b0
namespace f4m_1423a66b0 {
struct SrcInfo { char pad[0x10]; long long base; };
struct Owner { char pad[0xa8]; bool locked; };
struct Packed { int lo; int hi; long long extra; };
struct Result { unsigned int flags; char pad[0x0c]; Packed value; };
extern int DAT_146591eb8;
extern void (*DAT_146591eb0)(long long address, int* out);
struct Frame { Owner* owner; Result* out; int slot; };

void FUN_1423a66b0(void* unused, Owner* owner, SrcInfo* src, Result* out)
{
    Frame f;
    f.owner = owner;
    f.out = out;
    f.slot = 0;
    DAT_146591eb0(DAT_146591eb8 + src->base, &f.slot);
    if (!f.owner->locked) {
        Result* r = f.out;
        int v = f.slot;
        r->flags = (r->flags & 0xFFFFFFE2) | 2;
        Packed tmp;
        tmp.lo = v;
        r->value = tmp;
    }
}
}   // namespace f4m_1423a66b0

// @f4 0x1423a6830
namespace f4m_1423a6830 {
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
extern const ClassInfo DAT_142f02748;
extern const void* const DAT_142f04070[];
extern const void* const DAT_142f040d0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class FontType
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FontType(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f04070;
    }
    static Pickable<FontType> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class FontType;
}}

namespace Classes { namespace fl_text {
class FontType
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* DEVICE;
    const char* EMBEDDED;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FontType(ClassTraits::fl_text::FontType& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f040d0;
        DEVICE = "device";
        EMBEDDED = "embedded";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f02748 (TypeInfo "FontType", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::FontType> ClassTraits::fl_text::FontType::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<FontType> ctr(new (mh) FontType(vm, DAT_142f02748));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::FontType> itr(static_cast<InstanceTraits::fl_text::FontType*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f02748) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::FontType> cl(new (mh) Classes::fl_text::FontType(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423a6830

// @f4 0x1423a6930
namespace f4m_1423a6930 {
extern int DAT_146592278;
extern void (*DAT_146592270)(void*, void*);

void FUN_1423a6930(void* apA, void* apB, char* apC, void* apD)
{
	DAT_146592270(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592278, apD);
}
}   // namespace f4m_1423a6930

// @f4 0x1423a6950
namespace f4m_1423a6950 {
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
extern void (Instances::fl_text::TextField::*DAT_146591ec0)(Value& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextField, 31, Value, long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextField* object = static_cast<Instances::fl_text::TextField*>(thisValue.GetObject());
    UnboxArgV1<Value, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146591ec0)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423a6950

// @f4 0x1423a6dd0
namespace f4m_1423a6dd0 {
extern int DAT_146591ed8;
extern void (*DAT_146591ed0)(long long, unsigned int*);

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
void FUN_1423a6dd0(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_146591ed0(static_cast<long long>(DAT_146591ed8) + source->offset, &lookup.code);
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
}   // namespace f4m_1423a6dd0
