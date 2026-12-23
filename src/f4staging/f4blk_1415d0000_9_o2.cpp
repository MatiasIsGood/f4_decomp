// src/f4staging/f4blk_1415d0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1415d93a0
namespace f4m_1415d93a0 {
extern uint8_t DAT_142dbdf30[];
extern uint32_t DAT_145b02960;

struct Object_1415d93a0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t size) = 0;
};

struct TlsContext_1415d93a0
{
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
    Object_1415d93a0* allocator;   
};

struct LeafCollector_1415d93a0
{
    void* vtable;                     
};

LeafCollector_1415d93a0* FUN_1415d93a0(LeafCollector_1415d93a0* self, uint8_t flag)
{
    self->vtable = DAT_142dbdf30;
    if (flag & 1)
    {
        TlsContext_1415d93a0* tls = (TlsContext_1415d93a0*)TlsGetValue(DAT_145b02960);
        Object_1415d93a0* allocator = tls->allocator;
        allocator->unk10(self, 0xf0);
    }
    return self;
}
}   // namespace f4m_1415d93a0

// @f4 0x1415d93e0
namespace f4m_1415d93e0 {
// src: PC_PDB_2019 0x1415d93e0

extern "C" void* const DAT_142dbdf30[];
extern "C" unsigned long DAT_145b02960;
extern "C" void* (__stdcall *DAT_142c175d0)(unsigned long);

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    char pad[0x58];
    hkMemoryAllocator* m_heap;
};

struct LeafCollectorObj {
    const void* vftable;
};

void* FUN_1415d93e0(LeafCollectorObj* self, unsigned int flags) {
    self->vftable = DAT_142dbdf30;
    if (flags & 1) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(DAT_142c175d0(DAT_145b02960));
        router->m_heap->blockFree(self, 0xF0);
    }
    return self;
}
}   // namespace f4m_1415d93e0

// @f4 0x1415d9420
namespace f4m_1415d9420 {
extern uint32_t DAT_145b02960;

void FUN_1415d6ee0();

struct Reporter_1415d9420 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t size) = 0;
};

struct ThreadData_1415d9420 {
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
    Reporter_1415d9420* reporter;    
};

void* FUN_1415d9420(void* object, uint32_t flags)
{
    FUN_1415d6ee0();
    if ((flags & 1) != 0 && object != 0) {
        ThreadData_1415d9420* data = (ThreadData_1415d9420*)TlsGetValue(DAT_145b02960);
        data->reporter->unk10(object, 8);
    }
    return object;
}
}   // namespace f4m_1415d9420

// @f4 0x1415d9470
namespace f4m_1415d9470 {
extern "C" void* DAT_142c175d0;
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_14382a4d0;

struct Cls_1415d9470 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" Cls_1415d9470* FUN_1415d9470(Cls_1415d9470* self, uint32_t flags)
{
    uint32_t eax = self->unk0c;
    self->unk08 = 0;
    if (static_cast<int32_t>(eax) >= 0) {
        void* rdx = self->unk00;
        uint32_t idx = eax & 0x3fffffffU;
        void** vtbl = *reinterpret_cast<void***>(&DAT_14382a4d0);
        uint32_t r8d = (idx + idx * 2) << 2;
        reinterpret_cast<void(*)(void*, void*, uint32_t)>(vtbl[4])(&DAT_14382a4d0, rdx, r8d);
    }
    self->unk00 = nullptr;
    self->unk0c = 0x80000000U;
    if (flags & 1) {
        void* tls = reinterpret_cast<void*(*)(uint32_t)>(DAT_142c175d0)(DAT_145b02960);
        void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
        void** vtbl = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, Cls_1415d9470*, uint32_t)>(vtbl[2])(rcx, self, 0x10);
    }
    return self;
}
}   // namespace f4m_1415d9470

// @f4 0x1415d94f0
namespace f4m_1415d94f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)
extern char DAT_14382a4d0;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

void FUN_1416dc710(void* self, void* allocator) throw();

class Base_FUN_1416dc570
{
public:
    ~Base_FUN_1416dc570() throw();
    char data[0x10];
};

class Object_1415d94f0 : public Base_FUN_1416dc570
{
public:
    ~Object_1415d94f0() throw() { FUN_1416dc710(this, &DAT_14382a4d0); }

    void operator delete(void* p, size_t nbytes)
    {
        if (p) hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }

    void* FUN_1415d94f0(uint32_t flags);
};

void* Object_1415d94f0::FUN_1415d94f0(uint32_t flags)
{
    this->Object_1415d94f0::~Object_1415d94f0();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_1415d94f0

// @f4 0x1415d9550
namespace f4m_1415d9550 {
extern const void* const DAT_142dbe070[];
void FUN_140003110(void* storage);

// src: RTTI HkcdStaticMeshTreeHkcdStaticMeshTreeCommonConfigUnsignedIntUnsignedInt641121HknpCompressedMeshShapeTreeDataRunCustomGeometryConverter; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkcdStaticMeshTreeHkcdStaticMeshTreeCommonConfigUnsignedIntUnsignedInt641121HknpCompressedMeshShapeTreeDataRunCustomGeometryConverter(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142dbe070;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_1415d9550

// @f4 0x1415d9580
namespace f4m_1415d9580 {
extern const void* const DAT_142dbe070[];
void FUN_140003110(void* storage);

// src: RTTI CustomGeometryConverter; REASONED destroys the object and conditionally releases its storage.
void* DeleteCustomGeometryConverter(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142dbe070;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_1415d9580

// @f4 0x1415d95b0
namespace f4m_1415d95b0 {
// A Havok memory allocator.  src: modding community (hkMemoryAllocator)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t numBytes);
    virtual void blockFree(void* p, int32_t numBytes);
    virtual void* bufAlloc(int32_t& reqNumBytes);
    virtual void bufFree(void* p, int32_t numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;
inline hkMemoryAllocator& ContainerAllocator() { return DAT_14382a4d0; }

// The per-thread memory router.  src: modding community (hkMemoryRouter)
struct hkMemoryRouter {
    uint8_t unk00[0x58];
    hkMemoryAllocator* heap;
};

extern DWORD DAT_145b02960;

struct Element64 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

// A Havok array of 64-byte elements.  src: modding community (hkArray)
struct Element64Array {
    void clearAndDeallocate() {
        size = 0;
        if ((capacityAndFlags & 0x80000000) == 0) {
            ContainerAllocator().bufFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(Element64));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    Element64* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct ArrayHolder {
    ArrayHolder* FUN_1415d95b0(uint32_t flags);

    Element64Array elements;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// Frees the array and, with flag 1, the holder itself (0x28 bytes on the thread heap).
ArrayHolder* ArrayHolder::FUN_1415d95b0(uint32_t flags) {
    elements.clearAndDeallocate();
    if (flags & 1) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->heap->blockFree(this, sizeof(ArrayHolder));
    }
    return this;
}
}   // namespace f4m_1415d95b0

// @f4 0x1415d9630
namespace f4m_1415d9630 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dbdf08[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_1415d9630(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dbdf08);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_1415d9630

// @f4 0x1415d9670
namespace f4m_1415d9670 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct KeyMask;
struct Object2_1415d9670;
struct Object3_1415d9670;
struct Object4_1415d9670;

struct KeyMask
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2_1415d9670
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object3_1415d9670
{
    uint8_t pad0[0x58];
    Object4_1415d9670* m58; // +0x58
};

struct Object4_1415d9670
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(KeyMask*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_14382a4d0[];
extern "C" __declspec(dllimport) Object3_1415d9670* __stdcall TlsGetValue(int);

// src: PC_PDB_2019 0x1415d9670 (hknpCompressedMeshShapeInternals::KeyMask scalar deleting destructor)
KeyMask* KeyMask_ScalarDeletingDestructor(KeyMask* self, int flags)
{
    int value = self->m1c;
    self->m18 = 0;
    if (value >= 0)
    {
        ((Object2_1415d9670*)DAT_14382a4d0)->vf4(self->m10, (value & 0x3fffffff) * 4);
    }
    self->m10 = 0;
    self->m1c = 0x80000000;
    self->m0 = DAT_142c4a7c0;
    if ((flags & 1) != 0)
    {
        Object3_1415d9670* result2 = (Object3_1415d9670*)TlsGetValue(DAT_145b02960);
        result2->m58->vf2(self, 0x20);
    }
    return self;
}
}   // namespace f4m_1415d9670

// @f4 0x1415d9700
namespace f4m_1415d9700 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dbdf30[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_1415d9700(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dbdf30);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_1415d9700

// @f4 0x1415d9740
namespace f4m_1415d9740 {
class Object_1415d79b0;

class Allocator_1415d9740 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_1415d79b0 DAT_14382a4d0;
extern uint32_t DAT_145b02960;

struct ValueBufferOwner_1415d9740 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* data;
    uint32_t unk28;
    int32_t count;
};

struct ThreadContext_1415d9740 {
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
};

struct TaskInterface_1415d9740 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(ValueBufferOwner_1415d9740* buffer, uint32_t size);
};

ValueBufferOwner_1415d9740* FUN_1415d9740(ValueBufferOwner_1415d9740* buffer, uint32_t flags)
{
    int32_t count = buffer->count;
    buffer->unk28 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 16;
        Allocator_1415d9740* allocator = reinterpret_cast<Allocator_1415d9740*>(&DAT_14382a4d0);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);

    if (flags & 1)
    {
        ThreadContext_1415d9740* context = static_cast<ThreadContext_1415d9740*>(TlsGetValue(DAT_145b02960));
        TaskInterface_1415d9740* task = static_cast<TaskInterface_1415d9740*>(context->unk58);
        task->unk10(buffer, 0x30);
    }
    return buffer;
}
}   // namespace f4m_1415d9740

// @f4 0x1415d97d0
namespace f4m_1415d97d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* DAT_14382a4d0[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_1415d97d0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x60);
    }
    return self;
}
}   // namespace f4m_1415d97d0

// @f4 0x1415d9850
namespace f4m_1415d9850 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dbdf48[];
extern unsigned char DAT_14382a4d0[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* FUN_1415d9850(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142dbdf48;
    int value = (&apArg1->m14)[0];
    apArg1->m10 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m8, (value & 0x3fffffff) * 0x70);
    }
    apArg1->m8 = 0;
    apArg1->m14 = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    if ((apArg2 & 1) != 0)
    {
        Object3* result2 = TlsGetValue(DAT_145b02960);
        result2->m58->vf2(apArg1, 0x18);
    }
    return apArg1;
}
}   // namespace f4m_1415d9850

// @f4 0x1415d98f0
namespace f4m_1415d98f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1415d89b0(void* self);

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

hkObj* target_1415d98f0(hkObj* self, uint32_t flags) {
    FUN_1415d89b0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1415d98f0

// @f4 0x1415d9a40
namespace f4m_1415d9a40 {
// src: PC_PDB_2019 0x1415d9a40
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};


template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1415d9a40
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<short>;
}   // namespace f4m_1415d9a40

// @f4 0x1415d9aa0
namespace f4m_1415d9aa0 {
// addr: 0x1415d9aa0
// src: reasoned (array buffer release through an allocator)

class Allocator_1415d9aa0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_1415d9aa0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1415d9aa0(ValueBuffer_1415d9aa0* buffer, Allocator_1415d9aa0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415d9aa0

// @f4 0x1415d9b00
namespace f4m_1415d9b00 {
// addr: 0x1415d9b00
// src: reasoned - array buffer release through allocator virtual (slot 4), capacity high bit marks unowned storage

class Allocator_1415d9b00 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_1415d9b00 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1415d9b00(ValueBuffer_1415d9b00* buffer, Allocator_1415d9b00* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415d9b00

// @f4 0x1415d9b60
namespace f4m_1415d9b60 {
// src: PC_PDB_2019 0x1415d9b60

struct hkMemoryAllocator_1415d9b60 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1415d9b60 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1415d9b60(hkArrayBase_1415d9b60* self, hkMemoryAllocator_1415d9b60* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 96u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1415d9b60

// @f4 0x1415d9bb0
namespace f4m_1415d9bb0 {
// src: PC_PDB_2019 0x1415d9bb0

struct hkMemoryAllocator_1415d9bb0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1415d9bb0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1415d9bb0(hkArrayBase_1415d9bb0* self, hkMemoryAllocator_1415d9bb0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1415d9bb0

// @f4 0x1415d9c00
namespace f4m_1415d9c00 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1415d9c00)

struct hkMemoryAllocator_1415d9c00 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1415d9c00 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_1415d9c00 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1415d9c00& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1415d9c00<Elem_1415d9c00>;
}   // namespace f4m_1415d9c00

// @f4 0x1415d9c60
namespace f4m_1415d9c60 {
class Object_1415d9c60 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Object2_1415d9c60 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_1415d9c60(Object2_1415d9c60* buffer, Object_1415d9c60* allocator)
{
    buffer->field08 = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        allocator->unk20(buffer->data, bytes);
    }
    int32_t* countSlot = &buffer->count;
    *countSlot = static_cast<int32_t>(0x80000000u);
    buffer->data = 0;
}
}   // namespace f4m_1415d9c60

// @f4 0x1415d9cb0
namespace f4m_1415d9cb0 {
// src: PC_PDB_2019 0x1415d9cb0

struct hkMemoryAllocator_1415d9cb0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1415d9cb0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1415d9cb0(hkArrayBase_1415d9cb0* self, hkMemoryAllocator_1415d9cb0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1415d9cb0

// @f4 0x1415d9d00
namespace f4m_1415d9d00 {
// addr: 0x1415d9d00
// src: reasoned buffer release

class Allocator_1415d9d00 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_1415d9d00 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1415d9d00(ValueBuffer_1415d9d00* buffer, Allocator_1415d9d00* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415d9d00

// @f4 0x1415d9d60
namespace f4m_1415d9d60 {
// src: PC_PDB_2019 0x1415d9d60

struct hkMemoryAllocator_1415d9d60 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1415d9d60 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1415d9d60(hkArrayBase_1415d9d60* self, hkMemoryAllocator_1415d9d60* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1415d9d60

// @f4 0x1415d9db0
namespace f4m_1415d9db0 {
class Object_1415d9db0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Object2_1415d9db0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1415d9db0(Object2_1415d9db0* buffer, Object_1415d9db0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415d9db0

// @f4 0x1415d9e10
namespace f4m_1415d9e10 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace hkcdDynamicTree { struct DynamicStoragePtr {}; template <class S> struct Tree { struct NodeContext { uint64_t a, b, c, d, e, f; }; }; }
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext DynNodeCtx;

// src: PC_PDB_2019 0x1415d9e10
template <>
void hkArrayBase<DynNodeCtx>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, getCapacity() * sizeof(DynNodeCtx));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1415d9e10

// @f4 0x1415d9e60
namespace f4m_1415d9e60 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1415d9e60)

struct hkMemoryAllocator_1415d9e60 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1415d9e60 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_1415d9e60 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1415d9e60& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1415d9e60<Elem_1415d9e60>;
}   // namespace f4m_1415d9e60

// @f4 0x1415d9ec0
namespace f4m_1415d9ec0 {
// src: PC_PDB_2019 0x1415d9ec0

struct hkMemoryAllocator_1415d9ec0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1415d9ec0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1415d9ec0(hkArrayBase_1415d9ec0* self, hkMemoryAllocator_1415d9ec0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1415d9ec0

// @f4 0x1415d9f10
namespace f4m_1415d9f10 {
class Object_1415d9f10 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Object2_1415d9f10 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_1415d9f10(Object2_1415d9f10* buffer, Object_1415d9f10* allocator)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x830;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415d9f10

// @f4 0x1415d9f70
namespace f4m_1415d9f70 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x1415d9f70
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdStaticTree
{
    // A 4-byte compressed tree node.
    struct Codec3Axis4
    {
        unsigned char m_xyz[3];
        unsigned char m_data;
    };
}

class hkcdStaticMeshTreeBase
{
public:
    struct Section
    {
        hkArray<hkcdStaticTree::Codec3Axis4, hkContainerHeapAllocator> m_nodes;
        hkAabb                                                         m_domain;
        uint64_t                                                       unk30;
        uint64_t                                                       unk38;
        uint64_t                                                       unk40;
        uint64_t                                                       unk48;
        uint64_t                                                       unk50;
        uint64_t                                                       unk58;
    };
};

template void hkArrayBase<hkcdStaticMeshTreeBase::Section>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_1415d9f70
