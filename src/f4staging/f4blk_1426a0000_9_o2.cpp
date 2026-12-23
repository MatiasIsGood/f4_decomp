// src/f4staging/f4blk_1426a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>

// @f4 0x1426a9010
namespace f4m_1426a9010 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void FUN_14263ebe0(void* self, const char* s, size_t n);

struct FixedString_1426a9010 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString_1426a9010(FixedString_1426a9010&& other);
};

FixedString_1426a9010::FixedString_1426a9010(FixedString_1426a9010&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        FUN_14263ebe0(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_1426a9010

// @f4 0x1426a90a0
namespace f4m_1426a90a0 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void FUN_1425ab850(void* self, const char* s, size_t n);

struct FixedString_1426a90a0 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString_1426a90a0(FixedString_1426a90a0&& other);
};

FixedString_1426a90a0::FixedString_1426a90a0(FixedString_1426a90a0&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        FUN_1425ab850(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_1426a90a0

// @f4 0x1426a9130
namespace f4m_1426a9130 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void FUN_1426aca30(void* self, const char* s, size_t n);

struct FixedString_1426a9130 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString_1426a9130(FixedString_1426a9130&& other);
};

FixedString_1426a9130::FixedString_1426a9130(FixedString_1426a9130&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        FUN_1426aca30(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_1426a9130

// @f4 0x1426a91c0
namespace f4m_1426a91c0 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void FUN_1426acc20(void* self, const char* s, size_t n);

struct FixedString_1426a91c0 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString_1426a91c0(FixedString_1426a91c0&& other);
};

FixedString_1426a91c0::FixedString_1426a91c0(FixedString_1426a91c0&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        FUN_1426acc20(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_1426a91c0

// @f4 0x1426a92f0
namespace f4m_1426a92f0 {
// src: PC_PDB_2019 0x1426a92f0
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1426a92f0 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1426a92f0(void* apFirst, void* apLast);
};

void FUN_1426aa830(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1426a92f0::FixedVectorImpl_1426a92f0(void* apFirst, void* apLast)
{
	m_p3 = 0;
	FUN_1426aa830(this, apFirst, apLast);
}
}   // namespace f4m_1426a92f0

// @f4 0x1426a9330
namespace f4m_1426a9330 {
// src: PC_PDB_2019 0x1426a9330
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1426a9330 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1426a9330(void* apFirst, void* apLast);
};

void FUN_1426aa960(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1426a9330::FixedVectorImpl_1426a9330(void* apFirst, void* apLast)
{
	m_p3 = 0;
	FUN_1426aa960(this, apFirst, apLast);
}
}   // namespace f4m_1426a9330

// @f4 0x1426a9370
namespace f4m_1426a9370 {
// src: PC_PDB_2019 0x1426a9370
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1426a9370 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1426a9370(void* apFirst, void* apLast);
};

void FUN_1426aaa90(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1426a9370::FixedVectorImpl_1426a9370(void* apFirst, void* apLast)
{
	m_p3 = 0;
	FUN_1426aaa90(this, apFirst, apLast);
}
}   // namespace f4m_1426a9370

// @f4 0x1426a93d0
namespace f4m_1426a93d0 {
// src: PC_PDB_2019 0x1426a93d0
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1426a93d0 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1426a93d0(void* apFirst, void* apLast);
};

void FUN_1426aabd0(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1426a93d0::FixedVectorImpl_1426a93d0(void* apFirst, void* apLast)
{
	m_p3 = 0;
	FUN_1426aabd0(this, apFirst, apLast);
}
}   // namespace f4m_1426a93d0

// @f4 0x1426a9410
namespace f4m_1426a9410 {
// src: PC_PDB_2019 0x1426a9410
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1426a9410 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1426a9410(void* apFirst, void* apLast);
};

void FUN_1426aae80(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1426a9410::FixedVectorImpl_1426a9410(void* apFirst, void* apLast)
{
	m_p3 = 0;
	FUN_1426aae80(this, apFirst, apLast);
}
}   // namespace f4m_1426a9410

// @f4 0x1426a9450
namespace f4m_1426a9450 {
// src: PC_PDB_2019 0x1426a9450
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1426a9450 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1426a9450(void* apFirst, void* apLast);
};

void FUN_1426aaf40(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1426a9450::FixedVectorImpl_1426a9450(void* apFirst, void* apLast)
{
	m_p3 = 0;
	FUN_1426aaf40(this, apFirst, apLast);
}
}   // namespace f4m_1426a9450

// @f4 0x1426a9490
namespace f4m_1426a9490 {
// src: PC_PDB_2019 0x1426a9490
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1426a9490 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1426a9490(void* apFirst, void* apLast);
};

void FUN_1426ab060(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1426a9490::FixedVectorImpl_1426a9490(void* apFirst, void* apLast)
{
	m_p3 = 0;
	FUN_1426ab060(this, apFirst, apLast);
}
}   // namespace f4m_1426a9490

// @f4 0x1426a94d0
namespace f4m_1426a94d0 {
// src: PC_PDB_2019 0x1426a94d0
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1426a94d0 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1426a94d0(void* apFirst, void* apLast);
};

void FUN_1426ab180(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1426a94d0::FixedVectorImpl_1426a94d0(void* apFirst, void* apLast)
{
	m_p3 = 0;
	FUN_1426ab180(this, apFirst, apLast);
}
}   // namespace f4m_1426a94d0

// @f4 0x1426a9510
namespace f4m_1426a9510 {
// src: PC_PDB_2019 0x1426a9510
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1426a9510 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1426a9510(void* apFirst, void* apLast);
};

void FUN_1426ab2b0(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1426a9510::FixedVectorImpl_1426a9510(void* apFirst, void* apLast)
{
	m_p3 = 0;
	FUN_1426ab2b0(this, apFirst, apLast);
}
}   // namespace f4m_1426a9510

// @f4 0x1426a97b0
namespace f4m_1426a97b0 {
extern "C" {
    void* FUN_14259b740(void* param);
}

struct TargetObject {
    void* member_0;
    void* member_8;
};

TargetObject* FUN_1426a97b0(TargetObject* self, void* value) {
    self->member_0 = value;
    self->member_8 = FUN_14259b740(value);
    return self;
}
}   // namespace f4m_1426a97b0

// @f4 0x1426a97e0
namespace f4m_1426a97e0 {
void FUN_1426a9130(void* object, void* source);
void FUN_1426aae80(void* object, const void* source);

class FixedString_1426a9130
{
public:
    FixedString_1426a9130(FixedString_1426a9130&& source)
    {
        FUN_1426a9130(this, &source);
    }
    ~FixedString_1426a9130();

private:
    uint8_t data[0x68];
};

struct NestedBase_1426a97e0
{
    NestedBase_1426a97e0()
    {
        value00 = 0;
        value08 = 0;
        value10 = 0;
        value18 = 0;
    }
    ~NestedBase_1426a97e0();

    uint64_t value00;
    uint64_t value08;
    uint64_t value10;
    uint64_t value18;
};

struct Nested_1426a97e0 : NestedBase_1426a97e0
{
    Nested_1426a97e0(const Nested_1426a97e0& source)
    {
        FUN_1426aae80(this, &source);
    }
};

struct Object_1426a97e0
{
    Object_1426a97e0(Object_1426a97e0&& source);

    FixedString_1426a9130 fixed;
    Nested_1426a97e0 nested;
};

// src: reasoned name, move constructor of an object containing FixedString and a 0x20-byte member
Object_1426a97e0::Object_1426a97e0(Object_1426a97e0&& source)
    : fixed(static_cast<FixedString_1426a9130&&>(source.fixed))
    , nested(source.nested)
{
}
}   // namespace f4m_1426a97e0

// @f4 0x1426a9840
namespace f4m_1426a9840 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x150];
	unsigned int u150;
	char pad154[0x4];
	unsigned __int64 u158;
	unsigned int u160;
	char pad164[0x4];
	unsigned __int64 u168;
	unsigned __int64 u170;
};

struct Object
{
	char pad00[0x150];
	unsigned int u150;
	char pad154[0x4];
	unsigned __int64 u158;
	unsigned int u160;
	char pad164[0x4];
	unsigned __int64 u168;
	unsigned __int64 u170;
};

void FUN_1426a8e00();

Object* FUN_1426a9840(Object* apThis, Arg1* apArg1)
{
	FUN_1426a8e00();
	apThis->u150 = apArg1->u150;
	apThis->u158 = apArg1->u158;
	apThis->u160 = apArg1->u160;
	apThis->u168 = apArg1->u168;
	apThis->u170 = apArg1->u170;
	return apThis;
}
}   // namespace f4m_1426a9840

// @f4 0x1426a98b0
namespace f4m_1426a98b0 {
void FUN_142690f50(void* self, const char* str, size_t len);

namespace bnet {

struct CharVec {
    char* first;
    char* last;
    char* end;

    CharVec() : first(0), last(0), end(0) {}
    ~CharVec();
    void clear() { last = first; }
};

struct FixedString300 {
    CharVec vec;
    size_t length;
    char buffer[300];

    FixedString300(const FixedString300& other)
        : vec(), length(0) {
        buffer[0] = 0;
        vec.clear();
        const char* src = (other.vec.end == other.vec.first) ? other.buffer : other.vec.first;
        FUN_142690f50(this, src, other.length);
    }
};

struct FixedStringEntry {
    FixedString300 str;
    uint32_t field150;
    uint64_t field158;
    uint32_t field160;
    uint64_t field168;
    uint64_t field170;

    // src: reasoned name 0x1426a98b0
    FixedStringEntry(const FixedStringEntry& other);
};

FixedStringEntry::FixedStringEntry(const FixedStringEntry& other)
    : str(other.str)
    , field150(other.field150)
    , field158(other.field158)
    , field160(other.field160)
    , field168(other.field168)
    , field170(other.field170) {}

}
}   // namespace f4m_1426a98b0

// @f4 0x1426a9960
namespace f4m_1426a9960 {
// An entry's move constructor: two strings moved through their base move constructors, the value copied.
// src: reasoned names (Entry_1426a9960, Moved_1426a9960); the string move constructors are from the shared map.
struct FixedString_1426a9130 { __int64 data[0x68 / 8]; FixedString_1426a9130(FixedString_1426a9130&& other); ~FixedString_1426a9130(); };
struct FixedString_1426a8e00 { __int64 text; FixedString_1426a8e00(FixedString_1426a8e00&& other); ~FixedString_1426a8e00(); };
// A string type that moves through its base's move constructor.
template <class Base> struct Moved_1426a9960 : Base {
  Moved_1426a9960(Moved_1426a9960&& other) : Base(static_cast<Base&&>(other)) {} };
template <class T> inline T&& move_1426a9960(T& v) { return static_cast<T&&>(v); }
struct Entry_1426a9960 {
  Moved_1426a9960<FixedString_1426a9130> name;
  int value;
  Moved_1426a9960<FixedString_1426a8e00> text;
  Entry_1426a9960(Entry_1426a9960&& other);
};
Entry_1426a9960::Entry_1426a9960(Entry_1426a9960&& other)
  : name(move_1426a9960(other.name)), value(other.value), text(move_1426a9960(other.text))
{
}
}   // namespace f4m_1426a9960

// @f4 0x1426a99b0
namespace f4m_1426a99b0 {
// The large object being cleared.  src: reasoned name
struct LargeObject
{
    uint32_t m_uField00;    // 0x000
    uint8_t m_auGap04[4];
    void* m_pField08;       // 0x008
    void* m_pField10;       // 0x010
    uint8_t m_bField18;     // 0x018
    uint8_t m_auGap19[7];
    void* m_pField20;       // 0x020
    void* m_pField28;       // 0x028
    void* m_pField30;       // 0x030
    void* m_pField38;       // 0x038
    uint8_t m_bField40;     // 0x040
    uint8_t m_auGap41[0xc7];
    void* m_pField108;      // 0x108
    void* m_pField110;      // 0x110
    void* m_pField118;      // 0x118
    void* m_pField120;      // 0x120
    void* m_pField128;      // 0x128
    void* m_pField130;      // 0x130
    uint8_t m_auGap138[0x5d0];
    volatile uint8_t m_bField708;  // 0x708
};

// src: reasoned name — clears every member of the object.
LargeObject* FUN_1426a99b0(LargeObject* self)
{
    self->m_uField00 = 0;
    self->m_pField08 = NULL;
    self->m_pField10 = NULL;
    self->m_bField18 = 0;
    void** pair = &self->m_pField20;
    pair[0] = NULL;
    pair[1] = NULL;
    self->m_pField30 = NULL;
    self->m_pField38 = NULL;
    self->m_bField40 = 0;
    void* const& head = self->m_pField20;
    void*& tail = self->m_pField28;
    tail = head;
    self->m_pField108 = NULL;
    self->m_pField110 = NULL;
    self->m_pField118 = NULL;
    self->m_pField120 = NULL;
    self->m_pField128 = NULL;
    self->m_pField130 = NULL;
    self->m_bField708 = 0;
    return self;
}
}   // namespace f4m_1426a99b0

// @f4 0x1426a9a10
namespace f4m_1426a9a10 {
void FUN_1426a90a0(void* apThis);

void* FUN_1426a9a10(void* apThis)
{
	FUN_1426a90a0(apThis);
	return apThis;
}
}   // namespace f4m_1426a9a10

// @f4 0x1426a9a50
namespace f4m_1426a9a50 {
namespace bnet
{
namespace _impl
{
template <class Char>
class StdAllocator;

// src: reasoned name for fixed strings' inline storage and bookkeeping
template <class Char, size_t Capacity>
struct FixedStringStorage
{
    Char* data;
    size_t length;
    size_t capacity;
    size_t allocationSize;
    Char buffer[Capacity];
};

namespace _detail
{
// src: registered move constructor names
template <class Char, size_t Capacity, bool Overflow, bool Terminated, class Allocator>
class FixedString
{
public:
    FixedString(FixedString&& source);
    ~FixedString();

private:
    FixedStringStorage<Char, Capacity> storage;
};
}

}
}

// src: registered move constructor name
struct FixedString_1426a8f20
{
    FixedString_1426a8f20(FixedString_1426a8f20&& source);
    ~FixedString_1426a8f20();

    bnet::_impl::FixedStringStorage<char, 512> storage;
};

// src: registered move constructor name
struct FixedString_1426a9010
{
    FixedString_1426a9010(FixedString_1426a9010&& source);
    ~FixedString_1426a9010();

    bnet::_impl::FixedStringStorage<char, 40> storage;
};

namespace bnet
{
namespace _impl
{
// src: reasoned name for the implementation used by each fixed string
template <size_t Capacity, bool Overflow, bool Terminated, class Allocator>
struct FixedStringImplementation
{
    typedef _detail::FixedString<char, Capacity, Overflow, Terminated, Allocator> Type;
};

template <>
struct FixedStringImplementation<512, true, true, StdAllocator<char>>
{
    typedef FixedString_1426a8f20 Type;
};

template <>
struct FixedStringImplementation<40, true, true, StdAllocator<char>>
{
    typedef FixedString_1426a9010 Type;
};

// src: registered names for the fixed string wrapper
template <size_t Capacity, bool Overflow, bool Terminated, class Allocator>
class FixedString : public FixedStringImplementation<Capacity, Overflow, Terminated, Allocator>::Type
{
    typedef typename FixedStringImplementation<Capacity, Overflow, Terminated, Allocator>::Type Base;

public:
    FixedString(FixedString&& source) : Base(std::move(source))
    {
    }
};
}

// src: reasoned name for a record of embedded fixed strings
class StringRecord
{
public:
    StringRecord(StringRecord&& source);

private:
    _impl::FixedString<64, true, true, _impl::StdAllocator<char>> primaryText;
    _impl::FixedString<10, true, true, _impl::StdAllocator<char>> shortText;
    _impl::FixedString<32, true, true, _impl::StdAllocator<char>> secondaryText;
    _impl::FixedString<512, true, true, _impl::StdAllocator<char>> longText;
    _impl::FixedString<256, true, true, _impl::StdAllocator<char>> extendedText;
    _impl::FixedString<40, true, true, _impl::StdAllocator<char>> firstIdentifier;
    _impl::FixedString<40, true, true, _impl::StdAllocator<char>> secondIdentifier;
};

// src: reasoned name for the memberwise move constructor
StringRecord::StringRecord(StringRecord&& source)
    : primaryText(std::move(source.primaryText)),
      shortText(std::move(source.shortText)),
      secondaryText(std::move(source.secondaryText)),
      longText(std::move(source.longText)),
      extendedText(std::move(source.extendedText)),
      firstIdentifier(std::move(source.firstIdentifier)),
      secondIdentifier(std::move(source.secondIdentifier))
{
}
}
}   // namespace f4m_1426a9a50

// @f4 0x1426a9b00
namespace f4m_1426a9b00 {
// src: reasoned
struct RangeBuf {
    volatile uint64_t pBegin, pCur; uint64_t pEnd, pCap;
    volatile uint8_t bFlag;
    void Init() { pBegin = 0; pCur = 0; pEnd = 0; pCap = 0; bFlag = 0; pCur = pBegin; }
};
struct Holder {
    RangeBuf b0;
    char pad1[0x38];
    RangeBuf b1;
    char pad2[0x8];
    RangeBuf b2;
    char pad3[0x18];
    RangeBuf b3;
    char pad4[0x1f8];
    RangeBuf b4;
    char pad5[0xf8];
    RangeBuf b5;
    char pad6[0x20];
    RangeBuf b6;
};

Holder* FUN_1426a9b00(Holder* self) {
    self->b0.Init();
    self->b1.Init();
    self->b2.Init();
    self->b3.Init();
    self->b4.Init();
    self->b5.Init();
    self->b6.Init();
    return self;
}
}   // namespace f4m_1426a9b00

// @f4 0x1426a9c30
namespace f4m_1426a9c30 {
extern "C" void FUN_14262bc20(void*, void*) throw(...);
extern "C" void FUN_1426356c0(void*, void*) throw(...);
extern "C" void FUN_1426a8f20(void*, void*) throw(...);
extern "C" void FUN_1426a9010(void*, void*) throw(...);
extern "C" void FUN_1426aa960(void*, void*) throw(...);
extern "C" void FUN_1426aa830(void*, void*) throw(...);
extern "C" void FUN_1426aaa90(void*, void*) throw(...);
extern "C" void FUN_1426ab2b0(void*, void*) throw(...);
extern "C" void FUN_1426a90a0(void*, void*) throw(...);
extern "C" void FUN_14258dec0(void*, void*) throw(...);
extern "C" void FUN_14269a390(void*, void*) throw(...);
extern "C" void FUN_1426aabd0(void*, void*) throw(...);
extern "C" void FUN_1426aaf40(void*, void*) throw(...);
extern "C" void FUN_1426ab180(void*, void*) throw(...);
extern "C" void FUN_1426ab060(void*, void*) throw(...);
extern "C" void FUN_1425949a0(void*, const char*, unsigned __int64) throw(...);

namespace bnet
{
    enum Platform : int
    {
        PlatformUnknown
    };

    struct MediaImageFile
    {
        unsigned char storage[376];
    };

    struct MediaImage;
    struct MediaLink;
    struct UgcReleaseNote;

    namespace VCCS
    {
        struct AssociatedMedia
        {
            unsigned char storage[1272];
        };

        struct Price;
    }

    namespace _impl
    {
        template <class T>
        struct StdAllocator
        {
        };

        namespace _detail
        {
            template <int Size, int Flag1, int Flag2>
            struct FixedStringMove;

            template <>
            struct FixedStringMove<10, 1, 1>
            {
                static void Apply(void* destination, void* source)
                {
                    FUN_14262bc20(destination, source);
                }
            };

            template <>
            struct FixedStringMove<128, 1, 1>
            {
                static void Apply(void* destination, void* source)
                {
                    FUN_1426356c0(destination, source);
                }
            };

            template <>
            struct FixedStringMove<512, 1, 0>
            {
                static void Apply(void* destination, void* source)
                {
                    FUN_1426a8f20(destination, source);
                }
            };

            template <>
            struct FixedStringMove<33, 1, 1>
            {
                static void Apply(void* destination, void* source)
                {
                    FUN_1426a9010(destination, source);
                }
            };

            template <>
            struct FixedStringMove<40, 1, 1>
            {
                static void Apply(void* destination, void* source)
                {
                    FUN_1426a90a0(destination, source);
                }
            };

            template <>
            struct FixedStringMove<64, 1, 1>
            {
                static void Apply(void* destination, void* source)
                {
                    FUN_14258dec0(destination, source);
                }
            };

            template <>
            struct FixedStringMove<256, 1, 1>
            {
                static void Apply(void* destination, void* source)
                {
                    FUN_14269a390(destination, source);
                }
            };

            template <class Character, int Size, int Flag1, int Flag2, class Allocator>
            struct FixedString
            {
                struct DynamicBuffer
                {
                    Character* _Myfirst;
                    Character* _Mylast;
                    Character* _Myend;
                } m_dynamicBuffer;
                unsigned __int64 m_length;
                Character m_buffer[Size];

                FixedString(FixedString&& other)
                {
                    FixedStringMove<Size, Flag1, Flag2>::Apply(this, &other);
                }
                ~FixedString();
            };

            template <>
            struct FixedString<char, 50, 1, 1, StdAllocator<char> >
            {
                struct DynamicBuffer
                {
                    char* _Myfirst;
                    char* _Mylast;
                    char* _Myend;

                    DynamicBuffer() : _Myfirst(0), _Mylast(0), _Myend(0)
                    {
                    }

                    ~DynamicBuffer();
                } m_dynamicBuffer;
                unsigned __int64 m_length;
                char m_buffer[50];

                FixedString(FixedString&& other) : m_dynamicBuffer(), m_length(0)
                {
                    m_buffer[0] = 0;
                    m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;

                    const char* text = other.m_dynamicBuffer._Myfirst;
                    if (other.m_dynamicBuffer._Myend == text)
                        text = other.m_buffer;
                    FUN_1425949a0(this, text, other.m_length);
                }

                ~FixedString();
                void Append(const char* text, unsigned __int64 length);
            };
        }

        template <int Size, int Flag1, int Flag2, class Allocator>
        struct FixedString : _detail::FixedString<char, Size, Flag1, Flag2, Allocator>
        {
            typedef _detail::FixedString<char, Size, Flag1, Flag2, Allocator> Base;

            FixedString(FixedString&& other) : Base(static_cast<Base&&>(other))
            {
            }

            ~FixedString();
        };

        template <class T, int Capacity>
        struct FixedVectorMove;

        template <class T, class Allocator>
        struct VectorBase
        {
            T* _Myfirst;
            T* _Mylast;
            T* _Myend;

            VectorBase() : _Myfirst(0), _Mylast(0), _Myend(0)
            {
            }

            ~VectorBase();
        };

        template <class T, int Capacity, int Flag, class Allocator>
        struct FixedVector : VectorBase<T, Allocator>
        {
            unsigned __int64 m_size;
            unsigned char m_buffer[Capacity * sizeof(T)];

            FixedVector(FixedVector&& other)
                : VectorBase<T, Allocator>(), m_size(0)
            {
                FixedVectorMove<T, Capacity>::Apply(this, &other);
            }

            ~FixedVector();
        };

        template <class T, int Capacity>
        struct FixedVectorMove
        {
        };

        typedef FixedString<64, 1, 1, StdAllocator<char> > CategoryString;
        typedef FixedString<10, 1, 1, StdAllocator<char> > RequiredModString;
        typedef FixedString<128, 1, 1, StdAllocator<char> > RequiredDlcString;

        template <>
        struct FixedVectorMove<CategoryString, 40>
        {
            static void Apply(void* destination, void* source)
            {
                FUN_1426aa960(destination, source);
            }
        };

        template <>
        struct FixedVectorMove<RequiredModString, 16>
        {
            static void Apply(void* destination, void* source)
            {
                FUN_1426aa830(destination, source);
            }
        };

        template <>
        struct FixedVectorMove<RequiredDlcString, 16>
        {
            static void Apply(void* destination, void* source)
            {
                FUN_1426aaa90(destination, source);
            }
        };

        template <>
        struct FixedVectorMove<Platform, 10>
        {
            static void Apply(void* destination, void* source)
            {
                FUN_1426ab2b0(destination, source);
            }
        };

        template <>
        struct FixedVectorMove<MediaImage, 10>
        {
            static void Apply(void* destination, void* source)
            {
                FUN_1426aabd0(destination, source);
            }
        };

        template <>
        struct FixedVectorMove<MediaLink, 10>
        {
            static void Apply(void* destination, void* source)
            {
                FUN_1426aaf40(destination, source);
            }
        };

        template <>
        struct FixedVectorMove<UgcReleaseNote, 10>
        {
            static void Apply(void* destination, void* source)
            {
                FUN_1426ab180(destination, source);
            }
        };

        template <>
        struct FixedVectorMove<VCCS::Price, 8>
        {
            static void Apply(void* destination, void* source)
            {
                FUN_1426ab060(destination, source);
            }
        };
    }

    struct MediaImage
    {
        _impl::FixedString<70, 1, 1, _impl::StdAllocator<char> > m_name;
        _impl::FixedVector<MediaImageFile, 3, 1, _impl::StdAllocator<MediaImageFile> > m_files;
    };

    struct MediaLink
    {
        enum LinkType : int
        {
            LinkUnknown
        };

        _impl::FixedString<70, 1, 1, _impl::StdAllocator<char> > m_name;
        LinkType m_linkType;
        _impl::FixedString<300, 1, 1, _impl::StdAllocator<char> > m_url;
    };

    struct UgcReleaseNote
    {
        _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > m_id;
        int m_version;
        _impl::FixedString<32, 1, 1, _impl::StdAllocator<char> > m_versionName;
        _impl::FixedString<512, 1, 0, _impl::StdAllocator<char> > m_description;
        Platform m_platform;
        _impl::FixedString<33, 1, 1, _impl::StdAllocator<char> > m_published;
        _impl::FixedString<33, 1, 1, _impl::StdAllocator<char> > m_updated;
    };

    namespace VCCS
    {
        struct CurrencyInfoStorage
        {
            __declspec(align(8)) unsigned char storage[216];
            bool hasData;
        };

        struct Price
        {
            int m_id;
            unsigned __int64 m_amount;
            unsigned __int64 m_originalAmount;
            bool m_isOnSale;
            _impl::FixedString<200, 1, 1, _impl::StdAllocator<char> > m_tag;
            unsigned __int64 m_startTime;
            unsigned __int64 m_endTime;
            _impl::FixedVector<AssociatedMedia, 1, 1, _impl::StdAllocator<AssociatedMedia> > m_media;
            CurrencyInfoStorage m_currencyInfo;
        };
    }

    // src: PDB 1.10.155
    struct UgcContent
    {
        _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > m_contentId;
        _impl::FixedString<128, 1, 1, _impl::StdAllocator<char> > m_name;
        _impl::FixedString<512, 1, 0, _impl::StdAllocator<char> > m_description;
        _impl::FixedString<128, 1, 1, _impl::StdAllocator<char> > m_product;
        _impl::FixedString<33, 1, 1, _impl::StdAllocator<char> > m_published;
        _impl::FixedString<33, 1, 1, _impl::StdAllocator<char> > m_updated;
        _impl::FixedVector<_impl::FixedString<64, 1, 1, _impl::StdAllocator<char> >, 40, 1,
            _impl::StdAllocator<_impl::FixedString<64, 1, 1, _impl::StdAllocator<char> > > > m_categories;
        _impl::FixedVector<_impl::FixedString<10, 1, 1, _impl::StdAllocator<char> >, 16, 1,
            _impl::StdAllocator<_impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > > > m_requiredMods;
        _impl::FixedVector<_impl::FixedString<128, 1, 1, _impl::StdAllocator<char> >, 16, 1,
            _impl::StdAllocator<_impl::FixedString<128, 1, 1, _impl::StdAllocator<char> > > > m_requiredDlc;
        _impl::FixedString<50, 1, 1, _impl::StdAllocator<char> > m_language;
        _impl::FixedVector<Platform, 10, 1, _impl::StdAllocator<Platform> > m_platforms;
        int m_entitlementId;
        _impl::FixedString<40, 1, 1, _impl::StdAllocator<char> > m_authorId;
        _impl::FixedString<64, 1, 1, _impl::StdAllocator<char> > m_username;
        int m_projectId;
        int m_branchId;
        int m_version;
        unsigned __int64 m_fileSize;
        _impl::FixedString<256, 1, 1, _impl::StdAllocator<char> > m_urlPreview;
        unsigned __int64 m_previewSize;
        int m_viewCount;
        int m_followerCount;
        int m_likeCount;
        float m_rating;
        int m_ratingCount;
        bool m_isPublished;
        bool m_isSubscribed;
        bool m_isPublic;
        bool m_canBeMarkedPublic;
        _impl::FixedString<33, 1, 1, _impl::StdAllocator<char> > m_canBeMarkedPublicDate;
        bool m_isWip;
        int m_downloadCount;
        int m_weekDownloadCount;
        bool m_isBrief;
        _impl::FixedVector<MediaImage, 10, 1, _impl::StdAllocator<MediaImage> > m_mediaImages;
        _impl::FixedVector<MediaLink, 10, 1, _impl::StdAllocator<MediaLink> > m_mediaLinks;
        _impl::FixedVector<UgcReleaseNote, 10, 1, _impl::StdAllocator<UgcReleaseNote> > m_releaseNotes;
        _impl::FixedVector<Platform, 10, 1, _impl::StdAllocator<Platform> > m_publicPlatforms;
        _impl::FixedVector<Platform, 10, 1, _impl::StdAllocator<Platform> > m_privatePlatforms;
        bool m_cc_isCreationClubContent;
        int m_cc_catalogItemId;
        _impl::FixedVector<VCCS::Price, 8, 1, _impl::StdAllocator<VCCS::Price> > m_priceList;
        bool m_isBundle;

        UgcContent(UgcContent&& other);
    };

    UgcContent::UgcContent(UgcContent&& other)
        : m_contentId(std::move(other.m_contentId)),
          m_name(std::move(other.m_name)),
          m_description(std::move(other.m_description)),
          m_product(std::move(other.m_product)),
          m_published(std::move(other.m_published)),
          m_updated(std::move(other.m_updated)),
          m_categories(std::move(other.m_categories)),
          m_requiredMods(std::move(other.m_requiredMods)),
          m_requiredDlc(std::move(other.m_requiredDlc)),
          m_language(std::move(other.m_language)),
          m_platforms(std::move(other.m_platforms)),
          m_entitlementId(other.m_entitlementId),
          m_authorId(std::move(other.m_authorId)),
          m_username(std::move(other.m_username)),
          m_projectId(other.m_projectId),
          m_branchId(other.m_branchId),
          m_version(other.m_version),
          m_fileSize(other.m_fileSize),
          m_urlPreview(std::move(other.m_urlPreview)),
          m_previewSize(other.m_previewSize),
          m_viewCount(other.m_viewCount),
          m_followerCount(other.m_followerCount),
          m_likeCount(other.m_likeCount),
          m_rating(other.m_rating),
          m_ratingCount(other.m_ratingCount),
          m_isPublished(other.m_isPublished),
          m_isSubscribed(other.m_isSubscribed),
          m_isPublic(other.m_isPublic),
          m_canBeMarkedPublic(other.m_canBeMarkedPublic),
          m_canBeMarkedPublicDate(std::move(other.m_canBeMarkedPublicDate)),
          m_isWip(other.m_isWip),
          m_downloadCount(other.m_downloadCount),
          m_weekDownloadCount(other.m_weekDownloadCount),
          m_isBrief(other.m_isBrief),
          m_mediaImages(std::move(other.m_mediaImages)),
          m_mediaLinks(std::move(other.m_mediaLinks)),
          m_releaseNotes(std::move(other.m_releaseNotes)),
          m_publicPlatforms(std::move(other.m_publicPlatforms)),
          m_privatePlatforms(std::move(other.m_privatePlatforms)),
          m_cc_isCreationClubContent(other.m_cc_isCreationClubContent),
          m_cc_catalogItemId(other.m_cc_catalogItemId),
          m_priceList(std::move(other.m_priceList)),
          m_isBundle(other.m_isBundle)
    {
    }
}
}   // namespace f4m_1426a9c30
