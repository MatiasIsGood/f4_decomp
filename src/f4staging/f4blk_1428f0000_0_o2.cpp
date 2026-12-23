// src/f4staging/f4blk_1428f0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <float.h>

// @f4 0x1428f01f0
namespace f4m_1428f01f0 {
// src: PDB 1.10.155 (Umbra::RuntimeTomeGenerator::outputExternalPortals)
namespace Umbra
{

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* ptr);
};

Allocator* FUN_1428e39d0(); // default allocator

struct ArrayHeader
{
    int count;
    uint32_t pad04;
    uint64_t pad08;
};

template <class T>
void deleteArray(Allocator* a, T* arr)
{
    if (!arr)
        return;
    ArrayHeader* hdr = (ArrayHeader*)arr - 1;
    int n = hdr->count;
    for (int i = 0; i < n; i++)
        arr[i].~T();
    a->deallocate(hdr);
}

template <class T>
class Array
{
public:
    Array(int size, Allocator* a) : m_allocator(a)
    {
        if (!m_allocator)
            m_allocator = FUN_1428e39d0();
        m_arr = 0;
        m_capacity = 0;
        m_size = 0;
        reset(size);
    }

    ~Array()
    {
        deleteArray(m_allocator, m_arr);
    }

    bool reset(int size);
    bool resize(int size);
    bool pushBack(const T& t);

private:
    bool update(int size, bool copy, bool shrink, bool exact);

public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_arr[i]; }
    const T& operator[](int i) const { return m_arr[i]; }
    T* getPtr() { return m_arr; }
    const T* getPtr() const { return m_arr; }

    Allocator* m_allocator;
    T* m_arr;
    int m_capacity;
    int m_size;
};

class OutOfMemoryException
{
};

template <class T>
bool Array<T>::update(int size, bool copy, bool shrink, bool exact)
{
    if (size == 0 && shrink)
    {
        if (m_arr)
            deleteArray(m_allocator, m_arr);
        m_arr = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (size > m_capacity || (shrink && size < m_capacity))
    {
        int dbl = size * 2;
        int minCap = 16;
        int newCap = exact ? size : ((dbl > minCap) ? dbl : minCap);
        void* raw = m_allocator->allocate((size_t)(newCap + 1) * sizeof(T), 0);
        if (!raw)
            throw OutOfMemoryException();
        ArrayHeader* hdr = (ArrayHeader*)raw;
        hdr->count = newCap;
        T* newArr = (T*)(hdr + 1);
        for (int i = 0; i < newCap; i++)
            new (newArr + i) T;
        m_capacity = newCap;
        if (newArr)
        {
            if (m_arr)
            {
                if (copy && m_size)
                {
                    int n = (m_size < size) ? m_size : size;
                    for (int i = 0; i < n; i++)
                        newArr[i] = m_arr[i];
                }
                deleteArray(m_allocator, m_arr);
            }
            m_arr = newArr;
        }
    }
    m_size = size;
    return true;
}

template <class T>
bool Array<T>::reset(int size)
{
    return update(size, false, false, true);
}

template <class T>
bool Array<T>::resize(int size)
{
    return update(size, true, false, false);
}

template <class T>
bool Array<T>::pushBack(const T& t)
{
    int idx = m_size;
    if (!update(idx + 1, true, false, false))
        return false;
    m_arr[idx] = t;
    return true;
}

class Portal
{
public:
    Portal() : m_data(0), m_target(0), m_xy(0), m_zw(0) {}

    bool isInternal() const { return !((m_data >> 28) & 1); }

    uint32_t m_data;
    uint32_t m_target;
    uint32_t m_xy;
    uint32_t m_zw;
};

struct ExternalPortal
{
    uint32_t data;
    uint32_t target;
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t w;
    int32_t next;
};

struct TileInfo
{
    void* data;
    int32_t index;
    uint32_t unk0c;
    uint64_t unk10;
    int32_t extIndex;
    uint32_t unk1c;
    void* counts;
    void* portals;
};

class ExtTile
{
public:
    uint32_t unk00;
    uint32_t m_portalMask;
    uint32_t m_countsOfs;
    uint32_t m_portalsOfs;
};

struct PortalRange
{
    uint32_t first;
    uint32_t count;
};

struct PortalRecord
{
    uint32_t unk00;
    uint32_t mask;
    uint32_t countsOfs;
    uint32_t portalsOfs;
    uint64_t unk10;
    uint64_t unk18;
};

struct Heap
{
    uint64_t unk00;
    uint8_t* ptr;
    uint64_t unk10;
};

// Q14: wrapper preserves start-before-end load order in Segment::size()
struct SegEnd
{
    uint32_t v;
};

struct Segment
{
    uint32_t start;
    uint32_t end;

    uint32_t size() const
    {
        uint32_t s = start;
        SegEnd e = { end };
        return e.v - s;
    }
};

class RuntimeStructBuilder
{
public:
    bool FUN_1428f2dd0(size_t size, size_t blockSize);

    void* alloc(uint32_t bytes, uint32_t& offset)
    {
        uint32_t aligned = (bytes + 15) & ~15;
        Heap& heap = m_heaps[m_heaps.getSize() - 1];
        void* ptr = heap.ptr;
        memset(ptr, 0, aligned);
        heap.ptr += aligned;
        offset = m_segments[m_current].size();
        m_segments[m_current].end += aligned;
        return ptr;
    }

    uint64_t unk00;
    Segment m_segments[16];
    int32_t m_current;
    uint8_t m_flag;
    Array<Heap> m_heaps;
};

struct CellBounds
{
    uint32_t v[6];
    uint32_t lo;
    uint32_t mid;
    uint32_t hi;
};

struct CellData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t cellsOfs;
};

// Same-unit cell boundary face test; defined earlier so the caller sees its register usage
static int FUN_1428ec390(const CellData* data, int cell)
{
    CellBounds b = ((const CellBounds*)((const uint8_t*)data + data->cellsOfs))[cell];
    uint32_t lo = b.lo;
    uint32_t mid = b.mid;
    uint32_t hi = b.hi;
    int flags = (((int)(0xfffe - (hi >> 16)) >> 31) & 8) |
                (((int)((lo >> 16) - 1) >> 31) & 1) |
                (((int)((mid >> 16) - 1) >> 31) & 16) |
                (((int)(0xfffe - (mid & 0xffff)) >> 31) & 2) |
                (((int)(0xfffe - (hi & 0xffff)) >> 31) & 32) |
                (((int)((lo & 0xffff) - 1) >> 31) & 4);
    return flags;
}

class RuntimeTomeGenerator
{
public:
    struct Result
    {
        uint64_t unk00;
        uint8_t* m_data;
        uint32_t m_recordsOfs;
    };

private:
    bool outputExternalPortals(ExtTile& tile, int numTiles, int tileIdx, const Result* result,
                               const Array<unsigned int>& visible, int faceMask);

    Allocator* getAllocator() const { return m_allocator; }

    Allocator* m_allocator;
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
    Array<TileInfo> m_tiles;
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
    Array<TileInfo> m_extTiles;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    Array<uint32_t> m_portalRemap;
    Array<int32_t> m_recordIndex;
    uint64_t unk178;
    Array<ExternalPortal> m_externalPortals;
    Array<int32_t> m_externalHeads;
    RuntimeStructBuilder m_builder;
    uint64_t unk258;
    uint64_t unk260;
    int32_t m_error;
};

bool RuntimeTomeGenerator::outputExternalPortals(ExtTile& tile, int numTiles, int tileIdx, const Result* result,
                                                 const Array<unsigned int>& visible, int faceMask)
{
    int cellIdx;
    if (tileIdx >= m_tiles.getSize())
        cellIdx = m_extTiles[tileIdx - m_tiles.getSize()].extIndex;
    else
        cellIdx = m_tiles[tileIdx].index;

    Array<Portal> tmp(32, m_allocator);

    int recordIdx = -1;
    uint8_t* base = 0;
    const PortalRecord* records = 0;
    const PortalRange* srcCounts = 0;
    uint32_t mask = 0;

    if (visible.getSize())
    {
        recordIdx = m_recordIndex[cellIdx];
        base = result->m_data;
        records = !result->m_recordsOfs ? 0 : (const PortalRecord*)(base + result->m_recordsOfs);
        srcCounts = !records[recordIdx].countsOfs ? 0 : (const PortalRange*)(base + records[recordIdx].countsOfs);
        if (tileIdx >= m_tiles.getSize())
            mask = records[recordIdx].mask & tile.m_portalMask;
    }

    if (!m_externalPortals.getSize() && !visible.getSize())
        return true;

    if (!m_builder.FUN_1428f2dd0(numTiles * sizeof(PortalRange) + 16, 0x10000))
    {
        m_error = 1;
        return false;
    }

    PortalRange* outCounts = (PortalRange*)m_builder.alloc(numTiles * (uint32_t)sizeof(PortalRange), tile.m_countsOfs);

    Array<Portal> portals(m_externalPortals.getSize(), getAllocator());
    portals.reset(0);

    for (int i = 0; i < numTiles; i++)
    {
        int start = portals.getSize();
        bool include = srcCounts != 0;
        if (include && tileIdx < m_tiles.getSize() && faceMask)
            include = (faceMask & FUN_1428ec390((const CellData*)m_tiles[tileIdx].data, i)) != 0;

        if (include)
        {
            uint32_t recOfs = records[recordIdx].portalsOfs;
            // Q14: wrapper preserves shift-then-add offset calculation
            struct { uint32_t v; } mul = { srcCounts[i].first * (uint32_t)sizeof(Portal) };
            uint32_t ofs = recOfs + mul.v;
            const Portal* src = !ofs ? 0 : (const Portal*)(base + ofs);
            int numPortals = portals.getSize();

            if (!portals.resize(numPortals + srcCounts[i].count))
            {
                m_error = 1;
                return false;
            }

            Portal* dst = &portals[numPortals];
            for (int j = 0; j < (int)srcCounts[i].count; j++)
            {
                if (!src->isInternal())
                {
                    if (mask & (1u << (src->m_data >> 29)))
                    {
                        *dst = *src;
                        dst++;
                        numPortals++;
                        src++;
                    }
                }
                else
                {
                    int idx = src->m_data & 0x3ffffff;
                    if (visible.getPtr()[idx >> 5] & (1u << (idx & 31)))
                    {
                        *dst = *src;
                        uint32_t remapped = m_portalRemap.getPtr()[idx];
                        dst->m_data = (dst->m_data & 0xfc000000) | remapped;
                        dst++;
                        numPortals++;
                    }
                    src++;
                }
            }

            portals.resize(numPortals);
        }

        int ext = m_externalHeads[i];
        while (ext)
        {
            int idx = ext - 1;
            const ExternalPortal& ep = m_externalPortals[idx];
            Portal p;
            p.m_data = ep.data;
            int x = ep.x;
            int y = ep.y;
            int z = ep.z;
            int w = ep.w;
            p.m_target = ep.target;
            p.m_xy = (x << 16) | z;
            p.m_zw = (y << 16) | w;
            portals.pushBack(p);
            ext = m_externalPortals[idx].next;
        }

        outCounts[i].first = start;
        outCounts[i].count = portals.getSize() - start;
    }

    m_builder.m_flag = 0;
    if (!m_builder.FUN_1428f2dd0((size_t)portals.getSize() * sizeof(Portal) + 16, 0x10000))
    {
        m_error = 1;
        return false;
    }

    int portalsBytes = portals.getSize() * (int)sizeof(Portal);
    Portal* out = (Portal*)m_builder.alloc((uint32_t)portalsBytes, tile.m_portalsOfs);
    memcpy(out, portals.getPtr(), portalsBytes);
    m_builder.m_flag = 0;

    if (tileIdx < m_tiles.getSize())
    {
        m_tiles[tileIdx].counts = outCounts;
        m_tiles[tileIdx].portals = out;
    }
    else
    {
        m_extTiles[tileIdx - m_tiles.getSize()].counts = outCounts;
        m_extTiles[tileIdx - m_tiles.getSize()].portals = out;
    }

    return true;
}

} // namespace Umbra
}   // namespace f4m_1428f01f0

// @f4 0x1428f07d0
namespace f4m_1428f07d0 {
// Only the target signature is confirmed by the symbol record. The other names,
// including fields, parameters and locals, describe the inferred layout and behavior.
namespace Umbra
{

typedef unsigned int Uint32;
typedef unsigned char Uint8;

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* block);
};

} // namespace Umbra

Umbra::Allocator* FUN_1428e39d0(); // Q14: default allocator accessor by address.
namespace Umbra
{

class OutOfMemoryException
{
};

// Q14: return the selected input by reference, including the first input on ties.
template <class T> inline const T& min2(const T& a, const T& b)
{
    return (a <= b) ? a : b;
}
template <class T> inline const T& max2(const T& a, const T& b)
{
    return (a >= b) ? a : b;
}

// Q14: use a 16-byte allocation header and preserve the count type until the header write.
struct ArrayHeader
{
    int count;
    int unk04;
    Uint32 unk08;
    Uint32 unk0c;
};

template <class T, class Count> inline T* allocateArray(Allocator* allocator, Count count)
{
    ArrayHeader* header =
        static_cast<ArrayHeader*>(allocator->allocate(sizeof(ArrayHeader) + count * sizeof(T), 0));
    if (!header)
        throw OutOfMemoryException();
    header->count = static_cast<int>(count);
    return reinterpret_cast<T*>(header + 1);
}

// Q14: pass the owner separately and destroy elements in reverse order before releasing the header.
template <class T> inline void destroyArray(Allocator* owner, T* arr)
{
    ArrayHeader* block = reinterpret_cast<ArrayHeader*>(arr) - 1;
    for (int i = block->count; i > 0; --i)
        arr[i - 1].~T();
    owner->deallocate(block);
}

class DataPtr
{
public:
    template <class T> T* getPtr(const void* base) const
    {
        if (!m_offset)
            return 0;
        return (T*)((const Uint8*)base + m_offset);
    }

    Uint32 m_offset;
};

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
    Allocator* getAllocator() const { return m_allocator; }

    Allocator* m_allocator;
};

template <class T> class Array : public Base
{
public:
    Array(Allocator* a = 0) : Base(a)
    {
        m_arr = 0;
        m_capacity = 0;
        m_size = 0;
    }
    Array(int size, Allocator* a) : Base(a)
    {
        m_arr = 0;
        m_capacity = 0;
        m_size = 0;
        reset(size);
    }
    ~Array() { clear(); }
    void clear()
    {
        if (m_arr)
            destroyArray(getAllocator(), m_arr);
        m_arr = 0;
        m_capacity = 0;
        m_size = 0;
    }

private:
    // Q14: grow releases the old array and reports a replacement. Only reset installs it.
    bool grow(int size, T*& newArr)
    {
        if (size > m_capacity)
        {
            newArr = allocateArray<T>(getAllocator(), size);
            m_capacity = size;
            if (newArr)
            {
                if (m_arr)
                    destroyArray(getAllocator(), m_arr);
                return true;
            }
        }
        return false;
    }

public:
    void reset(int size)
    {
        T* newArr;
        if (grow(size, newArr))
            m_arr = newArr;
        m_size = size;
    }
    bool pushBack(const T& value);

    int getSize() const { return m_size; }
    T* getPtr() { return m_arr; }
    T& operator[](int i) { return m_arr[i]; }

    T* m_arr;
    int m_capacity;
    int m_size;
};

// Q14: expose integer append through a specialization so the two arguments can share a slot.
// @f4-second-body 0x1428f1d80
bool FUN_1428f1d80(Array<int>* cells, const int& value)
{
    int old = cells->m_size;
    int size = cells->m_size + 1;
    if (size > cells->m_capacity)
    {
        int capacity = max2(16, 2 * size);
        int* data = allocateArray<int>(cells->getAllocator(), capacity);
        cells->m_capacity = capacity;
        if (data)
        {
            if (cells->m_arr)
            {
                if (cells->m_size)
                {
                    const int* src = cells->m_arr;
                    int n = min2(cells->m_size, size);
                    for (int i = 0; i < n; ++i)
                        data[i] = src[i];
                }
                // Q14: check the old pointer again after copying, before handing it to the allocator.
                if (cells->m_arr)
                    destroyArray(cells->getAllocator(), cells->m_arr);
            }
            cells->m_arr = data;
        }
    }
    cells->m_size = size;
    cells->m_arr[old] = value;
    return true;
}

template <> inline bool Array<int>::pushBack(const int& v)
{
    return FUN_1428f1d80(this, v);
}

template <class K> inline Uint32 getHashValue(const K& key)
{
    Uint32 h = (Uint32)key;
    // Q14: accumulate the shifted terms in this order for both key types.
    Uint32 r = h >> 20;
    r += h + (h >> 10);
    r += h >> 5;
    return r;
}

template <class K, class V> class Hash : public Base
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

    Hash(Allocator* a = 0) : Base(a)
    {
        m_hash = 0;
        m_entries = 0;
        m_freeList = -1;
        m_hashSize = 0;
        m_numKeys = 0;
    }
    ~Hash() { clear(); }
    void clear()
    {
        if (m_hash)
            destroyArray(getAllocator(), m_hash);
        if (m_entries)
            destroyArray(getAllocator(), m_entries);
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
        // Q14: pop through the head field, then write the key, value and chain link through the saved index.
        int index = m_freeList;
        m_freeList = m_entries[m_freeList].next;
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
    friend bool FUN_1428f25e0(Hash<int, int>*, size_t);

    int* m_hash;
    Entry* m_entries;
    int m_freeList;
    int m_hashSize;
    int m_numKeys;
};

// Q14: expose the signed rehash through a specialization so the caller can track table updates.
// @f4-second-body 0x1428f25e0
bool FUN_1428f25e0(Hash<int, int>* self, size_t newSize)
{
    typedef Hash<int, int>::Entry Entry;
    if (!newSize)
    {
        newSize = 2 * self->m_hashSize;
        if (newSize < 4)
            newSize = 4;
    }
    Entry* table = 0;
    int* hash = 0;
    try
    {
        table = allocateArray<Entry>(self->m_allocator, newSize);
        hash = allocateArray<int>(self->m_allocator, newSize);
    }
    catch (OutOfMemoryException)
    {
        if (hash)
            destroyArray(self->m_allocator, hash);
        if (table)
            destroyArray(self->m_allocator, table);
        throw;
    }
    memset(table, 0, sizeof(Entry) * newSize);
    memset(hash, 0, sizeof(int) * newSize);
    for (int i = 0; i < static_cast<int>(newSize); ++i)
    {
        table[i].next = -1;
        hash[i] = -1;
    }
    int count = 0;
    if (self->m_hashSize)
    {
        for (int i = 0; i < self->m_hashSize; ++i)
        {
            for (int old = self->m_hash[i]; old != -1; old = self->m_entries[old].next)
            {
                unsigned bucket = getHashValue(self->m_entries[old].key) & (static_cast<unsigned>(newSize) - 1);
                table[count].key = self->m_entries[old].key;
                table[count].value = self->m_entries[old].value;
                table[count].next = hash[bucket];
                hash[bucket] = count++;
            }
        }
        if (self->m_hash)
            destroyArray(self->m_allocator, self->m_hash);
        if (self->m_entries)
            destroyArray(self->m_allocator, self->m_entries);
    }
    for (int i = count; i < static_cast<int>(newSize); ++i)
        table[i].next = i + 1;
    table[newSize - 1].next = -1;
    self->m_freeList = count;
    self->m_hash = hash;
    self->m_entries = table;
    self->m_hashSize = static_cast<int>(newSize);
    return true;
}
template <> inline bool Hash<int, int>::rehash(size_t newSize)
{
    return FUN_1428f25e0(this, newSize);
}

template <class K> class UnionFind : public Base
{
public:
    UnionFind(Allocator* a = 0) : Base(a), m_hash(a), m_parent(a), m_rank(a) {}
    void clear()
    {
        m_hash.clear();
        m_parent.reset(0);
        m_rank.reset(0);
    }
    void unionSets(const K& a, const K& b);

    int getIndex(const K& key)
    {
        int* found = m_hash.get(key);
        if (found)
            return *found;
        // Q14: pass the new index by reference before appending the unit rank.
        int index = m_parent.getSize();
        m_hash.insert(key, index);
        m_parent.pushBack(index);
        m_rank.pushBack(1);
        return index;
    }
    int findRoot(int index)
    {
        int root = index;
        while (m_parent[root] != root && m_parent[root] != -1)
            root = m_parent[root];
        while (index != root)
        {
            int next = m_parent[index];
            m_parent[index] = root;
            index = next;
        }
        return root;
    }
    int findSet(const K& key) { return findRoot(getIndex(key)); }

    Hash<K, int> m_hash;
    Array<int> m_parent;
    Array<int> m_rank;
};

class Vector2
{
public:
    Vector2(float ax, float ay) : x(ax), y(ay) {}

    float x;
    float y;
};

class Vector3
{
public:
    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vector3(const Vector3& v) : x(v.x), y(v.y), z(v.z) {}

    float x;
    float y;
    float z;
};

inline Vector3 min(const Vector3& a, const Vector3& b)
{
    return Vector3(min2(a.x, b.x), min2(a.y, b.y), min2(a.z, b.z));
}
inline Vector3 max(const Vector3& a, const Vector3& b)
{
    return Vector3(max2(a.x, b.x), max2(a.y, b.y), max2(a.z, b.z));
}

class AABB
{
public:
    AABB() : m_min(FLT_MAX, FLT_MAX, FLT_MAX), m_max(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}

    bool isOK() const { return m_min.x <= m_max.x && m_min.y <= m_max.y && m_min.z <= m_max.z; }
    void grow(const AABB& o)
    {
        m_min = min(m_min, o.m_min);
        m_max = max(m_max, o.m_max);
    }

    Vector3 m_min;
    Vector3 m_max;
};

// Per-object distance bounds: the box used for distance tests and the near and far draw distances.
struct ObjectDistance
{
    void getBounds(AABB& bounds) const
    {
        bounds.m_min = m_boundMin;
        bounds.m_max = m_boundMax;
    }
    void setBounds(const AABB& bounds)
    {
        m_boundMin = bounds.m_min;
        m_boundMax = bounds.m_max;
    }

    Vector3 m_boundMin;
    float m_nearDistance;
    Vector3 m_boundMax;
    float m_farDistance;
};

class Tome
{
public:
    int FUN_1428a4670(int objectIndex, Uint32* userIDs, int count) const; // Q14: object ID reader by address.
};

class ImpTome : public Tome
{
public:
    Uint32 m_versionMagic;
    Uint32 m_crc32;
    Uint32 m_size;
    float m_lodBaseDistance;
    Uint32 m_flags;
    AABB m_bounds;
    Uint32 m_treeNodes;
    DataPtr m_treeData;
    Uint32 m_treeInfo;
    int m_treeSplitCount;
    DataPtr m_treeSplits;
    int m_numObjects;
    DataPtr m_objBounds;
    DataPtr m_objDistances;
    DataPtr m_objGroupStarts;
    DataPtr m_objUserIDs;
};

struct Segment
{
    Uint32 start;
    Uint32 end;
};

struct Heap
{
    Uint8* m_start;
    Uint8* m_ptr;
    Uint8* m_end;
};

class RuntimeStructBuilder
{
public:
    bool FUN_1428f2dd0(size_t size, size_t blockSize); // Q14: heap reservation by address.

    // Q14: take a full-width byte count and keep the aligned 32-bit length across the clear.
    Uint8* allocOutputInline(DataPtr& ptr, size_t bytes)
    {
        Uint32 size = (static_cast<Uint32>(bytes) + 15) & ~15u;
        Heap& heap = m_heaps[m_heaps.getSize() - 1];
        Uint8* p = heap.m_ptr;
        memset(p, 0, size);
        heap.m_ptr += size;
        ptr.m_offset = getCurrentOffset();
        advance(size);
        return p;
    }
    Uint32 getCurrentOffset() const { return m_segments[m_current].end - m_segments[m_current].start; }
    void advance(Uint32 size) { m_segments[m_current].end += size; }

    Allocator* m_allocator;
    Segment m_segments[16];
    int m_current;
    Uint8 m_building;
    Array<Heap> m_heaps;
};

namespace TomeCollection
{
enum ErrorCode
{
    SUCCESS = 0,
    ERROR_OUT_OF_MEMORY = 1
};
}

class RuntimeTomeGenerator
{
private:
    bool outputObjects(ImpTome& tome, Hash<Uint32, int>& objectMap);

    Allocator* m_allocator;
    Allocator* m_outputAllocator;
    int unk10, unk14, unk18, unk1c;
    unsigned __int64 unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    const ImpTome** m_tomes;
    int m_numTomes;
    struct InputTile;
    struct GeneratedTile;
    struct Portal;
    Array<InputTile> m_tiles;
    AABB m_bounds;
    AABB m_generatedBounds;
    Array<int> m_tomeStarts;
    Array<int> m_nodeToTile;
    Array<GeneratedTile> m_generated;
    Array<int> m_externalPortals;
    int m_numSlots;
    int unk114;
    unsigned __int64 unk118, unk120, unk128, unk130, unk138, unk140;
    Array<int> m_nodeMap;
    Array<int> m_slotMap;
    int m_builtFaces;
    int m_copiedFaces;
    Array<Portal> m_portals;
    Array<int> m_heads;
    RuntimeStructBuilder m_builder;
    void* m_tomeOutputs;
    void* m_tileOutputs;
    TomeCollection::ErrorCode m_error;
};

// src: PDB 1.10.155 0x1428f07d0
bool RuntimeTomeGenerator::outputObjects(ImpTome& tome, Hash<Uint32, int>& objectMap)
{
    Array<Uint32> userIDs(16, m_allocator);

    bool hasDistances = false;
    bool hasGroups = false;
    for (int i = 0; i < m_numTomes; i++)
    {
        const ImpTome* t = m_tomes[i];
        if (t->m_objGroupStarts.getPtr<const int>(t))
            hasGroups = true;
        if (t->m_objDistances.m_offset)
            hasDistances = true;
        if (hasGroups && hasDistances)
            break;
    }

    UnionFind<Uint32> unionFind(m_allocator);
    if (hasGroups)
    {
        for (int i = 0; i < m_numTomes; i++)
        {
            const ImpTome* t = m_tomes[i];
            for (int j = 0; j < t->m_numObjects; j++)
            {
                int count = t->FUN_1428a4670(j, 0, 0);
                userIDs.reset(count);
                t->FUN_1428a4670(j, userIDs.getPtr(), count);
                for (int k = 0; k < userIDs.getSize(); k++)
                {
                    // Q14: copy each ID before the first-element test so the union call takes its address.
                    Uint32 userID = userIDs[k];
                    if (k > 0)
                        unionFind.unionSets(userIDs[0], userID);
                }
            }
        }
    }

    int numObjects = 0;
    {
        Hash<int, int> groupMap(m_allocator);
        for (int i = 0; i < m_numTomes; i++)
        {
            const ImpTome* t = m_tomes[i];
            for (int j = 0; j < t->m_numObjects; j++)
            {
                int count = t->FUN_1428a4670(j, 0, 0);
                userIDs.reset(count);
                t->FUN_1428a4670(j, userIDs.getPtr(), count);
                for (int k = 0; k < userIDs.getSize(); k++)
                {
                    Uint32 userID = userIDs[k];
                    if (objectMap.get(userID))
                        continue;
                    if (hasGroups)
                    {
                        int root = unionFind.findSet(userID);
                        int* index = groupMap.get(root);
                        if (!index)
                            index = groupMap.insert(root, numObjects);
                        if (*index == numObjects)
                            numObjects++;
                        if (!objectMap.insert(userID, *index))
                        {
                            m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
                            return false;
                        }
                    }
                    else
                    {
                        if (!objectMap.insert(userID, numObjects++))
                        {
                            m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
                            return false;
                        }
                    }
                }
            }
        }
    }
    unionFind.clear();

    tome.m_numObjects = numObjects;
    size_t boundsSize = numObjects * sizeof(AABB);
    size_t distanceSize = hasDistances ? numObjects * sizeof(ObjectDistance) : 0;
    size_t userIDSize = objectMap.getNumKeys() * sizeof(Uint32);
    size_t groupSize = hasGroups ? (numObjects + 1) * sizeof(int) : 0;
    if (!m_builder.FUN_1428f2dd0(boundsSize + distanceSize + userIDSize + groupSize + 4 * 16, 0x10000))
    {
        m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
        return false;
    }

    AABB* bounds = (AABB*)m_builder.allocOutputInline(tome.m_objBounds, boundsSize);
    for (int i = 0; i < tome.m_numObjects; i++)
        bounds[i] = AABB();
    ObjectDistance* distances = 0;
    if (hasDistances)
        distances = (ObjectDistance*)m_builder.allocOutputInline(tome.m_objDistances, distanceSize);
    Uint32* outUserIDs = (Uint32*)m_builder.allocOutputInline(tome.m_objUserIDs, userIDSize);
    int* groupStarts = 0;
    if (hasGroups)
        groupStarts = (int*)m_builder.allocOutputInline(tome.m_objGroupStarts, groupSize);
    m_builder.m_building = 0;

    for (Hash<Uint32, int>::Iterator it = objectMap.iterate(); objectMap.isValid(it); objectMap.next(it))
    {
        Uint32 userID = objectMap.getKey(it);
        int index = objectMap.getValue(it);
        if (groupStarts)
            groupStarts[index + 1]++;
        outUserIDs[index] = userID;
    }

    if (hasGroups)
    {
        for (int i = 0; i < tome.m_numObjects; i++)
            groupStarts[i + 1] += groupStarts[i];
        for (int i = tome.m_numObjects - 1; i >= 0; i--)
        {
            int start = groupStarts[i];
            int end = groupStarts[i + 1];
            for (int k = start; k < end; k++)
                outUserIDs[k] = outUserIDs[i];
        }
        for (Hash<Uint32, int>::Iterator it = objectMap.iterate(); objectMap.isValid(it); objectMap.next(it))
        {
            Uint32 userID = objectMap.getKey(it);
            int index = objectMap.getValue(it);
            int slot = groupStarts[index];
            Uint32 first = outUserIDs[slot++];
            if (userID != first)
            {
                while (outUserIDs[slot] != first)
                    slot++;
                outUserIDs[slot] = userID;
            }
        }
    }

    for (int i = 0; i < m_numTomes; i++)
    {
        const ImpTome* t = m_tomes[i];
        // Q14: read both offsets before resolving either source address.
        DataPtr boundsPtr = t->m_objBounds;
        DataPtr distancesPtr = t->m_objDistances;
        const AABB* srcBounds = boundsPtr.getPtr<const AABB>(t);
        const ObjectDistance* srcDistances = distancesPtr.getPtr<const ObjectDistance>(t);
        for (int j = 0; j < t->m_numObjects; j++)
        {
            int count = t->FUN_1428a4670(j, 0, 0);
            userIDs.reset(count);
            t->FUN_1428a4670(j, userIDs.getPtr(), count);

            // Q14: assign the source box after construction, then copy it as the default distance box.
            AABB aabb;
            aabb = srcBounds[j];
            AABB distanceBounds = aabb;
            Vector2 distanceRange(0.f, FLT_MAX);
            if (srcDistances)
            {
                srcDistances[j].getBounds(distanceBounds);
                distanceRange = Vector2(srcDistances[j].m_nearDistance, srcDistances[j].m_farDistance);
            }

            for (int k = 0; k < userIDs.getSize(); k++)
            {
                Uint32 userID = userIDs[k];
                int index = *objectMap.get(userID);
                // Q14: index the destination at each use instead of retaining a box reference across both branches.
                if (bounds[index].isOK())
                {
                    bounds[index].grow(aabb);
                    if (hasDistances)
                    {
                        ObjectDistance& dist = distances[index];
                        // Q14: fill a local box by reference before merging the distance bounds.
                        AABB grown;
                        dist.getBounds(grown);
                        grown.grow(distanceBounds);
                        dist.setBounds(grown);
                        dist.m_nearDistance = min2(dist.m_nearDistance, distanceRange.x);
                        dist.m_farDistance = max2(dist.m_farDistance, distanceRange.y);
                    }
                }
                else
                {
                    // Q14: copy the lower vector as a unit and write the upper coordinates through one reference.
                    bounds[index].m_min = aabb.m_min;
                    Vector3& high = bounds[index].m_max;
                    high.x = aabb.m_max.x;
                    high.y = aabb.m_max.y;
                    high.z = aabb.m_max.z;
                    if (hasDistances)
                    {
                        ObjectDistance& dist = distances[index];
                        dist.setBounds(distanceBounds);
                        dist.m_nearDistance = distanceRange.x;
                        dist.m_farDistance = distanceRange.y;
                    }
                }
            }
        }
    }
    return true;
}

} // namespace Umbra
}   // namespace f4m_1428f07d0
