// src/f4staging/f4blk_142690000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdexcept>
#include <vector>
#include <new>
#include <stdarg.h>
#include <memory>
#include <stdint.h>

// @f4 0x1426940c0
namespace f4m_1426940c0 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem_1426940c0 {
    uint8_t raw[0x448];
};

struct DynArray_1426940c0;
extern void FUN_142694580(DynArray_1426940c0* self, size_t count);
extern void FUN_142694cc0(DynArray_1426940c0* self, const Elem_1426940c0& val);
extern void FUN_142693960(Elem_1426940c0* elem);

struct DynArray_1426940c0 {
    Elem_1426940c0* m_first;
    Elem_1426940c0* m_last;
    Elem_1426940c0* m_end;
    size_t m_inlineSize;
    Elem_1426940c0 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426940c0::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x3bcbadc7f10d14ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142694580(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_142694cc0(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_142693960(&m_inlineBuf[i]);
    }
}
}   // namespace f4m_1426940c0

// @f4 0x1426941a0
namespace f4m_1426941a0 {
struct Callback1426941a0 {
    char pad000[0x258];
    char response[8];  // 258
};

// The shared empty response.
void* FUN_14267f480();

// Stand-in for bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::AccountInfoResult>, bnet::HttpResponseInfo>>.
struct HttpRequest1426941a0 {
    char pad00000[0x22648];
    Callback1426941a0* callback;  // 22648

    void* FUN_1426941a0();
};

// src: RTTI - bnet::HttpRequest<...AccountInfoResult...>, virtual function slot 5: the callback's response info,
// or the shared empty one.
void* HttpRequest1426941a0::FUN_1426941a0()
{
    if (callback != NULL)
    {
        return callback->response;
    }
    return FUN_14267f480();
}
}   // namespace f4m_1426941a0

// @f4 0x1426941c0
namespace f4m_1426941c0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_1426941c0(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_1426941c0

// @f4 0x1426941e0
namespace f4m_1426941e0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_1426941e0(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426941e0

// @f4 0x1426941f0
namespace f4m_1426941f0 {
// Counts a value down and answers 0 however it gets here: every way out of this function gives the same
// answer, so the run-down itself is all the work that is left, and what it counts down to is not returned.
// The count is asked about at each step - before spending anything, after the first two units are spent,
// and once more after the last unit is taken - and the last of those asks answers the same as the others.
// Nothing in the executable names this function and nothing refers to it, so it keeps its placeholder name.
unsigned int FUN_1426941f0(unsigned int count)
{
    if (count == 0)
    {
        return 0;
    }

    // Two units spent, each one checked as it goes.
    if (--count == 0 || --count == 0)
    {
        return 0;
    }

    if (count == 0)
    {
        return 0;
    }

    return 0;
}
}   // namespace f4m_1426941f0

// @f4 0x142694200
namespace f4m_142694200 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_142694200(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142694200

// @f4 0x142694210
namespace f4m_142694210 {
// Returns its argument unchanged.
void* FUN_142694210(void* object)
{
    return object;
}
}   // namespace f4m_142694210

// @f4 0x142694220
namespace f4m_142694220 {
// Returns its argument unchanged.
void* FUN_142694220(void* object)
{
    return object;
}
}   // namespace f4m_142694220

// @f4 0x142694230
namespace f4m_142694230 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142694230(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142694230

// @f4 0x142694240
namespace f4m_142694240 {
// Always true (a trivial override).
bool FUN_142694240()
{
    return true;
}
}   // namespace f4m_142694240

// @f4 0x142694250
namespace f4m_142694250 {
// Always true (a trivial override).
bool FUN_142694250()
{
    return true;
}
}   // namespace f4m_142694250

// @f4 0x142694260
namespace f4m_142694260 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142694260(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142694260

// @f4 0x142694270
namespace f4m_142694270 {
class TESForm {
public:
    bool FUN_142694270();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142694270()
{
    return vtable != unk08;
}
}   // namespace f4m_142694270

// @f4 0x142694280
namespace f4m_142694280 {
void FUN_14260caf0(void* apArg1);

void FUN_142694280(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_142694280

// @f4 0x1426942b0
namespace f4m_1426942b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_1426942b0(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_1426942b0

// @f4 0x1426942c0
namespace f4m_1426942c0 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_142692d60(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_1426942c0(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_142692d60(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_1426942c0

// @f4 0x142694300
namespace f4m_142694300 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142694300(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142694300

// @f4 0x142694460
namespace f4m_142694460 {
void FUN_142694460(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142694460

// @f4 0x142694470
namespace f4m_142694470 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_142694470(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_142694470

// @f4 0x142694480
namespace f4m_142694480 {
uintptr_t FUN_142694480(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace f4m_142694480

// @f4 0x142694490
namespace f4m_142694490 {
uintptr_t FUN_142694490(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace f4m_142694490

// @f4 0x1426944a0
namespace f4m_1426944a0 {
struct Element_1426944a0 {
    char data[0x448];
};
void FUN_142693960(Element_1426944a0* element);

// Destroys the element (when there is one).
inline void Destroy_1426944a0(Element_1426944a0* element)
{
    if (element) {
        FUN_142693960(element);
    }
}

// Destroys the elements of [first, last).
void FUN_1426944a0(void* allocator, Element_1426944a0* first, Element_1426944a0* last)
{
    for (; first != last; ++first) {
        Destroy_1426944a0(first);
    }
}
}   // namespace f4m_1426944a0

// @f4 0x1426944f0
namespace f4m_1426944f0 {
struct Element_142694e60 {
    char data[0x448];
};
struct Vector_142694e60 {
    Element_142694e60* first;
    Element_142694e60* last;
    Element_142694e60* end;
};

// The capacity to grow to for count 0x448-byte elements (half again, at least count).
size_t FUN_1426944f0(Vector_142694e60* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x3BCBADC7F10D14 - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}
}   // namespace f4m_1426944f0

// @f4 0x142694550
namespace f4m_142694550 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_142694550(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_142694550

// @f4 0x142694570
namespace f4m_142694570 {
// Does nothing (an empty override or callback).
void FUN_142694570()
{
}
}   // namespace f4m_142694570

// @f4 0x142694580
namespace f4m_142694580 {
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);


struct Elem_142692ed0 {
    unsigned long long storage[137];
    void FUN_142693960();
    ~Elem_142692ed0() { FUN_142693960(); }
};
typedef Elem_142692ed0 Element;
static_assert(sizeof(Element) == 0x448, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* FUN_142692ed0(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return FUN_142692ed0(begin, end, out, alloc, nullptr, tag);
}
struct Vector_142694580 {
    Element* first;
    Element* last;
    Element* limit;
    void FUN_142694580(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_142694580::FUN_142694580(size_t count) {
    Element* replacement = static_cast<Element*>(DAT_1465a34b8(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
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
}   // namespace f4m_142694580

// @f4 0x142694670
namespace f4m_142694670 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_142694e60 {
    char data[0x448];
};
struct Vector_142694e60 {
    Element_142694e60* first;
    Element_142694e60* last;
    Element_142694e60* end;
};
size_t FUN_1426944f0(Vector_142694e60* vector, size_t count);
void FUN_142694580(Vector_142694e60* vector, size_t capacity);

// Makes room for count more 0x448-byte elements (growth from FUN_1426944f0, reallocation by FUN_142694580).
void FUN_142694670(Vector_142694e60* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x3BCBADC7F10D14 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142694580(vector, FUN_1426944f0(vector, size + count));
    }
}
}   // namespace f4m_142694670

// @f4 0x142694710
namespace f4m_142694710 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_142694710 {
    uint64_t raw[0x448 / 8];
};

struct Vec_142694710 {
    Elem_142694710* first;
    Elem_142694710* last;
    Elem_142694710* end;

    void FUN_142694710();
};

void FUN_142693960(Elem_142694710* p);

// src: reasoned name (destroy and free element range)
void Vec_142694710::FUN_142694710() {
    Elem_142694710* p = first;
    if (p) {
        for (Elem_142694710* q = last; p != q; ++p) {
            if (p) {
                FUN_142693960(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_142694710

// @f4 0x1426947b0
namespace f4m_1426947b0 {
// Reports that a vector would grow beyond its maximum size.
void FUN_1426947b0()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1426947b0

// @f4 0x142694810
namespace f4m_142694810 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride448(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x448;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x448 + base;
    }
    return offset - 0x428 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace f4m_142694810

// @f4 0x142694840
namespace f4m_142694840 {
struct Object_142694840 {
    char pad00[8];
    char* member;  // 08
};

// Returns the object that holds the member at +8 (the member sits 0x448 bytes into it).
void* FUN_142694840(Object_142694840* object)
{
    return object->member - 0x448;
}
}   // namespace f4m_142694840

// @f4 0x142694850
namespace f4m_142694850 {
// Three positions in an array of uint64_t.  src: reasoned name
struct Span {
    uint64_t* first;
    uint64_t* second;
    uint64_t* third;

    int64_t FUN_142694850() const;
};

// The count from first to third, or 5 when the span is empty.
int64_t Span::FUN_142694850() const
{
    return first != second ? third - first : 5;
}
}   // namespace f4m_142694850

// @f4 0x142694870
namespace f4m_142694870 {
struct Entry_142694870 {
    char data[0x448];
};
struct Object_142694870 {
    Entry_142694870* begin;     // 00
    Entry_142694870* end;       // 08
    Entry_142694870* capacity;  // 10
};

// The capacity in entries, or 5 when the array is empty.
size_t FUN_142694870(Object_142694870* object)
{
    Entry_142694870* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 5;
}
}   // namespace f4m_142694870

// @f4 0x1426948b0
namespace f4m_1426948b0 {
// A 1096-byte element.
struct Element1096 {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
};

// FUN_1426948b0: std::vector::capacity for 1096-byte elements.  src: reasoned name (placeholder kept)
size_t FUN_1426948b0(const std::vector<Element1096>* items)
{
    return items->capacity();
}
}   // namespace f4m_1426948b0

// @f4 0x1426948e0
namespace f4m_1426948e0 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_1426948e0(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_1426948e0

// @f4 0x1426948f0
namespace f4m_1426948f0 {
struct Object_1426948f0 {
    void** begin;     // 00
    void** end;       // 08
    char pad10[8];
    size_t count;     // 18
    void* inlineData[1];  // 20
};

// The element past count: in the heap array when there is one, else in the inline storage at +0x20.
void** FUN_1426948f0(Object_1426948f0* object)
{
    void** begin = object->begin;
    size_t count = object->count;
    if (begin != object->end) {
        return &begin[count];
    }
    return &object->inlineData[count];
}
}   // namespace f4m_1426948f0

// @f4 0x142694910
namespace f4m_142694910 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void FUN_142694910(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace f4m_142694910

// @f4 0x142694930
namespace f4m_142694930 {
struct Element_142694930
{
    char data[0x448];
};

void FUN_142693960(Element_142694930* element);

struct Container_142694930
{
    void* head;                 // 0x00
    void* tail;                 // 0x08
    char pad10[8];
    unsigned __int64 count;     // 0x18
    Element_142694930 elements[1];  // 0x20

    void FUN_1426949b0();
    void FUN_142694930();
};

void Container_142694930::FUN_142694930()
{
    if (head == tail)
    {
        for (unsigned __int64 i = 0; i < count; ++i)
            FUN_142693960(&elements[i]);
    }
    else
    {
        FUN_1426949b0();
    }
    count = 0;
}
}   // namespace f4m_142694930

// @f4 0x1426949b0
namespace f4m_1426949b0 {
struct Elem_142693960
{
    uint8_t data[0x448];
    void FUN_142693960();
};

struct ElemVector_1426949b0
{
    Elem_142693960* first;  // 0x00
    Elem_142693960* last;   // 0x08

    void FUN_1426949b0();
};

void ElemVector_1426949b0::FUN_1426949b0()
{
    Elem_142693960* end = last;
    for (Elem_142693960* p = first; p != end; ++p)
    {
        if (p)
            p->FUN_142693960();
    }
    last = first;
}
}   // namespace f4m_1426949b0

// @f4 0x142694a20
namespace f4m_142694a20 {
// src: placeholder name FUN_142694a20 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_142693360(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_142693360(this, &other); }
};

void FUN_142694a20(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_142694a20

// @f4 0x142694aa0
namespace f4m_142694aa0 {
struct Elem_142694aa0
{
    char data[0x448];
};

Elem_142694aa0* FUN_1426935f0(Elem_142694aa0* elem);

class DynArray_1426940c0
{
public:
    void MigrateToDynamic(unsigned __int64 newCount);

    Elem_142694aa0* pBegin;     // 0x00
    Elem_142694aa0* pCurrent;   // 0x08
    Elem_142694aa0* pEnd;       // 0x10
    unsigned __int64 count;     // 0x18
    Elem_142694aa0 inlineData[5];   // 0x20
};

void FUN_142694670(DynArray_1426940c0* self, unsigned int n);

Elem_142694aa0* FUN_142694aa0(DynArray_1426940c0* self)
{
    if (self->pBegin != self->pCurrent)
    {
        if (self->pCurrent == self->pEnd)
            FUN_142694670(self, 1);
        if (self->pCurrent)
            FUN_1426935f0(self->pCurrent);
        self->pCurrent += 1;
        self->count = self->pCurrent - self->pBegin;
        return self->pCurrent - 1;
    }
    unsigned __int64 n = self->count;
    ++n;
    if (n > 5)
    {
        self->MigrateToDynamic(n);
        if (self->pCurrent == self->pEnd)
            FUN_142694670(self, 1);
        if (self->pCurrent)
            FUN_1426935f0(self->pCurrent);
        self->pCurrent += 1;
        self->count = self->pCurrent - self->pBegin;
        return self->pCurrent - 1;
    }
    Elem_142694aa0* p = &self->inlineData[n - 1];
    Elem_142694aa0* result;
    if (p)
        result = FUN_1426935f0(p);
    else
        result = 0;
    ++self->count;
    return result;
}
}   // namespace f4m_142694aa0

// @f4 0x142694b70
namespace f4m_142694b70 {
extern "C" void FUN_142694670(void* self, int flag);
extern "C" void FUN_1426935f0(void* self);

struct Container_142694b70 {
    uint64_t unk00;
    uint8_t* current;
    uint8_t* end;
};

extern "C" void FUN_142694b70(Container_142694b70* self)
{
    if (self->current == self->end) {
        FUN_142694670(self, 1);
    }
    if (self->current != nullptr) {
        FUN_1426935f0(self->current);
    }
    self->current += 0x448;
}
}   // namespace f4m_142694b70

// @f4 0x142694bc0
namespace f4m_142694bc0 {
void FUN_142694f10(void* apThis, const char* apFormat, va_list aArgs);

void* FUN_142694bc0(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	FUN_142694f10(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_142694bc0

// @f4 0x142694c40
namespace f4m_142694c40 {
extern void FUN_142693fd0(void* self, uint64_t newCap);
extern void FUN_1426274d0(void* self, const uint64_t* val);

void FUN_142694c40(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x5) {
            FUN_142693fd0(self, nextCount);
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
}   // namespace f4m_142694c40

// @f4 0x142694cc0
namespace f4m_142694cc0 {
// 0x448-byte element; FUN_142693360 is its copy ctor.
class Elem_FUN_142693360
{
public:
    Elem_FUN_142693360(const Elem_FUN_142693360& other);
    char data[0x448];
};

// Stand-in for the std::vector<Elem> instantiation (MSVC 2012 <vector> layout): its _Reserve
// (FUN_142694670) is not in the symbol map, so the real <vector> push_back cannot bind it.
// push_back is the verbatim VS2012 <vector> body.
class Vec_142694cc0
{
public:
    typedef Elem_FUN_142693360 value_type;

    void FUN_142694cc0(const value_type& _Val);     // push_back
    void FUN_142694670(size_t _Count);              // _Reserve

private:
    bool _Inside(const value_type* _Ptr) const
    {
        return (_Ptr < _Mylast && _Myfirst <= _Ptr);
    }
    std::_Wrap_alloc<std::allocator<value_type> > _Getal() const
    {
        return std::_Wrap_alloc<std::allocator<value_type> >();
    }

    value_type* _Myfirst;       // 0x00
    value_type* _Mylast;        // 0x08
    value_type* _Myend;         // 0x10
};

void Vec_142694cc0::FUN_142694cc0(const value_type& _Val)
{
    if (_Inside(&_Val))
    {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend)
            FUN_142694670(1);
        _Getal().construct(_Mylast, _Myfirst[_Idx]);
        ++_Mylast;
    }
    else
    {
        if (_Mylast == _Myend)
            FUN_142694670(1);
        _Getal().construct(_Mylast, _Val);
        ++_Mylast;
    }
}
}   // namespace f4m_142694cc0

// @f4 0x142694db0
namespace f4m_142694db0 {
struct _142694db0_Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall FUN_142626b60(void* v, size_t n);

struct _142694db0_Vec {
    _142694db0_Item* first;
    _142694db0_Item* last;
    _142694db0_Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0x1fffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            FUN_142626b60(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 5;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct _142694db0_Helper {
    // src: reasoned name
    static void EnsureVecCap_142694db0(_142694db0_Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void _142694db0_Helper::EnsureVecCap_142694db0(_142694db0_Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace f4m_142694db0

// @f4 0x142694e60
namespace f4m_142694e60 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_142694e60 {
    char data[0x448];
};
struct Vector_142694e60 {
    Element_142694e60* first;
    Element_142694e60* last;
    Element_142694e60* end;
};
void FUN_142694580(Vector_142694e60* vector, size_t count);

// Reserves room for count 0x448-byte elements.
void FUN_142694e60(Vector_142694e60* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x3BCBADC7F10D14) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142694580(vector, count);
    }
}
}   // namespace f4m_142694e60

// @f4 0x142694f10
namespace f4m_142694f10 {
int FUN_14259bb30(char* buffer, uint64_t size, const char* format, void* args);

class FormatBuffer_142694f10
{
public:
    int FUN_142694f10(const char* format, void* args);

    uint64_t unknown00;     // 0x00
    uint64_t length;        // 0x08
    char text[0x200];       // 0x10
};

int FormatBuffer_142694f10::FUN_142694f10(const char* format, void* args)
{
    int count = FUN_14259bb30(0, 0, format, args);
    if (count < 0)
        return count;
    count = FUN_14259bb30(text, sizeof(text), format, args);
    if (count >= 0)
    {
        uint64_t written = count;
        if (written <= 0x1ff)
        {
            length = written;
            return count;
        }
    }
    length = 0x1ff;
    return -1;
}
}   // namespace f4m_142694f10
