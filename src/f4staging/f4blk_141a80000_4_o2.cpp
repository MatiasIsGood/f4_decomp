// src/f4staging/f4blk_141a80000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x141a84010
namespace f4m_141a84010 {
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

void FUN_141a84010(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141a84010

// @f4 0x141a84050
namespace f4m_141a84050 {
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

void FUN_141a84050(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141a84050

// @f4 0x141a84090
namespace f4m_141a84090 {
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

void FUN_141a84090(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141a84090

// @f4 0x141a840d0
namespace f4m_141a840d0 {
extern void* DAT_14382a4d0;

struct hkArray {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct DynStorage {
    hkArray m_nodes;
};

// src: PC_PDB_2019 0x141a840d0
// Scalar deleting destructor: empties the array, frees its storage through the global allocator's virtual slot 4
// when the storage is owned, then resets it. The flags argument is unused. Returns the object.
void* FUN_141a840d0(DynStorage* self, unsigned int flags) {
    unsigned int n = self->m_nodes.m_capacityAndFlags;
    self->m_nodes.m_size = 0;
    if ((int)n >= 0) {
        void* data = self->m_nodes.m_data;
        void** vt = (void**)DAT_14382a4d0;
        int count = (n & 0x3fffffff) * 4;
        ((void (__fastcall*)(void*, void*, int))vt[4])(&DAT_14382a4d0, data, count);
    }
    self->m_nodes.m_data = 0;
    self->m_nodes.m_capacityAndFlags = 0x80000000;
    return self;
}
}   // namespace f4m_141a840d0

// @f4 0x141a84120
namespace f4m_141a84120 {
// hkArray-style header: data pointer at +0, count at +8, capacity at +0xc.
// The high bit of the capacity marks an inline (fixed-capacity) buffer.
struct Element5
{
	unsigned char m_data[5];
};

// Allocator vtable exposed through the global allocator object.
struct AllocVtable
{
	void* pad00[4];
	void (*m_deallocate)(void* a_allocator, void* a_data, unsigned int a_size);
};

extern void* DAT_14382a4d0;

struct Storage_141a84120
{
	Element5* m_data;
	unsigned int m_count;
	unsigned int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141a84120
void* FUN_141a84120(Storage_141a84120* self, unsigned int a_flags)
{
	unsigned int cap = self->m_capacityAndFlags;
	self->m_count = 0;
	if (static_cast<int>(cap) >= 0)
	{
		Element5* data = self->m_data;
		unsigned int size = cap & 0x3fffffffU;
		size += size * 4;
		AllocVtable* vtable = *(AllocVtable**)&DAT_14382a4d0;
		vtable->m_deallocate(&DAT_14382a4d0, data, size);
	}
	self->m_data = 0;
	self->m_capacityAndFlags = 0x80000000U;
	return self;
}
}   // namespace f4m_141a84120

// @f4 0x141a84170
namespace f4m_141a84170 {
// Havok's memory allocator interface.
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int a_numBytes);
	virtual void blockFree(void* a_ptr, int a_numBytes);
	virtual void* bufAlloc(int& a_reqNumBytesInOut);
	virtual void bufFree(void* a_ptr, int a_numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator DAT_14382a4d0;

// Havok's dynamic array.
template <class T>
struct hkArray
{
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};

	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	void clearAndDeallocate()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
			hkMemoryAllocator* allocator = &DAT_14382a4d0;
			allocator->bufFree(m_data, (getCapacity() * 3) * 2);
		}
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}

	T* m_data;               // 00
	int m_size;              // 08
	int m_capacityAndFlags;  // 0C
};

// A 12-byte static-tree node.
struct Codec3Axis6_141a84170
{
	uint64_t unk00;
	uint32_t unk08;
};

// The dynamic storage of a static tree: a single node array.
struct DynamicStorage_141a84170
{
	hkArray<Codec3Axis6_141a84170> m_nodes;  // 00

	// src: PC_PDB_2019 0x141a84170
	void* FUN_141a84170(unsigned int a_flags);
};

void* DynamicStorage_141a84170::FUN_141a84170(unsigned int a_flags)
{
	m_nodes.clearAndDeallocate();
	return this;
}
}   // namespace f4m_141a84170

// @f4 0x141a841c0
namespace f4m_141a841c0 {
// src: PC_PDB_2019 0x141a841c0
struct AllocObj;
struct AllocVt {
  void* slots[4];
  void (*bufFree)(AllocObj* self, void* p, int n);
};
struct AllocObj { AllocVt* vt; };
extern AllocObj DAT_14382a4d0;
struct DynamicStorage {
  void* m_data;
  int m_size;
  int m_capAndFlags;
};
DynamicStorage* FUN_141a841c0(DynamicStorage* self)
{
  self->m_size = 0;
  if (self->m_capAndFlags >= 0)
    DAT_14382a4d0.vt->bufFree(&DAT_14382a4d0, self->m_data, (self->m_capAndFlags & 0x3fffffff) * 32);
  self->m_data = 0;
  self->m_capAndFlags = 0x80000000;
  return self;
}
}   // namespace f4m_141a841c0

// @f4 0x141a84210
namespace f4m_141a84210 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* DAT_14382a4d0[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141a84210(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141a84210

// @f4 0x141a84290
namespace f4m_141a84290 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* DAT_14382a4d0[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141a84290(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141a84290

// @f4 0x141a84310
namespace f4m_141a84310 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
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
    virtual void* vf2(Object*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_14382a4d0[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* FUN_141a84310(Object* apArg1, int apArg2)
{
    int value = apArg1->mc;
    apArg1->m8 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m0, (value & 0x3fffffff) + (value & 0x3fffffff) * 4);
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
    if ((apArg2 & 1) != 0)
    {
        Object3* result2 = (Object3*)TlsGetValue(DAT_145b02960);
        result2->m58->vf2(apArg1, 0x10);
    }
    return apArg1;
}
}   // namespace f4m_141a84310

// @f4 0x141a84390
namespace f4m_141a84390 {
class Allocator_141a84390 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint8_t DAT_14382a4d0;
extern DWORD DAT_145b02960;

struct FreeNode_141a84390 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsBlock_141a84390 {
    uint8_t unk00[0x58];
    FreeNode_141a84390* freeNode;
};

struct Object_141a84390 {
    void* data;
    uint32_t field08;
    int32_t count;
};

Object_141a84390* FUN_141a84390(Object_141a84390* buffer, int flags)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 6;
        Allocator_141a84390* allocator = reinterpret_cast<Allocator_141a84390*>(&DAT_14382a4d0);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);

    if (flags & 1)
    {
        TlsBlock_141a84390* tls = static_cast<TlsBlock_141a84390*>(TlsGetValue(DAT_145b02960));
        FreeNode_141a84390* node = tls->freeNode;
        node->unk10(buffer, 0x10);
    }

    return buffer;
}
}   // namespace f4m_141a84390

// @f4 0x141a84410
namespace f4m_141a84410 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    unsigned int m14; // +0x14
};

void FUN_1414b0100(void*);

void* FUN_141a84410(Object* apArg1)
{
    FUN_1414b0100(apArg1);
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m14 = 0x80000000;
    return apArg1;
}
}   // namespace f4m_141a84410
