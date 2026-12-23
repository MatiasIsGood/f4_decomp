// src/f4staging/f4blk_140230000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <new>
#include "havok_base.h"

// @f4 0x140237840
namespace f4m_140237840 {
class TESObjectREFR;
class bhkWorld;

namespace BSConnectPoint
{
    class Parent
    {
    public:
        volatile long uiRefCount;
    };
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->uiRefCount);
    }
    T* pPtr;
};

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase() throw();
    char pad00[8];
};

class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
public:
    void* Allocate(unsigned int auiSize) const;
};

template <class T, class A, unsigned int N>
class BSTObjectArena;

template <class T>
class BSTScrapSet
{
public:
    struct Node
    {
        char pad00[0x30];
        void* pChild;           // 0x30
        char pad38[0x30];
        unsigned int uiCount;   // 0x68
        char pad6c[0x14];
    };

    BSTScrapSet() throw()
    {
        uiSize = 0;
        uiCapacity = 6;
        pRoot = 0;
        pAvail = 0;
        Node* node = static_cast<Node*>(alloc.Allocate(0x80));
        node->uiCount = 0;
        node->pChild = 0;
        pRoot = node;
    }

    BSTObjectArenaScrapAlloc alloc;     // 0x00
    unsigned int uiSize;                // 0x08
    unsigned int uiCapacity;            // 0x0c
    Node* pRoot;                        // 0x10
    Node* pAvail;                       // 0x18
};

class hknpUniqueBodyIdHitCollector
{
public:
    hknpUniqueBodyIdHitCollector() throw();
    virtual ~hknpUniqueBodyIdHitCollector();
    char pad08[0x400 - 8];
};

struct hknpBodyId
{
    hknpBodyId() throw() : value(0x7fffffff) {}
    unsigned int value;
};

namespace Workshop
{
    class hknpCountIntersectingRefsCollector : public hknpUniqueBodyIdHitCollector
    {
    public:
        hknpCountIntersectingRefsCollector(const TESObjectREFR* apWorkshopItem, const TESObjectREFR* apExcludedReference, const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arspSnappedToPoint, const bhkWorld& arWorld, BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>& arSkippedRefsA);
        virtual ~hknpCountIntersectingRefsCollector();

        hknpBodyId IgnoreBody;                                                     // 0x400
        BSTScrapSet<TESObjectREFR*> InspectedRefrSet;                       // 0x408
        BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>* pSkippedRefsA;    // 0x428
        BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> spSnappedToPoint;   // 0x430
        const TESObjectREFR* pWorkshopItem;                                 // 0x438
        const TESObjectREFR* pExcludedReference;                            // 0x440
        const bhkWorld* rWorld;                                             // 0x448
        unsigned int uiCount;                                               // 0x450
    };
}

// src: PC_PDB_2019 0x140237840
Workshop::hknpCountIntersectingRefsCollector::hknpCountIntersectingRefsCollector(const TESObjectREFR* apWorkshopItem, const TESObjectREFR* apExcludedReference, const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arspSnappedToPoint, const bhkWorld& arWorld, BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>& arSkippedRefsA)
    : pSkippedRefsA(&arSkippedRefsA), spSnappedToPoint(arspSnappedToPoint), pWorkshopItem(apWorkshopItem), pExcludedReference(apExcludedReference), rWorld(&arWorld), uiCount(0)
{
}
}   // namespace f4m_140237840

// @f4 0x140237980
namespace f4m_140237980 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??0hknpRayCastQuery@@QEAA@AEBVhkVector4f@@0@Z
// unit:   -Zi -Wall -WX -O2 -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -YuAppPCH.h -Gd -TP
// source: Shared/misc/Workshop.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
struct hkcdRay;
struct hkcdRayQueryFlags;
class hknpCollisionFilter;
struct hknpCollisionQuery;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hkcdRay
{
	void setEndPoints(hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32Parameter fraction)
	{
		hkVector4f dir;
		dir.setSub(end, start);
		hkVector4f d;
		d.setXYZ_W(dir, fraction);
		d.zeroIfTrue(d.equalZero());
		hkVector4f inv;
		inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(d);
		inv.setInt24W(d.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
		m_direction = d;
		m_invDirection = inv;
		m_origin = start;
	}
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;
};
struct hkcdRayQueryFlags
{
	enum Enum {};
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpQueryFilterData
{
	hknpQueryFilterData()
		: m_materialId(0xffff)
		, m_collisionFilterInfo(0)
		, m_userData(0)
	{}
	hknpMaterialId m_materialId;
	hkPadSpu<unsigned int> m_collisionFilterInfo;
	hkPadSpu<unsigned __int64> m_userData;
};
struct hknpCollisionQuery
{
	hknpCollisionQuery()
	{
		m_filter = 0;
		m_levelOfDetail = 0;
	}
	hkPadSpu<hknpCollisionFilter *> m_filter;
	hknpQueryFilterData m_filterData;
	unsigned char m_levelOfDetail;
};
struct hknpRayCastQuery : public hknpCollisionQuery
{
	hknpRayCastQuery(hkVector4f const & start, hkVector4f const & end);
	hkcdRay m_ray;
	hkFlags<hkcdRayQueryFlags::Enum,unsigned int> m_flags;
};
class hknpCollisionFilter : public hkReferencedObject
{
public:
	enum Type {};
	hkEnum<hknpCollisionFilter::Type,unsigned char> m_type;
};
struct hknpMaterialIdBaseDiscriminant
{
};
// src: PC_PDB_2019 0x140237980

hknpRayCastQuery::hknpRayCastQuery(hkVector4f const & start, hkVector4f const & end)
{
    m_ray.setEndPoints(start, end, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    m_flags = 0;
}
}   // namespace f4m_140237980

// @f4 0x140237aa0
namespace f4m_140237aa0 {
extern "C" {
extern const __m128 DAT_143828620;
extern const __m128 DAT_143828630;
extern const __m128 DAT_143828640;
extern const __m128 DAT_143828650;
extern const __m128 DAT_143828480;
void FUN_1416550c0(void* storage, uint32_t first, uint32_t count);
}

union Block {
    __m128 v;
    struct {
        uint32_t a;
        uint32_t b;
        uint32_t c;
        uint32_t d;
    } u;
};

struct TargetState {
    Block block0;
    Block block1;
    Block block2;
    Block block3;
    Block block4;
    uint64_t zero;
    uint32_t invalid;
    uint32_t tail;
};

TargetState* FUN_140237aa0(TargetState* self)
{
    __m128 v0 = DAT_143828620;
    __m128 v1 = DAT_143828630;
    __m128 v2 = DAT_143828640;
    __m128 v3 = DAT_143828650;
    self->block0.v = v0;
    self->block1.v = v1;
    self->block2.v = v2;
    self->block3.v = v3;
    _mm_store_ps((float*)&self->block4, DAT_143828480);
    self->zero = 0;
    self->invalid = 0xffffffffu;
    self->block0.u.d = 0x3f000040u;
    FUN_1416550c0(&self->tail, 0, 30);
    return self;
}
}   // namespace f4m_140237aa0

// @f4 0x140237b50
#pragma push_macro("HK_FORCE_INLINE")
#pragma push_macro("HK_REAL_MAX")
namespace f4m_140237b50 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = static_cast<T*>(bufAlloc(n));
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator DAT_14382a4d0;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// Type tags that choose plain copies or constructor calls.  src: modding community (Havok headers)
struct hkTypeIsPod {};
struct hkTypeIsClass {};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

// A typed integer id with a reserved invalid value.  src: modding community (Havok headers)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    HK_FORCE_INLINE bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE m_value;
};
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    // An array over a buffer it does not own.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(T* buffer, int size, int capacity)
        : m_data(buffer), m_size(size), m_capacityAndFlags(capacity | DONT_DEALLOCATE_FLAG) {}
    // An array of n elements.  src: modding community (Havok headers)
    HK_FORCE_INLINE explicit hkArray(int n) : m_data(0), m_size(0)
    {
        int cap = n;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        m_size = n;
        m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        construct(m_data, n, typename hkIsPodType<T>::type());
    }
    // An array of n copies of fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(int n, const T& fill) : m_data(0), m_size(0)
    {
        int cap = n;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        m_size = n;
        m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        constructWithCopy(m_data, n, fill, typename hkIsPodType<T>::type());
    }
    // Default-constructs n elements.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsPod) {}
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T;
    }
    // Grows the storage when needed, at least doubling it.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        m_size = n;
    }
    // Adds an element at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        m_data[m_size] = t;
        m_size++;
    }
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(m_data, m_size);
        m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return m_size; }
    HK_FORCE_INLINE T* begin() { return m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE T& operator[](int i) { return m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(m_data + m_size, 1, t, typename hkIsPodType<T>::type());
        m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};

// A counted reference to any Havok object.  src: modding community (Buffout 4 PDB)
class hkRefVariant : public hkRefPtr<hkReferencedObject> {
};

// An enum kept in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};

// Havok's one-byte bool.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// A list of callbacks.  src: modding community (Buffout 4 PDB)
class hkSignal {
public:
    // src: PC_PDB_2019 (bound name)
    void unsubscribeAll(void* object);
    void* m_subscriptions;
};
// The physics world.  src: modding community (Buffout 4 PDB); the signal's name and offset src: reasoned
class hknpWorld : public hkReferencedObject {
public:
    unsigned char pad10[0x4d8];
    hkSignal m_bodiesDestroyedSignal;    // +4E8
};
// Bethesda's physics world.  src: PC_PDB_2019 (class name)
class hknpBSWorld : public hknpWorld {
};
// Havok's largest float.  src: modding community (Havok headers)
#define HK_REAL_MAX 3.40282e+38f
// One query result.  src: modding community (Havok headers); layout src: reasoned (from the stores)
class __declspec(align(16)) hknpCollisionResult {
public:
    // What one side of a hit was.  src: modding community (Havok headers)
    struct BodyInfo {
        hknpBodyId m_bodyId;                       // +00
        unsigned short m_shapeMaterialId;          // +04
        unsigned int m_shapeKey;                   // +08
        unsigned int m_shapeCollisionFilterInfo;   // +0C
        unsigned __int64 m_shapeUserData;          // +10
    };
    HK_FORCE_INLINE hknpCollisionResult() : m_hitResult(0)
    {
        m_position.m_quad = _mm_setzero_ps();
        m_normal.m_quad = _mm_setzero_ps();
        m_fraction = HK_REAL_MAX;
        m_queryBodyInfo.m_bodyId.m_value = 0x7fffffff;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId.m_value = 0x7fffffff;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }
    hkVector4f m_position;          // +00
    hkVector4f m_normal;            // +10
    float m_fraction;               // +20
    BodyInfo m_queryBodyInfo;       // +28
    BodyInfo m_hitBodyInfo;         // +40
    unsigned __int64 m_hitResult;   // +58
};
// An array with room for N elements inside it.  src: modding community (Havok headers)
template <class T, unsigned N>
class hkInplaceArray : public hkArray<T> {
public:
    HK_FORCE_INLINE hkInplaceArray(int size = 0) : hkArray<T>(m_storage, size, N) {}
    T m_storage[N];
};
// The vector of HK_REAL_HIGH in all four lanes, from Havok's constant table.  src: reasoned
extern const __m128 DAT_143828670;
// The base of collectors of query results.  src: modding community (Buffout 4 PDB)
class hknpCollisionQueryCollector : public hkBaseObject {
public:
    HK_FORCE_INLINE hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutThreshold = DAT_143828670; }
    virtual void reset() = 0;
    int m_hints;                                 // +08
    __m128 m_earlyOutThreshold;                  // +10
};
// Keeps every hit.  src: modding community (Buffout 4 PDB)
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    HK_FORCE_INLINE hknpAllHitsCollector() { reset(); }
    HK_FORCE_INLINE virtual ~hknpAllHitsCollector() { reset(); }
    // Forgets the hits and opens the threshold again.  src: modding community (Havok headers)
    virtual void reset()
    {
        m_earlyOutThreshold = DAT_143828670;
        m_hits.clear();
    }
    hkInplaceArray<hknpCollisionResult, 10> m_hits;    // +20
};
// Collects each body once.  src: PC_PDB_2019 0x141db48f0 (class, base, field name and type)
class hknpUniqueBodyIdHitCollector : public hknpAllHitsCollector {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpUniqueBodyIdHitCollector();
    // src: PC_PDB_2019 (bound name)
    hknpUniqueBodyIdHitCollector();

    hkRefPtr<hknpBSWorld> spLatentWorld;    // +3F0
};

// Starts with no hits and no world.  src: PC_PDB_2019 0x140237b50
hknpUniqueBodyIdHitCollector::hknpUniqueBodyIdHitCollector()
{
}
}   // namespace f4m_140237b50
#pragma pop_macro("HK_FORCE_INLINE")
#pragma pop_macro("HK_REAL_MAX")

// @f4 0x140237c20
namespace f4m_140237c20 {
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned int,0x7fffffff,hknpBodyIdBaseDiscriminant> { hknpBodyId() {} explicit hknpBodyId(int id):hkHandle(id) {} static hknpBodyId invalid() { return hknpBodyId(0x7fffffff); } };
struct hknpMaterialIdBaseDiscriminant;
struct hknpMaterialId : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant> { hknpMaterialId() {} explicit hknpMaterialId(int id):hkHandle(id) {} static hknpMaterialId invalid() { return hknpMaterialId(65535); } };
namespace hknpCollisionQueryType { enum Enum { DEFAULT=0 }; }
struct hknpCollisionResult {
 struct BodyInfo {
  hknpBodyId m_bodyId;
  hknpMaterialId m_shapeMaterialId;
  hkPadSpu<unsigned int> m_shapeKey,m_shapeCollisionFilterInfo;
  hkPadSpu<unsigned __int64> m_shapeUserData;
  __forceinline void reset() { m_bodyId=hknpBodyId::invalid(); m_shapeKey=0xffffffff; m_shapeMaterialId=hknpMaterialId::invalid(); m_shapeCollisionFilterInfo=0; m_shapeUserData=0; }
 };
 hkVector4f m_position,m_normal;
 hkPadSpu<float> m_fraction;
 BodyInfo m_queryBodyInfo,m_hitBodyInfo;
 hknpCollisionQueryType::Enum m_queryType;
 hkPadSpu<unsigned int> m_hitResult;
 __forceinline hknpCollisionResult() { reset(); }
 __forceinline void reset() {
  m_queryType=hknpCollisionQueryType::DEFAULT;m_hitResult=0;
  m_position.setZero(); m_normal.setZero(); m_fraction=3.40282e38f;
  m_queryBodyInfo.reset();m_hitBodyInfo.reset();
 }
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
 int m_hints;
 hkSimdFloat32 m_earlyOutThreshold;
 virtual ~hknpCollisionQueryCollector();
 __forceinline hknpCollisionQueryCollector():m_hints(0),m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector {
public:
 hknpCollisionResult m_hit;
 hkBool m_hasHit;
 virtual ~hknpClosestHitCollector();
 __forceinline hknpClosestHitCollector() { reset(); }
 __forceinline void reset() { m_earlyOutThreshold=hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();m_hit.reset();m_hasHit=false; }
};
class hknpBSWorld; class TESObjectREFR;
namespace Workshop {
class hknpWorkshopCastCollector : public hknpClosestHitCollector {
public:
 const hknpBSWorld* pPhysicsWorld;
 const TESObjectREFR* pIgnoreRef;
 TESObjectREFR* pSettledRef;
 hknpBodyId SettledCombinedObjectBody;
 bool bCheckHitReference,AllStaticsStackable,IgnoreFrustumCheck;
 hknpWorkshopCastCollector(const hknpBSWorld&,bool,const TESObjectREFR*,bool,bool);
 virtual ~hknpWorkshopCastCollector();
};
// src: PC_PDB_2019 0x140237c20
hknpWorkshopCastCollector::hknpWorkshopCastCollector(const hknpBSWorld& world,bool check,const TESObjectREFR* ignore,bool allStatics,bool ignoreFrustum)
 :pPhysicsWorld(&world),pIgnoreRef(ignore),pSettledRef(0),SettledCombinedObjectBody(0x7fffffff),AllStaticsStackable(allStatics),IgnoreFrustumCheck(ignoreFrustum) { bCheckHitReference=check; }
}
}   // namespace f4m_140237c20

// @f4 0x140237d40
#pragma push_macro("g_vectorfConstants")
namespace f4m_140237d40 {
#define g_vectorfConstants DAT_143828450

typedef hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
    BodyId;
typedef hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
    MaterialId;
struct hknpCollisionResult {
  struct BodyInfo {
    BodyId m_bodyId;
    MaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
    __forceinline void reset() {
      m_bodyId = BodyId::invalid();
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = MaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
  };
  hkVector4f m_position, m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo, m_hitBodyInfo;
  unsigned m_queryType, m_hitResult;
  __forceinline void reset() {
    m_queryType = 0;
    m_hitResult = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.reset();
    m_hitBodyInfo.reset();
  }
};
struct CollectorMethods;
extern const CollectorMethods DAT_142c4a7d8;
extern const CollectorMethods DAT_142c4a818;
extern const CollectorMethods DAT_142c65fe8;
class hknpCollisionQueryCollector {
protected:
  const CollectorMethods *methods;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
  hknpCollisionQueryCollector()
      : methods(&DAT_142c4a7d8), m_hints(0),
        m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector {
protected:
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
  __forceinline hknpClosestHitCollector() {
    methods = &DAT_142c4a818;
    m_hit.reset();
  }
  __forceinline void reset() {
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    m_hit.reset();
    m_hasHit = false;
  }
};


class hknpAnyHitCollector : public hknpClosestHitCollector {
public:
    __forceinline hknpAnyHitCollector(const CollectorMethods *finalMethods) { reset(); m_hints |= 1; methods = finalMethods; }
};
class BSTObjectArenaScrapAllocBase {
    void *scrapHeap;
public:
    BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void *Allocate(unsigned) const;
};
template<class T, class Alloc, unsigned N> class BSTObjectArena : private Alloc {
    struct Page { T values[N]; Page *next; };
    Page *head, **next, *tail, *free;
    T *endValue, *firstValue;
    unsigned size;
public:
    BSTObjectArena() : head(0), next(&head), tail(0), free(0), endValue(0), firstValue(0), size(0) {}
    struct Iterator {
        T *value; Page *page;
        Iterator(T *v, Page *p) : value(v), page(p) {}
        void advance() {
            ++value;
            if (value >= page->values + N) {
                page = page->next;
                if (page) value = page->values;
            }
        }
    };
    Iterator end() const {
        T *v = endValue;
        if (tail && v >= tail->values + N && tail->next) v = tail->next->values;
        return Iterator(v, 0);
    }
    Iterator begin() const {
        return firstValue == endValue ? end() : Iterator(head ? firstValue : 0, head);
    }
    Page *allocatePage() {
        Page *page = free;
        if (page) free = page->next;
        else page = static_cast<Page *>(Allocate(sizeof(Page)));
        if (page) {
            page->next = 0;
            *next = page;
            next = &page->next;
            return page;
        }
        return 0;
    }
    __forceinline void append(const T &value) {
        if (!tail || endValue == tail->values + N) {
            Page *page = allocatePage();
            tail = page;
            endValue = reinterpret_cast<T *>(page);
            if (!firstValue) firstValue = endValue;
        }
        T *slot = endValue++;
        ++size;
        new (slot) T(value);
    }
};
class NiAVObject;
class TESObjectREFR {
    struct Methods {
        const void *earlier[140];
        NiAVObject *(*get3D)(const TESObjectREFR *);
    };
    const Methods *methods;
public:
    bool IsSpline() const;
    NiAVObject *Get3D() const { return methods->get3D(this); }
};
class hknpBSWorld;
struct hknpBodyId { unsigned value; };
typedef BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> ReferenceArena;
typedef BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32> BodyArena;
namespace Workshop {
class hknpWorkshopIntersectCollector;
}
extern void FUN_14022b7d0(NiAVObject *, Workshop::hknpWorkshopIntersectCollector *const &);
namespace Workshop {
class hknpWorkshopIntersectCollector : public hknpAnyHitCollector {
    BodyArena IgnoreBodyA;
    const hknpBSWorld *pPhysicsWorld;
    bool bSinkable, IgnoreSplineIntersections;
public:
    hknpWorkshopIntersectCollector(const hknpBSWorld &, ReferenceArena &, bool, BodyArena *);
};
// src: PC_PDB_2019 0x140237d40
hknpWorkshopIntersectCollector::hknpWorkshopIntersectCollector(const hknpBSWorld &arWorld,
    ReferenceArena &arSkipRefsA, bool aSinkable, BodyArena *apIgnoreBodiesA)
    : hknpAnyHitCollector(&DAT_142c65fe8), pPhysicsWorld(&arWorld), bSinkable(aSinkable), IgnoreSplineIntersections(false) {
    for (ReferenceArena::Iterator it = arSkipRefsA.begin(), last = arSkipRefsA.end();
         it.value != last.value; it.advance()) {
        TESObjectREFR *ref = *it.value;
        if (ref) {
            if (ref->IsSpline()) IgnoreSplineIntersections = true;
            if (ref->Get3D()) FUN_14022b7d0(ref->Get3D(), this);
        }
    }
    if (apIgnoreBodiesA) {
        for (BodyArena::Iterator it = apIgnoreBodiesA->begin(), last = apIgnoreBodiesA->end();
             it.value != last.value; it.advance()) IgnoreBodyA.append(*it.value);
    }
}
}
}   // namespace f4m_140237d40
#pragma pop_macro("g_vectorfConstants")
