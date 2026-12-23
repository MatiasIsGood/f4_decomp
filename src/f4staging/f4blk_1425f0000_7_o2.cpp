// src/f4staging/f4blk_1425f0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>
#include <intrin.h>

// @f4 0x1425f7310
namespace f4m_1425f7310 {
// src: PDB 1.10.155  bnet::NetworkLoop
struct NetworkLoop;

typedef void (*NetworkLoopDestroy_t)(NetworkLoop* loop, int freeMemory);

struct NetworkLoopVtable
{
    NetworkLoopDestroy_t destroy;
};

struct NetworkLoop
{
    NetworkLoopVtable* vtbl;
    char pad[0xd590 - sizeof(void*)];
};

// src: PDB 1.10.155
// bnet::_impl::Array<bnet::NetworkLoop,bnet::Network::NetworkLoopArrayAllocator>
struct NetworkLoopArray
{
    char allocator[0xd048];
    unsigned __int64 count;
    NetworkLoop* data;
};

typedef void (*NetworkLoopArrayFree_t)(void* block);

extern NetworkLoopArrayFree_t DAT_1465a34c0;
extern void* FUN_1425f5270(NetworkLoopArray* self, unsigned __int64 count);

// Destroys the current elements, releases their storage and resizes the array
// to the requested count (zero means empty).
// src: PDB 1.10.155  Array<NetworkLoop,...>::clear(unsigned __int64)
void FUN_1425f7310(NetworkLoopArray* self, unsigned __int64 size)
{
    NetworkLoop* data = self->data;
    if (data)
    {
        unsigned __int64 n = self->count;
        if (n != 0)
        {
            NetworkLoop* loop = self->data;
            do
            {
                if (loop)
                    loop->vtbl->destroy(loop, 0);
                ++loop;
            } while (--n != 0);
        }
        DAT_1465a34c0(data);
    }
    if (size)
    {
        self->data = (NetworkLoop*)FUN_1425f5270(self, size);
    }
    else
    {
        self->data = 0;
    }
    self->count = size;
}
}   // namespace f4m_1425f7310

// @f4 0x1425f73d0
namespace f4m_1425f73d0 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_FUN_1425ed7e0
{
    char bytes[0x20];
    ~Elem_FUN_1425ed7e0();
};

struct Holder_1425f73d0
{
    char pad00[0x88];
    uint64_t count;                 // 0x88
    Elem_FUN_1425ed7e0* items;      // 0x90

    void SetCount(uint64_t n);
};

Elem_FUN_1425ed7e0* FUN_1425f5320(Holder_1425f73d0* self, uint64_t n);

void Holder_1425f73d0::SetCount(uint64_t n)
{
    Elem_FUN_1425ed7e0* p = items;
    if (p)
    {
        uint64_t c = count;
        if (c)
        {
            Elem_FUN_1425ed7e0* it = p;
            do
            {
                if (it)
                    it->~Elem_FUN_1425ed7e0();
                ++it;
                --c;
            } while (c);
        }
        DAT_1465a34c0(p);
    }
    Elem_FUN_1425ed7e0* a = 0;
    if (n)
        a = FUN_1425f5320(this, n);
    count = n;
    items = a;
}
}   // namespace f4m_1425f73d0

// @f4 0x1425f7560
namespace f4m_1425f7560 {
namespace bnet {
namespace _impl {
// src: PDB 1.10.155
template <class T>
class StdAllocator {
public:
    void construct(T* dest, const T& source);
};

namespace _detail {
// src: reasoned from FixedString::Append and the string copy constructor
template <class CharT, unsigned int N, bool B1, bool B2, class Alloc>
class FixedString {
public:
    FixedString(const FixedString& other) : m_length(0)
    {
        m_buffer[0] = 0;
        Append(other.m_buffer, other.m_length);
    }

private:
    void Append(const CharT* text, unsigned __int64 count);
    unsigned __int64 m_head;
    unsigned __int64 m_length;
    CharT m_buffer[N];
};
}
}

// src: PDB 1.10.155
class BNetErrorResult {
    // src: reasoned from the error value and bounded message copied together
    unsigned __int64 m_error;
    _impl::_detail::FixedString<char, 256, false, false, _impl::StdAllocator<char> > m_message;
};

namespace _impl {
// src: PDB 1.10.155
template <>
void StdAllocator<BNetErrorResult>::construct(BNetErrorResult* dest, const BNetErrorResult& source)
{
    ::new (dest) BNetErrorResult(source);
}
}
}
}   // namespace f4m_1425f7560

// @f4 0x1425f7720
namespace f4m_1425f7720 {
struct CleanupObject
{
    void* pointer;
    void (*release)(void*);
};

void FUN_1425f7720(void* context, CleanupObject* object)
{
    if (object == NULL)
        return;
    void (*release)(void*) = object->release;
    if (release != NULL)
        release(object->pointer);
    object->pointer = NULL;
}
}   // namespace f4m_1425f7720

// @f4 0x1425f7860
namespace f4m_1425f7860 {
namespace bnet {

struct NetworkErrorEntry {
    unsigned __int64 uiCode;
    unsigned __int64 uiReserved;
    unsigned __int64 uiLength;
    char acText[0x100];
};

}  // namespace bnet

typedef std::vector<bnet::NetworkErrorEntry> NetworkErrorVector;

bnet::NetworkErrorEntry* FUN_1425ef2e0(
    bnet::NetworkErrorEntry* apFirst,
    bnet::NetworkErrorEntry* apLast,
    bnet::NetworkErrorEntry* apDest,
    std::_Nonscalar_ptr_iterator_tag);

template <class InIt, class OutIt>
inline OutIt MoveNetworkErrors(InIt apFirst, InIt apLast, OutIt apDest)
{
    return FUN_1425ef2e0(apFirst, apLast, apDest, std::_Ptr_cat(apFirst, apDest));
}

struct NetworkErrorFixedVector {
    bool IsUsingStaticBuffer() const { return kHeap._Myfirst == kHeap._Mylast; }
    bnet::NetworkErrorEntry* begin() { return !IsUsingStaticBuffer() ? &*kHeap.begin() : acStatic; }
    bnet::NetworkErrorEntry* end() { return !IsUsingStaticBuffer() ? &*kHeap.begin() + uiCount : acStatic + uiCount; }
    bnet::NetworkErrorEntry* erase(const bnet::NetworkErrorEntry* apFirst, const bnet::NetworkErrorEntry* apLast);

    NetworkErrorVector::iterator EraseHeap(NetworkErrorVector::const_iterator akFirst, NetworkErrorVector::const_iterator akLast)
    {
        if (akFirst == kHeap.begin() && akLast == kHeap.end()) {
            kHeap.clear();
        } else if (akFirst != akLast) {
            NetworkErrorVector::iterator kFirst = kHeap._Make_iter(akFirst);
            NetworkErrorVector::iterator kLast = kHeap._Make_iter(akLast);
            if (kFirst != kLast) {
                bnet::NetworkErrorEntry* pEnd = MoveNetworkErrors(kLast._Ptr, kHeap._Mylast, kFirst._Ptr);
                kHeap._Mylast = pEnd;
            }
        }
        return kHeap._Make_iter(akFirst);
    }

    NetworkErrorVector kHeap;
    unsigned __int64 uiCount;
    bnet::NetworkErrorEntry acStatic[3];
};

// src: reasoned name 0x1425f7860: bnet::_impl::FixedVector<NetworkErrorEntry, 3>::erase(first, last)
bnet::NetworkErrorEntry* NetworkErrorFixedVector::erase(const bnet::NetworkErrorEntry* apFirst, const bnet::NetworkErrorEntry* apLast)
{
    if (!IsUsingStaticBuffer()) {
        NetworkErrorVector::iterator kIt = EraseHeap(kHeap.begin() + (apFirst - &*kHeap.begin()), kHeap.begin() + (apLast - &*kHeap.begin()));
        bnet::NetworkErrorEntry* pResult = begin() + (kIt - kHeap.begin());
        uiCount = kHeap.size();
        return pResult;
    }

    // Q14: separate pointer for the static base matches the register assignment of the base and position.
    bnet::NetworkErrorEntry* const pStatic = acStatic;
    bnet::NetworkErrorEntry* pPosition = acStatic + (apFirst - pStatic);
    if (apFirst == pStatic && apLast == acStatic + uiCount) {
        uiCount = 0;
    } else if (apFirst != apLast) {
        const unsigned __int64 uiErased = apLast - apFirst;
        // Q14: explicit temporaries for the move range match the argument register schedule.
        bnet::NetworkErrorEntry* pLast = pPosition + uiErased;
        bnet::NetworkErrorEntry* pEnd = end();
        MoveNetworkErrors(pLast, pEnd, pPosition);
        uiCount -= uiErased;
    }
    return pPosition;
}
}   // namespace f4m_1425f7860

// @f4 0x1425f7a20
namespace f4m_1425f7a20 {
struct BNetErrorResult_1425f7a20
{
	unsigned long long unk00;
	unsigned long long unk08;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
	unsigned long long unk68;
	unsigned long long unk70;
	unsigned long long unk78;
	unsigned long long unk80;
	unsigned long long unk88;
	unsigned long long unk90;
	unsigned long long unk98;
	unsigned long long unkA0;
	unsigned long long unkA8;
	unsigned long long unkB0;
	unsigned long long unkB8;
	unsigned long long unkC0;
	unsigned long long unkC8;
	unsigned long long unkD0;
	unsigned long long unkD8;
	unsigned long long unkE0;
	unsigned long long unkE8;
	unsigned long long unkF0;
	unsigned long long unkF8;
	unsigned long long unk100;
	unsigned long long unk108;
	unsigned long long unk110;
};

struct MoveTag_1425f7a20
{
};

BNetErrorResult_1425f7a20* FUN_1425ef2e0(BNetErrorResult_1425f7a20* a_first, BNetErrorResult_1425f7a20* a_last, BNetErrorResult_1425f7a20* a_dest, MoveTag_1425f7a20 a_tag);

struct ElementCursor_1425f7a20
{
	BNetErrorResult_1425f7a20* ptr;
};

struct FixedVector_1425f7a20
{
	BNetErrorResult_1425f7a20* m_begin;
	BNetErrorResult_1425f7a20* m_end;
	unsigned long long unk10;
	long long m_count;
	BNetErrorResult_1425f7a20 m_inline;

	BNetErrorResult_1425f7a20* FUN_1425f7a20(BNetErrorResult_1425f7a20* a_where);
};

BNetErrorResult_1425f7a20* FUN_1425f7860(FixedVector_1425f7a20* a_vector, BNetErrorResult_1425f7a20* a_first, BNetErrorResult_1425f7a20* a_last);

BNetErrorResult_1425f7a20* FixedVector_1425f7a20::FUN_1425f7a20(BNetErrorResult_1425f7a20* a_where)
{
	if (m_begin != m_end) {
		ElementCursor_1425f7a20 element = { &m_begin[a_where - m_begin] };
		MoveTag_1425f7a20 tag;
		FUN_1425ef2e0(element.ptr + 1, m_end, element.ptr, tag);
		--m_end;
		BNetErrorResult_1425f7a20* data = m_begin;
		if (m_begin == m_end)
			data = &m_inline;
		m_count = m_end - m_begin;
		return data + (element.ptr - m_begin);
	}
	return FUN_1425f7860(this, a_where, a_where + 1);
}
}   // namespace f4m_1425f7a20

// @f4 0x1425f7b10
namespace f4m_1425f7b10 {
struct CallbackOwner_1425f7b10
{
	void* m_object;
	void (*m_deleter)(void*);
	~CallbackOwner_1425f7b10()
	{
		if (m_deleter)
			m_deleter(m_object);
		m_object = 0;
	}
};

struct MoveTag_1425f7b10
{
};

struct CallbackIterator_1425f7b10
{
	CallbackOwner_1425f7b10* m_ptr;
	CallbackIterator_1425f7b10(CallbackOwner_1425f7b10* a_ptr) : m_ptr(a_ptr) {}
};

CallbackOwner_1425f7b10* FUN_1425ef250(CallbackOwner_1425f7b10* a_first, CallbackOwner_1425f7b10* a_last, CallbackOwner_1425f7b10* a_dest, MoveTag_1425f7b10 a_tag);

struct CallbackVector_1425f7b10
{
	CallbackOwner_1425f7b10* m_first;
	CallbackOwner_1425f7b10* m_last;
	CallbackOwner_1425f7b10* m_end;

	CallbackIterator_1425f7b10 FUN_1425f7b10(CallbackIterator_1425f7b10 a_where);
};

CallbackIterator_1425f7b10 CallbackVector_1425f7b10::FUN_1425f7b10(CallbackIterator_1425f7b10 a_where)
{
	MoveTag_1425f7b10 tag;
	FUN_1425ef250(a_where.m_ptr + 1, m_last, a_where.m_ptr, tag);
	CallbackOwner_1425f7b10* last = m_last;
	for (CallbackOwner_1425f7b10* current = last - 1; current != last; ++current) {
		if (current)
			current->~CallbackOwner_1425f7b10();
	}
	--m_last;
	return a_where;
}
}   // namespace f4m_1425f7b10

// @f4 0x1425f7ba0
namespace f4m_1425f7ba0 {
struct Vec_1425f7ba0 {
    void* begin;
    void* end;
};
struct It_1425f7ba0 { void* p; };
// Empty iterator-category tag (std::_Ptr_cat style), passed by value to the move helper.
struct Tag_1425f7ba0 { };
inline Tag_1425f7ba0 PtrCat_1425f7ba0(void*, void*) { Tag_1425f7ba0 t; return t; }

void* FUN_1425ef2e0(void* last, void* end, void* first, Tag_1425f7ba0 tag);

// vector erase(first, last)
void** FUN_1425f7ba0(Vec_1425f7ba0* self, void** result, It_1425f7ba0 first, void* last) {
    if (first.p == self->begin && last == self->end) {
        self->end = self->begin;
    } else if (first.p != last) {
        self->end = FUN_1425ef2e0(last, self->end, first.p, PtrCat_1425f7ba0(last, first.p));
    }
    *result = first.p;
    return result;
}
}   // namespace f4m_1425f7ba0

// @f4 0x1425f7c10
namespace f4m_1425f7c10 {
struct Record;
struct MovePolicy {};
struct RecordConstIterator
{
    Record* position;
};
struct RecordIterator
{
    Record* position;

    explicit RecordIterator(Record* record) : position(record) {}
};

struct RecordStorage
{
    Record* begin;
    Record* end;
    RecordIterator FUN_1425f7c10(RecordConstIterator where);
};

Record* FUN_1425ef2e0(Record* first, Record* last, Record* destination, MovePolicy policy);

RecordIterator RecordStorage::FUN_1425f7c10(RecordConstIterator where)
{
    const size_t recordSize = 0x118;
    Record* next = reinterpret_cast<Record*>(reinterpret_cast<char*>(where.position) + recordSize);
    MovePolicy policy;
    FUN_1425ef2e0(next, end, where.position, policy);
    end = reinterpret_cast<Record*>(reinterpret_cast<char*>(end) - recordSize);
    return RecordIterator(where.position);
}
}   // namespace f4m_1425f7c10

// @f4 0x1425f7d50
namespace f4m_1425f7d50 {
void FUN_1425f6cd0(__int64, __int64, __int64);

__int64 FUN_1425f7d50(__int64 obj, __int64 obj2)
{
    __int64 ptr;
    __int64 value;
    unsigned int value2;
    *(__int64*)obj2 = 0;
    *(__int64*)((char*)obj2 + 8) = 0;
    ptr = *(__int64*)((char*)obj + 8);
    value = *(__int64*)obj;
    if (ptr != 0) {
        value2 = *(int*)((char*)ptr + 8);
        if (value2 != 0) {
            again:
            if (_InterlockedCompareExchange((long*)((char*)ptr + 8), (long)(int)(value2 + 1), (long)(int)value2) != (int)value2) {
                value2 = *(int*)((char*)ptr + 8);
                if (value2 != 0) goto again;
                return obj2;
            }
            FUN_1425f6cd0(obj2, value, ptr);
        }
    }
    return obj2;
}
}   // namespace f4m_1425f7d50

// @f4 0x1425f7f00
namespace f4m_1425f7f00 {
extern "C" void FUN_1425f3b00(void* self, uint64_t count);
extern "C" void FUN_1425c2ae0(void* self, void* value);

struct Cls_1425f7f00 {
    void* begin;
    void* end;
    uint64_t unk10;
    uint64_t count;
    uint8_t unk20[0x1c];
    uint32_t inlineData[4];
};

extern "C" void FUN_1425f7f00(Cls_1425f7f00* self, void* value)
{
    if (self->begin == self->end) {
        uint64_t n = self->count + 1;
        if (n > 4) {
            FUN_1425f3b00(self, n);
            FUN_1425c2ae0(self, value);
            self->count = (static_cast<uint8_t*>(self->end) - static_cast<uint8_t*>(self->begin)) >> 2;
            return;
        }
        uint32_t* slot = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x1c + n * 4);
        if (slot != nullptr) {
            *slot = *static_cast<uint32_t*>(value);
        }
        ++self->count;
        return;
    }
    FUN_1425c2ae0(self, value);
    self->count = (static_cast<uint8_t*>(self->end) - static_cast<uint8_t*>(self->begin)) >> 2;
}
}   // namespace f4m_1425f7f00

// @f4 0x1425f7f80
namespace f4m_1425f7f80 {
extern void FUN_1425f3bf0(void* self, uint64_t newCap);
extern void FUN_1425f81f0(void* self, const uint64_t* val);

void FUN_1425f7f80(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0xa) {
            FUN_1425f3bf0(self, nextCount);
            FUN_1425f81f0(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        FUN_1425f81f0(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace f4m_1425f7f80
