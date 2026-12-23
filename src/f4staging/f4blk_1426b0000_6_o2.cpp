// src/f4staging/f4blk_1426b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <string.h>

// @f4 0x1426b6100
namespace f4m_1426b6100 {
// Finds the first occurrence of the wide sequence [first2, last2) in the narrow sequence [first1, last1).
const char* FUN_1426b6100(const char* first1, const char* last1, const wchar_t* first2, const wchar_t* last2)
{
    ptrdiff_t count1 = last1 - first1;
    for (; (last2 - first2) <= count1; ++first1, --count1)
    {
        const char* mid1 = first1;
        const wchar_t* mid2 = first2;
        for (;; ++mid1, ++mid2)
        {
            if (mid2 == last2)
                return first1;
            if (!(*mid1 == *mid2))
                break;
        }
    }
    return last1;
}
}   // namespace f4m_1426b6100

// @f4 0x1426b6180
namespace f4m_1426b6180 {
// Finds the first occurrence of the wide sequence [sfirst, slast) inside [first, last).
// Returns a pointer to the match, or last when the sequence does not occur.
wchar_t* FUN_1426b6180(wchar_t* first, wchar_t* last, const wchar_t* sfirst, const wchar_t* slast)
{
    ptrdiff_t count1 = last - first;
    ptrdiff_t count2 = slast - sfirst;
    while (count2 <= count1) {
        wchar_t* mid1 = first;
        const wchar_t* mid2 = sfirst;
        for (;;) {
            if (mid2 == slast) {
                return first;
            }
            if (*mid1 != *mid2) {
                break;
            }
            ++mid1;
            ++mid2;
        }
        --count1;
        ++first;
    }
    return last;
}
}   // namespace f4m_1426b6180

// @f4 0x1426b6220
namespace f4m_1426b6220 {
extern "C" {
    void* FUN_14259b760(void* param);
}

struct TargetObject {
    void* member_0;
    void* member_8;
};

TargetObject* FUN_1426b6220(TargetObject* self, void* value) {
    self->member_0 = value;
    self->member_8 = FUN_14259b760(value);
    return self;
}
}   // namespace f4m_1426b6220

// @f4 0x1426b6270
namespace f4m_1426b6270 {
struct Pair_1426b6270 {
    uint64_t first; 
    uint64_t second; 
};

void FUN_1426b5800(Pair_1426b6270* self, Pair_1426b6270* src);

Pair_1426b6270* FUN_1426b6270(Pair_1426b6270* self, const Pair_1426b6270* rhs)
{
    Pair_1426b6270 tmp;
    tmp.first = rhs->first;
    tmp.second = rhs->second;
    FUN_1426b5800(self, &tmp);
    return self;
}
}   // namespace f4m_1426b6270

// @f4 0x1426b62a0
namespace f4m_1426b62a0 {
struct Pair_1426b62a0 {
    uint64_t first; 
    uint64_t second; 
};

void FUN_1426b58e0(Pair_1426b62a0* self, Pair_1426b62a0* src);

Pair_1426b62a0* FUN_1426b62a0(Pair_1426b62a0* self, const Pair_1426b62a0* rhs)
{
    Pair_1426b62a0 tmp;
    tmp.first = rhs->first;
    tmp.second = rhs->second;
    FUN_1426b58e0(self, &tmp);
    return self;
}
}   // namespace f4m_1426b62a0

// @f4 0x1426b62d0
namespace f4m_1426b62d0 {
struct Pair_1426b62d0 {
    uint64_t first; 
    uint64_t second; 
};

void FUN_1426b5ac0(Pair_1426b62d0* self, Pair_1426b62d0* src);

Pair_1426b62d0* FUN_1426b62d0(Pair_1426b62d0* self, const Pair_1426b62d0* rhs)
{
    Pair_1426b62d0 tmp;
    tmp.first = rhs->first;
    tmp.second = rhs->second;
    FUN_1426b5ac0(self, &tmp);
    return self;
}
}   // namespace f4m_1426b62d0

// @f4 0x1426b6300
namespace f4m_1426b6300 {
struct Pair_1426b6300 {
    uint64_t first; 
    uint64_t second; 
};

void FUN_1426b5b90(Pair_1426b6300* self, Pair_1426b6300* src);

Pair_1426b6300* FUN_1426b6300(Pair_1426b6300* self, const Pair_1426b6300* rhs)
{
    Pair_1426b6300 tmp;
    tmp.first = rhs->first;
    tmp.second = rhs->second;
    FUN_1426b5b90(self, &tmp);
    return self;
}
}   // namespace f4m_1426b6300

// @f4 0x1426b6330
namespace f4m_1426b6330 {
struct Pair_1426b6330 {
    uint64_t first; 
    uint64_t second; 
};

void FUN_1426b5c70(Pair_1426b6330* self, Pair_1426b6330* src);

Pair_1426b6330* FUN_1426b6330(Pair_1426b6330* self, const Pair_1426b6330* rhs)
{
    Pair_1426b6330 tmp;
    tmp.first = rhs->first;
    tmp.second = rhs->second;
    FUN_1426b5c70(self, &tmp);
    return self;
}
}   // namespace f4m_1426b6330

// @f4 0x1426b6360
namespace f4m_1426b6360 {
struct Pair_1426b6360 {
    uint64_t first; 
    uint64_t second; 
};

void FUN_1426b5d00(Pair_1426b6360* self, Pair_1426b6360* src);

Pair_1426b6360* FUN_1426b6360(Pair_1426b6360* self, const Pair_1426b6360* rhs)
{
    Pair_1426b6360 tmp;
    tmp.first = rhs->first;
    tmp.second = rhs->second;
    FUN_1426b5d00(self, &tmp);
    return self;
}
}   // namespace f4m_1426b6360

// @f4 0x1426b6390
namespace f4m_1426b6390 {
extern "C" void* DAT_1438bbd80;
extern "C" void* DAT_1438bbd88;
extern "C" void* FUN_1426b6100(void* begin, void* end, void* a, void* b);

struct Range_1426b5da0 {
    void* begin;
    void* end;
};

struct Result_1426b5da0 {
    void* ptr;
    void* size;
};

extern "C" Result_1426b5da0* FUN_1426b6390(Result_1426b5da0* result, Range_1426b5da0* range)
{
    uint8_t* begin = static_cast<uint8_t*>(range->begin);
    uint8_t* end = begin + reinterpret_cast<uintptr_t>(range->end);
    uint8_t* r8 = static_cast<uint8_t*>(DAT_1438bbd80);
    uint8_t* rax = static_cast<uint8_t*>(DAT_1438bbd88);
    uint8_t* r9 = r8 + reinterpret_cast<uintptr_t>(rax) * 2;
    uint8_t* found = static_cast<uint8_t*>(FUN_1426b6100(begin, end, r8, r9));
    if (found == end) {
        result->ptr = nullptr;
        result->size = nullptr;
    } else {
        result->ptr = begin;
        result->size = reinterpret_cast<void*>(found - begin);
    }
    return result;
}
}   // namespace f4m_1426b6390

// @f4 0x1426b6400
namespace f4m_1426b6400 {
struct Range
{
    uint16_t* begin;
    uint64_t count;
};

extern uint16_t* DAT_1438bbd80;
extern uint64_t DAT_1438bbd88;

uint16_t* FUN_1426b6180(uint16_t* firstBegin, uint16_t* firstEnd, uint16_t* secondBegin, uint16_t* secondEnd);

Range* FUN_1426b6400(Range* result, const Range* source)
{
    uint16_t* begin = source->begin;
    uint64_t count = source->count;
    uint16_t* otherBegin = DAT_1438bbd80;
    uint16_t* end = begin + count;
    uint64_t otherCount = DAT_1438bbd88;
    uint16_t* otherEnd = otherBegin + otherCount;
    uint16_t* mismatch = FUN_1426b6180(begin, end, otherBegin, otherEnd);
    if (mismatch == end)
    {
        result->begin = NULL;
        result->count = 0;
    }
    else
    {
        result->begin = begin;
        result->count = mismatch - begin;
    }
    return result;
}
}   // namespace f4m_1426b6400

// @f4 0x1426b64d0
namespace f4m_1426b64d0 {
struct TargetStruct {
    unsigned char pad0[0x1a5c8];
    std::atomic<uint32_t> flag;
    unsigned char pad1[0x1a658 - 0x1a5c8 - 4];
    uint64_t threshold;
    unsigned char pad2[0x1a668 - 0x1a658 - 8];
    std::atomic<uint32_t> counter;
};

void FUN_1426b64d0(TargetStruct** pp)
{
    TargetStruct* p = *pp;
    if (!p)
        return;
    p->counter.fetch_add(1);
    const uint32_t value = p->counter.load();
    if (static_cast<uint64_t>(value) < p->threshold)
        return;
    p->flag.store(1);
}
}   // namespace f4m_1426b64d0

// @f4 0x1426b6520
namespace f4m_1426b6520 {
struct Manager
{
    uint8_t unknown000[0x1a5c8];
    std::atomic<uint32_t> flag;
    uint8_t unknown1a5cc[0x8c];
    uint64_t limit;
    uint8_t unknown1a660[8];
    std::atomic<uint32_t> counter;
};

void FUN_1426b6520(Manager* manager)
{
    manager->counter.fetch_add(1);
    if (manager->counter.load() >= manager->limit)
        manager->flag.store(1);
}
}   // namespace f4m_1426b6520

// @f4 0x1426b6560
namespace f4m_1426b6560 {
// src: REASONED adds to the shared 32-bit value atomically and returns its previous value.
long AtomicAddReturningOldValue(volatile long* value, long delta) {
    return _InterlockedExchangeAdd(value, delta);
}
}   // namespace f4m_1426b6560

// @f4 0x1426b6570
namespace f4m_1426b6570 {
extern uint8_t DAT_140000000[];

uint32_t FUN_1426b6570(long* value, uint32_t delta, uint32_t mode)
{
    uint32_t result;
    switch (static_cast<int32_t>(mode)) {
    case 0:
        result = _InterlockedExchangeAdd(value, (long)delta);
        break;
    case 1:
        result = _InterlockedExchangeAdd(value, (long)delta);
        break;
    case 2:
        result = _InterlockedExchangeAdd(value, (long)delta);
        break;
    case 3:
        result = _InterlockedExchangeAdd(value, (long)delta);
        break;
    case 4:
        result = _InterlockedExchangeAdd(value, (long)delta);
        break;
    case 5:
        result = _InterlockedExchangeAdd(value, (long)delta);
        break;
    default:
        result = 0;
        break;
    }
    return result;
}
}   // namespace f4m_1426b6570

// @f4 0x1426b65c0
namespace f4m_1426b65c0 {
// Reads the value atomically.
long FUN_1426b65c0(volatile long* value)
{
    return _InterlockedOr(value, 0);
}
}   // namespace f4m_1426b65c0

// @f4 0x1426b65d0
namespace f4m_1426b65d0 {
// FUN_1426b65d0: atomic load helper.
__forceinline static long FUN_1426b65d0(std::atomic<long>* p, std::memory_order o){ return p->load(o); }
__forceinline static long lb(std::atomic<long>* p, std::memory_order o){ return p->load(o); }
__forceinline static long lc(std::atomic<long>* p, std::memory_order o){ return p->load(o); }

long caller(long* ptr, std::memory_order mode)
{
    std::atomic<long>* ap = (std::atomic<long>*)ptr;
    switch (mode)
    {
    case 0:  return FUN_1426b65d0(ap, mode);
    case 1:
    case 2:  return lb(ap, mode);
    case 5:  return lc(ap, mode);
    default: return 0;
    }
}
}   // namespace f4m_1426b65d0

// @f4 0x1426b6620
namespace f4m_1426b6620 {
// Object whose second field is read by the accessor below.
struct Unk1426b6620Obj {
    void* unk00;
    uint64_t unk08;
};

// Returns the 64-bit value stored at offset 8 of the object.
uint64_t FUN_1426b6620(Unk1426b6620Obj* obj) {
    return obj->unk08;
}
}   // namespace f4m_1426b6620

// @f4 0x1426b6630
namespace f4m_1426b6630 {
struct Optional_1426b6630 {
    uint32_t value;  // 00
    bool set;        // 04
};

// Assigns the value and marks it set.
Optional_1426b6630* FUN_1426b6630(Optional_1426b6630* optional, const uint32_t* value)
{
    if (optional->set) {
        optional->value = *value;
    } else {
        optional->value = *value;
        optional->set = true;
    }
    return optional;
}
}   // namespace f4m_1426b6630

// @f4 0x1426b6650
namespace f4m_1426b6650 {
struct Optional_1426b6630 {
    uint32_t value;  // 00
    bool set;        // 04
};

// Assigns the value and marks it set.
Optional_1426b6630* FUN_1426b6650(Optional_1426b6630* optional, const uint32_t* value)
{
    if (optional->set) {
        optional->value = *value;
    } else {
        optional->value = *value;
        optional->set = true;
    }
    return optional;
}
}   // namespace f4m_1426b6650

// @f4 0x1426b6670
namespace f4m_1426b6670 {
struct StringSource_1426b6670 {
    const char* text;             
    const char* fallbackText;     
    uint64_t unk10;               
    uint64_t unk18;               
    char inlineBuffer[1];         
};

struct StringView_1426b6670 {
    const char* text;
    uint64_t length;
};

void FUN_1426d94c0(void* a, void* b, void* c, StringView_1426b6670* view);

void FUN_1426b6670(void* a, void* b, void* c, StringSource_1426b6670* source)
{
    StringView_1426b6670 view;
    StringView_1426b6670 copy;
    uint64_t length = source->unk18;
    const char* text = source->text;
    if (text == source->fallbackText)
        text = (const char*)&source->inlineBuffer;
    view.text = text;
    view.length = length;
    copy = view;
    FUN_1426d94c0(a, b, c, &copy);
}
}   // namespace f4m_1426b6670

// @f4 0x1426b6760
namespace f4m_1426b6760 {
struct Storage_1426b6760
{
    Storage_1426b6760() { memset(this, 0, offsetof(Storage_1426b6760, owned) + sizeof(owned)); current = begin; }
    ~Storage_1426b6760();

    char* begin;        // 0x00
    char* current;      // 0x08
    char* limit;        // 0x10
    char* end;          // 0x18
    bool owned;         // 0x20
};

struct Buffer_1426b6760
{
    Buffer_1426b6760(const char* string);

    Storage_1426b6760 storage;
};

size_t FUN_14259b760(const char* string);
void FUN_1426b8440(Buffer_1426b6760* buffer, const char* data, size_t size);

Buffer_1426b6760::Buffer_1426b6760(const char* string)
{
    FUN_1426b8440(this, string, FUN_14259b760(string) + 1);
}
}   // namespace f4m_1426b6760

// @f4 0x1426b6800
namespace f4m_1426b6800 {
void FUN_142645050(void* self);

struct Buffer_1426b6800
{
    void* first;
    void* last;
    void* end;
    Buffer_1426b6800() : first(0), last(0), end(0) {}
    ~Buffer_1426b6800();
};

struct Obj_1426b6800
{
    Buffer_1426b6800 buffer;
    void* extra;
    short flags;
    Obj_1426b6800();
};

Obj_1426b6800::Obj_1426b6800() : extra(0), flags(0)
{
    buffer.last = buffer.first;
    FUN_142645050(this);
}
}   // namespace f4m_1426b6800

// @f4 0x1426b68b0
namespace f4m_1426b68b0 {
void FUN_142645050(void* self);

struct Buffer_1426b68b0
{
    void* first;
    void* last;
    void* end;
    Buffer_1426b68b0() : first(0), last(0), end(0) {}
    ~Buffer_1426b68b0();
};

struct Obj_1426b68b0
{
    Buffer_1426b68b0 buffer;
    void* extra;
    short flags;
    Obj_1426b68b0();
};

Obj_1426b68b0::Obj_1426b68b0() : extra(0), flags(0)
{
    buffer.last = buffer.first;
    FUN_142645050(this);
}
}   // namespace f4m_1426b68b0

// @f4 0x1426b6920
namespace f4m_1426b6920 {
// src: RTTI -- bnet::HttpTransport vftables at 0x14306ea78 (Job) and
// 0x14306eab0 (_impl::Observable<AsyncOperation, BNetError>) identify this ctor.
extern "C" {
    extern char DAT_14306ea78[];
    extern char DAT_14306eab0[];
}

namespace FUN_142642770 {
    struct Base { void* vft; Base() throw(...); };
}
namespace FUN_1425fbc90 {
    struct Obs { void* vft; void* ptr; Obs() throw(...); };
}

struct Src2 { void* p0; void* p1; };
struct Src3 { void* p0; };
struct Src4 {
    void* p0;
    unsigned char flag;
    char pad[7];
    ~Src4() throw(...) { if (flag) flag = 0; }
};

typedef void (*PFN)(void*, void*);

// Empty throwing destructors supply the EH try-level frame and the two landing-pad
// nops after the base and member constructors.
struct GMem { ~GMem() throw(...); };

namespace FUN_1426b6920 {
struct HttpTransport : FUN_142642770::Base {
    GMem m_g1;
    char  m_pad0[0x10 - sizeof(GMem)];
    FUN_1425fbc90::Obs m_obs;
    GMem m_g2;
    char  m_pad1[0x1c - sizeof(GMem)];
    unsigned char m_f0;
    char  m_pad2[3];
    void* m_a0;
    void* m_a1;
    void* m_b0;
    unsigned char m_f1;
    char  m_pad3[7];
    void* m_c0;
    unsigned char m_f2;
    HttpTransport(Src2*, Src3*, Src4);
};
}

FUN_1426b6920::HttpTransport::HttpTransport(Src2* a2, Src3* a3, Src4 a4)
    : Base()
{
    this->vft = DAT_14306ea78;
    m_obs.vft = DAT_14306eab0;
    m_f0 = 0;
    m_a0 = a2->p0;
    m_a1 = a2->p1;
    a2->p0 = 0;
    a2->p1 = 0;
    m_b0 = a3->p0;
    m_f1 = 0;
    m_f2 = a4.flag;
    if (a4.flag != 0)
        m_c0 = a4.p0;
    void* p = m_a0;
    PFN* vt = *(PFN**)p;
    vt[8](p, m_obs.ptr);
}
}   // namespace f4m_1426b6920

// @f4 0x1426b69f0
namespace f4m_1426b69f0 {
struct OptionalTimeout
{
    int64_t duration;
    uint8_t hasValue;

    ~OptionalTimeout()
    {
        if (hasValue != 0)
            hasValue = 0;
    }
};

struct OptionalRaw
{
    int64_t duration;
    uint8_t hasValue;
};

extern char DAT_14306ead0[];
extern char DAT_14306eb08[];

void FUN_1426b6920(void*, void*, void*, void*);

void* FUN_1426b69f0(void* self, void* request, void* onOperationCompleted, OptionalTimeout timeout)
{
    OptionalRaw accum;
    accum.hasValue = timeout.hasValue;
    if (accum.hasValue != 0)
        accum.duration = timeout.duration;

    FUN_1426b6920(self, request, onOperationCompleted, &accum);

    ((void**)self)[0] = &DAT_14306ead0;
    *(void**)((uint8_t*)self + 0x18) = &DAT_14306eb08;

    int zero = 0;
    *(uint64_t*)((uint8_t*)self + 0x78) = 0;
    _InterlockedExchange((long*)((uint8_t*)self + 0x80), zero);
    *((uint8_t*)self + 0x84) = 0;
    _InterlockedExchange((long*)((uint8_t*)self + 0x88), zero);
    _InterlockedExchange((long*)((uint8_t*)self + 0x8c), zero);
    *(uint32_t*)((uint8_t*)self + 0x90) = 0;
    *(uint64_t*)((uint8_t*)self + 0x98) = 0;
    *(uint64_t*)((uint8_t*)self + 0xa0) = 0;
    *(uint64_t*)((uint8_t*)self + 0xa8) = 0;
    *(uint64_t*)((uint8_t*)self + 0xb0) = 0;
    *(uint64_t*)((uint8_t*)self + 0x1058) = 0;
    *(uint64_t*)((uint8_t*)self + 0x1060) = 0;
    *(uint64_t*)((uint8_t*)self + 0x1068) = 0;
    *(uint64_t*)((uint8_t*)self + 0x1070) = 0;
    *(uint64_t*)((uint8_t*)self + 0x3018) = 0;
    *(uint64_t*)((uint8_t*)self + 0x3020) = 0xa2;
    *(uint32_t*)((uint8_t*)self + 0x3028) = 0xffffffff;

    return self;
}
}   // namespace f4m_1426b69f0

// @f4 0x1426b6ae0
namespace f4m_1426b6ae0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1426b6ae0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426b6ae0

// @f4 0x1426b6b10
namespace f4m_1426b6b10 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1426b6b10(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426b6b10

// @f4 0x1426b6b40
namespace f4m_1426b6b40 {
struct OwnedBlock
{
    void* data;       
    void* end;        
    void* unk10;      
    void* capacity;   
};

extern void (*DAT_1465a34c0)(void*);

void FUN_1426b6b40(OwnedBlock* block)
{
    if (block->data != block->end)
        block->end = block->data;
    block->capacity = nullptr;
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->end = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_1426b6b40

// @f4 0x1426b6b90
namespace f4m_1426b6b90 {
extern void (*DAT_1465a34c0)(void*);

struct Buffer
{
    char* begin;
    char* end;
    char* capacityEnd;
    size_t position;
};

void FUN_1426b6b90(Buffer* buffer)
{
    if (buffer->begin != buffer->end)
        buffer->end = buffer->begin;
    buffer->position = 0;
    if (buffer->begin)
    {
        DAT_1465a34c0(buffer->begin);
        buffer->begin = 0;
        buffer->end = 0;
        buffer->capacityEnd = 0;
    }
}
}   // namespace f4m_1426b6b90

// @f4 0x1426b6be0
namespace f4m_1426b6be0 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void FUN_1426b6be0(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        DAT_1465a34c0(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace f4m_1426b6be0

// @f4 0x1426b6c30
namespace f4m_1426b6c30 {
extern void (*DAT_1465a34c0)(void* pBlock);
void FUN_142681d20(void* pObject);

struct ChannelSet
{
    void* pFirst;

    ~ChannelSet() { FUN_142681d20(this); }
};

struct BlockArray
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;

    ~BlockArray()
    {
        if (pBegin)
        {
            DAT_1465a34c0(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCapacity = 0;
        }
    }
};

struct PendingList
{
    char* pBegin;
    char* pEnd;
    char* pCapacity;
    uint64_t ulCount;

    ~PendingList()
    {
        if (pBegin != pEnd)
            pEnd = pBegin;
        ulCount = 0;
        if (pBegin)
        {
            DAT_1465a34c0(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCapacity = 0;
        }
    }
};

struct ChannelBlock
{
    BlockArray kBlocks;
    uint8_t ucData[0x17b8 - sizeof(BlockArray)];
    ChannelSet kChannels;
};

class FUN_1426b6c30
{
public:
    ~FUN_1426b6c30();

    uint8_t ucHeader[0x230];
    PendingList kPending;
    uint8_t ucMiddle[0x650 - 0x230 - sizeof(PendingList)];
    ChannelBlock kBlock;
};

FUN_1426b6c30::~FUN_1426b6c30()
{
}
}   // namespace f4m_1426b6c30

// @f4 0x1426b6ce0
namespace f4m_1426b6ce0 {
extern char DAT_14306ea78[],DAT_14306eab0[],DAT_14304dc58[],DAT_14304dad0[];
extern void FUN_1425fc630(void*);
extern void FUN_142642790(void*);
struct TransportState {unsigned __int64 field00,field08,field10,field18,field20; long active;};
extern TransportState* FUN_1426d8cc0(void*);
struct JobStorage {void* vtable; unsigned __int64 field08,field10; ~JobStorage(){FUN_142642790(this);}};
struct AsyncStorage {void* vtable; ~AsyncStorage(){vtable=DAT_14304dad0;}};
struct ObservableStorage:AsyncStorage {unsigned __int64 field08,field10,field18,field20; ~ObservableStorage(){vtable=DAT_14304dc58;FUN_1425fc630(this);}};
struct ActiveFlag {bool active; ~ActiveFlag(){if(active)active=false;}};
struct CallbackHandle {void* pointer; void(*destroy)(void*); ~CallbackHandle(){if(destroy)destroy(pointer);pointer=0;}};
class FUN_1426b6ce0:public JobStorage {public:ObservableStorage operation; unsigned field40; ActiveFlag observerActive; CallbackHandle callback; unsigned __int64 field58; bool registered; unsigned __int64 field68; ActiveFlag requestActive; ~FUN_1426b6ce0();};
// src: RTTI HttpTransport destructor, 0x1426b6ce0
FUN_1426b6ce0::~FUN_1426b6ce0(){vtable=DAT_14306ea78;operation.vtable=DAT_14306eab0;if(registered){_InterlockedExchange(&FUN_1426d8cc0(this)->active,0);registered=false;}}
}   // namespace f4m_1426b6ce0

// @f4 0x1426b6d90
namespace f4m_1426b6d90 {
extern char DAT_14306ead0[],DAT_14306eb08[];
extern void FUN_1425fc630(void*);
extern void FUN_1426b6ce0(void*);
extern void (*DAT_1465a34c0)(void*);
struct OperationView {void* vtable; unsigned __int64 field08,field10,field18,field20;};
struct HttpStorage {void* vtable;unsigned __int64 field08,field10;OperationView operation;unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; ~HttpStorage(){FUN_1426b6ce0(this);}};
struct ByteBuffer {char* begin;char* end;char* capacity;unsigned __int64 count;~ByteBuffer(){if(begin!=end)end=begin;count=0;if(begin){DAT_1465a34c0(begin);begin=0;end=0;capacity=0;}}};
class FUN_1426b6d90:public HttpStorage {public:ByteBuffer incoming;char transferBuffer[4000];ByteBuffer outgoing;~FUN_1426b6d90();};
// src: RTTI WinHttpTransport destructor, 0x1426b6d90
FUN_1426b6d90::~FUN_1426b6d90(){vtable=DAT_14306ead0;operation.vtable=DAT_14306eb08;FUN_1425fc630(&operation);}
}   // namespace f4m_1426b6d90

// @f4 0x1426b6e60
namespace f4m_1426b6e60 {
__int64 FUN_14259b760(const void* apString);
void FUN_1426b8440(void* apThis, const void* apString, __int64 aiLength);

void* FUN_1426b6e60(void* apThis, const void* apString)
{
	FUN_1426b8440(apThis, apString, FUN_14259b760(apString) + 1);
	return apThis;
}
}   // namespace f4m_1426b6e60

// @f4 0x1426b6ed0
namespace f4m_1426b6ed0 {
void FUN_1426b6ce0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426b6ed0(void* apArg1, int apArg2)
{
    FUN_1426b6ce0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426b6ed0

// @f4 0x1426b6f00
namespace f4m_1426b6f00 {
void FUN_1426b6d90(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426b6f00(void* apArg1, int apArg2)
{
    FUN_1426b6d90(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426b6f00

// @f4 0x1426b6f30
namespace f4m_1426b6f30 {
extern "C" __declspec(dllimport) int __stdcall WinHttpCloseHandle(void* handle);
extern "C" __declspec(dllimport) uint32_t __stdcall GetLastError();

struct Cls_1426b6f30 {
    uint8_t unk00[0x78];
    void* handle;
    volatile long flag80;
    uint8_t unk84[0x8];
    volatile long flag8c;
    uint32_t err90;
};

extern "C" void FUN_1426b6f30(Cls_1426b6f30* self)
{
    if (self->handle == nullptr) {
        return;
    }
    long prev = _InterlockedExchange(&self->flag80, 1);
    if (prev != 0) {
        return;
    }
    if (WinHttpCloseHandle(self->handle)) {
        return;
    }
    uint32_t err = GetLastError();
    if (self->err90 == 0 && err != 0) {
        self->err90 = err;
        FUN_1426b6f30(self);
    }
    _InterlockedExchange(&self->flag8c, 0);
}
}   // namespace f4m_1426b6f30
