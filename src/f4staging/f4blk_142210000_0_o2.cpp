// src/f4staging/f4blk_142210000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <cstdint>

// @f4 0x142210110
namespace f4m_142210110 {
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
extern int32_t DAT_14657f3d8;
extern void (*DAT_14657f3d0)(uint64_t target, void* context, uint32_t flag);

void FUN_142210110(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657f3d0(target + DAT_14657f3d8, context, flag);
}
}   // namespace f4m_142210110

// @f4 0x142210250
namespace f4m_142210250 {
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
extern int32_t DAT_14657f688;
extern void (*DAT_14657f680)(uint64_t target, void* context, uint32_t flag);

void FUN_142210250(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657f680(target + DAT_14657f688, context, flag);
}
}   // namespace f4m_142210250

// @f4 0x1422102b0
namespace f4m_1422102b0 {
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
extern int32_t DAT_14657f0c8;
extern void (*DAT_14657f0c0)(uint64_t target, void* context, uint32_t flag);

void FUN_1422102b0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657f0c0(target + DAT_14657f0c8, context, flag);
}
}   // namespace f4m_1422102b0

// @f4 0x142210380
namespace f4m_142210380 {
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

struct ThunkInfo_142210380 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142210380 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142210380 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142210380 DAT_14657f5a0;

struct UnboxArg_142210380 {
    VM_142210380* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142210380(VM_142210380& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142210380
void FUN_142210380(
    const void*,
    VM_142210380& vm,
    const ThunkInfo_142210380& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142210380 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657f5a0.adj;
        DAT_14657f5a0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142210380

// @f4 0x1422105a0
namespace f4m_1422105a0 {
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
extern int32_t DAT_14657f3f8;
extern void (*DAT_14657f3f0)(uint64_t target, void* context, uint32_t flag);

void FUN_1422105a0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657f3f0(target + DAT_14657f3f8, context, flag);
}
}   // namespace f4m_1422105a0

// @f4 0x142210720
namespace f4m_142210720 {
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
extern int32_t DAT_14657f6a8;
extern void (*DAT_14657f6a0)(uint64_t target, void* context, uint32_t flag);

void FUN_142210720(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657f6a0(target + DAT_14657f6a8, context, flag);
}
}   // namespace f4m_142210720

// @f4 0x142210780
namespace f4m_142210780 {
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
extern int32_t DAT_14657f0e8;
extern void (*DAT_14657f0e0)(uint64_t target, void* context, uint32_t flag);

void FUN_142210780(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657f0e0(target + DAT_14657f0e8, context, flag);
}
}   // namespace f4m_142210780

// @f4 0x1422107e0
namespace f4m_1422107e0 {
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
extern const ClassInfo DAT_142ece2c0;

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
extern const void* const DAT_142ed18a0[];
extern const void* const DAT_142ed10b0[];
extern const void* const DAT_142ed1900[];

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
class DataEvent : public Traits
{
public:
    DataEvent(VM& vm, const ClassInfo& info)
    {
        FUN_142166ee0(this, vm, info);
        VirtualTable = DAT_142ed10b0;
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
class DataEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    DataEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ed18a0;
    }

    char TraitState[0xc8];
};
}
}

namespace
{
class DataEventClass : public Class
{
public:
    __declspec(nothrow) explicit DataEventClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ed1900;
        changeEvent = "data";
        changingEvent = "uploadCompleteData";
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
// src: PC_PDB_2019 0x1422107e0
Pickable<Traits> DataEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(DataEvent), 0)) DataEvent(vm, DAT_142ece2c0));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::DataEvent), 0)) InstanceTraits::fl_events::DataEvent(vm, DAT_142ece2c0));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(DataEventClass), 0)) DataEventClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1422107e0

// @f4 0x142210a90
namespace f4m_142210a90 {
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

struct ThunkInfo_142210a90 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142210a90 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142210a90 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142210a90 DAT_14657ee10;

struct UnboxArg_142210a90 {
    VM_142210a90* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142210a90(VM_142210a90& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142210a90
void FUN_142210a90(
    const void*,
    VM_142210a90& vm,
    const ThunkInfo_142210a90& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142210a90 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657ee10.adj;
        DAT_14657ee10.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142210a90

// @f4 0x142210b20
namespace f4m_142210b20 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x142210b20)

struct Heap_142210b20 {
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

struct VM_142210b20 {
    uint64_t f0[6];
    Heap_142210b20* MHeap;
};

struct Traits_142210b20 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_142210b20 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_142210b20 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_142210b20 {
    Traits_142210b20* p;
    Pickable_142210b20(Traits_142210b20* q) : p(q) {}
    Pickable_142210b20(const Pickable_142210b20& o) : p(o.p) {}
};

extern "C" void* DAT_142ecd600;
extern "C" void* DAT_142ed34e0;
extern "C" void* DAT_142ed3460;
extern "C" void* DAT_142ed3540;
extern "C" void* DAT_142df56c0;
extern "C" void FUN_142166e80(Traits_142210b20* t, VM_142210b20* vm, void* ci);
extern "C" void FUN_142166ee0(InstTraits_142210b20* t, VM_142210b20* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_142210b20* t, InstTraits_142210b20* it);
extern "C" void FUN_14205f840(Ctor_142210b20* c, Traits_142210b20* t);

Pickable_142210b20 FUN_142210b20(VM_142210b20& vm) {
    Heap_142210b20* heap = vm.MHeap;
    Traits_142210b20* mem = static_cast<Traits_142210b20*>(heap->Alloc(0xd0, 0));
    Pickable_142210b20 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ecd600), mem->vftable = &DAT_142ed34e0, mem) : nullptr);
    InstTraits_142210b20* mem2 = static_cast<InstTraits_142210b20*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? (FUN_142166ee0(mem2, &vm, &DAT_142ecd600), mem2->vftable = &DAT_142ed3460, mem2) : nullptr);
    Ctor_142210b20* mem3 = static_cast<Ctor_142210b20*>(heap->Alloc(0x58, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
        mem3->vftable = &DAT_142ed3540;
        mem3->name = &DAT_142df56c0;
    }
    return result;
}
}   // namespace f4m_142210b20

// @f4 0x142210c80
namespace f4m_142210c80 {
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
extern const ClassInfo DAT_142ecd660;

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
extern const void* const DAT_142ed2b20[];
extern const void* const DAT_142ed2aa0[];
extern const void* const DAT_142ed2b80[];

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
class ProgressEvent : public Traits
{
public:
    ProgressEvent(VM& vm, const ClassInfo& info)
    {
        FUN_142166ee0(this, vm, info);
        VirtualTable = DAT_142ed2aa0;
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
class ProgressEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    ProgressEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ed2b20;
    }

    char TraitState[0xc8];
};
}
}

namespace
{
class ProgressEventClass : public Class
{
public:
    __declspec(nothrow) explicit ProgressEventClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ed2b80;
        changeEvent = "progress";
        changingEvent = "socketData";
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
// src: PC_PDB_2019 0x142210c80
Pickable<Traits> ProgressEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(ProgressEvent), 0)) ProgressEvent(vm, DAT_142ecd660));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::ProgressEvent), 0)) InstanceTraits::fl_events::ProgressEvent(vm, DAT_142ecd660));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(ProgressEventClass), 0)) ProgressEventClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_142210c80

// @f4 0x142210f10
namespace f4m_142210f10 {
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
extern const ClassInfo DAT_142ecd6f0;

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
extern const void* const DAT_142ed1130[];
extern const void* const DAT_142ed10b0[];
extern const void* const DAT_142ed1190[];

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
class TextEvent : public Traits
{
public:
    TextEvent(VM& vm, const ClassInfo& info)
    {
        FUN_142166ee0(this, vm, info);
        VirtualTable = DAT_142ed10b0;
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
class TextEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    TextEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ed1130;
    }

    char TraitState[0xc8];
};
}
}

namespace
{
class TextEventClass : public Class
{
public:
    __declspec(nothrow) explicit TextEventClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ed1190;
        changeEvent = "link";
        changingEvent = "textInput";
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
// src: PC_PDB_2019 0x142210f10
Pickable<Traits> TextEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(TextEvent), 0)) TextEvent(vm, DAT_142ecd6f0));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::TextEvent), 0)) InstanceTraits::fl_events::TextEvent(vm, DAT_142ecd6f0));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(TextEventClass), 0)) TextEventClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_142210f10
