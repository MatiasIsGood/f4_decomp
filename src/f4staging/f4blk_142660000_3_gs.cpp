// src/f4staging/f4blk_142660000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>

// @f4 0x142663640
namespace f4m_142663640 {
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
StringPair_142663960* FUN_142663dc0(StringPair_142663960* _First, StringPair_142663960* _Last, StringPair_142663960* _Dest, std::_Nonscalar_ptr_iterator_tag);

// std::_Insertion_sort1<StringPair*, StringPair>: insertion sort [_First, _Last), using operator<
void FUN_142663640(StringPair_142663960* _First, StringPair_142663960* _Last)
{
	if (_First != _Last)
		for (StringPair_142663960* _Next = _First; ++_Next != _Last; )
		{	// order next element
			StringPair_142663960* _Next1 = _Next;
			StringPair_142663960 _Val = std::move(*_Next);

			if (_Val < *_First)
			{	// found new earliest element, move to front
				++_Next1;
				FUN_142663dc0(_First, _Next, _Next1, std::_Ptr_cat(_First, _Next1));
				*_First = std::move(_Val);
			}
			else
			{	// look for insertion point after first
				for (StringPair_142663960* _First1 = _Next1;
					_Val < *--_First1;
					_Next1 = _First1)
					*_Next1 = std::move(*_First1);	// move hole down
				*_Next1 = std::move(_Val);	// insert element in hole
			}
		}
}
}   // namespace f4m_142663640

// @f4 0x142663960
namespace f4m_142663960 {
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

	void Append(const char* text, size_t length);

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[64];                                      // 20
};

// Element of the heap (0xa8 bytes): two strings.
struct StringPair_142663960
{
	DynFixedString_1425ab850 first;     // 00
	DynFixedString_142665bb0 second;    // 48
};

// std::_Adjust_heap<StringPair*, ptrdiff_t, StringPair>
void FUN_142663310(StringPair_142663960* _First, ptrdiff_t _Hole, ptrdiff_t _Bottom, StringPair_142663960&& _Val);

// std::_Make_heap<StringPair*, ptrdiff_t, StringPair>: make [_First, _Last) into a heap, using operator<
void FUN_142663960(StringPair_142663960* _First, StringPair_142663960* _Last)
{
	ptrdiff_t _Bottom = _Last - _First;
	for (ptrdiff_t _Hole = _Bottom / 2; 0 < _Hole; )
	{
		--_Hole;
		StringPair_142663960 _Val = std::move(*(_First + _Hole));
		FUN_142663310(_First, _Hole, _Bottom, std::move(_Val));
	}
}
}   // namespace f4m_142663960

// @f4 0x142663f10
namespace f4m_142663f10 {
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

	StringPair_142663960& FUN_142665780(const StringPair_142663960& rhs);   // operator= (out of line)

	DynFixedString_1425ab850 first;     // 00
	DynFixedString_142665bb0 second;    // 48
};

// std::_Adjust_heap<StringPair*, ptrdiff_t, StringPair>
void FUN_142663310(StringPair_142663960* _First, ptrdiff_t _Hole, ptrdiff_t _Bottom, StringPair_142663960&& _Val);

// std::_Pop_heap_0<StringPair*, StringPair>: pop *_First to *(_Last - 1) and reheap, using operator<
void FUN_142663f10(StringPair_142663960* _First, StringPair_142663960* _Last)
{
	StringPair_142663960 _Val = std::move(*(_Last - 1));
	// _Pop_heap(_First, _Last - 1, _Last - 1, _STD move(_Val), _Dist_type(_First)), inlined
	StringPair_142663960* _Dest = _Last - 1;
	_Dest->FUN_142665780(std::move(*_First));
	FUN_142663310(_First, ptrdiff_t(0), ptrdiff_t((_Last - 1) - _First), std::move(_Val));
}
}   // namespace f4m_142663f10
