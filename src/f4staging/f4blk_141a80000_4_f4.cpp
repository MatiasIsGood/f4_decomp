// src/f4staging/f4blk_141a80000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141a84440
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141a84440 {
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
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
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

class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
class hkbNode : public hkbBindable {
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int oldSize = m_size;
        const int numAssigned = n > oldSize ? oldSize : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        destruct(m_data + n, oldSize - n);
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    hkStringPtr(const hkStringPtr& strRef);
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr& operator=(const hkStringPtr& string);
    const char* m_stringAndFlag;
};
// The annotations of one track of an animation.  src: PC_PDB_2019 (class name)
class hkaAnnotationTrack {
public:
    // One text annotation at a time.  src: PC_PDB_2019 (struct name)
    struct Annotation {
        HK_FORCE_INLINE Annotation(const Annotation& other) : m_time(other.m_time), m_text(other.m_text) {}
        HK_FORCE_INLINE Annotation& operator=(const Annotation& other)
        {
            m_time = other.m_time;
            m_text = other.m_text;
            return *this;
        }
        float m_time;          // +00
        hkStringPtr m_text;    // +08
    };

    // src: PC_PDB_2019 0x141a84440
    hkaAnnotationTrack(const hkaAnnotationTrack& that);

    hkStringPtr m_trackName;                                    // +00
    hkArray<Annotation, hkContainerHeapAllocator> m_annotations;  // +08
};

// src: PC_PDB_2019 0x141a84440
hkaAnnotationTrack::hkaAnnotationTrack(const hkaAnnotationTrack& that) : m_trackName(that.m_trackName)
{
    m_annotations = that.m_annotations;
}
}   // namespace f4m_141a84440
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141a846d0
namespace f4m_141a846d0 {
template <class T> class hkFixedArray {
  protected:
    hkPadSpu<T *> m_data;
    hkPadSpu<int> m_size;

  public:
    T *begin() { return m_data; }
    const T *begin() const { return m_data; }
    T &operator[](int i) { return m_data.val()[i]; }
    const T &operator[](int i) const { return m_data.val()[i]; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
  public:
    explicit hkLocalBuffer(int count) {
        this->m_data = hkAllocateStack<T>(count);
        this->m_size = count;
    }
    ~hkLocalBuffer() { hkDeallocateStack(this->m_data.val(), this->m_size.val()); }
};

namespace hkVector2Util {
namespace {
template <class T> struct Deque {
    hkLocalBuffer<T> storage;
    hkPadSpu<int> first, end;
    explicit Deque(int capacity) : storage(capacity) {
        end = capacity / 2 + 1;
        first = end.val();
    }
    void pushFront(const T &value) {
        int head = first - 1;
        first = head;
        storage[head] = value;
    }
    void pushBack(const T &value) { storage[end++] = value; }
    void popFront() { ++first; }
    void popBack() { --end; }
    const T &front(int offset) const { return storage[first + offset]; }
    const T &back(int offset) const { return storage[end - 1 - offset]; }
};
}
}
// @f4-second-body 0x141a86000
void FUN_141a86000(hkVector2Util::Deque<int> *deque, hkArray<int> &out) {
    int size = deque->end - deque->first;
    hkArray<int> contents(deque->storage.begin() + deque->first, size, size);
    out = contents;
}

namespace hkVector2Util {
// src: PC_PDB_2019 0x141a846d0
void convexHullSimplePolyline(const hkArrayBase<hkVector2f> &line, hkArray<int> &indicesOut) {
    int count = line.getSize();
    Deque<int> hull(count * 2 - 2);
    if (line[2].leftOfLine(line[0], line[1])) {
        hull.pushFront(0);
        hull.pushBack(1);
    } else {
        hull.pushFront(1);
        hull.pushBack(0);
    }
    hull.pushFront(2);
    hull.pushBack(2);
    hkVector2f front = line[hull.front(0)];
    hkVector2f next = line[hull.front(1)];
    hkVector2f back = line[hull.back(0)];
    hkVector2f previous = line[hull.back(1)];
    for (int i = 3; i < count; ++i) {
        if (line[i].leftOfLine(front, next) && line[i].leftOfLine(previous, back))
            continue;
        while (!line[i].leftOfLine(front, next)) {
            hull.popFront();
            front = next;
            const int &frontIndex = hull.front(1);
            next = line[frontIndex];
        }
        hull.pushFront(i);
        next = front;
        front = line[hull.front(0)];
        while (!line[i].leftOfLine(previous, back)) {
            hull.popBack();
            back = previous;
            const int &backIndex = hull.back(1);
            previous = line[backIndex];
        }
        hull.pushBack(i);
        previous = back;
        back = line[hull.back(0)];
    }
    FUN_141a86000(&hull, indicesOut);
}
}
}   // namespace f4m_141a846d0

// @f4 0x141a84b70
namespace f4m_141a84b70 {
namespace hkVector2Util {
    hkResult convexHullIndices(const hkArrayBase<hkVector2f>& points, hkArrayBase<int>& indicesOut);
}

void FUN_141a84b70(const hkArrayBase<hkVector2f>& points, hkArray<hkVector2f>& hullOut) {
    hkArray<int, hkContainerTempAllocator> indices;
    indices.setSize(points.getSize());
    hkVector2Util::convexHullIndices(points, indices);
    hullOut.reserveExactly(indices.getSize());
    for (int i = 0; i < indices.getSize(); ++i) {
        hullOut.pushBackUnchecked(points[indices[i]]);
    }
}
}   // namespace f4m_141a84b70
