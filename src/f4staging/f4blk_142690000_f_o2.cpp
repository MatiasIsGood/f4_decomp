// src/f4staging/f4blk_142690000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x14269f060
namespace f4m_14269f060 {
uint64_t FUN_14269ee10(uint64_t, uint64_t, uint64_t);

uint64_t FUN_14269f060(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    localState1.value1 = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    localState1.value2 = value3;
    const uint64_t callResult1 = FUN_14269ee10(arg1, arg2, reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace f4m_14269f060

// @f4 0x14269f0a0
namespace f4m_14269f0a0 {
// A bnet string value (bnet::_impl::_detail::FixedString storage), built from a pointer and a length and returned by value.
struct Buffer_14269f0a0
{
    void* first;
    void* last;
    void* end;
    Buffer_14269f0a0() : first(0), last(0), end(0) {}
    ~Buffer_14269f0a0();
};

struct String_14269f0a0
{
    Buffer_14269f0a0 buffer;
    void* extra;
    char flags;
    String_14269f0a0(const char* text, unsigned __int64 length) : extra(0), flags(0)
    {
        buffer.last = buffer.first;
        FUN_1425bf7b0(text, length);
    }
    void FUN_1425bf7b0(const char* text, unsigned __int64 length); // FixedString::Append
};

struct View_14269f0a0
{
    const char* text;
    unsigned __int64 length;
    String_14269f0a0 FUN_14269f0a0() const;
};

String_14269f0a0 View_14269f0a0::FUN_14269f0a0() const
{
    return String_14269f0a0(text, length);
}
}   // namespace f4m_14269f0a0

// @f4 0x14269f1d0
namespace f4m_14269f1d0 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void FUN_14269f1d0(ArrayBuffer* buffer)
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
}   // namespace f4m_14269f1d0

// @f4 0x14269f220
namespace f4m_14269f220 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14269f220(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14269f220

// @f4 0x14269f290
namespace f4m_14269f290 {
// An element of the owner's table; each one points back at the owner's shared value.
struct UnkEntry1426
{
    unsigned char ucPad[0x40];  // 0x00
    void* pShared;              // 0x40
};

// A counted table of entries.
struct UnkTable1426
{
    unsigned __int64 unk00;       // 0x00
    unsigned __int64 uiCount;     // 0x08
    UnkEntry1426* pEntries;       // 0x10

    UnkEntry1426* begin() { return pEntries; }
    UnkEntry1426* end() { return pEntries + uiCount; }

    void FUN_1426a0730(void* const* appShared, void* apArg);
};

class UnkOwner1426
{
public:
    void FUN_14269f290(void* apArg);

    unsigned char ucPad[0x28];  // 0x00
    UnkTable1426 kTable;        // 0x28
    void* pShared;              // 0x40
};

// src: PC_PDB_2019 0x14269f290
void UnkOwner1426::FUN_14269f290(void* apArg)
{
    kTable.FUN_1426a0730(&pShared, apArg);
    for (UnkEntry1426* pIter = kTable.begin(), *pEnd = kTable.end(); pIter != pEnd; ++pIter)
        pIter->pShared = pShared;
}
}   // namespace f4m_14269f290

// @f4 0x14269f300
namespace f4m_14269f300 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 999;
    }

    void FUN_14269f300(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[1000];
};

void FixedString::FUN_14269f300(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_14269f300

// @f4 0x14269f540
namespace f4m_14269f540 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem_14269f540 { uint64_t v[2]; };

struct DynArray_14269f540;
extern void FUN_1426a0500(DynArray_14269f540* self, size_t count);
extern void FUN_1426a05a0(DynArray_14269f540* self, size_t count);

static inline void Construct_14269f540(Elem_14269f540* dst, const Elem_14269f540& src) { new (dst) Elem_14269f540(src); }

struct DynArray_14269f540 {
    Elem_14269f540* m_first;
    Elem_14269f540* m_last;
    Elem_14269f540* m_end;
    size_t m_inlineSize;
    Elem_14269f540 m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_14269f540::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xfffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426a0500(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem_14269f540& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                FUN_1426a05a0(this, 1);
            }
            Construct_14269f540(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                FUN_1426a05a0(this, 1);
            }
            Construct_14269f540(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace f4m_14269f540

// @f4 0x14269f780
namespace f4m_14269f780 {
struct Object_14269f780
{
    unsigned char m0; // +0x0
};

struct StackObj20_14269f780
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern const char DAT_142c937f4[];

extern "C" void* FUN_14259b740(const char*);
extern "C" int FUN_14259b790(void*, const char*, void*);
extern "C" int FUN_14269fcc0(void*, void*, void*, int);

int FUN_14269f780(void* apArg1, void* apArg2, Object_14269f780* apArg3)
{
    StackObj20_14269f780 tmp;
    tmp.m0 = 0;
    tmp.m8 = 0;
    int result = FUN_14269fcc0(apArg1, apArg2, &tmp, 5);
    if (result == 0)
    {
        apArg3->m0 = (tmp.m8 == FUN_14259b740(DAT_142c937f4) && FUN_14259b790(tmp.m0, DAT_142c937f4, tmp.m8) == 0) ? 1 : 0;
    }
    return result;
}
}   // namespace f4m_14269f780

// @f4 0x14269fb10
namespace f4m_14269fb10 {
void FUN_14269fb20(void*, void*, void*, int);

void FUN_14269fb10(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14269fb20(apArg1, apArg2, apArg3, 1);
}
}   // namespace f4m_14269fb10

// @f4 0x14269fe80
namespace f4m_14269fe80 {
struct Pair_14269fe80 {
    void* a;
    void* b;
};
void* FUN_14269fcc0(void* object, void* key, Pair_14269fe80* out, uint32_t kind);

// Runs FUN_14269fcc0 for kind 4 into a cleared pair, then copies it out, returning its result.
void* FUN_14269fe80(void* object, void* key, Pair_14269fe80* out)
{
    Pair_14269fe80 result = {};
    void* found = FUN_14269fcc0(object, key, &result, 4);
    *out = result;
    return found;
}
}   // namespace f4m_14269fe80

// @f4 0x14269fec0
namespace f4m_14269fec0 {
// A range given by its two ends.
struct Range {
    Range() : first(0), last(0) {}

    void* first;
    void* last;
};

// The result a lookup fills in.
struct LookupResult {
    void* begin;
    void* current;
    uint64_t unknown10;
    void* match;
    bool done;
};

int32_t FUN_14269fcc0(void* source, void* key, Range* range, uint32_t count);
void FUN_14269f300(LookupResult* result, void* first, void* last);

// Finds the range for key and resets result to walk it; returns the lookup's error code.
int32_t FUN_14269fec0(void* source, void* key, LookupResult* result)
{
    Range range;
    int32_t error = FUN_14269fcc0(source, key, &range, 1);
    if (error == 0) {
        result->match = 0;
        result->done = false;
        void** start = &result->begin;
        result->current = *start;
        FUN_14269f300(result, range.first, range.last);
    }
    return error;
}
}   // namespace f4m_14269fec0
