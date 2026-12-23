// src/f4staging/f4blk_142630000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <memory>

// @f4 0x142636160
namespace f4m_142636160 {
extern void (*DAT_1465a34c0)(void* object);

struct ChunkedEntry_142636160 {
    void* unk00;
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
};

struct EntryTable_142636160 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t count;
    ChunkedEntry_142636160 entries[1];
};

void FUN_142636160(EntryTable_142636160* table)
{
    for (uint64_t i = 0; i < table->count; ++i) {
        ChunkedEntry_142636160* entry = &table->entries[i];
        if (entry->unk00 != 0) {
            DAT_1465a34c0(entry->unk00);
            entry->unk00 = 0;
            entry->unk08 = 0;
            entry->unk10 = 0;
        }
    }
}
}   // namespace f4m_142636160

// @f4 0x1426361d0
namespace f4m_1426361d0 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

}

extern void (*DAT_1465a34c0)(void* ptr);


struct Elem_1426361d0 {
    void* ptr;
    void* last;
    void* end;
    uint8_t post[0x88];
};

struct DynArray_1426361d0;
extern void FUN_142636650(DynArray_1426361d0* self, size_t count);
extern void FUN_142636ab0(DynArray_1426361d0* self, const Elem_1426361d0& val);

struct DynArray_1426361d0 {
    Elem_1426361d0* m_first;
    Elem_1426361d0* m_last;
    Elem_1426361d0* m_end;
    size_t m_inlineSize;
    Elem_1426361d0 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426361d0::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x199999999999999ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142636650(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_142636ab0(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        if (m_inlineBuf[i].ptr) {
            DAT_1465a34c0(m_inlineBuf[i].ptr);
            m_inlineBuf[i].ptr = 0;
            m_inlineBuf[i].last = 0;
            m_inlineBuf[i].end = 0;
        }
    }
}
}   // namespace f4m_1426361d0

// @f4 0x1426362b0
namespace f4m_1426362b0 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_1426362b0();
};

void* DataContainer::FUN_1426362b0()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_1426362b0

// @f4 0x1426362d0
namespace f4m_1426362d0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_1426362d0(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_1426362d0

// @f4 0x1426362f0
namespace f4m_1426362f0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_1426362f0(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426362f0

// @f4 0x142636300
namespace f4m_142636300 {
// Answers the block's secondary link.
void* FUN_142636300(void** block)
{
    return block[1];
}
}   // namespace f4m_142636300

// @f4 0x142636310
namespace f4m_142636310 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_142636310(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142636310

// @f4 0x142636320
namespace f4m_142636320 {
void* FUN_142636320(void* value)
{
    return value;
}
}   // namespace f4m_142636320

// @f4 0x142636330
namespace f4m_142636330 {
// Returns its argument unchanged.
void* FUN_142636330(void* object)
{
    return object;
}
}   // namespace f4m_142636330

// @f4 0x142636340
namespace f4m_142636340 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142636340(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142636340

// @f4 0x142636350
namespace f4m_142636350 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_142636350(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_142636350

// @f4 0x142636360
namespace f4m_142636360 {
// Always true (a trivial override).
bool FUN_142636360()
{
    return true;
}
}   // namespace f4m_142636360

// @f4 0x142636370
namespace f4m_142636370 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142636370(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142636370

// @f4 0x142636380
namespace f4m_142636380 {
class TESForm {
public:
    bool FUN_142636380();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142636380()
{
    return vtable != unk08;
}
}   // namespace f4m_142636380

// @f4 0x142636390
namespace f4m_142636390 {
void FUN_14260caf0(void* apArg1);

void FUN_142636390(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_142636390

// @f4 0x1426363c0
namespace f4m_1426363c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_1426363c0(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_1426363c0

// @f4 0x1426363d0
namespace f4m_1426363d0 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_142634f60(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_1426363d0(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_142634f60(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_1426363d0

// @f4 0x142636410
namespace f4m_142636410 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142636410(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142636410

// @f4 0x142636570
namespace f4m_142636570 {
void FUN_142636570(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142636570

// @f4 0x142636580
namespace f4m_142636580 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_142636580(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_142636580

// @f4 0x142636590
namespace f4m_142636590 {
// Address of entry a_index in a run of 160-byte entries that starts 0x20 bytes into the owner.
void* FUN_142636590(void* a_owner, unsigned __int64 a_index)
{
	return static_cast<char*>(a_owner) + 0x20 + a_index * 160;
}
}   // namespace f4m_142636590

// @f4 0x1426365a0
namespace f4m_1426365a0 {
// Empty stub: performs no work and returns to the caller.
void __stdcall FUN_1426365a0() {}
}   // namespace f4m_1426365a0

// @f4 0x1426365b0
namespace f4m_1426365b0 {
// 160-byte element; its fields are not touched here.
struct ReservedElement
{
    uint64_t m_words[20];
};

// src: reasoned name. The caller is the bound ReservedElementVector::Reserve, which grows the storage to
// the size this returns (the std::vector _Grow_to rule: capacity * 1.5, at least count).
class ReservedElementVector
{
public:
    size_t capacity() const { return m_end - m_first; }
    size_t max_size() const { return (size_t)-1 / sizeof(ReservedElement); }

    size_t GrowTo(size_t count) const;

    ReservedElement* m_first;  // 0x00
    ReservedElement* m_last;   // 0x08
    ReservedElement* m_end;    // 0x10
};

size_t ReservedElementVector::GrowTo(size_t count) const
{
    size_t newCapacity = capacity();
    newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
    if (newCapacity < count)
        newCapacity = count;
    return newCapacity;
}
}   // namespace f4m_1426365b0

// @f4 0x142636610
namespace f4m_142636610 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_142636610(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_142636610

// @f4 0x142636630
namespace f4m_142636630 {
// An eight-byte result returned through memory.
struct Result_142636630
{
    Result_142636630(void* value) : value(value) {}

    void* value;
};

struct Object_142636630
{
    Result_142636630 FUN_142636630(void* value);
};

// Wraps the value.
Result_142636630 Object_142636630::FUN_142636630(void* value)
{
    return Result_142636630(value);
}
}   // namespace f4m_142636630

// @f4 0x142636640
namespace f4m_142636640 {
// Does nothing (an empty override or callback).
void FUN_142636640()
{
}
}   // namespace f4m_142636640

// @f4 0x142636650
namespace f4m_142636650 {
// src: reasoned name (STL vector reallocation instantiated for the engine's block allocator)
//
// The engine's block allocate/free pair, held in global function pointers.
extern "C" void* (*DAT_1465a34b8)(size_t size);
extern "C" void (*DAT_1465a34c0)(void* memory);

// The stateless block allocator this array is instantiated with.
class BlockAllocator
{
};

// The 1-byte pointer-category tag the move helper dispatches on.
struct NonscalarTag
{
};

// Out-of-line move-construct loop: (first, last, dest, allocator, value type, tag).
extern void* FUN_142635470(void* first, void* last, void* dest,
                           BlockAllocator& allocator, void* valueType, BlockAllocator tag);

// One element: a block-backed array in its first 0x18 bytes plus inline payload.
struct Item
{
    void* begin;
    void* end;
    void* cap;
    char storage[0x88];

    ~Item()
    {
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            cap = 0;
        }
    }
};

// Destroy the elements of [first, last).
inline void destroyItems(Item* first, Item* last)
{
    for (; first != last; ++first)
        if (first)
            first->~Item();
}

// An array of items, with the allocator as an empty base.
struct ItemArray : public BlockAllocator
{
    Item* first;
    Item* last;
    Item* end;

    BlockAllocator& getAllocator() { return *this; }

    // Move-construct the live elements into a raw block.
    Item* moveItems(Item* from, Item* to, Item* dest)
    {
        BlockAllocator allocator(getAllocator());
        return (Item*)FUN_142635470(from, to, dest, allocator, 0, allocator);
    }

    void reallocate(size_t count);
};

void ItemArray::reallocate(size_t count)
{
    Item* block = (Item*)DAT_1465a34b8(count * sizeof(Item));

    try {
        moveItems(this->first, this->last, block);
    }
    catch (...) {
        DAT_1465a34c0(block);
        throw;
    }

    size_t size = (size_t)(this->last - this->first);
    if (this->first) {
        destroyItems(this->first, this->last);
        DAT_1465a34c0(this->first);
    }

    this->end = block + count;
    this->last = block + size;
    this->first = block;
}
}   // namespace f4m_142636650

// @f4 0x142636760
namespace f4m_142636760 {
namespace std
{
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

struct ReservedElement160 {
    char data[160];
};

class ReservedElementVector;
size_t FUN_1426365b0(const ReservedElementVector* vector, size_t count); // _Grow_to
void FUN_142636650(ReservedElementVector* vector, size_t count);         // _Reallocate

class ReservedElementVector
{
public:
    size_t size() const { return last - first; }
    size_t max_size() const { return static_cast<size_t>(-1) / sizeof(ReservedElement160); }
    size_t UnusedCapacity() const { return end - last; }

    void Reserve(size_t count);

    ReservedElement160* first;
    ReservedElement160* last;
    ReservedElement160* end;
};

// src: reasoned name (std::vector<T>::_Reserve for a 160-byte element; STRING "vector<T> too long")
void ReservedElementVector::Reserve(size_t count)
{
    if (UnusedCapacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        FUN_142636650(this, FUN_1426365b0(this, size() + count));
    }
}
}   // namespace f4m_142636760

// @f4 0x142636830
namespace f4m_142636830 {
// FUN_142636830: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_142636830()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142636830

// @f4 0x142636900
namespace f4m_142636900 {
void FUN_142636160();
void FUN_142599c20(void* a1);

void FUN_142636900(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        FUN_142636160();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        FUN_142599c20(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace f4m_142636900

// @f4 0x142636940
namespace f4m_142636940 {
// src: placeholder name FUN_142636940 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_1426356c0(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_1426356c0(this, &other); }
};

void FUN_142636940(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_142636940

// @f4 0x1426369c0
namespace f4m_1426369c0 {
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
    Iterator FUN_1426369c0(Iterator from, Iterator to);
};

Entry* FUN_142635190(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void FUN_142597e80(EntryArray* array, Entry* from, Entry* to);
void FUN_142599c20(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::FUN_1426369c0(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        FUN_142599c20(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = FUN_142635190(to.position, last, from.position, from);
        FUN_142597e80(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace f4m_1426369c0

// @f4 0x142636ab0
namespace f4m_142636ab0 {
namespace bnet {
namespace _impl {
template <class T>
class StdAllocator {
};
namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString {
public:
    FixedString(FixedString&& other);
    char buf[0xa0];
};
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 128, 1, 1, bnet::_impl::StdAllocator<char> > FixedString128;

class ReservedElementVector {
public:
    void Reserve(size_t count);
};

struct FixedStringVector {
    FixedString128* first;
    FixedString128* last;
    FixedString128* end;

    bool Inside(const FixedString128* p) const { return p < last && first <= p; }
    void Construct(FixedString128* p, FixedString128&& v) { ::new ((void*)p) FixedString128(static_cast<FixedString128&&>(v)); }

    void FUN_142636ab0(FixedString128&& v);
};

void FixedStringVector::FUN_142636ab0(FixedString128&& v)
{
    if (Inside(&v)) {
        size_t idx = &v - first;
        if (last == end)
            reinterpret_cast<ReservedElementVector*>(this)->Reserve(1);
        Construct(last, static_cast<FixedString128&&>(first[idx]));
        ++last;
    } else {
        if (last == end)
            reinterpret_cast<ReservedElementVector*>(this)->Reserve(1);
        Construct(last, static_cast<FixedString128&&>(v));
        ++last;
    }
}
}   // namespace f4m_142636ab0

// @f4 0x142636b80
namespace f4m_142636b80 {
struct _142636b80_Item {
    uint8_t data[0xa0];
};

extern "C" void __fastcall FUN_142636650(void* v, size_t n);


struct _142636b80_Vec {
    _142636b80_Item* first;
    _142636b80_Item* last;
    _142636b80_Item* end;

    // src: reasoned name
    void Reserve_142636b80(size_t n);
};


// Reserves capacity for at least n elements if below current capacity.
void _142636b80_Vec::Reserve_142636b80(size_t n) {
    if (static_cast<size_t>(end - first) < n) {
        if (n > 0x199999999999999ull) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142636650(this, n);
    }
}
}   // namespace f4m_142636b80

// @f4 0x142636be0
namespace f4m_142636be0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142636be0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142636be0

// @f4 0x142636c20
namespace f4m_142636c20 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142636c20(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142636c20

// @f4 0x142636c60
namespace f4m_142636c60 {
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

struct FixedString128
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[128];
};
}

typedef std::vector<bnet::FixedString128, bnet::_impl::StdAllocator<bnet::FixedString128> > StringVec;

struct DynArray_1426361d0 : StringVec
{
    void MigrateToDynamic(unsigned __int64 count);
    void FUN_142636dd0(size_t _Newsize);
};

extern void (*DAT_1465a34c0)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    DAT_1465a34c0(ptr);
}

struct FixedString128Slot
{
    std::vector<char, bnet::_impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[128];

    FixedString128Slot() : m_length(0) { m_buffer[0] = 0; m_dynamicBuffer.clear(); }
};

struct FixedStringVector8 : DynArray_1426361d0
{
    unsigned __int64 m_size;
    unsigned char m_buffer[1280];

    void FUN_142636c60(size_t _Newsize);
};

void FixedStringVector8::FUN_142636c60(size_t _Newsize)
{
    if (this->_Myfirst != this->_Mylast)
    {
        FUN_142636dd0(_Newsize);
        m_size = size();
        return;
    }
    if (_Newsize > m_size)
    {
        if (_Newsize > 8)
        {
            MigrateToDynamic(_Newsize);
            FUN_142636dd0(_Newsize);
            m_size = size();
            return;
        }
        for (size_t i = m_size; i < _Newsize; ++i)
            ::new ((void*)&((FixedString128Slot*)m_buffer)[i]) FixedString128Slot();
    }
    else
    {
        for (size_t i = _Newsize; i < m_size; ++i)
            ((FixedString128Slot*)m_buffer)[i].~FixedString128Slot();
    }
    m_size = _Newsize;
}
}   // namespace f4m_142636c60

// @f4 0x142636dd0
namespace f4m_142636dd0 {
struct NonscalarPtrIteratorTag {};

struct AllocWrap {
    char unused;
};

struct FixedVectorImpl {
    char* first;
    char* last;
    char* allocatedEnd;

    unsigned __int64 size() const { return (last - first) / 0xa0; }
};

extern "C" {
void FUN_142599270(FixedVectorImpl* self);
void FUN_142599c20(FixedVectorImpl* self);
char* FUN_142635190(char* first, char* last, char* dest, NonscalarPtrIteratorTag tag);
void FUN_142597e80(FixedVectorImpl* self, char* first, char* last);
void FUN_142636760(FixedVectorImpl* self, unsigned __int64 extra);
void FUN_142635410(char* dest, unsigned __int64 count, AllocWrap* alloc, char* value, NonscalarPtrIteratorTag tag);
}

static inline void UninitDefFillN(char* first, unsigned __int64 count, char* val, AllocWrap& alloc)
{
    NonscalarPtrIteratorTag tag;
    FUN_142635410(first, count, &alloc, val, tag);
}

// src: reasoned (std::vector resize with 0xa0-byte element stride and _Tidy FUN_142599270 on unwind)
void FUN_142636dd0(FixedVectorImpl* self, unsigned __int64 newSize)
{
    unsigned __int64 curSize = self->size();

    if (newSize < curSize) {
        char* newLast = self->first + 0xa0 * newSize;
        if (newLast == self->first) {
            FUN_142599c20(self);
        } else if (newLast != self->last) {
            NonscalarPtrIteratorTag tag;
            char* result = FUN_142635190(self->last, self->last, newLast, tag);
            FUN_142597e80(self, result, self->last);
            self->last = result;
        }
    } else if (curSize < newSize) {
        FUN_142636760(self, newSize - curSize);
        AllocWrap alloc;
        try {
            UninitDefFillN(self->last, newSize - self->size(), nullptr, alloc);
        } catch (...) {
            FUN_142599270(self);
            throw;
        }
        self->last = self->last + 0xa0 * (newSize - self->size());
    }
}
}   // namespace f4m_142636dd0

// @f4 0x142636f60
namespace f4m_142636f60 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142636ff0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142636f60(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142636ff0);
}
}   // namespace f4m_142636f60

// @f4 0x142636fa0
namespace f4m_142636fa0 {
extern void (*DAT_1465a34c0)(void* memory);   // free routine

class Base_FUN_142637fb0
{
public:
    ~Base_FUN_142637fb0();
    char* m_first;      // 0x00
    char* m_last;       // 0x08
};

class Holder_142636fa0 : public Base_FUN_142637fb0
{
public:
    ~Holder_142636fa0() {}
};

class Node_142636fa0 : public Holder_142636fa0
{
public:
    ~Node_142636fa0();
    void FUN_142637c00();
    void FUN_142638070();
    static void operator delete(void* p) { DAT_1465a34c0(p); }

    char pad10[8];
    void* m_extra;      // 0x18
};

Node_142636fa0::~Node_142636fa0()
{
    if (m_first == m_last)
        FUN_142637c00();
    else
        FUN_142638070();
    m_extra = 0;
}

void FUN_142636fa0(Node_142636fa0* p)
{
    if (p)
    {
        p->~Node_142636fa0();
        Node_142636fa0::operator delete(p);
    }
}
}   // namespace f4m_142636fa0

// @f4 0x142636ff0
namespace f4m_142636ff0 {
// Deletes a std::vector-based bnet container: empties the vector, clears the count, destroys it, then frees the block.
extern void (*DAT_1465a34c0)(void* p); // bnet free function

void FUN_142637fb0(void* v); // std::vector::~vector

struct Vector_142636ff0
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void FUN_142638070(); // std::vector::clear
    ~Vector_142636ff0() { FUN_142637fb0(this); }
};

struct Obj_142636ff0
{
    Vector_142636ff0 items;
    unsigned __int64 count;
    ~Obj_142636ff0();
};

void FUN_142637c00(Obj_142636ff0* self);

inline Obj_142636ff0::~Obj_142636ff0()
{
    if (items.empty())
        FUN_142637c00(this);
    else
        items.FUN_142638070();
    count = 0;
}

void FUN_142636ff0(Obj_142636ff0* p)
{
    if (p)
    {
        p->~Obj_142636ff0();
        DAT_1465a34c0(p);
    }
}
}   // namespace f4m_142636ff0
