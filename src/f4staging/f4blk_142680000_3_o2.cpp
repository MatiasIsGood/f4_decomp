// src/f4staging/f4blk_142680000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <vector>
#include <new>

// @f4 0x142683350
namespace f4m_142683350 {
struct HttpStatusLine
{
    uint32_t statusClass;
    int32_t statusCode;
    const char* reasonText;
    size_t reasonLength;
};

const char* FUN_14259b880(const char* text, char character);
const char* FUN_14259b8b0(const char* text, const char* fragment);
void FUN_142682fa0(HttpStatusLine* status, const char* line);
void FUN_1426835a0(HttpStatusLine* status, char firstDigit);
extern const char DAT_142c6d3b8[];

const char* FUN_142683350(HttpStatusLine* status, const char* line)
{
    const char* codeStart = FUN_14259b880(line, ' ');
    if (!codeStart)
    {
        FUN_142682fa0(status, line);
        return 0;
    }

    ++codeStart;
    const char* reasonStart = FUN_14259b880(codeStart, ' ');
    if (!reasonStart || reasonStart - codeStart != 3)
    {
        FUN_142682fa0(status, line);
        return 0;
    }

    ++reasonStart;
    const char* lineEnd = FUN_14259b8b0(reasonStart, "\r\n");
    if (!lineEnd)
    {
        FUN_142682fa0(status, line);
        return 0;
    }

    char code[4];
    memcpy(code, codeStart, 3);
    code[3] = '\0';
    status->statusCode = atoi(code);
    FUN_1426835a0(status, code[0]);
    status->reasonText = reasonStart;
    status->reasonLength = lineEnd - reasonStart;
    return lineEnd + 2;
}
}   // namespace f4m_142683350

// @f4 0x142683450
namespace f4m_142683450 {
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern void* DAT_1465a22c8;

void FUN_1425ee650(int32_t, const char*, ...);
extern "C" size_t FUN_14259b740(const char*);
void FUN_1425fc510(void*, const char*, size_t);
extern "C" char* FUN_14259b8b0(const char*, const char*);
extern "C" int FUN_14259b6e0(const char*, const char*, size_t);

const char* FUN_142683350(uint64_t*, const char*);
void FUN_142683020(uint64_t*, const char*);

static inline void assign_str(uint64_t* dst, const char* s)
{
    dst[1] = 0;
    *(uint8_t*)(dst + 2) = 0;
    FUN_1425fc510(dst, s, FUN_14259b740(s));
}

void FUN_142683450(uint64_t* self, const char* apResponse)
{
    if (apResponse == 0)
    {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 5)
        {
            if (DAT_1438b09d8 >= 1)
            {
                FUN_1425ee650(5, "HttpResponse: Status Parse Error: Dump: %s", "(null)");
            }
            else
            {
                FUN_1425ee650(5, "HttpResponse: Status Parse Error");
            }
        }
        *(uint32_t*)(self + 3) = 0xffffff9b;
        assign_str(self + 4, "(null)");
        return;
    }

    char* crlf = FUN_14259b8b0(apResponse, "\r\n");
    if (crlf != 0 && FUN_14259b6e0(crlf, "\r\n\r\nhttp", 8) == 0)
    {
        apResponse = FUN_142683350(self, apResponse);
        if (*(int32_t*)((uint8_t*)self + 4) != 200)
        {
            return;
        }
        *self = 5;
        apResponse += 2;
        self[1] = 0;
        self[2] = 0;
    }

    const char* body = FUN_142683350(self, apResponse);
    FUN_142683020(self, body);
}
}   // namespace f4m_142683450

// @f4 0x1426835a0
namespace f4m_1426835a0 {
void FUN_1426835a0(int* result, char code)
{
    switch (code)
    {
    case '1': *result = 0; break;
    case '2': *result = 1; break;
    case '3': *result = 2; break;
    case '4': *result = 3; break;
    case '5': *result = 4; break;
    default:  *result = 5; break;
    }
}
}   // namespace f4m_1426835a0

// @f4 0x1426835f0
namespace f4m_1426835f0 {
struct Entry_1426835f0 {
    char data[0x20];
};

// Returns the entry after entry index.
Entry_1426835f0* FUN_1426835f0(Entry_1426835f0* entries, size_t index)
{
    return &entries[index + 1];
}
}   // namespace f4m_1426835f0

// @f4 0x142683600
namespace f4m_142683600 {
struct Entry_142683600 {
    char data[0x20];
};

// Returns the entry after entry index.
Entry_142683600* FUN_142683600(Entry_142683600* entries, size_t index)
{
    return &entries[index + 1];
}
}   // namespace f4m_142683600

// @f4 0x142683610
namespace f4m_142683610 {
struct View_142683610 {
    const char* text;  // 00
    size_t length;     // 08
};

// Trims the spaces from both ends of the text view.
View_142683610* FUN_142683610(View_142683610* view)
{
    while (view->length > 0 && *view->text == ' ') {
        ++view->text;
        --view->length;
    }
    int64_t last = view->length - 1;
    while (last >= 0 && view->text[last] == ' ') {
        --last;
    }
    view->length = last + 1;
    return view;
}
}   // namespace f4m_142683610

// @f4 0x142683650
namespace f4m_142683650 {
// Does nothing (an empty override or callback).
void FUN_142683650()
{
}
}   // namespace f4m_142683650

// @f4 0x142683660
namespace f4m_142683660 {
// Returns its second argument unchanged.
void* FUN_142683660(void* object, void* value)
{
    return value;
}
}   // namespace f4m_142683660

// @f4 0x142683670
namespace f4m_142683670 {
struct Element_142683670 {
    char data[0x20];
};
struct Vector_142683670 {
    Element_142683670* first;
    Element_142683670* last;
    Element_142683670* end;
};

// The capacity to grow to for count 32-byte elements (half again, at least count).
size_t FUN_142683670(const Vector_142683670* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x7FFFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}
}   // namespace f4m_142683670

// @f4 0x1426836b0
namespace f4m_1426836b0 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426836b0(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426836b0

// @f4 0x1426836d0
namespace f4m_1426836d0 {
// Does nothing (an empty override or callback).
void FUN_1426836d0()
{
}
}   // namespace f4m_1426836d0

// @f4 0x1426836e0
namespace f4m_1426836e0 {
// src: reasoned name (VS2012 std::vector<T, bnet::_impl::StdAllocator<T>>::_Reallocate for a 32-byte element): moves the
// elements into a new block of the requested capacity and frees the old one.

namespace bnet
{
    extern void* (*DAT_1465a34b8)(unsigned __int64 size);   // bnet allocation hook
    extern void (*DAT_1465a34c0)(void* p);                  // bnet free hook

    namespace _impl
    {
        // src: reasoned (bnet::_impl::StdAllocator<T>: forwards to the bnet allocation hooks)
        template <class T>
        struct StdAllocator
        {
            T* allocate(size_t count) { return (T*)DAT_1465a34b8(count * sizeof(T)); }
            void deallocate(T* p, size_t) { DAT_1465a34c0(p); }
        };
    }
}

struct _Nonscalar_ptr_iterator_tag
{
};

// std::_Ptr_cat: the iterator category of a pointer pair (an empty tag object)
template <class T1, class T2>
inline _Nonscalar_ptr_iterator_tag _Ptr_cat(T1&, T2&)
{
    _Nonscalar_ptr_iterator_tag _Cat;
    return _Cat;
}

// 32-byte bnet record (contents not used here)
struct Record32
{
    Record32(const Record32& other);
    ~Record32() {}

    unsigned __int64 words[4];
};

typedef bnet::_impl::StdAllocator<Record32> Record32Allocator;

// std::_Uninit_move<Record32*, Record32*, Record32Allocator, Record32>
Record32* FUN_142681450(Record32* first, Record32* last, Record32* dest, Record32Allocator& al, Record32* valType,
                        _Nonscalar_ptr_iterator_tag tag);

class Record32Vector
{
public:
    Record32Allocator _Getal() const { return Record32Allocator(); }

    void _Reallocate(size_t _Count);

    Record32* _Myfirst;   // 00
    Record32* _Mylast;    // 08
    Record32* _Myend;     // 10
};

void Record32Vector::_Reallocate(size_t _Count)
{
    Record32* _Ptr = _Getal().allocate(_Count);

    try
    {
        Record32Allocator al = _Getal();
        FUN_142681450(_Myfirst, _Mylast, _Ptr, al, (Record32*)0, _Ptr_cat(_Myfirst, _Ptr));
    }
    catch (...)
    {
        _Getal().deallocate(_Ptr, _Count);
        throw;
    }

    size_t _Size = _Mylast - _Myfirst;
    if (_Myfirst != 0)
        _Getal().deallocate(_Myfirst, _Myend - _Myfirst);

    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_1426836e0

// @f4 0x142683780
namespace f4m_142683780 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_142683de0 {
    char data[0x20];
};
struct Vector_142683de0 {
    Element_142683de0* first;
    Element_142683de0* last;
    Element_142683de0* end;
};
void FUN_1426836e0(Vector_142683de0* vector, size_t capacity);

// The capacity to grow to for count elements (half again, at least count).
inline size_t GrowTo_142683780(const Vector_142683de0* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x7FFFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}

// Makes room for count more 0x20-byte elements (reallocation by FUN_1426836e0).
void FUN_142683780(Vector_142683de0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x7FFFFFFFFFFFFFF - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426836e0(vector, GrowTo_142683780(vector, size + count));
    }
}
}   // namespace f4m_142683780

// @f4 0x142683810
namespace f4m_142683810 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142683810(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142683810

// @f4 0x142683850
namespace f4m_142683850 {
// FUN_142683850: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_142683850()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142683850

// @f4 0x142683910
namespace f4m_142683910 {
struct ArrayAllocator {
    virtual void* Alloc(uint64_t size);
    virtual void Free(void* p);
};

struct ArrayNode;

struct ArrayHolder {
    ArrayAllocator* allocator;
    uint64_t count;
    ArrayNode* data;
    void FUN_142683910(uint64_t newCount);
};

struct ArrayNode {
    char head[0x28];
    ArrayHolder children;
    char tail[8];
};

ArrayNode* FUN_142682eb0(ArrayHolder* h, uint64_t n);

void ArrayHolder::FUN_142683910(uint64_t newCount)
{
    ArrayNode* old = data;
    if (old) {
        uint64_t n = count;
        if (n) {
            ArrayNode* it = old;
            do {
                if (it) it->children.FUN_142683910(0);
                ++it;
                --n;
            } while (n);
        }
        allocator->Free(old);
    }
    ArrayNode* d = 0;
    if (newCount) d = FUN_142682eb0(this, newCount);
    count = newCount;
    data = d;
}
}   // namespace f4m_142683910

// @f4 0x142683b40
namespace f4m_142683b40 {
struct Element_142683b40
{
    Element_142683b40(const Element_142683b40& o) throw() : a(o.a), b(o.b), c(o.c), d(o.d) {}
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
};

struct DynArray_1426824e0
{
    void MigrateToDynamic(uint64_t count) throw();

    Element_142683b40* first;       // 0x00
    Element_142683b40* last;        // 0x08
    uint64_t pad10;
    uint64_t count;                 // 0x18
    Element_142683b40 inlineData[32];   // 0x20

    void FUN_142683b40(const Element_142683b40* element);
};

void FUN_142683bd0(DynArray_1426824e0* self, const Element_142683b40* element) throw();

void DynArray_1426824e0::FUN_142683b40(const Element_142683b40* element)
{
    if (first == last)
    {
        uint64_t needed = count + 1;
        if (needed > 0x20)
        {
            MigrateToDynamic(needed);
            FUN_142683bd0(this, element);
            count = last - first;
            return;
        }
        new (&inlineData[needed - 1]) Element_142683b40(*element);
        ++count;
        return;
    }
    FUN_142683bd0(this, element);
    count = last - first;
}
}   // namespace f4m_142683b40

// @f4 0x142683bd0
namespace f4m_142683bd0 {
extern "C" void FUN_142683780(void* self, int a);

struct Cls_142683bd0 {
    void* begin;
    void* end;
    void* capacityEnd;
};

extern "C" void FUN_142683bd0(Cls_142683bd0* self, uint64_t index)
{
    void* rax = self->end;
    void* rdi = reinterpret_cast<void*>(index);
    if (index < reinterpret_cast<uint64_t>(rax) &&
        reinterpret_cast<uint64_t>(self->begin) <= index) {
        rdi = reinterpret_cast<void*>(index - reinterpret_cast<uint64_t>(self->begin));
        if (rax == self->capacityEnd) {
            FUN_142683780(self, 1);
        }
        rdi = reinterpret_cast<void*>(reinterpret_cast<uint64_t>(rdi) & 0xffffffffffffffe0ULL);
        rdi = reinterpret_cast<void*>(reinterpret_cast<uint64_t>(rdi) + reinterpret_cast<uint64_t>(self->begin));
    } else {
        if (rax == self->capacityEnd) {
            FUN_142683780(self, 1);
        }
    }
    void* rcx = self->end;
    if (rcx != nullptr) {
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rcx) + 0) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rdi) + 0);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rcx) + 8) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rdi) + 8);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x10) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rdi) + 0x10);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x18) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rdi) + 0x18);
    }
    self->end = reinterpret_cast<uint8_t*>(self->end) + 0x20;
}
}   // namespace f4m_142683bd0

// @f4 0x142683c60
namespace f4m_142683c60 {
// Global state consulted before the notice is emitted.  src: executable data symbols
extern void*  DAT_1465a22c8;
extern int    DAT_1438b09d4;
extern int    DAT_1438b09d8;
extern char   DAT_1430383c0;
extern char   DAT_14303b180;
extern char   DAT_1430679d0;

// Stand-in for the owning object; this arrives in rcx.  src: calling convention
struct LogTarget {
    void FUN_142683c60(uint64_t count);
};

// Emits the notice.  src: callee named in the pack
void FUN_142577820(int level, const void* fmt, const void* arg);

void LogTarget::FUN_142683c60(uint64_t count)
{
    if (count <= 4)
        return;
    int level = DAT_1438b09d4;
    if (DAT_1465a22c8 == 0)
        return;
    if (level <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, &DAT_1430383c0, &DAT_14303b180);
    }
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        return FUN_142577820(4, &DAT_1430383c0, &DAT_1430679d0);
    }
}
}   // namespace f4m_142683c60

// @f4 0x142683cf0
namespace f4m_142683cf0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern char DAT_1430383c0[];
extern char DAT_14303b180[];
struct Bytes_142683cf0 {
    char* first;
    char* last;
    char* end;
};
void FUN_142577820(int level, const char* file, const char* message);
void FUN_142598ad0(Bytes_142683cf0* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x40.
void FUN_142683cf0(Bytes_142683cf0* bytes, size_t count)
{
    if (count > 0x40) {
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
}   // namespace f4m_142683cf0

// @f4 0x142683d80
namespace f4m_142683d80 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_142683de0 {
    char data[0x20];
};
struct Vector_142683de0 {
    Element_142683de0* first;
    Element_142683de0* last;
    Element_142683de0* end;
};
void FUN_1426836e0(Vector_142683de0* vector, size_t count);

// Reserves room for count 0x20-byte elements.
inline void Reserve_142683d80(Vector_142683de0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x7FFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426836e0(vector, count);
    }
}

// Grows the vector when count exceeds its capacity (32 when empty).
void FUN_142683d80(Vector_142683de0* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 32;
    if (count > capacity) {
        Reserve_142683d80(vector, count);
    }
}
}   // namespace f4m_142683d80

// @f4 0x142683de0
namespace f4m_142683de0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_142683de0 {
    char data[0x20];
};
struct Vector_142683de0 {
    Element_142683de0* first;
    Element_142683de0* last;
    Element_142683de0* end;
};
void FUN_1426836e0(Vector_142683de0* vector, size_t count);

// Reserves room for count 32-byte elements.
void FUN_142683de0(Vector_142683de0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x7FFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426836e0(vector, count);
    }
}
}   // namespace f4m_142683de0

// @f4 0x142683e60
namespace f4m_142683e60 {
extern char* DAT_1438b0980;
void FUN_142684670(void* a, char* b, int c);

void FUN_142683e60(char a, void* p)
{
    FUN_142684670(p, DAT_1438b0980 + ((unsigned char)a >> 4), 1);
    FUN_142684670(p, DAT_1438b0980 + (a & 0x0f), 1);
}
}   // namespace f4m_142683e60

// @f4 0x142683ec0
namespace f4m_142683ec0 {
struct DynFixedString_142684670
{
    void Append(const char* text, size_t length);
};

bool IsUrlUnreservedCharacter(char c);

extern const char DAT_142c4e0f8[];      // "%"
extern const char* DAT_1438b0980;       // hex digit table

void FUN_142683ec0(const char* str, DynFixedString_142684670* out)
{
    if (!str)
        return;
    const char* p = str;
    if (*p == 0)
        return;
    do
    {
        if (IsUrlUnreservedCharacter(*p))
        {
            out->Append(p, 1);
        }
        else
        {
            out->Append(DAT_142c4e0f8, 1);
            char c = *p;
            out->Append(DAT_1438b0980 + ((unsigned char)c >> 4), 1);
            out->Append(DAT_1438b0980 + (c & 0xf), 1);
        }
        ++p;
    } while (*p);
}
}   // namespace f4m_142683ec0

// @f4 0x142683f80
namespace f4m_142683f80 {
void FUN_142684060();

void *FUN_142683f80(void *object) {
  FUN_142684060();
  return object;
}
}   // namespace f4m_142683f80

// @f4 0x142683fa0
namespace f4m_142683fa0 {
namespace bnet { namespace _impl { template <class T> class StdAllocator {}; } }

namespace std
{
template <class T, class A>
class vector
{
public:
    vector() : first(0), last(0), end(0) {}
    ~vector();
    T* first;
    T* last;
    T* end;
};
}

struct DynFixedString_142684670
{
    void Append(const char* text, size_t length);

    DynFixedString_142684670() : count(0) { buf[0] = 0; buffer.last = buffer.first; }
    DynFixedString_142684670(const DynFixedString_142684670& other);

    std::vector<char, bnet::_impl::StdAllocator<char> > buffer;
    uint64_t count;
    char buf[1];
};

// src: PC_PDB_2019 0x142683fa0 (stand-in name)
DynFixedString_142684670::DynFixedString_142684670(const DynFixedString_142684670& other)
    : count(0)
{
    buf[0] = 0;
    buffer.last = buffer.first;
    uint64_t length = other.count;
    const char* text = other.buffer.end - other.buffer.first != 0 ? other.buffer.first : other.buf;
    Append(text, length);
}
}   // namespace f4m_142683fa0
