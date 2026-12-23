// src/f4staging/f4blk_142630000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdexcept>
#include <vector>
#include <memory>

// @f4 0x142630130
namespace f4m_142630130 {
// src: reasoned name unknown; kept as the placeholder.

struct Elem142630130
{
	uint64_t unk00;
	uint64_t unk08;
};

// Layout of a std::vector<Elem142630130>: first, last, end of storage.
struct Vec142630130
{
	Elem142630130* first;   // 00
	Elem142630130* last;    // 08
	Elem142630130* end;     // 10

	inline void push_back(const Elem142630130& item);
};

void FUN_142630670(Vec142630130* vec, uint64_t count);   // reallocates to exactly count elements
void FUN_142630710(Vec142630130* vec, uint64_t count);   // grows so that count more elements fit

inline void Construct142630130(Elem142630130* where, const Elem142630130& item)
{
	::new ((void*)where) Elem142630130(item);
}

inline void Vec142630130::push_back(const Elem142630130& item)
{
	if (&item < last && first <= &item)
	{
		ptrdiff_t idx = &item - first;
		if (last == end)
			FUN_142630710(this, 1);
		Construct142630130(last, first[idx]);
		++last;
	}
	else
	{
		if (last == end)
			FUN_142630710(this, 1);
		Construct142630130(last, item);
		++last;
	}
}

// A vector followed by a counted inline array; copies the inline items into the vector.
struct Holder142630130
{
	Vec142630130 items;              // 00
	uint64_t count;                  // 18
	Elem142630130 inlineItems[1];    // 20

	void FUN_142630130(uint64_t reserveCount);
};

void Holder142630130::FUN_142630130(uint64_t reserveCount)
{
	if ((uint64_t)(items.end - items.first) < reserveCount)
	{
		if (reserveCount > 0x0fffffffffffffffull)
			std::_Xlength_error("vector<T> too long");
		FUN_142630670(&items, reserveCount);
	}
	for (uint64_t i = 0; i < count; ++i)
		items.push_back(inlineItems[i]);
}
}   // namespace f4m_142630130

// @f4 0x142630230
namespace f4m_142630230 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_1426848d0(Url* url, const char* key, const char* value);
extern const char* DAT_1438b8448;

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
class GlobalInfo;
}

const char* FUN_14264bc40(const bnet::GlobalInfo& info);

namespace bnet
{
class UgcListCategoriesRequest
{
private:
    static Url GenerateUrl(const GlobalInfo& info, bool ccMod);
};
}

// src: PDB 1.10.155 0x142630230
Url bnet::UgcListCategoriesRequest::GenerateUrl(const GlobalInfo& info, bool ccMod)
{
    Url url(DAT_1438b8448);
    FUN_1426848d0(&url, "product", FUN_14264bc40(info));
    if (ccMod)
        FUN_1426848d0(&url, "cc_mod", "true");
    return url;
}
}   // namespace f4m_142630230

// @f4 0x1426302c0
namespace f4m_1426302c0 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_1426302c0();
};

void* DataContainer::FUN_1426302c0()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_1426302c0

// @f4 0x1426302e0
namespace f4m_1426302e0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_1426302e0(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_1426302e0

// @f4 0x142630300
namespace f4m_142630300 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_142630300(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_142630300

// @f4 0x142630310
namespace f4m_142630310 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_142630310(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142630310

// @f4 0x142630320
namespace f4m_142630320 {
// Returns its argument unchanged.
void* FUN_142630320(void* object)
{
    return object;
}
}   // namespace f4m_142630320

// @f4 0x142630330
namespace f4m_142630330 {
void* FUN_142630330(void* value)
{
    return value;
}
}   // namespace f4m_142630330

// @f4 0x142630340
namespace f4m_142630340 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142630340(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142630340

// @f4 0x142630350
namespace f4m_142630350 {
// Stand-in for the owner class until include/ defines it.
struct Owner_142630350 {
    int value;
};

// Returns the object's value field.
int FUN_142630350(Owner_142630350* self) { return self->value; }
}   // namespace f4m_142630350

// @f4 0x142630360
namespace f4m_142630360 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_142630360(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_142630360

// @f4 0x142630370
namespace f4m_142630370 {
// Always true (a trivial override).
bool FUN_142630370()
{
    return true;
}
}   // namespace f4m_142630370

// @f4 0x142630380
namespace f4m_142630380 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142630380(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142630380

// @f4 0x142630390
namespace f4m_142630390 {
class TESForm {
public:
    bool FUN_142630390();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142630390()
{
    return vtable != unk08;
}
}   // namespace f4m_142630390

// @f4 0x1426303a0
namespace f4m_1426303a0 {
struct Object_1426303a0
{
    void FUN_1426303a0(void* first, void* second);

    void* first; // 0x00
    void* second; // 0x08
};

// Sets both values.
void Object_1426303a0::FUN_1426303a0(void* first, void* second)
{
    this->first = first;
    this->second = second;
}
}   // namespace f4m_1426303a0

// @f4 0x1426303b0
namespace f4m_1426303b0 {
void FUN_14260caf0(void* apArg1);

void FUN_1426303b0(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_1426303b0

// @f4 0x1426303e0
namespace f4m_1426303e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_1426303e0(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_1426303e0

// @f4 0x1426303f0
namespace f4m_1426303f0 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_14262f1a0(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_1426303f0(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_14262f1a0(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_1426303f0

// @f4 0x142630430
namespace f4m_142630430 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142630430(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142630430

// @f4 0x142630590
namespace f4m_142630590 {
void FUN_142630590(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142630590

// @f4 0x1426305a0
namespace f4m_1426305a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_1426305a0(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_1426305a0

// @f4 0x1426305b0
namespace f4m_1426305b0 {
struct Entry10
{
	void* pA;
	void* pB;
};

Entry10* FUN_1426305b0(Entry10* apThis, __int64 aiIndex)
{
	return &apThis[aiIndex + 2];
}
}   // namespace f4m_1426305b0

// @f4 0x1426305c0
namespace f4m_1426305c0 {
// Does nothing (an empty override or callback).
void FUN_1426305c0()
{
}
}   // namespace f4m_1426305c0

// @f4 0x1426305d0
namespace f4m_1426305d0 {
// Does nothing (an empty override or callback).
void FUN_1426305d0()
{
}
}   // namespace f4m_1426305d0

// @f4 0x1426305e0
namespace f4m_1426305e0 {
void* FUN_1426305e0(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_1426305e0

// @f4 0x1426305f0
namespace f4m_1426305f0 {
struct Cls_1425f64e0 {
    uint8_t unk00[0x10];
    uint8_t* end;
};

extern "C" uint64_t FUN_1426305f0(Cls_1425f64e0* self, uint64_t requested)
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
}   // namespace f4m_1426305f0

// @f4 0x142630630
namespace f4m_142630630 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_142630630(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_142630630

// @f4 0x142630650
namespace f4m_142630650 {
// FUN_142630650: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_142630650 {
    Result_142630650(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_142630650 {
    uint64_t unk00;  // 00

    Result_142630650 FUN_142630650(void* a_value);
};

Result_142630650 Object_142630650::FUN_142630650(void* a_value)
{
    return Result_142630650(a_value);
}
}   // namespace f4m_142630650

// @f4 0x142630660
namespace f4m_142630660 {
// Does nothing (an empty override or callback).
void FUN_142630660()
{
}
}   // namespace f4m_142630660

// @f4 0x142630670
namespace f4m_142630670 {
struct Elem_142630670
{
    uint64_t lo;
    uint64_t hi;
};

struct Alloc_142630670
{
};

struct Vec_142630670
{
    Elem_142630670* begin;
    Elem_142630670* end;
    Elem_142630670* capacityEnd;
};

extern void* (*DAT_1465a34b8)(uint64_t);
extern void (*DAT_1465a34c0)(void*);

void FUN_14262f440(Elem_142630670* first, Elem_142630670* last, Elem_142630670* dest, Alloc_142630670& al,
                   Elem_142630670* valType, Alloc_142630670 tag);

void FUN_142630670(Vec_142630670* vec, uint64_t count)
{
    Elem_142630670* newData = static_cast<Elem_142630670*>(DAT_1465a34b8(count << 4));
    try
    {
        Alloc_142630670 al;
        FUN_14262f440(vec->begin, vec->end, newData, al, nullptr, al);
    }
    catch (...)
    {
        DAT_1465a34c0(newData);
        throw;
    }
    Elem_142630670* oldData = vec->begin;
    uint64_t oldBytes = reinterpret_cast<uint8_t*>(vec->end) - reinterpret_cast<uint8_t*>(oldData);
    if (oldData)
        DAT_1465a34c0(oldData);
    vec->capacityEnd = reinterpret_cast<Elem_142630670*>(reinterpret_cast<uint8_t*>(newData) + (count << 4));
    vec->end = reinterpret_cast<Elem_142630670*>(reinterpret_cast<uint8_t*>(newData) + (oldBytes & 0xfffffffffffffff0));
    vec->begin = newData;
}
}   // namespace f4m_142630670

// @f4 0x142630710
namespace f4m_142630710 {
struct VectorElem { char data[16]; };

namespace std {
    __declspec(noreturn) __declspec(dllimport) void _Xlength_error(const char* message);
}

extern "C" void FUN_142630670(void* self, size_t capacity);

struct Vector {
    VectorElem* _Myfirst;   // +0x00
    VectorElem* _Mylast;    // +0x08
    VectorElem* _Myend;     // +0x10

    size_t size() const { return _Mylast - _Myfirst; }
    size_t capacity() const { return _Myend - _Myfirst; }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t max_size() const { return ((size_t)-1) / sizeof(VectorElem); }

    size_t _Grow_to(size_t count) const
    {
        size_t cap = capacity();
        cap = max_size() - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < count)
            cap = count;
        return cap;
    }

    void _Reserve(size_t count);
};

void Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        FUN_142630670(this, _Grow_to(size() + count));
    }
}
}   // namespace f4m_142630710

// @f4 0x1426307a0
namespace f4m_1426307a0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1426307a0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426307a0

// @f4 0x1426307e0
namespace f4m_1426307e0 {
// FUN_1426307e0: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_1426307e0()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1426307e0

// @f4 0x142630950
namespace f4m_142630950 {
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
    Iterator FUN_142630950(Iterator from, Iterator to);
};

Entry* FUN_14262f2b0(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void FUN_142597e10(EntryArray* array, Entry* from, Entry* to);
void FUN_142599b90(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::FUN_142630950(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        FUN_142599b90(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = FUN_14262f2b0(to.position, last, from.position, from);
        FUN_142597e10(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace f4m_142630950

// @f4 0x142630a40
namespace f4m_142630a40 {
struct Element_142630a40
{
    uint64_t a;
    uint64_t b;
};

class SmallVector_142630a40
{
public:
    void FUN_142630a40(const Element_142630a40* value);
    void FUN_142630130(uint64_t newCount) throw();
    void FUN_142630b40(const Element_142630a40* value) throw();

    Element_142630a40* first;       // 0x00
    Element_142630a40* last;        // 0x08
    Element_142630a40* end;         // 0x10
    uint64_t count;                 // 0x18
    Element_142630a40 inlineData[0x28];     // 0x20
};

void SmallVector_142630a40::FUN_142630a40(const Element_142630a40* value)
{
    if (first == last)
    {
        uint64_t newCount = count + 1;
        if (newCount > 0x28)
        {
            FUN_142630130(newCount);
            FUN_142630b40(value);
            count = last - first;
        }
        else
        {
            new (&inlineData[newCount - 1]) Element_142630a40(*value);
            ++count;
        }
    }
    else
    {
        FUN_142630b40(value);
        count = last - first;
    }
}
}   // namespace f4m_142630a40

// @f4 0x142630ac0
namespace f4m_142630ac0 {
struct Pair_FUN_142630ac0 {
    uint64_t first;
    uint64_t second;
};

struct Vector {
    Pair_FUN_142630ac0* first;
    Pair_FUN_142630ac0* last;
    Pair_FUN_142630ac0* end;
    void _Reserve(size_t count);
    void FUN_142630ac0(const Pair_FUN_142630ac0* value);
};

void Vector::FUN_142630ac0(const Pair_FUN_142630ac0* value)
{
    if (value < last && first <= value) {
        size_t index = value - first;
        if (last == end)
            _Reserve(1);
        value = first + index;
    } else {
        if (last == end)
            _Reserve(1);
    }
    Pair_FUN_142630ac0* slot = last;
    if (slot) {
        slot->first = value->first;
        slot->second = value->second;
    }
    ++last;
}
}   // namespace f4m_142630ac0

// @f4 0x142630b40
namespace f4m_142630b40 {
struct Item_142630b40
{
    uint64_t a;
    uint64_t b;
};

struct Vector_142630b40
{
    Item_142630b40* first;      // 0x00
    Item_142630b40* last;       // 0x08
    Item_142630b40* end;        // 0x10

    bool Inside(const Item_142630b40* p) const { return p < last && first <= p; }
    void FUN_142630710(size_t count);
    void FUN_142630b40(const Item_142630b40* value);
};

void Vector_142630b40::FUN_142630b40(const Item_142630b40* value)
{
    if (Inside(value))
    {
        size_t index = value - first;
        if (last == end)
            FUN_142630710(1);
        value = first + index;
    }
    else if (last == end)
    {
        FUN_142630710(1);
    }
    new (last) Item_142630b40(*value);
    ++last;
}
}   // namespace f4m_142630b40

// @f4 0x142630bc0
namespace f4m_142630bc0 {
extern const char DAT_142c67f50[]; // "vector<T> too long"

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

// Element stored by the fixed-capacity substring vector (16 bytes).  // src: PDB 1.10.155
struct JsonSubString
{
    const char* text; // 0x00
    size_t length;    // 0x08
};

// bnet::_impl::FixedVector<bnet::JsonSubString,40,1,bnet::_impl::StdAllocator<bnet::JsonSubString>>  // src: PDB 1.10.155
struct FixedVector
{
    JsonSubString* first;       // 0x00
    JsonSubString* last;        // 0x08
    JsonSubString* capacityEnd; // 0x10
};

// Grows the vector's storage to hold the requested element count.  // src: PDB 1.10.155
size_t FUN_142630670(FixedVector* self, size_t count);

// reserve(count) for the fixed-capacity substring vector.  // src: PDB 1.10.155
size_t FUN_142630bc0(FixedVector* self, size_t count)
{
    JsonSubString* first = self->first;
    size_t capacity;
    if (first != self->last)
        capacity = self->capacityEnd - first;
    else
        capacity = 40;

    if (count > capacity)
    {
        capacity = self->capacityEnd - first;
        if (capacity < count)
        {
            if (count > 0x0FFFFFFFFFFFFFFFULL)
            {
                std::_Xlength_error(DAT_142c67f50);
                __debugbreak();
            }
            return FUN_142630670(self, count);
        }
    }
    return capacity;
}
}   // namespace f4m_142630bc0

// @f4 0x142630c20
namespace f4m_142630c20 {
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
void FUN_142630670(Vector_1426a0a60* vector, size_t count);

// Reserves room for count 16-byte elements.
void FUN_142630c20(Vector_1426a0a60* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0xFFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142630670(vector, count);
    }
}
}   // namespace f4m_142630c20

// @f4 0x142630c60
namespace f4m_142630c60 {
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

struct FixedString64
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[64];
};
}

typedef std::vector<bnet::FixedString64, bnet::_impl::StdAllocator<bnet::FixedString64> > StringVec;

struct StringVector : StringVec
{
    void FUN_142599b90();
    void FUN_142597e10(bnet::FixedString64* first, bnet::FixedString64* last);
    void FUN_142598d60(size_t count);
    void FUN_142630dd0(size_t _Newsize);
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

struct FixedStringVector40 : StringVector
{
    unsigned __int64 m_size;
    unsigned char m_buffer[3840];

    void FUN_142596150(size_t count);
    void FUN_142630c60(size_t _Newsize);
};

void FixedStringVector40::FUN_142630c60(size_t _Newsize)
{
    if (this->_Myfirst != this->_Mylast)
    {
        FUN_142630dd0(_Newsize);
        m_size = size();
        return;
    }
    if (_Newsize > m_size)
    {
        if (_Newsize > 40)
        {
            FUN_142596150(_Newsize);
            FUN_142630dd0(_Newsize);
            m_size = size();
            return;
        }
        for (size_t i = m_size; i < _Newsize; ++i)
            ::new ((void*)&((FixedString64Slot*)m_buffer)[i]) FixedString64Slot();
        m_size = _Newsize;
    }
    else
    {
        for (size_t i = _Newsize; i < m_size; ++i)
            ((FixedString64Slot*)m_buffer)[i].~FixedString64Slot();
        m_size = _Newsize;
    }
}
}   // namespace f4m_142630c60

// @f4 0x142630dd0
namespace f4m_142630dd0 {
// src: PDB 1.10.155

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

template <size_t Capacity, bool Grow, bool Terminate, class Allocator>
class FixedString
{
public:
    std::vector<char, Allocator> m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[Capacity];
};
}

typedef _impl::FixedString<64, true, true, _impl::StdAllocator<char> > FixedString64;
}

typedef std::vector<bnet::FixedString64, bnet::_impl::StdAllocator<bnet::FixedString64> > StringVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::FixedString64> > StringAlloc;

bnet::FixedString64* FUN_14262f2b0(bnet::FixedString64* first, bnet::FixedString64* last, bnet::FixedString64* dest,
                                   std::_Nonscalar_ptr_iterator_tag tag);
void FUN_14262f3e0(bnet::FixedString64* first, size_t count, StringAlloc& al, bnet::FixedString64* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitializedDefaultFillN(bnet::FixedString64* first, size_t count, StringAlloc& al)
{
    FUN_14262f3e0(first, count, al, std::_Val_type(first), std::_Ptr_cat(first, first));
}

// src: PDB 1.10.155 vector operations clear, _Destroy and _Reserve
void FUN_142599b90(StringVec* strings);
void FUN_142597e10(StringVec* strings, bnet::FixedString64* first, bnet::FixedString64* last);
void FUN_142598d60(StringVec* strings, size_t count);

// src: reasoned from the vector cleanup on failed construction
void FUN_142599230(StringVec* strings);

// src: PDB 1.10.155 std::vector::resize
struct StringVector : StringVec
{
    void FUN_142630dd0(size_t _Newsize);
};

void StringVector::FUN_142630dd0(size_t _Newsize)
{
    if (_Newsize < size())
    {
        bnet::FixedString64* newLast = this->_Myfirst + _Newsize;
        if (newLast == this->_Myfirst)
            FUN_142599b90(this);
        else if (newLast != this->_Mylast)
        {
            bnet::FixedString64* ptr = FUN_14262f2b0(
                this->_Mylast, this->_Mylast, newLast, std::_Ptr_cat(this->_Mylast, newLast));
            FUN_142597e10(this, ptr, this->_Mylast);
            this->_Mylast = ptr;
        }
    }
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        FUN_142598d60(this, _Newsize - size());
        try
        {
            UninitializedDefaultFillN(this->_Mylast, _Newsize - size(), _Alval);
        }
        catch (...)
        {
            FUN_142599230(this);
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace f4m_142630dd0

// @f4 0x142630f30
namespace f4m_142630f30 {
// A borrowed run of characters.
struct EscapedStringView {
    const char* data;
    size_t length;
};

size_t FUN_142631430(const char* sequence, size_t length, void* out);
char FUN_14260e980(char escape);
void FUN_1425bf7b0(void* out, const char* chars, size_t count);

// src: reasoned name (copies text into out, resolving backslash escapes; \u sequences decode as six characters)
void UnescapeString(const EscapedStringView* text, void* out)
{
    const char* cur = text->data;
    const char* end = cur + text->length;
    bool escaped = false;
    for (; cur != end; ++cur) {
        char ch;
        if (escaped) {
            if (*cur == 'u') {
                size_t consumed = FUN_142631430(cur - 1, 6, out);
                cur += consumed - 2;
                escaped = false;
                continue;
            }
            escaped = false;
            ch = FUN_14260e980(*cur);
        } else {
            if (*cur == '\\') {
                escaped = true;
                continue;
            }
            ch = *cur;
        }
        FUN_1425bf7b0(out, &ch, 1);
    }
}
}   // namespace f4m_142630f30

// @f4 0x142630fe0
namespace f4m_142630fe0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142631070(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142630fe0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142631070);
}
}   // namespace f4m_142630fe0
