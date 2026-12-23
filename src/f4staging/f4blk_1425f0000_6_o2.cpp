// src/f4staging/f4blk_1425f0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdexcept>
#include <intrin.h>
#include <windows.h>
#include <vector>
#include <memory>

// @f4 0x1425f6050
namespace f4m_1425f6050 {
// A vector of pointers whose storage comes from an allocation hook held in a global function pointer.
typedef void* (*AllocateHook_1425f6050)(unsigned long long a_size);
extern AllocateHook_1425f6050 DAT_1465a34b8;

struct PointerVector_1425f6050
{
	void** m_first;
	void** m_last;
	void** m_end;

	bool FUN_1425f6050(unsigned long long a_capacity);
};

// Buys fresh storage for a_capacity pointers (the vector starts empty); false when the capacity is zero.
bool PointerVector_1425f6050::FUN_1425f6050(unsigned long long a_capacity)
{
	m_first = 0;
	m_last = 0;
	m_end = 0;
	if (a_capacity == 0)
		return false;
	if (a_capacity > 0x1fffffffffffffffULL)
		std::_Xlength_error("vector<T> too long");
	m_first = static_cast<void**>(DAT_1465a34b8(a_capacity * sizeof(void*)));
	m_last = m_first;
	m_end = m_first + a_capacity;
	return true;
}
}   // namespace f4m_1425f6050

// @f4 0x1425f60f0
namespace f4m_1425f60f0 {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
    long weakCount;
};

struct RefHolder
{
    uint8_t unknown000[8];
    RefCounted* object;
};

void FUN_1425f60f0(RefHolder* holder)
{
    RefCounted* object = holder->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            object->unknown000();
            if (_InterlockedDecrement(&object->weakCount) == 0)
                object->unknown008();
        }
    }
}
}   // namespace f4m_1425f60f0

// @f4 0x1425f6130
namespace f4m_1425f6130 {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
    long weakCount;
};

struct RefHolder
{
    uint8_t unknown000[8];
    RefCounted* object;
};

void FUN_1425f6130(RefHolder* holder)
{
    RefCounted* object = holder->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            object->unknown000();
            if (_InterlockedDecrement(&object->weakCount) == 0)
                object->unknown008();
        }
    }
}
}   // namespace f4m_1425f6130

// @f4 0x1425f6190
namespace f4m_1425f6190 {
// An object destroyed through virtual 0x10.
class FUN_1425f6190_Object
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Destroy(int32_t flags); // 0x10
};

// Reasoned: destroys the object (flag 1), if there is one.
void FUN_1425f6190(FUN_1425f6190_Object* object)
{
    if (object)
        object->Destroy(1);
}
}   // namespace f4m_1425f6190

// @f4 0x1425f61b0
namespace f4m_1425f61b0 {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(bool flag);
};

extern void (*DAT_1465a34c0)(Object* object);

void FUN_1425f61b0(Object* object)
{
    if (object)
        object->unknown010(false);
    DAT_1465a34c0(object);
}
}   // namespace f4m_1425f61b0

// @f4 0x1425f61e0
namespace f4m_1425f61e0 {
// FUN_1425f61e0: virtual function slot 1 of
// ?$_Ref_count_del_alloc@PEAUHINSTANCE__@@U?$MemoryDeleter@PEAUHINSTANCE__@@@_impl@bnet@@V?$StdAllocator@X@34@@std
// src: RTTI (owner symbol).  Destroys the held object when the control block is non-null,
// then frees the control block through the global deallocator.

struct RefCountDelVTable {
    void* reserved0;
    void* reserved1;
    void (*destroy)(void* object, int flags);
};

struct RefCountDelBlock {
    RefCountDelVTable* vtable;
};

extern "C" void (*DAT_1465a34c0)(void* block);

void FUN_1425f61e0(RefCountDelBlock* self) {
    if (self) {
        self->vtable->destroy(self, 0);
    }
    DAT_1465a34c0(self);
}
}   // namespace f4m_1425f61e0

// @f4 0x1425f6210
namespace f4m_1425f6210 {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(bool flag);
};

extern void (*DAT_1465a34c0)(Object* object);

void FUN_1425f6210(Object* object)
{
    if (object)
        object->unknown010(false);
    DAT_1465a34c0(object);
}
}   // namespace f4m_1425f6210

// @f4 0x1425f6240
namespace f4m_1425f6240 {
void FreeDefaultAlignedAllocation(void* a_memory);

// An object owning an aligned allocation at +0x10.
struct AlignedOwner_1425f6240
{
	void* unk00;
	void* unk08;
	void* m_memory;  // 10

	void FUN_1425f6240();
};

// Frees the allocation.
void AlignedOwner_1425f6240::FUN_1425f6240()
{
	FreeDefaultAlignedAllocation(m_memory);
}
}   // namespace f4m_1425f6240

// @f4 0x1425f6250
namespace f4m_1425f6250 {
struct FUN_1425f6250_Base
{
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void* DAT_1465a34c0;

extern "C" void FUN_1425f6250(FUN_1425f6250_Base* rcx)
{
    void* unk10_val = rcx->unk10;

    if (unk10_val != nullptr)
    {
        void* target_func_ptr = DAT_1465a34c0;
        ((void (*)(void*))target_func_ptr)(unk10_val);
    }
}
}   // namespace f4m_1425f6250

// @f4 0x1425f6270
namespace f4m_1425f6270 {
struct FUN_1425f6250_Base
{
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void* DAT_1465a34c0;

extern "C" void FUN_1425f6270(FUN_1425f6250_Base* rcx)
{
    void* unk10_val = rcx->unk10;

    if (unk10_val != nullptr)
    {
        void* target_func_ptr = DAT_1465a34c0;
        ((void (*)(void*))target_func_ptr)(unk10_val);
    }
}
}   // namespace f4m_1425f6270

// @f4 0x1425f6290
namespace f4m_1425f6290 {
struct ModuleData
{
    HMODULE module;
};

struct Object
{
    uint8_t unknown000[0x10];
    ModuleData* library;
};

extern void (*DAT_1465a34c0)(ModuleData*);

void FUN_1425f6290(Object* object)
{
    ModuleData* library = object->library;
    if (library != NULL)
    {
        FreeLibrary(library->module);
        DAT_1465a34c0(library);
    }
}
}   // namespace f4m_1425f6290

// @f4 0x1425f62c0
namespace f4m_1425f62c0 {
struct CallbackEntry
{
    void *context;
    void (*handler)(void *);
};

// src: reasoned name - invokes and then clears each stored callback in a range of entries
void FUN_1425f62c0(void *owner, CallbackEntry *first, CallbackEntry *last)
{
    if (first == last)
        return;

    for (CallbackEntry *entry = first; entry != last; ++entry) {
        if (entry != 0) {
            if (entry->handler != 0) {
                void *context = entry->context;
                entry->handler(context);
            }
            entry->context = 0;
        }
    }
}
}   // namespace f4m_1425f62c0

// @f4 0x1425f6390
namespace f4m_1425f6390 {
extern "C" void* DAT_1438b64a0;
extern "C" bool (__fastcall* DAT_142c17ea0)(const void*, const void*);

extern "C" void* FUN_1425f6390(void* self, const void* typeInfo)
{
    if (DAT_142c17ea0(typeInfo, &DAT_1438b64a0)) {
        return reinterpret_cast<uint8_t*>(self) + 0x18;
    }
    return nullptr;
}
}   // namespace f4m_1425f6390

// @f4 0x1425f63d0
namespace f4m_1425f63d0 {
extern "C" void* DAT_1438b6450;
extern "C" bool (__fastcall* DAT_142c17ea0)(void* self, const void* other);

extern "C" void* FUN_1425f63d0(void* self, void* typeInfo)
{
    if ((*DAT_142c17ea0)(typeInfo, &DAT_1438b6450)) {
        return reinterpret_cast<uint8_t*>(self) + 0x18;
    }
    return nullptr;
}
}   // namespace f4m_1425f63d0

// @f4 0x1425f6410
namespace f4m_1425f6410 {
struct Object
{
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

extern unsigned char DAT_1438b6410[];
extern bool (*DAT_142c17ea0)(const void*, const void*);

void* FUN_1425f6410(Object* object, const void* type)
{
    if (DAT_142c17ea0(type, DAT_1438b6410))
        return &object->unknown018;
    return nullptr;
}
}   // namespace f4m_1425f6410

// @f4 0x1425f6450
namespace f4m_1425f6450 {
// Returns zero.
int FUN_1425f6450() { return 0; }
}   // namespace f4m_1425f6450

// @f4 0x1425f6460
namespace f4m_1425f6460 {
struct Record_1425f6460
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1425f6460(const Record_1425f6460* record)
{
    return record->unk08;
}
}   // namespace f4m_1425f6460

// @f4 0x1425f6470
namespace f4m_1425f6470 {
void* FUN_1425f6470(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_1425f6470

// @f4 0x1425f6480
namespace f4m_1425f6480 {
// Returns its second argument unchanged.
void* FUN_1425f6480(void* object, void* value)
{
    return value;
}
}   // namespace f4m_1425f6480

// @f4 0x1425f6490
namespace f4m_1425f6490 {
void* FUN_1425f6490(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_1425f6490

// @f4 0x1425f64a0
namespace f4m_1425f64a0 {
struct PointerVector {
    __forceinline size_t capacity() const {
        return end - first;
    }
    __forceinline size_t max_size() const {
        return 0x1fffffffffffffffULL;
    }
    size_t FUN_1425f64a0(size_t count) const;

    void** first;
    void** last;
    void** end;
};

// std::vector::_Grow_to.
size_t PointerVector::FUN_1425f64a0(size_t count) const {
    size_t newCapacity = capacity();
    newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
    if (newCapacity < count) {
        newCapacity = count;
    }
    return newCapacity;
}
}   // namespace f4m_1425f64a0

// @f4 0x1425f64e0
namespace f4m_1425f64e0 {
struct Cls_1425f64e0 {
    uint8_t unk00[0x10];
    uint8_t* end;
};

extern "C" uint64_t FUN_1425f64e0(Cls_1425f64e0* self, uint64_t requested)
{
    int64_t count = self->end - *reinterpret_cast<uint8_t**>(self);
    count >>= 4;
    uint64_t r8 = static_cast<uint64_t>(count);
    uint64_t half = r8 >> 1;
    uint64_t max = 0xfffffffffffffffULL - half;
    if (max < r8) {
        r8 = 0;
    } else {
        r8 += half;
    }
    if (r8 < requested) {
        r8 = requested;
    }
    return r8;
}
}   // namespace f4m_1425f64e0

// @f4 0x1425f6520
namespace f4m_1425f6520 {
size_t FUN_1425f6520(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 280);
    const size_t maxSize = 0xea0ea0ea0ea0eaULL;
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
}   // namespace f4m_1425f6520

// @f4 0x1425f6580
namespace f4m_1425f6580 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct PointerVector {
    __forceinline size_t capacity() const {
        return end - first;
    }
    __forceinline size_t max_size() const {
        return 0x1fffffffffffffffULL;
    }
    size_t FUN_1425f6580(size_t count) const;

    void** first;
    void** last;
    void** end;
};

// std::vector::_Grow_to.
size_t PointerVector::FUN_1425f6580(size_t count) const {
    size_t newCapacity = capacity();
    newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
    if (newCapacity < count) {
        newCapacity = count;
    }
    return newCapacity;
}
}   // namespace f4m_1425f6580

// @f4 0x1425f65c0
namespace f4m_1425f65c0 {
// Object with an intrusive reference count at 0x08.
struct CountedObject
{
    void* vtable;
    long refCount;  // 0x08

    void FUN_1425f65c0();
};

// Takes a reference.
void CountedObject::FUN_1425f65c0()
{
    _InterlockedIncrement(&refCount);
}
}   // namespace f4m_1425f65c0

// @f4 0x1425f65d0
namespace f4m_1425f65d0 {
// The reference-counted object.  src: reasoned name
struct Self
{
    char pad000[0x08];
    volatile long m_i8;  // 0x08
};

// Atomically exchanges when equal.  src: reasoned name
extern "C" long _InterlockedCompareExchange(volatile long* aValue, long aExchange, long aComparand);

// Increments the count if it is non-zero.
// src: reasoned name
bool FUN_1425f65d0(Self* self)
{
    for (;;)
    {
        unsigned int old = (unsigned int)self->m_i8;
        if (old == 0)
            return false;

        unsigned int next = old + 1;
        if ((unsigned int)_InterlockedCompareExchange(&self->m_i8, (long)next, (long)old) == old)
            return true;
    }
}
}   // namespace f4m_1425f65d0

// @f4 0x1425f6600
namespace f4m_1425f6600 {
// FUN_1425f6600: interlocked increment of the counter at offset 0xc.
// src: reasoned â€” lock inc [rcx+0xc] is an atomic counter bump.
struct Self1425f6600 {
    void* f00;
    int   f08;
    volatile long counter;
};

void FUN_1425f6600(Self1425f6600* self) {
    _InterlockedIncrement(&self->counter);
}
}   // namespace f4m_1425f6600

// @f4 0x1425f6610
namespace f4m_1425f6610 {
struct Range_1425f6610
{
    double first;                   // 0x00
    double second;                  // 0x08

    void FUN_1425f6610(double a, double b);
};

void Range_1425f6610::FUN_1425f6610(double a, double b)
{
    first = a;
    second = b;
}
}   // namespace f4m_1425f6610

// @f4 0x1425f6620
namespace f4m_1425f6620 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1425f6620 {
    int value;
};

// Stores the incoming value into the object's field.
void FUN_1425f6620(Owner_1425f6620* self, int value) { self->value = value; }
}   // namespace f4m_1425f6620

// @f4 0x1425f6630
namespace f4m_1425f6630 {
struct Range_1425f6630 {
    uintptr_t begin;
    uintptr_t end;
};

bool FUN_1425f6630(Range_1425f6630* range, uintptr_t address) {
    if (address < range->end && range->begin <= address)
        return true;
    return false;
}
}   // namespace f4m_1425f6630

// @f4 0x1425f6650
namespace f4m_1425f6650 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1425f6650(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1425f6650

// @f4 0x1425f6670
namespace f4m_1425f6670 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1425f6670(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1425f6670

// @f4 0x1425f6690
namespace f4m_1425f6690 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1425f6690(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1425f6690

// @f4 0x1425f66b0
namespace f4m_1425f66b0 {
struct Holder_1425f66b0
{
    void* value;
};

Holder_1425f66b0* FUN_1425f66b0(void* unused, Holder_1425f66b0* out, void* value)
{
    out->value = value;
    return out;
}
}   // namespace f4m_1425f66b0

// @f4 0x1425f66c0
namespace f4m_1425f66c0 {
// FUN_1425f66c0: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_1425f66c0 {
    Result_1425f66c0(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_1425f66c0 {
    uint64_t unk00;  // 00

    Result_1425f66c0 FUN_1425f66c0(void* a_value);
};

Result_1425f66c0 Object_1425f66c0::FUN_1425f66c0(void* a_value)
{
    return Result_1425f66c0(a_value);
}
}   // namespace f4m_1425f66c0

// @f4 0x1425f66d0
namespace f4m_1425f66d0 {
// Does nothing (an empty override or callback).
void FUN_1425f66d0()
{
}
}   // namespace f4m_1425f66d0

// @f4 0x1425f66e0
namespace f4m_1425f66e0 {
// Does nothing (an empty override or callback).
void FUN_1425f66e0()
{
}
}   // namespace f4m_1425f66e0

// @f4 0x1425f66f0
namespace f4m_1425f66f0 {
// Does nothing (an empty override or callback).
void FUN_1425f66f0()
{
}
}   // namespace f4m_1425f66f0

// @f4 0x1425f6700
namespace f4m_1425f6700 {
// Does nothing (an empty override or callback).
void FUN_1425f6700()
{
}
}   // namespace f4m_1425f6700

// @f4 0x1425f6710
namespace f4m_1425f6710 {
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
void** FUN_1425ef9f0(void** first, void** last, void** dest, PointerAllocator& allocator, void** valueType,
                     MoveIteratorTag category);

struct PointerVector
{
    void** first;
    void** last;
    void** end;

    void FUN_1425f6710(size_t newCapacity);
};

void PointerVector::FUN_1425f6710(size_t newCapacity)
{
    PointerAllocator allocator;
    void** newBlock = allocator.allocate(newCapacity);
    try
    {
        FUN_1425ef9f0(first, last, newBlock, allocator, (void**)0, PointerCategory(first, newBlock));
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
}   // namespace f4m_1425f6710

// @f4 0x1425f67a0
namespace f4m_1425f67a0 {
// src: reasoned (VS2012 std::vector<T>::_Reallocate, inlined into a bnet translation unit)
// Grows the storage of a vector of owning {pointer, deleter} pairs: moves the elements into a new block from the
// unit's allocation hook, destroys the old ones and frees the old block.

extern void* (*DAT_1465a34b8)(size_t aSize);   // the unit's allocation hook
extern void (*DAT_1465a34c0)(void* apBlock);    // the unit's free hook

// An owning pointer with its deleter (bnet).
struct OwnedPointer
{
    ~OwnedPointer()
    {
        if (deleter)
            deleter(ptr);
        ptr = 0;
    }

    void* ptr;
    void (*deleter)(void*);
};

struct _Nonscalar_ptr_iterator_tag
{
};

// The allocator of the vector, forwarding to the hooks.
struct OwnedPointerAllocator
{
    OwnedPointer* allocate(size_t aCount) { return (OwnedPointer*)DAT_1465a34b8(aCount * sizeof(OwnedPointer)); }
    void deallocate(OwnedPointer* apBlock, size_t) { DAT_1465a34c0(apBlock); }
    void destroy(OwnedPointer* apItem)
    {
        if (apItem)
            apItem->~OwnedPointer();
    }
};

inline _Nonscalar_ptr_iterator_tag _Ptr_cat(OwnedPointer*&, OwnedPointer*&)
{
    _Nonscalar_ptr_iterator_tag _Cat;
    return _Cat;
}

// std::_Uninit_move<OwnedPointer*, OwnedPointer*, OwnedPointerAllocator, OwnedPointer>
OwnedPointer* FUN_1425efa50(OwnedPointer* _First, OwnedPointer* _Last, OwnedPointer* _Dest,
                            OwnedPointerAllocator& _Al, OwnedPointer* _Valty, _Nonscalar_ptr_iterator_tag _Tag);

class OwnedPointerVector
{
public:
    void _Reallocate(size_t _Count);

    void _Destroy(OwnedPointer* _First, OwnedPointer* _Last)
    {
        OwnedPointerAllocator _Al;
        for (; _First != _Last; ++_First)
            _Al.destroy(_First);
    }

    OwnedPointer* _Myfirst;   // 00
    OwnedPointer* _Mylast;    // 08
    OwnedPointer* _Myend;     // 10
};

void OwnedPointerVector::_Reallocate(size_t _Count)
{
    OwnedPointerAllocator _Al;
    OwnedPointer* _Ptr = _Al.allocate(_Count);

    try {
        FUN_1425efa50(_Myfirst, _Mylast, _Ptr, _Al, (OwnedPointer*)0, _Ptr_cat(_Myfirst, _Ptr));
    } catch (...) {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }

    size_t _Size = _Mylast - _Myfirst;
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }

    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_1425f67a0

// @f4 0x1425f6880
namespace f4m_1425f6880 {
// The library's allocation hooks (the unit allocates through these pointers).
extern void* (*DAT_1465a34b8)(size_t stSize);
extern void (*DAT_1465a34c0)(void* pMem);


// Reasoned layout: a 0x118-byte element with a user copy and no destructor.
struct Element118 {
    Element118(const Element118& other);

    uint8_t data[0x118];
};

// An allocator that routes the vector's storage through the hooks.
template <class T>
struct HookAllocator {
    T* allocate(size_t n) { return static_cast<T*>(DAT_1465a34b8(n * sizeof(T))); }
    void deallocate(T* p, size_t) { DAT_1465a34c0(p); }
};

// std::_Uninit_move over the elements (the instantiation the original calls; its element type is not known).
Element118* FUN_1425efab0(Element118* first, Element118* last, Element118* dest, HookAllocator<Element118>& al,
                          Element118* valType, std::_Nonscalar_ptr_iterator_tag tag);

// Reasoned layout: std::vector<Element118, HookAllocator<Element118> > (VS2012).
struct Element118Vector {
    void Reallocate(size_t count);

    Element118* pFirst;  // 00
    Element118* pLast;   // 08
    Element118* pEnd;    // 10
};

// src: inferred 0x1425f6880 (std::vector<Element118>::_Reallocate, VS2012 body)
void Element118Vector::Reallocate(size_t count)
{
    HookAllocator<Element118> al;
    Element118* pNew = al.allocate(count);
    try {
        std::_Nonscalar_ptr_iterator_tag tag;
        FUN_1425efab0(pFirst, pLast, pNew, al, nullptr, tag);
    } catch (...) {
        al.deallocate(pNew, count);
        throw;
    }

    const size_t size = pLast - pFirst;
    if (pFirst) {
        al.deallocate(pFirst, pEnd - pFirst);
    }
    pEnd = pNew + count;
    pLast = pNew + size;
    pFirst = pNew;
}
}   // namespace f4m_1425f6880

// @f4 0x1425f6940
namespace f4m_1425f6940 {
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
void** FUN_1425efb50(void** first, void** last, void** dest, PointerAllocator& allocator, void** valueType,
                     MoveIteratorTag category);

struct PointerVector
{
    void** first;
    void** last;
    void** end;

    void FUN_1425f6940(size_t newCapacity);
};

void PointerVector::FUN_1425f6940(size_t newCapacity)
{
    PointerAllocator allocator;
    void** newBlock = allocator.allocate(newCapacity);
    try
    {
        FUN_1425efb50(first, last, newBlock, allocator, (void**)0, PointerCategory(first, newBlock));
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
}   // namespace f4m_1425f6940

// @f4 0x1425f6a00
namespace f4m_1425f6a00 {
// Pointer vector: make room for count more elements (std::vector::_Reserve pattern), growing by half.

void FUN_1425f6710(std::vector<void*>* vec, unsigned __int64 newCapacity);

void FUN_1425f6a00(std::vector<void*>* vec, unsigned __int64 count)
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
        FUN_1425f6710(vec, cap);
    }
}
}   // namespace f4m_1425f6a00

// @f4 0x1425f6a90
namespace f4m_1425f6a90 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426a0a60 {
    char data[0x10];
};
struct Vector_1426a0a60 {
    Element_1426a0a60* first;
    Element_1426a0a60* last;
    Element_1426a0a60* end;
};
void FUN_1425f67a0(Vector_1426a0a60* vector, size_t capacity);

// The capacity to grow to for count elements (half again, at least count).
inline size_t GrowTo_1426a05a0(const Vector_1426a0a60* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0xFFFFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}

// Makes room for count more 0x10-byte elements (reallocation by FUN_1425f67a0).
void FUN_1425f6a90(Vector_1426a0a60* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0xFFFFFFFFFFFFFFF - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1425f67a0(vector, GrowTo_1426a05a0(vector, size + count));
    }
}
}   // namespace f4m_1425f6a90

// @f4 0x1425f6b20
namespace f4m_1425f6b20 {
// std::vector<bnet::BNetErrorResult,bnet::_impl::StdAllocator<bnet::BNetErrorResult>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_BNetErrorResult_bnet_impl_StdAllocator_bnet_BNetErrorResult_Vector {
    // bnet::BNetErrorResult,bnet::_impl::StdAllocator<bnet::BNetErrorResult>: 280 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[280];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t FUN_1425f6520(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void FUN_1425f6880(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_BNetErrorResult_bnet_impl_StdAllocator_bnet_BNetErrorResult_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        FUN_1425f6880(FUN_1425f6520(size() + count));
    }
}
}   // namespace f4m_1425f6b20

// @f4 0x1425f6bc0
namespace f4m_1425f6bc0 {
// Pointer vector: make room for count more elements (std::vector::_Reserve pattern), growing by half.

void FUN_1425f6940(std::vector<void*>* vec, unsigned __int64 newCapacity);

void FUN_1425f6bc0(std::vector<void*>* vec, unsigned __int64 count)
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
        FUN_1425f6940(vec, cap);
    }
}
}   // namespace f4m_1425f6bc0

// @f4 0x1425f6c50
namespace f4m_1425f6c50 {
struct RefCounted_1425f6c50 {
    void** vtable;
    volatile long refCount;
    volatile long refCount2;
};

struct Holder_1425f6c50 {
    void* ptr;
    RefCounted_1425f6c50* ref;
};

extern "C" void FUN_1425f6c50(Holder_1425f6c50* self, void* a, RefCounted_1425f6c50* b)
{
    RefCounted_1425f6c50* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*VFunc)(void*);
            reinterpret_cast<VFunc>(ref->vtable[0])(ref);
            if (_InterlockedDecrement(&ref->refCount2) == 0) {
                reinterpret_cast<VFunc>(ref->vtable[1])(ref);
            }
        }
    }
    self->ref = b;
    self->ptr = a;
}
}   // namespace f4m_1425f6c50

// @f4 0x1425f6cd0
namespace f4m_1425f6cd0 {
struct RefCounted_1425f6c50 {
    void** vtable;
    volatile long refCount;
    volatile long refCount2;
};

struct Holder_1425f6c50 {
    void* ptr;
    RefCounted_1425f6c50* ref;
};

extern "C" void FUN_1425f6cd0(Holder_1425f6c50* self, void* a, RefCounted_1425f6c50* b)
{
    RefCounted_1425f6c50* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*VFunc)(void*);
            reinterpret_cast<VFunc>(ref->vtable[0])(ref);
            if (_InterlockedDecrement(&ref->refCount2) == 0) {
                reinterpret_cast<VFunc>(ref->vtable[1])(ref);
            }
        }
    }
    self->ref = b;
    self->ptr = a;
}
}   // namespace f4m_1425f6cd0

// @f4 0x1425f6d60
namespace f4m_1425f6d60 {
void FUN_1425f6cd0(void* _This, const void* _Other_ptr, std::_Ref_count_base* _Other_rep);

// Assigns a shared_ptr from another owner and its control block: takes the block over again when it is still live,
// and otherwise either leaves the target untouched or raises bad_weak_ptr.
void FUN_1425f6d60(void* _This, const void* _Other_ptr, std::_Ref_count_base* _Other_rep, bool _Throw)
{
	if (_Other_rep && _Other_rep->_Incref_nz())
	{
		FUN_1425f6cd0(_This, _Other_ptr, _Other_rep);
	}
	else if (_Throw)
	{
		throw std::bad_weak_ptr(0);
	}
}
}   // namespace f4m_1425f6d60

// @f4 0x1425f6e00
namespace f4m_1425f6e00 {
extern "C" void* DAT_1465a34c0;

struct Element_1425b0d40 {
    void* ptr;
    void (*dtor)(void*);
};

struct Container_1425b0d40 {
    Element_1425b0d40* begin;
    Element_1425b0d40* end;
    uint64_t unk10;
};

extern "C" void FUN_1425f6e00(Container_1425b0d40* self)
{
    Element_1425b0d40* begin = self->begin;
    if (begin != nullptr) {
        Element_1425b0d40* end = self->end;
        Element_1425b0d40* p = begin;
        while (p != end) {
            if (p != nullptr) {
                void (*dtor)(void*) = p->dtor;
                if (dtor != nullptr) {
                    dtor(p->ptr);
                }
                p->ptr = nullptr;
            }
            ++p;
        }
        void (*freeFn)(void*) = reinterpret_cast<void (*)(void*)>(DAT_1465a34c0);
        freeFn(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->unk10 = 0;
    }
}
}   // namespace f4m_1425f6e00

// @f4 0x1425f6e80
namespace f4m_1425f6e80 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425f6e80(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425f6e80

// @f4 0x1425f6eb0
namespace f4m_1425f6eb0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425f6eb0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425f6eb0

// @f4 0x1425f6f50
namespace f4m_1425f6f50 {
// FUN_1425f6f50: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_1425f6f50()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1425f6f50

// @f4 0x1425f6f70
namespace f4m_1425f6f70 {
// FUN_1425f6f70: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_1425f6f70()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1425f6f70

// @f4 0x1425f6f90
namespace f4m_1425f6f90 {
// FUN_1425f6f90: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_1425f6f90()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1425f6f90

// @f4 0x1425f6fb0
namespace f4m_1425f6fb0 {
// FUN_1425f6fb0: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_1425f6fb0()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1425f6fb0
