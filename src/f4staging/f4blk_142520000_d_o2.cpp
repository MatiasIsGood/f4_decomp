// src/f4staging/f4blk_142520000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <intrin.h>

// @f4 0x14252d000
namespace f4m_14252d000 {
void FUN_14252d080(void*);

void* FUN_14252d000(void* apArg1)
{
    FUN_14252d080(apArg1);
    return apArg1;
}
}   // namespace f4m_14252d000

// @f4 0x14252d020
namespace f4m_14252d020 {
struct SpatialHash {
    uint32_t entryCount;
    uint32_t bucketCount;
    uint32_t freeCount;
    uint32_t freeBucket;
    const void* emptyBucket;
    void* allocator;
    void* buckets;
};

extern SpatialHash* FUN_14252d080(SpatialHash* table, uint32_t capacity);

struct SpatialHashOwner {
    void* allocator;
    SpatialHash table;
    SpatialHashOwner* FUN_14252d020(uint32_t capacity);
};

SpatialHashOwner* SpatialHashOwner::FUN_14252d020(uint32_t capacity) {
    FUN_14252d080(&table, capacity);
    return this;
}
}   // namespace f4m_14252d020

// @f4 0x14252d040
namespace f4m_14252d040 {
void FUN_14252d080(void*);

void* FUN_14252d040(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_14252d080(ptr);
    return apArg1;
}
}   // namespace f4m_14252d040

// @f4 0x14252d060
namespace f4m_14252d060 {
void FUN_14252d080(void*);

void* FUN_14252d060(void* apArg1)
{
    FUN_14252d080(apArg1);
    return apArg1;
}
}   // namespace f4m_14252d060

// @f4 0x14252d080
namespace f4m_14252d080 {
// A chained scatter-table slot. The chain link makes an empty slot distinguishable
// from an occupied one; the sentinel below marks the end of a chain.
struct ScatterTableEntry {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

// A chained scatter table with a fixed initial bucket count.  src: modding community
// (CommonLib's BSTScatterTable; the sentinel bytes 0xDEADBEEF at 0x1438a6de0)
struct BSTScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t goodIndex;
    const void* sentinel;
    uint64_t unk18;
    ScatterTableEntry* entries;

    BSTScatterTable(uint32_t count);
};

// The four-byte marker every chain ends at.
extern uint8_t DAT_1438a6de0[];

// Heap used by the table and the one-time heap initialiser.
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(void* heap, uint32_t* state);
void* FUN_141b0efd0(void* heap, size_t bytes, uint32_t alignment, bool aligned);

BSTScatterTable::BSTScatterTable(uint32_t count)
{
    uint32_t capacity;
    if (count != 0) {
        capacity = 1;
        uint32_t shifts = 31;
        while (capacity < count) {
            if (shifts-- == 0)
                break;
            capacity *= 2;
        }
    } else {
        capacity = 0;
    }

    this->capacity = capacity;
    this->freeCount = capacity;
    this->goodIndex = capacity;
    this->sentinel = DAT_1438a6de0;

    ScatterTableEntry* entries;
    if (count != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        entries = (ScatterTableEntry*)FUN_141b0efd0(DAT_1438cc980,
            (size_t)capacity * sizeof(ScatterTableEntry), 0, false);
    } else {
        entries = 0;
    }
    this->entries = entries;

    if (count != 0 && entries != 0) {
        uint32_t remaining = this->capacity;
        ScatterTableEntry* slot = entries;
        while (remaining--) {
            slot->next = 0;
            ++slot;
        }
    }
}
}   // namespace f4m_14252d080

// @f4 0x14252d270
namespace f4m_14252d270 {
struct NiPoint3
{
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
    float x, y, z;
};

struct BSNavmeshTriangle { char data[0x18]; };

struct BSNavmesh_14252d270
{
    char pad00[0x28];
    BSNavmeshTriangle* pTriangles;  // 0x28
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh_14252d270* pNavmesh;  // 0x00
    uint16_t usTriangle;            // 0x08
    char pad0a[6];

    const BSNavmeshTriangle* GetTriangle() const { return &pNavmesh->pTriangles[usTriangle]; }
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;              // 0x10
};

class EdgeFilterFunctor;

struct PathTriangleArePreferredFunctor_14252dd20
{
    bool FUN_14252dd20(const BSFastNavmeshTriHandle& arTri, const BSNavmeshTriangle* apTriangle);
};

struct PathSmootherCountPreferredPercentFunctor_14252d270
{
    PathSmootherCountPreferredPercentFunctor_14252d270(EdgeFilterFunctor& arBaseFunctor, const BSFastNavmeshTriLocation& arStartTri, PathTriangleArePreferredFunctor_14252dd20& arDetectionFunctor, float afPreferredCostFactor);

    EdgeFilterFunctor& rBaseFunctor;                        // 0x00
    PathTriangleArePreferredFunctor_14252dd20& rDetection;  // 0x08
    NiPoint3 LastLocation;                                  // 0x10
    uint32_t uiCount;                                       // 0x1c
    float fPreferredCostFactor;                             // 0x20
    bool bLastPreferred;                                    // 0x24
};

// src: PC_PDB_2019 0x14252d270
PathSmootherCountPreferredPercentFunctor_14252d270::PathSmootherCountPreferredPercentFunctor_14252d270(EdgeFilterFunctor& arBaseFunctor, const BSFastNavmeshTriLocation& arStartTri, PathTriangleArePreferredFunctor_14252dd20& arDetectionFunctor, float afPreferredCostFactor)
    : rBaseFunctor(arBaseFunctor), rDetection(arDetectionFunctor), LastLocation(arStartTri.Location), uiCount(0), fPreferredCostFactor(afPreferredCostFactor), bLastPreferred(false)
{
    const BSNavmeshTriangle* pTri = arStartTri.GetTriangle();
    if (pTri)
        bLastPreferred = rDetection.FUN_14252dd20(arStartTri, pTri);
    else
        bLastPreferred = false;
}
}   // namespace f4m_14252d270

// @f4 0x14252d370
namespace f4m_14252d370 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_14252dda0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_14252d370(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_14252dda0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14252d370

// @f4 0x14252d6b0
namespace f4m_14252d6b0 {
struct BSNavmeshVertex;
struct BSFastNavmeshEdgeLocation;
class BSPathingLockData;
enum EDGE_EXTRA_INFO_TYPE : int
{
    kUnknown1 = 1  // meaning unknown
};

template<> class BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSPathingLockData* pPtr;
};

// Layout from the PC PDB for the navmesh triangle.
struct BSNavmeshTriangle
{
    unsigned short Vertices[3];   // Vertex indices.
    unsigned short Triangles[3];  // Adjacent triangle indices.
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

// Field names follow BSPathingLocation (pNavMesh, usTriangle) in the PC PDB.
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
};

class EdgeFilterFunctor
{
public:
    bool operator()(const BSFastNavmeshEdgeLocation& arSource,
                    const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType);

    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spActorLockData;
    unsigned char ucTraversalFlags;
    bool IgnoreLocks;
};

namespace BSPathingLockDataUtils
{
    bool CanActorOpenClosedDoorsOnNavmeshTriangle(
        BSNavmesh& navmesh, unsigned short triangle,
        const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>& lockData,
        float& cost);
}

// src: PC_PDB_2019 0x14252d6b0
bool EdgeFilterFunctor::operator()(const BSFastNavmeshEdgeLocation& arSource,
                                   const BSFastNavmeshEdgeHandle& arDest,
                                   EDGE_EXTRA_INFO_TYPE aEdgeType)
{
    BSNavmesh* navmesh = arDest.pNavMesh;
    const BSNavmeshTriangle* triangle = navmesh
        ? &static_cast<const BSNavmeshTriangle*>(navmesh->Triangles.data)[arDest.usTriangle]
        : nullptr;
    bool allowed = false;  // Q14: Keep a common result for both outcomes of the triangle lookup.
    if (triangle)
    {
        const unsigned char triangleFlags = triangle->ucTraversalFlags;
        const unsigned char traversalFlags = ucTraversalFlags;

        const bool triangleBit2 = (triangleFlags >> 2) & 1;
        const bool triangleBit0 = triangleFlags & 1;
        const bool triangleBits2And4Clear = (triangleFlags & 0x14) == 0;
        const bool triangleBit4 = (triangleFlags >> 4) & 1;

        const bool traversalBit4Clear = !((traversalFlags >> 4) & 1);
        const bool traversalBit1Or3 = (traversalFlags & 2) || (traversalFlags & 8);
        const bool traversalBit0 = traversalFlags & 1;
        const bool traversalBit3 = (traversalFlags >> 3) & 1;

        float fcost;
        allowed = aEdgeType != kUnknown1
            && (traversalBit4Clear || !triangleBit0)
            && (traversalBit1Or3 || !triangleBit2)
            && (traversalBit0 || !triangleBits2And4Clear)
            && (traversalBit3 || !triangleBit4)
            && (!(triangleFlags & 8)
                || BSPathingLockDataUtils::CanActorOpenClosedDoorsOnNavmeshTriangle(
                    *navmesh, arDest.usTriangle, spActorLockData, fcost)
                || IgnoreLocks);
    }
    return allowed;
}
}   // namespace f4m_14252d6b0

// @f4 0x14252d7d0
namespace f4m_14252d7d0 {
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

void* FUN_14252d7d0(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14252d7d0

// @f4 0x14252d820
namespace f4m_14252d820 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_14302df80[];
extern unsigned char DAT_1430322b8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_14252d820(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_1430322b8;
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value->vf0(1);
        }
    }
    apArg1->m0 = DAT_14302df80;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14252d820

// @f4 0x14252d8a0
namespace f4m_14252d8a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x2f];
    Object2* m48; // +0x48
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_14302df80[];
extern unsigned char DAT_1430322d0[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_14252d370(void*);

void* FUN_14252d8a0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_1430322d0;
    if (apArg1->m48 != 0)
    {
        Object2* value = apArg1->m48;
        if (_InterlockedDecrement((long*)&apArg1->m48->m8) == 0)
        {
            value->vf0(1);
        }
    }
    FUN_14252d370(&apArg1->m18);
    apArg1->m0 = DAT_14302df80;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14252d8a0

// @f4 0x14252d930
namespace f4m_14252d930 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14252d930(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14252d930

// @f4 0x14252d9a0
namespace f4m_14252d9a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14252d9a0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14252d9a0

// @f4 0x14252da00
namespace f4m_14252da00 {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

struct LookupTable
{
    uint32_t freeCount;
    uint32_t capacity;
    Entry* entries;
    const Entry* chainEnd;

    Entry* FUN_14252da00(Entry* buckets, uint32_t hash, const void* const& key) const;
};

Entry* LookupTable::FUN_14252da00(Entry* buckets, uint32_t hash, const void* const& key) const
{
    Entry* found = 0;
    if (buckets)
    {
        const size_t index = size_t(capacity - 1) & size_t(hash);
        Entry* entry = buckets + index;
        if (entry && entry->next)
        {
            const void* searchKey = key;
            do
            {
                if (entry->key == searchKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
    }
    return found;
}
}   // namespace f4m_14252da00

// @f4 0x14252da60
namespace f4m_14252da60 {
extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool FUN_14252da60(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_14252da60

// @f4 0x14252db00
namespace f4m_14252db00 {
// BSTScatterTableEntry<BSNavmeshTriangle*, uint>: one slot of the hash table.
struct BSNavmeshTriangleUintEntry {
    void* key;
    uint32_t value;
    BSNavmeshTriangleUintEntry* next;
};

// BSTScatterTableKernel for keys BSNavmeshTriangle* and values uint: the counts of a hash table.
struct BSNavmeshTriangleUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSNavmeshTriangleUintEntry* GetNewEntry(BSNavmeshTriangleUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSNavmeshTriangleUintEntry* BSNavmeshTriangleUintEntryKernel::GetNewEntry(BSNavmeshTriangleUintEntry* entries)
{
    BSNavmeshTriangleUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14252db00

// @f4 0x14252dc80
namespace f4m_14252dc80 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_14252dc80(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_14252dc80

// @f4 0x14252dd20
namespace f4m_14252dd20 {
struct BSNavmeshTriangle;
class BSNavmesh;

// src: PC_PDB_2019 (the scatter table templates behind BSTHashMap)
template <class K, class V>
struct BSTScatterTableDefaultKVStorage;

template <class K, class V, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class K>
struct BSTScatterTableDefaultHashPolicy;

template <class Entry>
struct BSTScatterTableHeapAllocator;

template <class K, class V, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V mapped_type;
};

template <class Traits>
class BSTScatterTableBase
{
protected:
    bool GetAtImpl(const typename Traits::key_type& arKey, typename Traits::mapped_type& arValue) const;
};

// src: PC_PDB_2019 (BSTHashMap over the default scatter table)
template <class K, class V>
class BSTHashMap : public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
public:
    bool GetAt(const K& arKey, V& arValue) const { return this->GetAtImpl(arKey, arValue); }

    char cData[0x30];
};

// src: PC_PDB_2019 (BSFastNavmeshTriHandle, 16 bytes: a navmesh and a triangle in it)
struct BSFastNavmeshTriHandle
{
    bool operator==(const BSFastNavmeshTriHandle& arOther) const { return pNavMesh == arOther.pNavMesh && usTriangle == arOther.usTriangle; }

    BSNavmesh* pNavMesh;   // 0x00
    unsigned short usTriangle;       // 0x08
};

// src: PC_PDB_2019 (a path node: its triangle first, 32 bytes)
struct PathTriangleNode
{
    BSFastNavmeshTriHandle kTriangle;   // 0x00
    char cData10[0x10];
};

// src: PC_PDB_2019 (the path: its nodes at 0x08)
struct PathTriangles
{
    char cData00[0x8];
    PathTriangleNode* pNodes;   // 0x08
    char cData10[0x8];
    unsigned int uiNodeCount;   // 0x18
};

// src: PC_PDB_2019 (the preferred triangles: a map at 0x08 from triangle to path index)
struct PreferredTriangles
{
    char cData00[0x8];
    BSTHashMap<const BSNavmeshTriangle*, unsigned int> kIndexMap;   // 0x08
};

namespace
{
    // Prefers the triangles of a path, following it one triangle at a time.
    // src: PC_PDB_2019 (PathTriangleArePreferredFunctor; member names assumed)
    class PathTriangleArePreferredFunctor
    {
    public:
        bool IsPreferred(const BSFastNavmeshTriHandle& arTriHandle, const BSNavmeshTriangle& arTriangle);

        const PreferredTriangles* pPreferred;   // 0x00
        const PathTriangles* pPath;             // 0x08
        unsigned int uiIndex;                   // 0x10 (0xffffffff: not on the path)
    };

    // Whether the triangle is preferred: the next one on the path when following it, otherwise any triangle of the path.
    // src: PC_PDB_2019 0x14252dd20
    bool PathTriangleArePreferredFunctor::IsPreferred(const BSFastNavmeshTriHandle& arTriHandle, const BSNavmeshTriangle& arTriangle)
    {
        unsigned int& ruiIndex = uiIndex;
        unsigned int uiCurrent = ruiIndex;
        if (uiCurrent != 0xffffffff)
        {
            bool bPreferred;
            if (uiCurrent < pPath->uiNodeCount - 1 && arTriHandle == pPath->pNodes[uiCurrent + 1].kTriangle)
            {
                ++uiCurrent;
                bPreferred = true;
            }
            else
            {
                bPreferred = false;
                uiCurrent = 0xffffffff;
            }
            ruiIndex = uiCurrent;
            return bPreferred;
        }
        return pPreferred->kIndexMap.GetAt(&arTriangle, ruiIndex);
    }
}
}   // namespace f4m_14252dd20

// @f4 0x14252dda0
namespace f4m_14252dda0 {
// Does nothing (an empty override or callback).
void FUN_14252dda0()
{
}
}   // namespace f4m_14252dda0

// @f4 0x14252ddb0
namespace f4m_14252ddb0 {
void* FUN_14252ddb0(void* value)
{
    return value;
}
}   // namespace f4m_14252ddb0

// @f4 0x14252ddc0
namespace f4m_14252ddc0 {
void* FUN_14252ddc0(void* value)
{
    return value;
}
}   // namespace f4m_14252ddc0

// @f4 0x14252ddd0
namespace f4m_14252ddd0 {
extern char DAT_1438a6de0;

char *FUN_14252ddd0() { return &DAT_1438a6de0; }
}   // namespace f4m_14252ddd0

// @f4 0x14252dde0
namespace f4m_14252dde0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14252dde0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14252dde0

// @f4 0x14252ddf0
namespace f4m_14252ddf0 {
struct Object
{
    void *field00;
    void *value;
};

void **FUN_14252ddf0(Object *object)
{
    return &object->value;
}
}   // namespace f4m_14252ddf0

// @f4 0x14252de00
namespace f4m_14252de00 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_14252df50(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_14252de00(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_14252df50(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_14252de00

// @f4 0x14252df50
namespace f4m_14252df50 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_14252db00(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14252df50(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_14252db00(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14252df50
