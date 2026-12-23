// src/f4staging/f4blk_141e00000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141e09040
namespace f4m_141e09040 {
class Allocator;

class Allocator_141e09040 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;
extern char DAT_142c4a7c0;

struct EntryBuffer_141e09040 {
    uint8_t unk00[16];
};

struct BufferEntry_141e09040 {
    const void* const* vtable;
    uint64_t unk08;
    EntryBuffer_141e09040* entries;
    uint32_t unk18;
    int32_t count;
};

void FUN_141e09040(BufferEntry_141e09040* object)
{
    object->unk18 = 0;
    if (object->count >= 0)
    {
        uint32_t entryCount = static_cast<uint32_t>(object->count) & 0x3fffffffu;
        uint32_t bytes = entryCount * 48;
        Allocator_141e09040* allocator = reinterpret_cast<Allocator_141e09040*>(&DAT_14382a4d0);
        allocator->unk20(object->entries, bytes);
    }
    object->entries = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    object->vtable = reinterpret_cast<const void* const*>(&DAT_142c4a7c0);
}
}   // namespace f4m_141e09040

// @f4 0x141e090b0
namespace f4m_141e090b0 {
// src: PC_PDB_2019 0x141e090b0
// Havok's memory router keeps its heap allocator in a thread-local router; the allocator hands
// out and takes back raw blocks of memory. The object records the size it was allocated with in
// its header, so delete can return the right number of bytes.

extern unsigned int DAT_145b02960;   // hkMemoryRouter's thread-local slot index
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);               // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);    // +0x10
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

class hknpVehicleDefaultSuspension
{
public:
    static void operator delete(void* p, unsigned __int64 nbytes);

    void* m_vtable;             // +0x00
    unsigned short m_refCount;  // +0x08
    unsigned short m_memSize;   // +0x0a
};

void hknpVehicleDefaultSuspension::operator delete(void* p, unsigned __int64 nbytes)
{
    unsigned int numBytes = (unsigned int)nbytes;
    unsigned short recorded = ((hknpVehicleDefaultSuspension*)p)->m_memSize;
    if (recorded != 0xFFFF)
        numBytes = recorded;
    hkMemoryRouter::getInstance().heap().blockFree(p, numBytes);
}
}   // namespace f4m_141e090b0

// @f4 0x141e09100
namespace f4m_141e09100 {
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

void FUN_141e09100(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e09100

// @f4 0x141e09150
namespace f4m_141e09150 {
// hknpVehicleDefaultSuspension::`scalar deleting destructor'  // src: PC_PDB_2019 0x141e09150

extern unsigned DAT_145b02960;  // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Allocator vtable (Havok memory allocator interface)
struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
    void (__fastcall* deallocate)(void* allocator, void* p, unsigned __int64 size);
};

// Allocator object (vtable pointer + implementation data)
struct Allocator
{
    AllocatorVtable* vtable;
};

// hknpVehicleDefaultSuspension base layout  // src: PDB 1.10.155
struct hknpVehicleDefaultSuspension
{
    const unsigned char* vftable;           // +0x00
    char pad[2];                            // +0x08
    unsigned short m_memSizeAndFlags;       // +0x0a (high word of the dword at 0x8)
};

hknpVehicleDefaultSuspension* FUN_141e08fa0(hknpVehicleDefaultSuspension* self);  // hknpVehicleDefaultSuspension::~hknpVehicleDefaultSuspension  // src: PDB 1.10.155

// Calls the destructor, then frees the object's storage when the flags ask for it.
hknpVehicleDefaultSuspension* FUN_141e09150(hknpVehicleDefaultSuspension* self, unsigned int flags)
{
    FUN_141e08fa0(self);
    if ((flags & 1) != 0)
    {
        unsigned int size = 0x30;
        if (self->m_memSizeAndFlags != (unsigned short)0xffff)
            size = self->m_memSizeAndFlags;

        Allocator** router = (Allocator**)TlsGetValue(DAT_145b02960);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, self, size);
    }
    return self;
}
}   // namespace f4m_141e09150

// @f4 0x141e09250
namespace f4m_141e09250 {
// src: PC_PDB_2019 0x141e09250

struct hkMemoryAllocator_141e09250 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141e09250 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141e09250(hkArrayBase_141e09250* self, hkMemoryAllocator_141e09250* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141e09250

// @f4 0x141e092a0
namespace f4m_141e092a0 {
// src: PC_PDB_2019 0x141e092a0

struct hkMemoryAllocator_141e092a0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141e092a0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141e092a0(hkArrayBase_141e092a0* self, hkMemoryAllocator_141e092a0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141e092a0

// @f4 0x141e09310
namespace f4m_141e09310 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e09310)

struct hkMemoryAllocator_141e09310 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141e09310 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141e09310 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e09310() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e09310*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e09310<Elem_141e09310>;
}   // namespace f4m_141e09310

// @f4 0x141e09370
namespace f4m_141e09370 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e09370)

struct hkMemoryAllocator_141e09370 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141e09370 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_141e09370 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e09370() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e09370*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e09370<Elem_141e09370>;
}   // namespace f4m_141e09370

// @f4 0x141e09400
namespace f4m_141e09400 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e94918;

void FUN_141e09400(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e94918;
    }
}
}   // namespace f4m_141e09400

// @f4 0x141e09420
namespace f4m_141e09420 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e09420(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e09420

// @f4 0x141e09430
namespace f4m_141e09430 {
extern unsigned char DAT_142e94918[];

void* FUN_141e09430()
{
    return DAT_142e94918;
}
}   // namespace f4m_141e09430

// @f4 0x141e09440
namespace f4m_141e09440 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e94918[];

Object* FUN_141e09440(Object* apArg1)
{
    apArg1->m0 = DAT_142e94918;
    return apArg1;
}
}   // namespace f4m_141e09440

// @f4 0x141e09450
namespace f4m_141e09450 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e948e0[];

Object* FUN_141e09450(Object* apArg1)
{
    apArg1->m0 = DAT_142e948e0;
    return apArg1;
}
}   // namespace f4m_141e09450

// @f4 0x141e09460
namespace f4m_141e09460 {
// src: reasoned 0x141e09460
class hkMemoryAllocator {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void* p, int size);
};
extern char DAT_14382a4d0[];
class hkBaseObject {
public:
    virtual ~hkBaseObject();
    static void* operator new(size_t, void* p) throw() { return p; }
    static void operator delete(void*, void*) {}
    hkBaseObject() {}
};
struct hkArrayRaw { void* data; int size; int capAndFlags; };
struct hkbBlenderGeneratorInternalState_x {
    void* vt; int ref; int pad; char pad2[0x18];
    hkArrayRaw children;
    hkArrayRaw weights;
};
static void hkArrayClear(hkArrayRaw& a, int elemSize)
{
    a.size = 0;
    if (a.capAndFlags >= 0)
        ((hkMemoryAllocator*)DAT_14382a4d0)->bufFree(a.data, (a.capAndFlags & 0x3fffffff) * elemSize);
    a.data = 0;
    a.capAndFlags = 0x80000000;
}
void FUN_141e09460(hkbBlenderGeneratorInternalState_x* self)
{
    hkArrayClear(self->weights, 4);
    hkArrayClear(self->children, 4);
    new ((void*)self) hkBaseObject();
}
}   // namespace f4m_141e09460

// @f4 0x141e09520
namespace f4m_141e09520 {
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

void FUN_141e09520(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e09520

// @f4 0x141e09570
namespace f4m_141e09570 {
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

void FUN_141e09570(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e09570

// @f4 0x141e095c0
namespace f4m_141e095c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141e09460(void* self);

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

hkObj* target_141e095c0(hkObj* self, uint32_t flags) {
    FUN_141e09460(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e095c0

// @f4 0x141e09620
namespace f4m_141e09620 {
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

hkObj* target_141e09620(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e09620

// @f4 0x141e09690
namespace f4m_141e09690 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e94aa8;

void FUN_141e09690(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e94aa8;
    }
}
}   // namespace f4m_141e09690

// @f4 0x141e096b0
namespace f4m_141e096b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e096b0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e096b0

// @f4 0x141e096c0
namespace f4m_141e096c0 {
extern unsigned char DAT_142e94aa8[];

void* FUN_141e096c0()
{
    return DAT_142e94aa8;
}
}   // namespace f4m_141e096c0

// @f4 0x141e096d0
namespace f4m_141e096d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e94aa8[];

Object* FUN_141e096d0(Object* apArg1)
{
    apArg1->m0 = DAT_142e94aa8;
    return apArg1;
}
}   // namespace f4m_141e096d0

// @f4 0x141e096e0
namespace f4m_141e096e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e94a78[];

Object* FUN_141e096e0(Object* apArg1)
{
    apArg1->m0 = DAT_142e94a78;
    return apArg1;
}
}   // namespace f4m_141e096e0

// @f4 0x141e096f0
namespace f4m_141e096f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141e096f0(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e096f0

// @f4 0x141e09700
namespace f4m_141e09700 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141e09700(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e09700

// @f4 0x141e09710
namespace f4m_141e09710 {
// src: PC_PDB_2019 0x141e09710
class hknpVehicleDefaultVelocityDamper {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpVehicleDefaultVelocityDamper::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e09710

// @f4 0x141e09720
namespace f4m_141e09720 {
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

void FUN_141e09720(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e09720

// @f4 0x141e09770
namespace f4m_141e09770 {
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

void FUN_141e09770(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e09770

// @f4 0x141e097c0
namespace f4m_141e097c0 {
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

hkObj* target_141e097c0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e097c0

// @f4 0x141e09820
namespace f4m_141e09820 {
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

hkObj* target_141e09820(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e09820

// @f4 0x141e098a0
namespace f4m_141e098a0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e098a0() {
}
}   // namespace f4m_141e098a0

// @f4 0x141e098b0
namespace f4m_141e098b0 {
extern uint8_t DAT_142e95528[];

void FUN_141e098b0(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    argument1[4] = 0;
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e95528);
  }
  return;
}
}   // namespace f4m_141e098b0

// @f4 0x141e098d0
namespace f4m_141e098d0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141e098d0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e098d0

// @f4 0x141e098e0
namespace f4m_141e098e0 {
extern unsigned char DAT_142e95528[];

void* FUN_141e098e0()
{
    return DAT_142e95528;
}
}   // namespace f4m_141e098e0

// @f4 0x141e098f0
namespace f4m_141e098f0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e098f0() {
}
}   // namespace f4m_141e098f0

// @f4 0x141e09900
namespace f4m_141e09900 {
struct Obj_141e09900
{
    void* FUN_141e09900();
};

void* Obj_141e09900::FUN_141e09900()
{
    return this;
}
}   // namespace f4m_141e09900

// @f4 0x141e09910
namespace f4m_141e09910 {
struct Obj_141e09910
{
    void* FUN_141e09910();
};

void* Obj_141e09910::FUN_141e09910()
{
    return this;
}
}   // namespace f4m_141e09910

// @f4 0x141e09920
namespace f4m_141e09920 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4c938[];

Object* FUN_141e09920(Object* apArg1)
{
    apArg1->m0 = DAT_142c4c938;
    return apArg1;
}
}   // namespace f4m_141e09920

// @f4 0x141e09930
namespace f4m_141e09930 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4c998[];

Object* FUN_141e09930(Object* apArg1)
{
    apArg1->m0 = DAT_142c4c998;
    return apArg1;
}
}   // namespace f4m_141e09930

// @f4 0x141e09940
namespace f4m_141e09940 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};

extern unsigned char DAT_142e95528[];

Object* FUN_141e09940(Object* apArg1)
{
    apArg1->m20 = 0;
    apArg1->m0 = DAT_142e95528;
    return apArg1;
}
}   // namespace f4m_141e09940

// @f4 0x141e09960
namespace f4m_141e09960 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e09960)

struct hkMemoryAllocator_141e09960 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141e09960 {
    uint64_t f[24];
};

template <typename T>
struct hkArray_141e09960 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e09960() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e09960*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e09960<Elem_141e09960>;
}   // namespace f4m_141e09960

// @f4 0x141e099e0
namespace f4m_141e099e0 {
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

void FUN_141e099e0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e099e0

// @f4 0x141e09a30
namespace f4m_141e09a30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f97170(void* self);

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

hkObj* target_141e09a30(hkObj* self, uint32_t flags) {
    FUN_141f97170(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x120 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e09a30

// @f4 0x141e09a90
namespace f4m_141e09a90 {
// src: PC_PDB_2019 0x141e09a90

struct hkMemoryAllocator_141e09a90 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141e09a90 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141e09a90(hkArrayBase_141e09a90* self, hkMemoryAllocator_141e09a90* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 192u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141e09a90

// @f4 0x141e09af0
namespace f4m_141e09af0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e09af0)

struct hkMemoryAllocator_141e09af0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141e09af0 {
    uint64_t f[24];
};

template <typename T>
struct hkArray_141e09af0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e09af0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e09af0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e09af0<Elem_141e09af0>;
}   // namespace f4m_141e09af0

// @f4 0x141e09b80
namespace f4m_141e09b80 {
// Empty stub: returns immediately without touching any state.
void FUN_141e09b80() {
}
}   // namespace f4m_141e09b80

// @f4 0x141e09b90
namespace f4m_141e09b90 {
extern uint8_t DAT_142e957c8[];
extern uint8_t DAT_142e95828[];

void FUN_141e09b90(uint64_t *argument1,int argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e957c8);
    if (argument2 != 0) {
      *(uint8_t *)((int64_t)argument1 + 0x11) = 0;
    }
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e95828);
    if (argument2 != 0) {
      *(uint8_t *)((int64_t)argument1 + 0x11) = 2;
    }
  }
  return;
}
}   // namespace f4m_141e09b90

// @f4 0x141e09bd0
namespace f4m_141e09bd0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141e09bd0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e09bd0

// @f4 0x141e09be0
namespace f4m_141e09be0 {
extern unsigned char DAT_142e95828[];

void* FUN_141e09be0()
{
    return DAT_142e95828;
}
}   // namespace f4m_141e09be0

// @f4 0x141e09bf0
namespace f4m_141e09bf0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e09bf0() {
}
}   // namespace f4m_141e09bf0

// @f4 0x141e09c00
namespace f4m_141e09c00 {
struct Obj_141e09c00
{
    void* FUN_141e09c00();
};

void* Obj_141e09c00::FUN_141e09c00()
{
    return this;
}
}   // namespace f4m_141e09c00

// @f4 0x141e09c10
namespace f4m_141e09c10 {
struct Obj_141e09c10
{
    void* FUN_141e09c10();
};

void* Obj_141e09c10::FUN_141e09c10()
{
    return this;
}
}   // namespace f4m_141e09c10

// @f4 0x141e09c20
namespace f4m_141e09c20 {
struct Obj_141e09c20
{
    void* FUN_141e09c20();
};

void* Obj_141e09c20::FUN_141e09c20()
{
    return this;
}
}   // namespace f4m_141e09c20

// @f4 0x141e09c30
namespace f4m_141e09c30 {
extern uint8_t DAT_142e957c8[];
extern uint8_t DAT_142e95828[];

uint64_t * FUN_141e09c30(uint64_t *argument1,int argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e957c8);
  if (argument2 != 0) {
    *(uint8_t *)((int64_t)argument1 + 0x11) = 0;
  }
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e95828);
  if (argument2 != 0) {
    *(uint8_t *)((int64_t)argument1 + 0x11) = 2;
  }
  return argument1;
}
}   // namespace f4m_141e09c30

// @f4 0x141e09c60
namespace f4m_141e09c60 {
extern uint8_t DAT_142e957c8[];

uint64_t * FUN_141e09c60(uint64_t *argument1,int argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e957c8);
  if (argument2 != 0) {
    *(uint8_t *)((int64_t)argument1 + 0x11) = 0;
  }
  return argument1;
}
}   // namespace f4m_141e09c60

// @f4 0x141e09c80
namespace f4m_141e09c80 {
// src: PC_PDB_2019 0x140060630 (twin 0x141e09c80)

struct hkMemoryAllocator_141e09c80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141e09c80 {
    uint64_t f[16];
};

template <typename T>
struct hkArray_141e09c80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e09c80*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e09c80<Elem_141e09c80>;
}   // namespace f4m_141e09c80

// @f4 0x141e09d10
namespace f4m_141e09d10 {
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

void FUN_141e09d10(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e09d10

// @f4 0x141e09d60
namespace f4m_141e09d60 {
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

void FUN_141e09d60(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e09d60

// @f4 0x141e09dc0
namespace f4m_141e09dc0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f9bd60(void* self);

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

hkObj* target_141e09dc0(hkObj* self, uint32_t flags) {
    FUN_141f9bd60(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e09dc0

// @f4 0x141e09e20
namespace f4m_141e09e20 {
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

hkObj* target_141e09e20(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e09e20

// @f4 0x141e09e80
namespace f4m_141e09e80 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141e09e80)

struct hkMemoryAllocator_141e09e80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141e09e80 {
    uint64_t f[16];
};

template <typename T>
struct hkArrayBase_141e09e80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141e09e80& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141e09e80<Elem_141e09e80>;
}   // namespace f4m_141e09e80

// @f4 0x141e09ef0
namespace f4m_141e09ef0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141e09ef0)

struct hkMemoryAllocator_141e09ef0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141e09ef0 {
    uint64_t f[16];
};

template <typename T>
struct hkArray_141e09ef0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e09ef0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e09ef0<Elem_141e09ef0>;
}   // namespace f4m_141e09ef0

// @f4 0x141e09f60
namespace f4m_141e09f60 {
// Empty stub: returns immediately without touching any state.
void FUN_141e09f60() {
}
}   // namespace f4m_141e09f60

// @f4 0x141e09f70
namespace f4m_141e09f70 {
extern unsigned char DAT_1465761b0[];

void* FUN_141e09f70()
{
    return DAT_1465761b0;
}
}   // namespace f4m_141e09f70

// @f4 0x141e09f80
namespace f4m_141e09f80 {
extern uint8_t DAT_142e957c8[];
extern uint8_t DAT_142e95958[];

void FUN_141e09f80(uint64_t *argument1,int argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e957c8);
    if (argument2 != 0) {
      *(uint8_t *)((int64_t)argument1 + 0x11) = 0;
    }
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e95958);
    if (argument2 != 0) {
      *(uint8_t *)((int64_t)argument1 + 0x11) = 1;
    }
  }
  return;
}
}   // namespace f4m_141e09f80

// @f4 0x141e09fc0
namespace f4m_141e09fc0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141e09fc0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e09fc0

// @f4 0x141e09fd0
namespace f4m_141e09fd0 {
extern unsigned char DAT_142e95958[];

void* FUN_141e09fd0()
{
    return DAT_142e95958;
}
}   // namespace f4m_141e09fd0

// @f4 0x141e09fe0
namespace f4m_141e09fe0 {
extern uint8_t DAT_142e957c8[];
extern uint8_t DAT_142e95958[];

uint64_t * FUN_141e09fe0(uint64_t *argument1,int argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e957c8);
  if (argument2 != 0) {
    *(uint8_t *)((int64_t)argument1 + 0x11) = 0;
  }
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e95958);
  if (argument2 != 0) {
    *(uint8_t *)((int64_t)argument1 + 0x11) = 1;
  }
  return argument1;
}
}   // namespace f4m_141e09fe0
