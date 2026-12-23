// src/f4staging/f4blk_142620000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <vector>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <type_traits>
#include <utility>
#include <memory>
#include <stdexcept>

// @f4 0x142626420
namespace f4m_142626420 {
extern void (*DAT_1465a34c0)(void*);

struct ResourceSlot_142626420
{
    void* handle;      
    uint64_t unk08;    
    uint64_t unk10;    
    uint8_t unk18[0x50]; 
};

struct ResourceTable_142626420
{
    uint8_t unk00[0x18];          
    uint64_t count;               
    ResourceSlot_142626420 slots[1]; 
};

void FUN_142626420(ResourceTable_142626420* table)
{
    for (uint64_t i = 0; i < table->count; ++i)
    {
        ResourceSlot_142626420* slot = &table->slots[i];
        if (slot->handle != 0)
        {
            DAT_1465a34c0(slot->handle);
            slot->handle = 0;
            slot->unk08 = 0;
            slot->unk10 = 0;
        }
    }
}
}   // namespace f4m_142626420

// @f4 0x142626480
namespace f4m_142626480 {
struct _142626480_Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall FUN_142626b60(_142626480_Holder* self, size_t n);
extern "C" void __fastcall FUN_142626cf0(_142626480_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _142626480_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142626b60(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                FUN_142626cf0(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                FUN_142626cf0(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace f4m_142626480

// @f4 0x142626570
namespace f4m_142626570 {
struct BufferedEntry
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;
    size_t length;
    uint8_t inlineBuffer[64];
    uint32_t tag;
};

struct EntryCollection
{
    BufferedEntry* begin;
    BufferedEntry* end;
    BufferedEntry* capacityEnd;
    size_t pendingCount;
 
    BufferedEntry* Pending()
    {
        return reinterpret_cast<BufferedEntry*>(this + 1);
    }
};

extern void (*DAT_1465a34c0)(void* buffer);
void FUN_142626bf0(EntryCollection* collection, size_t capacity);
void FUN_142627560(EntryCollection* collection, BufferedEntry* entry);

void FUN_142626570(EntryCollection* collection, size_t desiredCapacity)
{
    if (static_cast<size_t>(collection->capacityEnd - collection->begin) < desiredCapacity)
    {
        if (desiredCapacity > size_t(-1) / sizeof(BufferedEntry))
        {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142626bf0(collection, desiredCapacity);
    }

    for (size_t index = 0; index < collection->pendingCount; ++index)
    {
        FUN_142627560(collection, &collection->Pending()[index]);
    }

    for (size_t index = 0; index < collection->pendingCount; ++index)
    {
        BufferedEntry& entry = collection->Pending()[index];
        if (entry.begin)
        {
            DAT_1465a34c0(entry.begin);
            entry.begin = 0;
            entry.end = 0;
            entry.capacityEnd = 0;
        }
    }
}
}   // namespace f4m_142626570

// @f4 0x142626660
namespace f4m_142626660 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_142626660();
};

void* DataContainer::FUN_142626660()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_142626660

// @f4 0x142626680
namespace f4m_142626680 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_142626680(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_142626680

// @f4 0x1426266a0
namespace f4m_1426266a0 {
void *FUN_1426266a0(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<void *const *>(bytes + 0x215f0);
}
}   // namespace f4m_1426266a0

// @f4 0x1426266b0
namespace f4m_1426266b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* FUN_1426266b0(UnkObject* self) {
    return &self->unk28;
}
}   // namespace f4m_1426266b0

// @f4 0x1426266c0
namespace f4m_1426266c0 {
// Answers the block's secondary link.
void* FUN_1426266c0(void** block)
{
    return block[1];
}
}   // namespace f4m_1426266c0

// @f4 0x1426266d0
namespace f4m_1426266d0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_1426266d0(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426266d0

// @f4 0x1426266e0
namespace f4m_1426266e0 {
// Returns its argument unchanged.
void* FUN_1426266e0(void* object)
{
    return object;
}
}   // namespace f4m_1426266e0

// @f4 0x1426266f0
namespace f4m_1426266f0 {
void* FUN_1426266f0(void* value)
{
    return value;
}
}   // namespace f4m_1426266f0

// @f4 0x142626700
namespace f4m_142626700 {
void* FUN_142626700(void* value)
{
    return value;
}
}   // namespace f4m_142626700

// @f4 0x142626710
namespace f4m_142626710 {
void* FUN_142626710(void* value)
{
    return value;
}
}   // namespace f4m_142626710

// @f4 0x142626720
namespace f4m_142626720 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142626720(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142626720

// @f4 0x142626730
namespace f4m_142626730 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_142626730(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_142626730

// @f4 0x142626740
namespace f4m_142626740 {
// Always true (a trivial override).
bool FUN_142626740()
{
    return true;
}
}   // namespace f4m_142626740

// @f4 0x142626750
namespace f4m_142626750 {
// Always true (a trivial override).
bool FUN_142626750()
{
    return true;
}
}   // namespace f4m_142626750

// @f4 0x142626760
namespace f4m_142626760 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142626760(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142626760

// @f4 0x142626770
namespace f4m_142626770 {
class TESForm {
public:
    bool FUN_142626770();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142626770()
{
    return vtable != unk08;
}
}   // namespace f4m_142626770

// @f4 0x142626780
namespace f4m_142626780 {
class TESForm {
public:
    bool FUN_142626780();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142626780()
{
    return vtable != unk08;
}
}   // namespace f4m_142626780

// @f4 0x142626790
namespace f4m_142626790 {
void FUN_14260caf0(void* apArg1);

void FUN_142626790(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_142626790

// @f4 0x1426267c0
namespace f4m_1426267c0 {
struct Object_1426267c0
{
    uint8_t unk00[0x60];
    uint32_t value; // 0x60
};

// Sets the 32-bit field at offset 0x60.
void FUN_1426267c0(Object_1426267c0* object, uint32_t value)
{
    object->value = value;
}
}   // namespace f4m_1426267c0

// @f4 0x1426267d0
namespace f4m_1426267d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_1426267d0(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_1426267d0

// @f4 0x1426267e0
namespace f4m_1426267e0 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_1426250d0(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_1426267e0(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_1426250d0(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_1426267e0

// @f4 0x142626820
namespace f4m_142626820 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142626820(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142626820

// @f4 0x142626980
namespace f4m_142626980 {
void FUN_142626980(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142626980

// @f4 0x142626990
namespace f4m_142626990 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_142626990(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_142626990

// @f4 0x1426269a0
namespace f4m_1426269a0 {
uintptr_t FUN_1426269a0(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace f4m_1426269a0

// @f4 0x1426269b0
namespace f4m_1426269b0 {
uintptr_t FUN_1426269b0(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace f4m_1426269b0

// @f4 0x1426269c0
namespace f4m_1426269c0 {
struct FUN_1426269c0_Entry
{
    uint8_t data[0x68];
};

// Reasoned: the entry at an index of the inline array at 0x20.
struct FUN_1426269c0_Table
{
    FUN_1426269c0_Entry* FUN_1426269c0(uint64_t index);

    uint8_t      unk00[0x20];
    FUN_1426269c0_Entry entries[1]; // 0x20
};

FUN_1426269c0_Entry* FUN_1426269c0_Table::FUN_1426269c0(uint64_t index)
{
    return &entries[index];
}
}   // namespace f4m_1426269c0

// @f4 0x1426269d0
namespace f4m_1426269d0 {
// Does nothing (an empty override or callback).
void FUN_1426269d0()
{
}
}   // namespace f4m_1426269d0

// @f4 0x1426269e0
namespace f4m_1426269e0 {
extern "C" void (__fastcall* DAT_1465a34c0)(void* p);

struct _1426269e0_Item {
    void* a;
    void* b;
    void* c;
    uint8_t tail[0x50];
};

// src: reasoned name
void __fastcall DestroyRange_1426269e0(_1426269e0_Item* unused, _1426269e0_Item* first, _1426269e0_Item* last) {
    for (_1426269e0_Item* it = first; it != last; ++it) {
        if (it && it->a) {
            DAT_1465a34c0(it->a);
            it->a = 0;
            it->b = 0;
            it->c = 0;
        }
    }
}
}   // namespace f4m_1426269e0

// @f4 0x142626aa0
namespace f4m_142626aa0 {
size_t FUN_142626aa0(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 104);
    const size_t maxSize = 0x276276276276276ULL;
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
}   // namespace f4m_142626aa0

// @f4 0x142626b00
namespace f4m_142626b00 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_142626b00(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_142626b00

// @f4 0x142626b20
namespace f4m_142626b20 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_142626b20(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_142626b20

// @f4 0x142626b40
namespace f4m_142626b40 {
// Does nothing (an empty override or callback).
void FUN_142626b40()
{
}
}   // namespace f4m_142626b40

// @f4 0x142626b50
namespace f4m_142626b50 {
// Does nothing (an empty override or callback).
void FUN_142626b50()
{
}
}   // namespace f4m_142626b50

// @f4 0x142626b60
namespace f4m_142626b60 {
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
void** FUN_1426254b0(void** first, void** last, void** dest, PointerAllocator& allocator, void** valueType,
                     MoveIteratorTag category);

struct PointerVector
{
    void** first;
    void** last;
    void** end;

    void FUN_142626b60(size_t newCapacity);
};

void PointerVector::FUN_142626b60(size_t newCapacity)
{
    PointerAllocator allocator;
    void** newBlock = allocator.allocate(newCapacity);
    try
    {
        FUN_1426254b0(first, last, newBlock, allocator, (void**)0, PointerCategory(first, newBlock));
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
}   // namespace f4m_142626b60

// @f4 0x142626bf0
namespace f4m_142626bf0 {
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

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

    ~FixedString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }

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

namespace bnet {
template<class T> struct Count {
    T value;
    unsigned int count;
    Count(Count&& source) : value(std::move(source.value)), count(source.count) {}
};
}
typedef bnet::Count<NameString> Element;
static_assert(sizeof(Element) == 104, "counted name stride");
struct StringAllocator {};
struct MoveTag {};
Element* FUN_142625510(Element* first, Element* last,
    Element* destination, StringAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    StringAllocator alloc;
    MoveTag tag;
    return FUN_142625510(begin,end,out,alloc,nullptr,tag);
}
struct Vector_142626bf0 {
    Element* first;
    Element* last;
    Element* limit;
    void FUN_142626bf0(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_142626bf0::FUN_142626bf0(size_t count) {
    Element* replacement = static_cast<Element*>(DAT_1465a34b8(count * sizeof(Element)));
    try {
        MoveRange(first,last,replacement);
    } catch (...) {
        DAT_1465a34c0(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        DAT_1465a34c0(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace f4m_142626bf0

// @f4 0x142626cf0
namespace f4m_142626cf0 {
namespace std {
__declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*);
}

struct FUN_142626cf0_Vector {
    void** first;
    void** last;
    void** end;

    size_t size() const { return last - first; }
    size_t capacity() const { return end - first; }
    size_t max_size() const { return 0x1fffffffffffffff; }
    size_t unused() const { return end - last; }
    size_t grow_to(size_t count) const
    {
        size_t cap = capacity();
        cap = max_size() - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < count) {
            cap = count;
        }
        return cap;
    }
};

void FUN_142626b60(FUN_142626cf0_Vector* vector, size_t capacity);

// vector::_Reserve: ensures room for count more elements, growing by half at least.
void FUN_142626cf0(FUN_142626cf0_Vector* vector, size_t count)
{
    if (vector->unused() < count) {
        if (vector->max_size() - vector->size() < count) {
            std::_Xlength_error("vector<T> too long");
        } else {
            FUN_142626b60(vector, vector->grow_to(vector->size() + count));
        }
    }
}
}   // namespace f4m_142626cf0

// @f4 0x142626d80
namespace f4m_142626d80 {
// std::vector<bnet::Count<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>>,bnet::_impl::StdAllocator<bnet::Count<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>>>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector {
    // bnet::Count<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>>,bnet::_impl::StdAllocator<bnet::Count<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>>>: 104 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[104];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t FUN_142626aa0(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void FUN_142626bf0(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        FUN_142626bf0(FUN_142626aa0(size() + count));
    }
}
}   // namespace f4m_142626d80

// @f4 0x142626e20
namespace f4m_142626e20 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142626e20(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142626e20

// @f4 0x142626e50
namespace f4m_142626e50 {
extern "C" void* DAT_1465a34c0;

struct Element_142626e50 {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[0x50];
};

struct Container_142626e50 {
    Element_142626e50* begin;
    Element_142626e50* end;
    Element_142626e50* capacity;
};

extern "C" void FUN_142626e50(Container_142626e50* self)
{
    Element_142626e50* begin = self->begin;
    if (begin != nullptr) {
        Element_142626e50* end = self->end;
        while (begin != end) {
            if (begin != nullptr) {
                void* p = begin->ptr;
                if (p != nullptr) {
                    typedef void (*FreeFunc)(void*);
                    FreeFunc freeFunc = reinterpret_cast<FreeFunc>(DAT_1465a34c0);
                    freeFunc(p);
                    begin->ptr = nullptr;
                    begin->unk08 = 0;
                    begin->unk10 = 0;
                }
            }
            begin = reinterpret_cast<Element_142626e50*>(reinterpret_cast<uint8_t*>(begin) + 0x68);
        }
        typedef void (*FreeFunc)(void*);
        FreeFunc freeFunc = reinterpret_cast<FreeFunc>(DAT_1465a34c0);
        freeFunc(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace f4m_142626e50

// @f4 0x142626f10
namespace f4m_142626f10 {
// FUN_142626f10: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_142626f10()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142626f10

// @f4 0x142626f30
namespace f4m_142626f30 {
// FUN_142626f30: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_142626f30()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142626f30

// @f4 0x142626f90
namespace f4m_142626f90 {
void FUN_142594c00(void* apThis);

void* FUN_142626f90(void* apThis)
{
	FUN_142594c00(apThis);
	return apThis;
}
}   // namespace f4m_142626f90
