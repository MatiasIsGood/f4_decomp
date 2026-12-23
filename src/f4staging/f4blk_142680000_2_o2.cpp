// src/f4staging/f4blk_142680000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>
#include <cstring>
#include <new>
#include <type_traits>

// @f4 0x142682040
namespace f4m_142682040 {
struct FUN_142682040;
void FUN_14260caf0(FUN_142682040* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_142682040
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_142682040();
};

FUN_142682040::FUN_142682040() :
	bFlag(false)
{
	FUN_14260caf0(this);
}
}   // namespace f4m_142682040

// @f4 0x1426820a0
namespace f4m_1426820a0 {
// Character compare over `count` characters (memcmp-like); not named in the map yet.
extern int FUN_14259b790(const char* lhs, const char* rhs, unsigned __int64 count);

namespace bnet
{
    // Non-owning view of a character range (data pointer + length), as used by bnet::HttpHeader.
    template <class T>
    class BasicSubString
    {
    public:
        const T*         m_data;    // 00
        unsigned __int64 m_length;  // 08

        unsigned __int64 Length() const { return m_length; }

        int Compare(const BasicSubString& rhs) const
        {
            int result = FUN_14259b790(m_data, rhs.m_data, std::min(Length(), rhs.Length()));
            if (result == 0 && Length() != rhs.Length())
                return Length() > rhs.Length() ? 1 : -1;
            return result;
        }
    };
}

// Equality of two bnet::BasicSubString<char>: same length and same characters.
bool FUN_1426820a0(const bnet::BasicSubString<char>& lhs, const bnet::BasicSubString<char>& rhs)
{
    return lhs.Length() == rhs.Length() && lhs.Compare(rhs) == 0;
}
}   // namespace f4m_1426820a0

// @f4 0x142682130
namespace f4m_142682130 {
size_t FUN_14259b740(const char* str);
int FUN_14259b790(const char* lhs, const char* rhs, size_t count);

struct StringView
{
    const char* data;
    size_t length;

    StringView(const char* str) : data(str), length(FUN_14259b740(str)) {}

    size_t size() const { return length; }

    int compare(const StringView& other) const
    {
        size_t cmpLen = (std::min)(size(), other.size());
        int cmp = FUN_14259b790(data, other.data, cmpLen);
        if (cmp != 0) {
            return cmp;
        }
        int res = 0;
        if (length != other.length) {
            res = (length > other.length) ? 1 : -1;
        }
        return res;
    }

    bool FUN_142682130(const char* str) const;
};

bool StringView::FUN_142682130(const char* str) const
{
    StringView other(str);
    return length == other.length && compare(other) == 0;
}
}   // namespace f4m_142682130

// @f4 0x1426821f0
namespace f4m_1426821f0 {
int32_t FUN_142682470(void* a, void* b, void* c, void* d);

// True when FUN_142682470 returns a negative value.
bool FUN_1426821f0(void* a, void* b, void* c, void* d)
{
    return FUN_142682470(a, b, c, d) < 0;
}
}   // namespace f4m_1426821f0

// @f4 0x142682210
namespace f4m_142682210 {
extern "C" uint64_t FUN_14259b740(uint64_t);
extern "C" uint32_t FUN_14259b790(void*, void*, uint64_t);

struct SubString
{
    char* m0;
    uint64_t m8;
};

bool FUN_142682210(const SubString* a1, const char* a2)
{
    uint64_t u2 = FUN_14259b740((uint64_t)a2);
    uint64_t rdi = u2;
    uint64_t r9 = a1->m8;
    uint64_t h30 = rdi;
    uint64_t h38 = r9;
    uint64_t* r8 = (rdi < r9) ? &h30 : &h38;
    auto t1 = (void*)a2;
    int ecx = FUN_14259b790(a1->m0, t1, *r8);
    if (ecx == 0)
    {
        uint64_t rax = a1->m8;
        if (rax != rdi)
        {
            ecx |= -1;
            if (rax > rdi)
                ecx = 1;
        }
    }
    return ecx < 0;
}
}   // namespace f4m_142682210

// @f4 0x142682290
namespace f4m_142682290 {
int32_t FUN_142682470(void* a, void* b, void* c, void* d);

// True when FUN_142682470 returns a negative value.
bool FUN_142682290(void* a, void* b, void* c, void* d)
{
    return FUN_142682470(a, b, c, d) < 0;
}
}   // namespace f4m_142682290

// @f4 0x1426822d0
namespace f4m_1426822d0 {
struct Object_1426822d0 {
    char pad00[0x28];
    char member[8];  // 28
};
void FUN_142683910(void* member, void* value);
void FUN_140003110(void* memory);

// Destroys the member at +0x28 (FUN_142683910), freeing the object when flags bit 0 is set.
Object_1426822d0* FUN_1426822d0(Object_1426822d0* object, uint32_t flags)
{
    FUN_142683910(object->member, 0);
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_1426822d0

// @f4 0x142682310
namespace f4m_142682310 {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern char DAT_1430383c0[];
extern void FUN_142577820(int32_t level, const char* tag, const char* msg);

struct FixedString_142682310 {
    uint64_t m_header;
    size_t m_length;
    char m_buf[0x4];

    // src: reasoned name (append character range to fixed-capacity string buffer)
    void Append(const char* src, size_t count);
};

void FixedString_142682310::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        if (m_length + count > static_cast<size_t>(0x3)) {
            if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
                FUN_142577820(4, DAT_1430383c0, "Source is bigger than available space on buffer");
            }
        }
        size_t copyLen = std::min(static_cast<size_t>(0x3) - m_length, count);
        memcpy(m_buf + m_length, src, copyLen);
        m_length += copyLen;
        m_buf[m_length] = '\0';
    } else if (count != 0) {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace f4m_142682310

// @f4 0x142682470
namespace f4m_142682470 {
int FUN_14259b790(const void* a, const void* b, size_t count);

struct StringView_142682470
{
    const char* data;   // 0x00
    size_t length;      // 0x08
};

static const size_t& Min(const size_t& a, const size_t& b)
{
    return b < a ? b : a;
}

int FUN_142682470(const StringView_142682470* a, const StringView_142682470* b)
{
    size_t lengthB = b->length;
    size_t lengthA = a->length;
    int result = FUN_14259b790(a->data, b->data, Min(lengthA, lengthB));
    if (result == 0 && a->length != b->length)
        result = a->length > b->length ? 1 : -1;
    return result;
}
}   // namespace f4m_142682470

// @f4 0x1426824e0
namespace f4m_1426824e0 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem_1426824e0 { uint64_t v[4]; };

struct DynArray_1426824e0;
extern void FUN_1426836e0(DynArray_1426824e0* self, size_t count);
extern void FUN_142683780(DynArray_1426824e0* self, size_t count);

static inline void Construct_1426824e0(Elem_1426824e0* dst, const Elem_1426824e0& src) { new (dst) Elem_1426824e0(src); }

struct DynArray_1426824e0 {
    Elem_1426824e0* m_first;
    Elem_1426824e0* m_last;
    Elem_1426824e0* m_end;
    size_t m_inlineSize;
    Elem_1426824e0 m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426824e0::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x7ffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426836e0(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem_1426824e0& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                FUN_142683780(this, 1);
            }
            Construct_1426824e0(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                FUN_142683780(this, 1);
            }
            Construct_1426824e0(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace f4m_1426824e0

// @f4 0x142682600
namespace f4m_142682600 {
// One 0x48-byte record handed to the sub-object reset.  src: reasoned name
struct Record
{
    uint8_t m_auGap00[0x28];
    uint8_t m_auField28[0x20];
};

extern "C" void FUN_142683910(uint8_t* pField, uint32_t uiFlags);

// Resets every record of the batch, then forwards the batch to the owner's
// second virtual slot.  src: reasoned name
void FUN_142682600(void** ppOwner, Record* pRecords, uint64_t uiCount)
{
    if (uiCount != 0)
    {
        Record* pRecord = pRecords;
        for (uint64_t i = 0; i < uiCount; i++)
        {
            if (pRecord != 0)
                FUN_142683910(pRecord->m_auField28, 0);
            pRecord++;
        }
    }

    void* pOwner = *ppOwner;
    ((void (__fastcall*)(void*, Record*))(*(void***)pOwner)[1])(pOwner, pRecords);
}
}   // namespace f4m_142682600

// @f4 0x142682670
namespace f4m_142682670 {
struct Response_142682670
{
    char pad00[0x1790];
    char table[0x48];           // 0x1790
};

struct Client_142682670
{
    char pad00[0x18];
    uint32_t statusCode;        // 0x18
    char pad1c[0x650 - 0x1c];
    Response_142682670 response;    // 0x650

    int FUN_142682670();
};

void FUN_1426cdc20(Response_142682670* response);
int FUN_14269f8a0(void* table, const char* key, uint32_t* out);

int Client_142682670::FUN_142682670()
{
    if (statusCode != 0xffffffff)
        return statusCode;
    uint32_t code = 0;
    uint32_t result = 0;
    Response_142682670* r = &response;
    FUN_1426cdc20(r);
    if (FUN_14269f8a0(r->table, "platform.response.status_code", &code) == 0)
        return code;
    FUN_1426cdc20(r);
    if (FUN_14269f8a0(r->table, "platform.code", &code) == 0)
        return code;
    FUN_1426cdc20(r);
    if (FUN_14269f8a0(r->table, "status_code", &code) == 0)
        return code;
    FUN_1426cdc20(r);
    if (FUN_14269f8a0(r->table, "code", &code) == 0)
        result = code;
    return result;
}
}   // namespace f4m_142682670

// @f4 0x142682760
namespace f4m_142682760 {
extern "C" {
    void FUN_1426cdc20(void* self);
}

void* FUN_142682760(void* self) {
    void* rbx = (uint8_t*)self + 0x650;
    FUN_1426cdc20(rbx);
    return (uint8_t*)rbx + 0x1790;
}
}   // namespace f4m_142682760

// @f4 0x142682790
namespace f4m_142682790 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0;
    uint8_t pad4[36];
    void* __restrict m28;
    uint8_t pad30[0x620];
    uint8_t pad651[0x178f];
    unsigned char m650;
    unsigned char m1de0;
    uint8_t pad1de1[0x4f];
    void* m1e30;
    void* m1e38;
    Object2* FUN_142682790(Object2* apData);
};

struct Object2
{
    void* m0;
    void* m8;
};

struct Object3
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_143067870[];
extern unsigned char DAT_142d12238[];
void FUN_1426cdc20(void*);
int FUN_1426a0030(void*, const char*, void*);

Object2* Object::FUN_142682790(Object2* apData)
{
    Object2* result = apData;
    void* value1 = this->m28;
    if (value1)
    {
        auto t1 = (uint8_t*)this;
        void* __restrict value2 = t1 + 0x30;
        result->m8 = value1;
        result->m0 = value2;
        return result;
    }

    Object3 value3;
    value3.m0 = 0;
    value3.m8 = 0;
    auto t2 = (uint8_t*)this;
    void* value4 = t2 + 1616u;
    void* value5 = (uint8_t*)this + 0x1de0;

    FUN_1426cdc20(value4);
    int result2 = FUN_1426a0030(value5, (const char*)DAT_143067870, &value3);
    if (result2 == 0)
    {
        (&result->m0)[0] = value3.m0;
        result->m8 = value3.m8;
        return result;
    }

    FUN_1426cdc20(value4);
    int result3 = FUN_1426a0030(value5, (const char*)DAT_142d12238, &value3);
    if (0 == result3)
    {
        result->m0 = (&value3.m0)[0];
        result->m8 = value3.m8;
        return result;
    }

    if (this->m0 > 2)
    {
        void* value10 = this->m1e30;
        void* value11 = this->m1e38;
        (&result->m0)[0] = value10;
        result->m8 = value11;
        return result;
    }

    result->m0 = 0;
    result->m8 = 0;
    return result;
}
}   // namespace f4m_142682790

// @f4 0x142682c10
namespace f4m_142682c10 {
// src: reasoned layout for a header name and its value.
struct HttpHeader
{
    const char* name;
    size_t nameLength;
    struct Value
    {
        const char* text;
        size_t length;
    } value;
};

// src: reasoned layout for a header table with inline storage.
struct HttpHeaderTable
{
    HttpHeader* allocated;
    HttpHeader* emptyBuffer;
    size_t capacity;
    size_t count;
    HttpHeader inlineHeaders[1];
};

// src: PDB 1.10.155, HttpResponse.
struct HttpResponse
{
    std::aligned_storage<0x230, 8>::type responseState;
    HttpHeaderTable headers;
};

size_t FUN_14259b740(const char* text);
int FUN_14259b790(const char* left, const char* right, size_t length);
bool FUN_142682130(const HttpHeader* header, const char* name);

// src: PDB 1.10.155, bnet::HttpResponse::GetHeaderValue.
const HttpHeader::Value* FUN_142682c10(const HttpResponse* response, const char* name)
{
    const HttpHeaderTable& headers = response->headers;
    const HttpHeader* first = headers.allocated;
    const HttpHeader* last = first != headers.emptyBuffer
        ? first + headers.count
        : headers.inlineHeaders + headers.count;
    if (first == headers.emptyBuffer)
        first = headers.inlineHeaders;

    ptrdiff_t remaining = last - first;
    while (remaining > 0)
    {
        const ptrdiff_t half = remaining / 2;
        const HttpHeader* middle = first + half;
        const size_t nameLength = FUN_14259b740(name);
        const size_t middleLength = middle->nameLength;
        const size_t& commonLength = nameLength < middleLength ? nameLength : middleLength;
        int order = FUN_14259b790(middle->name, name, commonLength);
        if (order == 0 && middle->nameLength != nameLength)
            order = middle->nameLength > nameLength ? 1 : -1;

        if ((static_cast<unsigned int>(order) >> 31) != 0)
        {
            first = middle + 1;
            remaining -= half + 1;
        }
        else
        {
            remaining = half;
        }
    }

    last = headers.allocated != headers.emptyBuffer
        ? headers.allocated + headers.count
        : headers.inlineHeaders + headers.count;
    if (first != last && FUN_142682130(first, name))
        return &first->value;
    return nullptr;
}
}   // namespace f4m_142682c10

// @f4 0x142682dd0
namespace f4m_142682dd0 {
struct Object_142682dd0 {
    char pad00[0x1790];
    char member[1];  // 1790
};
void FUN_1426cdc20(Object_142682dd0* object);

// Runs FUN_1426cdc20 and returns the member at +0x1790.
void* FUN_142682dd0(Object_142682dd0* object)
{
    FUN_1426cdc20(object);
    return object->member;
}
}   // namespace f4m_142682dd0

// @f4 0x142682e30
namespace f4m_142682e30 {
struct Object_142682e30 {
    int32_t kind;      // 00
    char pad04[0x14];
    int32_t value;     // 18
};

// False only for kind 1 with a value above -101.
bool FUN_142682e30(Object_142682e30* object)
{
    if (object->kind == 1 && object->value > -101) {
        return false;
    }
    return true;
}
}   // namespace f4m_142682e30

// @f4 0x142682e50
namespace f4m_142682e50 {
// Always true (a trivial override).
bool FUN_142682e50()
{
    return true;
}
}   // namespace f4m_142682e50

// @f4 0x142682e60
namespace f4m_142682e60 {
bool __cdecl FUN_142682210(const void* value, const wchar_t* text);

// src: reasoned tail-call wrapper for the wide-string match at 0x142682210
bool __cdecl CompareWithWideStringThunk(const void* value, const wchar_t* text)
{
    return FUN_142682210(value, text);
}
}   // namespace f4m_142682e60

// @f4 0x142682e70
namespace f4m_142682e70 {
// Always false (a trivial override).
bool FUN_142682e70()
{
    return false;
}
}   // namespace f4m_142682e70

// @f4 0x142682e80
namespace f4m_142682e80 {
class TESForm {
public:
    bool FUN_142682e80();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142682e80()
{
    return vtable != unk08;
}
}   // namespace f4m_142682e80

// @f4 0x142682e90
namespace f4m_142682e90 {
struct SourceStruct
{
    char* ptr;
    uint64_t size;
};

extern "C" SourceStruct* FUN_142682e90(SourceStruct* self)
{
    SourceStruct* pSelf = self;

    while (pSelf->size > 0)
    {
        if (pSelf->ptr[0] == 0x20)
        {
            pSelf->ptr++;
            pSelf->size--;
        }
        else
        {
            break;
        }
    }

    return pSelf;
}
}   // namespace f4m_142682e90

// @f4 0x142682eb0
namespace f4m_142682eb0 {
// Allocator interface whose first virtual allocates raw bytes.
struct Allocator_142682eb0
{
    virtual void* Allocate(size_t uiSize) = 0;
};

// 16-byte pair of zero-initialized fields inside each entry.
struct Pair_142682eb0
{
    uint64_t uiFirst;
    uint64_t uiSecond;

    Pair_142682eb0() : uiFirst(0), uiSecond(0) {}
};

// 0x48-byte element: a state word (starts at 1) followed by four pairs.
struct Entry_142682eb0
{
    uint32_t uiState;
    Pair_142682eb0 kPair08;
    Pair_142682eb0 kPair18;
    Pair_142682eb0 kPair28;
    Pair_142682eb0 kPair38;

    Entry_142682eb0() : uiState(1) {}
};

struct Owner_142682eb0
{
    Allocator_142682eb0* pAllocator;
};

// Allocates uiCount entries from the owner's allocator and constructs each one in place.
Entry_142682eb0* FUN_142682eb0(Owner_142682eb0* pOwner, size_t uiCount)
{
    Entry_142682eb0* pEntries = (Entry_142682eb0*)pOwner->pAllocator->Allocate(uiCount * sizeof(Entry_142682eb0));
    Entry_142682eb0* pEntry = pEntries;
    for (size_t n = uiCount; n; --n, ++pEntry)
    {
        new (pEntry) Entry_142682eb0;
    }
    return pEntries;
}
}   // namespace f4m_142682eb0

// @f4 0x142682f20
namespace f4m_142682f20 {
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;

void FUN_1425ee650(int severity, const char* format, ...);
void FUN_14260caf0(void* destination, const char* text);

struct HttpResponseHolder {
    int64_t unk00;
    int64_t unk08;
    int8_t unk10;
};

struct HttpResponseError {
    int64_t unk00;
    int64_t unk08;
    int64_t unk10;
    int32_t status;
    int32_t unk1c;
    HttpResponseHolder holder;
};

void FUN_142682f20(HttpResponseError* response, const char* text)
{
    if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 5)
    {
        if (DAT_1438b09d8 >= 1)
            FUN_1425ee650(5, "HttpResponse: Header Parse Error: Dump: %s", text);
        else
            FUN_1425ee650(5, "HttpResponse: Header Parse Error");
    }

    HttpResponseHolder* holder = &response->holder;
    response->status = -102;
    holder->unk08 = 0;
    holder->unk10 = 0;
    FUN_14260caf0(holder, text);
}
}   // namespace f4m_142682f20

// @f4 0x142682fa0
namespace f4m_142682fa0 {
extern "C" {
    extern void* DAT_1465a22c8;
    extern int DAT_1438b09d4;
    extern int DAT_1438b09d8;
    void FUN_1425ee650(int level, const char* message, ...);
    void FUN_14260caf0(void* header, void* data);
}

struct HttpResponseHeader
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010;
};

struct HttpResponse
{
    uint8_t unknown000[0x18];
    int32_t unknown018;
    uint8_t unknown01c[0x4];
    HttpResponseHeader unknown020;
};

void FUN_142682fa0(HttpResponse* object, void* data)
{
    if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 5)
    {
        if (DAT_1438b09d8 >= 1)
            FUN_1425ee650(5, "HttpResponse: Status Parse Error: Dump: %s", data);
        else
            FUN_1425ee650(5, "HttpResponse: Status Parse Error");
    }
    HttpResponseHeader* header = &object->unknown020;
    object->unknown018 = -101;
    header->unknown008 = 0;
    header->unknown010 = 0;
    FUN_14260caf0(header, data);
}
}   // namespace f4m_142682fa0
