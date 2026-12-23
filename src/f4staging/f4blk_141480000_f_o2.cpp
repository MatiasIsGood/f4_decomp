// src/f4staging/f4blk_141480000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string>
#include <vector>
#include <memory>

// @f4 0x14148f020
namespace f4m_14148f020 {
void FreeDefaultAlignedAllocation(void* memory);

// The allocator of the engine's standard containers.  src: reasoned name
template <class T>
class GameAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind {
        typedef GameAllocator<U> other;
    };

    GameAllocator() {}
    GameAllocator(const GameAllocator&) {}
    template <class U>
    GameAllocator(const GameAllocator<U>&) {}

    pointer address(reference value) const { return &value; }
    const_pointer address(const_reference value) const { return &value; }
    pointer allocate(size_type count);
    pointer allocate(size_type count, const void*) { return allocate(count); }
    void deallocate(pointer memory, size_type) { FreeDefaultAlignedAllocation(memory); }
    void construct(pointer where, const T& value) { new (static_cast<void*>(where)) T(value); }
    template <class U>
    void destroy(U* where) { where->~U(); }
    size_type max_size() const { return static_cast<size_type>(-1) / sizeof(T); }
};

template <class T, class U>
inline bool operator==(const GameAllocator<T>&, const GameAllocator<U>&) { return true; }
template <class T, class U>
inline bool operator!=(const GameAllocator<T>&, const GameAllocator<U>&) { return false; }

typedef std::basic_string<char, std::char_traits<char>, GameAllocator<char> > GameString;
// A vector of strings (begin, end, capacity end).
struct GameStringList {
    GameString* first;
    GameString* last;
    GameString* end;
};

// Destroys every string and frees the block.
void FUN_14148f020(GameStringList* list) {
    if (list->first) {
        GameString* last = list->last;
        for (GameString* string = list->first; string != last; ++string) {
            string->~GameString();
        }
        FreeDefaultAlignedAllocation(list->first);
        list->first = 0;
        list->last = 0;
        list->end = 0;
    }
}
}   // namespace f4m_14148f020

// @f4 0x14148f0a0
namespace f4m_14148f0a0 {
// src: RTTI / modding community -- an array of short-string elements with
// a heap fallback for long strings; this is its destructor.

void FreeDefaultAlignedAllocation(void* ptr);

struct StringElement {
    union {
        void* data;
        char inlineBuffer[8];
    };
    uint64_t unk08;
    uint64_t length;
    uint64_t capacity;
    uint64_t unk20;
};

struct StringArray {
    StringElement* first;
    StringElement* last;
    void* unk10;
};

void FUN_14148f0a0(StringArray* array)
{
    StringElement* item = array->first;
    if (!item)
        return;

    StringElement* const end = array->last;
    for (; item != end; ++item) {
        if (item->capacity >= 0x10)
            FreeDefaultAlignedAllocation(item->data);
        item->capacity = 0xf;
        item->length = 0;
        item->inlineBuffer[0] = 0;
    }

    FreeDefaultAlignedAllocation(array->first);
    array->first = nullptr;
    array->last = nullptr;
    array->unk10 = nullptr;
}
}   // namespace f4m_14148f0a0

// @f4 0x14148f1e0
namespace f4m_14148f1e0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

// src: a string in the executable ("deque<T> too long"): std::deque's length error (_Xlen), first instantiation.
void FUN_14148f1e0()
{
    std::_Xlength_error("deque<T> too long");
}
}   // namespace f4m_14148f1e0

// @f4 0x14148f200
namespace f4m_14148f200 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

// src: a string in the executable ("deque<T> too long"): std::deque's length error (_Xlen), second instantiation.
void FUN_14148f200()
{
    std::_Xlength_error("deque<T> too long");
}
}   // namespace f4m_14148f200

// @f4 0x14148f220
namespace f4m_14148f220 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

// src: a string in the executable ("deque<T> too long"): std::deque's length error (_Xlen), third instantiation.
void FUN_14148f220()
{
    std::_Xlength_error("deque<T> too long");
}
}   // namespace f4m_14148f220

// @f4 0x14148f240
namespace f4m_14148f240 {
// FUN_14148f240: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_14148f240()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14148f240

// @f4 0x14148f260
namespace f4m_14148f260 {
// FUN_14148f260: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_14148f260()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14148f260

// @f4 0x14148f280
namespace f4m_14148f280 {
// FUN_14148f280: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_14148f280()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14148f280

// @f4 0x14148f2a0
namespace f4m_14148f2a0 {
// FUN_14148f2a0: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_14148f2a0()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14148f2a0

// @f4 0x14148f2c0
namespace f4m_14148f2c0 {
// FUN_14148f2c0: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_14148f2c0()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14148f2c0

// @f4 0x14148f6b0
namespace f4m_14148f6b0 {
struct Entry_14148f6b0 {
    uint32_t id;
    uint8_t rest[0x1c];
};

struct Queue_14148f6b0 {
    uint8_t pad0[0x28];
    uint8_t list[0x20];     // 0x28
    int32_t cursor;         // 0x48

    bool FUN_14148f6b0(void* a, void* b, uint32_t target);
};

void FUN_14148f590(Queue_14148f6b0* q, void* a, void* b, int zero);
bool FUN_14149d4e0(Queue_14148f6b0* q, Entry_14148f6b0* out);
void FUN_14149eb50(void* list, int64_t index);

bool Queue_14148f6b0::FUN_14148f6b0(void* a, void* b, uint32_t target)
{
    FUN_14148f590(this, a, b, 0);
    int64_t index = cursor;
    Entry_14148f6b0 value;
    do {
        if (!FUN_14149d4e0(this, &value))
            FUN_14149eb50(list, index);
    } while (value.id != target && value.id != 0);
    FUN_14149eb50(list, index);
    return false;
}
}   // namespace f4m_14148f6b0

// @f4 0x14148f760
namespace f4m_14148f760 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* FUN_14148f760(void* apThis, unsigned __int64 auiCount)
{
	void* pMemory = 0;
	if (auiCount == 0)
		;
	else if (0x1fffffffffffffff < auiCount || (pMemory = AllocateDefaultAlignedBytes(auiCount * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace f4m_14148f760

// @f4 0x14148f7a0
namespace f4m_14148f7a0 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* FUN_14148f7a0(void* apThis, unsigned __int64 auiCount)
{
	void* pMemory = 0;
	if (auiCount == 0)
		;
	else if (0x1fffffffffffffff < auiCount || (pMemory = AllocateDefaultAlignedBytes(auiCount * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace f4m_14148f7a0

// @f4 0x14148f7e0
namespace f4m_14148f7e0 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* FUN_14148f7e0(void* apThis, unsigned __int64 auiCount)
{
	void* pMemory = 0;
	if (auiCount == 0)
		;
	else if (0x1fffffffffffffff < auiCount || (pMemory = AllocateDefaultAlignedBytes(auiCount * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace f4m_14148f7e0

// @f4 0x14148f820
namespace f4m_14148f820 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* FUN_14148f820(void* apThis, unsigned __int64 auiCount)
{
	void* pMemory = 0;
	if (auiCount == 0)
		;
	else if (0x1fffffffffffffff < auiCount || (pMemory = AllocateDefaultAlignedBytes(auiCount * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace f4m_14148f820

// @f4 0x14148f860
namespace f4m_14148f860 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* FUN_14148f860(void* apThis, unsigned __int64 auiCount)
{
	void* pMemory = 0;
	if (auiCount == 0)
		;
	else if (0x1fffffffffffffff < auiCount || (pMemory = AllocateDefaultAlignedBytes(auiCount * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace f4m_14148f860

// @f4 0x14148f8a0
namespace f4m_14148f8a0 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 88-byte element
struct Element_14148f8a0 {
    char data[88];
};

// src: reasoned (std::_Allocate<T> for a 88-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148f8a0* FUN_14148f8a0(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148f8a0) < count || (p = FUN_1400030d0(count * sizeof(Element_14148f8a0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148f8a0*>(p);
}
}   // namespace f4m_14148f8a0

// @f4 0x14148f8e0
namespace f4m_14148f8e0 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element_14148f8e0 {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148f8e0* FUN_14148f8e0(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148f8e0) < count || (p = FUN_1400030d0(count * sizeof(Element_14148f8e0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148f8e0*>(p);
}
}   // namespace f4m_14148f8e0

// @f4 0x14148f920
namespace f4m_14148f920 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 48-byte element
struct Element_14148f920 {
    char data[48];
};

// src: reasoned (std::_Allocate<T> for a 48-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148f920* FUN_14148f920(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148f920) < count || (p = FUN_1400030d0(count * sizeof(Element_14148f920))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148f920*>(p);
}
}   // namespace f4m_14148f920

// @f4 0x14148f960
namespace f4m_14148f960 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 48-byte element
struct Element_14148f960 {
    char data[48];
};

// src: reasoned (std::_Allocate<T> for a 48-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148f960* FUN_14148f960(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148f960) < count || (p = FUN_1400030d0(count * sizeof(Element_14148f960))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148f960*>(p);
}
}   // namespace f4m_14148f960

// @f4 0x14148f9a0
namespace f4m_14148f9a0 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 16-byte element
struct Element_14148f9a0 {
    char data[16];
};

// src: reasoned (std::_Allocate<T> for a 16-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148f9a0* FUN_14148f9a0(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148f9a0) < count || (p = FUN_1400030d0(count * sizeof(Element_14148f9a0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148f9a0*>(p);
}
}   // namespace f4m_14148f9a0

// @f4 0x14148f9e0
namespace f4m_14148f9e0 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 32-byte element
struct Element_14148f9e0 {
    char data[32];
};

// src: reasoned (std::_Allocate<T> for a 32-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148f9e0* FUN_14148f9e0(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148f9e0) < count || (p = FUN_1400030d0(count * sizeof(Element_14148f9e0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148f9e0*>(p);
}
}   // namespace f4m_14148f9e0

// @f4 0x14148fa20
namespace f4m_14148fa20 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element_14148fa20 {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148fa20* FUN_14148fa20(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148fa20) < count || (p = FUN_1400030d0(count * sizeof(Element_14148fa20))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148fa20*>(p);
}
}   // namespace f4m_14148fa20

// @f4 0x14148fa60
namespace f4m_14148fa60 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element_14148fa60 {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148fa60* FUN_14148fa60(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148fa60) < count || (p = FUN_1400030d0(count * sizeof(Element_14148fa60))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148fa60*>(p);
}
}   // namespace f4m_14148fa60

// @f4 0x14148faa0
namespace f4m_14148faa0 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 40-byte element
struct Element_14148faa0 {
    char data[40];
};

// src: reasoned (std::_Allocate<T> for a 40-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148faa0* FUN_14148faa0(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148faa0) < count || (p = FUN_1400030d0(count * sizeof(Element_14148faa0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148faa0*>(p);
}
}   // namespace f4m_14148faa0

// @f4 0x14148fae0
namespace f4m_14148fae0 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* FUN_14148fae0(void* apThis, unsigned __int64 auiCount)
{
	void* pMemory = 0;
	if (auiCount == 0)
		;
	else if (0x1fffffffffffffff < auiCount || (pMemory = AllocateDefaultAlignedBytes(auiCount * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace f4m_14148fae0

// @f4 0x14148fb20
namespace f4m_14148fb20 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* FUN_14148fb20(void* apThis, unsigned __int64 auiCount)
{
	void* pMemory = 0;
	if (auiCount == 0)
		;
	else if (0x1fffffffffffffff < auiCount || (pMemory = AllocateDefaultAlignedBytes(auiCount * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace f4m_14148fb20

// @f4 0x14148fb60
namespace f4m_14148fb60 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* FUN_14148fb60(void* apThis, unsigned __int64 auiCount)
{
	void* pMemory = 0;
	if (auiCount == 0)
		;
	else if (0x1fffffffffffffff < auiCount || (pMemory = AllocateDefaultAlignedBytes(auiCount * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace f4m_14148fb60

// @f4 0x14148fba0
namespace f4m_14148fba0 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* FUN_14148fba0(void* apThis, unsigned __int64 auiCount)
{
	void* pMemory = 0;
	if (auiCount == 0)
		;
	else if (0x1fffffffffffffff < auiCount || (pMemory = AllocateDefaultAlignedBytes(auiCount * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace f4m_14148fba0

// @f4 0x14148fbe0
namespace f4m_14148fbe0 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* FUN_14148fbe0(void* apThis, unsigned __int64 auiCount)
{
	void* pMemory = 0;
	if (auiCount == 0)
		;
	else if (0x1fffffffffffffff < auiCount || (pMemory = AllocateDefaultAlignedBytes(auiCount * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace f4m_14148fbe0

// @f4 0x14148fc20
namespace f4m_14148fc20 {
void* AllocateDefaultAlignedBytes(size_t size); // the engine's default allocator

// src: reasoned (an 88-byte element)
struct Element_14148fc20
{
    uint8_t data[0x58];
};

// src: reasoned (an STL allocator on the engine heap)
struct Allocator_14148fc20
{
    Element_14148fc20* FUN_14148fc20(size_t count);
};

// allocate(count): room for count elements; throws bad_alloc on overflow or failure.
Element_14148fc20* Allocator_14148fc20::FUN_14148fc20(size_t count)
{
    void* memory = NULL;
    if (count != 0)
    {
        if ((size_t)-1 / sizeof(Element_14148fc20) < count ||
            (memory = AllocateDefaultAlignedBytes(count * sizeof(Element_14148fc20))) == NULL)
        {
            std::_Xbad_alloc();
        }
    }
    return static_cast<Element_14148fc20*>(memory);
}
}   // namespace f4m_14148fc20

// @f4 0x14148fc60
namespace f4m_14148fc60 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element_14148fc60 {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148fc60* FUN_14148fc60(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148fc60) < count || (p = FUN_1400030d0(count * sizeof(Element_14148fc60))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148fc60*>(p);
}
}   // namespace f4m_14148fc60

// @f4 0x14148fca0
namespace f4m_14148fca0 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 48-byte element
struct Element_14148fca0 {
    char data[48];
};

// src: reasoned (std::_Allocate<T> for a 48-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148fca0* FUN_14148fca0(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148fca0) < count || (p = FUN_1400030d0(count * sizeof(Element_14148fca0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148fca0*>(p);
}
}   // namespace f4m_14148fca0

// @f4 0x14148fce0
namespace f4m_14148fce0 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 48-byte element
struct Element_14148fce0 {
    char data[48];
};

// src: reasoned (std::_Allocate<T> for a 48-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148fce0* FUN_14148fce0(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148fce0) < count || (p = FUN_1400030d0(count * sizeof(Element_14148fce0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148fce0*>(p);
}
}   // namespace f4m_14148fce0

// @f4 0x14148fd20
namespace f4m_14148fd20 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 16-byte element
struct Element_14148fd20 {
    char data[16];
};

// src: reasoned (std::_Allocate<T> for a 16-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148fd20* FUN_14148fd20(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148fd20) < count || (p = FUN_1400030d0(count * sizeof(Element_14148fd20))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148fd20*>(p);
}
}   // namespace f4m_14148fd20

// @f4 0x14148fd60
namespace f4m_14148fd60 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 32-byte element
struct Element_14148fd60 {
    char data[32];
};

// src: reasoned (std::_Allocate<T> for a 32-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148fd60* FUN_14148fd60(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148fd60) < count || (p = FUN_1400030d0(count * sizeof(Element_14148fd60))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148fd60*>(p);
}
}   // namespace f4m_14148fd60

// @f4 0x14148fda0
namespace f4m_14148fda0 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element_14148fda0 {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148fda0* FUN_14148fda0(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148fda0) < count || (p = FUN_1400030d0(count * sizeof(Element_14148fda0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148fda0*>(p);
}
}   // namespace f4m_14148fda0

// @f4 0x14148fde0
namespace f4m_14148fde0 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element_14148fde0 {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148fde0* FUN_14148fde0(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148fde0) < count || (p = FUN_1400030d0(count * sizeof(Element_14148fde0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148fde0*>(p);
}
}   // namespace f4m_14148fde0

// @f4 0x14148fe20
namespace f4m_14148fe20 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 40-byte element
struct Element_14148fe20 {
    char data[40];
};

// src: reasoned (std::_Allocate<T> for a 40-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148fe20* FUN_14148fe20(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148fe20) < count || (p = FUN_1400030d0(count * sizeof(Element_14148fe20))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148fe20*>(p);
}
}   // namespace f4m_14148fe20
