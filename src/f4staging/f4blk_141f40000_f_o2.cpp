// src/f4staging/f4blk_141f40000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>

// @f4 0x141f4f110
namespace f4m_141f4f110 {
extern void FUN_1414b0210(uint64_t, uint64_t);
extern void FUN_141f4d9d0(void);

int64_t FUN_141f4f110(int64_t argument1,int64_t argument2)
{
  FUN_141f4d9d0();
  *(uint64_t *)(argument1 + 0x30) = *(uint64_t *)(argument2 + 0x30);
  FUN_1414b0210((uint64_t)(argument1 + 0x38), (uint64_t)(argument2 + 0x38));
  *(uint16_t *)(argument1 + 0x40) = *(uint16_t *)(argument2 + 0x40);
  *(uint8_t *)(argument1 + 0x42) = *(uint8_t *)(argument2 + 0x42);
  *(uint8_t *)(argument1 + 0x43) = *(uint8_t *)(argument2 + 0x43);
  *(uint64_t *)(argument1 + 0x48) = *(uint64_t *)(argument2 + 0x48);
  *(uint32_t *)(argument1 + 0x50) = *(uint32_t *)(argument2 + 0x50);
  *(uint32_t *)(argument1 + 0x54) = *(uint32_t *)(argument2 + 0x54);
  *(uint32_t *)(argument1 + 0x58) = *(uint32_t *)(argument2 + 0x58);
  *(uint32_t *)(argument1 + 0x5c) = *(uint32_t *)(argument2 + 0x5c);
  *(uint32_t *)(argument1 + 0x60) = *(uint32_t *)(argument2 + 0x60);
  *(uint32_t *)(argument1 + 100) = *(uint32_t *)(argument2 + 100);
  *(uint32_t *)(argument1 + 0x68) = *(uint32_t *)(argument2 + 0x68);
  *(uint32_t *)(argument1 + 0x6c) = *(uint32_t *)(argument2 + 0x6c);
  *(uint32_t *)(argument1 + 0x70) = *(uint32_t *)(argument2 + 0x70);
  *(uint32_t *)(argument1 + 0x74) = *(uint32_t *)(argument2 + 0x74);
  *(uint64_t *)(argument1 + 0x78) = *(uint64_t *)(argument2 + 0x78);
  *(uint8_t *)(argument1 + 0x80) = *(uint8_t *)(argument2 + 0x80);
  *(uint8_t *)(argument1 + 0x81) = *(uint8_t *)(argument2 + 0x81);
  *(uint8_t *)(argument1 + 0x82) = *(uint8_t *)(argument2 + 0x82);
  *(uint8_t *)(argument1 + 0x83) = *(uint8_t *)(argument2 + 0x83);
  return argument1;
}
}   // namespace f4m_141f4f110

// @f4 0x141f4f1e0
namespace f4m_141f4f1e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    unsigned short m40; // +0x40
    unsigned char m42; // +0x42
    unsigned char m43; // +0x43
    uint8_t pad44[0x4];
    void* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    unsigned short m40; // +0x40
    unsigned char m42; // +0x42
    unsigned char m43; // +0x43
    uint8_t pad44[0x4];
    void* m48; // +0x48
};

void FUN_1414b0210(void*, void*);
void FUN_141f4d9d0(void*, void*);

void* FUN_141f4f1e0(Object2* apArg1, Object* apArg2)
{
    FUN_141f4d9d0(apArg1, apArg2);
    apArg1->m30 = apArg2->m30;
    FUN_1414b0210(&apArg1->m38, &apArg2->m38);
    apArg1->m40 = apArg2->m40;
    apArg1->m42 = apArg2->m42;
    apArg1->m43 = apArg2->m43;
    apArg1->m48 = apArg2->m48;
    return apArg1;
}
}   // namespace f4m_141f4f1e0

// @f4 0x141f4f240
namespace f4m_141f4f240 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
};

struct Object2
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
};

void FUN_141f4f110(void*, void*);

void* FUN_141f4f240(Object2* apArg1, Object* apArg2)
{
    FUN_141f4f110(apArg1, apArg2);
    apArg1->m88 = apArg2->m88;
    return apArg1;
}
}   // namespace f4m_141f4f240

// @f4 0x141f4f280
namespace f4m_141f4f280 {
// src: PC_PDB_2019 0x141f4f280

struct hkRefObj_141f4f280 {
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

struct hkRefPtr_141f4f280 {
    hkRefObj_141f4f280* m_pntr;
};

hkRefPtr_141f4f280* target_141f4f280(hkRefPtr_141f4f280* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace f4m_141f4f280

// @f4 0x141f4f2f0
namespace f4m_141f4f2f0 {
// src: PC_PDB_2019 0x141f4f2f0
// hkRefPtr<hkbModifier>::`scalar deleting destructor'(unsigned int)
//
// The pointer hkRefPtr holds is a Havok referenced object: its vtable slot at +0x18 deletes it,
// and the dword at +8 packs the 16-bit reference count under the object's memory size and flags.
// Releasing the reference drops the count and, when it reaches zero, asks the object to delete itself.

class hkbModifier
{
public:
    virtual ~hkbModifier();
    virtual const void* getClassType() const;   // +0x08
    virtual int getReferenceCount() const;      // +0x10
    virtual void deleteThis();                  // +0x18

    union
    {
        uint32_t m_referenceCountWord;          // +0x08
        struct
        {
            uint16_t m_referenceCount;          // low half: the count
            uint16_t m_memSizeAndFlags;         // high half: zero for objects that are not counted
        };
    };
};

struct hkRefPtr
{
    hkbModifier* m_pntr;
};

void* FUN_141f4f2f0(hkRefPtr* self, unsigned int flags)
{
    hkbModifier* pntr = self->m_pntr;
    if (pntr != 0 && pntr->m_memSizeAndFlags != 0)
    {
        uint32_t oldValue;
        uint32_t newValue;
        do
        {
            oldValue = pntr->m_referenceCountWord;
            newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
        }
        while (_InterlockedCompareExchange((long*)&pntr->m_referenceCountWord,
                                           (long)newValue, (long)oldValue) != (long)oldValue);
        if ((uint16_t)newValue == 0)
            pntr->deleteThis();
    }
    self->m_pntr = 0;
    return self;
}
}   // namespace f4m_141f4f2f0

// @f4 0x141f4f4c0
namespace f4m_141f4f4c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f4c3e0(void* self);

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

hkObj* target_141f4f4c0(hkObj* self, uint32_t flags) {
    FUN_141f4c3e0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x5c0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f4f4c0

// @f4 0x141f4f520
namespace f4m_141f4f520 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f4c490(void* self);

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

hkObj* target_141f4f520(hkObj* self, uint32_t flags) {
    FUN_141f4c490(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x180 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f4f520

// @f4 0x141f4f580
namespace f4m_141f4f580 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1418a4df0(void* self);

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

hkObj* target_141f4f580(hkObj* self, uint32_t flags) {
    FUN_1418a4df0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x98 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f4f580

// @f4 0x141f4f5e0
namespace f4m_141f4f5e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f4c510(void* self);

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

hkObj* target_141f4f5e0(hkObj* self, uint32_t flags) {
    FUN_141f4c510(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x590 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f4f5e0

// @f4 0x141f4f640
namespace f4m_141f4f640 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f4c5e0(void* self);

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

hkObj* target_141f4f640(hkObj* self, uint32_t flags) {
    FUN_141f4c5e0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x2c0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f4f640

// @f4 0x141f4f6a0
namespace f4m_141f4f6a0 {
extern DWORD DAT_145b02960;

void FUN_1414b01c0(void* p);
void FUN_1418a4df0(void* p);

struct TlsHolder_141f4f6a0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
};

struct TlsObject_141f4f6a0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t id);
};

struct Object_141f4f6a0 {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t id;          
};

Object_141f4f6a0* FUN_141f4f6a0(Object_141f4f6a0* object, int flags)
{
    FUN_1414b01c0((char*)object + 0xb8);
    FUN_1418a4df0(object);

    if (flags & 1) {
        uint32_t id = 0x100;
        uint16_t raw = object->id;
        if (raw != 0xffff)
            id = raw;

        TlsHolder_141f4f6a0* holder = (TlsHolder_141f4f6a0*)TlsGetValue(DAT_145b02960);
        TlsObject_141f4f6a0* tls = (TlsObject_141f4f6a0*)holder->unk58;
        tls->unk10(object, id);
    }

    return object;
}
}   // namespace f4m_141f4f6a0

// @f4 0x141f4f710
namespace f4m_141f4f710 {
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

void FUN_141f4f710(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141f4f710

// @f4 0x141f4f770
namespace f4m_141f4f770 {
// src: PC_PDB_2019 0x141f4f770
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem_141f4f770
{
	virtual ~Elem_141f4f770();

	char m_pad[696];
};

template <typename T>
class hkArrayBase_141f4f770
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141f4f770
template <typename T>
void hkArrayBase_141f4f770<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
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
template class hkArrayBase_141f4f770<Elem_141f4f770>;
}   // namespace f4m_141f4f770

// @f4 0x141f4f820
namespace f4m_141f4f820 {
struct hkReferencedObject_141f4f820 {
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

struct hkRefPtr_141f4f820 {
    const hkReferencedObject_141f4f820* m_pntr;
    ~hkRefPtr_141f4f820() {
        const hkReferencedObject_141f4f820* p = m_pntr;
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

struct hkMemoryAllocator_141f4f820 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_141f4f820 {
    hkRefPtr_141f4f820* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f4f820& alloc);
};

// src: PC_PDB_2019 0x141f4f820
void hkArrayBase_141f4f820::_clearAndDeallocate(hkMemoryAllocator_141f4f820& alloc) {
    hkRefPtr_141f4f820* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141f4f820();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_141f4f820));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141f4f820

// @f4 0x141f4f8f0
namespace f4m_141f4f8f0 {
struct hkReferencedObject_141f4f8f0 {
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

struct hkRefPtr_141f4f8f0 {
    const hkReferencedObject_141f4f8f0* m_pntr;
    ~hkRefPtr_141f4f8f0() {
        const hkReferencedObject_141f4f8f0* p = m_pntr;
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

struct hkMemoryAllocator_141f4f8f0 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_141f4f8f0 {
    hkRefPtr_141f4f8f0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f4f8f0& alloc);
};

// src: PC_PDB_2019 0x141f4f8f0
void hkArrayBase_141f4f8f0::_clearAndDeallocate(hkMemoryAllocator_141f4f8f0& alloc) {
    hkRefPtr_141f4f8f0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141f4f8f0();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_141f4f8f0));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141f4f8f0

// @f4 0x141f4f9c0
namespace f4m_141f4f9c0 {
struct HashSlot_141f48980;
struct HashTable_141f48980;

struct HashSlot_141f4f9c0
{
    uint32_t value;
};

struct HashTable_141f4f9c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141f48980*,void*,HashTable_141f48980*,int,int);

HashSlot_141f4f9c0* FUN_141f4f9c0(HashTable_141f4f9c0* table, HashSlot_141f4f9c0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141f48980*)slot, key, (HashTable_141f48980*)table, capacity, 0x2C0);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f4f9c0

// @f4 0x141f4fa10
namespace f4m_141f4fa10 {
struct HashSlot_141f48980;
struct HashTable_141f48980;

struct HashSlot_141f4fa10
{
    uint32_t value;
};

struct HashTable_141f4fa10
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141f48980*,void*,HashTable_141f48980*,int,int);

HashSlot_141f4fa10* FUN_141f4fa10(HashTable_141f4fa10* table, HashSlot_141f4fa10* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141f48980*)slot, key, (HashTable_141f48980*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f4fa10

// @f4 0x141f4fa60
namespace f4m_141f4fa60 {
struct HashSlot_141f48980;
struct HashTable_141f48980;

struct HashSlot_141f4fa60
{
    uint32_t value;
};

struct HashTable_141f4fa60
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141f48980*,void*,HashTable_141f48980*,int,int);

HashSlot_141f4fa60* FUN_141f4fa60(HashTable_141f4fa60* table, HashSlot_141f4fa60* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141f48980*)slot, key, (HashTable_141f48980*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f4fa60

// @f4 0x141f4fac0
namespace f4m_141f4fac0 {
struct hkbCustomTestGeneratorNestedTypesBase
{
    virtual ~hkbCustomTestGeneratorNestedTypesBase();
    char pad08[0x2b8];
};

template <class T>
class hkArrayBase
{
public:
    void clear();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141f4fac0
template <>
void hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>::clear()
{
    hkbCustomTestGeneratorNestedTypesBase* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hkbCustomTestGeneratorNestedTypesBase();
    m_size = 0;
}
}   // namespace f4m_141f4fac0

// @f4 0x141f4fb30
namespace f4m_141f4fb30 {
struct hkReferencedObject_141f4fb30 {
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

struct hkRefPtr_141f4fb30 {
    const hkReferencedObject_141f4fb30* m_pntr;
    ~hkRefPtr_141f4fb30() {
        const hkReferencedObject_141f4fb30* p = m_pntr;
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

struct hkArrayBase_141f4fb30 {
    hkRefPtr_141f4fb30* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141f4fb30
void hkArrayBase_141f4fb30::clear() {
    hkRefPtr_141f4fb30* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141f4fb30();
    }
    m_size = 0;
}
}   // namespace f4m_141f4fb30

// @f4 0x141f4fbe0
namespace f4m_141f4fbe0 {
struct hkReferencedObject_141f4fbe0 {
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

struct hkRefPtr_141f4fbe0 {
    const hkReferencedObject_141f4fbe0* m_pntr;
    ~hkRefPtr_141f4fbe0() {
        const hkReferencedObject_141f4fbe0* p = m_pntr;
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

struct hkArrayBase_141f4fbe0 {
    hkRefPtr_141f4fbe0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141f4fbe0
void hkArrayBase_141f4fbe0::clear() {
    hkRefPtr_141f4fbe0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141f4fbe0();
    }
    m_size = 0;
}
}   // namespace f4m_141f4fbe0

// @f4 0x141f4fc90
namespace f4m_141f4fc90 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f4fc90)

struct hkMemoryAllocator_141f4fc90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f4fc90 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f4fc90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f4fc90*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f4fc90<Elem_141f4fc90>;
}   // namespace f4m_141f4fc90

// @f4 0x141f4fcf0
namespace f4m_141f4fcf0 {
// src: PC_PDB_2019 0x141f4fcf0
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

struct Elem_141f4fcf0
{
	virtual ~Elem_141f4fcf0();

	char m_pad[696];
};

template <typename T, typename A>
class hkArrayOut_141f4fcf0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_141f4fcf0();
};

// src: PC_PDB_2019 0x141f4fcf0
template <typename T, typename A>
hkArrayOut_141f4fcf0<T, A>::~hkArrayOut_141f4fcf0()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut_141f4fcf0<Elem_141f4fcf0, hkContainerHeapAllocator>::~hkArrayOut_141f4fcf0();
}   // namespace f4m_141f4fcf0

// @f4 0x141f4fda0
namespace f4m_141f4fda0 {
// src: PDB 1.10.155
struct hkbCustomIdSelector
{
	virtual void destructorSlot();
	virtual void firstVirtualTableFunction();
	virtual const void* getClassType();
	virtual void deleteThisReferencedObject();
	unsigned int m_memSizeAndRefCount;
};

// src: PDB 1.10.155
struct hkRefPtrSelector
{
	hkbCustomIdSelector* m_pntr;
};

// src: PDB 1.10.155
struct hkArraySelector
{
	hkRefPtrSelector* m_data;
	int m_size;
	int m_capacityAndFlags;
};

extern "C" unsigned __int64 DAT_14382a4d0;

void FUN_141f4fda0(hkArraySelector* self)
{
	hkRefPtrSelector* data = self->m_data;
	__int64 index = self->m_size - 1;
	while (index >= 0)
	{
		hkRefPtrSelector* element = &data[index];
		hkbCustomIdSelector* object = element->m_pntr;
		if (object != nullptr && (unsigned short)(object->m_memSizeAndRefCount >> 16) != 0)
		{
			unsigned int oldValue;
			unsigned int newValue;
			for (;;)
			{
				oldValue = object->m_memSizeAndRefCount;
				newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffffu);
				if (_InterlockedCompareExchange((long*)&object->m_memSizeAndRefCount,
					(long)newValue, (long)oldValue) == (long)oldValue)
					break;
			}
			if ((unsigned short)newValue == 0)
				object->deleteThisReferencedObject();
		}
		element->m_pntr = nullptr;
		--index;
	}
	unsigned int capacity = (unsigned int)self->m_capacityAndFlags;
	self->m_size = 0;
	if ((int)capacity >= 0)
	{
		unsigned int byteCount = (capacity & 0x3fffffffu) * 8;
		unsigned __int64* vtable = (unsigned __int64*)DAT_14382a4d0;
		((void(__fastcall*)(void*, void*, unsigned int))vtable[4])(&DAT_14382a4d0, self->m_data, byteCount);
	}
	self->m_data = nullptr;
	self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141f4fda0

// @f4 0x141f4fe70
namespace f4m_141f4fe70 {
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

class hkbModifier : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141f4fe70
template <>
void hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkbModifier>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141f4fe70

// @f4 0x141f4ffd0
namespace f4m_141f4ffd0 {
void FUN_141f4dd80(unsigned __int64, unsigned __int64);

void FUN_141f4ffd0(unsigned __int64 apArg1, unsigned __int64 apArg2, int apArg3)
{
    if (apArg3 > 0)
    {
        unsigned __int64 cur = apArg1;
        unsigned __int64 cur2 = (unsigned int)apArg3;
        do
        {
            FUN_141f4dd80(cur, (apArg2 - apArg1) + cur);
            cur = cur + 0x2c0;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
}
}   // namespace f4m_141f4ffd0
