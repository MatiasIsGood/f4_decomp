// src/f4staging/f4blk_141680000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14168e020
namespace f4m_14168e020 {
class Object_14168eb90;

extern Object_14168eb90 DAT_14382a4d0;

class Allocator_14168e020 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int32_t* byteSize);
    virtual void unk20(void* block, int32_t byteSize);
};

static inline Allocator_14168e020* GlobalAllocator_14168e020()
{
    return reinterpret_cast<Allocator_14168e020*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0));
}

struct Object_14168e020 {
    uint32_t* data;          
    int32_t count;           
    int32_t capacity;        
    int32_t unk10;           
    int32_t unk14;           
};

Object_14168e020* FUN_14168e020(Object_14168e020* destination, const Object_14168e020* source)
{
    int32_t available = destination->capacity & 0x3fffffff;
    if (available < source->count) {
        if (destination->capacity >= 0)
            GlobalAllocator_14168e020()->unk20(destination->data, available * 4);

        int32_t byteSize = source->count * 4;
        destination->data = static_cast<uint32_t*>(GlobalAllocator_14168e020()->unk18(&byteSize));
        destination->capacity = byteSize / 4;
    }

    int32_t count = source->count;
    uint32_t* destinationData = destination->data;
    destination->count = count;
    uint32_t* sourceData = source->data;
    for (int32_t i = 0; i < count; ++i)
        destinationData[i] = sourceData[i];
    destination->unk10 = source->unk10;
    destination->unk14 = source->unk14;
    return destination;
}
}   // namespace f4m_14168e020

// @f4 0x14168e1a0
namespace f4m_14168e1a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14168dae0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_14168e1a0(void* self, uint32_t flags) {
    FUN_14168dae0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace f4m_14168e1a0

// @f4 0x14168e1f0
namespace f4m_14168e1f0 {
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

hkArr* target_14168e1f0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x40);
    }
    return self;
}
}   // namespace f4m_14168e1f0

// @f4 0x14168e270
namespace f4m_14168e270 {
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

hkArr* target_14168e270(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_14168e270

// @f4 0x14168e2f0
namespace f4m_14168e2f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14168dc70(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_14168e2f0(void* self, uint32_t flags) {
    FUN_14168dc70(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x58);
    }
    return self;
}
}   // namespace f4m_14168e2f0

// @f4 0x14168e340
namespace f4m_14168e340 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14168dcf0(void* self);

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

hkObj* target_14168e340(hkObj* self, uint32_t flags) {
    FUN_14168dcf0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14168e340

// @f4 0x14168e3a0
namespace f4m_14168e3a0 {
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

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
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

    // src: PC_PDB_2019 0x14168e3a0
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert)
    {
        const int newsize = m_size + numtoinsert;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkArrayUtil::copy<T>(m_data + m_size, a, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<unsigned int>::_append(hkMemoryAllocator& alloc, const unsigned int* a, int numtoinsert);
}   // namespace f4m_14168e3a0

// @f4 0x14168e440
namespace f4m_14168e440 {
// src: PDB 1.10.155

struct hkResult {
    int m_enum;
    hkResult(int e) : m_enum(e) {}
};

class hkMemoryAllocator;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

struct hkcdSimdTree { struct __declspec(align(16)) Node { float m[28]; }; };

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline void _reserve(hkMemoryAllocator& alloc, int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int req = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, req, sizeof(T));
        }
    }
    void _append_14168e440(hkMemoryAllocator& alloc, const T* t, int numtoinsert);
};

template <>
void hkArrayBase<hkcdSimdTree::Node>::_append_14168e440(hkMemoryAllocator& alloc, const hkcdSimdTree::Node* t, int numtoinsert) {
    int newSize = m_size + numtoinsert;
    if (newSize > getCapacity()) {
        _reserve(alloc, newSize);
    }
    hkcdSimdTree::Node* dst = m_data + m_size;
    for (int i = 0; i < numtoinsert; ++i) {
        ::new (dst + i) hkcdSimdTree::Node(t[i]);
    }
    m_size = newSize;
}
}   // namespace f4m_14168e440

// @f4 0x14168e520
namespace f4m_14168e520 {
// src: PC_PDB_2019 0x14168e520

struct hkMemoryAllocator_14168e520 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_14168e520 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_14168e520(hkArrayBase_14168e520* self, hkMemoryAllocator_14168e520* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_14168e520

// @f4 0x14168e570
namespace f4m_14168e570 {
// src: PC_PDB_2019 0x141571400 (twin 0x14168e570)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_14168e570 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14168e570 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    uint64_t f[6];

    ~Elem_14168e570() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168e570*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayBase_14168e570 {
    Elem_14168e570* m_data;
    int m_size;
    int m_capacityAndFlags;

    void FUN_14168e570(hkMemoryAllocator_14168e570& alloc) {
        Elem_14168e570* p = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            p[i].~Elem_14168e570();
        }
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(Elem_14168e570)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

void call_14168e570(hkArrayBase_14168e570* a, hkMemoryAllocator_14168e570& alloc) {
    a->FUN_14168e570(alloc);
}
}   // namespace f4m_14168e570

// @f4 0x14168e640
namespace f4m_14168e640 {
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
    // src: PC_PDB_2019 0x14168e640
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

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdDynamicTree
{
    struct DynamicStorage16
    {
        typedef unsigned short Index;
    };

    struct DynamicStorage32
    {
        typedef unsigned int Index;
    };

    template<typename DynamicStorage32AGE>
    struct Tree : public DynamicStorage32AGE
    {
        typedef typename DynamicStorage32AGE::Index Index;

        // A pending node of the surface-area-heuristic build.
        struct SAHTask
        {
            hkArray<Index, hkContainerHeapAllocator> m_indices;
            unsigned int                             unk10;
            unsigned int                             unk14;
        };
    };
}

template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_14168e640

// @f4 0x14168e710
namespace f4m_14168e710 {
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
    // src: PC_PDB_2019 0x14168e710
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

namespace hkcdDynamicTree { 
struct CodecRawUint
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
} 

template hkcdDynamicTree::CodecRawUint* hkArrayBase<hkcdDynamicTree::CodecRawUint>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_14168e710

// @f4 0x14168e780
namespace f4m_14168e780 {
class hkMemoryAllocator;

struct hkContainerHeapAllocator
{
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

namespace hkcdStaticTree
{
    struct DynamicStorage6;
    struct Codec3Axis6;

    template <class Storage>
    struct Tree
    {
        typedef __m128 Vec16;

        __declspec(align(16)) struct NodeContext
        {
            Vec16 m_part0;
            Vec16 m_part1;
            unsigned int m_e;
            __declspec(align(16)) const Codec3Axis6* m_node;
        };
    };
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
public:
    void _pushBack(hkMemoryAllocator& alloc, const Element& t);
};

// src: PC_PDB_2019 0x14168e780
template <>
void hkArrayBase<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>::_pushBack(hkMemoryAllocator& alloc, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& t)
{
    typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext;
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(NodeContext));
    }
    NodeContext* dest = m_data + m_size;
    dest->m_part0 = t.m_part0;
    dest->m_part1 = t.m_part1;
    dest->m_e = t.m_e;
    dest->m_node = t.m_node;
    ++m_size;
}
}   // namespace f4m_14168e780

// @f4 0x14168e7f0
namespace f4m_14168e7f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    int m0; // +0x0
};

void FUN_1414d7140(void*, void*, Object*, int, int);

void* FUN_14168e7f0(Object* apArg1, Object2* apArg2, void* apArg3, int apArg4)
{
    if (((int)(apArg1->mc & 0x3fffffff)) < apArg4)
    {
        FUN_1414d7140(apArg2, apArg3, apArg1, (apArg4 < ((int)((apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff))) ? (apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff) : apArg4), 0x30);
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_14168e7f0

// @f4 0x14168e840
namespace f4m_14168e840 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_14168e840 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x14168e840
template <>
hkResult hkArrayBase<Elem_14168e840>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_14168e840)));
    }
    return hkResult(0);
}
}   // namespace f4m_14168e840

// @f4 0x14168e890
namespace f4m_14168e890 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_14168e890 {
    uint8_t unk00[24];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x14168e890
template <>
hkResult hkArrayBase<Elem_14168e890>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_14168e890)));
    }
    return hkResult(0);
}
}   // namespace f4m_14168e890

// @f4 0x14168e8e0
namespace f4m_14168e8e0 {
struct HashSlot_14168e8e0
{
    uint32_t value;
};

struct HashTable_14168e8e0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_14168e8e0* slot, void* key, HashTable_14168e8e0* table, int capacity, int mode);

HashSlot_14168e8e0* FUN_14168e8e0(HashTable_14168e8e0* table, HashSlot_14168e8e0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        FUN_1414d7140(slot, key, table, capacity, 0x30);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14168e8e0

// @f4 0x14168ea70
namespace f4m_14168ea70 {
namespace hkcdDynamicTree {

struct AnisotropicMetric {};

struct CodecRawUint {
    uint32_t m_next;
    uint32_t m_pad[11];
};

template <class T, class Allocator>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacity;
};

template <int N, class Metric, class Codec>
struct DynamicStorage;

template <>
struct DynamicStorage<0, AnisotropicMetric, CodecRawUint> : AnisotropicMetric {
    hkArray<CodecRawUint, int> m_nodes;
    uint32_t m_firstFree;

    uint32_t allocateNode();
};

}

struct hkResult {
    int m_value;
};

extern "C" hkResult FUN_141696c00(hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>* storage, hkResult* result, int count);

// src: PC_PDB_2019 0x14168ea70
uint32_t hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>::allocateNode()
{
    hkResult reserveResult;
    if (m_firstFree == 0)
        FUN_141696c00(this, &reserveResult, 1);

    int newNode = static_cast<int>(m_firstFree);
    m_firstFree = m_nodes.m_data[newNode].m_next;
    return static_cast<uint32_t>(newNode);
}
}   // namespace f4m_14168ea70

// @f4 0x14168eb90
namespace f4m_14168eb90 {
class Object_14168eb90 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_14168eb90 DAT_14382a4d0;

struct RecordBuffer_14168eb90 {
    void* data;
    uint32_t field08;
    int32_t count;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
    uint32_t unk1c;
    uint32_t field20;
};

void FUN_14168eb90(RecordBuffer_14168eb90* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 48;
        Object_14168eb90* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->field10 = 0;
    *(uint64_t*)&buffer->unk1c = 0;
    buffer->field18 = 0;
}
}   // namespace f4m_14168eb90

// @f4 0x14168ec00
namespace f4m_14168ec00 {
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
    // src: PC_PDB_2019 0x14168ec00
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

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdDynamicTree
{
    struct DynamicStorage16
    {
        typedef unsigned short Index;
    };

    struct DynamicStorage32
    {
        typedef unsigned int Index;
    };

    struct DynamicStoragePtr
    {
        typedef unsigned __int64 Index;
    };

    template<typename DynamicStorage32AGE>
    struct Tree : public DynamicStorage32AGE
    {
        typedef typename DynamicStorage32AGE::Index Index;

        // A bin of the surface-area-heuristic build.
        struct SAHBin
        {
            hkArray<Index, hkContainerHeapAllocator> m_indices;
            hkAabb                                   m_aabb;
            uint64_t                                 unk30;
            uint64_t                                 unk38;
        };
    };
}

template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin>::clear();
}   // namespace f4m_14168ec00

// @f4 0x14168eca0
namespace f4m_14168eca0 {
// src: PC_PDB_2019 0x14168eca0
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

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct MinMaxLevel_14168eca0
{
	hkArray<int, hkContainerHeapAllocator> m_nodes;
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14168eca0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<MinMaxLevel_14168eca0>;
}   // namespace f4m_14168eca0

// @f4 0x14168ed30
namespace f4m_14168ed30 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14168ed30)

struct hkMemoryAllocator_14168ed30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14168ed30 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_14168ed30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14168ed30() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168ed30*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14168ed30<Elem_14168ed30>;
}   // namespace f4m_14168ed30

// @f4 0x14168ed90
namespace f4m_14168ed90 {
// src: PC_PDB_2019 0x141572400 (twin 0x14168ed90)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_14168ed90 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_14168ed90 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    uint32_t f10;
    uint32_t f14;
    uint32_t f18;
    uint32_t f1c;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
    uint32_t f2c;
    uint32_t f30;
    uint32_t f34;
    uint32_t f38;
    uint32_t f3c;

    ~InnerArr_14168ed90() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168ed90*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_14168ed90 {
    InnerArr_14168ed90* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14168ed90();
};

hkArray_14168ed90::~hkArray_14168ed90() {
    InnerArr_14168ed90* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_14168ed90();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_14168ed90*>(&DAT_14382a4d0)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_14168ed90)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14168ed90

// @f4 0x14168ee50
namespace f4m_14168ee50 {
// src: PC_PDB_2019 0x14168ee50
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

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem_14168ee50
{
	hkArray<int, hkContainerHeapAllocator> m_nodes;
	char m_pad[8];
};

template <typename T, typename A>
class hkArrOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrOut();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x14168ee50
template <typename T, typename A>
void hkArrOut<T, A>::clearAndDeallocate()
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

// src: PC_PDB_2019 0x14168ee50
template <typename T, typename A>
hkArrOut<T, A>::~hkArrOut()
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

template void hkArrOut<Elem_14168ee50, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_14168ee50

// @f4 0x14168ef10
namespace f4m_14168ef10 {
// src: PC_PDB_2019 0x140060630 (twin 0x14168ef10)

struct hkMemoryAllocator_14168ef10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_14168ef10 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_14168ef10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168ef10*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14168ef10<Elem_14168ef10>;
}   // namespace f4m_14168ef10

// @f4 0x14168ef70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14168ef70 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Number of bits set in a 4-bit comparison mask.
extern const int DAT_142dcb9d0[16];

namespace hkcdSimdTreeUtils
{
	// Sorts the keys in decreasing order and applies the same permutation to the values.
	__forceinline void sort(hkVector4f& keys, hkIntVectorParameter vIn, hkIntVector* __restrict vOut)
	{
		{
			hkVector4f a; a.setPermutation<hkVectorPermutation::XXZZ>(keys);
			hkVector4f b; b.setPermutation<hkVectorPermutation::YYWW>(keys);
			const hkVector4fComparison swap = a.less(b);
			hkVector4f sk; sk.setPermutation<hkVectorPermutation::YXWZ>(keys);
			hkIntVector sv; sv.setPermutation<hkVectorPermutation::YXWZ>(vIn);
			keys.setSelect(swap, sk, keys);
			vOut->setSelect(swap, sv, vIn);
		}
		{
			hkVector4f a; a.setPermutation<hkVectorPermutation::XYXY>(keys);
			hkVector4f b; b.setPermutation<hkVectorPermutation::ZWZW>(keys);
			const hkVector4fComparison swap = a.less(b);
			hkVector4f sk; sk.setPermutation<hkVectorPermutation::ZWXY>(keys);
			hkIntVector sv; sv.setPermutation<hkVectorPermutation::ZWXY>(*vOut);
			keys.setSelect(swap, sk, keys);
			vOut->setSelect(swap, sv, *vOut);
		}
		{
			hkVector4f a; a.setPermutation<hkVectorPermutation::XYYW>(keys);
			hkVector4f b; b.setPermutation<hkVectorPermutation::XZZW>(keys);
			const hkVector4fComparison swap = a.less(b);
			hkVector4f sk; sk.setPermutation<hkVectorPermutation::XZYW>(keys);
			hkIntVector sv; sv.setPermutation<hkVectorPermutation::XZYW>(*vOut);
			keys.setSelect(swap, sk, keys);
			vOut->setSelect(swap, sv, *vOut);
		}
	}

	struct CompactAndCount_GenericSimd
	{
		static int compactAndCount(hkVector4fComparisonParameter comp, hkIntVectorParameter vIn, hkIntVector* __restrict vOut);
	};
}

// Moves the selected lanes of vIn to the front of vOut, keeping their order, and returns how many there are.
// src: PC_PDB_2019 0x14168ef70
int hkcdSimdTreeUtils::CompactAndCount_GenericSimd::compactAndCount(hkVector4fComparisonParameter comp, hkIntVectorParameter vIn, hkIntVector* __restrict vOut)
{
	hkVector4f keys = hkVector4f::getConstant<HK_QUADREAL_8421>();
	keys.zeroIfFalse(comp);
	sort(keys, vIn, vOut);
	return DAT_142dcb9d0[comp.getMask()];
}
}   // namespace f4m_14168ef70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
