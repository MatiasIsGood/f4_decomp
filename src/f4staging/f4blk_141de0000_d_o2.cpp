// src/f4staging/f4blk_141de0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x141ded060
namespace f4m_141ded060 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141debd80(void* self);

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

hkObj* target_141ded060(hkObj* self, uint32_t flags) {
    FUN_141debd80(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ded060

// @f4 0x141ded0c0
namespace f4m_141ded0c0 {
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

hkObj* target_141ded0c0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ded0c0

// @f4 0x141ded120
namespace f4m_141ded120 {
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

hkObj* target_141ded120(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ded120

// @f4 0x141ded180
namespace f4m_141ded180 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141debea0(void* self);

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

hkObj* target_141ded180(hkObj* self, uint32_t flags) {
    FUN_141debea0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ded180

// @f4 0x141ded1e0
namespace f4m_141ded1e0 {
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

hkObj* target_141ded1e0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ded1e0

// @f4 0x141ded240
namespace f4m_141ded240 {
struct Object_141ded240
{
    void* vtable;              
    uint8_t unk08[2];          
    uint16_t sizeField;        
    uint8_t unk0c[0xc];        
    uint64_t member18;         
    uint64_t member20;         
};

extern uint32_t DAT_145b02960;
extern char DAT_142c4a7c0;
extern void* DAT_142c175d0;

void FUN_1414b01c0(void* member);

Object_141ded240* FUN_141ded240(Object_141ded240* object, unsigned int deleteFlags)
{
    FUN_1414b01c0(&object->member20);
    FUN_1414b01c0(&object->member18);
    object->vtable = &DAT_142c4a7c0;
    if (deleteFlags & 1)
    {
        uint16_t size = object->sizeField;
        uint32_t allocSize = 0x30;
        if (size != 0xffff)
            allocSize = size;
        void* tls = ((void*(__stdcall*)(uint32_t))DAT_142c175d0)(DAT_145b02960);
        void* manager = *(void**)((uint8_t*)tls + 0x58);
        void** vtbl = *(void***)manager;
        ((void(__fastcall*)(void*, Object_141ded240*, uint32_t))vtbl[2])(manager, object, allocSize);
    }
    return object;
}
}   // namespace f4m_141ded240

// @f4 0x141ded2b0
namespace f4m_141ded2b0 {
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

hkObj* target_141ded2b0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ded2b0

// @f4 0x141ded310
namespace f4m_141ded310 {
void FUN_1414b01c0(void* self);

extern uint32_t DAT_145b02960;
extern char DAT_142c4a7c0;

struct Allocator_141ded310
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsData_141ded310
{
    char pad00[0x58];
    Allocator_141ded310* allocator;
};

struct Object_141ded310
{
    void* vtable;
    uint16_t unk08;
    uint16_t size0a;
};

Object_141ded310* FUN_141ded310(Object_141ded310* self, int flags)
{
    FUN_1414b01c0((char*)self + 0x18);
    self->vtable = &DAT_142c4a7c0;

    if (flags & 1)
    {
        uint32_t size = 0x50;
        if (self->size0a != 0xffff)
            size = self->size0a;

        TlsData_141ded310* tls = (TlsData_141ded310*)TlsGetValue(DAT_145b02960);
        Allocator_141ded310* allocator = tls->allocator;
        allocator->unk10(self, size);
    }

    return self;
}
}   // namespace f4m_141ded310

// @f4 0x141ded380
namespace f4m_141ded380 {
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

hkObj* target_141ded380(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ded380

// @f4 0x141ded3e0
namespace f4m_141ded3e0 {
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

hkObj* target_141ded3e0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ded3e0

// @f4 0x141ded4d0
namespace f4m_141ded4d0 {
struct hkReferencedObject_141ded4d0 {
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

struct hkRefPtr_141ded4d0 {
    const hkReferencedObject_141ded4d0* m_pntr;
    ~hkRefPtr_141ded4d0() {
        const hkReferencedObject_141ded4d0* p = m_pntr;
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

struct hkMemoryAllocator_141ded4d0 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_141ded4d0 {
    hkRefPtr_141ded4d0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141ded4d0& alloc);
};

// src: PC_PDB_2019 0x141ded4d0
void hkArrayBase_141ded4d0::_clearAndDeallocate(hkMemoryAllocator_141ded4d0& alloc) {
    hkRefPtr_141ded4d0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141ded4d0();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_141ded4d0));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141ded4d0

// @f4 0x141ded5a0
namespace f4m_141ded5a0 {
struct hkReferencedObject_141ded5a0 {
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

struct hkRefPtr_141ded5a0 {
    const hkReferencedObject_141ded5a0* m_pntr;
    ~hkRefPtr_141ded5a0() {
        const hkReferencedObject_141ded5a0* p = m_pntr;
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

struct hkMemoryAllocator_141ded5a0 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_141ded5a0 {
    hkRefPtr_141ded5a0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141ded5a0& alloc);
};

// src: PC_PDB_2019 0x141ded5a0
void hkArrayBase_141ded5a0::_clearAndDeallocate(hkMemoryAllocator_141ded5a0& alloc) {
    hkRefPtr_141ded5a0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141ded5a0();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_141ded5a0));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141ded5a0

// @f4 0x141ded6d0
namespace f4m_141ded6d0 {
struct hkReferencedObject_141ded6d0 {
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

struct hkRefPtr_141ded6d0 {
    const hkReferencedObject_141ded6d0* m_pntr;
    ~hkRefPtr_141ded6d0() {
        const hkReferencedObject_141ded6d0* p = m_pntr;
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

struct hkArrayBase_141ded6d0 {
    hkRefPtr_141ded6d0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141ded6d0
void hkArrayBase_141ded6d0::clear() {
    hkRefPtr_141ded6d0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141ded6d0();
    }
    m_size = 0;
}
}   // namespace f4m_141ded6d0

// @f4 0x141ded780
namespace f4m_141ded780 {
struct hkReferencedObject_141ded780 {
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

struct hkRefPtr_141ded780 {
    const hkReferencedObject_141ded780* m_pntr;
    ~hkRefPtr_141ded780() {
        const hkReferencedObject_141ded780* p = m_pntr;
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

struct hkArrayBase_141ded780 {
    hkRefPtr_141ded780* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141ded780
void hkArrayBase_141ded780::clear() {
    hkRefPtr_141ded780* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141ded780();
    }
    m_size = 0;
}
}   // namespace f4m_141ded780

// @f4 0x141ded8c0
namespace f4m_141ded8c0 {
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

class hkbAuxiliaryNodeInfo : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141ded8c0
template <>
void hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkbAuxiliaryNodeInfo>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141ded8c0

// @f4 0x141ded990
namespace f4m_141ded990 {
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

class hkbBehaviorGraph : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141ded990
template <>
void hkArray<hkRefPtr<hkbBehaviorGraph>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkbBehaviorGraph>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141ded990

// @f4 0x141dedab0
namespace f4m_141dedab0 {
// Empty stub: returns immediately without touching any state.
void FUN_141dedab0() {
}
}   // namespace f4m_141dedab0

// @f4 0x141dedac0
namespace f4m_141dedac0 {
// Empty stub: returns immediately without touching any state.
void FUN_141dedac0() {
}
}   // namespace f4m_141dedac0

// @f4 0x141dedad0
namespace f4m_141dedad0 {
extern uint8_t DAT_142dd63b8[];
extern void FUN_1419c8290(void);

void FUN_141dedad0(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    FUN_1419c8290();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd63b8);
  }
  return;
}
}   // namespace f4m_141dedad0

// @f4 0x141dedb00
namespace f4m_141dedb00 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dedb00(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dedb00

// @f4 0x141dedb10
namespace f4m_141dedb10 {
// src: PC_PDB_2019 0x141dedb10

// The flag a Havok object is built with when it is created from loaded data.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// The constraint data base; its constructor is external.
class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A wheel constraint's data block, 0x188 bytes.
class hkpWheelConstraintData : public hkpConstraintData
{
public:
    hkpWheelConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0x180];
};

// src: PC_PDB_2019 0x141dedb10
const void* FUN_141dedb10()
{
    hkpWheelConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141dedb10

// @f4 0x141dedb70
namespace f4m_141dedb70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd63b8[];
void FUN_1419c8290(void*);

void* FUN_141dedb70(Object* apArg1)
{
    FUN_1419c8290(apArg1);
    apArg1->m0 = DAT_142dd63b8;
    return apArg1;
}
}   // namespace f4m_141dedb70

// @f4 0x141dedbd0
namespace f4m_141dedbd0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f42d80(void* apThis);

void FUN_141dedbd0(void* apThis)
{
	if (apThis)
		FUN_141f42d80(apThis);
}
}   // namespace f4m_141dedbd0

// @f4 0x141dedbf0
namespace f4m_141dedbf0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dedbf0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dedbf0

// @f4 0x141dedc00
namespace f4m_141dedc00 {
// src: PC_PDB_2019 0x141dedc00

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbAlignBoneModifier
{
public:
    hkbAlignBoneModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xb0];
};

void* getVtablehkbAlignBoneModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbAlignBoneModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141dedc00

// @f4 0x141dedc40
namespace f4m_141dedc40 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f43460(void* apThis);

void FUN_141dedc40(void* apThis)
{
	if (apThis)
		FUN_141f43460(apThis);
}
}   // namespace f4m_141dedc40

// @f4 0x141dedc60
namespace f4m_141dedc60 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dedc60(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dedc60

// @f4 0x141dedc70
namespace f4m_141dedc70 {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hkbAnimatedSkeletonGenerator
{
    void* m_vtable;
    __int64 m_field1;
    __int64 m_field2;
    __int64 m_field3;
    __int64 m_field4;
    __int64 m_field5;
    __int64 m_field6;
    __int64 m_field7;
    __int64 m_field8;
    __int64 m_field9;
    __int64 m_field10;
    __int64 m_field11;
    __int64 m_field12;
    __int64 m_field13;
    __int64 m_field14;
    __int64 m_field15;
    __int64 m_field16;

    hkbAnimatedSkeletonGenerator(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x141dedc70
void* getVtablehkbAnimatedSkeletonGenerator()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbAnimatedSkeletonGenerator u(flag);
    return u.m_vtable;
}
}   // namespace f4m_141dedc70

// @f4 0x141dedcb0
namespace f4m_141dedcb0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e67a48;

void FUN_141dedcb0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e67a48;
    }
}
}   // namespace f4m_141dedcb0

// @f4 0x141dedcd0
namespace f4m_141dedcd0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dedcd0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dedcd0

// @f4 0x141dedce0
namespace f4m_141dedce0 {
extern unsigned char DAT_142e67a48[];

void* FUN_141dedce0()
{
    return DAT_142e67a48;
}
}   // namespace f4m_141dedce0

// @f4 0x141dedcf0
namespace f4m_141dedcf0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e67a48[];

Object* FUN_141dedcf0(Object* apArg1)
{
    apArg1->m0 = DAT_142e67a48;
    return apArg1;
}
}   // namespace f4m_141dedcf0

// @f4 0x141dedd00
namespace f4m_141dedd00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141dedd00(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141dedd00

// @f4 0x141dedd10
namespace f4m_141dedd10 {
// src: PC_PDB_2019 0x141dedd10
class hkbCameraShakeEventPayload {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbCameraShakeEventPayload::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141dedd10

// @f4 0x141dedd20
namespace f4m_141dedd20 {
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

void FUN_141dedd20(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141dedd20

// @f4 0x141dedd70
namespace f4m_141dedd70 {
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

hkObj* target_141dedd70(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141dedd70

// @f4 0x141dedde0
namespace f4m_141dedde0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f43940(void* apThis);

void FUN_141dedde0(void* apThis)
{
	if (apThis)
		FUN_141f43940(apThis);
}
}   // namespace f4m_141dedde0

// @f4 0x141dede00
namespace f4m_141dede00 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dede00(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dede00

// @f4 0x141dede10
namespace f4m_141dede10 {
// src: REASONED 0x141dede10
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbClientCharacterState
{
public:
	hkbClientCharacterState(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x118];
};

void* getVtablehkbClientCharacterState()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbClientCharacterState obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141dede10

// @f4 0x141dede50
namespace f4m_141dede50 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f49820(void* apThis);

void FUN_141dede50(void* apThis)
{
	if (apThis)
		FUN_141f49820(apThis);
}
}   // namespace f4m_141dede50

// @f4 0x141dede70
namespace f4m_141dede70 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dede70(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dede70

// @f4 0x141dede80
namespace f4m_141dede80 {
// src: PC_PDB_2019 0x141dede80

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbComputeWorldFromModelModifier
{
public:
    hkbComputeWorldFromModelModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x60];
};

void* getVtablehkbComputeWorldFromModelModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbComputeWorldFromModelModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141dede80

// @f4 0x141dedf30
namespace f4m_141dedf30 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f4b4b0(void* apThis);

void FUN_141dedf30(void* apThis)
{
	if (apThis)
		FUN_141f4b4b0(apThis);
}
}   // namespace f4m_141dedf30

// @f4 0x141dedf50
namespace f4m_141dedf50 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dedf50(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dedf50

// @f4 0x141dedf60
namespace f4m_141dedf60 {
void FUN_141f4b4b0(void* buffer, uint32_t value);

uint64_t FUN_141dedf60()
{
    uint8_t buffer[0x690];
    FUN_141f4b4b0(buffer, 0);
    return *reinterpret_cast<uint64_t*>(buffer);
}
}   // namespace f4m_141dedf60

// @f4 0x141dedf90
namespace f4m_141dedf90 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f4b3f0(void* apThis);

void FUN_141dedf90(void* apThis)
{
	if (apThis)
		FUN_141f4b3f0(apThis);
}
}   // namespace f4m_141dedf90

// @f4 0x141dedfb0
namespace f4m_141dedfb0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dedfb0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dedfb0

// @f4 0x141dedfc0
namespace f4m_141dedfc0 {
// src: PC_PDB_2019 0x141dedfc0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
    int m_finishing; // 0x00
};

class hkbCustomTestGeneratorAnnotatedTypes
{
public:
    hkbCustomTestGeneratorAnnotatedTypes(hkFinishLoadedObjectFlag flag);

    void* m_unknown00;
    void* m_unknown08;
    void* m_unknown10;
    void* m_unknown18;
    void* m_unknown20;
    void* m_unknown28;
    void* m_unknown30;
    void* m_unknown38;
    void* m_unknown40;
    void* m_unknown48;
    void* m_unknown50;
    void* m_unknown58;
    void* m_unknown60;
    void* m_unknown68;
    void* m_unknown70;
    void* m_unknown78;
    void* m_unknown80;
    void* m_unknown88;
    void* m_unknown90;
    void* m_unknown98;
    void* m_unknowna0;
    void* m_unknowna8;
    void* m_unknownb0;
    void* m_unknownb8;
    void* m_unknownc0;
    void* m_unknownc8;
    void* m_unknownd0;
    void* m_unknownd8;
    void* m_unknowne0;
    void* m_unknowne8;
    void* m_unknownf0;
    void* m_unknownf8;
    void* m_unknown100;
    void* m_unknown108;
    void* m_unknown110;
    void* m_unknown118;
    void* m_unknown120;
    void* m_unknown128;
    void* m_unknown130;
    void* m_unknown138;
    void* m_unknown140;
    void* m_unknown148;
    void* m_unknown150;
    void* m_unknown158;
    void* m_unknown160;
    void* m_unknown168;
    void* m_unknown170;
    void* m_unknown178;
    void* m_unknown180;
    void* m_unknown188;
    void* m_unknown190;
    void* m_unknown198;
    void* m_unknown1a0;
    void* m_unknown1a8;
    void* m_unknown1b0;
    void* m_unknown1b8;
    void* m_unknown1c0;
    void* m_unknown1c8;
    void* m_unknown1d0;
    void* m_unknown1d8;
    void* m_unknown1e0;
    void* m_unknown1e8;
    void* m_unknown1f0;
    void* m_unknown1f8;
    void* m_unknown200;
    void* m_unknown208;
    void* m_unknown210;
    void* m_unknown218;
    void* m_unknown220;
    void* m_unknown228;
    void* m_unknown230;
    void* m_unknown238;
    void* m_unknown240;
    void* m_unknown248;
    void* m_unknown250;
    void* m_unknown258;
    void* m_unknown260;
    void* m_unknown268;
    void* m_unknown270;
    void* m_unknown278;
    void* m_unknown280;
    void* m_unknown288;
    void* m_unknown290;
    void* m_unknown298;
    void* m_unknown2a0;
    void* m_unknown2a8;
    void* m_unknown2b0;
    void* m_unknown2b8;
    void* m_unknown2c0;
    void* m_unknown2c8;
    void* m_unknown2d0;
    void* m_unknown2d8;
    void* m_unknown2e0;
    void* m_unknown2e8;
    void* m_unknown2f0;
    void* m_unknown2f8;
    void* m_unknown300;
    void* m_unknown308;
    void* m_unknown310;
    void* m_unknown318;
    void* m_unknown320;
    void* m_unknown328;
    void* m_unknown330;
    void* m_unknown338;
    void* m_unknown340;
    void* m_unknown348;
    void* m_unknown350;
    void* m_unknown358;
    void* m_unknown360;
    void* m_unknown368;
    void* m_unknown370;
    void* m_unknown378;
    void* m_unknown380;
    void* m_unknown388;
    void* m_unknown390;
    void* m_unknown398;
    void* m_unknown3a0;
    void* m_unknown3a8;
    void* m_unknown3b0;
    void* m_unknown3b8;
    void* m_unknown3c0;
    void* m_unknown3c8;
    void* m_unknown3d0;
    void* m_unknown3d8;
    void* m_unknown3e0;
    void* m_unknown3e8;
    void* m_unknown3f0;
    void* m_unknown3f8;
    void* m_unknown400;
    void* m_unknown408;
    void* m_unknown410;
    void* m_unknown418;
    void* m_unknown420;
    void* m_unknown428;
    void* m_unknown430;
    void* m_unknown438;
    void* m_unknown440;
    void* m_unknown448;
    void* m_unknown450;
    void* m_unknown458;
    void* m_unknown460;
    void* m_unknown468;
    void* m_unknown470;
    void* m_unknown478;
    void* m_unknown480;
    void* m_unknown488;
    void* m_unknown490;
    void* m_unknown498;
    void* m_unknown4a0;
    void* m_unknown4a8;
    void* m_unknown4b0;
    void* m_unknown4b8;
    void* m_unknown4c0;
    void* m_unknown4c8;
    void* m_unknown4d0;
    void* m_unknown4d8;
    void* m_unknown4e0;
    void* m_unknown4e8;
    void* m_unknown4f0;
    void* m_unknown4f8;
    void* m_unknown500;
    void* m_unknown508;
    void* m_unknown510;
    void* m_unknown518;
    void* m_unknown520;
    void* m_unknown528;
    void* m_unknown530;
    void* m_unknown538;
    void* m_unknown540;
    void* m_unknown548;
    void* m_unknown550;
    void* m_unknown558;
    void* m_unknown560;
    void* m_unknown568;
    void* m_unknown570;
    void* m_unknown578;
    void* m_unknown580;
    void* m_unknown588;
    void* m_unknown590;
    void* m_unknown598;
    void* m_unknown5a0;
    void* m_unknown5a8;
    void* m_unknown5b0;
    void* m_unknown5b8;
    void* m_unknown5c0;
    void* m_unknown5c8;
    void* m_unknown5d0;
    void* m_unknown5d8;
    void* m_unknown5e0;
    void* m_unknown5e8;
    void* m_unknown5f0;
    void* m_unknown5f8;
    void* m_unknown600;
    void* m_unknown608;
    void* m_unknown610;
    void* m_unknown618;
    void* m_unknown620;
    void* m_unknown628;
    void* m_unknown630;
    void* m_unknown638;
    void* m_unknown640;
    void* m_unknown648;
    void* m_unknown650;
    void* m_unknown658;
    void* m_unknown660;
    void* m_unknown668;
    void* m_unknown670;
    void* m_unknown678;
};

void* FUN_141dedfc0()
{
    const hkFinishLoadedObjectFlag flag = hkFinishLoadedObjectFlag();
    hkbCustomTestGeneratorAnnotatedTypes local(flag);
    return local.m_unknown00;
}
}   // namespace f4m_141dedfc0

// @f4 0x141dedff0
namespace f4m_141dedff0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f4b280(void* apThis);

void FUN_141dedff0(void* apThis)
{
	if (apThis)
		FUN_141f4b280(apThis);
}
}   // namespace f4m_141dedff0
