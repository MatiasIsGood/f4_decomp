// src/f4staging/f4blk_1424a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1424ae400
namespace f4m_1424ae400 {
// src: PC_PDB_2019 0x1424ae400

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t adjacent[3];
    uint32_t pad0c;
    uint32_t flags;
    uint32_t pad14;

    bool IsDisabled() const {
        return ((flags >> 5) & 1) != 0;
    }
};

class BSNavmesh {
public:
    void ClearDisabledTriangleLinks();

    uint8_t pad00[0x28];
    BSTArrayHeapAllocator triangleAlloc;
    BSTArrayBase triangleBase;
};

void BSNavmesh::ClearDisabledTriangleLinks() {
    const int count = static_cast<uint16_t>(triangleBase.size);
    for (uint16_t i = 0; i < count; ++i) {
        BSNavmeshTriangle* triangles = static_cast<BSNavmeshTriangle*>(triangleAlloc.data);
        BSNavmeshTriangle& tri = triangles[i];
        if (!tri.IsDisabled()) {
            for (int edge = 0; edge < 3; ++edge) {
                if ((tri.flags & (1 << edge)) == 0) {
                    const uint16_t adj = tri.adjacent[edge];
                    if (adj != 0xFFFF) {
                        BSNavmeshTriangle* tris = static_cast<BSNavmeshTriangle*>(triangleAlloc.data);
                        if (tris[adj].IsDisabled()) {
                            tri.flags &= ~(1 << edge);
                            tri.adjacent[edge] = 0xFFFF;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1424ae400

// @f4 0x1424ae4d0
namespace f4m_1424ae4d0 {
struct BSNavmeshTriangle {
    unsigned short vertices[3], triangles[3];
    float height;
    unsigned triangleFlags;
    signed char traversalFlags;

    bool disabled() const { return ((triangleFlags >> 5) & 1) != 0; }
    bool hasExternalEdge(unsigned edge) const { return (triangleFlags & (1u << edge)) != 0; }
    void setNeighbor(unsigned edge, unsigned short triangle) {
        triangleFlags &= ~(1u << edge);
        triangles[edge] = triangle;
    }
};

template <class T>
struct NavArray : BSTArrayHeapAllocator, BSTArrayBase {
    T& operator[](unsigned index) { return static_cast<T*>(data)[index]; }
};

struct NavVertex { float x, y, z; };
struct BSNavmesh {
    void* vtable;
    unsigned long long meshState;
    NavArray<NavVertex> vertices;
    NavArray<BSNavmeshTriangle> triangles;
};

// src: reasoned from reciprocal triangle-edge updates in BSNavmesh.
void LinkMissingTriangleNeighbors(BSNavmesh* mesh) {
    const unsigned short count = static_cast<unsigned short>(mesh->triangles.size);
    for (unsigned short index = 0; index < count; ++index) {
        BSNavmeshTriangle& triangle = mesh->triangles[index];
        if (triangle.disabled())
            continue;
        for (unsigned edge = 0; edge < 3; ++edge) {
            if (triangle.hasExternalEdge(edge) || triangle.triangles[edge] != 0xffff)
                continue;
            unsigned short start = triangle.vertices[edge];
            unsigned short end = triangle.vertices[(edge + 1) % 3];
            bool found = false;
            for (unsigned short neighbor = index + 1; neighbor < count && !found; ++neighbor) {
                BSNavmeshTriangle& other = mesh->triangles[neighbor];
                if (other.disabled())
                    continue;
                for (unsigned side = 0; side < 3 && !found; ++side) {
                    if (other.hasExternalEdge(side) ||
                        (other.triangles[side] != 0xffff && other.triangles[side] != index))
                        continue;
                    unsigned short first = other.vertices[side];
                    unsigned short second = other.vertices[(side + 1) % 3];
                    if ((start == first && end == second) || (end == first && start == second)) {
                        triangle.setNeighbor(edge, neighbor);
                        other.setNeighbor(side, index);
                        found = true;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1424ae4d0

// @f4 0x1424ae6f0
namespace f4m_1424ae6f0 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& item)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(this->data)[index]) T(item);
        }
        return index;
    }
};

class BSNavmeshCoverEdge
{
public:
    uint16_t vertex[2];
    uint32_t data;
};

class BSNavmesh
{
public:
    unsigned short AddCoverEdge(const BSNavmeshCoverEdge& edge);

    char pad000[0x88];
    BSTArray<BSNavmeshCoverEdge> coverEdges;  // 88
};

// src: PC_PDB_2019 0x1424ae6f0
unsigned short BSNavmesh::AddCoverEdge(const BSNavmeshCoverEdge& edge)
{
    return (unsigned short)coverEdges.Add(edge);
}
}   // namespace f4m_1424ae6f0

// @f4 0x1424ae760
namespace f4m_1424ae760 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    void* __restrict m28;
    uint8_t pad30[0x78];
    unsigned char ma8;
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10;
};

struct Object3
{
    uint8_t pad0[0x20];
    void* __restrict m20;
};

extern uint32_t DAT_14302e520[];
unsigned char FUN_1407447f0(Object3*, void*, int, void*, void*, void*);
void FUN_140747b60(Object3*);
void FUN_141b107a0(void*, int, int);

struct StackPair1_1424ae760
{
    unsigned short usedgeKey;
    int tmp;
};

void FUN_1424ae760(Object* __restrict apArg1, unsigned short ausTriIndex, int aiEdgeIndex, unsigned short ausCoverEdgeIndex)
{
    StackPair1_1424ae760 pair1;
    uint32_t crc;
    unsigned short oldVal;
    if (ausTriIndex < 0x4000)
    {
        pair1.usedgeKey = ausTriIndex;
        unsigned int index;
        pair1.usedgeKey <<= 2;
        index = ausTriIndex;
        Object2* __restrict triangle = (Object2*)((((bool*)apArg1->m28)) + ((unsigned __int64)index * 3) * 8);
        (&triangle->m10)[0] = ((&triangle->m10)[0]) | DAT_14302e520[(unsigned __int64)(__int64)aiEdgeIndex];
        pair1.usedgeKey |= (unsigned short)aiEdgeIndex;
        Object3* __restrict map;
        map = (Object3*)&apArg1->ma8;
        void* entry = (&map->m20)[0];
        FUN_141b107a0(&pair1.tmp, pair1.usedgeKey, 0);
        crc = pair1.tmp;
        if (FUN_1407447f0(map, entry, crc, &pair1.usedgeKey, &ausCoverEdgeIndex, &oldVal) != 0)
            return;
        do
        {
            FUN_140747b60(map);
            entry = (&map->m20)[0];
        } while (0 == FUN_1407447f0(map, entry, crc, &pair1.usedgeKey, &ausCoverEdgeIndex, &oldVal));
    }
}
}   // namespace f4m_1424ae760

// @f4 0x1424ae840
namespace f4m_1424ae840 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern const unsigned int DAT_14302e520[3];

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index) { return static_cast<T*>(data)[index]; }
};

struct BSNavmeshVertex;
struct BSNavmeshEdgeExtraInfo;
struct BSNavmeshTriangleDoorPortal;
struct BSNavmeshClosedDoorInfo;
class BSNavmeshCoverEdge;

struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short edges[3];
    float height;
    unsigned int edgeFlags;
    unsigned char flags;
};

class BSTDefaultScatterTable;

template <class Key, class Value, class ScatterTable>
class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    unsigned char mapAndKernelPrefix[0x0c];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* sentinel;
    unsigned char allocatorState[8];
    Entry* entries;
};

class BSNavmesh {
public:
    void RemoveCoverFromEdge(unsigned short triangleIndex, int edgeIndex);

private:
    unsigned char referenceObjectPrefix[0x10];
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
    BSTArray<BSNavmeshTriangleDoorPortal> DoorPortals;
    BSTArray<BSNavmeshClosedDoorInfo> ClosedDoors;
    BSTArray<BSNavmeshCoverEdge> CoverArray;
    BSTHashMap<unsigned short, unsigned short, BSTDefaultScatterTable> CoverMap;
};

// src: PC_PDB_2019 0x1424ae840
void BSNavmesh::RemoveCoverFromEdge(unsigned short triangleIndex, int edgeIndex)
{
    BSNavmeshTriangle& triangle = Triangles[triangleIndex];
    const unsigned int mask = DAT_14302e520[edgeIndex];
    if (triangle.edgeFlags & mask) {
        triangle.edgeFlags &= ~mask;
        const unsigned short key = static_cast<unsigned short>((triangleIndex << 2) | edgeIndex);
        typedef BSTHashMap<unsigned short, unsigned short, BSTDefaultScatterTable>::Entry Entry;
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        if (!CoverMap.entries)
            return;
        Entry* entry = &CoverMap.entries[(CoverMap.capacity - 1) & hash];
        if (!entry->next)
            return;
        Entry* previous = nullptr;
        do {
            if (entry->key == key) {
                Entry* next = entry->next;
                if (next == CoverMap.sentinel) {
                    if (previous)
                        previous->next = CoverMap.sentinel;
                    entry->next = nullptr;
                } else {
                    entry->next = nullptr;
                    memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                    next->next = nullptr;
                }
                ++CoverMap.freeCount;
                return;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != CoverMap.sentinel);
    }
}
}   // namespace f4m_1424ae840

// @f4 0x1424ae960
namespace f4m_1424ae960 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern "C" const uint32_t DAT_14302e520[3]; // Cover flag for each triangle edge.

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t adjacentTriangles[3];
    float height;
    uint32_t edgeFlags;
    uint8_t flags;
};

struct BSIntrusiveRefCounted {
    long refCount;
};

class BSNavmesh {
    struct CoverIndexTable {
        struct Entry {
            uint16_t edge;
            uint16_t coverIndex;
            Entry* next;
        };

        void Remove(const uint16_t& edge)
        {
            uint32_t hash;
            BSCRC32::GenerateCRC(hash, edge, 0);
            if (!entries)
                return;

            Entry* entry = entries + ((capacity - 1) & static_cast<uint64_t>(hash));
            if (!entry->next)
                return;

            Entry* previous = 0;
            do {
                if (entry->edge == edge) {
                    Entry* next = entry->next;
                    if (next == terminator) {
                        if (previous)
                            previous->next = terminator;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                        next->next = 0;
                    }
                    ++freeCount;
                    return;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != terminator);
        }

        unsigned char tableState[0xc];
        uint32_t capacity;
        uint32_t freeCount;
        uint32_t lastFree;
        Entry* terminator;
        uint64_t allocator;
        Entry* entries;
    };

public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const = 0;
    void RemoveCoverFromTriangle(uint16_t triangleIndex);

private:
    BSIntrusiveRefCounted refCount;
    BSTArrayHeapAllocator vertices;
    BSTArrayBase vertexCount;
    BSNavmeshTriangle* triangles;
    uint64_t navigationData[(0xa0 - 0x30) / sizeof(uint64_t)];
    CoverIndexTable coverIndices;
};

// src: PC_PDB_2019 0x1424ae960
void BSNavmesh::RemoveCoverFromTriangle(uint16_t triangleIndex)
{
    for (unsigned int edge = 0; edge < 3; ++edge) {
        BSNavmeshTriangle& triangle = triangles[triangleIndex];
        const uint32_t mask = DAT_14302e520[static_cast<int>(edge)];
        if (triangle.edgeFlags & mask) {
            const uint16_t edgeKey = static_cast<uint16_t>((triangleIndex << 2) | edge);
            triangle.edgeFlags &= ~mask;
            coverIndices.Remove(edgeKey);
        }
    }
}
}   // namespace f4m_1424ae960

// @f4 0x1424aea90
namespace f4m_1424aea90 {
struct RemapEntry
{
    uint16_t key;
    uint16_t index;
    RemapEntry* next;
};

struct RemapTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    RemapEntry* chainEnd;
    void* allocator;
    RemapEntry* entries;

    RemapEntry* Find(uint32_t hash, uint16_t key) const
    {
        RemapEntry* buckets = entries;
        RemapEntry* found = 0;
        if (!buckets)
            return 0;
        RemapEntry* entry = buckets + (size_t(capacity - 1) & hash);
        if (!entry || !entry->next)
            return 0;
        do
        {
            if (entry->key == key)
            {
                found = entry;
                break;
            }
            entry = entry->next;
        }
        while (entry && entry != chainEnd);
        return found;
    }
};

struct RemapOwner
{
    RemapTable& GetRemapTable()
    {
        return *reinterpret_cast<RemapTable*>(reinterpret_cast<uint8_t*>(this) + 0xa8);
    }
};

void FUN_141b107a0(uint32_t* hash, uint16_t key, uint32_t seed);

uint16_t FUN_1424aea90(RemapOwner* owner, uint16_t index, uint16_t kind)
{
    const uint16_t key = (index << 2) | kind;
    uint16_t result = UINT16_MAX;
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    RemapEntry* entry = owner->GetRemapTable().Find(hash, key);
    if (entry)
        result = entry->index;
    return result;
}
}   // namespace f4m_1424aea90

// @f4 0x1424aeb40
namespace f4m_1424aeb40 {
// src: PC_PDB_2019 0x1424aeb40

extern "C" const unsigned int DAT_1438a55d8;   // cover edge: first vertex unused
extern "C" const unsigned int DAT_1438a55e8;   // cover edge: second vertex unused

class BSNavmeshCoverEdge
{
public:
    unsigned short GetVertex0() const { return (uiFlags & DAT_1438a55d8) != 0 ? (unsigned short)-1 : usVertex[0]; }
    unsigned short GetVertex1() const { return (uiFlags & DAT_1438a55e8) != 0 ? (unsigned short)-1 : usVertex[1]; }

    unsigned short usVertex[2];
    unsigned int uiFlags;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    unsigned int GetSize() const { return size; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

class BSNavmesh
{
public:
    unsigned short GetCoverIndexForVertex(unsigned short ausVertexIndex) const;

    char pad000[0x88];
    BSTArray<BSNavmeshCoverEdge> CoverArray;   // +0x88
};

unsigned short BSNavmesh::GetCoverIndexForVertex(unsigned short ausVertexIndex) const
{
    unsigned short usResult = 0xFFFF;
    for (unsigned short i = 0; i < CoverArray.GetSize(); ++i) {
        const BSNavmeshCoverEdge& rEdge = CoverArray[i];
        if (rEdge.GetVertex0() == ausVertexIndex || rEdge.GetVertex1() == ausVertexIndex) {
            usResult = i;
            break;
        }
    }
    return usResult;
}
}   // namespace f4m_1424aeb40

// @f4 0x1424aebf0
namespace f4m_1424aebf0 {
struct EventArg;
struct EventData;
struct EventDispatcher;

// State handed to the per-listener visit: the request and where to record a hit.
struct DispatchVisitor
{
    const uint16_t* eventId;
    EventArg* argument;      // 0x08
    EventData* data;         // 0x10
    EventDispatcher* owner;  // 0x18
    bool* handled;           // 0x20
};

// Dispatcher with its listeners at 0xa8.
struct EventDispatcher
{
    uint8_t headerData[0xa8];
    uint8_t listeners[0x30];  // 0xa8

    bool FUN_1424aebf0(uint16_t eventId, EventArg* argument, EventData* data);
};

void FUN_1424baa70(void* listeners, DispatchVisitor* visitor);

// Offers the event to every listener; true when one handled it.
bool EventDispatcher::FUN_1424aebf0(uint16_t eventId, EventArg* argument, EventData* data)
{
    bool handled = false;
    DispatchVisitor visitor = { &eventId, argument, data, this, &handled };
    FUN_1424baa70(listeners, &visitor);
    return handled;
}
}   // namespace f4m_1424aebf0

// @f4 0x1424aec40
namespace f4m_1424aec40 {
uint32_t FUN_1424aec40(const void* self)
{
    return *reinterpret_cast<const uint16_t*>(static_cast<const unsigned char*>(self) + 0x98);
}
}   // namespace f4m_1424aec40

// @f4 0x1424aec50
namespace f4m_1424aec50 {
struct FUN_1424aec50_Entry
{
    uint64_t data;
};

// Reasoned: the entry at a 16-bit index (entries at 0x88).
struct FUN_1424aec50_Table
{
    FUN_1424aec50_Entry* FUN_1424aec50(uint16_t index);

    uint8_t              unk00[0x88];
    FUN_1424aec50_Entry* entries; // 0x88
};

FUN_1424aec50_Entry* FUN_1424aec50_Table::FUN_1424aec50(uint16_t index)
{
    return &entries[index];
}
}   // namespace f4m_1424aec50

// @f4 0x1424aec70
namespace f4m_1424aec70 {
struct Holder_1424aec70
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    void** unk100;
    uint32_t unk108;
    uint32_t unk10c;
    uint32_t unk110;
};

struct Inner_1424aec70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

bool FUN_1424aec70(Holder_1424aec70* holder, uint16_t value)
{
    bool result = false;
    if (holder->unk110 != 0)
    {
        Inner_1424aec70* inner = (Inner_1424aec70*)*holder->unk100;
        if ((int)inner->unk30 <= (int)value)
            result = true;
    }
    return result;
}
}   // namespace f4m_1424aec70

// @f4 0x1424aecb0
namespace f4m_1424aecb0 {
bool FUN_1424aecb0(void *object, uint16_t element, uint32_t index,
                   uint16_t *first, uint16_t *second) {
  char *base = *reinterpret_cast<char **>(static_cast<char *>(object) + 0x28);
  uint64_t offset = static_cast<uint64_t>(element) * 0x18;
  uint16_t *entry = reinterpret_cast<uint16_t *>(base + offset);
  if (entry) {
    *first = entry[index];
    uint32_t next = (static_cast<int32_t>(index) + 1) % 3;
    *second = entry[next];
  }
  return entry != nullptr;
}
}   // namespace f4m_1424aecb0

// @f4 0x1424aed10
namespace f4m_1424aed10 {
struct TableHolder
{
    uint8_t unknown000[0x28];
    uint16_t* table;
};

uint16_t* FUN_1424aed10(TableHolder* holder, uint16_t* output, uint16_t first, uint32_t count)
{
    uint64_t base = (uint64_t)first * 12;
    uint16_t* table = holder->table;
    int32_t next = (int32_t)count + 1;
    output[0] = table[base + count];
    output[1] = table[base + (uint32_t)(next % 3)];
    return output;
}
}   // namespace f4m_1424aed10

// @f4 0x1424aed70
namespace f4m_1424aed70 {
// src: reasoned from the heap-backed array layout
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
};

// src: PC_PDB_2019 0x1424aed70 (mesh type names and member layout)
struct BSNavmeshVertex {
    float x;
    float y;
    float z;
};

struct BSNavmeshTriangle {
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
};

struct BSNavmeshEdgeVertices {
    BSNavmeshVertex* Vertices[2];
};

class BSIntrusiveRefCounted {
    unsigned int refCount;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    BSNavmeshEdgeVertices GetEdgeVertices(unsigned short ausTriIndex, int aiEdgeIndex);

private:
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
};

// src: PC_PDB_2019 0x1424aed70
BSNavmeshEdgeVertices BSNavmesh::GetEdgeVertices(unsigned short ausTriIndex, int aiEdgeIndex) {
    const unsigned short vertexIndices[2] = {
        Triangles.GetData()[ausTriIndex].Vertices[static_cast<unsigned int>(aiEdgeIndex)],
        Triangles.GetData()[ausTriIndex].Vertices[static_cast<unsigned int>((aiEdgeIndex + 1) % 3)],
    };
    BSNavmeshEdgeVertices edgeVertices;
    edgeVertices.Vertices[0] = &Vertices.GetData()[vertexIndices[0]];
    edgeVertices.Vertices[1] = &Vertices.GetData()[vertexIndices[1]];
    return edgeVertices;
}
}   // namespace f4m_1424aed70

// @f4 0x1424aedf0
namespace f4m_1424aedf0 {
struct BSNavmeshVertex
{
    NiPoint3 location;
};

struct BSNavmeshTriangle
{
    uint16_t vertices[3];
    uint16_t neighbors[3];
    float height;
    uint32_t flags;
    uint8_t traversalFlags;

    inline uint16_t GetVertex(uint32_t auiIndex) const
    {
        return vertices[auiIndex];
    }
};

class BSIntrusiveRefCounted
{
    uint32_t uiRefCount;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    inline const T& operator[](uint32_t auiIndex) const
    {
        return static_cast<const T*>(data)[auiIndex];
    }
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;

    bool GetEdgeVertices(unsigned short ausTriIndex, int aiEdgeIndex, NiPoint3* apRetVert1, NiPoint3* apRetVert2);
};

// src: PC_PDB_2019 0x1424aedf0
bool BSNavmesh::GetEdgeVertices(unsigned short ausTriIndex, int aiEdgeIndex, NiPoint3* apRetVert1, NiPoint3* apRetVert2)
{
    uint16_t usVert2 = Triangles[ausTriIndex].GetVertex((aiEdgeIndex + 1) % 3);
    const BSNavmeshVertex* pVerts = static_cast<const BSNavmeshVertex*>(Vertices.data);
    uint16_t usVert1 = Triangles[ausTriIndex].GetVertex(aiEdgeIndex);
    apRetVert1->x = pVerts[usVert1].location.x;
    apRetVert1->y = pVerts[usVert1].location.y;
    apRetVert1->z = pVerts[usVert1].location.z;
    apRetVert2->x = pVerts[usVert2].location.x;
    apRetVert2->y = pVerts[usVert2].location.y;
    apRetVert2->z = pVerts[usVert2].location.z;
    return true;
}
}   // namespace f4m_1424aedf0

// @f4 0x1424aee90
namespace f4m_1424aee90 {
struct Vertex
{
    float x;
    float y;
    float z;
};

// A triangle: three vertex indices plus per-triangle data.
struct Triangle
{
    uint16_t vertices[3];
    uint8_t data[0x12];
};

struct TriangleMesh
{
    uint8_t pad00[0x10];
    Vertex* vertices;     // 0x10
    uint8_t pad18[0x10];
    Triangle* triangles;  // 0x28

    void FUN_1424aee90(uint16_t triangle, Vertex** first, Vertex** second, Vertex** third);
};

// Returns the three corner vertices of a triangle.
void TriangleMesh::FUN_1424aee90(uint16_t triangle, Vertex** first, Vertex** second, Vertex** third)
{
    Triangle* tri = &triangles[triangle];
    *first = &vertices[tri->vertices[0]];
    *second = &vertices[tri->vertices[1]];
    *third = &vertices[tri->vertices[2]];
}
}   // namespace f4m_1424aee90

// @f4 0x1424aeef0
namespace f4m_1424aeef0 {
struct Cls_1424aeef0 {
    uint8_t unk00[0x10];
    uint8_t* table10;
    uint8_t unk18[0x10];
    uint8_t* table28;
};

extern "C" void FUN_1424aeef0(Cls_1424aeef0* self, uint16_t index, void** out0, void** out1, void** out2)
{
    uint8_t* entry = self->table28 + static_cast<uint64_t>(index) * 24;
    uint16_t a = *reinterpret_cast<uint16_t*>(entry);
    *out0 = self->table10 + static_cast<uint64_t>(a) * 12;
    uint16_t b = *reinterpret_cast<uint16_t*>(entry + 2);
    *out1 = self->table10 + static_cast<uint64_t>(b) * 12;
    uint16_t c = *reinterpret_cast<uint16_t*>(entry + 4);
    *out2 = self->table10 + static_cast<uint64_t>(c) * 12;
}
}   // namespace f4m_1424aeef0

// @f4 0x1424aef50
namespace f4m_1424aef50 {
class BSIntrusiveRefCounted
{
public:
	volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
	template <class T>
	static void Release(T* apObject)
	{
		if (_InterlockedDecrement(&apObject->uiRefCount) == 0)
		{
			delete apObject;
		}
	}
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer& operator=(T* const& apObject)
	{
		T* oldObject = apObject;
		if (apObject)
		{
			RefManager::Acquire(apObject);
		}
		if (pObject != apObject)
		{
			oldObject = pObject;
			pObject = apObject;
		}
		if (oldObject)
		{
			RefManager::Release(oldObject);
		}
		return *this;
	}

	T* pObject;
};

class BSNavmesh
{
public:
	virtual ~BSNavmesh();

	bool GetMatchingEdge(unsigned short ausTriangleIndex, int aiEdgeIndex, BSNavmesh*& arpOtherNavmesh, unsigned short& arOtherTriangleIndex, int& arOtherEdgeIndex);
	bool GetMatchingTri(unsigned short ausTriangleIndex, int aiEdgeIndex, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aspReturnNavMesh, unsigned short& arOtherTriangleIndex);

	volatile long uiRefCount;
};

// src: PC_PDB_2019 0x1424aef50
bool BSNavmesh::GetMatchingTri(unsigned short ausTriangleIndex, int aiEdgeIndex, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aspReturnNavMesh, unsigned short& arOtherTriangleIndex)
{
	BSNavmesh* otherNavmesh = 0;
	int otherEdgeIndex;
	const bool found = GetMatchingEdge(ausTriangleIndex, aiEdgeIndex, otherNavmesh, arOtherTriangleIndex, otherEdgeIndex);
	if (found)
	{
		aspReturnNavMesh = otherNavmesh;
	}
	return found;
}
}   // namespace f4m_1424aef50

// @f4 0x1424aefe0
namespace f4m_1424aefe0 {
bool FUN_1424af190(void* a, void* b, void* c, void** result, void* e, uint8_t* extra);

bool FUN_1424aefe0(void* a, void* b, void* c, void** out, void* e)
{
    void* result = 0;
    uint8_t extra;
    bool ok = FUN_1424af190(a, b, c, &result, e, &extra);
    if (ok)
        *out = result;
    return ok;
}
}   // namespace f4m_1424aefe0
