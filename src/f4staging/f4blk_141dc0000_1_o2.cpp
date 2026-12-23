// src/f4staging/f4blk_141dc0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141dc1060
namespace f4m_141dc1060 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    void* m38;
    uint8_t pad40[0x4];
    int m44;
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_141dc1060(Object* apArg1)
{
    int* pFlags = &apArg1->m44;
    *pFlags |= 7;
    void* p = apArg1->m38;
    if (p != 0)
    {
        HkRemoveReference(p);
    }
    apArg1->m38 = 0;
}
}   // namespace f4m_141dc1060

// @f4 0x141dc11c0
namespace f4m_141dc11c0 {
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

void FUN_141dc11c0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141dc11c0

// @f4 0x141dc1220
namespace f4m_141dc1220 {
class Object_141dc1220 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Object2_141dc1220 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_141dc1220(Object2_141dc1220* buffer, Object_141dc1220* allocator)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x38;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141dc1220

// @f4 0x141dc1280
namespace f4m_141dc1280 {
// src: PC_PDB_2019 0x0x141dc1280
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem_141dc1280
{
	char m_pad[96];
};

template <typename T>
class hkArrayBase_141dc1280
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase_141dc1280<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase_141dc1280<Elem_141dc1280>;
}   // namespace f4m_141dc1280

// @f4 0x141dc12d0
namespace f4m_141dc12d0 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

struct hknpShapeCastQuery
{
public:
	uint8_t raw[128];
};

template <class T> class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void _clearAndDeallocate(hkMemoryAllocator& alloc);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141dc12d0
template <>
void hkArrayBase<hknpShapeCastQuery>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
		alloc.bufFree(m_data, getCapacity() * sizeof(hknpShapeCastQuery));
	m_data = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dc12d0

// @f4 0x141dc1330
namespace f4m_141dc1330 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkRotationf { public: __m128 m_col0, m_col1, m_col2; };
typedef hkRotationf DynNodeCtx;

// src: PC_PDB_2019 0x141dc1330
template <>
void hkArrayBase<DynNodeCtx>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, getCapacity() * sizeof(DynNodeCtx));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dc1330

// @f4 0x141dc1380
namespace f4m_141dc1380 {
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
    // src: PC_PDB_2019 0x141dc1380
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

class hknpCollisionFilter : public hkReferencedObject
{
public:
    unsigned char m_type;
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    virtual ~hknpBSCustomCollisionFilter();

    uint64_t unk18;
    uint64_t unk20;
};

template void hkArrayBase<hknpBSCustomCollisionFilter>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_141dc1380

// @f4 0x141dc1430
namespace f4m_141dc1430 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
};

extern unsigned char DAT_142c4cf58[];
void FUN_1414d7200(void*, Object*, int);

void* FUN_141dc1430(Object* apArg1, void* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(apArg2, apArg1, 0x28);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        sub->m8 = 0xffff0001;
        sub->m10 = 4;
        sub->m0 = DAT_142c4cf58;
        sub->m18 = 0;
        sub->m20 = 0;
        sub->m24 = 0;
    }
    void* value5 = (uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40;
    apArg1->m8 = apArg1->m8 + 1;
    return value5;
}
}   // namespace f4m_141dc1430

// @f4 0x141dc14b0
namespace f4m_141dc14b0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hknpShape;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141dc14b0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<const hknpShape*>::_pushBack(hkMemoryAllocator& alloc, const hknpShape* const& t);
}   // namespace f4m_141dc14b0

// @f4 0x141dc1500
namespace f4m_141dc1500 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void clear() { m_size = 0; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct hknpClosestPointsQuery {
    hknpClosestPointsQuery();
    const void* m_shape;
    uint64_t m_filterData;
    const void* m_filter;
    uint64_t m_shapeTagCodec;
    uint64_t m_collisionFilterInfo;
    uint64_t m_userData;
    float m_maxDistance;
    uint32_t m_pad;
};

// src: PC_PDB_2019 0x141dc1500
template <>
void hkArrayBase<hknpClosestPointsQuery>::_pushBack(hkMemoryAllocator& alloc, const hknpClosestPointsQuery& t) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hknpClosestPointsQuery));
    ::new (static_cast<void*>(m_data + m_size)) hknpClosestPointsQuery(t);
    m_size++;
}
}   // namespace f4m_141dc1500

// @f4 0x141dc1590
namespace f4m_141dc1590 {
// src: PC_PDB_2019 0x141dc1590

class hkMemoryAllocator { public: uint8_t pad[8]; };
extern "C" void FUN_1414d7200(hkMemoryAllocator& alloc, void* self, int size);

struct Query {
    uint64_t a, b, c, d;
    __m128 e, f, g;
    uint32_t tail;
};

struct Array {
    void* data;
    uint32_t size;
    uint32_t flags;
};

void PushBack(Array* self, hkMemoryAllocator& alloc, const Query& value)
{
    uint32_t cap = self->flags & 0x3fffffff;
    if (self->size == cap) FUN_1414d7200(alloc, self, 0x60);
    int32_t idx = (int32_t)self->size;
    Query* dst = (Query*)((uint8_t*)self->data + (int64_t)idx * 0x60);
    if (dst) {
        dst->a = value.a; dst->b = value.b; dst->c = value.c; dst->d = value.d;
        dst->e = value.e; dst->f = value.f; dst->g = value.g;
        dst->tail = value.tail;
    }
    ++self->size;
}
}   // namespace f4m_141dc1590

// @f4 0x141dc1620
namespace f4m_141dc1620 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

class hkVector4f
{
public:
    hkVector4f() throw() {}
    hkVector4f(const hkVector4f& rhs) throw() : m_quad(rhs.m_quad) {}
    __m128 m_quad;
};

class hkcdRay
{
public:
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

template <typename T>
class hkPadSpu
{
public:
    hkPadSpu() throw() {}
    hkPadSpu(const hkPadSpu& rhs) throw() : m_storage(rhs.m_storage) {}
    T m_storage;
};

class hknpShape;
class hknpBody;

struct hknpCollisionQuery
{
    uint64_t m_filter;
    uint64_t m_filterData;
    uint64_t m_userData;
    uint64_t m_flags;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _pushBack(hkMemoryAllocator& alloc, const T& e);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141dc1620
template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    T* p = m_data;
    p += m_size;
    new (p) T(e);
    m_size++;
}

template void hkArrayBase<hknpShapeCastQuery>::_pushBack(hkMemoryAllocator& alloc, const hknpShapeCastQuery& e);
}   // namespace f4m_141dc1620

// @f4 0x141dc16d0
namespace f4m_141dc16d0 {
class Allocator_141dc0e00;

struct Object_141dc16d0
{
    __m128 unk00;   
    __m128 unk10;   
    __m128 unk20;   
};

struct EntryArray_141dc16d0
{
    Object_141dc16d0* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern Allocator_141dc0e00 DAT_14382a4d0;
void FUN_1414d7200(void*, void*, int);

void FUN_141dc16d0(EntryArray_141dc16d0* array, void* allocator, const Object_141dc16d0* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        FUN_1414d7200(allocator, array, 0x30);

    Object_141dc16d0* slot = array->data + array->size;
    slot->unk00 = entry->unk00;
    slot->unk10 = entry->unk10;
    slot->unk20 = entry->unk20;

    ++array->size;
}
}   // namespace f4m_141dc16d0

// @f4 0x141dc1790
namespace f4m_141dc1790 {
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
    // src: PC_PDB_2019 0x141dc1790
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

class hknpCollisionFilter : public hkReferencedObject
{
public:
    unsigned char m_type;
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    virtual ~hknpBSCustomCollisionFilter();

    uint64_t unk18;
    uint64_t unk20;
};

template void hkArrayBase<hknpBSCustomCollisionFilter>::clear();
}   // namespace f4m_141dc1790

// @f4 0x141dc1800
namespace f4m_141dc1800 {
// src: PC_PDB_2019 0x141dc1800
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

struct BodyIdPair_141dc1800
{
	char m_pad[8];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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

template void hkArray<BodyIdPair_141dc1800, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141dc1800

// @f4 0x141dc1860
namespace f4m_141dc1860 {
// src: PC_PDB_2019 0x141dc1860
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

struct Elem_141dc1860
{
	char m_pad[56];
};

template <typename T, typename A>
class hkArray_141dc1860
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray_141dc1860<T, A>::clearAndDeallocate()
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
template void hkArray_141dc1860<Elem_141dc1860, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141dc1860

// @f4 0x141dc18c0
namespace f4m_141dc18c0 {
// src: PC_PDB_2019 0x0x141dc18c0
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem_141dc18c0
{
	char m_pad[96];
};

template <typename T, typename A>
class hkArray_141dc18c0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray_141dc18c0<T, A>::clearAndDeallocate()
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
template void hkArray_141dc18c0<Elem_141dc18c0, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141dc18c0

// @f4 0x141dc1920
namespace f4m_141dc1920 {
struct Object;
struct Object2;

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

extern unsigned char DAT_14382a4d0[];

void FUN_141dc1920(Object* apArg1)
{
    int value = apArg1->mc;
    apArg1->m8 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m0, (value & 0x3fffffff) * 0x80);
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
}
}   // namespace f4m_141dc1920

// @f4 0x141dc1980
namespace f4m_141dc1980 {
// Vftable of the Havok heap allocator. Slot 4 frees a previously allocated block.
struct hkContainerHeapAllocatorVtable {
    unsigned char reserved[0x20];
    void (*bufFree)(void* allocator, void* block, unsigned int byteCount);
};

struct hkContainerHeapAllocator {
    hkContainerHeapAllocatorVtable* vftable;
};

extern "C" hkContainerHeapAllocator DAT_14382a4d0;

class hkRotationf {
public:
    unsigned char storage[0x30];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
struct hkArray : hkArrayBase<T> {
    void clearAndDeallocate();
};

void hkArray<hkRotationf, hkContainerHeapAllocator>::clearAndDeallocate()  // src: PC_PDB_2019 0x141dc1980
{
    int capacityAndFlags = this->m_capacityAndFlags;
    hkArray* self = this;
    this->m_size = 0;

    if (capacityAndFlags >= 0) {
        DAT_14382a4d0.vftable->bufFree(&DAT_14382a4d0, this->m_data,
                                       48 * (capacityAndFlags & 0x3FFFFFFF));
        self->m_data = nullptr;
        self->m_capacityAndFlags = 0x80000000;
    } else {
        this->m_data = nullptr;
        this->m_capacityAndFlags = 0x80000000;
    }
}
}   // namespace f4m_141dc1980

// @f4 0x141dc19e0
namespace f4m_141dc19e0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    static __forceinline void destruct(T* p, int n) {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hknpBSCustomCollisionFilter {
public:
    virtual ~hknpBSCustomCollisionFilter();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 0x141dc19e0
template <>
void hkArray<hknpBSCustomCollisionFilter, hkContainerHeapAllocator>::clearAndDeallocate() {
    destruct(this->m_data, this->m_size);
    this->m_size = 0;
    releaseMemory();
}
}   // namespace f4m_141dc19e0

// @f4 0x141dc1a80
namespace f4m_141dc1a80 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// hknpBSCustomCollisionFilter's vtable
extern unsigned char DAT_142c4cf58[];
// the container heap allocator instance
extern unsigned char DAT_14382a4d0[];

struct hkContainerHeapAllocator;

class hknpBSCustomCollisionFilter
{
public:
    void* vtable;
    unsigned int m_memSizeAndRefCount;
    uint8_t padc[0x4];
    unsigned char m_type; // hknpCollisionFilter
    unsigned __int64 CollideAgainstLayers;
    int CustomFilter;
    bool IgnoreNoCollisionFlag;
};

template <class T, class Allocator>
class hkArray
{
public:
    T& expandOne();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(void*, void*, int);

// src: PC_PDB_2019 0x141dc1a80
template <>
hknpBSCustomCollisionFilter& hkArray<hknpBSCustomCollisionFilter, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        FUN_1414d7200(DAT_14382a4d0, this, sizeof(hknpBSCustomCollisionFilter));
    }
    if (&m_data[m_size] != 0)
    {
        hknpBSCustomCollisionFilter* filter = &m_data[m_size];
        filter->m_memSizeAndRefCount = 0xffff0001;
        filter->m_type = 4;
        filter->vtable = DAT_142c4cf58;
        filter->CollideAgainstLayers = 0;
        filter->CustomFilter = 0;
        filter->IgnoreNoCollisionFlag = false;
    }
    hknpBSCustomCollisionFilter* added = &m_data[m_size];
    m_size = m_size + 1;
    return *added;
}
}   // namespace f4m_141dc1a80

// @f4 0x141dc1bd0
namespace f4m_141dc1bd0 {
// FUN_141dc1bd0: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141dc1bd0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141dc1bd0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141dc1bd0(const uint64_t& t);
}   // namespace f4m_141dc1bd0

// @f4 0x141dc1c30
namespace f4m_141dc1c30 {
inline void* operator new(size_t, void* p) throw() { return p; }

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct hknpClosestPointsQuery
{
    uint64_t q[7];
};

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(const T& e);
};

// src: PC_PDB_2019 0x141dc1c30
template <>
void hkArray<hknpClosestPointsQuery>::pushBack(const hknpClosestPointsQuery& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hknpClosestPointsQuery));
    new (&m_data[m_size]) hknpClosestPointsQuery(e);
    ++m_size;
}
}   // namespace f4m_141dc1c30

// @f4 0x141dc1cc0
namespace f4m_141dc1cc0 {
class Allocator_141dc0e00;

struct Object_141dc1cc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    uint32_t unk50;
    uint32_t unk54;
    uint64_t unk58;
};

struct EntryArray_141dc1cc0
{
    Object_141dc1cc0* data;
    int32_t size;
    uint32_t capacityBits;
};

extern Allocator_141dc0e00 DAT_14382a4d0;

void FUN_1414d7200(void* lock, void* owner, int size);

void FUN_141dc1cc0(EntryArray_141dc1cc0* array, const Object_141dc1cc0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x60);

    Object_141dc1cc0* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk08 = entry->unk08;
        slot->unk10 = entry->unk10;
        slot->unk18 = entry->unk18;
        slot->unk20 = entry->unk20;
        slot->unk30 = entry->unk30;
        slot->unk40 = entry->unk40;
        slot->unk50 = entry->unk50;
    }

    array->size++;
}
}   // namespace f4m_141dc1cc0

// @f4 0x141dc1d50
namespace f4m_141dc1d50 {
class Allocator_141dc0e00;

struct Object_141dc1d50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
    uint64_t unk70;
    uint64_t unk78;
};

struct EntryArray_141dc1d50
{
    Object_141dc1d50* data;
    int32_t size;
    uint32_t capacityBits;
};

extern Allocator_141dc0e00 DAT_14382a4d0;

void FUN_1414d7200(void* lock, void* owner, int size);

void FUN_141dc1d50(EntryArray_141dc1d50* array, const Object_141dc1d50* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x80);

    Object_141dc1d50* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk08 = entry->unk08;
        slot->unk10 = entry->unk10;
        slot->unk18 = entry->unk18;
        slot->unk20 = entry->unk20;
        slot->unk30 = entry->unk30;
        slot->unk40 = entry->unk40;
        slot->unk50 = entry->unk50;
        slot->unk60 = entry->unk60;
        slot->unk64 = entry->unk64;
        slot->unk68 = entry->unk68;
        slot->unk70 = entry->unk70;
    }

    array->size++;
}
}   // namespace f4m_141dc1d50

// @f4 0x141dc1e00
namespace f4m_141dc1e00 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void pushBackUnchecked(const T& e)
    {
        m_data[m_size] = e;
        m_size++;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& e);
};

// src: PC_PDB_2019 0x141dc1e00
template <>
void hkArray<hkRotationf, hkContainerHeapAllocator>::pushBack(const hkRotationf& e)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(hkRotationf));
    pushBackUnchecked(e);
}
}   // namespace f4m_141dc1e00

// @f4 0x141dc1f50
namespace f4m_141dc1f50 {
struct Object_141dc1f50;
struct Object2_141dc1f50;

struct Object_141dc1f50
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    int m90; // +0x90
    int m94; // +0x94
    int m98; // +0x98
    int m9c; // +0x9c
    int ma0; // +0xa0
    int ma4; // +0xa4
};

struct Object2_141dc1f50
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x4];
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    __m128 m90; // +0x90
    __m128 ma0; // +0xa0
    __m128 mb0; // +0xb0
    int mc0; // +0xc0
    int mc4; // +0xc4
    int mc8; // +0xc8
    int mcc; // +0xcc
    int md0; // +0xd0
};


extern __m128 DAT_143828670;
extern unsigned char DAT_142e43838[];

Object2_141dc1f50* FUN_141dc1f50(Object2_141dc1f50* apArg1, Object_141dc1f50* apArg2)
{
    int value = apArg2->m90;
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m18 = value;
    apArg1->m0 = DAT_142e43838;
    __m128 value2 = apArg2->m10;
    __m128 value3 = apArg2->m20;
    __m128 value4 = apArg2->m30;
    apArg1->m20 = apArg2->m0;
    apArg1->m30 = value2;
    apArg1->m40 = value3;
    apArg1->m50 = value4;
    apArg1->m60 = apArg2->m40;
    apArg1->m70 = apArg2->m50;
    apArg1->m80 = apArg2->m60;
    apArg1->m90 = apArg2->m70;
    apArg1->ma0 = apArg2->m80;
    apArg1->mc0 = apArg2->m94;
    apArg1->mc4 = apArg2->m98;
    apArg1->mc8 = apArg2->m9c;
    apArg1->mcc = apArg2->ma0;
    apArg1->md0 = apArg2->ma4;
    apArg1->mb0 = DAT_143828670;
    return apArg1;
}
}   // namespace f4m_141dc1f50
