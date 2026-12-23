// src/f4staging/f4blk_142690000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdexcept>
#include <vector>
#include <cstdint>
#include <new>
#include <stdarg.h>
#include <memory>

// @f4 0x142696090
namespace f4m_142696090 {
extern void (*DAT_1465a34c0)(void*);

struct Buffer_142696090
{
    void* data;                 // 0x00
    uint64_t size;              // 0x08
    uint64_t capacity;          // 0x10

    void Clear()
    {
        if (data)
        {
            DAT_1465a34c0(data);
            data = 0;
            size = 0;
            capacity = 0;
        }
    }
};

struct Entry_142696090
{
    Buffer_142696090 first;     // 0x00
    char pad18[0x60 - 0x18];
    Buffer_142696090 second;    // 0x60
    char pad78[0xc0 - 0x78];
};

struct Container_142696090
{
    char pad00[0x18];
    uint64_t count;             // 0x18
    Entry_142696090 entries[1]; // 0x20

    void FUN_142696090();
};

void Container_142696090::FUN_142696090()
{
    uint64_t i = 0;
    for (; i < count; ++i)
    {
        Entry_142696090* e = &entries[i];
        e->second.Clear();
        e->first.Clear();
    }
}
}   // namespace f4m_142696090

// @f4 0x142696430
namespace f4m_142696430 {
extern void (*DAT_1465a34c0)(void* memory);

// A vector with a small inline buffer; its heap block goes back through the free hook.
template <int N>
struct InlineVector {
    void* first;
    void* last;
    void* end;
    void* unk18;
    char buffer[N];

    void Release()
    {
        if (first) {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

struct Element {
    InlineVector<0x38> keys;
    uint32_t unk58;
    InlineVector<0x40> values;

    void Destroy()
    {
        values.Release();
        keys.Release();
    }
};

struct ElementVector {
    Element* first;
    Element* last;
    Element* end;

    void FUN_142696990(size_t count);
    void FUN_142696f30(const Element& element);
};

struct ElementList {
    ElementVector heap;
    size_t count;
    Element items[4];

    void FUN_142696430(size_t capacity);
};

// Moves the inline elements into the heap vector once more than four are needed.
void ElementList::FUN_142696430(size_t capacity)
{
    if (static_cast<size_t>(heap.end - heap.first) < capacity) {
        if (capacity > static_cast<size_t>(-1) / sizeof(Element)) {
            std::_Xlength_error("vector<T> too long");
        }
        heap.FUN_142696990(capacity);
    }
    for (size_t i = 0; i < count; ++i) {
        heap.FUN_142696f30(items[i]);
    }
    for (size_t i = 0; i < count; ++i) {
        items[i].Destroy();
    }
}
}   // namespace f4m_142696430

// @f4 0x142696530
namespace f4m_142696530 {
struct Callback142696530 {
    char pad000[0x258];
    char response[8];  // 258
};

// The shared empty response.
void* FUN_14267f480();

// Stand-in for bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::AccountInfoResult>, bnet::HttpResponseInfo>>.
struct HttpRequest142696530 {
    char pad00000[0x22648];
    Callback142696530* callback;  // 22648

    void* FUN_142696530();
};

// src: RTTI - bnet::HttpRequest<...AccountInfoResult...>, virtual function slot 5: the callback's response info,
// or the shared empty one.
void* HttpRequest142696530::FUN_142696530()
{
    if (callback != NULL)
    {
        return callback->response;
    }
    return FUN_14267f480();
}
}   // namespace f4m_142696530

// @f4 0x142696550
namespace f4m_142696550 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_142696550(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_142696550

// @f4 0x142696570
namespace f4m_142696570 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_142696570(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_142696570

// @f4 0x142696580
namespace f4m_142696580 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142696580(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142696580

// @f4 0x142696590
namespace f4m_142696590 {
// Callback payload held by the HTTP request; the returned pointer lives at offset 8.
struct ExtServerStatusCallback
{
    void* pad;
    void* result;
};

// Object whose layout supplies the callback pointer at offset 0x22648.
struct ExtServerStatusRequest
{
    char pad[0x22648];
    ExtServerStatusCallback* callback;
};

// Virtual slot 7 of HttpRequest<Callback<UniquePtr<ExtServerStatusResult>>, HttpResponseInfo>.  // src: RTTI
void* FUN_142696590(ExtServerStatusRequest* request)
{
    return request->callback->result;
}
}   // namespace f4m_142696590

// @f4 0x1426965a0
namespace f4m_1426965a0 {
// Returns its argument unchanged.
void* FUN_1426965a0(void* object)
{
    return object;
}
}   // namespace f4m_1426965a0

// @f4 0x1426965b0
namespace f4m_1426965b0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_1426965b0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426965b0

// @f4 0x1426965c0
namespace f4m_1426965c0 {
// Always true (a trivial override).
bool FUN_1426965c0()
{
    return true;
}
}   // namespace f4m_1426965c0

// @f4 0x1426965d0
namespace f4m_1426965d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_1426965d0(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_1426965d0

// @f4 0x1426965e0
namespace f4m_1426965e0 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_1426965e0() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_1426965e0() const
{
    return current - start != 0;
}
}   // namespace f4m_1426965e0

// @f4 0x1426965f0
namespace f4m_1426965f0 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void FUN_1426965f0(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace f4m_1426965f0

// @f4 0x142696610
namespace f4m_142696610 {
extern "C" void FUN_1425949a0(void* rcx);

void FUN_142696610(void* rcx) {
    uint64_t* field_18 = (uint64_t*)((uint8_t*)rcx + 0x18);
    *field_18 = 0;

    uint8_t* field_20 = (uint8_t*)((uint8_t*)rcx + 0x20);
    *field_20 = 0;
    
    void* vtable = *(void**)rcx;
    void** field_8 = (void**)((uint8_t*)rcx + 0x8);
    *field_8 = vtable;

    FUN_1425949a0(rcx);
}
}   // namespace f4m_142696610

// @f4 0x142696630
namespace f4m_142696630 {
extern "C" void FUN_142594c00(void* rcx);

void FUN_142696630(void* rcx) {
    uint64_t* field_18 = (uint64_t*)((uint8_t*)rcx + 0x18);
    *field_18 = 0;

    uint8_t* field_20 = (uint8_t*)((uint8_t*)rcx + 0x20);
    *field_20 = 0;
    
    void* vtable = *(void**)rcx;
    void** field_8 = (void**)((uint8_t*)rcx + 0x8);
    *field_8 = vtable;

    FUN_142594c00(rcx);
}
}   // namespace f4m_142696630

// @f4 0x142696650
namespace f4m_142696650 {
void FUN_14260caf0(void* apArg1);

void FUN_142696650(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_142696650

// @f4 0x142696680
namespace f4m_142696680 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_142696680(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_142696680

// @f4 0x142696690
namespace f4m_142696690 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_142695200(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_142696690(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_142695200(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_142696690

// @f4 0x1426966d0
namespace f4m_1426966d0 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_1426966d0(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_1426966d0

// @f4 0x142696830
namespace f4m_142696830 {
void FUN_142696830(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142696830

// @f4 0x142696840
namespace f4m_142696840 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_142696840(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_142696840

// @f4 0x142696850
namespace f4m_142696850 {
struct Entry
{
    unsigned char payload[0xc0];
};

struct EntryArrayHeader
{
    unsigned char metadata[0x20];

    Entry* FUN_142696850(size_t index);
};

Entry* EntryArrayHeader::FUN_142696850(size_t index)
{
    Entry* entries = reinterpret_cast<Entry*>(this + 1);
    return entries + index;
}
}   // namespace f4m_142696850

// @f4 0x142696860
namespace f4m_142696860 {
struct _Vec_142696860 {
    void* first;
    void* last;
    void* end;
};

struct _Elem_142696860 {
    _Vec_142696860 a;
    uint8_t pad18[0x48];
    _Vec_142696860 b;
    uint8_t pad_tail[0x48];
};

extern "C" {
extern void (* const DAT_1465a34c0)(void*);
}

static __forceinline void ClearVec_142696860(_Vec_142696860* v) {
    if (v->first) {
        DAT_1465a34c0(v->first);
        v->first = 0;
        v->last = 0;
        v->end = 0;
    }
}

static __forceinline void DestroyElem_142696860(_Elem_142696860* e) {
    if (e) {
        ClearVec_142696860(&e->b);
        ClearVec_142696860(&e->a);
    }
}

// Destroys vector pairs across [0x60] stride 0xc0.
// src: reasoned name
void DestroyRange_142696860(void* unused, _Elem_142696860* first, _Elem_142696860* last) {
    for (; first != last; ++first) {
        DestroyElem_142696860(first);
    }
}
}   // namespace f4m_142696860

// @f4 0x142696900
namespace f4m_142696900 {
size_t FUN_142696900(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 192);
    const size_t maxSize = 0x155555555555555ULL;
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
}   // namespace f4m_142696900

// @f4 0x142696960
namespace f4m_142696960 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_142696960(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_142696960

// @f4 0x142696980
namespace f4m_142696980 {
// Does nothing (an empty override or callback).
void FUN_142696980()
{
}
}   // namespace f4m_142696980

// @f4 0x142696990
namespace f4m_142696990 {
// std::vector<bnet::Status::ExtServerStatusResult::StatusEntry, bnet allocator>::_Reallocate
namespace bnet { namespace Status { class ExtServerStatusResult {
public:
    class StatusEntry
    {
    public:
        char data[0xc0];
    };
}; } }

typedef bnet::Status::ExtServerStatusResult::StatusEntry StatusEntry;

extern void* (*DAT_1465a34b8)(unsigned __int64 auiSize); // bnet allocate
extern void (*DAT_1465a34c0)(void* apMem);              // bnet free

struct Alloc_142696990
{
    StatusEntry* allocate(unsigned __int64 _Count) { return (StatusEntry*)DAT_1465a34b8(_Count * sizeof(StatusEntry)); }
    void deallocate(StatusEntry* _Ptr, unsigned __int64) { DAT_1465a34c0(_Ptr); }
};
struct NonscalarTag_142696990 {};
inline NonscalarTag_142696990 _Ptr_cat_142696990(StatusEntry*, StatusEntry*)
{
    NonscalarTag_142696990 _Cat;
    return _Cat;
}

class StatusEntryVector;
StatusEntry* FUN_1426953c0(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc_142696990& _Al, StatusEntry* _Pval, NonscalarTag_142696990 _Tag); // _Uninitialized_move
inline StatusEntry* _Uninitialized_move_142696990(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc_142696990& _Al)
{
    return FUN_1426953c0(_First, _Last, _Dest, _Al, (StatusEntry*)0, _Ptr_cat_142696990(_First, _Dest));
}
void FUN_142696860(StatusEntryVector* apThis, StatusEntry* _First, StatusEntry* _Last) throw(); // _Destroy

class StatusEntryVector
{
public:
    Alloc_142696990 _Getal() const { return Alloc_142696990(); }
    unsigned __int64 size() const { return _Mylast - _Myfirst; }
    StatusEntry* _Umove(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Ptr)
    {
        return _Uninitialized_move_142696990(_First, _Last, _Ptr, _Getal());
    }
    void FUN_142696990(unsigned __int64 _Count); // _Reallocate

    StatusEntry* _Myfirst;
    StatusEntry* _Mylast;
    StatusEntry* _Myend;
};

void StatusEntryVector::FUN_142696990(unsigned __int64 _Count)
{
    Alloc_142696990 _Al = _Getal();
    StatusEntry* _Ptr = _Al.allocate(_Count);
    try
    {
        _Umove(_Myfirst, _Mylast, _Ptr);
    }
    catch (...)
    {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }
    unsigned __int64 _Size = size();
    if (_Myfirst != 0)
    {
        FUN_142696860(this, _Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_142696990

// @f4 0x142696a60
namespace f4m_142696a60 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_142696a60 {
    char data[0xc0];
};
struct Vector_142696a60 {
    Element_142696a60* first;
    Element_142696a60* last;
    Element_142696a60* end;
};
size_t FUN_142696900(Vector_142696a60* vector, size_t count);
void FUN_142696990(Vector_142696a60* vector, size_t capacity);

// Makes room for count more 0xc0-byte elements (growth from FUN_142696900, reallocation by FUN_142696990).
void FUN_142696a60(Vector_142696a60* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x155555555555555 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142696990(vector, FUN_142696900(vector, size + count));
    }
}
}   // namespace f4m_142696a60

// @f4 0x142696b00
namespace f4m_142696b00 {
extern void (*DAT_1465a34c0)(void* apMemory);
void FUN_142696860(void* apThis, void* apFirst, void* apLast);

void FUN_142696b00(void** apThis)
{
	if (apThis[0])
	{
		FUN_142696860(apThis, apThis[0], apThis[1]);
		DAT_1465a34c0(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace f4m_142696b00

// @f4 0x142696b70
namespace f4m_142696b70 {
// FUN_142696b70: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_142696b70()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142696b70

// @f4 0x142696bb0
namespace f4m_142696bb0 {
void FUN_1425949a0(void* apThis);

void* FUN_142696bb0(void* apThis)
{
	FUN_1425949a0(apThis);
	return apThis;
}
}   // namespace f4m_142696bb0

// @f4 0x142696ca0
namespace f4m_142696ca0 {
struct Range_142696ca0
{
    char* first;                // 0x00
    char* last;                 // 0x08
    char* end;                  // 0x10
    uint64_t marker;            // 0x18
};

void FUN_142696090(Range_142696ca0* range, char* first, char* last);
void FUN_142696860(Range_142696ca0* range, char* first, char* last);

// Empties the range: an empty range goes through FUN_142696090, otherwise its items are destroyed by FUN_142696860.
void FUN_142696ca0(Range_142696ca0* range)
{
    if (range->first == range->last)
    {
        FUN_142696090(range, range->first, range->last);
    }
    else
    {
        FUN_142696860(range, range->first, range->last);
        range->last = range->first;
    }
    range->marker = 0;
}
}   // namespace f4m_142696ca0

// @f4 0x142696cf0
namespace f4m_142696cf0 {
extern "C" {
    void FUN_142696860(void* param1, void* param2, void* param3);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void FUN_142696cf0(TargetObject* self, void* unk_arg1) {
    void* arg_r8 = self->unk_field_1;
    void* arg_rdx = self->unk_field_0;
    
    FUN_142696860(self, arg_rdx, arg_r8);
    
    self->unk_field_0 = self->unk_field_0; 
    
    
    
    
    self->unk_field_1 = self->unk_field_0;
}
}   // namespace f4m_142696cf0

// @f4 0x142696d20
namespace f4m_142696d20 {
namespace bnet { namespace Status {
class ExtServerStatusResult {
public:
    class StatusEntry {
    public:
        StatusEntry(const StatusEntry& other);
            uint64_t unk00;
            uint64_t unk08;
    };
};
}
namespace _impl {
template <class T>
class StdAllocator {
public:
    void FUN_142696d20(T* p, const T& val);   // construct
};
}
}

typedef bnet::Status::ExtServerStatusResult::StatusEntry StatusEntry;

// bnet::_impl::StdAllocator<StatusEntry>::construct (placement copy)
template <>
void bnet::_impl::StdAllocator<StatusEntry>::FUN_142696d20(StatusEntry* p, const StatusEntry& val) {
    ::new (static_cast<void*>(p)) StatusEntry(val);
}
}   // namespace f4m_142696d20

// @f4 0x142696d90
namespace f4m_142696d90 {
extern "C" void (__fastcall *DAT_1465a34c0)(void* ptr);

struct _Vec_142696d90 {
    void* ptr;
    void* end;
    void* cap;
};

struct _Pair_142696d90 {
    _Vec_142696d90 a;
    uint8_t pad18[0x48];
    _Vec_142696d90 b;
};

// Releases both vector buffers in the pair if non-null and zeroes their bounds.
// src: reasoned name
void FreePair_142696d90(void* unused, _Pair_142696d90* p) {
    if (p) {
        if (p->b.ptr) {
            DAT_1465a34c0(p->b.ptr);
            p->b.ptr = 0;
            p->b.end = 0;
            p->b.cap = 0;
        }
        if (p->a.ptr) {
            DAT_1465a34c0(p->a.ptr);
            p->a.ptr = 0;
            p->a.end = 0;
            p->a.cap = 0;
        }
    }
}
}   // namespace f4m_142696d90

// @f4 0x142696df0
namespace f4m_142696df0 {
void FUN_1426971c0(void* apThis, const char* apFormat, va_list aArgs);

void* FUN_142696df0(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	FUN_1426971c0(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_142696df0

// @f4 0x142696e70
namespace f4m_142696e70 {
// small-buffer container of bnet::Status::ExtServerStatusResult::StatusEntry: add
namespace bnet { namespace Status { class ExtServerStatusResult {
public:
    class StatusEntry
    {
    public:
        StatusEntry(const StatusEntry& rhs);
        char data[0xc0];
    };
}; } }

typedef bnet::Status::ExtServerStatusResult::StatusEntry StatusEntry;

class StatusEntryVector
{
public:
    bool _Inside(const StatusEntry* _Ptr) const
    {
        return (_Ptr < _Mylast && _Myfirst <= _Ptr);
    }
    std::allocator<StatusEntry> _Getal() const { return std::allocator<StatusEntry>(); }
    void FUN_142696a60(unsigned __int64 _Count); // _Reserve
    void FUN_142696f30(const StatusEntry& _Val);  // push_back
    unsigned __int64 size() const { return _Mylast - _Myfirst; }
    bool empty() const { return _Myfirst == _Mylast; }

    StatusEntry* _Myfirst;
    StatusEntry* _Mylast;
    StatusEntry* _Myend;
};

class StatusEntryList
{
public:
    void FUN_142696430(unsigned __int64 auiCount); // move the inline entries to the vector
    void FUN_142696e70(const StatusEntry& arEntry);

    StatusEntryVector kVector;        // +0x00
    unsigned __int64 uiCount;         // +0x18
    StatusEntry kInline[4];           // +0x20
};

void StatusEntryList::FUN_142696e70(const StatusEntry& arEntry)
{
    if (!kVector.empty())
    {
        kVector.FUN_142696f30(arEntry);
        uiCount = kVector.size();
    }
    else
    {
        unsigned __int64 uiNew = uiCount + 1;
        if (uiNew > 4)
        {
            FUN_142696430(uiNew);
            kVector.FUN_142696f30(arEntry);
            uiCount = kVector.size();
        }
        else
        {
            std::allocator<StatusEntry>().construct(&kInline[uiNew - 1], arEntry);
            ++uiCount;
        }
    }
}
}   // namespace f4m_142696e70

// @f4 0x142696f30
namespace f4m_142696f30 {
// std::vector<bnet::Status::ExtServerStatusResult::StatusEntry>::push_back
namespace bnet { namespace Status { class ExtServerStatusResult {
public:
    class StatusEntry
    {
    public:
        StatusEntry(const StatusEntry& rhs);
        char data[0xc0];
    };
}; } }

typedef bnet::Status::ExtServerStatusResult::StatusEntry StatusEntry;

class StatusEntryVector
{
public:
    bool _Inside(const StatusEntry* _Ptr) const
    {
        return (_Ptr < _Mylast && _Myfirst <= _Ptr);
    }
    std::allocator<StatusEntry> _Getal() const { return std::allocator<StatusEntry>(); }
    void FUN_142696a60(unsigned __int64 _Count); // _Reserve
    void FUN_142696f30(const StatusEntry& _Val);  // push_back

    StatusEntry* _Myfirst;
    StatusEntry* _Mylast;
    StatusEntry* _Myend;
};

void StatusEntryVector::FUN_142696f30(const StatusEntry& _Val)
{
    if (_Inside(&_Val))
    {
        unsigned __int64 _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend)
            FUN_142696a60(1);
        _Getal().construct(_Mylast, _Myfirst[_Idx]);
        ++_Mylast;
    }
    else
    {
        if (_Mylast == _Myend)
            FUN_142696a60(1);
        _Getal().construct(_Mylast, _Val);
        ++_Mylast;
    }
}
}   // namespace f4m_142696f30
