// src/f4staging/f4blk_141fe0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <cstdint>
#include <algorithm>
#include <intrin.h>

// @f4 0x141fe71c0
namespace f4m_141fe71c0 {
// src: placeholder name FUN_141fe71c0 (scalar deleting destructor of an hkReferencedObject-derived class; shape from local disassembly)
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
struct hkDerivedStub_141fe71c0 {
    void *vtable; short pad8; unsigned short memSizeAndFlags;
    char *m_data; int m_size; int m_capacityAndFlags;
};
void *FUN_141fe71c0(hkDerivedStub_141fe71c0 *self, unsigned int flags)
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
}   // namespace f4m_141fe71c0

// @f4 0x141fe7260
namespace f4m_141fe7260 {
// src: placeholder name FUN_141fe7260 (scalar deleting destructor of an hkReferencedObject-derived class; shape from local disassembly)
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
struct hkDerivedStub_141fe7260 {
    void *vtable; short pad8; unsigned short memSizeAndFlags;
    char *m_data; int m_size; int m_capacityAndFlags;
};
void *FUN_141fe7260(hkDerivedStub_141fe7260 *self, unsigned int flags)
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
}   // namespace f4m_141fe7260

// @f4 0x141fe7300
namespace f4m_141fe7300 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141fddac0(void* self);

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

hkObj* target_141fe7300(hkObj* self, uint32_t flags) {
    FUN_141fddac0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xde0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141fe7300

// @f4 0x141fe7360
namespace f4m_141fe7360 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fe7360)

struct hkMemoryAllocator_141fe7360 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141fe7360 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_141fe7360 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141fe7360& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141fe7360<Elem_141fe7360>;
}   // namespace f4m_141fe7360

// @f4 0x141fe73c0
namespace f4m_141fe73c0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fe73c0)

struct hkMemoryAllocator_141fe73c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141fe73c0 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141fe73c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141fe73c0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141fe73c0<Elem_141fe73c0>;
}   // namespace f4m_141fe73c0

// @f4 0x141fe7420
namespace f4m_141fe7420 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fe7420)

struct hkMemoryAllocator_141fe7420 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141fe7420 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141fe7420 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141fe7420& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141fe7420<Elem_141fe7420>;
}   // namespace f4m_141fe7420

// @f4 0x141fe7480
namespace f4m_141fe7480 {
// src: PC_PDB_2019 0x141fe7480

// The planar vertex geometry array and the allocator interface it frees through are not part of
// the shared headers, so the shapes this function needs are declared here.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkcdVertexGeometry
{

// A vertex of the planar vertex geometry; this function only needs its size.
struct Vertex
{
    unsigned char m_data[32];
};

}  // namespace hkcdVertexGeometry

template <typename T>
class hkArrayBase
{
public:
    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;               // 0x00
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkcdVertexGeometry::Vertex>;
}   // namespace f4m_141fe7480

// @f4 0x141fe74e0
namespace f4m_141fe74e0 {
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

void FUN_141fe74e0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141fe74e0

// @f4 0x141fe7540
namespace f4m_141fe7540 {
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

void FUN_141fe7540(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141fe7540

// @f4 0x141fe75a0
namespace f4m_141fe75a0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fe75a0)

struct hkMemoryAllocator_141fe75a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141fe75a0 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141fe75a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141fe75a0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141fe75a0<Elem_141fe75a0>;
}   // namespace f4m_141fe75a0

// @f4 0x141fe7600
namespace f4m_141fe7600 {
// src: reasoned hkArrayBase<T>::_expandBy
struct hkResult { int res; hkResult() : res(0) {} hkResult(const hkResult& o) : res(o.res) {} };
class hkMemoryAllocator;
class hkArrayUtil { public: static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int elemSize); };
struct Elem { char b[16]; };
struct hkArr { Elem* m_data; int m_size; int m_capAndFlags; };
Elem* FUN_141fe7600(hkArr* self, hkMemoryAllocator& alloc, int n)
{
  int oldSize = self->m_size;
  int need = oldSize + n;
  int cap = self->m_capAndFlags & 0x3fffffff;
  if (cap < need) {
    int c = cap * 2;
    hkArrayUtil::_reserve(alloc, self, (need < c) ? c : need, 16);
  }
  self->m_size += n;
  return self->m_data + oldSize;
}
}   // namespace f4m_141fe7600

// @f4 0x141fe7670
namespace f4m_141fe7670 {
// src: reasoned hkArrayBase<T>::_expandBy
struct hkResult { int res; hkResult() : res(0) {} hkResult(const hkResult& o) : res(o.res) {} };
class hkMemoryAllocator;
class hkArrayUtil { public: static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int elemSize); };
struct Elem { char b[16]; };
struct hkArr { Elem* m_data; int m_size; int m_capAndFlags; };
Elem* FUN_141fe7670(hkArr* self, hkMemoryAllocator& alloc, int n)
{
  int oldSize = self->m_size;
  int need = oldSize + n;
  int cap = self->m_capAndFlags & 0x3fffffff;
  if (cap < need) {
    int c = cap * 2;
    hkArrayUtil::_reserve(alloc, self, (need < c) ? c : need, 16);
  }
  self->m_size += n;
  return self->m_data + oldSize;
}
}   // namespace f4m_141fe7670

// @f4 0x141fe76e0
namespace f4m_141fe76e0 {
// src: reasoned hkArrayBase<T>::_expandBy
struct hkResult { int res; hkResult() : res(0) {} hkResult(const hkResult& o) : res(o.res) {} };
class hkMemoryAllocator;
class hkArrayUtil { public: static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int elemSize); };
struct Elem { char b[32]; };
struct hkArr { Elem* m_data; int m_size; int m_capAndFlags; };
Elem* FUN_141fe76e0(hkArr* self, hkMemoryAllocator& alloc, int n)
{
  int oldSize = self->m_size;
  int need = oldSize + n;
  int cap = self->m_capAndFlags & 0x3fffffff;
  if (cap < need) {
    int c = cap * 2;
    hkArrayUtil::_reserve(alloc, self, (need < c) ? c : need, 32);
  }
  self->m_size += n;
  return self->m_data + oldSize;
}
}   // namespace f4m_141fe76e0

// @f4 0x141fe7750
namespace f4m_141fe7750 {
struct Buffer {
    uint64_t* data;
    int32_t count;
    int32_t capacity;
};

extern "C" void FUN_1414d7140(uint32_t* amount, void* source, Buffer* buffer, int32_t requiredCapacity, int32_t elementSize);

uint64_t* FUN_141fe7750(Buffer* object, void* source, uint32_t count)
{
    int64_t index = object->count;
    int32_t capacity = object->capacity & 0x3fffffff;
    int32_t required = (int32_t)(index + count);
    if (capacity < required) {
        capacity += capacity;
        if (required < capacity) required = capacity;
        uint32_t newCount;
        FUN_1414d7140(&newCount, source, object, required, 8);
    }
    uint64_t* data = object->data;
    object->count += (int32_t)count;
    return data + index;
}
}   // namespace f4m_141fe7750

// @f4 0x141fe77c0
namespace f4m_141fe77c0 {
// src: PC_PDB_2019 0x141fe77c0
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkcdVertexGeometry { public: class VPolygonCollectionBase { public: class VPolygonIdDiscriminant; }; };

template<class Value, Value Invalid, class Domain>
struct hkHandle
{
    Value m_value;
};
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;

template<class T>
class hkArrayBase
{
protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void _pushBack(hkMemoryAllocator& allocator, const T& item);
};

template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};


template<>
void hkArrayBase<hkHandle<unsigned int, 0u, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>::_pushBack(hkMemoryAllocator& allocator, const hkHandle<unsigned int, 0u, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>& item)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(allocator, this, sizeof(hkHandle<unsigned int, 0u, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>));
    }
    std::copy_n(&item, 1, m_data + m_size);
    ++m_size;
}
}   // namespace f4m_141fe77c0

// @f4 0x141fe7810
namespace f4m_141fe7810 {
class hkMemoryAllocator;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    template <typename T>
    static void constructWithCopy(T* p, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            p[i] = tcopy;
    }
};

namespace hkcdVertexGeometry
{
    struct EdgeIdDiscriminant;
}

template <typename T, T invalid, typename D>
struct hkHandle
{
    T m_value;
};

template <typename T>
class hkArrayBase
{
public:
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

// src: PC_PDB_2019 0x141fe7810
template <>
void hkArrayBase<hkHandle<unsigned int, 4294967295u, hkcdVertexGeometry::EdgeIdDiscriminant> >::_pushBack(
    hkMemoryAllocator& alloc, const hkHandle<unsigned int, 4294967295u, hkcdVertexGeometry::EdgeIdDiscriminant>& t)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(alloc, this, sizeof(t));
    hkArrayUtil::constructWithCopy(m_data + m_size, 1, t);
    ++m_size;
}
}   // namespace f4m_141fe7810

// @f4 0x141fe7860
namespace f4m_141fe7860 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x14175a050 (the real name: void hkArrayBase<class hknpCollisionCacheRange>::FUN_141fe7860(class hkMemoryAllocator &,class hknpCollisionCacheRange const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkBlockStreamBase
{
public:
    class Block;

    // src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseRange.h (HK_ALIGN16 on m_startBlock)
    class Range
    {
    public:
        __declspec(align(16)) Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
};

// src: PDB 1.10.155 (hknpCollisionCacheRange derives from hkBlockStreamBase::Range)
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void FUN_141fe7860(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x14175a050); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::FUN_141fe7860(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpCollisionCacheRange>::FUN_141fe7860(hkMemoryAllocator& alloc, const hknpCollisionCacheRange& t);
}   // namespace f4m_141fe7860

// @f4 0x141fe78c0
namespace f4m_141fe78c0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x14175a050 (the real name: void hkArrayBase<class hknpCollisionCacheRange>::FUN_141fe78c0(class hkMemoryAllocator &,class hknpCollisionCacheRange const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkBlockStreamBase
{
public:
    class Block;

    // src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseRange.h (HK_ALIGN16 on m_startBlock)
    class Range
    {
    public:
        __declspec(align(16)) Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
};

// src: PDB 1.10.155 (hknpCollisionCacheRange derives from hkBlockStreamBase::Range)
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void FUN_141fe78c0(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x14175a050); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::FUN_141fe78c0(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpCollisionCacheRange>::FUN_141fe78c0(hkMemoryAllocator& alloc, const hknpCollisionCacheRange& t);
}   // namespace f4m_141fe78c0

// @f4 0x141fe7920
namespace f4m_141fe7920 {
// addr: 0x1418a6030
// src: reasoned from the exported symbol name and instruction flow

class hkMemoryAllocator;

struct hkArrayUtilBase_1418a6030 {};
struct hkArrayUtil : hkArrayUtilBase_1418a6030 {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct Entry_1418a6030
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray_1418a6030
{
    Entry_1418a6030* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

void FUN_141fe7920(EntryArray_1418a6030* array, hkMemoryAllocator& allocator, const Entry_1418a6030* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(allocator, array, 0x20);

    Entry_1418a6030* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_141fe7920

// @f4 0x141fe7980
namespace f4m_141fe7980 {
struct HashSlot_141fe7980
{
    uint32_t value;
};

struct HashTable_141fe7980
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_141fe7980* slot, void* key, HashTable_141fe7980* table, int capacity, int mode);

HashSlot_141fe7980* FUN_141fe7980(HashTable_141fe7980* table, HashSlot_141fe7980* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141fe7980

// @f4 0x141fe79d0
namespace f4m_141fe79d0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141fe79d0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fe79d0
template <>
hkResult hkArrayBase<Elem_141fe79d0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141fe79d0)));
    }
    return hkResult(0);
}
}   // namespace f4m_141fe79d0

// @f4 0x141fe7a20
namespace f4m_141fe7a20 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141fe7a20 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fe7a20
template <>
hkResult hkArrayBase<Elem_141fe7a20>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141fe7a20)));
    }
    return hkResult(0);
}
}   // namespace f4m_141fe7a20

// @f4 0x141fe7a70
namespace f4m_141fe7a70 {
struct HashSlot_141fe7980;
struct HashTable_141fe7980;

struct HashSlot_141fe7a70
{
    uint32_t value;
};

struct HashTable_141fe7a70
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141fe7980*,void*,HashTable_141fe7980*,int,int);

HashSlot_141fe7a70* FUN_141fe7a70(HashTable_141fe7a70* table, HashSlot_141fe7a70* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141fe7980*)slot, key, (HashTable_141fe7980*)table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141fe7a70

// @f4 0x141fe7ac0
namespace f4m_141fe7ac0 {
struct HashSlot_141fe7980;
struct HashTable_141fe7980;

struct HashSlot_141fe7ac0
{
    uint32_t value;
};

struct HashTable_141fe7ac0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141fe7980*,void*,HashTable_141fe7980*,int,int);

HashSlot_141fe7ac0* FUN_141fe7ac0(HashTable_141fe7ac0* table, HashSlot_141fe7ac0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141fe7980*)slot, key, (HashTable_141fe7980*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141fe7ac0

// @f4 0x141fe7b10
namespace f4m_141fe7b10 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141fe7b10 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fe7b10
template <>
void hkArrayBase<Elem_141fe7b10>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141fe7b10)));
    }
    m_size = n;
}
}   // namespace f4m_141fe7b10

// @f4 0x141fe7b70
namespace f4m_141fe7b70 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141fe7b70 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fe7b70
template <>
void hkArrayBase<Elem_141fe7b70>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141fe7b70)));
    }
    m_size = n;
}
}   // namespace f4m_141fe7b70

// @f4 0x141fe7bd0
namespace f4m_141fe7bd0 {
class hkMemoryAllocator;

struct hkResult {
    int m_enum;
    hkResult() {}
    hkResult(int e) : m_enum(e) {}
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

namespace hkcdVertexGeometry {
struct Line {
    uint64_t m_data[2];
};
} // namespace hkcdVertexGeometry

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const {
        return m_capacityAndFlags & CAPACITY_MASK;
    }

    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fe7bd0
template <>
void hkArrayBase<hkcdVertexGeometry::Line>::_setSize(hkMemoryAllocator& alloc, int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int cap2 = 2 * capacity;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(hkcdVertexGeometry::Line)));
    }
    m_size = n;
}
}   // namespace f4m_141fe7bd0

// @f4 0x141fe7c30
namespace f4m_141fe7c30 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141fe7c30 {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fe7c30
template <>
void hkArrayBase<Elem_141fe7c30>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141fe7c30)));
    }
    m_size = n;
}
}   // namespace f4m_141fe7c30

// @f4 0x141fe7c90
namespace f4m_141fe7c90 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141fe7c90 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fe7c90
template <>
void hkArrayBase<Elem_141fe7c90>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141fe7c90)));
    }
    m_size = n;
}
}   // namespace f4m_141fe7c90

// @f4 0x141fe7e90
namespace f4m_141fe7e90 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe7e90)

struct hkMemoryAllocator_141fe7e90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fe7e90 {
    uint32_t f;
};

template <typename T>
struct hkArray_141fe7e90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fe7e90*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fe7e90<Elem_141fe7e90>;
}   // namespace f4m_141fe7e90

// @f4 0x141fe7ef0
namespace f4m_141fe7ef0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe7ef0)

struct hkMemoryAllocator_141fe7ef0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fe7ef0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141fe7ef0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fe7ef0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fe7ef0<Elem_141fe7ef0>;
}   // namespace f4m_141fe7ef0

// @f4 0x141fe7f50
namespace f4m_141fe7f50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe7f50)

struct hkMemoryAllocator_141fe7f50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fe7f50 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141fe7f50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fe7f50*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fe7f50<Elem_141fe7f50>;
}   // namespace f4m_141fe7f50

// @f4 0x141fe7fb0
namespace f4m_141fe7fb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe7fb0)

struct hkMemoryAllocator_141fe7fb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fe7fb0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141fe7fb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fe7fb0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fe7fb0<Elem_141fe7fb0>;
}   // namespace f4m_141fe7fb0
