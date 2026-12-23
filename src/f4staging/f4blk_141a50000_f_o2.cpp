// src/f4staging/f4blk_141a50000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>

// @f4 0x141a5f040
namespace f4m_141a5f040 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5f040)

struct hkMemoryAllocator_141a5f040 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5f040 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5f040 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5f040*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5f040<Elem_141a5f040>;
}   // namespace f4m_141a5f040

// @f4 0x141a5f120
namespace f4m_141a5f120 {
extern uint32_t DAT_145b02960;

struct ThreadData_141a5f120
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_141a5f120
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void FUN_141a5f120(void* object)
{
    if (object != 0)
    {
        ThreadData_141a5f120* threadData = (ThreadData_141a5f120*)TlsGetValue(DAT_145b02960);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_141a5f120*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_141a5f120

// @f4 0x141a5f160
namespace f4m_141a5f160 {
extern uint32_t DAT_145b02960;

struct ThreadData_141a5f160
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_141a5f160
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void FUN_141a5f160(void* object)
{
    if (object != 0)
    {
        ThreadData_141a5f160* threadData = (ThreadData_141a5f160*)TlsGetValue(DAT_145b02960);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_141a5f160*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_141a5f160

// @f4 0x141a5f1a0
namespace f4m_141a5f1a0 {
extern uint32_t DAT_145b02960;

struct ThreadData_141a5f1a0
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_141a5f1a0
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void FUN_141a5f1a0(void* object)
{
    if (object != 0)
    {
        ThreadData_141a5f1a0* threadData = (ThreadData_141a5f1a0*)TlsGetValue(DAT_145b02960);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_141a5f1a0*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_141a5f1a0

// @f4 0x141a5f1e0
namespace f4m_141a5f1e0 {
extern uint32_t DAT_145b02960;

struct ThreadData_141a5f1e0
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_141a5f1e0
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void FUN_141a5f1e0(void* object)
{
    if (object != 0)
    {
        ThreadData_141a5f1e0* threadData = (ThreadData_141a5f1e0*)TlsGetValue(DAT_145b02960);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_141a5f1e0*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_141a5f1e0

// @f4 0x141a5f220
namespace f4m_141a5f220 {
extern uint32_t DAT_145b02960;

struct ThreadData_141a5f220
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_141a5f220
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void FUN_141a5f220(void* object)
{
    if (object != 0)
    {
        ThreadData_141a5f220* threadData = (ThreadData_141a5f220*)TlsGetValue(DAT_145b02960);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_141a5f220*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_141a5f220

// @f4 0x141a5f260
namespace f4m_141a5f260 {
extern uint32_t DAT_145b02960;

struct ThreadData_141a5f260
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_141a5f260
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void FUN_141a5f260(void* object)
{
    if (object != 0)
    {
        ThreadData_141a5f260* threadData = (ThreadData_141a5f260*)TlsGetValue(DAT_145b02960);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_141a5f260*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_141a5f260

// @f4 0x141a5f2a0
namespace f4m_141a5f2a0 {
extern uint32_t DAT_145b02960;

struct ThreadData_141a5f2a0
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_141a5f2a0
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void FUN_141a5f2a0(void* object)
{
    if (object != 0)
    {
        ThreadData_141a5f2a0* threadData = (ThreadData_141a5f2a0*)TlsGetValue(DAT_145b02960);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_141a5f2a0*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_141a5f2a0

// @f4 0x141a5f2e0
namespace f4m_141a5f2e0 {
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

hkArr* target_141a5f2e0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace f4m_141a5f2e0

// @f4 0x141a5f360
namespace f4m_141a5f360 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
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
    virtual void* vf2(Object*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_14382a4d0[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* FUN_141a5f360(Object* apArg1, int apArg2)
{
    int value = apArg1->mc;
    apArg1->m8 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m0, ((value & 0x3fffffff) + (value & 0x3fffffff) * 2) * 0x10);
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
    if ((apArg2 & 1) != 0)
    {
        Object3* result2 = (Object3*)TlsGetValue(DAT_145b02960);
        result2->m58->vf2(apArg1, 0x28);
    }
    return apArg1;
}
}   // namespace f4m_141a5f360

// @f4 0x141a5f3e0
namespace f4m_141a5f3e0 {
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

hkArr* target_141a5f3e0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace f4m_141a5f3e0

// @f4 0x141a5f460
namespace f4m_141a5f460 {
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

hkArr* target_141a5f460(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace f4m_141a5f460

// @f4 0x141a5f4e0
namespace f4m_141a5f4e0 {
// src: PC_PDB_2019 0x141a5f4e0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern int DAT_145b02960;
extern char DAT_14382a4d0[];

class GlobalAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Free(void* p, unsigned int size);
};

class RouterAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Free(void* p, unsigned int size);
};

class MemoryRouter {
public:
    char m_pad[0x58];
    RouterAllocator* m_allocator;
};

class TreeElement {
public:
    char m_pad[0x30];
};

class ElementArray {
public:
    TreeElement* m_data;
    int m_size;
    int m_capacityAndFlags;

    void ClearAndDeallocate();
};

inline void ElementArray::ClearAndDeallocate() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        GlobalAllocator* allocator = reinterpret_cast<GlobalAllocator*>(DAT_14382a4d0);
        allocator->Free(m_data,
            (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(TreeElement)));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}

class Storage {
public:
    ElementArray m_nodes;
    char m_rest[0x18];
};

void* FUN_141a5f4e0(Storage* self, unsigned int flags) {
    self->m_nodes.ClearAndDeallocate();
    if (flags & 1) {
        MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->m_allocator->Free(self, static_cast<unsigned int>(sizeof(Storage)));
    }
    return self;
}
}   // namespace f4m_141a5f4e0

// @f4 0x141a5f560
namespace f4m_141a5f560 {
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

hkArr* target_141a5f560(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace f4m_141a5f560

// @f4 0x141a5f5e0
namespace f4m_141a5f5e0 {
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

hkArr* target_141a5f5e0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(64)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace f4m_141a5f5e0

// @f4 0x141a5f660
namespace f4m_141a5f660 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141a5f660)

struct hkMemoryAllocator_141a5f660 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141a5f660 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141a5f660 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141a5f660& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141a5f660<Elem_141a5f660>;
}   // namespace f4m_141a5f660

// @f4 0x141a5f6d0
namespace f4m_141a5f6d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5f6d0)

struct hkMemoryAllocator_141a5f6d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5f6d0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5f6d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5f6d0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5f6d0<Elem_141a5f6d0>;
}   // namespace f4m_141a5f6d0

// @f4 0x141a5f780
namespace f4m_141a5f780 {
void FUN_141a5f780()
{
}
}   // namespace f4m_141a5f780

// @f4 0x141a5f790
namespace f4m_141a5f790 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5f790)

struct hkMemoryAllocator_141a5f790 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5f790 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5f790 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5f790*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5f790<Elem_141a5f790>;
}   // namespace f4m_141a5f790

// @f4 0x141a5f800
namespace f4m_141a5f800 {
class FinishLoadedStub {
public:
    virtual void finishLoadedObjecthkcdStaticTreeDefaultTreeStorage4();
};

// src: PC_PDB_2019 0x141a5f800
void FinishLoadedStub::finishLoadedObjecthkcdStaticTreeDefaultTreeStorage4() {}
}   // namespace f4m_141a5f800

// @f4 0x141a5f810
namespace f4m_141a5f810 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_141a5f810(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141a5f810

// @f4 0x141a5f880
namespace f4m_141a5f880 {
// A minimal virtual dispatch stub: the virtual table entry needs no work, so the
// function body is empty and exists only to satisfy the vtable slot.
class hkBaseObject {
public:
    virtual void finishLoadedObjecthkcdStaticTreeDefaultTreeStorage5();
};

// src: PC_PDB_2019 0x141a5f880
void hkBaseObject::finishLoadedObjecthkcdStaticTreeDefaultTreeStorage5() {}
}   // namespace f4m_141a5f880

// @f4 0x141a5f890
namespace f4m_141a5f890 {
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

void FUN_141a5f890(Buffer_1415d7160* buffer)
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
}   // namespace f4m_141a5f890

// @f4 0x141a5f900
namespace f4m_141a5f900 {
void FUN_141a5f900()
{
}
}   // namespace f4m_141a5f900

// @f4 0x141a5f910
namespace f4m_141a5f910 {
// Havok's memory allocator interface.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <typename T>
    void _bufFree(void* p, int numElem)
    {
        bufFree(p, numElem * int(sizeof(T)));
    }
};

extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

// A six-byte element (three 16-bit values); its real type is not known yet.
struct Element6 {
    uint16_t m_values[3];
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<T>(m_data, getCapacity());
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An array whose buffer comes from the container heap.
template <typename T>
class hkArray : public hkArrayBase<T> {
public:
    void FUN_141a5f910();
};

// Empties the array and frees its buffer unless the buffer is not the array's to free (clearAndDeallocate).
template <typename T>
void hkArray<T>::FUN_141a5f910()
{
    this->_clearAndDeallocate(DAT_14382a4d0);
}

template void hkArray<Element6>::FUN_141a5f910();
}   // namespace f4m_141a5f910

// @f4 0x141a5f980
namespace f4m_141a5f980 {
void FUN_141a5f980()
{
}
}   // namespace f4m_141a5f980

// @f4 0x141a5f990
namespace f4m_141a5f990 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5f990)

struct hkMemoryAllocator_141a5f990 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5f990 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5f990 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5f990*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5f990<Elem_141a5f990>;
}   // namespace f4m_141a5f990

// @f4 0x141a5fa00
namespace f4m_141a5fa00 {
void FUN_141a5fa00()
{
}
}   // namespace f4m_141a5fa00

// @f4 0x141a5fa10
namespace f4m_141a5fa10 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fa10)

struct hkMemoryAllocator_141a5fa10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5fa10 {
    uint32_t f;
};

template <typename T>
struct hkArray_141a5fa10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5fa10*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5fa10<Elem_141a5fa10>;
}   // namespace f4m_141a5fa10

// @f4 0x141a5fa80
namespace f4m_141a5fa80 {
void FUN_141a5fa80()
{
}
}   // namespace f4m_141a5fa80

// @f4 0x141a5fa90
namespace f4m_141a5fa90 {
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

void FUN_141a5fa90(Buffer_1415d7160* buffer)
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
}   // namespace f4m_141a5fa90

// @f4 0x141a5fb00
namespace f4m_141a5fb00 {
void FUN_141a5fb00()
{
}
}   // namespace f4m_141a5fb00

// @f4 0x141a5fb10
namespace f4m_141a5fb10 {
// src: PC_PDB_2019 0x141a5fb10
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

struct Elem_141a5fb10
{
	char m_pad[6];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141a5fb10
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Elem_141a5fb10, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141a5fb10

// @f4 0x141a5fc50
namespace f4m_141a5fc50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fc50)

struct hkMemoryAllocator_141a5fc50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5fc50 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5fc50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5fc50*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5fc50<Elem_141a5fc50>;
}   // namespace f4m_141a5fc50

// @f4 0x141a5fcb0
namespace f4m_141a5fcb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fcb0)

struct hkMemoryAllocator_141a5fcb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5fcb0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5fcb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5fcb0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5fcb0<Elem_141a5fcb0>;
}   // namespace f4m_141a5fcb0

// @f4 0x141a5fd10
namespace f4m_141a5fd10 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fd10)

struct hkMemoryAllocator_141a5fd10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5fd10 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5fd10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5fd10*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5fd10<Elem_141a5fd10>;
}   // namespace f4m_141a5fd10

// @f4 0x141a5fd80
namespace f4m_141a5fd80 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fd80)

struct hkMemoryAllocator_141a5fd80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5fd80 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5fd80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5fd80*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5fd80<Elem_141a5fd80>;
}   // namespace f4m_141a5fd80

// @f4 0x141a5fde0
namespace f4m_141a5fde0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fde0)

struct hkMemoryAllocator_141a5fde0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5fde0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141a5fde0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5fde0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5fde0<Elem_141a5fde0>;
}   // namespace f4m_141a5fde0

// @f4 0x141a5fe40
namespace f4m_141a5fe40 {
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

void FUN_141a5fe40(Buffer_1415d7160* buffer)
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
}   // namespace f4m_141a5fe40

// @f4 0x141a5fea0
namespace f4m_141a5fea0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fea0)

struct hkMemoryAllocator_141a5fea0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5fea0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5fea0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5fea0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5fea0<Elem_141a5fea0>;
}   // namespace f4m_141a5fea0

// @f4 0x141a5ffc0
namespace f4m_141a5ffc0 {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData_1400656d0
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator_1400656d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void FUN_141a5ffc0(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        ThreadData_1400656d0* threadData = (ThreadData_1400656d0*)tls;
        Allocator_1400656d0* allocator = (Allocator_1400656d0*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace f4m_141a5ffc0
