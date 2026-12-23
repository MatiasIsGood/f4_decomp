// src/f4staging/f4blk_142230000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422310c0
namespace f4m_1422310c0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_1422310c0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_1422310c0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_1422310c0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_1422310c0 DAT_14657fe90;

struct UnboxArg_1422310c0 {
    VM_1422310c0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_1422310c0(VM_1422310c0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x1422310c0
void FUN_1422310c0(
    const void*,
    VM_1422310c0& vm,
    const ThunkInfo_1422310c0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_1422310c0 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657fe90.adj;
        DAT_14657fe90.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_1422310c0

// @f4 0x142231150
namespace f4m_142231150 {
struct Context_142231150 {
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
    uint64_t unka0;                      
    uint8_t flag;                        
};

struct Provider_142231150 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint8_t* base;                       
};

struct Frame_142231150 {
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
};

struct Result_142231150 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint32_t unk28;                      
    uint32_t unk2c;                      
    uint32_t unk30;                      
};

struct InitBlock_142231150 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint32_t unk18;                      
    uint32_t unk1c;                      
    uint32_t unk20;                      
    uint32_t unk24;                      
};

struct Variant_142231150 {
    int32_t bits;                        
    uint64_t value;                      
    uint64_t extra;                      

    void Release();
};

struct Name_142231150 {
    const char* data;                    
};

extern "C" {
extern char DAT_142f09120;
extern int32_t DAT_14657f9b8;
extern void (*DAT_14657f9b0)(uint8_t*, uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);
}

void FUN_1422441e0(Result_142231150* result, Context_142231150* context, void* arg4, uint32_t count, Frame_142231150* frame, InitBlock_142231150* init);
void FUN_1420852c0(Context_142231150* context, const char* name, Variant_142231150* variant, uint64_t* slot);
void FUN_142088350(void* field, Name_142231150* name, uint32_t* out);
void FUN_1420c6b30(Variant_142231150* variant);
void FUN_1420c6890(Variant_142231150* variant);

inline void Variant_142231150::Release()
{
    int32_t bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            FUN_1420c6b30(this);
        else
            FUN_1420c6890(this);
    }
}

void FUN_142231150(void* self, Context_142231150* context, Provider_142231150* provider,
                   void* arg4, uint32_t count, Frame_142231150* frame)
{
    uint8_t* base = provider->base;
    Result_142231150 result;
    Name_142231150 name;

    {
        InitBlock_142231150 init;
        init.unk00 = 0;
        init.unk08 = 0;
        init.unk10 = 0;
        init.unk18 = 0;
        init.unk20 = 0;
        FUN_1422441e0(&result, context, arg4, count, frame, &init);
    }

    result.unk20 = 0;
    if (context->flag == 0 && count > 2) {
        Variant_142231150 variant;
        variant.bits = 0;
        variant.value = 0;
        FUN_1420852c0(context, &DAT_142f09120, &variant, &frame->unk40);
        result.unk20 = variant.extra;
        variant.Release();
    }

    result.unk28 = 0;
    if (context->flag == 0 && count > 3)
        FUN_142088350(&frame->unk60, &name, &result.unk28);

    result.unk30 = 0;
    if (context->flag == 0 && count > 4)
        FUN_142088350(&frame->unk80, &name, &result.unk30);

    uint32_t last = result.unk30;
    if (context->flag == 0)
        DAT_14657f9b0(base + DAT_14657f9b8, result.unk08, result.unk10, result.unk18,
                      result.unk20, result.unk28, last);
}
}   // namespace f4m_142231150

// @f4 0x142231660
namespace f4m_142231660 {
// src: PC_PDB_2019 0x142231660

// The Scaleform AS3 value type, the virtual machine, the thunk table entry and the dispatch
// helper this thunk uses are not part of the shared headers, so the pieces the function needs
// are declared here.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class VM;
class Value;
struct ThunkInfo;

namespace Instances
{
namespace fl_display
{
class InteractiveObject;
}
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

// Outcome of a value coercion: false when the value could not be converted.
class CheckResult
{
public:
    CheckResult(bool result);
    CheckResult(const CheckResult& other);

    bool Result;
};

// The AS3 virtual machine. Only the exception flag is used here, but the members before it
// are named so the flag keeps the offset the engine's own code gives it: the two reference
// members, the initializer counter and the heap pointer, then the operand stack, the register
// file and the scope stack of the current call frame, which this function never touches.
class VM
{
public:
    virtual void Unused();

    bool Initialized;                        // 0x08
    bool InDestructor;                       // 0x09
    bool LoadingAbcFile;                     // 0x0a
    void* pStringManager;                    // 0x10
    void* pGCGuard;                          // 0x18
    void* pFlashUI;                          // 0x20
    int InInitializer;                       // 0x28
    void* pMemoryHeap;                       // 0x30
    void* pXMLSupport;                       // 0x38
    unsigned __int64 OpStack[4];             // 0x40
    unsigned __int64 RegisterFile[5];        // 0x60
    unsigned __int64 ScopeStack[4];          // 0x88
    bool HandleException;                    // 0xa8, set while an AS3 exception unwinds
};

// An AS3 value: the type flags, the extra word and the payload.
class Value
{
public:
    CheckResult Convert2Int32(long& result) const;

    unsigned long Flags;                     // 0x00
    unsigned __int64 Bonus;                  // 0x08
    union
    {
        void* m_pointer;
        unsigned __int64 m_integer;
        double m_number;
        unsigned __int64 m_bits[2];
    } value;                                 // 0x10
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{

// The event-dispatch base of the display tree and the interface a display object offers to
// the Flash player; a display object is both.
class EventDispatcherBase
{
public:
    virtual void Unused1();
};

class IPlayerObject
{
public:
    virtual void Unused2();
};

class InteractiveObject : public EventDispatcherBase, public IPlayerObject
{
public:
    void tabIndexSet(const Value& value, long index);
};

}  // namespace fl_display
}  // namespace Instances

// Entry of the table of compiled method pointers: the function to call and the adjustment the
// engine applies to the object pointer. Filled in when the unit is registered.
typedef void (Instances::fl_display::InteractiveObject::*MethodPtr)(const Value&, long);

extern MethodPtr DAT_1465802e0;

// Unboxes the argument of a one-argument method and keeps the value the method is called on.
class UnboxArg1
{
public:
    UnboxArg1(VM& vm, Value& result, unsigned argc, const Value* argv);

    VM* m_pVM;
    Value* m_pResult;
    long m_arg;
};

inline UnboxArg1::UnboxArg1(VM& vm, Value& result, unsigned argc, const Value* argv)
    : m_pVM(&vm), m_pResult(&result), m_arg(0)
{
    if (argc > 0)
        argv->Convert2Int32(m_arg);
}

// A thunk of the AS3 method table: it unboxes the value arguments and forwards them to the
// native method the table entry names.
template <class T, int Id, class P1, class R>
class ThunkFunc1
{
public:
    static void Func(const ThunkInfo& thunkInfo, VM& vm, const Value& obj, Value& result, unsigned argc,
                     const Value* argv);
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

template <class T, int Id, class P1, class R>
void ThunkFunc1<T, Id, P1, R>::Func(const ThunkInfo& thunkInfo, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    T* pthis = (T*)obj.value.m_pointer;
    UnboxArg1 args(vm, result, argc, argv);
    if (!vm.HandleException)
        (pthis->*DAT_1465802e0)(*args.m_pResult, args.m_arg);
}

template class ThunkFunc1<Instances::fl_display::InteractiveObject, 11, const Value, long>;

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142231660

// @f4 0x142231830
namespace f4m_142231830 {
struct MemoryHeap_142231830 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_142231830*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_142231830 {
    uint8_t unk00[0x30];
    MemoryHeap_142231830* heap;
};

struct ClassTraitsObj_142231830 {
    void* vtbl;
};

struct InstanceTraitsObj_142231830 {
    void* vtbl;
};

struct ClassObj_142231830 {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* f0;
    const char* f1;
    const char* f2;
    const char* f3;
};

struct PickableClassTraits_142231830 {
    ClassTraitsObj_142231830* pV;
    PickableClassTraits_142231830(ClassTraitsObj_142231830* p) : pV(p) {}
};

extern "C" {
extern uint8_t DAT_142ed66a0;
extern uint8_t DAT_142edf130;
extern uint8_t DAT_142edf190;
void FUN_142166e80(ClassTraitsObj_142231830* self, VM_142231830& vm, const void* ci);
InstanceTraitsObj_142231830* FUN_142166ee0(void* mem, VM_142231830& vm, const void* ci);
void FUN_1420cfe40(ClassTraitsObj_142231830* ct, InstanceTraitsObj_142231830* it);
void FUN_14205f840(ClassObj_142231830* self, ClassTraitsObj_142231830& ct);
}

// src: PC_PDB_2019 0x142231830
PickableClassTraits_142231830 MakeClassTraits_142231830(VM_142231830& vm) {
    MemoryHeap_142231830* heap = vm.heap;
    ClassTraitsObj_142231830* ct = (ClassTraitsObj_142231830*)heap->Alloc(0xd0, 0);
    if (ct) {
        FUN_142166e80(ct, vm, &DAT_142ed66a0);
        ct->vtbl = &DAT_142edf130;
    } else {
        ct = 0;
    }
    PickableClassTraits_142231830 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_142231830* it = 0;
    if (itMem) {
        it = FUN_142166ee0(itMem, vm, &DAT_142ed66a0);
    }
    FUN_1420cfe40(result.pV, it);
    ClassObj_142231830* cls = (ClassObj_142231830*)heap->Alloc(0x70, 0);
    if (cls) {
        FUN_14205f840(cls, *result.pV);
        cls->vtbl = &DAT_142edf190;
        cls->f0 = "exactFit";
        cls->f1 = "noBorder";
        cls->f2 = "noScale";
        cls->f3 = "showAll";
    }
    return result;
}
}   // namespace f4m_142231830

// @f4 0x142231940
namespace f4m_142231940 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_142231940 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142231940 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142231940 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142231940 DAT_14657fc10;

struct UnboxArg_142231940 {
    VM_142231940* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142231940(VM_142231940& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142231940
void FUN_142231940(
    const void*,
    VM_142231940& vm,
    const ThunkInfo_142231940& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142231940 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657fc10.adj;
        DAT_14657fc10.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142231940

// @f4 0x142231c10
namespace f4m_142231c10 {
struct Value_142231c10
{
    union
    {
        uint64_t raw00;                 
        int32_t bits;                   
    };
    uint64_t value;                     
    uint64_t extra;                     
    uint64_t unk18;                     
};

struct Local_142231c10
{
    Value_142231c10 result;             
    uint64_t unk20;                     
    uint8_t unk28;                      
};

struct Unboxer_142231c10
{
    uint64_t unk00;                     
    void* unk08;                        
    void* unk10;                        
    void* unk18;                        
    uint64_t unk20;                     
    uint64_t unk28;                     
    uint64_t unk30;                     
    uint64_t unk38;                     
};

struct VM_142231c10
{
    uint8_t unk00[0xa8];                
    uint8_t flag;                       
};

struct Defaults_142231c10
{
    uint8_t unk00[0x40];                
    Value_142231c10 optional2;          
    Value_142231c10 optional3;          
    Value_142231c10 optional4;          
    Value_142231c10 optional5;          
};

struct ThunkInfo_142231c10
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint8_t* table;                     
};

void FUN_1422441e0(Unboxer_142231c10* self, VM_142231c10* vm, const void* args, uint32_t count, Defaults_142231c10* defaults, Local_142231c10* out);
void FUN_1420852c0(VM_142231c10* vm, const void* typeInfo, Value_142231c10* out, const Value_142231c10* in);
void FUN_1420c6b30(Value_142231c10* value);
void FUN_1420c6890(Value_142231c10* value);
bool FUN_142086f10(const Value_142231c10* value);

extern char DAT_142f09120;
extern char DAT_142ed9c30;
extern int32_t DAT_14657f9c8;
extern void (*DAT_14657f9c0)(uint8_t* context, void* a, void* b, void* c, uint64_t d, uint64_t e, uint64_t f, bool g);

static inline void Release_142231c10(Value_142231c10* value)
{
    int32_t bitsCopy = value->bits;
    if ((bitsCopy & 0x1f) > 9)
    {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            FUN_1420c6b30(value);
        else
            FUN_1420c6890(value);
    }
}

void FUN_142231c10(void* context, VM_142231c10* vm, ThunkInfo_142231c10* info, const void* args, uint32_t count, Defaults_142231c10* defaults)
{
    uint8_t* table = info->table;
    Local_142231c10 local;
    Unboxer_142231c10 unboxer;

    local.result.raw00 = 0;
    local.result.value = 0;
    local.result.extra = 0;
    local.result.unk18 = 0;
    local.unk20 = 0;
    local.unk28 = 0;

    FUN_1422441e0(&unboxer, vm, args, count, defaults, &local);

    uint64_t extra3 = 0;

    uint64_t extra1 = 0;
    if (vm->flag == 0 && count > 2)
    {
        local.result.bits = 0;
        local.result.value = 0;
        FUN_1420852c0(vm, &DAT_142f09120, &local.result, &defaults->optional2);
        extra1 = local.result.extra;
        Release_142231c10(&local.result);
    }

    uint64_t extra2 = 0;
    if (vm->flag == 0 && count > 3)
    {
        local.result.bits = 0;
        local.result.value = 0;
        FUN_1420852c0(vm, &DAT_142ed9c30, &local.result, &defaults->optional3);
        extra2 = local.result.extra;
        Release_142231c10(&local.result);
    }

    if (vm->flag == 0 && count > 4)
    {
        local.result.bits = 0;
        local.result.value = 0;
        FUN_1420852c0(vm, &DAT_142f09120, &local.result, &defaults->optional4);
        extra3 = local.result.extra;
        Release_142231c10(&local.result);
    }

    bool fifth = false;
    if (vm->flag == 0 && count > 5)
        fifth = FUN_142086f10(&defaults->optional5);

    if (vm->flag == 0)
        DAT_14657f9c0(table + DAT_14657f9c8, unboxer.unk08, unboxer.unk10, unboxer.unk18, extra1, extra2, extra3, fifth);
}
}   // namespace f4m_142231c10

// @f4 0x142231e00
namespace f4m_142231e00 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_142231e00 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142231e00 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142231e00 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142231e00 DAT_14657feb0;

struct UnboxArg_142231e00 {
    VM_142231e00* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142231e00(VM_142231e00& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142231e00
void FUN_142231e00(
    const void*,
    VM_142231e00& vm,
    const ThunkInfo_142231e00& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142231e00 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657feb0.adj;
        DAT_14657feb0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142231e00
