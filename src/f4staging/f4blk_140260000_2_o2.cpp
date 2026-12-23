// src/f4staging/f4blk_140260000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdio.h>
#include <stdint.h>
#include <xutility>
#include <string.h>
#include <string>
#include <iosfwd>
#include <streambuf>
#include <system_error>
#include <xstring>
#include <locale>

// @f4 0x1402621d0
namespace f4m_1402621d0 {
// src: PC_PDB_2019 0x1402621d0
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::_Grow(unsigned __int64, bool)

typedef unsigned __int64 size_type;

typedef struct {
    union {
        char _Buf[0x10];
        char* _Ptr;
    } _Bx;                  // +0x00
    size_type _Mysize;      // +0x10
    size_type _Myres;       // +0x18
} MyString;

namespace std { void __declspec(dllimport) _Xlength_error(char const*); }

extern "C" {
    void FUN_1401d20a0(MyString*, bool, size_type);       // _Tidy
    void FUN_140261de0(MyString*, size_type, size_type);  // _Copy
}

// src: PC_PDB_2019 0x1402621d0
bool _Grow(MyString* this_, size_type _Newsize, bool _Trim)
{
    if (_Newsize > (size_type)-2) {
        std::_Xlength_error("string too long");
        __assume(0);
    }
    size_type _Oldres = this_->_Myres;
    size_type zero = 0;
    if (_Oldres < _Newsize) {
        FUN_140261de0(this_, _Newsize, this_->_Mysize);
    } else if (_Trim && _Newsize < 0x10) {
        size_type n = _Newsize < this_->_Mysize ? _Newsize : this_->_Mysize;
        FUN_1401d20a0(this_, true, n);
    } else if (_Newsize == 0) {
        this_->_Mysize = zero;
        char* p = _Oldres >= 0x10 ? this_->_Bx._Ptr : this_->_Bx._Buf;
        *p = (char)zero;
    }
    return 0 < _Newsize;
}
}   // namespace f4m_1402621d0

// @f4 0x140262270
namespace f4m_140262270 {
// src: PC_PDB_2019 0x140262270 (declaration types; members are read and written at byte offsets)

extern uint32_t DAT_1458e1150;
extern uint8_t* DAT_142c17648;

void FUN_140262270(uint8_t* self, uint8_t* a1, int32_t a2)
{
    uint8_t* v0;
    uint32_t t0;
    *(uint8_t*)(self + 0x81) = (uint8_t)0x0;
    *(uint8_t*)(self + 0x88) = (uint8_t)((uint32_t)a2 == 1);
    ((void (*)())DAT_142c17648)();
    if (((uint64_t)a1 != (uint64_t)0)) {
        *(uint64_t*)(self + 0x38) = (uint64_t)a1;
        *(uint64_t*)(self + 0x40) = (uint64_t)a1;
        *(uint64_t*)(self + 0x18) = (uint64_t)(a1 + 0x10);
        *(uint64_t*)(self + 0x20) = (uint64_t)(a1 + 0x10);
        *(uint64_t*)(self + 0x50) = (uint64_t)(a1 + 0x8);
        *(uint64_t*)(self + 0x58) = (uint64_t)(a1 + 0x8);
        v0 = a1;
    } else {
        v0 = 0;
    }
    *(uint64_t*)(self + 0x90) = (uint64_t)v0;
    t0 = DAT_1458e1150;
    *(uint64_t*)(self + 0x78) = (uint64_t)0;
    *(uint32_t*)(self + 0x84) = t0;
}
}   // namespace f4m_140262270

// @f4 0x1402622f0
namespace f4m_1402622f0 {
namespace std {
template <class C> struct char_traits;
template <class C, class T> struct basic_streambuf {
protected:
    __declspec(dllimport) void _Init();
};
struct codecvt_base {
    __declspec(dllimport) bool always_noconv() const;
};
}

typedef std::basic_streambuf<char, std::char_traits<char> > mysb_t;
typedef std::codecvt_base cvt_t;

struct FBX : mysb_t {
    void DoInit() { _Init(); }
};

// std::basic_filebuf<char>::_Initcvt  // src: PDB 1.10.155
void FUN_1402622f0(FBX* pthis, const cvt_t* pcvt)
{
    if (pcvt->always_noconv())
        *(const cvt_t**)((char*)pthis + 0x78) = 0;
    else {
        *(const cvt_t**)((char*)pthis + 0x78) = pcvt;
        pthis->DoInit();
    }
}
}   // namespace f4m_1402622f0

// @f4 0x140262380
namespace f4m_140262380 {
struct FileHolder_140262380
{
    uint8_t unk00[0x90];
    FILE* file;
};

void FUN_140262380(FileHolder_140262380* holder)
{
    FILE* file = holder->file;
    if (file != 0)
        _lock_file(file);
}
}   // namespace f4m_140262380

// @f4 0x1402623a0
namespace f4m_1402623a0 {
uint64_t FUN_1402623a0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value1 < 16)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
        return value2;
    }
    return arg1;
}
}   // namespace f4m_1402623a0

// @f4 0x1402623b0
namespace f4m_1402623b0 {
// The CRT stream base.  src: CRT (iostream)
namespace std {

template<class _Elem>
struct char_traits;

template<class _Elem, class _Traits>
class basic_streambuf {
protected:
    __declspec(dllimport) _Elem* eback() const;
    __declspec(dllimport) void setg(_Elem*, _Elem*, _Elem*);
};

}

// The buffer that owns the read area.  src: reasoned name
struct StreamBuffer : std::basic_streambuf<char, std::char_traits<char> > {
    uint8_t m_pad000[0x68];
    char* m_pField68;         // +0x68
    char* m_pField70;         // +0x70
    uint8_t m_pad078[0x08];
    char m_buffer[0x100];     // +0x80

    void FUN_1402623b0();
};

// Resets the read area when it has been fully consumed.  src: reasoned name
void StreamBuffer::FUN_1402623b0()
{
    if (eback() == m_buffer)
        setg(m_pField68, m_pField70, m_pField70);
}
}   // namespace f4m_1402623b0

// @f4 0x1402623f0
namespace f4m_1402623f0 {
namespace std
{
    template<class Char> struct char_traits;
    class locale;

    template<class Char, class Traits>
    class basic_streambuf
    {
        const void* dispatch;
        Char* readBegin;
        Char* writeBegin;
        Char** readBeginSlot;
        Char** writeBeginSlot;
        Char* readCursor;
        Char* writeCursor;
        Char** readCursorSlot;
        Char** writeCursorSlot;
        int readCount;
        int writeCount;
        int* readCountSlot;
        int* writeCountSlot;
        locale* imbuedLocale;

    protected:
        __declspec(dllimport) Char* eback() const;
        __declspec(dllimport) Char* egptr() const;
        __declspec(dllimport) void setg(Char* begin, Char* cursor, Char* end);
    };
}

class FilePutbackBuffer : public std::basic_streambuf<char, std::char_traits<char> >
{
    char* savedBegin;
    char* savedEnd;
    const void* conversion;
    char putback;

public:
    void FUN_1402623f0();
};

void FilePutbackBuffer::FUN_1402623f0()
{
    if (eback() != &putback)
    {
        savedBegin = eback();
        savedEnd = egptr();
    }
    setg(&putback, &putback, &putback + 1);
}
}   // namespace f4m_1402623f0

// @f4 0x140262450
namespace f4m_140262450 {
struct Object
{
    uint8_t unknown000[0x90];
    FILE* file;
};

void FUN_140262450(Object* object)
{
    FILE* file = object->file;
    if (file != nullptr)
        _unlock_file(file);
}
}   // namespace f4m_140262450

// @f4 0x140262470
namespace f4m_140262470 {
// src: the executable passes "string too long" to the Visual C++ runtime.
void ReportStringLengthError()
{
    std::_Xlength_error("string too long");
}
}   // namespace f4m_140262470

// @f4 0x140262490
namespace f4m_140262490 {
// src: the executable passes "invalid string position" to the Visual C++ runtime.
void ReportInvalidStringPosition()
{
    std::_Xout_of_range("invalid string position");
}
}   // namespace f4m_140262490

// @f4 0x1402624b0
namespace f4m_1402624b0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();

    template <class T>
    struct allocator
    {
    };

    template <class Allocator>
    struct _Wrap_alloc;

    template <>
    struct _Wrap_alloc<allocator<char> > : allocator<char>
    {
        char* allocate(size_t _Count);
    };
}

// src: PC_PDB_2019 0x1402624b0
char* std::_Wrap_alloc<std::allocator<char> >::allocate(size_t _Count)
{
    char* result = 0;
    if (_Count != 0)
    {
        if (_Count <= (size_t)-1)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            result = (char*)FUN_141b0efd0(&DAT_1438cc980, _Count, 0, false);
        }
        if (!result)
            std::_Xbad_alloc();
    }
    return result;
}
}   // namespace f4m_1402624b0

// @f4 0x140262510
namespace f4m_140262510 {
extern "C" void* FUN_141b0efd0(void* manager, unsigned __int64 size, unsigned int flags, bool clear);
extern "C" void FUN_141b0f450(char* buffer, unsigned int* fence);

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

namespace std {
    __declspec(noreturn) void __declspec(dllimport) _Xbad_alloc(void);

    template <class T>
    class allocator {
    public:
        T* allocate(unsigned __int64 count);
    };
}

// src: PC_PDB_2019 0x140262510
char* std::allocator<char>::allocate(unsigned __int64 _Count)
{
    char* block = 0;
    if (_Count != 0) {
        if (_Count <= (unsigned __int64)-1) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            block = static_cast<char*>(FUN_141b0efd0(DAT_1438cc980, _Count, 0, false));
        }
        if (block == 0)
            std::_Xbad_alloc();
    }
    return block;
}
}   // namespace f4m_140262510

// @f4 0x140262570
namespace f4m_140262570 {
// A narrow string with a 16-byte inline buffer: the heap pointer and the buffer share the first 16 bytes.
struct String140262570 {
    enum { BUFFER_SIZE = 16 };

    union {
        char buffer[BUFFER_SIZE];
        char* pointer;
    } storage;
    size_t length;
    size_t reserved;

    char* Data() { return BUFFER_SIZE <= reserved ? storage.pointer : storage.buffer; }

    // Terminates the string at the given length.
    void SetEnd(size_t newLength)
    {
        length = newLength;
        Data()[newLength] = 0;
    }

    void FUN_140261de0(size_t newLength, size_t oldLength);
    String140262570& Append(size_t count, char ch);
};

// Appends count copies of ch.  src: reasoned name (the same steps as std::string::append(count, ch))
String140262570& String140262570::Append(size_t count, char ch)
{
    if ((size_t)-1 - length <= count)
        std::_Xlength_error("string too long");
    if (0 < count) {
        size_t newLength = length + count;
        if ((size_t)-2 < newLength)
            std::_Xlength_error("string too long");
        if (reserved < newLength)
            FUN_140261de0(newLength, length);
        else if (newLength == 0)
            SetEnd(0);
        if (0 < newLength) {
            size_t end = length;
            if (count == 1)
                Data()[end] = ch;
            else
                memset(Data() + end, ch, count);
            SetEnd(newLength);
        }
    }
    return *this;
}
}   // namespace f4m_140262570

// @f4 0x140262900
namespace f4m_140262900 {
struct SmallString
{
    union
    {
        char buffer[16];
        char* allocation;
    };
    size_t length;
    size_t capacity;

    char* Data()
    {
        return sizeof(buffer) <= capacity ? std::addressof(*allocation) : buffer;
    }

    void EndAt(size_t count)
    {
        length = count;
        char* destination;
        if (capacity >= sizeof(buffer))
        {
            destination = allocation;
        }
        else
        {
            destination = buffer;
        }
        destination[count] = char();
    }

    void Fill(size_t offset, size_t count, char value)
    {
        if (count == 1)
        {
            std::char_traits<char>::assign(*(Data() + offset), value);
        }
        else
        {
            char* destination;
            if (capacity >= sizeof(buffer))
            {
                destination = allocation;
            }
            else
            {
                destination = buffer;
            }
            std::char_traits<char>::assign(destination + offset, count, value);
        }
    }

    bool Grow(size_t count);
};

void FUN_140261de0(SmallString* string, size_t requestedCapacity, size_t oldLength);

__forceinline bool SmallString::Grow(size_t count)
{
    if (count > SIZE_MAX - 1)
    {
        std::_Xlength_error("string too long");
    }
    if (capacity < count)
    {
        FUN_140261de0(this, count, length);
    }
    else if (count == 0)
    {
        std::char_traits<char>::assign(Data()[length = count], char());
    }
    return 0 < count;
}

SmallString* FUN_140262900(SmallString* string, size_t count, char value)
{
    if (count == SIZE_MAX)
    {
        std::_Xlength_error("string too long");
    }
    if (string->Grow(count))
    {
        string->Fill(0, count, value);
        string->EndAt(count);
    }
    return string;
}
}   // namespace f4m_140262900

// @f4 0x140262a00
namespace f4m_140262a00 {
// src: fills count characters with one value and returns the destination.
char* AssignRepeatedCharacter(char* destination, size_t count, char value)
{
    return std::char_traits<char>::assign(destination, count, value);
}
}   // namespace f4m_140262a00

// @f4 0x140262a90
namespace f4m_140262a90 {
extern int DAT_1458e1150;

// Stand-in for the standard file stream buffer (closes the C stream).
class FileBuffer : public std::basic_streambuf<char> {
public:
    bool FUN_140261f30();
    FileBuffer* FUN_140262a90();

    void* unk68;
    void* unk70;
    void* converter;
    char putBackChar;
    bool wroteSome;
    int state;
    bool closeFile;
    FILE* file;
};

FileBuffer* FileBuffer::FUN_140262a90()
{
    FileBuffer* result = this;
    if (file == 0)
        result = 0;
    else {
        if (!FUN_140261f30())
            result = 0;
        if (fclose(file) != 0)
            result = 0;
    }
    closeFile = false;
    wroteSome = false;
    _Init();
    file = 0;
    state = DAT_1458e1150;
    converter = 0;
    return result;
}
}   // namespace f4m_140262a90

// @f4 0x140262b20
namespace f4m_140262b20 {
struct ErrorCategory : std::error_category
{
    std::error_condition FUN_140262b20(int value) const;
};

std::error_condition ErrorCategory::FUN_140262b20(int value) const
{
    return std::error_condition(value, *this);
}
}   // namespace f4m_140262b20

// @f4 0x140262b30
namespace f4m_140262b30 {
// Private stand-ins (Q5 debt): the table root pointer lives at +0x00 and its
// element index at +0x10; the addressed cell (not its value) is written out.
struct RootObj {
    unsigned long long base;       // 0x00 — qword array pointer
    unsigned long long f08;        // 0x08
    unsigned int index;            // 0x10
};

unsigned long long* FUN_140262b30(RootObj* src, unsigned long long* dst)
{
    if (src->index == 0) {
        *dst = 0;
        return dst;
    }
    unsigned long long* cells = reinterpret_cast<unsigned long long*>(src->base);
    *dst = reinterpret_cast<unsigned long long>(cells + src->index);
    return dst;
}
}   // namespace f4m_140262b30

// @f4 0x140262b60
namespace f4m_140262b60 {
int FUN_140262b60()
{
    return -1;
}
}   // namespace f4m_140262b60

// @f4 0x140262b70
namespace f4m_140262b70 {
// Compares the 32-bit values the two pointers refer to.
bool FUN_140262b70(const int *first, const int *second)
{
    return *first == *second;
}
}   // namespace f4m_140262b70

// @f4 0x140262b80
namespace f4m_140262b80 {
// A lookup key: an owning object and an id.
struct QueryKey {
    uint32_t id;
    const void* owner;
};

// Tells whether the key belongs to `owner` and carries `id`.
bool FUN_140262b80(const void* owner, const QueryKey* key, uint32_t id)
{
    return owner == key->owner && key->id == id;
}
}   // namespace f4m_140262b80

// @f4 0x140262ba0
namespace f4m_140262ba0 {
// src: RTTI and the VC2012 error_category::equivalent overload for error_condition.
bool FUN_140262ba0(const std::error_category& category, int value, const std::error_condition& condition)
{
    return category.std::error_category::equivalent(value, condition);
}
}   // namespace f4m_140262ba0

// @f4 0x140262cb0
namespace f4m_140262cb0 {
// src: the bounds check, trailing null and returned string identify the suffix erase overload.
std::string& EraseStringSuffix(std::string& text, std::string::size_type position)
{
    return text.erase(position);
}
}   // namespace f4m_140262cb0

// @f4 0x140262cf0
namespace f4m_140262cf0 {
std::codecvt_base* FUN_140260720(const std::locale& locale);

struct StreamBufferLayout {
    uint8_t unknown000[0x78];
    std::codecvt_base* facet;
};

struct InitAccess : std::basic_streambuf<char> {
    using std::basic_streambuf<char>::_Init;
};

void FUN_140262cf0(StreamBufferLayout* object, const std::locale& locale)
{
    std::codecvt_base* facet = FUN_140260720(locale);
    if (facet->always_noconv())
        object->facet = 0;
    else {
        object->facet = facet;
        ((InitAccess*)object)->_Init();
    }
}
}   // namespace f4m_140262cf0

// @f4 0x140262da0
namespace f4m_140262da0 {
namespace std { __declspec(dllimport) const char* __cdecl _Syserror_map(int); }

struct StrRep_140262da0 {
    union { char buf[16]; char* ptr; };
    uint64_t size;
    uint64_t cap;
};

void FUN_1402627d0(void* self, const char* s, uint64_t n);

struct _Generic_error_category_140262da0 {
    virtual void v0();
    virtual void v1();
    StrRep_140262da0* message(StrRep_140262da0* out, int err);
};

StrRep_140262da0* _Generic_error_category_140262da0::message(StrRep_140262da0* out, int err)
{
    const char* s = std::_Syserror_map(err);
    if (!s) s = "unknown error";
    out->cap = 15;
    out->size = 0;
    out->buf[0] = 0;
    uint64_t n;
    if (!*s) n = 0; else n = strlen(s);
    FUN_1402627d0(out, s, n);
    return out;
}
}   // namespace f4m_140262da0

// @f4 0x140262ea0
namespace f4m_140262ea0 {
namespace std { class error_category; }

// src: MSVC generic error category RTTI, name virtual slot and returned literal.
const char* GetGenericErrorCategoryName(const std::error_category*)
{
    return "generic";
}
}   // namespace f4m_140262ea0

// @f4 0x140262eb0
namespace f4m_140262eb0 {
namespace std { class error_category; }

// src: MSVC iostream error category RTTI, name virtual slot and returned literal.
const char* GetIostreamErrorCategoryName(const std::error_category*)
{
    return "iostream";
}
}   // namespace f4m_140262eb0

// @f4 0x140262ec0
namespace f4m_140262ec0 {
int FUN_140262ec0(const int* value)
{
    int result = 0;
    if (*value != -1)
    {
        result = *value;
    }
    return result;
}
}   // namespace f4m_140262ec0
