// src/f4staging/f4blk_141ab0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ab9040
namespace f4m_141ab9040 {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141ab9040
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkxEnum { struct Item
{
    uint64_t unk00;
    hkStringPtr m_string08;
};
} 

template void hkArrayBase<hkxEnum::Item>::clear();
}   // namespace f4m_141ab9040

// @f4 0x141ab90a0
namespace f4m_141ab90a0 {
// src: PC_PDB_2019 0x141ab90a0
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

namespace hkxEnum
{
	struct Item
	{
	public:
		char m_head[8];
		hkStringPtr m_member;

		~Item() {}
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141ab90a0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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

template hkArray<hkxEnum::Item, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141ab90a0

// @f4 0x141ab9150
namespace f4m_141ab9150 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e074c8;

void FUN_141ab9150(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e074c8;
    }
}
}   // namespace f4m_141ab9150

// @f4 0x141ab9170
namespace f4m_141ab9170 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141ab9170(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab9170

// @f4 0x141ab9180
namespace f4m_141ab9180 {
extern unsigned char DAT_142e074c8[];

void* FUN_141ab9180()
{
    return DAT_142e074c8;
}
}   // namespace f4m_141ab9180

// @f4 0x141ab9190
namespace f4m_141ab9190 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e074c8[];

Object* FUN_141ab9190(Object* apArg1)
{
    apArg1->m0 = DAT_142e074c8;
    return apArg1;
}
}   // namespace f4m_141ab9190

// @f4 0x141ab9280
namespace f4m_141ab9280 {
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

void FUN_141ab9280(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ab9280

// @f4 0x141ab92d0
namespace f4m_141ab92d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141ab91a0(void* self);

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

hkObj* target_141ab92d0(hkObj* self, uint32_t flags) {
    FUN_141ab91a0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ab92d0

// @f4 0x141ab9340
namespace f4m_141ab9340 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e07510;

void FUN_141ab9340(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e07510;
    }
}
}   // namespace f4m_141ab9340

// @f4 0x141ab9360
namespace f4m_141ab9360 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141ab9360(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab9360

// @f4 0x141ab9370
namespace f4m_141ab9370 {
extern unsigned char DAT_142e07510[];

void* FUN_141ab9370()
{
    return DAT_142e07510;
}
}   // namespace f4m_141ab9370

// @f4 0x141ab9380
namespace f4m_141ab9380 {
// src: PC_PDB_2019 0x141ab9380  hkEnum<hkxAttribute::Hint,unsigned char>::hkEnum<hkxAttribute::Hint,unsigned char>()
struct FUN_141ab9380
{
    FUN_141ab9380();
};

FUN_141ab9380::FUN_141ab9380()
{
}
}   // namespace f4m_141ab9380

// @f4 0x141ab9390
namespace f4m_141ab9390 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e07510[];

Object* FUN_141ab9390(Object* apArg1)
{
    apArg1->m0 = DAT_142e07510;
    return apArg1;
}
}   // namespace f4m_141ab9390

// @f4 0x141ab93a0
namespace f4m_141ab93a0 {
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

void FUN_141ab93a0(IntBuffer1415d86a0* buffer)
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
}   // namespace f4m_141ab93a0

// @f4 0x141ab9410
namespace f4m_141ab9410 {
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

void FUN_141ab9410(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ab9410

// @f4 0x141ab9460
namespace f4m_141ab9460 {
struct Object_141ab9460;
struct Object2_141ab9460;
struct Object3_141ab9460;
struct Object4_141ab9460;

struct Object_141ab9460
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2_141ab9460
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20(void*, int);
};

struct Object3_141ab9460
{
    uint8_t pad0[0x58];
    Object4_141ab9460* m58; // +0x58
};

struct Object4_141ab9460
{
    virtual void unk0();
    virtual void unk8();
    virtual void* unk10(Object_141ab9460*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_14382a4d0[];

Object_141ab9460* FUN_141ab9460(Object_141ab9460* apArg1, int apArg2)
{
    int value = apArg1->m1c;
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2_141ab9460*)DAT_14382a4d0)->unk20(apArg1->m10, (value & 0x3fffffff) * 4);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    int value6 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value3 = 0x28;
        if (apArg1->ma != 0xffff)
        {
            value3 = apArg1->ma;
        }
        Object3_141ab9460* result2 = (Object3_141ab9460*)((Object3_141ab9460*)TlsGetValue(DAT_145b02960));
        result2->m58->unk10(apArg1, value3);
        value6 = value3;
    }
    return apArg1;
}
}   // namespace f4m_141ab9460

// @f4 0x141ab9500
namespace f4m_141ab9500 {
extern unsigned char DAT_145b0cc40[];

void* FUN_141ab9500()
{
    return DAT_145b0cc40;
}
}   // namespace f4m_141ab9500

// @f4 0x141ab9510
namespace f4m_141ab9510 {
extern unsigned char DAT_145b0ccc0[];

void* FUN_141ab9510()
{
    return DAT_145b0ccc0;
}
}   // namespace f4m_141ab9510

// @f4 0x141ab9520
namespace f4m_141ab9520 {
extern uint8_t DAT_142e07550;

void FUN_141ab9520(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e07550;
    }
}
}   // namespace f4m_141ab9520

// @f4 0x141ab9540
namespace f4m_141ab9540 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141ab9540(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab9540

// @f4 0x141ab9550
namespace f4m_141ab9550 {
extern unsigned char DAT_142e07550[];

void* FUN_141ab9550()
{
    return DAT_142e07550;
}
}   // namespace f4m_141ab9550

// @f4 0x141ab9560
namespace f4m_141ab9560 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e07550[];

Object* FUN_141ab9560(Object* apArg1)
{
    apArg1->m0 = DAT_142e07550;
    return apArg1;
}
}   // namespace f4m_141ab9560

// @f4 0x141ab9570
namespace f4m_141ab9570 {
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

void FUN_141ab9570(IntBuffer1415d86a0* buffer)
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
}   // namespace f4m_141ab9570

// @f4 0x141ab95e0
namespace f4m_141ab95e0 {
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

void FUN_141ab95e0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ab95e0

// @f4 0x141ab9630
namespace f4m_141ab9630 {
struct Object_141ab9630;
struct Object2_141ab9630;
struct Object3_141ab9630;
struct Object4_141ab9630;

struct Object_141ab9630
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2_141ab9630
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20(void*, int);
};

struct Object3_141ab9630
{
    uint8_t pad0[0x58];
    Object4_141ab9630* m58; // +0x58
};

struct Object4_141ab9630
{
    virtual void unk0();
    virtual void unk8();
    virtual void* unk10(Object_141ab9630*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_14382a4d0[];

Object_141ab9630* FUN_141ab9630(Object_141ab9630* apArg1, int apArg2)
{
    int value = apArg1->m1c;
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2_141ab9630*)DAT_14382a4d0)->unk20(apArg1->m10, (value & 0x3fffffff) * 4);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    int value6 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value3 = 0x28;
        if (apArg1->ma != 0xffff)
        {
            value3 = apArg1->ma;
        }
        Object3_141ab9630* result2 = (Object3_141ab9630*)((Object3_141ab9630*)TlsGetValue(DAT_145b02960));
        result2->m58->unk10(apArg1, value3);
        value6 = value3;
    }
    return apArg1;
}
}   // namespace f4m_141ab9630

// @f4 0x141ab96e0
namespace f4m_141ab96e0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e075b8;

void FUN_141ab96e0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e075b8;
    }
}
}   // namespace f4m_141ab96e0

// @f4 0x141ab9700
namespace f4m_141ab9700 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141ab9700(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab9700

// @f4 0x141ab9710
namespace f4m_141ab9710 {
extern unsigned char DAT_142e075b8[];

void* FUN_141ab9710()
{
    return DAT_142e075b8;
}
}   // namespace f4m_141ab9710

// @f4 0x141ab9720
namespace f4m_141ab9720 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e075b8[];

Object* FUN_141ab9720(Object* apArg1)
{
    apArg1->m0 = DAT_142e075b8;
    return apArg1;
}
}   // namespace f4m_141ab9720

// @f4 0x141ab9730
namespace f4m_141ab9730 {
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

void FUN_141ab9730(IntBuffer1415d86a0* buffer)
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
}   // namespace f4m_141ab9730

// @f4 0x141ab97a0
namespace f4m_141ab97a0 {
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

void FUN_141ab97a0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ab97a0

// @f4 0x141ab97f0
namespace f4m_141ab97f0 {
struct Object_141ab97f0;
struct Object2_141ab97f0;
struct Object3_141ab97f0;
struct Object4_141ab97f0;

struct Object_141ab97f0
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2_141ab97f0
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20(void*, int);
};

struct Object3_141ab97f0
{
    uint8_t pad0[0x58];
    Object4_141ab97f0* m58; // +0x58
};

struct Object4_141ab97f0
{
    virtual void unk0();
    virtual void unk8();
    virtual void* unk10(Object_141ab97f0*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_14382a4d0[];

Object_141ab97f0* FUN_141ab97f0(Object_141ab97f0* apArg1, int apArg2)
{
    int value = apArg1->m1c;
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2_141ab97f0*)DAT_14382a4d0)->unk20(apArg1->m10, (value & 0x3fffffff) * 4);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    int value6 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value3 = 0x20;
        if (apArg1->ma != 0xffff)
        {
            value3 = apArg1->ma;
        }
        Object3_141ab97f0* result2 = (Object3_141ab97f0*)((Object3_141ab97f0*)TlsGetValue(DAT_145b02960));
        result2->m58->unk10(apArg1, value3);
        value6 = value3;
    }
    return apArg1;
}
}   // namespace f4m_141ab97f0

// @f4 0x141ab98a0
namespace f4m_141ab98a0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e075f8;

void FUN_141ab98a0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e075f8;
    }
}
}   // namespace f4m_141ab98a0

// @f4 0x141ab98c0
namespace f4m_141ab98c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141ab98c0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab98c0

// @f4 0x141ab98d0
namespace f4m_141ab98d0 {
extern unsigned char DAT_142e075f8[];

void* FUN_141ab98d0()
{
    return DAT_142e075f8;
}
}   // namespace f4m_141ab98d0

// @f4 0x141ab98e0
namespace f4m_141ab98e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e075f8[];

Object* FUN_141ab98e0(Object* apArg1)
{
    apArg1->m0 = DAT_142e075f8;
    return apArg1;
}
}   // namespace f4m_141ab98e0

// @f4 0x141ab98f0
namespace f4m_141ab98f0 {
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

void FUN_141ab98f0(IntBuffer1415d86a0* buffer)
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
}   // namespace f4m_141ab98f0

// @f4 0x141ab9960
namespace f4m_141ab9960 {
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

void FUN_141ab9960(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ab9960

// @f4 0x141ab99b0
namespace f4m_141ab99b0 {
extern void* (__stdcall *DAT_142c175d0)(unsigned long index);   // TlsGetValue import slot
extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocatorR
{
public:
    virtual ~hkMemoryAllocatorR();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)DAT_142c175d0(DAT_145b02960); }
    hkMemoryAllocatorR& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocatorR* m_heap;          // 0x58
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() throw() {}
    uint16_t m_memSizeAndFlags_pad;     // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    char pad0C[4];
};

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator DAT_14382a4d0;

template <typename T>
class hkArray
{
public:
    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.Free(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


enum Hint_hkxAttribute { HINT_NONE = 0 };

class hkxAnimatedMatrix : public hkReferencedObject
{
public:

    void operator delete(void* p, size_t nbytes)
    {
        hkxAnimatedMatrix* object = static_cast<hkxAnimatedMatrix*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* FUN_141ab99b0(uint32_t flags);

    hkArray<float> m_matrices;      // 0x10
    uint8_t m_hint;                 // 0x20
};

// src: PC_PDB_2019 0x141ab99b0
void* hkxAnimatedMatrix::FUN_141ab99b0(uint32_t flags)
{
    this->hkxAnimatedMatrix::~hkxAnimatedMatrix();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_141ab99b0

// @f4 0x141ab9a50
namespace f4m_141ab9a50 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkxIndexBuffer
{
public:
    int FUN_141ab9a50() const;

    uint8_t unknown000[0x10];
    int8_t m_indexType;
    uint8_t unknown011[0xf];
    int m_numIndices16;
    uint8_t unknown024[0xc];
    int m_numIndices32;
    uint8_t unknown034[0xc];
};

int hkxIndexBuffer::FUN_141ab9a50() const
{
    int count = m_numIndices16;
    if (count == 0)
        count = m_numIndices32;

    switch (m_indexType)
    {
    case 1:
        return count / 3;
    case 2:
        if (count > 2)
            return count - 2;
        return 0;
    default:
        return 0;
    }
}
}   // namespace f4m_141ab9a50

// @f4 0x141ab9a90
namespace f4m_141ab9a90 {
// src: PC_PDB_2019 0x141ab9a90
// bool hkxIndexBuffer::getTriangleIndices(unsigned int, unsigned int&, unsigned int&, unsigned int&)
// (Havok/Common/SceneData/Mesh/hkxIndexBuffer.cpp): the three vertex indices of a triangle of a list or strip buffer,
// from the 16-bit indices when there are any, else from the 32-bit ones; -1 (and false) for anything else.

// src: Havok (hkReferencedObject: vtable, memory size and reference count)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    unsigned short m_memSizeAndFlags;   // 08
    short m_referenceCount;             // 0a
};

// src: Havok (hkEnum<ENUM, STORAGE>)
template <class ENUM, class STORAGE>
class hkEnum
{
public:
    operator ENUM() const { return (ENUM)m_storage; }

    STORAGE m_storage;
};

// src: Havok (hkArray<T, hkContainerHeapAllocator>, reduced)
class hkContainerHeapAllocator;
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: PC_PDB_2019 (hkxIndexBuffer)
class hkxIndexBuffer : public hkReferencedObject
{
public:
    enum IndexType
    {
        INDEX_TYPE_INVALID = 0,
        INDEX_TYPE_TRI_LIST = 1,
        INDEX_TYPE_TRI_STRIP = 2,
        INDEX_TYPE_TRI_FAN = 3,
        INDEX_TYPE_MAX_ID = 4
    };

    bool getTriangleIndices(unsigned int triIndex, unsigned int& indexAOut, unsigned int& indexBOut,
                            unsigned int& indexCOut);

    hkEnum<IndexType, signed char> m_indexType;   // 10
    hkArray<unsigned short> m_indices16;          // 18
    hkArray<unsigned int> m_indices32;            // 28
    unsigned int m_vertexBaseOffset;              // 38
    unsigned int m_length;                        // 3c
};

bool hkxIndexBuffer::getTriangleIndices(unsigned int triIndex, unsigned int& indexAOut, unsigned int& indexBOut,
                                        unsigned int& indexCOut)
{
    if (m_indices16.getSize())
    {
        switch (m_indexType)
        {
        case INDEX_TYPE_TRI_LIST:
            {
                unsigned int base = triIndex * 3;
                indexAOut = m_indices16[base];
                indexBOut = m_indices16[base + 1];
                indexCOut = m_indices16[base + 2];
                return true;
            }
        case INDEX_TYPE_TRI_STRIP:
            {
                unsigned int base = triIndex;
                indexAOut = m_indices16[base];
                indexBOut = m_indices16[base + 1];
                indexCOut = m_indices16[base + 2];
                return true;
            }
        default:
            break;
        }
    }
    else if (m_indices32.getSize())
    {
        switch (m_indexType)
        {
        case INDEX_TYPE_TRI_LIST:
            {
                unsigned int base = triIndex * 3;
                indexAOut = m_indices32[base];
                indexBOut = m_indices32[base + 1];
                indexCOut = m_indices32[base + 2];
                return true;
            }
        case INDEX_TYPE_TRI_STRIP:
            {
                unsigned int base = triIndex;
                indexAOut = m_indices32[base];
                indexBOut = m_indices32[base + 1];
                indexCOut = m_indices32[base + 2];
                return true;
            }
        default:
            break;
        }
    }

    indexAOut = (unsigned int)-1;
    indexBOut = (unsigned int)-1;
    indexCOut = (unsigned int)-1;
    return false;
}
}   // namespace f4m_141ab9a90

// @f4 0x141ab9b90
namespace f4m_141ab9b90 {
extern unsigned char DAT_145b0ce40[];

void* FUN_141ab9b90()
{
    return DAT_145b0ce40;
}
}   // namespace f4m_141ab9b90

// @f4 0x141ab9ba0
namespace f4m_141ab9ba0 {
void FUN_141ab84c0(void* pThis, int flag);

void FUN_141ab9ba0(void* p, int flag)
{
    if (p)
        FUN_141ab84c0(p, flag);
}
}   // namespace f4m_141ab9ba0

// @f4 0x141ab9bc0
namespace f4m_141ab9bc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


void FUN_1414b01c0(void*);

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

void FUN_141ab9bc0(Object* apArg1)
{
    if (apArg1->m8 != 0)
    {
        HkRemoveReference(apArg1->m8);
    }
    apArg1->m8 = 0;
    FUN_1414b01c0(apArg1);
}
}   // namespace f4m_141ab9bc0

// @f4 0x141ab9c30
namespace f4m_141ab9c30 {
struct StateHolder_141ab9c30
{
    uint32_t state;   
};

bool* FUN_141ab9c30(StateHolder_141ab9c30* holder, bool* out)
{
    uint32_t state = holder->state;
    if ((state - 0x10) <= 2 || state == 3)
        *out = true;
    else
        *out = false;
    return out;
}
}   // namespace f4m_141ab9c30

// @f4 0x141ab9c60
namespace f4m_141ab9c60 {
// src: PC_PDB_2019 0x141ab9c60

class hkBool
{
public:
    char m_bool;

    operator bool() const { return m_bool != 0; }
};

class hkSubString
{
public:
    const char* m_string;
    int m_length;

    hkBool operator==(char const* str) const;
};

class hkTrackerTypeTreeNode
{
public:
    int m_type;
    int unk04;
    hkSubString m_name;
    int m_dimension;
    int unk1c;
    const hkTrackerTypeTreeNode* m_contains;
    const hkTrackerTypeTreeNode* m_next;

    hkBool isNamedType() const;
    hkBool isNamedType(char const* name) const;
};

hkBool hkTrackerTypeTreeNode::isNamedType(char const* name) const
{
    hkBool result;
    result.m_bool = (this->isNamedType() && (this->m_name == name)) ? 1 : 0;
    return result;
}
}   // namespace f4m_141ab9c60

// @f4 0x141ab9cd0
namespace f4m_141ab9cd0 {
struct hkSubString { const char* m_start; const char* m_end; };
hkOstream& operator<<(hkOstream&, const hkSubString&);
class hkTrackerTypeTreeNode {
public:
    enum Type { TYPE_UNKNOWN, TYPE_POINTER, TYPE_REFERENCE, TYPE_CLASS_TEMPLATE, TYPE_INT8, TYPE_INT16, TYPE_INT32, TYPE_INT64, TYPE_UINT8, TYPE_UINT16, TYPE_UINT32, TYPE_UINT64, TYPE_FLOAT32, TYPE_FLOAT64, TYPE_BOOL, TYPE_VOID, TYPE_NAMED, TYPE_ENUM, TYPE_CLASS, TYPE_ARRAY, TYPE_INT_VALUE };
    Type m_type;
    hkSubString m_name;
    int m_dimension;
    const hkTrackerTypeTreeNode* m_contains;
    const hkTrackerTypeTreeNode* m_next;
    void dumpType(hkOstream& stream) const;
};

// src: PC_PDB_2019 0x141ab9cd0
void hkTrackerTypeTreeNode::dumpType(hkOstream& stream) const
{
    switch (m_type) {
    case TYPE_UNKNOWN: stream << "(Unknown)"; break;
    case TYPE_POINTER: m_contains->dumpType(stream); stream << "*"; break;
    case TYPE_REFERENCE: m_contains->dumpType(stream); stream << "&"; break;
    case TYPE_CLASS_TEMPLATE:
        stream << m_name;
        stream << '<';
        for (const hkTrackerTypeTreeNode* p = m_contains; p; p = p->m_next) {
            if (p != m_contains) stream << ',';
            p->dumpType(stream);
        }
        stream << '>';
        break;
    case TYPE_INT8: stream << "int8"; break;
    case TYPE_INT16: stream << "int16"; break;
    case TYPE_INT32: stream << "int32"; break;
    case TYPE_INT64: stream << "int64"; break;
    case TYPE_UINT8: stream << "uint8"; break;
    case TYPE_UINT16: stream << "uint16"; break;
    case TYPE_UINT32: stream << "uint32"; break;
    case TYPE_UINT64: stream << "uint64"; break;
    case TYPE_FLOAT32: stream << "float32"; break;
    case TYPE_FLOAT64: stream << "float64"; break;
    case TYPE_BOOL: stream << "bool"; break;
    case TYPE_VOID: stream << "void"; break;
    case TYPE_NAMED:
    case TYPE_ENUM:
    case TYPE_CLASS: stream << m_name; break;
    case TYPE_ARRAY:
        m_contains->dumpType(stream);
        stream << "[" << m_dimension << "]";
        break;
    case TYPE_INT_VALUE: stream << m_dimension; break;
    }
}
}   // namespace f4m_141ab9cd0

// @f4 0x141ab9fc0
namespace f4m_141ab9fc0 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    void* m28; // +0x28
};


Object* FUN_141ab9fc0(Object* apArg1, int apArg2)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    return apArg1;
}
}   // namespace f4m_141ab9fc0

// @f4 0x141ab9ff0
namespace f4m_141ab9ff0 {
extern void FUN_14174d030(uint64_t, uint64_t);
extern void FUN_141ab9cd0(void);

void FUN_141ab9ff0(int64_t argument1,uint64_t argument2)
{
  if (argument1 == 0) {
    FUN_14174d030((uint64_t)(argument2), (uint64_t)("(Unknown)"));
    return;
  }
  FUN_141ab9cd0();
  return;
}
}   // namespace f4m_141ab9ff0
