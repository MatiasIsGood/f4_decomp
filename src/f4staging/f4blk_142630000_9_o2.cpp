// src/f4staging/f4blk_142630000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <new>

// @f4 0x142639050
namespace f4m_142639050 {
extern "C" void FUN_142638a70(void* self);

struct Container_142639050 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t count;
};

extern "C" void FUN_142639050(Container_142639050* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x20;
        do {
            FUN_142638a70(p);
            ++i;
            p += 0x200;
        } while (i < self->count);
    }
}
}   // namespace f4m_142639050

// @f4 0x1426390a0
namespace f4m_1426390a0 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_1426390a0();
};

void* DataContainer::FUN_1426390a0()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_1426390a0

// @f4 0x1426390c0
namespace f4m_1426390c0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_1426390c0(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_1426390c0

// @f4 0x1426390e0
namespace f4m_1426390e0 {
struct Value_1426390e0;

struct Object_1426390e0
{
    Value_1426390e0* FUN_1426390e0() const;

    uint8_t          unk00000[0x215F0];
    Value_1426390e0* value; // 0x215F0
};

// Returns the value at 0x215F0.
Value_1426390e0* Object_1426390e0::FUN_1426390e0() const
{
    return value;
}
}   // namespace f4m_1426390e0

// @f4 0x1426390f0
namespace f4m_1426390f0 {
struct StorageView
{
    const void* owner;
    void* data;

    void* FUN_1426390f0() const;
};

void* StorageView::FUN_1426390f0() const
{
    return data;
}
}   // namespace f4m_1426390f0

// @f4 0x142639100
namespace f4m_142639100 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_142639100(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142639100

// @f4 0x142639230
namespace f4m_142639230 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142639230(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142639230

// @f4 0x142639240
namespace f4m_142639240 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_142639240(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_142639240

// @f4 0x142639250
namespace f4m_142639250 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142639250(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142639250

// @f4 0x142639260
namespace f4m_142639260 {
class TESForm {
public:
    bool FUN_142639260();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142639260()
{
    return vtable != unk08;
}
}   // namespace f4m_142639260

// @f4 0x142639270
namespace f4m_142639270 {
void FUN_14260caf0(void* apArg1);

void FUN_142639270(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_142639270

// @f4 0x1426392a0
namespace f4m_1426392a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_1426392a0(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_1426392a0

// @f4 0x1426392b0
namespace f4m_1426392b0 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_1426383a0(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_1426392b0(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_1426383a0(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_1426392b0

// @f4 0x1426392f0
namespace f4m_1426392f0 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_1426392f0(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_1426392f0

// @f4 0x142639450
namespace f4m_142639450 {
void FUN_142639450(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142639450

// @f4 0x142639460
namespace f4m_142639460 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_142639460(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_142639460

// @f4 0x142639470
namespace f4m_142639470 {
struct FUN_142639470_Entry
{
    uint8_t data[0x200];
};

// Reasoned: the entry at an index of the inline array at 0x20.
struct FUN_142639470_Table
{
    FUN_142639470_Entry* FUN_142639470(uint64_t index);

    uint8_t      unk00[0x20];
    FUN_142639470_Entry entries[1]; // 0x20
};

FUN_142639470_Entry* FUN_142639470_Table::FUN_142639470(uint64_t index)
{
    return &entries[index];
}
}   // namespace f4m_142639470

// @f4 0x142639480
namespace f4m_142639480 {
struct Element_142691c20 {
    char data[0x200];
};
void FUN_142638a70(Element_142691c20* element);

// Destroys the element (when there is one).
inline void Destroy_142691c20(Element_142691c20* element)
{
    if (element) {
        FUN_142638a70(element);
    }
}

// Destroys the elements of [first, last).
void FUN_142639480(void* allocator, Element_142691c20* first, Element_142691c20* last)
{
    for (; first != last; ++first) {
        Destroy_142691c20(first);
    }
}
}   // namespace f4m_142639480

// @f4 0x1426394d0
namespace f4m_1426394d0 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_1426394d0 {
    uint64_t raw[0x200 / 8];
};

struct Vec_1426394d0 {
    Elem_1426394d0* first;
    Elem_1426394d0* last;
    Elem_1426394d0* end;

    void FUN_1426394d0();
};

void FUN_142638a70(Elem_1426394d0* p);

// src: reasoned name (destroy and free element range)
void Vec_1426394d0::FUN_1426394d0() {
    Elem_1426394d0* p = first;
    if (p) {
        for (Elem_1426394d0* q = last; p != q; ++p) {
            if (p) {
                FUN_142638a70(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_1426394d0

// @f4 0x142639540
namespace f4m_142639540 {
struct Block_142639540
{
    char data[0x200];
};

struct BlockRange_1426395c0
{
    void* begin;                // 0x00
    void* end;                  // 0x08
    char pad10[8];
    size_t count;               // 0x18
    Block_142639540 blocks[1];  // 0x20
};

void FUN_142638a70(Block_142639540* block);
void FUN_1426395c0(BlockRange_1426395c0* range);

void FUN_142639540(BlockRange_1426395c0* range)
{
    if (range->begin == range->end)
    {
        for (size_t i = 0; i < range->count; ++i)
            FUN_142638a70(&range->blocks[i]);
    }
    else
    {
        FUN_1426395c0(range);
    }
    range->count = 0;
}
}   // namespace f4m_142639540

// @f4 0x1426395c0
namespace f4m_1426395c0 {
struct BlockRange_1426395c0 {
    uint8_t* begin;  
    uint8_t* end;    
};

void FUN_142638a70(void* block);

void FUN_1426395c0(BlockRange_1426395c0* range)
{
    uint8_t* end = range->end;
    uint8_t* cursor = range->begin;
    if (cursor != end) {
        do {
            if (cursor != 0)
                FUN_142638a70(cursor);
            cursor += 0x200;
        } while (cursor != end);
        range->end = range->begin;
    } else {
        range->end = cursor;
    }
}
}   // namespace f4m_1426395c0

// @f4 0x142639690
namespace f4m_142639690 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142639690(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142639690

// @f4 0x1426396d0
namespace f4m_1426396d0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426396d0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426396d0

// @f4 0x1426397a0
namespace f4m_1426397a0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142639830(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426397a0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142639830);
}
}   // namespace f4m_1426397a0

// @f4 0x1426397e0
namespace f4m_1426397e0 {
// Deletes a std::vector-based bnet container: empties the vector, clears the count, destroys it, then frees the block.
extern void (*DAT_1465a34c0)(void* p); // bnet free function

void FUN_1425991b0(void* v); // std::vector::~vector

struct Vector_1426397e0
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void FUN_142599a70(); // std::vector::clear
    ~Vector_1426397e0() { FUN_1425991b0(this); }
};

struct Obj_1426397e0
{
    Vector_1426397e0 items;
    unsigned __int64 count;
    ~Obj_1426397e0();
};

void FUN_142595c20(Obj_1426397e0* self);

inline Obj_1426397e0::~Obj_1426397e0()
{
    if (items.empty())
        FUN_142595c20(this);
    else
        items.FUN_142599a70();
    count = 0;
}

void FUN_1426397e0(Obj_1426397e0* p)
{
    if (p)
    {
        p->~Obj_1426397e0();
        DAT_1465a34c0(p);
    }
}
}   // namespace f4m_1426397e0

// @f4 0x142639830
namespace f4m_142639830 {
// Deletes a std::vector-based bnet container: empties the vector, clears the count, destroys it, then frees the block.
extern void (*DAT_1465a34c0)(void* p); // bnet free function

void FUN_1425991b0(void* v); // std::vector::~vector

struct Vector_1426397e0
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void FUN_142599a70(); // std::vector::clear
    ~Vector_1426397e0() { FUN_1425991b0(this); }
};

struct Obj_1426397e0
{
    Vector_1426397e0 items;
    unsigned __int64 count;
    ~Obj_1426397e0();
};

void FUN_142595c20(Obj_1426397e0* self);

inline Obj_1426397e0::~Obj_1426397e0()
{
    if (items.empty())
        FUN_142595c20(this);
    else
        items.FUN_142599a70();
    count = 0;
}

void FUN_142639830(Obj_1426397e0* p)
{
    if (p)
    {
        p->~Obj_1426397e0();
        DAT_1465a34c0(p);
    }
}
}   // namespace f4m_142639830

// @f4 0x142639880
namespace f4m_142639880 {
extern void* (*DAT_1465a34b8)(size_t size);
struct Block_142692c40 {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x1568];
};

// Clears the block's first four pointers.
inline Block_142692c40* InitBlock_142692c40(Block_142692c40* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x320-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block_142692c40* FUN_142639880()
{
    void* memory = DAT_1465a34b8(0x320);
    return memory ? InitBlock_142692c40(static_cast<Block_142692c40*>(memory)) : 0;
}
}   // namespace f4m_142639880

// @f4 0x1426398c0
namespace f4m_1426398c0 {
struct Base_FUN_14262bc20
{
    Base_FUN_14262bc20();
};

struct Obj_1426398c0 : Base_FUN_14262bc20
{
};

Obj_1426398c0* FUN_1426398c0(void* p, void* unused)
{
    return new (p) Obj_1426398c0;
}
}   // namespace f4m_1426398c0

// @f4 0x142639900
namespace f4m_142639900 {
typedef void (*Callback)(void*);

struct Guard
{
    Callback first;
    Callback second;
    Guard() : first(NULL), second(NULL) {}

    ~Guard()
    {
        if (second != NULL)
            second(NULL);
    }
};

struct Object
{
    uint8_t unknown000[0x10];
    uint8_t flag010;
    uint8_t unknown011[0x7];
    Callback unknown018;
    Callback unknown020;
};

struct Entry
{
    Callback unknown000;
    Callback unknown008;
};

void FUN_142639900(Object* object, Entry* entry)
{
    object->flag010 = 1;
    Callback newFirst = entry->unknown000;
    Callback newSecond = entry->unknown008;
    entry->unknown000 = NULL;
    entry->unknown008 = NULL;
    Guard guard;
    Callback oldSecond = object->unknown020;
    object->unknown020 = newSecond;
    guard.second = oldSecond;
    Callback oldFirst = object->unknown018;
    object->unknown018 = newFirst;
    guard.first = oldFirst;
    if (guard.second != NULL)
        guard.second(guard.first);
}
}   // namespace f4m_142639900

// @f4 0x1426399d0
namespace f4m_1426399d0 {
namespace bnet {

class BaseTarget_1426399d0 {};
class DerivedSource_1426399d0 : public BaseTarget_1426399d0 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426399d0> FUN_1426399d0(
    bnet::UniquePtr<bnet::DerivedSource_1426399d0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426399d0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426399d0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426399d0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426399d0>(static_cast<bnet::BaseTarget_1426399d0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426399d0

// @f4 0x142639a00
namespace f4m_142639a00 {
struct Request142639a00;
// The completion callback.
void FUN_1425fbb30(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1426399d0(Request142639a00* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142639a00 {
    Request142639a00* FUN_142639a00(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fbb30 as its callback.
Request142639a00* Request142639a00::FUN_142639a00(void* name, void* unused, void* context)
{
    FUN_1426399d0(this, name, FUN_1425fbb30, context, 0);
    return this;
}
}   // namespace f4m_142639a00

// @f4 0x142639c60
namespace f4m_142639c60 {
// src: placeholder name FUN_142639c60 (no PDB entry for this address)
// Construct one element in place (placement new, so the slot is null-tested).
void FUN_14262bc20(void *dst, void *src);

struct Element {
	Element(Element &other) { FUN_14262bc20(this, &other); }
};

void FUN_142639c60(void *allocator, void *unused, Element *ptr, Element *value)
{
	::new (static_cast<void *>(ptr)) Element(*value);
}
}   // namespace f4m_142639c60
