// src/f4staging/f4blk_142670000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <vector>
#include <stdarg.h>
#include <cstdint>
#include <cstdarg>

// @f4 0x142676060
namespace f4m_142676060 {
extern "C" void* DAT_1430604c0;
extern "C" void* FUN_14259b740(void* str);
extern "C" void FUN_1426072c0(void* self, void* str, void* arg);

struct Cls_142675a40 {
    uint8_t unk00[0x1020];
    void* p1020;
    void* p1028;
    uint8_t unk1030[0x8];
    uint64_t count1038;
};

extern "C" void FUN_142676060(Cls_142675a40* self)
{
    void* s = FUN_14259b740(&DAT_1430604c0);
    FUN_1426072c0(self, &DAT_1430604c0, s);
    if (self->count1038 != 0) {
        void* p = self->p1028;
        if (self->p1020 != p) {
            p = reinterpret_cast<uint8_t*>(p) - 8;
            self->p1028 = p;
        }
        self->count1038 = self->count1038 - 1;
    }
}
}   // namespace f4m_142676060

// @f4 0x1426760c0
namespace f4m_1426760c0 {
extern "C" void FUN_142675480(void* self);
extern "C" void FUN_142607250(void* self, void* ptr);

struct FUN_1426760c0_Struct {
    void* unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint8_t unk20[0x20];
};

extern "C" void FUN_1426760c0(void* self, FUN_1426760c0_Struct* param)
{
    void* obj = self;
    FUN_142675480(obj);
    void* ptr = param->unk00;
    if (param->unk10 == ptr) {
        ptr = param->unk20;
    }
    FUN_142607250(obj, ptr);
}
}   // namespace f4m_1426760c0

// @f4 0x142676100
namespace f4m_142676100 {
// One open JSON scope: its kind and whether a value was already written in it
// (FUN_142675480 writes the ", " separator when bHasValue is set, then sets it).
struct JsonScope
{
    enum Type { kObject = 0, kArray = 1 };   // guess: "{ " pushes 0, "[ " pushes 1

    uint32_t eType;
    bool bHasValue;

    JsonScope(uint32_t aeType, bool abHasValue) : eType(aeType), bHasValue(abHasValue) {}
};

struct _142675b10_Holder;

void FUN_142676530(_142675b10_Holder* apStack, uint64_t auiCount);          // grow heap storage
void FUN_142676870(_142675b10_Holder* apStack, const JsonScope& arValue);   // heap push_back

// Small vector of JSON scopes: six inline entries, then heap storage
// (bnet fixed vector layout). Class name from the shared symbol map.
struct _142675b10_Holder
{
    JsonScope* pFirst;
    JsonScope* pLast;
    JsonScope* pEnd;
    uint64_t uiSize;
    JsonScope aStorage[6];

    void ReserveAndCopy(uint64_t auiCount);

    // Same body as the game's out-of-line copy FUN_142676870.
    void HeapPushBack(const JsonScope& arValue)
    {
        if (&arValue < pLast && pFirst <= &arValue)
        {
            uint64_t uiIndex = &arValue - pFirst;
            if (pLast == pEnd)
                FUN_142676530(this, 1);
            ::new ((void*)pLast) JsonScope(pFirst[uiIndex]);
            ++pLast;
        }
        else
        {
            if (pLast == pEnd)
                FUN_142676530(this, 1);
            ::new ((void*)pLast) JsonScope(arValue);
            ++pLast;
        }
    }

    void push_back(const JsonScope& arValue)
    {
        if (pFirst != pLast)
        {
            HeapPushBack(arValue);
            uiSize = pLast - pFirst;
        }
        else
        {
            uint64_t uiNewSize = uiSize + 1;
            if (uiNewSize > 6)
            {
                ReserveAndCopy(uiNewSize);
                FUN_142676870(this, arValue);
                uiSize = pLast - pFirst;
            }
            else
            {
                ::new ((void*)(aStorage + uiNewSize - 1)) JsonScope(arValue);
                ++uiSize;
            }
        }
    }
};

// Output text: bnet fixed string layout with 4096 characters of inline storage.
struct JsonText
{
    char* pFirst;
    char* pLast;
    char* pEnd;
    uint64_t uiSize;
    char aStorage[4096];   // real fixed-size text buffer (the append routine caps at 0xfff characters)
};

struct JsonWriter;

void FUN_142675480(JsonWriter* apWriter);   // writes ", " if the open scope already has a value
uint64_t FUN_14259b740(const char* apString);   // string length
void FUN_1426072c0(JsonWriter* apWriter, const char* apText, uint64_t auiLength);   // append text

struct JsonWriter
{
    JsonText kText;
    _142675b10_Holder kScopes;

    void BeginObject();
    void BeginObjectValue();
    void BeginArray();
};

// src: reasoned from the value separator call, the "[ " literal it appends and the array scope it pushes
void JsonWriter::BeginArray()
{
    FUN_142675480(this);
    kScopes.push_back(JsonScope(JsonScope::kArray, false));
    FUN_1426072c0(this, "[ ", FUN_14259b740("[ "));
}
}   // namespace f4m_142676100

// @f4 0x142676240
namespace f4m_142676240 {
// One open JSON scope: its kind and whether a value was already written in it
// (FUN_142675480 writes the ", " separator when bHasValue is set, then sets it).
struct JsonScope
{
    enum Type { kObject = 0, kArray = 1 };   // guess: "{ " pushes 0, "[ " pushes 1

    uint32_t eType;
    bool bHasValue;

    JsonScope(uint32_t aeType, bool abHasValue) : eType(aeType), bHasValue(abHasValue) {}
};

struct _142675b10_Holder;

void FUN_142676530(_142675b10_Holder* apStack, uint64_t auiCount);          // grow heap storage
void FUN_142676870(_142675b10_Holder* apStack, const JsonScope& arValue);   // heap push_back

// Small vector of JSON scopes: six inline entries, then heap storage
// (bnet fixed vector layout). Class name from the shared symbol map.
struct _142675b10_Holder
{
    JsonScope* pFirst;
    JsonScope* pLast;
    JsonScope* pEnd;
    uint64_t uiSize;
    JsonScope aStorage[6];

    void ReserveAndCopy(uint64_t auiCount);

    // Same body as the game's out-of-line copy FUN_142676870.
    void HeapPushBack(const JsonScope& arValue)
    {
        if (&arValue < pLast && pFirst <= &arValue)
        {
            uint64_t uiIndex = &arValue - pFirst;
            if (pLast == pEnd)
                FUN_142676530(this, 1);
            ::new ((void*)pLast) JsonScope(pFirst[uiIndex]);
            ++pLast;
        }
        else
        {
            if (pLast == pEnd)
                FUN_142676530(this, 1);
            ::new ((void*)pLast) JsonScope(arValue);
            ++pLast;
        }
    }

    void push_back(const JsonScope& arValue)
    {
        if (pFirst != pLast)
        {
            HeapPushBack(arValue);
            uiSize = pLast - pFirst;
        }
        else
        {
            uint64_t uiNewSize = uiSize + 1;
            if (uiNewSize > 6)
            {
                ReserveAndCopy(uiNewSize);
                FUN_142676870(this, arValue);
                uiSize = pLast - pFirst;
            }
            else
            {
                ::new ((void*)(aStorage + uiNewSize - 1)) JsonScope(arValue);
                ++uiSize;
            }
        }
    }
};

// Output text: bnet fixed string layout with 4096 characters of inline storage.
struct JsonText
{
    char* pFirst;
    char* pLast;
    char* pEnd;
    uint64_t uiSize;
    char aStorage[4096];   // real fixed-size text buffer (the append routine caps at 0xfff characters)
};

struct JsonWriter;

void FUN_142675480(JsonWriter* apWriter);   // writes ", " if the open scope already has a value
uint64_t FUN_14259b740(const char* apString);   // string length
void FUN_1426072c0(JsonWriter* apWriter, const char* apText, uint64_t auiLength);   // append text

struct JsonWriter
{
    JsonText kText;
    _142675b10_Holder kScopes;

    void BeginObject();
    void BeginObjectValue();
    void BeginArray();
};

// src: reasoned from the value separator call, the "{ " literal it appends and the object scope it pushes
void JsonWriter::BeginObjectValue()
{
    FUN_142675480(this);
    kScopes.push_back(JsonScope(JsonScope::kObject, false));
    FUN_1426072c0(this, "{ ", FUN_14259b740("{ "));
}
}   // namespace f4m_142676240

// @f4 0x142676490
namespace f4m_142676490 {
// std::vector<8-byte bnet element, bnet allocator>::_Reallocate
struct Elem_142676490 { void* p; };
typedef Elem_142676490 StatusEntry;

extern void* (*DAT_1465a34b8)(unsigned __int64 auiSize); // bnet allocate
extern void (*DAT_1465a34c0)(void* apMem);              // bnet free

struct Alloc_142676490
{
    StatusEntry* allocate(unsigned __int64 _Count) { return (StatusEntry*)DAT_1465a34b8(_Count * sizeof(StatusEntry)); }
    void deallocate(StatusEntry* _Ptr, unsigned __int64) { DAT_1465a34c0(_Ptr); }
};
struct NonscalarTag_142676490 {};
inline NonscalarTag_142676490 _Ptr_cat_142676490(StatusEntry*, StatusEntry*)
{
    NonscalarTag_142676490 _Cat;
    return _Cat;
}

class StatusEntryVector;
StatusEntry* FUN_1426749d0(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc_142676490& _Al, StatusEntry* _Pval, NonscalarTag_142676490 _Tag); // _Uninitialized_move
inline StatusEntry* _Uninitialized_move_142676490(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc_142676490& _Al)
{
    return FUN_1426749d0(_First, _Last, _Dest, _Al, (StatusEntry*)0, _Ptr_cat_142676490(_First, _Dest));
}

class StatusEntryVector
{
public:
    Alloc_142676490 _Getal() const { return Alloc_142676490(); }
    unsigned __int64 size() const { return _Mylast - _Myfirst; }
    StatusEntry* _Umove(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Ptr)
    {
        return _Uninitialized_move_142676490(_First, _Last, _Ptr, _Getal());
    }
    void FUN_142676490(unsigned __int64 _Count); // _Reallocate

    StatusEntry* _Myfirst;
    StatusEntry* _Mylast;
    StatusEntry* _Myend;
};

void StatusEntryVector::FUN_142676490(unsigned __int64 _Count)
{
    Alloc_142676490 _Al = _Getal();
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
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_142676490

// @f4 0x142676530
namespace f4m_142676530 {
// Pointer vector: make room for count more elements (std::vector::_Reserve pattern), growing by half.

void FUN_142676490(std::vector<void*>* vec, unsigned __int64 newCapacity);

void FUN_142676530(std::vector<void*>* vec, unsigned __int64 count)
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
        FUN_142676490(vec, cap);
    }
}
}   // namespace f4m_142676530

// @f4 0x1426765d0
namespace f4m_1426765d0 {
// FUN_1426765d0: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_1426765d0()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1426765d0

// @f4 0x142676610
namespace f4m_142676610 {
void FUN_1426074b0(void* apThis);

void* FUN_142676610(void* apThis)
{
	FUN_1426074b0(apThis);
	return apThis;
}
}   // namespace f4m_142676610

// @f4 0x142676630
namespace f4m_142676630 {
void FUN_142675580(void* apThis);

void* FUN_142676630(void* apThis)
{
	FUN_142675580(apThis);
	return apThis;
}
}   // namespace f4m_142676630

// @f4 0x142676720
namespace f4m_142676720 {
void FUN_142676a10(void* apThis, const char* apFormat, va_list aArgs);

void* FUN_142676720(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	FUN_142676a10(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_142676720

// @f4 0x1426767f0
namespace f4m_1426767f0 {
extern void FUN_142675b10(void* self, uint64_t newCap);
extern void FUN_142676870(void* self, const uint64_t* val);

void FUN_1426767f0(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x6) {
            FUN_142675b10(self, nextCount);
            FUN_142676870(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        FUN_142676870(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace f4m_1426767f0

// @f4 0x142676870
namespace f4m_142676870 {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void FUN_142676530(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void FUN_142676870(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            FUN_142676530(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            FUN_142676530(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace f4m_142676870

// @f4 0x142676900
namespace f4m_142676900 {
extern "C" {
extern uint64_t DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int level, const char* fmt, const char* tag);
void FUN_142598ad0(void* buf, uint64_t cap);
}

struct _142676900_Buf {
    uint8_t* first;
    uint8_t* last;
    uint8_t* end;
};

// Ensures buffer capacity with threshold logging above 0x708 bytes.
// src: PC_PDB_2019 0x142676900
void ReserveWithLog_142676900(_142676900_Buf* s, uint64_t count) {
    if (count <= 0x708) return;
    if ((s->end - s->first) != 0 && DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, DAT_14303b180);
    }
    if ((uint64_t)(s->end - s->first) < count) {
        if (count > 0xffffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142598ad0(s, count);
    }
}
}   // namespace f4m_142676900

// @f4 0x1426769a0
namespace f4m_1426769a0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector_14268a5c0 {
    void** first;
    void** last;
    void** end;
};
void FUN_142676490(Vector_14268a5c0* vector, size_t count);

// Reserves room for count pointers.
void FUN_1426769a0(Vector_14268a5c0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142676490(vector, count);
    }
}
}   // namespace f4m_1426769a0

// @f4 0x142676a10
namespace f4m_142676a10 {
extern int FUN_14259bb30(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString_142676a10 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x708];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x707);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void FUN_142676900(DynFixedString_142676a10* self, size_t needed);

int DynFixedString_142676a10::FormatV(const char* fmt, va_list args) {
    int needed = FUN_14259bb30(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            FUN_142676900(this, neededSize + 1);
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
}   // namespace f4m_142676a10

// @f4 0x142676f70
namespace f4m_142676f70 {
namespace bnet_std { struct void_t; }
extern void (*DAT_1465a34c0)(void*);

namespace bnet
{
    class HttpResponseInfo;

    template <typename Sig, typename Arg>
    class Callback;

    class HttpRequestBase_FUN_14260c030
    {
    public:
        ~HttpRequestBase_FUN_14260c030();
        virtual void* FUN_vdtor(uint32_t flags);
        char base[0x215d0];
    };

    class Buffer_FUN_14260c2a0
    {
    public:
        ~Buffer_FUN_14260c2a0();
        char data[0x70];
    };

    template <typename T>
    class HttpRequest : public HttpRequestBase_FUN_14260c030
    {
    public:
        virtual ~HttpRequest();
        Buffer_FUN_14260c2a0 buffer;    // 0x215d8
        char pad[0x22648 - 0x215d8 - 0x70];
        void* callbackContext;          // 0x22648
        void (*callbackRelease)(void*); // 0x22650
        char pad2[0x22668 - 0x22658];
    };

    template <typename T>
    HttpRequest<T>::~HttpRequest()
    {
        if (callbackRelease)
            callbackRelease(callbackContext);
        callbackContext = 0;
    }

    class HttpRequestOwner_FUN_142676f70 : public HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >
    {
    public:
        void FUN_142676f70();

        void* extraBegin;               // 0x22668
        void* extraEnd;                 // 0x22670
        void* extraCap;                 // 0x22678
    };

    void HttpRequestOwner_FUN_142676f70::FUN_142676f70()
    {
        if (extraBegin)
        {
            DAT_1465a34c0(extraBegin);
            extraBegin = 0;
            extraEnd = 0;
            extraCap = 0;
        }
        this->HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >::~HttpRequest();
    }

    template class HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >;
}
}   // namespace f4m_142676f70
