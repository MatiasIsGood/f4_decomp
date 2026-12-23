// src/f4staging/f4blk_1415d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <intrin.h>

// @f4 0x1415d8040
namespace f4m_1415d8040 {
// src: placeholder name for hkLocalArray destructor FUN_1415d8040 (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int DAT_145b02960;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub DAT_14382a4d0;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub_1415d8040 {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub_1415d8040();
};
hkLocalArrayStub_1415d8040::~hkLocalArrayStub_1415d8040()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (3 << 5) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(DAT_145b02960))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(DAT_14382a4d0).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (3 << 5));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1415d8040

// @f4 0x1415d8100
namespace f4m_1415d8100 {
// src: placeholder name for hkLocalArray destructor FUN_1415d8100 (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int DAT_145b02960;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub DAT_14382a4d0;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub_1415d8100 {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub_1415d8100();
};
hkLocalArrayStub_1415d8100::~hkLocalArrayStub_1415d8100()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (3 << 4) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(DAT_145b02960))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(DAT_14382a4d0).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (3 << 4));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1415d8100

// @f4 0x1415d81c0
namespace f4m_1415d81c0 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_1415d81c0(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_1415d81c0

// @f4 0x1415d83a0
namespace f4m_1415d83a0 {
struct Allocator {
    virtual void f0() {}
    virtual void f1() {}
    virtual void f2() {}
    virtual void f3() {}
    virtual void Free(void* ptr, int size) {}
};

extern "C" void* DAT_14382a4d0;

template <typename T>
struct hkArray {
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    void clearAndDeallocate() {
        size = 0;
        if (capacityAndFlags >= 0) {
            ((Allocator*)&DAT_14382a4d0)->Free(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        data = 0;
        capacityAndFlags = (int32_t)0x80000000;
    }
};

struct Object {
    hkArray<void*> m0;
    hkArray<uint8_t> m10;
    hkArray<uint32_t> m20;

    void FUN_1415d83a0();
};

void Object::FUN_1415d83a0()
{
    m20.clearAndDeallocate();
    m10.clearAndDeallocate();
    m0.clearAndDeallocate();
}
}   // namespace f4m_1415d83a0

// @f4 0x1415d8480
namespace f4m_1415d8480 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415d8480)

struct hkMemoryAllocator_1415d8480 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415d8480 {
    uint32_t f;
};

template <typename T>
struct hkArray_1415d8480 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d8480*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415d8480<Elem_1415d8480>;
}   // namespace f4m_1415d8480

// @f4 0x1415d84e0
namespace f4m_1415d84e0 {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class Allocator_1415d7160 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1415d7160 DAT_14382a4d0;

struct Buffer_1415d7160 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_1415d84e0(Buffer_1415d7160* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        Allocator_1415d7160* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415d84e0

// @f4 0x1415d8540
namespace f4m_1415d8540 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415d8540)

struct hkMemoryAllocator_1415d8540 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415d8540 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_1415d8540 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d8540*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415d8540<Elem_1415d8540>;
}   // namespace f4m_1415d8540

// @f4 0x1415d85a0
namespace f4m_1415d85a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    int m14;
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20;
    int m28;
    int m2c;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object2*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_14382a4d0[];
extern "C" __declspec(dllimport) Object4* __stdcall TlsGetValue(int);

void FUN_1415d85a0(Object* apArg1)
{
    int value6 = 0;
    int value7 = 0;
    Object* obj = apArg1;
    int index = value6;
    if (obj->m10 > index)
    {
        __int64 cur = 0;
        Object2* value5;
        do
        {
            value5 = (Object2*)(*(void**)((uint8_t*)obj->m8 + cur));
            if (value5 != 0)
            {
                int value4 = value5->m2c;
                (&value5->m28)[0] = value6;
                if (value4 >= 0)
                {
                    ((Object3*)DAT_14382a4d0)->vf4(value5->m20, (value4 & 0x3fffffff) * 0x10);
                }
                value5->m20 = 0;
                (&value5->m2c)[0] = 0x80000000;
                TlsGetValue(DAT_145b02960)->m58->vf2(value5, 0x30);
            }
            cur = cur + 8;
            index = index + 1;
        } while (index < obj->m10);
        value7 = index;
    }
    value7 = obj->m14;
    (&obj->m10)[0] = value6;
    if (value7 >= 0)
    {
        ((Object3*)DAT_14382a4d0)->vf4(obj->m8, (value7 & 0x3fffffff) * 8);
    }
    obj->m8 = 0;
    (&obj->m14)[0] = 0x80000000;
}
}   // namespace f4m_1415d85a0

// @f4 0x1415d86a0
namespace f4m_1415d86a0 {
// addr: 0x1415d86a0
// src: reasoned from RTTI (hkBaseObject-derived array holder destructor)

class Allocator1415d86a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator1415d86a0 DAT_14382a4d0;
extern const void* const DAT_142c4a7c0[];

struct IntBuffer1415d86a0 {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void FUN_1415d86a0(IntBuffer1415d86a0* buffer)
{
    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator1415d86a0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_1415d86a0

// @f4 0x1415d8710
namespace f4m_1415d8710 {
class Object_1415d79b0;

class Allocator_1415d8710 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Object_1415d79b0 DAT_14382a4d0;

struct ValueBufferOwner_1415d8710 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* data;
    uint32_t unk28;
    int32_t count;
};

void FUN_1415d8710(ValueBufferOwner_1415d8710* buffer)
{
    int32_t count = buffer->count;
    buffer->unk28 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 16;
        Allocator_1415d8710* allocator = reinterpret_cast<Allocator_1415d8710*>(&DAT_14382a4d0);
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415d8710

// @f4 0x1415d8780
namespace f4m_1415d8780 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415d8780)

struct hkMemoryAllocator_1415d8780 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415d8780 {
    uint32_t f;
};

template <typename T>
struct hkArray_1415d8780 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d8780*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415d8780<Elem_1415d8780>;
}   // namespace f4m_1415d8780

// @f4 0x1415d87e0
namespace f4m_1415d87e0 {
class Object_1415d79b0;

struct Object_1415d87e0;
struct Object2_1415d87e0;

struct Object_1415d87e0
{
    void* m0; 
    void* m8; 
    int m10; 
    int m14; 
};

struct Object2_1415d87e0
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dbdf48[];
extern Object_1415d79b0 DAT_14382a4d0;

void* FUN_1415d87e0(Object_1415d87e0* apArg1)
{
    void** m0Slot = &apArg1->m0;
    *m0Slot = DAT_142dbdf48;
    int value = apArg1->m14;
    apArg1->m10 = 0;
    if (value >= 0)
    {
        ((Object2_1415d87e0*)reinterpret_cast<unsigned char*>(&DAT_14382a4d0))->unk20(apArg1->m8, (value & 0x3fffffff) * 0x70);
    }
    apArg1->m8 = 0;
    apArg1->m14 = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1415d87e0

// @f4 0x1415d89b0
namespace f4m_1415d89b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x9f];
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    int mc0; // +0xc0
    int mc4; // +0xc4
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dbdf48[];
extern unsigned char DAT_14382a4d0[];
void* FUN_1415d81f0(void*);

void FUN_1415d89b0(Object* apArg1)
{
    apArg1->mb0 = DAT_142dbdf48;
    int value = (&apArg1->mc4)[0];
    apArg1->mc0 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->mb8, (value & 0x3fffffff) * 0x70);
    }
    apArg1->mb8 = 0;
    (&apArg1->mc4)[0] = 0x80000000;
    apArg1->mb0 = DAT_142c4a7c0;
    FUN_1415d81f0(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
}
}   // namespace f4m_1415d89b0

// @f4 0x1415d8a70
namespace f4m_1415d8a70 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1415d8a70(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x20));
  return;
}
}   // namespace f4m_1415d8a70

// @f4 0x1415d8aa0
namespace f4m_1415d8aa0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1415d8aa0(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x30));
  return;
}
}   // namespace f4m_1415d8aa0

// @f4 0x1415d8ad0
namespace f4m_1415d8ad0 {
// src: PC_PDB_2019 0x1415d8ad0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Havok's allocator interface: slot 0 is the destructor, slot 1 allocates a block, slot 2 frees one.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

// Each thread's allocators; heap() serves the class allocators of Havok objects.
class hkMemoryRouter {
public:
    hkMemoryAllocator& heap() { return *m_heap; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }

    char m_stackAndTemp[0x58];
    hkMemoryAllocator* m_heap;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long DAT_145b02960;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject() {}
    unsigned short m_memSizeAndFlags;
    unsigned short m_referenceCount;
};

struct hknpCompressedMeshShapeData : public hkReferencedObject
{
    static void* operator new(size_t nbytes);

    char m_meshTree[160];
    char m_simdTree[32];
};

void* hknpCompressedMeshShapeData::operator new(size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1415d8ad0

// @f4 0x1415d8b00
namespace f4m_1415d8b00 {
extern uint32_t DAT_145b02960;

struct ThreadContext_1415d8b00
{
    uint8_t unk00[0x58];
    void* context;
};

struct Dispatcher_1415d8b00
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void FUN_1415d8b00(void* object)
{
    if (object != 0)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        ThreadContext_1415d8b00* threadContext = (ThreadContext_1415d8b00*)tls;
        Dispatcher_1415d8b00* dispatcher = (Dispatcher_1415d8b00*)threadContext->context;
        dispatcher->unk10(object, 0xf0);
    }
}
}   // namespace f4m_1415d8b00

// @f4 0x1415d8b40
namespace f4m_1415d8b40 {
extern uint32_t DAT_145b02960;

struct ThreadContext_1415d8b40
{
    uint8_t unk00[0x58];
    void* context;
};

struct Dispatcher_1415d8b40
{
    virtual void unk00();
    virtual void unk08();
    virtual void dispatch(void* object, uint32_t size);
};

void FUN_1415d8b40(void* object)
{
    if (object != 0)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        ThreadContext_1415d8b40* threadContext = (ThreadContext_1415d8b40*)tls;
        Dispatcher_1415d8b40* dispatcher = (Dispatcher_1415d8b40*)threadContext->context;
        dispatcher->dispatch(object, 0xf0);
    }
}
}   // namespace f4m_1415d8b40

// @f4 0x1415d8b80
namespace f4m_1415d8b80 {
extern uint32_t DAT_145b02960;

struct ThreadData_1415d8b80
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_1415d8b80
{
    void* unk00;
    void* unk08;
    void (*unk10)(void* allocator, void* object, uint32_t size);
};

void FUN_1415d8b80(void* object)
{
    if (object != 0)
    {
        ThreadData_1415d8b80* threadData = (ThreadData_1415d8b80*)TlsGetValue(DAT_145b02960);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_1415d8b80*)*(void**)allocator)->unk10(allocator, object, 0x28);
    }
}
}   // namespace f4m_1415d8b80

// @f4 0x1415d8bc0
namespace f4m_1415d8bc0 {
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

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_1415d8bc0(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1415d8bc0

// @f4 0x1415d8c00
namespace f4m_1415d8c00 {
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

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_1415d8c00(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1415d8c00

// @f4 0x1415d8c40
namespace f4m_1415d8c40 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1415d8c40(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_1415d8c40

// @f4 0x1415d8c80
namespace f4m_1415d8c80 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1415d8c80(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace f4m_1415d8c80

// @f4 0x1415d8cc0
namespace f4m_1415d8cc0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1415d8cc0(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_1415d8cc0

// @f4 0x1415d8d00
namespace f4m_1415d8d00 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1415d8d00(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x30));
  }
  return;
}
}   // namespace f4m_1415d8d00

// @f4 0x1415d8d40
namespace f4m_1415d8d40 {
// addr: 0x1415d8d40
// src: reasoned

extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

struct ThreadContext_1415d8d40
{
    uint8_t unk00[0x58];
    void* unk58;
};

void FUN_1415d8d40(void* object)
{
    if (object == 0)
        return;

    void* tls = TlsGetValue(DAT_145b02960);
    ThreadContext_1415d8d40* context = *(ThreadContext_1415d8d40**)((uint8_t*)tls + 0x58);
    
    typedef void (*DispatchFn)(ThreadContext_1415d8d40*, void*, uint32_t);
    uintptr_t* vtable = *(uintptr_t**)context;
    DispatchFn dispatch = (DispatchFn)vtable[2];
    dispatch(context, object, 0x60);
}
}   // namespace f4m_1415d8d40

// @f4 0x1415d8d80
namespace f4m_1415d8d80 {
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

void FUN_1415d8d80(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1415d8d80

// @f4 0x1415d8dc0
namespace f4m_1415d8dc0 {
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

void FUN_1415d8dc0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1415d8dc0
