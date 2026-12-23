// src/f4staging/f4blk_1418a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <windows.h>
#include <new>

// @f4 0x1418af030
namespace f4m_1418af030 {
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

struct hkRefPtr_1418af030 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1418af030();
};

hkRefPtr_1418af030::~hkRefPtr_1418af030() {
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
}   // namespace f4m_1418af030

// @f4 0x1418af370
namespace f4m_1418af370 {
// src: PC_PDB_2019 0x1418af370

struct hkRefObj_1418af370 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkbClipTrigger_1418af370 {
    uint8_t unk00[0x10];
    hkRefObj_1418af370* m_pntr;
};

void target_1418af370(hkbClipTrigger_1418af370* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_1418af370

// @f4 0x1418af4c0
namespace f4m_1418af4c0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1418af4c0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418af4c0

// @f4 0x1418af4f0
namespace f4m_1418af4f0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1418af4f0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418af4f0

// @f4 0x1418af520
namespace f4m_1418af520 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1418af520(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418af520

// @f4 0x1418af550
namespace f4m_1418af550 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1418af550(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418af550

// @f4 0x1418af580
namespace f4m_1418af580 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1418af580(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418af580

// @f4 0x1418af5b0
namespace f4m_1418af5b0 {
extern uint32_t DAT_145b02960;

struct ThreadContext_1418af5b0
{
    uint8_t unk00[0x58];
    void* context;
};

struct Dispatcher_1418af5b0
{
    virtual void unk00();
    virtual void unk08();
    virtual void dispatch(void* object, uint32_t size);
};

void FUN_1418af5b0(void* object)
{
    if (object != 0)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        ThreadContext_1418af5b0* threadContext = (ThreadContext_1418af5b0*)tls;
        Dispatcher_1418af5b0* dispatcher = (Dispatcher_1418af5b0*)threadContext->context;
        dispatcher->dispatch(object, 0xf0);
    }
}
}   // namespace f4m_1418af5b0

// @f4 0x1418af5f0
namespace f4m_1418af5f0 {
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

void FUN_1418af5f0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418af5f0

// @f4 0x1418af640
namespace f4m_1418af640 {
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

void FUN_1418af640(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418af640

// @f4 0x1418af690
namespace f4m_1418af690 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1418af690(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace f4m_1418af690

// @f4 0x1418af6d0
namespace f4m_1418af6d0 {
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

void FUN_1418af6d0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418af6d0

// @f4 0x1418af930
namespace f4m_1418af930 {
class hkReferencedObject {
public:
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

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_1418af930 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418af930
template <>
void hkRefPtr<Obj_1418af930>::operator=(Obj_1418af930* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1418af930

// @f4 0x1418af9c0
namespace f4m_1418af9c0 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x1418af9c0)

struct hkRefObj_1418af9c0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_1418af9c0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_1418af9c0 {
    const hkRefObj_1418af9c0* m_pntr;

    void FUN_1418af9c0(const hkRefPtr_1418af9c0& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_1418af9c0(hkRefPtr_1418af9c0* a, const hkRefPtr_1418af9c0& b) {
    a->FUN_1418af9c0(b);
}
}   // namespace f4m_1418af9c0

// @f4 0x1418afa60
namespace f4m_1418afa60 {
class hkReferencedObject {
public:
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

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_1418afa60 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418afa60
template <>
void hkRefPtr<Obj_1418afa60>::operator=(Obj_1418afa60* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1418afa60

// @f4 0x1418afaf0
namespace f4m_1418afaf0 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    unsigned char m19; // +0x19
    unsigned char m1a; // +0x1a
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    unsigned char m19; // +0x19
    unsigned char m1a; // +0x1a
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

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

void* FUN_1418afaf0(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    void* value3 = apArg2->m10;
    if (apArg2->m10 != 0)
    {
        void* value2 = apArg2->m10;
        HkAddReference(apArg2->m10);
        value3 = value2;
    }
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value3;
    apArg1->m18 = apArg2->m18;
    apArg1->m19 = apArg2->m19;
    apArg1->m1a = apArg2->m1a;
    return apArg1;
}
}   // namespace f4m_1418afaf0

// @f4 0x1418afc40
namespace f4m_1418afc40 {
extern uint32_t DAT_145b02960;

struct ThreadData_1418afc40 {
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

struct AllocatorInterface_1418afc40 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* pointer, uint32_t size);
};

void* FUN_1418afc40(void* pointer, uint8_t flags)
{
    if ((flags & 1) != 0 && pointer != 0) {
        void* threadData = TlsGetValue(DAT_145b02960);
        ThreadData_1418afc40* data = (ThreadData_1418afc40*)threadData;
        AllocatorInterface_1418afc40* allocator = (AllocatorInterface_1418afc40*)data->allocator;
        allocator->unk10(pointer, 0xf0);
    }
    return pointer;
}
}   // namespace f4m_1418afc40

// @f4 0x1418afc80
namespace f4m_1418afc80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Havok's allocator interface: slot 0 is the destructor, slot 2 frees a block.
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

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The reference-counted base of Havok objects; the allocated size lives in the top half of the count word.
class hkReferencedObject : public hkBaseObject {
public:
    hkReferencedObject() : m_referenceCount(1), m_memSize(0xffff) {}
    virtual ~hkReferencedObject() {}

    uint16_t m_referenceCount;
    uint16_t m_memSize;
};

class hkaAnimation;

// Binds an animation's tracks to a skeleton's bones.  src: PC_PDB_2019
class hkaAnimationBinding : public hkReferencedObject {
public:
    hkaAnimationBinding() {}
    virtual ~hkaAnimationBinding();

    // The class allocator: blocks go back to the heap of the calling thread's router.
    static void operator delete(void* p)
    {
        hkaAnimationBinding* object = static_cast<hkaAnimationBinding*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSize == 0xffff ? sizeof(hkaAnimationBinding) : object->m_memSize);
    }

    const char* m_originalSkeletonName;
    hkaAnimation* m_animation;
    char m_transformTrackToBoneIndices[16];
    char m_floatTrackToFloatSlotIndices[16];
    char m_partitionIndices[16];
    signed char m_blendHint;
};

// Constructing one here emits the class's vtable, and with it the scalar deleting destructor.
// src: PC_PDB_2019 0x1418afc80
template <class T> void ConstructInPlace(void* where) { ::new (where) T; }
template void ConstructInPlace<hkaAnimationBinding>(void*);
}   // namespace f4m_1418afc80

// @f4 0x1418afce0
namespace f4m_1418afce0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1418af1c0(void* self);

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

hkObj* target_1418afce0(hkObj* self, uint32_t flags) {
    FUN_1418af1c0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x160 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418afce0

// @f4 0x1418afd40
namespace f4m_1418afd40 {
extern uint32_t DAT_145b02960;

struct ThreadLocal1418afd40_1418afd40
{
    uint8_t unk00[0x58];                                 
    void* allocator;                                     
};

struct Allocator1418afd40_1418afd40
{
    virtual void unk00() = 0;                            
    virtual void unk08() = 0;                            
    virtual void unk10(void* memory, uint32_t size) = 0;  
};

struct RefObject1418afd40_1418afd40
{
    virtual void unk00() = 0;                            
    virtual void unk08() = 0;                            
    virtual void unk10() = 0;                            
    virtual void unk18() = 0;                            

    union
    {
        uint32_t combined;                               
        struct
        {
            uint16_t low;                                
            uint16_t high;                               
        } halves;                                        
    } counts;                                            
};

struct Owner1418afd40_1418afd40
{
    uint8_t unk00[0x10];                                 
    RefObject1418afd40_1418afd40* object;                          
};

uintptr_t FUN_1418afd40(uintptr_t ownerAddr, uint32_t flags)
{
    Owner1418afd40_1418afd40* owner = (Owner1418afd40_1418afd40*)ownerAddr;
    RefObject1418afd40_1418afd40* object = owner->object;
    if (object != 0 && object->counts.halves.high != 0)
    {
        uint32_t oldCount;
        uint32_t newCount;
        do
        {
            oldCount = object->counts.combined;
            newCount = (oldCount & 0xFFFF0000u) | ((oldCount - 1) & 0xFFFFu);
        } while (_InterlockedCompareExchange((long*)&object->counts.combined, (long)newCount, (long)oldCount) != (long)oldCount);

        if ((uint16_t)newCount == 0)
            object->unk18();
    }

    owner->object = 0;

    if ((flags & 1) != 0 && ownerAddr > 0)
    {
        ThreadLocal1418afd40_1418afd40* tls = (ThreadLocal1418afd40_1418afd40*)TlsGetValue(DAT_145b02960);
        Allocator1418afd40_1418afd40* allocator = (Allocator1418afd40_1418afd40*)tls->allocator;
        allocator->unk10((void*)ownerAddr, 0x20);
    }

    return ownerAddr;
}
}   // namespace f4m_1418afd40

// @f4 0x1418afde0
namespace f4m_1418afde0 {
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

extern void FUN_1418af3e0(hkReferencedObject* self);

void* FUN_1418afde0(hkReferencedObject* self, unsigned int flags)
{
    FUN_1418af3e0(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_1418afde0

// @f4 0x1418aff40
namespace f4m_1418aff40 {
struct FUN_1418aff40_Struct
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" void FUN_1418aff40(FUN_1418aff40_Struct* self, void* param_rdx)
{
    uint32_t flags = self->unk0c;
    void* obj = param_rdx;
    self->unk08 = 0;
    if ((int32_t)flags >= 0)
    {
        void** vtable = *reinterpret_cast<void***>(obj);
        void* data = self->unk00;
        uint32_t count = flags & 0x3fffffffU;
        uint32_t size = count * 0xf0U;
        typedef void (*FUN_VTABLE_FUNC)(void*, void*, uint32_t);
        FUN_VTABLE_FUNC func = reinterpret_cast<FUN_VTABLE_FUNC>(vtable[4]);
        func(obj, data, size);
    }
    self->unk00 = nullptr;
    self->unk0c = 0x80000000U;
}
}   // namespace f4m_1418aff40

// @f4 0x1418affa0
namespace f4m_1418affa0 {
class PooledBlockHeap
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Free(void* block, uint32_t bytes);
};

// Sixteen-byte elements; the top bit of capacity marks a block the array does not own.
struct PooledPairArray {
    void* data;
    uint32_t size;
    int32_t capacity;
};

// src: reasoned name (empties the array and returns its block to the heap it came from)
void FUN_1418affa0(PooledPairArray* array, PooledBlockHeap* heap)
{
    array->size = 0;
    if (array->capacity >= 0) {
        heap->Free(array->data, (array->capacity & 0x3fffffff) * 16);
    }
    array->data = nullptr;
    array->capacity = 0x80000000;
}
}   // namespace f4m_1418affa0
