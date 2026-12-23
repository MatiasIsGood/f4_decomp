// src/f4staging/f4blk_142660000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <memory>
#include <utility>
#include <stdint.h>

// @f4 0x142663010
namespace f4m_142663010 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142663010

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_1425ab850(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_142663010(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = FUN_14259b7f0(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                FUN_1425ab850(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_1425ab850(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_1425ab850(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_1425ab850(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_142663010

// @f4 0x142663190
namespace f4m_142663190 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142663190

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_142665bb0(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_142663190(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = FUN_14259b7f0(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                FUN_142665bb0(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_142665bb0(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_142665bb0(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_142665bb0(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_142663190

// @f4 0x142663310
namespace f4m_142663310 {
// bnet heap free hook (StdAllocator::deallocate)
extern void (*DAT_1465a34c0)(void* ptr);

namespace bnet
{
	template <class T>
	class StdAllocator : public std::allocator<T>
	{
	public:
		template <class U> struct rebind { typedef StdAllocator<U> other; };
		StdAllocator() {}
		template <class U> StdAllocator(const StdAllocator<U>&) {}
		void deallocate(T* ptr, size_t) { DAT_1465a34c0(ptr); }
	};
}

// bnet::DynFixedString<40>: heap vector, length, inline buffer (0x48 bytes); Append is FUN_1425ab850.
class DynFixedString_1425ab850
{
public:
	DynFixedString_1425ab850(const DynFixedString_1425ab850& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		FUN_1425ab850(rhs.c_str(), rhs.size());
	}

	DynFixedString_1425ab850& operator=(const DynFixedString_1425ab850& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		FUN_1425ab850(rhs.c_str(), rhs.size());
		return *this;
	}

	void FUN_1425ab850(const char* text, size_t length);   // Append

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[40];                                      // 20
};

// bnet::DynFixedString<64> (0x60 bytes).
class DynFixedString_142665bb0
{
public:
	DynFixedString_142665bb0(const DynFixedString_142665bb0& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
	}

	DynFixedString_142665bb0& operator=(const DynFixedString_142665bb0& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
		return *this;
	}

	void Append(const char* text, size_t length);

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[64];                                      // 20
};

int FUN_14259b780(const char* lhs, const char* rhs);   // string compare

// Element of the heap (0xa8 bytes): two strings, ordered by the second.
struct StringPair_142663960
{
	bool operator<(const StringPair_142663960& rhs) const
	{
		return FUN_14259b780(second.c_str(), rhs.second.c_str()) < 0;
	}

	DynFixedString_1425ab850 first;     // 00
	DynFixedString_142665bb0 second;    // 48
};

// std::_Push_heap<StringPair*, ptrdiff_t, StringPair>
void FUN_142664080(StringPair_142663960* _First, ptrdiff_t _Hole, ptrdiff_t _Top, StringPair_142663960&& _Val);

// std::_Adjust_heap<StringPair*, ptrdiff_t, StringPair>: percolate _Hole to _Bottom, then push _Val, using operator<
void FUN_142663310(StringPair_142663960* _First, ptrdiff_t _Hole, ptrdiff_t _Bottom, StringPair_142663960&& _Val)
{
	ptrdiff_t _Top = _Hole;
	ptrdiff_t _Idx = 2 * _Hole + 2;

	for (; _Idx < _Bottom; _Idx = 2 * _Idx + 2)
	{	// move _Hole down to larger child
		if (*(_First + _Idx) < *(_First + (_Idx - 1)))
			--_Idx;
		*(_First + _Hole) = std::move(*(_First + _Idx)), _Hole = _Idx;
	}

	if (_Idx == _Bottom)
	{	// only child at bottom, move _Hole down to it
		*(_First + _Hole) = std::move(*(_First + (_Bottom - 1)));
		_Hole = _Bottom - 1;
	}
	FUN_142664080(_First, _Hole, _Top, std::move(_Val));
}
}   // namespace f4m_142663310

// @f4 0x1426634c0
namespace f4m_1426634c0 {
// src: reasoned name -- walks a run of large nodes and releases the two
// three-pointer holders each node owns through the registered cleanup callback.
typedef void (*CleanupFn)(void*);
extern CleanupFn DAT_1465a34c0;

struct HeldBlock {
    void* object;
    void* field08;
    void* field10;
};

struct Node {
    HeldBlock first;   // 0x00
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    HeldBlock second;  // 0x48
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
};

void FUN_1426634c0(Node* begin, Node* end)
{
    if (begin == end)
        return;

    Node* it = begin;
    do {
        if (it) {
            if (it->second.object) {
                DAT_1465a34c0(it->second.object);
                it->second.object = nullptr;
                it->second.field08 = nullptr;
                it->second.field10 = nullptr;
            }
            if (it->first.object) {
                DAT_1465a34c0(it->first.object);
                it->first.object = nullptr;
                it->first.field08 = nullptr;
                it->first.field10 = nullptr;
            }
        }
        it = reinterpret_cast<Node*>(reinterpret_cast<char*>(it) + 0xa8);
    } while (it != end);
}
}   // namespace f4m_1426634c0

// @f4 0x1426635b0
namespace f4m_1426635b0 {
extern void (*DAT_1465a34c0)(void* memory);  // installed free routine

// A begin/end/capacity buffer released through the installed free routine.
struct FreeRoutineBuffer
{
    void Release()
    {
        if (begin)
        {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* begin;     // 00
    void* end;       // 08
    void* capacity;  // 10
};

struct BufferPairOwner
{
    FreeRoutineBuffer first;   // 00
    char              pad18[0x30];
    FreeRoutineBuffer second;  // 48
};

void FUN_1426635b0(void* context, void* userData, BufferPairOwner* owner)
{
    if (owner)
    {
        owner->second.Release();
        owner->first.Release();
    }
}
}   // namespace f4m_1426635b0

// @f4 0x142663610
namespace f4m_142663610 {
// The element type; its constructor from another element is FUN_142665030.
struct Element_142663610;

Element_142663610* FUN_142665030(Element_142663610* a_this, Element_142663610& a_source);

struct Element_142663610
{
    void* m_unk00;

    Element_142663610(Element_142663610&& a_source) { FUN_142665030(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator_142663610
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void FUN_142663610(std::_Wrap_int, ElementAllocator_142663610&, Element_142663610* a_where, Element_142663610&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element_142663610(std::forward<Element_142663610>(a_value));
}
}   // namespace f4m_142663610

// @f4 0x142663b10
namespace f4m_142663b10 {
uint64_t FUN_14259b780(uint64_t, uint64_t);
void FUN_142664bc0(uint64_t, uint64_t);

void FUN_142663b10(int64_t argument1,int64_t argument2,int64_t argument3)

{
  int value1;
  int64_t value2;
  int64_t value3;
  
  value3 = *(int64_t *)(argument1 + 0x48);
  if (*(int64_t *)(argument1 + 0x58) == value3) {
    value3 = argument1 + 0x68;
  }
  value2 = *(int64_t *)(argument2 + 0x48);
  if (*(int64_t *)(argument2 + 0x58) == value2) {
    value2 = argument2 + 0x68;
  }
  value1 = (int)(FUN_14259b780((uint64_t)(value2),(uint64_t)(value3)));
  if (value1 < 0) {
    FUN_142664bc0((uint64_t)(argument2),(uint64_t)(argument1));
  }
  value3 = *(int64_t *)(argument2 + 0x48);
  if (*(int64_t *)(argument2 + 0x58) == value3) {
    value3 = argument2 + 0x68;
  }
  value2 = *(int64_t *)(argument3 + 0x48);
  if (*(int64_t *)(argument3 + 0x58) == value2) {
    value2 = argument3 + 0x68;
  }
  value1 = (int)(FUN_14259b780((uint64_t)(value2),(uint64_t)(value3)));
  if (value1 < 0) {
    FUN_142664bc0((uint64_t)(argument3),(uint64_t)(argument2));
    value3 = *(int64_t *)(argument1 + 0x48);
    if (*(int64_t *)(argument1 + 0x58) == value3) {
      value3 = argument1 + 0x68;
    }
    value2 = *(int64_t *)(argument2 + 0x48);
    if (*(int64_t *)(argument2 + 0x58) == value2) {
      value2 = argument2 + 0x68;
    }
    value1 = (int)(FUN_14259b780((uint64_t)(value2),(uint64_t)(value3)));
    if (value1 < 0) {
      FUN_142664bc0((uint64_t)(argument2),(uint64_t)(argument1));
    }
  }
  return;
}
}   // namespace f4m_142663b10

// @f4 0x142663bd0
namespace f4m_142663bd0 {
void FUN_142663b10(void* first, void* last, void* result);

void FUN_142663bd0(void* first, void* middle, void* last)
{
    ptrdiff_t count = (static_cast<char*>(last) - static_cast<char*>(first)) / 0xa8;

    if (count > 0x28)
    {
        ptrdiff_t step = (count + 1) / 8;
        char* p1 = static_cast<char*>(first) + step * 0xa8;
        char* p2 = static_cast<char*>(first) + step * 0x150;

        FUN_142663b10(first, p1, p2);
        FUN_142663b10(static_cast<char*>(middle) - step * 0xa8, middle, static_cast<char*>(middle) + step * 0xa8);
        FUN_142663b10(static_cast<char*>(last) - step * 0x150, static_cast<char*>(last) - step * 0xa8, last);
        return FUN_142663b10(p1, middle, static_cast<char*>(last) - step * 0xa8);
    }

    return FUN_142663b10(first, middle, last);
}
}   // namespace f4m_142663bd0

// @f4 0x142663ce0
namespace f4m_142663ce0 {
// bnet heap free hook (StdAllocator::deallocate)
extern void (*DAT_1465a34c0)(void* ptr);

namespace bnet
{
	template <class T>
	class StdAllocator : public std::allocator<T>
	{
	public:
		template <class U> struct rebind { typedef StdAllocator<U> other; };
		StdAllocator() {}
		template <class U> StdAllocator(const StdAllocator<U>&) {}
		void deallocate(T* ptr, size_t) { DAT_1465a34c0(ptr); }
	};
}

// bnet::DynFixedString<40>: heap vector, length, inline buffer (0x48 bytes); Append is FUN_1425ab850.
class DynFixedString_1425ab850
{
public:
	DynFixedString_1425ab850(const DynFixedString_1425ab850& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		FUN_1425ab850(rhs.c_str(), rhs.size());
	}

	DynFixedString_1425ab850& operator=(const DynFixedString_1425ab850& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		FUN_1425ab850(rhs.c_str(), rhs.size());
		return *this;
	}

	void FUN_1425ab850(const char* text, size_t length);   // Append

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[40];                                      // 20
};

// bnet::DynFixedString<64> (0x60 bytes).
class DynFixedString_142665bb0
{
public:
	DynFixedString_142665bb0(const DynFixedString_142665bb0& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
	}

	DynFixedString_142665bb0& operator=(const DynFixedString_142665bb0& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
		return *this;
	}

	void Append(const char* text, size_t length);

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[64];                                      // 20
};

int FUN_14259b780(const char* lhs, const char* rhs);   // string compare

// Element of the heap (0xa8 bytes): two strings, ordered by the second.
struct StringPair_142663960
{
	bool operator<(const StringPair_142663960& rhs) const
	{
		return FUN_14259b780(second.c_str(), rhs.second.c_str()) < 0;
	}

	DynFixedString_1425ab850 first;     // 00
	DynFixedString_142665bb0 second;    // 48
};

// std::_Copy_impl<StringPair*, StringPair*>(_First, _Last, _Dest, _Nonscalar_ptr_iterator_tag)
StringPair_142663960* FUN_142663ce0(StringPair_142663960* _First, StringPair_142663960* _Last, StringPair_142663960* _Dest)
{
	for (; _First != _Last; ++_Dest, ++_First)
		*_Dest = *_First;
	return (_Dest);
}
}   // namespace f4m_142663ce0

// @f4 0x142663dc0
namespace f4m_142663dc0 {
// bnet heap free hook (StdAllocator::deallocate)
extern void (*DAT_1465a34c0)(void* ptr);

namespace bnet
{
	template <class T>
	class StdAllocator : public std::allocator<T>
	{
	public:
		template <class U> struct rebind { typedef StdAllocator<U> other; };
		StdAllocator() {}
		template <class U> StdAllocator(const StdAllocator<U>&) {}
		void deallocate(T* ptr, size_t) { DAT_1465a34c0(ptr); }
	};
}

// bnet::DynFixedString<40>: heap vector, length, inline buffer (0x48 bytes); Append is FUN_1425ab850.
class DynFixedString_1425ab850
{
public:
	DynFixedString_1425ab850(const DynFixedString_1425ab850& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		FUN_1425ab850(rhs.c_str(), rhs.size());
	}

	DynFixedString_1425ab850& operator=(const DynFixedString_1425ab850& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		FUN_1425ab850(rhs.c_str(), rhs.size());
		return *this;
	}

	void FUN_1425ab850(const char* text, size_t length);   // Append

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[40];                                      // 20
};

// bnet::DynFixedString<64> (0x60 bytes).
class DynFixedString_142665bb0
{
public:
	DynFixedString_142665bb0(const DynFixedString_142665bb0& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
	}

	DynFixedString_142665bb0& operator=(const DynFixedString_142665bb0& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
		return *this;
	}

	void Append(const char* text, size_t length);

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[64];                                      // 20
};

int FUN_14259b780(const char* lhs, const char* rhs);   // string compare

// Element of the heap (0xa8 bytes): two strings, ordered by the second.
struct StringPair_142663960
{
	bool operator<(const StringPair_142663960& rhs) const
	{
		return FUN_14259b780(second.c_str(), rhs.second.c_str()) < 0;
	}

	DynFixedString_1425ab850 first;     // 00
	DynFixedString_142665bb0 second;    // 48
};

// std::_Move_backward<StringPair*, StringPair*>(_First, _Last, _Dest, _Nonscalar_ptr_iterator_tag)
StringPair_142663960* FUN_142663dc0(StringPair_142663960* _First, StringPair_142663960* _Last, StringPair_142663960* _Dest)
{	// move [_First, _Last) backwards to [..., _Dest), arbitrary iterators
	while (_First != _Last)
		*--_Dest = std::move(*--_Last);
	return (_Dest);
}
}   // namespace f4m_142663dc0

// @f4 0x142663eb0
namespace f4m_142663eb0 {
struct ElemA8 {
    uint8_t data[0xa8];
};

extern void FUN_142665780(void* a3, ElemA8* a1);
extern void FUN_142663310(ElemA8* a1, uint64_t zero, int64_t idx, void* a4);

void insert_a8(ElemA8* a1, ElemA8* a2, void* a3, void* a4) {
    FUN_142665780(a3, a1);
    FUN_142663310(a1, 0, a2 - a1, a4);
}
}   // namespace f4m_142663eb0
