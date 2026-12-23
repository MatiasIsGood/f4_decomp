// src/f4staging/f4blk_141a60000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <winsock2.h>
#include <windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141a60000
namespace f4m_141a60000 {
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

void FUN_141a60000(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        ThreadData_1400656d0* threadData = (ThreadData_1400656d0*)tls;
        Allocator_1400656d0* allocator = (Allocator_1400656d0*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace f4m_141a60000

// @f4 0x141a60040
namespace f4m_141a60040 {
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

void FUN_141a60040(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        ThreadData_1400656d0* threadData = (ThreadData_1400656d0*)tls;
        Allocator_1400656d0* allocator = (Allocator_1400656d0*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace f4m_141a60040

// @f4 0x141a60080
namespace f4m_141a60080 {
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

void FUN_141a60080(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        ThreadData_1400656d0* threadData = (ThreadData_1400656d0*)tls;
        Allocator_1400656d0* allocator = (Allocator_1400656d0*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace f4m_141a60080

// @f4 0x141a600c0
namespace f4m_141a600c0 {
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

ValueBuffer* FUN_141a600c0(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 32;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    return buffer;
}
}   // namespace f4m_141a600c0

// @f4 0x141a60110
namespace f4m_141a60110 {
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

ValueBuffer* FUN_141a60110(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    return buffer;
}
}   // namespace f4m_141a60110

// @f4 0x141a60160
namespace f4m_141a60160 {
// src: PC_PDB_2019 0x141a60160
// Releases the packed node array of a static-tree storage through the heap allocator and leaves the
// storage empty, then hands the object back to the caller that is deleting it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);                // +0x08
    virtual void blockFree(void* memory, int numBytes);    // +0x10
    virtual void* bufAlloc(int& reqSizeInOut);             // +0x18
    virtual void bufFree(void* memory, int numBytes);      // +0x20
};

struct hkContainerHeapAllocator
{
    // The allocator that serves containers out of the process heap.
    class Allocator : public hkMemoryAllocator
    {
    public:
        virtual void* blockAlloc(int numBytes);
        virtual void blockFree(void* memory, int numBytes);
        virtual void* bufAlloc(int& reqSizeInOut);
        virtual void bufFree(void* memory, int numBytes);
    };

    static hkMemoryAllocator& getAllocator();
};

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;   // the heap container allocator

inline hkMemoryAllocator& hkContainerHeapAllocator::getAllocator()
{
    return DAT_14382a4d0;
}

struct hkVector4f
{
    float m_quad[4];
};

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdStaticTree
{
    // One entry of the packed five-byte node array.
    struct DynamicStorage5Node
    {
        unsigned char m_bytes[5];
    };

    // The node array of a static tree: a count and a capacity word whose top bit forbids deallocation.
    struct DynamicStorage5
    {
        DynamicStorage5Node* m_data;   // 0x00
        int m_size;                    // 0x08
        int m_capacityAndFlags;        // 0x0c
    };

    template <typename Storage>
    class Tree : public Storage
    {
    public:
        // Empties the storage and gives its node array back to the heap allocator.
        void* clearAndDeallocate(unsigned int deleteFlags);

        hkAabb m_domain;   // 0x10
    };

    template <typename Storage>
    void* Tree<Storage>::clearAndDeallocate(unsigned int deleteFlags)
    {
        int capacityAndFlags = this->m_capacityAndFlags;
        this->m_size = 0;
        if ((capacityAndFlags & 0x80000000) == 0)
        {
            hkMemoryAllocator& alloc = hkContainerHeapAllocator::getAllocator();
            alloc.bufFree(this->m_data,
                          (capacityAndFlags & 0x3fffffff) * sizeof(DynamicStorage5Node));
        }
        this->m_data = 0;
        this->m_capacityAndFlags = (int)0x80000000;
        return this;
    }
}

template void* hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::clearAndDeallocate(unsigned int);
}   // namespace f4m_141a60160

// @f4 0x141a601b0
namespace f4m_141a601b0 {
class Allocator_141a601b0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_141a601b0 DAT_14382a4d0;

struct SmallBuffer_141a601b0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

SmallBuffer_141a601b0* FUN_141a601b0(SmallBuffer_141a601b0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 6;
        Allocator_141a601b0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    return buffer;
}
}   // namespace f4m_141a601b0

// @f4 0x141a60200
namespace f4m_141a60200 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void blockFree(void* p, int numBytes);  // 10
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);    // 20
};

struct hkMemoryRouter
{
	uint64_t unk00[11];
	hkMemoryAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long DAT_145b02960;
extern hkMemoryAllocator DAT_14382a4d0;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	~hkArray()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

namespace hkcdStaticTree
{
	struct Codec32 { uint8_t raw[0x20]; };

	struct DefaultTreeStorage32
	{
		static void operator delete(void* p, size_t nbytes)
		{
			hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
			router->heap->blockFree(p, static_cast<int>(nbytes));
		}

		DefaultTreeStorage32* FUN_141a60200(unsigned int flags);

		hkArray<Codec32, hkContainerHeapAllocator> m_nodes;  // 00
		uint8_t m_domain[0x20];                              // 10
	};

	// src: PC_PDB_2019 0x141a60200 (scalar deleting destructor)
	DefaultTreeStorage32* DefaultTreeStorage32::FUN_141a60200(unsigned int flags)
	{
		this->~DefaultTreeStorage32();
		if (flags & 1)
			operator delete(this, sizeof(DefaultTreeStorage32));
		return this;
	}
}
}   // namespace f4m_141a60200

// @f4 0x141a60280
namespace f4m_141a60280 {
// hkcdStaticTree::DefaultTreeStorage4::`scalar deleting destructor'  // src: PC_PDB_2019 0x141a60280

// hkContainerHeapAllocator::s_alloc: the fifth vtable entry frees a block.
struct AllocatorVTable
{
    void (*unknown00)();
    void (*unknown08)();
    void (*unknown10)();
    void (*unknown18)();
    void (*bufFree)(void* allocator, void* block, uint32_t byteCount);
};
struct HeapAllocator
{
    AllocatorVTable* vtable;
};
extern HeapAllocator DAT_14382a4d0;  // hkContainerHeapAllocator::s_alloc

// Havok memory-router allocator interface.
struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
    void (__fastcall* deallocate)(void* allocator, void* p, unsigned __int64 size);
};
struct Allocator
{
    AllocatorVtable* vtable;
};

extern unsigned DAT_145b02960;  // hkMemoryRouter::s_memoryRouter.m_slotID
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// hkcdStaticTree::DefaultTreeStorage4 // src: PDB 1.10.155
struct DefaultTreeStorage4
{
    void* m_data;             // 0x00
    int m_size;               // 0x08
    int m_capacityAndFlags;   // 0x0c
};

// Clears the node array, frees its storage, then frees the object itself when asked.
DefaultTreeStorage4* FUN_141a60280(DefaultTreeStorage4* self, unsigned int flags)
{
    int capacityAndFlags = self->m_capacityAndFlags;
    self->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        DAT_14382a4d0.vtable->bufFree(&DAT_14382a4d0, self->m_data,
            4 * (capacityAndFlags & 0x3fffffff));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = (int)0x80000000;

    if ((flags & 1) != 0)
    {
        Allocator** router = (Allocator**)TlsGetValue(DAT_145b02960);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, self, 48);
    }
    return self;
}
}   // namespace f4m_141a60280

// @f4 0x141a60300
namespace f4m_141a60300 {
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
    virtual void vf4(void*, int);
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
    virtual void vf2(Object*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_14382a4d0[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* FUN_141a60300(Object* apArg1, int apArg2)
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
        Object3* result2 = TlsGetValue(DAT_145b02960);
        result2->m58->vf2(apArg1, 0x30);
    }
    return apArg1;
}
}   // namespace f4m_141a60300

// @f4 0x141a60380
namespace f4m_141a60380 {
// src: RTTI
class Allocator;

class Allocator_141a60380 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;
extern uint32_t DAT_145b02960;

struct TlsHolder_141a60380 {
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
    void* unk58;
};

class TlsObject_141a60380 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* block, uint32_t size);
};

struct TripleBuffer_141a60380 {
    void* data;
    uint32_t field08;
    int32_t count;
};

TripleBuffer_141a60380* FUN_141a60380(TripleBuffer_141a60380* buffer, int freeFlag)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 6;
        Allocator_141a60380* allocator = reinterpret_cast<Allocator_141a60380*>(reinterpret_cast<uint32_t*>(&DAT_14382a4d0));
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);

    if (freeFlag & 1)
    {
        TlsHolder_141a60380* holder = static_cast<TlsHolder_141a60380*>(TlsGetValue((*reinterpret_cast<DWORD*>(&DAT_145b02960))));
        TlsObject_141a60380* object = static_cast<TlsObject_141a60380*>(holder->unk58);
        object->unk10(buffer, 0x30);
    }

    return buffer;
}
}   // namespace f4m_141a60380

// @f4 0x141a60400
namespace f4m_141a60400 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141a60400)

struct hkMemoryAllocator_141a60400 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141a60400 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141a60400 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141a60400& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141a60400<Elem_141a60400>;
}   // namespace f4m_141a60400

// @f4 0x141a60470
namespace f4m_141a60470 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a60470)

struct hkMemoryAllocator_141a60470 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a60470 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a60470 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a60470*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a60470<Elem_141a60470>;
}   // namespace f4m_141a60470

// @f4 0x141a604e0
namespace f4m_141a604e0 {
extern uint8_t DAT_142dfe5d8[];
extern void FUN_141997700(void);
extern void FUN_141a60cf0(uint64_t, uint64_t);

uint64_t * FUN_141a604e0(uint64_t *argument1,int64_t argument2)
{
  uint8_t buffer8 [8];

  FUN_141997700();
  argument1[8] = argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142dfe5d8);
  if (argument2 == -1) {
    FUN_141a60cf0((uint64_t)(argument1), (uint64_t)(buffer8));
  }
  return argument1;
}
}   // namespace f4m_141a604e0

// @f4 0x141a60530
namespace f4m_141a60530 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x10];
    void* m28; // +0x28
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dfe5d8[];
void FUN_141a60590(Object*);

void* FUN_141a60530(Object* apArg1)
{
    apArg1->m0 = DAT_142dfe5d8;
    FUN_141a60590(apArg1);
    apArg1->m28 = DAT_142c4a7c0;
    apArg1->m10 = DAT_142c4a7c0;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141a60530

// @f4 0x141a60570
namespace f4m_141a60570 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_141a60570(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = ((unsigned __int64)apArg1->m40 != -1);
    return apArg2;
}
}   // namespace f4m_141a60570

// @f4 0x141a60590
namespace f4m_141a60590 {
extern void* DAT_142c18308;

struct SocketHolder_141a60590 {
    uint8_t unk00[0x40];
    uint64_t socket;   
};

void FUN_141a60590(SocketHolder_141a60590* self)
{
    uint64_t s = self->socket;
    if (s != (uint64_t)-1) {
        ((void(__stdcall*)(void*))DAT_142c18308)((void*)s);
        self->socket = (uint64_t)-1;
    }
}
}   // namespace f4m_141a60590

// @f4 0x141a605c0
namespace f4m_141a605c0 {
class hkClass;

struct hkBool
{
    char m_bool;
};

class hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    uint32_t m_memSizeAndRefCount;
};

class hkSocket : public hkReferencedObject
{
public:
    virtual hkBool isOk() const = 0;
    virtual void close() = 0;
    virtual int read(void* buf, int nbytes) = 0;
    virtual int write(const void* buf, int nbytes) = 0;

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class hkBsdSocket : public hkSocket
{
public:
    virtual hkBool isOk() const;
    virtual void close();
    virtual int read(void* buf, int nbytes);
    virtual int write(const void* buf, int nbytes);

    SOCKET m_socket;
};

// A receive that would block reads nothing; any other failure closes the socket.
// src: PC_PDB_2019 0x141a605c0
int hkBsdSocket::read(void* buf, int nbytes)
{
    if (m_socket != INVALID_SOCKET)
    {
        int n = ::recv(m_socket, static_cast<char*>(buf), nbytes, 0);
        if (n < 1)
        {
            if (WSAGetLastError() != WSAEWOULDBLOCK)
            {
                close();
            }
            return 0;
        }
        return n;
    }
    return 0;
}
}   // namespace f4m_141a605c0

// @f4 0x141a60610
namespace f4m_141a60610 {
class hkClass;

struct hkBool
{
    char m_bool;
};

class hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    uint32_t m_memSizeAndRefCount;
};

class hkSocket : public hkReferencedObject
{
public:
    virtual hkBool isOk() const = 0;
    virtual void close() = 0;
    virtual int read(void* buf, int nbytes) = 0;
    virtual int write(const void* buf, int nbytes) = 0;

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class hkBsdSocket : public hkSocket
{
public:
    virtual hkBool isOk() const;
    virtual void close();
    virtual int read(void* buf, int nbytes);
    virtual int write(const void* buf, int nbytes);

    SOCKET m_socket;
};

// A send that would block writes nothing; any other failure closes the socket.
// src: PC_PDB_2019 0x141a60610
int hkBsdSocket::write(const void* buf, int nbytes)
{
    if (m_socket != INVALID_SOCKET)
    {
        int n = ::send(m_socket, static_cast<const char*>(buf), nbytes, 0);
        if (n < 1)
        {
            if (WSAGetLastError() != WSAEWOULDBLOCK)
            {
                close();
            }
            return 0;
        }
        return n;
    }
    return 0;
}
}   // namespace f4m_141a60610

// @f4 0x141a60660
namespace f4m_141a60660 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    signed char m0;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    int m0;
};

struct Object4
{
    uint8_t pad0[0x12];
    short m12;
    uint8_t pad14[0x4];
    Object5* m18;
};

struct Object5
{
    void* m0;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    uint8_t pad8[0x38];
    unsigned long long m40;
};

struct Object7
{
    int m0;
};

struct SockAddrIn
{
    unsigned short sin_family;
    unsigned short sin_port;
    unsigned int sin_addr;
    unsigned int sin_zero0;
    unsigned int sin_zero1;
};

extern "C" void FUN_1416550c0(void*, int, int);
void FUN_1416550a0(void*, void*, int);
extern "C" Object7* FUN_141a60cf0(void*, void*);
Object2* FUN_141a60f00(void*, int);

extern "C" __declspec(dllimport) unsigned short __stdcall htons(unsigned short);
extern "C" __declspec(dllimport) unsigned int __stdcall inet_addr(const char*);
extern "C" __declspec(dllimport) Object4* __stdcall gethostbyname(const char*);
extern "C" __declspec(dllimport) int __stdcall connect(unsigned long long, void*, int);
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();

void* FUN_141a60660(Object6* self, Object3* ret, Object* servername, int portNumber)
{
    SockAddrIn server;
    char scratch;
    Object7* cr;
    Object2* rr;
    Object4* host;
    Object5* hp;
    unsigned short port;
    signed char first;
    int cres;
    int cerr;

    FUN_1416550c0(&server, 0, 0 + 0x10);
    server.sin_family = 2;
    port = htons((unsigned short)portNumber);
    first = servername->m0;
    (&server.sin_port)[0] = port;
    rr = FUN_141a60f00(&scratch, first);
    if (rr->m0 != 0)
    {
        server.sin_addr = inet_addr((const char*)servername);
    }
    else
    {
        host = gethostbyname((const char*)servername);
        if (host == 0)
        {
            goto tail_p2;
        }
        hp = host->m18;
        FUN_1416550a0(&server.sin_addr, hp->m0, host->m12);
    }
    if (self->m40 != ~(unsigned long long)0)
    {
        goto doconnect;
    }
    cr = (Object7*)FUN_141a60cf0(self, &scratch);
    if (cr->m0 != 0)
    {
        ret->m0 = 1;
        return ret;
    }
doconnect:
    cres = connect(self->m40, &server, 0x10);
    if (cres < 0)
    {
        cerr = WSAGetLastError();
        if (cerr == 0x2733)
        {
            ret->m0 = 0;
            return ret;
        }
        self->vf5();
        tail_p2:
        ret->m0 = 1;
    return ret;
}
    (*(decltype(ret->m0)*)((char*)ret + 0x0)) = 0;
    return ret;
}
}   // namespace f4m_141a60660

// @f4 0x141a60760
namespace f4m_141a60760 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

struct Object2
{
    int m0; // +0x0
};

extern "C" __declspec(dllimport) int __stdcall WSAAsyncSelect(void*, void*, int, int);

void* FUN_141a60760(Object* apArg1, Object2* apArg2, void* apArg3, int apArg4, int apArg5)
{
    if ((WSAAsyncSelect(apArg1->m40, apArg3, apArg4, ((apArg5 & 0xc) * 4) | (apArg5 & 3))) != 0)
    {
        apArg2->m0 = 1;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_141a60760

// @f4 0x141a607c0
namespace f4m_141a607c0 {
class hkSocket {
public:
    virtual ~hkSocket();
    char m_pad[56];
};

class hkBsdSocket : public hkSocket {
public:
    unsigned __int64 m_socket;

    virtual bool canRead();
};

// src: PC_PDB_2019 0x141a607c0
bool hkBsdSocket::canRead()
{
    if (m_socket != (unsigned __int64)-1) {
        fd_set readFds;
        FD_ZERO(&readFds);
        FD_SET(m_socket, &readFds);

        timeval t;
        t.tv_sec = 0;
        t.tv_usec = 0;

        return select((int)(m_socket + 1), &readFds, NULL, NULL, &t) > 0;
    }

    return false;
}
}   // namespace f4m_141a607c0

// @f4 0x141a60c40
namespace f4m_141a60c40 {
extern void* DAT_143839298;
extern void* DAT_142c183a8;
extern void* DAT_142c18340;

struct SocketInfo_141a60c40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t socket28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t socket40;
};

void FUN_141a60c40(SocketInfo_141a60c40* info, void* arg, uint32_t* outPort)
{
    ((void (*)(void*))DAT_143839298)(arg);

    struct sockaddr_in addr;
    int addrLen = 16;
    if (((int (*)(uint64_t, struct sockaddr*, int*))DAT_142c183a8)(info->socket40, (struct sockaddr*)&addr, &addrLen) != -1)
    {
        uint16_t port = ((uint16_t (*)(uint16_t))DAT_142c18340)(*(uint16_t*)((char*)&addr + 2));
        *outPort = port;
    }
}
}   // namespace f4m_141a60c40

// @f4 0x141a60ca0
namespace f4m_141a60ca0 {
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult { hkResultEnum m_enum; hkResult() : m_enum(HK_SUCCESS) {} hkResult(hkResultEnum e) : m_enum(e) {} };
struct hkBool { char m_bool; operator bool() const { return m_bool != 0; } };
struct hkSocket { char pad[64]; };
extern "C" __declspec(dllimport) int __stdcall ioctlsocket(unsigned __int64 s, long cmd, unsigned long* argp);

struct hkBsdSocket : hkSocket {
    unsigned __int64 m_socket;
    hkResult setBlocking(hkBool blocking);
};

// src: PC_PDB_2019 0x141a60ca0
hkResult hkBsdSocket::setBlocking(hkBool blocking)
{
    unsigned long iMode = blocking ? 0 : 1;
    int r = ioctlsocket(m_socket, (long)0x8004667e, &iMode);
    return r != 0 ? HK_FAILURE : HK_SUCCESS;
}
}   // namespace f4m_141a60ca0

// @f4 0x141a60cf0
namespace f4m_141a60cf0 {
// src: PC_PDB_2019 0x141a60cf0
class hkSocket {
public:
    virtual ~hkSocket();
    char m_pad[56];
};

class hkBsdSocket : public hkSocket {
public:
    unsigned __int64 m_socket;
protected:
    hkResult createSocket();
};

hkResult hkBsdSocket::createSocket()
{
    void** vt = *(void***)this;
    ((void (__fastcall*)(void*))vt[5])(this);

    OSVERSIONINFOEXW osvi = { sizeof(OSVERSIONINFOEXW), 0, 0, 0, 0, {0}, 0, 0, 0, 0, 0 };

    DWORDLONG mask = 0;
    mask = VerSetConditionMask(mask, VER_MAJORVERSION, VER_GREATER_EQUAL);
    mask = VerSetConditionMask(mask, VER_MINORVERSION, VER_GREATER_EQUAL);
    mask = VerSetConditionMask(mask, VER_SERVICEPACKMAJOR, VER_GREATER_EQUAL);
    osvi.dwMajorVersion = 6;
    osvi.dwMinorVersion = 1;
    osvi.wServicePackMajor = 1;

    bool modern = VerifyVersionInfoW(&osvi,
        VER_MAJORVERSION | VER_MINORVERSION | VER_SERVICEPACKMAJOR, mask);

    DWORD flags = modern ? WSA_FLAG_NO_HANDLE_INHERIT : 0;
    SOCKET s = WSASocketW(AF_INET, SOCK_STREAM, 0, NULL, 0, flags);
    m_socket = (unsigned __int64)s;

    hkResult r;
    if (s == INVALID_SOCKET) { r = HK_FAILURE; }
    else { if (!modern) SetHandleInformation((HANDLE)s, HANDLE_FLAG_INHERIT, 0); r = HK_SUCCESS; }
    return r;
}
}   // namespace f4m_141a60cf0

// @f4 0x141a60e20
namespace f4m_141a60e20 {
extern "C" {
__declspec(dllimport) int WSAStartup(unsigned short version, void* data);
extern unsigned char DAT_145b0abd0;
extern const char DAT_142dfe648[];
extern const char DAT_142dfe670[];
void FUN_1416de070(void* stream, char* buffer, unsigned int capacity);
void FUN_14174d030(void* stream, const char* text);
int FUN_1416de030(unsigned int code, char* buffer, const char* file, int line);
void FUN_1416de130(void* stream);
}

void hkBsdNetworkInit()  // src: PC_PDB_2019 0x141a60e20
{
    unsigned char stream[32];
    char assertBuffer[512];
    unsigned char startupData[408];

    if (DAT_145b0abd0 == 0)
    {
        if (WSAStartup(0x202, startupData) == -1)
        {
            FUN_1416de070(stream, assertBuffer, 512);
            FUN_14174d030(stream, DAT_142dfe648);
            if (FUN_1416de030(0x321825f8, assertBuffer, DAT_142dfe670, 0x53) != 0)
                __debugbreak();
            FUN_1416de130(stream);
        }
        DAT_145b0abd0 = 1;
    }
}
}   // namespace f4m_141a60e20

// @f4 0x141a60eb0
namespace f4m_141a60eb0 {
void FUN_141a60eb0()
{
}
}   // namespace f4m_141a60eb0

// @f4 0x141a60ec0
namespace f4m_141a60ec0 {
extern void* DAT_142c18350;

void FUN_14175bb70(void* object, const char* hostname);

void FUN_141a60ec0(void* object)
{
    char hostname[0x100];
    typedef int (*GethostnameFn_141a60ec0)(char*, int);
    ((GethostnameFn_141a60ec0)DAT_142c18350)(hostname, 0x100);
    FUN_14175bb70(object, hostname);
}
}   // namespace f4m_141a60ec0

// @f4 0x141a60f00
namespace f4m_141a60f00 {
struct CharClass_141a60f00 {
    bool isDigit;
};

CharClass_141a60f00* FUN_141a60f00(CharClass_141a60f00* self, uint32_t ch)
{
    self->isDigit = (uint32_t)(ch - 0x30) <= 9;
    return self;
}
}   // namespace f4m_141a60f00

// @f4 0x141a60f10
namespace f4m_141a60f10 {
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

void FUN_141a60f10(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a60f10

// @f4 0x141a60f60
namespace f4m_141a60f60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141a60530(void* self);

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

hkObj* target_141a60f60(hkObj* self, uint32_t flags) {
    FUN_141a60530(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a60f60

// @f4 0x141a60fc0
namespace f4m_141a60fc0 {
struct OSVERSIONINFOEXW {
    uint32_t dwOSVersionInfoSize;
    uint32_t dwMajorVersion;
    uint32_t dwMinorVersion;
    uint32_t dwBuildNumber;
    uint32_t dwPlatformId;
    uint16_t szCSDVersion[128];
    uint16_t wServicePackMajor;
    uint16_t wServicePackMinor;
    uint16_t wSuiteMask;
    uint8_t wProductType;
    uint8_t wReserved;
};

extern "C" __declspec(dllimport) uint64_t __stdcall VerSetConditionMask(uint64_t, uint32_t, uint8_t);
extern "C" __declspec(dllimport) int __stdcall VerifyVersionInfoW(OSVERSIONINFOEXW*, uint32_t, uint64_t);
extern "C" void* __cdecl memset(void*, int, uint64_t);

bool FUN_141a60fc0(void)
{
    OSVERSIONINFOEXW osvi;

    *(uint64_t*)((uint8_t*)&osvi + 0x00) = 0x11c;
    *(uint64_t*)((uint8_t*)&osvi + 0x08) = 0;
    *(uint32_t*)((uint8_t*)&osvi + 0x10) = 0;
    *(uint16_t*)((uint8_t*)&osvi + 0x14) = 0;
    memset((uint8_t*)&osvi + 0x16, 0, 0xfe);
    *(uint64_t*)((uint8_t*)&osvi + 0x114) = 0;

    uint64_t mask = 0;
    mask = VerSetConditionMask(mask, 2, 3);
    mask = VerSetConditionMask(mask, 1, 3);
    mask = VerSetConditionMask(mask, 0x20, 3);

    osvi.dwMajorVersion = 6;
    osvi.dwMinorVersion = 1;
    osvi.wServicePackMajor = 1;

    return VerifyVersionInfoW(&osvi, 0x23, mask) != 0;
}
}   // namespace f4m_141a60fc0
