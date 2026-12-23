// src/f4staging/f4blk_1423e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1423ec010
namespace f4m_1423ec010 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1423ec010(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_1423ec010(const ObjectPtr& other)
{
    if (other.object)
        FUN_14210ebf0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_1423ec010

// @f4 0x1423ec180
namespace f4m_1423ec180 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1423ec180(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_1423ec180(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_1423ec180

// @f4 0x1423ec7f0
namespace f4m_1423ec7f0 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	Member18_Object k18;
};

void FUN_1421236f0(void*);

Object* FUN_1423ec7f0(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	FUN_1421236f0(&apThis->k18);
	return apThis;
}
}   // namespace f4m_1423ec7f0

// @f4 0x1423ec8a0
namespace f4m_1423ec8a0 {
class DispatchInterface1423ec8a0_47 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1423ec8a0_57 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1423ec8a0_37 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t DAT_146577eb0;

void FUN_1423ec8a0(uint64_t arg1)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value101 == 0)) {
        const uint8_t value211 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
        if (!(value211 == 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 0;
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value101 + 0x18);
            const uint32_t atomicValue391 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>((value311 & 0xfffffffffffffffcULL) + 0x8)->fetch_sub(1) - 1);
            if (!(atomicValue391 != 0)) {
                const uint64_t value451 = DAT_146577eb0;
                const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value451);
                reinterpret_cast<DispatchInterface1423ec8a0_37*>(value451)->Invoke((value311 & 0xfffffffffffffffcULL));
            }
            const uint64_t value581 = DAT_146577eb0;
            const uint64_t value651 = *reinterpret_cast<const uint64_t*>(value101);
            const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value581);
            reinterpret_cast<DispatchInterface1423ec8a0_47*>(value581)->Invoke(value651);
            const uint64_t value741 = DAT_146577eb0;
            const uint64_t value841 = *reinterpret_cast<const uint64_t*>(value741);
            reinterpret_cast<DispatchInterface1423ec8a0_57*>(value741)->Invoke(value101);
        }
        *reinterpret_cast<uint64_t*>(arg1) = 0;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 0;
}
}   // namespace f4m_1423ec8a0

// @f4 0x1423ec960
namespace f4m_1423ec960 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct FormatEntry;

struct Object
{
    uint8_t pad0[0x10];
    void* m10;
    Object4* m18;
    void* m20;
    uint8_t pad28[0x18];
    void* m40;
    void* m48;
    unsigned __int64 m50;
    uint8_t pad58[0x78];
    uint8_t md0;
    void FUN_1423ec960();
};

struct Object2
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

struct Object3
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object5
{
    int m0;
};

struct FormatEntry
{
    uint8_t pad0[0x10];
    void* m10;
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142f0f7d0[];
void* FUN_142284ab0(void*);
bool FUN_1423e7e20(void*, int);
void FUN_14227a850(void*, void*);
void FUN_14226ea00(void*);
void FUN_14226e9b0(void*);
void FUN_142277090(void*);
void FUN_14210ecb0(void*);
void FUN_14210ead0(void*);

void Object::FUN_1423ec960()
{
    ((void**)this)[0] = (void*)DAT_142f0f7d0;
    void* highlighter;
    auto t2 = this->m18->m10;
    highlighter = FUN_142284ab0(t2);
    Object5* __restrict entry = (Object5*)((uint8_t*)this + 0xd0);
    for (unsigned __int64 i = 10; 0 != i; i--)
    {
        FUN_1423e7e20(highlighter, entry->m0);
        entry = (Object5*)((uint8_t*)entry + 4);
    }
    FUN_14227a850((uint8_t*)this + 0x28, this->m20);
    FormatEntry* pFormats = (FormatEntry*)this->m48;
    unsigned __int64 count = this->m50;
    FormatEntry* pEntry = &pFormats[count - 1];
    if (0 != count)
    {
        do
        {
            Object3* node = (Object3*)pEntry->m10;
            if (0 != node)
            {
                if (--node->m8 == 0)
                {
                    FUN_14226ea00(node);
                    DAT_146577eb0->vf12(node);
                }
            }
            pEntry--;
            count--;
        } while (count);
    }
    DAT_146577eb0->vf12(this->m48);
    Object3* para = (Object3*)this->m40;
    if (para != 0)
    {
        if (--para->m8 == 0)
        {
            FUN_14226e9b0(para);
            DAT_146577eb0->vf12(para);
        }
    }
    auto t1 = (uint8_t*)this;
    FUN_142277090(t1 + 0x28);
    if (this->m20 != 0)
    {
        FUN_14210ecb0(this->m20);
    }
    Object3* fmt = (Object3*)this->m10;
    if (fmt != 0)
    {
        if (--fmt->m8 == 0)
        {
            FUN_14226ea00(fmt);
            DAT_146577eb0->vf12(fmt);
        }
    }
    FUN_14210ead0(this);
}
}   // namespace f4m_1423ec960

// @f4 0x1423ecac0
namespace f4m_1423ecac0 {
struct Object;

struct Member30_Object
{
	char data[0x8];
};

struct Object
{
	char* p0;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	Member30_Object k30;
};

extern char DAT_142f0f800[];
extern char DAT_142f0f790[];
void FUN_1423ec8a0(void*);
void FUN_14210ec90(unsigned __int64);
void FUN_14210ead0(Object*);

void FUN_1423ecac0(Object* apThis)
{
	apThis->p0 = DAT_142f0f800;
	FUN_1423ec8a0(&apThis->k30);
	unsigned __int64 v0 = apThis->u28;
	if (v0)
	{
	FUN_14210ec90(v0);
	}
	unsigned __int64 v1 = apThis->u20;
	if (v1)
	{
	FUN_14210ec90(v1);
	}
	unsigned __int64 v2 = apThis->u18;
	if (v2)
	{
	FUN_14210ec90(v2);
	}
	unsigned __int64 v3 = apThis->u10;
	if (v3)
	{
	FUN_14210ec90(v3);
	}
	apThis->p0 = DAT_142f0f790;
	FUN_14210ead0(apThis);
}
}   // namespace f4m_1423ecac0

// @f4 0x1423ecb40
namespace f4m_1423ecb40 {
extern "C" void* DAT_146577eb0;

struct RefCounted_1423ecb40 {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t refAndFlags;
};

struct RefBlock_1423ecb40 {
    uint32_t unk00;
    uint32_t unk04;
    volatile long refCount;
};

extern "C" void FUN_1423ecb40(RefCounted_1423ecb40* self)
{
    RefBlock_1423ecb40* ref = reinterpret_cast<RefBlock_1423ecb40*>(self->refAndFlags & 0xFFFFFFFFFFFFFFFCULL);
    if (_InterlockedDecrement(&ref->refCount) == 0) {
        void** vtable = *reinterpret_cast<void***>(DAT_146577eb0);
        typedef void (*ReleaseFunc)(void*);
        ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtable[0x60 / 8]);
        release(DAT_146577eb0);
    }
    void** vtable = *reinterpret_cast<void***>(DAT_146577eb0);
    typedef void (*ReleaseFunc)(void*, void*);
    ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtable[0x60 / 8]);
    release(DAT_146577eb0, self->unk00);
}
}   // namespace f4m_1423ecb40

// @f4 0x1423ecb80
namespace f4m_1423ecb80 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void Report(void *owner, void *argument, unsigned int *code);
};

extern "C" AllocatorStub *DAT_146577eb0;

// src: reasoned name - reports one object to the global allocator with a fixed diagnostic code.
void ReportWithCode(void *object, void *argument)
{
    unsigned int code = 0x145;
    DAT_146577eb0->Report(argument, object, &code);
}
}   // namespace f4m_1423ecb80

// @f4 0x1423ecbb0
namespace f4m_1423ecbb0 {
class DispatchInterface1423ecbb0_54 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1423ecbb0_64 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1423ecbb0_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t DAT_146577eb0;

uint64_t FUN_1423ecbb0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value151 == arg2)) {
        if (!(value151 == 0)) {
            const uint8_t value341 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
            if (!(value341 == 0)) {
                *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 0;
                const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value151 + 0x18);
                const uint32_t atomicValue521 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>((value441 & 0xfffffffffffffffcULL) + 0x8)->fetch_sub(1) - 1);
                if (!(atomicValue521 != 0)) {
                    const uint64_t value581 = DAT_146577eb0;
                    const uint64_t value651 = *reinterpret_cast<const uint64_t*>(value581);
                    reinterpret_cast<DispatchInterface1423ecbb0_44*>(value581)->Invoke((value441 & 0xfffffffffffffffcULL));
                }
                const uint64_t value711 = DAT_146577eb0;
                const uint64_t value781 = *reinterpret_cast<const uint64_t*>(value151);
                const uint64_t value811 = *reinterpret_cast<const uint64_t*>(value711);
                reinterpret_cast<DispatchInterface1423ecbb0_54*>(value711)->Invoke(value781);
                const uint64_t value871 = DAT_146577eb0;
                const uint64_t value971 = *reinterpret_cast<const uint64_t*>(value871);
                reinterpret_cast<DispatchInterface1423ecbb0_64*>(value871)->Invoke(value151);
            }
        }
        *reinterpret_cast<uint64_t*>(arg1) = arg2;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(arg2 != 0);
    return arg1;
}
}   // namespace f4m_1423ecbb0

// @f4 0x1423ecc40
namespace f4m_1423ecc40 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1423ecc40(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_1423ecc40(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1423ecc40

// @f4 0x1423ecc80
namespace f4m_1423ecc80 {
struct Object;
void FUN_14210ebf0(Object* object);
void FUN_14210ec90(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1423ecc80(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_1423ecc80(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1423ecc80

// @f4 0x1423ecea0
namespace f4m_1423ecea0 {
struct ScaleformHeap {
    const void* const* dispatch;

    void Free(void* memory)
    {
        enum { FreeSlot = 12 };
        typedef void (*FreeFunction)(ScaleformHeap*, void*);
        reinterpret_cast<FreeFunction>(dispatch[FreeSlot])(this, memory);
    }
};

extern ScaleformHeap* DAT_146577eb0;

namespace Scaleform {
struct RefCountImplCore {
    RefCountImplCore* FUN_1423ecea0(unsigned deleteFlags);
};
}

void FUN_14210ead0(Scaleform::RefCountImplCore* object);

Scaleform::RefCountImplCore* Scaleform::RefCountImplCore::FUN_1423ecea0(unsigned deleteFlags)
{
    FUN_14210ead0(this);
    if (deleteFlags & 1)
        DAT_146577eb0->Free(this);
    return this;
}
}   // namespace f4m_1423ecea0

// @f4 0x1423ecee0
namespace f4m_1423ecee0 {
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

void* FUN_1423ecee0(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423ecee0

// @f4 0x1423ecf20
namespace f4m_1423ecf20 {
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
void FUN_1423ec960(void* apThis);

void* FUN_1423ecf20(void* apThis, unsigned int auiFlags)
{
	FUN_1423ec960(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423ecf20

// @f4 0x1423ecf60
namespace f4m_1423ecf60 {
// The engine's global memory heap. Only the slot this code calls is known; the others keep placeholder names.
struct MemoryHeap {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Free(void* block);
};

extern MemoryHeap* DAT_146577eb0;

void FUN_14210ead0(void* object);

// Deleting destructor: destroys the object, then returns its memory to the global heap when bit 0 of flags is set.
void* FUN_1423ecf60(void* object, uint32_t flags) {
    FUN_14210ead0(object);
    if (flags & 1) {
        DAT_146577eb0->Free(object);
    }
    return object;
}
}   // namespace f4m_1423ecf60

// @f4 0x1423ecfa0
namespace f4m_1423ecfa0 {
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
void FUN_1423ecac0(void* apThis);

void* FUN_1423ecfa0(void* apThis, unsigned int auiFlags)
{
	FUN_1423ecac0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423ecfa0

// @f4 0x1423ecfe0
namespace f4m_1423ecfe0 {
extern "C" void FUN_14210ead0(void* self);
extern "C" void* DAT_146577eb0;
extern "C" void* DAT_142f0f790;

struct Cls_1423281a0 {
    void* vtable;
};

extern "C" Cls_1423281a0* FUN_1423ecfe0(Cls_1423281a0* self, uint32_t flags)
{
    self->vtable = &DAT_142f0f790;
    FUN_14210ead0(self);
    if (flags & 1) {
        void* mgr = DAT_146577eb0;
        void** vt = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFn)(void*, void*);
        FreeFn fn = reinterpret_cast<FreeFn>(vt[0x60 / 8]);
        fn(mgr, self);
    }
    return self;
}
}   // namespace f4m_1423ecfe0
