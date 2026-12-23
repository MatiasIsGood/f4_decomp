// src/f4staging/f4blk_142210000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <new>

// @f4 0x142214140
namespace f4m_142214140 {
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

struct ThunkInfo_142214140 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142214140 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142214140 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142214140 DAT_14657eba0;

struct UnboxArg_142214140 {
    VM_142214140* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142214140(VM_142214140& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142214140
void FUN_142214140(
    const void*,
    VM_142214140& vm,
    const ThunkInfo_142214140& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142214140 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657eba0.adj;
        DAT_14657eba0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142214140

// @f4 0x1422141d0
namespace f4m_1422141d0 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x1422141d0)

struct Heap_1422141d0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_1422141d0 {
    uint64_t f0[6];
    Heap_1422141d0* MHeap;
};

struct Traits_1422141d0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_1422141d0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_1422141d0 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_1422141d0 {
    Traits_1422141d0* p;
    Pickable_1422141d0(Traits_1422141d0* q) : p(q) {}
    Pickable_1422141d0(const Pickable_1422141d0& o) : p(o.p) {}
};

extern "C" void* DAT_142ece548;
extern "C" void* DAT_142ed3750;
extern "C" void* DAT_142ed36d0;
extern "C" void* DAT_142ed37b0;
extern "C" void* DAT_142eaf21c;
extern "C" void FUN_142166e80(Traits_1422141d0* t, VM_1422141d0* vm, void* ci);
extern "C" void FUN_142166ee0(InstTraits_1422141d0* t, VM_1422141d0* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_1422141d0* t, InstTraits_1422141d0* it);
extern "C" void FUN_14205f840(Ctor_1422141d0* c, Traits_1422141d0* t);

Pickable_1422141d0 FUN_1422141d0(VM_1422141d0& vm) {
    Heap_1422141d0* heap = vm.MHeap;
    Traits_1422141d0* mem = static_cast<Traits_1422141d0*>(heap->Alloc(0xd0, 0));
    Pickable_1422141d0 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ece548), mem->vftable = &DAT_142ed3750, mem) : nullptr);
    InstTraits_1422141d0* mem2 = static_cast<InstTraits_1422141d0*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? (FUN_142166ee0(mem2, &vm, &DAT_142ece548), mem2->vftable = &DAT_142ed36d0, mem2) : nullptr);
    Ctor_1422141d0* mem3 = static_cast<Ctor_1422141d0*>(heap->Alloc(0x58, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
        mem3->vftable = &DAT_142ed37b0;
        mem3->name = &DAT_142eaf21c;
    }
    return result;
}
}   // namespace f4m_1422141d0

// @f4 0x1422142c0
namespace f4m_1422142c0 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo DAT_142ecee68;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void FUN_142166e80(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" void FUN_142166ee0(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142ed4ab0[];
extern const void* const DAT_142ed4a30[];
extern const void* const DAT_142ed4b10[];

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class AppLifecycleEvent : public Traits
{
public:
    AppLifecycleEvent(VM& vm, const ClassInfo& info)
    {
        FUN_142166ee0(this, vm, info);
        VirtualTable = DAT_142ed4a30;
    }

private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        FUN_142166e80(this, vm, info);
    }
};
}

namespace fl_events
{
class AppLifecycleEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    AppLifecycleEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ed4ab0;
    }

    char TraitState[0xc8];
};
}
}

namespace
{
class AppLifecycleEventClass : public Class
{
public:
    __declspec(nothrow) explicit AppLifecycleEventClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ed4b10;
        changeEvent = "onPause";
        changingEvent = "onResume";
    }

private:
    const char* changeEvent;
    const char* changingEvent;
};
}

namespace ClassTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x1422142c0
Pickable<Traits> AppLifecycleEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(AppLifecycleEvent), 0)) AppLifecycleEvent(vm, DAT_142ecee68));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::AppLifecycleEvent), 0)) InstanceTraits::fl_events::AppLifecycleEvent(vm, DAT_142ecee68));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(AppLifecycleEventClass), 0)) AppLifecycleEventClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1422142c0

// @f4 0x1422143c0
namespace f4m_1422143c0 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422143c0)

struct Heap_1422143c0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_1422143c0 {
    uint64_t f0[6];
    Heap_1422143c0* MHeap;
};

struct Traits_1422143c0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_1422143c0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_1422143c0 {
    uint8_t data[80];
};

struct Pickable_1422143c0 {
    Traits_1422143c0* p;
    Pickable_1422143c0(Traits_1422143c0* q) : p(q) {}
    Pickable_1422143c0(const Pickable_1422143c0& o) : p(o.p) {}
};

extern "C" void* DAT_142ecdb40;
extern "C" void* DAT_142ed3d70;
extern "C" void FUN_142166e80(Traits_1422143c0* t, VM_1422143c0* vm, void* ci);
extern "C" InstTraits_1422143c0* FUN_142166960(InstTraits_1422143c0* t, VM_1422143c0* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_1422143c0* t, InstTraits_1422143c0* it);
extern "C" void FUN_14205f840(Ctor_1422143c0* c, Traits_1422143c0* t);

Pickable_1422143c0 FUN_1422143c0(VM_1422143c0& vm) {
    Heap_1422143c0* heap = vm.MHeap;
    Traits_1422143c0* mem = static_cast<Traits_1422143c0*>(heap->Alloc(0xd0, 0));
    Pickable_1422143c0 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ecdb40), mem->vftable = &DAT_142ed3d70, mem) : nullptr);
    InstTraits_1422143c0* mem2 = static_cast<InstTraits_1422143c0*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? FUN_142166960(mem2, &vm, &DAT_142ecdb40) : nullptr);
    Ctor_1422143c0* mem3 = static_cast<Ctor_1422143c0*>(heap->Alloc(0x50, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_1422143c0

// @f4 0x142214600
namespace f4m_142214600 {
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

struct ThunkInfo_142214600 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142214600 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142214600 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142214600 DAT_14657eef0;

struct UnboxArg_142214600 {
    VM_142214600* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142214600(VM_142214600& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142214600
void FUN_142214600(
    const void*,
    VM_142214600& vm,
    const ThunkInfo_142214600& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142214600 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657eef0.adj;
        DAT_14657eef0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142214600

// @f4 0x142214690
namespace f4m_142214690 {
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

struct ThunkInfo_142214690 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142214690 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142214690 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142214690 DAT_14657f2c0;

struct UnboxArg_142214690 {
    VM_142214690* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142214690(VM_142214690& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142214690
void FUN_142214690(
    const void*,
    VM_142214690& vm,
    const ThunkInfo_142214690& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142214690 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657f2c0.adj;
        DAT_14657f2c0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142214690

// @f4 0x142214720
namespace f4m_142214720 {
void FUN_1420be0d0(void*);

void* FUN_142214720(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_142214720

// @f4 0x142214740
namespace f4m_142214740 {
void FUN_1420be0d0(void*);

void* FUN_142214740(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_142214740

// @f4 0x142214760
namespace f4m_142214760 {
void FUN_1420be0d0(void*);

void* FUN_142214760(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_142214760

// @f4 0x142214780
namespace f4m_142214780 {
void FUN_1420be0d0(void*);

void* FUN_142214780(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_142214780

// @f4 0x1422147a0
namespace f4m_1422147a0 {
void FUN_1420be0d0(void*);

void* FUN_1422147a0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1422147a0

// @f4 0x1422147c0
namespace f4m_1422147c0 {
void FUN_1420be0d0(void*);

void* FUN_1422147c0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1422147c0

// @f4 0x1422147e0
namespace f4m_1422147e0 {
void FUN_1420be0d0(void*);

void* FUN_1422147e0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1422147e0

// @f4 0x142214800
namespace f4m_142214800 {
void FUN_1420be0d0(void*);

void* FUN_142214800(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_142214800

// @f4 0x142214820
namespace f4m_142214820 {
void FUN_1420be0d0(void*);

void* FUN_142214820(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_142214820

// @f4 0x142214840
namespace f4m_142214840 {
void FUN_1420be0d0(void*);

void* FUN_142214840(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_142214840

// @f4 0x142214860
namespace f4m_142214860 {
void FUN_1420be0d0(void*);

void* FUN_142214860(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_142214860

// @f4 0x142214880
namespace f4m_142214880 {
void FUN_1420be0d0(void*);

void* FUN_142214880(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_142214880

// @f4 0x1422148a0
namespace f4m_1422148a0 {
void FUN_1420be0d0(void*);

void* FUN_1422148a0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1422148a0

// @f4 0x1422148c0
namespace f4m_1422148c0 {
void FUN_1420be0d0(void*);

void* FUN_1422148c0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1422148c0

// @f4 0x1422148e0
namespace f4m_1422148e0 {
void FUN_1420be0d0(void*);

void* FUN_1422148e0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1422148e0

// @f4 0x142214900
namespace f4m_142214900 {
void FUN_1420be0d0(void*);

void* FUN_142214900(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_142214900

// @f4 0x142214920
namespace f4m_142214920 {
void FUN_1420be0d0(void*);

void* FUN_142214920(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_142214920

// @f4 0x142214940
namespace f4m_142214940 {
void FUN_1420be0d0(void*);

void* FUN_142214940(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_142214940

// @f4 0x142214960
namespace f4m_142214960 {
void FUN_1420be0d0(void*);

void* FUN_142214960(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_142214960

// @f4 0x142214980
namespace f4m_142214980 {
void FUN_1420be0d0(void*);

void* FUN_142214980(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_142214980

// @f4 0x1422149a0
namespace f4m_1422149a0 {
void FUN_1420be0d0(void*);

void* FUN_1422149a0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1422149a0

// @f4 0x1422149c0
namespace f4m_1422149c0 {
void FUN_1420be0d0(void*);

void* FUN_1422149c0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1422149c0

// @f4 0x1422149e0
namespace f4m_1422149e0 {
namespace Scaleform {
namespace GFx {

struct ASStringManager;

struct ASStringNode {
    char pad00[8];
    ASStringManager* pManager; // +8
    char pad10[8];
    unsigned int RefCount; // +0x18

    void ReleaseNode();
};

struct ASStringManager {
    char pad00[0x68];
    ASStringNode EmptyStringNode;
};

namespace AS3 {
class Value {
public:
    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    ASStringNode* VStr;

    unsigned int GetKind() const { return Flags & 0x1Fu; }
    bool IsNull() const {
        unsigned int k = GetKind();
        return ((k >= 12 && k <= 15) || k == 10) && VStr == 0;
    }
};
}

class ASString {
public:
    ASStringNode* pNode;

    void AssignNode(ASStringNode* node) {
        ++node->RefCount;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0) {
            old->ReleaseNode();
        }
        pNode = node;
    }

    void Assign_1422149e0(const AS3::Value& v);
};

void ASString::Assign_1422149e0(const AS3::Value& v) {
    if (v.IsNull()) {
        AssignNode(&pNode->pManager->EmptyStringNode);
    } else {
        AssignNode(v.VStr);
    }
}

}
}
}   // namespace f4m_1422149e0

// @f4 0x142214cd0
namespace f4m_142214cd0 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_142214cd0(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_142214cd0

// @f4 0x142214d20
namespace f4m_142214d20 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_142214d20(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_142214d20

// @f4 0x142214db0
namespace f4m_142214db0 {
namespace Scaleform {

typedef uint64_t UPInt;

namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

public:
    void* unk00[4];
    mutable unsigned int RefCount;  // 20
};

namespace Instances {
namespace fl_display {

class DisplayObject : public RefCountBaseGC<328> {
};

}
}

template <class T>
class SPtr {
public:
    ~SPtr()
    {
        if (pObject) {
            if (reinterpret_cast<UPInt>(pObject) & 1) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<UPInt>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }

    T* pObject;
};

}
}

template <class T>
void DestructArray(T* pobj, UPInt count);

// src: PC_PDB_2019 0x142214db0
template <>
void DestructArray<GFx::AS3::SPtr<GFx::AS3::Instances::fl_display::DisplayObject> >(GFx::AS3::SPtr<GFx::AS3::Instances::fl_display::DisplayObject>* pobj, UPInt count)
{
    for (UPInt i = 0; i < count; ++i, ++pobj) {
        pobj->~SPtr();
    }
}

}
}   // namespace f4m_142214db0

// @f4 0x142214e20
namespace f4m_142214e20 {
// src: PC_PDB_2019 0x142214e20
// Scaleform HashSetBase<HashNode<ASString, ArrayLH<EventDispatcher::Listener>*>>::GetAlt: looks the event name up by
// its cached hash and returns its node, or null when it is not in the table.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    const char* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASString
{
public:
    unsigned GetHash() const { return pNode->HashFlags; }

    ASStringNode* pNode;
};

struct ASStringHashFunctor
{
    unsigned __int64 operator()(const ASString& str) const { return str.GetHash(); }
};

namespace AS3
{
class Value
{
public:
    uint8_t data[0x20];
};
}
}

namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_events
{
class EventDispatcher
{
public:
    struct Listener
    {
    };
};
}
}
}
}

struct ArrayDefaultPolicy
{
};

template <class T, int SID, class SizePolicy>
class ArrayLH
{
};

template <class C>
class IdentityHash
{
public:
    unsigned __int64 operator()(const C& data) const { return (unsigned __int64)data; }
};

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return (unsigned __int64)HashF()(data);
        }
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    __int64 NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    C* GetAlt(const K& key);

    template <class K>
    const C* GetAlt(const K& key) const
    {
        const TableType* ptable = pTable;
        if (!ptable)
            return 0;
        unsigned __int64 hashValue = AltHashF()(key);
        hashValue &= ptable->SizeMask;
        __int64 index = findIndexCore(key, hashValue);
        if (index >= 0)
            return &reinterpret_cast<const Entry*>(ptable + 1)[index].Value;
        return 0;
    }

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    U* Get(const C& key);

    Container mHash;
};

typedef GFx::ASString MovieDefKey;
typedef ArrayLH<GFx::AS3::Instances::fl_events::EventDispatcher::Listener, 2, ArrayDefaultPolicy>* LoadedInfo;
typedef HashNode<MovieDefKey, LoadedInfo, GFx::ASStringHashFunctor > LoadedNode;
typedef HashsetNodeEntry<LoadedNode, LoadedNode::NodeHashF> LoadedEntry;
typedef HashSet<LoadedNode, LoadedNode::NodeHashF, LoadedNode::NodeAltHashF, AllocatorLH<MovieDefKey, 324>, LoadedEntry>
    LoadedSet;

template <>
template <>
LoadedNode* HashSetBase<LoadedNode, LoadedNode::NodeHashF, LoadedNode::NodeAltHashF, AllocatorLH<MovieDefKey, 324>,
                        LoadedEntry>::GetAlt<MovieDefKey>(const MovieDefKey& key)
{
    TableType* ptable = pTable;
    if (!ptable)
        return 0;
    unsigned __int64 hashValue = LoadedNode::NodeAltHashF()(key);
    hashValue &= ptable->SizeMask;
    __int64 index = findIndexCore(key, hashValue);
    if (index >= 0)
        return &reinterpret_cast<LoadedEntry*>(ptable + 1)[index].Value;
    return 0;
}
}
}   // namespace f4m_142214e20

// @f4 0x142214ed0
namespace f4m_142214ed0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& src);
    static const Value& GetUndefined();

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void AddRef() const
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
};

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

namespace Instances { namespace fl_events { class EventDispatcher; } }

namespace Impl {

// src: PC_PDB_2019 0x142214ed0
template <class T, int Ind, int N, class Arg>
Value GetMethodDefArg(StringManager& sm);

template <>
Value GetMethodDefArg<Instances::fl_events::EventDispatcher, 3, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}

}}}
}   // namespace f4m_142214ed0

// @f4 0x142214f80
namespace f4m_142214f80 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_events { 
class EventDispatcher
{
};
}}

// src: PC_PDB_2019 0x142214f80
template <>
Value Impl::GetMethodDefArg<Instances::fl_events::EventDispatcher, 0, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_142214f80
