// src/f4staging/f4blk_142390000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <stdint.h>

// @f4 0x142399000
namespace f4m_142399000 {
struct Object;

struct Object
{
	char pad00[0x50];
	unsigned __int64 u50;
};

void FUN_14210ec90(unsigned __int64);
void FUN_14232ae90(Object*);

void FUN_142399000(Object* apThis)
{
	unsigned __int64 v0 = apThis->u50;
	if (v0)
	{
	FUN_14210ec90(v0);
	}
	FUN_14232ae90(apThis);
}
}   // namespace f4m_142399000

// @f4 0x142399030
namespace f4m_142399030 {
// src: reasoned name from the vtable-style sentinel compare and the two call sites
extern "C" void FUN_14210ec90(void* arg);
extern "C" void FUN_14233f900(void* arg);
extern "C" char DAT_143873020;

struct TrackedHandle {
    void* handle;   // offset 0
    void* owner;    // offset 8
};

void ReleaseTrackedHandle(TrackedHandle* self)
{
    if (self->owner)
        FUN_14210ec90(self->owner);
    if (self->handle != &DAT_143873020)
        FUN_14233f900(*(void**)self->handle);
}
}   // namespace f4m_142399030

// @f4 0x142399070
namespace f4m_142399070 {
extern const unsigned char DAT_142eeb0a8[]; // RenderQueueItem::Interface vftable
extern const unsigned char DAT_142f00910[]; // MaskBundle vftable
extern unsigned __int64 DAT_146577eb0;      // pGlobalHeap

void FUN_14232acb0(void* p);
void FUN_14210ead0(void* p);
void FUN_14210eae0(void* p);

struct GlobalHeap
{
    void* vtable;
};

struct MaskPrimitive
{
    void* vftable0;         // 0x38
    unsigned char pad40[8]; // 0x40
    void* vftable1;         // 0x48
    void* maskAreasData;    // 0x50

    void destroy()
    {
        FUN_14232acb0(&maskAreasData);
        vftable1 = (void*)DAT_142eeb0a8;
        FUN_14210ead0(this);
    }
};

struct MaskBundle
{
    void* volatile vftable;    // 0x00
    unsigned char pad08[8];    // 0x08
    void* volatile entriesData; // 0x10
    unsigned char pad18[0x20]; // 0x18
    MaskPrimitive prim;        // 0x38

    void FUN_142399070();
};

// Scaleform::Render::MaskBundle::~MaskBundle  // src: PDB 1.10.155
void MaskBundle::FUN_142399070()
{
    prim.destroy();
    vftable = (void*)DAT_142f00910;
    GlobalHeap* heap = (GlobalHeap*)DAT_146577eb0;
    ((void (**)(void*, void*))heap->vtable)[0x0c](heap, entriesData);
    FUN_14210eae0(this);
}
}   // namespace f4m_142399070

// @f4 0x1423990d0
namespace f4m_1423990d0 {
struct Member18
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	void** pVtable10;
	Member18 k18;
};
void FUN_14232acb0(void* apThis);
extern void* DAT_142eeb0a8[];
void FUN_14210ead0(Object* apThis);

void FUN_1423990d0(Object* apThis)
{
	FUN_14232acb0(&apThis->k18);
	apThis->pVtable10 = DAT_142eeb0a8;
	FUN_14210ead0(apThis);
}
}   // namespace f4m_1423990d0

// @f4 0x142399100
namespace f4m_142399100 {
struct EntryOwner;
void DestroyLinkedEntryOwner(EntryOwner* owner);

struct Allocator_142399100
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern Allocator_142399100* DAT_146577eb0;
extern void* DAT_142f00910[];

void FUN_14210eae0(void* object); // base destructor

// A block owned through the global allocator.
struct Buffer_142399100
{
    ~Buffer_142399100() { DAT_146577eb0->Free(data); }
    void* data;
};

struct Object_142399100
{
    void FUN_142399100(); // destructor

    void**           vtable; // 0x00
    void*            unk08;
    Buffer_142399100 buffer; // 0x10
    uint8_t          unk18[0x30];
    uint8_t          owner[8]; // 0x48
};

void Object_142399100::FUN_142399100()
{
    DestroyLinkedEntryOwner((EntryOwner*)owner);
    vtable = DAT_142f00910;
    buffer.~Buffer_142399100();
    FUN_14210eae0(this);
}
}   // namespace f4m_142399100

// @f4 0x142399140
namespace f4m_142399140 {
struct ProjectionMatrix3DBundle;
struct Object2;
struct Object3;

struct ProjectionMatrix3DBundle
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x28];
    unsigned char m40; // +0x40
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
extern unsigned char DAT_142eeb0a8[];
extern unsigned char DAT_142f00858[];
extern unsigned char DAT_142f00910[];
void FUN_14210ead0(Object2*);
void FUN_14210eae0(void*);

void FUN_142399140(ProjectionMatrix3DBundle* apThis)
{
    Object2* sub = (Object2*)&apThis->m40;
    sub->m0 = DAT_142f00858;
    sub->m10 = DAT_142eeb0a8;
    FUN_14210ead0(sub);
    apThis->m0 = DAT_142f00910;
    DAT_146577eb0->vf12((&apThis->m10)[0]);
    FUN_14210eae0(apThis);
}
}   // namespace f4m_142399140

// @f4 0x1423992f0
namespace f4m_1423992f0 {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x8];
	char* p10;
	unsigned __int64 u18;
};

extern char DAT_142f00880[];
extern char DAT_142f00888[];
extern char DAT_142eeb0a8[];
void FUN_14210ec90(unsigned __int64);
void FUN_14210ead0(Object*);

void FUN_1423992f0(Object* apThis)
{
	apThis->p0 = DAT_142f00880;
	apThis->p10 = DAT_142f00888;
	unsigned __int64 v0 = apThis->u18;
	if (v0)
	{
	FUN_14210ec90(v0);
	}
	apThis->p10 = DAT_142eeb0a8;
	FUN_14210ead0(apThis);
}
}   // namespace f4m_1423992f0

// @f4 0x142399340
namespace f4m_142399340 {
extern const void *const DAT_142f00830[];
extern const void *const DAT_142eeb0a8[];
extern const void *const DAT_142f00910[];
extern void *DAT_146577eb0;
extern void FUN_14210ead0(void *component);
extern void FUN_14210eae0(void *object);

// src: reasoned destruction of the alternate interface and managed resource.
void DestroyAlternateManagedDisplayNode(void *object) {
  uint8_t *data = static_cast<uint8_t *>(object);
  uint8_t *component = data + 0x40;
  *reinterpret_cast<const void *const **>(component) = DAT_142f00830;
  *reinterpret_cast<const void *const **>(component + 0x10) = DAT_142eeb0a8;
  FUN_14210ead0(component);
  *reinterpret_cast<const void *const **>(data) = DAT_142f00910;
  void *manager = DAT_146577eb0;
  void *&resource = *reinterpret_cast<void **>(data + 0x10);
  typedef void (*Release)(void *, void *);
  reinterpret_cast<Release>((*static_cast<void ***>(manager))[12])(manager, resource);
  FUN_14210eae0(object);
}
}   // namespace f4m_142399340

// @f4 0x1423993b0
namespace f4m_1423993b0 {
struct VTableObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070(uint64_t source, uint64_t object, uint32_t* code);
};

extern VTableObject* DAT_146577eb0;

void FUN_1423993b0(uint64_t object, uint64_t source)
{
    uint32_t code = 0x43;
    DAT_146577eb0->unknown070(source, object, &code);
}
}   // namespace f4m_1423993b0

// @f4 0x142399400
namespace f4m_142399400 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_14210ecb0(RefCounted* object);

Holder* FUN_142399400(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_142399400

// @f4 0x142399450
namespace f4m_142399450 {
struct Object;
void FUN_14210ebf0(Object* object);
void FUN_14210ec90(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142399450(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_142399450(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_142399450

// @f4 0x1423994b0
namespace f4m_1423994b0 {
extern "C" {
    int32_t FUN_142936d3e(const void* param1, const void* param2, size_t param3);
}

bool FUN_1423994b0(const void* param_rdi, const void* param_rsi, const void* param_rdx)
{
    uint32_t compare_size = 0x20;
    int32_t result = FUN_142936d3e(param_rdi, param_rsi, compare_size);
    
    return (result != 0);
}
}   // namespace f4m_1423994b0

// @f4 0x1423995e0
namespace f4m_1423995e0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14210ead0(void* apThis);

void* FUN_1423995e0(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423995e0

// @f4 0x142399620
namespace f4m_142399620 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14210ead0(void* apThis);

void* FUN_142399620(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142399620

// @f4 0x142399660
namespace f4m_142399660 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14210ead0(void* apThis);

void* FUN_142399660(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142399660

// @f4 0x1423996a0
namespace f4m_1423996a0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14210ead0(void* apThis);

void* FUN_1423996a0(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423996a0

// @f4 0x1423996e0
namespace f4m_1423996e0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14210eae0(void* apThis);

void* FUN_1423996e0(void* apThis, unsigned int auiFlags)
{
	FUN_14210eae0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423996e0

// @f4 0x142399720
namespace f4m_142399720 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14210eae0(void* apThis);

void* FUN_142399720(void* apThis, unsigned int auiFlags)
{
	FUN_14210eae0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142399720

// @f4 0x142399760
namespace f4m_142399760 {
struct Cls_142399760 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18[4];
};

extern "C" void FUN_14232ae90(void* self);
extern "C" void FUN_14210eae0(void* self);
extern "C" void* DAT_142f00910;
extern "C" void* DAT_146577eb0;

extern "C" Cls_142399760* FUN_142399760(Cls_142399760* self, uint32_t flags)
{
    FUN_14232ae90(static_cast<uint8_t*>(static_cast<void*>(self)) + 0x38);
    self->vtable = &DAT_142f00910;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    void* iface = DAT_146577eb0;
    void* arg = self->unk10;
    void** vt = *static_cast<void***>(iface);
    reinterpret_cast<void(*)(void*, void*)>(vt[0xc])(iface, arg);
    FUN_14210eae0(self);
    if (flags & 1) {
        void* iface2 = DAT_146577eb0;
        void** vt2 = *static_cast<void***>(iface2);
        reinterpret_cast<void(*)(void*, void*)>(vt2[0xc])(iface2, self);
    }
    return self;
}
}   // namespace f4m_142399760

// @f4 0x1423997c0
namespace f4m_1423997c0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14232ae90(void* apThis);

void* FUN_1423997c0(void* apThis, unsigned int auiFlags)
{
	FUN_14232ae90(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423997c0

// @f4 0x142399800
namespace f4m_142399800 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t DAT_142f00910[];
extern int64_t * DAT_146577eb0;
extern void FUN_14210eae0(uint64_t);

uint64_t * FUN_142399800(uint64_t *argument1,uint32_t argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142f00910);
  ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(argument1[2]));
  FUN_14210eae0((uint64_t)(argument1));
  if ((argument2 & 1) != 0) {
    ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace f4m_142399800

// @f4 0x142399860
namespace f4m_142399860 {
extern const unsigned char DAT_142eeb0a8[]; // RenderQueueItem::Interface vftable
extern const unsigned char DAT_142f00910[]; // Bundle vftable
extern const unsigned char DAT_142f00970[]; // ComplexPrimitiveBundle vftable (Bundle base)
extern const unsigned char DAT_142f00990[]; // ComplexPrimitiveBundle vftable (Interface base)
extern unsigned __int64 DAT_146577eb0;      // Scaleform::Memory::pGlobalHeap

void FUN_14210eae0(void* self);      // Scaleform::RefCountNTSImplCore::~RefCountNTSImplCore  // src: PDB 1.10.155
void FUN_142398cc0(void* instances); // Scaleform::ArrayDataBase<InstanceEntry>::~ArrayDataBase  // src: PDB 1.10.155

struct GlobalHeap
{
    void* vtable;
};

struct Instances
{
    void* data;
};

namespace Scaleform { namespace Render {

struct ComplexPrimitiveBundle
{
    void* volatile vftable;          // 0x00
    unsigned char pad08[8];          // 0x08
    void* volatile entriesData;      // 0x10
    unsigned char pad18[0x20];       // 0x18
    void* volatile interfaceVftable; // 0x38
    Instances instances;             // 0x40

    ComplexPrimitiveBundle* FUN_142399860(int flags);
};

// Scaleform::Render::ComplexPrimitiveBundle::`scalar deleting destructor'  // src: PC_PDB_2019 0x142399860
ComplexPrimitiveBundle* ComplexPrimitiveBundle::FUN_142399860(int flags)
{
    vftable = (void*)DAT_142f00970;
    interfaceVftable = (void*)DAT_142f00990;
    FUN_142398cc0(&instances);
    interfaceVftable = (void*)DAT_142eeb0a8;
    vftable = (void*)DAT_142f00910;
    GlobalHeap* heap = (GlobalHeap*)DAT_146577eb0;
    ((void (**)(void*, void*))heap->vtable)[0x0c](heap, entriesData);
    FUN_14210eae0(this);
    if ((flags & 1) != 0)
    {
        GlobalHeap* ownerHeap = (GlobalHeap*)DAT_146577eb0;
        ((void (**)(void*, void*))ownerHeap->vtable)[0x0c](ownerHeap, this);
    }
    return this;
}

}}
}   // namespace f4m_142399860

// @f4 0x1423998e0
namespace f4m_1423998e0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t DAT_142f00910[];
extern int64_t * DAT_146577eb0;
extern void FUN_14210eae0(uint64_t);

uint64_t * FUN_1423998e0(uint64_t *argument1,uint32_t argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142f00910);
  ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(argument1[2]));
  FUN_14210eae0((uint64_t)(argument1));
  if ((argument2 & 1) != 0) {
    ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace f4m_1423998e0

// @f4 0x1423999c0
namespace f4m_1423999c0 {
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* memory);
};

extern MemoryHeap* DAT_146577eb0;

struct RefCountedResource
{
    void FUN_14210ec90();
};

struct ResourceOwner
{
    const void* const* vtable;
    uint64_t unk08;
    const void* const* interfaceVtable;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    RefCountedResource* resource;

    void FUN_14232ae90();
    ResourceOwner* FUN_1423999c0(uint32_t flags);
};

ResourceOwner* ResourceOwner::FUN_1423999c0(uint32_t flags)
{
    if (resource)
        resource->FUN_14210ec90();
    FUN_14232ae90();
    if (flags & 1)
        DAT_146577eb0->Free(this);
    return this;
}
}   // namespace f4m_1423999c0

// @f4 0x142399a10
namespace f4m_142399a10 {
uint64_t FUN_140003110(uint64_t);
uint64_t FUN_14233f900(uint64_t);
uint64_t FUN_14210ec90(uint64_t);

extern unsigned char DAT_143873020[];

uint64_t FUN_142399a10(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value131 == 0)) {
        FUN_14210ec90(value131);
    }
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value291 == reinterpret_cast<uintptr_t>(DAT_143873020))) {
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value291);
        FUN_14233f900(value441);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        FUN_140003110(arg1);
    }
    return arg1;
}
}   // namespace f4m_142399a10

// @f4 0x142399a60
namespace f4m_142399a60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x20];
    void* m38; // +0x38
    uint8_t pad40[0x8];
    void* m48; // +0x48
    void* m50; // +0x50
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
extern unsigned char DAT_142eeb0a8[];
extern unsigned char DAT_142f00910[];
void FUN_14210ead0(Object2*);
void FUN_14210eae0(void*);
void FUN_14232acb0(void*);

void* FUN_142399a60(Object* apArg1, int apArg2)
{
    Object2* __restrict sub = (Object2*)((uint8_t*)apArg1 + 0x38);
    FUN_14232acb0((uint8_t*)apArg1 + 0x50);
    apArg1->m48 = DAT_142eeb0a8;
    FUN_14210ead0(sub);
    apArg1->m0 = DAT_142f00910;
    DAT_146577eb0->vf12((&apArg1->m10)[0]);
    FUN_14210eae0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142399a60

// @f4 0x142399ae0
namespace f4m_142399ae0 {
struct Object;
class Type_146577eb0;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	char* p10;
	Member18_Object k18;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern char DAT_142eeb0a8[];
extern Type_146577eb0* DAT_146577eb0;
void FUN_14232acb0(void*);
void FUN_14210ead0(Object*);

Object* FUN_142399ae0(Object* apThis, unsigned int auiArg1)
{
	FUN_14232acb0(&apThis->k18);
	apThis->p10 = DAT_142eeb0a8;
	FUN_14210ead0(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	DAT_146577eb0->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_142399ae0

// @f4 0x142399b30
namespace f4m_142399b30 {
// Scaleform::Render::PrimitiveBundle::`scalar deleting destructor'  // src: PDB 1.10.155

extern const unsigned char DAT_142f00910[]; // Bundle vftable  // src: PDB 1.10.155
extern unsigned __int64 DAT_146577eb0;      // Scaleform::Memory::pGlobalHeap  // src: PDB 1.10.155

void FUN_14232b270(void* prim);  // Scaleform::Render::Primitive::~Primitive  // src: PDB 1.10.155
void FUN_14210eae0(void* self);  // Scaleform::RefCountNTSImplCore::~RefCountNTSImplCore  // src: PDB 1.10.155

struct GlobalHeap
{
    void* vtable;
};

struct Primitive
{
    void* vftable; // 0x00
};

struct PrimitiveBundle
{
    void* volatile vftable;      // 0x00
    unsigned char pad08[8];      // 0x08
    void* volatile entriesData;  // 0x10
    unsigned char pad18[0x30];   // 0x18
    Primitive prim;              // 0x48

    PrimitiveBundle* FUN_142399b30(int flags);
};

PrimitiveBundle* PrimitiveBundle::FUN_142399b30(int flags)
{
    FUN_14232b270(&prim);
    vftable = (void*)DAT_142f00910;
    GlobalHeap* heap = (GlobalHeap*)DAT_146577eb0;
    ((void (**)(void*, void*))heap->vtable)[0x0c](heap, entriesData);
    FUN_14210eae0(this);
    if ((flags & 1) != 0)
    {
        GlobalHeap* ownerHeap = (GlobalHeap*)DAT_146577eb0;
        ((void (**)(void*, void*))ownerHeap->vtable)[0x0c](ownerHeap, this);
    }
    return this;
}
}   // namespace f4m_142399b30

// @f4 0x142399b90
namespace f4m_142399b90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x28];
    unsigned char m40; // +0x40
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
extern unsigned char DAT_142eeb0a8[];
extern unsigned char DAT_142f00858[];
extern unsigned char DAT_142f00910[];
void FUN_14210ead0(Object2*, int);
void FUN_14210eae0(void*);

void* FUN_142399b90(Object* apArg1, int apArg2)
{
    Object2* sub = (Object2*)&apArg1->m40;
    sub->m0 = DAT_142f00858;
    sub->m10 = DAT_142eeb0a8;
    FUN_14210ead0(sub, apArg2);
    apArg1->m0 = DAT_142f00910;
    DAT_146577eb0->vf12((&apArg1->m10)[0]);
    FUN_14210eae0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142399b90

// @f4 0x142399c10
namespace f4m_142399c10 {
// Dispatch tables installed by this function on the two levels of the object.
extern "C" void* DAT_142f00858[];
extern "C" void* DAT_142eeb0a8[];

// The Scaleform ref-count base constructor: installs its own vtable in the object.
void FUN_14210ead0(void* object);

// Interface called on the global service when the caller asks for registration.
struct ServiceVtable {
    char unk00[0x60];
    void (*registerObject)(void* service, void* object);
};

struct Service {
    ServiceVtable* vtable;
};

extern "C" Service* DAT_146577eb0;

// Object rebuilt in place: its own vtable, its nested table and, optionally,
// registration with the global service.
struct Object {
    void* vtable;
    uint64_t unk08;
    void* innerVtable;
};

Object* FUN_142399c10(Object* self, uint32_t flags)
{
    self->vtable = DAT_142f00858;
    self->innerVtable = DAT_142eeb0a8;
    FUN_14210ead0(self);
    if (flags & 1)
        DAT_146577eb0->vtable->registerObject(DAT_146577eb0, self);
    return self;
}
}   // namespace f4m_142399c10

// @f4 0x142399c60
namespace f4m_142399c60 {
extern void* DAT_142eeb0a8[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142399c60(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142eeb0a8;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142399c60

// @f4 0x142399c90
namespace f4m_142399c90 {
extern void* DAT_142f008a0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142399c90(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f008a0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142399c90

// @f4 0x142399cc0
namespace f4m_142399cc0 {
extern void* DAT_142f008a0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142399cc0(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f008a0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142399cc0

// @f4 0x142399cf0
namespace f4m_142399cf0 {
extern void* DAT_142f008a0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142399cf0(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f008a0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142399cf0

// @f4 0x142399d20
namespace f4m_142399d20 {
extern void* DAT_142f008a0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142399d20(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f008a0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142399d20

// @f4 0x142399d50
namespace f4m_142399d50 {
extern void* DAT_142f008a0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142399d50(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f008a0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142399d50

// @f4 0x142399d80
namespace f4m_142399d80 {
extern void* DAT_142f008a0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142399d80(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f008a0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142399d80

// @f4 0x142399db0
namespace f4m_142399db0 {
extern void* DAT_142f008a0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142399db0(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f008a0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142399db0

// @f4 0x142399de0
namespace f4m_142399de0 {
extern void* DAT_142f008a0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142399de0(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f008a0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142399de0

// @f4 0x142399e10
namespace f4m_142399e10 {
extern void* DAT_142f008a0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142399e10(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f008a0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142399e10

// @f4 0x142399e40
namespace f4m_142399e40 {
extern void* DAT_142f008a0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142399e40(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f008a0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142399e40

// @f4 0x142399e70
namespace f4m_142399e70 {
extern void* DAT_142f008a0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142399e70(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f008a0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142399e70

// @f4 0x142399ea0
namespace f4m_142399ea0 {
typedef void (*DeallocateFn)(void* allocator, void* block);

extern "C" {
void FUN_142399270(void* self, uint32_t flags);
extern void* DAT_146577eb0;
}

// src: modding community (the engine's global allocator exposes its free routine
// through vtable slot 12, the same slot used by the array allocator's Deallocate path).
void* FUN_142399ea0(void* self, uint32_t flags)
{
    FUN_142399270(self, flags);
    if (flags & 1u) {
        ((DeallocateFn*)*(void**)DAT_146577eb0)[12](DAT_146577eb0, self);
    }
    return self;
}
}   // namespace f4m_142399ea0

// @f4 0x142399ee0
namespace f4m_142399ee0 {
struct Object;
class Type_146577eb0;

struct Object
{
	char* p0;
	char pad08[0x8];
	char* p10;
	unsigned __int64 u18;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern char DAT_142f00880[];
extern char DAT_142f00888[];
extern char DAT_142eeb0a8[];
extern Type_146577eb0* DAT_146577eb0;
void FUN_14210ec90(unsigned __int64);
void FUN_14210ead0(Object*);

Object* FUN_142399ee0(Object* apThis, unsigned int auiArg1)
{
	apThis->p0 = DAT_142f00880;
	apThis->p10 = DAT_142f00888;
	unsigned __int64 v0 = apThis->u18;
	if (v0)
	{
	FUN_14210ec90(v0);
	}
	apThis->p10 = DAT_142eeb0a8;
	FUN_14210ead0(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	DAT_146577eb0->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_142399ee0

// @f4 0x142399f50
namespace f4m_142399f50 {
namespace Scaleform
{
    class MemoryHeap
    {
    public:
        virtual void V00();
        virtual void V01();
        virtual void V02();
        virtual void V03();
        virtual void V04();
        virtual void V05();
        virtual void V06();
        virtual void V07();
        virtual void V08();
        virtual void V09();
        virtual void V10();
        virtual void V11();
        virtual void Free(void* apMemory);
    };
}

extern Scaleform::MemoryHeap* DAT_146577eb0;
extern const void* DAT_142f00830[];
extern const void* DAT_142eeb0a8[];
extern const void* DAT_142f00910[];

// RefCountImplCore and RefCountNTSImplCore destructors.
void FUN_14210ead0(void* apObject);
void FUN_14210eae0(void* apObject);

struct ViewMatrix3DPrimitive
{
    const void* const* vtable;
    int32_t iRefCount;
    const void* const* vtable10;
    void* unk18;
    void* unk20;
    void* unk28;
    void Destroy()
    {
        vtable = DAT_142f00830;
        vtable10 = DAT_142eeb0a8;
        FUN_14210ead0(this);
    }
};

struct EntryArray
{
    void* pData;
    uint64_t uiSize;
    uint64_t uiPolicy;

};

struct ViewMatrix3DBundle
{
    void* FUN_142399f50(uint32_t auiFlags);

    const void* const* vtable;
    int32_t iRefCount;
    void* pEntries;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    ViewMatrix3DPrimitive Prim;
};

// Scalar deleting destructor: destroys the primitive, then the bundle, and frees the object when asked.
void* ViewMatrix3DBundle::FUN_142399f50(uint32_t auiFlags)
{
    Prim.Destroy();
    const void* const** pSlot = &vtable;
    *pSlot = DAT_142f00910;
    DAT_146577eb0->Free(pEntries);
    FUN_14210eae0(this);
    if (auiFlags & 1)
        DAT_146577eb0->Free(this);
    return this;
}
}   // namespace f4m_142399f50

// @f4 0x142399fd0
namespace f4m_142399fd0 {
struct Object;
class Type_146577eb0;

struct Object
{
	char* p0;
	char pad08[0x8];
	char* p10;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern char DAT_142f00830[];
extern char DAT_142eeb0a8[];
extern Type_146577eb0* DAT_146577eb0;
void FUN_14210ead0();

Object* FUN_142399fd0(Object* apThis, unsigned int auiArg1)
{
	apThis->p0 = DAT_142f00830;
	apThis->p10 = DAT_142eeb0a8;
	FUN_14210ead0();
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	DAT_146577eb0->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_142399fd0
