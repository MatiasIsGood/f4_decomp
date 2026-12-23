// src/f4staging/f4blk_141f60000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f6a1e0
namespace f4m_141f6a1e0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141f6a1e0(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f6a1e0

// @f4 0x141f6a210
namespace f4m_141f6a210 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_141f6a210(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace f4m_141f6a210

// @f4 0x141f6a250
namespace f4m_141f6a250 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141f6a250(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f6a250

// @f4 0x141f6a2b0
namespace f4m_141f6a2b0 {
extern "C" void* DAT_142c175d0;
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_14382a4d0;

struct Cls_141f6a2b0 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" Cls_141f6a2b0* FUN_141f6a2b0(Cls_141f6a2b0* self, uint32_t flags)
{
    uint32_t r8d = self->unk0c;
    self->unk08 = 0;
    if (static_cast<int32_t>(r8d) >= 0) {
        void* rdx = self->unk00;
        void** vtbl = *reinterpret_cast<void***>(&DAT_14382a4d0);
        r8d &= 0x3fffffffU;
        r8d += r8d;
        reinterpret_cast<void(*)(void*, void*, uint32_t)>(vtbl[4])(&DAT_14382a4d0, rdx, r8d);
    }
    self->unk00 = nullptr;
    self->unk0c = 0x80000000U;
    if (flags & 1) {
        void* tls = reinterpret_cast<void*(*)(uint32_t)>(DAT_142c175d0)(DAT_145b02960);
        void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, Cls_141f6a2b0*, uint32_t)>(vtbl[2])(obj, self, 0x10);
    }
    return self;
}
}   // namespace f4m_141f6a2b0

// @f4 0x141f6a330
namespace f4m_141f6a330 {
void FUN_141f69ff0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSLimbCycleModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSLimbCycleModifier(void* object, uint32_t flags) {
    FUN_141f69ff0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 168 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f6a330

// @f4 0x141f6a390
namespace f4m_141f6a390 {
// Havok memory allocator interface; slot 4 frees a buffer of a known size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator (hkContainerHeapAllocator::s_alloc).
extern hkMemoryAllocator DAT_14382a4d0;

enum
{
    CAPACITY_MASK = 0x3fffffff,
    DONT_DEALLOCATE_FLAG = 0x80000000
};

// hkArray<hkInt16>: frees its buffer to the container heap when destroyed.
struct Int16Array
{
    int16_t* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    ~Int16Array()
    {
        hkMemoryAllocator& allocator = DAT_14382a4d0;
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(int16_t));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

// hkArray<hkArray<hkInt16>> with an explicitly supplied allocator.
struct Int16ArrayArray
{
    Int16Array* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    void FUN_141f6a390(hkMemoryAllocator& allocator);
};

// Destroys every element (last first), then returns the buffer to allocator unless it is not owned.
void Int16ArrayArray::FUN_141f6a390(hkMemoryAllocator& allocator)
{
    Int16Array* items = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        items[i].~Int16Array();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(Int16Array));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141f6a390

// @f4 0x141f6a460
namespace f4m_141f6a460 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_141f6a460(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141f6a460

// @f4 0x141f6a4b0
namespace f4m_141f6a4b0 {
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
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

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

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141f6a4b0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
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
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

template void hkArrayBase<hkArray<short, hkContainerHeapAllocator> >::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141f6a4b0

// @f4 0x141f6a5b0
namespace f4m_141f6a5b0 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkShortArray_141f6a5b0
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(uint16_t));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    uint16_t* m_data;                   // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
};

struct ArrayHolder_141f6a5b0
{
    hkShortArray_141f6a5b0* m_data;     // 0x00
    int m_size;                         // 0x08

    void FUN_141f6a5b0();
};

void ArrayHolder_141f6a5b0::FUN_141f6a5b0()
{
    hkShortArray_141f6a5b0* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i]._clearAndDeallocate();
    m_size = 0;
}
}   // namespace f4m_141f6a5b0

// @f4 0x141f6a650
namespace f4m_141f6a650 {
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


// src: PC_PDB_2019 0x141f6a650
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

// src: PC_PDB_2019 0x141f6a650
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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

template void hkArray<hkArray<short, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141f6a650

// @f4 0x141f6a8d0
namespace f4m_141f6a8d0 {
extern __m128 DAT_142db9e00;
extern __m128 DAT_142db9e80;
extern __m128 DAT_142db9eb0;
extern __m128 DAT_142db9e30;
extern __m128 DAT_142ea5470;
extern __m128 DAT_142ea5480;
extern __m128 DAT_142ea5490;
extern __m128 DAT_142ea54a0;
extern __m128 DAT_142ea54b0;
extern __m128 DAT_142ea54c0;

// Four-lane arcsine: polynomial on |x| <= 0.5, half-angle identity above it.
// src: Havok 2014.1.0 SDK (hkSseMathFuncs.inl, quadAsin)
__m128 FUN_141f6a8d0(const __m128* input) {
    __m128 a = _mm_andnot_ps(DAT_142db9e00, *input);
    a = _mm_min_ps(DAT_142db9e80, a);
    __m128 sign = _mm_and_ps(DAT_142db9e00, *input);

    __m128 lessLimit = _mm_cmplt_ps(a, DAT_142ea5470);

    __m128 zGT = _mm_mul_ps(DAT_142db9eb0, _mm_sub_ps(DAT_142db9e80, a));
    __m128 xGT = _mm_sqrt_ps(zGT);

    __m128 xLE = a;
    __m128 zLE = _mm_mul_ps(xLE, xLE);

    __m128 rangeMask = _mm_cmpgt_ps(a, DAT_142db9eb0);
    __m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
    __m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));

    __m128 zz = _mm_mul_ps(DAT_142ea5480, z);
    zz = _mm_add_ps(DAT_142ea5490, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(DAT_142ea54a0, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(DAT_142ea54b0, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(DAT_142ea54c0, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_mul_ps(zz, x);
    zz = _mm_add_ps(zz, x);

    __m128 zzGT = _mm_add_ps(zz, zz);
    zzGT = _mm_sub_ps(DAT_142db9e30, zzGT);
    zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));

    zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));

    return _mm_xor_ps(zz, sign);
}
}   // namespace f4m_141f6a8d0

// @f4 0x141f6a9d0
namespace f4m_141f6a9d0 {
extern const __m128 DAT_142db9e80;
extern const __m128 DAT_142db9e00;
extern const __m128 DAT_142ea5480;
extern const __m128 DAT_142db9eb0;
extern const __m128 DAT_142ea5470;
extern const __m128 DAT_142db9e30;
extern const __m128 DAT_142ea5490;
extern const __m128 DAT_142ea54a0;
extern const __m128 DAT_142ea54b0;
extern const __m128 DAT_142ea54c0;

// Four-wide polynomial approximation with a half-angle reduction above one half.
__m128 FUN_141f6a9d0(__m128 value)
{
    __m128 magnitude = _mm_min_ps(DAT_142db9e80, _mm_andnot_ps(DAT_142db9e00, value));
    __m128 sign = _mm_and_ps(value, DAT_142db9e00);
    __m128 reduced = _mm_mul_ps(_mm_sub_ps(DAT_142db9e80, magnitude), DAT_142db9eb0);
    __m128 isSmall = _mm_cmplt_ps(magnitude, DAT_142ea5470);
    __m128 isLarge = _mm_cmplt_ps(DAT_142db9eb0, magnitude);
    __m128 root = _mm_sqrt_ps(reduced);
    __m128 x = _mm_or_ps(_mm_and_ps(root, isLarge), _mm_andnot_ps(isLarge, magnitude));
    __m128 y = _mm_or_ps(_mm_andnot_ps(isLarge, _mm_mul_ps(magnitude, magnitude)), _mm_and_ps(isLarge, reduced));
    __m128 poly = _mm_mul_ps(DAT_142ea5480, y);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142ea5490), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142ea54a0), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142ea54b0), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142ea54c0), y);
    __m128 result = _mm_add_ps(_mm_mul_ps(poly, x), x);
    __m128 folded = _mm_or_ps(_mm_and_ps(_mm_sub_ps(DAT_142db9e30, _mm_add_ps(result, result)), isLarge), _mm_andnot_ps(isLarge, result));
    __m128 selected = _mm_or_ps(_mm_andnot_ps(isSmall, folded), _mm_and_ps(isSmall, magnitude));
    return _mm_sub_ps(DAT_142db9e30, _mm_xor_ps(selected, sign));
}
}   // namespace f4m_141f6a9d0

// @f4 0x141f6aaf0
namespace f4m_141f6aaf0 {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 DAT_142db9e00;   // 0x80000000 in every lane (sign mask)
extern const __m128 DAT_142db9e30;   // pi/2 in every lane
extern const __m128 DAT_142db9e80;   // 1.0f in every lane
extern const __m128 DAT_142db9eb0;   // 0.5f in every lane
extern const __m128 DAT_142ea5470;   // linearLimit: below it FUN_141f6aaf0(x) == pi/2 - x
extern const __m128 DAT_142ea5480;   // coeff4
extern const __m128 DAT_142ea5490;   // coeff3
extern const __m128 DAT_142ea54a0;   // coeff2
extern const __m128 DAT_142ea54b0;   // coeff1
extern const __m128 DAT_142ea54c0;   // coeff0
}

namespace hkMath {
__m128 FUN_141f6aaf0(float r)
{
    __m128 v = _mm_load_ss(&r);                             // the unit homes the float
    __m128 mag = _mm_andnot_ps(DAT_142db9e00, v);              // |r|
    __m128 sign = _mm_and_ps(DAT_142db9e00, v);                // sign bits kept for the end
    __m128 x = _mm_min_ps(DAT_142db9e80, mag);                 // clamp magnitude to 1

    __m128 oneMinusX = _mm_sub_ps(DAT_142db9e80, x);
    __m128 linear = _mm_cmplt_ps(x, DAT_142ea5470);            // x inside the linear region
    __m128 t = _mm_mul_ps(oneMinusX, DAT_142db9eb0);           // (1 - x) / 2
    __m128 big = _mm_cmplt_ps(DAT_142db9eb0, x);               // x > 0.5: halve the angle

    __m128 root = _mm_sqrt_ps(t);
    __m128 arg = _mm_or_ps(_mm_and_ps(root, big), _mm_andnot_ps(big, x));
    __m128 red = _mm_or_ps(_mm_andnot_ps(big, _mm_mul_ps(x, x)), _mm_and_ps(t, big));

    auto poly5 = [](__m128 v, const __m128* c) {                // by value: the callee copies v
        __m128 p = _mm_mul_ps(v, c[0]);
        p = _mm_add_ps(p, c[1]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[2]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[3]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[4]);
        return _mm_mul_ps(p, v);
    };
    __m128 p = poly5(red, &DAT_142ea5480);

    __m128 s = _mm_add_ps(_mm_mul_ps(p, arg), arg);            // arg * (1 + p)
    __m128 wide = _mm_sub_ps(DAT_142db9e30, _mm_add_ps(s, s)); // pi/2 - 2s

    __m128 asin = _mm_or_ps(_mm_and_ps(wide, big), _mm_andnot_ps(big, s));
    asin = _mm_or_ps(_mm_andnot_ps(linear, asin), _mm_and_ps(x, linear));
    asin = _mm_xor_ps(asin, sign);

    return _mm_sub_ps(DAT_142db9e30, asin);                    // FUN_141f6aaf0 = pi/2 - asin
}
} // namespace hkMath
}   // namespace f4m_141f6aaf0

// @f4 0x141f6ac10
namespace f4m_141f6ac10 {
enum hkbNodeType
{
    HKB_NODE_TYPE_BS_LIMB_IK_MODIFIER_141f6ac10 = 0x73
};

// src: PC_PDB_2019 0x1418bb520
class hkbNode
{
public:
    hkbNode(hkbNodeType nodeType);  // src: PC_PDB_2019 0x1418bb520
    virtual ~hkbNode();  // src: PC_PDB_2019 0x14171ccb0

    char pad08[0x50 - 0x08];
};

// src: RTTI
class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType type) : hkbNode(type), m_enable(true) {}  // src: PC_PDB_2019 0x1419ce3b0
    virtual ~hkbModifier();

    hkBool m_enable;
};

// src: RTTI
class BSLimbIKModifier : public hkbModifier
{
public:
    BSLimbIKModifier();
    virtual ~BSLimbIKModifier();

    float m_limitAngleDegrees;
    float m_currentAngle;
    short m_startBoneIndex;
    short m_endBoneIndex;
    float m_gain;
    float m_boneRadius;
    float m_castOffset;
    float m_timeStep;
    char* m_pSkeletonMemory;
};

// src: PC_PDB_2019 0x141f6ac10
BSLimbIKModifier::BSLimbIKModifier()
    : hkbModifier(HKB_NODE_TYPE_BS_LIMB_IK_MODIFIER_141f6ac10)
{
    m_limitAngleDegrees = 90.0f;
    m_currentAngle = 0.0f;
    m_startBoneIndex = -1;
    m_endBoneIndex = -1;
    m_gain = 0.5f;
    m_boneRadius = 0.8f;
    m_castOffset = 3.0f;
    m_timeStep = 0.0f;
    m_pSkeletonMemory = 0;
}
}   // namespace f4m_141f6ac10

// @f4 0x141f6ac70
namespace f4m_141f6ac70 {
// The modifier's virtual table.  src: reasoned name
extern "C" char DAT_142ea54d8[];

// Initialises the base modifier.  src: reasoned name
extern "C" void FUN_1418bb890(void* aSelf, int a2);

// The mode passed by value.  src: reasoned name
struct IntRef
{
    int m_value;  // 0x00
};

// The modifier object.  src: reasoned name
struct Self
{
    void* m_pVtbl;           // 0x00
    char pad008[0x3b];
    unsigned char m_b43;     // 0x43
    char pad044[0x34];
    void* m_p78;             // 0x78
};

// Initialises the limb IK modifier.
// src: reasoned name
Self* FUN_141f6ac70(Self* self, IntRef a2)
{
    FUN_1418bb890(self, a2.m_value);
    self->m_pVtbl = DAT_142ea54d8;
    self->m_p78 = NULL;
    if (a2.m_value != 0)
        self->m_b43 = 0x73;
    return self;
}
}   // namespace f4m_141f6ac70

// @f4 0x141f6acb0
namespace f4m_141f6acb0 {
struct Obj {
    char m_pad_0x0[0x5c];
    int m_value;
};

void FUN_141f6acb0(Obj* self) { self->m_value = 0; }
}   // namespace f4m_141f6acb0

// @f4 0x141f6acc0
namespace f4m_141f6acc0 {
struct Obj {
    char m_pad_0x0[0x70];
    int m_value;
};

void FUN_141f6acc0(Obj* self) { self->m_value = 0; }
}   // namespace f4m_141f6acc0

// @f4 0x141f6acd0
namespace f4m_141f6acd0 {
class BSLimbIKModifier;

void FUN_1414b0260(void* report, const char* message);

// src: RTTI (slot 13 of BSLimbIKModifier's vtable); the function's name is not known. Validates the modifier: reports
// a start bone (+0x60) or end bone (+0x62) without a valid index and answers false; true when both are set.
bool FUN_141f6acd0(BSLimbIKModifier* object, void* unused, void* report)
{
    const char* bytes = reinterpret_cast<const char*>(object);
    if (*reinterpret_cast<const int16_t*>(bytes + 0x60) == -1) {
        FUN_1414b0260(report, "The BSLimbIKModifier requires that the start bone has a valid index.");
        return false;
    }
    if (*reinterpret_cast<const int16_t*>(bytes + 0x62) == -1) {
        FUN_1414b0260(report, "The BSLimbIKModifier requires that the end bone has a valid index.");
        return false;
    }
    return true;
}
}   // namespace f4m_141f6acd0

// @f4 0x141f6ad20
namespace f4m_141f6ad20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f6bf10(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f6ad20(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0x80);
    return mem ? FUN_141f6bf10(mem, arg) : 0;
}
}   // namespace f4m_141f6ad20

// @f4 0x141f6ad70
namespace f4m_141f6ad70 {
struct Record_141f6ad70
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    float value;
};
void FUN_141f6ad70(Record_141f6ad70* record, unsigned int context, float value)
{
    record->value = value;
}
}   // namespace f4m_141f6ad70
