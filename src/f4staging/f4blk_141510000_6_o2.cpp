// src/f4staging/f4blk_141510000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>

// @f4 0x1415161a0
namespace f4m_1415161a0 {
// src: PC_PDB_2019 0x1415161a0
// hkLocalArray<hkcdVertex>::hkLocalArray(int)

extern "C" DWORD DAT_145b02960;

class hkcdVertex
{
public:
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

class hkLifoAllocator
{
public:
    char m_pad0[0x10];
    int m_stackCapacity;       // +0x10
    char m_pad14[4];
    char* m_stackPointer;      // +0x18
    char* m_stackEnd;          // +0x20
};

extern "C" void* FUN_141506f20(void* self, int size);

template <class T>
class hkLocalArray
{
public:
    T* m_data;                  // +0x00
    int m_size;                 // +0x08
    int m_capacityAndFlags;     // +0x0c
    T* m_localMemory;           // +0x10
    int m_initialCapacity;      // +0x18

    hkLocalArray(int capacity);
};

template <class T>
hkLocalArray<T>::hkLocalArray(int capacity)
{
    m_capacityAndFlags = 0x80000000;
    m_initialCapacity = capacity;
    m_data = 0;
    m_size = 0;

    T* mem = 0;
    if (capacity)
    {
        hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
        int bytes = capacity * sizeof(T);
        int aligned = (bytes + 0x7f) & ~0x7f;
        char* top = alloc->m_stackPointer;
        char* newTop = top + aligned;
        if (aligned <= alloc->m_stackCapacity && newTop <= alloc->m_stackEnd)
        {
            alloc->m_stackPointer = newTop;
        }
        else
        {
            top = (char*)FUN_141506f20(alloc, aligned);
        }
        mem = (T*)top;
    }
    m_data = mem;
    m_localMemory = mem;
    m_capacityAndFlags = capacity | 0x80000000;
}

template hkLocalArray<hkcdVertex>::hkLocalArray(int);
}   // namespace f4m_1415161a0

// @f4 0x141516280
namespace f4m_141516280 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_141516280
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, int bytes);
};

extern Object_141516280 DAT_14382a4d0;

// A 16-byte array element.
struct Element_141516280
{
    float components[4];
};

// A heap array: its block, the number of elements in use, and the capacity
// with the top bit set when the array does not own the block.
struct Object2_141516280
{
    Element_141516280* data;
    int size;
    int capacityAndFlags;
};

// Empties the array and returns its block to the heap when the array owns it.
void FUN_141516280(Object2_141516280* array)
{
    int capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        int bytes = (capacityAndFlags & 0x3fffffff) * (int)sizeof(Element_141516280);
        Object_141516280* allocator = &DAT_14382a4d0;
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141516280

// @f4 0x1415162f0
namespace f4m_1415162f0 {
// src: placeholder name for hkLocalArray destructor FUN_1415162f0 (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int DAT_145b02960;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub DAT_14382a4d0;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub_1415162f0 {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub_1415162f0();
};
hkLocalArrayStub_1415162f0::~hkLocalArrayStub_1415162f0()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (1 << 4) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(DAT_145b02960))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(DAT_14382a4d0).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (1 << 4));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1415162f0

// @f4 0x1415163d0
namespace f4m_1415163d0 {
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

void FUN_1415163d0(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1415163d0

// @f4 0x141516410
namespace f4m_141516410 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141516410(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_141516410

// @f4 0x141516490
namespace f4m_141516490 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dbd3f8[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_141516490(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dbd3f8);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_141516490

// @f4 0x1415164d0
namespace f4m_1415164d0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dbd3f8[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_1415164d0(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dbd3f8);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_1415164d0

// @f4 0x141516510
namespace f4m_141516510 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dbd3f8[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_141516510(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dbd3f8);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_141516510

// @f4 0x141516550
namespace f4m_141516550 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141516550)

struct hkMemoryAllocator_141516550 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141516550 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141516550 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141516550& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141516550<Elem_141516550>;
}   // namespace f4m_141516550
