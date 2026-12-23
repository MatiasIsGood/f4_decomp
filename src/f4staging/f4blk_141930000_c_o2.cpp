// src/f4staging/f4blk_141930000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x14193c090
namespace f4m_14193c090 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_14193c090(uint32_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_14193c090

// @f4 0x14193c0c0
namespace f4m_14193c0c0 {
extern uint32_t DAT_145b02960;
extern void* (*DAT_142c175d0)(uint32_t index);

struct ThreadContext_14193c0c0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual uint32_t unk18(uint32_t* value) = 0;
};

struct ThreadLocalData_14193c0c0
{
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
    ThreadContext_14193c0c0* context;  
};

uint32_t FUN_14193c0c0(uint32_t* value)
{
    ThreadLocalData_14193c0c0* tls = (ThreadLocalData_14193c0c0*)DAT_142c175d0(DAT_145b02960);
    ThreadContext_14193c0c0* context = tls->context;

    uint32_t local = *value;
    uint32_t result = context->unk18(&local);
    *value = local;
    return result;
}
}   // namespace f4m_14193c0c0

// @f4 0x14193c100
namespace f4m_14193c100 {
extern uint32_t DAT_145b02960;
extern void* (*DAT_142c175d0)(uint32_t index);

struct ThreadContext_14193c100
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual uint32_t unk18(uint32_t* value) = 0;
};

struct ThreadLocalData_14193c100
{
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
    ThreadContext_14193c100* context;  
};

uint32_t FUN_14193c100(uint32_t* value)
{
    ThreadLocalData_14193c100* tls = (ThreadLocalData_14193c100*)DAT_142c175d0(DAT_145b02960);
    ThreadContext_14193c100* context = tls->context;

    uint32_t local = *value;
    uint32_t result = context->unk18(&local);
    *value = local;
    return result;
}
}   // namespace f4m_14193c100

// @f4 0x14193c140
namespace f4m_14193c140 {
extern uint32_t DAT_145b02960;
extern void* (*DAT_142c175d0)(uint32_t index);

struct ThreadContext_14193c140
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual uint32_t unk18(uint32_t* value) = 0;
};

struct ThreadLocalData_14193c140
{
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
    ThreadContext_14193c140* context;  
};

uint32_t FUN_14193c140(uint32_t* value)
{
    ThreadLocalData_14193c140* tls = (ThreadLocalData_14193c140*)DAT_142c175d0(DAT_145b02960);
    ThreadContext_14193c140* context = tls->context;

    uint32_t local = *value;
    uint32_t result = context->unk18(&local);
    *value = local;
    return result;
}
}   // namespace f4m_14193c140

// @f4 0x14193c180
namespace f4m_14193c180 {
extern "C" uint32_t DAT_145b02960;

class MemHeap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    MemHeap* heap;
};

short* FUN_14193c180(int& count)
{
    int size;
    ThreadData* threadData = (ThreadData*)TlsGetValue(DAT_145b02960);
    int* sizePtr = &size;
    MemHeap* heap = threadData->heap;
    size = count + count;
    void* result = heap->unknown018(sizePtr);
    count = size / 2;
    return (short*)result;
}
}   // namespace f4m_14193c180

// @f4 0x14193c1d0
namespace f4m_14193c1d0 {
extern "C" uint32_t DAT_145b02960;

class MemHeap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    MemHeap* heap;
};

short* FUN_14193c1d0(int& count)
{
    int size;
    ThreadData* threadData = (ThreadData*)TlsGetValue(DAT_145b02960);
    int* sizePtr = &size;
    MemHeap* heap = threadData->heap;
    size = count + count;
    void* result = heap->unknown018(sizePtr);
    count = size / 2;
    return (short*)result;
}
}   // namespace f4m_14193c1d0

// @f4 0x14193c220
namespace f4m_14193c220 {
extern uint32_t DAT_145b02960;
extern void* (*DAT_142c175d0)(uint32_t index);

struct Object_14193c220
{
    int32_t count;                              
};

struct Allocator_14193c220
{
    virtual void* unk00() = 0;                  
    virtual void* unk08() = 0;                  
    virtual void* unk10() = 0;                  
    virtual void* unk18(int32_t& size) = 0;   
};

struct ThreadStorage_14193c220
{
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
    Allocator_14193c220* allocator;             
};

void* FUN_14193c220(Object_14193c220* buffer)
{
    ThreadStorage_14193c220* storage = (ThreadStorage_14193c220*)DAT_142c175d0(DAT_145b02960);
    int32_t byteSize;
    int32_t* sizePtr = &byteSize;
    Allocator_14193c220* allocator = storage->allocator;
    *sizePtr = buffer->count * 4;
    void* memory = allocator->unk18(byteSize);
    buffer->count = byteSize / 4;
    return memory;
}
}   // namespace f4m_14193c220

// @f4 0x14193c270
namespace f4m_14193c270 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern int DAT_145b02960;

class hkLifoAllocator
{
public:
    void* m_unknown00;
    void* m_unknown08;
    int m_slabSize;
    char m_pad14[4];
    char* m_cur;
    char* m_end;
};

class hkMemoryAllocator
{
public:
    virtual void* allocatorFn0();
    virtual void* allocatorFn1();
    virtual void* allocatorFn2();
    virtual void* bufAlloc(int& numBytes);
};

class hkThreadMemory
{
public:
    hkLifoAllocator m_stack;
    void* m_unknown28;
    void* m_unknown30;
    void* m_unknown38;
    void* m_unknown40;
    void* m_unknown48;
    void* m_unknown50;
    hkMemoryAllocator* m_heapAllocator;
};

template <typename T>
T* hkMemHeapBufAlloc(int& reqInOut);

// src: PC_PDB_2019 0x14193c270
template <>
unsigned int* hkMemHeapBufAlloc<unsigned int>(int& reqInOut)
{
    hkThreadMemory* threadMemory = (hkThreadMemory*)TlsGetValue(DAT_145b02960);
    hkMemoryAllocator* allocator = threadMemory->m_heapAllocator;
    int numBytes = reqInOut * (int)sizeof(unsigned int);
    unsigned int* buffer = (unsigned int*)allocator->bufAlloc(numBytes);
    reqInOut = numBytes / (int)sizeof(unsigned int);
    return buffer;
}
}   // namespace f4m_14193c270

// @f4 0x14193c2c0
namespace f4m_14193c2c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

// src: PC_PDB_2019 0x14193c2c0
template <typename T>
T* hkMemHeapBufAlloc(int& reqInOut);

template <>
float* hkMemHeapBufAlloc<float>(int& reqInOut)
{
    hkMemoryAllocator& heap = hkMemoryRouter::getInstance().heap();
    int numBytes = reqInOut * (int)sizeof(float);
    void* p = heap.bufAlloc(numBytes);
    reqInOut = numBytes / (int)sizeof(float);
    return (float*)p;
}
}   // namespace f4m_14193c2c0

// @f4 0x14193c310
namespace f4m_14193c310 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t DAT_145b02960;

struct ThreadData {
    uint8_t unknown000[0x58];
    void* heap;
};

struct Allocator {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* size);
};

char** FUN_14193c310(int& reqInOut)
{
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Allocator* allocator = (Allocator*)data->heap;
    int bytes = reqInOut << 3;
    void* block = allocator->unknown018(&bytes);
    reqInOut = bytes / 8;
    return (char**)block;
}
}   // namespace f4m_14193c310

// @f4 0x14193c360
namespace f4m_14193c360 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t DAT_145b02960;

struct ThreadData {
    uint8_t unknown000[0x58];
    void* heap;
};

struct Allocator {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* size);
};

char** FUN_14193c360(int& reqInOut)
{
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Allocator* allocator = (Allocator*)data->heap;
    int bytes = reqInOut << 3;
    void* block = allocator->unknown018(&bytes);
    reqInOut = bytes / 8;
    return (char**)block;
}
}   // namespace f4m_14193c360

// @f4 0x14193c3b0
namespace f4m_14193c3b0 {
extern uint32_t DAT_145b02960;

struct Object_14193c3b0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& size);
};

struct TlsData_14193c3b0
{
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
    Object_14193c3b0* allocator; 
};

struct CountHolder_14193c3b0
{
    int count;                      
};

void* FUN_14193c3b0(CountHolder_14193c3b0* holder)
{
    TlsData_14193c3b0* tls = (TlsData_14193c3b0*)TlsGetValue(DAT_145b02960);
    Object_14193c3b0* allocator = tls->allocator;
    int size = holder->count * 16;
    void* result = allocator->unk18(size);
    holder->count = size / 16;
    return result;
}
}   // namespace f4m_14193c3b0

// @f4 0x14193c400
namespace f4m_14193c400 {
extern uint32_t DAT_145b02960;
extern void* (*DAT_142c175d0)(uint32_t index);

struct ThreadContext_14193c400
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual uint32_t unk18(uint32_t* value) = 0;
};

struct ThreadLocalData_14193c400
{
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
    ThreadContext_14193c400* context;  
};

uint32_t FUN_14193c400(uint32_t* value)
{
    ThreadLocalData_14193c400* tls = (ThreadLocalData_14193c400*)DAT_142c175d0(DAT_145b02960);
    ThreadContext_14193c400* context = tls->context;

    uint32_t local = *value;
    uint32_t result = context->unk18(&local);
    *value = local;
    return result;
}
}   // namespace f4m_14193c400

// @f4 0x14193c440
namespace f4m_14193c440 {
extern "C" uint32_t DAT_145b02960;

class MemHeap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    MemHeap* heap;
};

short* FUN_14193c440(int& count)
{
    int size;
    ThreadData* threadData = (ThreadData*)TlsGetValue(DAT_145b02960);
    int* sizePtr = &size;
    MemHeap* heap = threadData->heap;
    size = count + count;
    void* result = heap->unknown018(sizePtr);
    count = size / 2;
    return (short*)result;
}
}   // namespace f4m_14193c440

// @f4 0x14193c490
namespace f4m_14193c490 {
extern uint32_t DAT_145b02960;
extern void* (*DAT_142c175d0)(uint32_t index);

struct Manager_14193c490
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18(int* count);
};

struct ThreadLocalData_14193c490
{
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
    Manager_14193c490* manager;     
};

void* FUN_14193c490(int* value)
{
    void* tls = DAT_142c175d0(DAT_145b02960);
    ThreadLocalData_14193c490* data = static_cast<ThreadLocalData_14193c490*>(tls);
    Manager_14193c490* __restrict manager = data->manager;
    int count = *value * 48;
    void* result = manager->unk18(&count);
    *value = count / 48;
    return result;
}
}   // namespace f4m_14193c490

// @f4 0x14193c4f0
namespace f4m_14193c4f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t DAT_145b02960;

class hkMatrix4f;

class Allocator
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual hkMatrix4f* unknown018(int* bytes) = 0;
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    Allocator* allocator;
};

hkMatrix4f* FUN_14193c4f0(int& reqInOut)
{
    ThreadData* threadData = (ThreadData*)TlsGetValue(DAT_145b02960);
    int bytes;
    int* size = &bytes;
    Allocator* allocator = threadData->allocator;
    bytes = reqInOut * 64;
    hkMatrix4f* result = allocator->unknown018(size);
    reqInOut = bytes / 64;
    return result;
}
}   // namespace f4m_14193c4f0

// @f4 0x14193c540
namespace f4m_14193c540 {
extern uint32_t DAT_145b02960;
extern void* (*DAT_142c175d0)(uint32_t index);

struct Manager_14193c540
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18(int* count);
};

struct ThreadLocalData_14193c540
{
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
    Manager_14193c540* manager;     
};

void* FUN_14193c540(int* value)
{
    void* tls = DAT_142c175d0(DAT_145b02960);
    ThreadLocalData_14193c540* data = static_cast<ThreadLocalData_14193c540*>(tls);
    Manager_14193c540* __restrict manager = data->manager;
    int count = *value * 48;
    void* result = manager->unk18(&count);
    *value = count / 48;
    return result;
}
}   // namespace f4m_14193c540

// @f4 0x14193c5a0
namespace f4m_14193c5a0 {
extern uint32_t DAT_145b02960;

struct Object_14193c5a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* Allocate(int& size);
};

struct TlsData_14193c5a0
{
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
    Object_14193c5a0* allocator; 
};

struct CountHolder_14193c5a0
{
    int count;                      
};

void* FUN_14193c5a0(CountHolder_14193c5a0* holder)
{
    TlsData_14193c5a0* tls = (TlsData_14193c5a0*)TlsGetValue(DAT_145b02960);
    Object_14193c5a0* allocator = tls->allocator;
    int size = holder->count * 16;
    void* result = allocator->Allocate(size);
    holder->count = size / 16;
    return result;
}
}   // namespace f4m_14193c5a0

// @f4 0x14193c5f0
namespace f4m_14193c5f0 {
extern uint32_t DAT_145b02960;
extern void* (*DAT_142c175d0)(uint32_t index);

struct Manager_14193c5f0
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18(int* count);
};

struct ThreadLocalData_14193c5f0
{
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
    Manager_14193c5f0* manager;     
};

void* FUN_14193c5f0(int* value)
{
    void* tls = DAT_142c175d0(DAT_145b02960);
    ThreadLocalData_14193c5f0* data = static_cast<ThreadLocalData_14193c5f0*>(tls);
    Manager_14193c5f0* __restrict manager = data->manager;
    int count = *value * 48;
    void* result = manager->unk18(&count);
    *value = count / 48;
    return result;
}
}   // namespace f4m_14193c5f0

// @f4 0x14193c650
namespace f4m_14193c650 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t DAT_145b02960;

struct ThreadData {
    uint8_t unknown000[0x58];
    void* heap;
};

struct Allocator {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* size);
};

char** FUN_14193c650(int& reqInOut)
{
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Allocator* allocator = (Allocator*)data->heap;
    int bytes = reqInOut << 3;
    void* block = allocator->unknown018(&bytes);
    reqInOut = bytes / 8;
    return (char**)block;
}
}   // namespace f4m_14193c650

// @f4 0x14193c6a0
namespace f4m_14193c6a0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t DAT_145b02960;

class hkMatrix4f;

class Allocator
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual hkMatrix4f* unknown018(int* bytes) = 0;
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    Allocator* allocator;
};

hkMatrix4f* FUN_14193c6a0(int& reqInOut)
{
    ThreadData* threadData = (ThreadData*)TlsGetValue(DAT_145b02960);
    int bytes;
    int* size = &bytes;
    Allocator* allocator = threadData->allocator;
    bytes = reqInOut * 64;
    hkMatrix4f* result = allocator->unknown018(size);
    reqInOut = bytes / 64;
    return result;
}
}   // namespace f4m_14193c6a0

// @f4 0x14193c6f0
namespace f4m_14193c6f0 {
extern uint32_t DAT_145b02960;

struct Object_14193c6f0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* Allocate(int& size);
};

struct TlsData_14193c6f0
{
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
    Object_14193c6f0* allocator; 
};

struct CountHolder_14193c6f0
{
    int count;                      
};

void* FUN_14193c6f0(CountHolder_14193c6f0* holder)
{
    TlsData_14193c6f0* tls = (TlsData_14193c6f0*)TlsGetValue(DAT_145b02960);
    Object_14193c6f0* allocator = tls->allocator;
    int size = holder->count * 16;
    void* result = allocator->Allocate(size);
    holder->count = size / 16;
    return result;
}
}   // namespace f4m_14193c6f0

// @f4 0x14193c740
namespace f4m_14193c740 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t DAT_145b02960;

struct ThreadData {
    uint8_t unknown000[0x58];
    void* heap;
};

struct Allocator {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* size);
};

char** FUN_14193c740(int& reqInOut)
{
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Allocator* allocator = (Allocator*)data->heap;
    int bytes = reqInOut << 3;
    void* block = allocator->unknown018(&bytes);
    reqInOut = bytes / 8;
    return (char**)block;
}
}   // namespace f4m_14193c740

// @f4 0x14193c790
namespace f4m_14193c790 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t DAT_145b02960;

struct ThreadData {
    uint8_t unknown000[0x58];
    void* heap;
};

struct Allocator {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* size);
};

char** FUN_14193c790(int& reqInOut)
{
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Allocator* allocator = (Allocator*)data->heap;
    int bytes = reqInOut << 3;
    void* block = allocator->unknown018(&bytes);
    reqInOut = bytes / 8;
    return (char**)block;
}
}   // namespace f4m_14193c790

// @f4 0x14193c810
namespace f4m_14193c810 {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);

struct hkVector4f1414f8f70 {
    float x;
    float y;
    float z;
    float w;
};

struct hkArrayBase1414f8f70 {
    hkVector4f1414f8f70* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f1414f8f70& FUN_14193c810(hkArrayBase1414f8f70* array, hkMemoryAllocator& allocator)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        FUN_1414d7200(allocator, array, sizeof(hkVector4f1414f8f70));
    }
    return array->m_data[array->m_size++];
}
}   // namespace f4m_14193c810

// @f4 0x14193c860
namespace f4m_14193c860 {
struct Object_14193c860
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct EntryArray_14193c860
{
    Object_14193c860* data;
    int32_t size;
    uint32_t flags;
};

void FUN_1414d7200(void* lock, EntryArray_14193c860* array, uint32_t itemSize);

Object_14193c860* FUN_14193c860(EntryArray_14193c860* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(lock, array, 0x20);

    return array->data + array->size++;
}
}   // namespace f4m_14193c860

// @f4 0x14193c8b0
namespace f4m_14193c8b0 {
struct EntryArray_14193c860;

struct Object_14193c8b0
{
    void* unk00;       
    uint32_t unk08;    
    uint32_t unk0c;    
};

struct EntryArray_14193c8b0
{
    Object_14193c8b0* data;   
    int32_t size;            
    uint32_t flags;          
};

struct Owner_14193c8b0
{
    uint64_t unk00;          
    uint64_t unk08;          
    EntryArray_14193c8b0 array; 
};

extern uint8_t DAT_14382a4c8;
void FUN_1414d7200(void*, EntryArray_14193c860*, uint32_t);

void FUN_14193c8b0(Owner_14193c8b0* owner, void* ptr, uint32_t value)
{
    EntryArray_14193c8b0* array = &owner->array;

    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4c8, reinterpret_cast<EntryArray_14193c860*>(array), 0x10);

    Object_14193c8b0* entry = array->data + array->size;
    array->size++;
    entry->unk00 = ptr;
    entry->unk08 = value;
}
}   // namespace f4m_14193c8b0

// @f4 0x14193c920
namespace f4m_14193c920 {
// Reflected-data types from the Havok serialization runtime, laid out as in the game
// (src: PDB 1.10.155, Havok 2013 hkDataObject.h / hkDataObjectImpl.h / hkArray).

typedef unsigned int hkUint32;
typedef hkUint32 hkBool32;

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl() {}
    virtual hkDataObject_Handle getHandle() const = 0;
};

class hkDataObject
{
public:
    typedef hkDataObject_Handle Handle;

    Handle getHandle() const
    {
        Handle h = {0, 0};
        return m_impl ? m_impl->getHandle() : h;
    }

private:
    hkDataObjectImpl* m_impl;
};

// One-byte truth value used by the reflected containers (src: Havok 2013 hkBaseTypes.h).
class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = (char)b; }
    hkBool& operator=(bool b)
    {
        m_bool = (char)b;
        return *this;
    }
    hkBool& operator=(hkUint32 b)
    {
        m_bool = b != 0;
        return *this;
    }
    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

class hkMemoryAllocator
{
};

extern "C" hkMemoryAllocator DAT_14382a4c8;  // hkContainerTempAllocator::Allocator::s_alloc  // src: PDB 1.10.155

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        return m_data[m_size++];
    }
};

template <typename T>
class hkArray : public hkArrayBase<T>
{
public:
    T& expandOne() { return _expandOne(DAT_14382a4c8); }
};

class hkDataObjectToNative
{
public:
    struct PointerInfo
    {
        hkDataObject::Handle m_handle;
        void* m_addr;
        hkBool m_isVariant;
        hkBool m_isOwning;
    };

    struct Alloc
    {
        void* m_addr;
        int m_size;

        void set(void* addr, int size)
        {
            m_addr = addr;
            m_size = size;
        }
    };

    struct CopyInfoOut
    {
        void addPointer(const hkDataObject& obj, void* addr, hkBool32 isOwning);

        hkArray<PointerInfo> pointersOut;
        hkArray<Alloc> allocs;
    };
};

void hkDataObjectToNative::CopyInfoOut::addPointer(const hkDataObject& obj, void* addr, hkBool32 isOwning)  // src: PC_PDB_2019 0x14193c920
{
    hkDataObject::Handle handle = obj.getHandle();
    if (handle.p0 || handle.p1)
    {
        PointerInfo& info = pointersOut.expandOne();
        info.m_handle = handle;
        info.m_addr = addr;
        info.m_isOwning = isOwning;
        info.m_isVariant = false;
    }
}
}   // namespace f4m_14193c920

// @f4 0x14193c9f0
namespace f4m_14193c9f0 {
struct Object;

extern unsigned char DAT_14382a4c8[];
void FUN_1414d7200(void*, Object*, int);

struct Variant
{
    void* m_object;
    void* m_class;
};

struct DataObjectImpl
{
    virtual void vf0();
    virtual Variant getVariant();
};

struct hkDataObject
{
    DataObjectImpl* m_impl;
};

struct PointerInfo
{
    Variant var;
    void* addr;
    hkBool isVariant;
    hkBool isOwning;
};

struct CopyInfoOut
{
    PointerInfo* m_data;
    int m_size;
    int m_capacityAndFlags;

    void FUN_14193c9f0(const hkDataObject& obj, void* addr, unsigned int isOwning);
};

void CopyInfoOut::FUN_14193c9f0(const hkDataObject& obj, void* addr, unsigned int isOwning)
{
    Variant v = { 0, 0 };
    Variant res = (obj.m_impl != 0) ? obj.m_impl->getVariant() : v;
    if (res.m_object != 0 || res.m_class != 0)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
        {
            FUN_1414d7200(DAT_14382a4c8, (Object*)this, 0x20);
        }
        PointerInfo& info = m_data[m_size++];
        info.var = res;
        info.addr = addr;
        info.isOwning = (isOwning != 0);
        info.isVariant = true;
    }
}
}   // namespace f4m_14193c9f0

// @f4 0x14193cc10
namespace f4m_14193cc10 {
class hkMemoryAllocator;
struct hkContainerTempAllocator { char pad; };
extern hkContainerTempAllocator DAT_14382a4c8;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct hkDataObjectToNative
{
    struct Alloc
    {
        void* m_addr;
        int m_size;
    };
};

template <typename T, typename A>
class hkArray
{
public:
    T& expandOne();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x14193cc10
template <>
hkDataObjectToNative::Alloc& hkArray<hkDataObjectToNative::Alloc, hkContainerTempAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(*(hkMemoryAllocator*)&DAT_14382a4c8, this, sizeof(hkDataObjectToNative::Alloc));
    return m_data[m_size++];
}
}   // namespace f4m_14193cc10

// @f4 0x14193cc60
namespace f4m_14193cc60 {
struct EntryArray_14193c860;

struct Object_14193cc60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct EntryArray_14193cc60
{
    Object_14193cc60* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t DAT_14382a4c8;
void FUN_1414d7200(void*,EntryArray_14193c860*,uint32_t);

Object_14193cc60* FUN_14193cc60(EntryArray_14193cc60* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4c8, (EntryArray_14193c860*)array, 0x20);

    return array->data + array->size++;
}
}   // namespace f4m_14193cc60

// @f4 0x14193cce0
namespace f4m_14193cce0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual int vf26(void*);
};


int FUN_14193cce0(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        if (apArg1->m0->vf26(apArg1->m8) != 0)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_14193cce0

// @f4 0x14193cd40
namespace f4m_14193cd40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    unsigned int m1c; // +0x1c
};


Object* FUN_14193cd40(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m1c = 0xffffffff;
    return apArg1;
}
}   // namespace f4m_14193cd40

// @f4 0x14193cd70
namespace f4m_14193cd70 {
struct hkDataWorld;
struct hkDataObject;

struct hkResult
{
    int m_enum;
};

struct hkRefCounted_14193cd70
{
    void* vtable;
    uint16_t refCount16;
    uint16_t pad0a;
    int refCount32;
};

struct hkDataWorldVtable_14193cd70
{
    void* pad00[8];
    hkDataObject* (*getRoot)(void* world, hkRefCounted_14193cd70** out);
};

struct hkDataWorld_14193cd70
{
    hkDataWorldVtable_14193cd70* vtable;
};

class hkDataWorldCloner
{
public:
    hkResult clone();

private:
    void* m_dstWorld;
    const hkDataWorld_14193cd70* m_srcWorld;
    uint8_t m_copied[16];
};

extern "C" void FUN_14193de20(hkDataWorldCloner* cloner, hkRefCounted_14193cd70** out, hkDataObject* source);

static inline void hkDataWorldCloner_decRef_14193cd70(hkRefCounted_14193cd70* ref, int delta)
{
    if (ref != nullptr)
    {
        ref->refCount16 = (uint16_t)(ref->refCount16 + (uint16_t)delta);
        if (--ref->refCount32 == 0)
        {
            void** vtable = (void**)ref->vtable;
            ((void (*)(hkRefCounted_14193cd70*, int))vtable[0])(ref, 1);
        }
    }
}

// src: PC_PDB_2019 0x14193cd70
hkResult hkDataWorldCloner::clone()
{
    hkRefCounted_14193cd70* sourceRef;
    hkDataObject* source = m_srcWorld->vtable->getRoot((void*)m_srcWorld, &sourceRef);

    hkRefCounted_14193cd70* copiedRef;
    FUN_14193de20(this, &copiedRef, source);

    hkDataWorldCloner_decRef_14193cd70(copiedRef, -1);
    hkDataWorldCloner_decRef_14193cd70(sourceRef, -1);

    hkResult result;
    result.m_enum = 0;
    return result;
}
}   // namespace f4m_14193cd70
