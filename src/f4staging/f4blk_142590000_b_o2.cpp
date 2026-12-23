// src/f4staging/f4blk_142590000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <new>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>
#include <string>
#include <algorithm>
#include <wchar.h>
#include <stdio.h>
#include <assert.h>
#include <ctype.h>
#include <windows.h>
#include <intrin.h>
#include <utility>

// @f4 0x14259b000
namespace f4m_14259b000 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259b000(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259b000

// @f4 0x14259b040
namespace f4m_14259b040 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14259b040 {
    void* ptr;
};

extern "C" void FUN_14259b040(Cls_14259b040* self, void* value)
{
    void* old = self->ptr;
    if (value != old) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, old, false);
        self->ptr = value;
    }
}
}   // namespace f4m_14259b040

// @f4 0x14259b0a0
namespace f4m_14259b0a0 {
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void FUN_14259b0a0(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}
}   // namespace f4m_14259b0a0

// @f4 0x14259b0e0
namespace f4m_14259b0e0 {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

typedef std::vector<char, bnet::_impl::StdAllocator<char> > ByteVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<char> > ByteAlloc;

struct ByteIter
{
    char* m_ptr;
};

struct ByteVector;
ByteIter* FUN_14259a190(ByteVector* a_vector, ByteIter* a_result, ByteIter a_first, ByteIter a_last);

void FUN_14258a740(char* first, size_t count, ByteAlloc& al, char* val, std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitDefFillN(char* first, size_t count, ByteAlloc& al, char* val, std::_Scalar_ptr_iterator_tag)
{
    FUN_14258a740(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct ByteVector : ByteVec
{
    void FUN_142598ad0(size_t count);
    void FUN_14259b0e0(size_t _Newsize);
};

void ByteVector::FUN_14259b0e0(size_t _Newsize)
{
    if (_Newsize < size())
    {
        ByteIter result;
        ByteIter first = { this->_Myfirst + _Newsize };
        ByteIter last = { this->_Mylast };
        FUN_14259a190(this, &result, first, last);
    }
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        size_t _Count = _Newsize - size();
        if (_Unused_capacity() < _Count)
        {
            if (max_size() - size() < _Count)
                _Xlen();
            size_t wanted = size() + _Count;
            size_t capacity = this->capacity();
            capacity = max_size() - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
            if (capacity < wanted)
                capacity = wanted;
            FUN_142598ad0(capacity);
        }
        try
        {
            UninitDefFillN(this->_Mylast, _Newsize - size(), _Alval, std::_Val_type(this->_Mylast), std::_Ptr_cat(this->_Mylast, this->_Mylast));
        }
        catch (...)
        {
            _Tidy();
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace f4m_14259b0e0

// @f4 0x14259b3a0
namespace f4m_14259b3a0 {
// zlib 1.2.7 (the version string "1.2.7" is passed to deflateInit_ here), compress.c.

typedef unsigned char Bytef;
typedef unsigned int uInt;
typedef unsigned long uLong;
typedef unsigned long uLongf;
typedef void* voidpf;
typedef voidpf (*alloc_func)(voidpf opaque, uInt items, uInt size);
typedef void (*free_func)(voidpf opaque, voidpf address);

struct internal_state;

// src: zlib.h
struct z_stream
{
    const Bytef* next_in;
    uInt avail_in;
    uLong total_in;
    Bytef* next_out;
    uInt avail_out;
    uLong total_out;
    const char* msg;
    internal_state* state;
    alloc_func zalloc;
    free_func zfree;
    voidpf opaque;
    int data_type;
    uLong adler;
    uLong reserved;
};

enum { Z_OK = 0, Z_STREAM_END = 1, Z_FINISH = 4, Z_BUF_ERROR = -5 };

int FUN_141b65b40(z_stream* strm, int level, const char* version, int stream_size);  // deflateInit_
int FUN_141b64ae0(z_stream* strm, int flush);                                       // deflate
int FUN_141b657d0(z_stream* strm);                                                  // deflateEnd

// src: zlib 1.2.7 compress.c
int compress2(Bytef* dest, uLongf* destLen, const Bytef* source, uLong sourceLen, int level)
{
    z_stream stream;
    int err;

    stream.next_in = source;
    stream.avail_in = (uInt)sourceLen;
    stream.next_out = dest;
    stream.avail_out = (uInt)*destLen;
    if ((uLong)stream.avail_out != *destLen) return Z_BUF_ERROR;

    stream.zalloc = (alloc_func)0;
    stream.zfree = (free_func)0;
    stream.opaque = (voidpf)0;

    err = FUN_141b65b40(&stream, level, "1.2.7", (int)sizeof(z_stream));
    if (err != Z_OK) return err;

    err = FUN_141b64ae0(&stream, Z_FINISH);
    if (err != Z_STREAM_END) {
        FUN_141b657d0(&stream);
        return err == Z_OK ? Z_BUF_ERROR : err;
    }
    *destLen = stream.total_out;

    err = FUN_141b657d0(&stream);
    return err;
}
}   // namespace f4m_14259b3a0

// @f4 0x14259b450
namespace f4m_14259b450 {
// src: REASONED 0x14259b450
//
// Forwards its four arguments to the worker at 0x14259b3a0 with a trailing -1
// flag. Neither this function nor the worker it calls is named in the build's
// symbols, so both keep their addresses as names.

void FUN_14259b3a0(void* a_p1, void* a_p2, void* a_p3, void* a_p4, int a_flag);

void FUN_14259b450(void* a_p1, void* a_p2, void* a_p3, void* a_p4)
{
	FUN_14259b3a0(a_p1, a_p2, a_p3, a_p4, -1);
}
}   // namespace f4m_14259b450

// @f4 0x14259b490
namespace f4m_14259b490 {
uint64_t FUN_14259b4e0(uint32_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1465a22c8;
extern uint32_t DAT_1438b09d4;
extern uint32_t DAT_1438b09d8;
extern unsigned char DAT_14303c610[];

uint8_t FUN_14259b490(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = DAT_1465a22c8;
    if (value1 == 0) {
        return 0;
    }
    const uint32_t value2 = DAT_1438b09d4;
    if (static_cast<int32_t>(value2) > static_cast<int32_t>(6)) {
        return 0;
    }
    const uint32_t value3 = DAT_1438b09d8;
    if (static_cast<int32_t>(value3) < static_cast<int32_t>(0)) {
        return 0;
    }
    FUN_14259b4e0(6, reinterpret_cast<uintptr_t>(DAT_14303c610), arg3, arg4, arg1, arg2);
    return 0;
}
}   // namespace f4m_14259b490

// @f4 0x14259b4e0
namespace f4m_14259b4e0 {
// Whether the channel's messages are written.  src: reasoned name
extern bool DAT_1438b09dc;
// The channel's id.  src: reasoned name
extern int32_t DAT_1465a22d0;

// Writes one formatted message to a log channel.  src: reasoned name
void FUN_1425a7380(int32_t level, int32_t channel, const char* channelName, const char* format, va_list args);

// Logs a formatted message on the "BDK Assert" channel when it is enabled.  src: STRING "BDK Assert"
void FUN_14259b4e0(int32_t level, const char* format, ...)
{
    if (DAT_1438b09dc) {
        va_list args;
        va_start(args, format);
        FUN_1425a7380(level, DAT_1465a22d0, "BDK Assert", format, args);
    }
}
}   // namespace f4m_14259b4e0

// @f4 0x14259b530
namespace f4m_14259b530 {
extern void* DAT_1438b0978;

void FUN_14259b530(void* rcx)
{
    DAT_1438b0978 = rcx;
}
}   // namespace f4m_14259b530

// @f4 0x14259b540
namespace f4m_14259b540 {
extern "C" {
    extern void* DAT_1438b0978;
}

extern "C" void FUN_14259b540()
{
    void* func_ptr = DAT_1438b0978;

    if (func_ptr != nullptr)
    {
        void (*target_func)() = (void (*)())func_ptr;
        target_func();
    }
}
}   // namespace f4m_14259b540

// @f4 0x14259b5e0
namespace f4m_14259b5e0 {
int FUN_14259b5e0(const void* first, const void* second, uint64_t length)
{
    if (length == 0)
        return 0;

    return memcmp(first, second, length);
}
}   // namespace f4m_14259b5e0

// @f4 0x14259b5f0
namespace f4m_14259b5f0 {
int FUN_14259b5f0(const wchar_t* a, const wchar_t* b)
{
    typedef std::char_traits<wchar_t> Traits;
    size_t lenA = Traits::length(a) + 1;
    size_t lenB = Traits::length(b) + 1;
    return Traits::compare(a, b, (std::min)(lenA, lenB));
}
}   // namespace f4m_14259b5f0

// @f4 0x14259b690
namespace f4m_14259b690 {
int FUN_14259b690(const wchar_t* a, const wchar_t* b, unsigned __int64 c)
{
    const wchar_t* p = a;
    if (c == 0)
    {
        return 0;
    }

    while (c > 0)
    {
        if (*p != *b)
        {
            int result = 1;
            unsigned int other = -1;
            if (*p < *b)
            {
                result = (int)other;
                other = 1;
            }
            return result;
        }
        p++;
        b++;
        c--;
    }
    return 0;
}
}   // namespace f4m_14259b690

// @f4 0x14259b6d0
namespace f4m_14259b6d0 {
extern void (*DAT_142c18038)(void);

void FUN_14259b6d0(void)
{
    DAT_142c18038();
    return;
}
}   // namespace f4m_14259b6d0

// @f4 0x14259b6e0
namespace f4m_14259b6e0 {
extern void (*DAT_142c18018)(void);

void FUN_14259b6e0(void)
{
    DAT_142c18018();
    return;
}
}   // namespace f4m_14259b6e0

// @f4 0x14259b6f0
namespace f4m_14259b6f0 {
// Converts a narrowed string into the caller's buffer and returns the number of
// wide characters written, not counting the terminator, or -1 on failure.
// src: reasoned name
size_t Convert(wchar_t* dst, size_t size, const char* src, size_t count)
{
    size_t written = 0;
    if (mbsrtowcs_s(&written, dst, size, &src, count, NULL) != 0)
        return -1;
    return written - 1;
}
}   // namespace f4m_14259b6f0

// @f4 0x14259b740
namespace f4m_14259b740 {
// Returns the length of the null-terminated string (0 for an empty one).
size_t FUN_14259b740(const char* text)
{
    if (*text == 0) {
        return 0;
    }
    return strlen(text);
}
}   // namespace f4m_14259b740

// @f4 0x14259b760
namespace f4m_14259b760 {
// Returns the length of the null-terminated wide string (0 for an empty one).
size_t FUN_14259b760(const wchar_t* text)
{
    if (*text == 0) {
        return 0;
    }
    return wcslen(text);
}
}   // namespace f4m_14259b760

// @f4 0x14259b780
namespace f4m_14259b780 {
void FUN_14259b560();

void FUN_14259b780(void)
{
    FUN_14259b560();
    return;
}
}   // namespace f4m_14259b780

// @f4 0x14259b790
namespace f4m_14259b790 {
int FUN_14259b790(const void* first, const void* second, uint64_t length)
{
    if (length == 0)
        return 0;

    return memcmp(first, second, length);
}
}   // namespace f4m_14259b790

// @f4 0x14259b7a0
namespace f4m_14259b7a0 {
int __cdecl FUN_14259b5f0(const wchar_t* left, const wchar_t* right);

// src: reasoned tail-call wrapper for the wide-string comparison at 0x14259b5f0
int __cdecl CompareWideStringsThunk(const wchar_t* left, const wchar_t* right)
{
    return FUN_14259b5f0(left, right);
}
}   // namespace f4m_14259b7a0

// @f4 0x14259b7b0
namespace f4m_14259b7b0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

int FUN_14259b7b0(const wchar_t* a, const wchar_t* b, unsigned __int64 c)
{
    const wchar_t* p = a;
    if (c == 0)
    {
        return 0;
    }

    while (c > 0)
    {
        if (*p != *b)
        {
            int result = 1;
            unsigned int other = -1;
            if (*p < *b)
            {
                result = (int)other;
                other = 1;
            }
            return result;
        }
        p++;
        b++;
        c--;
    }
    return 0;
}
}   // namespace f4m_14259b7b0

// @f4 0x14259b7f0
namespace f4m_14259b7f0 {
extern wchar_t DAT_14303c630[];
extern wchar_t DAT_14303c660[];

// Parses a four-digit hexadecimal field from the input text.
unsigned short FUN_14259b7f0(const char* text)
{
    unsigned short value;
    if (sscanf_s(text, "%4hx", &value) != 1)
        _wassert(DAT_14303c660, DAT_14303c630, 0x19f);
    return value;
}
}   // namespace f4m_14259b7f0

// @f4 0x14259b830
namespace f4m_14259b830 {
uint64_t FUN_14259b830(const uint8_t* str, uint8_t ch)
{
    uint64_t count = 0;
    while (*str != 0)
    {
        if (*str == ch)
        {
            count++;
        }
        str++;
    }
    return count;
}
}   // namespace f4m_14259b830

// @f4 0x14259b860
namespace f4m_14259b860 {
// src: reasoned - finds a signed-byte character in a null-terminated string.
const char* FindSignedCharacter(const char* text, signed char character)
{
    return strchr(text, character);
}
}   // namespace f4m_14259b860

// @f4 0x14259b870
namespace f4m_14259b870 {
extern void (*DAT_142c17e60)(void);

void FUN_14259b870(void)
{
    DAT_142c17e60();
    return;
}
}   // namespace f4m_14259b870

// @f4 0x14259b880
namespace f4m_14259b880 {
// src: reasoned - finds a signed-byte character in a null-terminated string.
const char* FindSignedCharacter_14259b880(const char* text, signed char character)
{
    return strchr(text, character);
}
}   // namespace f4m_14259b880

// @f4 0x14259b890
namespace f4m_14259b890 {
extern void (*DAT_142c17e60)(void);

void FUN_14259b890(void)
{
    DAT_142c17e60();
    return;
}
}   // namespace f4m_14259b890

// @f4 0x14259b8a0
namespace f4m_14259b8a0 {
extern void (*DAT_142c17b20)(void);

void FUN_14259b8a0(void)
{
    DAT_142c17b20();
    return;
}
}   // namespace f4m_14259b8a0

// @f4 0x14259b8b0
namespace f4m_14259b8b0 {
extern void (*DAT_142c17b20)(void);

void FUN_14259b8b0(void)
{
    DAT_142c17b20();
    return;
}
}   // namespace f4m_14259b8b0

// @f4 0x14259b8c0
namespace f4m_14259b8c0 {
bool FUN_14259b8c0(char character)
{
    return (character >= 'a' && character <= 'z') || (character >= 'A' && character <= 'Z') || (character >= '0' && character <= '9');
}
}   // namespace f4m_14259b8c0

// @f4 0x14259b8f0
namespace f4m_14259b8f0 {
// True for the characters a URL may contain without percent-encoding: letters, digits, '-', '.', '_' and '~'.
// src: reasoned name (the RFC 3986 unreserved set)
bool IsUrlUnreservedCharacter(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-' || c == '.' || c == '_' || c == '~';
}
}   // namespace f4m_14259b8f0

// @f4 0x14259b920
namespace f4m_14259b920 {
void FUN_14259b920(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg2 == 0)) {
        if (!(arg3 == 0)) {
            if (!(arg1 != 0)) {
                *reinterpret_cast<uint8_t*>(arg2) = static_cast<uint8_t>(arg1);
                return;
            }
            static_cast<uint32_t>(strncpy_s(reinterpret_cast<char*>(arg2), static_cast<size_t>(arg3), reinterpret_cast<const char*>(arg1), static_cast<size_t>((arg4 | 0xffffffffffffffffULL))));
            return;
        }
        return;
    }
    return;
}
}   // namespace f4m_14259b920

// @f4 0x14259b950
namespace f4m_14259b950 {
void FUN_14259b950(const wchar_t* source, wchar_t* destination, size_t capacity)
{
    if (destination && capacity)
    {
        if (!source)
        {
            destination[0] = L'\0';
            return;
        }
        wcsncpy_s(destination, capacity, source, _TRUNCATE);
    }
}
}   // namespace f4m_14259b950

// @f4 0x14259b980
namespace f4m_14259b980 {
// src: reasoned - applies the C character lowercase conversion to a signed byte.
int LowercaseSignedCharacter(signed char character)
{
    return tolower(character);
}
}   // namespace f4m_14259b980

// @f4 0x14259b990
namespace f4m_14259b990 {
void FUN_14259b9f0(char* text, size_t length);
void FUN_14259b990(char* text)
{
    char first = *text;
    if (first != 0)
    {
        size_t length = strlen(text);
        if (length != 0)
        {
            *text = (char)tolower(first);
            FUN_14259b9f0(text + 1, length - 1);
        }
    }
}
}   // namespace f4m_14259b990

// @f4 0x14259b9f0
namespace f4m_14259b9f0 {
extern "C" __declspec(dllimport) int __cdecl tolower(int c);

extern "C" void FUN_14259b9f0(char* str, uint64_t count)
{
    if (count == 0) {
        return;
    }
    do {
        char c = *str;
        if (c == '\0') {
            break;
        }
        *str = static_cast<char>(tolower(static_cast<int>(c)));
        ++str;
    } while (--count);
}
}   // namespace f4m_14259b9f0

// @f4 0x14259ba40
namespace f4m_14259ba40 {
extern "C" __declspec(dllimport) int toupper(int c);

void FUN_14259baa0(char* text, size_t length);

void FUN_14259ba40(char* text)
{
    char first = *text;
    if (first == 0)
        return;
    size_t length = strlen(text);
    if (length == 0)
        return;
    *text = (char)toupper(first);
    FUN_14259baa0(text + 1, length - 1);
}
}   // namespace f4m_14259ba40

// @f4 0x14259baa0
namespace f4m_14259baa0 {
extern "C" void* DAT_142c17fc0;

extern "C" void FUN_14259baa0(char* str, uint64_t count)
{
    if (count == 0) {
        return;
    }
    do {
        char c = *str;
        if (c == '\0') {
            break;
        }
        *str = static_cast<char>(reinterpret_cast<int(__cdecl*)(int)>(DAT_142c17fc0)(static_cast<int>(c)));
        ++str;
    } while (--count);
}
}   // namespace f4m_14259baa0

// @f4 0x14259bae0
namespace f4m_14259bae0 {
size_t FUN_14259bae0(char* buffer, size_t bufferSize, const wchar_t* source, size_t count)
{
    size_t bytesConverted = 0;
    if (wcsrtombs_s(&bytesConverted, buffer, bufferSize, &source, count, NULL) != 0)
        return -1;
    return bytesConverted - 1;
}
}   // namespace f4m_14259bae0

// @f4 0x14259bb30
namespace f4m_14259bb30 {
extern "C" __declspec(dllimport) int __cdecl _vsnprintf(char* a_buffer, size_t a_count, const char* a_format, va_list a_args);

// Formats into a fixed buffer and always terminates it (_vsnprintf leaves it unterminated when the text fills it).
void FUN_14259bb30(char* a_buffer, size_t a_size, const char* a_format, va_list a_args)
{
	_vsnprintf(a_buffer, a_size, a_format, a_args);
	if (a_size && a_buffer)
		a_buffer[a_size - 1] = 0;
}
}   // namespace f4m_14259bb30

// @f4 0x14259bb60
namespace f4m_14259bb60 {
int FUN_14259bb60(wchar_t* buffer, size_t bufferCount, const wchar_t* format, va_list args)
{
    int result = _vswprintf_c_l(buffer, bufferCount, format, NULL, args);
    if (bufferCount != 0 && buffer != 0)
        buffer[bufferCount - 1] = 0;
    return result;
}
}   // namespace f4m_14259bb60

// @f4 0x14259bba0
namespace f4m_14259bba0 {
extern "C" __declspec(dllimport) int __cdecl _vswprintf_c_l(wchar_t* buffer, size_t count, const wchar_t* format, void* locale, va_list arguments);

// Formats into the wide buffer with the current locale (_vswprintf_c_l without a locale).
int FUN_14259bba0(wchar_t* buffer, size_t count, const wchar_t* format, va_list arguments)
{
    return _vswprintf_c_l(buffer, count, format, 0, arguments);
}
}   // namespace f4m_14259bba0

// @f4 0x14259bbf0
namespace f4m_14259bbf0 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator
extern void* (*DAT_1465a34b8)(size_t auiSize);   // the library's allocator

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(DAT_1465a34b8(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { DAT_1465a34c0(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}  // namespace _impl
}  // namespace bnet

// One 0x178-byte entry, ordered by its key.
struct Entry_14259bbf0 {
    unsigned char acData[0x160];
    int iKey;                       // 0x160
    unsigned char acRest[0x14];
};

// A FixedVector of entries: the heap vector, the count and the entries in place.
struct EntryVector_14259bbf0 {
    Entry_14259bbf0* begin() { return !kHeap.empty() ? &*kHeap.begin() : acStatic; }
    Entry_14259bbf0* end() { return !kHeap.empty() ? &*kHeap.begin() + uiCount : acStatic + uiCount; }
    Entry_14259bbf0& operator[](unsigned __int64 auiIndex) { return !kHeap.empty() ? kHeap[auiIndex] : acStatic[auiIndex]; }
    unsigned __int64 size() const { return uiCount; }

    std::vector<Entry_14259bbf0, bnet::_impl::StdAllocator<Entry_14259bbf0> > kHeap;
    unsigned __int64 uiCount;
    Entry_14259bbf0 acStatic[1];
};

// The owner of the entry list.
struct EntryOwner_14259bbf0 {
    Entry_14259bbf0* FUN_14259bbf0(int aiKey, int aiMode);

    unsigned char acHeader[0x68];
    EntryVector_14259bbf0 kEntries;   // 0x68
};

// src: reasoned name 0x14259bbf0: finds the entry for a key: mode 1 the first at or after it (else the last one),
// otherwise the last at or before it, and mode 0 only an exact match.
Entry_14259bbf0* EntryOwner_14259bbf0::FUN_14259bbf0(int aiKey, int aiMode) {
    Entry_14259bbf0* pFound = 0;
    if (aiMode == 1) {
        for (Entry_14259bbf0* pEntry = kEntries.begin(), *pEnd = kEntries.end(); pEntry != pEnd; ++pEntry) {
            pFound = pEntry;
            if (pEntry->iKey >= aiKey)
                break;
        }
    } else {
        for (unsigned __int64 i = kEntries.size(); i != 0;) {
            --i;
            Entry_14259bbf0& kEntry = kEntries[i];
            if (kEntry.iKey <= aiKey) {
                pFound = &kEntry;
                break;
            }
        }
        if (aiMode == 0 && pFound && pFound->iKey != aiKey)
            pFound = 0;
    }
    return pFound;
}
}   // namespace f4m_14259bbf0

// @f4 0x14259bdb0
namespace f4m_14259bdb0 {
uint8_t FUN_14259bdb0(int value)
{
    switch (value)
    {
    case 1: return 0;
    case 2: return 1;
    case 3: return 2;
    case 4: return 6;
    case 5: return 3;
    case 6: return 4;
    case 7: return 5;
    default: return 8;
    }
}
}   // namespace f4m_14259bdb0

// @f4 0x14259be10
namespace f4m_14259be10 {
// Maps 0 to 3, 1 to 2 and 2 to 1; anything else gives 3.  src: reasoned name
int ReverseThreeWayIndex(int value)
{
    switch (value) {
    case 0:
        return 3;
    case 1:
        return 2;
    case 2:
        return 1;
    default:
        return 3;
    }
}
}   // namespace f4m_14259be10

// @f4 0x14259be40
namespace f4m_14259be40 {
// src: reasoned name. The only caller passes the result as the reason of a "bnet::Ugc::Flag" request from BSModsManager;
// reasons 1..7 carry over unchanged and anything else becomes 0.
int ToBNetUgcFlagReason(int reason)
{
    switch (reason) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 7;
    default: return 0;
    }
}
}   // namespace f4m_14259be40

// @f4 0x14259beb0
namespace f4m_14259beb0 {
// Maps a kind to a value (1 -> 1; 2 -> 2; 3 -> 3; 4 -> 4; 5 -> 5; 6 -> 6; 7 -> 7; 8 -> 8; 9 -> 9; 10 -> 10; 11 ->
// 11; 12 -> 12; 13 -> 13; 14 -> 14; 15 -> 15; 16 -> 16; anything else -> 0). Real names unknown.

int32_t FUN_14259beb0(int32_t kind)
{
    switch (kind) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    case 7:
        return 7;
    case 8:
        return 8;
    case 9:
        return 9;
    case 10:
        return 10;
    case 11:
        return 11;
    case 12:
        return 12;
    case 13:
        return 13;
    case 14:
        return 14;
    case 15:
        return 15;
    case 16:
        return 16;
    case 0:
        return 0;
    default:
        return 0;
    }
}
}   // namespace f4m_14259beb0

// @f4 0x14259bf80
namespace f4m_14259bf80 {
// Is the value 0x10?
int FUN_14259bf80(int a_value)
{
	return a_value == 0x10;
}
}   // namespace f4m_14259bf80

// @f4 0x14259bf90
namespace f4m_14259bf90 {
extern "C" __declspec(dllimport) int __stdcall _stricmp(const char*, const char*);
extern "C" const char DAT_14303c70c;
extern "C" const char DAT_14303c714;
extern "C" const char DAT_14303c71c;
extern "C" const char DAT_14303c724;

extern "C" const char* FUN_14259bf90(const char* name)
{
    if (_stricmp(name, &DAT_14303c70c) == 0) {
        return &DAT_14303c714;
    }
    if (_stricmp(name, &DAT_14303c71c) == 0) {
        return &DAT_14303c724;
    }
    return name;
}
}   // namespace f4m_14259bf90

// @f4 0x14259bff0
namespace f4m_14259bff0 {
// Maps 1 to 2 and 2 to 1; anything else gives 0.  src: reasoned name
// What the values stand for is not known yet.
int SwapOneAndTwo(int value)
{
    switch (value) {
    case 1:
        return 2;
    case 2:
        return 1;
    default:
        return 0;
    }
}
}   // namespace f4m_14259bff0
