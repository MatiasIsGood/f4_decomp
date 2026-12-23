// src/f4staging/f4blk_141f80000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f8b310
namespace f4m_141f8b310 {
extern "C" void FUN_1414be4e0(void*, void*, int, int);

struct hknpWorld
{
};

struct hknpBodyQueue
{
    int* m0;
    int m8;
    int mc;
    uint8_t pad10[4];
    int m14;
};

struct hknpBallBody
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(int, hknpWorld*);
};

struct hknpBallGun
{
    void FUN_141f8b310(hknpWorld* world);

    uint8_t pad0[0x28];
    hknpBallBody** m28;
    int m30;
    uint8_t pad34[0x3c];
    hknpBodyQueue* m70;
};

void hknpBallGun::FUN_141f8b310(hknpWorld* world)
{
    hknpBodyQueue* queue = m70;
    if (queue->m14 == 0)
        return;

    int bodyId;
    do
    {
        bodyId = queue->m0[queue->mc];
        ++queue->mc;
        if (queue->mc == queue->m8)
            queue->mc = 0;
        --queue->m14;

        int lastBody = m30 - 1;
        int64_t bodyIndex = lastBody;
        if (lastBody >= 0)
        {
            do
            {
                hknpBallBody* body = m28[bodyIndex];
                body->vf5(bodyId, world);
                --bodyIndex;
            } while (bodyIndex >= 0);
        }

        FUN_1414be4e0(world, &bodyId, 1, 1);
        queue = m70;
    } while (queue->m14 != 0);
}
}   // namespace f4m_141f8b310

// @f4 0x141f8b3c0
namespace f4m_141f8b3c0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t DAT_145b02960;

class ChunkAllocator
{
public:
    virtual void unknown000();
    virtual int* unknown008(int size);
};

struct ThreadLocalStorage
{
    uint8_t unknown000[0x58];
    ChunkAllocator* unknown058;
};

int* FUN_141f8b3c0(int numberOfObjects, int cl)
{
    ThreadLocalStorage* storage = (ThreadLocalStorage*)TlsGetValue(DAT_145b02960);
    return storage->unknown058->unknown008(numberOfObjects * 4);
}
}   // namespace f4m_141f8b3c0

// @f4 0x141f8b3f0
namespace f4m_141f8b3f0 {
extern uint32_t DAT_145b02960;

class Allocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(int* address, uint32_t size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    Allocator* allocator;
};

void FUN_141f8b3f0(int* address, int count, int alignment)
{
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Allocator* allocator = data->allocator;
    allocator->unknown010(address, count * 4);
}
}   // namespace f4m_141f8b3f0

// @f4 0x141f8b430
namespace f4m_141f8b430 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_141f8b430(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_141f8b430

// @f4 0x141f8b450
namespace f4m_141f8b450 {
class hknpFirstPersonGun {
public:
    struct SweepSphereOut {
        SweepSphereOut();
    };
};

// src: PC_PDB_2019 0x141f8b450
hknpFirstPersonGun::SweepSphereOut::SweepSphereOut() {
}
}   // namespace f4m_141f8b450

// @f4 0x141f8b460
namespace f4m_141f8b460 {
struct Object_141f8b460
{
    void* data;
    uint32_t size;
};

struct TlsHolder_141f8b460
{
    char unk00[0x58];
    void* unk58;
};

struct Vtable_141f8b460
{
    void* pad00;
    void* pad08;
    void (*unk10)(void* self, void* data, uint32_t bytes);
};

extern DWORD DAT_145b02960;

void FUN_141f8b460(Object_141f8b460* array)
{
    uint32_t count = array->size;
    if (count == 0)
        return;

    void* data = array->data;
    TlsHolder_141f8b460* holder = (TlsHolder_141f8b460*)TlsGetValue(DAT_145b02960);
    void* target = holder->unk58;
    Vtable_141f8b460* vt = *(Vtable_141f8b460**)target;
    vt->unk10(target, data, count * 4);
}
}   // namespace f4m_141f8b460

// @f4 0x141f8b4b0
namespace f4m_141f8b4b0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141f8b4b0(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x18));
  return;
}
}   // namespace f4m_141f8b4b0

// @f4 0x141f8b4e0
namespace f4m_141f8b4e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void FUN_141f8b4e0(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141f8b4e0

// @f4 0x141f8b520
namespace f4m_141f8b520 {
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

void FUN_141f8b520(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f8b520

// @f4 0x141f8b590
namespace f4m_141f8b590 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f8b460(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141f8b590(void* self, uint32_t flags) {
    FUN_141f8b460(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141f8b590

// @f4 0x141f8b5e0
namespace f4m_141f8b5e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f8abf0(void* self);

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

hkObj* target_141f8b5e0(hkObj* self, uint32_t flags) {
    FUN_141f8abf0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f8b5e0

// @f4 0x141f8b670
namespace f4m_141f8b670 {
// Havok 2014.1 hknpTypes.h
struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

// Havok 2014.1 hkQueue.h / hkQueue.inl

template <typename T>
class hkQueue
{
public:
	void setCapacity(int n);
	void enqueue(const T& element);

private:
	inline void increaseCapacity()
	{
		if (m_capacity == 0)
		{
			setCapacity(8);
		}
		else
		{
			setCapacity(m_capacity * 2);
		}
	}

	T* m_data;
	int m_capacity;
	int m_head;
	int m_tail;
	int m_elementsInUse;
};

// src: PC_PDB_2019 0x141f8b670
template <>
void hkQueue<hknpBodyId>::enqueue(const hknpBodyId& element)
{
	if (m_elementsInUse >= m_capacity)
	{
		increaseCapacity();
	}

	if (m_tail == m_capacity)
	{
		m_tail = 0;
	}

	m_data[m_tail++] = element;

	m_elementsInUse++;
}
}   // namespace f4m_141f8b670

// @f4 0x141f8b710
namespace f4m_141f8b710 {
// Empty stub: returns immediately without touching any state.
void FUN_141f8b710() {
}
}   // namespace f4m_141f8b710

// @f4 0x141f8b720
namespace f4m_141f8b720 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_141f8b720(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m14 == 0);
    return apArg2;
}
}   // namespace f4m_141f8b720

// @f4 0x141f8b730
namespace f4m_141f8b730 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int DAT_145b02960;
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void FUN_141f8b730(Object* apArg1)
{
    int value3 = apArg1->m8;
    if (apArg1->m8 != 0)
    {
        int value = apArg1->m8;
        void* value2 = apArg1->m0;
        TlsGetValue(DAT_145b02960)->m58->vf2(value2, value * 4);
        value3 = value;
    }
}
}   // namespace f4m_141f8b730

// @f4 0x141f8b780
namespace f4m_141f8b780 {
struct VObject {
    virtual void Unk_00();
    virtual __int64 Unk_01(int);
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02(__int64, int);
};
typedef __int64 (*Callback)(int);

extern unsigned char DAT_142c175d0[];
extern unsigned char DAT_145b02960[];
void FUN_1416550a0(__int64, __int64, int);

void FUN_141f8b780(__int64 obj, int value)
{
    unsigned int value3;
    unsigned int value4;
    unsigned int value5;
    __int64 value6;
    __int64 value7;
    unsigned int value8;
    unsigned int value9;
    __int64 value10;
    unsigned int value11;
    __int64 value12;
    __int64 value13;
    unsigned int value14;
    unsigned int value15;
    unsigned int value16;
    unsigned int value17;
    __int64 value18;
    unsigned int value2 = *(int*)((char*)obj + 8);
    if ((int)value2 < (int)(unsigned int)value) {
        value3 = *(int*)DAT_145b02960;
        value4 = value2 + value2;
        value5 = (int)value4 >= (int)(unsigned int)value ? value4 : value;
        value6 = ((VObject*)*(__int64*)((char*)((Callback)*(__int64*)DAT_142c175d0)((int)value3) + 0x58))->Unk_01((int)(value5 << 2));
        if (value6 != 0) {
            value7 = *(__int64*)obj;
            if (value7 != 0) {
                value8 = *(int*)((char*)obj + 0x14);
                if (value8 != 0) {
                    value9 = *(int*)((char*)obj + 0x10);
                    value10 = *(int*)((char*)obj + 0xc);
                    if ((int)value9 <= (int)(unsigned int)value10) {
                        value11 = *(int*)((char*)obj + 8) - (unsigned int)value10;
                        FUN_1416550a0(value6, value7 + (value10 << 2), value11 << 2);
                        value12 = *(__int64*)obj;
                        value13 = value6 + ((__int64)(int)value11 << 2);
                        value14 = value9 << 2;
                    } else {
                        value12 = value7 + (value10 << 2);
                        value14 = value8 << 2;
                        value13 = value6;
                    }
                    FUN_1416550a0(value13, value12, value14);
                }
                value15 = *(int*)((char*)obj + 0x14);
                *(int*)((char*)obj + 0xc) = 0;
                *(int*)((char*)obj + 0x10) = value15;
            }
        }
        value16 = *(int*)((char*)obj + 8);
        if (value16 != 0) {
            value17 = *(int*)DAT_145b02960;
            value18 = *(__int64*)obj;
            ((VObject2*)*(__int64*)((char*)((Callback)*(__int64*)DAT_142c175d0)((int)value17) + 0x58))->Unk_02(value18, (int)(value16 << 2));
        }
        *(__int64*)obj = value6;
        *(int*)((char*)obj + 8) = value5;
    }
}
}   // namespace f4m_141f8b780

// @f4 0x141f8b890
namespace f4m_141f8b890 {
// Empty stub: returns immediately without touching any state.
void FUN_141f8b890() {
}
}   // namespace f4m_141f8b890

// @f4 0x141f8b8a0
namespace f4m_141f8b8a0 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	volatile unsigned int u18;
	char pad1c[0x2c];
	volatile unsigned __int64 u48;
	volatile unsigned int u50;
	volatile unsigned int u54;
	volatile unsigned __int64 u58;
	volatile unsigned int u60;
	volatile unsigned int u64;
	volatile unsigned __int64 u68;
	volatile unsigned int u70;
	volatile unsigned int u74;
	volatile unsigned __int64 u78;
	volatile unsigned int u80;
	volatile unsigned int u84;
	volatile unsigned __int64 u88;
	volatile unsigned int u90;
	volatile unsigned int u94;
};
extern void* DAT_142e8da18[];
void FUN_141f80440(Object* apThis);

Object* FUN_141f8b8a0(Object* apThis)
{
	FUN_141f80440(apThis);
	apThis->pVtable = DAT_142e8da18;
	apThis->u54 = 0x80000000;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u60 = 0;
	apThis->u64 = 0x80000000;
	apThis->u68 = 0;
	apThis->u70 = 0;
	apThis->u74 = 0x80000000;
	apThis->u78 = 0;
	apThis->u80 = 0;
	apThis->u84 = 0x80000000;
	apThis->u88 = 0;
	apThis->u90 = 0;
	apThis->u94 = 0x80000000;
	apThis->u18 = 8;
	return apThis;
}
}   // namespace f4m_141f8b8a0

// @f4 0x141f8b930
namespace f4m_141f8b930 {
void FUN_141f804a0(void*, void*);

void* FUN_141f8b930(void* apArg1, void* apArg2)
{
    FUN_141f804a0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141f8b930

// @f4 0x141f8ba60
namespace f4m_141f8ba60 {
extern const char DAT_142c4bb83[];

struct hkStringPtr_141f8ba60 {
    const char* string;
};
void FUN_1414b0120(hkStringPtr_141f8ba60* self, const char* text) throw();

struct Flag_141f8ba60 { uint8_t v; Flag_141f8ba60() throw() : v(0) {} };

struct hkCounts_141f8ba60 {
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    int size;
    int capacityAndFlags;
    hkCounts_141f8ba60() throw() {}
};
struct hkArrayEmpty_141f8ba60 {
    void* data;
    hkCounts_141f8ba60 counts;
    hkArrayEmpty_141f8ba60() throw() {}
    void Init() throw()
    {
        data = 0;
        counts.size = 0;
        counts.capacityAndFlags = DONT_DEALLOCATE;
    }
    enum { DONT_DEALLOCATE = 0x80000000 };
};

struct Header_141f8ba60 {
    uint16_t memSize;           // 0x08
    uint16_t refCount;          // 0x0a
    Header_141f8ba60() throw() : memSize(1), refCount(0xffff) {}
};

// src: RTTI.
class hknpFirstPersonGun : public Header_141f8ba60 {
public:
    hknpFirstPersonGun() throw();
    virtual void v0();
private:
    char pad0c[4];
    Flag_141f8ba60 flag10;      // 0x10
    char pad11[7];
    hkStringPtr_141f8ba60 name; // 0x18
    uint8_t type;               // 0x20
    char pad21[7];
    hkArrayEmpty_141f8ba60 array; // 0x28
    int extra;                  // 0x38
};

hknpFirstPersonGun::hknpFirstPersonGun() throw()
{
    FUN_1414b0120(&name, DAT_142c4bb83);
    type = 0x71;
    array.Init();
    extra = 0;
}
}   // namespace f4m_141f8ba60

// @f4 0x141f8bac0
namespace f4m_141f8bac0 {
struct hkFinishLoadedObjectFlag {
    int32_t m_finishing;
};

struct hknpGunMember {
    __forceinline hknpGunMember() {
        FUN_1414b01b0();
    }

    void FUN_1414b01b0();

    uint8_t unk00[0x10];
};

class hknpFirstPersonGun {
public:
    __forceinline hknpFirstPersonGun(hkFinishLoadedObjectFlag flag) : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {
        if (flag.m_finishing) {
            m_enabled = false;
        }
    }
    virtual ~hknpFirstPersonGun();

    hknpFirstPersonGun* FUN_141f8bac0(hkFinishLoadedObjectFlag flag);

    uint64_t unk08;
    bool m_enabled;
    uint8_t unk11[7];
    hknpGunMember m_member;
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

// Constructs the gun in place (finish-loading constructor).
hknpFirstPersonGun* hknpFirstPersonGun::FUN_141f8bac0(hkFinishLoadedObjectFlag flag) {
    this->hknpFirstPersonGun::hknpFirstPersonGun(flag);
    return this;
}
}   // namespace f4m_141f8bac0

// @f4 0x141f8bb10
namespace f4m_141f8bb10 {
struct ReferencedObject
{
    virtual void Destroy();
    virtual void GetClass();
    virtual void GetStatistics();
    virtual void DeleteThis();

    union ReferenceState
    {
        long word;
        volatile long atomic;
        struct
        {
            uint16_t references;
            uint16_t allocationSize;
        } counts;
        struct
        {
            unsigned long references : 16;
            unsigned long allocationSize : 16;
        } bits;
    } state;

    void Release()
    {
        if (state.counts.allocationSize)
        {
            long previous;
            uint32_t next;
            do
            {
                previous = state.atomic;
                ReferenceState updated;
                updated.word = previous;
                --updated.bits.references;
                next = updated.word;
            } while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);

            if (static_cast<uint16_t>(next) == 0)
            {
                DeleteThis();
            }
        }
    }
};

struct HeapAllocator
{
    const void* const* dispatch;

    void Free(void* allocation, int32_t bytes)
    {
        typedef void (*FreeAllocation)(HeapAllocator*, void*, int32_t);
        reinterpret_cast<FreeAllocation>(dispatch[4])(this, allocation, bytes);
    }
};

struct GunName
{
    const char* text;
};

struct GunResourceArray
{
    ReferencedObject** entries;
    int32_t count;
    int32_t capacityAndFlags;
};

struct hknpFirstPersonGun
{
    const void* dispatch;
    uint32_t referenceState;
    void* userData;
    GunName name;
    uint32_t gunType;
    GunResourceArray resources;
};

extern const char DAT_142ea8cc8;
extern const char DAT_142c4a7c0;
extern HeapAllocator DAT_14382a4d0;
void FUN_1414b01c0(GunName* name);

void FUN_141f8bb10(hknpFirstPersonGun* gun)
{
    gun->dispatch = &DAT_142ea8cc8;
    for (int32_t index = 0; index < gun->resources.count; ++index)
    {
        gun->resources.entries[index]->Release();
    }
    const int32_t capacity = gun->resources.capacityAndFlags;
    gun->resources.count = 0;
    if (capacity >= 0)
    {
        DAT_14382a4d0.Free(gun->resources.entries, (capacity & 0x3fffffff) * sizeof(*gun->resources.entries));
    }
    gun->resources.entries = 0;
    gun->resources.capacityAndFlags = static_cast<int32_t>(0x80000000);
    FUN_1414b01c0(&gun->name);
    gun->dispatch = &DAT_142c4a7c0;
}
}   // namespace f4m_141f8bb10

// @f4 0x141f8bc00
namespace f4m_141f8bc00 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
};


void FUN_141f8bc00(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s9();
    return;
}
}   // namespace f4m_141f8bc00

// @f4 0x141f8bc10
namespace f4m_141f8bc10 {
class hkStringPtr
{
public:
    enum { OWNED_FLAG = 0x1 };

    const char* cString() const
    {
        return reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(m_stringAndFlag) & ~uintptr_t(OWNED_FLAG));
    }

    const char* m_stringAndFlag;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

struct hkContainerHeapAllocator;
class hknpFirstPersonGunBulletListener;

template<typename T, typename Allocator>
class hkArray
{
public:
    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

class hknpFirstPersonGun : public hkReferencedObject
{
public:
    enum Type {};
    enum KeyboardKey {};

    virtual const char* getName() const;

    hkEnum<Type, uint8_t>                                                   m_type;
    hkStringPtr                                                             m_name;
    hkEnum<KeyboardKey, uint8_t>                                            m_keyboardKey;
    hkArray<hknpFirstPersonGunBulletListener*, hkContainerHeapAllocator>    m_listeners;
    unsigned int                                                            m_collisionFilterInfo;
};

// src: PC_PDB_2019 0x141f8bc10
const char* hknpFirstPersonGun::getName() const
{
    return m_name.cString();
}
}   // namespace f4m_141f8bc10

// @f4 0x141f8bf90
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141f8bf90 {
// src: PC_PDB_2019 0x141f8bf90
// hknpFirstPersonGun::calcVelocityToTarget

// Havok's global constant tables are not in the symbol map; bind them by address for the shared prelude.
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hknpFirstPersonGun
{
public:
    static void calcVelocityToTarget(const hkVector4f& position, const hkVector4f& target, const hkVector4f& gravity,
                                     float speed, hkVector4f& velocity);
};

// Velocity that carries a projectile at the given speed from position to target, with the drop under gravity
// compensated by an extra upward component that is never faster than the speed itself.
void hknpFirstPersonGun::calcVelocityToTarget(const hkVector4f& position, const hkVector4f& target,
                                              const hkVector4f& gravity, float speed, hkVector4f& velocity)
{
    hkVector4f delta;
    delta.setSub(target, position);
    const hkSimdFloat32 distance = delta.length<3>();
    if (distance.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
        hkSimdFloat32 sspeed;
        sspeed.setFromFloat(speed);

        hkSimdFloat32 time;
        time.setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>(distance, sspeed);

        hkVector4f compensation;
        compensation.setMul(-time * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>(), gravity);

        const hkSimdFloat32 compensationSpeed = compensation.length<3>();
        if (compensationSpeed.isGreater(sspeed)) {
            hkSimdFloat32 scale;
            scale.setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>(sspeed, compensationSpeed);
            compensation.mul(scale);
        }

        hkSimdFloat32 directScale;
        directScale.setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>(sspeed, distance);
        velocity.setAddMul(compensation, delta, directScale);
    } else {
        velocity = delta;
    }
}
}   // namespace f4m_141f8bf90
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
