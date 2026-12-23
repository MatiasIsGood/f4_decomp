// src/f4staging/f4blk_141910000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x14191a7d0
namespace f4m_14191a7d0 {
// addr: 0x1418fb330
// src: reasoned name

struct SubTask1418fb330
{
};

struct Less1418fb330
{
};

extern "C" void FUN_141797c60(SubTask1418fb330* arr, int low, int high, Less1418fb330 comp);

void FUN_14191a7d0(SubTask1418fb330* arr, int size)
{
    Less1418fb330 comp = {};
    if (size > 1)
        FUN_141797c60(arr, 0, size - 1, comp);
}
}   // namespace f4m_14191a7d0

// @f4 0x14191a7f0
namespace f4m_14191a7f0 {
struct IntArray_14191a7f0 {
    int32_t* data;      
    uint32_t unk08;     
    uint32_t unk0c;     
};

struct IntArrayOwner_14191a7f0 {
    uint32_t unk00;     
    uint32_t unk04;     
    uint32_t unk08;     
    uint32_t unk0c;     
    uint32_t unk10;     
    uint32_t unk14;     
    uint32_t unk18;     
    uint32_t unk1c;     
};

extern uint32_t DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, IntArray_14191a7f0* array, uint32_t allocatorTag);

void FUN_14191a7f0(IntArrayOwner_14191a7f0* owner, int32_t value)
{
    IntArray_14191a7f0* array = (IntArray_14191a7f0*)&owner->unk10;

    if (array->unk08 == (array->unk0c & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
}
}   // namespace f4m_14191a7f0

// @f4 0x14191a840
namespace f4m_14191a840 {
// Havok: grows the node pool of a hybrid AABB tree and queues the new node indices as free.

// src: Havok (class name)
struct hkResult {
    hkResult(int result) : m_enum(result) {}

    int m_enum;
};

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 (symbol name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elementSize);
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n) {
            const int doubled = capacity * 2;
            hkArrayUtil::_reserve(Allocator::get(), this, n < doubled ? doubled : n, sizeof(T));
        }
    }

    void setSize(int n)
    {
        reserve(n);
        m_size = n;
    }

    void pushBackUnchecked(const T& value)
    {
        m_data[m_size] = value;
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
struct hkAabb16 {
    uint16_t m_min[3];  // src: Havok
    uint16_t m_key;     // src: Havok
    uint16_t m_max[3];  // src: Havok
    uint16_t m_key1;    // src: Havok
};

// src: Havok (class name)
template <class KeyType, class IndexType, class AabbType>
class hknpHybridAabbTree {
public:
    // src: Havok (class name)
    struct Node {
        AabbType m_aabb;         // src: reasoned name
        IndexType m_children[2];  // src: reasoned name
        IndexType m_parent;      // src: reasoned name
        KeyType m_key;           // src: reasoned name
    };

    // src: Havok (class name)
    class NodeManager {
    public:
        void reserve(unsigned int numNodes);

        hkArray<Node> m_nodes;     // src: reasoned name
        hkArray<int> m_freeNodes;  // src: reasoned name
    };
};

// src: PC_PDB_2019 0x14191a840
template <class KeyType, class IndexType, class AabbType>
void hknpHybridAabbTree<KeyType, IndexType, AabbType>::NodeManager::reserve(unsigned int numNodes)
{
    const int oldSize = m_nodes.getSize();
    if (oldSize < int(numNodes)) {
        m_nodes.setSize(numNodes);
        m_freeNodes.reserve(numNodes);
        for (int i = int(numNodes) - 1; i >= oldSize; i--) {
            m_freeNodes.pushBackUnchecked(i);
        }
    }
}

template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::NodeManager::reserve(unsigned int);
}   // namespace f4m_14191a840

// @f4 0x14191a900
namespace f4m_14191a900 {
struct hkAabb16;

template <class T0, class T1, class T2>
struct hknpHybridAabbTree {
    struct NodeManager {
        char m_space[8];
        unsigned int m_base;
        char m_space2[0xc];
        unsigned int m_field18;
        void reserve(unsigned int);
        void FUN_14191a900(unsigned int count);
    };
};

typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::NodeManager Manager;

void Manager::FUN_14191a900(unsigned int count) {
    unsigned int current = m_field18;
    if (current >= count)
        return;
    unsigned int delta = m_base - current + count;
    reserve(delta);
}
}   // namespace f4m_14191a900

// @f4 0x14191a920
namespace f4m_14191a920 {
// FUN_14191a920: copy one aligned 16-byte SSE vector from src to dst.
void FUN_14191a920(__m128* dst, const __m128* src) {
    *dst = *src;
}
}   // namespace f4m_14191a920

// @f4 0x14191a930
namespace f4m_14191a930 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_14191a930 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_14191a930 {
    uint8_t unk00[512];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x14191a930
template <>
void hkArray<Elem_14191a930, Alloc_14191a930>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_14191a930::get(), this, newCap, static_cast<int>(sizeof(Elem_14191a930)));
    }
    m_size = n;
}
}   // namespace f4m_14191a930

// @f4 0x14191a990
namespace f4m_14191a990 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_14191a990 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_14191a990 {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x14191a990
template <>
void hkArray<Elem_14191a990, Alloc_14191a990>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_14191a990::get(), this, newCap, static_cast<int>(sizeof(Elem_14191a990)));
    }
    m_size = n;
}
}   // namespace f4m_14191a990

// @f4 0x14191a9f0
namespace f4m_14191a9f0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_14191a9f0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_14191a9f0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x14191a9f0
template <>
void hkArray<Elem_14191a9f0, Alloc_14191a9f0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_14191a9f0::get(), this, newCap, static_cast<int>(sizeof(Elem_14191a9f0)));
    }
    m_size = n;
}
}   // namespace f4m_14191a9f0

// @f4 0x14191aa90
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_14191aa90 {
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
class hkStringBuf;
// A piece of work a thread can run.  src: modding community (Buffout 4 PDB)
class hkTask : public hkReferencedObject {
public:
    // Objects of this class come from the thread's heap.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    // src: PC_PDB_2019 (bound name)
    virtual void process() = 0;
    // src: PC_PDB_2019 (bound name)
    virtual void getName(hkStringBuf& nameOut, hkStringBuf* detailOut) const;
};
class hknpHybridBroadPhaseTaskContext;
// A pair of body ids.  src: PC_PDB_2019 (type name); fields src: reasoned
struct hknpBodyIdPair {
    unsigned int m_bodyA;
    unsigned int m_bodyB;
};
// An array whose first elements live inside the object, on a 16-byte boundary.  src: modding community (Havok
// headers)
template <typename T, int N>
class hkInplaceArrayAligned16 : public hkArray<T> {
public:
    HK_FORCE_INLINE hkInplaceArrayAligned16(int size = 0) : hkArray<T>(m_storage, size, N) {}
    int m_padding;
    __declspec(align(16)) T m_storage[N];
};
// Updates the broad phase for the bodies that moved.  src: PC_PDB_2019 (class name); fields src: reasoned
class hknpHBPUpdateDirtyBodiesTask : public hkTask {
public:
    HK_FORCE_INLINE hknpHBPUpdateDirtyBodiesTask(hknpHybridBroadPhaseTaskContext* context) : m_context(context) {}
    // src: PC_PDB_2019 (bound name)
    virtual void process();
    hknpHybridBroadPhaseTaskContext* m_context;    // +10
    unsigned char pad18[0x8];
};
// Rebuilds one tree of the broad phase.  src: PC_PDB_2019 (class name); fields src: reasoned
class hknpHBPUpdateTreeTask : public hkTask {
public:
    HK_FORCE_INLINE hknpHBPUpdateTreeTask(hknpHybridBroadPhaseTaskContext* context, int treeIndex) : m_context(context), m_treeIndex(treeIndex) {}
    // src: PC_PDB_2019 (bound name)
    virtual void process();
    hknpHybridBroadPhaseTaskContext* m_context;    // +10
    int m_treeIndex;                               // +18
    unsigned char pad1c[0x4];
};
// Finds the overlapping pairs between two trees.  src: PC_PDB_2019 (class name); fields src: reasoned
class hknpHBPTreeVsTreeTask : public hkTask {
public:
    HK_FORCE_INLINE hknpHBPTreeVsTreeTask(hknpHybridBroadPhaseTaskContext* context, int taskIndex) : m_context(context), m_taskIndex(taskIndex) {}
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpHBPTreeVsTreeTask();
    // src: PC_PDB_2019 (bound name)
    virtual void process();
    hknpHybridBroadPhaseTaskContext* m_context;    // +10
    int m_taskIndex;                               // +18
    unsigned char pad1c[0x24];
    hkInplaceArrayAligned16<hknpBodyIdPair, 24> m_newPairs;    // +40
};
// Finishes the broad phase update.  src: PC_PDB_2019 (class name); fields src: reasoned
class hknpHBPFinishUpdateTask : public hkTask {
public:
    HK_FORCE_INLINE hknpHBPFinishUpdateTask(hknpHybridBroadPhaseTaskContext* context) : m_context(context) {}
    // src: PC_PDB_2019 (bound name)
    virtual void process();
    hknpHybridBroadPhaseTaskContext* m_context;    // +10
    unsigned char pad18[0x8];
};
class hknpSimulationContext;
class hknpHybridBroadPhase;
class hknpBody;
struct hkAabb16;
class hknpBodyManager;
template <class T> class hkBlockStream;
// What the broad phase tasks share.  src: PC_PDB_2019 0x14191aa90 (class, fields)
class hknpHybridBroadPhaseTaskContext {
public:
    // src: PC_PDB_2019 (bound name)
    hknpHybridBroadPhaseTaskContext();
    hknpSimulationContext* m_simulationContext;              // +00
    hknpHybridBroadPhase* m_broadPhase;                      // +08
    hknpBody* m_bodies;                                      // +10
    const hkAabb16* m_previousAabbs;                         // +18
    hknpBodyManager* m_bodyManager;                          // +20
    hknpHBPUpdateDirtyBodiesTask* m_updateDirtyBodiesTask;   // +28
    hknpHBPUpdateTreeTask* m_updateTreeTaskPool[8];          // +30
    hknpHBPTreeVsTreeTask* m_treeVsTreeTaskPool[16];         // +70
    hknpHBPFinishUpdateTask* m_finishUpdateTask;             // +F0
    hkBlockStream<hknpBodyIdPair>* m_newPairsStream;         // +F8
};

// Makes the tasks once, so each step can reuse them.  src: PC_PDB_2019 0x14191aa90
hknpHybridBroadPhaseTaskContext::hknpHybridBroadPhaseTaskContext()
{
    m_updateDirtyBodiesTask = new hknpHBPUpdateDirtyBodiesTask(this);
    m_finishUpdateTask = new hknpHBPFinishUpdateTask(this);
    for (int i = 0; i < 8; i++) {
        m_updateTreeTaskPool[i] = new hknpHBPUpdateTreeTask(this, i);
    }
    for (int i = 0; i < 16; i++) {
        m_treeVsTreeTaskPool[i] = new hknpHBPTreeVsTreeTask(this, i);
    }
}
}   // namespace f4m_14191aa90
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14191ac10
namespace f4m_14191ac10 {
typedef void (*Callback2V)(uint64_t, uint64_t);

void FUN_14191ac10(int64_t argument1)
{
  uint64_t *value1;
  int64_t *value2;
  int64_t value3;

  value1 = *(uint64_t **)(argument1 + 0x28);
  if (value1 != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
  }
  value1 = *(uint64_t **)(argument1 + 0xf0);
  if (value1 != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
  }
  value2 = (int64_t *)(argument1 + 0x30);
  value3 = 8;
  do {
    value1 = (uint64_t *)*value2;
    if (value1 != (uint64_t *)0x0) {
      ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
    }
    value2 = value2 + 1;
    value3 = value3 + -1;
  } while (value3 != 0);
  value2 = (int64_t *)(argument1 + 0x70);
  value3 = 0x10;
  do {
    value1 = (uint64_t *)*value2;
    if (value1 != (uint64_t *)0x0) {
      ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
    }
    value2 = value2 + 1;
    value3 = value3 + -1;
  } while (value3 != 0);
  return;
}
}   // namespace f4m_14191ac10
