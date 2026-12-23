// src/f4staging/f4blk_1428e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <string.h>
#include <new>

// @f4 0x1428ea240
namespace f4m_1428ea240 {
// Parent links of an index forest, stored as signed indices (-1 marks a root).
struct ParentLinkedSet {
    uint64_t field_0x00;
    uint64_t field_0x08;
    uint64_t field_0x10;
    uint64_t field_0x18;
    uint64_t field_0x20;
    uint64_t field_0x28;
    uint64_t field_0x30;
    int32_t* parents;
};

int FUN_1428ec770(ParentLinkedSet* object);
// Finds the root of the element's set, then points every element on the path directly at that root.
int FUN_1428ea240(ParentLinkedSet* object) {
    int index = FUN_1428ec770(object);
    int root = index;
    while (object->parents[root] != root && object->parents[root] != -1) {
        root = object->parents[root];
    }
    if (index != root) {
        int current = index;
        int next;
        do {
            next = object->parents[current];
            object->parents[current] = root;
            current = next;
        } while (next != root);
    }
    return root;
}
}   // namespace f4m_1428ea240

// @f4 0x1428ea2a0
namespace f4m_1428ea2a0 {
// Target: FUN_1428ea2a0 (174 bytes)
struct Entry1428 { unsigned v; unsigned pad; };
struct Aux1428 { unsigned tag : 2; unsigned count : 30; unsigned pad; };

class Tree1428ed5a0 {
public:
    char pad0[0x10];
    Entry1428* nodes;
    char pad18[0x10];
    Aux1428* aux;
    int CountFrom(int) const;
};

struct Node1428 { char pad[0x10]; int index; };

struct Iter1428 {
    Tree1428ed5a0* tree;
    Node1428* node;
    int pos;
};

void FUN_1428ea2a0(Iter1428* it)
{
    Node1428* n = it->node;
    if (!n) return;
    int idx = n->index;
    if (it->pos != idx + 1) return;
    Tree1428ed5a0* t = it->tree;
    int c = t->CountFrom(it->pos);
    Entry1428* e = &t->nodes[idx];
    unsigned v = e->v;
    if ((v & 3) == 1) {
        e->v = v & 0xf;
        it->tree->nodes[it->node->index].v |= c << 4;
        return;
    }
    if ((v & 3) == 0) {
        t->aux[(int)(v >> 2)].count = c;
    }
}
}   // namespace f4m_1428ea2a0

// @f4 0x1428ea360
namespace f4m_1428ea360 {
// Static helper at 0x1428ea3d0 (ProjectPointToGrid): keeping its internal-linkage definition
// in the same translation unit preserves intra-unit register analysis across the call.
static __int64* FUN_1428ea3d0(__int64* apOut, const float* apFaceRect, const float* apBounds, int aiAxisU, int aiAxisV);

// src: reasoned name (selects the two tangent axes of a box face and quantizes the 2D face rectangle onto the 16-bit grid)
__int64* ProjectFaceRectToGrid(__int64* apOut, const float* apFaceRect, const float* apBounds, int aiFace)
{
    int axis = (aiFace >> 1) & 3;
    FUN_1428ea3d0(apOut, apFaceRect, apBounds, (axis + 1) % 3, (axis + 2) % 3);
    return apOut;
}

static __int64* FUN_1428ea3d0(__int64* apOut, const float* apFaceRect, const float* apBounds, int aiAxisU, int aiAxisV)
{
    float extents[3];
    extents[0] = apBounds[3] - apBounds[0];
    extents[1] = apBounds[4] - apBounds[1];
    extents[2] = apBounds[5] - apBounds[2];

    int gridRect[4];
    gridRect[0] = static_cast<int>(((apFaceRect[0] - apBounds[aiAxisU]) / extents[aiAxisU]) * 65535.0f);
    gridRect[1] = static_cast<int>(((apFaceRect[1] - apBounds[aiAxisV]) / extents[aiAxisV]) * 65535.0f);
    gridRect[2] = static_cast<int>(((apFaceRect[2] - apBounds[aiAxisU]) / extents[aiAxisU]) * 65535.0f);
    gridRect[3] = static_cast<int>(((apFaceRect[3] - apBounds[aiAxisV]) / extents[aiAxisV]) * 65535.0f);
    apOut[0] = reinterpret_cast<const __int64*>(gridRect)[0];
    apOut[1] = reinterpret_cast<const __int64*>(gridRect)[1];
    return apOut;
}
}   // namespace f4m_1428ea360

// @f4 0x1428ea3d0
namespace f4m_1428ea3d0 {
extern const float DAT_142c4c1a0;

// Maps a point's coordinates into 16-bit integers over the selected bounds range.
// src: reasoned
__int64* ProjectPointToGrid(__int64* result, const float* point, const float* bounds, int axisX, int axisY)
{
    float span[3];
    span[0] = bounds[3] - bounds[0];
    span[1] = bounds[4] - bounds[1];
    span[2] = bounds[5] - bounds[2];

    float originX = bounds[axisX];
    float spanX = span[axisX];
    float firstCoord = point[0];

    __int64 high;
    reinterpret_cast<int*>(&high)[0] = (int)((point[2] - originX) / spanX * DAT_142c4c1a0);

    float originY = bounds[axisY];
    float spanY = span[axisY];
    reinterpret_cast<int*>(&high)[1] = (int)((point[3] - originY) / spanY * DAT_142c4c1a0);

    __int64 low;
    reinterpret_cast<int*>(&low)[0] = (int)((firstCoord - originX) / spanX * DAT_142c4c1a0);
    reinterpret_cast<int*>(&low)[1] = (int)((point[1] - originY) / spanY * DAT_142c4c1a0);

    result[0] = low;
    result[1] = high;
    return result;
}
}   // namespace f4m_1428ea3d0

// @f4 0x1428ea4c0
namespace f4m_1428ea4c0 {
// Runtime tome generation. Layouts are read from the offsets this
// function touches.
namespace Umbra
{
	class DataPtr
	{
	public:
		int offset; // +0x00
	};

	class AABB
	{
	public:
		float min[3]; // +0x00
		float max[3]; // +0x0c
	};

	class ImpTile
	{
	public:
		AABB bounds;	// +0x00
		int unknown18;	// +0x18
		int treeOffset; // +0x1c
		int cellOffset; // +0x20
		int unknown24;	// +0x24
		int unknown28;	// +0x28
		int packed2c;	// +0x2c
		int unknown30;	// +0x30
		int unknown34;	// +0x34
		int nodeOffset; // +0x38
	};

	class MemEntry
	{
	public:
		void* object;		   // +0x00
		unsigned char* cursor; // +0x08
		void* unknown10;	   // +0x10
	};

	class Section
	{
	public:
		int start;  // +0x00
		int cursor; // +0x04
	};

	class NestedBufferWriter
	{
	public:
		void* allocator0;	 // +0x00
		Section sections[16]; // +0x08
		int sectionIndex;	 // +0x88
		bool flag8c;		 // +0x8c
		bool ownsData;		 // +0x8d
		void* allocator;	 // +0x90
		MemEntry* entries;	 // +0x98
		int capacity;		 // +0xa0
		int count;			 // +0xa4
	};

	class RuntimeStructBuilder : public NestedBufferWriter
	{
	};

	class RuntimeTomeGenerator
	{
	public:
		unsigned char unknown000[0x120];
		const unsigned char* lut; // +0x120
		unsigned char unknown128[0x1b0 - 0x128];
		RuntimeStructBuilder builder; // +0x1b0
		unsigned char unknown258[0x268 - 0x258];
		int error; // +0x268

		ImpTile* generateEmptyTile(DataPtr& tileOffset, AABB& bounds, int unused);
	};
}

int FUN_1428e28f0(int nodeCount);
Umbra::ImpTile* FUN_1428e4730(Umbra::RuntimeStructBuilder* builder, Umbra::DataPtr& tileOffset);
bool FUN_1428f2dd0(Umbra::RuntimeStructBuilder* builder, unsigned __int64 size, unsigned __int64 blockSize);

// src: PDB 1.10.155
Umbra::ImpTile* Umbra::RuntimeTomeGenerator::generateEmptyTile(DataPtr& tileOffset, AABB& bounds, int unused)
{
	unsigned int lutSize = 4 * (FUN_1428e28f0(1) >> 2) + 4;
	unsigned __int64 lutByteCount = lutSize;
	RuntimeStructBuilder& builder = this->builder;
	if (!FUN_1428f2dd0(&builder, lutByteCount + 188, 0x10000))
	{
		error = 1;
		return 0;
	}
	ImpTile* tile = FUN_1428e4730(&builder, tileOffset);
	tile->bounds.min[0] = bounds.min[0];
	tile->bounds.min[1] = bounds.min[1];
	tile->bounds.min[2] = bounds.min[2];
	lutSize = (lutSize + 15) & 0xfffffff0;
	memcpy(tile->bounds.max, bounds.max, sizeof(bounds.max));
	tile->unknown34 = 1;
	tile->unknown30 = 0;
	tile->unknown18 = 33;
	MemEntry* entry = &builder.entries[builder.count - 1];
	unsigned char* writePtr = entry->cursor;
	memset(writePtr, 0, lutSize);
	entry->cursor += lutSize;
	tile->treeOffset = builder.sections[builder.sectionIndex].cursor - builder.sections[builder.sectionIndex].start;
	builder.sections[builder.sectionIndex].cursor += lutSize;
	memcpy(writePtr, lut, lutByteCount);

	entry = &builder.entries[builder.count - 1];
	writePtr = entry->cursor;
	memset(writePtr, 0, 16);
	entry->cursor += 16;
	tile->cellOffset = builder.sections[builder.sectionIndex].cursor - builder.sections[builder.sectionIndex].start;
	builder.sections[builder.sectionIndex].cursor += 16;
	*(unsigned int*)writePtr = 0;

	entry = &builder.entries[builder.count - 1];
	writePtr = entry->cursor;
	memset(writePtr, 0, 48);
	entry->cursor += 48;
	tile->nodeOffset = builder.sections[builder.sectionIndex].cursor - builder.sections[builder.sectionIndex].start;
	builder.sections[builder.sectionIndex].cursor += 48;
	*(unsigned __int64*)(writePtr + 8) = 0;
	*(unsigned __int64*)(writePtr + 16) = 0;
	*(unsigned __int64*)writePtr = 0;
	*(unsigned int*)(writePtr + 24) = 0;
	*(unsigned int*)(writePtr + 28) = 0xffff;
	*(unsigned int*)(writePtr + 32) = 0xffffffff;
	builder.sections[builder.sectionIndex - 1].cursor = builder.sections[builder.sectionIndex].cursor;
	unsigned int span = builder.sections[builder.sectionIndex].cursor - builder.sections[builder.sectionIndex].start;
	builder.sectionIndex = builder.sectionIndex - 1;
	tile->packed2c = (span << 8) | 3;
	this->builder.flag8c = false;
	return tile;
}
}   // namespace f4m_1428ea4c0

// @f4 0x1428ea720
namespace f4m_1428ea720 {
namespace Umbra {

typedef unsigned int Uint32;
typedef unsigned char Uint8;
typedef unsigned __int64 Uint64;

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* block);
};

}

Umbra::Allocator* FUN_1428e39d0(); // Q14: library default allocator accessor

namespace Umbra {

class OutOfMemoryException
{
};

template<class T>
inline const T& min2(const T& a, const T& b)
{
    return b <= a ? b : a;
}

template<class T>
inline const T& max2(const T& a, const T& b)
{
    return a >= b ? a : b;
}

// Q14: element copy used when an array grows
template<class T>
inline void copyArray(T* dst, const T* src, int count)
{
    for (int i = 0; i < count; i++)
        dst[i] = src[i];
}

// Q14: header that the array allocation keeps in front of the elements
struct ArrayHeader
{
    int count;
    int unk04;
    Uint32 unk08;
    Uint32 unk0c;
};

// Q14: stand-ins for the library's array delete; destroy the elements counted in the header, then free the block
template<class T>
inline void destroyArray(T* begin, T* end)
{
    for (T* it = begin; it != end; ++it)
        it->~T();
}

template<class T>
inline void deleteArray(T* arr, Allocator* a)
{
    if (!arr)
        return;
    ArrayHeader* header = (ArrayHeader*)arr - 1;
    destroyArray(arr, arr + header->count);
    a->deallocate(header);
}

class DataPtr
{
public:
    template<class T>
    T* getPtr(const void* base) const
    {
        if (!m_offset)
            return 0;
        return (T*)((const Uint8*)base + m_offset);
    }

    Uint32 m_offset;
};

// Q14: stand-in base that holds the allocator
class Base
{
public:
    Base(Allocator* a = 0) { setAllocator(a); }
    void setAllocator(Allocator* a)
    {
        m_allocator = a;
        if (!m_allocator)
            m_allocator = FUN_1428e39d0();
    }

    Allocator* m_allocator;
};

template<class T>
class Array : public Base
{
public:
    Array(Allocator* a = 0) : Base(a)
    {
        m_arr = 0;
        m_capacity = 0;
        m_size = 0;
    }
    ~Array()
    {
        clear();
    }
    void clear()
    {
        deleteArray(m_arr, m_allocator);
        m_arr = 0;
        m_capacity = 0;
        m_size = 0;
    }
    T* allocArray(int count)
    {
        ArrayHeader* header = (ArrayHeader*)m_allocator->allocate(count * sizeof(T) + sizeof(ArrayHeader), 0);
        if (!header)
            throw OutOfMemoryException();
        header->count = count;
        T* arr = (T*)(header + 1);
        for (T* p = arr; p < arr + count; p++)
            new (p) T;
        return arr;
    }
    // Q14: reallocation step; resize writes the same steps out itself, the old elements are only kept on request
    bool setCapacity(int capacity, int size, bool keep)
    {
        T* newArr = allocArray(capacity);
        m_capacity = capacity;
        if (!newArr)
            return false;
        if (m_arr)
        {
            if (keep && m_size)
                copyArray(newArr, m_arr, min2(size, m_size));
            if (m_arr)
                deleteArray(m_arr, m_allocator);
        }
        m_arr = newArr;
        return true;
    }
    bool reset(int size)
    {
        bool ok = size <= m_capacity || setCapacity(size, size, false);
        m_size = size;
        return ok;
    }
    bool resize(int size);
    bool pushBack(const T& value);

    int getSize() const { return m_size; }
    T* getPtr() { return m_arr; }
    const T* getPtr() const { return m_arr; }
    T& operator[](int i) { return m_arr[i]; }
    const T& operator[](int i) const { return m_arr[i]; }

    T* m_arr;
    int m_capacity;
    int m_size;
};

template<class K>
inline Uint32 getHashValue(const K& key)
{
    Uint32 h = (Uint32)key;
    Uint32 v = h >> 20;
    v += h + (h >> 10);
    v += h >> 5;
    return v;
}

template<class K, class V>
class Hash
{
public:
    struct Entry
    {
        int next;
        K key;
        V value;
    };

    struct Iterator
    {
        int bucket;
        int entry;
    };

    Hash(Allocator* a = 0)
    {
        m_allocator = a;
        if (!m_allocator)
            m_allocator = FUN_1428e39d0();
        m_hash = 0;
        m_entries = 0;
        m_freeList = -1;
        m_hashSize = 0;
        m_numKeys = 0;
    }
    ~Hash()
    {
        clear();
    }
    template<class T>
    void freeArray(T* arr)
    {
        deleteArray(arr, m_allocator);
    }
    void clear()
    {
        deleteArray(m_hash, m_allocator);
        deleteArray(m_entries, m_allocator);
        m_hash = 0;
        m_entries = 0;
        m_freeList = -1;
        m_hashSize = 0;
        m_numKeys = 0;
    }
    int getNumKeys() const { return m_numKeys; }

    int* getBucket(const K& key) const
    {
        if (!m_hashSize)
            return 0;
        return &m_hash[getHashValue(key) & (m_hashSize - 1)];
    }
    V* get(const K& key) const
    {
        int* bucket = getBucket(key);
        if (!bucket)
            return 0;
        int index = *bucket;
        while (index != -1)
        {
            if (m_entries[index].key == key)
                return &m_entries[index].value;
            index = m_entries[index].next;
        }
        return 0;
    }
    V* insert(const K& key, const V& value)
    {
        if (m_freeList == -1 && !rehash(0))
            return 0;
        int index = m_freeList;
        m_freeList = m_entries[index].next;
        Uint32 bucket = getHashValue(key) & (m_hashSize - 1);
        m_entries[index].key = key;
        m_entries[index].value = value;
        m_entries[index].next = m_hash[bucket];
        m_hash[bucket] = index;
        m_numKeys++;
        return &m_entries[index].value;
    }

    Iterator iterate() const
    {
        Iterator it;
        it.bucket = 0;
        it.entry = -1;
        if (m_hashSize)
        {
            it.entry = m_hash[0];
            if (it.entry == -1)
                advance(it);
        }
        return it;
    }
    void advance(Iterator& it) const
    {
        while (it.entry == -1 && it.bucket < m_hashSize)
        {
            it.bucket++;
            it.entry = it.bucket < m_hashSize ? m_hash[it.bucket] : -1;
        }
    }
    void next(Iterator& it) const
    {
        it.entry = m_entries[it.entry].next;
        advance(it);
    }
    bool isValid(const Iterator& it) const { return it.bucket < m_hashSize && it.entry != -1; }
    const K& getKey(const Iterator& it) const { return m_entries[it.entry].key; }
    const V& getValue(const Iterator& it) const { return m_entries[it.entry].value; }

private:
    bool rehash(size_t size);

    Allocator* m_allocator;
    int* m_hash;
    Entry* m_entries;
    int m_freeList;
    int m_hashSize;
    int m_numKeys;
};

// Q14: body of the library's array resize; same steps as its own copy, six stack-slot rows differ there
template<class T>
bool Array<T>::resize(int size)
{
    int newSize = size; // Q14: the size compared and copied is kept apart from the stored one
    if (newSize > m_capacity)
    {
        int capacity = max2(16, newSize * 2);
        T* newArr = allocArray(capacity);
        m_capacity = capacity;
        if (newArr)
        {
            if (m_arr)
            {
                if (m_size)
                    copyArray(newArr, m_arr, min2(newSize, m_size));
                if (m_arr)
                    deleteArray(m_arr, m_allocator);
            }
            m_arr = newArr;
        }
    }
    m_size = size;
    return true;
}

// Q14: stand-in body of the library's hash rehash (not verified at its own address)
template<class K, class V>
bool Hash<K, V>::rehash(size_t size)
{
    int newSize = (int)size;
    if (!newSize)
        newSize = m_hashSize ? m_hashSize * 2 : 16;
    ArrayHeader* hashHeader = (ArrayHeader*)m_allocator->allocate(newSize * sizeof(int) + sizeof(ArrayHeader), 0);
    if (!hashHeader)
        return false;
    ArrayHeader* entryHeader = (ArrayHeader*)m_allocator->allocate(newSize * sizeof(Entry) + sizeof(ArrayHeader), 0);
    if (!entryHeader)
    {
        m_allocator->deallocate(hashHeader);
        return false;
    }
    int* newHash = (int*)(hashHeader + 1);
    Entry* newEntries = (Entry*)(entryHeader + 1);
    for (int i = 0; i < newSize; i++)
        newHash[i] = -1;
    int count = 0;
    for (int b = 0; b < m_hashSize; b++)
    {
        for (int e = m_hash[b]; e != -1; e = m_entries[e].next)
        {
            int bucket = getHashValue(m_entries[e].key) & (newSize - 1);
            newEntries[count].key = m_entries[e].key;
            newEntries[count].value = m_entries[e].value;
            newEntries[count].next = newHash[bucket];
            newHash[bucket] = count;
            count++;
        }
    }
    m_freeList = -1;
    for (int i = newSize - 1; i >= count; i--)
    {
        newEntries[i].next = m_freeList;
        m_freeList = i;
    }
    if (m_hash)
        freeArray(m_hash);
    if (m_entries)
        freeArray(m_entries);
    m_hash = newHash;
    m_entries = newEntries;
    m_hashSize = newSize;
    return true;
}

class Vector3
{
public:
    Vector3() {}
    Vector3(const Vector3& p) : x(p.x), y(p.y), z(p.z) {}

    float x;
    float y;
    float z;
};

class AABB
{
public:
    AABB() {}
    AABB(const Vector3& mn, const Vector3& mx) : m_min(mn) { m_max = mx; } // Q14: maximum assigned in the body
    bool contains(const AABB& o) const
    {
        Vector3 mn = o.m_min;
        Vector3 mx = m_max;
        return mn.x >= m_min.x && mx.x >= o.m_max.x &&
               mn.y >= m_min.y && mx.y >= o.m_max.y &&
               mn.z >= m_min.z && mx.z >= o.m_max.z;
    }

    Vector3 m_min;
    Vector3 m_max;
};

class DataArray
{
public:
    DataArray() {}
    DataArray(const void* base, DataPtr offset, int elementSize, int count)
        : m_base(base), m_offset(offset), m_elementSize(elementSize), m_count(count)
    {
    }

    const void* m_base;
    DataPtr m_offset;
    int m_elementSize;
    int m_count;
};

class KDTree
{
public:
    // Q14: stand-in constructor; the lookup-table size argument is not kept
    template<class TomeType>
    KDTree(const TomeType* tome, int lutSize, const DataArray& splitValues)
    {
        const Uint32* nodes = tome->getTreeNodes();
        int numNodes = tome->getNumNodes();
        m_numNodes = numNodes;
        m_nodes = nodes;
        m_lut = nodes + (Uint32)((numNodes * 2 + 31) >> 5);
        m_splitValues = splitValues;
    }

    static int getLUTSize(int numNodes);

    int m_numNodes;
    const Uint32* m_nodes;
    const Uint32* m_lut;
    DataArray m_splitValues;
};

class Tome
{
public:
    int FUN_1428a4670(int objectIndex, Uint32* userIDs, int count) const; // Q14: placeholder member
};

struct ImpTile
{
    AABB getAABB() const { return AABB(m_treeMin, m_treeMax); }

    Vector3 m_treeMin;
    Vector3 m_treeMax;
    Uint32 unk18;
    Uint32 unk1c;
    Uint32 unk20;
    Uint32 unk24;
    Uint32 unk28;
    Uint32 unk2c;
    Uint32 unk30;
    unsigned short m_numPortals;
};

class ImpTome : public Tome
{
public:
    float getUnk0c() const { return m_unk0c; }
    int getNumNodes() const { return (int)(m_unk2c >> 5); }
    const Uint32* getTreeNodes() const { return m_treeNodes.getPtr<const Uint32>(this); }
    const Uint32* getKeys() const { return m_unk6c.getPtr<const Uint32>(this); }
    const float* getScales() const { return m_unk9c.getPtr<const float>(this); }
    void setAABB(const AABB& aabb)
    {
        m_aabb = aabb;
    }
    AABB getAABB() const { return AABB(m_aabb.m_min, m_aabb.m_max); }

    Uint32 m_versionMagic;
    Uint32 unk04;
    int m_size;
    float m_unk0c;
    Uint32 unk10;
    AABB m_aabb;
    Uint32 m_unk2c;
    DataPtr m_treeNodes;
    Uint32 unk34;
    Uint32 unk38;
    DataPtr m_treeSplits;
    int m_numObjects;
    Uint32 unk44;
    Uint32 unk48;
    Uint32 unk4c;
    Uint32 unk50;
    Uint32 unk54;
    Uint32 unk58;
    Uint32 unk5c;
    Uint32 unk60;
    Uint32 unk64;
    int m_numUnk68;
    DataPtr m_unk6c;
    Uint32 unk70;
    Uint32 unk74;
    Uint32 unk78;
    int m_unk7c;
    Uint32 unk80;
    Uint32 unk84;
    DataPtr m_unk88;
    Uint32 unk8c;
    int m_unk90;
    Uint32 unk94;
    Uint32 unk98;
    DataPtr m_unk9c;
    DataPtr m_tiles;
    Uint32 unka4;
    Uint32 unka8;
    Uint32 unkac;
    int m_unkb0;
};

template<class A>
class RuntimeSpatialSubdivision
{
public:
    struct Node
    {
        Uint32 code;
        int child;
    };

    RuntimeSpatialSubdivision(A* a)
        : m_allocator(a), m_highestNode(-1)
    {
    }

    A* m_allocator;
    Array<Node> m_nodes;
    Array<Node> m_unk20;
    int m_highestNode;
};

struct Segment
{
    Uint32 start;
    Uint32 end;
};

struct Heap
{
    Uint32 getRemaining() const { return m_size - (Uint32)(m_ptr - m_base); }

    Uint8* m_base;
    Uint8* m_ptr;
    Uint32 m_size;
};

class RuntimeStructBuilder
{
public:
    bool FUN_1428f2dd0(size_t size, size_t blockSize); // Q14: placeholder member
    Uint8* FUN_1428e6900(DataPtr& ptr, size_t size);   // Q14: placeholder member

    Uint32 getCurrentOffset() const { return m_segments[m_current].end - m_segments[m_current].start; }
    void advance(Uint32 size) { m_segments[m_current].end += size; }

    // Q14: typed output allocation
    template<class T>
    T* allocOutput(DataPtr& ptr, int count)
    {
        return (T*)FUN_1428e6900(ptr, count * sizeof(T));
    }

    Allocator* m_allocator;
    Segment m_segments[16];
    int m_current;
    Uint8 m_building;
    Uint8 m_fixed;
    unsigned short unk8e;
    Array<Heap> m_heaps;
};

// Q14: block aligned to 16 bytes, the distance to its start is kept in front of it
inline void* allocateAligned(Allocator* a, size_t size)
{
    Uint8* block = (Uint8*)a->allocate(size + 20, 0);
    if (!block)
        return 0;
    Uint8* aligned = (Uint8*)(((size_t)block + 19) & ~(size_t)15);
    ((Uint32*)aligned)[-1] = (Uint32)(aligned - block);
    return aligned;
}

// Q14: body of the same-unit reserve step; compiles to the same code as the library's own copy
bool RuntimeStructBuilder::FUN_1428f2dd0(size_t size, size_t blockSize)
{
    if (!m_heaps.getSize() || m_heaps[m_heaps.getSize() - 1].getRemaining() < size)
    {
        if (m_fixed)
            return false;
        if (size <= blockSize)
            size += blockSize;
        Heap heap;
        heap.m_base = (Uint8*)allocateAligned(m_allocator, size);
        if (!heap.m_base)
            return false;
        heap.m_ptr = heap.m_base;
        heap.m_size = (Uint32)size;
        if (!m_heaps.pushBack(heap))
            return false;
    }
    m_building = 1;
    return true;
}

// Q14: body of the same-unit output allocation; compiles to the same code as the library's own copy
Uint8* RuntimeStructBuilder::FUN_1428e6900(DataPtr& ptr, size_t size)
{
    Uint32 alignedSize = ((Uint32)size + 15) & ~15;
    Heap& heap = m_heaps[m_heaps.getSize() - 1];
    Uint8* p = heap.m_ptr;
    memset(p, 0, alignedSize);
    heap.m_ptr += alignedSize;
    ptr.m_offset = getCurrentOffset();
    advance(alignedSize);
    return p;
}

struct TileInfo
{
    ImpTile* m_tile;
    int m_index;
    int m_unk0c;
    Uint64 unk10;
    int m_unk18;
    int unk1c;
    Uint64 unk20;
    Uint64 unk28;
};

struct ExtTile
{
    AABB getAABB() const { return m_aabb; }

    AABB m_aabb;
    int m_index;
    int m_unk1c;
    Uint64 unk20;
    Uint64 unk28;
};

struct TomeOutput
{
    const ImpTome* m_tome;
    DataPtr m_unk08;
    DataPtr m_unk0c;
    DataPtr m_unk10;
    Uint32 unk14;
    Uint64 unk18;
};

struct TileOutput
{
    int m_tome;
    int m_unk04;
    Uint32 m_unk08;
    Uint32 m_unk0c;
    int m_unk10;
    Uint32 unk14;
    Uint64 unk18;
};

namespace TomeCollection {
enum ErrorCode
{
    SUCCESS = 0,
    ERROR_OUT_OF_MEMORY = 1
};
}

class RuntimeTomeGenerator
{
public:
    struct Result
    {
        Allocator* m_allocator;
        Uint8* m_tome;
        DataPtr m_unk10;
        DataPtr m_unk14;
    };

private:
    bool makeTopLevel(RuntimeSpatialSubdivision<Allocator>& subdivision);
    bool FUN_1428f46b0(RuntimeSpatialSubdivision<Allocator>& subdivision, ImpTome& tome); // Q14: placeholder member
    bool FUN_1428f07d0(ImpTome& tome, Hash<Uint32, int>& objectMap); // Q14: placeholder, the real name (outputObjects) is not in the symbol map
    void FUN_1428ee1a0(const ImpTome* prev, KDTree& tree, int depth, int* indices, int count, const AABB& bounds); // Q14: placeholder member
    bool generateHeader(ImpTome& tome, Result& result, const Result* prev);

    int getTileIndex(int i) const
    {
        if (i >= m_tiles.getSize())
            return m_extTiles[i - m_tiles.getSize()].m_index;
        return m_tiles[i].m_index;
    }

    Allocator* m_allocator;
    Allocator* m_outputAllocator;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    Uint64 unk20;
    Uint64 unk28;
    Uint64 unk30;
    Uint64 unk38;
    Uint64 unk40;
    Uint64 unk48;
    Uint64 unk50;
    const ImpTome** m_tomes;
    int m_numTomes;
    int unk64;
    Array<TileInfo> m_tiles;
    Uint64 unk80;
    Uint64 unk88;
    Uint64 unk90;
    AABB m_aabb;
    Array<int> m_tomeTileStarts;
    Array<int> m_tileOrder;
    Array<ExtTile> m_extTiles;
    Array<DataPtr> m_dataPtrs;
    int m_numTileOrder;
    int unk114;
    Uint64 unk118;
    Uint64 unk120;
    Uint64 unk128;
    Uint64 unk130;
    Uint64 unk138;
    Uint64 unk140;
    Array<int> m_prevNodeMap;
    Array<int> m_prevTileMap;
    Uint64 unk178;
    Array<int> m_unk180;
    Array<int> m_unk198;
    RuntimeStructBuilder m_builder;
    TomeOutput* m_tomeOutputs;
    TileOutput* m_tileOutputs;
    TomeCollection::ErrorCode m_error;
};

// Q14: stand-in body of the object-map builder (not verified at its own address)
bool RuntimeTomeGenerator::FUN_1428f07d0(ImpTome& tome, Hash<Uint32, int>& objectMap)
{
    try
    {
        int numObjects = 0;
        for (int i = 0; i < m_numTomes; i++)
        {
            for (int j = 0; j < m_tomes[i]->m_numObjects; j++)
            {
                Uint32 userID = 0;
                if (m_tomes[i]->FUN_1428a4670(j, &userID, 1) && !objectMap.get(userID))
                    objectMap.insert(userID, numObjects++);
            }
        }
        tome.m_numObjects = numObjects;
    }
    catch (OutOfMemoryException&)
    {
        m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
        return false;
    }
    return true;
}

// src: PDB 1.10.155 0x1428ea720
bool RuntimeTomeGenerator::generateHeader(ImpTome& tome, Result& result, const Result* prev)
{
    {
        RuntimeSpatialSubdivision<Allocator> subdivision(m_allocator);
        if (!makeTopLevel(subdivision) || !FUN_1428f46b0(subdivision, tome))
            return false;
    }

    tome.m_versionMagic = 0xd6000012;
    tome.setAABB(m_aabb);
    tome.m_unk90 = m_numTileOrder;
    tome.m_unk0c = FLT_MAX;
    tome.m_unk7c = 0;
    tome.m_unkb0 = m_numTomes;

    if (!m_builder.FUN_1428f2dd0(m_numTomes * sizeof(TomeOutput) + m_numTileOrder * sizeof(TileOutput), 0x10000))
    {
        m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
        return false;
    }
    if (m_numTomes)
        m_tomeOutputs = (TomeOutput*)m_builder.FUN_1428e6900(result.m_unk14, m_numTomes * sizeof(TomeOutput));
    m_tileOutputs = (TileOutput*)m_builder.FUN_1428e6900(result.m_unk10, m_numTileOrder * sizeof(TileOutput));
    memset(m_tileOutputs, 0, m_numTileOrder * sizeof(TileOutput));
    m_builder.m_building = 0;

    Hash<Uint32, int> objectMap(m_allocator);
    if (!FUN_1428f07d0(tome, objectMap))
        return false;

    Uint32 size = 0;
    for (int i = 0; i < m_numTomes; i++)
    {
        const ImpTome* t = m_tomes[i];
        // Q14: counts declared with a default, then read once per tome; node count kept as the packed field
        int numUnk68 = 0;
        int numObjects = 0;
        numObjects = t->m_numObjects;
        numUnk68 = t->m_numUnk68;
        Uint32 bits = t->m_unk2c;
        size += (((bits >> 5) + 3 & ~3) + (numObjects + 3 & ~3) + (numUnk68 + 3 & ~3)) * 4;
    }
    if (!m_builder.FUN_1428f2dd0(size, 0x10000))
    {
        m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
        return false;
    }

    Array<int*> tileBuffers(m_allocator);
    if (!tileBuffers.resize(m_numTomes))
    {
        m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
        return false;
    }

    Hash<Uint32, int> keyMap(m_allocator);
    for (int i = 0; i < m_numTomes; i++)
    {
        const ImpTome* t = m_tomes[i]; // Q14: read before the output array pointer
        m_tomeOutputs[i].m_tome = t;
        int* objects = m_builder.allocOutput<int>(m_tomeOutputs[i].m_unk08, m_tomes[i]->m_numObjects);
        int* tiles = m_builder.allocOutput<int>(m_tomeOutputs[i].m_unk0c, m_tomes[i]->getNumNodes());
        int* keys = m_builder.allocOutput<int>(m_tomeOutputs[i].m_unk10, m_tomes[i]->m_numUnk68);

        for (int j = 0; j < m_tomes[i]->m_numObjects; j++)
        {
            Uint32 userID = 0;
            if (m_tomes[i]->FUN_1428a4670(j, &userID, 1))
                objects[j] = *objectMap.get(userID);
        }

        for (int j = 0; j < m_tomes[i]->m_numUnk68; j++)
        {
            Uint32 key = m_tomes[i]->getKeys()[j];
            int* index = keyMap.get(key);
            if (!index)
                index = keyMap.insert(key, keyMap.getNumKeys());
            keys[j] = *index;
        }

        tileBuffers[i] = tiles;
        tome.m_unk7c += m_tomes[i]->m_unk7c;
        tome.m_unk0c = min2(m_tomes[i]->getUnk0c(), tome.m_unk0c);
    }
    m_builder.m_building = 0;
    objectMap.clear();

    tome.m_numUnk68 = keyMap.getNumKeys();
    if (!m_builder.FUN_1428f2dd0((m_numTileOrder + 1) * sizeof(int) + tome.m_numUnk68 * sizeof(Uint32) + m_numTileOrder * sizeof(float) + 3 * 16, 0x10000))
    {
        m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
        return false;
    }
    Uint32* keys = (Uint32*)m_builder.FUN_1428e6900(tome.m_unk6c, tome.m_numUnk68 * sizeof(Uint32));
    float* scales = (float*)m_builder.FUN_1428e6900(tome.m_unk9c, m_numTileOrder * sizeof(float));
    int* starts = (int*)m_builder.FUN_1428e6900(tome.m_unk88, (m_numTileOrder + 1) * sizeof(int));
    m_builder.m_building = 0;

    int numPortals = 0;
    for (int i = 0; i < m_numTileOrder; i++)
    {
        if (m_tileOrder[i] < 0)
            continue;
        starts[i] = numPortals;
        int tile = m_tileOrder[i];
        if (tile < m_tiles.getSize())
            numPortals += m_tiles[tile].m_tile->m_numPortals;
        else
            numPortals++;
    }
    starts[m_numTileOrder] = numPortals;

    for (Hash<Uint32, int>::Iterator it = keyMap.iterate(); keyMap.isValid(it); keyMap.next(it))
        keys[keyMap.getValue(it)] = keyMap.getKey(it);
    keyMap.clear();

    for (int i = 0; i < m_numTileOrder; i++)
    {
        scales[i] = 1.0f;
        m_tileOutputs[i].m_tome = -1;
        m_tileOutputs[i].m_unk04 = 0;
        m_tileOutputs[i].m_unk10 = -1;
    }

    if (m_numTomes)
    {
        // Q14: walking pointer to the first tile of the next tome
        const int* nextStart = m_tomeTileStarts.getPtr();
        int tomeIndex = -1;
        const float* tomeScales = 0;
        float scale = 0.0f;
        int local = 0;
        for (int i = 0; i < m_tiles.getSize(); i++)
        {
            if (tomeIndex < m_numTomes - 1 && i >= *nextStart)
            {
                tomeIndex++;
                nextStart++;
                local = 0;
                tomeScales = m_tomes[tomeIndex]->getScales();
                scale = m_tomes[tomeIndex]->m_unk0c / tome.m_unk0c;
            }
            int index = getTileIndex(i);
            if (index < 0)
            {
                tileBuffers[tomeIndex][local] = 0;
            }
            else
            {
                tileBuffers[tomeIndex][local] = index;
                scales[index] = scale * tomeScales[local];
                m_tileOutputs[index].m_tome = tomeIndex;
                m_tileOutputs[index].m_unk08 = 0;
                m_tileOutputs[index].m_unk0c = 0;
                m_tileOutputs[index].m_unk04 = m_tiles[i].m_unk18;
                m_tileOutputs[index].m_unk10 = m_tiles[i].m_unk0c;
            }
            local++;
        }
    }

    for (int i = 0; i < m_extTiles.getSize(); i++)
        m_tileOutputs[m_extTiles[i].m_index].m_unk04 = m_extTiles[i].m_unk1c;

    if (prev && prev->m_tome)
    {
        const ImpTome* prevTome = (const ImpTome*)prev->m_tome;
        KDTree tree(prevTome, KDTree::getLUTSize(prevTome->getNumNodes()),
                    DataArray(prevTome, prevTome->m_treeSplits, 4, prevTome->getNumNodes()));
        m_prevNodeMap.setAllocator(m_allocator);
        m_prevTileMap.setAllocator(m_allocator);
        m_prevNodeMap.reset(prevTome->getNumNodes());
        m_prevTileMap.reset(m_numTileOrder);
        for (int i = 0; i < m_prevNodeMap.getSize(); i++)
            m_prevNodeMap[i] = -1;
        for (int i = 0; i < m_prevTileMap.getSize(); i++)
            m_prevTileMap[i] = -1;

        Array<int> candidates(m_allocator);
        if (!candidates.resize(m_tiles.getSize() + m_extTiles.getSize()))
        {
            m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
            return false;
        }
        int numCandidates = 0;
        for (int i = 0; i < candidates.getSize(); i++)
        {
            if (i < m_tiles.getSize() && !m_tiles[i].m_tile)
                continue;
            if (prevTome->m_aabb.contains(i >= m_tiles.getSize() ? m_extTiles[i - m_tiles.getSize()].getAABB() : m_tiles[i].m_tile->getAABB()))
                candidates[numCandidates++] = i;
        }
        if (!candidates.resize(numCandidates))
        {
            m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
            return false;
        }
        FUN_1428ee1a0(prevTome, tree, 0, candidates.getPtr(), candidates.getSize(), prevTome->getAABB());
    }
    return true;
}

}
}   // namespace f4m_1428ea720
