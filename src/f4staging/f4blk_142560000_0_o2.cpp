// src/f4staging/f4blk_142560000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x142560070
namespace f4m_142560070 {
// src: PC_PDB_2019 0x142560070

class BSNavmeshObstacleData {
public:
    void** vftable;
    volatile long m_refCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

static inline void releaseObject(BSNavmeshObstacleData* p) throw()
{
    if (p) {
        long r = _InterlockedDecrement(&p->m_refCount);
        if (!r)
            ((void (**)(BSNavmeshObstacleData*))p->vftable)[1](p);
    }
}

struct BSTScatterTableDefaultKVStorage {
    template <class K, class V>
    struct Storage {
        K key;
        V value;
    };
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class K, class V, class StoragePolicy>
struct BSTScatterTableEntry : public StoragePolicy::template Storage<K, V> {
    BSTScatterTableEntry* pNext;
};

template <class K, class V, class StoragePolicy, class HashPolicy, class Allocator, unsigned int T_SIZE>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, StoragePolicy> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchFunctor {
        bool operator()(const entry_type&) {
            return true;
        }
    };

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;

    template <class Functor>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, Functor& arFunctor);
};

template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, Functor& arFunctor) {
    bool bRemoved = false;
    if (apTable) {
        entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (pEntry->pNext) {
            entry_type* pPrev = 0;
            do {
                if (pEntry->key == arKey && arFunctor(*pEntry)) {
                    bRemoved = true;
                    entry_type* pNext = pEntry->pNext;
                    if (pNext == pTerminator) {
                        if (pPrev) {
                            pPrev->pNext = pTerminator;
                        }
                        pEntry->pNext = 0;
                        releaseObject(pEntry->value.m_pObject);
                    } else {
                        pEntry->pNext = 0;
                        releaseObject(pEntry->value.m_pObject);
                        memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                        pNext->pNext = 0;
                    }
                    ++uiFree;
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                }
            } while (!bRemoved && pEntry != pTerminator);
        }
    }
    return bRemoved;
}

typedef BSTScatterTableTraits<
    unsigned short,
    NiPointer<BSNavmeshObstacleData>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned short>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, BSTScatterTableDefaultKVStorage> >,
    8
> ObstacleTraits;

typedef BSTScatterTableKernel<ObstacleTraits> ObstacleKernel;

template bool ObstacleKernel::ConditionalRemoveAt<ObstacleKernel::AlwaysMatchFunctor>(
    BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, BSTScatterTableDefaultKVStorage>*,
    unsigned int,
    unsigned short const&,
    ObstacleKernel::AlwaysMatchFunctor&
);
}   // namespace f4m_142560070

// @f4 0x1425601d0
namespace f4m_1425601d0 {
class ScrapHeap; // src: reasoned name, allocator backing heap

// src: PC_PDB_2019 0x1425601d0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// src: PC_PDB_2019 0x1425601d0
struct ObstacleCoverEdgeSegment {
    unsigned short usTriangleIndex;
    unsigned short usEdgeIndex;
    unsigned short usVertexArray[2];
    float fStartPosition;
    float fEndPosition;

    bool operator>(const ObstacleCoverEdgeSegment& other) const { return fStartPosition > other.fStartPosition; }
};

// src: PC_PDB_2019 0x1425601d0
template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& left, const T& right) const
    {
        if (left > right) {
            return 1;
        }
        if (right > left) {
            return -1;
        }
        return 0;
    }
};

// src: reasoned name, finds the insertion point and records an exact hit
template <class T, class Functor, class Allocator, class Value>
inline unsigned int SearchSortedRange(const BSTArray<T, Allocator>& arArray, const Value& arValue,
                                       const Functor& arFunctor, int upper, unsigned int& found)
{
    unsigned int lower = 0;
    if (upper < 0) {
        return lower;
    }

    do {
        if (found != static_cast<unsigned int>(-1)) {
            break;
        }
        unsigned int middle = lower + ((upper - static_cast<int>(lower)) >> 1);
        const T& element = arArray[middle];
        const int comparison = arFunctor(arValue, element);
        if (comparison <= 0) {
            if (comparison < 0) {
                upper = static_cast<int>(middle) - 1;
            } else {
                found = middle;
            }
        } else {
            lower = middle + 1;
        }
    } while (static_cast<int>(lower) <= upper);
    return lower;
}

// src: PC_PDB_2019 0x1425601d0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue,
                                         const Functor& arFunctor);

template <>
unsigned int FindFirstGreaterEqualSorted<ObstacleCoverEdgeSegment,
                                         ArrayQuickSortFunctor<ObstacleCoverEdgeSegment>,
                                         BSScrapArrayAllocator, ObstacleCoverEdgeSegment>(
    const BSTArray<ObstacleCoverEdgeSegment, BSScrapArrayAllocator>& arArray,
    const ObstacleCoverEdgeSegment& arValue,
    const ArrayQuickSortFunctor<ObstacleCoverEdgeSegment>& arFunctor)
{
    unsigned int found = static_cast<unsigned int>(-1);
    const unsigned int size = arArray.size;
    unsigned int lower = size == 0 ? 0 : SearchSortedRange(arArray, arValue, arFunctor,
                                                           static_cast<int>(size - 1), found);
    if (found != static_cast<unsigned int>(-1)) {
        return found;
    }
    return lower;
}
}   // namespace f4m_1425601d0

// @f4 0x142560240
namespace f4m_142560240 {
struct ObstacleCoverEdgeSegment
{
    bool operator>(const ObstacleCoverEdgeSegment& arOther) const { return fDistance > arOther.fDistance; }
    char pad00[8];
    float fDistance;     // +0x08
    char pad0c[4];
};

template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& a, const T& b) const
    {
        if (a > b)
            return 1;
        if (b > a)
            return -1;
        return 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor, bool& arbFoundExact);

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, const F& compare,
                              int low, int high, int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != -1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result < 0)
            high = mid - 1;
        else if (result > 0)
            low = mid + 1;
        else
        {
            found = mid;
            foundExact = true;
        }
    }
    return low;
}

// src: PC_PDB_2019 0x142560240
template <>
unsigned int FindFirstGreaterEqualSorted<ObstacleCoverEdgeSegment, ArrayQuickSortFunctor<ObstacleCoverEdgeSegment>, BSScrapArrayAllocator, ObstacleCoverEdgeSegment>(const BSTArray<ObstacleCoverEdgeSegment, BSScrapArrayAllocator>& arArray, const ObstacleCoverEdgeSegment& arKey, const ArrayQuickSortFunctor<ObstacleCoverEdgeSegment>& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    int iLow = 0;
    unsigned int uiResult;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, iFound, arbFoundExact);
        if (iFound != -1)
            uiResult = iFound;
        else
            uiResult = iLow;
    }
    return uiResult;
}
}   // namespace f4m_142560240

// @f4 0x142560300
namespace f4m_142560300 {
class BSNavmeshObstacleData;

template <class T>
class NiPointer {
    T* pointer;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static __forceinline unsigned int Hash(Key key) {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class Hash, class Allocator,
          unsigned int Alignment>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
    typedef Hash hash_type;
};

template <class Traits>
class BSTScatterTableKernel {
protected:
    typedef typename Traits::key_type Key;
    typedef typename Traits::mapped_type Value;
    typedef typename Traits::entry_type Entry;

    unsigned char tableState[4];
    unsigned int capacity;
    unsigned char kernelState[0x11];

public:
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key,
               const Value& value, PreviousValueFunctor& previousValue);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>,
                            private Traits::allocator_type {
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Key Key;
    typedef typename Kernel::Value Value;
    typedef typename Kernel::Entry Entry;

    Entry* entries;

    void Rehash();

public:
    struct iterator {
        Entry* current;
        Entry* limit;

        iterator(Entry* entries, unsigned int capacity)
            : current(0), limit(0) {
            if (entries) {
                limit = entries + capacity;
                current = entries;
                bool done;
                do {
                    done = current >= limit || current->next;
                    if (!done)
                        ++current;
                } while (!done);
            }
        }

        explicit iterator(Entry* last) : current(last), limit(last) {}

        const Entry& operator*() const { return *current; }

        bool operator!=(const iterator& other) const {
            return current != other.current;
        }

        iterator& operator++() {
            do {
                ++current;
            } while (current < limit && !current->next);
            return *this;
        }
    };

    iterator begin() const {
        return iterator(entries, this->capacity);
    }

    iterator end() const {
        Entry* last = entries ? entries + this->capacity : 0;
        return iterator(last);
    }

    __forceinline void Insert(Key key, const Value& value) {
        const unsigned int hash = Traits::hash_type::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor previousValue;
        if (this->SetAt(entries, hash, key, value, previousValue))
            return;
        do {
            Rehash();
        } while (!this->SetAt(entries, hash, key, value, previousValue));
    }
};

typedef NiPointer<BSNavmeshObstacleData> ObstacleDataPtr;
typedef BSTScatterTableEntry<unsigned short, ObstacleDataPtr,
                             BSTScatterTableDefaultKVStorage> ObstacleEntry;
typedef BSTScatterTableTraits<unsigned short, ObstacleDataPtr,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<unsigned short>,
                              BSTScatterTableHeapAllocator<ObstacleEntry>, 8> ObstacleTraits;
typedef BSTScatterTableBase<ObstacleTraits> ObstacleTable;

struct ObstacleTableOwner {
    unsigned char ownerState[8];
    ObstacleTable obstacles;
};

struct BSNavmeshObstacleCutter {
    unsigned char cutterState[0x118];
    ObstacleTableOwner* destination;
};

struct CopyObstacle {
    BSNavmeshObstacleCutter& cutter;

    __forceinline void operator()(const ObstacleEntry& entry) const {
        ObstacleTableOwner* destination = cutter.destination;
        destination->obstacles.Insert(entry.key, entry.value);
    }
};

// src: PC_PDB_2019 0x142560300
void FUN_142560300(const ObstacleTable* table, const CopyObstacle& aFunctor) {
    auto it = table->begin();
    const auto end = table->end();
    for (; it != end; ++it)
        aFunctor(*it);
}
}   // namespace f4m_142560300

// @f4 0x142560440
namespace f4m_142560440 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A navmesh triangle.  src: modding community (CommonLibF4, name); layout src: reasoned (0x18 bytes: the linked
// triangles at +6, flags at +0x10)
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t triangles[3];
    float height;
    uint32_t flags;
    uint32_t pad14;

    void ClearEdge(int32_t edge)
    {
        flags &= ~(1 << edge);
        triangles[edge] = 0xFFFF;
    }
};

// A navmesh.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (its triangles at +0x28)
class BSNavmesh {
public:
    uint8_t pad00[0x28];
    BSNavmeshTriangle* triangles;
};

// One edge of a navmesh triangle.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (the triangle
// at +8, the edge at +0x10)
struct BSNavmeshEdgeHandle {
    void* navmesh;
    uint16_t triangle;
    int32_t pad0c;
    uint32_t edge;
    uint32_t pad14;
};

// A hash table: navmesh edges to the triangles they link to.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class EdgeLinkTable {
public:
    struct Entry {
        BSNavmeshEdgeHandle key;
        uint16_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_4aaa8f7f566eac17fac2c20378919e6c_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_142560440(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_4aaa8f7f566eac17fac2c20378919e6c_: links each edge to its triangle again (its type has no name in C++).
struct RelinkEdges {
    BSContainer::ForEachResult operator()(BSNavmeshEdgeHandle& edge, uint16_t& linked)
    {
        uint16_t link = linked;
        BSNavmeshTriangle& triangle = navmesh->triangles[edge.triangle];
        uint32_t side = edge.edge;
        triangle.ClearEdge(side);
        triangle.triangles[side] = link;
        return BSContainer::kContinue;
    }

    BSNavmesh* navmesh;
};

// Calls the functor on each used entry until it says to stop.
template <>
void EdgeLinkTable::FUN_142560440<RelinkEdges>(RelinkEdges& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_142560440

// @f4 0x142560510
namespace f4m_142560510 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A navmesh.  src: modding community (Buffout 4 PDB, name)
class BSNavmesh {
public:
    // BSNavmesh::AddCoverToEdge  // src: modding community (Buffout 4 PDB)
    void FUN_1424ae760(uint16_t triangle, int32_t edge, uint16_t cover);
    // BSNavmesh::RemoveCoverFromEdge  // src: modding community (Buffout 4 PDB)
    void FUN_1424ae840(uint16_t triangle, int32_t edge);
};

// One edge of a navmesh triangle.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (the triangle
// at +8, the edge at +0x10)
struct BSNavmeshEdgeHandle {
    void* navmesh;
    uint16_t triangle;
    int32_t pad0c;
    int32_t edge;
    uint32_t pad14;
};

// A hash table: navmesh edges to their cover.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class EdgeCoverTable {
public:
    struct Entry {
        BSNavmeshEdgeHandle key;
        uint16_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_ad760492bb9ad3b72f0894f92fa7a463_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_142560510(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_ad760492bb9ad3b72f0894f92fa7a463_: adds or removes the cover of each edge (its type has no name in C++).
struct UpdateEdgeCover {
    BSContainer::ForEachResult operator()(BSNavmeshEdgeHandle& edge, uint16_t& cover)
    {
        if (cover != 0xFFFF) {
            navmesh->FUN_1424ae760(edge.triangle, edge.edge, cover);
        } else {
            navmesh->FUN_1424ae840(edge.triangle, edge.edge);
        }
        return BSContainer::kContinue;
    }

    BSNavmesh* navmesh;
};

// Calls the functor on each used entry until it says to stop.
template <>
void EdgeCoverTable::FUN_142560510<UpdateEdgeCover>(UpdateEdgeCover& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_142560510

// @f4 0x1425605e0
namespace f4m_1425605e0 {
unsigned char FUN_1425605e0(__int64 a0, __int64 a1, int a2, __int64 a3)
{
    __int64 v1003;
    __int64 v1004;
    unsigned int v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1001;
    __int64 v1010;
    unsigned int v1011;
    unsigned int v1012;
    __int64 t2;
    __int64 t3;
    v1003 = (unsigned int)((unsigned int)0);
    v1004 = (__int64)((__int64)(a0));
    if ((__int64)(a1) != (__int64)0) {
        v1005 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 4));
        v1006 = (unsigned int)((unsigned int)(a2));
        v1007 = (unsigned int)(v1005 - (unsigned int)1);
        v1008 = (__int64)(v1007 & v1006);
        t2 = (__int64)(v1008 << (int)2);
        v1009 = (__int64)(v1008 + t2);
        t3 = (__int64)(v1009 << (int)3);
        v1001 = (__int64)((__int64)(a1) + t3);
        if (v1001 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1001) + 32) != v1003) {
                v1010 = (__int64)(*(__int64*)((char*)((__int64)(a3))));
                while (true) {
                    if ((__int64)*(__int64*)((char*)(v1001)) == v1010) {
                        v1011 = (unsigned int)(*(unsigned short*)((char*)((__int64)(a3)) + 8));
                        if ((unsigned short)*(unsigned short*)((char*)(v1001) + 8) == (unsigned short)(v1011)) {
                            v1012 = (unsigned int)(*(int*)((char*)((__int64)(a3)) + 16));
                            if ((int)*(int*)((char*)(v1001) + 16) == (int)(v1012)) {
                                v1003 = v1001;
                                break;
                            }
                        }
                    }
                    v1001 = (__int64)(*(__int64*)((char*)(v1001) + 32));
                    if (v1001 == (__int64)0) break;
                    if (v1001 == (__int64)*(__int64*)((char*)(v1004) + 16)) break;
                }
            }
        }
    }
    return (unsigned char)(v1003 != (__int64)0);
}
}   // namespace f4m_1425605e0

// @f4 0x142560660
namespace f4m_142560660 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_142560660(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 32) != nullptr) {
                fn(table, table + 24);
                *reinterpret_cast<void**>(table + 32) = nullptr;
            }
            table += 40;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_142560660

// @f4 0x142560720
namespace f4m_142560720 {
struct BSNavmeshInfo {
    unsigned int uiID;
};
struct BSNavmeshTriangleHandle {
    const BSNavmeshInfo *pNavmeshInfo;
    unsigned short usTriangle;
};
struct BSNavmeshEdgeHandle {
    BSNavmeshTriangleHandle Triangle;
    int iEdge;
    BSNavmeshEdgeHandle(const BSNavmeshEdgeHandle &o) : Triangle(o.Triangle), iEdge(o.iEdge) {}
    BSNavmeshEdgeHandle &operator=(const BSNavmeshEdgeHandle &o) {
        Triangle.pNavmeshInfo = o.Triangle.pNavmeshInfo;
        Triangle.usTriangle = o.Triangle.usTriangle;
        iEdge = o.iEdge;
        return *this;
    }
    bool operator==(const BSNavmeshEdgeHandle &o) const {
        return Triangle.pNavmeshInfo == o.Triangle.pNavmeshInfo && Triangle.usTriangle == o.Triangle.usTriangle &&
               iEdge == o.iEdge;
    }
};
struct BSTScatterTableDefaultKVStorage;
template <class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry *next;
};
template <class E> struct BSTScatterTableHeapAllocator;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits;

template <class Traits> struct BSTScatterTableKernel;

typedef BSTScatterTableEntry<BSNavmeshEdgeHandle, unsigned short, BSTScatterTableDefaultKVStorage> Entry;

template <> struct BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle> {
    static unsigned int GetHash(const BSNavmeshEdgeHandle &k) {
        if (k.Triangle.pNavmeshInfo)
            return k.Triangle.pNavmeshInfo->uiID;
        return k.iEdge + k.Triangle.usTriangle * 4;
    }
};

template <>
struct BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshEdgeHandle, unsigned short, BSTScatterTableDefaultKVStorage,
                                                   BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,
                                                   BSTScatterTableHeapAllocator<Entry>, 8> > {
    unsigned int uiPad;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry *pSentinel;
    struct NoOpPreviousValueFunctor {
        void operator()(unsigned short &) {}
    };
    Entry *GetNewEntry(Entry *apTable);
    template <class F>
    bool SetAt(Entry *apTable, unsigned int auiHashValue, const BSNavmeshEdgeHandle &aKey, const unsigned short &aValue,
               F &arPreviousValueHandler);
};
typedef BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshEdgeHandle, unsigned short, BSTScatterTableDefaultKVStorage,
                                                    BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,
                                                    BSTScatterTableHeapAllocator<Entry>, 8> > Kernel;

// src: PC_PDB_2019 0x142560720
template <>
bool Kernel::SetAt<Kernel::NoOpPreviousValueFunctor>(Entry *apTable, unsigned int auiHashValue, const BSNavmeshEdgeHandle &aKey,
                                                     const unsigned short &aValue,
                                                     NoOpPreviousValueFunctor &arPreviousValueHandler) {
    if (apTable) {
        Entry *home = apTable + (static_cast<size_t>(auiHashValue) & (uiCapacity - 1));
        if (!home->next) {
            Entry *next = pSentinel;
            home->key = aKey;
            home->value = aValue;
            home->next = next;
            --uiFree;
            return true;
        }
        Entry *p = home;
        do {
            if (p->key == aKey) {
                arPreviousValueHandler(p->value);
                p->value = aValue;
                return true;
            }
            p = p->next;
        } while (p != pSentinel);
        Entry *slot = GetNewEntry(apTable);
        if (slot) {
            unsigned int hash = BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>::GetHash(home->key);
            Entry *prev = apTable + (static_cast<size_t>(hash) & (uiCapacity - 1));
            if (home == prev) {
                Entry *next = home->next;
                slot->key = aKey;
                slot->value = aValue;
                slot->next = next;
                home->next = slot;
            } else {
                while (prev->next != home)
                    prev = prev->next;
                memcpy_s(slot, sizeof(Entry), home, sizeof(Entry));
                prev->next = slot;
                Entry *next = pSentinel;
                home->key = aKey;
                home->value = aValue;
                home->next = next;
            }
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_142560720

// @f4 0x1425608e0
namespace f4m_1425608e0 {
struct BSNavmeshInfo {
    unsigned int uiID;
};
struct BSNavmeshTriangleHandle {
    const BSNavmeshInfo *pNavmeshInfo;
    unsigned short usTriangle;
};
struct BSNavmeshEdgeHandle {
    BSNavmeshTriangleHandle Triangle;
    int iEdge;
    BSNavmeshEdgeHandle(const BSNavmeshEdgeHandle &o) : Triangle(o.Triangle), iEdge(o.iEdge) {}
    BSNavmeshEdgeHandle &operator=(const BSNavmeshEdgeHandle &o) {
        Triangle.pNavmeshInfo = o.Triangle.pNavmeshInfo;
        Triangle.usTriangle = o.Triangle.usTriangle;
        iEdge = o.iEdge;
        return *this;
    }
    bool operator==(const BSNavmeshEdgeHandle &o) const {
        return Triangle.pNavmeshInfo == o.Triangle.pNavmeshInfo && Triangle.usTriangle == o.Triangle.usTriangle &&
               iEdge == o.iEdge;
    }
};
struct BSTScatterTableDefaultKVStorage;
template <class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry *next;
};
template <class E> struct BSTScatterTableHeapAllocator;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits;

template <class Traits> struct BSTScatterTableKernel;

typedef BSTScatterTableEntry<BSNavmeshEdgeHandle, unsigned short, BSTScatterTableDefaultKVStorage> Entry;

template <> struct BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle> {
    static unsigned int GetHash(const BSNavmeshEdgeHandle &k) {
        if (k.Triangle.pNavmeshInfo)
            return k.Triangle.pNavmeshInfo->uiID;
        return k.iEdge + k.Triangle.usTriangle * 4;
    }
};

template <>
struct BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshEdgeHandle, unsigned short, BSTScatterTableDefaultKVStorage,
                                                   BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,
                                                   BSTScatterTableHeapAllocator<Entry>, 8> > {
    unsigned int uiPad;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry *pSentinel;
    struct NoOpPreviousValueFunctor {
        void operator()(unsigned short &) {}
    };
    Entry *GetNewEntry(Entry *apTable);
    template <class F>
    int SetAtIfNotPresent(Entry *apTable, unsigned int auiHashValue, const BSNavmeshEdgeHandle &aKey, const unsigned short &aValue,
               F &arPreviousValueHandler);
};
typedef BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshEdgeHandle, unsigned short, BSTScatterTableDefaultKVStorage,
                                                    BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,
                                                    BSTScatterTableHeapAllocator<Entry>, 8> > Kernel;

// src: PC_PDB_2019 0x1425608e0
template <>
int Kernel::SetAtIfNotPresent<Kernel::NoOpPreviousValueFunctor>(Entry *apTable, unsigned int auiHashValue, const BSNavmeshEdgeHandle &aKey,
                                                     const unsigned short &aValue,
                                                     NoOpPreviousValueFunctor &arPreviousValueHandler) {
    if (apTable) {
        Entry *home = apTable + (static_cast<size_t>(auiHashValue) & (uiCapacity - 1));
        if (!home->next) {
            Entry *next = pSentinel;
            home->key = aKey;
            home->value = aValue;
            home->next = next;
            --uiFree;
            return 1;
        }
        Entry *p = home;
        do {
            if (p->key == aKey)
                return -1;
            p = p->next;
        } while (p != pSentinel);
        Entry *slot = GetNewEntry(apTable);
        if (slot) {
            unsigned int hash = BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>::GetHash(home->key);
            Entry *prev = apTable + (static_cast<size_t>(hash) & (uiCapacity - 1));
            if (home == prev) {
                Entry *next = home->next;
                slot->key = aKey;
                slot->value = aValue;
                slot->next = next;
                home->next = slot;
            } else {
                while (prev->next != home)
                    prev = prev->next;
                memcpy_s(slot, sizeof(Entry), home, sizeof(Entry));
                prev->next = slot;
                Entry *next = pSentinel;
                home->key = aKey;
                home->value = aValue;
                home->next = next;
            }
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_1425608e0

// @f4 0x142560aa0
namespace f4m_142560aa0 {
extern "C" uint32_t FUN_1425608e0(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void FUN_142561b40(void* self);

struct Cls_142560aa0 {
    uint8_t unk00[0x20];
    void* unk20;
};

struct Sub_142560aa0 {
    uint32_t* unk00;
    uint16_t unk08;
    uint8_t unk0a[6];
    uint32_t unk10;
};

extern "C" bool FUN_142560aa0(Cls_142560aa0* self, Sub_142560aa0* a, void* b, void* c)
{
    uint32_t esi;
    uint32_t* rax = a->unk00;
    if (rax != nullptr) {
        esi = *rax;
    } else {
        esi = a->unk10 + a->unk08 * 4;
    }
    uint32_t ecx = FUN_1425608e0(self, self->unk20, esi, a, b, c);
    while (ecx == 0) {
        FUN_142561b40(self);
        ecx = FUN_1425608e0(self, self->unk20, esi, a, b, c);
    }
    return ecx == 1;
}
}   // namespace f4m_142560aa0

// @f4 0x142560b50
namespace f4m_142560b50 {
extern "C" bool FUN_142560720(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void FUN_142561b40(void* self);

struct Cls_142560b50 {
    uint8_t unk00[0x20];
    void* unk20;
};

struct Sub_142560b50 {
    uint32_t* unk00;
    uint16_t unk08;
    uint8_t unk0a[6];
    uint32_t unk10;
};

extern "C" void FUN_142560b50(Cls_142560b50* self, Sub_142560b50* a, void* b, void* c)
{
    uint32_t* p = a->unk00;
    uint32_t esi;
    if (p != nullptr) {
        esi = *p;
    } else {
        esi = a->unk10 + a->unk08 * 4;
    }
    if (!FUN_142560720(self, self->unk20, esi, a, b, c)) {
        do {
            FUN_142561b40(self);
        } while (!FUN_142560720(self, self->unk20, esi, a, b, c));
    }
}
}   // namespace f4m_142560b50

// @f4 0x142560c00
namespace f4m_142560c00 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FUN_1425601d0(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void FUN_1425618c0(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t FUN_142560c00(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FUN_1425601d0(entries, entry, compare);
    if (index != -1)
        FUN_1425618c0(entries, index, entry);
    return index;
}
}   // namespace f4m_142560c00

// @f4 0x142560c40
namespace f4m_142560c40 {
struct ObstacleCoverEdgeSegment {
    unsigned char edge[8];
    float start, end;
    bool operator>(const ObstacleCoverEdgeSegment& other) const { return start > other.start; }
};

class ScrapHeap;
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void FUN_1425618c0(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x142560c40
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.FUN_1425618c0(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<ObstacleCoverEdgeSegment, BSScrapArrayAllocator>&, const ObstacleCoverEdgeSegment&);
}   // namespace f4m_142560c40

// @f4 0x142560cd0
namespace f4m_142560cd0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<ObstacleCoverEdgeSegment>: a BSTArray<ObstacleCoverEdgeSegment, BSScrapArrayAllocator>.
class ObstacleCoverEdgeSegmentScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    ObstacleCoverEdgeSegmentScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
ObstacleCoverEdgeSegmentScrapArray* ObstacleCoverEdgeSegmentScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(ObstacleCoverEdgeSegment) */);
    return this;
}
}   // namespace f4m_142560cd0

// @f4 0x142560d40
namespace f4m_142560d40 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<ObstacleCoverEdgeSegment, BSScrapArrayAllocator>
class ObstacleCoverEdgeSegmentScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    ObstacleCoverEdgeSegmentScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
ObstacleCoverEdgeSegmentScrapBSTArray* ObstacleCoverEdgeSegmentScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(ObstacleCoverEdgeSegment) */);
    return this;
}
}   // namespace f4m_142560d40

// @f4 0x142560db0
namespace f4m_142560db0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_142560db0(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_142560db0

// @f4 0x142560f10
namespace f4m_142560f10 {
// src: PC_PDB_2019 0x142560f10

extern int32_t DAT_145c08e70;   // NiRefObject live-object counter (src: PC_PDB_2019)
extern uint8_t DAT_1438a3a9c;   // empty scatter table of the triangle map (src: PC_PDB_2019)
extern uint8_t DAT_1438ad3f0;   // empty scatter table of the edge maps (src: PC_PDB_2019)

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocatorFunctor,
                   uint32_t capacity, uint32_t itemSize);

// Reference counted base of the scene graph objects.  src: RTTI
class NiRefObject
{
public:
    NiRefObject() : refCount(0)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&DAT_145c08e70));
    }
    virtual void Unk_00();
    uint32_t refCount;
};

class BSNavmeshObstacleData;

// A counted pointer to an obstacle.  src: PC_PDB_2019
template <class T>
class NiPointer
{
public:
    NiPointer() { m_pObject = 0; }
    T* m_pObject;
};

// BSTArray<unsigned short, BSTArrayHeapAllocator> with an initial capacity.
class UndoArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;

    UndoArray()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(&base);
        base.size = 0;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor(this);
        FUN_141b10d50(&base, allocatorFunctor, 0x20, 2);
    }
};

// BSTArray<unsigned short, BSTArrayHeapAllocator> without one.
class UndoPlainArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;

    UndoPlainArray()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(&base);
    }
};

// BSTHashMap<..., BSTDefaultScatterTable>: an empty table with its shared sentinel.
class UndoMap
{
public:
    UndoMap(const void* emptyTable)
        : unk0c(0), unk10(0), unk14(0), empty(emptyTable), unk28(0)
    {
    }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    const void* empty;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
};

class BSNavmeshObstacleUndoData : public NiRefObject
{
public:
    enum OBSTACLE_UNDO_STATE
    {
        kUndoState_None = 0
    };

    BSNavmeshObstacleUndoData();
    virtual void Unk_08();

    OBSTACLE_UNDO_STATE eState;                 // 0x10
    NiPointer<BSNavmeshObstacleData> spObstacle; // 0x18
    int32_t iFirstAddedVertexIndex;             // 0x20
    int32_t iAddedVertexCount;                  // 0x24
    int32_t iFirstAddedTriangleIndex;           // 0x28
    int32_t iAddedTriangleCount;                // 0x2c
    int32_t iFirstAddedCoverEdgeIndex;          // 0x30
    int32_t iAddedCoverEdgeCount;               // 0x34
    UndoArray DisabledTrianglesA;               // 0x38
    UndoPlainArray BoundsTrianglesA;            // 0x50
    UndoMap RemovedTriangleToObstacleMap;       // 0x68
    UndoMap PreviousEdgeMap;                    // 0x98
    UndoMap PreviousCoverEdgeMap;               // 0xc8
    UndoPlainArray PortalSwapsA;                // 0xf8
    UndoPlainArray BrokenPortalsA;              // 0x110
};

BSNavmeshObstacleUndoData::BSNavmeshObstacleUndoData()
    : spObstacle()
    , DisabledTrianglesA()
    , BoundsTrianglesA()
    , RemovedTriangleToObstacleMap(&DAT_1438a3a9c)
    , PreviousEdgeMap(&DAT_1438ad3f0)
    , PreviousCoverEdgeMap(&DAT_1438ad3f0)
    , PortalSwapsA()
    , BrokenPortalsA()
{
    eState = kUndoState_None;
}
}   // namespace f4m_142560f10
