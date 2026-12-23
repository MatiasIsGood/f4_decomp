// src/f4staging/f4blk_1426b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>
#include <new>
#include <type_traits>
#include <utility>

// @f4 0x1426b3060
namespace f4m_1426b3060 {
struct Tag {
};

struct Alloc {
};

struct Iter {
    void* p;
    Iter(void* v) : p(v) {}
};

void FUN_142621120(void* first, void* last, Alloc* al, Tag t);
void* FUN_1426a4930(void* first, void* last, void* dest, Tag t);

static inline Tag Cat(const Iter& a)
{
    return *(const Tag*)&a;
}

struct Vec {
    void* first;
    void* last;

    Iter FUN_1426b3060(Iter from, Iter to);
};

Iter Vec::FUN_1426b3060(Iter from, Iter to)
{
    Alloc al;
    if (from.p == first && to.p == last) {
        Tag t = Cat(from);
        FUN_142621120(first, last, &al, t);
        last = first;
    } else if (from.p != to.p) {
        Tag t1 = Cat(from);
        void* ptr = FUN_1426a4930(to.p, last, from.p, t1);
        Tag t2 = Cat(from);
        FUN_142621120(ptr, last, &al, t2);
        last = ptr;
    }
    return from;
}
}   // namespace f4m_1426b3060

// @f4 0x1426b3120
namespace f4m_1426b3120 {
struct Entry {
    void* object;
    void (*release)(void*);
};

struct IteratorTag {};

struct Iterator : IteratorTag {
    Entry* position;
    Iterator() : position(0) {}
    Iterator(Entry* start) : position(start) {}
};

struct EntryArray {
    Entry* first;
    Entry* last;
    Iterator FUN_1426b3120(Iterator from, Iterator to);
};

Entry* FUN_1426a4a50(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void FUN_142623e20(EntryArray* array, Entry* from, Entry* to);
void FUN_142624590(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::FUN_1426b3120(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        FUN_142624590(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = FUN_1426a4a50(to.position, last, from.position, from);
        FUN_142623e20(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace f4m_1426b3120

// @f4 0x1426b31c0
namespace f4m_1426b31c0 {
struct _Elem_1426667f0 {
    uint8_t dummy;
};

struct EmptyTag {};

void FUN_142623e80(void* self, _Elem_1426667f0* first, _Elem_1426667f0* last);
_Elem_1426667f0* FUN_1426a4b80(_Elem_1426667f0* first, _Elem_1426667f0* last, _Elem_1426667f0* dest, EmptyTag tag);

struct VecIter {
    _Elem_1426667f0* ptr;
    VecIter(_Elem_1426667f0* p) : ptr(p) {}
};

struct Vec142666e70 {
    _Elem_1426667f0* first;
    _Elem_1426667f0* last;

    VecIter FUN_1426b31c0(VecIter f, VecIter l);
};

// src: unknown
VecIter Vec142666e70::FUN_1426b31c0(VecIter f, VecIter l) {
    if (f.ptr == first && l.ptr == last) {
        FUN_142623e80(this, first, last);
        last = first;
    } else if (f.ptr != l.ptr) {
        EmptyTag tag;
        _Elem_1426667f0* newLast = FUN_1426a4b80(l.ptr, last, f.ptr, tag);
        FUN_142623e80(this, newLast, last);
        last = newLast;
    }
    return f;
}
}   // namespace f4m_1426b31c0

// @f4 0x1426b3270
namespace f4m_1426b3270 {
struct Tag {
};

struct Alloc {
};

struct Iter {
    void* p;
    Iter(void* v) : p(v) {}
};

void FUN_142621370(void* first, void* last, Alloc* al, Tag t);
void* FUN_1426a4d30(void* first, void* last, void* dest, Tag t);

static inline Tag Cat(const Iter& a)
{
    return *(const Tag*)&a;
}

struct Vec {
    void* first;
    void* last;

    Iter FUN_1426b3270(Iter from, Iter to);
};

Iter Vec::FUN_1426b3270(Iter from, Iter to)
{
    Alloc al;
    if (from.p == first && to.p == last) {
        Tag t = Cat(from);
        FUN_142621370(first, last, &al, t);
        last = first;
    } else if (from.p != to.p) {
        Tag t1 = Cat(from);
        void* ptr = FUN_1426a4d30(to.p, last, from.p, t1);
        Tag t2 = Cat(from);
        FUN_142621370(ptr, last, &al, t2);
        last = ptr;
    }
    return from;
}
}   // namespace f4m_1426b3270

// @f4 0x1426b3330
namespace f4m_1426b3330 {
extern "C" void FUN_1426246e0(void* vec);

struct NonscalarPtrIteratorTag
{
};

extern "C" void* FUN_1426a4ef0(void* first, void* last, void* dest, NonscalarPtrIteratorTag tag);
extern "C" void FUN_142622cb0(void* note);

struct UgcReleaseNote
{
    char bytes[0x330];
};

struct NoteIterator
{
    UgcReleaseNote* ptr;
};

struct NoteVector
{
    UgcReleaseNote* first;
    UgcReleaseNote* last;
    UgcReleaseNote* capacity;

    NoteIterator FUN_1426b3330(NoteIterator first, NoteIterator last); // src: PDB 1.10.155
};

NoteIterator NoteVector::FUN_1426b3330(NoteIterator first, NoteIterator last)
{
    if (first.ptr == this->first && last.ptr == this->last)
        FUN_1426246e0(this);
    else if (first.ptr != last.ptr)
    {
        NonscalarPtrIteratorTag tag;
        UgcReleaseNote* moved = (UgcReleaseNote*)FUN_1426a4ef0(last.ptr, this->last, first.ptr, tag);
        UgcReleaseNote* end = this->last;

        for (UgcReleaseNote* node = moved; node != end; ++node)
        {
            if (node)
                FUN_142622cb0(node);
        }

        this->last = moved;
    }

    NoteIterator result;
    result.ptr = first.ptr;
    return result;
}
}   // namespace f4m_1426b3330

// @f4 0x1426b33f0
namespace f4m_1426b33f0 {
void FUN_1426b4b90(void* apThis, const char* apFormat, va_list aArgs);

void* FUN_1426b33f0(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	FUN_1426b4b90(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_1426b33f0

// @f4 0x1426b3660
namespace f4m_1426b3660 {
extern void FUN_1426afbe0(void* self, uint64_t newCap);
extern void FUN_1426274d0(void* self, const uint64_t* val);

void FUN_1426b3660(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0xa) {
            FUN_1426afbe0(self, nextCount);
            FUN_1426274d0(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        FUN_1426274d0(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace f4m_1426b3660

// @f4 0x1426b36e0
namespace f4m_1426b36e0 {
extern void FUN_1426afcd0(void* self, uint64_t newCap);
extern void FUN_1426274d0(void* self, const uint64_t* val);

void FUN_1426b36e0(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x10) {
            FUN_1426afcd0(self, nextCount);
            FUN_1426274d0(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        FUN_1426274d0(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace f4m_1426b36e0

// @f4 0x1426b3760
namespace f4m_1426b3760 {
extern void FUN_1426afdc0(void* self, uint64_t newCap);
extern void FUN_1426274d0(void* self, const uint64_t* val);

void FUN_1426b3760(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x14) {
            FUN_1426afdc0(self, nextCount);
            FUN_1426274d0(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        FUN_1426274d0(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace f4m_1426b3760

// @f4 0x1426b37e0
namespace f4m_1426b37e0 {
// FUN_1426b37e0: push_back on a vector with 25 inline slots. While the heap vector is unused, the
// value goes into the inline slots; when they run out, the contents move to the heap vector,
// which then takes the value and defines the count.

struct InlineVector
{
    void FUN_1426b37e0(void* const& a_value);
    void FUN_1426afeb0(uint64_t a_count);
    void FUN_1426274d0(void* const& a_value);

    void** first;
    void** last;
    void** end;
    uint64_t count;
    void* inlineSlots[25];
};

void InlineVector::FUN_1426b37e0(void* const& a_value)
{
    if (first == last) {
        uint64_t newCount = count + 1;
        if (newCount > 25) {
            FUN_1426afeb0(newCount);
            FUN_1426274d0(a_value);
        } else {
            new (&inlineSlots[newCount - 1]) void*(a_value);
            ++count;
            return;
        }
    } else {
        FUN_1426274d0(a_value);
    }
    count = last - first;
}
}   // namespace f4m_1426b37e0

// @f4 0x1426b3860
namespace f4m_1426b3860 {
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString {
public:
    C* first;
    C* last;
    C* limit;
    size_t size;
    C local[N];
    FixedString(FixedString&& source);
};
}
template<size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString : public _detail::FixedString<char,N,Grow,Terminate,Alloc> {
    typedef _detail::FixedString<char,N,Grow,Terminate,Alloc> Base;
public:
    FixedString(FixedString&& other) : Base(std::move(other)) {}
};
}}
typedef bnet::_impl::FixedString<128,true,true,bnet::_impl::StdAllocator<char> > Element;

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class DynamicStrings {
public:
    void FUN_142636ab0(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class DynArray_1426affa0 {
public:
    void MigrateToDynamic(size_t capacity);
    void push_back(Element&& item);
private:
    DynamicStrings dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[16];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void DynArray_1426affa0::push_back(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.FUN_142636ab0(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 16) {
            MigrateToDynamic(required);
            dynamic.FUN_142636ab0(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace f4m_1426b3860

// @f4 0x1426b3920
namespace f4m_1426b3920 {
// A 16-byte item.  src: reasoned name
struct PairItem {
    void* first;
    void* second;
};

// Appends to the heap part of a small vector.  src: reasoned name
void FUN_142630b40(void* vector, const PairItem* item);

// A vector that keeps up to 10 items inline and moves to the heap once they no longer fit.  src: reasoned name
struct SmallPairVector_1426b3920 {
    PairItem* begin;
    PairItem* end;
    PairItem* capacityEnd;
    size_t count;
    PairItem inlineItems[10];

    void FUN_1426b0080(size_t needed);
    void FUN_1426b3920(const PairItem* item);
};

// Appends an item, inline while there is room, otherwise on the heap.
void SmallPairVector_1426b3920::FUN_1426b3920(const PairItem* item)
{
    if (begin == end) {
        size_t needed = count + 1;
        if (needed > 10) {
            FUN_1426b0080(needed);
            FUN_142630b40(this, item);
            count = end - begin;
        } else {
            new (&inlineItems[needed - 1]) PairItem(*item);
            ++count;
        }
    } else {
        FUN_142630b40(this, item);
        count = end - begin;
    }
}
}   // namespace f4m_1426b3920

// @f4 0x1426b39a0
namespace f4m_1426b39a0 {
struct Item_1426b3df0 {
    unsigned __int64 storage[226];
    Item_1426b3df0(const Item_1426b3df0& source);
};
void FUN_14268f600(Item_1426b3df0*, const Item_1426b3df0*);
inline Item_1426b3df0::Item_1426b3df0(const Item_1426b3df0& source) { FUN_14268f600(this,&source); }
typedef Item_1426b3df0 Element;

template<class T> static void ConstructAt(T* destination, const Element& item) {
    new (destination) T(item);
}
class bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector {
public:
    void push_back(const Element& item);
    Element* first;
    Element* last;
    Element* limit;
};
class InlinePriceVector {
public:
    void FUN_1426b0180(size_t capacity);
    void push_back(const Element& item);
private:
    bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[8];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void InlinePriceVector::push_back(const Element& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(item);
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 8) {
            FUN_1426b0180(required);
            dynamic.push_back(item);
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), item);
            ++count;
        }
    }
}
}   // namespace f4m_1426b39a0

// @f4 0x1426b3a60
namespace f4m_1426b3a60 {
struct FixedString_1426a90a0 {
    char* first;
    char* last;
    char* limit;
    size_t size;
    char local[40];
    FixedString_1426a90a0(FixedString_1426a90a0&& source);
};
typedef FixedString_1426a90a0 Element;

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class DynamicStrings {
public:
    void FUN_1426b3ec0(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class DynArray_1426b0230 {
public:
    void MigrateToDynamic(size_t capacity);
    void push_back(Element&& item);
private:
    DynamicStrings dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[20];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void DynArray_1426b0230::push_back(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.FUN_1426b3ec0(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 20) {
            MigrateToDynamic(required);
            dynamic.FUN_1426b3ec0(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace f4m_1426b3a60

// @f4 0x1426b3b20
namespace f4m_1426b3b20 {
struct DynArrayItem_1426b3b20;

// Copy-constructs an item (0x4a0 bytes) in place.
void FUN_1426a9a50(DynArrayItem_1426b3b20* item, const DynArrayItem_1426b3b20& other);

// Item kept by the array: 0x4a0 bytes with a user copy constructor.
struct DynArrayItem_1426b3b20
{
    DynArrayItem_1426b3b20(const DynArrayItem_1426b3b20& other) { FUN_1426a9a50(this, other); }

    char data[0x4a0];    // contents not used here
};

// Appends to the heap vector (std::vector<item>::push_back).
void FUN_1426b3f90(void* vector, const DynArrayItem_1426b3b20& item);

// Small-buffer array: up to 20 items live inline; past that they move to a heap vector.
class DynArray_1426b0310
{
public:
    void MigrateToDynamic(unsigned __int64 newCount);
    void PushBack(const DynArrayItem_1426b3b20& item);

    DynArrayItem_1426b3b20* first;     // 00 heap vector (empty while the items are inline)
    DynArrayItem_1426b3b20* last;      // 08
    DynArrayItem_1426b3b20* end;       // 10
    unsigned __int64 count;            // 18
    DynArrayItem_1426b3b20 local[20];  // 20
};

// Adds one item: to the heap vector when already migrated, migrating first when the inline buffer is full.
void DynArray_1426b0310::PushBack(const DynArrayItem_1426b3b20& item)
{
    if (first != last) {
        FUN_1426b3f90(this, item);
        count = last - first;
    } else {
        unsigned __int64 newCount = count + 1;
        if (newCount > 20) {
            MigrateToDynamic(newCount);
            FUN_1426b3f90(this, item);
            count = last - first;
        } else {
            DynArrayItem_1426b3b20* slot = &local[newCount - 1];
            new (slot) DynArrayItem_1426b3b20(item);
            ++count;
        }
    }
}
}   // namespace f4m_1426b3b20

// @f4 0x1426b3be0
namespace f4m_1426b3be0 {
struct Item_1426b4060 {
    unsigned __int64 storage[6140];
    void FUN_1426a9c30(const Item_1426b4060& source);
    Item_1426b4060(const Item_1426b4060& source) { FUN_1426a9c30(source); }
};
typedef Item_1426b4060 Element;

template<class T> static void ConstructAt(T* destination, const Element& item) {
    new (destination) T(item);
}
class Vec_1426b4060 {
public:
    void push_back(const Element& item);
    Element* first;
    Element* last;
    Element* limit;
};
class DynArray_1426b03f0 {
public:
    void MigrateToDynamic(size_t capacity);
    void push_back(const Element& item);
private:
    Vec_1426b4060 dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[25];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void DynArray_1426b03f0::push_back(const Element& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(item);
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 25) {
            MigrateToDynamic(required);
            dynamic.push_back(item);
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), item);
            ++count;
        }
    }
}
}   // namespace f4m_1426b3be0

// @f4 0x1426b3ca0
namespace f4m_1426b3ca0 {
struct Entry {
    unsigned long long storage[64];
    void FUN_1426aa010(Entry& source);
    Entry(Entry&& source) { FUN_1426aa010(source); }
};
static_assert(sizeof(Entry) == 512, "record stride");
typedef Entry Element;

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class DynamicEntries {
public:
    void FUN_1426b4140(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class InlineEntries {
public:
    void FUN_1426b04d0(size_t capacity);
    void FUN_1426b3ca0(Element&& item);
private:
    DynamicEntries dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[20];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void InlineEntries::FUN_1426b3ca0(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.FUN_1426b4140(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 20) {
            FUN_1426b04d0(required);
            dynamic.FUN_1426b4140(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace f4m_1426b3ca0

// @f4 0x1426b3d30
namespace f4m_1426b3d30 {
struct Item_1426b41f0 {
    unsigned __int64 storage[102];
    void FUN_1426aa150(const Item_1426b41f0& source);
    Item_1426b41f0(const Item_1426b41f0& source) { FUN_1426aa150(source); }
};
typedef Item_1426b41f0 Element;

template<class T> static void ConstructAt(T* destination, const Element& item) {
    new (destination) T(item);
}
class Vec_1426b41f0 {
public:
    void push_back(const Element& item);
    Element* first;
    Element* last;
    Element* limit;
};
class DynArray_1426b0590 {
public:
    void MigrateToDynamic(size_t capacity);
    void push_back(const Element& item);
private:
    Vec_1426b41f0 dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[10];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void DynArray_1426b0590::push_back(const Element& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(item);
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 10) {
            MigrateToDynamic(required);
            dynamic.push_back(item);
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), item);
            ++count;
        }
    }
}
}   // namespace f4m_1426b3d30

// @f4 0x1426b3df0
namespace f4m_1426b3df0 {
// src: PDB 1.10.155

struct Item_1426b3df0;
void FUN_14268f600(Item_1426b3df0* dst, const Item_1426b3df0* src);

struct Item_1426b3df0 {
    uint8_t unk00[0x710];
    Item_1426b3df0(const Item_1426b3df0& o) { FUN_14268f600(this, &o); }
};

struct bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector {
    Item_1426b3df0* _Myfirst;
    Item_1426b3df0* _Mylast;
    Item_1426b3df0* _Myend;
    void _Reserve(size_t _Count);
    void construct(Item_1426b3df0* _Ptr, const Item_1426b3df0& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_1426b3df0(_Val);
    }
    void push_back(const Item_1426b3df0& _Val);
};

void bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector::push_back(const Item_1426b3df0& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        const Item_1426b3df0& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace f4m_1426b3df0

// @f4 0x1426b3ec0
namespace f4m_1426b3ec0 {
// src: reasoned. std::vector<bnet::_impl::FixedString<40, true, true, StdAllocator<char> > >::push_back(T&&) as
// VS2012 writes it: when the moved element lives inside the vector itself, its index is kept across the grow.
// The vector's std:: member cannot be instantiated in the unit, so it is written over the vector's three pointers.

// Bethesda.net fixed-capacity string with heap overflow (0x48 bytes); its move constructor is bound by this name.
struct FixedString_1426a90a0
{
    FixedString_1426a90a0(FixedString_1426a90a0&& other);

    char* m_heapFirst;      // 00
    char* m_heapLast;       // 08
    char* m_heapEnd;        // 10
    size_t m_length;        // 18
    char m_local[40];       // 20
};

struct FixedStringVector_1426b3ec0
{
    FixedString_1426a90a0* m_first;     // 00
    FixedString_1426a90a0* m_last;      // 08
    FixedString_1426a90a0* m_end;       // 10
};

// std::vector<...>::_Reserve(count)
void FUN_1426b1c20(FixedStringVector_1426b3ec0* self, size_t count);

inline void ConstructFixedString(FixedString_1426a90a0* p, FixedString_1426a90a0&& value)
{
    void* where = p;
    ::new (where) FixedString_1426a90a0(static_cast<FixedString_1426a90a0&&>(value));
}

void FUN_1426b3ec0(FixedStringVector_1426b3ec0* self, FixedString_1426a90a0&& value)
{
    if (&value < self->m_last && self->m_first <= &value)
    {
        size_t index = &value - self->m_first;
        if (self->m_last == self->m_end)
            FUN_1426b1c20(self, 1);
        ConstructFixedString(self->m_last, static_cast<FixedString_1426a90a0&&>(self->m_first[index]));
        ++self->m_last;
    }
    else
    {
        if (self->m_last == self->m_end)
            FUN_1426b1c20(self, 1);
        ConstructFixedString(self->m_last, static_cast<FixedString_1426a90a0&&>(value));
        ++self->m_last;
    }
}
}   // namespace f4m_1426b3ec0

// @f4 0x1426b3f90
namespace f4m_1426b3f90 {
// src: PDB 1.10.155

struct Item_1426b3f90;
void FUN_1426a9a50(Item_1426b3f90* dst, const Item_1426b3f90* src);
void FUN_1426b1cc0(void* self, size_t count);

struct Item_1426b3f90 {
    uint8_t unk00[0x4a0];
    Item_1426b3f90(const Item_1426b3f90& o) { FUN_1426a9a50(this, &o); }
};

struct Vec_1426b3f90 {
    Item_1426b3f90* _Myfirst;
    Item_1426b3f90* _Mylast;
    Item_1426b3f90* _Myend;

    void construct(Item_1426b3f90* _Ptr, const Item_1426b3f90& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_1426b3f90(_Val);
    }
    void push_back(const Item_1426b3f90& _Val);
};

void Vec_1426b3f90::push_back(const Item_1426b3f90& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            FUN_1426b1cc0(this, 1);
        }
        const Item_1426b3f90& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            FUN_1426b1cc0(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace f4m_1426b3f90
