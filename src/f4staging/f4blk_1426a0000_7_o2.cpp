// src/f4staging/f4blk_1426a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include <new>
#include <iterator>

// @f4 0x1426a7020
namespace f4m_1426a7020 {
// Empty iterator-category tag, passed by value.
struct ForwardIteratorTag_1426a7020
{
};

// An element of the array (only its address is used here).
struct Element_1426a7020
{
	void* m_first;
	void* m_second;
};

// An iterator over the elements.
struct ElementIterator_1426a7020
{
	const Element_1426a7020* m_ptr;
};

inline ForwardIteratorTag_1426a7020 IteratorCategory_1426a7020(const ElementIterator_1426a7020&)
{
	ForwardIteratorTag_1426a7020 category;
	return category;
}

// A vector: begin, last and end pointers.
struct ElementVector_1426a7020
{
	Element_1426a7020* m_begin;
	Element_1426a7020* m_last;
	Element_1426a7020* m_end;

	void FUN_142599c20();
	void FUN_1426a3810(Element_1426a7020* a_where, ElementIterator_1426a7020 a_first, ElementIterator_1426a7020 a_last, ForwardIteratorTag_1426a7020 a_category);
	void Insert(Element_1426a7020* a_where, ElementIterator_1426a7020 a_first, ElementIterator_1426a7020 a_last)
	{
		FUN_1426a3810(a_where, a_first, a_last, IteratorCategory_1426a7020(a_first));
	}
	void FUN_1426a7020(ElementIterator_1426a7020 a_first, ElementIterator_1426a7020 a_last);
};

// Builds the vector from the range [a_first, a_last).
void ElementVector_1426a7020::FUN_1426a7020(ElementIterator_1426a7020 a_first, ElementIterator_1426a7020 a_last)
{
	FUN_142599c20();
	Insert(m_begin, a_first, a_last);
}
}   // namespace f4m_1426a7020

// @f4 0x1426a7060
namespace f4m_1426a7060 {
// Stand-in for the collection whose first two words are read as lookup keys.
struct Holder {
    uint64_t m0;
    uint64_t m8;
};

// Stand-in for the word argument: the low byte is a flag, the whole word is a value.
union ArgWord {
    uint64_t word;
    uint8_t flag;
};

extern "C" void FUN_1426b3060(Holder* self, uint64_t* out, uint64_t key0, uint64_t key1);
extern "C" void FUN_1426a3a30(Holder* self, uint64_t key0, uint64_t value, uint64_t upper, uint8_t flag);

// FUN_1426a7060: real name unknown (accepted FUN_ placeholder).
void FUN_1426a7060(Holder* self, volatile ArgWord arg2, volatile uint64_t arg3) {
    uint64_t out;
    FUN_1426b3060(self, &out, self->m0, self->m8);
    FUN_1426a3a30(self, self->m0, arg2.word, arg3, arg2.flag);
}
}   // namespace f4m_1426a7060

// @f4 0x1426a70b0
namespace f4m_1426a70b0 {
// Empty iterator-category tag, passed by value.
struct ForwardIteratorTag_1426a70b0
{
};

// An element of the array (only its address is used here).
struct Element_1426a70b0
{
	void* m_first;
	void* m_second;
};

// An iterator over the elements.
struct ElementIterator_1426a70b0
{
	const Element_1426a70b0* m_ptr;
};

inline ForwardIteratorTag_1426a70b0 IteratorCategory_1426a70b0(const ElementIterator_1426a70b0&)
{
	ForwardIteratorTag_1426a70b0 category;
	return category;
}

// A vector: begin, last and end pointers.
struct ElementVector_1426a70b0
{
	Element_1426a70b0* m_begin;
	Element_1426a70b0* m_last;
	Element_1426a70b0* m_end;

	void FUN_142624590();
	void FUN_1426a3c50(Element_1426a70b0* a_where, ElementIterator_1426a70b0 a_first, ElementIterator_1426a70b0 a_last, ForwardIteratorTag_1426a70b0 a_category);
	void Insert(Element_1426a70b0* a_where, ElementIterator_1426a70b0 a_first, ElementIterator_1426a70b0 a_last)
	{
		FUN_1426a3c50(a_where, a_first, a_last, IteratorCategory_1426a70b0(a_first));
	}
	void FUN_1426a70b0(ElementIterator_1426a70b0 a_first, ElementIterator_1426a70b0 a_last);
};

// Builds the vector from the range [a_first, a_last).
void ElementVector_1426a70b0::FUN_1426a70b0(ElementIterator_1426a70b0 a_first, ElementIterator_1426a70b0 a_last)
{
	FUN_142624590();
	Insert(m_begin, a_first, a_last);
}
}   // namespace f4m_1426a70b0

// @f4 0x1426a70f0
namespace f4m_1426a70f0 {
struct Elem;
struct RangeOwner { Elem* first; Elem* last; };
void FUN_142623e80(void* owner, Elem* first, Elem* last);
void FUN_1426a3e70(RangeOwner* owner, Elem* first, uintptr_t value, uintptr_t extra, unsigned char tag);
union Value { volatile uintptr_t whole; unsigned char byte; };
void FUN_1426a70f0(RangeOwner* owner, Value value, Value extra)
{
    FUN_142623e80(owner, owner->first, owner->last);
    Elem* first = owner->first;
    owner->last = first;
    FUN_1426a3e70(owner, first, value.whole, extra.whole, value.byte);
}
}   // namespace f4m_1426a70f0

// @f4 0x1426a7140
namespace f4m_1426a7140 {
// Stand-in for the collection whose first two words are read as lookup keys.
struct Holder {
    uint64_t m0;
    uint64_t m8;
};

// Stand-in for the word argument: the low byte is a flag, the whole word is a value.
union ArgWord {
    uint64_t word;
    uint8_t flag;
};

extern "C" void FUN_1426b3270(Holder* self, uint64_t* out, uint64_t key0, uint64_t key1);
extern "C" void FUN_1426a4090(Holder* self, uint64_t key0, uint64_t value, uint64_t upper, uint8_t flag);

// FUN_1426a7140: real name unknown (accepted FUN_ placeholder).
void FUN_1426a7140(Holder* self, volatile ArgWord arg2, volatile uint64_t arg3) {
    uint64_t out;
    FUN_1426b3270(self, &out, self->m0, self->m8);
    FUN_1426a4090(self, self->m0, arg2.word, arg3, arg2.flag);
}
}   // namespace f4m_1426a7140

// @f4 0x1426a7190
namespace f4m_1426a7190 {
// Stand-in for the collection whose first two words are read as lookup keys.
struct Holder {
    uint64_t m0;
    uint64_t m8;
};

// Stand-in for the word argument: the low byte is a flag, the whole word is a value.
union ArgWord {
    uint64_t word;
    uint8_t flag;
};

extern "C" void FUN_1426b3330(Holder* self, uint64_t* out, uint64_t key0, uint64_t key1);
extern "C" void FUN_1426a42b0(Holder* self, uint64_t key0, uint64_t value, uint64_t upper, uint8_t flag);

// FUN_1426a7190: real name unknown (accepted FUN_ placeholder).
void FUN_1426a7190(Holder* self, volatile ArgWord arg2, volatile uint64_t arg3) {
    uint64_t out;
    FUN_1426b3330(self, &out, self->m0, self->m8);
    FUN_1426a42b0(self, self->m0, arg2.word, arg3, arg2.flag);
}
}   // namespace f4m_1426a7190

// @f4 0x1426a71e0
#pragma push_macro("PRE")
namespace f4m_1426a71e0 {
// src: PC_PDB_2019 0x1426a71e0
// std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform> >::assign<move_iterator>
// src: PDB 1.10.155 0x1426a71e0
// Callee 0x1426a44e0 is std::vector<bnet::Platform>::_Insert(..., forward_iterator_tag).
// src: PDB 1.10.155 0x1426a44e0
struct Vec
{
    void* begin;
    void* finish;
    void* end;
};
struct FwdTag
{
};
struct Iter
{
    void* ptr;
};
extern "C" void FUN_1426a44e0(Vec*, void*, Iter, Iter, FwdTag);
#define PRE unsigned __int64 raw = *(unsigned __int64*)&first; FwdTag tag = (FwdTag&)raw;
struct Holder { void* p; };
void FUN_1426a71e0(Vec* self, Iter first, Iter last)
{
    PRE
    Holder h; h.p = self->begin;
    self->finish = h.p;
    FUN_1426a44e0(self, h.p, first, last, tag);
}
}   // namespace f4m_1426a71e0
#pragma pop_macro("PRE")

// @f4 0x1426a7210
namespace f4m_1426a7210 {
// FUN_1426a7210: allocator construct of a (FixedString, vector) pair by move
struct FixedString_1426a9130
{
    FixedString_1426a9130(FixedString_1426a9130&& arOther);
    ~FixedString_1426a9130();
    char data[0x68];
};

struct VectorVal_1426a7280
{
    VectorVal_1426a7280() : pAlloc(0), pFirst(0), pLast(0) {}
    ~VectorVal_1426a7280();
    void* pAlloc;
    void* pFirst;
    void* pLast;
};

struct Vector_1426a7280 : VectorVal_1426a7280
{
    Vector_1426a7280(Vector_1426a7280&& arOther) : pEnd(0)
    {
        FUN_1426aae80(arOther);
    }
    void FUN_1426aae80(Vector_1426a7280& arOther); // _Assign_rv

    void* pEnd;
};

struct Pair_1426a7280
{
    Pair_1426a7280(Pair_1426a7280&& arOther) : first(std::move(arOther.first)), second(std::move(arOther.second)) {}
    FixedString_1426a9130 first;   // +0x00
    Vector_1426a7280 second;       // +0x68
};

struct Allocator_1426a7280
{
    void FUN_1426a7210(Pair_1426a7280* apWhere, Pair_1426a7280&& arValue);
};

void Allocator_1426a7280::FUN_1426a7210(Pair_1426a7280* apWhere, Pair_1426a7280&& arValue)
{
    ::new ((void*)apWhere) Pair_1426a7280(std::move(arValue));
}
}   // namespace f4m_1426a7210

// @f4 0x1426a7280
namespace f4m_1426a7280 {
// FUN_1426a7280: allocator construct of a (FixedString, vector) pair by move
struct FixedString_1426a9130
{
    FixedString_1426a9130(FixedString_1426a9130&& arOther);
    ~FixedString_1426a9130();
    char data[0x68];
};

struct VectorVal_1426a7280
{
    VectorVal_1426a7280() : pAlloc(0), pFirst(0), pLast(0) {}
    ~VectorVal_1426a7280();
    void* pAlloc;
    void* pFirst;
    void* pLast;
};

struct Vector_1426a7280 : VectorVal_1426a7280
{
    Vector_1426a7280(Vector_1426a7280&& arOther) : pEnd(0)
    {
        FUN_1426aae80(arOther);
    }
    void FUN_1426aae80(Vector_1426a7280& arOther); // _Assign_rv

    void* pEnd;
};

struct Pair_1426a7280
{
    Pair_1426a7280(Pair_1426a7280&& arOther) : first(std::move(arOther.first)), second(std::move(arOther.second)) {}
    FixedString_1426a9130 first;   // +0x00
    Vector_1426a7280 second;       // +0x68
};

struct Allocator_1426a7280
{
    void FUN_1426a7280(Pair_1426a7280* apWhere, Pair_1426a7280&& arValue);
};

void Allocator_1426a7280::FUN_1426a7280(Pair_1426a7280* apWhere, Pair_1426a7280&& arValue)
{
    ::new ((void*)apWhere) Pair_1426a7280(std::move(arValue));
}
}   // namespace f4m_1426a7280

// @f4 0x1426a72f0
namespace f4m_1426a72f0 {
// src: PC_PDB_2019 0x1426a72f0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void FUN_1426a98b0(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { FUN_1426a98b0(this, &other); }
};

void FUN_1426a72f0(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_1426a72f0

// @f4 0x1426a7320
namespace f4m_1426a7320 {
void FUN_1426a98b0(void* self, void* arg);

class T
{
public:
    T(void* arg, T* target)
    {
        if (target)
            FUN_1426a98b0(this, arg);
    }
};

// src: PC_PDB_2019 0x1426a7320
void FUN_1426a7320(void* self, T* dst, void* arg)
{
    new (dst) T(arg, dst);
}
}   // namespace f4m_1426a7320

// @f4 0x1426a7350
namespace f4m_1426a7350 {
// FUN_1426a7350: placement copy-constructs an object into storage the caller
// provides. The copy constructor is out of line at 0x1426a9840.
struct _FUN_1426a9840
{
    int unk00;

    _FUN_1426a9840(const _FUN_1426a9840& src);
};

void FUN_1426a7350(void* unused, _FUN_1426a9840* dest, const _FUN_1426a9840* src)
{
    new (dest) _FUN_1426a9840(*src);
}
}   // namespace f4m_1426a7350

// @f4 0x1426a7380
namespace f4m_1426a7380 {
// src: PC_PDB_2019 0x1426a7380 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void FUN_1426a9840(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { FUN_1426a9840(this, &other); }
};

void FUN_1426a7380(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_1426a7380

// @f4 0x1426a73b0
namespace f4m_1426a73b0 {
// std::allocator-style construct: copy-constructs a bnet value in place.
void FUN_1426a9130(void* self, const void* other); // copy-constructs the base part
void FUN_1426a8e00(void* self, const void* other);  // copy-constructs the member

struct Base_1426b2cd0
{
    char data[0x68];
    Base_1426b2cd0(const Base_1426b2cd0& other) { FUN_1426a9130(this, &other); }
    ~Base_1426b2cd0();
};

struct Member_1426b2cd0
{
    void* data[2];
    Member_1426b2cd0(const Member_1426b2cd0& other) { FUN_1426a8e00(this, &other); }
    ~Member_1426b2cd0();
};

struct Value_1426b2cd0 : Base_1426b2cd0
{
    int value;
    Member_1426b2cd0 member;
    Value_1426b2cd0(const Value_1426b2cd0& other) : Base_1426b2cd0(other), value(other.value), member(other.member)
    {
    }
};

struct Allocator_1426b2cd0
{
    void FUN_1426a73b0(Value_1426b2cd0* p, const Value_1426b2cd0& value);
};

void Allocator_1426b2cd0::FUN_1426a73b0(Value_1426b2cd0* p, const Value_1426b2cd0& value)
{
    ::new ((void*)p) Value_1426b2cd0(value);
}
}   // namespace f4m_1426a73b0

// @f4 0x1426a7410
namespace f4m_1426a7410 {
// std::allocator-style construct: copy-constructs a bnet value in place.
void FUN_1426a9130(void* self, const void* other); // copy-constructs the base part
void FUN_1426a8e00(void* self, const void* other);  // copy-constructs the member

struct Base_1426b2cd0
{
    char data[0x68];
    Base_1426b2cd0(const Base_1426b2cd0& other) { FUN_1426a9130(this, &other); }
    ~Base_1426b2cd0();
};

struct Member_1426b2cd0
{
    void* data[2];
    Member_1426b2cd0(const Member_1426b2cd0& other) { FUN_1426a8e00(this, &other); }
    ~Member_1426b2cd0();
};

struct Value_1426b2cd0 : Base_1426b2cd0
{
    int value;
    Member_1426b2cd0 member;
    Value_1426b2cd0(const Value_1426b2cd0& other) : Base_1426b2cd0(other), value(other.value), member(other.member)
    {
    }
};

struct Allocator_1426b2cd0
{
    void FUN_1426a7410(Value_1426b2cd0* p, const Value_1426b2cd0& value);
};

void Allocator_1426b2cd0::FUN_1426a7410(Value_1426b2cd0* p, const Value_1426b2cd0& value)
{
    ::new ((void*)p) Value_1426b2cd0(value);
}
}   // namespace f4m_1426a7410

// @f4 0x1426a7470
namespace f4m_1426a7470 {
class Elem_FUN_14268f600
{
public:
    Elem_FUN_14268f600(const Elem_FUN_14268f600& other);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char data[0x20];
};

struct Allocator_1426a7470
{
    void FUN_1426a7470(Elem_FUN_14268f600* p, const Elem_FUN_14268f600& v);
};

void Allocator_1426a7470::FUN_1426a7470(Elem_FUN_14268f600* p, const Elem_FUN_14268f600& v)
{
    new (p) Elem_FUN_14268f600(v);
}
}   // namespace f4m_1426a7470

// @f4 0x1426a74a0
namespace f4m_1426a74a0 {
// src: placeholder name FUN_1426a74a0 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_14268f600(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_14268f600(this, &other); }
};

void FUN_1426a74a0(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426a74a0

// @f4 0x1426a74d0
namespace f4m_1426a74d0 {
// src: PC_PDB_2019 0x1426a74d0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void FUN_1426a90a0(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { FUN_1426a90a0(this, &other); }
};

void FUN_1426a74d0(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_1426a74d0

// @f4 0x1426a7500
namespace f4m_1426a7500 {
struct ConfigEntry;
ConfigEntry* FUN_1426a90a0(ConfigEntry* self, ConfigEntry& other);

struct ConfigEntry
{
    ConfigEntry(ConfigEntry&& other) { FUN_1426a90a0(this, other); }

    void* textFirst;
    void* textLast;
    void* textEnd;
    void* data;
    bool flag;
};

struct ConfigEntryAllocator
{
    void FUN_1426a7500(ConfigEntry* where, ConfigEntry&& value);
};

void ConfigEntryAllocator::FUN_1426a7500(ConfigEntry* where, ConfigEntry&& value)
{
    ::new (static_cast<void*>(where)) ConfigEntry(std::move(value));
}
}   // namespace f4m_1426a7500

// @f4 0x1426a7530
namespace f4m_1426a7530 {
// src: placeholder name FUN_1426a7530 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_1426a9a50(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_1426a9a50(this, &other); }
};

void FUN_1426a7530(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426a7530

// @f4 0x1426a7560
namespace f4m_1426a7560 {
// src: placeholder name FUN_1426a7560 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_1426a9a50(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_1426a9a50(this, &other); }
};

void FUN_1426a7560(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426a7560

// @f4 0x1426a7590
namespace f4m_1426a7590 {
// src: PC_PDB_2019 0x1426a7590 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void FUN_1426a9c30(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { FUN_1426a9c30(this, &other); }
};

void FUN_1426a7590(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_1426a7590

// @f4 0x1426a75c0
namespace f4m_1426a75c0 {
// src: placeholder name FUN_1426a75c0 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_1426a9c30(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_1426a9c30(this, &other); }
};

void FUN_1426a75c0(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426a75c0

// @f4 0x1426a75f0
namespace f4m_1426a75f0 {
// src: PC_PDB_2019 0x1426a75f0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void FUN_1426aa010(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { FUN_1426aa010(this, &other); }
};

void FUN_1426a75f0(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_1426a75f0

// @f4 0x1426a7620
namespace f4m_1426a7620 {
// src: placeholder name FUN_1426a7620 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_1426aa010(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_1426aa010(this, &other); }
};

void FUN_1426a7620(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426a7620

// @f4 0x1426a7650
namespace f4m_1426a7650 {
// src: placeholder name FUN_1426a7650 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_1426aa150(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_1426aa150(this, &other); }
};

void FUN_1426a7650(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426a7650

// @f4 0x1426a7680
namespace f4m_1426a7680 {
// src: placeholder name FUN_1426a7680 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_1426aa150(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_1426aa150(this, &other); }
};

void FUN_1426a7680(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426a7680

// @f4 0x1426a7930
namespace f4m_1426a7930 {
struct InsertElement30
{
    char data[0x30];
};

struct InsertIteratorTag
{
};

struct InputInsertIteratorTag : InsertIteratorTag
{
};

struct ForwardInsertIteratorTag : InputInsertIteratorTag
{
};

struct InsertIterator30
{
    InsertElement30* ptr;
    InsertIterator30() {}
    explicit InsertIterator30(InsertElement30* p) : ptr(p) {}
};

inline ForwardInsertIteratorTag IteratorCategory(const InsertIterator30&)
{
    return ForwardInsertIteratorTag();
}

void FUN_1426a33d0(void* vec, InsertElement30* where, InsertElement30* first, InsertElement30* last, ForwardInsertIteratorTag tag);

struct InsertVector30
{
    InsertElement30* first;
    InsertElement30* last;
    InsertElement30* end;
    InsertIterator30 FUN_1426a7930(InsertIterator30 where, InsertElement30* rangeFirst, InsertElement30* rangeLast, InsertIterator30 out, unsigned char flag);
};

// src: PC_PDB_2019 1426a7930
InsertIterator30 InsertVector30::FUN_1426a7930(InsertIterator30 where, InsertElement30* rangeFirst, InsertElement30* rangeLast, InsertIterator30 out, unsigned char flag)
{
    long long offset = where.ptr - this->first;
    FUN_1426a33d0(this, where.ptr, rangeFirst, rangeLast, IteratorCategory(where));
    out.ptr = this->first + offset;
    return out;
}
}   // namespace f4m_1426a7930

// @f4 0x1426a79b0
namespace f4m_1426a79b0 {
struct BufferedEntry
{
    char* begin;
    char* end;
    char* limit;
    size_t size;
    char inlineStorage[64];
};

class EntryIterator
{
public:
    explicit EntryIterator(BufferedEntry* entry) : entry(entry) {}

    BufferedEntry* entry;
};

struct EntryVector
{
    BufferedEntry* first;
    BufferedEntry* last;
    BufferedEntry* limit;

    void FUN_1426a35f0(EntryIterator where, BufferedEntry* firstEntry, BufferedEntry* lastEntry,
                     std::forward_iterator_tag);
    EntryIterator FUN_1426a79b0(EntryIterator where, BufferedEntry* firstEntry, BufferedEntry* lastEntry);
};

EntryIterator EntryVector::FUN_1426a79b0(EntryIterator where, BufferedEntry* firstEntry, BufferedEntry* lastEntry)
{
    const size_t index = where.entry - first;
    FUN_1426a35f0(where, firstEntry, lastEntry, std::_Iter_cat(firstEntry));
    return EntryIterator(first + index);
}
}   // namespace f4m_1426a79b0

// @f4 0x1426a7a30
namespace f4m_1426a7a30 {
struct VectorElementA0
{
    char data[0xa0];
};

struct InputIteratorTag
{
};

struct ForwardIteratorTag : InputIteratorTag
{
};

struct BidirectionalIteratorTag : ForwardIteratorTag
{
};

struct RandomAccessIteratorTag : BidirectionalIteratorTag
{
};

struct VectorIteratorA0
{
    VectorElementA0* ptr;
    VectorIteratorA0() {}
    explicit VectorIteratorA0(VectorElementA0* p) : ptr(p) {}
};

inline RandomAccessIteratorTag IteratorCategory_1426a7a30(const VectorIteratorA0&)
{
    return RandomAccessIteratorTag();
}

extern "C" void FUN_1426a3810(void* vec, VectorElementA0* where, VectorElementA0* first, VectorElementA0* last, ForwardIteratorTag tag);

struct VectorA0
{
    VectorElementA0* first;
    VectorElementA0* last;
    VectorElementA0* end;
    VectorIteratorA0 FUN_1426a7a30(VectorIteratorA0 where, VectorElementA0* rangeFirst, VectorElementA0* rangeLast, unsigned char flag);
};

// src: PC_PDB_2019 0x1426a7a30
VectorIteratorA0 VectorA0::FUN_1426a7a30(VectorIteratorA0 where, VectorElementA0* rangeFirst, VectorElementA0* rangeLast, unsigned char flag)
{
    long long offset = where.ptr - this->first;
    FUN_1426a3810(this, where.ptr, rangeFirst, rangeLast, IteratorCategory_1426a7a30(where));
    return VectorIteratorA0(this->first + offset);
}
}   // namespace f4m_1426a7a30

// @f4 0x1426a7ab0
namespace f4m_1426a7ab0 {
// A 1264-byte vector element (layout not needed here).
struct VectorElement4F0
{
    char data[0x4f0];
};

// Iterator category tags, as in the standard library: a random-access tag is passed where a forward tag is expected.
struct InputIteratorTag
{
};

struct ForwardIteratorTag : InputIteratorTag
{
};

struct BidirectionalIteratorTag : ForwardIteratorTag
{
};

struct RandomAccessIteratorTag : BidirectionalIteratorTag
{
};

struct VectorIterator4F0
{
    VectorElement4F0* ptr;
    VectorIterator4F0() {}
    explicit VectorIterator4F0(VectorElement4F0* p) : ptr(p) {}
};

// The iterator category of a vector iterator, as the standard library's _Iter_cat computes it.
inline RandomAccessIteratorTag IteratorCategory(const VectorIterator4F0&)
{
    return RandomAccessIteratorTag();
}

void FUN_1426a3a30(void* vec, VectorElement4F0* where, VectorElement4F0* first, VectorElement4F0* last, ForwardIteratorTag tag);

struct Vector4F0
{
    VectorElement4F0* first;
    VectorElement4F0* last;
    VectorElement4F0* end;

    VectorIterator4F0 InsertRange(VectorIterator4F0 where, VectorElement4F0* rangeFirst, VectorElement4F0* rangeLast);
};

// src: reasoned name (std::vector<T>::insert(where, first, last) for a 1264-byte element): inserts the range and
// returns an iterator to the first inserted element.
VectorIterator4F0 Vector4F0::InsertRange(VectorIterator4F0 where, VectorElement4F0* rangeFirst, VectorElement4F0* rangeLast)
{
    long long offset = where.ptr - first;
    FUN_1426a3a30(this, where.ptr, rangeFirst, rangeLast, IteratorCategory(where));
    return VectorIterator4F0(first + offset);
}
}   // namespace f4m_1426a7ab0

// @f4 0x1426a7b30
namespace f4m_1426a7b30 {
struct VectorElement178
{
    char data[0x178];
};

struct InputIteratorTag
{
};

struct ForwardIteratorTag : InputIteratorTag
{
};

struct BidirectionalIteratorTag : ForwardIteratorTag
{
};

struct RandomAccessIteratorTag : BidirectionalIteratorTag
{
};

struct VectorIterator178
{
    VectorElement178* ptr;
    VectorIterator178() {}
    explicit VectorIterator178(VectorElement178* p) : ptr(p) {}
};

inline RandomAccessIteratorTag IteratorCategory(const VectorIterator178&)
{
    return RandomAccessIteratorTag();
}

extern "C" void FUN_1426a3c50(void* vec, VectorElement178* where, VectorElement178* first, VectorElement178* last, ForwardIteratorTag tag);

struct Vector178
{
    VectorElement178* first;
    VectorElement178* last;
    VectorElement178* end;
    VectorIterator178 FUN_1426a7b30(VectorIterator178 where, VectorElement178* rangeFirst, VectorElement178* rangeLast);
};

// src: reasoned name (std::vector<T>::insert(where, first, last) for a 376-byte element): inserts the range and

VectorIterator178 Vector178::FUN_1426a7b30(VectorIterator178 where, VectorElement178* rangeFirst, VectorElement178* rangeLast)
{
    long long offset = where.ptr - this->first;
    FUN_1426a3c50(this, where.ptr, rangeFirst, rangeLast, IteratorCategory(where));
    return VectorIterator178(this->first + offset);
}
}   // namespace f4m_1426a7b30

// @f4 0x1426a7bb0
namespace f4m_1426a7bb0 {
struct VectorElement1C0
{
    char data[0x1c0];
};

struct InputIteratorTag
{
};

struct ForwardIteratorTag : InputIteratorTag
{
};

struct BidirectionalIteratorTag : ForwardIteratorTag
{
};

struct RandomAccessIteratorTag : BidirectionalIteratorTag
{
};

struct VectorIterator1C0
{
    VectorElement1C0* ptr;
    VectorIterator1C0() {}
    explicit VectorIterator1C0(VectorElement1C0* p) : ptr(p) {}
};

inline RandomAccessIteratorTag IteratorCategory_1426a7bb0(const VectorIterator1C0&)
{
    return RandomAccessIteratorTag();
}

extern "C" void FUN_1426a3e70(void* vec, VectorElement1C0* where, VectorElement1C0* first, VectorElement1C0* last, ForwardIteratorTag tag);

struct Vector1C0
{
    VectorElement1C0* first;
    VectorElement1C0* last;
    VectorElement1C0* end;
    VectorIterator1C0 FUN_1426a7bb0(VectorIterator1C0 where, VectorElement1C0* rangeFirst, VectorElement1C0* rangeLast);
};

// src: PC_PDB_2019 1426a7bb0
VectorIterator1C0 Vector1C0::FUN_1426a7bb0(VectorIterator1C0 where, VectorElement1C0* rangeFirst, VectorElement1C0* rangeLast)
{
    long long offset = where.ptr - this->first;
    FUN_1426a3e70(this, where.ptr, rangeFirst, rangeLast, IteratorCategory_1426a7bb0(where));
    return VectorIterator1C0(this->first + offset);
}
}   // namespace f4m_1426a7bb0

// @f4 0x1426a7c30
namespace f4m_1426a7c30 {
struct VectorElement710
{
    char data[0x710];
};

struct InputIteratorTag
{
};

struct ForwardIteratorTag : InputIteratorTag
{
};

struct BidirectionalIteratorTag : ForwardIteratorTag
{
};

struct RandomAccessIteratorTag : BidirectionalIteratorTag
{
};

struct VectorIterator710
{
    VectorElement710* ptr;
    VectorIterator710() {}
    explicit VectorIterator710(VectorElement710* p) : ptr(p) {}
};

static inline RandomAccessIteratorTag IteratorCategory(const VectorIterator710&)
{
    return RandomAccessIteratorTag();
}

extern "C" void FUN_1426a4090(void* vec, VectorElement710* where, VectorElement710* first, VectorElement710* last, ForwardIteratorTag tag);

struct Vector710
{
    VectorElement710* first;
    VectorElement710* last;
    VectorElement710* end;
    VectorIterator710 FUN_1426a7c30(VectorIterator710 where, VectorElement710* rangeFirst, VectorElement710* rangeLast, ForwardIteratorTag tag);
};

// src: PC_PDB_2019 0x1426a7c30
VectorIterator710 Vector710::FUN_1426a7c30(VectorIterator710 where, VectorElement710* rangeFirst, VectorElement710* rangeLast, ForwardIteratorTag tag)
{
    long long offset = where.ptr - this->first;
    FUN_1426a4090(this, where.ptr, rangeFirst, rangeLast, IteratorCategory(where));
    return VectorIterator710(this->first + offset);
}
}   // namespace f4m_1426a7c30

// @f4 0x1426a7cb0
namespace f4m_1426a7cb0 {
struct VectorElement330
{
    char data[0x330];
};

struct InputIteratorTag
{
};

struct ForwardIteratorTag : InputIteratorTag
{
};

struct BidirectionalIteratorTag : ForwardIteratorTag
{
};

struct RandomAccessIteratorTag : BidirectionalIteratorTag
{
};

struct VectorIterator330
{
    VectorElement330* ptr;
    VectorIterator330() {}
    explicit VectorIterator330(VectorElement330* p) : ptr(p) {}
};

inline RandomAccessIteratorTag IteratorCategory(const VectorIterator330&)
{
    return RandomAccessIteratorTag();
}

extern "C" void FUN_1426a42b0(void* vec, VectorElement330* where, VectorElement330* first, VectorElement330* last, ForwardIteratorTag tag);

struct Vector330
{
    VectorElement330* first;
    VectorElement330* last;
    VectorElement330* end;
    VectorIterator330 FUN_1426a7cb0(VectorIterator330 where, VectorElement330* rangeFirst, VectorElement330* rangeLast, unsigned char flag);
};

// src: PC_PDB_2019 1426a7cb0
VectorIterator330 Vector330::FUN_1426a7cb0(VectorIterator330 where, VectorElement330* rangeFirst, VectorElement330* rangeLast, unsigned char flag)
{
    long long offset = where.ptr - this->first;
    FUN_1426a42b0(this, where.ptr, rangeFirst, rangeLast, IteratorCategory(where));
    return VectorIterator330(this->first + offset);
}
}   // namespace f4m_1426a7cb0

// @f4 0x1426a7d30
namespace f4m_1426a7d30 {
struct forward_iterator_tag {
};

struct IntVector;
void FUN_1426a44e0(IntVector* vector, int32_t* where, const int32_t* first, const int32_t* last, forward_iterator_tag tag);

struct IntIterator {
    __forceinline IntIterator(int32_t* ptr) : ptr(ptr) {}

    int32_t* ptr;
};

struct IntVector {
    IntIterator FUN_1426a7d30(IntIterator where, const int32_t* first, const int32_t* last);

    int32_t* begin;
    int32_t* end;
    int32_t* capacity;
};

// src: VS2012 <vector> (insert(where, first, last))
IntIterator IntVector::FUN_1426a7d30(IntIterator where, const int32_t* first, const int32_t* last) {
    ptrdiff_t offset = where.ptr - begin;
    forward_iterator_tag tag;
    FUN_1426a44e0(this, where.ptr, first, last, tag);
    return IntIterator(begin + offset);
}
}   // namespace f4m_1426a7d30
