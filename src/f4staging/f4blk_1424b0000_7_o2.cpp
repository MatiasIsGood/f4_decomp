// src/f4staging/f4blk_1424b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1424b7000
namespace f4m_1424b7000 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_1424bfbe0(void*);

void FUN_1424b7000(Object* apArg1)
{
    FUN_1424bfbe0(&apArg1->md0);
}
}   // namespace f4m_1424b7000

// @f4 0x1424b7280
namespace f4m_1424b7280 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14250c520(void*);

void FUN_1424b7280(Object* apArg1)
{
    FUN_14250c520(&apArg1->md0);
}
}   // namespace f4m_1424b7280

// @f4 0x1424b76e0
namespace f4m_1424b76e0 {
struct MeshPoint {
    float x, y, z;
    MeshPoint() {}
    MeshPoint(const MeshPoint& other) : x(other.x), y(other.y), z(other.z) {}
};

struct MeshTriangle {
    unsigned short vertices[3];
    unsigned short edges[3];
    unsigned metadata;
    unsigned flags;
    unsigned extra;
    bool isDisabled() const { return ((flags >> 5) & 1) != 0; }
};

struct MeshBuilder {
    void* objectState[2];
    MeshPoint* points;
    unsigned pointCapacity;
    unsigned vertexState;
    unsigned pointCount;
    MeshTriangle* triangles;
    unsigned triangleCapacity;
    unsigned triangleState;
    unsigned short triangleCount;
};

extern bool FUN_1424c5970(MeshPoint point, float tolerance, MeshPoint start,
                          MeshPoint end, MeshPoint& intersection);
extern unsigned short FUN_1424ad680(MeshBuilder* mesh, const MeshPoint& point, float tolerance);
extern void FUN_1424ad820(MeshBuilder* mesh, unsigned short triangle, unsigned edge,
                          unsigned short vertex);

void FUN_1424b76e0(MeshBuilder* mesh, const MeshPoint& point, float edgeTolerance,
                   float vertexTolerance) {
    for (unsigned short index = 0; index < mesh->triangleCount; ++index) {
        const MeshTriangle& triangle = mesh->triangles[index];
        if (triangle.isDisabled())
            continue;
        unsigned short a = triangle.vertices[0];
        unsigned short b = triangle.vertices[1];
        unsigned short c = triangle.vertices[2];
        MeshPoint corners[] = {mesh->points[a], mesh->points[b], mesh->points[c]};
        for (unsigned edge = 0; edge < 3; ++edge) {
            MeshPoint intersection;
            if (FUN_1424c5970(point, edgeTolerance, corners[edge], corners[(edge + 1) % 3],
                              intersection)) {
                unsigned short vertex = FUN_1424ad680(mesh, intersection, vertexTolerance);
                if (vertex != a && vertex != b && vertex != c) {
                    FUN_1424ad820(mesh, index, edge, vertex);
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_1424b76e0

// @f4 0x1424b7930
namespace f4m_1424b7930 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern "C" void FUN_141b10d00(BSTArrayBase*);

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {};
template <> class BSTArray<unsigned short, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArray() {
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }
    static void* operator new(size_t size) throw() {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& array, const T& element);

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(Key key) {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};
template <class Entry> struct BSTScatterTableHeapAllocator;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef HashPolicy Hash;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

template <class Traits> class BSTScatterTableKernel {
protected:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    unsigned int tableState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int nextFree;
    Entry* endOfChain;
    unsigned char allocatorState[8];
    Entry* entries;

public:
    struct NoOpPreviousValueFunctor {};
    template <class PreviousValueFunctor>
    bool SetAt(Entry*, unsigned int, const Key&, const Value&, PreviousValueFunctor&);

    Entry* Find(unsigned int hash, Key key) const {
        Entry* found = nullptr;
        if (entries) {
            Entry* entry = entries + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        return found;
    }
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    bool GetAt(unsigned int hash, typename Traits::KeyType key, typename Traits::ValueType& value) const {
        typename Traits::Entry* found = this->Find(hash, key);
        const bool present = found != nullptr;
        if (present)
            value = found->value;
        return present;
    }
    __forceinline void SetAt(const typename Traits::KeyType& key, const typename Traits::ValueType& value, typename Traits::KeyType hashKey) {
        const unsigned int keyHash = Traits::Hash::Hash(hashKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        while (!BSTScatterTableKernel<Traits>::SetAt(this->entries, keyHash, key, value, previousValue))
            Rehash();
    }
private:
    void Rehash();
};

typedef BSTArray<unsigned short> PrecutTriangles;
typedef BSTScatterTableEntry<unsigned int, PrecutTriangles*, BSTScatterTableDefaultKVStorage> PrecutEntry;
typedef BSTScatterTableTraits<unsigned int, PrecutTriangles*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<unsigned int>,
                              BSTScatterTableHeapAllocator<PrecutEntry>, 8> PrecutTraits;

class BSNavmesh {
public:
    void AddPrecut(unsigned int id, unsigned short triangle);
private:
    unsigned char meshData[0x140];
    BSTScatterTableBase<PrecutTraits> precuts;
};

// src: PC_PDB_2019 0x1424b7930
void BSNavmesh::AddPrecut(unsigned int id, unsigned short triangle) {
    BSTScatterTableBase<PrecutTraits>& table = precuts;
    PrecutTriangles* triangles;
    const unsigned int key = id;
    const unsigned int hash = BSTScatterTableDefaultHashPolicy<unsigned int>::Hash(key);
    if (!table.GetAt(hash, key, triangles)) {
        PrecutTriangles* insertedTriangles = new PrecutTriangles;
        triangles = insertedTriangles;
        table.SetAt(id, insertedTriangles, key);
    }
    AddUnique(*triangles, triangle);
}
}   // namespace f4m_1424b7930

// @f4 0x1424b7a90
namespace f4m_1424b7a90 {
// src: PC_PDB_2019 0x141b114b0
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}

    void Deallocate();

    class ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

void FUN_141b10d00(BSTArrayBase* array);
void FUN_141b10fc0(BSTArrayBase* array);

// src: PC_PDB_2019 0x1424b7a90
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        FUN_141b10d00(this);
    }

    void Release()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    class Iterator {
    public:
        explicit Iterator(T* item = nullptr) : item(item) {}

        T& operator*() const { return *item; }
        void operator++() { ++item; }
        bool operator!=(const Iterator& other) const { return item != other.item; }

        T* item;
    };

    T* begin() const
    {
        auto item = static_cast<T*>(this->data);
        if (!size)
            item = nullptr;
        return item;
    }

    T* end() const
    {
        T* last = nullptr;
        if (size)
            last = static_cast<T*>(this->data) + size;
        return last;
    }
};

// src: modding community
template <class Key, class Value>
class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    class Iterator {
    public:
        bool SkipIfEmpty()
        {
            if (entry >= limit || entry->next)
                return false;
            ++entry;
            return true;
        }

        Iterator() : entry(nullptr), limit(nullptr) {}

        void operator++()
        {
            do {
                ++entry;
            } while (entry < limit && !entry->next);
        }

        bool operator!=(const Iterator& other) const { return entry != other.entry; }
        const Entry* operator->() const { return entry; }

        Entry* entry;
        Entry* limit;
    };

    Iterator begin() const
    {
        Iterator iterator;
        if (entries) {
            iterator.entry = entries;
            iterator.limit = entries + capacity;
            while (iterator.SkipIfEmpty()) {
            }
        }
        return iterator;
    }

    Iterator end() const
    {
        Iterator iterator;
        iterator.entry = entries ? entries + capacity : nullptr;
        return iterator;
    }

private:
    uint64_t hashState;
    uint32_t sizeMask;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;
    void* allocatorContext;
    Entry* entries;
};

// src: PC_PDB_2019 0x1424b7a90
class BSIntrusiveRefCounted {
    uint32_t refCount;
};

// src: reasoned from the grid's bounding extents and triangle data
struct BSNavmeshGrid {
    struct Point {
        float x;
        float y;
        float z;
    };

    Point boundsMin;
    Point boundsMax;
    BSTArray<BSTArray<unsigned short>> triangleData;
};

// src: PC_PDB_2019 0x1424b7a90
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();

    void RemovePrecutsForTriangle(unsigned short aTriangleIndex);
    void RemovePrecutsForID(unsigned int aPrecutID);

private:
    BSTArray<class BSNavmeshVertex> Vertices;
    BSTArray<class BSNavmeshTriangle> Triangles;
    BSTArray<class BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
    BSTArray<class BSNavmeshTriangleDoorPortal> DoorPortals;
    BSTArray<class BSNavmeshClosedDoorInfo> ClosedDoors;
    BSTArray<class BSNavmeshCoverEdge> CoverArray;
    BSTHashMap<unsigned short, unsigned short> CoverMap;
    BSNavmeshGrid MeshGrid;
    BSTArray<class BSNavmeshObstacleUndoData*> Obstacles;
    BSTHashMap<unsigned short, class BSNavmeshObstacleData*>* pTriangleToObstacleMap;
    BSTArray<unsigned short> ObstaclePOVs;
    BSTHashMap<unsigned int, BSTArray<unsigned short>*> Precuts;
};

namespace {
    // src: reasoned from the triangle index and precut IDs captured by reference
    struct CollectPrecutIDs {
        unsigned short& triangleIndex;
        BSTArray<unsigned int, BSScrapArrayAllocator>& precutIDs;
    };
}

// src: PC_PDB_2019 ForEachResult
enum ForEachResult { Stop = 0, Continue = 1 };

extern "C" ForEachResult FUN_1424b96f0(const CollectPrecutIDs* collect, unsigned int precutID,
                                     BSTArray<unsigned short>* triangles);

// src: PC_PDB_2019 0x1424b7a90
void BSNavmesh::RemovePrecutsForTriangle(unsigned short aTriangleIndex)
{
    BSTArray<unsigned int, BSScrapArrayAllocator> removePrecutIDsA;
    CollectPrecutIDs collect = {aTriangleIndex, removePrecutIDsA};

    auto entry = Precuts.begin();
    const auto end = Precuts.end();
    ForEachResult result = Continue;
    for (; entry != end && result == Continue; ++entry)
        result = FUN_1424b96f0(&collect, entry->key, entry->value);

    for (auto id = removePrecutIDsA.begin(), endID = removePrecutIDsA.end(); id != endID; ++id)
        RemovePrecutsForID(*id);

    removePrecutIDsA.Release();
}
}   // namespace f4m_1424b7a90

// @f4 0x1424b7be0
namespace f4m_1424b7be0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

class MemoryManager {
public:
    static MemoryManager& Instance();
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* memory, unsigned int* state);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const Key& key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Value>
class BSTScatterTable {
public:
    struct Entry {
        unsigned int key;
        Value value;
        Entry* next;
    };

    bool GetAt(const unsigned int& key, Value& value) const
    {
        const unsigned int hash = BSTScatterTableDefaultHashPolicy<unsigned int>()(key);
        const Entry* found = 0;
        if (entries) {
            const Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
        const bool present = found != 0;
        if (present) {
            value = found->value;
        }
        return present;
    }

    __forceinline void RemoveAt(const unsigned int& key)
    {
        const unsigned int hash = BSTScatterTableDefaultHashPolicy<unsigned int>()(key);
        if (!entries) {
            return;
        }
        Entry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            return;
        }
        Entry* previous = 0;
        do {
            if (entry->key == key) {
                Entry* next = entry->next;
                if (next == end) {
                    if (previous) {
                        previous->next = end;
                    }
                    entry->next = 0;
                } else {
                    entry->next = 0;
                    memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                    next->next = 0;
                }
                ++freeCount;
                return;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != end);
    }

private:
    unsigned int growth;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* end;
    unsigned int allocator;
    Entry* entries;
};

class BSNavmesh {
public:
    void RemovePrecutsForID(unsigned int id);

private:
    unsigned char meshData[0x140];
    BSTScatterTable<BSTArray<unsigned short>*> precuts;
};

// src: reasoned name, confirmed by the registered symbol
void BSNavmesh::RemovePrecutsForID(unsigned int id)
{
    BSTArray<unsigned short>* triangles = 0;
    if (precuts.GetAt(id, triangles) && triangles) {
        delete triangles;
        precuts.RemoveAt(id);
    }
}
}   // namespace f4m_1424b7be0

// @f4 0x1424b7d70
namespace f4m_1424b7d70 {
class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* pOwner;
    void* data;
    uint32_t capacity;
};

struct BSScrapArrayU32 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

extern void FUN_141b10d00(BSTArrayBase* apBase);
extern void FUN_141b10fc0(BSTArrayBase* apBase);

struct PrecutEntry {
    uint32_t key;
    void* value;
    PrecutEntry* next;
};

enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};

struct RemovePrecutsFunctor {
    const unsigned short* pStart;
    const unsigned short* pEnd;
    BSScrapArrayU32* pRemoveIDs;
};

extern ForEachResult FUN_1424b9830(const RemovePrecutsFunctor* apFunctor, uint32_t aKey, void* apValue);

inline bool IsEmpty(const PrecutEntry* apEntry) { return apEntry->next == 0; }
inline bool IsEmpty(const PrecutEntry* apCurrent, const PrecutEntry* apEnd) { return apCurrent < apEnd && apCurrent->next == 0; }

struct PrecutIterator {
    PrecutEntry* pCurrent;
    PrecutEntry* pLast;

    PrecutIterator& operator++()
    {
        do {
            ++pCurrent;
        } while (pCurrent < pLast && IsEmpty(pCurrent));
        return *this;
    }
};

struct PrecutTable {
    uint32_t pad0;
    uint32_t uiSize;
    uint8_t pad1[0x20 - 8];
    PrecutEntry* pTable;

    PrecutIterator begin() const
    {
        PrecutIterator it;
        it.pCurrent = 0;
        it.pLast = 0;
        if (pTable) {
            it.pLast = pTable + uiSize;
            it.pCurrent = pTable;
            while (IsEmpty(it.pCurrent, it.pLast))
                ++it.pCurrent;
        }
        return it;
    }

    PrecutEntry* end() const
    {
        PrecutEntry* last;
        if (pTable)
            last = pTable + uiSize;
        else
            last = 0;
        return last;
    }
};

struct BSNavmesh {
    uint8_t pad0[0x140];
    PrecutTable Precuts;

    // src: PC_PDB_2019 0x1424b7d70
    void RemovePrecutsForTriangleRange(unsigned short aStartingTriIndex, unsigned short aEndingTriIndex);
    void RemovePrecutsForID(uint32_t aID);
};

void BSNavmesh::RemovePrecutsForTriangleRange(unsigned short aStartingTriIndex, unsigned short aEndingTriIndex)
{
    BSScrapArrayU32 removeIDsA;
    removeIDsA.allocator.pOwner = 0;
    removeIDsA.allocator.data = 0;
    removeIDsA.allocator.capacity = 0;
    FUN_141b10d00(&removeIDsA.base);

    RemovePrecutsFunctor functor;
    functor.pStart = &aStartingTriIndex;
    functor.pEnd = &aEndingTriIndex;
    functor.pRemoveIDs = &removeIDsA;

    PrecutIterator it = Precuts.begin();
    PrecutEntry* end = Precuts.end();
    ForEachResult result = FOR_EACH_CONTINUE;
    while (it.pCurrent != end && result == FOR_EACH_CONTINUE) {
        result = FUN_1424b9830(&functor, it.pCurrent->key, it.pCurrent->value);
        ++it;
    }

    uint32_t* ids = (uint32_t*)removeIDsA.allocator.data;
    uint32_t* first = ids;
    if (!removeIDsA.base.size)
        first = 0;
    uint32_t* idsEnd = 0;
    if (removeIDsA.base.size)
        idsEnd = ids + removeIDsA.base.size;
    for (; first != idsEnd; ++first)
        RemovePrecutsForID(*first);

    if (removeIDsA.allocator.data) {
        removeIDsA.allocator.Deallocate();
        removeIDsA.base.size = 0;
    }
    FUN_141b10fc0(&removeIDsA.base);
}
}   // namespace f4m_1424b7d70

// @f4 0x1424b7ed0
namespace f4m_1424b7ed0 {
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];

extern "C" {
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, bool);
void FUN_14074b430(void*, void*);
void FUN_1424ba6c0(void*, void*);
}

struct PrecutEntry
{
    uint8_t pad0[0x10];
    void* callback;
};

struct PrecutMap
{
    uint8_t pad0[0x4];
    uint32_t count;
    uint8_t pad8[0x4];
    uint32_t capacity;
    uint8_t pad10[0x10];
    void* entries;
};

class BSNavmesh
{
public:
    void FUN_1424b7ed0();
private:
    uint8_t pad0[0x140];
    PrecutMap Precuts;
};

void BSNavmesh::FUN_1424b7ed0()
{
    uint64_t tmp;
    FUN_1424ba6c0(&Precuts, &tmp);

    PrecutMap& map = Precuts;
    void* entries = map.entries;
    if (map.entries != 0)
    {
        uint32_t count = map.count;
        PrecutEntry* entry = (PrecutEntry*)entries;
        if (count != 0)
        {
            for (; count != 0; )
            {
                --count;
                if (entry->callback != 0)
                {
                    FUN_14074b430(entry, (uint8_t*)entry + 8);
                    entry->callback = 0;
                }
                entry = (PrecutEntry*)((uint8_t*)entry + 0x18);
            }
        }
        void* entriesAfter = map.entries;
        if (DAT_1438cce00 != 2)
        {
            void* entriesBeforeUpdate = map.entries;
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            entriesAfter = entriesBeforeUpdate;
        }
        FUN_141b0f2e0(DAT_1438cc980, entriesAfter, false);
        map.entries = 0;
    }
    (&map.capacity)[0] = 0;
    *(void**)&map.count = 0;
}
}   // namespace f4m_1424b7ed0
