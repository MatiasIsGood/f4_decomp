// src/f4staging/f4blk_142630000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>
#include <utility>
#include <vector>
#include <new>

// @f4 0x14263a170
namespace f4m_14263a170 {
// src: PDB 1.10.155

int FUN_14259b790(const void* apFirst, const void* apSecond, size_t auiCount);

namespace bnet {
	namespace _impl {
		class FixedString10 {
		public:
			char* m_pFirst;
			char* m_pLast;
			char* m_pEnd;
			size_t m_uiLength;
			char m_acBuffer[10];

			const char* GetData() const { return m_pEnd == m_pFirst ? m_acBuffer : m_pFirst; }

			bool operator<(const FixedString10& arOther) const
			{
				return FUN_14259b790(GetData(), arOther.GetData(), std::min(m_uiLength + 1, arOther.m_uiLength + 1)) < 0;
			}
		};
	}
}

typedef bnet::_impl::FixedString10 FixedStringT;

void FUN_14263b140(FixedStringT* apLeft, FixedStringT* apRight);

void FUN_14263a170(FixedStringT* apFirst, FixedStringT* apMid, FixedStringT* apLast)
{
	if (*apMid < *apFirst)
		FUN_14263b140(apMid, apFirst);
	if (*apLast < *apMid) {
		FUN_14263b140(apLast, apMid);
		if (*apMid < *apFirst)
			FUN_14263b140(apMid, apFirst);
	}
}
}   // namespace f4m_14263a170

// @f4 0x14263a2b0
namespace f4m_14263a2b0 {
struct Entry_14263a2b0 {
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28;
};
void FUN_14263a170(Entry_14263a2b0*, Entry_14263a2b0*, Entry_14263a2b0*);

void FUN_14263a2b0(Entry_14263a2b0* first, Entry_14263a2b0* middle, Entry_14263a2b0* last)
{
    if (last - first > 40) {
        __int64 step = (last - first + 1) / 8;
        FUN_14263a170(first, first + step, first + 2 * step);
        FUN_14263a170(middle - step, middle, middle + step);
        FUN_14263a170(last - 2 * step, last - step, last);
        FUN_14263a170(first + step, middle, last - step);
    } else {
        FUN_14263a170(first, middle, last);
    }
}
}   // namespace f4m_14263a2b0

// @f4 0x14263a3b0
namespace f4m_14263a3b0 {
extern void (*DAT_1465a34c0)(void*);

template<class Char> struct DynamicCharacters {
    Char* first;
    Char* last;
    Char* limit;

    void Release() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
    DynamicCharacters& operator=(DynamicCharacters&& source) {
        if (this != &source) {
            Release();
            first = source.first;
            last = source.last;
            limit = source.limit;
            source.first = nullptr;
            source.last = nullptr;
            source.limit = nullptr;
        }
        return *this;
    }
};
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class Char, size_t N, bool Expand, bool Terminate, class Alloc>
class FixedString {
public:
    DynamicCharacters<Char> heap;
    size_t length;
    Char local[N];
    private:
    void Append(const Char*, size_t);
public:
    size_t Capacity() const { return heap.limit - heap.first; }
    const Char* Data() const { return Capacity() ? heap.first : local; }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    FixedString& operator=(FixedString&& source) {
        Clear();
        if (source.Capacity()) {
            heap = std::move(source.heap);
            length = source.length;
        } else {
            Append(source.Data(), source.length);
        }
        source.Clear();
        return *this;
    }
};
}}}
typedef bnet::_impl::_detail::FixedString<char, 10, true, true, bnet::_impl::StdAllocator<char> > String;
static_assert(sizeof(String) == 48, "fixed string stride");


// src: the ten-character append helper and the backward traversal in the target.
String* FUN_14263a3b0(String* first, String* last, String* destinationEnd)
{
    while (first != last)
        *--destinationEnd = std::move(*--last);
    return destinationEnd;
}
}   // namespace f4m_14263a3b0

// @f4 0x14263a4a0
namespace f4m_14263a4a0 {
struct Buffer;
struct BufferLess;

void FUN_1425926e0(Buffer* dest, Buffer* source);
void FUN_142594330(Buffer* dest, const char* data, size_t size);
void FUN_142639a30(Buffer* first, ptrdiff_t hole, ptrdiff_t count, BufferLess* less);

// Growable byte buffer with a small inline store.
struct Buffer
{
    char* data;          // 0x00
    char* cursor;        // 0x08
    char* end;           // 0x10
    size_t size;         // 0x18
    char inlineData[16]; // 0x20

    // Bytes of heap storage owned; zero while the inline store is in use.
    ptrdiff_t HeapCapacity() const { return end - data; }

    // Empties the buffer, keeping its storage.
    void Clear()
    {
        size = 0;
        inlineData[0] = 0;
        cursor = data;
    }
};

// Moves the first element of a heap out into value and restores the heap
// over the remaining range.
void FUN_14263a4a0(Buffer* first, Buffer* last, Buffer* value, BufferLess* less)
{
    value->Clear();
    if (first->HeapCapacity())
    {
        FUN_1425926e0(value, first);
        value->size = first->size;
    }
    else
    {
        FUN_142594330(value, first->inlineData, first->size);
    }
    first->Clear();
    FUN_142639a30(first, 0, last - first, less);
}
}   // namespace f4m_14263a4a0

// @f4 0x14263a690
namespace f4m_14263a690 {
extern void (*DAT_1465a34c0)(void* memory);

template <class T>
struct HeapAllocator : std::allocator<T>
{
    template <class U> struct rebind { typedef HeapAllocator<U> other; };
    HeapAllocator() {}
    template <class U> HeapAllocator(const HeapAllocator<U>&) {}
    void deallocate(T* memory, size_t) { DAT_1465a34c0(memory); }
};

// Growable character buffer with a small inline store, used as a heap element.
struct SmallBuffer
{
    std::vector<char, HeapAllocator<char> > heapStore;
    uint64_t length;
    char local[16];

    const char* Data() const { return heapStore.capacity() != 0 ? heapStore.data() : local; }

    void Reset()
    {
        length = 0;
        local[0] = 0;
        heapStore.clear();
    }

    SmallBuffer& operator=(SmallBuffer&& other);
};

void FUN_142594330(SmallBuffer* buffer, const char* text, uint64_t length);
int FUN_14259b790(const char* lhs, const char* rhs, uint64_t count);

inline SmallBuffer& SmallBuffer::operator=(SmallBuffer&& other)
{
    Reset();
    if (other.heapStore.capacity() != 0) {
        heapStore = std::move(other.heapStore);
        length = other.length;
    } else {
        FUN_142594330(this, other.local, other.length);
    }
    other.Reset();
    return *this;
}

inline bool operator<(const SmallBuffer& lhs, const SmallBuffer& rhs)
{
    return FUN_14259b790(lhs.Data(), rhs.Data(), std::min(lhs.length + 1, rhs.length + 1)) < 0;
}

// Sift a value up from the hole toward the top of a binary heap (std::_Push_heap).
void FUN_14263a690(SmallBuffer* heap, int64_t hole, int64_t top, SmallBuffer* value)
{
    for (int64_t parent = (hole - 1) / 2; top < hole && heap[parent] < *value; parent = (hole - 1) / 2) {
        heap[hole] = static_cast<SmallBuffer&&>(heap[parent]);
        hole = parent;
    }
    heap[hole] = static_cast<SmallBuffer&&>(*value);
}
}   // namespace f4m_14263a690

// @f4 0x14263a870
namespace f4m_14263a870 {
// src: PDB 1.10.155

int FUN_14259b790(const void* apFirst, const void* apSecond, size_t auiCount);

namespace bnet {
	namespace _impl {
		class FixedString10 {
		public:
			char* m_pFirst;
			char* m_pLast;
			char* m_pEnd;
			size_t m_uiLength;
			char m_acBuffer[10];

			const char* GetData() const { return m_pEnd == m_pFirst ? m_acBuffer : m_pFirst; }

			bool operator<(const FixedString10& arOther) const
			{
				return FUN_14259b790(GetData(), arOther.GetData(), std::min(m_uiLength + 1, arOther.m_uiLength + 1)) < 0;
			}
		};
	}
}

typedef bnet::_impl::FixedString10 FixedStringT;

std::pair<FixedStringT*, FixedStringT*> FUN_14263ab00(FixedStringT* apFirst, FixedStringT* apLast);
void FUN_14263a020(FixedStringT* apFirst, FixedStringT* apLast, __int64* apDiff, FixedStringT* apValue);
void FUN_14263aa10(FixedStringT* apFirst, FixedStringT* apLast);
void FUN_142639c90(FixedStringT* apFirst, FixedStringT* apLast, FixedStringT* apValue);

void FUN_14263a870(FixedStringT* apFirst, FixedStringT* apLast, __int64 aiIdeal)
{
	__int64 iCount;
	for (; 32 < (iCount = apLast - apFirst) && 0 < aiIdeal;) {
		std::pair<FixedStringT*, FixedStringT*> kMid = FUN_14263ab00(apFirst, apLast);
		aiIdeal /= 2;
		aiIdeal += aiIdeal / 2;
		if (kMid.first - apFirst < apLast - kMid.second) {
			FUN_14263a870(apFirst, kMid.first, aiIdeal);
			apFirst = kMid.second;
		} else {
			FUN_14263a870(kMid.second, apLast, aiIdeal);
			apLast = kMid.first;
		}
	}
	if (32 < iCount) {
		if (1 < apLast - apFirst)
			FUN_14263a020(apFirst, apLast, 0, 0);
		FUN_14263aa10(apFirst, apLast);
	} else if (1 < iCount) {
		FUN_142639c90(apFirst, apLast, 0);
	}
}
}   // namespace f4m_14263a870

// @f4 0x14263aa10
namespace f4m_14263aa10 {
// A 48-byte heap element (its layout is used only by the pop step).
struct HeapEntry
{
    char m_pad[0x30];
};

// The pop step; its third argument is the value-type tag pointer (always null), as in the standard library's heap code.
void FUN_14263a560(HeapEntry* first, HeapEntry* last, HeapEntry* valueTypeTag);

// src: reasoned name (std::_Sort_heap shape): pops the heap's top to the back until one element is left.
void SortHeapEntries(HeapEntry* first, HeapEntry* last)
{
    for (; 1 < last - first; --last)
        FUN_14263a560(first, last, 0);
}
}   // namespace f4m_14263aa10

// @f4 0x14263aab0
namespace f4m_14263aab0 {
struct Tag
{
};
void FUN_14263af20(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_14263aab0(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_14263af20(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_14263aab0

// @f4 0x14263ab00
namespace f4m_14263ab00 {
// src: PDB 1.10.155 - bnet::_impl::FixedString<10,1,1,StdAllocator<char> >
struct GameString
{
    char* m_begin;        // m_dynamicBuffer._Myfirst, 0x00
    char* m_last;         // m_dynamicBuffer._Mylast, 0x08
    char* m_end;          // m_dynamicBuffer._Myend, 0x10
    size_t m_length;      // 0x18
    char m_buffer[16];    // 0x20

    const char* data() const { return m_end == m_begin ? m_buffer : m_begin; }
    size_t size() const { return m_length; }
};

extern "C"
{
    int FUN_14259b790(const char* a, const char* b, size_t count);
    void FUN_14263a2b0(GameString* first, GameString* mid, GameString* last);
    void FUN_14263b140(GameString* a, GameString* b);
}

// src: PDB 1.10.155 - the sort predicate compares string contents.
struct StringLess
{
    bool operator()(const GameString& a, const GameString& b) const
    {
        return FUN_14259b790(a.data(), b.data(),
                    (std::min)(a.size() + 1, b.size() + 1)) < 0;
    }
};

// src: PDB 1.10.155 - std::_Unguarded_partition for FixedString iterators.
void FUN_14263ab00(std::pair<GameString*, GameString*>* result,
                   GameString* first, GameString* last)
{
    GameString* mid = first + (last - first) / 2;
    FUN_14263a2b0(first, mid, last - 1);
    GameString* pfirst = mid;
    GameString* plast = pfirst + 1;
    StringLess pred;

    while (first < pfirst && !pred(*(pfirst - 1), *pfirst)
                          && !pred(*pfirst, *(pfirst - 1)))
        --pfirst;

    while (plast < last && !pred(*plast, *pfirst)
                        && !pred(*pfirst, *plast))
        ++plast;

    GameString* gfirst = plast;
    GameString* glast = pfirst;

    for (;;)
    {
        for (; gfirst < last; ++gfirst)
        {
            if (!pred(*pfirst, *gfirst))
            {
                if (pred(*gfirst, *pfirst))
                    break;
                GameString* swapWith = plast++;
                FUN_14263b140(swapWith, gfirst);
            }
        }

        for (; first < glast; --glast)
        {
            if (!pred(*(glast - 1), *pfirst))
            {
                if (pred(*pfirst, *(glast - 1)))
                    break;
                FUN_14263b140(--pfirst, glast - 1);
            }
        }

        if (glast == first && gfirst == last)
        {
            result->first = pfirst;
            result->second = plast;
            return;
        }

        if (glast == first)
        {
            if (plast != gfirst)
                FUN_14263b140(pfirst, plast);
            ++plast;
            GameString* swapLast = gfirst;
            GameString* swapFirst = pfirst;
            ++pfirst;
            ++gfirst;
            FUN_14263b140(swapFirst, swapLast);
        }
        else if (gfirst == last)
        {
            if (--glast != --pfirst)
                FUN_14263b140(glast, pfirst);
            FUN_14263b140(pfirst, --plast);
        }
        else
        {
            FUN_14263b140(gfirst++, --glast);
        }
    }
}
}   // namespace f4m_14263ab00

// @f4 0x14263af20
namespace f4m_14263af20 {
void FUN_14262bc20(void* dst, void* src);
extern "C" void FUN_14258ad90(void* alloc, void* elem);

struct Elem_14263af20 {
    uint8_t data[0x30];
    __forceinline Elem_14263af20(Elem_14263af20& other) { FUN_14262bc20(this, &other); }
};

struct Alloc_14263af20 {
    void destroy(Elem_14263af20* p) { FUN_14258ad90(this, p); }
};

Elem_14263af20* FUN_14263af20(Elem_14263af20* first, Elem_14263af20* last, Elem_14263af20* dest, Alloc_14263af20& alloc) {
    Elem_14263af20* next = dest;
    try {
        for (; first != last; ++dest, ++first) {
            ::new (static_cast<void*>(dest)) Elem_14263af20(*first);
        }
    } catch (...) {
        for (; next != dest; ++next) {
            alloc.destroy(next);
        }
        throw;
    }
    return dest;
}
}   // namespace f4m_14263af20

// @f4 0x14263af80
namespace f4m_14263af80 {
// FUN_14263af80: passes its four arguments on to FUN_14263af20 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_14263af80 {
};

void FUN_14263af20(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_14263af80 a_tag);

void FUN_14263af80(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_14263af80 tag;
    FUN_14263af20(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_14263af80

// @f4 0x14263afd0
namespace f4m_14263afd0 {
// src: placeholder name FUN_14263afd0 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_14262bc20(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_14262bc20(this, &other); }
};

void FUN_14263afd0(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_14263afd0
