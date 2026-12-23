// src/f4staging/f4blk_142300000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1423082b0
namespace f4m_1423082b0 {
// 81 B: conditional virtual dispatch on a global object (slot 12), a side-effect
// call, then a second dispatch gated on the flag's low bit; returns self.
struct G {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12(void* arg);
};

struct T {
    unsigned char pad[0x28];
    void* field28;
};

extern G* DAT_146577eb0;
extern void FUN_14210eae0(T* self);

// src: reasoned name (deregister/reset with optional re-dispatch)
void* FUN_1423082b0(T* self, int flag)
{
    if (self->field28 != 0)
        DAT_146577eb0->v12(self->field28);
    FUN_14210eae0(self);
    if ((flag & 1) != 0)
        DAT_146577eb0->v12(self);
    return self;
}
}   // namespace f4m_1423082b0

// @f4 0x142308310
namespace f4m_142308310 {
// 81 B: conditional virtual dispatch on a global object (slot 12), a side-effect
// call, then a second dispatch gated on the flag's low bit; returns self.
struct G {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12(void* arg);
};

struct T {
    unsigned char pad[0x28];
    void* field28;
};

extern G* DAT_146577eb0;
extern void FUN_14210eae0(T* self);

// src: reasoned name (deregister/reset with optional re-dispatch)
void* FUN_142308310(T* self, int flag)
{
    if (self->field28 != 0)
        DAT_146577eb0->v12(self->field28);
    FUN_14210eae0(self);
    if ((flag & 1) != 0)
        DAT_146577eb0->v12(self);
    return self;
}
}   // namespace f4m_142308310

// @f4 0x142308370
namespace f4m_142308370 {
uint64_t FUN_140003110(uint64_t);
uint64_t FUN_14210ec90(uint64_t);

uint64_t FUN_142308370(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value131 == 0)) {
        FUN_14210ec90(value131);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        FUN_140003110(arg1);
    }
    return arg1;
}
}   // namespace f4m_142308370

// @f4 0x1423083b0
namespace f4m_1423083b0 {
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

void* FUN_1423083b0(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423083b0

// @f4 0x1423083f0
namespace f4m_1423083f0 {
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

void* FUN_1423083f0(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423083f0

// @f4 0x142308430
namespace f4m_142308430 {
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

void* FUN_142308430(void* apThis, unsigned int auiFlags)
{
	FUN_14210eae0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142308430

// @f4 0x142308470
namespace f4m_142308470 {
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

void* FUN_142308470(void* apThis, unsigned int auiFlags)
{
	FUN_14210eae0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142308470

// @f4 0x1423084b0
namespace f4m_1423084b0 {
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

void* FUN_1423084b0(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423084b0

// @f4 0x1423084f0
namespace f4m_1423084f0 {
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

void* FUN_1423084f0(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423084f0

// @f4 0x142308530
namespace f4m_142308530 {
struct Object;
class Type_146577eb0;

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char* p0;
	char pad08[0x20];
	Member28_Object k28;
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

extern char DAT_142ee9950[];
extern Type_146577eb0* DAT_146577eb0;
void FUN_142423d50(void*);
void FUN_14210ead0(Object*);

Object* FUN_142308530(Object* apThis, unsigned int auiArg1)
{
	apThis->p0 = DAT_142ee9950;
	FUN_142423d50(&apThis->k28);
	FUN_14210ead0(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	DAT_146577eb0->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_142308530

// @f4 0x142308580
namespace f4m_142308580 {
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
void FUN_1423077e0(void* apThis);

void* FUN_142308580(void* apThis, unsigned int auiFlags)
{
	FUN_1423077e0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142308580

// @f4 0x1423085c0
namespace f4m_1423085c0 {
// The class's vtable as it stands while its own members are torn down.
// src: reasoned name
extern "C" unsigned char DAT_142ee9950[];

// Refcount releases of the two handle members, the destructor of the sub-object
// at +0x28, and the base-class destructor.  src: reasoned name
extern "C" void FUN_14210ecb0(void* p);
extern "C" void FUN_14210ec90(void* p);
extern "C" void FUN_142423d50(void* p);
extern "C" void FUN_14210ead0(void* p);

// The engine heap that frees the object.  src: reasoned name
typedef struct
{
    void* slot[0x60 / 8];
    void (*Free)(void* self, void* p);
} HeapVtbl;

typedef struct
{
    HeapVtbl* vtbl;   // 0x00
} Heap;

extern "C" Heap* DAT_146577eb0;

// The object being destroyed: a vtable, three handle members and a sub-object.
// src: reasoned name
typedef struct
{
    void* vtbl;        // 0x00
    char pad08[0x20];  // 0x08
    void* sub28;       // 0x28
    char pad30[8];     // 0x30
    void* handle38;    // 0x38
    void* handle40;    // 0x40
} DestroyedObject;

// Tears the object down, returns it and frees it through the heap when the low
// flag bit is set.  src: reasoned name
void* Destroy(DestroyedObject* self, unsigned int flags)
{
    if (self->handle40)
        FUN_14210ecb0(self->handle40);
    if (self->handle38)
        FUN_14210ec90(self->handle38);
    self->vtbl = DAT_142ee9950;
    FUN_142423d50(&self->sub28);
    FUN_14210ead0(self);
    if (flags & 1)
        DAT_146577eb0->vtbl->Free(DAT_146577eb0, self);
    return self;
}
}   // namespace f4m_1423085c0

// @f4 0x142308630
namespace f4m_142308630 {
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
void FUN_1423079b0(void* apThis);

void* FUN_142308630(void* apThis, unsigned int auiFlags)
{
	FUN_1423079b0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142308630

// @f4 0x142308670
namespace f4m_142308670 {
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
void FUN_142307a20(void* apThis);

void* FUN_142308670(void* apThis, unsigned int auiFlags)
{
	FUN_142307a20(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142308670

// @f4 0x1423086b0
namespace f4m_1423086b0 {
struct Object;
class Type1_28;
class Type_146577eb0;

struct Object
{
	char* p0;
	char pad08[0x10];
	unsigned __int64 u18;
	char pad20[0x8];
	Type1_28* p28;
	unsigned __int64 u30;
};

class Type1_28
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(unsigned __int64);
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

extern char DAT_142ee9d58[];
extern char DAT_142eafc20[];
extern Type_146577eb0* DAT_146577eb0;
void FUN_14210ec90(unsigned __int64);

Object* FUN_1423086b0(Object* apThis, unsigned int auiArg1)
{
	apThis->p0 = DAT_142ee9d58;
	Type1_28* v0 = apThis->p28;
	if (v0)
	{
	unsigned __int64 v1 = apThis->u30;
	v0->V2(apThis->u30);
	}
	unsigned __int64 v2 = apThis->u18;
	if (v2)
	{
	FUN_14210ec90(v2);
	}
	apThis->p0 = DAT_142eafc20;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	DAT_146577eb0->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_1423086b0

// @f4 0x142308720
namespace f4m_142308720 {
struct Allocator_142308720;

struct Holder_142308720 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
};

struct RefCountedBlock_142308720 {
    void* unk00;
    long refCount;
};

struct Allocator_142308720Vtbl_142308720 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(Allocator_142308720* self, void* memory);
};

struct Allocator_142308720 {
    Allocator_142308720Vtbl_142308720* vtbl;
};

extern Allocator_142308720* DAT_146577eb0;

void FUN_14210ec90(void* block);
void FUN_14210ead0(Holder_142308720* holder);

Holder_142308720* FUN_142308720(Holder_142308720* holder, uint32_t freeSelf)
{
    RefCountedBlock_142308720* block =
        (RefCountedBlock_142308720*)(holder->unk18 & 0xfffffffffffffffcULL);

    if (_InterlockedDecrement(&block->refCount) == 0)
        DAT_146577eb0->vtbl->unk60(DAT_146577eb0, block);

    if (holder->unk10 != 0)
        FUN_14210ec90(holder->unk10);

    FUN_14210ead0(holder);

    if (freeSelf & 1)
        DAT_146577eb0->vtbl->unk60(DAT_146577eb0, holder);

    return holder;
}
}   // namespace f4m_142308720

// @f4 0x142308790
namespace f4m_142308790 {
void FUN_140003110(void *object);

extern void *DAT_142eca020;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_142308790(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142eca020;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_142308790

// @f4 0x1423087c0
namespace f4m_1423087c0 {
extern void* DAT_142ee9a18[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_1423087c0(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142ee9a18;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1423087c0

// @f4 0x1423087f0
namespace f4m_1423087f0 {
extern void* DAT_142ee9a18[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_1423087f0(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142ee9a18;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1423087f0

// @f4 0x142308ea0
namespace f4m_142308ea0 {
uint64_t FUN_1423055c0(uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t FUN_142308ea0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg2);
    localState1.value2 = arg3;
    localState1.value1 = arg2;
    const uint64_t callResult1 = FUN_1423055c0(arg1, arg1, reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(value1));
    return callResult1;
}
}   // namespace f4m_142308ea0

// @f4 0x142308ed0
namespace f4m_142308ed0 {
namespace Scaleform
{
namespace GFx
{
namespace FontData
{
struct KerningPair
{
    unsigned short Char0;
    unsigned short Char1;
};
} // namespace FontData
} // namespace GFx
} // namespace Scaleform

typedef Scaleform::GFx::FontData::KerningPair KerningPair;

struct NodeRef
{
    const KerningPair* pKey;
    const float* pValue;
};

struct HashSetType
{
    void FUN_142305760(void* owner, const NodeRef& e, unsigned __int64 hash);
};

struct HashType
{
    HashSetType mHash;
};

void FUN_142308ed0(HashType* self, const KerningPair& key, const float& value)
{
    NodeRef e = {&key, &value};
    unsigned __int64 hash = 0x1505;
    unsigned __int64 size = sizeof(KerningPair);
    while (size--)
        hash = hash * 0x1003F + ((const unsigned char*)&key)[size];
    self->mHash.FUN_142305760(self, e, hash);
}
}   // namespace f4m_142308ed0

// @f4 0x142308f20
namespace f4m_142308f20 {
extern void FUN_14210ebf0(void* value);

void FUN_142308f20(void*, void* value)
{
    FUN_14210ebf0(value);
}
}   // namespace f4m_142308f20

// @f4 0x142308f30
namespace f4m_142308f30 {
uint64_t FUN_142305030(uint64_t, uint64_t, uint64_t);
uint64_t FUN_142128e20(uint64_t);
uint64_t FUN_1421281b0(uint64_t);

struct ObservedLayout3 {
    uint32_t field0;
    uint8_t unknown4[4];
    uint64_t field8;
};

uint64_t FUN_142308f30(uint64_t arg1, uint64_t arg2, const ObservedLayout3* typed3)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState2 localState2;
    localState1.value1 = 0;
    localState1.value2 = static_cast<uint64_t>(0);
    const uint32_t value351 = typed3->field0;
    if (!(value351 != 0)) {
        const uint64_t value401 = typed3->field8;
        if (!(value401 == 0)) {
            FUN_1421281b0(value401);
            const uint32_t value541 = localState1.value1;
            if (!(value541 != 0)) {
                const uint64_t value611 = localState1.value2;
                if (!(value611 == 0)) {
                    FUN_142128e20(value611);
                }
            }
        }
    }
    const uint32_t value761 = typed3->field0;
    localState1.value1 = value761;
    const uint64_t value911 = typed3->field8;
    localState1.value2 = value911;
    localState2.value1 = arg2;
    localState2.value2 = reinterpret_cast<uintptr_t>(&localState1);
    const uint64_t callResult1181 = FUN_142305030(arg1 + 0x38, arg1 + 0x38, reinterpret_cast<uintptr_t>(&localState2));
    const uint32_t value1231 = localState1.value1;
    if (value1231 != 0) {
        return callResult1181;
    } else {
        const uint64_t value1301 = localState1.value2;
        if (value1301 == 0) {
            return callResult1181;
        } else {
            const uint64_t callResult1401 = FUN_142128e20(value1301);
            return callResult1401;
        }
    }
}
}   // namespace f4m_142308f30

// @f4 0x142308fe0
namespace f4m_142308fe0 {
uint64_t FUN_142305030(uint64_t, uint64_t, uint64_t);
uint64_t FUN_142128e20(uint64_t);
uint64_t FUN_1421281b0(uint64_t);

uint64_t FUN_142308fe0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState2 localState2;
    localState1.value1 = 0;
    localState1.value2 = arg3;
    if (!(arg3 == 0)) {
        FUN_1421281b0(arg3);
    }
    localState2.value1 = arg2;
    localState2.value2 = reinterpret_cast<uintptr_t>(&localState1);
    const uint64_t callResult691 = FUN_142305030(arg1 + 0x38, arg1 + 0x38, reinterpret_cast<uintptr_t>(&localState2));
    const uint32_t value741 = localState1.value1;
    if (value741 != 0) {
        return callResult691;
    } else {
        const uint64_t value811 = localState1.value2;
        if (value811 == 0) {
            return callResult691;
        } else {
            const uint64_t callResult911 = FUN_142128e20(value811);
            return callResult911;
        }
    }
}
}   // namespace f4m_142308fe0
