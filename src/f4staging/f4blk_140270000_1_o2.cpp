// src/f4staging/f4blk_140270000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include <algorithm>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1402714c0
namespace f4m_1402714c0 {
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long* lpFrequency);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long* lpPerformanceCount);
extern "C" double DAT_142c68010;
extern "C" long long DAT_1458e1388;
extern "C" long long DAT_1458e1398;
extern "C" double DAT_1458e1390;

extern "C" void FUN_1402714c0()
{
    QueryPerformanceFrequency(&DAT_1458e1388);
    QueryPerformanceCounter(&DAT_1458e1398);
    double freq = static_cast<double>(DAT_1458e1388);
    double result = DAT_142c68010 / freq;
    float f = static_cast<float>(result);
    DAT_1458e1390 = static_cast<double>(f);
}
}   // namespace f4m_1402714c0

// @f4 0x140271510
namespace f4m_140271510 {
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(int64_t* frequency);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(int64_t* count);

extern bool DAT_1458e1380;           // timer initialised
extern int64_t DAT_1458e1388;        // counter frequency
extern double DAT_1458e1390;         // seconds per counter tick
extern int64_t DAT_1458e1398;        // counter value at initialisation
extern const double DAT_142c68010;   // 1.0

// Seconds elapsed since the first call, from the high-resolution performance counter.
double FUN_140271510()
{
    if (!DAT_1458e1380)
    {
        DAT_1458e1380 = true;
        QueryPerformanceFrequency(&DAT_1458e1388);
        QueryPerformanceCounter(&DAT_1458e1398);
        DAT_1458e1390 = static_cast<float>(DAT_142c68010 / static_cast<double>(DAT_1458e1388));
    }
    int64_t now;
    QueryPerformanceCounter(&now);
    return static_cast<double>(now - DAT_1458e1398) * DAT_1458e1390;
}
}   // namespace f4m_140271510

// @f4 0x1402715e0
namespace f4m_1402715e0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402715e0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402715e0

// @f4 0x140271660
namespace f4m_140271660 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140271660(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140271660

// @f4 0x1402716f0
namespace f4m_1402716f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402716f0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402716f0

// @f4 0x140271740
namespace f4m_140271740 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140271740(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140271740

// @f4 0x1402717c0
namespace f4m_1402717c0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402717c0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402717c0

// @f4 0x1402717e0
namespace f4m_1402717e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1402717e0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402717e0

// @f4 0x140271850
namespace f4m_140271850 {
void FUN_140271850(const char** strings, ptrdiff_t hole, ptrdiff_t count, const char* const& value)
{
    const ptrdiff_t top = hole;
    ptrdiff_t rightChild = 2 * hole + 2;
    for (; rightChild < count; rightChild = 2 * rightChild + 2)
    {
        if (strcmp(strings[rightChild], strings[rightChild - 1]) < 0)
            --rightChild;
        strings[hole] = strings[rightChild];
        hole = rightChild;
    }

    if (rightChild == count)
    {
        strings[hole] = strings[count - 1];
        hole = count - 1;
    }

    for (ptrdiff_t parent = (hole - 1) / 2; top < hole; parent = (hole - 1) / 2)
    {
        if (strcmp(strings[parent], value) >= 0)
            break;
        strings[hole] = strings[parent];
        hole = parent;
    }

    strings[hole] = value;
}
}   // namespace f4m_140271850

// @f4 0x140271950
namespace f4m_140271950 {
// FUN_140271950: allocates room for a_count 8-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140271950 {
    uint64_t unk00;  // 00
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140271950(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140271950* FUN_140271950(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140271950) < a_count ||
               (block = HeapAllocate_140271950(a_count * sizeof(Item_140271950))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140271950*>(block);
}
}   // namespace f4m_140271950

// @f4 0x1402719f0
namespace f4m_1402719f0 {
struct compCharStar
{
	bool operator()(char const* a, char const* b) const
	{
		return strcmp(a, b) < 0;
	}
};

// src: PC_PDB_2019 0x1402719f0
template void std::_Insertion_sort1<char const**, compCharStar, char const*>(char const**, char const**, compCharStar, char const**);
}   // namespace f4m_1402719f0

// @f4 0x140271b20
namespace f4m_140271b20 {
struct CompCharStar_140271b20 {};
extern void FUN_1402719f0(const char** first, const char** last, CompCharStar_140271b20 predicate, const char*);

void FUN_140271b20(const char** first, const char** last, CompCharStar_140271b20 predicate)
{
    FUN_1402719f0(first, last, predicate, 0);
}
}   // namespace f4m_140271b20

// @f4 0x140271b40
namespace f4m_140271b40 {
// std::_Make_heap over const char*, sifting timer names with a strcmp comparator.
void FUN_140271b40(const char** first, const char** last, __int64* formal)	// src: PDB 1.10.155
{
	(void)formal;
	__int64 bottom = last - first;
	for (__int64 hole = bottom / 2; hole > 0; )
	{
		--hole;
		const char* value = first[hole];

		__int64 top = hole;
		__int64 second = hole;
		__int64 idx = 2 * hole + 2;
		for (; idx < bottom; idx = 2 * idx + 2)
		{
			if (strcmp(first[idx], first[idx - 1]) < 0)
				--idx;
			first[second] = first[idx];
			second = idx;
		}
		if (idx == bottom)
		{
			first[second] = first[bottom - 1];
			second = bottom - 1;
		}

		for (__int64 parent = (second - 1) / 2;
			top < second && strcmp(first[parent], value) < 0;
			parent = (second - 1) / 2)
		{
			first[second] = first[parent];
			second = parent;
		}
		first[second] = value;
	}
}
}   // namespace f4m_140271b40

// @f4 0x140271c80
namespace f4m_140271c80 {
// Median-of-three C-string helper matching std::_Med3 with strcmp comparator.
void FUN_140271c80(const char** first, const char** mid, const char** last)
{
    if (strcmp(*mid, *first) < 0)
    {
        const char* tmp = *mid;
        *mid = *first;
        *first = tmp;
    }
    if (strcmp(*last, *mid) < 0)
    {
        const char* tmp = *last;
        *last = *mid;
        *mid = tmp;
        if (strcmp(*mid, *first) < 0)
        {
            const char* tmp2 = *mid;
            *mid = *first;
            *first = tmp2;
        }
    }
}
}   // namespace f4m_140271c80

// @f4 0x140271d50
namespace f4m_140271d50 {
// src: reasoned name unknown; kept as the placeholder.
// Median-of-nine pivot selection for sorting C strings (the standard library's _Median shape).

struct CStringLess140271d50
{
    bool caseSensitive;
};

void FUN_140271c80(const char** first, const char** mid, const char** last, CStringLess140271d50 pred);

void FUN_140271d50(const char** first, const char** mid, const char** last, CStringLess140271d50 pred)
{
    CStringLess140271d50 local = pred;
    if (40 < last - first)
    {
        size_t step = (last - first + 1) / 8;
        FUN_140271c80(first, first + step, first + 2 * step, local);
        FUN_140271c80(mid - step, mid, mid + step, local);
        FUN_140271c80(last - 2 * step, last - step, last, local);
        FUN_140271c80(first + step, mid, last - step, local);
    }
    else
    {
        FUN_140271c80(first, mid, last, local);
    }
}
}   // namespace f4m_140271d50

// @f4 0x140271e50
namespace f4m_140271e50 {
// src: copies eight-byte entries and returns the start of the destination range.
uint64_t* CopyEntriesBackward_140271e50(const uint64_t* first, const uint64_t* last, uint64_t* destEnd)
{
    return std::copy_backward(first, last, destEnd);
}
}   // namespace f4m_140271e50

// @f4 0x140271e80
namespace f4m_140271e80 {
// src: copies eight-byte entries and returns the start of the destination range.
uint64_t* CopyEntriesBackward_140271e80(const uint64_t* first, const uint64_t* last, uint64_t* destEnd)
{
    return std::copy_backward(first, last, destEnd);
}
}   // namespace f4m_140271e80

// @f4 0x140271eb0
namespace f4m_140271eb0 {
uint64_t FUN_140271850(uint64_t, uint32_t, uint64_t, uint64_t, uint8_t);

uint64_t FUN_140271eb0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 - 0x8);
    outputValue1 = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg2 - 0x8) = value3;
    const uint64_t callResult1 = FUN_140271850(arg1, 0, static_cast<uint64_t>((static_cast<int64_t>(((arg2 - arg1) - 8)) >> 3)), reinterpret_cast<uintptr_t>(&outputValue1), static_cast<uint8_t>(arg3));
    return callResult1;
}
}   // namespace f4m_140271eb0

// @f4 0x140271ef0
namespace f4m_140271ef0 {
// The by-value flag argument.  src: reasoned name
struct Flag
{
    uint8_t v;   // +0x00
};

// Sorts the range with the comparator and reports a flag.  src: reasoned name
extern "C" void FUN_140271850(uint64_t* begin, int64_t start, int64_t count, void* cmp, uint8_t flag);

// Copies the first element to the output and sorts the range.  src: reasoned name
void FUN_140271ef0(uint64_t* begin, uint64_t* end, uint64_t* out, void* cmp, Flag flag)
{
    *out = *begin;
    FUN_140271850(begin, 0, end - begin, cmp, flag.v);
}
}   // namespace f4m_140271ef0

// @f4 0x140271f20
namespace f4m_140271f20 {
extern void FUN_140271850(void*, int, int64_t, void*, uint8_t);

void FUN_140271f20(uint64_t* p1, uint64_t* p2, uint8_t flag)
{
    uint64_t hdr = p2[-1];
    p2[-1] = p1[0];
    int64_t cnt = ((char*)p2 - (char*)p1 - 8) >> 3;
    FUN_140271850(p1, 0, cnt, &hdr, flag);
}
}   // namespace f4m_140271f20

// @f4 0x140271f70
namespace f4m_140271f70 {
// Max-heap upward sift helper matching std::_Push_heap with strcmp comparator.
void FUN_140271f70(const char** first, __int64 hole, __int64 top, const char*&& val)
{
    for (__int64 idx = (hole - 1) / 2; top < hole && strcmp(first[idx], val) < 0; idx = (hole - 1) / 2)
    {
        first[hole] = first[idx];
        hole = idx;
    }
    first[hole] = val;
}
}   // namespace f4m_140271f70
