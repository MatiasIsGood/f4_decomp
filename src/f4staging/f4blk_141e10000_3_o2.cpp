// src/f4staging/f4blk_141e10000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141e13020
namespace f4m_141e13020 {
struct hkReferencedObject_141e13020 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141e13020 {
    const hkReferencedObject_141e13020* m_pntr;
    ~hkRefPtr_141e13020() {
        const hkReferencedObject_141e13020* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase_141e13020 {
    hkRefPtr_141e13020* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141e13020
void hkArrayBase_141e13020::clear() {
    hkRefPtr_141e13020* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141e13020();
    }
    m_size = 0;
}
}   // namespace f4m_141e13020

// @f4 0x141e130d0
namespace f4m_141e130d0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void clearAndDeallocate();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, (this->m_capacityAndFlags & hkArrayBase<T>::CAPACITY_MASK) * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkaFootstepAnalysisInfo : public hkReferencedObject {};

// src: PC_PDB_2019 0x141e130d0
template <>
void hkArray<hkRefPtr<hkaFootstepAnalysisInfo>, hkContainerHeapAllocator>::clearAndDeallocate() {
    destruct(m_data, m_size);
    m_size = 0;
    releaseMemory();
}
}   // namespace f4m_141e130d0

// @f4 0x141e131c0
namespace f4m_141e131c0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e98938;

void FUN_141e131c0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e98938;
    }
}
}   // namespace f4m_141e131c0

// @f4 0x141e131e0
namespace f4m_141e131e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e131e0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e131e0

// @f4 0x141e131f0
namespace f4m_141e131f0 {
extern unsigned char DAT_142e98938[];

void* FUN_141e131f0()
{
    return DAT_142e98938;
}
}   // namespace f4m_141e131f0

// @f4 0x141e13200
namespace f4m_141e13200 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e98938[];

Object* FUN_141e13200(Object* apArg1)
{
    apArg1->m0 = DAT_142e98938;
    return apArg1;
}
}   // namespace f4m_141e13200

// @f4 0x141e13210
namespace f4m_141e13210 {
class Allocator;

class Allocator_141e13210 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

struct Object2_141e13210 {
    void* data;        
    uint32_t field;    
    int32_t count;     
};

struct Object_141e13210 {
    uint64_t unk00;           
    uint64_t unk08;           
    uint64_t unk10;           
    uint64_t unk18;           
    uint64_t unk20;           
    uint64_t unk28;           
    uint64_t unk30;           
    Object2_141e13210 first;   
    Object2_141e13210 second;  
};

static inline void releaseBuffer_141e13210(Allocator_141e13210* allocator, Object2_141e13210* buffer, uint32_t elementSize)
{
    int32_t count = buffer->count;
    buffer->field = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * elementSize;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}

void FUN_1419aec80(Object_141e13210* object);

void FUN_141e13210(Object_141e13210* object)
{
    Allocator_141e13210* allocator = reinterpret_cast<Allocator_141e13210*>(&DAT_14382a4d0);
    releaseBuffer_141e13210(allocator, &object->second, 4);
    releaseBuffer_141e13210(allocator, &object->first, 48);
    return FUN_1419aec80(object);
}
}   // namespace f4m_141e13210

// @f4 0x141e132b0
namespace f4m_141e132b0 {
// src: PC_PDB_2019 0x141e132b0
// Havok's memory router keeps its heap allocator in a thread-local router; the allocator hands
// out and takes back raw blocks of memory. The object records the size it was allocated with in
// its header, so delete can return the right number of bytes.

extern unsigned int DAT_145b02960;   // hkMemoryRouter's thread-local slot index
extern void* (__stdcall* DAT_142c175d0)(unsigned long tlsSlot);   // the imported TlsGetValue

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
        return *static_cast<hkMemoryRouter*>(DAT_142c175d0(DAT_145b02960));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

class hkaInterleavedUncompressedAnimation
{
public:
    static void operator delete(void* p, unsigned __int64 nbytes);

    void* m_vtable;             // +0x00
    unsigned short m_refCount;  // +0x08
    unsigned short m_memSize;   // +0x0a
};

void hkaInterleavedUncompressedAnimation::operator delete(void* p, unsigned __int64 nbytes)
{
    unsigned int numBytes = (unsigned int)nbytes;
    unsigned short recorded = ((hkaInterleavedUncompressedAnimation*)p)->m_memSize;
    if (recorded != 0xFFFF)
        numBytes = recorded;
    hkMemoryRouter::getInstance().heap().blockFree(p, numBytes);
}
}   // namespace f4m_141e132b0

// @f4 0x141e13300
namespace f4m_141e13300 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141e13210(void* self);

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

hkObj* target_141e13300(hkObj* self, uint32_t flags) {
    FUN_141e13210(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x58 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e13300

// @f4 0x141e13370
namespace f4m_141e13370 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e98d78;

void FUN_141e13370(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e98d78;
    }
}
}   // namespace f4m_141e13370

// @f4 0x141e13390
namespace f4m_141e13390 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e13390(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e13390

// @f4 0x141e133a0
namespace f4m_141e133a0 {
extern unsigned char DAT_142e98d78[];

void* FUN_141e133a0()
{
    return DAT_142e98d78;
}
}   // namespace f4m_141e133a0

// @f4 0x141e133b0
namespace f4m_141e133b0 {
struct Obj_141e133b0
{
    void* FUN_141e133b0();
};

void* Obj_141e133b0::FUN_141e133b0()
{
    return this;
}
}   // namespace f4m_141e133b0

// @f4 0x141e133c0
namespace f4m_141e133c0 {
struct Obj_141e133c0
{
    void* FUN_141e133c0();
};

void* Obj_141e133c0::FUN_141e133c0()
{
    return this;
}
}   // namespace f4m_141e133c0

// @f4 0x141e133d0
namespace f4m_141e133d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e98d78[];

Object* FUN_141e133d0(Object* apArg1)
{
    apArg1->m0 = DAT_142e98d78;
    return apArg1;
}
}   // namespace f4m_141e133d0

// @f4 0x141e13690
namespace f4m_141e13690 {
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

void FUN_141e13690(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e13690

// @f4 0x141e136e0
namespace f4m_141e136e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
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
    hkMemoryAllocator* m_heap;   // 58
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t pad0c;
};
class hkaLosslessCompressedAnimation : public hkReferencedObject {
public:
    virtual ~hkaLosslessCompressedAnimation();
    uint8_t m_state[0xd0];
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSizeAndFlags == 0xffff ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
    }
    void* FUN_141e136e0(unsigned int flags);   // scalar deleting destructor (unnamed)
};

// unnamed vector deleting destructor of hkaLosslessCompressedAnimation (sizeof == 0xe0)
void* hkaLosslessCompressedAnimation::FUN_141e136e0(unsigned int flags) {
    this->hkaLosslessCompressedAnimation::~hkaLosslessCompressedAnimation();
    if (flags & 1)
        hkaLosslessCompressedAnimation::operator delete(this, sizeof(hkaLosslessCompressedAnimation));
    return this;
}
}   // namespace f4m_141e136e0

// @f4 0x141e13750
namespace f4m_141e13750 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_141e13750;

struct Object_141e13750
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142e98f98[];

void FUN_141e13750(Object_141e13750* apArg1)
{
    if (apArg1 != 0)
    {
        apArg1->m10 = 1;
        apArg1->m0 = DAT_142e98f98;
    }
}
}   // namespace f4m_141e13750

// @f4 0x141e13770
namespace f4m_141e13770 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e13770(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e13770

// @f4 0x141e13780
namespace f4m_141e13780 {
extern unsigned char DAT_142e98f98[];

void* FUN_141e13780()
{
    return DAT_142e98f98;
}
}   // namespace f4m_141e13780

// @f4 0x141e13790
namespace f4m_141e13790 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142e98f98[];

Object* FUN_141e13790(Object* apArg1)
{
    apArg1->m10 = 1;
    apArg1->m0 = DAT_142e98f98;
    return apArg1;
}
}   // namespace f4m_141e13790

// @f4 0x141e137b0
namespace f4m_141e137b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* m48; // +0x48
    int m50; // +0x50
    int m54; // +0x54
    uint8_t pad58[0x8];
    void* m60; // +0x60
    int m68; // +0x68
    int m6c; // +0x6c
    void* m70; // +0x70
    int m78; // +0x78
    int m7c; // +0x7c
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

void* FUN_141e137b0(Object* apArg1)
{
    int value = apArg1->m7c;
    apArg1->m78 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m70, (value & 0x3fffffff) * 4);
    }
    apArg1->m70 = 0;
    apArg1->m7c = 0x80000000;
    int value2 = (&apArg1->m6c)[0];
    apArg1->m68 = 0;
    if (value2 >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m60, (value2 & 0x3fffffff) * 4);
    }
    apArg1->m60 = 0;
    (&apArg1->m6c)[0] = 0x80000000;
    int value3 = apArg1->m54;
    apArg1->m50 = 0;
    if (value3 >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m48, (value3 & 0x3fffffff) * 0x10);
    }
    apArg1->m48 = 0;
    (&apArg1->m54)[0] = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e137b0

// @f4 0x141e13890
namespace f4m_141e13890 {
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

void FUN_141e13890(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e13890

// @f4 0x141e138e0
namespace f4m_141e138e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141e137b0(void* self);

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

hkObj* target_141e138e0(hkObj* self, uint32_t flags) {
    FUN_141e137b0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e138e0

// @f4 0x141e13960
namespace f4m_141e13960 {
// Empty stub: returns immediately without touching any state.
void FUN_141e13960() {
}
}   // namespace f4m_141e13960

// @f4 0x141e13990
namespace f4m_141e13990 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141e13990(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e13990

// @f4 0x141e139a0
namespace f4m_141e139a0 {
void FUN_141fa3bc0(void* out, int value);

void* FUN_141e139a0()
{
    uint8_t buffer[0xb8];
    FUN_141fa3bc0(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141e139a0

// @f4 0x141e139f0
namespace f4m_141e139f0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e139f0() {
}
}   // namespace f4m_141e139f0

// @f4 0x141e13a00
namespace f4m_141e13a00 {
extern void* DAT_142e999f8;

void FUN_141fa86d0(void* object);

void FUN_141e13a00(void* object, int flags)
{
    if (!object)
        return;

    *(void**)object = &DAT_142e999f8;

    if (flags != 0)
        FUN_141fa86d0(object);
}
}   // namespace f4m_141e13a00

// @f4 0x141e13a20
namespace f4m_141e13a20 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141e13a20(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e13a20

// @f4 0x141e13a30
namespace f4m_141e13a30 {
extern unsigned char DAT_142e999f8[];

void* FUN_141e13a30()
{
    return DAT_142e999f8;
}
}   // namespace f4m_141e13a30

// @f4 0x141e13a40
namespace f4m_141e13a40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e999f8[];
void FUN_141fa86d0(Object*, int);

void* FUN_141e13a40(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e999f8;
    if (apArg2 != 0)
    {
        FUN_141fa86d0(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_141e13a40

// @f4 0x141e13a80
namespace f4m_141e13a80 {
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

void FUN_141e13a80(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e13a80

// @f4 0x141e13ad0
namespace f4m_141e13ad0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141fa8650(void* self);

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

hkObj* target_141e13ad0(hkObj* self, uint32_t flags) {
    FUN_141fa8650(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x58 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e13ad0

// @f4 0x141e13b40
namespace f4m_141e13b40 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142de42f8;

void FUN_141e13b40(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de42f8;
    }
}
}   // namespace f4m_141e13b40

// @f4 0x141e13b60
namespace f4m_141e13b60 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e13b60(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e13b60

// @f4 0x141e13b70
namespace f4m_141e13b70 {
extern unsigned char DAT_142de42f8[];

void* FUN_141e13b70()
{
    return DAT_142de42f8;
}
}   // namespace f4m_141e13b70

// @f4 0x141e13b80
namespace f4m_141e13b80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142de42f8[];

Object* FUN_141e13b80(Object* apArg1)
{
    apArg1->m0 = DAT_142de42f8;
    return apArg1;
}
}   // namespace f4m_141e13b80

// @f4 0x141e13b90
namespace f4m_141e13b90 {
// src: PC_PDB_2019 0x141e13b90
class hkaReferencePoseAnimation {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkaReferencePoseAnimation::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e13b90

// @f4 0x141e13ba0
namespace f4m_141e13ba0 {
// src: PC_PDB_2019 0x141e13ba0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkBool
{
    hkBool() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x3];
};

struct hkBool_14
{
    hkBool_14() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x3];
};

struct hkBool_20
{
    hkBool_20() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_21
{
    hkBool_21() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x6];
};

class hknpCompressedMeshShapeCinfo
{
public:
    hknpCompressedMeshShapeCinfo();
    virtual ~hknpCompressedMeshShapeCinfo();

    float m_convexRadius;   // 08
    hkBool m_mergeCoplanarTriangles;   // 0C hkBool
    float m_mergeCoplanarTrianglesTolerance;   // 10
    hkBool_14 m_flagInteriorTriangles;   // 14 hkBool
    float m_triangleDegeneracyTolerance;   // 18
    float m_maxConvexShapeError;   // 1C
    hkBool_20 m_preserveVertexOrder;   // 20 hkBool
    hkBool_21 m_optimizeForSpeed;   // 21 hkBool
    void* m_triangleIndexToShapeKeyMap;   // 28 hkArray<unsigned int,hkContainerHeapAllocator>*
    void* m_triangleIndexToVertexOrderMap;   // 30 hkArray<unsigned char,hkContainerHeapAllocator>*
};

hknpCompressedMeshShapeCinfo::hknpCompressedMeshShapeCinfo()
    : m_convexRadius(0.0f), m_mergeCoplanarTriangles(), m_mergeCoplanarTrianglesTolerance(0.00999999978f), m_flagInteriorTriangles(), m_triangleDegeneracyTolerance(1.00000001e-07f), m_maxConvexShapeError(340282001837565597733306976381245063168.0f), m_preserveVertexOrder(), m_optimizeForSpeed(), m_triangleIndexToShapeKeyMap(0), m_triangleIndexToVertexOrderMap(0)
{
}
}   // namespace f4m_141e13ba0

// @f4 0x141e13bf0
namespace f4m_141e13bf0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkGeometry
{
    uint8_t unknown000[0x18];
    int numVertices;
};

struct Base
{
    uint8_t unknown000[0x38];
};

class hknpDefaultCompressedMeshShapeCinfo : public Base
{
public:
    hkGeometry* geometry;
    uint8_t unknown040[0x10];

    int getNumVertices() const
    {
        if (geometry != nullptr)
        {
            return geometry->numVertices;
        }
        return 0;
    }
};

int FUN_141e13bf0(const hknpDefaultCompressedMeshShapeCinfo* object)
{
    return object->getNumVertices();
}
}   // namespace f4m_141e13bf0

// @f4 0x141e13c10
namespace f4m_141e13c10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkGeometry
{
    uint8_t unknown000[0x28];
    int unknown028;
};

struct hknpDefaultCompressedMeshShapeCinfo
{
    uint8_t unknown000[0x38];
    hkGeometry* geometry;
    uint8_t unknown040[0x10];
};

int FUN_141e13c10(const hknpDefaultCompressedMeshShapeCinfo* object)
{
    if (object->geometry != nullptr)
    {
        return object->geometry->unknown028;
    }
    return 0;
}
}   // namespace f4m_141e13c10

// @f4 0x141e13c30
namespace f4m_141e13c30 {
// Havok geometry and shape-cinfo types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141e13c30

class hkVector4f
{
public:
    __m128 m_quad; // 0x00
};

template <typename T>
class hkArray
{
public:
    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c

    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount; // 0x08
};

class hkGeometry : public hkReferencedObject
{
public:
    hkArray<hkVector4f> m_vertices; // 0x10
};

class hknpCompressedMeshShapeCinfo
{
public:
    virtual ~hknpCompressedMeshShapeCinfo();

private:
    unsigned long long m_reserved[6]; // 0x08
};

class hknpDefaultCompressedMeshShapeCinfo : public hknpCompressedMeshShapeCinfo
{
public:
    virtual void getVertex(int vi, hkVector4f& vertexOut) const;

private:
    const hkGeometry* m_geometry; // 0x38
};

void hknpDefaultCompressedMeshShapeCinfo::getVertex(int vi, hkVector4f& vertexOut) const
{
    vertexOut.m_quad = m_geometry->m_vertices[vi].m_quad;
}
}   // namespace f4m_141e13c30

// @f4 0x141e13c50
namespace f4m_141e13c50 {
void FUN_141e13c50(int64_t argument1,int argument2,uint32_t *argument3)
{
  uint32_t *value1;

  value1 = (uint32_t *)
           ((int64_t)argument2 * 0x10 + *(int64_t *)(*(int64_t *)(argument1 + 0x38) + 0x20));
  *argument3 = *value1;
  argument3[1] = value1[1];
  argument3[2] = value1[2];
  return;
}
}   // namespace f4m_141e13c50

// @f4 0x141e13c80
namespace f4m_141e13c80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct TriangleShapeTagEntry
{
    uint8_t unknown000[0xc];
    uint16_t triangleShapeTag;
    uint8_t unknown00e[2];
};

struct hknpDefaultCompressedMeshShapeCinfo_Data
{
    uint8_t unknown000[0x20];
    TriangleShapeTagEntry* triangleShapeTags;
};

struct hknpDefaultCompressedMeshShapeCinfo
{
    uint8_t unknown000[0x38];
    hknpDefaultCompressedMeshShapeCinfo_Data* data;
};

unsigned short FUN_141e13c80(const hknpDefaultCompressedMeshShapeCinfo* object, int index)
{
    return object->data->triangleShapeTags[index].triangleShapeTag;
}
}   // namespace f4m_141e13c80

// @f4 0x141e13ca0
namespace f4m_141e13ca0 {
// src: PC_PDB_2019 0x141e13ca0
class hknpDefaultCompressedMeshShapeCinfo {
public:
    virtual int getNumConvexShapes() const;
};

int hknpDefaultCompressedMeshShapeCinfo::getNumConvexShapes() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x48);
}
}   // namespace f4m_141e13ca0

// @f4 0x141e13cb0
namespace f4m_141e13cb0 {
struct Table_141e13cb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* entries;
};

void* FUN_141e13cb0(const Table_141e13cb0* table, int index)
{
    return (uint8_t*)table->entries + (int64_t)index * 128;
}
}   // namespace f4m_141e13cb0

// @f4 0x141e13cd0
namespace f4m_141e13cd0 {
// Havok physics shape-cinfo types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141e13cd0

class hknpShapeInstance
{
public:
    unsigned long long m_reserved[11]; // 0x00
    unsigned short m_tag;              // 0x58
    unsigned long long m_rest[4];      // 0x60
};

class hknpCompressedMeshShapeCinfo
{
public:
    virtual ~hknpCompressedMeshShapeCinfo();

private:
    unsigned long long m_reserved[6]; // 0x08
};

class hknpDefaultCompressedMeshShapeCinfo : public hknpCompressedMeshShapeCinfo
{
public:
    virtual unsigned short getConvexShapeTag(int convexIndex) const;

private:
    const void* m_geometry;                  // 0x38
    const hknpShapeInstance* m_convexShapes; // 0x40
    int m_numConvexShapes;                   // 0x48
};

unsigned short hknpDefaultCompressedMeshShapeCinfo::getConvexShapeTag(int convexIndex) const
{
    return m_convexShapes[convexIndex].m_tag;
}
}   // namespace f4m_141e13cd0

// @f4 0x141e13f10
namespace f4m_141e13f10 {
class hkTransformf;
class hkAabb;

namespace hkAabbUtil
{
    void calcAabb(const hkTransformf& transform, const hkAabb& aabbIn, hkAabb& aabbOut);
}

class hknpCompressedMeshShape
{
public:
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

protected:
    const hkAabb& getAabb() const;
};

// src: PC_PDB_2019 0x141e13f10
void hknpCompressedMeshShape::calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const
{
    hkAabbUtil::calcAabb(transform, getAabb(), aabbOut);
}
}   // namespace f4m_141e13f10

// @f4 0x141e13f50
namespace f4m_141e13f50 {
class hknpCompressedMeshShape { public: virtual int calcSize() const; };
// src: PC_PDB_2019 0x141e13f50
int hknpCompressedMeshShape::calcSize() const { return 160; }
}   // namespace f4m_141e13f50

// @f4 0x141e13f60
namespace f4m_141e13f60 {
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

void FUN_141e13f60(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e13f60

// @f4 0x141e13fb0
namespace f4m_141e13fb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141e13e10(void* self);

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

hkObj* target_141e13fb0(hkObj* self, uint32_t flags) {
    FUN_141e13e10(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e13fb0
