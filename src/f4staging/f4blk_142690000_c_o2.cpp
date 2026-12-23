// src/f4staging/f4blk_142690000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <new>
#include <type_traits>
#include <utility>
#include <memory>
#include <stdexcept>
#include <stdint.h>

// @f4 0x14269c050
namespace f4m_14269c050 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_14269c050 {
    char data[0x70];
};
struct Vector_14269c050 {
    Element_14269c050* first;
    Element_14269c050* last;
    Element_14269c050* end;
};
size_t FUN_14269beb0(Vector_14269c050* vector, size_t count);
void FUN_14269bf50(Vector_14269c050* vector, size_t capacity);

// Makes room for count more 0x70-byte elements (growth from FUN_14269beb0, reallocation by FUN_14269bf50).
void FUN_14269c050(Vector_14269c050* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x249249249249249 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_14269bf50(vector, FUN_14269beb0(vector, size + count));
    }
}
}   // namespace f4m_14269c050

// @f4 0x14269c0f0
namespace f4m_14269c0f0 {
extern void (*DAT_1465a34c0)(void* memory);

// The game's std::vector layout (VS2012).
struct VectorStorage {
    void* first;
    void* last;
    void* end;
};

struct TrackedEntry {
    uint8_t unk00[0x10];
    VectorStorage samples;
    uint8_t unk28[0x48];
};

struct TrackedEntryVector {
    void FUN_14269c0f0();

    TrackedEntry* first;
    TrackedEntry* last;
    TrackedEntry* end;
};

// Frees every entry's samples and then the entries themselves.
void TrackedEntryVector::FUN_14269c0f0() {
    if (first) {
        TrackedEntry* stop = last;
        for (TrackedEntry* entry = first; entry != stop; ++entry) {
            if (entry && entry->samples.first) {
                DAT_1465a34c0(entry->samples.first);
                entry->samples.first = 0;
                entry->samples.last = 0;
                entry->samples.end = 0;
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_14269c0f0

// @f4 0x14269c1b0
namespace f4m_14269c1b0 {
// FUN_14269c1b0: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_14269c1b0()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14269c1b0

// @f4 0x14269c1f0
namespace f4m_14269c1f0 {
void FUN_142594520(void* apThis);

void* FUN_14269c1f0(void* apThis)
{
	FUN_142594520(apThis);
	return apThis;
}
}   // namespace f4m_14269c1f0

// @f4 0x14269c210
namespace f4m_14269c210 {
void FUN_142594590(void* apThis);

void* FUN_14269c210(void* apThis)
{
	FUN_142594590(apThis);
	return apThis;
}
}   // namespace f4m_14269c210

// @f4 0x14269c230
namespace f4m_14269c230 {
void FUN_1425bfc70(void* apThis);

void* FUN_14269c230(void* apThis)
{
	FUN_1425bfc70(apThis);
	return apThis;
}
}   // namespace f4m_14269c230

// @f4 0x14269c310
namespace f4m_14269c310 {
void FUN_14269b340();
void FUN_14269c350(void* a1);

void FUN_14269c310(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        FUN_14269b340();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        FUN_14269c350(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace f4m_14269c310

// @f4 0x14269c350
namespace f4m_14269c350 {
extern void* DAT_1465a34c0;

struct PooledItem_14269c350 {
    uint64_t unk00;         
    uint64_t unk08;         
    void* handle;           
    uint64_t unk18;         
    uint64_t unk20;         
    uint64_t unk28;         
    uint64_t unk30;         
    uint64_t unk38;         
    uint64_t unk40;         
    uint64_t unk48;         
    uint64_t unk50;         
    uint64_t unk58;         
    uint64_t unk60;         
    uint64_t unk68;         
};

struct ItemPool_14269c350 {
    PooledItem_14269c350* begin;   
    PooledItem_14269c350* end;     
};

void FUN_14269c350(ItemPool_14269c350* pool)
{
    PooledItem_14269c350* end = pool->end;
    PooledItem_14269c350* item = pool->begin;

    if (item != end)
    {
        do
        {
            if (item != nullptr && item->handle != nullptr)
            {
                ((void (*)(void*))DAT_1465a34c0)(item->handle);
                item->handle = nullptr;
                item->unk18 = 0;
                item->unk20 = 0;
            }
            item = (PooledItem_14269c350*)((char*)item + 0x70);
        } while (item != end);

        pool->begin = pool->begin;
    }
    pool->end = pool->begin;
}
}   // namespace f4m_14269c350

// @f4 0x14269c3d0
namespace f4m_14269c3d0 {
class FixedString
{
public:
    void* m_begin;
    void* m_end;
    void* m_cap;
    void* m_buffer;
    char m_inline[64];
    FixedString() { }
    FixedString(FixedString&& other);
};

void FUN_14258dec0(void* dst, void* src);

class CdpChunk
{
public:
    void* m_first;
    void* m_second;
    FixedString m_text;
    CdpChunk(CdpChunk&& other, CdpChunk* target)
    {
        if (target)
        {
            m_first = other.m_first;
            m_second = other.m_second;
            void* d = &m_text;
            void* s = &other.m_text;
            FUN_14258dec0(d, s);
        }
    }
};

// src: PC_PDB_2019 0x14269c3d0
void FUN_14269c3d0(void* self, CdpChunk* dst, CdpChunk& src)
{
    new (dst) CdpChunk(static_cast<CdpChunk&&>(src), dst);
}
}   // namespace f4m_14269c3d0

// @f4 0x14269c460
namespace f4m_14269c460 {
extern void (*DAT_1465a34c0)(void* block);
struct Object_14269c460 {
    char pad00[0x10];
    void* first;  // 10
    void* last;   // 18
    void* end;    // 20
};

// Frees the object's block at +0x10 through the function at 0x1465a34c0 and clears it.
void FUN_14269c460(void* self, Object_14269c460* object)
{
    if (object) {
        if (object->first) {
            DAT_1465a34c0(object->first);
            object->first = 0;
            object->last = 0;
            object->end = 0;
        }
    }
}
}   // namespace f4m_14269c460

// @f4 0x14269c4b0
namespace f4m_14269c4b0 {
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
    Iterator FUN_14269c4b0(Iterator from, Iterator to);
};

Entry* FUN_142699f00(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void FUN_14269be40(EntryArray* array, Entry* from, Entry* to);
void FUN_14269c350(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::FUN_14269c4b0(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        FUN_14269c350(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = FUN_142699f00(to.position, last, from.position, from);
        FUN_14269be40(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace f4m_14269c4b0

// @f4 0x14269c5a0
namespace f4m_14269c5a0 {
extern void FUN_14269b3a0(void* self, uint64_t newCap);
extern void FUN_1426274d0(void* self, const uint64_t* val);

void FUN_14269c5a0(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x1) {
            FUN_14269b3a0(self, nextCount);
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
}   // namespace f4m_14269c5a0

// @f4 0x14269c620
namespace f4m_14269c620 {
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
typedef bnet::_impl::FixedString<64,true,true,bnet::_impl::StdAllocator<char> > NameString;

struct NameRecord {
    unsigned long long field0;
    unsigned long long field8;
    NameString name;
    NameRecord(NameRecord&& source)
        : field0(source.field0), field8(source.field8), name(std::move(source.name)) {}
};
static_assert(sizeof(NameRecord) == 112, "record stride");
typedef NameRecord Element;
class NameRecordVector {
public:
    Element* first;
    Element* last;
    Element* limit;

    void FUN_14269c050(size_t extra);
    void FUN_14269c620(Element&& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void NameRecordVector::FUN_14269c620(Element&& entry)
{
    std::allocator<Element> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            FUN_14269c050(1);
        std::allocator_traits<std::allocator<Element> >::construct(allocator, last, std::move(first[index]));
    } else {
        if (last == limit)
            FUN_14269c050(1);
        std::allocator_traits<std::allocator<Element> >::construct(allocator, last, std::move(entry));
    }
    ++last;
}
}   // namespace f4m_14269c620

// @f4 0x14269c710
namespace f4m_14269c710 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_14269c710 {
    char data[0x8];
};
struct Vector_14269c710 {
    Element_14269c710* first;
    Element_14269c710* last;
    Element_14269c710* end;
};
void FUN_142626b60(Vector_14269c710* vector, size_t count);

// Reserves room for count 0x8-byte elements.
inline void Reserve_14269c710(Vector_14269c710* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142626b60(vector, count);
    }
}

// Grows the vector when count exceeds its capacity (1 when empty).
void FUN_14269c710(Vector_14269c710* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 1;
    if (count > capacity) {
        Reserve_14269c710(vector, count);
    }
}
}   // namespace f4m_14269c710

// @f4 0x14269c770
namespace f4m_14269c770 {
// A 0x70-byte vector element.
struct VectorItem
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

// The three pointers of a std::vector of those elements.
struct VectorItemList
{
    VectorItem* first;
    VectorItem* last;
    VectorItem* end;

    void FUN_14269bf50(size_t count);
    void FUN_14269c770(size_t count);
};

// Grows the storage to hold at least count elements (std::vector::reserve).
void VectorItemList::FUN_14269c770(size_t count)
{
    if (static_cast<size_t>(end - first) < count) {
        if (static_cast<size_t>(-1) / sizeof(VectorItem) < count)
            std::_Xlength_error("vector<T> too long");
        FUN_14269bf50(count);
    }
}
}   // namespace f4m_14269c770

// @f4 0x14269c7d0
namespace f4m_14269c7d0 {
namespace bnet
{
struct CdpChunk
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
};

namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

typedef std::vector<bnet::CdpChunk, bnet::_impl::StdAllocator<bnet::CdpChunk> > ChunkVec;

struct ChunkVector : ChunkVec
{
    void FUN_14269c350();
    void FUN_14269be40(bnet::CdpChunk* first, bnet::CdpChunk* last);
    void FUN_14269c050(size_t count);
    void FUN_14269c940(size_t _Newsize);
};

extern void (*DAT_1465a34c0)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    DAT_1465a34c0(ptr);
}

struct FixedString64Slot
{
    std::vector<char, bnet::_impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[64];

    FixedString64Slot() : m_length(0) { m_buffer[0] = 0; m_dynamicBuffer.clear(); }
};

struct CdpChunkSlot
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    FixedString64Slot m_name;

    CdpChunkSlot() : unk00(0), unk08(0) {}
};

struct FixedChunkVector5 : ChunkVector
{
    unsigned __int64 m_size;
    unsigned char m_buffer[560];

    void FUN_14269b490(size_t count);
    void FUN_14269c7d0(size_t _Newsize);
};

void FixedChunkVector5::FUN_14269c7d0(size_t _Newsize)
{
    if (this->_Myfirst != this->_Mylast)
    {
        FUN_14269c940(_Newsize);
        m_size = size();
        return;
    }
    if (_Newsize > m_size)
    {
        if (_Newsize > 5)
        {
            FUN_14269b490(_Newsize);
            FUN_14269c940(_Newsize);
            m_size = size();
            return;
        }
        for (size_t i = m_size; i < _Newsize; ++i)
            ::new ((void*)&((CdpChunkSlot*)m_buffer)[i]) CdpChunkSlot();
        m_size = _Newsize;
    }
    else
    {
        for (size_t i = _Newsize; i < m_size; ++i)
            ((CdpChunkSlot*)m_buffer)[i].~CdpChunkSlot();
        m_size = _Newsize;
    }
}
}   // namespace f4m_14269c7d0

// @f4 0x14269c940
namespace f4m_14269c940 {
namespace bnet
{
struct CdpChunk
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
};

namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

typedef std::vector<bnet::CdpChunk, bnet::_impl::StdAllocator<bnet::CdpChunk> > ChunkVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::CdpChunk> > ChunkAlloc;

bnet::CdpChunk* FUN_142699f00(bnet::CdpChunk* first, bnet::CdpChunk* last, bnet::CdpChunk* dest,
                              std::_Nonscalar_ptr_iterator_tag tag);
void FUN_14269a070(bnet::CdpChunk* first, size_t count, ChunkAlloc& al, bnet::CdpChunk* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitializedDefaultFillN(bnet::CdpChunk* first, size_t count, ChunkAlloc& al)
{
    FUN_14269a070(first, count, al, std::_Val_type(first), std::_Ptr_cat(first, first));
}

struct ChunkVector : ChunkVec
{
    void FUN_14269c350();
    void FUN_14269be40(bnet::CdpChunk* first, bnet::CdpChunk* last);
    void FUN_14269c050(size_t count);
    void FUN_14269c0f0();
    void FUN_14269c940(size_t _Newsize);
};

// src: reasoned (std::vector<bnet::CdpChunk, StdAllocator>::resize with _Tidy FUN_14269c0f0 on unwind)
void ChunkVector::FUN_14269c940(size_t _Newsize)
{
    if (_Newsize < size())
    {
        bnet::CdpChunk* newLast = this->_Myfirst + _Newsize;
        if (newLast == this->_Myfirst)
            FUN_14269c350();
        else if (newLast != this->_Mylast)
        {
            bnet::CdpChunk* ptr = FUN_142699f00(this->_Mylast, this->_Mylast, newLast, std::_Ptr_cat(this->_Mylast, newLast));
            FUN_14269be40(ptr, this->_Mylast);
            this->_Mylast = ptr;
        }
    }
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        FUN_14269c050(_Newsize - size());
        try
        {
            UninitializedDefaultFillN(this->_Mylast, _Newsize - size(), _Alval);
        }
        catch (...)
        {
            FUN_14269c0f0();
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace f4m_14269c940

// @f4 0x14269cac0
namespace f4m_14269cac0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_14269cb30(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_14269cac0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_14269cb30);
}
}   // namespace f4m_14269cac0

// @f4 0x14269cb00
namespace f4m_14269cb00 {
extern void* DAT_1465a34c0;

void FUN_14269d340(void* apArg1);

void FUN_14269cb00(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_14269d340(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_14269cb00

// @f4 0x14269cb30
namespace f4m_14269cb30 {
extern void* DAT_1465a34c0;

void FUN_14269d340(void* apArg1);

void FUN_14269cb30(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_14269d340(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_14269cb30

// @f4 0x14269cdb0
namespace f4m_14269cdb0 {
// A list head: first and last entry, count and owner, all cleared on construction.
struct ListHead
{
    void* first;
    void* last;
    void* count;
    void* owner;

    ListHead() : first(0), last(0), count(0), owner(0) {}
};

// Scratch data kept after a list head; not initialized on construction.
struct ListScratch
{
    void* current;
    void* previous;
    void* cursor;
    void* context;
};

// Two lists with their scratch areas, 0x80 bytes.
struct ListPair
{
    ListHead primary;
    ListScratch primaryScratch;
    ListHead secondary;
    ListScratch secondaryScratch;
};

extern void* (*DAT_1465a34b8)(size_t size);

// Allocates and constructs a ListPair through the allocation hook; returns null when the allocation fails.
ListPair* FUN_14269cdb0()
{
    return new (DAT_1465a34b8(sizeof(ListPair))) ListPair;
}
}   // namespace f4m_14269cdb0

// @f4 0x14269ce00
namespace f4m_14269ce00 {
struct MovePair_14269ce00 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_14269ce00& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_14269ce00 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_14269ce00 pair;

    void FUN_14269ce00(MovePair_14269ce00* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_14269ce00::FUN_14269ce00(MovePair_14269ce00* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_14269ce00

// @f4 0x14269ce50
namespace f4m_14269ce50 {
namespace bnet {

class BaseTarget_14269ce50 {};
class DerivedSource_14269ce50 : public BaseTarget_14269ce50 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_14269ce50> FUN_14269ce50(
    bnet::UniquePtr<bnet::DerivedSource_14269ce50>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14269ce50*))
{
    bnet::UniquePtr<bnet::DerivedSource_14269ce50> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14269ce50>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14269ce50>(static_cast<bnet::BaseTarget_14269ce50*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14269ce50

// @f4 0x14269ce80
namespace f4m_14269ce80 {
extern const char DAT_1425fbb30[];
void FUN_14269ce50(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_14269ce80(void* self, void* input, const void*, uintptr_t key)
{
    FUN_14269ce50(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_14269ce80

// @f4 0x14269cf00
namespace f4m_14269cf00 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_14269cf00;
void FUN_14260e0f0(SmallVec_14269cf00* self, size_t cap);
void FUN_142610640(SmallVec_14269cf00* self, const char* const* val);

struct SmallVec_14269cf00 {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            FUN_142610640(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                FUN_14260e0f0(this, next);
                FUN_142610640(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_14269cf00 {
    uint8_t unk00[0x18];
    ~CbSlot_14269cf00();
};

struct CbBase_14269cf00 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_14269cf00 Clone() const;
};

struct Member215d8_14269cf00;
void FUN_142674c80(Member215d8_14269cf00* self);
struct Member215d8_14269cf00 {
    uint8_t unk00[0x1070];
    Member215d8_14269cf00() { FUN_142674c80(this); }
    ~Member215d8_14269cf00();
};

struct HttpRequestBase_14269cf00;
void FUN_14267e320(HttpRequestBase_14269cf00* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_14269cf00 {
    virtual ~HttpRequestBase_14269cf00();
    uint8_t unk08[0x1158];
    SmallVec_14269cf00 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_14269cf00(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14269d520 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class CdpKeyResult;
template <class Cb>
class HttpRequest : public HttpRequestBase_14269cf00 {
public:
    Member215d8_14269cf00 m_215d8;
    CbSlot_14269cf00 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14269cf00& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::CdpKeyResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14269cf00& cb, bool a7)
    : HttpRequestBase_14269cf00(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14269d520*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_14269cf00
