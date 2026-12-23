// src/f4staging/f4blk_141e00000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>

// @f4 0x141e07000
namespace f4m_141e07000 {
void FUN_1416a3fc0(void* self);

extern char DAT_142c4a7c0;
extern uint32_t DAT_145b02960;

struct Object_141e07000
{
    void* vtable;
    char unk08[0x2];
    uint16_t unk0a;
};

struct TlsHolder_141e07000
{
    char pad00[0x58];
    void* unk58;
};

struct TlsVtable_141e07000
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

Object_141e07000* FUN_141e07000(Object_141e07000* self, int flags)
{
    FUN_1416a3fc0((char*)self + 0x10);
    self->vtable = &DAT_142c4a7c0;

    if (flags & 1)
    {
        uint32_t size = 0x110;
        uint16_t stored = self->unk0a;
        if (stored != 0xffff)
            size = stored;

        TlsHolder_141e07000* holder = (TlsHolder_141e07000*)TlsGetValue(DAT_145b02960);
        TlsVtable_141e07000* vtbl = (TlsVtable_141e07000*)holder->unk58;
        vtbl->unk10(self, size);
    }

    return self;
}
}   // namespace f4m_141e07000

// @f4 0x141e070a0
namespace f4m_141e070a0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e070a0() {
}
}   // namespace f4m_141e070a0

// @f4 0x141e070b0
namespace f4m_141e070b0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e070b0() {
}
}   // namespace f4m_141e070b0

// @f4 0x141e070c0
namespace f4m_141e070c0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e070c0() {
}
}   // namespace f4m_141e070c0

// @f4 0x141e070d0
namespace f4m_141e070d0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e070d0() {
}
}   // namespace f4m_141e070d0

// @f4 0x141e070e0
namespace f4m_141e070e0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e070e0() {
}
}   // namespace f4m_141e070e0

// @f4 0x141e070f0
namespace f4m_141e070f0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e070f0() {
}
}   // namespace f4m_141e070f0

// @f4 0x141e07100
namespace f4m_141e07100 {
struct Obj_141e07100
{
    void* FUN_141e07100();
};

void* Obj_141e07100::FUN_141e07100()
{
    return this;
}
}   // namespace f4m_141e07100

// @f4 0x141e07110
namespace f4m_141e07110 {
// src: PC_PDB_2019 0x141e07110
class hkFinishLoadedObjectFlag { public: int m_finishing; };
namespace hclBufferLayout {
class Slot {
public:
    Slot(class hkFinishLoadedObjectFlag);
};
}

hclBufferLayout::Slot::Slot(class hkFinishLoadedObjectFlag)
{
}
}   // namespace f4m_141e07110

// @f4 0x141e07120
namespace f4m_141e07120 {
// src: PC_PDB_2019 0x141e07120
class hclBufferLayout {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hclBufferLayout::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e07120

// @f4 0x141e07130
namespace f4m_141e07130 {
// src: PC_PDB_2019 0x141e07130
namespace hclBufferLayout {
class Slot {
public:
    static void * operator new(unsigned __int64, void *);
};
}

void * hclBufferLayout::Slot::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e07130

// @f4 0x141e07140
namespace f4m_141e07140 {
void* FUN_141e07140(__int64, void* p)
{
    return p;
}
}   // namespace f4m_141e07140

// @f4 0x141e07150
namespace f4m_141e07150 {
extern unsigned char DAT_146575470[];

void* FUN_141e07150()
{
    return DAT_146575470;
}
}   // namespace f4m_141e07150

// @f4 0x141e07160
namespace f4m_141e07160 {
// Empty stub: returns immediately without touching any state.
void FUN_141e07160() {
}
}   // namespace f4m_141e07160

// @f4 0x141e07170
namespace f4m_141e07170 {
extern unsigned char DAT_1465754c0[];

void* FUN_141e07170()
{
    return DAT_1465754c0;
}
}   // namespace f4m_141e07170

// @f4 0x141e07180
namespace f4m_141e07180 {
extern unsigned char DAT_146575590[];

void* FUN_141e07180()
{
    return DAT_146575590;
}
}   // namespace f4m_141e07180

// @f4 0x141e07190
namespace f4m_141e07190 {
extern unsigned char DAT_146575510[];

void* FUN_141e07190()
{
    return DAT_146575510;
}
}   // namespace f4m_141e07190

// @f4 0x141e071a0
namespace f4m_141e071a0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e071a0() {
}
}   // namespace f4m_141e071a0

// @f4 0x141e071b0
namespace f4m_141e071b0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e071b0() {
}
}   // namespace f4m_141e071b0

// @f4 0x141e071c0
namespace f4m_141e071c0 {
extern uint8_t DAT_142e92598;

void FUN_141e071c0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e92598;
    }
}
}   // namespace f4m_141e071c0

// @f4 0x141e071e0
namespace f4m_141e071e0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141e071e0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e071e0

// @f4 0x141e071f0
namespace f4m_141e071f0 {
extern unsigned char DAT_142e92598[];

void* FUN_141e071f0()
{
    return DAT_142e92598;
}
}   // namespace f4m_141e071f0

// @f4 0x141e07200
namespace f4m_141e07200 {
extern uint8_t DAT_142e92570;

void FUN_141e07200(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e92570;
    }
}
}   // namespace f4m_141e07200

// @f4 0x141e07220
namespace f4m_141e07220 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141e07220(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e07220

// @f4 0x141e07230
namespace f4m_141e07230 {
extern unsigned char DAT_142e92570[];

void* FUN_141e07230()
{
    return DAT_142e92570;
}
}   // namespace f4m_141e07230

// @f4 0x141e07240
namespace f4m_141e07240 {
// Empty stub: returns immediately without touching any state.
void FUN_141e07240() {
}
}   // namespace f4m_141e07240

// @f4 0x141e07250
namespace f4m_141e07250 {
// Empty stub: returns immediately without touching any state.
void FUN_141e07250() {
}
}   // namespace f4m_141e07250

// @f4 0x141e07260
namespace f4m_141e07260 {
struct Obj_141e07260
{
    void* FUN_141e07260();
};

void* Obj_141e07260::FUN_141e07260()
{
    return this;
}
}   // namespace f4m_141e07260

// @f4 0x141e07270
namespace f4m_141e07270 {
struct Obj_141e07270
{
    void* FUN_141e07270();
};

void* Obj_141e07270::FUN_141e07270()
{
    return this;
}
}   // namespace f4m_141e07270

// @f4 0x141e07280
namespace f4m_141e07280 {
// src: PC_PDB_2019 0x141e07280
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hknpTyremarkPoint {
public:
    hknpTyremarkPoint(class hkFinishLoadedObjectFlag);
};

hknpTyremarkPoint::hknpTyremarkPoint(class hkFinishLoadedObjectFlag)
{
}
}   // namespace f4m_141e07280

// @f4 0x141e07290
namespace f4m_141e07290 {
struct Obj_141e07290
{
    void* FUN_141e07290();
};

void* Obj_141e07290::FUN_141e07290()
{
    return this;
}
}   // namespace f4m_141e07290

// @f4 0x141e072a0
namespace f4m_141e072a0 {
struct Obj_141e072a0
{
    void* FUN_141e072a0();
};

void* Obj_141e072a0::FUN_141e072a0()
{
    return this;
}
}   // namespace f4m_141e072a0

// @f4 0x141e072b0
namespace f4m_141e072b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e92598[];

Object* FUN_141e072b0(Object* apArg1)
{
    apArg1->m0 = DAT_142e92598;
    return apArg1;
}
}   // namespace f4m_141e072b0

// @f4 0x141e072c0
namespace f4m_141e072c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e92570[];

Object* FUN_141e072c0(Object* apArg1)
{
    apArg1->m0 = DAT_142e92570;
    return apArg1;
}
}   // namespace f4m_141e072c0

// @f4 0x141e072d0
namespace f4m_141e072d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141e072d0)

struct hkMemoryAllocator_141e072d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141e072d0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141e072d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e072d0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e072d0<Elem_141e072d0>;
}   // namespace f4m_141e072d0

// @f4 0x141e07330
namespace f4m_141e07330 {
// src: PC_PDB_2019 0x140060630 (twin 0x141e07330)

struct hkMemoryAllocator_141e07330 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141e07330 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141e07330 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e07330*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e07330<Elem_141e07330>;
}   // namespace f4m_141e07330

// @f4 0x141e073b0
namespace f4m_141e073b0 {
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
extern unsigned char DAT_142e92570[];
extern unsigned char DAT_14382a4d0[];

void* FUN_141e073b0(Object* apArg1)
{
    apArg1->m0 = DAT_142e92570;
    int value = (&apArg1->m24)[0];
    apArg1->m20 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m18, (value & 0x3fffffff) * 0x20);
    }
    apArg1->m18 = 0;
    apArg1->m24 = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e073b0

// @f4 0x141e07450
namespace f4m_141e07450 {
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

void FUN_141e07450(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e07450

// @f4 0x141e074a0
namespace f4m_141e074a0 {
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

void FUN_141e074a0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e074a0

// @f4 0x141e074f0
namespace f4m_141e074f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f948f0(void* self);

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

hkObj* target_141e074f0(hkObj* self, uint32_t flags) {
    FUN_141f948f0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e074f0

// @f4 0x141e07600
namespace f4m_141e07600 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_141e07600(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141e07600

// @f4 0x141e07660
namespace f4m_141e07660 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141e07660)

struct hkMemoryAllocator_141e07660 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141e07660 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141e07660 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141e07660& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141e07660<Elem_141e07660>;
}   // namespace f4m_141e07660

// @f4 0x141e076e0
namespace f4m_141e076e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141e076e0)

struct hkMemoryAllocator_141e076e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141e076e0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141e076e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e076e0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e076e0<Elem_141e076e0>;
}   // namespace f4m_141e076e0

// @f4 0x141e07740
namespace f4m_141e07740 {
// src: PC_PDB_2019 0x140060630 (twin 0x141e07740)

struct hkMemoryAllocator_141e07740 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141e07740 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141e07740 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e07740*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e07740<Elem_141e07740>;
}   // namespace f4m_141e07740

// @f4 0x141e077e0
namespace f4m_141e077e0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e077e0() {
}
}   // namespace f4m_141e077e0

// @f4 0x141e077f0
namespace f4m_141e077f0 {
extern uint8_t DAT_142e89f08[];
extern uint8_t DAT_142e92d50[];

void FUN_141e077f0(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e92d50);
    argument1[0x16] = reinterpret_cast<uint64_t>(DAT_142e89f08);
  }
  return;
}
}   // namespace f4m_141e077f0

// @f4 0x141e07820
namespace f4m_141e07820 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141e07820(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e07820

// @f4 0x141e07830
namespace f4m_141e07830 {
extern unsigned char DAT_142e92d50[];

void* FUN_141e07830()
{
    return DAT_142e92d50;
}
}   // namespace f4m_141e07830

// @f4 0x141e07840
namespace f4m_141e07840 {
// Empty stub: returns immediately without touching any state.
void FUN_141e07840() {
}
}   // namespace f4m_141e07840

// @f4 0x141e07850
namespace f4m_141e07850 {
// Empty stub: returns immediately without touching any state.
void FUN_141e07850() {
}
}   // namespace f4m_141e07850

// @f4 0x141e07860
namespace f4m_141e07860 {
struct Obj_141e07860
{
    void* FUN_141e07860();
};

void* Obj_141e07860::FUN_141e07860()
{
    return this;
}
}   // namespace f4m_141e07860

// @f4 0x141e07870
namespace f4m_141e07870 {
struct Obj_141e07870
{
    void* FUN_141e07870();
};

void* Obj_141e07870::FUN_141e07870()
{
    return this;
}
}   // namespace f4m_141e07870

// @f4 0x141e07880
namespace f4m_141e07880 {
struct Obj_141e07880
{
    void* FUN_141e07880();
};

void* Obj_141e07880::FUN_141e07880()
{
    return this;
}
}   // namespace f4m_141e07880

// @f4 0x141e07890
namespace f4m_141e07890 {
struct Obj_141e07890
{
    void* FUN_141e07890();
};

void* Obj_141e07890::FUN_141e07890()
{
    return this;
}
}   // namespace f4m_141e07890

// @f4 0x141e078a0
namespace f4m_141e078a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xa8];
    void* mb0; // +0xb0
};

extern unsigned char DAT_142e89f08[];
extern unsigned char DAT_142e92d50[];

Object* FUN_141e078a0(Object* apArg1)
{
    apArg1->m0 = DAT_142e92d50;
    apArg1->mb0 = DAT_142e89f08;
    return apArg1;
}
}   // namespace f4m_141e078a0

// @f4 0x141e078c0
namespace f4m_141e078c0 {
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

extern Allocator_1416dd8e0 DAT_14382a4d0;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_141e078c0(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141e078c0

// @f4 0x141e07920
namespace f4m_141e07920 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e07920)

struct hkMemoryAllocator_141e07920 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141e07920 {
    uint64_t f[5];
};

template <typename T>
struct hkArray_141e07920 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e07920() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e07920*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e07920<Elem_141e07920>;
}   // namespace f4m_141e07920

// @f4 0x141e07a70
namespace f4m_141e07a70 {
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

void FUN_141e07a70(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e07a70

// @f4 0x141e07ac0
namespace f4m_141e07ac0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141e079a0(void* self);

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

hkObj* target_141e07ac0(hkObj* self, uint32_t flags) {
    FUN_141e079a0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x1b0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e07ac0

// @f4 0x141e07b20
namespace f4m_141e07b20 {
// src: PC_PDB_2019 0x141e07b20
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct FlagByte_141e07b20
{
	char m_pad[1];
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

template class hkArrayBase<FlagByte_141e07b20>;
}   // namespace f4m_141e07b20

// @f4 0x141e07b80
namespace f4m_141e07b80 {
class Allocator_141e07b80 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Buffer_141e07b80 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_141e07b80(Buffer_141e07b80* buffer, Allocator_141e07b80* allocator)
{
    buffer->field08 = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 40;
        allocator->unk20(buffer->data, bytes);
    }
    int32_t* countSlot = &buffer->count;
    void** dataSlot = &buffer->data;
    *countSlot = static_cast<int32_t>(0x80000000u);
    *dataSlot = 0;
}
}   // namespace f4m_141e07b80

// @f4 0x141e07bf0
namespace f4m_141e07bf0 {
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

extern Allocator_1416dd8e0 DAT_14382a4d0;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_141e07bf0(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141e07bf0

// @f4 0x141e07c50
namespace f4m_141e07c50 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e07c50)

struct hkMemoryAllocator_141e07c50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141e07c50 {
    uint64_t f[5];
};

template <typename T>
struct hkArray_141e07c50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e07c50() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e07c50*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e07c50<Elem_141e07c50>;
}   // namespace f4m_141e07c50

// @f4 0x141e07ce0
namespace f4m_141e07ce0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e92f48;

void FUN_141e07ce0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e92f48;
    }
}
}   // namespace f4m_141e07ce0

// @f4 0x141e07d00
namespace f4m_141e07d00 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e07d00(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e07d00

// @f4 0x141e07d10
namespace f4m_141e07d10 {
extern unsigned char DAT_142e92f48[];

void* FUN_141e07d10()
{
    return DAT_142e92f48;
}
}   // namespace f4m_141e07d10

// @f4 0x141e07d20
namespace f4m_141e07d20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e92f10[];

Object* FUN_141e07d20(Object* apArg1)
{
    apArg1->m0 = DAT_142e92f10;
    return apArg1;
}
}   // namespace f4m_141e07d20

// @f4 0x141e07d30
namespace f4m_141e07d30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e92f48[];

Object* FUN_141e07d30(Object* apArg1)
{
    apArg1->m0 = DAT_142e92f48;
    return apArg1;
}
}   // namespace f4m_141e07d30

// @f4 0x141e07d40
namespace f4m_141e07d40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141e07d40(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e07d40

// @f4 0x141e07d50
namespace f4m_141e07d50 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141e07d50(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e07d50

// @f4 0x141e07d60
namespace f4m_141e07d60 {
// src: PC_PDB_2019 0x141e07d60
class hknpVehicleDefaultAerodynamics {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpVehicleDefaultAerodynamics::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e07d60

// @f4 0x141e07d70
namespace f4m_141e07d70 {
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

void FUN_141e07d70(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e07d70

// @f4 0x141e07dc0
namespace f4m_141e07dc0 {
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

void FUN_141e07dc0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e07dc0

// @f4 0x141e07e10
namespace f4m_141e07e10 {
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

hkObj* target_141e07e10(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e07e10

// @f4 0x141e07e70
namespace f4m_141e07e70 {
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

hkObj* target_141e07e70(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e07e70

// @f4 0x141e07ef0
namespace f4m_141e07ef0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e93238;

void FUN_141e07ef0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e93238;
    }
}
}   // namespace f4m_141e07ef0

// @f4 0x141e07f10
namespace f4m_141e07f10 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e07f10(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e07f10

// @f4 0x141e07f20
namespace f4m_141e07f20 {
extern unsigned char DAT_142e93238[];

void* FUN_141e07f20()
{
    return DAT_142e93238;
}
}   // namespace f4m_141e07f20

// @f4 0x141e07f30
namespace f4m_141e07f30 {
extern uint8_t DAT_142e93200;

void FUN_141e07f30(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e93200;
    }
}
}   // namespace f4m_141e07f30

// @f4 0x141e07f50
namespace f4m_141e07f50 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141e07f50(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e07f50

// @f4 0x141e07f60
namespace f4m_141e07f60 {
extern unsigned char DAT_142e93200[];

void* FUN_141e07f60()
{
    return DAT_142e93200;
}
}   // namespace f4m_141e07f60

// @f4 0x141e07f70
namespace f4m_141e07f70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e93238[];

Object* FUN_141e07f70(Object* apArg1)
{
    apArg1->m0 = DAT_142e93238;
    return apArg1;
}
}   // namespace f4m_141e07f70

// @f4 0x141e07f80
namespace f4m_141e07f80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e931d0[];

Object* FUN_141e07f80(Object* apArg1)
{
    apArg1->m0 = DAT_142e931d0;
    return apArg1;
}
}   // namespace f4m_141e07f80

// @f4 0x141e07f90
namespace f4m_141e07f90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e93200[];

Object* FUN_141e07f90(Object* apArg1)
{
    apArg1->m0 = DAT_142e93200;
    return apArg1;
}
}   // namespace f4m_141e07f90

// @f4 0x141e07fa0
namespace f4m_141e07fa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e931a0[];

Object* FUN_141e07fa0(Object* apArg1)
{
    apArg1->m0 = DAT_142e931a0;
    return apArg1;
}
}   // namespace f4m_141e07fa0

// @f4 0x141e07fb0
namespace f4m_141e07fb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141e07fb0(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e07fb0

// @f4 0x141e07fc0
namespace f4m_141e07fc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141e07fc0(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e07fc0

// @f4 0x141e07fd0
namespace f4m_141e07fd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141e07fd0(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e07fd0

// @f4 0x141e07fe0
namespace f4m_141e07fe0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141e07fe0(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e07fe0

// @f4 0x141e07ff0
namespace f4m_141e07ff0 {
// src: PC_PDB_2019 0x141e07ff0
class hknpVehicleDriverInputAnalogStatus {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpVehicleDriverInputAnalogStatus::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e07ff0
