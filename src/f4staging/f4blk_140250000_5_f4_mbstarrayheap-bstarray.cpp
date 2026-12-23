// src/f4staging/f4blk_140250000_5_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include <string.h>
#include "BSTArray.h"

// @f4 0x140255670
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140255670 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141736ea0
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> {};
static_assert(sizeof(hknpBodyId) == 4, "body handle");

namespace BSCRC32 {
    void GenerateCRC(unsigned int&, unsigned int, unsigned int);
}

struct BSTScatterTableDefaultKVStorage {};
template<class Key> struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const Key& key) {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.value(), 0);
        return hash;
    }
};
template<class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};
template<class Entry> struct BSTScatterTableHeapAllocator {
    Entry* entries;
};
template<class K, class V, class Storage, class Hash, class Alloc, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Hash HashPolicy;
    typedef Alloc Allocator;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template<class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;
    typedef typename Traits::HashPolicy HashPolicy;
    struct NoOpPreviousValueFunctor {};

    template<class Functor> bool SetAt(Entry*, unsigned int, const Key&, const Value&, Functor&);

    bool GetAt(const Key& key, Value& value) const {
        const Entry* entry;
        bool ok = Find(key, entry);
        if (ok) value = entry->value;
        return ok;
    }
    bool Find(const Key& key, const Entry*& result) const {
        const unsigned int hash = HashPolicy::Hash(key);
        result = 0;
        if (allocator.entries) {
            const Entry* entry = &allocator.entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result != 0;
    }

    unsigned int unknown00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* sentinel;
    unsigned int minimumSize;
    typename Traits::Allocator allocator;
};

template<class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    void Set(const Key& key, const Value& value, unsigned int hash) {
        NoOpPreviousValueFunctor ignore;
        while (!SetAt(allocator.entries, hash, key, value, ignore))
            Rehash();
    }
private:
    void Rehash();
};

union FlexCollisionGeometry
{
    uint8_t unknown000[0x10];
};

namespace NVFlex {

namespace timer {
class CPU;
}

template <class T>
class Timer
{
public:
    Timer(const char* name);
    ~Timer();

    const char* name;
    double enterTime;
    bool myTimerOff;
};

// src: PC_PDB_2019 0x14026ad90
class PinnedArrayAllocator
{
public:
    bool Allocate(unsigned int count, unsigned int itemSize);
    bool Reallocate(unsigned int minCount, unsigned int frontCount, unsigned int shiftCount, unsigned int backCount, unsigned int itemSize);
    void* QBuffer() { return pBuffer; }
    const void* QBuffer() const { return pBuffer; }
    unsigned int QAllocSize() const { return uiAllocSize; }

    void* pBuffer;
    unsigned int uiAllocSize;
};

// src: PC_PDB_2019 0x140279ac0
struct CollisionObjectInfo
{
    unsigned int ng;
    unsigned int ns;
    unsigned int g0;
    unsigned int s0;
    unsigned int idx;
    hknpBodyId bodyId;
    bool keepInCache;
    bool isStatic;
};

struct Quaternion { float x, y, z, w; };
struct Triangle;

}   // namespace NVFlex

// BSTArray_inst.h omits the iterators, indexing and SetSize needed here.
// Reuse the kit allocator and base, with the operations used by Add.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct ConstIterator
    {
        ConstIterator(const T* value) : element(value) {}

        const T* element;

        const T& operator*() const { return *element; }
        ConstIterator& operator++() { ++element; return *this; }
        bool operator!=(const ConstIterator& other) const { return element != other.element; }
    };

    unsigned int QSize() const { return size; }
    T* QBuffer() { return static_cast<T*>(Allocator::QBuffer()); }
    const T* QBuffer() const { return static_cast<const T*>(Allocator::QBuffer()); }

    ConstIterator begin() const { return ConstIterator(QSize() == 0 ? 0 : QBuffer()); }
    ConstIterator end() const { return ConstIterator(QSize() == 0 ? 0 : QBuffer() + QSize()); }

    T& operator[](unsigned int index) { return QBuffer()[index]; }

    bool SetSize(unsigned int count);
    void Clear() { if (QBuffer()) size = 0; }
    // Q14: Model the inlined SetSize paths separately from the calls above.
    // The zero case clears the live range before committing the new count.
    bool Resize(unsigned int newSize)
    {
        if (newSize == 0)
        {
            if (QBuffer() != 0)
                size = 0;
        }
        else if (newSize != size)
        {
            if (newSize > Allocator::QAllocSize())
            {
                bool result = Allocator::QAllocSize() == 0
                    ? Allocator::Allocate(newSize, sizeof(T))
                    : Allocator::Reallocate(newSize, size, 0, 0, sizeof(T));
                if (!result)
                    return false;
            }
            if (newSize > size)
            {
                T* items = QBuffer();
                for (unsigned int i = size; i < newSize; ++i)
                    new (&items[i]) T;
            }
            else
            {
                T* items = QBuffer();
                for (unsigned int i = newSize; i < size; ++i)
                    items[i].~T();
            }
        }
        size = newSize;
        return true;
    }
};

namespace NVFlex {
typedef BSTScatterTableEntry<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage> BodyEntry;
typedef BSTScatterTableTraits<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BodyEntry>, 8> BodyTraits;

struct BodyMap {
    uint64_t unknown00;
    BSTScatterTableBase<BodyTraits> table;
};
static_assert(sizeof(BodyMap) == 0x30, "body map");
static_assert(sizeof(CollisionObjectInfo) == 0x1c, "collision record");

// Destruction helper for an occupied body-map entry.
void FUN_14025bca0(hknpBodyId*, unsigned int*);

class CollisionGeometryCache {
public:
    void Add(const BSTArray<hknpBodyId, BSTArrayHeapAllocator>& bodiesToAdd);
private:
    BSTArray<CollisionObjectInfo, BSTArrayHeapAllocator> objectInfoArray;
    BodyMap objectMap;
    unsigned char meshMaps[0xa8 - 0x48]; // meshMap and meshUsage are unused here.
    BSTArray<Triangle, PinnedArrayAllocator> triangleIndices;
    BSTArray<NiPoint3, PinnedArrayAllocator> triangleVertices;
    BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> shapeGeometries;
    BSTArray<int, PinnedArrayAllocator> shapeFlags;
    BSTArray<int, PinnedArrayAllocator> shapeOffsets;
    BSTArray<NiPoint4, PinnedArrayAllocator> shapeAabbMins;
    BSTArray<NiPoint4, PinnedArrayAllocator> shapeAabbMaxs;
    BSTArray<NiPoint4, PinnedArrayAllocator> shapePositions;
    BSTArray<Quaternion, PinnedArrayAllocator> shapeRotations;
    BSTArray<NiPoint4, PinnedArrayAllocator> shapePrevPositions;
    BSTArray<Quaternion, PinnedArrayAllocator> shapePrevRotations;
    int updateCounter;
};

// src: PC_PDB_2019 0x140255670
void CollisionGeometryCache::Add(const BSTArray<hknpBodyId, BSTArrayHeapAllocator>& bodiesToAdd)
{
    static_assert(sizeof(CollisionGeometryCache) == 0x1b8, "cache");
    static_assert(offsetof(CollisionGeometryCache, objectMap) == 0x18, "object map");
    static_assert(offsetof(CollisionGeometryCache, shapeGeometries) == 0xd8, "geometries");
    static_assert(offsetof(CollisionGeometryCache, shapeOffsets) == 0x108, "offsets");
    static_assert(offsetof(CollisionObjectInfo, keepInCache) == 0x18, "retention flag");

    // The two longer phase labels contain the original doubled "Add".
    Timer<timer::CPU> t("NVFlex::CollisionGeometryCache::Add");
    unsigned int numTrimmed = 0;

    {
        Timer<timer::CPU> t2("NVFlex::CollisionGeometryCache::AddAdd::Mark As Keep");
        for (hknpBodyId bodyId : bodiesToAdd)
        {
            unsigned int index;
            if (objectMap.table.GetAt(bodyId, index))
                objectInfoArray[index].keepInCache = true;
        }
    }

    unsigned int numGeometries = shapeGeometries.QSize();
    unsigned int numShapes = shapeFlags.QSize();
    unsigned int numObjects = objectInfoArray.QSize();

    {
        Timer<timer::CPU> t2("Add::Trim");
        // Q14: The explicit positive test preserves the initial count loads.
        while (numObjects > 0)
        {
            unsigned int i = numObjects - 1;
            const CollisionObjectInfo& tail = objectInfoArray[i];
            if (tail.keepInCache)
            {
                numGeometries = tail.g0 + tail.ng;
                numShapes = tail.s0 + tail.ns;
                objectInfoArray.SetSize(numObjects);
                shapeGeometries.SetSize(numGeometries);
                shapeFlags.SetSize(numShapes);
                shapeOffsets.SetSize(numShapes);
                shapeAabbMins.SetSize(numShapes);
                shapeAabbMaxs.SetSize(numShapes);
                shapePositions.SetSize(numShapes);
                shapeRotations.SetSize(numShapes);
                shapePrevPositions.SetSize(numShapes);
                shapePrevRotations.SetSize(numShapes);
                break;
            }
            ++numTrimmed;
            numObjects = i;
        }
        if (!numObjects)
        {
            numGeometries = 0;
            numShapes = 0;
            objectInfoArray.Clear();
            shapeGeometries.Clear();
            shapeFlags.Clear();
            shapeOffsets.Clear();
            shapeAabbMins.Clear();
            shapeAabbMaxs.Clear();
            shapePositions.Clear();
            shapeRotations.Clear();
            shapePrevPositions.Clear();
            shapePrevRotations.Clear();
        }
    }

    unsigned int numRemoved = 0;
    unsigned int geometryShift = 0;
    unsigned int shapeShift = 0;
    {
        Timer<timer::CPU> t2("Add::Compact");
        unsigned int compactIndex = 0;
        while (compactIndex < numObjects - numRemoved)
        {
            CollisionObjectInfo& first = objectInfoArray[compactIndex + numRemoved];
            if (!first.keepInCache)
            {
                // Trimming left a retained object at the end, so a gap always
                // precedes a nonempty run. Move that run as a single block.
                unsigned int gapIndex = compactIndex + numRemoved;
                unsigned int geometryBegin = first.g0 - geometryShift;
                unsigned int shapeBegin = first.s0 - shapeShift;
                unsigned int nextGeometry = 0;
                unsigned int nextShape = 0;
                unsigned int firstKeptIndex = gapIndex + 1;
                for (; firstKeptIndex < numObjects; ++firstKeptIndex) {
                    const CollisionObjectInfo& next = objectInfoArray[firstKeptIndex];
                    if (next.keepInCache == true) {
                        nextGeometry = next.g0;
                        nextShape = next.s0;
                        break;
                    }
                }
                // Q14: Keep these cumulative adjustments in this order for MSVC 2012.
                geometryShift = nextGeometry - geometryBegin;
                numRemoved = firstKeptIndex - compactIndex;
                shapeShift = nextShape - shapeBegin;
                unsigned int lastIndex = firstKeptIndex;
                for (; lastIndex < numObjects && objectInfoArray[lastIndex].keepInCache; ++lastIndex)
                {
                    objectInfoArray[lastIndex].keepInCache = false;
                    objectInfoArray[lastIndex].idx -= numRemoved;
                    unsigned int entryShapeCount = objectInfoArray[lastIndex].ns;
                    unsigned int entryShapeBegin = objectInfoArray[lastIndex].s0;
                    for (unsigned int shapeIndex = 0; shapeIndex < entryShapeCount; ++shapeIndex)
                        shapeOffsets[entryShapeBegin + shapeIndex] -= geometryShift;
                    objectInfoArray[lastIndex].g0 -= geometryShift;
                    objectInfoArray[lastIndex].s0 -= shapeShift;
                }
                unsigned int numMoved = lastIndex - firstKeptIndex;
                unsigned int geometryCount = objectInfoArray[lastIndex - 1].g0
                    - objectInfoArray[firstKeptIndex].g0 + objectInfoArray[lastIndex - 1].ng;
                unsigned int shapeCount = objectInfoArray[lastIndex - 1].s0
                    - objectInfoArray[firstKeptIndex].s0 + objectInfoArray[lastIndex - 1].ns;
                if (numMoved != 0)
                    memmove_s(&objectInfoArray[compactIndex], numMoved * sizeof(CollisionObjectInfo),
                              &objectInfoArray[firstKeptIndex], numMoved * sizeof(CollisionObjectInfo));
                if (geometryCount != 0)
                    memmove_s(&shapeGeometries[geometryBegin], geometryCount * sizeof(FlexCollisionGeometry),
                              &shapeGeometries[nextGeometry], geometryCount * sizeof(FlexCollisionGeometry));
                if (shapeCount != 0)
                {
                    memmove_s(&shapeFlags[shapeBegin], shapeCount * sizeof(int),
                              &shapeFlags[nextShape], shapeCount * sizeof(int));
                    memmove_s(&shapeOffsets[shapeBegin], shapeCount * sizeof(int),
                              &shapeOffsets[nextShape], shapeCount * sizeof(int));
                    memmove_s(&shapeAabbMins[shapeBegin], shapeCount * sizeof(NiPoint4),
                              &shapeAabbMins[nextShape], shapeCount * sizeof(NiPoint4));
                    memmove_s(&shapeAabbMaxs[shapeBegin], shapeCount * sizeof(NiPoint4),
                              &shapeAabbMaxs[nextShape], shapeCount * sizeof(NiPoint4));
                    memmove_s(&shapePositions[shapeBegin], shapeCount * sizeof(NiPoint4),
                              &shapePositions[nextShape], shapeCount * sizeof(NiPoint4));
                    memmove_s(&shapeRotations[shapeBegin], shapeCount * sizeof(Quaternion),
                              &shapeRotations[nextShape], shapeCount * sizeof(Quaternion));
                    memmove_s(&shapePrevPositions[shapeBegin], shapeCount * sizeof(NiPoint4),
                              &shapePrevPositions[nextShape], shapeCount * sizeof(NiPoint4));
                    memmove_s(&shapePrevRotations[shapeBegin], shapeCount * sizeof(Quaternion),
                              &shapePrevRotations[nextShape], shapeCount * sizeof(Quaternion));
                }
                compactIndex = lastIndex - numRemoved;
            }
            else
            {
                first.keepInCache = false;
                ++compactIndex;
            }
        }
    }

    if (numRemoved != 0)
    {
        // Q14: Subtract the object count last so its result supplies the zero test.
        numShapes -= shapeShift;
        numGeometries -= geometryShift;
        numObjects -= numRemoved;
        objectInfoArray.Resize(numObjects);
        shapeGeometries.Resize(numGeometries);
        shapeFlags.Resize(numShapes);
        shapeOffsets.Resize(numShapes);
        shapeAabbMins.Resize(numShapes);
        shapeAabbMaxs.Resize(numShapes);
        shapePositions.Resize(numShapes);
        shapeRotations.SetSize(numShapes);
        shapePrevPositions.Resize(numShapes);
        shapePrevRotations.SetSize(numShapes);
    }

    if (numRemoved != 0 || numTrimmed != 0)
    {
        Timer<timer::CPU> t2("NVFlex::CollisionGeometryCache::AddAdd::RebuildObjectMap");
        BSTScatterTableBase<BodyTraits>& table = objectMap.table;
        BodyEntry* entry = table.allocator.entries;
        if (entry) {
            unsigned int count = table.capacity;
            while (count) {
                --count;
                if (entry->next) {
                    FUN_14025bca0(&entry->key, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        } else table.capacity = 0;
        table.freeCount = table.capacity;
        table.lastFree = table.capacity;
        // Q14: The map takes its value by reference. A separate copy lets
        // the compiler keep the loop counter in a register across SetAt.
        for (unsigned int i = 0, index = 0; i < objectInfoArray.QSize(); index = ++i) {
            const hknpBodyId& key = objectInfoArray[i].bodyId;
            table.Set(key, index, BodyTraits::HashPolicy::Hash(key));
        }
    }
}
} // namespace NVFlex
}   // namespace f4m_140255670
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
