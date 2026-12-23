// src/f4staging/f4blk_141200000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x1412001e0
namespace f4m_1412001e0 {
// A reference-counted object (count at +8).  src: reasoned name
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    volatile long refCount;
};

// A counted pointer that starts empty.  src: reasoned name
struct RefPtr {
    RefCounted* object;
    RefPtr() : object(0) {}
    ~RefPtr()
    {
        RefCounted* o = object;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->DeleteThis(1);
    }
};

// Three words passed by value.  src: reasoned name
struct Triple {
    void* a;
    void* b;
    void* c;
};

struct Request_1412001e0;
void FUN_14120e110(Request_1412001e0* request) throw();
void FUN_141211b30(Request_1412001e0* request) throw();

// A request object built around the caller's triple.  src: reasoned name
struct Request_1412001e0 {
    char unknown00[0x68];
    Triple triple;

    Request_1412001e0(const Triple& t) { FUN_14120e110(this); triple.a = t.a; triple.b = t.b; triple.c = t.c; }
    ~Request_1412001e0() { FUN_141211b30(this); }
};

// The result pointer and the request it is filled from.  src: reasoned name
struct PendingCall_1412001e0 {
    RefPtr result;
    Request_1412001e0 request;
    PendingCall_1412001e0(const Triple& t) : request(t) {}
};

// src: reasoned name
struct Owner_1412001e0;
void* FUN_1411fdd10(Owner_1412001e0* owner, RefPtr* out, void* arg, void* extra) throw();

// src: reasoned name
struct Owner_1412001e0 {
    void* FUN_1412001e0(void* unused, const Triple* triple, void* arg, void* extra);
};

// Runs the request with a fresh result pointer.
void* Owner_1412001e0::FUN_1412001e0(void* unused, const Triple* triple, void* arg, void* extra)
{
    PendingCall_1412001e0 call(*triple);
    return FUN_1411fdd10(this, &call.result, arg, extra);
}
}   // namespace f4m_1412001e0

// @f4 0x141200290
namespace f4m_141200290 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_141200290(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_141200290

// @f4 0x1412002e0
namespace f4m_1412002e0 {
struct KeyedEntry
{
    void* object;
    uint16_t key;
    uint16_t state;
    uint32_t flags;
    void* context;
};

struct EntryArray
{
    KeyedEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};

uint32_t FUN_1412002e0(const EntryArray* array, const uint16_t& key, uint32_t start)
{
    const uint32_t missing = uint32_t(-1);
    const uint32_t count = array->count;
    uint32_t result = missing;
    uint32_t index = start;
    if (index < count)
    {
        do
        {
            if (result != missing)
                break;
            if (array->entries[index].key == key)
                result = index;
            ++index;
        } while (index < count);
    }
    return result;
}
}   // namespace f4m_1412002e0

// @f4 0x141200330
namespace f4m_141200330 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_141200330(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_141200330

// @f4 0x141200380
namespace f4m_141200380 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh) {
        if (iFound != -1) {
            return iFound;
        }
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, arArray[iMid]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x141200380
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor)
{
    bool arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class NiPoint3 { public: float x, y, z; };
template<class A, class B, class C>
struct BSTTuple3 { A First; B Second; C Third; };
typedef BSTTuple3<unsigned, float, NiPoint3> SearchKey;
struct ComparePathSamplesByIndex_0e6d9710 {
    int operator()(const SearchKey& lhs, const SearchKey& rhs) const {
        if (lhs.First > rhs.First) return 1;
        return lhs.First < rhs.First ? -1 : 0;
    }
};
template <> unsigned int FindFirstGreaterEqualSorted<SearchKey, ComparePathSamplesByIndex_0e6d9710, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>& arr, const SearchKey& key, const ComparePathSamplesByIndex_0e6d9710& cmp) {
    bool found = false;
    return FindFirstGreaterEqualSortedImpl(arr, key, cmp, found);
}
}   // namespace f4m_141200380

// @f4 0x141200410
namespace f4m_141200410 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, arArray[iMid]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x141200410
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class NiPoint3 { public: float x, y, z; };
template<class A, class B, class C>
struct BSTTuple3 { A First; B Second; C Third; };
typedef BSTTuple3<unsigned, float, NiPoint3> SearchKey;
struct ComparePathSamplesByIndex {
    int operator()(const SearchKey& lhs, const SearchKey& rhs) const {
        if (lhs.First > rhs.First) return 1;
        return lhs.First < rhs.First ? -1 : 0;
    }
};
template <> unsigned int FindFirstGreaterEqualSorted<SearchKey, ComparePathSamplesByIndex, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>& arr, const SearchKey& key, const ComparePathSamplesByIndex& cmp, bool& found) {
    found = false;
    return FindFirstGreaterEqualSortedImpl(arr, key, cmp, found);
}
}   // namespace f4m_141200410

// @f4 0x1412004b0
namespace f4m_1412004b0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, arArray[iMid]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x1412004b0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class NiPoint3 { public: float x, y, z; };
template<class A, class B, class C>
struct BSTTuple3 { A First; B Second; C Third; };
typedef BSTTuple3<unsigned, float, NiPoint3> SearchKey;
struct CompareIndexToPathSample {
    int operator()(const unsigned& lhs, const SearchKey& rhs) const {
        if (lhs > rhs.First) return 1;
        return lhs < rhs.First ? -1 : 0;
    }
};
template <> unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareIndexToPathSample, BSTArrayHeapAllocator, unsigned>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>& arr, const unsigned& key, const CompareIndexToPathSample& cmp, bool& found) {
    found = false;
    return FindFirstGreaterEqualSortedImpl(arr, key, cmp, found);
}
}   // namespace f4m_1412004b0

// @f4 0x141200550
namespace f4m_141200550 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, arArray[iMid]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x141200550
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class NiPoint3 { public: float x, y, z; };
template<class A, class B, class C>
struct BSTTuple3 { A First; B Second; C Third; };
typedef BSTTuple3<unsigned, float, NiPoint3> SearchKey;
struct CompareIndexToPathSample_a795d787 {
    int operator()(const unsigned& lhs, const SearchKey& rhs) const {
        if (lhs > rhs.First) return 1;
        return lhs < rhs.First ? -1 : 0;
    }
};
template <> unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareIndexToPathSample_a795d787, BSTArrayHeapAllocator, unsigned>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>& arr, const unsigned& key, const CompareIndexToPathSample_a795d787& cmp, bool& found) {
    found = false;
    return FindFirstGreaterEqualSortedImpl(arr, key, cmp, found);
}
}   // namespace f4m_141200550

// @f4 0x1412005f0
namespace f4m_1412005f0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, arArray[iMid]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x1412005f0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class NiPoint3 { public: float x, y, z; };
template<class A, class B, class C>
struct BSTTuple3 { A First; B Second; C Third; };
typedef BSTTuple3<unsigned, float, NiPoint3> SearchKey;
struct CompareIndexToPathSample_ca754c72 {
    int operator()(const unsigned& lhs, const SearchKey& rhs) const {
        if (lhs > rhs.First) return 1;
        return lhs < rhs.First ? -1 : 0;
    }
};
template <> unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareIndexToPathSample_ca754c72, BSTArrayHeapAllocator, unsigned>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>& arr, const unsigned& key, const CompareIndexToPathSample_ca754c72& cmp, bool& found) {
    found = false;
    return FindFirstGreaterEqualSortedImpl(arr, key, cmp, found);
}
}   // namespace f4m_1412005f0

// @f4 0x141200700
namespace f4m_141200700 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    // Field names inferred from the allocator layout.
    ScrapHeap* pScrapHeap;
    void* pData;
    unsigned int uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->pData)[index];
    }
};

class NiPoint3 {
public:
    float x, y, z;
};

template <class T, class U>
struct BSTTuple {
    T First;
    U Second;
};

namespace TupleUtils {
template <class T, class U>
struct SecondObjectSortingFunctor {
    int operator()(const BSTTuple<T, U>& left, const BSTTuple<T, U>& right) const {
        if (left.Second > right.Second)
            return 1;
        if (right.Second > left.Second)
            return -1;
        return 0;
    }
};
}

// src: PC_PDB_2019 0x141200700
template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue,
                                         const Functor& arFunctor, bool& arbFoundExact)
{
    unsigned int found = 0xffffffffu;
    arbFoundExact = false;
    if (!arArray.size) {
        found = 0;
    } else {
        int low = 0;
        int high = arArray.size - 1;
        while (low <= high && found == 0xffffffffu) {
            int mid = low + ((high - low) >> 1);
            int comparison = arFunctor(arValue, arArray[mid]);
            if (comparison < 0)
                high = mid - 1;
            else if (comparison > 0)
                low = mid + 1;
            else {
                found = mid;
                arbFoundExact = true;
            }
        }
        if (found == 0xffffffffu)
            found = low;
    }
    return found;
}

typedef BSTTuple<NiPoint3, float> PointValue;
typedef TupleUtils::SecondObjectSortingFunctor<NiPoint3, float> PointComparator;

template unsigned int FindFirstGreaterEqualSorted<PointValue, PointComparator, BSScrapArrayAllocator, PointValue>(
    const BSTArray<PointValue, BSScrapArrayAllocator>&, const PointValue&, const PointComparator&, bool&);
}   // namespace f4m_141200700

// @f4 0x141200790
namespace f4m_141200790 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** DAT_145a5cf50;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_32c8a2a219b1fdc69cd024a29cf67a37_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest32c8a2a219b1fdc69cd024a29cf67a37 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = DAT_145a5cf50[shape.type][other.type](shape, other);
        if (hit != shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_32c8a2a219b1fdc69cd024a29cf67a37_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_141200790(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_141200790<ShapeTest32c8a2a219b1fdc69cd024a29cf67a37>(ShapeTest32c8a2a219b1fdc69cd024a29cf67a37& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_141200790

// @f4 0x141200860
namespace f4m_141200860 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** DAT_145a5cf50;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_8f07616015e2699c64109663fa452f38_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest8f07616015e2699c64109663fa452f38 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = DAT_145a5cf50[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_8f07616015e2699c64109663fa452f38_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_141200860(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_141200860<ShapeTest8f07616015e2699c64109663fa452f38>(ShapeTest8f07616015e2699c64109663fa452f38& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_141200860

// @f4 0x141200b00
namespace f4m_141200b00 {
class CombatPathingGoalPolicyFollow;
class CombatPathingSearchPolicyStandard;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

namespace BSCRC32 {
enum ForceCaseMode { kPreserveCase };
unsigned int GenerateCRC(unsigned int& crc, const char* __restrict text, ForceCaseMode mode, unsigned int seed);
}

extern unsigned int DAT_145a59514;
extern unsigned int DAT_145a59518;

class CombatPathBuilderStandard {
public:
    static unsigned int GetClassType() {
        if (!(DAT_145a59518 & 1)) {
            DAT_145a59518 |= 1;
            unsigned int crc;
            BSCRC32::GenerateCRC(crc, "CombatPathBuilderStandard", BSCRC32::kPreserveCase, 0);
            return DAT_145a59514 = crc;
        }
        return DAT_145a59514;
    }
};

namespace CombatPathBuilderUtilities {
template <class Request> unsigned int GetBuilderType(Request* request);

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard> FollowRequest;

// src: PC_PDB_2019 0x141200b00
template <>
unsigned int GetBuilderType<const FollowRequest>(const FollowRequest* request) {
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(request) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return CombatPathBuilderStandard::GetClassType();
    return CombatPathBuilderStandard::GetClassType();
}
}
}   // namespace f4m_141200b00

// @f4 0x141200b60
namespace f4m_141200b60 {
extern int DAT_145a59518;
extern int DAT_145a59514;
void FUN_141b10470(void*, const char*, int, int);

int FUN_141200b60()
{
    if ((DAT_145a59518 & 1) == 0)
    {
        DAT_145a59518 = DAT_145a59518 | 1;
        int result;
        FUN_141b10470(&result, "CombatPathBuilderStandard", 0, 0);
        DAT_145a59514 = result;
    }
    return DAT_145a59514;
}
}   // namespace f4m_141200b60

// @f4 0x141200bb0
namespace f4m_141200bb0 {
class CombatPathingTypeSink
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual bool WriteTypeID(uint32_t typeID);
};

extern uint32_t DAT_145ada9ac;
extern uint32_t DAT_145ada9a8;
void FUN_141b10470(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicyFollow": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicyFollowType(CombatPathingTypeSink* sink)
{
    uint32_t typeID;
    if (!(DAT_145ada9ac & 1)) {
        DAT_145ada9ac |= 1;
        typeID = 0;
        FUN_141b10470(&typeID, "CombatPathingGoalPolicyFollow", nullptr, nullptr);
        DAT_145ada9a8 = typeID;
    }
    sink->WriteTypeID(DAT_145ada9a8);
}
}   // namespace f4m_141200bb0

// @f4 0x141200c20
namespace f4m_141200c20 {
template <class A, class B, class C> struct BSTTuple3 { A first; B second; C third; };
typedef BSTTuple3<unsigned int, float, NiPoint3> Tuple_141200c20;

template <class T> struct BSTArray_141200c20
{
    T* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    const T& operator[](unsigned int auiIndex) const { return pData[auiIndex]; }
};

struct Lambda_141200c20
{
    int operator()(const unsigned int& arValue, const Tuple_141200c20& arItem) const
    {
        if (arValue > arItem.first)
            return 1;
        return (arValue < arItem.first) ? -1 : 0;
    }
};

unsigned int FUN_141200c20(const BSTArray_141200c20<Tuple_141200c20>& arArray, const unsigned int& arValue, const Lambda_141200c20& arFunctor)
{
    unsigned int uiIndex = 0xFFFFFFFF;
    bool bFound = false;
    int iLow = 0;
    if (arArray.uiSize == 0)
    {
        uiIndex = 0;
    }
    else
    {
        int iHigh = arArray.uiSize - 1;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iResult = arFunctor(arValue, arArray[iMid]);
            if (iResult > 0)
                iLow = iMid + 1;
            else if (iResult < 0)
                iHigh = iMid - 1;
            else
            {
                uiIndex = iMid;
                bFound = true;
            }
        }
        if (uiIndex == 0xFFFFFFFF)
            uiIndex = iLow;
    }
    return bFound ? uiIndex : 0xFFFFFFFF;
}
}   // namespace f4m_141200c20

// @f4 0x141200cc0
namespace f4m_141200cc0 {
template <class A, class B, class C> struct BSTTuple3 { A first; B second; C third; };
typedef BSTTuple3<unsigned int, float, NiPoint3> Tuple_141200cc0;

template <class T> struct BSTArray_141200cc0
{
    T* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    const T& operator[](unsigned int auiIndex) const { return pData[auiIndex]; }
};

struct Lambda_141200cc0
{
    int operator()(const unsigned int& arValue, const Tuple_141200cc0& arItem) const
    {
        if (arValue > arItem.first)
            return 1;
        return (arValue < arItem.first) ? -1 : 0;
    }
};

unsigned int FUN_141200cc0(const BSTArray_141200cc0<Tuple_141200cc0>& arArray, const unsigned int& arValue, const Lambda_141200cc0& arFunctor)
{
    unsigned int uiIndex = 0xFFFFFFFF;
    bool bFound = false;
    int iLow = 0;
    if (arArray.uiSize == 0)
    {
        uiIndex = 0;
    }
    else
    {
        int iHigh = arArray.uiSize - 1;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iResult = arFunctor(arValue, arArray[iMid]);
            if (iResult > 0)
                iLow = iMid + 1;
            else if (iResult < 0)
                iHigh = iMid - 1;
            else
            {
                uiIndex = iMid;
                bFound = true;
            }
        }
        if (uiIndex == 0xFFFFFFFF)
            uiIndex = iLow;
    }
    return bFound ? uiIndex : 0xFFFFFFFF;
}
}   // namespace f4m_141200cc0

// @f4 0x141200d60
namespace f4m_141200d60 {
struct Tuple3Item
{
    uint32_t key;
    float weight;
    float x;
    float y;
    float z;
};

struct Tuple3Array
{
    Tuple3Item* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
    uint32_t pad14;
};

struct CompareFunctor
{
    int32_t operator()(const uint32_t& a, const Tuple3Item& b) const
    {
        return (a > b.key) ? 1 : ((a < b.key) ? -1 : 0);
    }
};

uint32_t FUN_141200d60(const Tuple3Array& arArray, const uint32_t& arValue, const CompareFunctor& arFunctor)
{
    bool found = false;
    uint32_t index = 0xFFFFFFFF;
    int32_t low = 0;

    if (arArray.size == 0)
    {
        index = 0;
    }
    else
    {
        int32_t high = static_cast<int32_t>(arArray.size) - 1;
        while (low <= high && index == 0xFFFFFFFF)
        {
            int32_t mid = low + ((high - low) >> 1);
            int32_t cmp = arFunctor(arValue, arArray.data[static_cast<uint32_t>(mid)]);
            if (cmp > 0)
            {
                low = mid + 1;
            }
            else if (cmp < 0)
            {
                high = mid - 1;
            }
            else
            {
                index = static_cast<uint32_t>(mid);
                found = true;
            }
        }
        if (index == 0xFFFFFFFF)
        {
            index = static_cast<uint32_t>(low);
        }
    }

    return found ? index : 0xFFFFFFFF;
}
}   // namespace f4m_141200d60

// @f4 0x141200e00
namespace f4m_141200e00 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FUN_141200380(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void FUN_14122c550(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t FUN_141200e00(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FUN_141200380(entries, entry, compare);
    if (index != -1)
        FUN_14122c550(entries, index, entry);
    return index;
}
}   // namespace f4m_141200e00

// @f4 0x141200e40
namespace f4m_141200e40 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FUN_141200690(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void FUN_14122c5f0(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t FUN_141200e40(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FUN_141200690(entries, entry, compare);
    if (index != -1)
        FUN_14122c5f0(entries, index, entry);
    return index;
}
}   // namespace f4m_141200e40

// @f4 0x141200e90
namespace f4m_141200e90 {
extern char DAT_142d7ddb8;
extern char DAT_142d7ddf8;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_141221990();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141200e90(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141221990();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7ddb8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7ddf8;
    return object;
}
}   // namespace f4m_141200e90

// @f4 0x141200f50
namespace f4m_141200f50 {
extern char DAT_142d7d9e8;
extern char DAT_142d7da28;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_141102610();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141200f50(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141102610();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7d9e8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7da28;
    return object;
}
}   // namespace f4m_141200f50
