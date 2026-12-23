// src/f4staging/f4blk_141de0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141de0150
namespace f4m_141de0150 {
// src: PC_PDB_2019 0x141de0150

// The delete path hands the block back to the Havok heap allocator. The shared headers do not
// declare the allocator interface or the thread-local memory router, so only what this function
// reads is declared here.

// The block header of a reference-counted object: the reference count occupies the low half of
// the count word, the upper half records the allocation size (0xFFFF means the size from the
// delete expression applies).
struct hkObjectHeader
{
    void* m_vtable;                     // 0x00
    unsigned __int16 m_referenceCount;  // 0x08
    unsigned __int16 m_allocatedSize;   // 0x0a
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter
{
    unsigned char m_reserved[0x58];  // 0x00: stack and temporary allocators of the thread
    hkMemoryAllocator* m_heap;       // 0x58: allocator the router frees to
};

extern unsigned long DAT_145b02960;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkbBehaviorGraphInternalState
{
public:
    static void operator delete(void* p, unsigned __int64 nbytes);
};

void hkbBehaviorGraphInternalState::operator delete(void* p, unsigned __int64 nbytes)
{
    const hkObjectHeader* header = static_cast<const hkObjectHeader*>(p);
    unsigned __int64 size = nbytes;
    if (header->m_allocatedSize != 0xffff)
        size = header->m_allocatedSize;
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    router->m_heap->blockFree(p, (int)size);
}
}   // namespace f4m_141de0150

// @f4 0x141de01a0
namespace f4m_141de01a0 {
// src: PC_PDB_2019 0x141de01a0

struct hkRefObj_141de01a0 {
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

struct hkRefPtr_141de01a0 {
    hkRefObj_141de01a0* m_pntr;
};

hkRefPtr_141de01a0* target_141de01a0(hkRefPtr_141de01a0* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace f4m_141de01a0

// @f4 0x141de0210
namespace f4m_141de0210 {
extern unsigned DAT_145b02960;  // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

void FUN_141de0000(void* self);  // hkbBehaviorGraphInternalState::~hkbBehaviorGraphInternalState

// hkMemoryAllocator interface, only the free slot is used here.
struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
    void (__fastcall* deallocate)(void* allocator, void* p, unsigned int size);
};

struct Allocator
{
    AllocatorVtable* vtable;
};

// hkbBehaviorGraphInternalState, hkReferencedObject base at offset 0 (size 40).
struct hkbBehaviorGraphInternalState
{
    void* vftable;
    unsigned short m_referenceCount;
    unsigned short m_memSizeAndFlags;
};

// hkbBehaviorGraphInternalState::`scalar deleting destructor'  // src: PC_PDB_2019 0x141de0210
hkbBehaviorGraphInternalState* FUN_141de0210(hkbBehaviorGraphInternalState* self, int flags)
{
    FUN_141de0000(self);
    if ((flags & 1) != 0)
    {
        unsigned short memSize = self->m_memSizeAndFlags;
        unsigned int size = 40;
        if (memSize != 0xFFFF)
            size = memSize;
        Allocator** router = (Allocator**)TlsGetValue(DAT_145b02960);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, self, size);
    }
    return self;
}
}   // namespace f4m_141de0210

// @f4 0x141de0270
namespace f4m_141de0270 {
struct hkReferencedObject_141de0270 {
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

struct hkRefPtr_141de0270 {
    const hkReferencedObject_141de0270* m_pntr;
    ~hkRefPtr_141de0270() {
        const hkReferencedObject_141de0270* p = m_pntr;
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

struct hkMemoryAllocator_141de0270 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_141de0270 {
    hkRefPtr_141de0270* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141de0270& alloc);
};

// src: PC_PDB_2019 0x141de0270
void hkArrayBase_141de0270::_clearAndDeallocate(hkMemoryAllocator_141de0270& alloc) {
    hkRefPtr_141de0270* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141de0270();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_141de0270));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141de0270

// @f4 0x141de0340
namespace f4m_141de0340 {
struct hkReferencedObject_141de0340 {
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

struct hkRefPtr_141de0340 {
    const hkReferencedObject_141de0340* m_pntr;
    ~hkRefPtr_141de0340() {
        const hkReferencedObject_141de0340* p = m_pntr;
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

struct hkArrayBase_141de0340 {
    hkRefPtr_141de0340* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141de0340
void hkArrayBase_141de0340::clear() {
    hkRefPtr_141de0340* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141de0340();
    }
    m_size = 0;
}
}   // namespace f4m_141de0340

// @f4 0x141de03f0
namespace f4m_141de03f0 {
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
class hkbNodeInternalStateInfo : public hkReferencedObject {};

// src: PC_PDB_2019 0x141de03f0
template <>
void hkArray<hkRefPtr<hkbNodeInternalStateInfo>, hkContainerHeapAllocator>::clearAndDeallocate() {
    destruct(m_data, m_size);
    m_size = 0;
    releaseMemory();
}
}   // namespace f4m_141de03f0

// @f4 0x141de04d0
namespace f4m_141de04d0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142de8e20;

void FUN_141de04d0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de8e20;
    }
}
}   // namespace f4m_141de04d0

// @f4 0x141de04f0
namespace f4m_141de04f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de04f0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de04f0

// @f4 0x141de0500
namespace f4m_141de0500 {
extern unsigned char DAT_142de8e20[];

void* FUN_141de0500()
{
    return DAT_142de8e20;
}
}   // namespace f4m_141de0500

// @f4 0x141de0510
namespace f4m_141de0510 {
// src: PC_PDB_2019 0x141de0510  
struct FUN_141de0510
{
    FUN_141de0510();
};

FUN_141de0510::FUN_141de0510()
{
}
}   // namespace f4m_141de0510

// @f4 0x141de0520
namespace f4m_141de0520 {
// src: PC_PDB_2019 0x141de0520  hkArray<hkbBlenderGenerator::ChildInternalState,hkContainerHeapAllocator>::hkArray<hkbBlenderGenerator::ChildInternalState,hkContainerHeapAllocator>(hkFinishLoadedObjectFlag f)
struct FUN_141de0520
{
    FUN_141de0520();
};

FUN_141de0520::FUN_141de0520()
{
}
}   // namespace f4m_141de0520

// @f4 0x141de0530
namespace f4m_141de0530 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142de8e20[];

Object* FUN_141de0530(Object* apArg1)
{
    apArg1->m0 = DAT_142de8e20;
    return apArg1;
}
}   // namespace f4m_141de0530

// @f4 0x141de0540
namespace f4m_141de0540 {
// src: PC_PDB_2019 0x141de0540  static void* hkbBlenderGeneratorInternalState::operator new(unsigned __int64, void* p)
void* FUN_141de0540(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141de0540

// @f4 0x141de0550
namespace f4m_141de0550 {
extern unsigned char DAT_146565ce0[];

void* FUN_141de0550()
{
    return DAT_146565ce0;
}
}   // namespace f4m_141de0550

// @f4 0x141de0560
namespace f4m_141de0560 {
void FUN_141ecd890(void* object);

void FUN_141de0560(void* object)
{
    if (object != 0)
        FUN_141ecd890(object);
}
}   // namespace f4m_141de0560

// @f4 0x141de0580
namespace f4m_141de0580 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de0580(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de0580

// @f4 0x141de0590
namespace f4m_141de0590 {
void FUN_141ecd890(void* pObject, int flag);

void* FUN_141de0590()
{
    char object[0x140];
    FUN_141ecd890(object, 0);
    return *(void**)object;
}
}   // namespace f4m_141de0590

// @f4 0x141de05d0
namespace f4m_141de05d0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e49638;

void FUN_141de05d0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e49638;
    }
}
}   // namespace f4m_141de05d0

// @f4 0x141de05f0
namespace f4m_141de05f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de05f0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de05f0

// @f4 0x141de0600
namespace f4m_141de0600 {
extern unsigned char DAT_142e49638[];

void* FUN_141de0600()
{
    return DAT_142e49638;
}
}   // namespace f4m_141de0600

// @f4 0x141de0610
namespace f4m_141de0610 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e49638[];

Object* FUN_141de0610(Object* apArg1)
{
    apArg1->m0 = DAT_142e49638;
    return apArg1;
}
}   // namespace f4m_141de0610

// @f4 0x141de0620
namespace f4m_141de0620 {
class Object_141de0800;

class Allocator_141de0620 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_141de0800 DAT_14382a4d0;
extern char DAT_142c4a7c0;

struct Object_141de0620 {
    const void* const* vtable;
    uint8_t unk08[0x68];
    void* data;
    uint32_t unk78;
    int32_t count;
};

void FUN_141de0620(Object_141de0620* object)
{
    object->unk78 = 0;
    if (object->count >= 0)
    {
        uint32_t entryCount = static_cast<uint32_t>(object->count) & 0x3fffffffu;
        uint32_t bytes = entryCount * 48;
        Allocator_141de0620* allocator = reinterpret_cast<Allocator_141de0620*>(&DAT_14382a4d0);
        allocator->unk20(object->data, bytes);
    }
    object->data = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    object->vtable = reinterpret_cast<const void* const*>(&DAT_142c4a7c0);
}
}   // namespace f4m_141de0620

// @f4 0x141de0690
namespace f4m_141de0690 {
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

void FUN_141de0690(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de0690

// @f4 0x141de0790
namespace f4m_141de0790 {
// Same code as 0x141de4830 (matched). Original name unknown.

extern uint8_t DAT_142e49748[];

void FUN_141de0790(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    *(uint32_t *)((int64_t)argument1 + 0x24) = 0x80000000;
    argument1[3] = 0;
    *(uint32_t *)(argument1 + 4) = 0;
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e49748);
  }
  return;
}
}   // namespace f4m_141de0790

// @f4 0x141de07c0
namespace f4m_141de07c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de07c0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de07c0

// @f4 0x141de07d0
namespace f4m_141de07d0 {
extern unsigned char DAT_142e49748[];

void* FUN_141de07d0()
{
    return DAT_142e49748;
}
}   // namespace f4m_141de07d0

// @f4 0x141de07e0
namespace f4m_141de07e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
};

extern unsigned char DAT_142e49748[];

Object* FUN_141de07e0(Object* apArg1)
{
    apArg1->m24 = 0x80000000;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m0 = DAT_142e49748;
    return apArg1;
}
}   // namespace f4m_141de07e0

// @f4 0x141de0800
namespace f4m_141de0800 {
class Object_141de0800 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_141de0800 DAT_14382a4d0;

void FUN_1418baaa0(void* object);

struct Object2_141de0800 {
    uint8_t field00[0x30];
    void* data;
    uint32_t unk38;
    int32_t count;
};

void FUN_141de0800(Object2_141de0800* object)
{
    int32_t count = object->count;
    object->unk38 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        Object_141de0800* allocator = &DAT_14382a4d0;
        allocator->unk20(object->data, bytes);
    }
    object->data = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    return FUN_1418baaa0(object);
}
}   // namespace f4m_141de0800

// @f4 0x141de0870
namespace f4m_141de0870 {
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

void FUN_141de0870(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de0870

// @f4 0x141de0970
namespace f4m_141de0970 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_14187fb50(void* apThis);

void FUN_141de0970(void* apThis)
{
	if (apThis)
		FUN_14187fb50(apThis);
}
}   // namespace f4m_141de0970

// @f4 0x141de0990
namespace f4m_141de0990 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de0990(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de0990

// @f4 0x141de09a0
namespace f4m_141de09a0 {
// src: PC_PDB_2019 0x141de09a0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbCharacter
{
public:
    hkbCharacter(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xE0];
};

void* getVtablehkbCharacter()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbCharacter shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141de09a0

// @f4 0x141de09f0
namespace f4m_141de09f0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ecdcf0(void* apThis);

void FUN_141de09f0(void* apThis)
{
	if (apThis)
		FUN_141ecdcf0(apThis);
}
}   // namespace f4m_141de09f0

// @f4 0x141de0a10
namespace f4m_141de0a10 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de0a10(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de0a10

// @f4 0x141de0a20
namespace f4m_141de0a20 {
// src: PC_PDB_2019 0x141de0a20
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

// The flag Havok's finish-loaded constructors take.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int flag) : m_flag(flag) {}

    int m_flag; // 0x00
};

class hkbCharacterControllerModifier
{
public:
    hkbCharacterControllerModifier(hkFinishLoadedObjectFlag flag);

    void* m_pFirst;               // 0x00
    unsigned char m_rest[0xa0];   // 0x08
};

// Builds the modifier and yields its first word.
void* FUN_141de0a20()
{
    hkbCharacterControllerModifier modifier(hkFinishLoadedObjectFlag(0));
    return modifier.m_pFirst;
}
}   // namespace f4m_141de0a20

// @f4 0x141de0a50
namespace f4m_141de0a50 {
// Empty stub: returns immediately without touching any state.
void FUN_141de0a50() {
}
}   // namespace f4m_141de0a50

// @f4 0x141de0a60
namespace f4m_141de0a60 {
// Empty stub: returns immediately without touching any state.
void FUN_141de0a60() {
}
}   // namespace f4m_141de0a60

// @f4 0x141de0a70
namespace f4m_141de0a70 {
// src: PC_PDB_2019 0x141de0a70  
struct FUN_141de0a70
{
    FUN_141de0a70();
};

FUN_141de0a70::FUN_141de0a70()
{
}
}   // namespace f4m_141de0a70

// @f4 0x141de0a80
namespace f4m_141de0a80 {
// src: PC_PDB_2019 0x141de0a80  static void* hkbCharacterControllerModifier::operator new(unsigned __int64, void* p)
void* FUN_141de0a80(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141de0a80

// @f4 0x141de0a90
namespace f4m_141de0a90 {
// src: PC_PDB_2019 0x141de0a90  static void* hkbCharacterControllerModifierControlData::operator new(unsigned __int64, void* p)
void* FUN_141de0a90(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141de0a90

// @f4 0x141de0aa0
namespace f4m_141de0aa0 {
extern unsigned char DAT_146565fb0[];

void* FUN_141de0aa0()
{
    return DAT_146565fb0;
}
}   // namespace f4m_141de0aa0

// @f4 0x141de0ab0
namespace f4m_141de0ab0 {
extern uint8_t DAT_142e4ae20;

void FUN_141de0ab0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4ae20;
    }
}
}   // namespace f4m_141de0ab0

// @f4 0x141de0ad0
namespace f4m_141de0ad0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de0ad0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de0ad0

// @f4 0x141de0ae0
namespace f4m_141de0ae0 {
extern unsigned char DAT_142e4ae20[];

void* FUN_141de0ae0()
{
    return DAT_142e4ae20;
}
}   // namespace f4m_141de0ae0

// @f4 0x141de0af0
namespace f4m_141de0af0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e4ae20[];

Object* FUN_141de0af0(Object* apArg1)
{
    apArg1->m0 = DAT_142e4ae20;
    return apArg1;
}
}   // namespace f4m_141de0af0

// @f4 0x141de0b00
namespace f4m_141de0b00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141de0b00(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de0b00

// @f4 0x141de0b10
namespace f4m_141de0b10 {
// src: PC_PDB_2019 0x141de0b10  static void* hkbCharacterControllerModifierInternalState::operator new(unsigned __int64, void* p)
void* FUN_141de0b10(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141de0b10

// @f4 0x141de0b20
namespace f4m_141de0b20 {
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

void FUN_141de0b20(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de0b20

// @f4 0x141de0b70
namespace f4m_141de0b70 {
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

hkObj* target_141de0b70(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de0b70

// @f4 0x141de0be0
namespace f4m_141de0be0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141879670(void* apThis);

void FUN_141de0be0(void* apThis)
{
	if (apThis)
		FUN_141879670(apThis);
}
}   // namespace f4m_141de0be0

// @f4 0x141de0c00
namespace f4m_141de0c00 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de0c00(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de0c00

// @f4 0x141de0c10
namespace f4m_141de0c10 {
void FUN_141879670(void* thisPtr, int flags);  // hkbCharacterSetup::hkbCharacterSetup

void* getVtablehkbCharacterSetup()  // src: PC_PDB_2019 0x141de0c10
{
    struct hkbCharacterSetupStorage
    {
        void* vtablePtr;
        char reserved[0x60];
    };

    hkbCharacterSetupStorage instance;
    FUN_141879670(&instance, 0);
    return instance.vtablePtr;
}
}   // namespace f4m_141de0c10

// @f4 0x141de0c50
namespace f4m_141de0c50 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142de4220;

void FUN_141de0c50(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de4220;
    }
}
}   // namespace f4m_141de0c50

// @f4 0x141de0c70
namespace f4m_141de0c70 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de0c70(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de0c70

// @f4 0x141de0c80
namespace f4m_141de0c80 {
extern unsigned char DAT_142de4220[];

void* FUN_141de0c80()
{
    return DAT_142de4220;
}
}   // namespace f4m_141de0c80

// @f4 0x141de0c90
namespace f4m_141de0c90 {
// src: PC_PDB_2019 0x141de0c90  
struct FUN_141de0c90
{
    FUN_141de0c90();
};

FUN_141de0c90::FUN_141de0c90()
{
}
}   // namespace f4m_141de0c90

// @f4 0x141de0ca0
namespace f4m_141de0ca0 {
// src: PC_PDB_2019 0x141de0ca0  hkArray<hkbClipGenerator::Echo,hkContainerHeapAllocator>::hkArray<hkbClipGenerator::Echo,hkContainerHeapAllocator>(hkFinishLoadedObjectFlag f)
struct FUN_141de0ca0
{
    FUN_141de0ca0();
};

FUN_141de0ca0::FUN_141de0ca0()
{
}
}   // namespace f4m_141de0ca0

// @f4 0x141de0cb0
namespace f4m_141de0cb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142de4220[];

Object* FUN_141de0cb0(Object* apArg1)
{
    apArg1->m0 = DAT_142de4220;
    return apArg1;
}
}   // namespace f4m_141de0cb0

// @f4 0x141de0cc0
namespace f4m_141de0cc0 {
// src: PC_PDB_2019 0x141de0cc0  static void* hkbClipGeneratorInternalState::operator new(unsigned __int64, void* p)
void* FUN_141de0cc0(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141de0cc0

// @f4 0x141de0cd0
namespace f4m_141de0cd0 {
extern unsigned char DAT_146566130[];

void* FUN_141de0cd0()
{
    return DAT_146566130;
}
}   // namespace f4m_141de0cd0

// @f4 0x141de0ce0
namespace f4m_141de0ce0 {
void FUN_141ece040(void* object);

void FUN_141de0ce0(void* object)
{
    if (object != 0)
        FUN_141ece040(object);
}
}   // namespace f4m_141de0ce0

// @f4 0x141de0d00
namespace f4m_141de0d00 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de0d00(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de0d00

// @f4 0x141de0d10
namespace f4m_141de0d10 {
// src: REASONED 0x141de0d10
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbCombineTransformsModifier
{
public:
	hkbCombineTransformsModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0xc8];
};

void* getVtablehkbCombineTransformsModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbCombineTransformsModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de0d10

// @f4 0x141de0d50
namespace f4m_141de0d50 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4ba18;

void FUN_141de0d50(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4ba18;
    }
}
}   // namespace f4m_141de0d50

// @f4 0x141de0d70
namespace f4m_141de0d70 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de0d70(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de0d70

// @f4 0x141de0d80
namespace f4m_141de0d80 {
extern unsigned char DAT_142e4ba18[];

void* FUN_141de0d80()
{
    return DAT_142e4ba18;
}
}   // namespace f4m_141de0d80

// @f4 0x141de0d90
namespace f4m_141de0d90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e4ba18[];

Object* FUN_141de0d90(Object* apArg1)
{
    apArg1->m0 = DAT_142e4ba18;
    return apArg1;
}
}   // namespace f4m_141de0d90

// @f4 0x141de0da0
namespace f4m_141de0da0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141de0da0(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de0da0

// @f4 0x141de0db0
namespace f4m_141de0db0 {
// src: PC_PDB_2019 0x141de0db0  static void* hkbCombineTransformsModifierInternalState::operator new(unsigned __int64, void* p)
void* FUN_141de0db0(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141de0db0

// @f4 0x141de0dc0
namespace f4m_141de0dc0 {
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

void FUN_141de0dc0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de0dc0

// @f4 0x141de0e10
namespace f4m_141de0e10 {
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

hkObj* target_141de0e10(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de0e10

// @f4 0x141de0e80
namespace f4m_141de0e80 {
struct ConstructedObject;

extern void* DAT_142dd7018[];

struct ConstraintPart_141de0e80
{
    uint64_t unk00;    
    uint64_t unk08;    
    void* target;      
};

struct ConstraintData_141de0e80
{
    void** vtable;                        
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint64_t unk18;                       
    ConstraintPart_141de0e80 part;        
};
void FUN_1419c8290(ConstructedObject*);
void FUN_1419e7d40(ConstraintPart_141de0e80* part, void* target);

void FUN_141de0e80(ConstraintData_141de0e80* constraint, uint32_t flag)
{
    if (constraint == 0)
        return;
    FUN_1419c8290((ConstructedObject*)constraint);
    constraint->vtable = DAT_142dd7018;
    ConstraintPart_141de0e80* part = &constraint->part;
    if (flag != 0)
        FUN_1419e7d40(part, part->target);
}
}   // namespace f4m_141de0e80

// @f4 0x141de0ed0
namespace f4m_141de0ed0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de0ed0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de0ed0

// @f4 0x141de0ee0
namespace f4m_141de0ee0 {
// src: PC_PDB_2019 0x141de0ee0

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

// A wheel constraint's data block, 0xd8 bytes.
class hkpPointToPathConstraintData : public hkpConstraintData
{
public:
    hkpPointToPathConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xc8];
};

// src: PC_PDB_2019 0x141de0ee0
const void* FUN_141de0ee0()
{
    hkpPointToPathConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141de0ee0

// @f4 0x141de0f20
namespace f4m_141de0f20 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_1419e7d40(Object*, void*);

void* FUN_141de0f20(Object* apArg1, int apArg2)
{
    if (apArg2 != 0)
    {
        FUN_1419e7d40(apArg1, apArg1->m10);
    }
    return apArg1;
}
}   // namespace f4m_141de0f20

// @f4 0x141de0f40
namespace f4m_141de0f40 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_1419e7d40(Object*, void*);

void* FUN_141de0f40(Object* apArg1, int apArg2)
{
    if (apArg2 != 0)
    {
        FUN_1419e7d40(apArg1, apArg1->m10);
    }
    return apArg1;
}
}   // namespace f4m_141de0f40

// @f4 0x141de0f60
namespace f4m_141de0f60 {
class hkFinishLoadedObjectFlag
{
public:
	int m_finishing;
};

class hkpConstraintData
{
public:
	hkpConstraintData(hkFinishLoadedObjectFlag f);
	virtual void Unk00();
	uint8_t unk08[0x18];
};

class hkpBridgeConstraintAtom
{
public:
	void init(hkpConstraintData* constraintData);

	uint8_t unk00[0x10];
	hkpConstraintData* m_constraintData;  // 10
};

class hkpPointToPathConstraintData : public hkpConstraintData
{
public:
	hkpPointToPathConstraintData(hkFinishLoadedObjectFlag f);
	virtual void Unk00();

	struct Atoms
	{
		hkpBridgeConstraintAtom m_bridgeAtom;  // 00
	};

	Atoms m_atoms;  // 20
};

// src: PC_PDB_2019 0x141de0f60
hkpPointToPathConstraintData::hkpPointToPathConstraintData(hkFinishLoadedObjectFlag f) : hkpConstraintData(f)
{
	hkpBridgeConstraintAtom& bridge = m_atoms.m_bridgeAtom;
	if (f.m_finishing)
		bridge.init(bridge.m_constraintData);
}
}   // namespace f4m_141de0f60

// @f4 0x141de0fd0
namespace f4m_141de0fd0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de0fd0() {
}
}   // namespace f4m_141de0fd0

// @f4 0x141de0fe0
namespace f4m_141de0fe0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de0fe0() {
}
}   // namespace f4m_141de0fe0

// @f4 0x141de0ff0
namespace f4m_141de0ff0 {
extern uint8_t DAT_142dfe808;

void FUN_141de0ff0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dfe808;
    }
}
}   // namespace f4m_141de0ff0
