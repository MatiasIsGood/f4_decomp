// src/f4staging/f4blk_142580000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14258e000
namespace f4m_14258e000 {
// src: PC_PDB_2019 0x14258e000
// bnet::_impl FixedString default constructor (base class, N=96): clear the members, orphan any iterators
// through the CRT's container base, then point the second member at the first.
namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocatorB {
public:
	StdAllocatorB() {}
	~StdAllocatorB();
};

namespace _detail {

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString();

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<char, 96, 1, 1, StdAllocatorB<char> >;

}
}
}
}   // namespace f4m_14258e000

// @f4 0x14258e040
namespace f4m_14258e040 {
// src: PC_PDB_2019 0x14258e040

namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

extern void FUN_142594df0(void *self, const char *s);

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString(const C *ptr);

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString(const C *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	FUN_142594df0(this, ptr);
}

template FixedString<char, 128, 1, 1, StdAllocator<char> >::FixedString(const char *);

}
}
}
}   // namespace f4m_14258e040

// @f4 0x14258e0a0
namespace f4m_14258e0a0 {
// src: PC_PDB_2019 0x14258e0a0
// bnet::_impl FixedString default constructor (base class, N=128): clear the members, orphan any iterators
// through the CRT's container base, then point the second member at the first.
namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString();

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<char, 128, 1, 1, StdAllocator<char> >;

}
}
}
}   // namespace f4m_14258e0a0

// @f4 0x14258e1a0
namespace f4m_14258e1a0 {
uint64_t FUN_1425ddfd0(uint64_t);

uint64_t FUN_14258e1a0(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    if (arg2 == 0) {
        return arg1;
    }
    FUN_1425ddfd0(arg2 + 0x10);
    return arg1;
}
}   // namespace f4m_14258e1a0

// @f4 0x14258e420
namespace f4m_14258e420 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_14258e420(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_14258e420

// @f4 0x14258e470
namespace f4m_14258e470 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_14258e470(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_14258e470

// @f4 0x14258e4c0
namespace f4m_14258e4c0 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_14258e4c0(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_14258e4c0

// @f4 0x14258e510
namespace f4m_14258e510 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_14258e510(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_14258e510

// @f4 0x14258e560
namespace f4m_14258e560 {
typedef void (*PointerDeleter)(void*);

struct PointerWithDeleter {
    PointerWithDeleter(void* pointer, PointerDeleter deleter);

    void* m_ptr;
    PointerDeleter m_deleter;
};

extern const char DAT_143038420[];
bool FUN_14259b540(const char* expression, const char* message, const char* file, int line);

// src: string m_ptr == nullptr || m_deleter != nullptr; REASONED constructs a pointer/deleter pair.
PointerWithDeleter::PointerWithDeleter(void* pointer, PointerDeleter deleter)
    : m_ptr(pointer), m_deleter(deleter) {
    if (m_ptr && !m_deleter &&
        FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr",
                      "Expected no deleter with null pointer", DAT_143038420, 90)) {
        __debugbreak();
    }
}
}   // namespace f4m_14258e560

// @f4 0x14258e5b0
namespace f4m_14258e5b0 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_14258e5b0(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_14258e5b0

// @f4 0x14258e600
namespace f4m_14258e600 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_14258e600(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_14258e600

// @f4 0x14258e650
namespace f4m_14258e650 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_14258e650(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_14258e650

// @f4 0x14258e6a0
namespace f4m_14258e6a0 {
extern "C" {
    extern char DAT_143038420[];
    bool FUN_14259b540(const char* expression, const char* message, const void* source, uint32_t line);
}

// Constructs a pointer/deleter pair, then verifies that a non-null pointer always
// has an accompanying deleter.
void* FUN_14258e6a0(void* self, void* ptr, void* deleter)
{
    *(void**)self = ptr;
    *((void**)self + 1) = deleter;

    if (ptr != nullptr && deleter == nullptr)
    {
        if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr",
                          "Expected no deleter with null pointer",
                          DAT_143038420, 90))
        {
            __debugbreak();
        }
    }

    return self;
}
}   // namespace f4m_14258e6a0
