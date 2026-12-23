// src/f4staging/f4blk_141e00000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141e08000
namespace f4m_141e08000 {
void* FUN_141e08000(__int64, void* p)
{
    return p;
}
}   // namespace f4m_141e08000

// @f4 0x141e08010
namespace f4m_141e08010 {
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

void FUN_141e08010(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e08010

// @f4 0x141e08060
namespace f4m_141e08060 {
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

void FUN_141e08060(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e08060

// @f4 0x141e080b0
namespace f4m_141e080b0 {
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

void FUN_141e080b0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e080b0

// @f4 0x141e08100
namespace f4m_141e08100 {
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

void FUN_141e08100(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e08100

// @f4 0x141e08150
namespace f4m_141e08150 {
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

hkObj* target_141e08150(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e08150

// @f4 0x141e081b0
namespace f4m_141e081b0 {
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

hkObj* target_141e081b0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e081b0

// @f4 0x141e08210
namespace f4m_141e08210 {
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

hkObj* target_141e08210(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e08210

// @f4 0x141e08270
namespace f4m_141e08270 {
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

hkObj* target_141e08270(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e08270

// @f4 0x141e082f0
namespace f4m_141e082f0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e082f0() {
}
}   // namespace f4m_141e082f0

// @f4 0x141e08300
namespace f4m_141e08300 {
extern uint8_t DAT_142e934a0;

void FUN_141e08300(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e934a0;
    }
}
}   // namespace f4m_141e08300

// @f4 0x141e08320
namespace f4m_141e08320 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141e08320(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e08320

// @f4 0x141e08330
namespace f4m_141e08330 {
extern unsigned char DAT_142e934a0[];

void* FUN_141e08330()
{
    return DAT_142e934a0;
}
}   // namespace f4m_141e08330

// @f4 0x141e08340
namespace f4m_141e08340 {
// Empty stub: returns immediately without touching any state.
void FUN_141e08340() {
}
}   // namespace f4m_141e08340

// @f4 0x141e08350
namespace f4m_141e08350 {
struct Obj_141e08350
{
    void* FUN_141e08350();
};

void* Obj_141e08350::FUN_141e08350()
{
    return this;
}
}   // namespace f4m_141e08350

// @f4 0x141e08360
namespace f4m_141e08360 {
struct Obj_141e08360
{
    void* FUN_141e08360();
};

void* Obj_141e08360::FUN_141e08360()
{
    return this;
}
}   // namespace f4m_141e08360

// @f4 0x141e08370
namespace f4m_141e08370 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e93470[];

Object* FUN_141e08370(Object* apArg1)
{
    apArg1->m0 = DAT_142e93470;
    return apArg1;
}
}   // namespace f4m_141e08370

// @f4 0x141e08380
namespace f4m_141e08380 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e934a0[];

Object* FUN_141e08380(Object* apArg1)
{
    apArg1->m0 = DAT_142e934a0;
    return apArg1;
}
}   // namespace f4m_141e08380

// @f4 0x141e08390
namespace f4m_141e08390 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e08390)

struct hkMemoryAllocator_141e08390 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141e08390 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_141e08390 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e08390() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e08390*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e08390<Elem_141e08390>;
}   // namespace f4m_141e08390

// @f4 0x141e08410
namespace f4m_141e08410 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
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
extern unsigned char DAT_14382a4d0[];

void* FUN_141e08410(Object* apArg1)
{
    int value = apArg1->m1c;
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m10, ((value & 0x3fffffff) + (value & 0x3fffffff) * 2) * 4);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e08410

// @f4 0x141e08480
namespace f4m_141e08480 {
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

void FUN_141e08480(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e08480

// @f4 0x141e084d0
namespace f4m_141e084d0 {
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

void FUN_141e084d0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e084d0

// @f4 0x141e08520
namespace f4m_141e08520 {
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

hkObj* target_141e08520(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e08520

// @f4 0x141e08620
namespace f4m_141e08620 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* ptr, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* ptr, int numBytes);
};

namespace hknpVehicleDefaultBrake
{
struct WheelBrakingProperties;
}

template <class T> class hkArrayBase
{
public:
    T* m_data;                // 0x00
    int m_size;               // 0x08
    int m_capacityAndFlags;   // 0x0c

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141e08620
template <>
void hkArrayBase<hknpVehicleDefaultBrake::WheelBrakingProperties>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0)
    {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * 12);
    }
    m_data = nullptr;
    m_capacityAndFlags = (int)0x80000000u;
}
}   // namespace f4m_141e08620

// @f4 0x141e08680
namespace f4m_141e08680 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e08680)

struct hkMemoryAllocator_141e08680 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141e08680 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_141e08680 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e08680() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e08680*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e08680<Elem_141e08680>;
}   // namespace f4m_141e08680

// @f4 0x141e08700
namespace f4m_141e08700 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e93800;

void FUN_141e08700(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e93800;
    }
}
}   // namespace f4m_141e08700

// @f4 0x141e08720
namespace f4m_141e08720 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e08720(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e08720

// @f4 0x141e08730
namespace f4m_141e08730 {
extern unsigned char DAT_142e93800[];

void* FUN_141e08730()
{
    return DAT_142e93800;
}
}   // namespace f4m_141e08730

// @f4 0x141e08740
namespace f4m_141e08740 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e93800[];

Object* FUN_141e08740(Object* apArg1)
{
    apArg1->m0 = DAT_142e93800;
    return apArg1;
}
}   // namespace f4m_141e08740

// @f4 0x141e08750
namespace f4m_141e08750 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e937d0[];

Object* FUN_141e08750(Object* apArg1)
{
    apArg1->m0 = DAT_142e937d0;
    return apArg1;
}
}   // namespace f4m_141e08750

// @f4 0x141e08760
namespace f4m_141e08760 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141e08760(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e08760

// @f4 0x141e08770
namespace f4m_141e08770 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141e08770(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e08770

// @f4 0x141e08780
namespace f4m_141e08780 {
// src: PC_PDB_2019 0x141e08780
class hknpVehicleDefaultEngine {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpVehicleDefaultEngine::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e08780

// @f4 0x141e08790
namespace f4m_141e08790 {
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

void FUN_141e08790(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e08790

// @f4 0x141e087e0
namespace f4m_141e087e0 {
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

void FUN_141e087e0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e087e0

// @f4 0x141e08830
namespace f4m_141e08830 {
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

hkObj* target_141e08830(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e08830

// @f4 0x141e08890
namespace f4m_141e08890 {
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

hkObj* target_141e08890(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e08890

// @f4 0x141e08900
namespace f4m_141e08900 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e93968;

void FUN_141e08900(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e93968;
    }
}
}   // namespace f4m_141e08900

// @f4 0x141e08920
namespace f4m_141e08920 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e08920(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e08920

// @f4 0x141e08930
namespace f4m_141e08930 {
extern unsigned char DAT_142e93968[];

void* FUN_141e08930()
{
    return DAT_142e93968;
}
}   // namespace f4m_141e08930

// @f4 0x141e08940
namespace f4m_141e08940 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e93968[];

Object* FUN_141e08940(Object* apArg1)
{
    apArg1->m0 = DAT_142e93968;
    return apArg1;
}
}   // namespace f4m_141e08940

// @f4 0x141e08950
namespace f4m_141e08950 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e93938[];

Object* FUN_141e08950(Object* apArg1)
{
    apArg1->m0 = DAT_142e93938;
    return apArg1;
}
}   // namespace f4m_141e08950

// @f4 0x141e08960
namespace f4m_141e08960 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_14382a4d0[];

void* FUN_141e08960(Object* apArg1)
{
    int value = apArg1->m24;
    apArg1->m20 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m18, value & 0x3fffffff);
    }
    apArg1->m18 = 0;
    apArg1->m24 = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e08960

// @f4 0x141e089e0
namespace f4m_141e089e0 {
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

void FUN_141e089e0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e089e0

// @f4 0x141e08a30
namespace f4m_141e08a30 {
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

void FUN_141e08a30(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e08a30

// @f4 0x141e08b20
namespace f4m_141e08b20 {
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

hkObj* target_141e08b20(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e08b20

// @f4 0x141e08c50
namespace f4m_141e08c50 {
// Empty stub: returns immediately without touching any state.
void FUN_141e08c50() {
}
}   // namespace f4m_141e08c50

// @f4 0x141e08c60
namespace f4m_141e08c60 {
// Empty stub: returns immediately without touching any state.
void FUN_141e08c60() {
}
}   // namespace f4m_141e08c60

// @f4 0x141e08c70
namespace f4m_141e08c70 {
// Empty stub: returns immediately without touching any state.
void FUN_141e08c70() {
}
}   // namespace f4m_141e08c70

// @f4 0x141e08c80
namespace f4m_141e08c80 {
// Empty stub: returns immediately without touching any state.
void FUN_141e08c80() {
}
}   // namespace f4m_141e08c80

// @f4 0x141e08c90
namespace f4m_141e08c90 {
// Empty stub: returns immediately without touching any state.
void FUN_141e08c90() {
}
}   // namespace f4m_141e08c90

// @f4 0x141e08ca0
namespace f4m_141e08ca0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e08ca0() {
}
}   // namespace f4m_141e08ca0

// @f4 0x141e08cb0
namespace f4m_141e08cb0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e08cb0() {
}
}   // namespace f4m_141e08cb0

// @f4 0x141e08cc0
namespace f4m_141e08cc0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e08cc0() {
}
}   // namespace f4m_141e08cc0

// @f4 0x141e08cd0
namespace f4m_141e08cd0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e08cd0() {
}
}   // namespace f4m_141e08cd0

// @f4 0x141e08ce0
namespace f4m_141e08ce0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e08ce0() {
}
}   // namespace f4m_141e08ce0

// @f4 0x141e08cf0
namespace f4m_141e08cf0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e08cf0() {
}
}   // namespace f4m_141e08cf0

// @f4 0x141e08d00
namespace f4m_141e08d00 {
// Empty stub: returns immediately without touching any state.
void FUN_141e08d00() {
}
}   // namespace f4m_141e08d00

// @f4 0x141e08d10
namespace f4m_141e08d10 {
// Empty stub: returns immediately without touching any state.
void FUN_141e08d10() {
}
}   // namespace f4m_141e08d10

// @f4 0x141e08d20
namespace f4m_141e08d20 {
void FUN_141dfd3a0();

void FUN_141e08d20(void)
{
    FUN_141dfd3a0();
    return;
}
}   // namespace f4m_141e08d20

// @f4 0x141e08d30
namespace f4m_141e08d30 {
// src: PC_PDB_2019 0x141e08d30
class hclObjectSpaceDeformer {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hclObjectSpaceDeformer::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e08d30

// @f4 0x141e08d40
namespace f4m_141e08d40 {
extern uint32_t DAT_145b02960;
extern void *DAT_142c175d0;

struct DeferredTask_141e08d40
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct ThreadContext_141e08d40
{
    uint8_t unk00[0x58];
    DeferredTask_141e08d40* unk58;
};

void FUN_141e08d40(DeferredTask_141e08d40* task)
{
    if (task == 0)
        return;
    void* tls = ((void* (*)(uint32_t))DAT_142c175d0)(DAT_145b02960);
    ThreadContext_141e08d40* context = (ThreadContext_141e08d40*)tls;
    DeferredTask_141e08d40* queue = context->unk58;
    void** vtable = *(void***)queue;
    ((void (__stdcall *)(DeferredTask_141e08d40*, DeferredTask_141e08d40*, uint32_t))vtable[2])(queue, task, 0x58);
}
}   // namespace f4m_141e08d40

// @f4 0x141e08d80
namespace f4m_141e08d80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141dfd3a0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141e08d80(void* self, uint32_t flags) {
    FUN_141dfd3a0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x58);
    }
    return self;
}
}   // namespace f4m_141e08d80

// @f4 0x141e08df0
namespace f4m_141e08df0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e08df0() {
}
}   // namespace f4m_141e08df0

// @f4 0x141e08e00
namespace f4m_141e08e00 {
extern uint8_t DAT_142e94640;

void FUN_141e08e00(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e94640;
    }
}
}   // namespace f4m_141e08e00

// @f4 0x141e08e20
namespace f4m_141e08e20 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141e08e20(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e08e20

// @f4 0x141e08e30
namespace f4m_141e08e30 {
extern unsigned char DAT_142e94640[];

void* FUN_141e08e30()
{
    return DAT_142e94640;
}
}   // namespace f4m_141e08e30

// @f4 0x141e08e40
namespace f4m_141e08e40 {
// Empty stub: returns immediately without touching any state.
void FUN_141e08e40() {
}
}   // namespace f4m_141e08e40

// @f4 0x141e08e50
namespace f4m_141e08e50 {
// Empty stub: returns immediately without touching any state.
void FUN_141e08e50() {
}
}   // namespace f4m_141e08e50

// @f4 0x141e08e60
namespace f4m_141e08e60 {
struct Obj_141e08e60
{
    void* FUN_141e08e60();
};

void* Obj_141e08e60::FUN_141e08e60()
{
    return this;
}
}   // namespace f4m_141e08e60

// @f4 0x141e08e70
namespace f4m_141e08e70 {
struct Obj_141e08e70
{
    void* FUN_141e08e70();
};

void* Obj_141e08e70::FUN_141e08e70()
{
    return this;
}
}   // namespace f4m_141e08e70

// @f4 0x141e08e80
namespace f4m_141e08e80 {
struct Obj_141e08e80
{
    void* FUN_141e08e80();
};

void* Obj_141e08e80::FUN_141e08e80()
{
    return this;
}
}   // namespace f4m_141e08e80

// @f4 0x141e08e90
namespace f4m_141e08e90 {
struct Obj_141e08e90
{
    void* FUN_141e08e90();
};

void* Obj_141e08e90::FUN_141e08e90()
{
    return this;
}
}   // namespace f4m_141e08e90

// @f4 0x141e08ea0
namespace f4m_141e08ea0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e94640[];

Object* FUN_141e08ea0(Object* apArg1)
{
    apArg1->m0 = DAT_142e94640;
    return apArg1;
}
}   // namespace f4m_141e08ea0

// @f4 0x141e08eb0
namespace f4m_141e08eb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e94610[];

Object* FUN_141e08eb0(Object* apArg1)
{
    apArg1->m0 = DAT_142e94610;
    return apArg1;
}
}   // namespace f4m_141e08eb0

// @f4 0x141e08ec0
namespace f4m_141e08ec0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e08ec0)

struct hkMemoryAllocator_141e08ec0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141e08ec0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141e08ec0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e08ec0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e08ec0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e08ec0<Elem_141e08ec0>;
}   // namespace f4m_141e08ec0

// @f4 0x141e08f20
namespace f4m_141e08f20 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e08f20)

struct hkMemoryAllocator_141e08f20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141e08f20 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_141e08f20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e08f20() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e08f20*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e08f20<Elem_141e08f20>;
}   // namespace f4m_141e08f20

// @f4 0x141e08fa0
namespace f4m_141e08fa0 {
class Allocator;

class Allocator_141e08fa0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;
extern char DAT_142c4a7c0;

struct BufferBlock_141e08fa0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

struct DoubleBuffer_141e08fa0 {
    const void* const* vtable;
    uint64_t unk08;
    BufferBlock_141e08fa0 blockA;
    BufferBlock_141e08fa0 blockB;
};

static void FreeBlock_141e08fa0(BufferBlock_141e08fa0* block, uint32_t itemSize)
{
    int32_t count = block->count;
    block->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * itemSize;
        Allocator_141e08fa0* allocator = reinterpret_cast<Allocator_141e08fa0*>(&DAT_14382a4d0);
        allocator->unk20(block->data, bytes);
    }
    block->data = 0;
    block->count = static_cast<int32_t>(0x80000000u);
}

void FUN_141e08fa0(DoubleBuffer_141e08fa0* object)
{
    FreeBlock_141e08fa0(&object->blockB, 12);
    FreeBlock_141e08fa0(&object->blockA, 48);
    object->vtable = reinterpret_cast<const void* const*>(&DAT_142c4a7c0);
}
}   // namespace f4m_141e08fa0
