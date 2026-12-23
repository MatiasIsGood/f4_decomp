// src/f4staging/f4blk_141770000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141777020
namespace f4m_141777020 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    unsigned char m_pad_0000[8];
};

class hknpConstraintManager
{
public:
    unsigned char m_pad_0000[0x20];         // +0x00
    unsigned int m_numConstraints;          // +0x20
};

class hknpWorld
{
public:
    unsigned int getNumConstraints() const;

    unsigned char m_pad_0000[0x120];                        // +0x000
    hknpConstraintManager m_constraintManager;              // +0x120
    unsigned char m_pad_0150[0x690 - 0x144];                // +0x144
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690
};

// src: PC_PDB_2019 0x141777020
namespace
{
class ReadAccess
{
public:
    ReadAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireReadAccess(); }
    ~ReadAccess() { m_rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

unsigned int hknpWorld::getNumConstraints() const
{
    ReadAccess kAccess(m_threadSafetyCheck);

    return m_constraintManager.m_numConstraints;
}
}   // namespace f4m_141777020

// @f4 0x141777140
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141777140 {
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
// The storage of Havok's dynamic array.  src: modding community (Havok headers)
template <class T>
class hkArrayBase {
public:
    HK_FORCE_INLINE hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    HK_FORCE_INLINE hkArrayBase(T* buffer, int size, int capacityAndFlags) : m_data(buffer), m_size(size), m_capacityAndFlags(capacityAndFlags) {}
    // Adds n copies of the given elements, growing through the allocator.  src: PC_PDB_2019 (bound name)
    void _append(hkMemoryAllocator& alloc, const T* a, int numElems);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() {}
    // An array over a buffer it does not own.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(T* buffer, int size, int capacity)
        : hkArrayBase<T>(buffer, size, capacity | DONT_DEALLOCATE_FLAG) {}
    // An array of n elements.  src: modding community (Havok headers)
    HK_FORCE_INLINE explicit hkArray(int n)
    {
        int cap = n;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        this->m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        this->m_size = n;
        this->m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        construct(this->m_data, n, typename hkIsPodType<T>::type());
    }
    // An array of n copies of fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(int n, const T& fill)
    {
        int cap = n;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        this->m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        this->m_size = n;
        this->m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        constructWithCopy(this->m_data, n, fill, typename hkIsPodType<T>::type());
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
        this->m_size = n;
    }
    // Grows to n elements, filling the new ones with fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n, const T& fill)
    {
        const int oldSize = this->m_size;
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        this->m_size = n;
        for (int i = oldSize; i < n; i++)
            this->m_data[i] = fill;
    }
    // Adds n elements at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void append(const T* a, int numElems) { this->_append(Allocator::get(), a, numElems); }
    // A copy of another array.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(const hkArray& a) { this->_append(Allocator::get(), a.m_data, a.m_size); }
    // Makes room for n elements, at least doubling the storage.  src: modding community (Havok headers)
    HK_FORCE_INLINE void reserve(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
    }
    // Adds one element at the end and returns it, without constructing it.  src: modding community (Havok headers)
    HK_FORCE_INLINE T& expandOne()
    {
        if (this->m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        return this->m_data[this->m_size++];
    }
    // Adds an element at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (this->m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        this->m_data[this->m_size] = t;
        this->m_size++;
    }
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return this->m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(this->m_data, this->m_size);
        this->m_size = 0;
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
        if ((this->m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, getCapacity() * (int)sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return this->m_size; }
    HK_FORCE_INLINE T* begin() { return this->m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return this->m_data[i]; }
    HK_FORCE_INLINE T& operator[](int i) { return this->m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(this->m_data + this->m_size, 1, t, typename hkIsPodType<T>::type());
        this->m_size++;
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

};


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr& operator=(const char* s);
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
// A value padded to 16 bytes on the SPU build; a plain value here.  src: modding community (Havok headers)
template <class T>
struct hkPadSpu {
    HK_FORCE_INLINE hkPadSpu() {}
    HK_FORCE_INLINE hkPadSpu(T v) : m_storage(v) {}
    T m_storage;
};
// For each pair of grid cells (with 0 meaning "no cell" on that side), the index of the link between them; 0xff
// for no cell on either side.  src: reasoned; the symbol map does not name this table
extern unsigned char DAT_145b06c90[17][17];
// Splits the world into grid cells so the solver can run links between cells on several threads.
// src: PC_PDB_2019 0x141777140 (class, fields)
class hknpSpaceSplitter : public hkBaseObject {
public:
    // How the space is split.  src: PC_PDB_2019 (type name); values not needed here
    enum SpaceSplitterType {};
    // A pair of cells solved together.  src: PC_PDB_2019 (type name); fields src: reasoned
    struct Link {
        int m_cellA;
        int m_cellB;
    };
    // src: PC_PDB_2019 (bound name)
    hknpSpaceSplitter(SpaceSplitterType type);
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpSpaceSplitter();

    hkArray<Link, hkContainerHeapAllocator> m_linksSortedForMultithreadedSolving;    // +08
    hkPadSpu<unsigned int> m_type;                                                  // +18
    hkPadSpu<int> m_numGridCells;                                                   // +1C
    hkPadSpu<int> m_numLinks;                                                       // +20
};

// Keeps the type and fills the table of link indexes: cell pair (a, b) with a <= b gets b * (b + 1) / 2 + a.
// src: PC_PDB_2019 0x141777140
hknpSpaceSplitter::hknpSpaceSplitter(SpaceSplitterType type)
{
    m_type = type;
    for (int i = 0; i < 17; i++) {
        for (int j = 0; j < 17; j++) {
            unsigned char& entry = DAT_145b06c90[j][i];
            if (i == 0 && j == 0) {
                entry = 0xff;
            } else {
                int a = i - 1;
                int b = j - 1;
                if (i == 0) a = b;
                if (j == 0) b = a;
                if (a <= b) {
                    entry = (unsigned char)(((b + 1) * b >> 1) + a);
                } else {
                    entry = (unsigned char)(((a + 1) * a >> 1) + b);
                }
            }
        }
    }
}
}   // namespace f4m_141777140
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141777240
namespace f4m_141777240 {
class hknpSpaceSplitter
{
public:
    void setNumCells(int numCells);

    char pad_0[0x1c];
    int m_numGridCells;    // 0x1C
    int m_numLinks;        // 0x20
};

void hknpSpaceSplitter::setNumCells(int numCells) // src: PC_PDB_2019 0x141777240
{
    m_numGridCells = numCells;
    m_numLinks = (numCells * (numCells + 1)) >> 1;
}
}   // namespace f4m_141777240

// @f4 0x141777810
namespace f4m_141777810 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


struct hkVector4f
{
    __m128 value;
};

struct hknpGridSpaceSplitter
{
    uint8_t unknown000[0x40];
    hkVector4f offset;
    hkVector4f unknown050;
    hkVector4f scale;
    hkVector4f invScale;
    uint32_t stride;
    uint32_t mask;
};

void FUN_141777810(const hknpGridSpaceSplitter* object, const hkVector4f& point, int* result)
{
    __m128 scaledZ = object->invScale.value;
    __m128 scaledY = object->scale.value;
    scaledZ = _mm_mul_ps(scaledZ, point.value);
    scaledY = _mm_mul_ps(scaledY, point.value);
    uint32_t mask = object->mask;

    __m128 z0 = scaledZ;
    __m128 z1 = scaledZ;
    z0 = _mm_shuffle_ps(z0, scaledZ, _MM_SHUFFLE(1, 1, 1, 1));
    z1 = _mm_shuffle_ps(z1, scaledZ, 0);
    scaledZ = _mm_shuffle_ps(scaledZ, scaledZ, _MM_SHUFFLE(2, 2, 2, 2));
    z0 = _mm_add_ps(z0, z1);
    z0 = _mm_add_ps(z0, scaledZ);
    z0 = _mm_add_ps(z0, object->unknown050.value);
    __m128i zInt = _mm_cvttps_epi32(z0);

    __m128 y0 = scaledY;
    y0 = _mm_shuffle_ps(y0, scaledY, _MM_SHUFFLE(1, 1, 1, 1));
    uint32_t zi = _mm_cvtsi128_si32(zInt);
    __m128 y1 = scaledY;
    y1 = _mm_shuffle_ps(y1, scaledY, 0);
    scaledY = _mm_shuffle_ps(scaledY, scaledY, _MM_SHUFFLE(2, 2, 2, 2));
    zi &= mask;
    zi *= object->stride;
    y0 = _mm_add_ps(y0, y1);
    y0 = _mm_add_ps(y0, scaledY);
    y0 = _mm_add_ps(y0, object->offset.value);
    __m128i yInt = _mm_cvttps_epi32(y0);
    uint32_t yi = _mm_cvtsi128_si32(yInt);
    yi &= mask;
    zi += yi;
    *result = zi;
}
}   // namespace f4m_141777810

// @f4 0x141777890
namespace f4m_141777890 {
// src: PC_PDB_2019 0x141777890

class hkSimdFloat32
{
public:
    __m128 m_real;

    __forceinline hkSimdFloat32() {}
    __forceinline hkSimdFloat32(__m128 q) : m_real(q) {}

    __forceinline void setSub(const hkSimdFloat32& a, const hkSimdFloat32& b) {
        m_real = _mm_sub_ps(a.m_real, b.m_real);
    }
};

extern "C" const hkSimdFloat32 DAT_143828520;

class hkVector4f
{
public:
    __m128 m_quad;

    __forceinline hkVector4f() {}
    __forceinline hkVector4f(__m128 q) : m_quad(q) {}

    __forceinline void add(const hkVector4f& a) {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }

    __forceinline hkVector4f& operator+=(const hkVector4f& a) {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
        return *this;
    }

    __forceinline hkSimdFloat32 dot3(const hkVector4f& b) const
    {
        __m128 p = _mm_mul_ps(m_quad, b.m_quad);
        __m128 y = _mm_shuffle_ps(p, p, 0x55);
        __m128 x = _mm_shuffle_ps(p, p, 0x00);
        __m128 z = _mm_shuffle_ps(p, p, 0xaa);
        __m128 xy = _mm_add_ps(y, x);
        return hkSimdFloat32(_mm_add_ps(xy, z));
    }
};

class hknpSpaceSplitter
{
public:
    virtual ~hknpSpaceSplitter();
    virtual void func1();
    virtual void onShiftWorld(const hkVector4f& offset) = 0;

    char m_padSpaceSplitter[40];
};

class hknpGridSpaceSplitter : public hknpSpaceSplitter
{
public:
    virtual ~hknpGridSpaceSplitter();
    virtual void onShiftWorld(const hkVector4f& offset);

    hkVector4f m_origin;
    hkSimdFloat32 m_shiftAxis0;
    hkSimdFloat32 m_shiftAxis1;
    hkVector4f m_axis0;
    hkVector4f m_axis1;
    int m_numSplits;
    int m_splitMask;
};

void hknpGridSpaceSplitter::onShiftWorld(const hkVector4f& offset)
{
    m_origin += offset;
    m_shiftAxis0.setSub(DAT_143828520, m_axis0.dot3(m_origin));
    m_shiftAxis1.setSub(DAT_143828520, m_axis1.dot3(m_origin));
}
}   // namespace f4m_141777890

// @f4 0x1417779c0
namespace f4m_1417779c0 {
// src: PC_PDB_2019 0x1417779c0 (hknpSpaceSplitter.cpp)
class hknpSpaceSplitter : public hkReferencedObject
{
public:
	int m_type;
	int m_numLinks;
	int m_linkStride;
	int m_numGrids;
	int m_cellIdxBits;
	int m_maxNumGrids;
};

class hknpDynamicSpaceSplitter : public hknpSpaceSplitter
{
public:
	void getCellIdxImpl(const hkVector4f& pos, int* cellOut) const;

	int m_totalPopulation;
	int m_populationCount[16];
	hkVector4f m_clusterCenters[16];
};

// Havok int-vector constants (0,1,2,3) and (4,4,4,4)
extern const hkIntVector DAT_142dccd40;
extern const hkIntVector DAT_142dccd30;

// src: PC_PDB_2019 0x1417779c0
void hknpDynamicSpaceSplitter::getCellIdxImpl(const hkVector4f& pos, int* cellOut) const
{
	hkIntVector minIndex = DAT_142dccd40;
	hkIntVector index = minIndex;
	hkVector4f minDist;
	{
		hkVector4f d0; d0.setSub(m_clusterCenters[0], pos);
		hkVector4f d1; d1.setSub(m_clusterCenters[1], pos);
		hkVector4f d2; d2.setSub(m_clusterCenters[2], pos);
		hkVector4f d3; d3.setSub(m_clusterCenters[3], pos);
		hkVector4Util::dot3_4vs4(d0, d0, d1, d1, d2, d2, d3, d3, minDist);
	}
	for (int i = 4; i < m_numGrids; i += 4)
	{
		index.setAddU32(index, DAT_142dccd30);
		hkVector4f d0; d0.setSub(m_clusterCenters[i + 0], pos);
		hkVector4f d1; d1.setSub(m_clusterCenters[i + 1], pos);
		hkVector4f d2; d2.setSub(m_clusterCenters[i + 2], pos);
		hkVector4f d3; d3.setSub(m_clusterCenters[i + 3], pos);
		hkVector4f dist;
		hkVector4Util::dot3_4vs4(d0, d0, d1, d1, d2, d2, d3, d3, dist);
		hkVector4fComparison closer = minDist.less(dist);
		minIndex.setSelect(closer, minIndex, index);
		minDist.setSelect(closer, minDist, dist);
	}
	{
		hkIntVector j; j.setPermutation<hkVectorPermutation::ZWXY>(minIndex);
		hkVector4f d; d.setPermutation<hkVectorPermutation::ZWXY>(minDist);
		hkVector4fComparison closer = minDist.less(d);
		minIndex.setSelect(closer, minIndex, j);
		minDist.setSelect(closer, minDist, d);
	}
	{
		hkIntVector j; j.setPermutation<hkVectorPermutation::YZWX>(minIndex);
		hkVector4f d; d.setPermutation<hkVectorPermutation::YZWX>(minDist);
		hkVector4fComparison closer = minDist.less(d);
		minIndex.setSelect(closer, minIndex, j);
	}
	minIndex.store<1>((hkUint32*)cellOut);
}
}   // namespace f4m_1417779c0

// @f4 0x141777b90
namespace f4m_141777b90 {
class hknpSpaceSplitter {
public:
    virtual ~hknpSpaceSplitter();

protected:
    struct Link { hkUint8 m_cellA; hkUint8 m_cellB; };
    hkArray<Link> m_sortedLinks;
    enum SpaceSplitterType { SINGLE, DYNAMIC, GRID };
    SpaceSplitterType m_type;
    int m_numCells;
};

class hknpDynamicSpaceSplitter : public hknpSpaceSplitter {
public:
    void islandActivatedImpl(int numBodies, const hkAabb& aabb);

private:
    unsigned char m_otherCellState[8];
    int m_numBodies;
    int m_cellPopulation[16];
    hkVector4f m_cellCenters[16];
};

// src: PC_PDB_2019 0x141777b90
void hknpDynamicSpaceSplitter::islandActivatedImpl(int numBodies, const hkAabb& aabb)
{
    if (numBodies == 0)
        return;

    const int maxCount = numBodies >> 3;
    const int totalBodies = m_numBodies + numBodies;
    m_numBodies = totalBodies;
    const int proportionalCount = m_numCells * numBodies / totalBodies;
    const int numCells = proportionalCount < maxCount ? proportionalCount : maxCount;
    if (numCells > 0) {
        hkVector4f diagonal;
        diagonal.setSub(aabb.m_max, aabb.m_min);
        const int population = numBodies / numCells;
        for (int i = 0; i < numCells; ++i) {
            int bestCell = -1;
            int minPopulation = m_numBodies;
            for (int cell = 0; cell < m_numCells; ++cell) {
                const int cellPopulation = m_cellPopulation[cell];
                if (cellPopulation < minPopulation) {
                    minPopulation = cellPopulation;
                    bestCell = cell;
                }
            }
            const float step = 1.0f / (numCells + 1);
            const hkSimdFloat32 fraction = hkSimdFloat32::fromFloat((i + 1.0f) * step);
            m_cellCenters[bestCell].setAddMul(aabb.m_min, diagonal, fraction);
            m_cellPopulation[bestCell] = population;
        }
    }
}
}   // namespace f4m_141777b90

// @f4 0x141777ca0
namespace f4m_141777ca0 {
class hknpDynamicSpaceSplitter;
void FUN_141778230(hknpDynamicSpaceSplitter* splitter, int cellCount);

class hknpSpaceSplitter
{
public:
    struct Link;
    enum SpaceSplitterType : int;
    virtual ~hknpSpaceSplitter();

    hkArray<Link> m_links;
    SpaceSplitterType m_type;
    int m_numCells;
    int m_maxNumCells;
};

struct hknpSpaceSplitterData
{
    struct Int64Vector4
    {
        hkInt64 m_x;
        hkInt64 m_y;
        hkInt64 m_z;
        hkInt64 m_w;

        inline void setZero()
        {
            m_x = 0;
            m_y = 0;
            m_z = 0;
            m_w = 0;
        }
        inline void add(const Int64Vector4& other)
        {
            m_x += other.m_x;
            m_y += other.m_y;
            m_z += other.m_z;
            m_w += other.m_w;
        }
        inline void convertToVector4(hkVector4f& out) const
        {
            out.set(static_cast<float>(m_x),
                    static_cast<float>(m_y),
                    static_cast<float>(m_z),
                    static_cast<float>(m_w));
        }
    };
    Int64Vector4 m_cellCenter[16];
};

class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

class hknpDynamicSpaceSplitter : public hknpSpaceSplitter
{
public:
    int m_totalPopulation;
    int m_populationCount[16];
    hkVector4f m_clusterCenters[16];

    void applyThreadDataImpl(hknpSpaceSplitterData const* threadData, int numThreads, hkIntSpaceUtil const* intSpaceUtil);
};

// src: PC_PDB_2019 0x141777ca0
void hknpDynamicSpaceSplitter::applyThreadDataImpl(
    hknpSpaceSplitterData const* threadData, int numThreads, hkIntSpaceUtil const* intSpaceUtil)
{
    hknpSpaceSplitterData::Int64Vector4 accumulatedCellPositions[16];

    for (int i = 0; i < m_numCells; ++i) {
        accumulatedCellPositions[i].setZero();
    }
    for (int t = 0; t < numThreads; ++t) {
        for (int i = 0; i < m_numCells; ++i) {
            accumulatedCellPositions[i].add(threadData[t].m_cellCenter[i]);
        }
    }

    m_totalPopulation = 0;

    for (int i = 0; i < m_numCells; ++i) {
        int pop = static_cast<int>(accumulatedCellPositions[i].m_w);
        m_populationCount[i] = pop;
        if (pop) {
            m_totalPopulation += pop;
            hkVector4f raw;
            accumulatedCellPositions[i].convertToVector4(raw);
            hkSimdFloat32 invPop;
            invPop.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(raw.getComponent<3>());
            raw.mul(invPop);
            raw.mul(intSpaceUtil->m_bitScaleInv);
            raw.sub(intSpaceUtil->m_bitOffsetLow);
            m_clusterCenters[i] = raw;
        } else {
            m_clusterCenters[i].setZero();
        }
    }

    FUN_141778230(this, m_numCells);
}
}   // namespace f4m_141777ca0

// @f4 0x141777e20
namespace f4m_141777e20 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkVector4f
{
public:
    __m128 quad;
};

class hknpDynamicSpaceSplitter
{
public:
    uint8_t unknown000[0x1c];
    int32_t count;
    uint8_t unknown020[0xc];
    int32_t flags[16];
    hkVector4f vectors[16];
};

void FUN_141777e20(hknpDynamicSpaceSplitter* object, const hkVector4f& shift)
{
    for (int32_t i = 0; i < object->count; ++i)
    {
        if (object->flags[i] != 0)
        {
            object->vectors[i].quad = _mm_add_ps(object->vectors[i].quad, shift.quad);
        }
    }
}
}   // namespace f4m_141777e20
