// src/f4staging/f4blk_141f00000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <Windows.h>
#include <algorithm>
#include <intrin.h>

// @f4 0x141f04080
namespace f4m_141f04080 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1417f2aa0 (the real name: class hkDataObject & hkArray<class hkDataObject,struct hkContainerHeapAllocator>::FUN_141f04080(void)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkDataObjectImpl;

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h and hkDataObject.inl (the null constructor)
class hkDataObject
{
public:
    hkDataObject() : m_impl(0) {}

    hkDataObjectImpl* m_impl;
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void construct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T;
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::construct(m_data + m_size, 1, hkTrait::TypeIsClass());
    return m_data[m_size++];
}

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    T& FUN_141f04080();
};

// hkArray<T, Allocator>::expandOne (src: PC_PDB_2019 0x1417f2aa0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
T& hkArray<T, Allocator>::FUN_141f04080()
{
    return hkArrayBase<T>::_expandOne(AllocatorType().get(this));
}

template hkDataObject& hkArray<hkDataObject, hkContainerHeapAllocator>::FUN_141f04080();
}   // namespace f4m_141f04080

// @f4 0x141f040e0
namespace f4m_141f040e0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1417f2aa0 (the real name: class hkDataObject & hkArray<class hkDataObject,struct hkContainerHeapAllocator>::FUN_141f040e0(void)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkDataObjectImpl;

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h and hkDataObject.inl (the null constructor)
class hkDataObject
{
public:
    hkDataObject() : m_impl(0) {}

    hkDataObjectImpl* m_impl;
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void construct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T;
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::construct(m_data + m_size, 1, hkTrait::TypeIsClass());
    return m_data[m_size++];
}

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    T& FUN_141f040e0();
};

// hkArray<T, Allocator>::expandOne (src: PC_PDB_2019 0x1417f2aa0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
T& hkArray<T, Allocator>::FUN_141f040e0()
{
    return hkArrayBase<T>::_expandOne(AllocatorType().get(this));
}

template hkDataObject& hkArray<hkDataObject, hkContainerHeapAllocator>::FUN_141f040e0();
}   // namespace f4m_141f040e0

// @f4 0x141f04140
namespace f4m_141f04140 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1417f2aa0 (the real name: class hkDataObject & hkArray<class hkDataObject,struct hkContainerHeapAllocator>::FUN_141f04140(void)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkDataObjectImpl;

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h and hkDataObject.inl (the null constructor)
class hkDataObject
{
public:
    hkDataObject() : m_impl(0) {}

    hkDataObjectImpl* m_impl;
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void construct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T;
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::construct(m_data + m_size, 1, hkTrait::TypeIsClass());
    return m_data[m_size++];
}

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    T& FUN_141f04140();
};

// hkArray<T, Allocator>::expandOne (src: PC_PDB_2019 0x1417f2aa0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
T& hkArray<T, Allocator>::FUN_141f04140()
{
    return hkArrayBase<T>::_expandOne(AllocatorType().get(this));
}

template hkDataObject& hkArray<hkDataObject, hkContainerHeapAllocator>::FUN_141f04140();
}   // namespace f4m_141f04140

// @f4 0x141f04500
namespace f4m_141f04500 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(_RTL_CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(_RTL_CRITICAL_SECTION *);

class hkCriticalSection {
  __declspec(align(8)) char m_section[40];

public:
  void enter() {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_section));
  }
  void leave() {
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_section));
  }
};
namespace hkcdPlanarGeometryPrimitives {
template <int BlockSize> class Collection : public hkReferencedObject {
public:
  hkArray<int> m_storage;
  unsigned m_primaryBitmap, m_secondaryBitmaps[26], m_freeBlocks[26][32];
  void clear();
};
template <class T> class CollectionManager : public hkReferencedObject {
public:
  int m_maxSize, m_lastReturnedCollectionId;
  hkArray<hkRefPtr<T>> m_collectionsArray;
  hkCriticalSection m_criticalSection;
  void getUnusedCollection(hkRefPtr<T> &);
};
} // namespace hkcdPlanarGeometryPrimitives
class hkcdPlanarSolid {
public:
  struct ArraySlot {
    unsigned m_offset, m_size;
  };
  struct SlotFreeList {
    hkArray<ArraySlot> m_elements;
    int m_firstFree;
    SlotFreeList() : m_firstFree(-1) {}
  };
  struct ArrayMgr : hkcdPlanarGeometryPrimitives::Collection<28> {
    SlotFreeList m_arrays;
    virtual ~ArrayMgr();
  };
};
namespace hkcdPlanarGeometryPrimitives {
// src: PC_PDB_2019 0x141f04500
template <>
void CollectionManager<hkcdPlanarSolid::ArrayMgr>::getUnusedCollection(
    hkRefPtr<hkcdPlanarSolid::ArrayMgr> &collection) {
  typedef hkcdPlanarSolid::ArrayMgr ArrayMgr;
  m_criticalSection.enter();
  if (m_lastReturnedCollectionId >= 0) {
    int count = 0;
    const int n = m_collectionsArray.getSize();
    while (m_collectionsArray[m_lastReturnedCollectionId]->getReferenceCount() >
               1 &&
           count < n) {
      ++count;
      ++m_lastReturnedCollectionId;
      if (m_lastReturnedCollectionId >= n - 1)
        m_lastReturnedCollectionId = 0;
    }
  }
  if (m_lastReturnedCollectionId < 0 ||
      m_collectionsArray[m_lastReturnedCollectionId]->getReferenceCount() > 1) {
    if (m_collectionsArray.getSize() > m_maxSize) {
      ArrayMgr *fresh = new ArrayMgr;
      if (fresh)
        fresh->clear();
      collection.setAndDontIncrementRefCount(fresh);
      m_criticalSection.leave();
      return;
    }
    m_collectionsArray.expandOne();
    m_lastReturnedCollectionId = m_collectionsArray.getSize() - 1;
    ArrayMgr *fresh = new ArrayMgr;
    if (fresh)
      fresh->clear();
    m_collectionsArray[m_lastReturnedCollectionId].setAndDontIncrementRefCount(
        fresh);
  }
  collection = m_collectionsArray[m_lastReturnedCollectionId];
  m_criticalSection.leave();
  collection->clear();
}
} // namespace hkcdPlanarGeometryPrimitives
}   // namespace f4m_141f04500

// @f4 0x141f04b10
#pragma push_macro("NOMINMAX")
#pragma push_macro("WIN32_LEAN_AND_MEAN")
namespace f4m_141f04b10 {
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

namespace hkcdPlanarGeometryPrimitives
{
template <int NumIdBits>
class Collection : public hkReferencedObject
{
public:
    void clear();

private:
    enum { NumFreeBlockClasses = NumIdBits - 2, NumFreeBlockBins = 32 };
    hkArray<hkUint32, hkContainerHeapAllocator> m_storage;
    hkUint32 m_freeBlockClassMask;
    hkUint32 m_freeBlockBinMasks[NumFreeBlockClasses];
    hkUint32 m_freeBlockLists[NumFreeBlockClasses][NumFreeBlockBins];
};

template <class T>
class CollectionManager : public hkReferencedObject
{
public:
    void getUnusedCollection(hkRefPtr<T>& collectionOut);

private:
    int m_maxCollections;
    int m_nextCollection;
    hkArray<hkRefPtr<T>, hkContainerHeapAllocator> m_collections;
    CRITICAL_SECTION m_lock;
};
} // namespace hkcdPlanarGeometryPrimitives

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
};

static_assert(sizeof(hkcdPlanarGeometryPolygonCollection) == 0xd90, "Polygon collection layout");

// Default constructor entry point for storage from the Havok heap.
hkcdPlanarGeometryPolygonCollection* FUN_141f2a7e0(hkcdPlanarGeometryPolygonCollection* storage);

namespace
{
inline hkcdPlanarGeometryPolygonCollection* createPolygonCollection()
{
    typedef hkcdPlanarGeometryPolygonCollection PolygonCollection;
    PolygonCollection* storage =
        static_cast<PolygonCollection*>(PolygonCollection::operator new(sizeof(PolygonCollection)));
    return storage ? FUN_141f2a7e0(storage) : 0;
}
} // namespace

namespace hkcdPlanarGeometryPrimitives
{
// src: PC_PDB_2019 0x141f04b10
template <>
void CollectionManager<hkcdPlanarGeometryPolygonCollection>::getUnusedCollection(
    hkRefPtr<hkcdPlanarGeometryPolygonCollection>& collectionOut)
{
    typedef hkcdPlanarGeometryPolygonCollection PolygonCollection;

    EnterCriticalSection(&m_lock);
    hkLong currentIndex = m_nextCollection;
    if (static_cast<int>(currentIndex) >= 0) {
        const int count = m_collections.getSize();
        for (int visited = 0;
             m_collections[static_cast<int>(currentIndex)]->getReferenceCount() > 1 && visited < count;) {
            const int next = static_cast<int>(currentIndex) + 1;
            ++visited;
            m_nextCollection = next >= count - 1 ? 0 : next;
            currentIndex = m_nextCollection;
        }
    }

    if (m_nextCollection < 0 || m_collections[m_nextCollection]->getReferenceCount() > 1) {
        if (m_collections.getSize() > m_maxCollections) {
            collectionOut.setAndDontIncrementRefCount(createPolygonCollection());
            LeaveCriticalSection(&m_lock);
            return;
        }

        m_collections.expandOne();
        m_nextCollection = m_collections.getSize() - 1;
        m_collections[m_nextCollection].setAndDontIncrementRefCount(createPolygonCollection());
    }

    collectionOut = m_collections[m_nextCollection];
    LeaveCriticalSection(&m_lock);
    collectionOut->clear();
}
} // namespace hkcdPlanarGeometryPrimitives
}   // namespace f4m_141f04b10
#pragma pop_macro("NOMINMAX")
#pragma pop_macro("WIN32_LEAN_AND_MEAN")

// @f4 0x141f04df0
namespace f4m_141f04df0 {
struct Entry_141f04df0 { unsigned char unknown[4]; unsigned key; };

bool FUN_141f04df0(const Entry_141f04df0* left, const Entry_141f04df0* right)
{
    return left->key < right->key;
}
}   // namespace f4m_141f04df0

// @f4 0x141f04e00
namespace f4m_141f04e00 {
// src: PC_PDB_2019 0x141f04e00
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkcdPlanarGeometryPolygonCollection { public: struct PolygonIdDiscriminant; };

template<class Value, Value Invalid, class Domain>
struct hkHandle
{
    Value m_value;
};
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;

template<class T>
class hkArrayBase
{
protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void _pushBack(hkMemoryAllocator& allocator, const T& item);
};

template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};
extern hkMemoryAllocator DAT_14382a4d0;

template<>
void hkArray<hkHandle<unsigned int, 0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>::pushBack(const hkHandle<unsigned int, 0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>& item)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkHandle<unsigned int, 0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>));
    }
    std::copy_n(&item, 1, m_data + m_size);
    ++m_size;
}
}   // namespace f4m_141f04e00

// @f4 0x141f04e50
namespace f4m_141f04e50 {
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

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
        }
    }

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
};

class hkcdPlanarGeometry : public hkReferencedObject {};

template <class T>
struct hkRefPtr
{
    hkRefPtr() : m_pntr(0) {}
    hkRefPtr(const hkRefPtr& o)
    {
        if (o.m_pntr)
            o.m_pntr->addReference();
        m_pntr = o.m_pntr;
    }
    T* m_pntr;
};

struct hkcdPlanarCsgOperand
{
    struct GeomSource
    {
        hkRefPtr<hkcdPlanarGeometry> m_geometry;
        int m_materialOffset;
        int m_numMaterialIds;
        unsigned int m_flipPolygons;
    };
};

template <class T, class A>
class hkArray
{
public:
    void pushBack(const T& e);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141f04e50
template <>
void hkArray<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator>::pushBack(const hkcdPlanarCsgOperand::GeomSource& e)
{
    if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(hkcdPlanarCsgOperand::GeomSource));
    ::new (&m_data[m_size]) hkcdPlanarCsgOperand::GeomSource(e);
    ++m_size;
}
}   // namespace f4m_141f04e50

// @f4 0x141f04ef0
namespace f4m_141f04ef0 {
class MemoryAllocator_141f04ef0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct Object_141f04ef0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Container_141f04ef0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* data;             
    uint32_t size;          
    uint32_t capacity;      
};

extern uint8_t DAT_14382a4d0[];

void FUN_141efb670(Object_141f04ef0* entry);

static inline MemoryAllocator_141f04ef0* Allocator_141f04ef0()
{
    return reinterpret_cast<MemoryAllocator_141f04ef0*>(DAT_14382a4d0);
}

void FUN_141f04ef0(Container_141f04ef0* container)
{
    Object_141f04ef0* entries = (Object_141f04ef0*)container->data;
    for (int index = (int)container->size - 1; index >= 0; --index) {
        Object_141f04ef0& entry = entries[index];
        FUN_141efb670(&entry);
    }
    uint32_t capacity = container->capacity;
    container->size = 0;
    if ((int)capacity >= 0)
        Allocator_141f04ef0()->unk20(container->data, ((capacity & 0x3fffffff) * 3) * 8);
    container->data = 0;
    container->capacity = 0x80000000;
}
}   // namespace f4m_141f04ef0
