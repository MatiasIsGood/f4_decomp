// src/f4staging/f4blk_1417c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1417c8010
namespace f4m_1417c8010 {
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

void FUN_1417c8010(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_1417c8010

// @f4 0x1417c8070
namespace f4m_1417c8070 {
// src: PC_PDB_2019 0x1417c8070
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed_1417c8070
{
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417c8070
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed_1417c8070>;
}   // namespace f4m_1417c8070

// @f4 0x1417c80c0
namespace f4m_1417c80c0 {
class hkMemoryAllocator;

// src: PC_PDB_2019 (hkArrayUtil::_reserveMore)
struct hkArrayUtil
{
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// Copy-constructs n elements in place (Havok's hkArrayUtil::construct).
template <class T>
inline void hkConstructElements(T* p, int n, const T& t)
{
	for (int i = 0; i < n; ++i)
		p[i] = t;
}

// src: PC_PDB_2019 (hkArrayBase<T>: data, size, capacity and flags)
template <class T>
class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3fffffff };

	void _pushBack(hkMemoryAllocator& alloc, const T& e);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1417c80c0
template <class T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& e)
{
	if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	hkConstructElements(m_data + m_size, 1, e);
	m_size++;
}

template void hkArrayBase<char*>::_pushBack(hkMemoryAllocator& alloc, char* const& e);
}   // namespace f4m_1417c80c0

// @f4 0x1417c8110
namespace f4m_1417c8110 {
struct QwordArray_1417c84a0;

struct Object_1417c8110 {
    uint64_t unk00;     
    uint64_t unk08;     
    uint64_t unk10;     
    uint64_t unk18;     
    uint64_t unk20;     
};

struct EntryArray_1417c8110 {
    Object_1417c8110* items;   
    int32_t size;             
    uint32_t sizeAndFlags;    
};
void FUN_1414d7200(void*,QwordArray_1417c84a0*,uint32_t);

void FUN_1417c8110(EntryArray_1417c8110* array, void* lock, const Object_1417c8110* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        FUN_1414d7200(lock, (QwordArray_1417c84a0*)array, 0x28);

    Object_1417c8110* slot = &array->items[array->size];
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk08 = entry->unk08;
        slot->unk10 = entry->unk10;
        slot->unk18 = entry->unk18;
        slot->unk20 = entry->unk20;
    }
    ++array->size;
}
}   // namespace f4m_1417c8110

// @f4 0x1417c8200
namespace f4m_1417c8200 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_1417c8200 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint8_t DAT_14382a4d0;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_1417c8200 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void FUN_1417c8200(PointerArray_1417c8200* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_1417c8200* allocator = reinterpret_cast<Object_1417c8200*>(&DAT_14382a4d0);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417c8200

// @f4 0x1417c8260
namespace f4m_1417c8260 {
// src: PC_PDB_2019 0x1417c8260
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkRelocationInfo
{
	struct Finish
	{
	public:
		char m_pad[16];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1417c8260
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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
template hkArray<hkRelocationInfo::Finish, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_1417c8260

// @f4 0x1417c82c0
namespace f4m_1417c82c0 {
// src: PC_PDB_2019 0x1417c82c0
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

namespace hkRelocationInfo
{
	struct Global
	{
		char m_pad[32];
	};
}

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

// src: PC_PDB_2019 0x1417c82c0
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

// src: PC_PDB_2019 0x1417c82c0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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

template void hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1417c82c0

// @f4 0x1417c8320
namespace f4m_1417c8320 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_1417c8320;
struct Object2_1417c8320;

struct Object_1417c8320
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2_1417c8320
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_14382a4d0[];

// hkArray<hkRelocationInfo::Import,hkContainerHeapAllocator>::clearAndDeallocate in the 2019 PC symbols; placeholder name kept (template: hkArray<hkRelocationInfo::Import,hkContainerHeapAllocator>::clearAndDeallocate)
void FUN_1417c8320(Object_1417c8320* apArg1)
{
    int value = apArg1->mc;
    apArg1->m8 = 0;
    if (value >= 0)
    {
        ((Object2_1417c8320*)DAT_14382a4d0)->vf4(apArg1->m0, (value & 0x3fffffff) * 0x10);
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
}
}   // namespace f4m_1417c8320

// @f4 0x1417c8380
namespace f4m_1417c8380 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_1417c8380 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint8_t DAT_14382a4d0;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_1417c8380 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void FUN_1417c8380(PointerArray_1417c8380* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_1417c8380* allocator = reinterpret_cast<Object_1417c8380*>(&DAT_14382a4d0);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417c8380

// @f4 0x1417c83e0
namespace f4m_1417c83e0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void bufFree(void* p, int numBytes);
};

// the container heap allocator instance
extern unsigned char DAT_14382a4d0[];

struct hkContainerHeapAllocator;

class hkPackfileWriter
{
public:
    struct PendingWrite
    {
        uint8_t pad0[0x28];
    };
};

template <class T, class Allocator>
class hkArray
{
public:
    void clearAndDeallocate();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1417c83e0
template <>
void hkArray<hkPackfileWriter::PendingWrite, hkContainerHeapAllocator>::clearAndDeallocate()
{
    int capacityAndFlags = m_capacityAndFlags;
    m_size = 0;
    if (capacityAndFlags >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0)->bufFree(m_data, (capacityAndFlags & 0x3fffffff) * int(sizeof(hkPackfileWriter::PendingWrite)));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1417c83e0

// @f4 0x1417c8440
namespace f4m_1417c8440 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_1417c8440 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint8_t DAT_14382a4d0;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_1417c8440 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void FUN_1417c8440(PointerArray_1417c8440* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_1417c8440* allocator = reinterpret_cast<Object_1417c8440*>(&DAT_14382a4d0);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417c8440

// @f4 0x1417c84a0
namespace f4m_1417c84a0 {
struct QwordArray_1417c84a0 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint8_t DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, QwordArray_1417c84a0* array, uint32_t itemSize);

uint64_t* FUN_1417c84a0(QwordArray_1417c84a0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_1417c84a0

// @f4 0x1417c8560
namespace f4m_1417c8560 {
// The static member hkContainerHeapAllocator::s_alloc, declared as a placeholder global because the checker binds only
// placeholders.

// src: Havok 2014.1.0 SDK, Common/Serialize/Util/hkSerializeMultiMap.h and .inl, Common/Base/Container/Array/hkArray.h
// and .inl, hkArrayUtil.h, Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1417c8560 (hkSerializeMultiMap<const void*, int, hkPointerMap<const void*, int,
// hkContainerHeapAllocator> >::getFreeIndex), 0x1414d7200 (hkArrayUtil::_reserveMore)
// src: PDB 1.10.155 (the layout of hkSerializeMultiMap)
class hkMemoryAllocator;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }

    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        return m_data[m_size++];
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    T& expandOne() { return this->_expandOne(Allocator().get(this)); }
};

template <typename KEY, typename VALUE, typename ALLOC>
class hkPointerMap;

template <typename KEY, typename VALUE, typename INDEXMAPTYPE>
class hkSerializeMultiMap
{
protected:
    int getFreeIndex();

public:
    struct Value
    {
        uint8_t unknown000[0x4];
        int next;
    };

    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    uint8_t unknown010[0x10];
    int m_freeChainStart;
};

template <typename KEY, typename VALUE, typename INDEXMAPTYPE>
int hkSerializeMultiMap<KEY, VALUE, INDEXMAPTYPE>::getFreeIndex()
{
    int i;
    if (m_freeChainStart != -1)
    {
        i = m_freeChainStart;
        m_freeChainStart = m_valueChain[m_freeChainStart].next;
    }
    else
    {
        i = m_valueChain.getSize();
        m_valueChain.expandOne();
    }
    return i;
}

template int hkSerializeMultiMap<const void*, int, hkPointerMap<const void*, int, hkContainerHeapAllocator> >::getFreeIndex();
}   // namespace f4m_1417c8560

// @f4 0x1417c8630
namespace f4m_1417c8630 {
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

void* FUN_1417c8630(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg2->m0 = (FUN_1416dc770(apArg1, apArg3, apArg3) <= apArg1->mc);
    return apArg2;
}
}   // namespace f4m_1417c8630

// @f4 0x1417c8660
namespace f4m_1417c8660 {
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

void* FUN_1417c8660(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg2->m0 = (FUN_1416dc770(apArg1, apArg3, apArg3) <= apArg1->mc);
    return apArg2;
}
}   // namespace f4m_1417c8660

// @f4 0x1417c8710
namespace f4m_1417c8710 {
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
    // src: PC_PDB_2019 0x1417c8710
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

typedef const void* ConstVoidPtr;

template hkBool32 hkSerializeMultiMap<ConstVoidPtr, int, hkPointerMap<ConstVoidPtr, int, hkContainerHeapAllocator> >::insert(ConstVoidPtr k, const int& v);
}   // namespace f4m_1417c8710

// @f4 0x1417c87b0
namespace f4m_1417c87b0 {
// FUN_1417c87b0: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void FUN_1417c87b0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1417c87b0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1417c87b0(const uint64_t& t);
}   // namespace f4m_1417c87b0

// @f4 0x1417c8810
namespace f4m_1417c8810 {
struct QwordArray_1417c84a0;

struct Object_1417c8810 {
    uint64_t unk00;     
    uint64_t unk08;     
    uint64_t unk10;     
    uint64_t unk18;     
    uint64_t unk20;     
};

struct EntryArray_1417c8810 {
    Object_1417c8810* items;   
    int32_t size;             
    uint32_t sizeAndFlags;    
};

extern uint8_t DAT_14382a4d0;
void FUN_1414d7200(void*,QwordArray_1417c84a0*,uint32_t);

void FUN_1417c8810(EntryArray_1417c8810* array, const Object_1417c8810* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (QwordArray_1417c84a0*)array, 0x28);

    Object_1417c8810* slot = &array->items[array->size];
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk08 = entry->unk08;
        slot->unk10 = entry->unk10;
        slot->unk18 = entry->unk18;
        slot->unk20 = entry->unk20;
    }
    ++array->size;
}
}   // namespace f4m_1417c8810

// @f4 0x1417c88c0
namespace f4m_1417c88c0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t DAT_14382a4d0;
extern void FUN_1416550c0(uint64_t, uint64_t, uint64_t);

uint64_t * FUN_1417c88c0(uint64_t *argument1)
{
  uint64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(DAT_14382a4d0 + 8)))((uint64_t)(&DAT_14382a4d0), (uint64_t)(0x180));
  *argument1 = value1;
  FUN_1416550c0((uint64_t)(value1), (uint64_t)(0xff), (uint64_t)(0x180));
  *(uint32_t *)(argument1 + 1) = 0;
  *(uint32_t *)((int64_t)argument1 + 0xc) = 0xf;
  return argument1;
}
}   // namespace f4m_1417c88c0

// @f4 0x1417c8910
namespace f4m_1417c8910 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// the container heap allocator instance
extern unsigned char DAT_14382a4d0[];

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

template <class OPS, class ALLOC>
class hkCachedHashMap
{
public:
    struct Elem
    {
        unsigned __int64 hash;
        unsigned __int64 key;
        unsigned __int64 value;
    };

    ~hkCachedHashMap();

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    OPS m_ops;
};

// src: PC_PDB_2019 0x1417c8910
template <>
hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::~hkCachedHashMap()
{
    reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0)->blockFree(m_elem, sizeof(Elem) * (m_hashMod + 1));
}
}   // namespace f4m_1417c8910

// @f4 0x1417c8940
namespace f4m_1417c8940 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1417c8940(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x18));
  return;
}
}   // namespace f4m_1417c8940

// @f4 0x1417c8990
namespace f4m_1417c8990 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void FUN_1417c8990(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1417c8990

// @f4 0x1417c89d0
namespace f4m_1417c89d0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct hkResult {
    hkResult() {}
    int m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    T* _expandBy(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

void FUN_1416550a0(void* dst, const void* src, int nbytes);   // hkString::memCpy (folded with hkString::memSet)
struct hkStringMapOperations {
    uint64_t unk00;
};
template <class Ops, class Allocator>
class hkCachedHashMap {
public:
    struct Elem {
        uint64_t key;
        uint64_t hash;
        uint64_t value;
    };
    hkCachedHashMap& operator=(const hkCachedHashMap* other);
    Elem* m_elem;            // 00
    int m_numElems;          // 08
    int m_hashMod;           // 0c
    Ops m_ops;               // 10
};

// src: PC_PDB_2019 0x1417c89d0
template <>
hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>& hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::operator=(const hkCachedHashMap* other) {
    hkContainerHeapAllocator::get().blockFree(m_elem, sizeof(Elem) * (m_hashMod + 1));
    m_hashMod = other->m_hashMod;
    m_numElems = other->m_numElems;
    m_elem = static_cast<Elem*>(hkContainerHeapAllocator::get().blockAlloc(sizeof(Elem) * (m_hashMod + 1)));
    FUN_1416550a0(m_elem, other->m_elem, sizeof(Elem) * (m_hashMod + 1));
    return *this;
}
}   // namespace f4m_1417c89d0

// @f4 0x1417c8a70
namespace f4m_1417c8a70 {
struct Element_1417c8a70
{
    uint64_t field;      
    uint64_t unk08;      
    uint64_t unk10;      
};

struct Owner_1417c8a70
{
    Element_1417c8a70* elements;   
    uint32_t usedCount;            
    int maxCount;                  
};

void FUN_1417c8a70(Owner_1417c8a70* owner)
{
    int index = 0;
    if (owner->maxCount + 1 > 0) {
        do {
            owner->elements[index].field = 0xffffffffffffffffULL;
            ++index;
        } while (index < owner->maxCount + 1);
    }
    owner->usedCount = 0;
}
}   // namespace f4m_1417c8a70

// @f4 0x1417c8ab0
namespace f4m_1417c8ab0 {
int FUN_141654840(void* a, void* b);

int FUN_1417c8ab0(void* unused, void* a, void* b)
{
    return FUN_141654840(a, b) == 0 ? 1 : 0;
}
}   // namespace f4m_1417c8ab0

// @f4 0x1417c8ad0
namespace f4m_1417c8ad0 {
class Dummy;
namespace hkString { int strCmp(const char* a, const char* b); }
struct hkStringMapOperations {
    static unsigned __int64 hash(unsigned __int64 key) {
        const char* p = reinterpret_cast<const char*>(key);
        unsigned __int64 h = 0;
        for (int i = 0; p[i]; ++i)
            h = 31 * h + p[i];
        return h & 0x7fffffffffffffffULL;
    }
    static bool equal(unsigned __int64 key1, unsigned __int64 key2) {
        return hkString::strCmp(reinterpret_cast<const char*>(key1), reinterpret_cast<const char*>(key2)) == 0;
    }
};
struct hkContainerHeapAllocator {};
template <class OPS, class Allocator>
class hkCachedHashMap {
public:
    struct Elem { unsigned __int64 hash; unsigned __int64 key; unsigned __int64 value; };
    Dummy* findKey(unsigned __int64 key) const;
    Elem* m_elem;      // 00
    int m_numElems;    // 08
    int m_hashMod;     // 0c
};

// src: PC_PDB_2019 0x1417c8ad0
template <>
Dummy* hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::findKey(unsigned __int64 key) const {
    unsigned __int64 hash = hkStringMapOperations::hash(key);
    for (unsigned __int64 i = hash & m_hashMod; m_elem[i].hash != unsigned __int64(-1); i = (i + 1) & m_hashMod) {
        if (m_elem[i].hash == hash && hkStringMapOperations::equal(key, m_elem[i].key))
            return reinterpret_cast<Dummy*>(i);
    }
    return reinterpret_cast<Dummy*>(static_cast<__int64>(m_hashMod + 1));
}
}   // namespace f4m_1417c8ad0

// @f4 0x1417c8ba0
namespace f4m_1417c8ba0 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

namespace hkString
{
    int strCmp(const char* a, const char* b);
}

struct hkStringMapOperations
{
    // Java-style string hash, kept non-negative.
    hkUlong hash(hkUlong key) const
    {
        const char* p = reinterpret_cast<const char*>(key);
        hkUlong h = 0;
        for (int i = 0; p[i] != 0; ++i)
        {
            h = 31 * h + p[i];
        }
        return h & (hkUlong(-1) >> 1);
    }

    hkBool32 equal(hkUlong key0, hkUlong key1) const
    {
        return hkString::strCmp(reinterpret_cast<const char*>(key0), reinterpret_cast<const char*>(key1)) == 0;
    }
};

struct hkContainerHeapAllocator;

template<typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    // The slot of key, inserting it with value when absent.
    // src: PC_PDB_2019 0x1417c8ba0
    Iterator findOrInsertKey(hkUlong key, hkUlong value)
    {
        if ((m_numElems + m_numElems) > m_hashMod)
        {
            resizeTable(m_hashMod + m_hashMod + 2);
        }

        hkUlong hash = m_ops.hash(key);
        hkUlong i;
        for (i = hash & m_hashMod; true; i = (i + 1) & m_hashMod)
        {
            if (m_elem[i].hash == hash && m_ops.equal(key, m_elem[i].key))
            {
                return reinterpret_cast<Iterator>(i);
            }
            else if (m_elem[i].hash == hkUlong(-1))
            {
                break;
            }
        }

        m_elem[i].hash = hash;
        m_elem[i].key = key;
        m_elem[i].value = value;
        m_numElems += 1;
        return reinterpret_cast<Iterator>(i);
    }

protected:
    void resizeTable(int newcap);

public:
    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};

template Dummy* hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::findOrInsertKey(hkUlong key, hkUlong value);
}   // namespace f4m_1417c8ba0

// @f4 0x1417c8ca0
namespace f4m_1417c8ca0 {
typedef unsigned __int64 hkUlong;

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

class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    operator bool() const { return m_bool != 0; }

    char m_bool;
};

class Dummy;

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator;

template<typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    hkUlong getValue(Iterator it) const;

    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1417c8ca0
    hkResult get(hkUlong key, hkUlong* out) const
    {
        Iterator it = findKey(key);
        if (isValid(it))
        {
            *out = getValue(it);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    void* m_elem;
    int   m_numElems;
    int   m_hashMod;
    OPS   m_ops;
};

template hkResult hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::get(hkUlong key, hkUlong* out) const;
}   // namespace f4m_1417c8ca0

// @f4 0x1417c8d20
namespace f4m_1417c8d20 {
struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <typename T, typename U>
class hkCachedHashMap
{
public:
    struct Elem;
    Elem* m_elem;    // 0
    int   m_numElems; // 8
    int   m_hashMod;  // 12
    T     m_ops;      // 16

    int getCapacity() const;
};

// src: PC_PDB_2019 0x1417c8d20
int hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::getCapacity() const
{
    return m_hashMod + 1;
}
}   // namespace f4m_1417c8d20

// @f4 0x1417c8d30
namespace f4m_1417c8d30 {
class Dummy;

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

template <typename T_OP, typename T_ALLOC>
class hkCachedHashMap
{
public:
    struct Elem
    {
        intptr_t m_key;
        int m_value;
        int m_hash;
        int m_next;
    };

    Dummy* getIterator() const;

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    T_OP m_ops;
};

// src: PC_PDB_2019 0x1417c8d30
template <typename T_OP, typename T_ALLOC>
Dummy* hkCachedHashMap<T_OP, T_ALLOC>::getIterator() const
{
    int index = 0;
    int64_t i = index;
    const int64_t numSlots = m_hashMod;
    if (numSlots >= 0)
    {
        const Elem* elem = m_elem;
        while (i <= numSlots)
        {
            if (elem->m_key != -1)
                break;
            ++i;
            ++index;
            ++elem;
        }
    }
    return (Dummy*)index;
}

template Dummy* hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::getIterator() const;
}   // namespace f4m_1417c8d30

// @f4 0x1417c8d60
namespace f4m_1417c8d60 {
// src: PC_PDB_2019 0x1417c8d60

class Dummy;

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    struct Elem
    {
        Elem* m_next;
        unsigned __int64 m_key;
        unsigned __int64 m_value;
    };

    unsigned __int64 getKey(Dummy* it) const
    {
        return m_elem[(int)it].m_key;
    }

private:
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Ops m_ops;
};

template class hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>;
}   // namespace f4m_1417c8d60

// @f4 0x1417c8d70
namespace f4m_1417c8d70 {
class Dummy;

struct hkStringMapOperations {
};

struct hkContainerHeapAllocator {
};

template <typename OPS, typename ALLOC>
class hkCachedHashMap {
public:
    struct Elem {
        unsigned long long key;    // 00
        unsigned long long value;  // 08
        unsigned long long hash;   // 10
    };

    Dummy* getNext(Dummy* it) const;

    Elem* m_elem;      // 00
    int m_numElems;    // 08
    int m_hashMod;     // 0c
    OPS m_ops;         // 10
};

// src: PC_PDB_2019 0x1417c8d70
// The iterator after `it`: the index of the next slot whose key is not the empty marker (-1), or m_hashMod + 1 at the end.
template <>
Dummy* hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::getNext(Dummy* it) const
{
    int i = (int)(unsigned long long)it;
    for (i += 1; i <= m_hashMod; ++i) {
        if (m_elem[i].key != (unsigned long long)-1) {
            break;
        }
    }
    return (Dummy*)(unsigned long long)i;
}
}   // namespace f4m_1417c8d70

// @f4 0x1417c8db0
namespace f4m_1417c8db0 {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0;
};

struct Object2
{
    uint64_t m0;
};

void* FUN_1417c8ad0(void*, uint64_t);
Object* FUN_1417c90b0(void*, void*, void*);
uint64_t FUN_1417c8e20(void*, void*);
void FUN_1417c8ee0(void*, uint64_t, uint64_t);

uint64_t FUN_1417c8db0(void* apArg1, uint64_t apArg2, uint64_t apArg3)
{
    void* tmp;
    void* result = FUN_1417c8ad0(apArg1, apArg2);
    Object* result2 = FUN_1417c90b0(apArg1, &tmp, result);
    if (result2->m0 != 0)
    {
        return FUN_1417c8e20(apArg1, result);
    }
    FUN_1417c8ee0(apArg1, apArg2, apArg3);
    return apArg3;
}
}   // namespace f4m_1417c8db0

// @f4 0x1417c8e20
namespace f4m_1417c8e20 {
// src: PC_PDB_2019 0x1417c8e20

class Dummy;

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    struct Elem
    {
        Elem* m_next;
        unsigned __int64 m_key;
        unsigned __int64 m_value;
    };

    unsigned __int64 getValue(Dummy* it) const
    {
        return m_elem[(int)it].m_value;
    }

private:
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Ops m_ops;
};

template class hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>;
}   // namespace f4m_1417c8e20

// @f4 0x1417c8e30
namespace f4m_1417c8e30 {
struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

struct hkResult {
    enum Result { HK_SUCCESS = 0, HK_FAILURE = 1 };
    Result m_result;
    hkResult(Result r) : m_result(r) {}
};

template<class OPS, class ALLOC>
struct hkCachedHashMap {
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    OPS m_ops;

    hkResult get(unsigned __int64 key, unsigned __int64* value) const;
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 def) const;
};

// src: PC_PDB_2019 0x1417c8e30
template<class OPS, class ALLOC>
unsigned __int64 hkCachedHashMap<OPS, ALLOC>::getWithDefault(unsigned __int64 key, unsigned __int64 def) const {
    unsigned __int64 ret = def;
    get(key, &ret);
    return ret;
}

template unsigned __int64 hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::getWithDefault(unsigned __int64, unsigned __int64) const;
}   // namespace f4m_1417c8e30

// @f4 0x1417c8e60
namespace f4m_1417c8e60 {
extern uint64_t FUN_1417c8ad0(uint64_t, uint64_t);
extern void FUN_1417c90b0(uint64_t, uint64_t, uint64_t);

uint64_t FUN_1417c8e60(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;

  value1 = FUN_1417c8ad0((uint64_t)(argument1), (uint64_t)(argument3));
  FUN_1417c90b0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value1));
  return argument2;
}
}   // namespace f4m_1417c8e60

// @f4 0x1417c8ee0
namespace f4m_1417c8ee0 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

namespace hkString
{
    int strCmp(const char* a, const char* b);
}

struct hkStringMapOperations
{
    // Java-style string hash, kept non-negative.
    hkUlong hash(hkUlong key) const
    {
        const char* p = reinterpret_cast<const char*>(key);
        hkUlong h = 0;
        for (int i = 0; p[i] != 0; ++i)
        {
            h = 31 * h + p[i];
        }
        return h & (hkUlong(-1) >> 1);
    }

    hkBool32 equal(hkUlong key0, hkUlong key1) const
    {
        return hkString::strCmp(reinterpret_cast<const char*>(key0), reinterpret_cast<const char*>(key1)) == 0;
    }
};

struct hkContainerHeapAllocator;

template<typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    // Inserts key with value, overwriting the value of an existing key.
    // src: PC_PDB_2019 0x1417c8ee0
    void insert(hkUlong key, hkUlong value)
    {
        hkUlong hash = m_ops.hash(key);
        if ((m_numElems + m_numElems) > m_hashMod)
        {
            resizeTable(m_hashMod + m_hashMod + 2);
        }

        hkUlong i;
        bool isNewKey = true;
        for (i = hash & m_hashMod; m_elem[i].hash != hkUlong(-1); i = (i + 1) & m_hashMod)
        {
            if (m_elem[i].hash == hash && m_ops.equal(key, m_elem[i].key))
            {
                isNewKey = false;
                break;
            }
        }
        if (isNewKey)
        {
            m_numElems += 1;
        }
        m_elem[i].hash = hash;
        m_elem[i].key = key;
        m_elem[i].value = value;
    }

protected:
    void resizeTable(int newcap);

public:
    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};

template void hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::insert(hkUlong key, hkUlong value);
}   // namespace f4m_1417c8ee0

// @f4 0x1417c8ff0
namespace f4m_1417c8ff0 {
class hkBool {
public:
    hkBool() : m_bool(0) {}
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    char m_bool;
};

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

namespace hkString {
int strCmp(const char* a, const char* b);
}

template <typename Operations, typename Allocator>
class hkCachedHashMap {
public:
    struct Elem {
        unsigned long long hash;
        const char* key;
        unsigned long long val;
    };

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;

    hkBool isOk() const;
};

// src: PC_PDB_2019 0x1417c8ff0
template <>
hkBool hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::isOk() const {
    for (int i = 0; i <= m_hashMod; ++i) {
        unsigned long long hash = m_elem[i].hash;
        if (hash != ~0ULL) {
            const char* key = m_elem[i].key;
            long long j = static_cast<long long>(hash) & static_cast<long long>(m_hashMod);
            for (;;) {
                if (m_elem[j].hash == hash && hkString::strCmp(key, m_elem[j].key) == 0) {
                    break;
                }
                j = (j + 1) & static_cast<long long>(m_hashMod);
            }
        }
    }
    return true;
}
}   // namespace f4m_1417c8ff0
