// src/f4staging/f4blk_1425e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <new>

// @f4 0x1425eb100
namespace f4m_1425eb100 {
// Reallocates a vector of pointers to hold exactly the requested capacity, moving the existing elements into the
// new block through the module's allocation hooks (std::vector::_Reallocate shape).

extern "C" void* (*DAT_1465a34b8)(size_t byteCount); // allocation hook
extern "C" void (*DAT_1465a34c0)(void* block);       // free hook

struct PointerAllocator
{
    void** allocate(size_t count) { return (void**)DAT_1465a34b8(count * sizeof(void*)); }
    void deallocate(void** block, size_t) { DAT_1465a34c0(block); }
};

struct MoveIteratorTag
{
};

inline MoveIteratorTag PointerCategory(void**, void**)
{
    return MoveIteratorTag();
}

// Uninitialized move of [first, last) into dest; returns the end of the destination range.
void** FUN_1425e85f0(void** first, void** last, void** dest, PointerAllocator& allocator, void** valueType,
                     MoveIteratorTag category);

struct PointerVector
{
    void** first;
    void** last;
    void** end;

    void FUN_1425eb100(size_t newCapacity);
};

void PointerVector::FUN_1425eb100(size_t newCapacity)
{
    PointerAllocator allocator;
    void** newBlock = allocator.allocate(newCapacity);
    try
    {
        FUN_1425e85f0(first, last, newBlock, allocator, (void**)0, PointerCategory(first, newBlock));
    }
    catch (...)
    {
        allocator.deallocate(newBlock, newCapacity);
        throw;
    }
    size_t oldSize = last - first;
    if (first != 0)
        allocator.deallocate(first, end - first);
    end = newBlock + newCapacity;
    last = newBlock + oldSize;
    first = newBlock;
}
}   // namespace f4m_1425eb100

// @f4 0x1425eb190
namespace f4m_1425eb190 {
// Pointer vector: make room for count more elements (std::vector::_Reserve pattern), growing by half.

void FUN_1425eb100(std::vector<void*>* vec, unsigned __int64 newCapacity);

void FUN_1425eb190(std::vector<void*>* vec, unsigned __int64 count)
{
    if ((unsigned __int64)(vec->_Myend - vec->_Mylast) < count)
    {
        if (vec->max_size() - vec->size() < count)
            std::_Xlength_error("vector<T> too long");
        unsigned __int64 needed = vec->size() + count;
        unsigned __int64 cap = vec->capacity();
        cap = vec->max_size() - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < needed)
            cap = needed;
        FUN_1425eb100(vec, cap);
    }
}
}   // namespace f4m_1425eb190

// @f4 0x1425eb220
namespace f4m_1425eb220 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425eb220(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425eb220

// @f4 0x1425eb250
namespace f4m_1425eb250 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425eb250(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425eb250

// @f4 0x1425eb290
namespace f4m_1425eb290 {
// FUN_1425eb290: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_1425eb290()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1425eb290

// @f4 0x1425eb5c0
namespace f4m_1425eb5c0 {
extern void FUN_1425e9f60(void* self, uint64_t newCap);
extern void FUN_1425eb6d0(void* self, const uint64_t* val);

void FUN_1425eb5c0(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x28) {
            FUN_1425e9f60(self, nextCount);
            FUN_1425eb6d0(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        FUN_1425eb6d0(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace f4m_1425eb5c0

// @f4 0x1425eb640
namespace f4m_1425eb640 {
struct ListedItem;

// std::vector<ListedItem*>; the member below is its push_back (VS2012 <vector>).
struct ItemPointerVector : std::vector<ListedItem*>
{
    void FUN_1425eb640(ListedItem* const& value);
};

void FUN_1425eb190(ItemPointerVector* vector, size_t count);

// push_back(value): handles value aliasing an element by re-reading it after the storage may have moved.
void ItemPointerVector::FUN_1425eb640(ListedItem* const& value)
{
    if (_Inside(&value))
    {
        size_type index = &value - this->_Myfirst;
        if (this->_Mylast == this->_Myend)
            FUN_1425eb190(this, 1);
        this->_Getal().construct(this->_Mylast, this->_Myfirst[index]);
        ++this->_Mylast;
    }
    else
    {
        if (this->_Mylast == this->_Myend)
            FUN_1425eb190(this, 1);
        this->_Getal().construct(this->_Mylast, value);
        ++this->_Mylast;
    }
}
}   // namespace f4m_1425eb640

// @f4 0x1425eb6d0
namespace f4m_1425eb6d0 {
struct Item_1425eb6d0;

// A vector of pointers laid out as the standard library's (first, last, end).
struct Vector_1425eb6d0
{
    void FUN_1425eb6d0(Item_1425eb6d0* const& value);
    void FUN_1425eb190(uint64_t count); // reserves room for count more items

    Item_1425eb6d0** first; // 0x00
    Item_1425eb6d0** last;  // 0x08
    Item_1425eb6d0** end;   // 0x10
};

// push_back: the value may live inside the vector itself, so it is copied by index after growing.
void Vector_1425eb6d0::FUN_1425eb6d0(Item_1425eb6d0* const& value)
{
    if (&value < last && first <= &value)
    {
        uint64_t index = &value - first;
        if (last == end)
        {
            FUN_1425eb190(1);
        }
        if (last)
        {
            new (last) Item_1425eb6d0*(first[index]);
        }
        ++last;
    }
    else
    {
        if (last == end)
        {
            FUN_1425eb190(1);
        }
        if (last)
        {
            new (last) Item_1425eb6d0*(value);
        }
        ++last;
    }
}
}   // namespace f4m_1425eb6d0

// @f4 0x1425eb760
namespace f4m_1425eb760 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector_14268a5c0 {
    void** first;
    void** last;
    void** end;
};
void FUN_1425eb100(Vector_14268a5c0* vector, size_t count);

// Reserves room for count pointers.
void FUN_1425eb760(Vector_14268a5c0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1425eb100(vector, count);
    }
}
}   // namespace f4m_1425eb760

// @f4 0x1425eb900
namespace f4m_1425eb900 {
struct JobOwner_1425eb900
{
	void* m_object;
	void (*m_deleter)(void*);
};
struct NonscalarPtrTag_1425eb900
{
};
struct JobOwnerAlloc_1425eb900
{
};
struct JobOwnerIter_1425eb900
{
	JobOwner_1425eb900* ptr;
};
struct JobOwnerVector_1425eb900
{
	JobOwner_1425eb900* first;
	JobOwner_1425eb900* last;
	JobOwner_1425eb900* end;
};

inline NonscalarPtrTag_1425eb900 PtrCat(JobOwner_1425eb900*&, JobOwner_1425eb900*&)
{
	NonscalarPtrTag_1425eb900 cat;
	return cat;
}
inline JobOwner_1425eb900* ValType(JobOwner_1425eb900*)
{
	return 0;
}

extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

JobOwner_1425eb900* FUN_1425ebe20(JobOwner_1425eb900* first, JobOwner_1425eb900* last, JobOwner_1425eb900* dest, JobOwnerAlloc_1425eb900& al, JobOwner_1425eb900* valType, NonscalarPtrTag_1425eb900 tag);
JobOwner_1425eb900* FUN_1425ebd60(JobOwnerIter_1425eb900 first, JobOwnerIter_1425eb900 last, JobOwner_1425eb900* dest, JobOwnerAlloc_1425eb900& al, NonscalarPtrTag_1425eb900 tag);
void FUN_1425ebbf0(JobOwner_1425eb900* first, JobOwner_1425eb900* mid, JobOwner_1425eb900* last, long long* dist, JobOwner_1425eb900* valType);

struct CallbackEntry;
void ClearCallbackRange(void* owner, CallbackEntry* first, CallbackEntry* last);

inline void Rotate(JobOwner_1425eb900* first, JobOwner_1425eb900* mid, JobOwner_1425eb900* last)
{
	if (first != mid && mid != last)
		FUN_1425ebbf0(first, mid, last, 0, 0);
}

inline size_t GrowTo(const JobOwnerVector_1425eb900* self, size_t count)
{
	size_t capacity = self->end - self->first;
	capacity = 0xfffffffffffffffull - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
	if (capacity < count)
		capacity = count;
	return capacity;
}

void FUN_1425eb900(JobOwnerVector_1425eb900* self, JobOwnerIter_1425eb900 where, JobOwnerIter_1425eb900 first, JobOwnerIter_1425eb900 last)
{
	size_t count = last.ptr - first.ptr;
	if (count == 0)
		;
	else if ((size_t)(self->end - self->last) < count)
	{
		if (0xfffffffffffffffull - (size_t)(self->last - self->first) < count)
			std::_Xlength_error("vector<T> too long");
		size_t capacity = GrowTo(self, (size_t)(self->last - self->first) + count);
		JobOwner_1425eb900* newvec = (JobOwner_1425eb900*)DAT_1465a34b8(capacity * sizeof(JobOwner_1425eb900));
		JobOwner_1425eb900* ptr = newvec;
		JobOwner_1425eb900* oldFirst = self->first;
		JobOwnerAlloc_1425eb900 al;
		try
		{
			ptr = FUN_1425ebe20(oldFirst, where.ptr, newvec, al, ValType(oldFirst), PtrCat(oldFirst, newvec));
			ptr = FUN_1425ebd60(first, last, ptr, al, PtrCat(first.ptr, ptr));
			FUN_1425ebe20(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
		}
		catch (...)
		{
			ClearCallbackRange(self, (CallbackEntry*)newvec, (CallbackEntry*)ptr);
			DAT_1465a34c0(newvec);
			throw;
		}
		count += self->last - self->first;
		if (self->first != 0)
		{
			ClearCallbackRange(self, (CallbackEntry*)self->first, (CallbackEntry*)self->last);
			DAT_1465a34c0(self->first);
		}
		self->end = newvec + capacity;
		self->last = newvec + count;
		self->first = newvec;
	}
	else
	{
		JobOwnerAlloc_1425eb900 al;
		FUN_1425ebd60(first, last, self->last, al, PtrCat(first.ptr, self->last));
		Rotate(where.ptr, self->last, self->last + count);
		self->last += count;
	}
}
}   // namespace f4m_1425eb900

// @f4 0x1425ebb40
namespace f4m_1425ebb40 {
struct Element_1425ebb40 {
    void* ptr;
    void (*deleter)(void*);
};

extern "C" Element_1425ebb40* FUN_1425ebb40(Element_1425ebb40* first, Element_1425ebb40* last, Element_1425ebb40* dest)
{
    if (first != last) {
        do {
            void (*tmpDeleter)(void*) = dest->deleter;
            dest->deleter = first->deleter;
            first->deleter = tmpDeleter;

            void* tmpPtr = dest->ptr;
            dest->ptr = first->ptr;
            first->ptr = tmpPtr;

            void (*deleter)(void*) = first->deleter;
            if (deleter != nullptr) {
                deleter(first->ptr);
            }
            first->ptr = nullptr;

            first += 1;
            dest += 1;
        } while (first != last);
    }

    return dest;
}
}   // namespace f4m_1425ebb40

// @f4 0x1425ebbd0
namespace f4m_1425ebbd0 {
void FUN_1425ebbf0(void* apA, void* apB, void* apC, int aiD, void* apE);

void FUN_1425ebbd0(void* apA, void* apB, void* apC)
{
	FUN_1425ebbf0(apA, apB, apC, 0, 0);
}
}   // namespace f4m_1425ebbd0

// @f4 0x1425ebbf0
namespace f4m_1425ebbf0 {
struct UniquePtr {
    uint8_t data[0x10];
};

extern void FUN_1425ec0d0(UniquePtr* a, UniquePtr* b);

void FUN_1425ebbf0(UniquePtr* _First, UniquePtr* _Mid, UniquePtr* _Last, int64_t* pDiff, UniquePtr* pTy)
{
    int64_t _Shift = _Mid - _First;
    int64_t _Count = _Last - _First;

    for (int64_t _Factor = _Shift; _Factor != 0; )
    {
        int64_t _Tmp = _Count % _Factor;
        _Count = _Factor;
        _Factor = _Tmp;
    }

    if (_Count < _Last - _First && 0 < _Count)
    {
        for (; 0 < _Count; --_Count)
        {
            UniquePtr* _Hole = _First + _Count;
            UniquePtr* _Next = _Hole;
            UniquePtr* _Next1 = _Next + _Shift == _Last ? _First : _Next + _Shift;
            for (; ; )
            {
                FUN_1425ec0d0(_Next, _Next1);
                _Next = _Next1;
                if (_Shift < _Last - _Next1)
                    _Next1 += _Shift;
                else
                    _Next1 = _First + (_Shift - (_Last - _Next1));
                if (_Next1 == _Hole)
                    break;
            }
        }
    }
}
}   // namespace f4m_1425ebbf0

// @f4 0x1425ebcd0
namespace f4m_1425ebcd0 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* FUN_1425ebd60(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return FUN_1425ebd60(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectorebcd0
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* FUN_1425ebcd0(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectorebcd0::FUN_1425ebcd0(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_1425ebcd0

// @f4 0x1425ebd10
namespace f4m_1425ebd10 {
struct Tag
{
};
void FUN_1425ebe20(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_1425ebd10(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1425ebe20(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1425ebd10

// @f4 0x1425ebd60
namespace f4m_1425ebd60 {
struct OwnedHandle_1425ebd60
{
    void* pointer;
    void (*destroy)(void*);
    OwnedHandle_1425ebd60(OwnedHandle_1425ebd60&& other) : pointer(other.pointer), destroy(other.destroy)
    {
        other.pointer = 0;
        other.destroy = 0;
    }
    ~OwnedHandle_1425ebd60()
    {
        if (destroy)
            destroy(pointer);
        pointer = 0;
    }
};

struct MoveIterator_1425ebd60
{
    OwnedHandle_1425ebd60* m_current;
    OwnedHandle_1425ebd60& operator*() const { return *m_current; }
    MoveIterator_1425ebd60& operator++() { ++m_current; return *this; }
    bool operator!=(const MoveIterator_1425ebd60& a_other) const { return m_current != a_other.m_current; }
};

OwnedHandle_1425ebd60* FUN_1425ebd60(MoveIterator_1425ebd60 first, MoveIterator_1425ebd60 last, OwnedHandle_1425ebd60* output, void* a_alloc)
{
    OwnedHandle_1425ebd60* next = output;
    try {
        for (; first != last; ++output, ++first)
            new (output) OwnedHandle_1425ebd60(static_cast<OwnedHandle_1425ebd60&&>(*first));
    } catch (...) {
        for (; next != output; ++next) {
            if (next)
                next->~OwnedHandle_1425ebd60();
        }
        throw;
    }
    return output;
}
}   // namespace f4m_1425ebd60

// @f4 0x1425ebde0
namespace f4m_1425ebde0 {
struct UniquePtr_1425ebde0 {
    void* ptr;
    void (*deleter)(void*);

    UniquePtr_1425ebde0() : ptr(0), deleter(0) {}
    ~UniquePtr_1425ebde0() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
};

void FUN_1425ebde0(UniquePtr_1425ebde0* apItems, size_t auiCount) {
    UniquePtr_1425ebde0* pFirst = apItems;
    try {
        for (; auiCount; --auiCount) {
            ::new (static_cast<void*>(apItems)) UniquePtr_1425ebde0();
            ++apItems;
        }
    } catch (...) {
        for (; pFirst != apItems; ++pFirst) {
            if (pFirst) {
                pFirst->~UniquePtr_1425ebde0();
            }
        }
        throw;
    }
}
}   // namespace f4m_1425ebde0

// @f4 0x1425ebe20
namespace f4m_1425ebe20 {
// 16-byte element moved as a pair of pointers; the second member is a
// release callback invoked with the first when an element is destroyed.
// src: PDB 1.10.155 (std::_Uninit_move<bnet::UniquePtr<bnet::BaseCallback>*...>)
struct MoveElement_1425efa50 {
    void* value;
    void (*release)(void*);
};

// std::_Uninit_move over bnet::UniquePtr<bnet::BaseCallback>
// src: PDB 1.10.155
MoveElement_1425efa50* FUN_1425ebe20(MoveElement_1425efa50* first, MoveElement_1425efa50* last, MoveElement_1425efa50* dest)
{
    MoveElement_1425efa50* constructed = dest;
    try {
        while (first != last) {
            if (dest != nullptr) {
                dest->value = first->value;
                dest->release = first->release;
                first->value = nullptr;
                first->release = nullptr;
            }
            ++dest;
            ++first;
        }
    } catch (...) {
        for (MoveElement_1425efa50* item = constructed; item != dest; ++item) {
            if (item != nullptr) {
                if (item->release != nullptr)
                    item->release(item->value);
                item->value = nullptr;
            }
        }
        throw;
    }
    return dest;
}
}   // namespace f4m_1425ebe20

// @f4 0x1425ebe80
namespace f4m_1425ebe80 {
struct Tag
{
};
void FUN_1425ebd60(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_1425ebe80(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	FUN_1425ebd60(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_1425ebe80

// @f4 0x1425ebea0
namespace f4m_1425ebea0 {
struct Tag
{
};
void FUN_1425ebde0(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_1425ebea0(void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1425ebde0(apA, apB, apC, 0, kTag);
}
}   // namespace f4m_1425ebea0

// @f4 0x1425ebec0
namespace f4m_1425ebec0 {
// FUN_1425ebec0: passes its four arguments on to FUN_1425ebe20 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1425ebec0 {
};

void FUN_1425ebe20(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1425ebec0 a_tag);

void FUN_1425ebec0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1425ebec0 tag;
    FUN_1425ebe20(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1425ebec0

// @f4 0x1425ebf10
namespace f4m_1425ebf10 {
// Empty iterator-category tag, passed by value.
struct ForwardIteratorTag_1425ebf10
{
};

// An element of the array (only its address is used here).
struct Element_1425ebf10
{
	void* m_first;
	void* m_second;
};

// An iterator over the elements.
struct ElementIterator_1425ebf10
{
	const Element_1425ebf10* m_ptr;
};

inline ForwardIteratorTag_1425ebf10 IteratorCategory_1425ebf10(const ElementIterator_1425ebf10&)
{
	ForwardIteratorTag_1425ebf10 category;
	return category;
}

// A vector: begin, last and end pointers.
struct ElementVector_1425ebf10
{
	Element_1425ebf10* m_begin;
	Element_1425ebf10* m_last;
	Element_1425ebf10* m_end;

	void FUN_1425ed130();
	void FUN_1425eb900(Element_1425ebf10* a_where, ElementIterator_1425ebf10 a_first, ElementIterator_1425ebf10 a_last, ForwardIteratorTag_1425ebf10 a_category);
	void Insert(Element_1425ebf10* a_where, ElementIterator_1425ebf10 a_first, ElementIterator_1425ebf10 a_last)
	{
		FUN_1425eb900(a_where, a_first, a_last, IteratorCategory_1425ebf10(a_first));
	}
	void FUN_1425ebf10(ElementIterator_1425ebf10 a_first, ElementIterator_1425ebf10 a_last);
};

// Builds the vector from the range [a_first, a_last).
void ElementVector_1425ebf10::FUN_1425ebf10(ElementIterator_1425ebf10 a_first, ElementIterator_1425ebf10 a_last)
{
	FUN_1425ed130();
	Insert(m_begin, a_first, a_last);
}
}   // namespace f4m_1425ebf10

// @f4 0x1425ebfd0
namespace f4m_1425ebfd0 {
struct JobOwner_1425ebfd0
{
	void* m_object;
	void (*m_deleter)(void*);
};

struct InsertTag_1425ebfd0
{
};

struct JobIterator_1425ebfd0
{
	JobOwner_1425ebfd0* m_ptr;
	JobIterator_1425ebfd0(JobOwner_1425ebfd0* a_ptr) : m_ptr(a_ptr) {}
};

struct MoveIterator_1425ebfd0
{
	JobOwner_1425ebfd0* m_current;
};

struct JobVector_1425ebfd0
{
	JobOwner_1425ebfd0* m_first;
	JobOwner_1425ebfd0* m_last;
	JobOwner_1425ebfd0* m_end;

	void FUN_1425eb900(JobIterator_1425ebfd0 a_where, MoveIterator_1425ebfd0 a_first, MoveIterator_1425ebfd0 a_last, InsertTag_1425ebfd0 a_tag);
	JobIterator_1425ebfd0 FUN_1425ebfd0(JobIterator_1425ebfd0 a_where, MoveIterator_1425ebfd0 a_first, MoveIterator_1425ebfd0 a_last);
};

JobIterator_1425ebfd0 JobVector_1425ebfd0::FUN_1425ebfd0(JobIterator_1425ebfd0 a_where, MoveIterator_1425ebfd0 a_first, MoveIterator_1425ebfd0 a_last)
{
	unsigned long long offset = a_where.m_ptr - m_first;
	InsertTag_1425ebfd0 tag;
	FUN_1425eb900(a_where, a_first, a_last, tag);
	return JobIterator_1425ebfd0(m_first + offset);
}
}   // namespace f4m_1425ebfd0
