// src/f4staging/f4blk_142660000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <vector>
#include <xutility>
#include <cstdint>
#include <stdexcept>
#include <new>

// @f4 0x1426660f0
namespace f4m_1426660f0 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_142684860(Url* url, const char* segment);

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
enum AuthScheme
{
    AuthScheme_Xb1,
    AuthScheme_Ps4,
    AuthScheme_Steam,
    AuthScheme_Google
};
}

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace SecondaryIdsFile
{
// src: PDB 1.10.155 0x1426660f0
Url BuildUrl(AuthScheme scheme)
{
    Url url("/accounts/external_service/scheme");
    const char* name;
    switch (scheme)
    {
    case AuthScheme_Xb1: name = "xb1"; break;
    case AuthScheme_Ps4: name = "ps4"; break;
    case AuthScheme_Steam: name = "steam"; break;
    case AuthScheme_Google: name = "google"; break;
    default: name = ""; break;
    }
    FUN_142684860(&url, name);
    FUN_142684860(&url, "secondary_ids");
    return url;
}
}
}
}   // namespace f4m_1426660f0

// @f4 0x1426661a0
namespace f4m_1426661a0 {
extern void (*DAT_1465a34c0)(void*);

struct Buf_1426661a0
{
    void* data;
    void* size;
    void* capacity;

    void Release()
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

struct Elem_1426661a0
{
    Buf_1426661a0 first;        // 0x00
    char pad18[0x48 - 0x18];
    Buf_1426661a0 second;       // 0x48
    char pad60[0xa8 - 0x60];
};

struct Table_1426661a0
{
    char pad00[0x18];
    uint64_t count;             // 0x18
    Elem_1426661a0 elems[1];    // 0x20

    void FUN_1426661a0();
};

void Table_1426661a0::FUN_1426661a0()
{
    for (uint64_t i = 0; i < count; ++i)
    {
        Elem_1426661a0* e = &elems[i];
        e->second.Release();
        e->first.Release();
    }
}
}   // namespace f4m_1426661a0

// @f4 0x142666220
namespace f4m_142666220 {
struct _142666220_Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall FUN_142626b60(_142666220_Holder* self, size_t n);
extern "C" void __fastcall FUN_142626cf0(_142666220_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _142666220_Holder::ReserveAndCopy(size_t cap) {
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
}   // namespace f4m_142666220

// @f4 0x142666310
namespace f4m_142666310 {
extern void (*DAT_1465a34c0)(void* block);

// A heap buffer released through the allocator's free function.
struct Buffer {
    void* data;
    uint64_t size;
    uint64_t capacity;

    void Release()
    {
        if (data) {
            DAT_1465a34c0(data);
            data = 0;
            size = 0;
            capacity = 0;
        }
    }
};

// 168-byte record: two buffers and other data.
struct Record {
    Buffer first;
    uint8_t pad18[0x30];
    Buffer second;
    uint8_t pad60[0xa8 - 0x60];
};

struct RecordVector {
    Record* first;
    Record* last;
    Record* end;
};

struct RecordSet;

void FUN_142666930(RecordSet* set, uint64_t count);
void FUN_142667000(RecordSet* set, Record* record);

struct RecordSet {
    RecordVector records;
    uint64_t count;
    Record pending[1];

    void Reserve(uint64_t wanted)
    {
        if ((uint64_t)(records.end - records.first) < wanted) {
            if (0x186186186186186ULL < wanted)
                std::_Xlength_error("vector<T> too long");
            FUN_142666930(this, wanted);
        }
    }
};

// Reserves room for the given number of records, moves every pending record into the vector and then releases the
// pending records' buffers.
void FUN_142666310(RecordSet* set, uint64_t wanted)
{
    set->Reserve(wanted);
    for (uint64_t i = 0; i < set->count; ++i)
        FUN_142667000(set, &set->pending[i]);
    for (uint64_t i = 0; i < set->count; ++i) {
        Record* record = &set->pending[i];
        record->second.Release();
        record->first.Release();
    }
}
}   // namespace f4m_142666310

// @f4 0x142666420
namespace f4m_142666420 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_142666420();
};

void* DataContainer::FUN_142666420()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_142666420

// @f4 0x142666440
namespace f4m_142666440 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_142666440(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_142666440

// @f4 0x142666460
namespace f4m_142666460 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_142666460(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_142666460

// @f4 0x142666470
namespace f4m_142666470 {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x48];
    Item* first;
    char unknown050[0x8];
    Item* other;
    char unknown060[0x8];
    Item storage;

    Item* FUN_142666470();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::FUN_142666470()
{
    return other != first ? first : &storage;
}
}   // namespace f4m_142666470

// @f4 0x142666480
namespace f4m_142666480 {
struct PointerView142666480
{
    void *field00;
    void *value;
};

void *FUN_142666480(const PointerView142666480 *object)
{
    return object->value;
}
}   // namespace f4m_142666480

// @f4 0x142666490
namespace f4m_142666490 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_142666490(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142666490

// @f4 0x1426664a0
namespace f4m_1426664a0 {
// Returns its argument unchanged.
void* FUN_1426664a0(void* object)
{
    return object;
}
}   // namespace f4m_1426664a0

// @f4 0x1426664b0
namespace f4m_1426664b0 {
// Returns its argument unchanged.
void* FUN_1426664b0(void* object)
{
    return object;
}
}   // namespace f4m_1426664b0

// @f4 0x1426664c0
namespace f4m_1426664c0 {
// Returns its argument unchanged.
void* FUN_1426664c0(void* object)
{
    return object;
}
}   // namespace f4m_1426664c0

// @f4 0x1426664d0
namespace f4m_1426664d0 {
// Returns its argument unchanged.
void* FUN_1426664d0(void* object)
{
    return object;
}
}   // namespace f4m_1426664d0

// @f4 0x1426664e0
namespace f4m_1426664e0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_1426664e0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426664e0

// @f4 0x1426664f0
namespace f4m_1426664f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_1426664f0(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1426664f0

// @f4 0x142666500
namespace f4m_142666500 {
// Always true (a trivial override).
bool FUN_142666500()
{
    return true;
}
}   // namespace f4m_142666500

// @f4 0x142666510
namespace f4m_142666510 {
// Always true (a trivial override).
bool FUN_142666510()
{
    return true;
}
}   // namespace f4m_142666510

// @f4 0x142666520
namespace f4m_142666520 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142666520(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142666520

// @f4 0x142666530
namespace f4m_142666530 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_142666530() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_142666530() const
{
    return current - start != 0;
}
}   // namespace f4m_142666530

// @f4 0x142666540
namespace f4m_142666540 {
class TESForm {
public:
    bool FUN_142666540();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142666540()
{
    return vtable != unk08;
}
}   // namespace f4m_142666540

// @f4 0x142666550
namespace f4m_142666550 {
class TESForm {
public:
    bool FUN_142666550();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142666550()
{
    return vtable != unk08;
}
}   // namespace f4m_142666550

// @f4 0x142666560
namespace f4m_142666560 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void FUN_142666560(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace f4m_142666560

// @f4 0x142666580
namespace f4m_142666580 {
void FUN_14260caf0(void* apArg1);

void FUN_142666580(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_142666580

// @f4 0x1426665b0
namespace f4m_1426665b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_1426665b0(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_1426665b0

// @f4 0x1426665c0
namespace f4m_1426665c0 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_142662fe0(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_1426665c0(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_142662fe0(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_1426665c0

// @f4 0x142666600
namespace f4m_142666600 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142666600(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142666600

// @f4 0x142666760
namespace f4m_142666760 {
void FUN_142666760(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142666760

// @f4 0x142666770
namespace f4m_142666770 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_142666770(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_142666770

// @f4 0x142666780
namespace f4m_142666780 {
uintptr_t FUN_142666780(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace f4m_142666780

// @f4 0x142666790
namespace f4m_142666790 {
struct Obj {
    char m_pad[1];
};
void* FUN_142666790(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0xa8; }
}   // namespace f4m_142666790

// @f4 0x1426667a0
namespace f4m_1426667a0 {
extern char DAT_142c4bb83;
extern char DAT_14305c60c;
extern char DAT_14305c608;
extern char DAT_14305c610[];

const char *FUN_1426667a0(int kind)
{
    switch (kind)
    {
    case 0:
        return &DAT_14305c608;
    case 1:
        return &DAT_14305c60c;
    case 2:
        return "steam";
    case 3:
        return "google";
    default:
        return &DAT_142c4bb83;
    }
}
}   // namespace f4m_1426667a0

// @f4 0x1426667e0
namespace f4m_1426667e0 {
// Does nothing (an empty override or callback).
void FUN_1426667e0()
{
}
}   // namespace f4m_1426667e0

// @f4 0x1426667f0
namespace f4m_1426667f0 {
struct _Vec_1426667f0 {
    void* first;
    void* last;
    void* end;
};

struct _Elem_1426667f0 {
    _Vec_1426667f0 a;
    uint8_t pad18[0x30];
    _Vec_1426667f0 b;
    uint8_t pad_tail[0x48];
};

extern "C" {
extern void (* const DAT_1465a34c0)(void*);
}

static __forceinline void ClearVec_1426667f0(_Vec_1426667f0* v) {
    if (v->first) {
        DAT_1465a34c0(v->first);
        v->first = 0;
        v->last = 0;
        v->end = 0;
    }
}

static __forceinline void DestroyElem_1426667f0(_Elem_1426667f0* e) {
    if (e) {
        ClearVec_1426667f0(&e->b);
        ClearVec_1426667f0(&e->a);
    }
}

// Destroys vector pairs across [0x48] stride 0xa8.
// src: reasoned name
void DestroyRange_1426667f0(void* unused, _Elem_1426667f0* first, _Elem_1426667f0* last) {
    for (; first != last; ++first) {
        DestroyElem_1426667f0(first);
    }
}
}   // namespace f4m_1426667f0

// @f4 0x142666890
namespace f4m_142666890 {
struct Elem168 { char data[168]; };

struct Vector168
{
    Elem168* pFirst;
    Elem168* pLast;
    Elem168* pEnd;

    size_t capacity() const { return pEnd - pFirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Elem168); }
    size_t FUN_142666890(size_t _Count) const;
};

size_t Vector168::FUN_142666890(size_t _Count) const
{
    size_t _Capacity = capacity();
    _Capacity = max_size() - _Capacity / 2 < _Capacity ? 0 : _Capacity + _Capacity / 2;
    if (_Capacity < _Count)
        _Capacity = _Count;
    return _Capacity;
}
}   // namespace f4m_142666890

// @f4 0x1426668f0
namespace f4m_1426668f0 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426668f0(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426668f0

// @f4 0x142666910
namespace f4m_142666910 {
// FUN_142666910: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_142666910 {
    Result_142666910(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_142666910 {
    uint64_t unk00;  // 00

    Result_142666910 FUN_142666910(void* a_value);
};

Result_142666910 Object_142666910::FUN_142666910(void* a_value)
{
    return Result_142666910(a_value);
}
}   // namespace f4m_142666910

// @f4 0x142666920
namespace f4m_142666920 {
// Does nothing (an empty override or callback).
void FUN_142666920()
{
}
}   // namespace f4m_142666920

// @f4 0x142666930
namespace f4m_142666930 {
// src: reasoned (VS2012 std::vector<T>::_Reallocate for a 0xA8-byte element, inlined into a bnet translation unit)
// Grows the storage: moves the elements into a new block from the unit's allocation hook, destroys the old ones and
// frees the old block.

extern void* (*DAT_1465a34b8)(size_t aSize);   // the unit's allocation hook
extern void (*DAT_1465a34c0)(void* apBlock);    // the unit's free hook

// The 0xA8-byte element of the vector (layout not needed here).
struct _Elem_1426667f0
{
    char bytes[0xa8];
};

// Destroys [first, last) of the vector (the vector's _Destroy member).
void DestroyRange_1426667f0(void* apVector, _Elem_1426667f0* apFirst, _Elem_1426667f0* apLast);

struct _Nonscalar_ptr_iterator_tag
{
};

// The allocator of the vector, forwarding to the hooks.
struct ElemA8Allocator
{
    _Elem_1426667f0* allocate(size_t aCount) { return (_Elem_1426667f0*)DAT_1465a34b8(aCount * sizeof(_Elem_1426667f0)); }
    void deallocate(_Elem_1426667f0* apBlock, size_t) { DAT_1465a34c0(apBlock); }
};

inline _Nonscalar_ptr_iterator_tag _Ptr_cat(_Elem_1426667f0*&, _Elem_1426667f0*&)
{
    _Nonscalar_ptr_iterator_tag _Cat;
    return _Cat;
}

// std::_Uninit_move<_Elem*, _Elem*, ElemA8Allocator, _Elem>
_Elem_1426667f0* FUN_142664860(_Elem_1426667f0* _First, _Elem_1426667f0* _Last, _Elem_1426667f0* _Dest,
                               ElemA8Allocator& _Al, _Elem_1426667f0* _Valty, _Nonscalar_ptr_iterator_tag _Tag);

class ElemA8Vector
{
public:
    void _Reallocate(size_t _Count);
    _Elem_1426667f0* _Umove(_Elem_1426667f0* _First, _Elem_1426667f0* _Last, _Elem_1426667f0* _Dest)
    {
        ElemA8Allocator _Al;
        return FUN_142664860(_First, _Last, _Dest, _Al, (_Elem_1426667f0*)0, _Ptr_cat(_First, _Dest));
    }

    _Elem_1426667f0* _Myfirst;   // 00
    _Elem_1426667f0* _Mylast;    // 08
    _Elem_1426667f0* _Myend;     // 10
};

void ElemA8Vector::_Reallocate(size_t _Count)
{
    ElemA8Allocator _Al;
    _Elem_1426667f0* _Ptr = _Al.allocate(_Count);

    try {
        _Umove(_Myfirst, _Mylast, _Ptr);
    } catch (...) {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }

    size_t _Size = _Mylast - _Myfirst;
    if (_Myfirst != 0) {
        DestroyRange_1426667f0(this, _Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }

    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_142666930

// @f4 0x142666a00
namespace f4m_142666a00 {
// std::vector<bnet::ExternalIdAccountInfo,bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_ExternalIdAccountInfo_bnet_impl_StdAllocator_bnet_ExternalIdAccountInfo_Vector {
    // bnet::ExternalIdAccountInfo,bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo>: 168 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[168];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t FUN_142666890(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void FUN_142666930(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_ExternalIdAccountInfo_bnet_impl_StdAllocator_bnet_ExternalIdAccountInfo_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        FUN_142666930(FUN_142666890(size() + count));
    }
}
}   // namespace f4m_142666a00

// @f4 0x142666aa0
namespace f4m_142666aa0 {
extern void (*DAT_1465a34c0)(void* apMemory);
void FUN_1426667f0(void* apThis, void* apFirst, void* apLast);

void FUN_142666aa0(void** apThis)
{
	if (apThis[0])
	{
		FUN_1426667f0(apThis, apThis[0], apThis[1]);
		DAT_1465a34c0(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace f4m_142666aa0

// @f4 0x142666b10
namespace f4m_142666b10 {
// FUN_142666b10: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_142666b10()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142666b10

// @f4 0x142666b70
namespace f4m_142666b70 {
void FUN_1425ab850(void* apThis);

void* FUN_142666b70(void* apThis)
{
	FUN_1425ab850(apThis);
	return apThis;
}
}   // namespace f4m_142666b70

// @f4 0x142666b90
namespace f4m_142666b90 {
void FUN_142665bb0(void* apThis);

void* FUN_142666b90(void* apThis)
{
	FUN_142665bb0(apThis);
	return apThis;
}
}   // namespace f4m_142666b90

// @f4 0x142666cb0
namespace f4m_142666cb0 {
struct Vector_14268cf40 {
    void* first;
    void* last;
    void* end;
    void* extra;
};
void FUN_1426661a0(Vector_14268cf40* vector, void* first, void* last);
void FUN_1426667f0(Vector_14268cf40* vector, void* first, void* last);

// Clears the container: FUN_1426661a0 when empty, else FUN_1426667f0 and a reset end; +0x18 is cleared.
void FUN_142666cb0(Vector_14268cf40* vector)
{
    void* first = vector->first;
    void* last = vector->last;
    if (first == last) {
        FUN_1426661a0(vector, first, last);
        vector->extra = 0;
        return;
    }
    FUN_1426667f0(vector, first, last);
    vector->extra = 0;
    vector->last = vector->first;
}
}   // namespace f4m_142666cb0

// @f4 0x142666d00
namespace f4m_142666d00 {
extern "C" {
    void FUN_1426667f0(void* param1, void* param2, void* param3);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void FUN_142666d00(TargetObject* self, void* unk_arg1) {
    void* arg_r8 = self->unk_field_1;
    void* arg_rdx = self->unk_field_0;
    
    FUN_1426667f0(self, arg_rdx, arg_r8);
    
    self->unk_field_0 = self->unk_field_0; 
    
    
    
    
    self->unk_field_1 = self->unk_field_0;
}
}   // namespace f4m_142666d00

// @f4 0x142666d30
namespace f4m_142666d30 {
// src: placeholder name FUN_142666d30 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_142665030(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_142665030(this, &other); }
};

void FUN_142666d30(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_142666d30

// @f4 0x142666dd0
namespace f4m_142666dd0 {
extern "C" void (*DAT_1465a34c0)(void*);

struct FUN_1426649e0_Struct
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
    void* unk50;
    void* unk58;
};

extern "C" void FUN_142666dd0(FUN_1426649e0_Struct* self, FUN_1426649e0_Struct* obj)
{
    if (obj == nullptr)
        return;

    void* p48 = obj->unk48;
    if (p48 != nullptr)
    {
        DAT_1465a34c0(p48);
        obj->unk48 = nullptr;
        obj->unk50 = nullptr;
        obj->unk58 = nullptr;
    }

    void* p00 = obj->unk00;
    if (p00 != nullptr)
    {
        DAT_1465a34c0(p00);
        obj->unk00 = nullptr;
        obj->unk08 = nullptr;
        obj->unk10 = nullptr;
    }
}
}   // namespace f4m_142666dd0

// @f4 0x142666e70
namespace f4m_142666e70 {
struct _Elem_1426667f0 {
    uint8_t dummy;
};

struct EmptyTag {};

void DestroyRange_1426667f0(void* self, _Elem_1426667f0* first, _Elem_1426667f0* last);
_Elem_1426667f0* FUN_142663ce0(_Elem_1426667f0* first, _Elem_1426667f0* last, _Elem_1426667f0* dest, EmptyTag tag);

struct VecIter {
    _Elem_1426667f0* ptr;
    VecIter(_Elem_1426667f0* p) : ptr(p) {}
};

struct Vec142666e70 {
    _Elem_1426667f0* first;
    _Elem_1426667f0* last;

    VecIter erase(VecIter f, VecIter l);
};

// src: unknown
VecIter Vec142666e70::erase(VecIter f, VecIter l) {
    if (f.ptr == first && l.ptr == last) {
        DestroyRange_1426667f0(this, first, last);
        last = first;
    } else if (f.ptr != l.ptr) {
        EmptyTag tag;
        _Elem_1426667f0* newLast = FUN_142663ce0(l.ptr, last, f.ptr, tag);
        DestroyRange_1426667f0(this, newLast, last);
        last = newLast;
    }
    return f;
}
}   // namespace f4m_142666e70

// @f4 0x142666f80
namespace f4m_142666f80 {
extern void FUN_142666220(void* self, uint64_t newCap);
extern void FUN_1426274d0(void* self, const uint64_t* val);

void FUN_142666f80(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x20) {
            FUN_142666220(self, nextCount);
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
}   // namespace f4m_142666f80
