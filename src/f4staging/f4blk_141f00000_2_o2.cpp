// src/f4staging/f4blk_141f00000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"
#include <type_traits>
#include <xmmintrin.h>

// @f4 0x141f02070
namespace f4m_141f02070 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141f02070 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f02070
template <>
void hkRefPtr<Obj_141f02070>::operator=(Obj_141f02070* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f02070

// @f4 0x141f02100
namespace f4m_141f02100 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141f02100 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f02100
template <>
void hkRefPtr<Obj_141f02100>::operator=(Obj_141f02100* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f02100

// @f4 0x141f02390
namespace f4m_141f02390 {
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

hkArr* target_141f02390(hkArr* self, uint32_t flags) {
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
}   // namespace f4m_141f02390

// @f4 0x141f02410
namespace f4m_141f02410 {
// src: PC_PDB_2019 0x141f02410

struct hkRefObj_141f02410 {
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

struct hkRefPtr_141f02410 {
    hkRefObj_141f02410* m_pntr;
};

hkRefPtr_141f02410* target_141f02410(hkRefPtr_141f02410* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace f4m_141f02410

// @f4 0x141f02480
namespace f4m_141f02480 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f017b0(void* self);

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

hkObj* target_141f02480(hkObj* self, uint32_t flags) {
    FUN_141f017b0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xda8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f02480

// @f4 0x141f024e0
namespace f4m_141f024e0 {
// src: placeholder name FUN_141f024e0 (scalar deleting destructor of an hkReferencedObject-derived class; shape from local disassembly)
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
struct hkDerivedStub_141f024e0 {
    void *vtable; short pad8; unsigned short memSizeAndFlags;
    char *m_data; int m_size; int m_capacityAndFlags;
};
void *FUN_141f024e0(hkDerivedStub_141f024e0 *self, unsigned int flags)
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
}   // namespace f4m_141f024e0

// @f4 0x141f02580
namespace f4m_141f02580 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141efb750(void* self);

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

hkObj* target_141f02580(hkObj* self, uint32_t flags) {
    FUN_141efb750(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f02580

// @f4 0x141f025e0
namespace f4m_141f025e0 {
// src: PDB 1.10.155
struct hkcdPlanarGeometryPolygonCollection { struct PolygonIdDiscriminant {}; };
template <class T, int Z, class D> struct hkHandle { T m_value; };

struct hkResult {
    int m_enum;
    hkResult(int e) : m_enum(e) {}
};

class hkMemoryAllocator;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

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
    void _append_141f025e0(hkMemoryAllocator& alloc, const T* t, int numtoinsert);
};

template <>
void hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::_append_141f025e0(hkMemoryAllocator& alloc, const hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>* t, int numtoinsert) {
    int newSize = m_size + numtoinsert;
    if (newSize > getCapacity()) {
        _reserve(alloc, newSize);
    }
    hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>* dst = m_data + m_size;
    for (int i = 0; i < numtoinsert; ++i) {
        dst[i] = t[i];
    }
    m_size = newSize;
}
}   // namespace f4m_141f025e0

// @f4 0x141f02770
namespace f4m_141f02770 {
// src: reasoned from the slab allocation fast path
struct hkStackAllocatorAccess : hkLifoAllocator
{
    static inline void* allocateAligned(hkLifoAllocator& stack, int numBytes)
    {
        void* hkLifoAllocator::* const cursor = &hkStackAllocatorAccess::m_cur;
        const int hkLifoAllocator::* const slabSize = &hkStackAllocatorAccess::m_slabSize;
        void* hkLifoAllocator::* const end = &hkStackAllocatorAccess::m_end;
        void* (hkLifoAllocator::* const allocateSlab)(int) =
            &hkStackAllocatorAccess::allocateFromNewSlab;

        const int alignedBytes = (numBytes + 127) & ~127;
        void* buffer = stack.*cursor;
        void* next = static_cast<char*>(buffer) + alignedBytes;
        if (alignedBytes <= stack.*slabSize && next <= stack.*end)
        {
            stack.*cursor = next;
        }
        else
        {
            buffer = (stack.*allocateSlab)(alignedBytes);
        }
        return buffer;
    }
};

// src: PC_PDB_2019 (local storage layout and destructor signature)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline void initialize(int capacity)
    {
        m_initialCapacity = capacity;
        T* buffer = capacity ? static_cast<T*>(hkStackAllocatorAccess::allocateAligned(
                                   hkMemoryRouter::getInstance().stack(),
                                   capacity * static_cast<int>(sizeof(T))))
                             : 0;
        this->m_data = buffer;
        m_localMemory = buffer;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

private:
    T* m_localMemory;
    int m_initialCapacity;
};

template <typename Array>
struct hkBitFieldStorage
{
    ~hkBitFieldStorage();

    Array m_words;
    int m_numBits;
};

// src: PC_PDB_2019 (nested slot and handle types)
class hkcdPlanarSolid
{
public:
    struct ArrayIdDiscriminant;

    struct ArraySlot
    {
        unsigned int m_nodeId;
        unsigned int m_flags;
    };
};

// src: reasoned from the free-list link and array element stride
template <typename T>
struct hkFreeListArrayElement
{
    union
    {
        T m_value;
        int m_next;
    };
};

template <typename T>
struct hkDefaultFreeListArrayOperations;

// src: PC_PDB_2019 0x141f02770
template <typename T, typename Id, int Growth, typename Operations>
struct hkFreeListArray
{
private:
    void _clear(hkTrait::TraitBool<false>);

    hkArray<hkFreeListArrayElement<T>, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};

template <>
void hkFreeListArray<hkcdPlanarSolid::ArraySlot,
                     hkHandle<unsigned int, 0xffffffffu, hkcdPlanarSolid::ArrayIdDiscriminant>,
                     128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> >::_clear(
    hkTrait::TraitBool<false>)
{
    const int numBits = m_elements.getSize();
    typedef hkBitFieldStorage<hkLocalArray<unsigned int> > BitField;
    std::aligned_storage<sizeof(BitField), __alignof(BitField)>::type storage;
    BitField& isElementFree = *::new (&storage) BitField;
    const int numWords = (numBits + 31) >> 5;
    isElementFree.m_words.initialize(numWords);
    isElementFree.m_numBits = numBits;
    unsigned int* words = isElementFree.m_words.begin();
    if (isElementFree.m_words.getCapacity() < numWords)
    {
        isElementFree.m_words.reserve(numWords);
        words = isElementFree.m_words.begin();
    }
    isElementFree.m_words.setSizeUnchecked(numWords);
    if (numWords - 1 >= 0)
    {
        hkString::memSet4(words, 0, numWords);
        words = isElementFree.m_words.begin();
    }

    while (m_firstFree != -1)
    {
        const hkLong index = m_firstFree;
        const int bit = static_cast<int>(index) & 31;
        words[index >> 5] |= 1u << bit;
        m_firstFree = m_elements[m_firstFree].m_next;
        if (m_firstFree != -1)
            words = isElementFree.m_words.begin();
    }

    m_elements.setSizeUnchecked(0);
    isElementFree.~BitField();
}
}   // namespace f4m_141f02770

// @f4 0x141f028c0
namespace f4m_141f028c0 {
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

void FUN_141f028c0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141f028c0

// @f4 0x141f02920
namespace f4m_141f02920 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f02920)

struct hkMemoryAllocator_141f02920 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f02920 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_141f02920 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f02920& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141f02920<Elem_141f02920>;
}   // namespace f4m_141f02920

// @f4 0x141f02980
namespace f4m_141f02980 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f02980)

struct hkMemoryAllocator_141f02980 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f02980 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_141f02980 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f02980& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141f02980<Elem_141f02980>;
}   // namespace f4m_141f02980

// @f4 0x141f029e0
namespace f4m_141f029e0 {
// Havok's memory allocator interface.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <typename T>
    void _bufFree(void* p, int numElem)
    {
        bufFree(p, numElem * int(sizeof(T)));
    }
};

// A typed integer handle with a reserved invalid value.
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
};

class hkcdVertexGeometry {
public:
    class VPolygonCollectionBase {
    public:
        struct VPolygonIdDiscriminant;
    };
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its buffer unless the buffer is not the array's to free.  src: PC_PDB_2019 0x141f029e0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_141f029e0

// @f4 0x141f02a40
namespace f4m_141f02a40 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f02a40)

struct hkMemoryAllocator_141f02a40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f02a40 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_141f02a40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f02a40& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141f02a40<Elem_141f02a40>;
}   // namespace f4m_141f02a40

// @f4 0x141f02aa0
namespace f4m_141f02aa0 {
// src: PC_PDB_2019 0x141f02aa0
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

namespace hkcdPlanarCsgOperand
{
	class GeomSource
	{
	public:
		~GeomSource();

		char m_pad[24];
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

// src: PC_PDB_2019 0x141f02aa0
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

template class hkArrayBase<hkcdPlanarCsgOperand::GeomSource>;
}   // namespace f4m_141f02aa0

// @f4 0x141f02b30
namespace f4m_141f02b30 {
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

void FUN_141f02b30(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141f02b30

// @f4 0x141f02b90
namespace f4m_141f02b90 {
// src: PC_PDB_2019 0x141571400 (twin 0x141f02b90)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_141f02b90 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f02b90 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~Elem_141f02b90() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f02b90*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayBase_141f02b90 {
    Elem_141f02b90* m_data;
    int m_size;
    int m_capacityAndFlags;

    void FUN_141f02b90(hkMemoryAllocator_141f02b90& alloc) {
        Elem_141f02b90* p = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            p[i].~Elem_141f02b90();
        }
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(Elem_141f02b90)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

void call_141f02b90(hkArrayBase_141f02b90* a, hkMemoryAllocator_141f02b90& alloc) {
    a->FUN_141f02b90(alloc);
}
}   // namespace f4m_141f02b90

// @f4 0x141f02c60
namespace f4m_141f02c60 {
struct hkReferencedObject_141f02c60 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141f02c60 {
    const hkReferencedObject_141f02c60* m_pntr;
    ~hkRefPtr_141f02c60() {
        const hkReferencedObject_141f02c60* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator_141f02c60 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_141f02c60 {
    hkRefPtr_141f02c60* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f02c60& alloc);
};

// src: PC_PDB_2019 0x141f02c60
void hkArrayBase_141f02c60::_clearAndDeallocate(hkMemoryAllocator_141f02c60& alloc) {
    hkRefPtr_141f02c60* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141f02c60();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_141f02c60));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141f02c60

// @f4 0x141f02d30
namespace f4m_141f02d30 {
struct Entry
{
    uint64_t value;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void FUN_1414d7200(void* allocator, void* array, int entrySize);

Entry* FUN_141f02d30(Array* array, void* allocator)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(allocator, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->value = 0;
    return array->entries + array->count++;
}
}   // namespace f4m_141f02d30

// @f4 0x141f02d90
namespace f4m_141f02d90 {
struct Entry
{
    uint64_t value;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void FUN_1414d7200(void* allocator, void* array, int entrySize);

Entry* FUN_141f02d90(Array* array, void* allocator)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(allocator, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->value = 0;
    return array->entries + array->count++;
}
}   // namespace f4m_141f02d90

// @f4 0x141f02df0
namespace f4m_141f02df0 {
struct Entry
{
    uint64_t value;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void FUN_1414d7200(void* allocator, void* array, int entrySize);

Entry* FUN_141f02df0(Array* array, void* allocator)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(allocator, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->value = 0;
    return array->entries + array->count++;
}
}   // namespace f4m_141f02df0

// @f4 0x141f02e50
namespace f4m_141f02e50 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

template <class TYPE, TYPE INVALID_VALUE, class DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkcdPlanarGeometryPolygonCollection
{
public:
    struct PolygonIdDiscriminant
    {
    };
};

// src: PC_PDB_2019 0x141f02e50
template <>
void hkArrayBase<hkHandle<unsigned int, 0x0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::_pushBack(hkMemoryAllocator& alloc, hkHandle<unsigned int, 0x0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkHandle<unsigned int, 0x0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>)));
    hkArrayUtil::constructWithCopy<hkHandle<unsigned int, 0x0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace f4m_141f02e50

// @f4 0x141f02ea0
namespace f4m_141f02ea0 {
// src: PC_PDB_2019 0x141f02ea0 (hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::_pushBack); body follows the Havok hkArrayBase template.

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
	virtual ~hkReferencedObject();

	void addReference() const
	{
		if (m_memSizeAndFlags != 0)
		{
			long oldValue;
			long newValue;
			do
			{
				oldValue = m_countAndSize;
				newValue = ((oldValue + 1) ^ oldValue) & 0xffff ^ oldValue;
			} while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
		}
	}

	union
	{
		mutable volatile long m_countAndSize;   // 08
		struct
		{
			short m_referenceCount;             // 08
			unsigned short m_memSizeAndFlags;   // 0a
		};
	};
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
	hkRefPtr(const hkRefPtr& rp)
	{
		if (rp.m_pntr)
			rp.m_pntr->addReference();
		m_pntr = rp.m_pntr;
	}

	T* m_pntr;
};

// src: Havok (hkcdPlanarGeometry)
class hkcdPlanarGeometry : public hkReferencedObject
{
};

// src: PC_PDB_2019 (hkcdPlanarCsgOperand::GeomSource)
class hkcdPlanarCsgOperand
{
public:
	struct GeomSource
	{
		hkRefPtr<hkcdPlanarGeometry> m_geometry;   // 00
		int m_materialOffset;                      // 08
		int m_numMaterialIds;                      // 0c
		unsigned int m_flipPolygons;               // 10
	};
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3fffffff };

	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	void _pushBack(hkMemoryAllocator& alloc, const T& t);

	T* m_data;                 // 00
	int m_size;                // 08
	int m_capacityAndFlags;    // 0c
};

template <class T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == getCapacity())
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	new (m_data + m_size) T(t);
	m_size++;
}

template void hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::_pushBack(hkMemoryAllocator& alloc, const hkcdPlanarCsgOperand::GeomSource& t);
}   // namespace f4m_141f02ea0

// @f4 0x141f02f40
namespace f4m_141f02f40 {
struct HashSlot_141f02f40
{
    uint32_t value;
};

struct HashTable_141f02f40
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_141f02f40* slot, void* key, HashTable_141f02f40* table, int capacity, int mode);

HashSlot_141f02f40* FUN_141f02f40(HashTable_141f02f40* table, HashSlot_141f02f40* slot, void* key, int capacity)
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
}   // namespace f4m_141f02f40

// @f4 0x141f02f90
namespace f4m_141f02f90 {
struct HashSlot_141f02f40;
struct HashTable_141f02f40;

struct HashSlot_141f02f90
{
    uint32_t value;
};

struct HashTable_141f02f90
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141f02f40*,void*,HashTable_141f02f40*,int,int);

HashSlot_141f02f90* FUN_141f02f90(HashTable_141f02f90* table, HashSlot_141f02f90* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141f02f40*)slot, key, (HashTable_141f02f40*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f02f90

// @f4 0x141f02fe0
namespace f4m_141f02fe0 {
struct HashSlot_141f02f40;
struct HashTable_141f02f40;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141f02f40*,void*,HashTable_141f02f40*,int,int);

HashSlot* FUN_141f02fe0(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141f02f40*)slot, key, (HashTable_141f02f40*)table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f02fe0
