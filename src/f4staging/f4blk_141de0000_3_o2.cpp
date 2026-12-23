// src/f4staging/f4blk_141de0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de3090
namespace f4m_141de3090 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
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
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x141de3090
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

struct hkbEventRangeData
{
    enum EventRangeMode
    {
        EVENT_MODE_SEND_ON_ENTER_RANGE = 0,
        EVENT_MODE_SEND_WHEN_IN_RANGE = 1
    };

    float                                   m_upperBound;
    hkbEventProperty                        m_event;
    hkEnum<EventRangeMode, signed char>     m_eventMode;
};

template void hkArrayBase<hkbEventRangeData>::clear();
}   // namespace f4m_141de3090

// @f4 0x141de3140
namespace f4m_141de3140 {
// src: PC_PDB_2019 0x141de3140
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

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem_141de3140
{
	char m_head[16];
	hkReferencedObject* m_ref;
	char m_tail[8];

	~Elem_141de3140()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141de3140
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
template hkArray<Elem_141de3140, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141de3140

// @f4 0x141de3230
namespace f4m_141de3230 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e50ba0;

void FUN_141de3230(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e50ba0;
    }
}
}   // namespace f4m_141de3230

// @f4 0x141de3250
namespace f4m_141de3250 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de3250(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de3250

// @f4 0x141de3260
namespace f4m_141de3260 {
extern unsigned char DAT_142e50ba0[];

void* FUN_141de3260()
{
    return DAT_142e50ba0;
}
}   // namespace f4m_141de3260

// @f4 0x141de3270
namespace f4m_141de3270 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e50ba0[];

Object* FUN_141de3270(Object* apArg1)
{
    apArg1->m0 = DAT_142e50ba0;
    return apArg1;
}
}   // namespace f4m_141de3270

// @f4 0x141de3280
namespace f4m_141de3280 {
class Object_141de0800;

class Allocator_141de3280 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_141de0800 DAT_14382a4d0;
extern char DAT_142c4a7c0;

struct Object_141de3280 {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void FUN_141de3280(Object_141de3280* buffer)
{
    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count) & 0x3fffffffu;
        Allocator_141de3280* allocator = reinterpret_cast<Allocator_141de3280*>(&DAT_14382a4d0);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = reinterpret_cast<const void* const*>(&DAT_142c4a7c0);
}
}   // namespace f4m_141de3280

// @f4 0x141de32f0
namespace f4m_141de32f0 {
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

void FUN_141de32f0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de32f0

// @f4 0x141de3400
namespace f4m_141de3400 {
// Empty stub: returns immediately without touching any state.
void FUN_141de3400() {
}
}   // namespace f4m_141de3400

// @f4 0x141de3410
namespace f4m_141de3410 {
// Empty stub: returns immediately without touching any state.
void FUN_141de3410() {
}
}   // namespace f4m_141de3410

// @f4 0x141de3420
namespace f4m_141de3420 {
extern uint8_t DAT_142dd5f98[];
extern void FUN_1419c8290(void);

void FUN_141de3420(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    FUN_1419c8290();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd5f98);
  }
  return;
}
}   // namespace f4m_141de3420

// @f4 0x141de3450
namespace f4m_141de3450 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de3450(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de3450

// @f4 0x141de3460
namespace f4m_141de3460 {
class hkFinishLoadedObjectFlag
{
public:
    int m_value;  // 0x00
};

class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Unk00();
};

class hkpStiffSpringConstraintData : public hkpConstraintData
{
public:
    hkpStiffSpringConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    uint8_t m_pad[0x68];  // 0x08
};

void* FUN_141de3460()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkpStiffSpringConstraintData temp(flag);
    return *(void**)&temp;
}
}   // namespace f4m_141de3460

// @f4 0x141de34c0
namespace f4m_141de34c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd5f98[];
void FUN_1419c8290(void*);

void* FUN_141de34c0(Object* apArg1)
{
    FUN_1419c8290(apArg1);
    apArg1->m0 = DAT_142dd5f98;
    return apArg1;
}
}   // namespace f4m_141de34c0

// @f4 0x141de3520
namespace f4m_141de3520 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ed5180(void* apThis);

void FUN_141de3520(void* apThis)
{
	if (apThis)
		FUN_141ed5180(apThis);
}
}   // namespace f4m_141de3520

// @f4 0x141de3540
namespace f4m_141de3540 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de3540(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de3540

// @f4 0x141de3550
namespace f4m_141de3550 {
// src: REASONED 0x141de3550

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbExtractRagdollPoseModifier
{
public:
    hkbExtractRagdollPoseModifier(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[88];
};

void* getDefaulthkbExtractRagdollPoseModifierName()
{
    hkbExtractRagdollPoseModifier data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}
}   // namespace f4m_141de3550

// @f4 0x141de3590
namespace f4m_141de3590 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141de35e0(void* apThis);

void FUN_141de3590(void* apThis)
{
	if (apThis)
		FUN_141de35e0(apThis);
}
}   // namespace f4m_141de3590

// @f4 0x141de35b0
namespace f4m_141de35b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de35b0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de35b0

// @f4 0x141de35c0
namespace f4m_141de35c0 {
void FUN_141de35e0(void* pObject, int flag);

void* FUN_141de35c0()
{
    char object[0x2b0];
    FUN_141de35e0(object, 0);
    return *(void**)object;
}
}   // namespace f4m_141de35c0

// @f4 0x141de35e0
namespace f4m_141de35e0 {
extern uint8_t DAT_142e51418[];
extern void FUN_141872490(uint64_t);
extern void FUN_1418bba60(uint64_t);
extern void FUN_141ecd890(void);

uint64_t * FUN_141de35e0(uint64_t *argument1)
{
  FUN_141ecd890();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e51418);
  FUN_1418bba60((uint64_t)(argument1 + 0x28));
  FUN_141872490((uint64_t)(argument1 + 0x3d));
  *(uint32_t *)((int64_t)argument1 + 0x27c) = 0x80000000;
  argument1[0x4e] = 0;
  *(uint32_t *)(argument1 + 0x4f) = 0;
  argument1[0x50] = 0;
  *(uint32_t *)(argument1 + 0x51) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x28c) = 0x80000000;
  argument1[0x52] = 0;
  *(uint32_t *)(argument1 + 0x53) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x29c) = 0x80000000;
  return argument1;
}
}   // namespace f4m_141de35e0

// @f4 0x141de3710
namespace f4m_141de3710 {
class hkMemoryAllocator {
public:
    virtual void* allocate(int numBytes);
    virtual void* allocateAligned(int numBytes, int alignment);
    virtual void* blockAllocate(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void deallocate(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkQsTransformf {
    float m_elems[12];
};

struct hkArrayQsTransform {
    hkQsTransformf* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArrayQsTransform()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.deallocate(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(hkQsTransformf));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayFloat {
    float* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArrayFloat()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.deallocate(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(float));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

class hkbBlendingTransitionEffect {
public:
    virtual ~hkbBlendingTransitionEffect();
    char m_padding[616];
};

class hkbExtrapolatingTransitionEffect : public hkbBlendingTransitionEffect {
public:
    hkArrayQsTransform m_pose;
    hkArrayQsTransform m_additivePose;
    hkArrayFloat m_boneWeights;
    float m_toGeneratorDuration;
};

void FUN_141de3660(hkbExtrapolatingTransitionEffect* p);

// src: PC_PDB_2019 0x141de3710
void FUN_141de3710(hkbExtrapolatingTransitionEffect* p)
{
    p->m_boneWeights.~hkArrayFloat();
    p->m_additivePose.~hkArrayQsTransform();
    p->m_pose.~hkArrayQsTransform();
    FUN_141de3660(p);
}
}   // namespace f4m_141de3710

// @f4 0x141de3820
namespace f4m_141de3820 {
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

void FUN_141de3820(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de3820

// @f4 0x141de3870
namespace f4m_141de3870 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141de3710(void* self);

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

hkObj* target_141de3870(hkObj* self, uint32_t flags) {
    FUN_141de3710(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x2b0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de3870

// @f4 0x141de38e0
namespace f4m_141de38e0 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t FUN_1418bbad0(uint64_t);

extern unsigned char DAT_142e51770[];

void FUN_141de38e0(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e51770);
        FUN_1418bbad0((arg1 + 16));
    }
}
}   // namespace f4m_141de38e0

// @f4 0x141de3910
namespace f4m_141de3910 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de3910(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de3910

// @f4 0x141de3920
namespace f4m_141de3920 {
extern "C" void FUN_1418bbad0(void* self, int flag);
extern "C" char DAT_142e51770;

struct hkObj
{
    void* m_vtable;
    char m_pad[0x10];
    char m_rest[0x160];
};

// src: PC_PDB_2019 0x141de3920
void* FUN_141de3920()
{
    hkObj obj;
    obj.m_vtable = &DAT_142e51770;
    FUN_1418bbad0((char*)&obj + 0x10, 0);
    return obj.m_vtable;
}
}   // namespace f4m_141de3920

// @f4 0x141de3980
namespace f4m_141de3980 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x138];
    void* m140; // +0x140
    int m148; // +0x148
    int m14c; // +0x14c
    void* m150; // +0x150
    int m158; // +0x158
    int m15c; // +0x15c
    void* m160; // +0x160
    int m168; // +0x168
    int m16c; // +0x16c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_14382a4d0[];

void* FUN_141de3980(Object* apArg1)
{
    int value = apArg1->m16c;
    apArg1->m168 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m160, (value & 0x3fffffff) * 4);
    }
    apArg1->m160 = 0;
    apArg1->m16c = 0x80000000;
    int value3 = (&apArg1->m15c)[0];
    apArg1->m158 = 0;
    if (value3 >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m150, ((value3 & 0x3fffffff) + (value3 & 0x3fffffff) * 2) * 0x10);
    }
    apArg1->m150 = 0;
    (&apArg1->m15c)[0] = 0x80000000;
    int value5 = apArg1->m14c;
    apArg1->m148 = 0;
    if (value5 >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m140, ((value5 & 0x3fffffff) + (value5 & 0x3fffffff) * 2) * 0x10);
    }
    apArg1->m140 = 0;
    (&apArg1->m14c)[0] = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de3980

// @f4 0x141de3a90
namespace f4m_141de3a90 {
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

void FUN_141de3a90(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de3a90

// @f4 0x141de3ae0
namespace f4m_141de3ae0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141de3980(void* self);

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

hkObj* target_141de3ae0(hkObj* self, uint32_t flags) {
    FUN_141de3980(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x180 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de3ae0

// @f4 0x141de3b60
namespace f4m_141de3b60 {
// Empty stub: returns immediately without touching any state.
void FUN_141de3b60() {
}
}   // namespace f4m_141de3b60

// @f4 0x141de3b70
namespace f4m_141de3b70 {
// src: PC_PDB_2019 0x141de3b70

struct hkRefObj_141de3b70 {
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

struct hkbClipTrigger_141de3b70 {
    uint8_t unk00[0x18];
    hkRefObj_141de3b70* m_pntr;
};

void target_141de3b70(hkbClipTrigger_141de3b70* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_141de3b70

// @f4 0x141de3be0
namespace f4m_141de3be0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ed7c40(void* apThis);

void FUN_141de3be0(void* apThis)
{
	if (apThis)
		FUN_141ed7c40(apThis);
}
}   // namespace f4m_141de3be0

// @f4 0x141de3c00
namespace f4m_141de3c00 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de3c00(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de3c00

// @f4 0x141de3c10
namespace f4m_141de3c10 {
// src: REASONED - constructs an hkbFootIkControlsModifier on the stack (zeroed finish flag) and
// returns the pointer-sized field at its start.

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkbFootIkControlsModifier
{
public:
    hkbFootIkControlsModifier(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0x1a];   // 0x08
};

void *FUN_141de3c10()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbFootIkControlsModifier tmp(flag);
    return tmp.m_first;
}
}   // namespace f4m_141de3c10

// @f4 0x141de3c40
namespace f4m_141de3c40 {
// src: PC_PDB_2019 0x141de3c40

struct hkRefObj_141de3c40 {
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

struct hkbClipTrigger_141de3c40 {
    uint8_t unk00[0x18];
    hkRefObj_141de3c40* m_pntr;
};

void target_141de3c40(hkbClipTrigger_141de3c40* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_141de3c40

// @f4 0x141de3cd0
namespace f4m_141de3cd0 {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData_1400656d0
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator_1400656d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void FUN_141de3cd0(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        ThreadData_1400656d0* threadData = (ThreadData_1400656d0*)tls;
        Allocator_1400656d0* allocator = (Allocator_1400656d0*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace f4m_141de3cd0

// @f4 0x141de3d10
namespace f4m_141de3d10 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??_GLeg@hkbFootIkControlsModifier@@QEAAPEAXI@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Classes/Reflections/hkbFootIkControlsModifierReflection.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
class hkClass;
class hkPseudoRandomGenerator;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBindable;
class hkbBindableCollector;
class hkbContext;
class hkbEventBase;
class hkbEventPayload;
class hkbEventProperty;
struct hkbFootIkControlData;
class hkbFootIkControlsModifier;
struct hkbFootIkGains;
class hkbGenerateNodesJob;
class hkbGenerator;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbModifier;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
struct hkbNodePartitionInfo;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
struct hkbSyncVariableSetup;
class hkbVariableBindingSet;
class hkbVariableValueSet;
enum hkbNodeType {};
class hkbEventBase
{
public:
	int m_id;
	hkbEventPayload* m_payload;
};
class hkbEventProperty : public hkbEventBase
{
public:
};
struct hkbFootIkGains
{
	float m_onOffGain;
	float m_groundAscendingGain;
	float m_groundDescendingGain;
	float m_footPlantedGain;
	float m_footRaisedGain;
	float m_footLockingGain;
	float m_worldFromModelFeedbackGain;
	float m_errorUpDownBias;
	float m_alignWorldFromModelGain;
	float m_hipOrientationGain;
	float m_maxKneeAngleDifference;
	float m_ankleOrientationGain;
};
struct hkbFootIkControlData
{
	hkbFootIkGains m_gains;
	float m_enabled[8];
};
class hkbBindable : public hkReferencedObject
{
public:
	hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
	hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;
	hkBool m_areBindablesCached;
	hkBool m_hasEnableChanged;
};
class hkbNode : public hkbBindable
{
public:
	enum CloneState {};
	unsigned __int64 m_userData;
	hkStringPtr m_name;
	unsigned short m_id;
	hkEnum<hkbNode::CloneState,signed char> m_cloneState;
	hkEnum<hkbNodeType,unsigned char> m_type;
	hkbNodeInfo* m_nodeInfo;
};
class hkbModifier : public hkbNode
{
public:
	hkBool m_enable;
	hkBool m_padModifier[3];
};
class hkbFootIkControlsModifier : public hkbModifier
{
public:
	struct Leg;
	struct Leg
	{
		hkVector4f m_groundPosition;
		hkbEventProperty m_ungroundedEvent;
		float m_verticalError;
		hkBool m_hitSomething;
		hkBool m_isPlantedMS;
		hkBool m_enabled;
	};
	unsigned char pad_0058[0x8];
	hkbFootIkControlData m_controlData;
	hkArray<hkbFootIkControlsModifier::Leg,hkContainerHeapAllocator> m_legs;
	hkVector4f m_errorOutTranslation;
	hkQuaternionf m_alignWithGroundRotation;
};
class hkbEventPayload : public hkReferencedObject
{
public:
};
void* hkl_legSdd(hkbFootIkControlsModifier::Leg* leg, unsigned int flags)
{
    hkbEventBase* ev = &leg->m_ungroundedEvent;
    hkbEventPayload* payload = ev->m_payload;
    if (payload)
    {
        payload->removeReference();
    }
    ev->m_payload = 0;
    if (flags & 1)
    {
        if (leg)
        {
            hkMemoryRouter::getInstance().heap().blockFree(leg, 0x30);
        }
    }
    return leg;
}
}   // namespace f4m_141de3d10

// @f4 0x141de3dd0
namespace f4m_141de3dd0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de3dd0() {
}
}   // namespace f4m_141de3dd0

// @f4 0x141de3de0
namespace f4m_141de3de0 {
void FUN_1416553d0(void* object);

void FUN_141de3de0(void* object)
{
    if (object != 0)
        FUN_1416553d0(object);
}
}   // namespace f4m_141de3de0

// @f4 0x141de3e00
namespace f4m_141de3e00 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de3e00(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de3e00

// @f4 0x141de3e10
namespace f4m_141de3e10 {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hknpConvexPolytopeShape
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

    hknpConvexPolytopeShape(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x141de3e10
void* getVtablehknpConvexPolytopeShape()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hknpConvexPolytopeShape u(flag);
    return u.m_vtable;
}
}   // namespace f4m_141de3e10

// @f4 0x141de3e60
namespace f4m_141de3e60 {
// Empty stub: returns immediately without touching any state.
void FUN_141de3e60() {
}
}   // namespace f4m_141de3e60

// @f4 0x141de3e70
namespace f4m_141de3e70 {
// src: PC_PDB_2019 0x141de3e70

struct hkRefObj_141de3e70 {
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

struct hkbClipTrigger_141de3e70 {
    uint8_t unk00[0x58];
    hkRefObj_141de3e70* m_pntr;
};

void target_141de3e70(hkbClipTrigger_141de3e70* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_141de3e70

// @f4 0x141de3ee0
namespace f4m_141de3ee0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de3ee0() {
}
}   // namespace f4m_141de3ee0

// @f4 0x141de3ef0
namespace f4m_141de3ef0 {
void FUN_141edc6e0(void* object);

void FUN_141de3ef0(void* object)
{
    if (object != 0)
        FUN_141edc6e0(object);
}
}   // namespace f4m_141de3ef0

// @f4 0x141de3f10
namespace f4m_141de3f10 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de3f10(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de3f10

// @f4 0x141de3f20
namespace f4m_141de3f20 {
// src: PC_PDB_2019 0x141de3f20

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbFootIkModifier
{
public:
    hkbFootIkModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xe0];
};

void* getVtablehkbFootIkModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbFootIkModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141de3f20

// @f4 0x141de3f50
namespace f4m_141de3f50 {
// src: PC_PDB_2019 0x141de3f50

struct hkRefObj_141de3f50 {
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

struct hkbClipTrigger_141de3f50 {
    uint8_t unk00[0x58];
    hkRefObj_141de3f50* m_pntr;
};

void target_141de3f50(hkbClipTrigger_141de3f50* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_141de3f50

// @f4 0x141de3fe0
namespace f4m_141de3fe0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141de3fe0(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x90));
  }
  return;
}
}   // namespace f4m_141de3fe0
