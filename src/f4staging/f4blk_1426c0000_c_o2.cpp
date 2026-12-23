// src/f4staging/f4blk_1426c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <vector>
#include <new>

// @f4 0x1426cc090
namespace f4m_1426cc090 {
struct _1426cc090_Holder {
    uint32_t* myfirst;
    uint32_t* mylast;
    uint32_t* myend;
    size_t count;
    uint32_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall FUN_142598c40(_1426cc090_Holder* self, size_t n);
extern "C" void __fastcall FUN_142598e00(_1426cc090_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _1426cc090_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x3fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142598c40(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint32_t* ptr = &items[i];
        uint32_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                FUN_142598e00(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                FUN_142598e00(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace f4m_1426cc090

// @f4 0x1426cc240
namespace f4m_1426cc240 {
void FUN_142606550(void* result, void* a, void* b, void* c, uint32_t d);

// Calls FUN_142606550 with a zero last argument and returns the result.
void* FUN_1426cc240(void* result, void* a, void* b, void* c)
{
    FUN_142606550(result, a, b, c, 0);
    return result;
}
}   // namespace f4m_1426cc240

// @f4 0x1426cc280
namespace f4m_1426cc280 {
void FUN_14257a230(void* apThis);

void* FUN_1426cc280(void* apThis)
{
	FUN_14257a230(apThis);
	return apThis;
}
}   // namespace f4m_1426cc280

// @f4 0x1426cc2a0
namespace f4m_1426cc2a0 {
struct FUN_1426cc2a0_Object;

void FUN_142673c00(FUN_1426cc2a0_Object* object);

// Constructor wrapper: runs the base initialisation and returns the object.
FUN_1426cc2a0_Object* FUN_1426cc2a0(FUN_1426cc2a0_Object* object)
{
    FUN_142673c00(object);
    return object;
}
}   // namespace f4m_1426cc2a0

// @f4 0x1426cc2c0
namespace f4m_1426cc2c0 {
void FUN_142612520(void* apThis);

void* FUN_1426cc2c0(void* apThis)
{
	FUN_142612520(apThis);
	return apThis;
}
}   // namespace f4m_1426cc2c0

// @f4 0x1426cc2e0
namespace f4m_1426cc2e0 {
void FUN_1426715f0(void* apThis);

void* FUN_1426cc2e0(void* apThis)
{
	FUN_1426715f0(apThis);
	return apThis;
}
}   // namespace f4m_1426cc2e0

// @f4 0x1426cc300
namespace f4m_1426cc300 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" uint64_t FUN_1426cc300(TargetStruct* self)
{
    uint64_t rdx = self->unk00;
    uint64_t rax = self->unk18;

    if (rdx != self->unk08)
    {
        return (rdx + (rax - 1) * 4);
    }

    return (uintptr_t)self + (rax + 7) * 4;
}
}   // namespace f4m_1426cc300

// @f4 0x1426cc320
namespace f4m_1426cc320 {
struct WordRange
{
    uint32_t* begin;
    uint32_t* end;

    uint32_t* FUN_1426cc320() const;
};

uint32_t* WordRange::FUN_1426cc320() const
{
    return end - 1;
}
}   // namespace f4m_1426cc320

// @f4 0x1426cc330
namespace f4m_1426cc330 {
// A contiguous buffer described by its live range and its allocation.
typedef struct {
    char* begin;
    char* end;
    char* allocationEnd;
} ArrayBuffer;

// FUN_1426cc330
// Returns the element capacity of the buffer; an empty buffer reports a minimum of eight.
ptrdiff_t FUN_1426cc330(ArrayBuffer* buffer)
{
    if (buffer->begin != buffer->end)
        return (buffer->allocationEnd - buffer->begin) >> 2;
    return 8;
}
}   // namespace f4m_1426cc330

// @f4 0x1426cc350
namespace f4m_1426cc350 {
// Three positions in an array of uint64_t.  src: reasoned name
struct Span {
    uint64_t* first;
    uint64_t* second;
    uint64_t* third;

    int64_t FUN_1426cc350() const;
};

// The count from first to third, or 8 when the span is empty.
int64_t Span::FUN_1426cc350() const
{
    return first != second ? third - first : 8;
}
}   // namespace f4m_1426cc350

// @f4 0x1426cc370
namespace f4m_1426cc370 {
// Three positions in an array of uint32_t.  src: reasoned name
struct Span {
    uint32_t* first;
    uint32_t* second;
    uint32_t* third;

    int64_t FUN_1426cc370() const;
};

// The count from first to third, or 8 when the span is empty.
int64_t Span::FUN_1426cc370() const
{
    return first != second ? third - first : 8;
}
}   // namespace f4m_1426cc370

// @f4 0x1426cc390
namespace f4m_1426cc390 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_1426cc390(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_1426cc390

// @f4 0x1426cc3a0
namespace f4m_1426cc3a0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" uint64_t FUN_1426cc3a0(TargetStruct* self)
{
    uint64_t rdx = self->unk00;
    uint64_t rax = self->unk18;

    if (rdx != self->unk08)
    {
        return (rdx + rax * 8);
    }

    return (uintptr_t)self + (rax + 4) * 8;
}
}   // namespace f4m_1426cc3a0

// @f4 0x1426cc3c0
namespace f4m_1426cc3c0 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void FUN_1426cc3c0(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace f4m_1426cc3c0

// @f4 0x1426cc3e0
namespace f4m_1426cc3e0 {
// Clears the output value when one is given.
void FUN_1426cc3e0(void* object, uint32_t* result)
{
    if (result) {
        *result = 0;
    }
}
}   // namespace f4m_1426cc3e0

// @f4 0x1426cc3f0
namespace f4m_1426cc3f0 {
// Returns the record's leading word.
void* FUN_1426cc3f0(void** record)
{
    return *record;
}
}   // namespace f4m_1426cc3f0

// @f4 0x1426cc400
namespace f4m_1426cc400 {
// A uint32 vector with room for eight values inline.
struct SmallIndexVector;
void FUN_1425c2130(SmallIndexVector* vector, uint64_t extra);

struct SmallIndexVector {
    uint32_t* FUN_1426cc400();

    uint32_t* PushHeap() {
        if (end == capacityEnd) {
            FUN_1425c2130(this, 1);
        }
        new (end) uint32_t(0);
        ++end;
        count = end - begin;
        return end - 1;
    }

    uint32_t* begin;
    uint32_t* end;
    uint32_t* capacityEnd;
    uint64_t count;
    uint32_t inlineData[8];
};

void FUN_1425c2130(SmallIndexVector* vector, uint64_t extra);
void FUN_1426cbeb0(SmallIndexVector* vector, uint64_t needed);

// Appends a zero and returns it.
uint32_t* SmallIndexVector::FUN_1426cc400() {
    if (begin != end) {
        return PushHeap();
    }
    uint64_t needed = count + 1;
    if (needed > 8) {
        FUN_1426cbeb0(this, needed);
        return PushHeap();
    }
    uint32_t* value = new (&inlineData[needed - 1]) uint32_t(0);
    ++count;
    return value;
}
}   // namespace f4m_1426cc400

// @f4 0x1426cc4a0
namespace f4m_1426cc4a0 {
struct Vector_1426cc4a0 {
    uint32_t* first;
    uint32_t* last;
    uint32_t* end;
};
void FUN_1425c2130(Vector_1426cc4a0* vector, size_t count);

// Appends a zero, growing the vector by one when it is full.
void FUN_1426cc4a0(Vector_1426cc4a0* vector)
{
    if (vector->last == vector->end) {
        FUN_1425c2130(vector, 1);
    }
    uint32_t* slot = vector->last;
    if (slot) {
        *slot = 0;
    }
    ++vector->last;
}
}   // namespace f4m_1426cc4a0

// @f4 0x1426cc4f0
namespace f4m_1426cc4f0 {
extern void FUN_1426cbfa0(void* self, uint64_t newCap);
extern void FUN_1426274d0(void* self, const uint64_t* val);

void FUN_1426cc4f0(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x8) {
            FUN_1426cbfa0(self, nextCount);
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
}   // namespace f4m_1426cc4f0

// @f4 0x1426cc570
namespace f4m_1426cc570 {
extern "C" void FUN_1426cc090(void* self, uint64_t count);
extern "C" void FUN_14259a850(void* self, void* value);

struct Cls_1426cc570 {
    uint32_t* begin;
    uint32_t* end;
    uint8_t unk10[8];
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" void FUN_1426cc570(Cls_1426cc570* self, uint32_t* value)
{
    uint32_t* rax = self->end;
    if (self->begin != rax) {
        FUN_14259a850(self, value);
    } else {
        uint64_t count = self->unk18 + 1;
        if (count > 8U) {
            FUN_1426cc090(self, count);
            FUN_14259a850(self, value);
        } else {
            uint32_t* slot = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x1c) + count;
            if (slot != nullptr) {
                *slot = *value;
            }
            ++self->unk18;
            return;
        }
    }
    int64_t diff = reinterpret_cast<int64_t>(self->end) - reinterpret_cast<int64_t>(self->begin);
    self->unk18 = static_cast<uint64_t>(diff >> 2);
}
}   // namespace f4m_1426cc570

// @f4 0x1426cc5f0
namespace f4m_1426cc5f0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426cc5f0 {
    char data[0x4];
};
struct Vector_1426cc5f0 {
    Element_1426cc5f0* first;
    Element_1426cc5f0* last;
    Element_1426cc5f0* end;
};
void FUN_1425c2090(Vector_1426cc5f0* vector, size_t count);

// Reserves room for count 0x4-byte elements.
inline void Reserve_1426cc5f0(Vector_1426cc5f0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x3FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1425c2090(vector, count);
    }
}

// Grows the vector when count exceeds its capacity (8 when empty).
void FUN_1426cc5f0(Vector_1426cc5f0* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 8;
    if (count > capacity) {
        Reserve_1426cc5f0(vector, count);
    }
}
}   // namespace f4m_1426cc5f0

// @f4 0x1426cc650
namespace f4m_1426cc650 {
struct _1426cc650_Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall FUN_142626b60(void* v, size_t n);

struct _1426cc650_Vec {
    _1426cc650_Item* first;
    _1426cc650_Item* last;
    _1426cc650_Item* end;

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
        size_t minCap = (first != last) ? Cap() : 8;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct _1426cc650_Helper {
    // src: reasoned name
    static void EnsureVecCap_1426cc650(_1426cc650_Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void _1426cc650_Helper::EnsureVecCap_1426cc650(_1426cc650_Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace f4m_1426cc650

// @f4 0x1426cc820
namespace f4m_1426cc820 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void FUN_1426cc820(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1426cc820

// @f4 0x1426cc830
namespace f4m_1426cc830 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void FUN_1426cc830(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1426cc830

// @f4 0x1426ccf40
namespace f4m_1426ccf40 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_1426842c0(Url* url, const char* text, char separator);
void FUN_142684860(Url* url, const char* segment);

namespace bnet
{
namespace Entitlements
{
class SearchParameters;
}
}

void FUN_1426ccba0(Url* url, const bnet::Entitlements::SearchParameters& parameters);

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text, char separator) { FUN_1426842c0(this, text, separator); }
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
namespace Entitlements
{
namespace EntitlementsUtil
{
// src: PDB 1.10.155 0x1426ccf40
Url BuildDenuvoSearchUrl(const char* basePath, const char* segment, const SearchParameters& parameters)
{
    Url url(basePath, '&');
    FUN_142684860(&url, segment);
    FUN_1426ccba0(&url, parameters);
    return url;
}
}
}
}
}   // namespace f4m_1426ccf40

// @f4 0x1426ccfb0
namespace f4m_1426ccfb0 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_1426842c0(Url* url, const char* text, char separator);

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text, char separator) { FUN_1426842c0(this, text, separator); }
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
namespace Entitlements
{
class SearchParameters;
}
}

void FUN_1426ccba0(Url* url, const bnet::Entitlements::SearchParameters& parameters);

namespace bnet
{
namespace Entitlements
{
namespace EntitlementsUtil
{
// src: PDB 1.10.155 0x1426ccfb0
Url BuildDenuvoSearchUrl(const char* basePath, const SearchParameters& parameters)
{
    Url url(basePath, '&');
    FUN_1426ccba0(&url, parameters);
    return url;
}
}
}
}
}   // namespace f4m_1426ccfb0
