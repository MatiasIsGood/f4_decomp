// src/f4staging/f4blk_140270000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14027d1e0
namespace f4m_14027d1e0 {
// src: PC_PDB_2019 0x14027d1e0

class NiPoint3 {
public:
	float x;
	float y;
	float z;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::data)[aiIndex]; }
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

namespace NVFlex {
	struct ArrayQuickSortFunctorNiPoint3 {
		bool operator()(const NiPoint3& arLeft, const NiPoint3& arRight) const
		{
			float fLeft = arLeft.x;
			float fRight;
			if (fLeft == arRight.x) {
				fLeft = arLeft.y;
				fRight = arRight.y;
			} else {
				fRight = arRight.x;
			}
			return fLeft > fRight;
		}
	};
}

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot))
			--uiHigh;
		while (uiLow < uiHigh && !arFunctor(arArray[uiLow], kPivot))
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<NiPoint3, NVFlex::ArrayQuickSortFunctorNiPoint3, BSTArrayHeapAllocator>(BSTArray<NiPoint3, BSTArrayHeapAllocator>&, const NVFlex::ArrayQuickSortFunctorNiPoint3&, unsigned int, unsigned int);
}   // namespace f4m_14027d1e0

// @f4 0x14027d5e0
namespace f4m_14027d5e0 {
// src: PC_PDB_2019 0x14027d5e0

class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class KVStorage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class KVStorage, class HashPolicy, class Allocator, unsigned int kSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, KVStorage> entry_type;

    unsigned int uiCapacity;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    template <class Arg>
    bool GetAt(entry_type const* apTable, unsigned int auiHashValue, key_type const& aKey, Arg& arValue) const;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
template <class Arg>
bool BSTScatterTableKernel<Traits>::GetAt(entry_type const* apTable, unsigned int auiHashValue,
                                          key_type const& aKey, Arg& arValue) const
{
    entry_type const* pFound = nullptr;

    entry_type const* pEntry = apTable
        ? &apTable[(uiSize - 1) & auiHashValue]
        : nullptr;

    if (pEntry && pEntry->pNext)
    {
        for (;;)
        {
            if (aKey.x == pEntry->key.x && pEntry->key.y == aKey.y && pEntry->key.z == aKey.z)
            {
                pFound = pEntry;
                break;
            }

            pEntry = pEntry->pNext;
            if (!pEntry || pEntry == pTerminator)
                break;
        }
    }

    bool const found = pFound != nullptr;
    if (found)
        arValue = pFound->value;

    return found;
}

typedef BSTScatterTableTraits<NiPoint3, unsigned int, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<NiPoint3>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, BSTScatterTableDefaultKVStorage> >,
    8> ScatterTraits;

typedef BSTScatterTableKernel<ScatterTraits> ScatterKernel;

template bool ScatterKernel::GetAt<unsigned int>(ScatterTraits::entry_type const*, unsigned int,
                                                 NiPoint3 const&, unsigned int&) const;
}   // namespace f4m_14027d5e0

// @f4 0x14027d660
namespace f4m_14027d660 {
struct Point3
{
    float x;
    float y;
    float z;

    bool Equals(const Point3& other) const
    {
        return other.x == x && y == other.y && z == other.z;
    }
};

struct PointEntry
{
    Point3 point;
    PointEntry* next;
};

struct PointSet
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    PointEntry* chainEnd;

    bool FUN_14027d660(PointEntry* buckets, uint32_t hash, const Point3& point) const;
};

bool PointSet::FUN_14027d660(PointEntry* buckets, uint32_t hash, const Point3& point) const
{
    PointEntry* found = 0;
    if (buckets)
    {
        PointEntry* entry = buckets + ((capacity - 1) & hash);
        if (entry && entry->next)
        {
            for (;;)
            {
                if (entry->point.Equals(point))
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry || entry == chainEnd)
                    break;
            }
        }
    }
    return found ? true : false;
}
}   // namespace f4m_14027d660
