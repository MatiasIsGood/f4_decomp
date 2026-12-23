// src/f4staging/f4blk_1426c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <ctype.h>
#include <windows.h>
#include <new>

// @f4 0x1426ca010
namespace f4m_1426ca010 {
struct TrimmedString_1426ca010
{
    char* data;  
    int64_t length;  
};

TrimmedString_1426ca010* FUN_1426ca010(TrimmedString_1426ca010* str)
{
    int64_t index = str->length - 1;
    if (index >= 0)
    {
        do
        {
            char ch = str->data[index];
            if (!isspace((int)ch))
            {
                char shifted = (char)(ch - 0x5b);
                if ((shifted & 0xfd) != 0)
                    break;
            }
            --index;
        } while (index >= 0);
    }
    ++index;
    str->length = index;
    return str;
}
}   // namespace f4m_1426ca010

// @f4 0x1426ca070
namespace f4m_1426ca070 {
struct StringView
{
    const char* data;
    int64_t length;
};

StringView* FUN_1426ca070(StringView* text)
{
    int64_t index = text->length - 1;
    while (index >= 0)
    {
        char character = text->data[index];
        if (isspace(character) || character == '\\' || character == '"')
            --index;
        else
            break;
    }
    text->length = index + 1;
    return text;
}
}   // namespace f4m_1426ca070

// @f4 0x1426ca0d0
namespace f4m_1426ca0d0 {
struct StringView
{
    const char* data;
    int64_t length;
};

StringView* FUN_1426ca0d0(StringView* text)
{
    int64_t index = text->length - 1;
    while (index >= 0)
    {
        char character = text->data[index];
        if (isspace(character) || character == '\\' || character == '"')
            --index;
        else
            break;
    }
    text->length = index + 1;
    return text;
}
}   // namespace f4m_1426ca0d0

// @f4 0x1426ca130
namespace f4m_1426ca130 {
// A string view the trim works on.  src: reasoned name
struct TextView {
    const char* data;  // +0x00
    size_t length;     // +0x08
};

// Trims whitespace and brackets from both ends of the view.  src: reasoned name
TextView* FUN_1426ca130(TextView* self)
{
    while (self->length > 0)
    {
        char value = self->data[0];
        if (!isspace(value) && value != '[' && value != ']')
            break;

        ++self->data;
        --self->length;
    }

    intptr_t index = static_cast<intptr_t>(self->length) - 1;
    while (index >= 0)
    {
        char value = self->data[index];
        if (!isspace(value) && value != '[' && value != ']')
            break;

        --index;
    }

    self->length = static_cast<size_t>(index + 1);
    return self;
}
}   // namespace f4m_1426ca130

// @f4 0x1426ca1d0
namespace f4m_1426ca1d0 {
extern "C" void* DAT_142c17988;

struct Cls_1426ca1d0 {
    const char* data;
    uint64_t size;
};

extern "C" Cls_1426ca1d0* FUN_1426ca1d0(Cls_1426ca1d0* self)
{
    while (self->size > 0) {
        char c = *self->data;
        if ((reinterpret_cast<int(__cdecl*)(int)>(DAT_142c17988))(static_cast<int>(c)) == 0 && c != '\\' && c != '"') {
            break;
        }
        ++self->data;
        --self->size;
    }
    int64_t i = static_cast<int64_t>(self->size) - 1;
    if (i >= 0) {
        do {
            char c = self->data[i];
            if ((reinterpret_cast<int(__cdecl*)(int)>(DAT_142c17988))(static_cast<int>(c)) == 0 && c != '\\' && c != '"') {
                break;
            }
            --i;
        } while (i >= 0);
    }
    self->size = static_cast<uint64_t>(i + 1);
    return self;
}
}   // namespace f4m_1426ca1d0

// @f4 0x1426ca270
namespace f4m_1426ca270 {
extern "C" void* DAT_142c17988;

struct Cls_1426ca1d0 {
    const char* data;
    uint64_t size;
};

extern "C" Cls_1426ca1d0* FUN_1426ca270(Cls_1426ca1d0* self)
{
    while (self->size > 0) {
        char c = *self->data;
        if ((reinterpret_cast<int(__cdecl*)(int)>(DAT_142c17988))(static_cast<int>(c)) == 0 && c != '\\' && c != '"') {
            break;
        }
        ++self->data;
        --self->size;
    }
    int64_t i = static_cast<int64_t>(self->size) - 1;
    if (i >= 0) {
        do {
            char c = self->data[i];
            if ((reinterpret_cast<int(__cdecl*)(int)>(DAT_142c17988))(static_cast<int>(c)) == 0 && c != '\\' && c != '"') {
                break;
            }
            --i;
        } while (i >= 0);
    }
    self->size = static_cast<uint64_t>(i + 1);
    return self;
}
}   // namespace f4m_1426ca270

// @f4 0x1426ca5b0
namespace f4m_1426ca5b0 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426ca5b0

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_142673c00(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_1426ca5b0(const char* const pSrc, size_t length, FixedString128* out)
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
                FUN_142673c00(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_142673c00(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_142673c00(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_142673c00(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_1426ca5b0

// @f4 0x1426ca730
namespace f4m_1426ca730 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426ca730

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_142612520(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_1426ca730(const char* const pSrc, size_t length, FixedString128* out)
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
                FUN_142612520(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_142612520(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_142612520(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_142612520(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_1426ca730

// @f4 0x1426ca8b0
namespace f4m_1426ca8b0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142634f90

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_1426715f0(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_1426ca8b0(const char* const pSrc, size_t length, FixedString128* out)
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
                FUN_1426715f0(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_1426715f0(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_1426715f0(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_1426715f0(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_1426ca8b0

// @f4 0x1426caa30
namespace f4m_1426caa30 {
extern "C" __declspec(dllimport) int __cdecl isspace(int c);

const char* FUN_1426caa30(const char* first, const char* last)
{
    const char* p = first;
    if (p != last)
    {
        do
        {
            char c = *p;
            if (isspace(c) || c == ',')
                break;
            ++p;
        } while (p != last);
    }
    return p;
}
}   // namespace f4m_1426caa30

// @f4 0x1426caab0
namespace f4m_1426caab0 {
extern "C" __declspec(dllimport) int __cdecl isspace(int c);

const char* FUN_1426caab0(const char* first, const char* last)
{
    const char* p = first;
    if (p != last)
    {
        do
        {
            char c = *p;
            if (isspace(c) || c == ',')
                break;
            ++p;
        } while (p != last);
    }
    return p;
}
}   // namespace f4m_1426caab0

// @f4 0x1426cacd0
namespace f4m_1426cacd0 {
struct OwnedBlock
{
    void* data;       
    void* end;        
    void* unk10;      
    void* capacity;   
};

extern void (*DAT_1465a34c0)(void*);

void FUN_1426cacd0(OwnedBlock* block)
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
}   // namespace f4m_1426cacd0

// @f4 0x1426cadc0
namespace f4m_1426cadc0 {
// True for white space or a square bracket.
bool FUN_1426cadc0(void* unused, char c)
{
    return isspace(c) || c == '[' || c == ']';
}
}   // namespace f4m_1426cadc0

// @f4 0x1426cadf0
namespace f4m_1426cadf0 {
// Returns the first whitespace or ',' character of the referenced text (or its end).
struct TextRange_1426cadf0
{
    const char* data;
    unsigned __int64 length;
    const char* begin() const { return data; }
    const char* end() const { return length + data; }
};

struct Tokenizer_1426cadf0
{
    const char* FUN_1426cadf0() const;
    TextRange_1426cadf0* text;
};

const char* Tokenizer_1426cadf0::FUN_1426cadf0() const
{
    const char* end = text->end();
    const char* p = text->begin();
    for (; p != end; ++p)
    {
        char c = *p;
        if (isspace(c) || c == ',')
            break;
    }
    return p;
}
}   // namespace f4m_1426cadf0

// @f4 0x1426cae50
namespace f4m_1426cae50 {
// True for white space, a backslash or a double quote.
bool FUN_1426cae50(void* unused, char c)
{
    return isspace(c) || c == '\\' || c == '"';
}
}   // namespace f4m_1426cae50

// @f4 0x1426cae80
namespace f4m_1426cae80 {
// True for white space or a comma.
bool FUN_1426cae80(void* unused, char c)
{
    return isspace(c) || c == ',';
}
}   // namespace f4m_1426cae80

// @f4 0x1426caeb0
namespace f4m_1426caeb0 {
// True for white space, a backslash or a double quote.
bool FUN_1426caeb0(void* unused, char c)
{
    return isspace(c) || c == '\\' || c == '"';
}
}   // namespace f4m_1426caeb0

// @f4 0x1426caee0
namespace f4m_1426caee0 {
namespace bnet {
namespace _impl {

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

class ElementNode;

typedef _impl::TextBuffer<0x200> ErrorText;

// A value that may be unset.  src: f4decomp_symbols.json (mangled names)
template <class T, int N>
class __declspec(align(16)) Optional {
public:
    Optional() : m_bSet(false) {}
    Optional(const T& arValue)
    {
        m_bSet = true;
        new (m_acStorage) T(arValue);
    }

private:
    char m_acStorage[sizeof(T)];
    bool m_bSet;
};
}  // namespace bnet

// Reads a bool child, reporting a missing required one in the caller's name.
struct Unknown1426caee0ConvertBool {
    bool FUN_1426de750(const char* apName, bool& arValue, bool abOptional) const;

    const char* pFunction;
    const bnet::ElementNode* pNode;
    uint64_t* pError;
    bnet::ErrorText* pErrorText;
};

// A flag read from the reply, with a count that starts at zero.
struct Unknown1426caee0Flag {
    Unknown1426caee0Flag() : iCount(0) {}

    bool bValue;
    int iCount;
};

// "both flags set" message.
extern const char DAT_1430724f8[];

// Formats into the error text.
void FUN_142694bc0(bnet::ErrorText* apText, const char* apFormat, ...);

// Reads the not-yet-valid and expired flags into a validity state.
struct Unknown1426caee0ConvertValidity {
    bnet::Optional<int, 1> FUN_1426caee0(const char* apNotYetValid, const char* apExpired) const;

    Unknown1426caee0ConvertBool kConvert;
    uint64_t* pError;
    bnet::ErrorText* pErrorText;
};

// Reads the two optional flags: neither = valid (1); not yet valid = 2, or 3 when also expired;
// expired alone is reported as an error.  src: reasoned from the code (bnet SDK entitlement parser)
bnet::Optional<int, 1> Unknown1426caee0ConvertValidity::FUN_1426caee0(const char* apNotYetValid,
    const char* apExpired) const
{
    Unknown1426caee0Flag kExpired;
    bool bNotYetValid;
    if (!kConvert.FUN_1426de750(apNotYetValid, bNotYetValid, true)) {
        bNotYetValid = false;
    }
    if (!kConvert.FUN_1426de750(apExpired, kExpired.bValue, true)) {
        kExpired.bValue = false;
    }
    bool bExpired = kExpired.bValue;
    if (bNotYetValid) {
        if (bExpired) {
            *pError = 0x0002000000000006ull;
            FUN_142694bc0(pErrorText, DAT_1430724f8, bNotYetValid, apExpired);
            return bnet::Optional<int, 1>();
        }
        return 1;
    }
    if (bExpired) {
        return 3;
    }
    return 2;
}
}   // namespace f4m_1426caee0

// @f4 0x1426cafc0
namespace f4m_1426cafc0 {
struct Reference { void *value; };
void FUN_1426de750(void *a, void *b, void *c, bool flag);

void FUN_1426cafc0(void *a, Reference unused, void *c)
{
    FUN_1426de750(a, unused.value, c, true);
}
}   // namespace f4m_1426cafc0

// @f4 0x1426caff0
namespace f4m_1426caff0 {
struct Reference { void *value; };
void FUN_1426de890(void *a, void *b, void *c, bool flag);

void FUN_1426caff0(void *a, Reference unused, void *c)
{
    FUN_1426de890(a, unused.value, c, true);
}
}   // namespace f4m_1426caff0
