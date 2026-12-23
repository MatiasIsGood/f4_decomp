// src/f4staging/f4blk_1417f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417f9090
namespace f4m_1417f9090 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f9090)

struct hkMemoryAllocator_1417f9090 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417f9090 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417f9090 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417f9090*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417f9090<Elem_1417f9090>;
}   // namespace f4m_1417f9090

// @f4 0x1417f90f0
namespace f4m_1417f90f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f90f0)

struct hkMemoryAllocator_1417f90f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417f90f0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417f90f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417f90f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417f90f0<Elem_1417f90f0>;
}   // namespace f4m_1417f90f0

// @f4 0x1417f9150
namespace f4m_1417f9150 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f9150)

struct hkMemoryAllocator_1417f9150 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417f9150 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417f9150 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417f9150*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417f9150<Elem_1417f9150>;
}   // namespace f4m_1417f9150

// @f4 0x1417f91b0
namespace f4m_1417f91b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f91b0)

struct hkMemoryAllocator_1417f91b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417f91b0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417f91b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417f91b0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417f91b0<Elem_1417f91b0>;
}   // namespace f4m_1417f91b0

// @f4 0x1417f9210
namespace f4m_1417f9210 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f9210)

struct hkMemoryAllocator_1417f9210 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417f9210 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417f9210 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417f9210*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417f9210<Elem_1417f9210>;
}   // namespace f4m_1417f9210

// @f4 0x1417f9270
namespace f4m_1417f9270 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f9270)

struct hkMemoryAllocator_1417f9270 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417f9270 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417f9270 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417f9270*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417f9270<Elem_1417f9270>;
}   // namespace f4m_1417f9270

// @f4 0x1417f92d0
namespace f4m_1417f92d0 {
struct QwordArray_1417f92d0 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern char DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, QwordArray_1417f92d0* array, uint32_t itemSize);

uint64_t* FUN_1417f92d0(QwordArray_1417f92d0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_1417f92d0

// @f4 0x1417f9320
namespace f4m_1417f9320 {
struct QwordArray_1417f92d0;

struct QwordArray_1417f9320 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern char DAT_14382a4d0;
void FUN_1414d7200(void*, QwordArray_1417f92d0*, uint32_t);

uint64_t* FUN_1417f9320(QwordArray_1417f9320* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(reinterpret_cast<uint32_t*>(&DAT_14382a4d0), reinterpret_cast<QwordArray_1417f92d0*>(array), 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_1417f9320

// @f4 0x1417f9370
namespace f4m_1417f9370 {
struct QwordArray_1417f92d0;

struct QwordArray_1417f9370 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern char DAT_14382a4d0;
void FUN_1414d7200(void*, QwordArray_1417f92d0*, uint32_t);

uint64_t* FUN_1417f9370(QwordArray_1417f9370* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(reinterpret_cast<uint32_t*>(&DAT_14382a4d0), reinterpret_cast<QwordArray_1417f92d0*>(array), 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_1417f9370

// @f4 0x1417f9420
namespace f4m_1417f9420 {
void FUN_1416dc990(void* self, int64_t index, int64_t count);

void FUN_1417f9420(void* self, int32_t index)
{
    FUN_1416dc990(static_cast<char*>(self) + 0x10, index, -1);
}
}   // namespace f4m_1417f9420

// @f4 0x1417f9430
namespace f4m_1417f9430 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1416dc990(void*, void*, __int64);

void FUN_1417f9430(Object* apArg1, void* apArg2)
{
    FUN_1416dc990(&apArg1->m10, apArg2, -1);
}
}   // namespace f4m_1417f9430

// @f4 0x1417f9440
namespace f4m_1417f9440 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1416dc990(void*, void*, __int64);

void FUN_1417f9440(Object* apArg1, void* apArg2)
{
    FUN_1416dc990(&apArg1->m10, apArg2, -1);
}
}   // namespace f4m_1417f9440

// @f4 0x1417f9450
namespace f4m_1417f9450 {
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
    T& expandOne() {
        if (this->m_size == this->getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        return this->m_data[this->m_size++];
    }
    T& operator[](int i) { return this->m_data[i]; }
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
template <class K, class V, class A> class hkPointerMap { public: uint64_t m_a, m_b; };
template <class K, class V, class M>
class hkSerializeMultiMap {
protected:
    struct Value { V value; int next; };
    int getFreeIndex();
public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;   // 00
    M m_indexMap;                                            // 10
    int m_freeChainStart;                                    // 20
};
typedef hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator> > IntMultiMap;

// src: PC_PDB_2019 0x1417f9450
template <>
int IntMultiMap::getFreeIndex() {
    int index = m_freeChainStart;
    if (index != -1) {
        m_freeChainStart = m_valueChain[index].next;
        return index;
    }
    index = m_valueChain.m_size;
    m_valueChain.expandOne();
    return index;
}
}   // namespace f4m_1417f9450

// @f4 0x1417f94b0
namespace f4m_1417f94b0 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elemSize);
};

template <typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    struct Item
    {
        V value;
        int next;
    };

    int getFreeIndex();

    Item* m_data;               // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
    char m_indexMap[0x10];      // 0x10
    int m_freeList;             // 0x20
};

template <typename K, typename V, typename A> class hkPointerMap { };
struct hkContainerHeapAllocator { };

// src: PC_PDB_2019 0x1417f94b0
template <>
int hkSerializeMultiMap<const char*, int, hkPointerMap<const char*, int, hkContainerHeapAllocator> >::getFreeIndex()
{
    int index = m_freeList;
    if (index != -1)
    {
        m_freeList = m_data[index].next;
        return index;
    }
    index = m_size;
    if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, 8);
    ++m_size;
    return index;
}
}   // namespace f4m_1417f94b0

// @f4 0x1417f9510
namespace f4m_1417f9510 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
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
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getSize() const { return m_size; }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        return m_data[m_size++];
    }

    T& expandOne() { return _expandOne(Allocator::get(this)); }

    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

protected:
    // A recycled slot from the free list, or a new one at the end of the value chain.
    // src: PC_PDB_2019 0x1417f9510
    int getFreeIndex()
    {
        int i;
        if (m_freeChainStart != -1)
        {
            i = m_freeChainStart;
            m_freeChainStart = m_valueChain[i].next;
        }
        else
        {
            i = m_valueChain.getSize();
            m_valueChain.expandOne();
        }
        return i;
    }

public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    void* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template int hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> >::getFreeIndex();
}   // namespace f4m_1417f9510

// @f4 0x1417f9760
namespace f4m_1417f9760 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

int FUN_1416dc770(void*, void*, void*);

void* FUN_1417f9760(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg2->m0 = (FUN_1416dc770(apArg1, apArg3, apArg3) <= apArg1->mc);
    return apArg2;
}
}   // namespace f4m_1417f9760

// @f4 0x1417f9790
namespace f4m_1417f9790 {
// src: PC_PDB_2019 0x1417f9790
// HeapArray<UidItem>::insert
// Keeps the uid list ordered by patch index: inserts before the first entry whose patch index is greater,
// otherwise appends at the end.

class hkMemoryAllocator;

// The heap allocator instance this unit's containers use.
extern "C" hkMemoryAllocator DAT_14382a4d0;

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

struct UidItem
{
	unsigned __int64 uid;	// 0x00
	int patchIndex;			// 0x08
};

struct hkContainerHeapAllocator
{
};

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int index, T const& t);

	int getSize() const
	{
		return m_size;
	}

	T& operator[](int index)
	{
		return m_data[index];
	}

protected:
	T* m_data;				// 0x00
	int m_size;				// 0x08
	int m_capacityAndFlags;	// 0x0C

	int getCapacity() const
	{
		return m_capacityAndFlags & 0x3FFFFFFF;
	}
};

template <class T, class A>
class hkArray : public hkArrayBase<T>
{
public:
	void pushBack(const T& e)
	{
		if (m_size == getCapacity())
			hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(T));

		T* slot = &m_data[m_size];
		if (slot)
			new (slot) T(e);
		++m_size;
	}
};

template <class T>
struct HeapArray
{
	void insert(const T& e);

	hkArray<T, hkContainerHeapAllocator> m_elems;
};

inline bool patchIndexLess(int key, UidItem item)
{
	return key < item.patchIndex;
}

template <>
void HeapArray<UidItem>::insert(const UidItem& e)
{
	for (int i = 0; i < m_elems.getSize(); ++i)
	{
		if (patchIndexLess(e.patchIndex, m_elems[i]))
		{
			m_elems._insertAt(DAT_14382a4d0, i, e);
			return;
		}
	}
	m_elems.pushBack(e);
}
}   // namespace f4m_1417f9790

// @f4 0x1417f9870
namespace f4m_1417f9870 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    VAL getWithDefault(KEY key, VAL def) const;

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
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

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    V getWithDefault(K key, V def) const { return V(m_map.getWithDefault(hkUlong(key), hkUlong(def))); }

    hkBool32 insert(K key, V val) { return m_map.insert(hkUlong(key), hkUlong(val)); }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Adds v to the front of the chain of k.
    // src: PC_PDB_2019 0x1417f9870
    hkBool32 insert(K k, const V& v)
    {
        int next = m_indexMap.getWithDefault(k, -1);
        int i = getFreeIndex();
        Value& slot = m_valueChain[i];
        slot.value = v;
        slot.next = next;
        return m_indexMap.insert(k, i);
    }

protected:
    int getFreeIndex();

public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

template hkBool32 hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator> >::insert(int k, const int& v);
}   // namespace f4m_1417f9870

// @f4 0x1417f98f0
namespace f4m_1417f98f0 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    VAL getWithDefault(KEY key, VAL def) const;

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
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

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    V getWithDefault(K key, V def) const { return V(m_map.getWithDefault(hkUlong(key), hkUlong(def))); }

    hkBool32 insert(K key, V val) { return m_map.insert(hkUlong(key), hkUlong(val)); }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Adds v to the front of the chain of k.
    // src: PC_PDB_2019 0x1417f98f0
    hkBool32 insert(K k, const V& v)
    {
        int next = m_indexMap.getWithDefault(k, -1);
        int i = getFreeIndex();
        Value& slot = m_valueChain[i];
        slot.value = v;
        slot.next = next;
        return m_indexMap.insert(k, i);
    }

protected:
    int getFreeIndex();

public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

typedef const char* ConstCharPtr;

template hkBool32 hkSerializeMultiMap<ConstCharPtr, int, hkPointerMap<ConstCharPtr, int, hkContainerHeapAllocator> >::insert(ConstCharPtr k, const int& v);
}   // namespace f4m_1417f98f0

// @f4 0x1417f9970
namespace f4m_1417f9970 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    VAL getWithDefault(KEY key, VAL def) const;

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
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

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    V getWithDefault(K key, V def) const { return V(m_map.getWithDefault(hkUlong(key), hkUlong(def))); }

    hkBool32 insert(K key, V val) { return m_map.insert(hkUlong(key), hkUlong(val)); }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Adds v to the front of the chain of k.
    // src: PC_PDB_2019 0x1417f9970
    hkBool32 insert(K k, const V& v)
    {
        int next = m_indexMap.getWithDefault(k, -1);
        int i = getFreeIndex();
        Value& slot = m_valueChain[i];
        slot.value = v;
        slot.next = next;
        return m_indexMap.insert(k, i);
    }

protected:
    int getFreeIndex();

public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

template hkBool32 hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> >::insert(unsigned __int64 k, const int& v);
}   // namespace f4m_1417f9970

// @f4 0x1417f9a30
namespace f4m_1417f9a30 {
void FUN_1417c90b0(void*, void*);

void* FUN_1417f9a30(void* apArg1, void* apArg2)
{
    FUN_1417c90b0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417f9a30

// @f4 0x1417f9a90
namespace f4m_1417f9a90 {
// FUN_1417f9a90: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void FUN_1417f9a90(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1417f9a90(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1417f9a90(const uint64_t& t);
}   // namespace f4m_1417f9a90

// @f4 0x1417f9af0
namespace f4m_1417f9af0 {
struct Entry
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char DAT_14382a4d0[];

void FUN_1414d7200(unsigned char* allocator, Array* array, int entrySize);

void FUN_1417f9af0(Array* array, const Entry* source)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->unknown000 = source->unknown000;
        entry->unknown008 = source->unknown008;
    }
    array->count++;
}
}   // namespace f4m_1417f9af0

// @f4 0x1417f9b70
namespace f4m_1417f9b70 {
void FUN_1417c9130(void*, void*);

void* FUN_1417f9b70(void* apArg1, void* apArg2)
{
    FUN_1417c9130(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417f9b70

// @f4 0x1417f9c10
namespace f4m_1417f9c10 {
struct Source_1417f9c10
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t count;   
};

extern const char DAT_14382a4d0[];

void FUN_1414d7140(void* dest, const char* format, Source_1417f9c10* source, int index, int size);

uint32_t* FUN_1417f9c10(Source_1417f9c10* source, uint32_t* dest, int index)
{
    if ((int)(source->count & 0x3fffffff) < index)
    {
        FUN_1414d7140(dest, DAT_14382a4d0, source, index, 0x10);
        return dest;
    }

    *dest = 0;
    return dest;
}
}   // namespace f4m_1417f9c10

// @f4 0x1417f9c60
namespace f4m_1417f9c60 {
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

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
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
    // src: PC_PDB_2019 0x1417f9c60
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<int, hkContainerHeapAllocator>::setSize(int n, int const& fill);
}   // namespace f4m_1417f9c60

// @f4 0x1417f9d00
namespace f4m_1417f9d00 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_1417f9d00 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_1417f9d00 {
    uint8_t unk00[8];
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

// src: PC_PDB_2019 0x1417f9d00
template <>
void hkArray<Elem_1417f9d00, Alloc_1417f9d00>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1417f9d00::get(), this, newCap, static_cast<int>(sizeof(Elem_1417f9d00)));
    }
    m_size = n;
}
}   // namespace f4m_1417f9d00

// @f4 0x1417f9d60
namespace f4m_1417f9d60 {
struct hkDataClass_MemberInfo {
 void* field00; void* field08; void* field10; void* field18;
 hkDataClass_MemberInfo():field00(0),field08(0),field10(0),field18(0){}
};
// src: PC_PDB_2019 0x1417f9d60
void FUN_1417f9d60(hkArray<hkDataClass_MemberInfo,hkContainerHeapAllocator>* self,int size){self->setSize(size);}
}   // namespace f4m_1417f9d60

// @f4 0x1417f9df0
namespace f4m_1417f9df0 {
void FUN_1417f9df0(uint64_t *argument1,uint64_t *argument2)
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
}   // namespace f4m_1417f9df0

// @f4 0x1417f9e20
namespace f4m_1417f9e20 {
// src: PC_PDB_2019 0x1417f9e20  HeapArray<UidItem>::top
struct HeapArray
{
    void* topPtr;             // 0x00
    void* top() const;
};

void* HeapArray::top() const
{
    return topPtr;
}
}   // namespace f4m_1417f9e20

// @f4 0x1417f9e30
namespace f4m_1417f9e30 {
const char* FUN_1417f9e30()
{
    return "hk_2014.1.0-r1";
}
}   // namespace f4m_1417f9e30

// @f4 0x1417f9e40
namespace f4m_1417f9e40 {
struct Range_1417f9e40 {
    uint8_t data[0x10];
};

void FUN_141938940(Range_1417f9e40* out, uint64_t first, uint64_t second);
uint8_t* FUN_141938990(Range_1417f9e40* range, uint8_t* out);
void* FUN_1419389b0(Range_1417f9e40* range);
int FUN_1417c4730(void* value);
void* FUN_1419389c0(Range_1417f9e40* range);
void FUN_1416550a0(void* second, void* first, int mode);

void FUN_1417f9e40(uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4)
{
    Range_1417f9e40 rangeA;
    Range_1417f9e40 rangeB;
    uint8_t flag;

    FUN_141938940(&rangeA, a1, a2);
    FUN_141938940(&rangeB, a3, a4);

    if (!*FUN_141938990(&rangeA, &flag))
        return;
    if (!*FUN_141938990(&rangeB, &flag))
        return;

    int mode = FUN_1417c4730(FUN_1419389b0(&rangeB));
    void* first = FUN_1419389c0(&rangeA);
    void* second = FUN_1419389c0(&rangeB);
    FUN_1416550a0(second, first, mode);
}
}   // namespace f4m_1417f9e40
