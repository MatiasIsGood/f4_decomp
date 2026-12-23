// src/f4staging/f4blk_141de0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>

// @f4 0x141dee010
namespace f4m_141dee010 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dee010(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dee010

// @f4 0x141dee020
namespace f4m_141dee020 {
void FUN_141f4b280(void* buffer, uint32_t zero);

void* FUN_141dee020()
{
    uint8_t buffer[0x5b8];
    FUN_141f4b280(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141dee020

// @f4 0x141dee050
namespace f4m_141dee050 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f49ae0(void* apThis);

void FUN_141dee050(void* apThis)
{
	if (apThis)
		FUN_141f49ae0(apThis);
}
}   // namespace f4m_141dee050

// @f4 0x141dee070
namespace f4m_141dee070 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dee070(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dee070

// @f4 0x141dee080
namespace f4m_141dee080 {
void FUN_141f49ae0(void* buffer, int value);

void* FUN_141dee080()
{
    uint8_t buffer[0x178];
    FUN_141f49ae0(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141dee080

// @f4 0x141dee0b0
namespace f4m_141dee0b0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f49940(void* apThis);

void FUN_141dee0b0(void* apThis)
{
	if (apThis)
		FUN_141f49940(apThis);
}
}   // namespace f4m_141dee0b0

// @f4 0x141dee0d0
namespace f4m_141dee0d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dee0d0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dee0d0

// @f4 0x141dee0e0
namespace f4m_141dee0e0 {
// src: REASONED - constructs an hkbCustomTestGeneratorHiddenTypes on the stack (zeroed finish flag)
// and returns the pointer-sized field at its start. Its constructor is not named in the shared map.

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkbCustomTestGeneratorHiddenTypes
{
public:
    void *m_first;          // 0x00
    __int64 m_rest[0x12];   // 0x08
};

void FUN_141f49940(void *pThis, hkFinishLoadedObjectFlag flag);

void *FUN_141dee0e0()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbCustomTestGeneratorHiddenTypes tmp;
    FUN_141f49940(&tmp, flag);
    return tmp.m_first;
}
}   // namespace f4m_141dee0e0

// @f4 0x141dee110
namespace f4m_141dee110 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f4af90(void* apThis);

void FUN_141dee110(void* apThis)
{
	if (apThis)
		FUN_141f4af90(apThis);
}
}   // namespace f4m_141dee110

// @f4 0x141dee130
namespace f4m_141dee130 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dee130(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dee130

// @f4 0x141dee140
namespace f4m_141dee140 {
void FUN_141f4af90(void* buffer, uint32_t flags);

void* FUN_141dee140()
{
    uint8_t buffer[0x590];
    FUN_141f4af90(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141dee140

// @f4 0x141dee170
namespace f4m_141dee170 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f4adc0(void* apThis);

void FUN_141dee170(void* apThis)
{
	if (apThis)
		FUN_141f4adc0(apThis);
}
}   // namespace f4m_141dee170

// @f4 0x141dee190
namespace f4m_141dee190 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dee190(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dee190

// @f4 0x141dee1a0
namespace f4m_141dee1a0 {
void FUN_141f4adc0(void* out, uint32_t flags);

void* FUN_141dee1a0()
{
    uint8_t buffer[0x2b8];
    FUN_141f4adc0(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141dee1a0

// @f4 0x141dee1d0
namespace f4m_141dee1d0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f49a00(void* apThis);

void FUN_141dee1d0(void* apThis)
{
	if (apThis)
		FUN_141f49a00(apThis);
}
}   // namespace f4m_141dee1d0

// @f4 0x141dee1f0
namespace f4m_141dee1f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dee1f0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dee1f0

// @f4 0x141dee2b0
namespace f4m_141dee2b0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_14151e6e0(void* apThis);

void FUN_141dee2b0(void* apThis)
{
	if (apThis)
		FUN_14151e6e0(apThis);
}
}   // namespace f4m_141dee2b0

// @f4 0x141dee2d0
namespace f4m_141dee2d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dee2d0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dee2d0

// @f4 0x141dee2e0
namespace f4m_141dee2e0 {
// src: PC_PDB_2019 0x141dee2e0
// getVtablehknpTriangleShape
// Returns the vtable pointer a freshly constructed triangle shape carries in its
// first word.

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_finishLoadedObject(0) {}

    int m_finishLoadedObject;
};

class hknpTriangleShape
{
public:
    hknpTriangleShape(hkFinishLoadedObjectFlag flag);

    void* m_vtable;                  // 0x00, set by the constructor
    unsigned char m_data[0x48];      // 0x08
};

void* getVtablehknpTriangleShape()
{
    hknpTriangleShape u((hkFinishLoadedObjectFlag()));
    return u.m_vtable;
}
}   // namespace f4m_141dee2e0

// @f4 0x141dee310
namespace f4m_141dee310 {
// Empty stub: returns immediately without touching any state.
void FUN_141dee310() {
}
}   // namespace f4m_141dee310

// @f4 0x141dee320
namespace f4m_141dee320 {
// Empty stub: returns immediately without touching any state.
void FUN_141dee320() {
}
}   // namespace f4m_141dee320

// @f4 0x141dee330
namespace f4m_141dee330 {
// src: PC_PDB_2019 0x141dee330
class hkcdFourAabb {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkcdFourAabb::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141dee330

// @f4 0x141dee340
namespace f4m_141dee340 {
extern unsigned char DAT_14656c9d0[];

void* FUN_141dee340()
{
    return DAT_14656c9d0;
}
}   // namespace f4m_141dee340

// @f4 0x141dee350
namespace f4m_141dee350 {
extern unsigned char DAT_14656c930[];

void* FUN_141dee350()
{
    return DAT_14656c930;
}
}   // namespace f4m_141dee350

// @f4 0x141dee360
namespace f4m_141dee360 {
extern unsigned char DAT_14656c840[];

void* FUN_141dee360()
{
    return DAT_14656c840;
}
}   // namespace f4m_141dee360

// @f4 0x141dee370
namespace f4m_141dee370 {
extern unsigned char DAT_14656c890[];

void* FUN_141dee370()
{
    return DAT_14656c890;
}
}   // namespace f4m_141dee370

// @f4 0x141dee380
namespace f4m_141dee380 {
extern unsigned char DAT_14656c8e0[];

void* FUN_141dee380()
{
    return DAT_14656c8e0;
}
}   // namespace f4m_141dee380

// @f4 0x141dee390
namespace f4m_141dee390 {
extern unsigned char DAT_14656c980[];

void* FUN_141dee390()
{
    return DAT_14656c980;
}
}   // namespace f4m_141dee390

// @f4 0x141dee3a0
namespace f4m_141dee3a0 {
extern unsigned char DAT_14656ca70[];

void* FUN_141dee3a0()
{
    return DAT_14656ca70;
}
}   // namespace f4m_141dee3a0

// @f4 0x141dee3b0
namespace f4m_141dee3b0 {
// Empty stub: returns immediately without touching any state.
void FUN_141dee3b0() {
}
}   // namespace f4m_141dee3b0

// @f4 0x141dee3c0
namespace f4m_141dee3c0 {
// Empty stub: returns immediately without touching any state.
void FUN_141dee3c0() {
}
}   // namespace f4m_141dee3c0

// @f4 0x141dee3d0
namespace f4m_141dee3d0 {
// Empty stub: returns immediately without touching any state.
void FUN_141dee3d0() {
}
}   // namespace f4m_141dee3d0

// @f4 0x141dee3e0
namespace f4m_141dee3e0 {
// Empty stub: returns immediately without touching any state.
void FUN_141dee3e0() {
}
}   // namespace f4m_141dee3e0

// @f4 0x141dee3f0
namespace f4m_141dee3f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141dee3f0)

struct hkMemoryAllocator_141dee3f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141dee3f0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141dee3f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141dee3f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141dee3f0<Elem_141dee3f0>;
}   // namespace f4m_141dee3f0

// @f4 0x141dee460
namespace f4m_141dee460 {
// Empty stub: returns immediately without touching any state.
void FUN_141dee460() {
}
}   // namespace f4m_141dee460

// @f4 0x141dee470
namespace f4m_141dee470 {
void FUN_14186f520(void* object);

void FUN_141dee470(void* object)
{
    if (object != 0)
        FUN_14186f520(object);
}
}   // namespace f4m_141dee470

// @f4 0x141dee490
namespace f4m_141dee490 {
void FUN_1415d8850();

void FUN_141dee490(void)
{
    FUN_1415d8850();
    return;
}
}   // namespace f4m_141dee490

// @f4 0x141dee4a0
namespace f4m_141dee4a0 {
// Empty stub: returns immediately without touching any state.
void FUN_141dee4a0() {
}
}   // namespace f4m_141dee4a0

// @f4 0x141dee4b0
namespace f4m_141dee4b0 {
// Empty stub: returns immediately without touching any state.
void FUN_141dee4b0() {
}
}   // namespace f4m_141dee4b0

// @f4 0x141dee4c0
namespace f4m_141dee4c0 {
struct Obj_141dee4c0
{
    void* FUN_141dee4c0();
};

void* Obj_141dee4c0::FUN_141dee4c0()
{
    return this;
}
}   // namespace f4m_141dee4c0

// @f4 0x141dee4d0
namespace f4m_141dee4d0 {
// src: PC_PDB_2019 0x141dee4d0
namespace hkcdStaticMeshTreeBase {
class Section {
public:
    static void * operator new(unsigned __int64, void *);
};
}

void * hkcdStaticMeshTreeBase::Section::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141dee4d0

// @f4 0x141dee4e0
namespace f4m_141dee4e0 {
// src: PC_PDB_2019 0x141dee4e0
class hkcdStaticMeshTreeBase {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkcdStaticMeshTreeBase::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141dee4e0

// @f4 0x141dee4f0
namespace f4m_141dee4f0 {
extern uint32_t DAT_145b02960;

struct ThreadContext_141dee4f0
{
    uint8_t unk00[0x58];
    void* allocator;
};

struct AllocatorVtable_141dee4f0
{
    void* unk00;
    void* unk08;
    void (*unk10)(void* allocator, void* object, uint32_t size);
};

void FUN_141dee4f0(void* object)
{
    if (object != 0)
    {
        ThreadContext_141dee4f0* context = (ThreadContext_141dee4f0*)TlsGetValue(DAT_145b02960);
        void* allocator = context->allocator;
        AllocatorVtable_141dee4f0* vtable = *(AllocatorVtable_141dee4f0**)allocator;
        vtable->unk10(allocator, object, 0x70);
    }
}
}   // namespace f4m_141dee4f0

// @f4 0x141dee530
namespace f4m_141dee530 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1415d8850(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141dee530(void* self, uint32_t flags) {
    FUN_1415d8850(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x70);
    }
    return self;
}
}   // namespace f4m_141dee530

// @f4 0x141dee590
namespace f4m_141dee590 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f50cc0(void* apThis);

void FUN_141dee590(void* apThis)
{
	if (apThis)
		FUN_141f50cc0(apThis);
}
}   // namespace f4m_141dee590

// @f4 0x141dee5b0
namespace f4m_141dee5b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dee5b0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dee5b0

// @f4 0x141dee5c0
namespace f4m_141dee5c0 {
// src: PC_PDB_2019 0x141dee5c0

class hkFinishLoadedObjectFlag
{
public:
	int m_i;
};

class hkbGravityModifier
{
public:
	hkbGravityModifier(hkFinishLoadedObjectFlag flag);

private:
	unsigned char m_state[0xA0];
};

void* getVtablehkbGravityModifier()
{
	hkFinishLoadedObjectFlag flag = { 0 };
	hkbGravityModifier shape(flag);
	return *(void**)&shape;
}
}   // namespace f4m_141dee5c0

// @f4 0x141dee600
namespace f4m_141dee600 {
extern uint8_t DAT_142e6e688[];
extern void FUN_141ecd890(void);

void FUN_141dee600(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    FUN_141ecd890();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e6e688);
  }
  return;
}
}   // namespace f4m_141dee600

// @f4 0x141dee630
namespace f4m_141dee630 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dee630(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dee630

// @f4 0x141dee640
namespace f4m_141dee640 {
// src: PC_PDB_2019 0x141dee640

// The flag a Havok object is built with when it is created from loaded data.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// The constraint data base; its constructor is external.
class hkbBlendingTransitionEffect
{
public:
    hkbBlendingTransitionEffect(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A wheel constraint's data block, 0xd8 bytes.
class hkbHoldFromBlendingTransitionEffect : public hkbBlendingTransitionEffect
{
public:
    hkbHoldFromBlendingTransitionEffect(hkFinishLoadedObjectFlag flag) : hkbBlendingTransitionEffect(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0x180];
};

// src: PC_PDB_2019 0x141dee640
const void* FUN_141dee640()
{
    hkbHoldFromBlendingTransitionEffect u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141dee640

// @f4 0x141dee670
namespace f4m_141dee670 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e6e688[];
void FUN_141ecd890(void*);

void* FUN_141dee670(Object* apArg1)
{
    FUN_141ecd890(apArg1);
    apArg1->m0 = DAT_142e6e688;
    return apArg1;
}
}   // namespace f4m_141dee670

// @f4 0x141dee6c0
namespace f4m_141dee6c0 {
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

void FUN_141dee6c0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141dee6c0

// @f4 0x141dee710
namespace f4m_141dee710 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141de3660(void* self);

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

hkObj* target_141dee710(hkObj* self, uint32_t flags) {
    FUN_141de3660(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x190 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141dee710

// @f4 0x141dee780
namespace f4m_141dee780 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_141dee780;

struct Object_141dee780
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern unsigned char DAT_142e6e7f8[];
extern unsigned char DAT_142e6e8f0[];

void FUN_141dee780(Object_141dee780* apArg1)
{
    if (apArg1 != 0)
    {
        apArg1->m0 = DAT_142e6e7f8;
        apArg1->m10 = DAT_142e6e8f0;
    }
}
}   // namespace f4m_141dee780

// @f4 0x141dee7b0
namespace f4m_141dee7b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dee7b0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dee7b0

// @f4 0x141dee7c0
namespace f4m_141dee7c0 {
extern unsigned char DAT_142e6e7f8[];

void* FUN_141dee7c0()
{
    return DAT_142e6e7f8;
}
}   // namespace f4m_141dee7c0

// @f4 0x141dee7d0
namespace f4m_141dee7d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern unsigned char DAT_142e6e7f8[];
extern unsigned char DAT_142e6e8f0[];

Object* FUN_141dee7d0(Object* apArg1)
{
    apArg1->m0 = DAT_142e6e7f8;
    apArg1->m10 = DAT_142e6e8f0;
    return apArg1;
}
}   // namespace f4m_141dee7d0

// @f4 0x141dee7f0
namespace f4m_141dee7f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142d056f8[];

void* FUN_141dee7f0(Object* apArg1)
{
    apArg1->m10 = DAT_142d056f8;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141dee7f0

// @f4 0x141dee810
namespace f4m_141dee810 {
// src: PC_PDB_2019 0x141dee810
class hkbNullPhysicsInterface {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbNullPhysicsInterface::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141dee810

// @f4 0x141dee820
namespace f4m_141dee820 {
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

void FUN_141dee820(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141dee820

// @f4 0x141dee880
namespace f4m_141dee880 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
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
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142d056f8[];
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int, unsigned char);

void* FUN_141dee880(Object* apArg1, unsigned char apArg2)
{
    apArg1->m10 = DAT_142d056f8;
    apArg1->m0 = DAT_142c4a7c0;
    if ((apArg2 & 1) != 0)
    {
        int value = 0x18;
        if (apArg1->ma != 0xffff)
        {
            value = apArg1->ma;
        }
        ((TlsGetValue(DAT_145b02960, apArg2))->m58)->vf2(apArg1, value);
    }
    return apArg1;
}
}   // namespace f4m_141dee880

// @f4 0x141dee900
namespace f4m_141dee900 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e6ece8;

void FUN_141dee900(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e6ece8;
    }
}
}   // namespace f4m_141dee900

// @f4 0x141dee920
namespace f4m_141dee920 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dee920(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dee920

// @f4 0x141dee930
namespace f4m_141dee930 {
extern unsigned char DAT_142e6ece8[];

void* FUN_141dee930()
{
    return DAT_142e6ece8;
}
}   // namespace f4m_141dee930

// @f4 0x141dee940
namespace f4m_141dee940 {
struct Obj_141dee940
{
    void* FUN_141dee940();
};

void* Obj_141dee940::FUN_141dee940()
{
    return this;
}
}   // namespace f4m_141dee940

// @f4 0x141dee950
namespace f4m_141dee950 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e6ece8[];

Object* FUN_141dee950(Object* apArg1)
{
    apArg1->m0 = DAT_142e6ece8;
    return apArg1;
}
}   // namespace f4m_141dee950

// @f4 0x141dee960
namespace f4m_141dee960 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141dee960(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141dee960

// @f4 0x141dee970
namespace f4m_141dee970 {
// src: PC_PDB_2019 0x141dee970
class hkbParticleSystemEventPayload {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbParticleSystemEventPayload::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141dee970

// @f4 0x141dee980
namespace f4m_141dee980 {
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

void FUN_141dee980(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141dee980

// @f4 0x141dee9d0
namespace f4m_141dee9d0 {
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

hkObj* target_141dee9d0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141dee9d0

// @f4 0x141deea40
namespace f4m_141deea40 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f52a80(void* apThis);

void FUN_141deea40(void* apThis)
{
	if (apThis)
		FUN_141f52a80(apThis);
}
}   // namespace f4m_141deea40

// @f4 0x141deea60
namespace f4m_141deea60 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141deea60(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141deea60

// @f4 0x141deea70
namespace f4m_141deea70 {
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
};

class hkbPinBonesGenerator {
public:
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    hkbPinBonesGenerator(hkFinishLoadedObjectFlag flag) throw();
    char pad[0xB0];
};

// src: PC_PDB_2019 0x141deea70
const void* getVtablehkbPinBonesGenerator() {
    union {
        void* ptr;
        char buf[sizeof(hkbPinBonesGenerator)];
    } u;
    new (u.buf) hkbPinBonesGenerator(hkFinishLoadedObjectFlag());
    return u.ptr;
}
}   // namespace f4m_141deea70

// @f4 0x141deeac0
namespace f4m_141deeac0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e6f1c8;

void FUN_141deeac0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e6f1c8;
    }
}
}   // namespace f4m_141deeac0

// @f4 0x141deeae0
namespace f4m_141deeae0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141deeae0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141deeae0

// @f4 0x141deeaf0
namespace f4m_141deeaf0 {
extern unsigned char DAT_142e6f1c8[];

void* FUN_141deeaf0()
{
    return DAT_142e6f1c8;
}
}   // namespace f4m_141deeaf0

// @f4 0x141deeb00
namespace f4m_141deeb00 {
void FUN_141deeba0(void* object);

void FUN_141deeb00(void* object)
{
    if (object != 0)
        FUN_141deeba0(object);
}
}   // namespace f4m_141deeb00

// @f4 0x141deeb20
namespace f4m_141deeb20 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141deeb20(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141deeb20

// @f4 0x141deeb30
namespace f4m_141deeb30 {
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
};

class hkbPoseStoringGeneratorOutputListener {
public:
    hkbPoseStoringGeneratorOutputListener(hkFinishLoadedObjectFlag flag) throw();
    uint8_t pad[0x30];
};

// src: PC_PDB_2019 0x141deeb30
const void* getVtablehkbPoseStoringGeneratorOutputListener() {
    union {
        void* ptr;
        char buf[sizeof(hkbPoseStoringGeneratorOutputListener)];
    } u;
    hkFinishLoadedObjectFlag flag;
    new (u.buf) hkbPoseStoringGeneratorOutputListener(flag);
    return u.ptr;
}
}   // namespace f4m_141deeb30

// @f4 0x141deeba0
namespace f4m_141deeba0 {
// src: PC_PDB_2019 0x141deeba0

extern "C" DWORD DAT_145b02960;

class hkMemoryAllocator
{
public:
    virtual void* allocateFromNewSlab(int size);
    virtual void* allocate(int size);
};

struct hkThreadTls
{
    char m_padding[0x58];
    hkMemoryAllocator* m_heapAllocator;
};

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbGeneratorOutputListener
{
public:
    virtual ~hkbGeneratorOutputListener();
    hkbGeneratorOutputListener(hkFinishLoadedObjectFlag flag) {}
    char m_padBase[8];
};

class hkbNode;
class hkContainerHeapAllocator;

template <typename K, typename V, typename Allocator = hkContainerHeapAllocator>
class hkPointerMap
{
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;

    hkPointerMap() : m_elem(0), m_numElems(0), m_hashMod(-1) {}

    static void* operator new(size_t size)
    {
        hkThreadTls* tls = (hkThreadTls*)TlsGetValue(DAT_145b02960);
        return tls->m_heapAllocator->allocate((int)size);
    }
};

class hkbPoseStoringGeneratorOutputListener : public hkbGeneratorOutputListener
{
public:
    virtual ~hkbPoseStoringGeneratorOutputListener();
    hkbPoseStoringGeneratorOutputListener(hkFinishLoadedObjectFlag flag) throw();

    char m_pad10[0x18];
    hkPointerMap<const hkbNode*, int, hkContainerHeapAllocator>* m_nodeToIndexMap;
};

hkbPoseStoringGeneratorOutputListener::hkbPoseStoringGeneratorOutputListener(hkFinishLoadedObjectFlag flag) throw()
    : hkbGeneratorOutputListener(flag)
{
    if (flag.m_finishing)
    {
        m_nodeToIndexMap = new hkPointerMap<const hkbNode*, int, hkContainerHeapAllocator>();
    }
}
}   // namespace f4m_141deeba0

// @f4 0x141deec10
namespace f4m_141deec10 {
// src: PC_PDB_2019 0x140060630 (twin 0x141deec10)

struct hkMemoryAllocator_141deec10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141deec10 {
    uint64_t f;
};

template <typename T>
struct hkArray_141deec10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141deec10*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141deec10<Elem_141deec10>;
}   // namespace f4m_141deec10

// @f4 0x141deec80
namespace f4m_141deec80 {
class Object_141de0800;

class Allocator_141deec80 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_141de0800 DAT_14382a4d0;
extern char DAT_142c4a7c0;

struct EntryBuffer_141deec80 {
    uint8_t unk00[48];
};

struct BufferEntry_141deec80 {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    EntryBuffer_141deec80* entries;
    uint32_t unk20;
    int32_t count;
};

void FUN_141deec80(BufferEntry_141deec80* object)
{
    object->unk20 = 0;
    if (object->count >= 0)
    {
        uint32_t entryCount = static_cast<uint32_t>(object->count) & 0x3fffffffu;
        uint32_t bytes = entryCount * 48;
        Allocator_141deec80* allocator = reinterpret_cast<Allocator_141deec80*>(&DAT_14382a4d0);
        allocator->unk20(object->entries, bytes);
    }
    object->entries = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    object->vtable = reinterpret_cast<const void* const*>(&DAT_142c4a7c0);
}
}   // namespace f4m_141deec80

// @f4 0x141deecf0
namespace f4m_141deecf0 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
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
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* FUN_141deecf0()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_141deecf0

// @f4 0x141deed40
namespace f4m_141deed40 {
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

void FUN_141deed40(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141deed40

// @f4 0x141deed90
namespace f4m_141deed90 {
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

void FUN_141deed90(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141deed90

// @f4 0x141deede0
namespace f4m_141deede0 {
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

void FUN_141deede0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141deede0

// @f4 0x141deeed0
namespace f4m_141deeed0 {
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

hkObj* target_141deeed0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141deeed0

// @f4 0x141deef30
namespace f4m_141deef30 {
// src: PC_PDB_2019 0x141deef30
// Deleting destructor: tears the listener down, frees it through the thread's Havok memory router unless the
// caller only wants the destructor to run, and hands the object pointer back.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int DAT_145b02960;   // hkMemoryRouter's thread-local slot index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);                 // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);      // +0x10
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

class hkbGeneratorOutputListener
{
public:
    virtual ~hkbGeneratorOutputListener();

    short m_referenceCount;             // 0x08
    unsigned short m_memSizeAndFlags;   // 0x0a
    int m_pad0c;                        // 0x0c
};

class hkbPoseStoringGeneratorOutputListener : public hkbGeneratorOutputListener
{
public:
    virtual ~hkbPoseStoringGeneratorOutputListener();

    struct StoredPoseArray
    {
        void* m_data;       // 0x10
        int m_size;         // 0x18
        int m_capacity;     // 0x1c
    };

    StoredPoseArray m_storedPoses;      // 0x10
    bool m_dirty;                       // 0x20
    uint8_t m_pad21[7];                 // 0x21
    void* m_nodeToIndexMap;             // 0x28
};

void* FUN_141deef30(hkbPoseStoringGeneratorOutputListener* pThis, unsigned int auiFlags)
{
    pThis->hkbPoseStoringGeneratorOutputListener::~hkbPoseStoringGeneratorOutputListener();

    if (auiFlags & 1)
    {
        unsigned short memSizeAndFlags = pThis->m_memSizeAndFlags;
        unsigned int size = sizeof(hkbPoseStoringGeneratorOutputListener);
        if (memSizeAndFlags != 0xffff)
            size = memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(pThis, size);
    }

    return pThis;
}
}   // namespace f4m_141deef30

// @f4 0x141deef90
namespace f4m_141deef90 {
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

void FUN_141deef90(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141deef90
