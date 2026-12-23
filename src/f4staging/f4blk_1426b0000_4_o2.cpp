// src/f4staging/f4blk_1426b0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <vector>
#include <cstdarg>

// @f4 0x1426b4060
namespace f4m_1426b4060 {
// src: PDB 1.10.155

struct Item_1426b4060;
void FUN_1426a9c30(Item_1426b4060* dst, const Item_1426b4060* src);
void FUN_1426b1d60(void* self, size_t count);

struct Item_1426b4060 {
    uint8_t unk00[0xbfe0];
    Item_1426b4060(const Item_1426b4060& o) { FUN_1426a9c30(this, &o); }
};

struct Vec_1426b4060 {
    Item_1426b4060* _Myfirst;
    Item_1426b4060* _Mylast;
    Item_1426b4060* _Myend;

    void construct(Item_1426b4060* _Ptr, const Item_1426b4060& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_1426b4060(_Val);
    }
    void push_back(const Item_1426b4060& _Val);
};

void Vec_1426b4060::push_back(const Item_1426b4060& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            FUN_1426b1d60(this, 1);
        }
        const Item_1426b4060& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            FUN_1426b1d60(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace f4m_1426b4060

// @f4 0x1426b4140
namespace f4m_1426b4140 {
// A 512-byte record with an out-of-line copy constructor.
struct Record_FUN_1426aa010 {
    Record_FUN_1426aa010(const Record_FUN_1426aa010& other);

    char data[0x200];
};

// A growable array of records laid out like the standard library's vector.
class RecordVector {
public:
    void FUN_1426b1e00(size_t count);   // grows the buffer by at least count elements
    void FUN_1426b4140(const Record_FUN_1426aa010& val);

    static void Construct(Record_FUN_1426aa010* ptr, const Record_FUN_1426aa010& val)
    {
        ::new ((void*)ptr) Record_FUN_1426aa010(val);
    }

    bool Inside(const Record_FUN_1426aa010* ptr) const { return ptr < last && first <= ptr; }

    Record_FUN_1426aa010* first;
    Record_FUN_1426aa010* last;
    Record_FUN_1426aa010* end;
};

// Appends a copy of val, which may itself be an element of this array.
void RecordVector::FUN_1426b4140(const Record_FUN_1426aa010& val)
{
    if (Inside(&val)) {
        size_t idx = &val - first;
        if (last == end)
            FUN_1426b1e00(1);
        Construct(last, first[idx]);
        ++last;
    } else {
        if (last == end)
            FUN_1426b1e00(1);
        Construct(last, val);
        ++last;
    }
}
}   // namespace f4m_1426b4140

// @f4 0x1426b41f0
namespace f4m_1426b41f0 {
// src: PDB 1.10.155

struct Item_1426b41f0;
void FUN_1426aa150(Item_1426b41f0* dst, const Item_1426b41f0* src);
void FUN_1426b1e90(void* self, size_t count);

struct Item_1426b41f0 {
    uint8_t unk00[0x330];
    Item_1426b41f0(const Item_1426b41f0& o) { FUN_1426aa150(this, &o); }
};

struct Vec_1426b41f0 {
    Item_1426b41f0* _Myfirst;
    Item_1426b41f0* _Mylast;
    Item_1426b41f0* _Myend;

    void construct(Item_1426b41f0* _Ptr, const Item_1426b41f0& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_1426b41f0(_Val);
    }
    void push_back(const Item_1426b41f0& _Val);
};

void Vec_1426b41f0::push_back(const Item_1426b41f0& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            FUN_1426b1e90(this, 1);
        }
        const Item_1426b41f0& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            FUN_1426b1e90(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace f4m_1426b41f0

// @f4 0x1426b42d0
namespace f4m_1426b42d0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern char DAT_1430383c0[];
extern char DAT_14303b180[];
struct Bytes_1426b42d0 {
    char* first;
    char* last;
    char* end;
};
void FUN_142577820(int level, const char* file, const char* message);
void FUN_142598ad0(Bytes_1426b42d0* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0xa.
void FUN_1426b42d0(Bytes_1426b42d0* bytes, size_t count)
{
    if (count > 0xa) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, DAT_14303b180);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            FUN_142598ad0(bytes, count);
        }
    }
}
}   // namespace f4m_1426b42d0

// @f4 0x1426b4360
namespace f4m_1426b4360 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b4360 {
    char data[0x8];
};
struct Vector_1426b4360 {
    Element_1426b4360* first;
    Element_1426b4360* last;
    Element_1426b4360* end;
};
void FUN_142626b60(Vector_1426b4360* vector, size_t count);

// Reserves room for count 0x8-byte elements.
inline void Reserve_1426b4360(Vector_1426b4360* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142626b60(vector, count);
    }
}

// Grows the vector when count exceeds its capacity (10 when empty).
void FUN_1426b4360(Vector_1426b4360* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 10;
    if (count > capacity) {
        Reserve_1426b4360(vector, count);
    }
}
}   // namespace f4m_1426b4360

// @f4 0x1426b43c0
namespace f4m_1426b43c0 {
struct _1426b43c0_Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall FUN_142626b60(void* v, size_t n);

struct _1426b43c0_Vec {
    _1426b43c0_Item* first;
    _1426b43c0_Item* last;
    _1426b43c0_Item* end;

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
        size_t minCap = (first != last) ? Cap() : 16;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct _1426b43c0_Helper {
    // src: reasoned name
    static void EnsureVecCap_1426b43c0(_1426b43c0_Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void _1426b43c0_Helper::EnsureVecCap_1426b43c0(_1426b43c0_Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace f4m_1426b43c0

// @f4 0x1426b4420
namespace f4m_1426b4420 {
extern const char DAT_142c67f50[];  // "vector<T> too long"

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

// Vector-like storage for bnet::ElementNode* (8-byte elements)  // src: reasoned
struct ElementVector
{
    unsigned __int64* first;       // 0x00
    unsigned __int64* last;        // 0x08
    unsigned __int64* capacityEnd; // 0x10
};

// Reallocate the vector to hold at least the requested count  // src: reasoned
extern "C" unsigned __int64 FUN_142626b60(ElementVector* self, unsigned __int64 count);

// Reserve: ensure capacity >= count, return current capacity  // src: reasoned
unsigned __int64 FUN_1426b4420(ElementVector* self, unsigned __int64 count)
{
    unsigned __int64* first = self->first;
    unsigned __int64 capacity;
    if (first != self->last)
        capacity = (unsigned __int64)(self->capacityEnd - first);
    else
        capacity = 20;

    if (count > capacity)
    {
        capacity = (unsigned __int64)(self->capacityEnd - first);
        if (capacity < count)
        {
            if (count > 0x1FFFFFFFFFFFFFFFULL)
                std::_Xlength_error(DAT_142c67f50);
            return FUN_142626b60(self, count);
        }
    }
    return capacity;
}
}   // namespace f4m_1426b4420

// @f4 0x1426b4480
namespace f4m_1426b4480 {
struct _1426b4480_Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall FUN_142626b60(void* v, size_t n);

struct _1426b4480_Vec {
    _1426b4480_Item* first;
    _1426b4480_Item* last;
    _1426b4480_Item* end;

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
        size_t minCap = (first != last) ? Cap() : 25;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct _1426b4480_Helper {
    // src: reasoned name
    static void EnsureVecCap_1426b4480(_1426b4480_Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void _1426b4480_Helper::EnsureVecCap_1426b4480(_1426b4480_Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace f4m_1426b4480

// @f4 0x1426b44e0
namespace f4m_1426b44e0 {
// FUN_1426b44e0: checks whether a 16-byte-element vector can hold a requested element count,
// growing it through the allocation helper when the capacity is insufficient.

extern "C" void FUN_142630670(void* array, size_t count);

namespace std
{
    __declspec(dllimport, noreturn) void __cdecl _Xlength_error(const char* message);
}

struct ElementVector
{
    void* first;
    void* last;
    void* storageEnd;
};

void FUN_1426b44e0(ElementVector* array, size_t count)
{
    size_t available;
    if (array->first != array->last)
        available = (size_t)(((char*)array->storageEnd - (char*)array->first) >> 4);
    else
        available = 10;

    if (count <= available)
        return;

    size_t capacity = (size_t)(((char*)array->storageEnd - (char*)array->first) >> 4);
    if (capacity >= count)
        return;

    if (count > 0x0FFFFFFFFFFFFFFFULL)
        std::_Xlength_error("vector<T> too long");

    FUN_142630670(array, count);
}
}   // namespace f4m_1426b44e0

// @f4 0x1426b4540
namespace f4m_1426b4540 {
struct Element_1426b4540 {
    char data[0x710];
};
struct Vector_1426b4540 {
    Element_1426b4540* first;
    Element_1426b4540* last;
    Element_1426b4540* end;
};
void FUN_1426b4730(Vector_1426b4540* vector, size_t count);

// Grows the vector (FUN_1426b4730) when count exceeds its capacity (8 when empty).
void FUN_1426b4540(Vector_1426b4540* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 8;
    if (count > capacity) {
        FUN_1426b4730(vector, count);
    }
}
}   // namespace f4m_1426b4540

// @f4 0x1426b4590
namespace f4m_1426b4590 {
// One record of the growable contiguous buffer: 72 bytes.
struct ScrapRecord {
    uint8_t bytes[72];
};

// A growable contiguous buffer of records: the first live record, the end of
// the live range, and the end of the allocated block.
struct RecordBuffer {
    ScrapRecord* begin;
    ScrapRecord* end;
    ScrapRecord* capacity;
};

const int32_t kInitialRecordCount = 20;

void FUN_1426b4790(RecordBuffer* buffer, size_t count);

// Makes sure the buffer can hold at least count records. A buffer whose live
// range is still empty is treated as already holding room for the initial
// record count, so it is only grown from that point on.
void FUN_1426b4590(RecordBuffer* buffer, size_t count)
{
    size_t room;
    if (buffer->begin != buffer->end) {
        room = (size_t)(buffer->capacity - buffer->begin);
    } else {
        room = kInitialRecordCount;
    }
    if (count > room)
        FUN_1426b4790(buffer, count);
}
}   // namespace f4m_1426b4590

// @f4 0x1426b45e0
namespace f4m_1426b45e0 {
struct Element_1426b45e0 {
    char data[0x4a0];
};
struct Vector_1426b45e0 {
    Element_1426b45e0* first;
    Element_1426b45e0* last;
    Element_1426b45e0* end;
};
void FUN_1426b47f0(Vector_1426b45e0* vector, size_t count);

// Grows the vector (FUN_1426b47f0) when count exceeds its capacity (20 when empty).
void FUN_1426b45e0(Vector_1426b45e0* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 20;
    if (count > capacity) {
        FUN_1426b47f0(vector, count);
    }
}
}   // namespace f4m_1426b45e0

// @f4 0x1426b4630
namespace f4m_1426b4630 {
struct Element_1426b4630 {
    char data[0xbfe0];
};
struct Vector_1426b4630 {
    Element_1426b4630* first;
    Element_1426b4630* last;
    Element_1426b4630* end;
};
void FUN_1426b4850(Vector_1426b4630* vector, size_t count);

// Grows the vector (FUN_1426b4850) when count exceeds its capacity (25 when empty).
void FUN_1426b4630(Vector_1426b4630* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 25;
    if (count > capacity) {
        FUN_1426b4850(vector, count);
    }
}
}   // namespace f4m_1426b4630

// @f4 0x1426b4680
namespace f4m_1426b4680 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b48b0 {
    char data[0x200];
};
struct Vector_1426b48b0 {
    Element_1426b48b0* first;
    Element_1426b48b0* last;
    Element_1426b48b0* end;
};
void FUN_1426b19c0(Vector_1426b48b0* vector, size_t count);

// Reserves room for count 0x200-byte elements.
inline void Reserve_1426b4680(Vector_1426b48b0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x7FFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426b19c0(vector, count);
    }
}

// Grows the vector when count exceeds its capacity (20 when empty).
void FUN_1426b4680(Vector_1426b48b0* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 20;
    if (count > capacity) {
        Reserve_1426b4680(vector, count);
    }
}
}   // namespace f4m_1426b4680

// @f4 0x1426b4730
namespace f4m_1426b4730 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b4540 {
    char data[0x710];
};
struct Vector_1426b4540 {
    Element_1426b4540* first;
    Element_1426b4540* last;
    Element_1426b4540* end;
};
void FUN_1426b15f0(Vector_1426b4540* vector, size_t count);

// Reserves room for count 0x710-byte elements.
void FUN_1426b4730(Vector_1426b4540* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x243F6F0243F6F0) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426b15f0(vector, count);
    }
}
}   // namespace f4m_1426b4730

// @f4 0x1426b4790
namespace f4m_1426b4790 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b4590 {
    char data[0x48];
};
struct Vector_1426b4590 {
    Element_1426b4590* first;
    Element_1426b4590* last;
    Element_1426b4590* end;
};
void FUN_1426b16d0(Vector_1426b4590* vector, size_t count);

// Reserves room for count 0x48-byte elements.
void FUN_1426b4790(Vector_1426b4590* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x38E38E38E38E38E) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426b16d0(vector, count);
    }
}
}   // namespace f4m_1426b4790

// @f4 0x1426b47f0
namespace f4m_1426b47f0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b45e0 {
    char data[0x4a0];
};
struct Vector_1426b45e0 {
    Element_1426b45e0* first;
    Element_1426b45e0* last;
    Element_1426b45e0* end;
};
void FUN_1426b17e0(Vector_1426b45e0* vector, size_t count);

// Reserves room for count 0x4a0-byte elements.
void FUN_1426b47f0(Vector_1426b45e0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x3759F22983759F) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426b17e0(vector, count);
    }
}
}   // namespace f4m_1426b47f0

// @f4 0x1426b4850
namespace f4m_1426b4850 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b4630 {
    char data[0xbfe0];
};
struct Vector_1426b4630 {
    Element_1426b4630* first;
    Element_1426b4630* last;
    Element_1426b4630* end;
};
void FUN_1426b18d0(Vector_1426b4630* vector, size_t count);

// Reserves room for count 0xbfe0-byte elements.
void FUN_1426b4850(Vector_1426b4630* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1558E42606566) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426b18d0(vector, count);
    }
}
}   // namespace f4m_1426b4850

// @f4 0x1426b48b0
namespace f4m_1426b48b0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b48b0 {
    char data[0x200];
};
struct Vector_1426b48b0 {
    Element_1426b48b0* first;
    Element_1426b48b0* last;
    Element_1426b48b0* end;
};
void FUN_1426b19c0(Vector_1426b48b0* vector, size_t count);

// Reserves room for count 512-byte elements.
void FUN_1426b48b0(Vector_1426b48b0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x7FFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426b19c0(vector, count);
    }
}
}   // namespace f4m_1426b48b0

// @f4 0x1426b48f0
namespace f4m_1426b48f0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b48f0 {
    char data[0x330];
};
struct Vector_1426b48f0 {
    Element_1426b48f0* first;
    Element_1426b48f0* last;
    Element_1426b48f0* end;
};
void FUN_1426b1a90(Vector_1426b48f0* vector, size_t count);

// Reserves room for count 0x330-byte elements.
void FUN_1426b48f0(Vector_1426b48f0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x50505050505050) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426b1a90(vector, count);
    }
}
}   // namespace f4m_1426b48f0

// @f4 0x1426b4b90
namespace f4m_1426b4b90 {
extern int FUN_14259bb30(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString_1426b4b90 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0xa];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x9);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void FUN_1426b42d0(DynFixedString_1426b4b90* self, size_t needed);

int DynFixedString_1426b4b90::FormatV(const char* fmt, va_list args) {
    int needed = FUN_14259bb30(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            FUN_1426b42d0(this, neededSize + 1);
        }
        int written = FUN_14259bb30(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace f4m_1426b4b90
