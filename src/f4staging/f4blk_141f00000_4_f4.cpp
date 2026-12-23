// src/f4staging/f4blk_141f00000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <Windows.h>

// @f4 0x141f04820
namespace f4m_141f04820 {
namespace hkcdPlanarGeometryPrimitives
{
template <int NumBits>
class Collection : public hkReferencedObject
{
public:
    __forceinline Collection() {}
    virtual ~Collection();
    void clear();

private:
    hkArray<hkUint32, hkContainerHeapAllocator> m_storage;
    hkUint32 m_freeBlockMask;
    int m_numFreeBlocks[NumBits - 2];
    hkUint32 m_freeBlocks[NumBits - 2][32];
};

template <class CollectionType>
class CollectionManager : public hkReferencedObject
{
public:
    void getUnusedCollection(hkRefPtr<CollectionType>& collectionOut);

private:
    int m_maxCollections;
    int m_currentCollection;
    hkArray<hkRefPtr<CollectionType>, hkContainerHeapAllocator> m_collections;
    CRITICAL_SECTION m_criticalSection;
};
}

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    __forceinline hkcdConvexCellsCollection()
    {
        clear();
    }
    virtual ~hkcdConvexCellsCollection();
};

static_assert(sizeof(hkcdConvexCellsCollection) == 0xd90, "Convex cells collection size");

// src: shared symbol map
namespace hkcdPlanarGeometryPrimitives
{
template <>
void CollectionManager<hkcdConvexCellsCollection>::getUnusedCollection(
    hkRefPtr<hkcdConvexCellsCollection>& collectionOut)
{
    EnterCriticalSection(&m_criticalSection);

    hkLong index = m_currentCollection;
    if (static_cast<int>(index) >= 0) {
        const int numCollections = m_collections.getSize();
        int visited = 0;
        while (m_collections[static_cast<int>(index)]->getReferenceCount() > 1 && visited < numCollections) {
            const int next = static_cast<int>(index) + 1;
            ++visited;
            m_currentCollection = (next >= numCollections - 1) ? 0 : next;
            index = m_currentCollection;
        }
    }

    if (m_currentCollection < 0 || m_collections[m_currentCollection]->getReferenceCount() > 1) {
        if (m_collections.getSize() > m_maxCollections) {
            collectionOut.setAndDontIncrementRefCount(new hkcdConvexCellsCollection);
            LeaveCriticalSection(&m_criticalSection);
            return;
        }

        m_collections.expandOne();
        m_currentCollection = m_collections.getSize() - 1;
        m_collections[m_currentCollection].setAndDontIncrementRefCount(new hkcdConvexCellsCollection);
    }

    collectionOut = m_collections[m_currentCollection];
    LeaveCriticalSection(&m_criticalSection);
    collectionOut->clear();
}
}
}   // namespace f4m_141f04820

// @f4 0x141f04f80
namespace f4m_141f04f80 {
template <typename T> class hkLocalArray : public hkArray<T> {
public:
    T* m_localMemory;
    int m_localCapacity;
    __forceinline hkLocalArray(int capacity) : m_localCapacity(capacity) {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
template <class Storage> class hkBitFieldStorage {
public:
    Storage m_words;
    int m_numBits;
    __forceinline hkBitFieldStorage(int count) : m_words((count + 31) >> 5), m_numBits(count) {
        int words = (count + 31) >> 5;
        m_words.reserve(words);
        m_words.setSizeUnchecked(words);
        hkUint32* data = m_words.begin();
        for (int i = words - 1; i >= 0; --i) *data++ = 0;
    }
    ~hkBitFieldStorage();
    void set(int bit) { m_words.begin()[hkLong(bit) >> 5] |= 1u << (bit & 31); }
};
namespace hkcdPlanarGeometryPrimitives {
    template <int Bits> class Collection;
    template <> class Collection<28> : public hkReferencedObject {
    public:
        unsigned char m_collectionStorage[3456];
        void clear();
    };
}
class hkcdPlanarSolid {
public:
    struct ArraySlot { int m_next; hkUint32 m_state; };
    struct ArrayMgr : hkcdPlanarGeometryPrimitives::Collection<28> {
        hkArray<ArraySlot> m_arrays;
        int m_firstFree;
        void reset();
    };
};
// src: PC_PDB_2019 0x141f04f80
void hkcdPlanarSolid::ArrayMgr::reset() {
    clear();
    hkBitFieldStorage<hkLocalArray<hkUint32> > freeSlots(m_arrays.getSize());
    while (m_firstFree != -1) {
        freeSlots.set(m_firstFree);
        m_firstFree = m_arrays[m_firstFree].m_next;
    }
    m_arrays.clear();
}





}   // namespace f4m_141f04f80
