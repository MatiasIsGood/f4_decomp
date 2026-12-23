// src/f4staging/f4blk_142970000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x142974410
namespace f4m_142974410 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

char* FUN_142974f60(uint64_t size);

struct BoolString_142974410
{
    BoolString_142974410* FUN_142974410(bool value);

    char* data;
};

BoolString_142974410* BoolString_142974410::FUN_142974410(bool value)
{
    if (value)
    {
        char* p = FUN_142974f60(4);
        if (p)
        {
            memcpy_s(p, 5, "TRUE", 5);
            *(uint64_t*)(p - 8) = 4;
        }
        data = p;
        if (p)
            *(uint64_t*)(p - 8) = strlen(p);
        return this;
    }
    char* p = FUN_142974f60(5);
    if (p)
    {
        memcpy_s(p, 6, "FALSE", 6);
        *(uint64_t*)(p - 8) = 5;
    }
    data = p;
    if (p)
        *(uint64_t*)(p - 8) = strlen(p);
    return this;
}
}   // namespace f4m_142974410

// @f4 0x1429744f0
namespace f4m_1429744f0 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

class NiString
{
public:
    static NiString FromFloat(float f);
    NiString(const char* pcString);
    void Replace(const char* pcOld, const char* pcNew);

protected:
    static char* Allocate(size_t stLen);

public:
    char* m_kHandle;
};

NiString::NiString(const char* pcString)
{
    size_t len = strlen(pcString);
    char* handle = Allocate(len);
    if (handle)
    {
        memcpy_s(handle, len + 1, pcString, len + 1);
        ((size_t*)handle)[-1] = len;
    }
    m_kHandle = handle;
    if (m_kHandle)
        ((size_t*)m_kHandle)[-1] = strlen(m_kHandle);
}

// src: PC_PDB_2019 0x1429744f0
NiString NiString::FromFloat(float f)
{
    char acString[50];
    FormatTextBuffer(acString, 50, "%f", (double)f);
    NiString kString(acString);
    kString.Replace(",", ".");
    return kString;
}
}   // namespace f4m_1429744f0

// @f4 0x142974670
namespace f4m_142974670 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
char* FUN_142974f60(size_t length);

// The characters of a counted string are preceded by this header.
struct CountedStringHeader {
    size_t length;
};

struct CountedString {
    CountedString(const char* source) : text(Copy(source))
    {
        if (text) {
            Header(text)->length = Length(text);
        }
    }

    static CountedStringHeader* Header(char* characters) { return reinterpret_cast<CountedStringHeader*>(characters) - 1; }

    static size_t Length(const char* characters) { return strlen(characters); }

    static char* Copy(const char* source)
    {
        size_t length = Length(source);
        char* copy = FUN_142974f60(length);
        if (copy) {
            memcpy_s(copy, length + 1, source, length + 1);
            Header(copy)->length = length;
        }
        return copy;
    }

    char* text;
};

// Formats the vector as text and returns it as a counted string.
CountedString FUN_142974670(const NiPoint3& vector)
{
    char buffer[0x80];
    FormatTextBuffer(buffer, 0x80, "(%f, %f, %f)", vector.x, vector.y, vector.z);
    return CountedString(buffer);
}
}   // namespace f4m_142974670

// @f4 0x142974740
namespace f4m_142974740 {
// FUN_142974740: makes a text string of a colour, "#RGB(r, g, b)" with the three channels printed by
// FormatTextBuffer (bound by name in the symbol map) into a 128-byte buffer. The string keeps its length in a header
// just before its characters: the buffer is copied into a block of the text's length (FUN_142974f60) whose header
// gets the length, and the string's constructor then counts the length again. The string and the colour are private
// stand-ins in own words, structured after the Gamebryo 2.6 SDK's string class.

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

struct RGBColor
{
    float r;
    float g;
    float b;
};

char* FUN_142974f60(size_t length);   // a string block for the given length

class TextString
{
public:
    // The header before the characters.
    struct Header
    {
        size_t length;
    };

    TextString(const char* text)
    {
        handle = MakeHandle(text);
        UpdateLength();
    }

    static Header* GetHeader(char* characters) { return reinterpret_cast<Header*>(characters) - 1; }
    Header* GetHeader() const { return GetHeader(handle); }

    // A new block holding a copy of the text, its length in the header.
    static char* MakeHandle(const char* text)
    {
        size_t length = strlen(text);
        char* characters = FUN_142974f60(length);
        if (characters)
        {
            memcpy_s(characters, length + 1, text, length + 1);
            GetHeader(characters)->length = length;
        }
        return characters;
    }

    void UpdateLength()
    {
        if (handle)
            GetHeader()->length = strlen(handle);
    }

    static TextString FUN_142974740(RGBColor& color);

    char* handle;
};

TextString TextString::FUN_142974740(RGBColor& color)
{
    char text[128];
    FormatTextBuffer(text, 128, "#RGB(%f, %f, %f)", color.r, color.g, color.b);
    TextString result(text);
    return result;
}
}   // namespace f4m_142974740

// @f4 0x142974810
namespace f4m_142974810 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class NiString
{
public:
    static NiString FromRGBA(NiColorA& kColor);
    NiString(const char* pcString);

protected:
    static char* Allocate(size_t stLen);

public:
    char* m_kHandle;
};

NiString::NiString(const char* pcString)
{
    size_t len = strlen(pcString);
    char* handle = Allocate(len);
    if (handle)
    {
        memcpy_s(handle, len + 1, pcString, len + 1);
        ((size_t*)handle)[-1] = len;
    }
    m_kHandle = handle;
    if (m_kHandle)
        ((size_t*)m_kHandle)[-1] = strlen(m_kHandle);
}

// src: PC_PDB_2019 0x142974810
NiString NiString::FromRGBA(NiColorA& kColor)
{
    char acString[160];
    FormatTextBuffer(acString, 160, "#RGBA(%f, %f, %f, %f)", (double)kColor.r, (double)kColor.g, (double)kColor.b, (double)kColor.a);
    return NiString(acString);
}
}   // namespace f4m_142974810

// @f4 0x142974900
namespace f4m_142974900 {
struct Holder_142974900 {
    void* value;
};
void FUN_1429753d0(Holder_142974900* holder, Holder_142974900* other);

// Assigns from the other holder unless both already hold the same value.
Holder_142974900* FUN_142974900(Holder_142974900* holder, Holder_142974900* other)
{
    if (other->value != holder->value) {
        FUN_1429753d0(holder, other);
    }
    return holder;
}
}   // namespace f4m_142974900

// @f4 0x142974930
namespace f4m_142974930 {
// src: PC_PDB_2019 0x142974930
// NiString::operator=(char*) (Gamebryo/CoreLibs/NiMain/NiString.cpp): releases the current string body and replaces it
// with a fresh reference-counted copy of the given C string.

void NiFree(void* pvMem);

// src: PC_PDB_2019 (NiString: a handle to a reference-counted body; the header in front of the characters holds the
// buffer size, the reference count and the length)
class NiString
{
public:
    typedef char* StringHandle;

    NiString& operator=(char* lpsz);

protected:
    static StringHandle Allocate(size_t stStrLength);

    static void* GetRealBufferStart(const StringHandle& kHandle) { return (size_t*)kHandle - 3; }
    static void IncRefCount(StringHandle& kHandle);
    static void DecRefCount(StringHandle& kHandle)
    {
        if (kHandle == 0)
            return;
        size_t* pkMem = (size_t*)GetRealBufferStart(kHandle);
        _InterlockedDecrement64((__int64*)&pkMem[1]);
        if (pkMem[1] == 0)
            Deallocate(kHandle);
        kHandle = 0;
    }
    static void SetLength(StringHandle& kHandle, size_t stLength) { ((size_t*)kHandle)[-1] = stLength; }

    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetRealBufferStart(kHandle));
            kHandle = 0;
        }
    }

    static __forceinline StringHandle AllocateAndCopy(const char* pcStr)
    {
        if (pcStr == 0)
            return 0;
        size_t stLen = strlen(pcStr);
        StringHandle kHandle = Allocate(stLen);
        if (kHandle == 0)
            return 0;
        memcpy_s(kHandle, stLen + 1, pcStr, stLen + 1);
        SetLength(kHandle, stLen);
        return kHandle;
    }

    void CalcLength()
    {
        if (m_kHandle)
            SetLength(m_kHandle, strlen(m_kHandle));
    }

    StringHandle m_kHandle;   // 00
};

NiString& NiString::operator=(char* lpsz)
{
    if (lpsz == m_kHandle)
        return *this;

    DecRefCount(m_kHandle);
    m_kHandle = AllocateAndCopy(lpsz);
    CalcLength();
    return *this;
}
}   // namespace f4m_142974930

// @f4 0x142974a10
namespace f4m_142974a10 {
// src: PC_PDB_2019 0x142974a10
// NiString::operator=(char*) (Gamebryo/CoreLibs/NiMain/NiString.cpp): releases the current string body and replaces it
// with a fresh reference-counted copy of the given C string.

void NiFree(void* pvMem);

// src: PC_PDB_2019 (NiString: a handle to a reference-counted body; the header in front of the characters holds the
// buffer size, the reference count and the length)
class NiString
{
public:
    typedef char* StringHandle;

    NiString& FUN_142974a10(char* lpsz);

protected:
    static StringHandle Allocate(size_t stStrLength);

    static void* GetRealBufferStart(const StringHandle& kHandle) { return (size_t*)kHandle - 3; }
    static void IncRefCount(StringHandle& kHandle);
    static void DecRefCount(StringHandle& kHandle)
    {
        if (kHandle == 0)
            return;
        size_t* pkMem = (size_t*)GetRealBufferStart(kHandle);
        _InterlockedDecrement64((__int64*)&pkMem[1]);
        if (pkMem[1] == 0)
            Deallocate(kHandle);
        kHandle = 0;
    }
    static void SetLength(StringHandle& kHandle, size_t stLength) { ((size_t*)kHandle)[-1] = stLength; }

    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetRealBufferStart(kHandle));
            kHandle = 0;
        }
    }

    static __forceinline StringHandle AllocateAndCopy(const char* pcStr)
    {
        if (pcStr == 0)
            return 0;
        size_t stLen = strlen(pcStr);
        StringHandle kHandle = Allocate(stLen);
        if (kHandle == 0)
            return 0;
        memcpy_s(kHandle, stLen + 1, pcStr, stLen + 1);
        SetLength(kHandle, stLen);
        return kHandle;
    }

    void CalcLength()
    {
        if (m_kHandle)
            SetLength(m_kHandle, strlen(m_kHandle));
    }

    StringHandle m_kHandle;   // 00
};

NiString& NiString::FUN_142974a10(char* lpsz)
{
    if (lpsz == m_kHandle)
        return *this;

    DecRefCount(m_kHandle);
    m_kHandle = AllocateAndCopy(lpsz);
    CalcLength();
    return *this;
}
}   // namespace f4m_142974a10

// @f4 0x142974b80
namespace f4m_142974b80 {
// src: PC_PDB_2019 0x142974b80

void* NiMalloc(size_t stSize);
void NiFree(void* pvMem);

class NiString
{
public:
    typedef char* StringHandle;
    struct StringHeader
    {
        size_t m_cbBufferSize;
        __int64 m_RefCount;
        size_t m_cchStringLength;
    };

    NiString& operator=(char ch);
    void Concatenate(char ch);

protected:
    bool Resize(unsigned int uiDelta);
    static char* AllocateAndCopyHandle(char* kHandle);

    static StringHeader* GetRealBufferStart(StringHandle kHandle) { return ((StringHeader*)kHandle) - 1; }
    static size_t GetRefCount(StringHandle kHandle) { return GetRealBufferStart(kHandle)->m_RefCount; }
    static size_t GetLength(StringHandle kHandle) { return kHandle ? GetRealBufferStart(kHandle)->m_cchStringLength : 0; }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetRealBufferStart(kHandle));
            kHandle = 0;
        }
    }
    static void DecRefCount(StringHandle& kHandle)
    {
        if (kHandle == 0)
            return;
        StringHeader* pString = GetRealBufferStart(kHandle);
        _InterlockedDecrement64(&pString->m_RefCount);
        if (pString->m_RefCount == 0)
            Deallocate(kHandle);
    }
    static StringHandle Allocate(size_t stStrLength)
    {
        size_t stBufferSize = 0x20;
        StringHeader* pString = (StringHeader*)NiMalloc(stBufferSize);
        StringHandle kHandle = (StringHandle)(pString + 1);
        pString->m_cbBufferSize = stBufferSize;
        pString->m_RefCount = 1;
        pString->m_cchStringLength = 0;
        return kHandle;
    }
    void CalcLength()
    {
        if (m_kHandle)
            GetRealBufferStart(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }
    void CopyOnWrite()
    {
        if (m_kHandle && GetRefCount(m_kHandle) > 1)
        {
            StringHandle kHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(kHandle);
            DecRefCount(kHandle);
        }
    }

    StringHandle m_kHandle;
};

NiString& NiString::operator=(char ch)
{
    if (m_kHandle)
    {
        DecRefCount(m_kHandle);
        m_kHandle = 0;
    }
    m_kHandle = Allocate(1);
    m_kHandle[0] = ch;
    m_kHandle[1] = '\0';
    CalcLength();
    return *this;
}
}   // namespace f4m_142974b80

// @f4 0x142974c30
namespace f4m_142974c30 {
void FUN_1429735b0(void* result, void* value);

// Builds the result from the value the second argument points to.
void* FUN_142974c30(void* result, void** source)
{
    FUN_1429735b0(result, *source);
    return result;
}
}   // namespace f4m_142974c30

// @f4 0x142974c50
namespace f4m_142974c50 {
void FUN_142973700(void* apThis);

void* FUN_142974c50(void* apThis)
{
	FUN_142973700(apThis);
	return apThis;
}
}   // namespace f4m_142974c50

// @f4 0x142974c70
namespace f4m_142974c70 {
void FUN_1429735b0(void* apThis);

void* FUN_142974c70(void* apThis)
{
	FUN_1429735b0(apThis);
	return apThis;
}
}   // namespace f4m_142974c70

// @f4 0x142974c90
namespace f4m_142974c90 {
void FUN_1429735b0(void* apThis);

void* FUN_142974c90(void* apThis)
{
	FUN_1429735b0(apThis);
	return apThis;
}
}   // namespace f4m_142974c90

// @f4 0x142974cb0
namespace f4m_142974cb0 {
void* FUN_141b41fe0(void*);
void FUN_1429735b0(void*, void*);

void* FUN_142974cb0(void* object, void* object2)
{
    FUN_1429735b0(object, FUN_141b41fe0(object2));
    return object;
}
}   // namespace f4m_142974cb0

// @f4 0x142974ce0
namespace f4m_142974ce0 {
// Assigns a C string to a fixed string, taking a reference on its block.
// src: reasoned name (0x1429735b0, BSFixedString::Assign)
extern "C" void FUN_1429735b0(void* self, const char* text);

// The header a string block keeps in front of its characters: the reference
// count and the cached length.  src: Fallout 3 / New Vegas twin
struct StringBlock
{
    volatile __int64 refCount;   // 0x00
    __int64 length;              // 0x08
};

// A reference-counted, copy-on-write string.  src: Fallout 3 / New Vegas twin
// (BSFixedString: the characters sit just past a StringBlock header)
struct BSFixedString
{
    const char* data;   // 0x00

    BSFixedString(const BSFixedString& other) : data(other.data)
    {
        if (this->data != NULL) {
            StringBlock* block = reinterpret_cast<StringBlock*>(
                const_cast<char*>(this->data)) - 1;
            _InterlockedIncrement64(&block->refCount);
        }
    }
};

// The source of a line's lookup name.  src: reasoned name
struct NameSource
{
    const char* text;   // 0x00
};

// A chat line: its text and the string table it belongs to.
// src: reasoned name
struct ChatLine
{
    BSFixedString text;   // 0x00

    ChatLine(const BSFixedString& text, const NameSource* source);
};

// src: reasoned name
ChatLine::ChatLine(const BSFixedString& text, const NameSource* source)
    : text(text)
{
    FUN_1429735b0(&this->text, source->text);
}
}   // namespace f4m_142974ce0

// @f4 0x142974d10
namespace f4m_142974d10 {
struct SharedName;
void FUN_142973700(SharedName* name, bool flag);

// A pointer to a shared string whose 64-bit count sits 0x10 bytes before the text.
struct SharedName {
    SharedName(const SharedName& other, bool flag);

    char* text;
};

SharedName::SharedName(const SharedName& other, bool flag) : text(other.text) {
    if (text) {
        _InterlockedIncrement64(reinterpret_cast<__int64*>(text - 0x10));
    }
    FUN_142973700(this, flag);
}
}   // namespace f4m_142974d10

// @f4 0x142974d50
namespace f4m_142974d50 {
struct StringBufferHeader
{
    size_t allocationSize;
    size_t references;
    size_t length;
};

void* FUN_141b3d6c0(size_t bytes);

struct SharedString
{
    char* characters;

    void UpdateLength()
    {
        char* text = characters;
        if (text)
        {
            const size_t length = strlen(text);
            (reinterpret_cast<StringBufferHeader*>(text) - 1)->length = length;
        }
    }

    SharedString* FUN_142974d50(char first, const SharedString& suffix);
};

void FUN_1429735b0(SharedString* destination, const char* suffix);

SharedString* SharedString::FUN_142974d50(char first, const SharedString& suffix)
{
    const size_t initialAllocationSize = 32;
    StringBufferHeader* buffer = static_cast<StringBufferHeader*>(FUN_141b3d6c0(initialAllocationSize));
    buffer->allocationSize = initialAllocationSize;
    buffer->references = 1;
    buffer->length = 0;
    char* text = reinterpret_cast<char*>(buffer + 1);
    characters = text;
    text[0] = first;
    text[1] = '\0';
    UpdateLength();
    FUN_1429735b0(this, suffix.characters);
    return this;
}
}   // namespace f4m_142974d50

// @f4 0x142974de0
namespace f4m_142974de0 {
void FUN_1429735b0(uint64_t, uint64_t);

int64_t * FUN_142974de0(int64_t *argument1,int64_t *argument2,uint64_t argument3)

{
  int64_t value1;
  
  value1 = *argument2;
  *argument1 = value1;
  if (value1 != 0) {
    _InterlockedIncrement64((__int64 *)(value1 + -0x10));
  }
  FUN_1429735b0((uint64_t)(argument1),(uint64_t)(argument3));
  return argument1;
}
}   // namespace f4m_142974de0

// @f4 0x142974e10
namespace f4m_142974e10 {
struct Holder_142974d10 {
    char* data;
};
const char* FUN_141b41fe0(void* name);
void FUN_1429735b0(void* result, void* value);

// Shares the other's buffer (reference count 16 bytes before it), then runs FUN_1429735b0 with the name's text.
Holder_142974d10* FUN_142974e10(Holder_142974d10* holder, const Holder_142974d10* other, void* name)
{
    char* data = other->data;
    holder->data = data;
    if (data) {
        _InterlockedIncrement64(reinterpret_cast<long long*>(data - 0x10));
    }
    FUN_1429735b0(holder, const_cast<char*>(FUN_141b41fe0(name)));
    return holder;
}
}   // namespace f4m_142974e10

// @f4 0x142974ea0
namespace f4m_142974ea0 {
extern uint64_t FUN_141b41fe0(uint64_t);
extern void FUN_1429735b0(uint64_t, uint64_t);
extern uint64_t FUN_142974ff0(uint64_t);

int64_t * FUN_142974ea0(int64_t *argument1,uint64_t argument2,uint64_t *argument3)
{
  uint64_t value1;
  int64_t value2;
  int64_t value3;

  value1 = FUN_141b41fe0(argument2);
  value2 = FUN_142974ff0(value1);
  *argument1 = value2;
  if (value2 != 0) {
    value3 = strlen((char *)value2);
    *(int64_t *)(value2 + -8) = value3;
  }
  FUN_1429735b0((uint64_t)argument1, *argument3);
  return argument1;
}
}   // namespace f4m_142974ea0

// @f4 0x142974f00
namespace f4m_142974f00 {
extern "C" void* FUN_141b3d6c0(size_t);
class NiString
{
public:
    char* MakeExternalCopy();
private:
    char* m_kHandle;
};
// src: PC_PDB_2019 0x142974f00
char* NiString::MakeExternalCopy()
{
    char* handle = m_kHandle;
    size_t length = handle == 0 ? 0 : *(size_t*)(handle - 8);
    unsigned int size = (unsigned int)length + 1;
    char* copy = (char*)FUN_141b3d6c0(size);
    char** slot = &m_kHandle;
    strcpy_s(copy, size, *slot);
    return copy;
}
}   // namespace f4m_142974f00

// @f4 0x142974f60
namespace f4m_142974f60 {
// src: RTTI / symbols in the executable
extern "C" void* FUN_141b3d6c0(size_t bytes);

char* FUN_142974f60(uint64_t stStrLength)
{
    uint64_t one = 1;
    uint64_t len = stStrLength;
    if (len == 0)
        len = one;
    uint64_t total = (uint32_t)(len + 0x19);
    uint64_t cap;
    if (total < 0x20)
        cap = 0x20;
    else if (total < 0x40)
        cap = 0x40;
    else if (total < 0x80)
        cap = 0x80;
    else if (total < 0xff)
        cap = 0xff;
    else if (total < 0x200)
        cap = 0x200;
    else if (total < 0x400)
        cap = 0x400;
    else
        cap = total + 1;
    char* p = (char*)FUN_141b3d6c0(cap);
    *(uint64_t*)p = cap;
    *(uint64_t*)(p + 8) = one;
    *(uint64_t*)(p + 0x10) = 0;
    return p + 0x18;
}
}   // namespace f4m_142974f60

// @f4 0x142974ff0
namespace f4m_142974ff0 {
void* FUN_142974f60(size_t size);

void* FUN_142974ff0(const char* str)
{
    if (str == 0)
        return 0;

    size_t len = strlen(str);

    char* buffer = (char*)FUN_142974f60(len);
    if (buffer == 0)
        return 0;

    memcpy_s(buffer, len + 1, str, len + 1);
    *(size_t*)(buffer - 8) = len;
    return buffer;
}
}   // namespace f4m_142974ff0
