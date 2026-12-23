// src/f4staging/f4blk_141a90000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141a903b0
namespace f4m_141a903b0 {
struct Allocator_141a903b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* FUN_141a903b0(Allocator_141a903b0* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace f4m_141a903b0

// @f4 0x141a90400
namespace f4m_141a90400 {
struct Item16_141a90400
{
    uint8_t unk00[0x10];
};

void FUN_141a9e430(Item16_141a90400* item);

void FUN_141a90400(Item16_141a90400* items, int count)
{
    if (count <= 0)
        return;

    uint64_t remaining = (uint32_t)count;
    Item16_141a90400* current = items;
    do
    {
        if (current != 0)
            FUN_141a9e430(current);
        current = (Item16_141a90400*)((uint8_t*)current + 0x10);
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_141a90400

// @f4 0x141a90450
namespace f4m_141a90450 {
void FUN_1414b01c0(void* entry);

struct Entry_141a90450 {
    char unk00[0x10];
};

struct Table_141a90450 {
    uint64_t unk00;
    Entry_141a90450 entries[1];
};

void FUN_141a90450(Table_141a90450* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        FUN_1414b01c0(&table->entries[index]);
    }
}
}   // namespace f4m_141a90450

// @f4 0x141a904d0
namespace f4m_141a904d0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a904d0)

struct hkMemoryAllocator_141a904d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a904d0 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_141a904d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141a904d0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a904d0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a904d0<Elem_141a904d0>;
}   // namespace f4m_141a904d0

// @f4 0x141a90530
namespace f4m_141a90530 {
// src: PC_PDB_2019 0x141a90530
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

namespace hkMonitorStreamStringMap
{
	struct StringMap
	{
	public:
		char m_head[8];
		hkStringPtr m_member;

		~StringMap() {}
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

// src: PC_PDB_2019 0x141a90530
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

template hkArray<hkMonitorStreamStringMap::StringMap, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141a90530

// @f4 0x141a90600
namespace f4m_141a90600 {
// src: PC_PDB_2019 0x141a90600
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

struct Elem_141a90600
{
public:
	char m_head[8];
	hkStringPtr m_member;

	~Elem_141a90600() {}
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

// src: PC_PDB_2019 0x141a90600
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

template hkArray<Elem_141a90600, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141a90600

// @f4 0x141a90690
namespace f4m_141a90690 {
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

void FUN_141a90690(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a90690

// @f4 0x141a906c0
namespace f4m_141a906c0 {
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

void FUN_141a906c0(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141a906c0

// @f4 0x141a90700
namespace f4m_141a90700 {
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

void FUN_141a90700(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a90700

// @f4 0x141a90750
namespace f4m_141a90750 {
struct hkMemoryAllocator_141a90750 {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char DAT_14382a4d0[];
}

struct hkArray_141a90750 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray_141a90750& operator=(const hkArray_141a90750& a);
};

// src: PC_PDB_2019 0x141a90750
hkArray_141a90750& hkArray_141a90750::operator=(const hkArray_141a90750& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator_141a90750*)DAT_14382a4d0)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator_141a90750*)DAT_14382a4d0)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141a90750

// @f4 0x141a90810
namespace f4m_141a90810 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int DAT_145b02960;
void FUN_1414b01c0(void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* FUN_141a90810(Object* apArg1, int apArg2)
{
    FUN_1414b01c0(&apArg1->m8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            TlsGetValue(DAT_145b02960)->m58->vf2(apArg1, 0x10);
        }
    }
    return apArg1;
}
}   // namespace f4m_141a90810

// @f4 0x141a90860
namespace f4m_141a90860 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141a902c0(void* self);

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

hkObj* target_141a90860(hkObj* self, uint32_t flags) {
    FUN_141a902c0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a90860

// @f4 0x141a908c0
namespace f4m_141a908c0 {
// src: PC_PDB_2019 0x141a908c0

struct hkMemoryAllocator_141a908c0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141a908c0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141a908c0(hkArrayBase_141a908c0* self, hkMemoryAllocator_141a908c0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141a908c0

// @f4 0x141a90910
namespace f4m_141a90910 {
// src: PC_PDB_2019 0x141a90910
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

namespace hkMonitorStreamStringMap
{
	struct StringMap
	{
	public:
		char m_head[8];
		hkStringPtr m_name;
		};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141a90910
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

template class hkArrayBase<hkMonitorStreamStringMap::StringMap>;
}   // namespace f4m_141a90910

// @f4 0x141a909a0
namespace f4m_141a909a0 {
struct Item16_141a90400;

struct Object_141a909a0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct EntryArray_141a909a0
{
    Object_141a909a0* data;
    int32_t size;
    uint32_t flags;
};

void FUN_1414d7200(void* lock, EntryArray_141a909a0* array, uint32_t count);
void FUN_141a9e430(Item16_141a90400*);

Object_141a909a0* FUN_141a909a0(EntryArray_141a909a0* array, void* lock)
{
    uint32_t limit = array->flags & 0x3fffffff;
    if (array->size == (int32_t)limit)
        FUN_1414d7200(lock, array, 0x10);

    Object_141a909a0* entry = array->data + array->size;
    if (entry != 0)
        FUN_141a9e430((Item16_141a90400*)entry);

    return array->data + array->size++;
}
}   // namespace f4m_141a909a0

// @f4 0x141a90a10
namespace f4m_141a90a10 {
// Reference-counted string used by the Havok visualization code.
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_string;
};

// One entry of the monitor stream string map: a key and its display string.
struct hkMonitorStreamStringMap
{
    struct StringMap
    {
        const char* m_name;
        hkStringPtr m_value;
    };
};

// Fixed-capacity array: element pointer, live count and capacity/flags word.
template <typename T>
class hkArrayBase
{
public:
    void clear();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys the live elements from the last one down to the first, then marks the array empty.
// src: PC_PDB_2019 0x141a90a10
template <typename T>
void hkArrayBase<T>::clear()
{
    T* elements = m_data;
    for (int i = m_size - 1; i >= 0; --i)
    {
        elements[i].~T();
    }
    m_size = 0;
}

template void hkArrayBase<hkMonitorStreamStringMap::StringMap>::clear();
}   // namespace f4m_141a90a10

// @f4 0x141a90a70
namespace f4m_141a90a70 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a90a70)

struct hkMemoryAllocator_141a90a70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a90a70 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_141a90a70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141a90a70() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a90a70*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a90a70<Elem_141a90a70>;
}   // namespace f4m_141a90a70

// @f4 0x141a90ad0
namespace f4m_141a90ad0 {
// src: PC_PDB_2019 0x141a90ad0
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

class Elem_141a90ad0
{
public:
	char m_head[8];
	hkStringPtr m_member;

	~Elem_141a90ad0() {}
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

// src: PC_PDB_2019 0x141a90ad0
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

template hkArray<Elem_141a90ad0, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141a90ad0

// @f4 0x141a90b90
namespace f4m_141a90b90 {
// src: PC_PDB_2019 0x141a90b90

struct hkMemoryAllocator_141a90b90 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141a90b90 {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase_141a90b90* target_141a90b90(hkArrayBase_141a90b90* self, hkMemoryAllocator_141a90b90& alloc, const hkArrayBase_141a90b90& other) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < other.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = other.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = other.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = other.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace f4m_141a90b90

// @f4 0x141a90c50
namespace f4m_141a90c50 {
struct EntryArray_141a909a0;
struct Item16_141a90400;

struct Object_141a90c50
{
    uint64_t unk00;
    uint64_t unk08;
};

struct EntryArray_141a90c50
{
    Object_141a90c50* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t DAT_14382a4d0;
void FUN_1414d7200(void*,EntryArray_141a909a0*,uint32_t);
void FUN_141a9e430(Item16_141a90400*);

Object_141a90c50* FUN_141a90c50(EntryArray_141a90c50* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (EntryArray_141a909a0*)array, 0x10);

    Object_141a90c50* entry = array->data + array->size;
    if (entry != 0)
        FUN_141a9e430((Item16_141a90400*)entry);

    return array->data + array->size++;
}
}   // namespace f4m_141a90c50

// @f4 0x141a90ce0
namespace f4m_141a90ce0 {
extern unsigned int DAT_145b0bc04;
unsigned int FUN_141a90ce0()
{
    return DAT_145b0bc04;
}
}   // namespace f4m_141a90ce0

// @f4 0x141a90cf0
namespace f4m_141a90cf0 {
// src: PC_PDB_2019 0x141a90cf0

extern "C" { extern unsigned char DAT_142e02b58; }

class hkOArchive : public hkReferencedObject
{
public:
    hkOArchive(hkStreamWriter* writer, hkBool byteswap = false);
    hkStreamWriter* m_writer;
    hkBool m_byteSwap;
};

class hkBufferedStreamWriter : public hkStreamWriter
{
public:
    hkBufferedStreamWriter(hkStreamWriter* stream, int bufSize);
    virtual hkBool isOk() const;
    virtual int write(const void* buf, int nbytes);
};

// Writer interface view: isOk is the tenth virtual function in the game's stream-writer layout.
class LocalWriter : public hkReferencedObject
{
public:
    virtual void v04() {}
    virtual void v05() {}
    virtual void v06() {}
    virtual void v07() {}
    virtual void v08() {}
    virtual void v09() {}
    virtual hkBool isOk() const;
};

class hkDisplaySerializeOStream : public hkOArchive
{
public:
    hkDisplaySerializeOStream(hkStreamWriter* writer) throw();
};

hkDisplaySerializeOStream::hkDisplaySerializeOStream(hkStreamWriter* writer) throw()
  : hkOArchive(0)
{
    *(void**)this = &DAT_142e02b58;
    if (((LocalWriter*)writer)->isOk())
    {
        writer->addReference();
        hkStreamWriter* prev = m_writer;
        if (prev) prev->removeReference();
    }
    else
    {
        void* mem = hkMemoryRouter::getInstance().heap().blockAlloc(0x30);
        hkStreamWriter* wrapped = mem ? (hkStreamWriter*)new (mem) hkBufferedStreamWriter(writer, 0x2000) : 0;
        writer = wrapped;
        hkStreamWriter* prev = m_writer;
        if (prev && prev != writer) prev->removeReference();
    }
    m_writer = writer;
}
}   // namespace f4m_141a90cf0

// @f4 0x141a90e20
namespace f4m_141a90e20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e02b58[];
void FUN_1417c57e0(void*, void*, int);

void* FUN_141a90e20(Object* apArg1, void* apArg2)
{
    FUN_1417c57e0(apArg1, apArg2, 0);
    apArg1->m0 = DAT_142e02b58;
    return apArg1;
}
}   // namespace f4m_141a90e20

// @f4 0x141a90e50
namespace f4m_141a90e50 {
void FUN_1417c5c00(void*, void*, int);

void FUN_141a90e50(void* apArg1, void* apArg2)
{
    FUN_1417c5c00(apArg1, apArg2, 3);
}
}   // namespace f4m_141a90e50

// @f4 0x141a90e70
namespace f4m_141a90e70 {
class hkMatrix3f;
class hkRotationf;
class hkQuaternionf;
class hkVector4f;
class hkTransformf;

class hkVector4f {
public:
    __m128 m_quad;
};

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f {
public:
    void renormalize();
};

class hkQuaternionf {
public:
    hkVector4f m_vec;
    void set(hkRotationf const& r);
};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

extern "C" void FUN_1417c5c00(void* archive, const void* data, int numElements);

class hkOArchive {};

class hkDisplaySerializeOStream : public hkOArchive {
public:
    // src: PC_PDB_2019 0x141a90e70
    void writeTransform(hkTransformf const& t);
};

void hkDisplaySerializeOStream::writeTransform(hkTransformf const& t)
{
    hkVector4f position = t.m_translation;
    hkRotationf rotation = t.m_rotation;
    rotation.renormalize();
    hkQuaternionf orientation;
    orientation.set(rotation);
    FUN_1417c5c00(this, &position, 3);
    FUN_1417c5c00(this, &orientation, 4);
}
}   // namespace f4m_141a90e70

// @f4 0x141a90ef0
namespace f4m_141a90ef0 {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
};

void FUN_1417c59e0(void*, int);

void FUN_141a90ef0(void* apArg1, Object* apArg2)
{
    FUN_1417c59e0(apArg1, apArg2->m0);
    FUN_1417c59e0(apArg1, apArg2->m4);
    FUN_1417c59e0(apArg1, apArg2->m8);
}
}   // namespace f4m_141a90ef0

// @f4 0x141a90f30
namespace f4m_141a90f30 {
struct Element_141a90f30 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Source_141a90f30 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x10];
    Element_141a90f30* elements;
    int count;
};

void FUN_141a90fb0(void* dest, void* source);
void FUN_1417c59e0(void* dest, uint32_t count);
void FUN_141a90ef0(void* dest, Element_141a90f30* element);

void FUN_141a90f30(void* dest, Source_141a90f30* source)
{
    FUN_141a90fb0(dest, &source->unk10);
    int count = source->count;
    FUN_1417c59e0(dest, count);
    for (int i = 0; i < count; i++)
        FUN_141a90ef0(dest, &source->elements[i]);
}
}   // namespace f4m_141a90f30

// @f4 0x141a90fb0
namespace f4m_141a90fb0 {
class hkVector4f { public: float v[4]; };

template <class T> class hkArrayBase
{
public:
	int getSize() const { return m_size; }
	const T& operator[](int i) const { return m_data[i]; }
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkDisplaySerializeOStream
{
public:
	void FUN_1417c59e0(int i);
	void writeQuadVector4(const hkVector4f& v);
	void writeVectorArray(const hkArrayBase<hkVector4f>& v);
};

// src: PC_PDB_2019 0x141a90fb0
void hkDisplaySerializeOStream::writeVectorArray(const hkArrayBase<hkVector4f>& v)
{
	const int size = v.getSize();
	FUN_1417c59e0(size);
	for (int i = 0; i < size; ++i)
		writeQuadVector4(v[i]);
}
}   // namespace f4m_141a90fb0
