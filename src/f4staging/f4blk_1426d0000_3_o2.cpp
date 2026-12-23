// src/f4staging/f4blk_1426d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <new>
#include <type_traits>
#include <utility>
#include <stdint.h>

// @f4 0x1426d30c0
namespace f4m_1426d30c0 {
struct Element_1426d30c0 {
    uint8_t data[0x710];                  
};

struct Container_1426d30c0 {
    uint8_t* begin;                       
    uint8_t* current;                     
    uint64_t unk10;                       
    uint64_t count;                       
    Element_1426d30c0 elements[8];        
};

void FUN_1426d3270(Container_1426d30c0* container);
void FUN_1426b0180(Container_1426d30c0* container, uint64_t count);
Element_1426d30c0* FUN_1426d1050(Element_1426d30c0* element);

Element_1426d30c0* FUN_1426d30c0(Container_1426d30c0* container)
{
    Container_1426d30c0* self = container;

    if (self->begin != self->current)
    {
        FUN_1426d3270(self);
        uint8_t* end = self->current;
        self->count = (int64_t)(end - self->begin) / (int64_t)sizeof(Element_1426d30c0);
        return reinterpret_cast<Element_1426d30c0*>(end) - 1;
    }

    uint64_t next = self->count + 1;
    if (next > 8)
    {
        FUN_1426b0180(self, next);
        FUN_1426d3270(self);
        uint8_t* end = self->current;
        self->count = (int64_t)(end - self->begin) / (int64_t)sizeof(Element_1426d30c0);
        return reinterpret_cast<Element_1426d30c0*>(end) - 1;
    }

    Element_1426d30c0* element = FUN_1426d1050(&self->elements[next - 1]);
    ++self->count;
    return element;
}
}   // namespace f4m_1426d30c0

// @f4 0x1426d3170
namespace f4m_1426d3170 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + N-char inline buffer.
template <size_t N>
struct FixedString_1426d3170
{
    FixedString_1426d3170() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[N];               // 0x20
};

// 0x4f8-byte element: kind + two fixed strings
struct Element_1426d3170
{
    Element_1426d3170() : m_kind(0) {}

    int m_kind;                                 // 0x000
    FixedString_1426d3170<200> m_first;         // 0x008
    FixedString_1426d3170<1000> m_second;       // 0x0f0
};

template <class T>
struct Alloc_1426d3170
{
    void construct(T* ptr) { ::new ((void*)ptr) T(); }
};

// Stand-in for the std::vector<Element> instantiation: its _Reserve (FUN_1426d2990) is not in the
// symbol map, so the real <vector> emplace_back cannot bind it.
class Vec_1426d3170 : public Alloc_1426d3170<Element_1426d3170>
{
public:
    void FUN_1426d3170();                       // emplace_back()
    void FUN_1426d2990(size_t count);           // _Reserve

    Element_1426d3170* _Myfirst;                // 0x00
    Element_1426d3170* _Mylast;                 // 0x08
    Element_1426d3170* _Myend;                  // 0x10
};

void Vec_1426d3170::FUN_1426d3170()
{
    if (_Mylast == _Myend)
        FUN_1426d2990(1);
    construct(_Mylast);
    ++_Mylast;
}
}   // namespace f4m_1426d3170

// @f4 0x1426d3200
namespace f4m_1426d3200 {
struct Object_6d3200;

struct Object2_6d3200
{
    uint8_t pad0[0x8];
    uint64_t m8;
    volatile uint64_t m10;
    uint64_t m18;
    uint64_t m20;
    unsigned char m28;
    uint8_t pad29[0x247];
    volatile int m270;
    uint8_t pad274[0x1c];
    volatile unsigned char m290;
};

struct Object_6d3200
{
    uint8_t pad0[0x8];
    Object2_6d3200* m8;
    void* m10;
};

extern "C" void* FUN_1426d2ad0(Object_6d3200*, int);

void FUN_1426d3200(Object_6d3200* apArg1)
{
    if ((void*)apArg1->m8 == (void*)apArg1->m10)
    {
        FUN_1426d2ad0(apArg1, 1);
    }
    if (apArg1->m8 != 0)
    {
        Object2_6d3200* value2 = apArg1->m8;
        value2->m8 = 0;
        value2->m10 = 0;
        value2->m18 = 0;
        value2->m20 = 0;
        value2->m28 = 0;
        value2->m10 = value2->m8;
        value2->m270 = 0x7fffffff;
        value2->m290 = 0;
    }
    (*(__int64*)&apArg1->m8) += 0x298;
}
}   // namespace f4m_1426d3200

// @f4 0x1426d3270
namespace f4m_1426d3270 {
// src: reasoned name (VS2012 vector emplace_back shape, element bnet::VCCS::Price as the bound _Reserve says): appends a
// default-constructed 0x710-byte price record, growing the storage by one first when it is full.

// bnet fixed string with a heap fallback: heap vector, length, then the inline characters
struct CharVector
{
    CharVector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    void clear() { _Mylast = _Myfirst; }

    char* _Myfirst;
    char* _Mylast;
    char* _Myend;
};

struct PriceString
{
    PriceString() : length(0) { inlineChars[0] = 0; heap.clear(); }

    CharVector heap;          // 20
    size_t length;            // 38
    char inlineChars[0xc8];   // 40
};

struct PriceList
{
    PriceList() : first(0), last(0), end(0) {}

    void* first;
    void* last;
    void* end;
};

struct VCCS_Price
{
    VCCS_Price() : type(0), unk08(0), unk10(0), isSet(false), hasOverflow(false) {}

    int32_t type;             // 000
    void* unk08;              // 008
    void* unk10;              // 010
    bool isSet;               // 018
    PriceString currency;     // 020
    PriceList listA;          // 108
    PriceList listB;          // 120
    char unk138[0x708 - 0x138];
    bool hasOverflow;         // 708
};

class bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector
{
public:
    void _Reserve(size_t count);
    void emplace_back();

    VCCS_Price* _Myfirst;     // 00
    VCCS_Price* _Mylast;      // 08
    VCCS_Price* _Myend;       // 10
};

void bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector::emplace_back()
{
    if (_Mylast == _Myend)
        _Reserve(1);
    ::new ((void*)_Mylast) VCCS_Price();
    ++_Mylast;
}
}   // namespace f4m_1426d3270

// @f4 0x1426d3320
namespace f4m_1426d3320 {
struct StringPair_14268ed30 {
    unsigned __int64 storage[51];
    StringPair_14268ed30(const StringPair_14268ed30& source);
};
struct Item_1426d34b0 : StringPair_14268ed30 {};
typedef Item_1426d34b0 Element;

template<class T> static void ConstructAt(T* destination, const Element& item) {
    new (destination) T(item);
}
class Vec_1426d34b0 {
public:
    void push_back(const Element& item);
    Element* first;
    Element* last;
    Element* limit;
};
class StringPairVector {
public:
    void FUN_1426d2380(size_t capacity);
    void push_back(const Element& item);
private:
    Vec_1426d34b0 dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[5];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void StringPairVector::push_back(const Element& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(item);
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 5) {
            FUN_1426d2380(required);
            dynamic.push_back(item);
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), item);
            ++count;
        }
    }
}
}   // namespace f4m_1426d3320

// @f4 0x1426d33e0
namespace f4m_1426d33e0 {
// src: PDB 1.10.155

struct Item_1426d33e0;
void FUN_14268ec60(Item_1426d33e0* dst, const Item_1426d33e0* src);
void FUN_1426d2990(void* self, size_t count);

struct Item_1426d33e0 {
    uint8_t unk00[0x4f8];
    Item_1426d33e0(const Item_1426d33e0& o) { FUN_14268ec60(this, &o); }
};

struct Vec_1426d33e0 {
    Item_1426d33e0* _Myfirst;
    Item_1426d33e0* _Mylast;
    Item_1426d33e0* _Myend;

    void construct(Item_1426d33e0* _Ptr, const Item_1426d33e0& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_1426d33e0(_Val);
    }
    void push_back(const Item_1426d33e0& _Val);
};

void Vec_1426d33e0::push_back(const Item_1426d33e0& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            FUN_1426d2990(this, 1);
        }
        const Item_1426d33e0& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            FUN_1426d2990(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace f4m_1426d33e0

// @f4 0x1426d34b0
namespace f4m_1426d34b0 {
// src: PDB 1.10.155

struct Item_1426d34b0;
void FUN_14268ed30(Item_1426d34b0* dst, const Item_1426d34b0* src);
void FUN_1426d2a30(void* self, size_t count);

struct Item_1426d34b0 {
    uint8_t unk00[0x198];
    Item_1426d34b0(const Item_1426d34b0& o) { FUN_14268ed30(this, &o); }
};

struct Vec_1426d34b0 {
    Item_1426d34b0* _Myfirst;
    Item_1426d34b0* _Mylast;
    Item_1426d34b0* _Myend;

    void construct(Item_1426d34b0* _Ptr, const Item_1426d34b0& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_1426d34b0(_Val);
    }
    void push_back(const Item_1426d34b0& _Val);
};

void Vec_1426d34b0::push_back(const Item_1426d34b0& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            FUN_1426d2a30(this, 1);
        }
        const Item_1426d34b0& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            FUN_1426d2a30(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace f4m_1426d34b0

// @f4 0x1426d3590
namespace f4m_1426d3590 {
class Element_FUN_14268f020
{
public:
    Element_FUN_14268f020(const Element_FUN_14268f020& other);
    char data[0x298];
};

template <class T>
struct Alloc_1426d3590
{
    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
};

class Vec_1426d3590;
void FUN_1426d2ad0(Vec_1426d3590* v, size_t count);

class Vec_1426d3590 : public Alloc_1426d3590<Element_FUN_14268f020>
{
public:
    void FUN_1426d3590(const Element_FUN_14268f020& value);

    Element_FUN_14268f020* first;
    Element_FUN_14268f020* last;
    Element_FUN_14268f020* end;
};

void Vec_1426d3590::FUN_1426d3590(const Element_FUN_14268f020& value)
{
    if (&value < last && first <= &value)
    {
        size_t index = &value - first;
        if (last == end)
            FUN_1426d2ad0(this, 1);
        construct(last, first[index]);
    }
    else
    {
        if (last == end)
            FUN_1426d2ad0(this, 1);
        construct(last, value);
    }
    ++last;
}
}   // namespace f4m_1426d3590

// @f4 0x1426d3750
namespace f4m_1426d3750 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426d3750 {
    char data[0x4f8];
};
struct Vector_1426d3750 {
    Element_1426d3750* first;
    Element_1426d3750* last;
    Element_1426d3750* end;
};
void FUN_1426d2720(Vector_1426d3750* vector, size_t count);

// Reserves room for count 0x4f8-byte elements.
void FUN_1426d3750(Vector_1426d3750* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x3385A29DC94203) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426d2720(vector, count);
    }
}
}   // namespace f4m_1426d3750

// @f4 0x1426d37b0
namespace f4m_1426d37b0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426d37b0 {
    char data[0x198];
};
struct Vector_1426d37b0 {
    Element_1426d37b0* first;
    Element_1426d37b0* last;
    Element_1426d37b0* end;
};
void FUN_1426d27f0(Vector_1426d37b0* vector, size_t count);

// Reserves room for count 0x198-byte elements.
void FUN_1426d37b0(Vector_1426d37b0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0xA0A0A0A0A0A0A0) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426d27f0(vector, count);
    }
}
}   // namespace f4m_1426d37b0

// @f4 0x1426d3810
namespace f4m_1426d3810 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426d3810 {
    char data[0x298];
};
struct Vector_1426d3810 {
    Element_1426d3810* first;
    Element_1426d3810* last;
    Element_1426d3810* end;
};
void FUN_1426d28c0(Vector_1426d3810* vector, size_t count);

// Reserves room for count 0x298-byte elements.
void FUN_1426d3810(Vector_1426d3810* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x62B2E43DAFCEA6) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426d28c0(vector, count);
    }
}
}   // namespace f4m_1426d3810

// @f4 0x1426d3890
namespace f4m_1426d3890 {
// FUN_1426d3890: reads the value of a key from a JSON object into the destination through FUN_14262b5d0. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void FUN_14262b5d0(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int FUN_1426a0030(JsonObject* object, const char* key, EscapedStringView* view);
void FUN_142694bc0(Log* log, const char* format, ...);

bool FUN_1426d3890(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (FUN_1426a0030(reader->object, key, &view) == 0)
    {
        FUN_14262b5d0(&view, destination);
        return true;
    }
    FUN_142694bc0(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace f4m_1426d3890

// @f4 0x1426d3920
namespace f4m_1426d3920 {
// FUN_1426d3920: reads the value of a key from a JSON object into the destination through FUN_1426d39b0. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void FUN_1426d39b0(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int FUN_1426a0030(JsonObject* object, const char* key, EscapedStringView* view);
void FUN_142694bc0(Log* log, const char* format, ...);

bool FUN_1426d3920(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (FUN_1426a0030(reader->object, key, &view) == 0)
    {
        FUN_1426d39b0(&view, destination);
        return true;
    }
    FUN_142694bc0(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace f4m_1426d3920

// @f4 0x1426d39b0
namespace f4m_1426d39b0 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_14263d5d0(void* output, const char* bytes, unsigned int count);
size_t FUN_1426d3a60(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_1426d39b0(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_1426d3a60(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = FUN_14260e980(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        FUN_14263d5d0(output, &value, 1);
    }
}
}   // namespace f4m_1426d39b0

// @f4 0x1426d3a60
namespace f4m_1426d3a60 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426d3a60

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_14263d5d0(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_1426d3a60(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = FUN_14259b7f0(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                FUN_14263d5d0(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_14263d5d0(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_14263d5d0(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_14263d5d0(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_1426d3a60

// @f4 0x1426d3be0
namespace f4m_1426d3be0 {
struct JsonObject;
struct ErrorMessage;
struct EscapedStringView {
  const char *data;
  size_t size;
  EscapedStringView() : data(0), size(0) {}
};
template <unsigned N> struct MessageString {
  char *begin;
  char *end;
  char *heapEnd;
  size_t capacity;
  char local[N];
  const char *text() const { return heapEnd == begin ? local : begin; }
};
struct BalanceMessage {
  unsigned typeID, messageID, language;
  MessageString<64> title;
  MessageString<504> content;
  MessageString<32> version;
  MessageString<40> creationTime;
  MessageString<64> creationAuthor;
  MessageString<40> updateTime;
  MessageString<64> updateAuthor;
  MessageString<16> languageName;
};
static const unsigned __int64 missingJsonField = 0x2000000000005ULL;

struct Conversion {
  const char *name;
  const JsonObject *object;
  unsigned __int64 *status;
  ErrorMessage *message;
  bool FUN_1426de910(const char *, unsigned &, bool) const;
};
int FUN_1426a0030(const JsonObject *, const char *, EscapedStringView *);
void FUN_14262b5d0(const EscapedStringView *, MessageString<16> *);
void FUN_142624c00(const EscapedStringView *, MessageString<64> *);
void FUN_1426d39b0(const EscapedStringView *, MessageString<504> *);
void UnescapeString(const EscapedStringView *, void *);
void FUN_1426a1070(const EscapedStringView *, MessageString<40> *);
unsigned FUN_1425acda0(const char *);
ErrorMessage *FUN_142694bc0(ErrorMessage *, const char *, ...);

// src: STRING "ConvertBalance"
bool ConvertBalance(const JsonObject *object, BalanceMessage *output,
                    unsigned __int64 *status, ErrorMessage *message) {
  Conversion conversion = {"ConvertBalance", object, status, message};
  auto missing = [message, status](const char *key) {
    FUN_142694bc0(message, "%s: \"%s\" not found in JSON", "ConvertBalance",
                  key);
    *status = missingJsonField;
    return false;
  };
  unsigned typeID;
  if (!conversion.FUN_1426de910("type_id", typeID, false))
    return false;
  output->typeID = typeID;
  unsigned messageID;
  if (!conversion.FUN_1426de910("message_id", messageID, false))
    return false;
  output->messageID = messageID;

  {
    EscapedStringView value;
    if (FUN_1426a0030(object, "lang", &value) == 0) {
      FUN_14262b5d0(&value, &output->languageName);
      output->language = FUN_1425acda0(output->languageName.text());
    } else {
      return missing("lang");
    }
  }
  {
    EscapedStringView value;
    if (FUN_1426a0030(object, "title", &value) == 0) {
      FUN_142624c00(&value, &output->title);
    } else {
      return missing("title");
    }
  }
  {
    EscapedStringView value;
    if (FUN_1426a0030(object, "content", &value) == 0) {
      FUN_1426d39b0(&value, &output->content);
    } else {
      return missing("content");
    }
  }
  {
    EscapedStringView value;
    if (FUN_1426a0030(object, "version", &value) == 0) {
      UnescapeString(&value, &output->version);
    } else {
      return missing("version");
    }
  }
  {
    EscapedStringView value;
    if (FUN_1426a0030(object, "ctime", &value) == 0) {
      FUN_1426a1070(&value, &output->creationTime);
    } else {
      return missing("ctime");
    }
  }
  {
    EscapedStringView value;
    if (FUN_1426a0030(object, "cauthor", &value) == 0) {
      FUN_142624c00(&value, &output->creationAuthor);
    } else {
      return missing("cauthor");
    }
  }
  {
    EscapedStringView value;
    if (FUN_1426a0030(object, "utime", &value) == 0) {
      FUN_1426a1070(&value, &output->updateTime);
    } else {
      return missing("utime");
    }
  }
  {
    EscapedStringView value;
    if (FUN_1426a0030(object, "uauthor", &value) == 0) {
      FUN_142624c00(&value, &output->updateAuthor);
    } else {
      return missing("uauthor");
    }
  }
  *status = 0;
  return true;
}
}   // namespace f4m_1426d3be0

// @f4 0x1426d3eb0
#pragma push_macro("CRYPT_INVALID_ARG")
#pragma push_macro("CTR_COUNTER_BIG_ENDIAN")
#pragma push_macro("CTR_COUNTER_LITTLE_ENDIAN")
#pragma push_macro("LTC_CTR_RFC3686")
#pragma push_macro("MAXBLOCKSIZE")
namespace f4m_1426d3eb0 {
// src: LibTomCrypt (src/modes/ctr/ctr_start.c, named by the assertion strings in the executable): initialises a
// CTR-mode context: checks the cipher, sets the counter width and endianness, keys the cipher, copies the IV,
// optionally pre-increments it (RFC 3686) and encrypts the first pad.

extern "C" void FUN_1426b57b0(const char* v, const char* s, int d);   // crypt_argchk
extern "C" int FUN_1426e2110(int idx);                                 // cipher_is_valid

#define MAXBLOCKSIZE 128
#define CRYPT_INVALID_ARG 16
#define CTR_COUNTER_LITTLE_ENDIAN 0x0000
#define CTR_COUNTER_BIG_ENDIAN 0x1000
#define LTC_CTR_RFC3686 0x2000

// src: LibTomCrypt (symmetric_key, opaque here)
union symmetric_key;

// src: LibTomCrypt (ltc_cipher_descriptor, the fields used here)
struct ltc_cipher_descriptor
{
    const char* name;                   // 00
    unsigned char ID;                   // 08
    int min_key_length;                 // 0c
    int max_key_length;                 // 10
    int block_length;                   // 14
    int default_rounds;                 // 18
    int (*setup)(const unsigned char* key, int keylen, int num_rounds, symmetric_key* skey);                // 20
    int (*ecb_encrypt)(const unsigned char* pt, unsigned char* ct, symmetric_key* skey);                     // 28
    int (*ecb_decrypt)(const unsigned char* ct, unsigned char* pt, symmetric_key* skey);                     // 30
    int (*test)(void);                  // 38
    void (*done)(symmetric_key* skey);  // 40
    int (*keysize)(int* keysize);       // 48
    void* accel[14];                    // 50 (accelerated mode entry points)
};

// cipher_descriptor[]
extern "C" ltc_cipher_descriptor DAT_14671cd50[];

// src: LibTomCrypt (symmetric_CTR)
struct symmetric_CTR
{
    int cipher;                         // 000
    int blocklen;                       // 004
    int padlen;                         // 008
    int mode;                           // 00c
    int ctrlen;                         // 010
    unsigned char ctr[MAXBLOCKSIZE];    // 014
    unsigned char pad[MAXBLOCKSIZE];    // 094
    __declspec(align(8)) unsigned char key[1];  // 118 (symmetric_key)
};

extern "C" int ctr_start(int cipher, const unsigned char* IV, const unsigned char* key, int keylen,
                         int num_rounds, int ctr_mode, symmetric_CTR* ctr)
{
    int x, err;

    if (!(IV != 0))
        FUN_1426b57b0("IV != NULL", "src\\modes\\ctr\\ctr_start.c", 40);
    if (!(key != 0))
        FUN_1426b57b0("key != NULL", "src\\modes\\ctr\\ctr_start.c", 41);
    if (!(ctr != 0))
        FUN_1426b57b0("ctr != NULL", "src\\modes\\ctr\\ctr_start.c", 42);

    /* bad param? */
    if ((err = FUN_1426e2110(cipher)) != 0)
        return err;

    /* ctrlen == counter width */
    ctr->ctrlen = (ctr_mode & 255) ? (ctr_mode & 255) : DAT_14671cd50[cipher].block_length;
    if (ctr->ctrlen > DAT_14671cd50[cipher].block_length)
        return CRYPT_INVALID_ARG;

    if ((ctr_mode & 0x1000) == CTR_COUNTER_BIG_ENDIAN)
        ctr->ctrlen = DAT_14671cd50[cipher].block_length - ctr->ctrlen;

    /* setup cipher */
    if ((err = DAT_14671cd50[cipher].setup(key, keylen, num_rounds, (symmetric_key*)ctr->key)) != 0)
        return err;

    /* copy ctr */
    ctr->blocklen = DAT_14671cd50[cipher].block_length;
    ctr->cipher = cipher;
    ctr->padlen = 0;
    ctr->mode = ctr_mode & 0x1000;
    for (x = 0; x < ctr->blocklen; x++)
        ctr->ctr[x] = IV[x];

    if (ctr_mode & LTC_CTR_RFC3686)
    {
        /* increment the IV as per RFC 3686 */
        if (ctr->mode == CTR_COUNTER_LITTLE_ENDIAN)
        {
            for (x = 0; x < ctr->ctrlen; x++)
            {
                ctr->ctr[x] = (ctr->ctr[x] + (unsigned char)1) & (unsigned char)255;
                if (ctr->ctr[x] != (unsigned char)0)
                    break;
            }
        }
        else
        {
            for (x = ctr->blocklen - 1; x >= ctr->ctrlen; x--)
            {
                ctr->ctr[x] = (ctr->ctr[x] + (unsigned char)1) & (unsigned char)255;
                if (ctr->ctr[x] != (unsigned char)0)
                    break;
            }
        }
    }

    return DAT_14671cd50[ctr->cipher].ecb_encrypt(ctr->ctr, ctr->pad, (symmetric_key*)ctr->key);
}
}   // namespace f4m_1426d3eb0
#pragma pop_macro("CRYPT_INVALID_ARG")
#pragma pop_macro("CTR_COUNTER_BIG_ENDIAN")
#pragma pop_macro("CTR_COUNTER_LITTLE_ENDIAN")
#pragma pop_macro("LTC_CTR_RFC3686")
#pragma pop_macro("MAXBLOCKSIZE")
