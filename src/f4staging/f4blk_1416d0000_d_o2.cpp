// src/f4staging/f4blk_1416d0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x1416dd130
namespace f4m_1416dd130 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct StackObj20
{
    void* m0;
    int m8;
    int mc;
};

struct StackObj30
{
    void* m0;
    int m8;
    int mc;
    char m10[0x80];
};

extern "C" unsigned char DAT_14382a4c8[];
extern "C" void FUN_14175b850(void*);
extern "C" void FUN_1416dd5d0(void*);
extern "C" Object* FUN_141896670(void*, void*);
extern "C" __declspec(dllimport) int __stdcall DeleteFileW(void*);

int FUN_1416dd130()
{
    StackObj30 sb;
    StackObj20 wide;
    FUN_14175b850(&sb);
    FUN_1416dd5d0(&sb);
    Object* result3 = FUN_141896670(&wide, sb.m0);
    int result4 = DeleteFileW(result3->m0);
    wide.m8 = 0;
    int result5 = result4 == 0;
    if (wide.mc >= 0)
    {
        ((Object2*)DAT_14382a4c8)->vf4(wide.m0, (wide.mc & 0x3fffffff) + (wide.mc & 0x3fffffff));
    }
    wide.m0 = 0;
    wide.mc = (int32_t)0x80000000;
    sb.m8 = 0;
    if (sb.mc >= 0)
    {
        ((Object2*)DAT_14382a4c8)->vf4(sb.m0, sb.mc & 0x3fffffff);
    }
    return result5;
}
}   // namespace f4m_1416dd130

// @f4 0x1416dd1f0
namespace f4m_1416dd1f0 {
struct StackObj20
{
    void* m0;
    int m8;
    int mc;
};

struct StackObj30
{
    void* m0;
    int m8;
    int mc;
    char m10[0x80];
};

struct Object;
struct Object2;

struct Object
{
    void* m0;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_14382a4c8[];
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryW(void*, int);
void FUN_1416dd5d0(void*);
void FUN_14175b850(void*);
Object* FUN_141896670(void*, void*);

int FUN_1416dd1f0()
{
    StackObj30 tmp;
    StackObj20 tmp2;
    FUN_14175b850(&tmp);
    FUN_1416dd5d0(&tmp);
    Object* result3 = FUN_141896670(&tmp2, tmp.m0);
    int result4 = CreateDirectoryW(result3->m0, 0) == 0;
    tmp2.m8 = 0;
    if (tmp2.mc >= 0)
    {
        ((Object2*)DAT_14382a4c8)->vf4(tmp2.m0, (tmp2.mc & 0x3fffffff) + (tmp2.mc & 0x3fffffff));
    }
    tmp2.m0 = 0;
    tmp2.mc = 0x80000000;
    tmp.m8 = 0;
    if (tmp.mc >= 0)
    {
        ((Object2*)DAT_14382a4c8)->vf4(tmp.m0, tmp.mc & 0x3fffffff);
    }
    return result4;
}
}   // namespace f4m_1416dd1f0

// @f4 0x1416dd520
namespace f4m_1416dd520 {
extern "C" uint32_t DAT_145b02960;
extern const char DAT_142dc0df0;
extern "C" void* (*DAT_142c175d0)(uint32_t index);

struct ThreadContext_1416dd520 {
    uint8_t unk00[0x58];
    void* allocator;
};

struct AllocatorVtable_1416dd520 {
    void* unk00;
    void* (*unk08)(void* allocator, uint32_t size);
};

struct Allocator_1416dd520 {
    AllocatorVtable_1416dd520* vtable;
};

struct Win32Impl_1416dd520 {
    void* vtable;
    uint32_t status;
    uint8_t unk0c[4];
    void* owner;
    void* unk18;
    void* unk20;
    void* unk28;
};

void FUN_1414b0120(void* dest, const void* source);

void* FUN_1416dd520(void* owner, Win32Impl_1416dd520** out, const void* source1, const void* source2)
{
    ThreadContext_1416dd520* context = (ThreadContext_1416dd520*)DAT_142c175d0(DAT_145b02960);
    Allocator_1416dd520* allocator = (Allocator_1416dd520*)context->allocator;
    Win32Impl_1416dd520* impl = (Win32Impl_1416dd520*)allocator->vtable->unk08(allocator, 0x30);

    if (impl)
    {
        impl->status = 0xffff0001;
        impl->vtable = (void*)&DAT_142dc0df0;
        impl->owner = owner;
        FUN_1414b0120(&impl->unk18, source1);
        FUN_1414b0120(&impl->unk20, source2);
        impl->unk28 = 0;
        *out = impl;
    }
    else
    {
        *out = 0;
    }

    return out;
}
}   // namespace f4m_1416dd520

// @f4 0x1416dd5d0
namespace f4m_1416dd5d0 {
void FUN_14175ce90(void*, unsigned char, unsigned char, int);

void FUN_1416dd5d0(void* apArg1)
{
    FUN_14175ce90(apArg1, 0x2f, 0x5c, 1);
}
}   // namespace f4m_1416dd5d0

// @f4 0x1416dd5f0
namespace f4m_1416dd5f0 {
uint64_t FUN_1416dd5f0(uint32_t high, uint32_t low)
{
    return ((uint64_t)high << 32) + low;
}
}   // namespace f4m_1416dd5f0

// @f4 0x1416dd610
namespace f4m_1416dd610 {
uint64_t FUN_1416dd610(uint32_t high, uint32_t low)
{
    uint64_t value = ((uint64_t)high << 32) + 0xfe624e212ac18000ull + low;
    return value * 100;
}
}   // namespace f4m_1416dd610

// @f4 0x1416dd800
namespace f4m_1416dd800 {
extern uint8_t DAT_142dc0df0[];
extern void FUN_1414b0120(uint64_t, uint64_t);

uint64_t * FUN_1416dd800(uint64_t *argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  argument1[2] = argument2;
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142dc0df0);
  FUN_1414b0120((uint64_t)(argument1 + 3), (uint64_t)(argument3));
  FUN_1414b0120((uint64_t)(argument1 + 4), (uint64_t)(argument4));
  argument1[5] = 0;
  return argument1;
}
}   // namespace f4m_1416dd800

// @f4 0x1416dd860
namespace f4m_1416dd860 {
// src: PC_PDB_2019 0x1416dd860
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;


template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1416dd860
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = DAT_14382a4c8;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1416dd860
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = DAT_14382a4c8;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<wchar_t, hkContainerTempAllocator>::~hkArray();
}   // namespace f4m_1416dd860

// @f4 0x1416dd8e0
namespace f4m_1416dd8e0 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 DAT_14382a4c8;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_1416dd8e0(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &DAT_14382a4c8;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1416dd8e0

// @f4 0x1416dd940
namespace f4m_1416dd940 {
// src: PC_PDB_2019 0x1416dd940
class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerTempAllocator DAT_14382a4c8;

namespace hkUtf8
{
	class WideFromUtf8
	{
	public:
		void* m_data;
		int m_size;
		int m_capacityAndFlags;

		~WideFromUtf8();
	};
}

hkUtf8::WideFromUtf8::~WideFromUtf8()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = DAT_14382a4c8;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1416dd940

// @f4 0x1416dd9a0
namespace f4m_1416dd9a0 {
struct Object_1416dd9a0
{
    const void* vtable;      
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    void* handle;            
};

extern const char DAT_142dc0df0;
extern const char DAT_142c4a7c0;
extern void (*DAT_142c17570)(void* handle);

void FUN_1414b01c0(void* object);

void FUN_1416dd9a0(Object_1416dd9a0* object)
{
    object->vtable = &DAT_142dc0df0;

    void* handle = object->handle;
    if (handle != 0 && handle != INVALID_HANDLE_VALUE)
        DAT_142c17570(handle);

    FUN_1414b01c0(&object->unk20);
    FUN_1414b01c0(&object->unk18);

    object->vtable = &DAT_142c4a7c0;
}
}   // namespace f4m_1416dd9a0

// @f4 0x1416dd9f0
namespace f4m_1416dd9f0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1416dd9f0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1416dd9f0

// @f4 0x1416dda20
namespace f4m_1416dda20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1416dda20(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1416dda20

// @f4 0x1416ddaa0
namespace f4m_1416ddaa0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1416ddaa0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1416ddaa0

// @f4 0x1416ddb00
namespace f4m_1416ddb00 {
extern "C" __declspec(dllimport) int __stdcall FindClose(void*);extern void* DAT_142dc0df0[];struct Part{void* field0;void FUN_1414b01c0();};
extern unsigned DAT_145b02960;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void v0();virtual void v1();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Callback* callback;};extern void* DAT_142c4a7c0[];struct Owner{void* vtable;unsigned short field08,size;unsigned field0c;void* field10;Part a;Part b;void* handle;Owner* FUN_1416ddb00(unsigned);};Owner* Owner::FUN_1416ddb00(unsigned flags){vtable=DAT_142dc0df0;if((size_t)handle-1<=(size_t)-3)FindClose(handle);b.FUN_1414b01c0();a.FUN_1414b01c0();vtable=DAT_142c4a7c0;if(flags&1){unsigned bytes=size==0xffff?0x30:size;ThreadData* thread=(ThreadData*)TlsGetValue(DAT_145b02960);thread->callback->Notify(this,bytes);}return this;}
}   // namespace f4m_1416ddb00

// @f4 0x1416ddb90
namespace f4m_1416ddb90 {
typedef unsigned short Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, unsigned);
};
struct Array
{
    Element* data;
    int count;
    unsigned capacity;
    void FUN_1416ddb90(Allocator* allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_1416ddb90(Allocator* allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator->ReturnMemory(data, (capacity & 0x3fffffff) * 2);
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1416ddb90

// @f4 0x1416ddef0
namespace f4m_1416ddef0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4c8[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_1416ddef0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4c8;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1416ddef0

// @f4 0x1416ddf70
namespace f4m_1416ddf70 {
class Type_145b03130;

class Type_145b03130
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4(unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned int);
};

extern Type_145b03130* DAT_145b03130;

void FUN_1416ddf70(unsigned int auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	Type_145b03130* v0 = DAT_145b03130;
	v0->V4(0, (unsigned int)auiArg0, auiArg1, auiArg2, (unsigned int)auiArg3);
}
}   // namespace f4m_1416ddf70

// @f4 0x1416ddfb0
namespace f4m_1416ddfb0 {
class Type_145b03130;

class Type_145b03130
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4(unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned int);
};

extern Type_145b03130* DAT_145b03130;

void FUN_1416ddfb0(unsigned int auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	Type_145b03130* v0 = DAT_145b03130;
	v0->V4(1, (unsigned int)auiArg0, auiArg1, auiArg2, (unsigned int)auiArg3);
}
}   // namespace f4m_1416ddfb0

// @f4 0x1416ddff0
namespace f4m_1416ddff0 {
// Minimal stand-in for the global object's vtable. The dispatch method lives at
// vtable offset 0x20 (fifth slot).  src: FUN_1416ddff0 (virtual call layout)
struct Vtbl_1416ddff0 {
    void* slot0;
    void* slot1;
    void* slot2;
    void* slot3;
    void (*dispatch)(void* self, int, int, int64_t, void*, int);
};

struct Obj_1416ddff0 {
    Vtbl_1416ddff0* vtbl;
};

extern Obj_1416ddff0* DAT_145b03130;

void FUN_1416ddff0(int a, int64_t b, void* c, int d) // src: FUN_1416ddff0
{
    Obj_1416ddff0* obj = DAT_145b03130;
    obj->vtbl->dispatch(obj, 2, a, b, c, d);
}
}   // namespace f4m_1416ddff0
