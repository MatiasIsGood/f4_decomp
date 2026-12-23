// src/f4staging/f4blk_141de0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141de2070
namespace f4m_141de2070 {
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

void FUN_141de2070(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de2070

// @f4 0x141de20b0
namespace f4m_141de20b0 {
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

void FUN_141de20b0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de20b0

// @f4 0x141de2100
namespace f4m_141de2100 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1414b01c0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141de2100(void* self, uint32_t flags) {
    FUN_1414b01c0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de2100

// @f4 0x141de2150
namespace f4m_141de2150 {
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

extern void FUN_141de1fa0(hkReferencedObject* self);

void* FUN_141de2150(hkReferencedObject* self, unsigned int flags)
{
    FUN_141de1fa0(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141de2150

// @f4 0x141de21b0
namespace f4m_141de21b0 {
// src: PC_PDB_2019 0x141de21b0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void destroy();
};

class hkbExpressionData
{
public:
	hkStringPtr m_name;
	char m_pad[16];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141de21b0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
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

template class hkArrayBase<hkbExpressionData>;
}   // namespace f4m_141de21b0

// @f4 0x141de2240
namespace f4m_141de2240 {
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
    // src: PC_PDB_2019 0x141de2240
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkbExpressionData
{
    hkStringPtr m_name;
    uint64_t unk08;
    uint64_t unk10;
};


template void hkArrayBase<hkbExpressionData>::clear();
}   // namespace f4m_141de2240

// @f4 0x141de2290
namespace f4m_141de2290 {
// src: PC_PDB_2019 0x141de2290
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

class Elem_141de2290
{
public:
	hkStringPtr m_member;
	char m_tail[16];

	~Elem_141de2290() {}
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

// src: PC_PDB_2019 0x141de2290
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

template hkArray<Elem_141de2290, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141de2290

// @f4 0x141de2330
namespace f4m_141de2330 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4faf0;

void FUN_141de2330(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4faf0;
    }
}
}   // namespace f4m_141de2330

// @f4 0x141de2350
namespace f4m_141de2350 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de2350(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de2350

// @f4 0x141de2360
namespace f4m_141de2360 {
extern unsigned char DAT_142e4faf0[];

void* FUN_141de2360()
{
    return DAT_142e4faf0;
}
}   // namespace f4m_141de2360

// @f4 0x141de2370
namespace f4m_141de2370 {
// Empty stub: returns immediately without touching any state.
void FUN_141de2370() {
}
}   // namespace f4m_141de2370

// @f4 0x141de2380
namespace f4m_141de2380 {
struct Obj_141de2380
{
    void* FUN_141de2380();
};

void* Obj_141de2380::FUN_141de2380()
{
    return this;
}
}   // namespace f4m_141de2380

// @f4 0x141de2390
namespace f4m_141de2390 {
struct Obj_141de2390
{
    void* FUN_141de2390();
};

void* Obj_141de2390::FUN_141de2390()
{
    return this;
}
}   // namespace f4m_141de2390

// @f4 0x141de23a0
namespace f4m_141de23a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e4faf0[];

Object* FUN_141de23a0(Object* apArg1)
{
    apArg1->m0 = DAT_142e4faf0;
    return apArg1;
}
}   // namespace f4m_141de23a0

// @f4 0x141de23b0
namespace f4m_141de23b0 {
// src: PC_PDB_2019 0x141de23b0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;

namespace hkbEvaluateExpressionModifier
{
	class InternalExpressionData;
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141de23b0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141de23b0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141de23b0

// @f4 0x141de2420
namespace f4m_141de2420 {
class Object_141de0800;

class Allocator_141de2420 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_141de0800 DAT_14382a4d0;
extern char DAT_142c4a7c0;

struct HalfBuffer_141de2420 {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t field18;
    int32_t count;
};

void FUN_141de2420(HalfBuffer_141de2420* buffer)
{
    int32_t count = buffer->count;
    buffer->field18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        Allocator_141de2420* allocator = reinterpret_cast<Allocator_141de2420*>(&DAT_14382a4d0);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = reinterpret_cast<const void* const*>(&DAT_142c4a7c0);
}
}   // namespace f4m_141de2420

// @f4 0x141de2490
namespace f4m_141de2490 {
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

void FUN_141de2490(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de2490

// @f4 0x141de2580
namespace f4m_141de2580 {
// src: PC_PDB_2019 0x141de2580
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct StandIn_141de2580
{
	unsigned short m_value;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141de2580
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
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

template class hkArrayBase<StandIn_141de2580>;
}   // namespace f4m_141de2580

// @f4 0x141de25f0
namespace f4m_141de25f0 {
// src: PC_PDB_2019 0x141de25f0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;

namespace hkbEvaluateExpressionModifier
{
	class InternalExpressionData;
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141de25f0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141de25f0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141de25f0

// @f4 0x141de2670
namespace f4m_141de2670 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ed3430(void* apThis);

void FUN_141de2670(void* apThis)
{
	if (apThis)
		FUN_141ed3430(apThis);
}
}   // namespace f4m_141de2670

// @f4 0x141de2690
namespace f4m_141de2690 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de2690(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de2690

// @f4 0x141de26a0
namespace f4m_141de26a0 {
void FUN_141ed3430(void* buffer, uint32_t flags);

void* FUN_141de26a0()
{
    uint8_t buffer[0xF0];
    FUN_141ed3430(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141de26a0

// @f4 0x141de26e0
namespace f4m_141de26e0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ed3ab0(void* apThis);

void FUN_141de26e0(void* apThis)
{
	if (apThis)
		FUN_141ed3ab0(apThis);
}
}   // namespace f4m_141de26e0

// @f4 0x141de2700
namespace f4m_141de2700 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de2700(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de2700

// @f4 0x141de2710
namespace f4m_141de2710 {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hkbEventDrivenModifier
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

    hkbEventDrivenModifier(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x141de2710
void* FUN_141de2710()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbEventDrivenModifier u(flag);
    return u.m_vtable;
}
}   // namespace f4m_141de2710

// @f4 0x141de2750
namespace f4m_141de2750 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e502f0;

void FUN_141de2750(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e502f0;
    }
}
}   // namespace f4m_141de2750

// @f4 0x141de2770
namespace f4m_141de2770 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de2770(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de2770

// @f4 0x141de2780
namespace f4m_141de2780 {
extern unsigned char DAT_142e502f0[];

void* FUN_141de2780()
{
    return DAT_142e502f0;
}
}   // namespace f4m_141de2780

// @f4 0x141de2790
namespace f4m_141de2790 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e502f0[];

Object* FUN_141de2790(Object* apArg1)
{
    apArg1->m0 = DAT_142e502f0;
    return apArg1;
}
}   // namespace f4m_141de2790

// @f4 0x141de27a0
namespace f4m_141de27a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141de27a0(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de27a0

// @f4 0x141de27b0
namespace f4m_141de27b0 {
class hkbEventDrivenModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbEventDrivenModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de27b0

// @f4 0x141de27c0
namespace f4m_141de27c0 {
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

void FUN_141de27c0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de27c0

// @f4 0x141de2810
namespace f4m_141de2810 {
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

hkObj* target_141de2810(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de2810

// @f4 0x141de2880
namespace f4m_141de2880 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e50518;

void FUN_141de2880(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e50518;
    }
}
}   // namespace f4m_141de2880

// @f4 0x141de28a0
namespace f4m_141de28a0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de28a0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de28a0

// @f4 0x141de28b0
namespace f4m_141de28b0 {
extern unsigned char DAT_142e50518[];

void* FUN_141de28b0()
{
    return DAT_142e50518;
}
}   // namespace f4m_141de28b0

// @f4 0x141de28c0
namespace f4m_141de28c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e50518[];

Object* FUN_141de28c0(Object* apArg1)
{
    apArg1->m0 = DAT_142e50518;
    return apArg1;
}
}   // namespace f4m_141de28c0

// @f4 0x141de28d0
namespace f4m_141de28d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141de28d0(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de28d0

// @f4 0x141de28e0
namespace f4m_141de28e0 {
class hkpSpringDamperConstraintMotor {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkpSpringDamperConstraintMotor::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de28e0

// @f4 0x141de28f0
namespace f4m_141de28f0 {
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

void FUN_141de28f0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de28f0

// @f4 0x141de2940
namespace f4m_141de2940 {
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

hkObj* target_141de2940(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de2940

// @f4 0x141de29d0
namespace f4m_141de29d0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de29d0() {
}
}   // namespace f4m_141de29d0

// @f4 0x141de29e0
namespace f4m_141de29e0 {
// src: PC_PDB_2019 0x141de29e0

struct hkRefObj_141de29e0 {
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

struct hkbClipTrigger_141de29e0 {
    uint8_t unk00[0x10];
    hkRefObj_141de29e0* m_pntr;
};

void target_141de29e0(hkbClipTrigger_141de29e0* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_141de29e0

// @f4 0x141de2a50
namespace f4m_141de2a50 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e50ab0;

void FUN_141de2a50(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e50ab0;
    }
}
}   // namespace f4m_141de2a50

// @f4 0x141de2a70
namespace f4m_141de2a70 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de2a70(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de2a70

// @f4 0x141de2a80
namespace f4m_141de2a80 {
extern unsigned char DAT_142e50ab0[];

void* FUN_141de2a80()
{
    return DAT_142e50ab0;
}
}   // namespace f4m_141de2a80

// @f4 0x141de2a90
namespace f4m_141de2a90 {
void FUN_141ed4440(void* object);

void FUN_141de2a90(void* object)
{
    if (object != 0)
        FUN_141ed4440(object);
}
}   // namespace f4m_141de2a90

// @f4 0x141de2ab0
namespace f4m_141de2ab0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de2ab0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de2ab0

// @f4 0x141de2ac0
namespace f4m_141de2ac0 {
// src: REASONED 0x141de2ac0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbEventsFromRangeModifier
{
public:
    hkbEventsFromRangeModifier(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[120];
};

void* getDefaulthkbEventsFromRangeModifierName()
{
    hkbEventsFromRangeModifier data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}
}   // namespace f4m_141de2ac0

// @f4 0x141de2ae0
namespace f4m_141de2ae0 {
// src: PC_PDB_2019 0x141de2ae0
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

struct hkbEventRangeData
{
public:
	char m_pad0[0x10];
	hkReferencedObject* m_pData;
	char m_pad1[8];

	~hkbEventRangeData()
	{
		if (m_pData != 0)
			m_pData->removeReference();
		m_pData = 0;
	}
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141de2ae0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<hkbEventRangeData>(hkbEventRangeData* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_141de2ae0

// @f4 0x141de2bc0
namespace f4m_141de2bc0 {
// src: PC_PDB_2019 0x141de2bc0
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

struct Elem_141de2bc0
{
	char m_head[16];
	hkReferencedObject* m_ref;
	char m_tail[8];

	~Elem_141de2bc0()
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

// src: PC_PDB_2019 0x141de2bc0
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
template hkArray<Elem_141de2bc0, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141de2bc0

// @f4 0x141de2ca0
namespace f4m_141de2ca0 {
// src: PC_PDB_2019 0x141de2ca0

struct hkRefObj_141de2ca0 {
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

struct hkbClipTrigger_141de2ca0 {
    uint8_t unk00[0x10];
    hkRefObj_141de2ca0* m_pntr;
};

void target_141de2ca0(hkbClipTrigger_141de2ca0* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_141de2ca0

// @f4 0x141de2e20
namespace f4m_141de2e20 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141de2e20(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace f4m_141de2e20

// @f4 0x141de2e60
namespace f4m_141de2e60 {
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

void FUN_141de2e60(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de2e60

// @f4 0x141de2eb0
namespace f4m_141de2eb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct hkMemoryRouter {
    uint8_t pad[0x58];
    hkMemoryAllocator* m_heap;
};

struct hkReferencedObject {
    virtual ~hkReferencedObject() {}
    virtual void vfn1() {}
    virtual void vfn2() {}
    virtual void deleteThisAndControls() = 0;

    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;

    void removeReference() const {
        if (m_referenceCount != 0) {
            long prev;
            long next;
            do {
                prev = *reinterpret_cast<const long*>(&m_memSizeAndFlags);
                next = (prev & 0xFFFF0000) | ((prev - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(
                         reinterpret_cast<long*>(const_cast<uint16_t*>(&m_memSizeAndFlags)),
                         next,
                         prev) != prev);
            if ((next & 0xFFFF) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteThisAndControls();
            }
        }
    }
};

struct hkbEventProperty {
    int32_t m_id;
    hkReferencedObject* m_payload;

    ~hkbEventProperty() {
        if (m_payload) {
            m_payload->removeReference();
        }
        m_payload = nullptr;
    }
};

struct hkbEventRangeData {
    float m_upperBound;
    hkbEventProperty m_event;
    int8_t m_eventMode;

    static void operator delete(void* p) {
        if (p) {
            hkMemoryRouter* pRouter = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
            pRouter->m_heap->blockFree(p, sizeof(hkbEventRangeData));
        }
    }
};

void* FUN_141de2eb0(hkbEventRangeData* pThis, unsigned int flags) {
    pThis->~hkbEventRangeData();
    if (flags & 1) {
        hkbEventRangeData::operator delete(pThis);
    }
    return pThis;
}
}   // namespace f4m_141de2eb0

// @f4 0x141de2f50
namespace f4m_141de2f50 {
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

extern void FUN_141de2d10(hkReferencedObject* self);

void* FUN_141de2f50(hkReferencedObject* self, unsigned int flags)
{
    FUN_141de2d10(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141de2f50

// @f4 0x141de2fb0
namespace f4m_141de2fb0 {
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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x141de2fb0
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

template void hkArrayBase<hkbEventRangeData>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_141de2fb0
