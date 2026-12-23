// src/f4staging/f4blk_1422f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422fe140
namespace f4m_1422fe140 {
void FUN_1421236f0(void* member); // constructor

// A four-byte colour.
struct Color_1422fe140
{
    uint8_t r, g, b, a;
};

struct Object_1422fe140
{
    Object_1422fe140* FUN_1422fe140(); // constructor

    void*           unk00; // 0x00
    void*           unk08; // 0x08
    void*           unk10; // 0x10
    uint8_t         member[8]; // 0x18
    Color_1422fe140 color; // 0x20
};

Object_1422fe140* Object_1422fe140::FUN_1422fe140()
{
    unk00 = NULL;
    unk08 = NULL;
    unk10 = NULL;
    FUN_1421236f0(member);
    Color_1422fe140 c;
    c.g = 0xff;
    c.b = 0xff;
    c.r = 0;
    c.a = 0xff;
    color = c;
    return this;
}
}   // namespace f4m_1422fe140

// @f4 0x1422fe250
namespace f4m_1422fe250 {
struct Obj;
void FUN_14210ecb0(Obj*);
struct Elem { Obj* p; void* extra; ~Elem() { if (p) FUN_14210ecb0(p); } };
struct Alloc {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void*);
};
extern Alloc* DAT_146577eb0;
inline void DestructArray(Elem* p, unsigned __int64 count) {
    Elem* e = p + count - 1;
    while (count) { e->~Elem(); --e; --count; }
}
struct ArrayData {
    Elem* data; unsigned __int64 size;
    void FUN_1422fe250();
};
void ArrayData::FUN_1422fe250() {
    DestructArray(data, size);
    DAT_146577eb0->Free(data);
}
}   // namespace f4m_1422fe250

// @f4 0x1422fe330
namespace f4m_1422fe330 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    uint8_t unknown018[0x400];
    void* unknown418;
};

struct Manager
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
    virtual void unknown060(void* current);
};

extern Manager* DAT_146577eb0;

void FUN_1422fe330(Object* object)
{
    void* current = object->unknown418;
    void* head = &object->unknown018;
    if (current != head)
    {
        DAT_146577eb0->unknown060(current);
        object->unknown418 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown418 = head;
        object->unknown008 = 0;
    }
}
}   // namespace f4m_1422fe330

// @f4 0x1422fe390
namespace f4m_1422fe390 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    uint8_t unknown018[0x100];
    void* unknown118;
};

struct Manager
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
    virtual void unknown060(void* current);
};

extern Manager* DAT_146577eb0;

void FUN_1422fe390(Object* object)
{
    void* current = object->unknown118;
    void* head = object->unknown018;
    if (current != head)
    {
        DAT_146577eb0->unknown060(current);
        object->unknown118 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown118 = head;
        object->unknown008 = 0;
    }
}
}   // namespace f4m_1422fe390

// @f4 0x1422fe3f0
namespace f4m_1422fe3f0 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    uint8_t unknown018[0x100];
    void* unknown118;
};

struct Manager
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
    virtual void unknown060(void* current);
};

extern Manager* DAT_146577eb0;

void FUN_1422fe3f0(Object* object)
{
    void* current = object->unknown118;
    void* head = object->unknown018;
    if (current != head)
    {
        DAT_146577eb0->unknown060(current);
        object->unknown118 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown118 = head;
        object->unknown008 = 0;
    }
}
}   // namespace f4m_1422fe3f0

// @f4 0x1422fe450
namespace f4m_1422fe450 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    uint8_t unknown018[0x100];
    void* unknown118;
};

struct Manager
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
    virtual void unknown060(void* current);
};

extern Manager* DAT_146577eb0;

void FUN_1422fe450(Object* object)
{
    void* current = object->unknown118;
    void* head = object->unknown018;
    if (current != head)
    {
        DAT_146577eb0->unknown060(current);
        object->unknown118 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown118 = head;
        object->unknown008 = 0;
    }
}
}   // namespace f4m_1422fe450

// @f4 0x1422fe5e0
namespace f4m_1422fe5e0 {
extern "C" void FUN_14210eae0(void* self);
extern "C" void FUN_1423e93c0(void* self);
extern "C" void FUN_142128e20(void* self);
extern "C" void FUN_1421e3ef0(void* self);
extern "C" void* DAT_146577eb0;
extern "C" uint8_t DAT_142ee9210[];
extern "C" uint8_t DAT_142ee94c0[];

struct Cls_1422fe5e0 {
    void* unk00;
    uint8_t unk08[0x10];
    void* unk18;
    uint8_t unk20[0x70];
    void* unk90;
    uint8_t unk98[0x28];
    uint8_t unk_c0[0x60];
    uint8_t unk120[0x50];
    void* unk170;
};

extern "C" void FUN_1422fe5e0(Cls_1422fe5e0* self)
{
    void* rdi = self->unk170;
    void* rax = DAT_142ee9210;
    self->unk00 = rax;
    rax = DAT_142ee94c0;
    self->unk18 = rax;
    if (rdi != nullptr) {
        void* rcx = DAT_146577eb0;
        void* rdx = *reinterpret_cast<void**>(rdi);
        void** vtbl = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(rcx, rdx);
        rcx = DAT_146577eb0;
        vtbl = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(rcx, rdi);
    }
    FUN_14210eae0(&self->unk120);
    FUN_1423e93c0(&self->unk_c0);
    void* p = self->unk90;
    if (p != nullptr) {
        FUN_142128e20(p);
    }
    FUN_1421e3ef0(self);
}
}   // namespace f4m_1422fe5e0

// @f4 0x1422fe670
namespace f4m_1422fe670 {
extern "C" void FUN_1422fefd0(void* self);
extern "C" void* DAT_146577eb0;
extern "C" void* DAT_142eafc20;

struct Cls_1422fe670 {
    void* vtable;
    uint8_t unk08[0x48];
    void* ptr50;
};

extern "C" void FUN_1422fe670(Cls_1422fe670* self)
{
    FUN_1422fefd0(reinterpret_cast<uint8_t*>(self) + 0x50);
    void* obj = DAT_146577eb0;
    void* arg = self->ptr50;
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xC])(obj, arg);
    self->vtable = &DAT_142eafc20;
}
}   // namespace f4m_1422fe670

// @f4 0x1422fe6b0
namespace f4m_1422fe6b0 {
class ResourceReleaser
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
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Release(void* resource);  // slot 12
};

struct PooledResourceHandle {
    void* resource;
    uint8_t unknown08[0x10];
    uint32_t external;
    uint32_t unknown1c;
    void* ownedData;
};

extern ResourceReleaser* DAT_146577eb0;
void FUN_142128e20(void* data);

// src: reasoned name (frees owned data unless it is external, then hands the resource back to the releaser)
void ReleasePooledResource(PooledResourceHandle* handle)
{
    if (!handle->external && handle->ownedData)
        FUN_142128e20(handle->ownedData);
    DAT_146577eb0->Release(handle->resource);
}
}   // namespace f4m_1422fe6b0

// @f4 0x1422fe6f0
namespace f4m_1422fe6f0 {
class Type_146577eb0;
struct Object;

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
	virtual void V12(unsigned __int64);
};

struct Object
{
	unsigned __int64 u0;
};

extern Type_146577eb0* DAT_146577eb0;
void FUN_1422fefd0();

void FUN_1422fe6f0(Object* apThis)
{
	FUN_1422fefd0();
	DAT_146577eb0->V12(apThis->u0);
}
}   // namespace f4m_1422fe6f0

// @f4 0x1422fe720
namespace f4m_1422fe720 {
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

Holder* FUN_1422fe720(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_1422fe720

// @f4 0x1422fe770
namespace f4m_1422fe770 {
extern "C" void FUN_1421281b0(void* p);
extern "C" void FUN_142128e20(void* p);

struct Cls_1422fe770 {
    uint32_t unk00;
    uint32_t pad04;
    void* ptr08;
};

extern "C" Cls_1422fe770* FUN_1422fe770(Cls_1422fe770* self, Cls_1422fe770* other)
{
    if (other->unk00 == 0 && other->ptr08 != nullptr) {
        FUN_1421281b0(other->ptr08);
    }
    if (self->unk00 == 0 && self->ptr08 != nullptr) {
        FUN_142128e20(self->ptr08);
    }
    self->unk00 = other->unk00;
    self->ptr08 = other->ptr08;
    return self;
}
}   // namespace f4m_1422fe770

// @f4 0x1422fe890
namespace f4m_1422fe890 {
extern "C" void FUN_14210ecb0(void* ptr);
extern "C" void FUN_140003110(void* ptr);

struct Cls_142075910 {
    void* unk00;
};

extern "C" Cls_142075910* FUN_1422fe890(Cls_142075910* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        FUN_14210ecb0(self->unk00);
    }
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1422fe890

// @f4 0x1422fe8d0
namespace f4m_1422fe8d0 {
extern "C" void* DAT_146577eb0;

typedef void (*FUN_VTABLE_FUNC_142075370)(void*, void*);

struct FUN_142075370_Struct
{
    void* unk00;
};

extern "C" FUN_142075370_Struct* FUN_1422fe8d0(FUN_142075370_Struct* self, uint32_t flags)
{
    void* mgr = DAT_146577eb0;
    FUN_VTABLE_FUNC_142075370 func = reinterpret_cast<FUN_VTABLE_FUNC_142075370>(
        reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr))[0xc]);
    func(mgr, self->unk00);

    if ((flags & 1) != 0) {
        void* mgr2 = DAT_146577eb0;
        FUN_VTABLE_FUNC_142075370 func2 = reinterpret_cast<FUN_VTABLE_FUNC_142075370>(
            reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr2))[0xc]);
        func2(mgr2, self);
    }

    return self;
}
}   // namespace f4m_1422fe8d0

// @f4 0x1422fe920
namespace f4m_1422fe920 {
// The allocator; slot 12 frees an object.
struct Allocator1422fe920 {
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
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* object);
};
extern Allocator1422fe920* DAT_146577eb0;

struct Object1422fe920 {
    Object1422fe920* FUN_1422fe920(uint32_t flags);
};
// The object's destructor.
void FUN_1422fe5e0(Object1422fe920* object);

// Scalar deleting destructor: destroy, then free through the allocator when asked.
Object1422fe920* Object1422fe920::FUN_1422fe920(uint32_t flags)
{
    FUN_1422fe5e0(this);
    if (flags & 1)
    {
        DAT_146577eb0->Free(this);
    }
    return this;
}
}   // namespace f4m_1422fe920

// @f4 0x1422fe960
namespace f4m_1422fe960 {
extern "C" void FUN_1422fefd0(void* self);
extern "C" void* DAT_146577eb0;
extern "C" void* DAT_142eafc20;

struct Cls_1422fe960 {
    void* vtable;
    uint8_t unk08[0x48];
    void* unk50;
};

extern "C" Cls_1422fe960* FUN_1422fe960(Cls_1422fe960* self, uint32_t flags)
{
    FUN_1422fefd0(&self->unk50);
    void* mgr = DAT_146577eb0;
    void* arg = self->unk50;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(mgr, arg);
    self->vtable = &DAT_142eafc20;
    if (flags & 1) {
        void* mgr2 = DAT_146577eb0;
        void** vtbl2 = *reinterpret_cast<void***>(mgr2);
        reinterpret_cast<void(*)(void*, void*)>(vtbl2[0xc])(mgr2, self);
    }
    return self;
}
}   // namespace f4m_1422fe960

// @f4 0x1422fe9d0
namespace f4m_1422fe9d0 {
extern "C" void FUN_142128e20(void* self);
extern "C" void* DAT_146577eb0;

struct Cls_1422fe9d0 {
    void* unk00;
    uint8_t unk08[0x10];
    uint32_t unk18;
    uint32_t unk1c;
    void* unk20;
};

extern "C" Cls_1422fe9d0* FUN_1422fe9d0(Cls_1422fe9d0* self, uint32_t flags)
{
    if (self->unk18 == 0) {
        void* p = self->unk20;
        if (p != nullptr) {
            FUN_142128e20(p);
        }
    }
    void* mgr = DAT_146577eb0;
    void* arg = self->unk00;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xC])(mgr, arg);
    if (flags & 1) {
        void* mgr2 = DAT_146577eb0;
        void** vtbl2 = *reinterpret_cast<void***>(mgr2);
        reinterpret_cast<void(*)(void*, void*)>(vtbl2[0xC])(mgr2, self);
    }
    return self;
}
}   // namespace f4m_1422fe9d0

// @f4 0x1422fecc0
namespace f4m_1422fecc0 {
// Creates a new entry on the array's own heap (through the global heap's auto-heap allocation), default-initialises
// it and appends it to the array; returns the entry, or null when the allocation fails.

struct AllocInfo
{
	uint32_t statID;  // 00
};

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
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void* AllocAutoHeap(const void* a_heapAddr, uint64_t a_size, const AllocInfo* a_info);
};

extern MemoryHeap* DAT_146577eb0;

struct Entry
{
	Entry() :
		unk00(0),
		unk08(0),
		unk10(0),
		unk18(0),
		unk20(0),
		unk38(0)
	{
	}

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint32_t unk18;  // 18
	uint32_t unk1C;  // 1C
	uint64_t unk20;  // 20
	uint32_t unk28;  // 28
	struct Scale
	{
		Scale() :
			unk00(0),
			unk04(0),
			value(1.0f)
		{
		}

		uint32_t unk00;  // 00
		uint32_t unk04;  // 04
		float value;     // 08
	};

	Scale scale;     // 2C
	uint16_t unk38;  // 38
	uint16_t unk3A;  // 3A
	uint32_t unk3C;  // 3C
};

struct EntryArray
{
	void FUN_142300ca0(const void* a_heapAddr, uint64_t a_newCapacity);  // reserve
	Entry* FUN_1422fecc0();

	void PushBack(Entry* const& a_value)
	{
		uint64_t oldSize = size;
		uint64_t newSize = oldSize + 1;
		if (newSize < oldSize) {
			if (newSize < (capacity >> 1))
				FUN_142300ca0(this, newSize);
		} else if (newSize > capacity) {
			FUN_142300ca0(this, newSize + (newSize >> 2));
		}
		size = newSize;
		new (&data[size - 1]) Entry*(a_value);
	}

	Entry** data;       // 00
	uint64_t size;      // 08
	uint64_t capacity;  // 10
};

Entry* EntryArray::FUN_1422fecc0()
{
	AllocInfo info = { 0x102 };
	Entry* entry = new (DAT_146577eb0->AllocAutoHeap(this, sizeof(Entry), &info)) Entry();
	if (entry)
		PushBack(entry);
	return entry;
}
}   // namespace f4m_1422fecc0

// @f4 0x1422feda0
namespace f4m_1422feda0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt178Mask2(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[376] |= 0x2;
    } else {
        fields[376] &= ~0x2;
    }
}
}   // namespace f4m_1422feda0

// @f4 0x1422fedc0
namespace f4m_1422fedc0 {
// Interface reached through the process-wide dispatcher stored in DAT_146577eb0.
// The vtable slot at 0x70 dispatches a message given two pointer arguments and
// an out parameter; src: reasoned from the executable's vtable layout.
struct MessageDispatcher {
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void dispatch(void* sender, void* data, int* outCode) = 0;
};

extern MessageDispatcher* DAT_146577eb0;

// State handed to the dispatcher: the first word carries the message code.
struct DispatchState {
    int code;
    int context;
    int flags;
};

void FUN_1422fedc0(void* sender, void* data)
{
    DispatchState state;
    state.code = 0x102;
    DAT_146577eb0->dispatch(sender, data, &state.code);
}
}   // namespace f4m_1422fedc0

// @f4 0x1422fedf0
namespace f4m_1422fedf0 {
struct Manager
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
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_1422fedf0(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_1422fedf0

// @f4 0x1422fee50
namespace f4m_1422fee50 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    uint8_t unknown018[0x400];
    void* unknown418;
};

struct Manager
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
    virtual void unknown060(void* current);
};

extern Manager* DAT_146577eb0;

void FUN_1422fee50(Object* object)
{
    void* current = object->unknown418;
    void* head = &object->unknown018;
    if (current != head)
    {
        DAT_146577eb0->unknown060(current);
        object->unknown418 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown418 = head;
        object->unknown008 = 0;
    }
}
}   // namespace f4m_1422fee50

// @f4 0x1422feeb0
namespace f4m_1422feeb0 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    uint8_t unknown018[0x100];
    void* unknown118;
};

struct Manager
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
    virtual void unknown060(void* current);
};

extern Manager* DAT_146577eb0;

void FUN_1422feeb0(Object* object)
{
    void* current = object->unknown118;
    void* head = object->unknown018;
    if (current != head)
    {
        DAT_146577eb0->unknown060(current);
        object->unknown118 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown118 = head;
        object->unknown008 = 0;
    }
}
}   // namespace f4m_1422feeb0

// @f4 0x1422fef10
namespace f4m_1422fef10 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    uint8_t unknown018[0x100];
    void* unknown118;
};

struct Manager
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
    virtual void unknown060(void* current);
};

extern Manager* DAT_146577eb0;

void FUN_1422fef10(Object* object)
{
    void* current = object->unknown118;
    void* head = object->unknown018;
    if (current != head)
    {
        DAT_146577eb0->unknown060(current);
        object->unknown118 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown118 = head;
        object->unknown008 = 0;
    }
}
}   // namespace f4m_1422fef10

// @f4 0x1422fef70
namespace f4m_1422fef70 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    uint8_t unknown018[0x100];
    void* unknown118;
};

struct Manager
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
    virtual void unknown060(void* current);
};

extern Manager* DAT_146577eb0;

void FUN_1422fef70(Object* object)
{
    void* current = object->unknown118;
    void* head = object->unknown018;
    if (current != head)
    {
        DAT_146577eb0->unknown060(current);
        object->unknown118 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown118 = head;
        object->unknown008 = 0;
    }
}
}   // namespace f4m_1422fef70

// @f4 0x1422fefd0
namespace f4m_1422fefd0 {
extern "C" void FUN_142128e20(void* self);
extern "C" void* DAT_146577eb0;

struct Cls_1422fefd0 {
    void** data;
    uint64_t size;
    uint64_t capacity;
};

struct Elem_1422fefd0 {
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint8_t unk1c[4];
    void* unk20;
};

extern "C" void FUN_1422fefd0(Cls_1422fefd0* self)
{
    uint64_t count = self->size;
    uint64_t i = 0;
    if (count != 0) {
        do {
            Elem_1422fefd0* elem = reinterpret_cast<Elem_1422fefd0*>(self->data[i]);
            if (elem != nullptr) {
                if (elem->unk18 == 0) {
                    void* p = elem->unk20;
                    if (p != nullptr) {
                        FUN_142128e20(p);
                    }
                }
                void* mgr = DAT_146577eb0;
                void** vtbl = *reinterpret_cast<void***>(mgr);
                reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(mgr, *reinterpret_cast<void**>(elem));
                void* mgr2 = DAT_146577eb0;
                void** vtbl2 = *reinterpret_cast<void***>(mgr2);
                reinterpret_cast<void(*)(void*, void*)>(vtbl2[0xc])(mgr2, elem);
            }
            ++i;
        } while (i < count);
    }
    if (self->size > 0 && (self->capacity & ~1ULL) > 0) {
        void* p = self->data;
        if (p != nullptr) {
            void* mgr = DAT_146577eb0;
            void** vtbl = *reinterpret_cast<void***>(mgr);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(mgr, p);
            self->data = nullptr;
        }
        self->capacity = 0;
    }
    self->size = 0;
}
}   // namespace f4m_1422fefd0
