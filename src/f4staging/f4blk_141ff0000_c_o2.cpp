// src/f4staging/f4blk_141ff0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141ffc3a0
namespace f4m_141ffc3a0 {
struct Matrix_141ffc3a0
{
    __m128i row0;
    __m128i row1;
    __m128i row2;
    __m128i row3;
};

extern const __m128i DAT_142ea1b10;

void FUN_141ffad90(Matrix_141ffc3a0* out);
void FUN_141ffa870(Matrix_141ffc3a0* matrix);
void FUN_141ffaad0(void* dst, void* src, Matrix_141ffc3a0* matrix);

void FUN_141ffc3a0(void* dst)
{
    Matrix_141ffc3a0 source;
    FUN_141ffad90(&source);

    const __m128i mask = DAT_142ea1b10;
    Matrix_141ffc3a0 inverted;
    inverted.row0 = _mm_andnot_si128(source.row0, mask);
    inverted.row1 = _mm_andnot_si128(source.row1, mask);
    inverted.row2 = _mm_andnot_si128(source.row2, mask);
    inverted.row3 = _mm_andnot_si128(source.row3, mask);

    FUN_141ffa870(&inverted);
    FUN_141ffaad0(dst, dst, &inverted);
}
}   // namespace f4m_141ffc3a0

// @f4 0x141ffc450
namespace f4m_141ffc450 {
// src: PC_PDB_2019 0x141ffc450
// Empties the position, hash-map and entry stores and reserves room for sizeEstimate of each.

// src: Havok (hkResult)
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);
};

// src: Havok (hkArray)
template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    int getCapacity() const { return m_capacityAndFlags & static_cast<int>(CAPACITY_MASK); }
    void clear() { m_size = 0; }

    hkResult reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(Allocator().get(this), this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template <class T>
struct hkMapOperations
{
};

// src: Havok (hkMapBase)
template <class KEY, class VAL, class OPS>
class hkMapBase
{
public:
    void clear();
    void reserve(hkMemoryAllocator& alloc, int numElements);

    void* m_elem;         // 00
    int m_numElems;       // 08
    int m_hashMod;        // 0c
};

// src: Havok (hkMap)
template <class KEY, class VAL, class Allocator>
class hkMap
{
public:
    void clear() { m_map.clear(); }
    void reserve(int numElements) { m_map.reserve(Allocator().get(&m_map), numElements); }

    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_map;
};

// src: Havok (hkPointerMap)
template <class K, class V, class Allocator>
class hkPointerMap
{
public:
    void clear() { m_map.clear(); }
    void reserve(int numElements) { m_map.reserve(numElements); }

    hkMap<unsigned __int64, unsigned __int64, Allocator> m_map;
};

struct hkVector4f
{
    float x, y, z, w;
};

// src: PC_PDB_2019 (hkFindUniquePositionsUtil)
class hkFindUniquePositionsUtil
{
public:
    struct Entry
    {
        int m_positionIndex;
        int m_nextEntryIndex;
    };

    void reset(int sizeEstimate);

    hkArray<hkVector4f, hkContainerHeapAllocator> m_positions;                    // 00
    hkPointerMap<unsigned int, int, hkContainerHeapAllocator> m_hashMap;          // 10
    hkArray<Entry, hkContainerHeapAllocator> m_entries;                           // 20
};

void hkFindUniquePositionsUtil::reset(int sizeEstimate)
{
    m_positions.clear();
    m_positions.reserve(sizeEstimate);
    m_hashMap.clear();
    m_hashMap.reserve(sizeEstimate);
    m_entries.clear();
    m_entries.reserve(sizeEstimate);
}
}   // namespace f4m_141ffc450

// @f4 0x141ffc510
namespace f4m_141ffc510 {
class hkFindUniquePositionsUtil
{
public:
    int addPosition(const hkVector4f& position);

private:
    struct Entry {
        int m_positionIndex;
        int m_next;
    };

    hkArray<hkVector4f> m_positions;
    hkPointerMap<hkUint32, int> m_hashToEntry;
    hkArray<Entry> m_entries;
};

// src: PC_PDB_2019 0x141ffc510
int hkFindUniquePositionsUtil::addPosition(const hkVector4f& position)
{
    const __m128i bits = _mm_castps_si128(position.m_quad);
    const hkUint32 y = _mm_cvtsi128_si32(_mm_shuffle_epi32(bits, 0x55));
    const hkUint32 z = _mm_cvtsi128_si32(_mm_shuffle_epi32(bits, 0xaa));
    const hkUint32 x = _mm_cvtsi128_si32(bits);
    const hkUint32 hash = (((y << 16) | (y >> 16)) ^ _rotr(z, 3) ^ x) & ~1u;
    const hkPointerMap<hkUint32, int>::Iterator key = m_hashToEntry.findKey(hash);
    const int positionIndex = m_positions.getSize();

    if (!m_hashToEntry.isValid(key)) {
        m_positions.pushBack(position);
        const int entryIndex = m_entries.getSize();
        Entry& appended = m_entries.expandOne();
        appended.m_positionIndex = positionIndex;
        appended.m_next = -1;
        m_hashToEntry.insert(hash, entryIndex);
    } else {
        const int headIndex = m_hashToEntry.getValue(key);
        const Entry* entry = &m_entries[headIndex];
        do {
            if (m_positions[entry->m_positionIndex].allExactlyEqual<3>(position))
                return entry->m_positionIndex;
            if (entry->m_next < 0) {
                m_positions.pushBack(position);
                const int entryIndex = m_entries.getSize();
                Entry& appended = m_entries.expandOne();
                Entry& head = m_entries[headIndex];
                appended.m_positionIndex = positionIndex;
                appended.m_next = head.m_next;
                head.m_next = entryIndex;
                break;
            }
            entry = &m_entries[entry->m_next];
        } while (true);
    }
    return positionIndex;
}
}   // namespace f4m_141ffc510

// @f4 0x141ffc720
namespace f4m_141ffc720 {
extern void FUN_141ffc510(uint64_t, uint64_t);

void FUN_141ffc720(uint64_t argument1,int64_t argument2,int argument3)
{
  int64_t value1;

  value1 = (int64_t)argument3 * 0x10 + argument2;
  for (; argument2 != value1; argument2 = argument2 + 0x10) {
    FUN_141ffc510((uint64_t)(argument1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_141ffc720

// @f4 0x141ffc770
namespace f4m_141ffc770 {
class Dummy;

template <typename K> struct hkMapOperations {};

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    struct Pair
    {
        K key;
        V value;
    };

    Dummy* findKey(K key) const;

    Pair* m_elem;       // 0x00
    int m_numElems;     // 0x08
    int m_hashMod;      // 0x0c
};

class hkVector4f
{
public:
    __m128 m_quad;
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMemoryAllocator;
struct hkContainerHeapAllocator {};

template <class K, class V, class A>
class hkPointerMap : public hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >
{
};

class hkFindUniquePositionsUtil
{
public:
    struct Entry
    {
        int m_positionIndex;    // 0x00
        int m_next;             // 0x04
    };

    int findPosition(const hkVector4f& pos) const;

    hkArray<hkVector4f> m_positions;                                    // 0x00
    hkPointerMap<unsigned int, int, hkContainerHeapAllocator> m_hashMap;  // 0x10
    hkArray<Entry> m_entries;                                           // 0x20
};

// src: PC_PDB_2019 0x141ffc770
int hkFindUniquePositionsUtil::findPosition(const hkVector4f& pos) const
{
    const __m128i bits = _mm_castps_si128(pos.m_quad);
    const unsigned int x = (unsigned int)_mm_cvtsi128_si32(bits);
    const unsigned int y = (unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(bits, 0x55));
    const unsigned int z = (unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(bits, 0xaa));
    const unsigned __int64 hash = (((unsigned __int64)((z >> 3) | (z << 29)) ^ (unsigned __int64)((y << 16) | (y >> 16))) ^ x) & 0xfffffffeull;

    const int index = (int)(size_t)m_hashMap.findKey(hash);
    if (index <= m_hashMap.m_hashMod)
    {
        const Entry* entry = &m_entries.m_data[(int)m_hashMap.m_elem[index].value];
        for (;;)
        {
            const __m128 eq = _mm_cmpeq_ps(m_positions.m_data[entry->m_positionIndex].m_quad, pos.m_quad);
            if ((_mm_movemask_ps(eq) & 7) == 7)
                return entry->m_positionIndex;
            if (entry->m_next < 0)
                break;
            entry = &m_entries.m_data[entry->m_next];
        }
    }
    return -1;
}
}   // namespace f4m_141ffc770

// @f4 0x141ffc860
namespace f4m_141ffc860 {
uint32_t FUN_1416dc970();

size_t FUN_141ffc860(int count)
{
    size_t index = (size_t)(int64_t)count;
    uint32_t base = FUN_1416dc970();
    size_t alignedIndex = (index * 8 + 0xf) & 0xfffffffffffffff0;
    size_t alignedBase = (base + 0xf) & 0xfffffffffffffff0;
    return alignedBase + alignedIndex + index * 16;
}
}   // namespace f4m_141ffc860

// @f4 0x141ffc990
namespace f4m_141ffc990 {
void FUN_1416dc550(void*);

void* FUN_141ffc990(void* apArg1)
{
    FUN_1416dc550(apArg1);
    return apArg1;
}
}   // namespace f4m_141ffc990

// @f4 0x141ffc9e0
namespace f4m_141ffc9e0 {
// src: PC_PDB_2019 0x141ffc9e0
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

namespace hkFindUniquePositionsUtil
{
	struct Entry
	{
		char m_pad[8];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141ffc9e0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkFindUniquePositionsUtil::Entry>;
}   // namespace f4m_141ffc9e0

// @f4 0x141ffca30
namespace f4m_141ffca30 {
struct HashSlot_141ff0bf0;
struct HashTable_141ff0bf0;

struct HashSlot_141ffca30
{
    uint32_t value;
};

struct HashTable_141ffca30
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141ff0bf0*,void*,HashTable_141ff0bf0*,int,int);

HashSlot_141ffca30* FUN_141ffca30(HashTable_141ffca30* table, HashSlot_141ffca30* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141ff0bf0*)slot, key, (HashTable_141ff0bf0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141ffca30

// @f4 0x141ffcab0
namespace f4m_141ffcab0 {
struct QwordArray_141ff0e30;

struct QwordArray_141ffcab0 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7200(void*,QwordArray_141ff0e30*,uint32_t);

uint64_t* FUN_141ffcab0(QwordArray_141ffcab0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (QwordArray_141ff0e30*)array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_141ffcab0

// @f4 0x141ffcba0
namespace f4m_141ffcba0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141ffcba0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141ffcba0 {
    uint8_t unk00[8];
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

// src: PC_PDB_2019 0x141ffcba0
template <>
hkResult hkArray<Elem_141ffcba0, Alloc_141ffcba0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141ffcba0::get(), this, newCap, static_cast<int>(sizeof(Elem_141ffcba0)));
    }
    return hkResult(0);
}
}   // namespace f4m_141ffcba0

// @f4 0x141ffccc0
namespace f4m_141ffccc0 {
// src: PC_PDB_2019 0x141ffccc0

extern "C" __m128i FUN_141ffccc0(__m128i a, __m128i b)
{
    __m128i sa = _mm_shuffle_epi32(_mm_srai_epi32(a, 31), 0xf5);
    __m128i sb = _mm_shuffle_epi32(_mm_srai_epi32(b, 31), 0xf5);
    __m128i diff = _mm_sub_epi64(a, b);
    __m128i diffsign = _mm_xor_si128(sb, sa);
    __m128i sd = _mm_shuffle_epi32(_mm_srai_epi32(diff, 31), 0xf5);
    __m128i t0 = _mm_and_si128(b, sd);
    __m128i t1 = _mm_and_si128(b, sa);
    __m128i t2 = _mm_andnot_si128(sa, a);
    __m128i t3 = _mm_andnot_si128(sd, a);
    __m128i r0 = _mm_or_si128(t3, t0);
    __m128i r1 = _mm_or_si128(t2, t1);
    return _mm_or_si128(_mm_andnot_si128(diffsign, r0), _mm_and_si128(r1, diffsign));
}
}   // namespace f4m_141ffccc0
