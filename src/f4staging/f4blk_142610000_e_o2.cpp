// src/f4staging/f4blk_142610000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <new>
#include <stdexcept>
#include <stdint.h>
#include <xutility>

// @f4 0x14261e400
namespace f4m_14261e400 {
namespace bnet
{
    // Fixed-capacity string of the Bethesda.net client ("Appending FixedString with nullptr" in the executable).
    template <uint64_t N>
    class FixedString
    {
    public:
        virtual ~FixedString();

        FixedString& operator=(const FixedString& rhs)
        {
            Clear();
            FUN_1425fc510(this, rhs.buffer, rhs.length);
            return *this;
        }

        void Clear()
        {
            length = 0;
            buffer[0] = '\0';
        }

        static void FUN_1425fc510(FixedString* str, const char* text, uint64_t count);

        uint64_t length;    // 08
        char     buffer[N]; // 10
    };
}

// A pair of ids and two fixed strings, copied as a whole.
struct BnetEntryInfo
{
    uint32_t                id;     // 00
    uint32_t                type;   // 04
    bnet::FixedString<512>  name;   // 08
    bnet::FixedString<512>  value;  // 218
};

class BnetEntryOwner
{
public:
    void SetEntryInfo(const BnetEntryInfo& entryInfo);

    char          header[0x30];
    BnetEntryInfo info;  // 30
};

// src: reasoned name (the whole body is one assignment of the info record).
void BnetEntryOwner::SetEntryInfo(const BnetEntryInfo& entryInfo)
{
    info = entryInfo;
}
}   // namespace f4m_14261e400

// @f4 0x14261e5f0
namespace f4m_14261e5f0 {
extern void* (*DAT_1465a34b8)(size_t bytes);

template<class Element>
struct GameAllocator : std::allocator<Element>
{
    template<class Other>
    struct rebind
    {
        typedef GameAllocator<Other> other;
    };

    Element* allocate(size_t count)
    {
        return static_cast<Element*>(DAT_1465a34b8(count * sizeof(Element)));
    }
};

struct ByteVector : std::vector<uint8_t, GameAllocator<uint8_t> >
{
    bool FUN_14261e5f0(size_t capacity);
};

bool ByteVector::FUN_14261e5f0(size_t capacity)
{
    return _Buy(capacity);
}
}   // namespace f4m_14261e5f0

// @f4 0x14261e710
namespace f4m_14261e710 {
namespace bnet
{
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

extern void* (*DAT_1465a34b8)(unsigned long long a_size);
extern void (*DAT_1465a34c0)(void* a_ptr);

template <>
inline unsigned char* bnet::_impl::StdAllocator<unsigned char>::allocate(size_t count)
{
    return (unsigned char*)DAT_1465a34b8(count);
}
template <>
inline void bnet::_impl::StdAllocator<unsigned char>::deallocate(unsigned char* ptr, size_t)
{
    DAT_1465a34c0(ptr);
}

typedef std::vector<unsigned char, bnet::_impl::StdAllocator<unsigned char> > BytesVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<unsigned char> > BytesAlloc;

unsigned char* FUN_14261a280(unsigned char* first, unsigned char* last, unsigned char* dest, BytesAlloc& al,
                             unsigned char* val, std::_Nonscalar_ptr_iterator_tag tag);

inline unsigned char* _Uninit_move(unsigned char* first, unsigned char* last, unsigned char* dest, BytesAlloc& al,
                                   unsigned char* val, std::_Scalar_ptr_iterator_tag)
{
    return FUN_14261a280(first, last, dest, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct BytesVector : BytesVec
{
    void FUN_14261e710(size_t count);
};

void BytesVector::FUN_14261e710(size_t count)
{
    _Alty _Alval(this->_Getal());
    pointer _Ptr = _Alval.allocate(count);
    try
    {
        _Uninit_move(this->_Myfirst, this->_Mylast, _Ptr, _Alval, std::_Val_type(this->_Myfirst), std::_Ptr_cat(this->_Myfirst, _Ptr));
    }
    catch (...)
    {
        _Alval.deallocate(_Ptr, count);
        throw;
    }
    size_type _Size = size();
    if (this->_Myfirst != 0)
    {
        _Destroy(this->_Myfirst, this->_Mylast);
        _Alval.deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
    }
    this->_Myend = _Ptr + count;
    this->_Mylast = _Ptr + _Size;
    this->_Myfirst = _Ptr;
}
}   // namespace f4m_14261e710

// @f4 0x14261e7a0
namespace f4m_14261e7a0 {
// std::vector<uchar,bnet::_impl::StdAllocator<uchar>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct uchar_bnet_impl_StdAllocator_uchar_Vector {
    // uchar,bnet::_impl::StdAllocator<uchar>: 1 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[1];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // Grows by half, or at least to count.  src: modding community (Buffout 4 PDB)
    size_t _Grow_to(size_t count) const
    {
        size_t newCapacity = capacity();
        newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
        if (newCapacity < count)
            newCapacity = count;
        return newCapacity;
    }
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void FUN_14261e710(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void uchar_bnet_impl_StdAllocator_uchar_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        FUN_14261e710(_Grow_to(size() + count));
    }
}
}   // namespace f4m_14261e7a0

// @f4 0x14261e820
namespace f4m_14261e820 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14261e820(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14261e820

// @f4 0x14261e860
namespace f4m_14261e860 {
// FUN_14261e860: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_14261e860()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14261e860

// @f4 0x14261e8a0
namespace f4m_14261e8a0 {
void FUN_142594e60(void* apThis);

void* FUN_14261e8a0(void* apThis)
{
	FUN_142594e60(apThis);
	return apThis;
}
}   // namespace f4m_14261e8a0

// @f4 0x14261eb30
namespace f4m_14261eb30 {
extern "C" void FUN_14261e7a0(void* self, uint32_t count);

struct Buffer_14261eb30 {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

extern "C" void FUN_14261eb30(Buffer_14261eb30* self, uint8_t* pos)
{
    uint8_t* end = self->end;
    if (pos < end && self->begin <= pos) {
        uint64_t offset = (uint64_t)(pos - self->begin);
        if (end == self->capacity) {
            FUN_14261e7a0(self, 1);
        }
        uint8_t* write = self->end;
        if (write == nullptr) {
            goto tail;
        }
        *write = *(self->begin + offset);
        ++self->end;
        return;
    }
    if (end == self->capacity) {
        FUN_14261e7a0(self, 1);
    }
    uint8_t* write = self->end;
    if (write == nullptr) {
        goto tail;
    }
    *write = *pos;
tail:
    ++self->end;
}
}   // namespace f4m_14261eb30

// @f4 0x14261ebc0
namespace f4m_14261ebc0 {
uint64_t FUN_14261e710();

extern unsigned char DAT_142c67f50[];

uint64_t FUN_14261ebc0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!((value1 - value2) >= arg2)) {
        if (!(arg2 <= 0xffffffffffffffffULL)) {
            std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(DAT_142c67f50)));
        }
        return FUN_14261e710();
    }
    return (value1 - value2);
}
}   // namespace f4m_14261ebc0

// @f4 0x14261ec00
namespace f4m_14261ec00 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14261ec00(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261ec00

// @f4 0x14261ec40
namespace f4m_14261ec40 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14261ec40(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261ec40

// @f4 0x14261ec80
namespace f4m_14261ec80 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14261ec80(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261ec80

// @f4 0x14261ecc0
namespace f4m_14261ecc0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14261ecc0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261ecc0

// @f4 0x14261ed00
namespace f4m_14261ed00 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14261ed00(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261ed00

// @f4 0x14261ed40
namespace f4m_14261ed40 {
struct ReleasableHandle14261ed40 {
    void* object;
    void (*release)(void* object);
};

// src: reasoned name (calls the stored release callback on the object, then clears it)
void ReleasableHandle14261ed40_Release(ReleasableHandle14261ed40* handle)
{
    if (handle->release)
        handle->release(handle->object);
    handle->object = 0;
}
}   // namespace f4m_14261ed40

// @f4 0x14261ed80
namespace f4m_14261ed80 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14261ed80(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261ed80

// @f4 0x14261edc0
namespace f4m_14261edc0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14261edc0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261edc0

// @f4 0x14261ee00
namespace f4m_14261ee00 {
// FUN_14261ee00: 148 bytes.  // src: reasoned (DynArray family; siblings 0x14261c920/0x14261eea0)

class DynArray_14261c920 {
public:
    void MigrateToDynamic(unsigned __int64);
};

extern "C" void FUN_14261eea0(void* self, unsigned __int64 n);

typedef struct {
    char* begin;
    char* end;
    char* cap;
    unsigned __int64 size;
    char inlineData[0x100400];
} DynArrayT;

// FUN_14261ee00
void FUN_14261ee00(DynArrayT* self, unsigned __int64 n)
{
    if (self->begin != self->end) {
        FUN_14261eea0(self, n);
        self->size = self->end - self->begin;
        return;
    }
    unsigned __int64 sz = self->size;
    if (n > sz) {
        if (n > 0x100400) {
            ((DynArray_14261c920*)self)->MigrateToDynamic(n);
        } else {
            for (unsigned __int64 i = sz; i < n; ++i) {
                char* p = &self->inlineData[i];
                if (p) *p = 0;
            }
            self->size = n;
            return;
        }
    } else {
        self->size = n;
        return;
    }
    FUN_14261eea0(self, n);
    self->size = self->end - self->begin;
}
}   // namespace f4m_14261ee00

// @f4 0x14261eea0
namespace f4m_14261eea0 {
namespace bnet
{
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

typedef std::vector<unsigned char, bnet::_impl::StdAllocator<unsigned char> > ByteVec;

void FUN_14261a230(unsigned char* first, size_t count, std::_Wrap_alloc<bnet::_impl::StdAllocator<unsigned char> >& al, unsigned char* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<unsigned char> > ByteAlloc;

inline void UninitDefFillN(unsigned char* first, size_t count, ByteAlloc& al, unsigned char* val, std::_Scalar_ptr_iterator_tag)
{
    FUN_14261a230(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct ByteVector : ByteVec
{
    void FUN_14261e710(size_t count);
    void FUN_14261e820();
    void FUN_14261eea0(size_t _Newsize);
};

// src: reasoned from std::vector<unsigned char, bnet::_impl::StdAllocator<unsigned char>> resize
void ByteVector::FUN_14261eea0(size_t _Newsize)
{
    if (_Newsize < size())
        erase(begin() + _Newsize, end());
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        size_t _Count = _Newsize - size();
        if (_Unused_capacity() < _Count)
        {
            if (max_size() - size() < _Count)
                _Xlen();
            size_t wanted = size() + _Count;
            size_t capacity = this->capacity();
            capacity = max_size() - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
            if (capacity < wanted)
                capacity = wanted;
            FUN_14261e710(capacity);
        }
        try
        {
            UninitDefFillN(this->_Mylast, _Newsize - size(), _Alval, std::_Val_type(this->_Mylast), std::_Ptr_cat(this->_Mylast, this->_Mylast));
        }
        catch (...)
        {
            FUN_14261e820();
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace f4m_14261eea0
