// src/f4staging/f4blk_141a80000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>

// @f4 0x141a813a0
namespace f4m_141a813a0 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_141a813a0 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* FUN_141506f20(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return FUN_141506f20(numBytes);
    }
};

extern DWORD DAT_145b02960;  // TLS slot of the memory router  src: reasoned

struct hkLocalPointerMap_141a813a0 {
    char pad[0x10];
    void* m_storage;
    int m_sizeInBytes;

    void* init(void* buf, int bytes);   // src: reasoned
    hkLocalPointerMap_141a813a0* FUN_141a813a0(int numKeys);
};
int FUN_1416dc970(int numKeys);
void FUN_1416dca00(void* self, void* buf, int bytes);

hkLocalPointerMap_141a813a0* hkLocalPointerMap_141a813a0::FUN_141a813a0(int numKeys)
{
    int bytes = FUN_1416dc970(numKeys);
    m_sizeInBytes = bytes;
    hkLifoAllocator_141a813a0* stack = (hkLifoAllocator_141a813a0*)TlsGetValue(DAT_145b02960);
    m_storage = stack->fastBlockAlloc(bytes);
    FUN_1416dca00(this, m_storage, m_sizeInBytes);
    return this;
}
}   // namespace f4m_141a813a0

// @f4 0x141a81470
namespace f4m_141a81470 {
// src: PC_PDB_2019 0x141a81470
// hkStringMap<bool, hkContainerHeapAllocator>::hkStringMap
// Starts the map empty.

class hkClass;

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

// The hash table a string map is built on.
template <typename OPS, typename ALLOC>
struct hkCachedHashMap
{
public:
	hkCachedHashMap(OPS a_ops);
};

template <typename KEY, typename ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
public:
	hkStringMap();
};

template <typename KEY, typename ALLOC>
hkStringMap<KEY, ALLOC>::hkStringMap()
	: hkCachedHashMap<hkStringMapOperations, ALLOC>(hkStringMapOperations())
{
}

template class hkStringMap<bool, hkContainerHeapAllocator>;
}   // namespace f4m_141a81470

// @f4 0x141a81490
namespace f4m_141a81490 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    unsigned int m14; // +0x14
};

void FUN_1414b0100(void*);

void* FUN_141a81490(Object* apArg1)
{
    FUN_1414b0100(apArg1);
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m14 = 0x80000000;
    return apArg1;
}
}   // namespace f4m_141a81490

// @f4 0x141a81570
namespace f4m_141a81570 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_141a81570(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_141a81570

// @f4 0x141a815a0
namespace f4m_141a815a0 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_141a815a0(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_141a815a0

// @f4 0x141a81600
namespace f4m_141a81600 {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);

struct hkVector4f1414f8f70 {
    float x;
    float y;
    float z;
    float w;
};

struct hkArrayBase1414f8f70 {
    hkVector4f1414f8f70* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f1414f8f70& FUN_141a81600(hkArrayBase1414f8f70* array, hkMemoryAllocator& allocator)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        FUN_1414d7200(allocator, array, sizeof(hkVector4f1414f8f70));
    }
    return array->m_data[array->m_size++];
}
}   // namespace f4m_141a81600

// @f4 0x141a816d0
namespace f4m_141a816d0 {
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

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one uninitialized element and returns it.
    // src: PC_PDB_2019 0x141a816d0
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkbFootIkTransforms
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

template hkbFootIkTransforms& hkArrayBase<hkbFootIkTransforms>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace f4m_141a816d0

// @f4 0x141a81720
namespace f4m_141a81720 {
struct Element_141a81720
{
    uint8_t data[0xf0];
};

struct Object_141a81720
{
    Element_141a81720* data;
    int32_t size;
    uint32_t flags;
};

void FUN_1414d7200(void* lock, Object_141a81720* array, uint32_t itemSize);

Element_141a81720* FUN_141a81720(Object_141a81720* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(lock, array, 0xf0);

    return &array->data[array->size++];
}
}   // namespace f4m_141a81720

// @f4 0x141a81770
namespace f4m_141a81770 {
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

class hkbAnimationBindingWithTriggers;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141a81770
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

template void hkArrayBase<const hkbAnimationBindingWithTriggers*>::_pushBack(hkMemoryAllocator& alloc, const hkbAnimationBindingWithTriggers* const& t);
}   // namespace f4m_141a81770

// @f4 0x141a817c0
namespace f4m_141a817c0 {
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

class hkbAssetBundle;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141a817c0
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

template void hkArrayBase<const hkbAssetBundle*>::_pushBack(hkMemoryAllocator& alloc, const hkbAssetBundle* const& t);
}   // namespace f4m_141a817c0

// @f4 0x141a81810
namespace f4m_141a81810 {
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

void FUN_1414d7140(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* FUN_141a81810(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141a81810

// @f4 0x141a81860
namespace f4m_141a81860 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141a81860 {
    uint8_t unk00[144];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a81860
template <>
hkResult hkArrayBase<Elem_141a81860>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141a81860)));
    }
    return hkResult(0);
}
}   // namespace f4m_141a81860

// @f4 0x141a818b0
namespace f4m_141a818b0 {
struct HashSlot;
struct HashTable;

struct HashSlot_141a818b0
{
    uint32_t value;
};

struct HashTable_141a818b0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot*,void*,HashTable*,int,int);

HashSlot_141a818b0* FUN_141a818b0(HashTable_141a818b0* table, HashSlot_141a818b0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot*)slot, key, (HashTable*)table, capacity, 0xF0);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141a818b0

// @f4 0x141a81900
namespace f4m_141a81900 {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
class hkbAnimationBindingWithTriggers;

struct hkResult
{
    hkResult() throw() {}
    hkResult(int e) throw() : m_enum(e) {}
    int m_enum;
};

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int n, int elemSize);
};

template <typename T>
class hkArrayBase {
public:
    hkResult _reserveExactly(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141a81900
template <>
hkResult hkArrayBase<const hkbAnimationBindingWithTriggers*>::_reserveExactly(hkMemoryAllocator& alloc, int n)
{
    if ((m_capacityAndFlags & 0x3fffffff) < n)
        return hkArrayUtil::_reserve(alloc, this, n, sizeof(m_data[0]));
    return hkResult(0);
}
}   // namespace f4m_141a81900

// @f4 0x141a81950
namespace f4m_141a81950 {
// src: placeholder name FUN_141a81950 (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub_141a81950 {
    void *data; int size; int capacityAndFlags;
    hkResult FUN_141a81950(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub_141a81950::FUN_141a81950(hkMemoryAllocator &allocator, int numElem)
{
    if ((capacityAndFlags & 0x3fffffff) < numElem)
        return hkArrayUtil::_reserve(allocator, this, numElem, 8);
    return hkResult(0);
}
}   // namespace f4m_141a81950

// @f4 0x141a81b40
namespace f4m_141a81b40 {
class hkbNode;
class hkbBehaviorGraph;

class hkbUtils
{
public:
    struct NodeBehaviorPair
    {
        hkbNode* m_nodeTemplate;
        hkbBehaviorGraph* m_behavior;
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141a81b40
template <>
hkbUtils::NodeBehaviorPair& hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkbUtils::NodeBehaviorPair));
    return m_data[m_size++];
}
}   // namespace f4m_141a81b40

// @f4 0x141a81c10
namespace f4m_141a81c10 {
// Havok container internals; the shared headers do not carry them yet.
class hkMemoryAllocator
{
public:
    virtual void* alloc(int size);
};

// Grows a container's storage.
class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int itemSize);
};

// One foot IK transform set.
struct hkbFootIkTransforms
{
    uint8_t m_data[0x90];   // 0x00
};

// The heap allocator an array starts with: the block it holds.
class hkContainerHeapAllocator
{
public:
    void* m_data;   // 0x00
};

class hkbFootIkTransformArray : public hkContainerHeapAllocator
{
public:
    hkbFootIkTransforms& expandOne();

    int32_t m_size;                // 0x08
    uint32_t m_capacityAndFlags;   // 0x0c
};

// The global allocator the container growth path uses.
extern "C" hkMemoryAllocator DAT_14382a4d0;

// src: PC_PDB_2019 0x141a81c10
hkbFootIkTransforms& hkbFootIkTransformArray::expandOne()
{
    if (m_size == static_cast<int32_t>(m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkbFootIkTransforms));

    hkbFootIkTransforms* const p = reinterpret_cast<hkbFootIkTransforms*>(m_data) + m_size;
    ++m_size;
    return *p;
}
}   // namespace f4m_141a81c10

// @f4 0x141a81c60
namespace f4m_141a81c60 {
struct Object_141a81720;

struct Element_141a81c60
{
    uint8_t data[0xf0];
};

struct Object_141a81c60
{
    Element_141a81c60* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t DAT_14382a4d0;
void FUN_1414d7200(void*,Object_141a81720*,uint32_t);

Element_141a81c60* FUN_141a81c60(Object_141a81c60* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (Object_141a81720*)array, 0xf0);

    return array->data + array->size++;
}
}   // namespace f4m_141a81c60

// @f4 0x141a81d30
namespace f4m_141a81d30 {
extern uint64_t FUN_1417c8ad0(uint64_t, uint64_t);
extern void FUN_1417c90b0(uint64_t, uint64_t, uint64_t);

uint64_t FUN_141a81d30(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;

  value1 = FUN_1417c8ad0((uint64_t)(argument1), (uint64_t)(argument3));
  FUN_1417c90b0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value1));
  return argument2;
}
}   // namespace f4m_141a81d30

// @f4 0x141a81d80
namespace f4m_141a81d80 {
// FUN_141a81d80: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void FUN_141a81d80(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141a81d80(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141a81d80(const uint64_t& t);
}   // namespace f4m_141a81d80

// @f4 0x141a81de0
namespace f4m_141a81de0 {
// FUN_141a81de0: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void FUN_141a81de0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141a81de0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141a81de0(const uint64_t& t);
}   // namespace f4m_141a81de0

// @f4 0x141a81f40
namespace f4m_141a81f40 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141a81f40 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141a81f40 {
    uint8_t unk00[2];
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
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141a81f40
template <>
hkResult hkArray<Elem_141a81f40, Alloc_141a81f40>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141a81f40::get(), this, newCap, static_cast<int>(sizeof(Elem_141a81f40)));
    }
    return hkResult(0);
}
}   // namespace f4m_141a81f40

// @f4 0x141a81fa0
namespace f4m_141a81fa0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141a81fa0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141a81fa0 {
    uint8_t unk00[144];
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
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141a81fa0
template <>
hkResult hkArray<Elem_141a81fa0, Alloc_141a81fa0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141a81fa0::get(), this, newCap, static_cast<int>(sizeof(Elem_141a81fa0)));
    }
    return hkResult(0);
}
}   // namespace f4m_141a81fa0
