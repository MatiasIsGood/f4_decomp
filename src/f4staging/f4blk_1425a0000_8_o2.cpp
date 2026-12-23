// src/f4staging/f4blk_1425a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <algorithm>
#include <utility>
#include <stdint.h>

// @f4 0x1425a8070
namespace f4m_1425a8070 {
extern "C" void FUN_1425a83d0(void* self, void* end, void* r8, uint32_t r9d, uint64_t zero);

extern "C" void FUN_1425a8070(void* self, void* rdx, uint32_t* r8)
{
    uint64_t count = *reinterpret_cast<uint64_t*>(self);
    uint32_t value = *r8;
    void* end = reinterpret_cast<uint8_t*>(self) + 8 + (count << 4);
    void* start = reinterpret_cast<uint8_t*>(self) + 8;
    FUN_1425a83d0(start, end, rdx, value, 0);
}
}   // namespace f4m_1425a8070

// @f4 0x1425a80c0
namespace f4m_1425a80c0 {
// A two-word value.
struct WordPair
{
    uint64_t first;
    uint64_t second;  // 0x08

    WordPair(const WordPair& other) : first(other.first), second(other.second) {}
};

// Copy-constructs a pair in place (null storage yields null).
WordPair* FUN_1425a80c0(void* storage, const WordPair& value)
{
    return new (storage) WordPair(value);
}
}   // namespace f4m_1425a80c0

// @f4 0x1425a80e0
namespace f4m_1425a80e0 {
struct Owner {
    int64_t count;
    void FUN_1425a80e0(uint8_t* flagPtr);
};

void FUN_1425a89c0(uint8_t* __restrict first, uint8_t* last, int64_t count, uint32_t flag);

void Owner::FUN_1425a80e0(uint8_t* flagPtr)
{
    int64_t count = this->count;
    uint8_t flag = *flagPtr;
    auto t1 = (uint8_t*)this;
    uint8_t* last = (t1 + (count << 4)) + 8;
    uint8_t* first = 8 + (uint8_t*)this;
    int64_t n = (last - first) >> 4;
    FUN_1425a89c0(first, last, n, flag);
}
}   // namespace f4m_1425a80e0

// @f4 0x1425a8110
namespace f4m_1425a8110 {
struct HeapEntry_1425a8110
{
    uint64_t unk00;                     
    uint64_t unk08;                     
};

int FUN_14259b780(uint64_t first, uint64_t second);

void FUN_1425a8110(HeapEntry_1425a8110* heap, int64_t hole, int64_t count, HeapEntry_1425a8110* value)
{
    int64_t child = 2 * (hole + 1);
    int64_t top = hole;
    while (child < count)
    {
        if (FUN_14259b780(heap[child].unk00, heap[child - 1].unk00) < 0)
            --child;
        heap[hole] = heap[child];
        hole = child;
        child = 2 * (hole + 1);
    }
    if (child == count)
    {
        heap[hole] = heap[count - 1];
        hole = count - 1;
    }
    int64_t parent = (hole - 1) / 2;
    while (top < hole)
    {
        if (FUN_14259b780(heap[parent].unk00, value->unk00) >= 0)
            break;
        heap[hole] = heap[parent];
        hole = parent;
        parent = (hole - 1) / 2;
    }
    heap[hole] = *value;
}
}   // namespace f4m_1425a8110

// @f4 0x1425a8290
namespace f4m_1425a8290 {
typedef struct { void* key; void* value; } SortEntry;
extern "C" int FUN_14259b780(void*, void*);
typedef struct {
    bool operator()(SortEntry const& a, SortEntry const& b) const {
        return FUN_14259b780(a.key, b.key) < 0;
    }
} SortPred;
// src: MSVC 2012 <algorithm> _Insertion_sort1
// src: reasoned from the target's insertion-sort body
template void std::_Insertion_sort1<SortEntry*, SortPred, SortEntry>(SortEntry*, SortEntry*, SortPred, SortEntry*);
}   // namespace f4m_1425a8290

// @f4 0x1425a83a0
namespace f4m_1425a83a0 {
struct Reference { void *value; };
void FUN_1425a8290(void *a, void *b, void *c, bool flag);

void FUN_1425a83a0(void *a, Reference unused, void *c)
{
    FUN_1425a8290(a, unused.value, c, false);
}
}   // namespace f4m_1425a83a0

// @f4 0x1425a83d0
namespace f4m_1425a83d0 {
struct StringEntry {
    const char* key;
    const char* value;
};

int FUN_14259b780(const char* left, const char* right);

struct CompareField {
    int32_t offset;

    bool operator()(const StringEntry& entry, const char* name) const
    {
        const char* bytes = reinterpret_cast<const char*>(&entry);
        const char* field = *reinterpret_cast<const char* const*>(bytes + offset);
        return FUN_14259b780(field, name) < 0;
    }
};

const StringEntry* FUN_1425a83d0(const StringEntry* first, const StringEntry* last,
                                 const char* const& name, CompareField compare)
{
    ptrdiff_t count = last - first;
    while (count > 0) {
        const ptrdiff_t half = count / 2;
        const StringEntry* middle = first + half;
        if (compare(*middle, name)) {
            first = middle + 1;
            count -= half + 1;
        } else {
            count = half;
        }
    }
    return first;
}
}   // namespace f4m_1425a83d0

// @f4 0x1425a8460
namespace f4m_1425a8460 {
// src: PDB 1.10.155 -- std::_Make_heap<Pair*, __int64, Pair, Lambda>
struct Pair_1425a8460
{
    uint64_t key;
    uint64_t value;
};

extern "C" int FUN_14259b780(uint64_t left, uint64_t right);

void FUN_1425a8460(Pair_1425a8460* first, Pair_1425a8460* last)
{
    typedef Pair_1425a8460 T;
    typedef intptr_t Diff;
    Diff bottom = last - first;
    for (Diff hole = bottom / 2; 0 < hole; )
    {
        --hole;
        T* position = first + hole;
        T val = *position;
        Diff top = hole;
        Diff idx = 2 * hole + 2;
        Diff h = hole;
        for (; idx < bottom; idx = 2 * idx + 2)
        {
            if (FUN_14259b780(first[idx].key, first[idx - 1].key) < 0)
                --idx;
            first[h] = first[idx];
            h = idx;
        }
        if (idx == bottom)
        {
            first[h] = first[bottom - 1];
            h = bottom - 1;
        }
        Diff anc = (h - 1) / 2;
        for (; top < h && FUN_14259b780(first[anc].key, val.key) < 0; anc = (h - 1) / 2)
        {
            first[h] = first[anc];
            h = anc;
        }
        first[h] = val;
    }
}
}   // namespace f4m_1425a8460

// @f4 0x1425a8600
namespace f4m_1425a8600 {
int32_t FUN_14259b780(const void* a_lhs, const void* a_rhs);  // compare keys

struct SortPair
{
	const void* key;    // 00
	void*       value;  // 08
};

inline bool KeyLess(const SortPair& a_lhs, const SortPair& a_rhs)
{
	return FUN_14259b780(a_lhs.key, a_rhs.key) < 0;
}

void FUN_1425a8600(SortPair* a_first, SortPair* a_mid, SortPair* a_last)
{
	if (KeyLess(*a_mid, *a_first))
		std::swap(*a_mid, *a_first);
	if (KeyLess(*a_last, *a_mid)) {
		std::swap(*a_last, *a_mid);
		if (KeyLess(*a_mid, *a_first))
			std::swap(*a_mid, *a_first);
	}
}
}   // namespace f4m_1425a8600

// @f4 0x1425a86b0
namespace f4m_1425a86b0 {
// One element of the country pair table sorted by the caller: a 16-byte record.
struct StringCountryPair
{
    char m_Bytes[16];
};

// Sorting predicate the caller passes by value; its one byte of state is
// carried through every nested comparison.
struct CountryPairLess
{
    unsigned char m_Value;
};

void FUN_1425a8600(StringCountryPair* first, StringCountryPair* mid, StringCountryPair* last, CountryPairLess pred);

// Median-of-three / median-of-nine pivot selection for small-table quicksort.
// src: PDB 1.10.155
void FUN_1425a86b0(StringCountryPair* first, StringCountryPair* mid, StringCountryPair* last, CountryPairLess pred)
{
    if (40 < last - first)
    {
        // median of nine: sample three elements at each eighth of the range
        size_t step = (last - first + 1) / 8;
        FUN_1425a8600(first, first + step, first + 2 * step, pred);
        FUN_1425a8600(mid - step, mid, mid + step, pred);
        FUN_1425a8600(last - 2 * step, last - step, last, pred);
        FUN_1425a8600(first + step, mid, last - step, pred);
    }
    else
    {
        FUN_1425a8600(first, mid, last, pred);
    }
}
}   // namespace f4m_1425a86b0

// @f4 0x1425a8800
namespace f4m_1425a8800 {
uint64_t FUN_1425a8110(uint64_t, uint32_t, uint64_t, uint64_t, uint8_t);

uint64_t FUN_1425a8800(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 - 0x10);
    localState1.value1 = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 - 0x8);
    localState1.value2 = value3;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg2 - 0x10) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg2 - 0x8) = value7;
    const uint64_t callResult1 = FUN_1425a8110(arg1, 0, static_cast<uint64_t>((static_cast<int64_t>(((arg2 - arg1) - 16)) >> 4)), reinterpret_cast<uintptr_t>(&localState1), static_cast<uint8_t>(arg3));
    return callResult1;
}
}   // namespace f4m_1425a8800

// @f4 0x1425a8850
namespace f4m_1425a8850 {
// A 16-byte element.
struct Element_1425a8850
{
    void* unk00;
    void* unk08;
};

// A comparison functor passed by value.
struct Less_1425a8850
{
    bool unused;
};

void FUN_1425a8110(Element_1425a8850* first, int start, int64_t count, void* d, Less_1425a8850 pred);

// Copies the first element out, then processes the range.
void FUN_1425a8850(Element_1425a8850* first, Element_1425a8850* last, Element_1425a8850* out, void* d, Less_1425a8850 pred)
{
    *out = *first;
    FUN_1425a8110(first, 0, last - first, d, pred);
}
}   // namespace f4m_1425a8850

// @f4 0x1425a8890
namespace f4m_1425a8890 {
// A heap element holds a country string plus its associated data. // src: PDB 1.10.155
struct CountryStringPair {
    __int64 value0;
    __int64 value1;
};

// Stateless comparison functor captured by the caller. // src: PDB 1.10.155
struct CountryPairComparator {
    char state;
};

extern "C" void FUN_1425a8110(CountryStringPair* first, __int64 holeIndex, __int64 bottom,
                              CountryStringPair* value, CountryPairComparator comp);

// std::_Pop_heap_0 over country/string pairs: move the last element to the root and sift it down.
// src: PDB 1.10.155
void FUN_1425a8890(CountryStringPair* first, CountryStringPair* last, CountryPairComparator comp,
                   CountryStringPair* result)
{
    CountryStringPair value;
    value = last[-1];
    last[-1] = *first;
    FUN_1425a8110(first, 0, ((char*)last - (char*)first - 16) >> 4, &value, comp);
}
}   // namespace f4m_1425a8890

// @f4 0x1425a88f0
namespace f4m_1425a88f0 {
// Compares a heap entry with the inserted element.  src: reasoned name
extern "C" int FUN_14259b780(void* aEntry, void* aValue);

// A 16-byte priority-queue entry.
// src: reasoned name
struct HeapEntry
{
    void* m_pField0;  // +0x00
    void* m_pField8;  // +0x08
};

// Sifts the element up the binary heap from the given position.
// src: reasoned name
void FUN_1425a88f0(HeapEntry* aHeap, long long aIndex, long long aFirst, const HeapEntry* aItem)
{
    long long parent = (aIndex - 1) / 2;
    while (aFirst < aIndex)
    {
        if (FUN_14259b780(aHeap[parent].m_pField0, aItem->m_pField0) >= 0)
            break;
        aHeap[aIndex] = aHeap[parent];
        aIndex = parent;
        parent = (parent - 1) / 2;
    }
    aHeap[aIndex] = *aItem;
}
}   // namespace f4m_1425a88f0

// @f4 0x1425a89c0
namespace f4m_1425a89c0 {
struct SortEntry {
    uint64_t uiKey;
    uint64_t uiValue;
};

struct SortPredicate {
};

struct SortRange {
    SortEntry* first;
    SortEntry* second;
};

SortRange FUN_1425a8bd0(SortEntry* apFirst, SortEntry* apLast, SortPredicate aPred);                               // std::_Unguarded_partition
void FUN_1425a8290(SortEntry* apFirst, SortEntry* apLast, SortPredicate aPred, SortEntry*);                        // std::_Insertion_sort1
void FUN_1425a8460(SortEntry* apFirst, SortEntry* apLast, SortPredicate aPred, int64_t*, SortEntry*);              // std::_Make_heap
void FUN_1425a8b10(SortEntry* apFirst, SortEntry* apLast, SortPredicate aPred);                                    // std::sort_heap

inline void MakeHeap(SortEntry* apFirst, SortEntry* apLast, SortPredicate aPred) {
    if (1 < apLast - apFirst)
        FUN_1425a8460(apFirst, apLast, aPred, 0, 0);
}

// std::_Sort<SortEntry*, __int64, SortPredicate>: introsort (quicksort, heap sort after too many divisions, insertion sort for small ranges).
void FUN_1425a89c0(SortEntry* apFirst, SortEntry* apLast, int64_t aiIdeal, SortPredicate aPred) {
    int64_t iCount;
    for (; 32 < (iCount = apLast - apFirst) && 0 < aiIdeal;) {
        SortRange kMid = FUN_1425a8bd0(apFirst, apLast, aPred);
        aiIdeal /= 2, aiIdeal += aiIdeal / 2;
        if (kMid.first - apFirst < apLast - kMid.second) {
            FUN_1425a89c0(apFirst, kMid.first, aiIdeal, aPred);
            apFirst = kMid.second;
        } else {
            FUN_1425a89c0(kMid.second, apLast, aiIdeal, aPred);
            apLast = kMid.first;
        }
    }
    if (32 < iCount) {
        MakeHeap(apFirst, apLast, aPred);
        FUN_1425a8b10(apFirst, apLast, aPred);
    } else if (1 < iCount) {
        FUN_1425a8290(apFirst, apLast, aPred, 0);
    }
}
}   // namespace f4m_1425a89c0

// @f4 0x1425a8b10
namespace f4m_1425a8b10 {
// FUN_1425a8b10: 156 bytes.
// src: bnet::FixedVector assign-with-move helper (reasoned from disasm + sibling FUN_1425a8fe0).
typedef struct { unsigned __int64 a, b; } Elem;
typedef struct { unsigned char f; } FB;
extern "C" void FUN_1425a8110(Elem*, void*, __int64, Elem*, unsigned char);

void FUN_1425a8b10(Elem* dst, Elem* src, FB flag)
{
    __int64 n = (char*)src - (char*)dst;
    if ((n & 0xfffffffffffffff0LL) > 0x10)
    {
        Elem* tail = src - 1;
        auto call = [&](Elem* t) { FUN_1425a8110(dst, 0, (n - 0x10) >> 4, t, flag.f); };
        for (;;)
        {
            Elem tmp = *tail;
            *tail = *dst;
            call(&tmp);
            --tail;
            n = (char*)tail - (char*)dst + sizeof(Elem);
            if ((n & 0xfffffffffffffff0LL) <= 0x10) break;
        }
    }
}
}   // namespace f4m_1425a8b10

// @f4 0x1425a8ec0
namespace f4m_1425a8ec0 {
void* FUN_1425a8ec0(void* value)
{
    return value;
}
}   // namespace f4m_1425a8ec0

// @f4 0x1425a8ed0
namespace f4m_1425a8ed0 {
void* FUN_1425a8ed0(void* value)
{
    return value;
}
}   // namespace f4m_1425a8ed0

// @f4 0x1425a8ee0
namespace f4m_1425a8ee0 {
// Returns its argument unchanged.
void* FUN_1425a8ee0(void* object)
{
    return object;
}
}   // namespace f4m_1425a8ee0

// @f4 0x1425a8ef0
namespace f4m_1425a8ef0 {
struct Pair_1425a8ef0 {
    void* first;
    void* second;
};

// Swaps the contents of the two pairs.
void FUN_1425a8ef0(Pair_1425a8ef0* left, Pair_1425a8ef0* right)
{
    Pair_1425a8ef0 saved = *left;
    *left = *right;
    *right = saved;
}
}   // namespace f4m_1425a8ef0

// @f4 0x1425a8f10
namespace f4m_1425a8f10 {
void FUN_1425a83d0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_1425a8f10(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_1425a83d0(auiArg0, auiArg1, auiArg2, auiArg3, 0);
}
}   // namespace f4m_1425a8f10

// @f4 0x1425a8f30
namespace f4m_1425a8f30 {
uint64_t FUN_1425a8460(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);

uint64_t FUN_1425a8f30(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (static_cast<int64_t>(((arg2 - arg1) & 0xfffffffffffffff0ULL)) <= static_cast<int64_t>(16)) {
        return ((arg2 - arg1) & 0xfffffffffffffff0ULL);
    }
    const uint64_t callResult1 = FUN_1425a8460(arg1, arg2, arg3, 0, 0);
    return callResult1;
}
}   // namespace f4m_1425a8f30

// @f4 0x1425a8f90
namespace f4m_1425a8f90 {
struct FUN_1425a8f90_Element
{
    uint64_t a;
    uint64_t b;
};

struct FUN_1425a8f90_Less
{
    uint8_t unused;
};

void FUN_1425a89c0(FUN_1425a8f90_Element* first, FUN_1425a8f90_Element* last, ptrdiff_t count, FUN_1425a8f90_Less pred);

// Reasoned: std::sort-style entry: sorts the range with the element count.
void FUN_1425a8f90(FUN_1425a8f90_Element* first, FUN_1425a8f90_Element* last, FUN_1425a8f90_Less pred)
{
    FUN_1425a89c0(first, last, last - first, pred);
}
}   // namespace f4m_1425a8f90

// @f4 0x1425a8fb0
namespace f4m_1425a8fb0 {
// FUN_1425a8fb0: a sort entry point: passes the range and the (empty) comparison object on to FUN_1425a8b10. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1425a8fb0 {
};

void FUN_1425a8b10(void* a_first, void* a_last, Less_1425a8fb0 a_pred);

void FUN_1425a8fb0(void* a_first, void* a_last, Less_1425a8fb0 a_pred)
{
    FUN_1425a8b10(a_first, a_last, a_pred);
}
}   // namespace f4m_1425a8fb0

// @f4 0x1425a8fe0
namespace f4m_1425a8fe0 {
// src: PC_PDB_2019 0x1425a8fe0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1425a8fe0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1425a8fe0();
};

void FUN_1425ab7e0(void* apThis);

FixedVectorImpl2_1425a8fe0::FixedVectorImpl2_1425a8fe0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1425ab7e0(this);
}
}   // namespace f4m_1425a8fe0
