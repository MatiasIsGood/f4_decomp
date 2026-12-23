// src/f4staging/f4blk_1422a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422a80e0
namespace f4m_1422a80e0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146581248;
extern void (*DAT_146581240)(uint64_t, void*, Object*, void*);

void FUN_1422a80e0(int32_t first, void* second, Object* object, void* value)
{
    DAT_146581240(DAT_146581248 + object->unknown010, value, object, value);
}
}   // namespace f4m_1422a80e0

// @f4 0x1422a8170
namespace f4m_1422a8170 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146581258;
extern void (*DAT_146581250)(uint64_t, void*, Object*, void*);

void FUN_1422a8170(int32_t first, void* second, Object* object, void* value)
{
    DAT_146581250(DAT_146581258 + object->unknown010, value, object, value);
}
}   // namespace f4m_1422a8170

// @f4 0x1422a8200
namespace f4m_1422a8200 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146581268;
extern void (*DAT_146581260)(uint64_t, void*, Object*, void*);

void FUN_1422a8200(int32_t first, void* second, Object* object, void* value)
{
    DAT_146581260(DAT_146581268 + object->unknown010, value, object, value);
}
}   // namespace f4m_1422a8200

// @f4 0x1422a8630
namespace f4m_1422a8630 {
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
extern const ClassInfo DAT_142ee3500;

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
extern const void* const DAT_142ee4c60[];
extern const void* const DAT_142ee4be0[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_system
{
class LoaderContext : public Traits
{
public:
    LoaderContext(VM& vm, const ClassInfo& info)
    {
        FUN_142166ee0(this, vm, info);
        VirtualTable = DAT_142ee4be0;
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

namespace fl_system
{
class LoaderContext;
}
}

namespace ClassTraits
{
namespace fl_system
{
class LoaderContext : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    LoaderContext(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ee4c60;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace ClassTraits
{
namespace fl_system
{
// src: PC_PDB_2019 0x1422a8630
Pickable<Traits> LoaderContext::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(LoaderContext), 0)) LoaderContext(vm, DAT_142ee3500));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_system::LoaderContext), 0))
            InstanceTraits::fl_system::LoaderContext(vm, DAT_142ee3500));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Class), 0)) Class(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1422a8630

// @f4 0x1422a8af0
namespace f4m_1422a8af0 {
struct MemoryHeap_1422a8af0 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1422a8af0*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_1422a8af0 {
    uint8_t unk00[0x30];
    MemoryHeap_1422a8af0* heap;
};

struct ClassTraitsObj_1422a8af0 {
    void* vtbl;
};

struct InstanceTraitsObj_1422a8af0 {
    void* vtbl;
};

struct ClassObj_1422a8af0 {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* f0;
    const char* f1;
    const char* f2;
    const char* f3;
    const char* f4;
};

struct PickableClassTraits_1422a8af0 {
    ClassTraitsObj_1422a8af0* pV;
    PickableClassTraits_1422a8af0(ClassTraitsObj_1422a8af0* p) : pV(p) {}
};

extern "C" {
extern uint8_t DAT_142ee35c0;
extern uint8_t DAT_142ee4cc0;
extern uint8_t DAT_142ee4d20;
void FUN_142166e80(ClassTraitsObj_1422a8af0* self, VM_1422a8af0& vm, const void* ci);
InstanceTraitsObj_1422a8af0* FUN_142166ee0(void* mem, VM_1422a8af0& vm, const void* ci);
void FUN_1420cfe40(ClassTraitsObj_1422a8af0* ct, InstanceTraitsObj_1422a8af0* it);
void FUN_14205f840(ClassObj_1422a8af0* self, ClassTraitsObj_1422a8af0& ct);
}

// src: PC_PDB_2019 0x1422a8af0
PickableClassTraits_1422a8af0 MakeClassTraits_1422a8af0(VM_1422a8af0& vm) {
    MemoryHeap_1422a8af0* heap = vm.heap;
    ClassTraitsObj_1422a8af0* ct = (ClassTraitsObj_1422a8af0*)heap->Alloc(0xd0, 0);
    if (ct) {
        FUN_142166e80(ct, vm, &DAT_142ee35c0);
        ct->vtbl = &DAT_142ee4cc0;
    } else {
        ct = 0;
    }
    PickableClassTraits_1422a8af0 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_1422a8af0* it = 0;
    if (itMem) {
        it = FUN_142166ee0(itMem, vm, &DAT_142ee35c0);
    }
    FUN_1420cfe40(result.pV, it);
    ClassObj_1422a8af0* cls = (ClassObj_1422a8af0*)heap->Alloc(0x78, 0);
    if (cls) {
        FUN_14205f840(cls, *result.pV);
        cls->vtbl = &DAT_142ee4d20;
        cls->f0 = "application";
        cls->f1 = "localTrusted";
        cls->f2 = "localWithFile";
        cls->f3 = "localWithNetwork";
        cls->f4 = "remote";
    }
    return result;
}
}   // namespace f4m_1422a8af0

// @f4 0x1422a8d00
namespace f4m_1422a8d00 {
void FUN_1420be0d0(void*);

void* FUN_1422a8d00(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1422a8d00

// @f4 0x1422a8d20
namespace f4m_1422a8d20 {
void FUN_1420be0d0(void*);

void* FUN_1422a8d20(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1422a8d20

// @f4 0x1422a8d40
namespace f4m_1422a8d40 {
void FUN_1420be0d0(void*);

void* FUN_1422a8d40(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1422a8d40

// @f4 0x1422a8d70
namespace f4m_1422a8d70 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_1422a8d70(uint64_t argument1,uint64_t *argument2)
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
}   // namespace f4m_1422a8d70

// @f4 0x1422a8eb0
namespace f4m_1422a8eb0 {
// src: PC_PDB_2019 0x1422a8eb0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>

namespace Scaleform {

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx { namespace AS3 {

class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances { namespace fl_system {

class SecurityDomain : public Object
{
};

} } // namespace Instances::fl_system

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_system::SecurityDomain>(
    Pickable<GFx::AS3::Instances::fl_system::SecurityDomain> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace f4m_1422a8eb0

// @f4 0x1422a8ec0
namespace f4m_1422a8ec0 {
// src: PC_PDB_2019 0x1422a8ec0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_system::LoaderContext>
// Forwards a pickable AS3 instance to the generic Pick.

namespace Scaleform
{

// A pointer wrapper the AS3 instance types are passed in.
template <class T>
class Pickable
{
public:
	Pickable(T* a_ptr) : m_ptr(a_ptr) {}

	T* m_ptr;
};

namespace GFx
{
namespace AS3
{

class Object
{
};

namespace Instances
{
namespace fl_system
{

class LoaderContext : public Object
{
};

}   // namespace fl_system
}   // namespace Instances

class Value
{
public:
	template <class T>
	void Pick(Pickable<T> v)
	{
		Pick(static_cast<Object*>(v.m_ptr));
	}

	void Pick(Object* p);
};

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_system::LoaderContext>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_system::LoaderContext>);
}   // namespace f4m_1422a8ec0

// @f4 0x1422a8ed0
namespace f4m_1422a8ed0 {
namespace Scaleform
{
namespace GFx { namespace AS3 {
class Object;
namespace Instances { namespace fl_system { class SecurityDomain; } }
}}
template <class T> struct Pickable { T* pV; };
namespace GFx { namespace AS3 {
class Value
{
public:
    template <class T> void Pick(Pickable<T> v);
    void Pick(Object* p);
};
}}
}

// src: PC_PDB_2019 0x1422a8ed0
template <>
void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>(
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain> v)
{
    Pick((Scaleform::GFx::AS3::Object*)v.pV);
}
}   // namespace f4m_1422a8ed0

// @f4 0x1422a8fe0
namespace f4m_1422a8fe0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_142166e80(ConstructedObject* object);

extern const char DAT_142ee3e70;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1422a8fe0(ConstructedObject* object)
{
    FUN_142166e80(object);
    object->vtable = &DAT_142ee3e70;
    return object;
}
}   // namespace f4m_1422a8fe0
