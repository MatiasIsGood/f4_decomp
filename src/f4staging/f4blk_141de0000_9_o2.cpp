// src/f4staging/f4blk_141de0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9000
namespace f4m_141de9000 {
// The finishing flag passed to Havok's finishLoadedObject hooks.
typedef int hkFinishLoadedObjectFlag;

// Constructor of the memory-resource container, rebuilt in place by the hook.
void FUN_141ef8310(void* p, hkFinishLoadedObjectFlag finishing);

// src: PC_PDB_2019 0x141de9000
void finishLoadedObjecthkMemoryResourceContainer(void* p, hkFinishLoadedObjectFlag finishing)
{
    if (!p)
        return;
    FUN_141ef8310(p, finishing);
}
}   // namespace f4m_141de9000

// @f4 0x141de9020
namespace f4m_141de9020 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de9020(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de9020

// @f4 0x141de9030
namespace f4m_141de9030 {
// addr: 0x141de9030
// src: reasoned from disassembly of hkMemoryResourceContainer construction

struct hkFinishLoadedObjectFlag_141de9030
{
    int m_finishing;
};

struct hkMemoryResourceContainer_141de9030
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    long long m_field4;
    long long m_field5;
};

extern "C" {
void FUN_141ef8310(hkMemoryResourceContainer_141de9030* self, hkFinishLoadedObjectFlag_141de9030 flag);
}

void* FUN_141de9030()
{
    hkFinishLoadedObjectFlag_141de9030 flag = {0};
    hkMemoryResourceContainer_141de9030 obj;
    FUN_141ef8310(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_141de9030

// @f4 0x141de9050
namespace f4m_141de9050 {
// src: PC_PDB_2019 0x141de9050

// The finish-loaded constructor of hkStringPtr. It receives the address to initialise and
// the finishing flag; an empty string pointer needs no other state.
extern "C" void FUN_1414b01b0(void* self, int finishing);

struct Link {
    void* a;
    void* b;
};

// The reflection finisher for hkMemoryResourceHandleExternalLink: both string pointers in
// the object are finish-constructed, with the null object skipped.
void finishLoadedObjecthkMemoryResourceHandleExternalLink(Link* p, int finishing)
{
    if (!p) return;
    FUN_1414b01b0(p, finishing);
    FUN_1414b01b0(&p->b, finishing);
}
}   // namespace f4m_141de9050

// @f4 0x141de9090
namespace f4m_141de9090 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1414b01c0(void*);

void FUN_141de9090(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m8);
    FUN_1414b01c0(apArg1);
}
}   // namespace f4m_141de9090

// @f4 0x141de90c0
namespace f4m_141de90c0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ef7c80(void* apThis);

void FUN_141de90c0(void* apThis)
{
	if (apThis)
		FUN_141ef7c80(apThis);
}
}   // namespace f4m_141de90c0

// @f4 0x141de90e0
namespace f4m_141de90e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de90e0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de90e0

// @f4 0x141de90f0
namespace f4m_141de90f0 {
// addr: 0x141de90f0
// src: reasoned from disassembly of hkMemoryResourceHandle construction

struct hkFinishLoadedObjectFlag_141de90f0
{
    int m_finishing;
};

struct hkMemoryResourceHandle_141de90f0
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
};

extern "C" {
void FUN_141ef7c80(hkMemoryResourceHandle_141de90f0* self, hkFinishLoadedObjectFlag_141de90f0 flag);
}

void* FUN_141de90f0()
{
    hkFinishLoadedObjectFlag_141de90f0 flag = {0};
    hkMemoryResourceHandle_141de90f0 obj;
    FUN_141ef7c80(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_141de90f0

// @f4 0x141de9140
namespace f4m_141de9140 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1414b01c0(void*);

void FUN_141de9140(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m8);
    FUN_1414b01c0(apArg1);
}
}   // namespace f4m_141de9140

// @f4 0x141de9190
namespace f4m_141de9190 {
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

void FUN_141de9190(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141de9190

// @f4 0x141de91d0
namespace f4m_141de91d0 {
extern uint32_t DAT_145b02960;

void FUN_1414b01c0(void* object);

struct ThreadContext_141de91d0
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
    void* allocator;
};

struct AllocatorDispatch_141de91d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void release(void* object, uint32_t flags);
};

void* FUN_141de91d0(void* object, uint32_t flags)
{
    FUN_1414b01c0((char*)object + 8);
    FUN_1414b01c0(object);

    if ((flags & 1) != 0 && object != 0)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        ThreadContext_141de91d0* context = (ThreadContext_141de91d0*)tls;
        AllocatorDispatch_141de91d0* dispatch = (AllocatorDispatch_141de91d0*)context->allocator;
        void** vtable = *(void***)dispatch;
        ((void (*)(void*, void*, uint32_t))vtable[2])(dispatch, object, 0x10);
    }

    return object;
}
}   // namespace f4m_141de91d0

// @f4 0x141de9240
namespace f4m_141de9240 {
// Empty stub: returns immediately without touching any state.
void FUN_141de9240() {
}
}   // namespace f4m_141de9240

// @f4 0x141de9250
namespace f4m_141de9250 {
// Empty stub: returns immediately without touching any state.
void FUN_141de9250() {
}
}   // namespace f4m_141de9250

// @f4 0x141de9260
namespace f4m_141de9260 {
class hkbHandIkControlData {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbHandIkControlData::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de9260

// @f4 0x141de9270
namespace f4m_141de9270 {
extern unsigned char DAT_14656a780[];

void* FUN_141de9270()
{
    return DAT_14656a780;
}
}   // namespace f4m_141de9270

// @f4 0x141de9280
namespace f4m_141de9280 {
void FUN_141578360(void* object);

void FUN_141de9280(void* object)
{
    if (object != 0)
        FUN_141578360(object);
}
}   // namespace f4m_141de9280

// @f4 0x141de92a0
namespace f4m_141de92a0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de92a0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de92a0

// @f4 0x141de92b0
namespace f4m_141de92b0 {
// addr: 0x141de9030
// src: reasoned from disassembly of hkMemoryResourceContainer construction

struct hkFinishLoadedObjectFlag_141de9030
{
    int m_finishing;
};

struct hkMemoryResourceContainer_141de9030
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    long long m_field4;
    long long m_field5;
};

extern "C" {
void FUN_141578360(hkMemoryResourceContainer_141de9030* self, hkFinishLoadedObjectFlag_141de9030 flag);
}

void* FUN_141de92b0()
{
    hkFinishLoadedObjectFlag_141de9030 flag = {0};
    hkMemoryResourceContainer_141de9030 obj;
    FUN_141578360(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_141de92b0

// @f4 0x141de92f0
namespace f4m_141de92f0 {
void FUN_141efb660(void* object);

void FUN_141de92f0(void* object)
{
    if (object != 0)
        FUN_141efb660(object);
}
}   // namespace f4m_141de92f0

// @f4 0x141de9310
namespace f4m_141de9310 {
void FUN_141efb670();

void FUN_141de9310(void)
{
    FUN_141efb670();
    return;
}
}   // namespace f4m_141de9310

// @f4 0x141de9320
namespace f4m_141de9320 {
void FUN_141efb720(void* object);

void FUN_141de9320(void* object)
{
    if (object != 0)
        FUN_141efb720(object);
}
}   // namespace f4m_141de9320

// @f4 0x141de9340
namespace f4m_141de9340 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de9340(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de9340

// @f4 0x141de9350
namespace f4m_141de9350 {
// addr: 0x141de9030
// src: reasoned from disassembly of hkMemoryResourceContainer construction

struct hkFinishLoadedObjectFlag_141de9030
{
    int m_finishing;
};

struct hkMemoryResourceContainer_141de9030
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    long long m_field4;
    long long m_field5;
};

extern "C" {
void FUN_141efb720(hkMemoryResourceContainer_141de9030* self, hkFinishLoadedObjectFlag_141de9030 flag);
}

void* FUN_141de9350()
{
    hkFinishLoadedObjectFlag_141de9030 flag = {0};
    hkMemoryResourceContainer_141de9030 obj;
    FUN_141efb720(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_141de9350

// @f4 0x141de9390
namespace f4m_141de9390 {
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

void FUN_141de9390(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de9390

// @f4 0x141de93d0
namespace f4m_141de93d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141efb670(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141de93d0(void* self, uint32_t flags) {
    FUN_141efb670(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de93d0

// @f4 0x141de9430
namespace f4m_141de9430 {
class hkcdPlanarGeometryDebugger;
struct DebuggerPtr
{
    explicit DebuggerPtr(hkcdPlanarGeometryDebugger* debugger) : m_debugger(debugger) {}

    hkcdPlanarGeometryDebugger* m_debugger;
};
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    explicit hkcdPlanarEntity(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_debugger(0) {}
    virtual ~hkcdPlanarEntity();

    DebuggerPtr m_debugger;     // 0x10
};

// src: STRING "!hkcdPlanarEntity" (type registry entry: runs the constructor for an object that was loaded from a file)
void finishLoadedObjecthkcdPlanarEntity(void* object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkcdPlanarEntity(flag);
}
}   // namespace f4m_141de9430

// @f4 0x141de9450
namespace f4m_141de9450 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de9450(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de9450

// @f4 0x141de9460
namespace f4m_141de9460 {
extern unsigned char DAT_142e62670[];

void* FUN_141de9460()
{
    return DAT_142e62670;
}
}   // namespace f4m_141de9460

// @f4 0x141de9470
namespace f4m_141de9470 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* FUN_141de9470(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_141de9470

// @f4 0x141de9480
namespace f4m_141de9480 {
// src: PC_PDB_2019 0x141de9480 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

struct hkRefPtr_hkcdPlanarEntityDebugger
{
    hkRefPtr_hkcdPlanarEntityDebugger() : unk00(0) {}

    uint64_t unk00;   // 00
};

class hkcdPlanarEntity : public hkReferencedObject
{
public:
    hkcdPlanarEntity(hkFinishLoadedObjectFlag);

    hkRefPtr_hkcdPlanarEntityDebugger m_debugger;   // 10 hkRefPtr<hkcdPlanarEntityDebugger>
};

hkcdPlanarEntity::hkcdPlanarEntity(hkFinishLoadedObjectFlag flag)
    : m_debugger()
{
}
}   // namespace f4m_141de9480

// @f4 0x141de94a0
namespace f4m_141de94a0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141de94a0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141de94a0();
};

hkRefPtr_141de94a0::~hkRefPtr_141de94a0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141de94a0

// @f4 0x141de9500
namespace f4m_141de9500 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};


extern unsigned char DAT_142c4a7c0[];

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

void* FUN_141de9500(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de9500

// @f4 0x141de9570
namespace f4m_141de9570 {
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

void FUN_141de9570(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de9570

// @f4 0x141de95c0
namespace f4m_141de95c0 {
// src: PC_PDB_2019 0x1417f88c0 (twin 0x141de95c0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Heap_141de95c0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct Router_141de95c0 {
    uint64_t f0[11];
    Heap_141de95c0* m_heap;
};

struct hkRefObj_141de95c0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_141de95c0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct Wrapper_141de95c0 {
    void* vftable;
    uint16_t m_refCount;
    uint16_t m_memSizeAndFlags;
    uint32_t f_0c;
    const hkRefObj_141de95c0* m_nameReg;

    void* FUN_141de95c0(uint32_t flags) {
        if (m_nameReg) {
            m_nameReg->removeReference();
        }
        m_nameReg = nullptr;
        vftable = &DAT_142c4a7c0;
        if (flags & 1) {
            int sz = (m_memSizeAndFlags == 0xFFFF) ? 24 : m_memSizeAndFlags;
            Router_141de95c0* r = reinterpret_cast<Router_141de95c0*>(TlsGetValue(DAT_145b02960));
            r->m_heap->blockFree(this, sz);
        }
        return this;
    }
};

void* call_141de95c0(Wrapper_141de95c0* w, uint32_t flags) {
    return w->FUN_141de95c0(flags);
}
}   // namespace f4m_141de95c0

// @f4 0x141de9670
namespace f4m_141de9670 {
// Empty stub: returns immediately without touching any state.
void FUN_141de9670() {
}
}   // namespace f4m_141de9670

// @f4 0x141de9680
namespace f4m_141de9680 {
extern unsigned char DAT_14656a950[];

void* FUN_141de9680()
{
    return DAT_14656a950;
}
}   // namespace f4m_141de9680

// @f4 0x141de9690
namespace f4m_141de9690 {
extern unsigned char DAT_14656a9a0[];

void* FUN_141de9690()
{
    return DAT_14656a9a0;
}
}   // namespace f4m_141de9690

// @f4 0x141de96a0
namespace f4m_141de96a0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de96a0() {
}
}   // namespace f4m_141de96a0

// @f4 0x141de96b0
namespace f4m_141de96b0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de96b0() {
}
}   // namespace f4m_141de96b0

// @f4 0x141de96c0
namespace f4m_141de96c0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de96c0() {
}
}   // namespace f4m_141de96c0

// @f4 0x141de96d0
namespace f4m_141de96d0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de96d0() {
}
}   // namespace f4m_141de96d0

// @f4 0x141de96e0
namespace f4m_141de96e0 {
struct Obj_141de96e0
{
    void* FUN_141de96e0();
};

void* Obj_141de96e0::FUN_141de96e0()
{
    return this;
}
}   // namespace f4m_141de96e0

// @f4 0x141de96f0
namespace f4m_141de96f0 {
// src: PC_PDB_2019 0x141de96f0
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbRigidBodyRagdollControlData {
public:
    hkbRigidBodyRagdollControlData(class hkFinishLoadedObjectFlag);
};

hkbRigidBodyRagdollControlData::hkbRigidBodyRagdollControlData(class hkFinishLoadedObjectFlag)
{
}
}   // namespace f4m_141de96f0

// @f4 0x141de9700
namespace f4m_141de9700 {
// src: PC_PDB_2019 0x141de9700
class hkbRigidBodyRagdollControlData {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbRigidBodyRagdollControlData::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de9700

// @f4 0x141de9710
namespace f4m_141de9710 {
void* FUN_141de9710(__int64, void* p)
{
    return p;
}
}   // namespace f4m_141de9710

// @f4 0x141de9720
namespace f4m_141de9720 {
extern unsigned char DAT_14656a9f0[];

void* FUN_141de9720()
{
    return DAT_14656a9f0;
}
}   // namespace f4m_141de9720

// @f4 0x141de9730
namespace f4m_141de9730 {
void FUN_141f06780(void* p);

// Null-checked forward to the release/destroy helper at 0x141f06780
void FUN_141de9730(void* p) {
    if (p)
        FUN_141f06780(p);
}
}   // namespace f4m_141de9730

// @f4 0x141de9750
namespace f4m_141de9750 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de9750(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de9750

// @f4 0x141de9760
namespace f4m_141de9760 {
// addr: 0x141de5db0
// src: reasoned from disassembly of hkGeometry construction

struct hkFinishLoadedObjectFlag_141de5db0
{
    int m_finishing;
};

struct Geometry_141de5db0
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
};

extern "C" {
void FUN_141f06780(Geometry_141de5db0* self, hkFinishLoadedObjectFlag_141de5db0 flag);
}

void* FUN_141de9760()
{
    hkFinishLoadedObjectFlag_141de5db0 flag = {0};
    Geometry_141de5db0 obj;
    FUN_141f06780(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_141de9760

// @f4 0x141de97a0
namespace f4m_141de97a0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f22a80(void* apThis);

void FUN_141de97a0(void* apThis)
{
	if (apThis)
		FUN_141f22a80(apThis);
}
}   // namespace f4m_141de97a0

// @f4 0x141de97c0
namespace f4m_141de97c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de97c0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de97c0

// @f4 0x141de97d0
namespace f4m_141de97d0 {
// addr: 0x141de9030
// src: reasoned from disassembly of hkMemoryResourceContainer construction

struct hkFinishLoadedObjectFlag_141de9030
{
    int m_finishing;
};

struct hkMemoryResourceContainer_141de9030
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    long long m_field4;
    long long m_field5;
};

extern "C" {
void FUN_141f22a80(hkMemoryResourceContainer_141de9030* self, hkFinishLoadedObjectFlag_141de9030 flag);
}

void* FUN_141de97d0()
{
    hkFinishLoadedObjectFlag_141de9030 flag = {0};
    hkMemoryResourceContainer_141de9030 obj;
    FUN_141f22a80(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_141de97d0

// @f4 0x141de9810
namespace f4m_141de9810 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f2a860(void* apThis);

void FUN_141de9810(void* apThis)
{
	if (apThis)
		FUN_141f2a860(apThis);
}
}   // namespace f4m_141de9810

// @f4 0x141de9830
namespace f4m_141de9830 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de9830(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de9830

// @f4 0x141de9840
namespace f4m_141de9840 {
void FUN_141f2a860(void* buffer, uint32_t flags);

void* FUN_141de9840()
{
    uint8_t buffer[0xd88];
    FUN_141f2a860(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141de9840

// @f4 0x141de9880
namespace f4m_141de9880 {
// Empty stub: returns immediately without touching any state.
void FUN_141de9880() {
}
}   // namespace f4m_141de9880

// @f4 0x141de9890
namespace f4m_141de9890 {
void FUN_141f2b0a0();

void FUN_141de9890(void)
{
    FUN_141f2b0a0();
    return;
}
}   // namespace f4m_141de9890

// @f4 0x141de98a0
namespace f4m_141de98a0 {
struct Obj_141de98a0
{
    void* FUN_141de98a0();
};

void* Obj_141de98a0::FUN_141de98a0()
{
    return this;
}
}   // namespace f4m_141de98a0

// @f4 0x141de98b0
namespace f4m_141de98b0 {
// src: PC_PDB_2019 0x141de98b0
class hkbMessageLog {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbMessageLog::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de98b0

// @f4 0x141de98c0
namespace f4m_141de98c0 {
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

void FUN_141de98c0(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141de98c0

// @f4 0x141de9900
namespace f4m_141de9900 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f2b0a0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141de9900(void* self, uint32_t flags) {
    FUN_141f2b0a0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141de9900

// @f4 0x141de9950
namespace f4m_141de9950 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e638a0;

void FUN_141de9950(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e638a0;
    }
}
}   // namespace f4m_141de9950

// @f4 0x141de9970
namespace f4m_141de9970 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de9970(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de9970

// @f4 0x141de9980
namespace f4m_141de9980 {
extern unsigned char DAT_142e638a0[];

void* FUN_141de9980()
{
    return DAT_142e638a0;
}
}   // namespace f4m_141de9980

// @f4 0x141de9990
namespace f4m_141de9990 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e638a0[];

Object* FUN_141de9990(Object* apArg1)
{
    apArg1->m0 = DAT_142e638a0;
    return apArg1;
}
}   // namespace f4m_141de9990

// @f4 0x141de99a0
namespace f4m_141de99a0 {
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

void FUN_141de99a0(IntBuffer1415d86a0* buffer)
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
}   // namespace f4m_141de99a0

// @f4 0x141de9a00
namespace f4m_141de9a00 {
// src: placeholder name FUN_141de9a00 (scalar deleting destructor of an hkReferencedObject-derived class; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int DAT_145b02960;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub DAT_14382a4d0;
struct hkHeapStub { virtual void v0(); virtual void v1(); virtual void blockFree(void *p, int numBytes); };
struct hkRouterStub { char pad[0x58]; hkHeapStub *heap; };
class hkBaseObject { public: virtual ~hkBaseObject() {} };
struct hkDerivedStub_141de9a00 {
    void *vtable; short pad8; unsigned short memSizeAndFlags;
    char *m_data; int m_size; int m_capacityAndFlags;
};
void *FUN_141de9a00(hkDerivedStub_141de9a00 *self, unsigned int flags)
{
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(DAT_14382a4d0).bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(int));
    ::new (static_cast<void *>(self)) hkBaseObject();
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
    if (flags & 1) {
        int size = self->memSizeAndFlags == 0xffff ? 0xd90 : self->memSizeAndFlags;
        ((hkRouterStub *)TlsGetValue(DAT_145b02960))->heap->blockFree(self, size);
    }
    return self;
}
}   // namespace f4m_141de9a00

// @f4 0x141de9ab0
namespace f4m_141de9ab0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de9ab0() {
}
}   // namespace f4m_141de9ab0

// @f4 0x141de9ac0
namespace f4m_141de9ac0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de9ac0() {
}
}   // namespace f4m_141de9ac0

// @f4 0x141de9ad0
namespace f4m_141de9ad0 {
struct Obj_141de9ad0
{
    void* FUN_141de9ad0();
};

void* Obj_141de9ad0::FUN_141de9ad0()
{
    return this;
}
}   // namespace f4m_141de9ad0

// @f4 0x141de9ae0
namespace f4m_141de9ae0 {
// src: PC_PDB_2019 0x141de9ae0
class hkbPoweredRagdollControlData {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbPoweredRagdollControlData::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de9ae0

// @f4 0x141de9af0
namespace f4m_141de9af0 {
extern unsigned char DAT_14656ad60[];

void* FUN_141de9af0()
{
    return DAT_14656ad60;
}
}   // namespace f4m_141de9af0

// @f4 0x141de9b00
namespace f4m_141de9b00 {
extern unsigned char DAT_14656ac90[];

void* FUN_141de9b00()
{
    return DAT_14656ac90;
}
}   // namespace f4m_141de9b00

// @f4 0x141de9b10
namespace f4m_141de9b10 {
extern unsigned char DAT_14656ad10[];

void* FUN_141de9b10()
{
    return DAT_14656ad10;
}
}   // namespace f4m_141de9b10

// @f4 0x141de9b20
namespace f4m_141de9b20 {
extern uint8_t DAT_142e641c8;

void FUN_141de9b20(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e641c8;
    }
}
}   // namespace f4m_141de9b20

// @f4 0x141de9b40
namespace f4m_141de9b40 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de9b40(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de9b40

// @f4 0x141de9b50
namespace f4m_141de9b50 {
extern unsigned char DAT_142e641c8[];

void* FUN_141de9b50()
{
    return DAT_142e641c8;
}
}   // namespace f4m_141de9b50

// @f4 0x141de9b60
namespace f4m_141de9b60 {
// Empty stub: returns immediately without touching any state.
void FUN_141de9b60() {
}
}   // namespace f4m_141de9b60

// @f4 0x141de9b70
namespace f4m_141de9b70 {
// Empty stub: returns immediately without touching any state.
void FUN_141de9b70() {
}
}   // namespace f4m_141de9b70

// @f4 0x141de9b80
namespace f4m_141de9b80 {
void FUN_141f2b750(void* object);

void FUN_141de9b80(void* object)
{
    if (object != 0)
        FUN_141f2b750(object);
}
}   // namespace f4m_141de9b80

// @f4 0x141de9ba0
namespace f4m_141de9ba0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de9ba0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de9ba0

// @f4 0x141de9bb0
namespace f4m_141de9bb0 {
// addr: 0x141de5db0
// src: reasoned from disassembly of hkGeometry construction

struct hkFinishLoadedObjectFlag_141de5db0
{
    int m_finishing;
};

struct Geometry_141de5db0
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
};

extern "C" {
void FUN_141f2b750(Geometry_141de5db0* self, hkFinishLoadedObjectFlag_141de5db0 flag);
}

void* FUN_141de9bb0()
{
    hkFinishLoadedObjectFlag_141de5db0 flag = {0};
    Geometry_141de5db0 obj;
    FUN_141f2b750(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_141de9bb0

// @f4 0x141de9c50
namespace f4m_141de9c50 {
class hkcdPlanarSolid
{
public:
	struct Node
	{
		uint8_t raw[0x1C];
	};
};

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator DAT_14382a4d0;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void clear() { m_size = 0; }
	void releaseMemory()
	{
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}
	~hkArray();

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141de9c50
template <>
hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::~hkArray()
{
	clear();
	releaseMemory();
}
}   // namespace f4m_141de9c50

// @f4 0x141de9cc0
namespace f4m_141de9cc0 {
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
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142e641c8[];
extern unsigned char DAT_14382a4d0[];

void* FUN_141de9cc0(Object* apArg1)
{
    apArg1->m0 = DAT_142e641c8;
    int value = (&apArg1->m1c)[0];
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m10, (value & 0x3fffffff) * 0x1c);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de9cc0

// @f4 0x141de9d60
namespace f4m_141de9d60 {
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

void FUN_141de9d60(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de9d60

// @f4 0x141de9db0
namespace f4m_141de9db0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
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
extern unsigned char DAT_142e641c8[];
extern unsigned char DAT_14382a4d0[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* FUN_141de9db0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e641c8;
    int value = (&apArg1->m1c)[0];
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m10, (value & 0x3fffffff) * 0x1c);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    if ((apArg2 & 1) != 0)
    {
        int value3 = 0x28;
        if (apArg1->ma != 0xffff)
        {
            value3 = apArg1->ma;
        }
        Object3* result2 = TlsGetValue(DAT_145b02960);
        result2->m58->vf2(apArg1, value3);
    }
    return apArg1;
}
}   // namespace f4m_141de9db0

// @f4 0x141de9e60
namespace f4m_141de9e60 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Memory/Allocator/hkMemoryAllocator.h
// src: PC_PDB_2019 0x141de9e60 (void hkArrayBase<struct hkcdPlanarSolid::Node>::_clearAndDeallocate(class hkMemoryAllocator &))

class hkcdPlanarSolid
{
public:
    struct Node
    {
        uint8_t unknown000[0x1c];
    };
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut);
    // src: PC_PDB_2019 0x14174c9b0 (hkMemoryAllocator::bufFree)
    virtual void bufFree(void* p, int numBytes);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF), DONT_DEALLOCATE_FLAG = int(0x80000000) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        const int SIZE_ELEM = sizeof(T);
        int numBytes = getCapacity() * SIZE_ELEM;
        void* dataPtr = m_data;
        alloc.bufFree(dataPtr, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<hkcdPlanarSolid::Node>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_141de9e60

// @f4 0x141de9ed0
namespace f4m_141de9ed0 {
// src: PC_PDB_2019 0x141de9ed0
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

namespace hkcdPlanarSolid
{
	struct Node
	{
		char m_pad[28];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141de9ed0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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

template void hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141de9ed0

// @f4 0x141de9f80
namespace f4m_141de9f80 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f34790(void* apThis);

void FUN_141de9f80(void* apThis)
{
	if (apThis)
		FUN_141f34790(apThis);
}
}   // namespace f4m_141de9f80

// @f4 0x141de9fa0
namespace f4m_141de9fa0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de9fa0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de9fa0

// @f4 0x141de9fb0
namespace f4m_141de9fb0 {
// src: PC_PDB_2019 0x141de9fb0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkcdShape
{
public:
    hkcdShape(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x20];
};

void* getVtablehkcdShape()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkcdShape shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141de9fb0

// @f4 0x141de9fd0
namespace f4m_141de9fd0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de9fd0() {
}
}   // namespace f4m_141de9fd0

// @f4 0x141de9fe0
namespace f4m_141de9fe0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de9fe0() {
}
}   // namespace f4m_141de9fe0

// @f4 0x141de9ff0
namespace f4m_141de9ff0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de9ff0() {
}
}   // namespace f4m_141de9ff0
