// src/f4staging/f4blk_141f20000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <new>

// @f4 0x141f2a2a0
namespace f4m_141f2a2a0 {
struct hkQuadUlong
{
    __m128i xy;
    __m128i zw;
};

class hkInt64Vector4
{
public:
    void setUnsignedDiv(const hkInt64Vector4& a, const hkInt64Vector4& b);

private:
    hkQuadUlong m_quad;
};

// src: PC_PDB_2019 0x141f2a2a0
void hkInt64Vector4::setUnsignedDiv(const hkInt64Vector4& a, const hkInt64Vector4& b)
{
    __declspec(align(16)) const unsigned __int64 quotients[4] = {
        a.m_quad.xy.m128i_u64[0] / b.m_quad.xy.m128i_u64[0],
        a.m_quad.xy.m128i_u64[1] / b.m_quad.xy.m128i_u64[1],
        a.m_quad.zw.m128i_u64[0] / b.m_quad.zw.m128i_u64[0],
        a.m_quad.zw.m128i_u64[1] / b.m_quad.zw.m128i_u64[1]
    };
    m_quad.xy = _mm_load_si128(reinterpret_cast<const __m128i*>(quotients));
    m_quad.zw = _mm_load_si128(reinterpret_cast<const __m128i*>(quotients + 2));
}
}   // namespace f4m_141f2a2a0

// @f4 0x141f2a7b0
namespace f4m_141f2a7b0 {
void FUN_141f2a7b0(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_141f2a7b0

// @f4 0x141f2a7e0
namespace f4m_141f2a7e0 {
extern uint8_t DAT_142ea1e08[];
extern void FUN_141f036d0(void);

uint64_t * FUN_141f2a7e0(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = 0x80000000;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ea1e08);
  FUN_141f036d0();
  return argument1;
}
}   // namespace f4m_141f2a7e0

// @f4 0x141f2a820
namespace f4m_141f2a820 {
extern uint8_t DAT_142ea1e08[];
extern void FUN_141f03fc0(void);

uint64_t * FUN_141f2a820(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = 0x80000000;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ea1e08);
  FUN_141f03fc0();
  return argument1;
}
}   // namespace f4m_141f2a820

// @f4 0x141f2a860
namespace f4m_141f2a860 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ea1e08[];

Object* FUN_141f2a860(Object* apArg1)
{
    apArg1->m0 = DAT_142ea1e08;
    return apArg1;
}
}   // namespace f4m_141f2a860

// @f4 0x141f2acd0
namespace f4m_141f2acd0 {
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

void FUN_141f2acd0(IntBuffer1415d86a0* buffer)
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
}   // namespace f4m_141f2acd0

// @f4 0x141f2ad30
namespace f4m_141f2ad30 {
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

void FUN_141f2ad30(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f2ad30

// @f4 0x141f2ad80
namespace f4m_141f2ad80 {
// src: placeholder name FUN_141f2ad80 (scalar deleting destructor of an hkReferencedObject-derived class; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int DAT_145b02960;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub DAT_14382a4d0;
struct hkHeapStub { virtual void v0(); virtual void v1(); virtual void blockFree(void *p, int numBytes); };
struct hkRouterStub { char pad[0x58]; hkHeapStub *heap; };
class hkBaseObject { public: virtual ~hkBaseObject() {} };
struct hkDerivedStub_141f2ad80 {
    void *vtable; short pad8; unsigned short memSizeAndFlags;
    char *m_data; int m_size; int m_capacityAndFlags;
};
void *FUN_141f2ad80(hkDerivedStub_141f2ad80 *self, unsigned int flags)
{
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(DAT_14382a4d0).bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(int));
    ::new (static_cast<void *>(self)) hkBaseObject();
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
    if (flags & 1) {
        int size = self->memSizeAndFlags == 0xffff ? 0xd90 : self->memSizeAndFlags;
        ((hkRouterStub *)TlsGetValue(DAT_145b02960))->heap->blockFree(self, size);
    }
    return self;
}
}   // namespace f4m_141f2ad80

// @f4 0x141f2ae20
namespace f4m_141f2ae20 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x141f2ae20
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


template int* hkArrayBase<int>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141f2ae20

// @f4 0x141f2ae90
namespace f4m_141f2ae90 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

typedef unsigned int hkBool32;
typedef unsigned int hkUint32;

inline hkUint32 hkNextPowerOf2(hkUint32 in)
{
    in -= 1;
    in |= in >> 16;
    in |= in >> 8;
    in |= in >> 4;
    in |= in >> 2;
    in |= in >> 1;
    return in + 1;
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
    static void _reduce(hkMemoryAllocator& alloc, void* array, int sizeElem, char* inplaceMem, int requestedCapacity);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Shrinks the buffer to the size plus numFreeElemsLeft (rounded up to a power of two unless shrinkExact).
    // src: PC_PDB_2019 0x141f2ae90
    void _optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact)
    {
        int totalSize;
        if (shrinkExact)
        {
            totalSize = numFreeElemsLeft + m_size;
        }
        else
        {
            totalSize = hkNextPowerOf2(numFreeElemsLeft + m_size);
        }
        if (totalSize < getCapacity())
        {
            hkArrayUtil::_reduce(alloc, this, sizeof(T), 0, totalSize);
        }
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


template void hkArrayBase<int>::_optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact);
}   // namespace f4m_141f2ae90

// @f4 0x141f2af00
namespace f4m_141f2af00 {
// src: placeholder name FUN_141f2af00 (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkElemStub_141f2af00 { char bytes[4]; };
struct hkArrayStub_141f2af00 {
    hkElemStub_141f2af00 *data; int size; int capacityAndFlags;
    hkElemStub_141f2af00 *FUN_141f2af00(int n);
};
hkElemStub_141f2af00 *hkArrayStub_141f2af00::FUN_141f2af00(int n)
{
    int oldSize = size;
    int newSize = oldSize + n;
    int cap = capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(DAT_14382a4d0, this, newSize < want ? want : newSize, 4);
    }
    hkElemStub_141f2af00 *p = data + oldSize;
    size += n;
    return p;
}
}   // namespace f4m_141f2af00

// @f4 0x141f2af90
namespace f4m_141f2af90 {
extern void* DAT_14382a4d0;

void FUN_1414d72a0(void* lock, void* array, uint32_t itemSize, uint32_t unused, uint32_t minCount);

struct GrowableArray_141f2af90
{
    void* data;                      
    uint32_t size;                   
    uint32_t capacityBits;           
};

void FUN_141f2af90(GrowableArray_141f2af90* array, uint32_t extra, uint32_t exact)
{
    uint32_t required;
    if (exact != 0)
    {
        required = extra + array->size;
    }
    else
    {
        uint32_t v = extra - 1 + array->size;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        required = v + 1;
    }

    uint32_t capacity = array->capacityBits & 0x3fffffff;
    if ((int32_t)required < (int32_t)capacity)
    {
        FUN_1414d72a0(&DAT_14382a4d0, array, 4, 0, required);
    }
}
}   // namespace f4m_141f2af90
