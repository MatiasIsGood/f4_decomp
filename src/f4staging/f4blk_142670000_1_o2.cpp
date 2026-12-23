// src/f4staging/f4blk_142670000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <vector>
#include <stdexcept>

// @f4 0x142671020
namespace f4m_142671020 {
extern "C" {
    extern void* DAT_14305fca8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142671020 {
    ~Member_142671020() {
        FUN_14260c2a0(this);
    }
};

struct Base_142671020 {
    void* vftable;
    ~Base_142671020() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142671020 : public Base_142671020 {
    char unk08[0x215d0];
    Member_142671020 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142671020();
};

// src: PDB 1.10.155
HttpRequest_142671020::~HttpRequest_142671020() {
    vftable = &DAT_14305fca8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142671020

// @f4 0x142671080
namespace f4m_142671080 {
struct Object
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    uint32_t m20;
};

struct Object2
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
};

extern "C" void FUN_1425f28a0(Object* a, Object2* b);

Object& FUN_142671080(Object* a, Object2* b)
{
    void* first = a->m0;
    if (first != a->m8)
        a->m8 = first;
    uint64_t i = 0;
    a->m18 = (void*)i;
    FUN_1425f28a0(a, b);
    void* end = b->m8;
    if (b->m0 == end && i < (uint64_t)b->m18)
    {
        uint32_t* dst = (uint32_t*)((uint8_t*)a + 0x20);
        uint64_t delta = (uint8_t*)b - (uint8_t*)a;
        do
        {
            if (dst)
            {
                uint32_t value = *(uint32_t*)((uint8_t*)dst + delta);
                *dst = value;
            }
            ++i;
            dst = (uint32_t*)((uint8_t*)dst + 4);
        } while (i < (uint64_t)b->m18);
    }
    a->m18 = b->m18;
    return *a;
}
}   // namespace f4m_142671080

// @f4 0x142671100
namespace f4m_142671100 {
struct Container_142671100
{
    Container_142671100* FUN_142671100(const Container_142671100& other);

    char* begin;                // 0x00
    char* end;                  // 0x08
    char pad10[8];
    uint64_t count;             // 0x18
    uint32_t items[1];          // 0x20
};

void FUN_142671180(Container_142671100* self, const Container_142671100& other);

Container_142671100* Container_142671100::FUN_142671100(const Container_142671100& other)
{
    if (begin != end)
        end = begin;
    count = 0;
    FUN_142671180(this, other);
    if (other.begin == other.end)
    {
        for (uint64_t i = 0; i < other.count; ++i)
            new (&items[i]) uint32_t(other.items[i]);
    }
    count = other.count;
    return this;
}
}   // namespace f4m_142671100

// @f4 0x142671180
namespace f4m_142671180 {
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

namespace bnet
{
enum Platform
{
    PlatformNone = 0
};
}

template <>
inline void bnet::_impl::StdAllocator<bnet::Platform>::deallocate(bnet::Platform* ptr, size_t)
{
    DAT_1465a34c0(ptr);
}

typedef std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform> > PlatformVec;

bnet::Platform* FUN_142670020(bnet::Platform* first, bnet::Platform* last, bnet::Platform* dest);

struct PlatformVectorAssign : PlatformVec
{
    bool FUN_142671ec0(size_t count);
    void FUN_1425992b0();
    PlatformVectorAssign& FUN_142671180(const PlatformVectorAssign& _Right);
};

// src: reasoned (std::vector<bnet::Platform, StdAllocator>::operator= with _Tidy FUN_1425992b0 on unwind)
PlatformVectorAssign& PlatformVectorAssign::FUN_142671180(const PlatformVectorAssign& _Right)
{
    if (this != &_Right)
    {
        if (_Right.empty())
        {
            clear();
        }
        else if (_Right.size() <= size())
        {
            std::_Copy_impl(_Right._Myfirst, _Right._Mylast, this->_Myfirst, std::_Ptr_cat(_Right._Myfirst, this->_Myfirst));
            this->_Mylast = this->_Myfirst + _Right.size();
        }
        else if (_Right.size() <= capacity())
        {
            bnet::Platform* _Ptr = _Right._Myfirst + size();
            FUN_142670020(_Right._Myfirst, _Ptr, this->_Myfirst);
            _Alty _Alval(this->_Getal());
            this->_Mylast = std::_Uninit_copy(_Ptr, _Right._Mylast, this->_Mylast, _Alval, std::_Nonscalar_ptr_iterator_tag());
        }
        else
        {
            if (this->_Myfirst != 0)
            {
                _Alty _Alval(this->_Getal());
                _Alval.deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
            }
            if (FUN_142671ec0(_Right.size()))
            {
                _Alty _Alval(this->_Getal());
                try
                {
                    this->_Mylast = std::_Uninit_copy(_Right._Myfirst, _Right._Mylast, this->_Myfirst, _Alval, std::_Nonscalar_ptr_iterator_tag());
                }
                catch (...)
                {
                    FUN_1425992b0();
                    throw;
                }
            }
        }
    }
    return *this;
}
}   // namespace f4m_142671180

// @f4 0x142671350
namespace f4m_142671350 {
extern "C" {
    extern void* DAT_14305fca8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142671350 {
    ~Member_142671350() {
        FUN_14260c2a0(this);
    }
};

struct Base_142671350 {
    void* vftable;
    ~Base_142671350() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142671350 : public Base_142671350 {
    char unk08[0x215d0];
    Member_142671350 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142671350() {
        vftable = &DAT_14305fca8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142671350(HttpRequest_142671350* p, unsigned int flags) {
    p->~HttpRequest_142671350();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142671350

// @f4 0x1426713d0
namespace f4m_1426713d0 {
void FreeDefaultAlignedAllocation(void* block);

// Releases memory obtained from the engine's allocator.
extern void (*DAT_1465a34c0)(void* memory);

struct Item;
void FUN_142670eb0(Item* item) throw();

// One stored item; its contents are opaque here and are torn down by the engine's own code.
struct Item {
    ~Item() throw() { FUN_142670eb0(this); }

    uint64_t storage[0xA3];
};

// Ends the item at the given place, if there is one.
inline void Destroy(Item* item) throw()
{
    if (item) {
        item->~Item();
    }
}

// Ends every item in a range.
inline void DestroyRange(Item* first, Item* last) throw()
{
    for (; first != last; ++first) {
        Destroy(first);
    }
}

// A growable array of items: first element, one past the last, and end of storage.
struct ItemVector {
    ~ItemVector() throw()
    {
        if (first) {
            DestroyRange(first, last);
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }

    void operator delete(void* block) { FreeDefaultAlignedAllocation(block); }

    Item* first;
    Item* last;
    Item* end;
};

// The function at this address is the one the compiler writes for deleting an ItemVector: it runs the destructor
// above and frees the object when asked to.  Nothing else in this file uses the class, so the template below exists
// only to have that function emitted; it is not game code.
template <class Tag>
void EmitDelete(ItemVector* vector)
{
    delete vector;
}

template void EmitDelete<int>(ItemVector*);
}   // namespace f4m_1426713d0

// @f4 0x142671460
namespace f4m_142671460 {
void FUN_142670eb0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142671460(void* apArg1, int apArg2)
{
    FUN_142670eb0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142671460

// @f4 0x142671490
namespace f4m_142671490 {
extern "C" {
    extern void* DAT_14305fca8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142671490 {
    ~Member_142671490() {
        FUN_14260c2a0(this);
    }
};

struct Base_142671490 {
    void* vftable;
    ~Base_142671490() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142671490 : public Base_142671490 {
    char unk08[0x215d0];
    Member_142671490 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142671490() {
        vftable = &DAT_14305fca8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142671490(HttpRequest_142671490* p, unsigned int flags) {
    p->~HttpRequest_142671490();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142671490

// @f4 0x1426715f0
namespace f4m_1426715f0 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 199;
    }

    void FUN_1426715f0(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[200];
};

void FixedString::FUN_1426715f0(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1426715f0

// @f4 0x142671b80
namespace f4m_142671b80 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_142671b80();
};

void* DataContainer::FUN_142671b80()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_142671b80

// @f4 0x142671ba0
namespace f4m_142671ba0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_142671ba0(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_142671ba0

// @f4 0x142671bc0
namespace f4m_142671bc0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_142671bc0(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_142671bc0

// @f4 0x142671bd0
namespace f4m_142671bd0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_142671bd0(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142671bd0

// @f4 0x142671be0
namespace f4m_142671be0 {
// Returns its argument unchanged.
void* FUN_142671be0(void* object)
{
    return object;
}
}   // namespace f4m_142671be0

// @f4 0x142671bf0
namespace f4m_142671bf0 {
// Returns its argument unchanged.
void* FUN_142671bf0(void* object)
{
    return object;
}
}   // namespace f4m_142671bf0

// @f4 0x142671c00
namespace f4m_142671c00 {
// Returns its argument unchanged.
void* FUN_142671c00(void* object)
{
    return object;
}
}   // namespace f4m_142671c00

// @f4 0x142671c10
namespace f4m_142671c10 {
// Returns its argument unchanged.
void* FUN_142671c10(void* object)
{
    return object;
}
}   // namespace f4m_142671c10

// @f4 0x142671c20
namespace f4m_142671c20 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142671c20(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142671c20

// @f4 0x142671c30
namespace f4m_142671c30 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142671c30(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142671c30

// @f4 0x142671c40
namespace f4m_142671c40 {
class TESForm {
public:
    bool FUN_142671c40();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142671c40()
{
    return vtable != unk08;
}
}   // namespace f4m_142671c40

// @f4 0x142671c50
namespace f4m_142671c50 {
class TESForm {
public:
    bool FUN_142671c50();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142671c50()
{
    return vtable != unk08;
}
}   // namespace f4m_142671c50

// @f4 0x142671c60
namespace f4m_142671c60 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void FUN_142671c60(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace f4m_142671c60

// @f4 0x142671c80
namespace f4m_142671c80 {
void FUN_14260caf0(void* apArg1);

void FUN_142671c80(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_142671c80

// @f4 0x142671cb0
namespace f4m_142671cb0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_142671cb0(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_142671cb0

// @f4 0x142671cc0
namespace f4m_142671cc0 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_14266fff0(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_142671cc0(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_14266fff0(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_142671cc0

// @f4 0x142671d00
namespace f4m_142671d00 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142671d00(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142671d00

// @f4 0x142671e60
namespace f4m_142671e60 {
void FUN_142671e60(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142671e60

// @f4 0x142671e70
namespace f4m_142671e70 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_142671e70(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_142671e70

// @f4 0x142671e80
namespace f4m_142671e80 {
struct Object_142671e80
{
    uint32_t* FUN_142671e80(uint64_t index);

    uint8_t unk00[0x20];
    uint32_t items[1]; // 0x20
};

// The address of the item at the index.
uint32_t* Object_142671e80::FUN_142671e80(uint64_t index)
{
    return &items[index];
}
}   // namespace f4m_142671e80

// @f4 0x142671e90
namespace f4m_142671e90 {
struct Object_142671e90
{
    uint32_t* FUN_142671e90(uint64_t index);

    uint8_t unk00[0x20];
    uint32_t items[1]; // 0x20
};

// The address of the item at the index.
uint32_t* Object_142671e90::FUN_142671e90(uint64_t index)
{
    return &items[index];
}
}   // namespace f4m_142671e90

// @f4 0x142671ea0
namespace f4m_142671ea0 {
struct Object_142671ea0
{
    uint32_t* FUN_142671ea0(uint64_t index);

    uint8_t unk00[0x20];
    uint32_t items[1]; // 0x20
};

// The address of the item at the index.
uint32_t* Object_142671ea0::FUN_142671ea0(uint64_t index)
{
    return &items[index];
}
}   // namespace f4m_142671ea0

// @f4 0x142671eb0
namespace f4m_142671eb0 {
struct Object_142671eb0
{
    uint32_t* FUN_142671eb0(uint64_t index);

    uint8_t unk00[0x20];
    uint32_t items[1]; // 0x20
};

// The address of the item at the index.
uint32_t* Object_142671eb0::FUN_142671eb0(uint64_t index)
{
    return &items[index];
}
}   // namespace f4m_142671eb0

// @f4 0x142671ec0
namespace f4m_142671ec0 {
// A vector of 32-bit values whose storage comes from an allocation hook held in a global function pointer.
typedef void* (*AllocateHook_14267fa60)(unsigned long long a_size);
extern AllocateHook_14267fa60 DAT_1465a34b8;

struct DwordVector_142671ec0
{
	unsigned int* m_first;
	unsigned int* m_last;
	unsigned int* m_end;

	bool FUN_142671ec0(unsigned long long a_capacity);
};

// Buys fresh storage for a_capacity values (the vector starts empty); false when the capacity is zero.
bool DwordVector_142671ec0::FUN_142671ec0(unsigned long long a_capacity)
{
	m_first = 0;
	m_last = 0;
	m_end = 0;
	if (a_capacity == 0)
		return false;
	if (a_capacity > 0x3fffffffffffffffULL)
		std::_Xlength_error("vector<T> too long");
	m_first = static_cast<unsigned int*>(DAT_1465a34b8(a_capacity * sizeof(unsigned int)));
	m_last = m_first;
	m_end = m_first + a_capacity;
	return true;
}
}   // namespace f4m_142671ec0

// @f4 0x142671f40
namespace f4m_142671f40 {
void FUN_142670eb0(void* element);

// Destroys each element in the half-open range.  src: reasoned name
void destroy_entries(void* owner, unsigned char* first, unsigned char* last) {
    for (unsigned char* it = first; it != last; it += 0x518) {
        if (it != nullptr) {
            FUN_142670eb0(it);
        }
    }
}
}   // namespace f4m_142671f40

// @f4 0x142671f90
namespace f4m_142671f90 {
size_t FUN_142671f90(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 1304);
    const size_t maxSize = 0x3241f693a1c451ULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace f4m_142671f90

// @f4 0x142671ff0
namespace f4m_142671ff0 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_142671ff0(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_142671ff0
