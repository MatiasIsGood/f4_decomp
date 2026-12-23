// src/f4staging/f4blk_141dd0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>

// @f4 0x141ddf130
namespace f4m_141ddf130 {
// src: reasoned name. Combines two int arrays element by element through a binary function, in place, last
// element first: a[i] = op(a[i], b[i]) for every index of b (Havok-style array: data pointer, then int size).

struct IntArray
{
    int* m_data;
    int m_size;
    int m_capacityAndFlags;
};

typedef int (*IntBinaryOp)(int lhs, int rhs);

void CombineIntArrays(IntArray& a, const IntArray& b, IntBinaryOp op)
{
    int* dst = a.m_data;
    const int* src = b.m_data;
    int i = b.m_size;
    while (i != 0) {
        i--;
        dst[i] = op(dst[i], src[i]);
    }
}
}   // namespace f4m_141ddf130

// @f4 0x141ddf3a0
namespace f4m_141ddf3a0 {
// Does nothing (an empty override or callback).
void FUN_141ddf3a0()
{
}
}   // namespace f4m_141ddf3a0

// @f4 0x141ddf3b0
namespace f4m_141ddf3b0 {
// Does nothing (an empty override or callback).
void FUN_141ddf3b0()
{
}
}   // namespace f4m_141ddf3b0

// @f4 0x141ddf3c0
namespace f4m_141ddf3c0 {
extern void* DAT_142e46528[]; // ??_7hkaSplineCompressedAnimation@@6B@

// src: RTTI (hkaSplineCompressedAnimation, finished in place after loading)
struct hkaSplineCompressedAnimation_141ddf3c0
{
    void** vtable;
};

void FUN_141ec9b00(hkaSplineCompressedAnimation_141ddf3c0* animation, int32_t flag); // finishes the base

void FUN_141ddf3c0(hkaSplineCompressedAnimation_141ddf3c0* animation, int32_t flag)
{
    if (animation)
    {
        animation->vtable = DAT_142e46528;
        if (flag)
            FUN_141ec9b00(animation, flag);
    }
}
}   // namespace f4m_141ddf3c0

// @f4 0x141ddf3e0
namespace f4m_141ddf3e0 {
struct Object_141ddf3e0
{
    virtual void Call(uint32_t flags); // slot 0

    void FUN_141ddf3e0();
};

// Calls virtual function 0 with 0.
void Object_141ddf3e0::FUN_141ddf3e0()
{
    Call(0);
}
}   // namespace f4m_141ddf3e0

// @f4 0x141ddf3f0
namespace f4m_141ddf3f0 {
// src: reasoned name

extern unsigned char DAT_142e46528[];

void* FUN_141ddf3f0()
{
    return DAT_142e46528;
}
}   // namespace f4m_141ddf3f0

// @f4 0x141ddf400
namespace f4m_141ddf400 {
void* FUN_141ddf400(void* value)
{
    return value;
}
}   // namespace f4m_141ddf400

// @f4 0x141ddf410
namespace f4m_141ddf410 {
struct ObjectView
{
    ObjectView* FUN_141ddf410();
};

ObjectView* ObjectView::FUN_141ddf410()
{
    return this;
}
}   // namespace f4m_141ddf410

// @f4 0x141ddf420
namespace f4m_141ddf420 {
void* FUN_141ddf420(void* value)
{
    return value;
}
}   // namespace f4m_141ddf420

// @f4 0x141ddf430
namespace f4m_141ddf430 {
struct DispatchObject141ddf430 { const void* dispatch; };
extern const char DAT_142de4248[];

DispatchObject141ddf430* FUN_141ddf430(DispatchObject141ddf430* self)
{
    self->dispatch = DAT_142de4248;
    return self;
}
}   // namespace f4m_141ddf430

// @f4 0x141ddf440
namespace f4m_141ddf440 {
uint64_t FUN_141ec9b00();

extern unsigned char DAT_142e46528[];

uint64_t FUN_141ddf440(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e46528);
    if (static_cast<uint32_t>(arg2) == 0) {
        return arg1;
    }
    FUN_141ec9b00();
    return arg1;
}
}   // namespace f4m_141ddf440

// @f4 0x141ddf480
namespace f4m_141ddf480 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141ddf480(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141ddf480

// @f4 0x141ddf4d0
namespace f4m_141ddf4d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141ec5480(void* self);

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

hkObj* target_141ddf4d0(hkObj* self, uint32_t flags) {
    FUN_141ec5480(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ddf4d0

// @f4 0x141ddf540
namespace f4m_141ddf540 {
// Empty stub: returns immediately without touching any state.
void FUN_141ddf540() {
}
}   // namespace f4m_141ddf540

// @f4 0x141ddf550
namespace f4m_141ddf550 {
// Empty stub: returns immediately without touching any state.
void FUN_141ddf550() {
}
}   // namespace f4m_141ddf550

// @f4 0x141ddf560
namespace f4m_141ddf560 {
// src: PC_PDB_2019 0x141ddf560  
struct FUN_141ddf560
{
    FUN_141ddf560();
};

FUN_141ddf560::FUN_141ddf560()
{
}
}   // namespace f4m_141ddf560

// @f4 0x141ddf570
namespace f4m_141ddf570 {
// src: PC_PDB_2019 0x141ddf570  static void* hknpRagdollKeyFrameHierarchyUtility::ControlData::operator new(unsigned __int64, void* p)
void* FUN_141ddf570(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141ddf570

// @f4 0x141ddf580
namespace f4m_141ddf580 {
extern unsigned char DAT_146565780[];

void* FUN_141ddf580()
{
    return DAT_146565780;
}
}   // namespace f4m_141ddf580

// @f4 0x141ddf590
namespace f4m_141ddf590 {
extern uint8_t DAT_142e478c8;

void FUN_141ddf590(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e478c8;
    }
}
}   // namespace f4m_141ddf590

// @f4 0x141ddf5b0
namespace f4m_141ddf5b0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141ddf5b0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ddf5b0

// @f4 0x141ddf5c0
namespace f4m_141ddf5c0 {
extern unsigned char DAT_142e478c8[];

void* FUN_141ddf5c0()
{
    return DAT_142e478c8;
}
}   // namespace f4m_141ddf5c0

// @f4 0x141ddf5d0
namespace f4m_141ddf5d0 {
// src: PC_PDB_2019 0x141ddf5d0  hkEnum<hkpConstraintMotor::MotorType,signed char>::hkEnum<hkpConstraintMotor::MotorType,signed char>()
struct FUN_141ddf5d0
{
    FUN_141ddf5d0();
};

FUN_141ddf5d0::FUN_141ddf5d0()
{
}
}   // namespace f4m_141ddf5d0

// @f4 0x141ddf5e0
namespace f4m_141ddf5e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e47868[];

Object* FUN_141ddf5e0(Object* apArg1)
{
    apArg1->m0 = DAT_142e47868;
    return apArg1;
}
}   // namespace f4m_141ddf5e0

// @f4 0x141ddf5f0
namespace f4m_141ddf5f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e47898[];

Object* FUN_141ddf5f0(Object* apArg1)
{
    apArg1->m0 = DAT_142e47898;
    return apArg1;
}
}   // namespace f4m_141ddf5f0

// @f4 0x141ddf600
namespace f4m_141ddf600 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e478c8[];

Object* FUN_141ddf600(Object* apArg1)
{
    apArg1->m0 = DAT_142e478c8;
    return apArg1;
}
}   // namespace f4m_141ddf600

// @f4 0x141ddf610
namespace f4m_141ddf610 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141ddf610(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141ddf610

// @f4 0x141ddf620
namespace f4m_141ddf620 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141ddf620(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141ddf620

// @f4 0x141ddf630
namespace f4m_141ddf630 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141ddf630(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141ddf630

// @f4 0x141ddf640
namespace f4m_141ddf640 {
// src: PC_PDB_2019 0x141ddf640  static void* hkpPositionConstraintMotor::operator new(unsigned __int64, void* p)
void* FUN_141ddf640(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141ddf640

// @f4 0x141ddf650
namespace f4m_141ddf650 {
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

void FUN_141ddf650(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ddf650

// @f4 0x141ddf6a0
namespace f4m_141ddf6a0 {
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

void FUN_141ddf6a0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ddf6a0

// @f4 0x141ddf6f0
namespace f4m_141ddf6f0 {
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

void FUN_141ddf6f0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ddf6f0

// @f4 0x141ddf740
namespace f4m_141ddf740 {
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

hkObj* target_141ddf740(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ddf740

// @f4 0x141ddf7a0
namespace f4m_141ddf7a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;
extern void* DAT_142c4a7c0;

struct hkMemoryAllocator {
    virtual void pad0() = 0;
    virtual void pad1() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_unk08;
    uint16_t m_memSizeAndFlags;
    uint32_t m_unk0C;
};

class hkpConstraintMotor : public hkReferencedObject {
public:
    uint64_t m_unk10;
};

class hkpLimitedForceConstraintMotor : public hkpConstraintMotor {
public:
    float m_minForce;
    float m_maxForce;
};

// src: PC_PDB_2019 0x141ddf7a0
void* FUN_141ddf7a0(hkpLimitedForceConstraintMotor* self, unsigned int flags) {
    *reinterpret_cast<void**>(self) = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t memSize = self->m_memSizeAndFlags;
        int size = (memSize == 0xFFFF) ? static_cast<int>(sizeof(hkpLimitedForceConstraintMotor)) : static_cast<int>(memSize);
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->m_heap->blockFree(self, size);
    }
    return self;
}
}   // namespace f4m_141ddf7a0

// @f4 0x141ddf800
namespace f4m_141ddf800 {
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

hkObj* target_141ddf800(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ddf800

// @f4 0x141ddf8b0
namespace f4m_141ddf8b0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e47a10;

void FUN_141ddf8b0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e47a10;
    }
}
}   // namespace f4m_141ddf8b0

// @f4 0x141ddf8d0
namespace f4m_141ddf8d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141ddf8d0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ddf8d0

// @f4 0x141ddf8e0
namespace f4m_141ddf8e0 {
extern unsigned char DAT_142e47a10[];

void* FUN_141ddf8e0()
{
    return DAT_142e47a10;
}
}   // namespace f4m_141ddf8e0

// @f4 0x141ddf8f0
namespace f4m_141ddf8f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e479d8[];

Object* FUN_141ddf8f0(Object* apArg1)
{
    apArg1->m0 = DAT_142e479d8;
    return apArg1;
}
}   // namespace f4m_141ddf8f0

// @f4 0x141ddf900
namespace f4m_141ddf900 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e47a10[];

Object* FUN_141ddf900(Object* apArg1)
{
    apArg1->m0 = DAT_142e47a10;
    return apArg1;
}
}   // namespace f4m_141ddf900

// @f4 0x141ddf910
namespace f4m_141ddf910 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141ddf910(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141ddf910

// @f4 0x141ddf920
namespace f4m_141ddf920 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};


extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142e47a10[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* FUN_141ddf920(Object* apArg1)
{
    apArg1->m0 = DAT_142e47a10;
    HkRemoveReference(apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141ddf920

// @f4 0x141ddf9a0
namespace f4m_141ddf9a0 {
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

void FUN_141ddf9a0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ddf9a0

// @f4 0x141ddf9f0
namespace f4m_141ddf9f0 {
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

void FUN_141ddf9f0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ddf9f0

// @f4 0x141ddfa40
namespace f4m_141ddfa40 {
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

hkObj* target_141ddfa40(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ddfa40

// @f4 0x141ddfaa0
namespace f4m_141ddfaa0 {
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t);
extern uint32_t DAT_145b02960;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkbCustomIdSelector : public hkReferencedObject {
};

class hkbStateChooser;

class hkbStateChooserWrapper : public hkbCustomIdSelector {
public:
    hkbStateChooser* m_wrappedChooser;

    virtual ~hkbStateChooserWrapper();
};

// Runs the complete destructor; with bit 0 of flags set, frees the object's storage.
// The block size is the stored size, or sizeof the class when the field holds 0xFFFF.
void* FUN_141ddfaa0(hkbStateChooserWrapper* self, unsigned int flags) {
    self->hkbStateChooserWrapper::~hkbStateChooserWrapper();
    if (flags & 1) {
        uint16_t memSizeAndFlags = self->m_memSizeAndFlags;
        int size = memSizeAndFlags == 0xFFFF ? sizeof(hkbStateChooserWrapper) : memSizeAndFlags;
        hkMemoryAllocator* heap =
            *reinterpret_cast<hkMemoryAllocator**>(static_cast<char*>(TlsGetValue(DAT_145b02960)) + 0x58);
        heap->blockFree(self, size);
    }
    return self;
}
}   // namespace f4m_141ddfaa0

// @f4 0x141ddfb00
namespace f4m_141ddfb00 {
enum hkbNodeType { StateChooserNode = 8 };
class hkbStateChooserWrapper { public: virtual bool canSelect(hkbNodeType nodeType); };
// src: PC_PDB_2019 0x141ddfb00
bool hkbStateChooserWrapper::canSelect(hkbNodeType nodeType) { return nodeType == StateChooserNode; }
}   // namespace f4m_141ddfb00

// @f4 0x141ddfb10
namespace f4m_141ddfb10 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
};


void FUN_141ddfb10(Object* apArg1)
{
    apArg1->m10->vf4();
}
}   // namespace f4m_141ddfb10

// @f4 0x141ddfb20
namespace f4m_141ddfb20 {
extern unsigned char DAT_146565990[];

void* FUN_141ddfb20()
{
    return DAT_146565990;
}
}   // namespace f4m_141ddfb20

// @f4 0x141ddfb30
namespace f4m_141ddfb30 {
void FUN_141ecb960(void* object);

void FUN_141ddfb30(void* object)
{
    if (object != 0)
        FUN_141ecb960(object);
}
}   // namespace f4m_141ddfb30

// @f4 0x141ddfb50
namespace f4m_141ddfb50 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141ddfb50(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ddfb50

// @f4 0x141ddfb60
namespace f4m_141ddfb60 {
// src: PC_PDB_2019 0x141ddfb60

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbAttachmentModifier
{
public:
    hkbAttachmentModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xd0];
};

void* getVtablehkbAttachmentModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbAttachmentModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141ddfb60

// @f4 0x141ddfba0
namespace f4m_141ddfba0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e48b20;

void FUN_141ddfba0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e48b20;
    }
}
}   // namespace f4m_141ddfba0

// @f4 0x141ddfbc0
namespace f4m_141ddfbc0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141ddfbc0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ddfbc0

// @f4 0x141ddfbd0
namespace f4m_141ddfbd0 {
extern unsigned char DAT_142e48b20[];

void* FUN_141ddfbd0()
{
    return DAT_142e48b20;
}
}   // namespace f4m_141ddfbd0

// @f4 0x141ddfbe0
namespace f4m_141ddfbe0 {
// src: PC_PDB_2019 0x141ddfbe0  
struct FUN_141ddfbe0
{
    FUN_141ddfbe0();
};

FUN_141ddfbe0::FUN_141ddfbe0()
{
}
}   // namespace f4m_141ddfbe0

// @f4 0x141ddfbf0
namespace f4m_141ddfbf0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e48b20[];

Object* FUN_141ddfbf0(Object* apArg1)
{
    apArg1->m0 = DAT_142e48b20;
    return apArg1;
}
}   // namespace f4m_141ddfbf0

// @f4 0x141ddfc00
namespace f4m_141ddfc00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141ddfc00(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141ddfc00

// @f4 0x141ddfc10
namespace f4m_141ddfc10 {
// src: PC_PDB_2019 0x141ddfc10  static void* hkbAttachmentSetup::operator new(unsigned __int64, void* p)
void* FUN_141ddfc10(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141ddfc10

// @f4 0x141ddfc20
namespace f4m_141ddfc20 {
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

void FUN_141ddfc20(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ddfc20

// @f4 0x141ddfc70
namespace f4m_141ddfc70 {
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

hkObj* target_141ddfc70(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ddfc70

// @f4 0x141ddfcf0
namespace f4m_141ddfcf0 {
// Empty stub: returns immediately without touching any state.
void FUN_141ddfcf0() {
}
}   // namespace f4m_141ddfcf0

// @f4 0x141ddfd00
namespace f4m_141ddfd00 {
void FUN_141ecbef0(void* object);

void FUN_141ddfd00(void* object)
{
    if (object != 0)
        FUN_141ecbef0(object);
}
}   // namespace f4m_141ddfd00

// @f4 0x141ddfd20
namespace f4m_141ddfd20 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141ddfd20(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ddfd20

// @f4 0x141ddfd30
namespace f4m_141ddfd30 {
// The flag a Havok object constructor is given for a plain construction.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;   // 0x00
};

// A behavior graph attribute modifier: the first member is its table pointer.
class hkbAttributeModifier
{
public:
    hkbAttributeModifier(hkFinishLoadedObjectFlag finishLoadedObjectFlag);

    void* m_first;            // 0x00
    uint8_t m_rest[0x60];     // 0x08
};

// src: PC_PDB_2019 0x141ddfd30
void* FUN_141ddfd30()
{
    hkbAttributeModifier obj((hkFinishLoadedObjectFlag()));
    return obj.m_first;
}
}   // namespace f4m_141ddfd30

// @f4 0x141ddfd80
namespace f4m_141ddfd80 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e48df8;

void FUN_141ddfd80(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e48df8;
    }
}
}   // namespace f4m_141ddfd80

// @f4 0x141ddfda0
namespace f4m_141ddfda0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141ddfda0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ddfda0

// @f4 0x141ddfdb0
namespace f4m_141ddfdb0 {
extern unsigned char DAT_142e48df8[];

void* FUN_141ddfdb0()
{
    return DAT_142e48df8;
}
}   // namespace f4m_141ddfdb0

// @f4 0x141ddfdf0
namespace f4m_141ddfdf0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141ddfdf0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ddfdf0

// @f4 0x141ddfe00
namespace f4m_141ddfe00 {
// src: PC_PDB_2019 0x141ddfe00

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

private:
    char m_pad[8];
};

class hkbNodeInternalStateInfo
{
public:
    hkbNodeInternalStateInfo(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

    virtual void Slot0();

private:
    char m_pad[0x10];
    hkStringPtr m_name;
    char m_rest[8];
};

const void* getVtablehkbNodeInternalStateInfo()
{
    hkbNodeInternalStateInfo u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141ddfe00

// @f4 0x141ddfe30
namespace f4m_141ddfe30 {
// FUN_141ddfe30: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void FUN_141ddfe30(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::FUN_141ddfe30<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_141ddfe30

// @f4 0x141ddff20
namespace f4m_141ddff20 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbNodeInternalStateInfo : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141ddff20
template <>
hkArray<hkRefPtr<hkbNodeInternalStateInfo>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace f4m_141ddff20
