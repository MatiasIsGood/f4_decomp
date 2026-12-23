// src/f4staging/f4blk_1421a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>
#include <new>

// @f4 0x1421af570
namespace f4m_1421af570 {
namespace Scaleform {

class String
{
public:
    struct DataDesc;
    DataDesc* pData;

    void AppendString(char const* pstr, __int64 len = -1);
};

namespace UTF8Util {
void EncodeChar(char* buf, __int64* ppos, unsigned int ucs4Char);
}

namespace GFx {
namespace ASUtils {
namespace AS3 {

class Formatter
{
public:
    char Buf[512];
    char* Endp;
    char* pBuf;

    // src: PC_PDB_2019 0x1421af570
    bool Unescape(char const* psrc, unsigned __int64 length, Scaleform::String& unescapedStr, bool useUtf8);

private:
    __forceinline unsigned short ReadHex(char const*& psrc, char const* pend, unsigned char digits);
};

__forceinline unsigned short Formatter::ReadHex(char const*& psrc, char const* pend, unsigned char digits)
{
    unsigned short val = 0;
    char const* pstart = psrc;
    int count = 0;
    while (count < digits)
    {
        if (psrc >= pend)
            break;
        char c = *psrc;
        if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f')))
            break;
        psrc++;
        unsigned char digit;
        if (c >= '0' && c <= '9')
            digit = c - '0';
        else if (c >= 'A' && c <= 'F')
            digit = c - 'A' + 10;
        else if (c >= 'a' && c <= 'f')
            digit = c - 'a' + 10;
        else
            digit = 0;
        val = (val << 4) | digit;
        count++;
    }
    if (psrc - pstart < digits)
        psrc = pstart;
    return val;
}

bool Formatter::Unescape(char const* psrc, unsigned __int64 length, Scaleform::String& unescapedStr, bool useUtf8)
{
    pBuf = Buf;
    char const* pend = psrc + length;
    while (psrc < pend)
    {
        int c = *psrc++;
        if (pBuf + 7 >= Endp)
        {
            *pBuf = 0;
            unescapedStr.AppendString(Buf, -1);
            pBuf = Buf;
        }

        if (c == '%')
        {
            char const* pstart = psrc;
            bool rawByte = useUtf8 && *psrc != 'u';
            unsigned int code;
            if (*psrc == 'u')
                code = ReadHex(psrc, pend, 4);
            else
                code = ReadHex(psrc, pend, 2);

            if (psrc == pstart)
                return false;

            if (rawByte)
            {
                *pBuf++ = (char)code;
            }
            else
            {
                __int64 pos = pBuf - Buf;
                Scaleform::UTF8Util::EncodeChar(Buf, &pos, code);
                pBuf = Buf + pos;
            }
        }
        else
        {
            *pBuf++ = (char)c;
        }
    }

    *pBuf = 0;
    unescapedStr.AppendString(Buf, pBuf - Buf);
    return true;
}

} // namespace AS3
} // namespace ASUtils
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421af570

// @f4 0x1421af810
namespace f4m_1421af810 {
namespace Scaleform
{
namespace GFx
{
namespace ASUtils
{
namespace AS3
{

class Formatter
{
public:
    void WriteHexWord(unsigned short v);

private:
    char Buf[512];
    char* Endp;
    char* pBuf;
};

}
}
}
}

// src: PC_PDB_2019 0x1421af810
void Scaleform::GFx::ASUtils::AS3::Formatter::WriteHexWord(unsigned short v)
{
    unsigned char high = static_cast<unsigned char>(v >> 8);

    unsigned char digit = static_cast<unsigned char>(high >> 4);
    if (digit < 10)
        *pBuf = static_cast<char>(digit + 0x30);
    else
        *pBuf = static_cast<char>(digit + 0x37);
    ++pBuf;

    digit = static_cast<unsigned char>(high & 0x0F);
    if (digit < 10)
        *pBuf = static_cast<char>(digit + 0x30);
    else
        *pBuf = static_cast<char>(digit + 0x37);
    ++pBuf;

    unsigned char low = static_cast<unsigned char>(v);
    digit = static_cast<unsigned char>(low >> 4);
    if (digit < 10)
        *pBuf = static_cast<char>(digit + 0x30);
    else
        *pBuf = static_cast<char>(digit + 0x37);
    ++pBuf;

    digit = static_cast<unsigned char>(low & 0x0F);
    if (digit < 10)
        *pBuf = static_cast<char>(digit + 0x30);
    else
        *pBuf = static_cast<char>(digit + 0x37);
    ++pBuf;
}
}   // namespace f4m_1421af810

// @f4 0x1421af8c0
namespace f4m_1421af8c0 {
int FUN_1421af8c0(char c)
{
    if ((uint8_t)(c - 0x30) <= 9)
        return c - 0x30;
    if ((uint8_t)(c - 0x61) <= 0x19)
        return c - 0x57;
    if ((uint8_t)(c - 0x41) <= 0x19)
        return c - 0x37;
    return -1;
}
}   // namespace f4m_1421af8c0

// @f4 0x1421af8f0
namespace f4m_1421af8f0 {
// src: PC_PDB_2019 0x1421af8f0
namespace Scaleform {
class Log;
extern "C" Log* volatile DAT_14657e448;
extern "C" void FUN_14210ead0(Log*);
class Log { public: virtual ~Log(); };
Log::~Log() { if (this == DAT_14657e448) DAT_14657e448 = 0; FUN_14210ead0(this); }
}
}   // namespace f4m_1421af8f0

// @f4 0x1421af920
namespace f4m_1421af920 {
// Empty stub: returns immediately without touching any state.
void FUN_1421af920() {
}
}   // namespace f4m_1421af920

// @f4 0x1421af930
#pragma push_macro("_TRUNCATE")
namespace f4m_1421af930 {
// The C runtime's strcpy_s and strcat_s, linked statically into the game.
int FUN_142936d0e(char* dest, size_t destSize, const char* src);
int FUN_142936d62(char* dest, size_t destSize, const char* src);
extern "C" int __cdecl _vsnprintf_s(char* buffer, size_t sizeOfBuffer, size_t count, const char* format, va_list argptr);

#define _TRUNCATE ((size_t)-1)

// The newline string.
extern const char DAT_142c55330[];

namespace Scaleform {

typedef size_t UPInt;
typedef __int64 SPInt;

inline char* SFstrcpy(char* dest, UPInt destsize, const char* src)
{
    FUN_142936d0e(dest, destsize, src);
    return dest;
}

inline char* SFstrcat(char* dest, UPInt destsize, const char* src)
{
    FUN_142936d62(dest, destsize, src);
    return dest;
}

inline int SFvsprintf(char* dest, UPInt destsize, const char* format, va_list argList)
{
    return _vsnprintf_s(dest, destsize, _TRUNCATE, format, argList);
}

enum LogMessageType {
    LogMessage_Text = 0x00000,
    LogMessage_Warning = 0x20000,
    LogMessage_Error = 0x30000,
    LogMessage_Assert = 0x40000,
    LogMessage_Report = 0x50000,
    LogMessage_Mask = 0xf0000
};

struct LogMessageId {
    LogMessageId(const LogMessageId& other) : Id(other.Id) {}

    LogMessageType GetMessageType() const { return static_cast<LogMessageType>(Id & LogMessage_Mask); }

    int Id;
};

class Log {
public:
    static void FormatLog(char* buffer, unsigned bufferSize, LogMessageId messageId, const char* fmt, va_list argList);
};

// Formats a log message into the buffer: a type prefix, the formatted text, and a newline for non-text messages.
// src: PC_PDB_2019 0x1421af930
void Log::FormatLog(char* buffer, unsigned bufferSize, LogMessageId messageId, const char* fmt, va_list argList)
{
    UPInt prefixLength = 0;
    switch (messageId.GetMessageType()) {
    case LogMessage_Text:
    case LogMessage_Report:
        buffer[0] = 0;
        break;
    case LogMessage_Warning:
        SFstrcpy(buffer, bufferSize, "Warning: ");
        prefixLength = 9;
        break;
    case LogMessage_Error:
        SFstrcpy(buffer, bufferSize, "Error: ");
        prefixLength = 7;
        break;
    case LogMessage_Assert:
        SFstrcpy(buffer, bufferSize, "Assert: ");
        prefixLength = 8;
        break;
    }

    char* textBuffer = buffer + prefixLength;
    UPInt textBufferSize = bufferSize - prefixLength;
    textBuffer[0] = 0;
    SPInt textLength;
    int result = SFvsprintf(textBuffer, textBufferSize, fmt, argList);
    if (result == -1) {
        textBuffer[textBufferSize - 1] = 0;
        textLength = textBufferSize - 1;
    } else {
        textLength = result;
    }

    if (messageId.GetMessageType() != LogMessage_Text) {
        if (prefixLength + textLength < bufferSize - 1)
            SFstrcat(buffer, bufferSize, DAT_142c55330);
    }
}

} // namespace Scaleform
}   // namespace f4m_1421af930
#pragma pop_macro("_TRUNCATE")

// @f4 0x1421afa50
namespace f4m_1421afa50 {
struct DefaultLogStorage
{
    uint64_t words[2];
};

extern DefaultLogStorage DAT_14657e450;
extern unsigned int DAT_14657e460;
extern "C" int FUN_142936bcc(void (*cleanup)());
void FUN_142c016c0();

namespace Scaleform {

class RefCountImplCore
{
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();

private:
    volatile int RefCount;
};

template <class T, int Stat>
class RefCountBase : public RefCountImplCore
{
};

class Log : public RefCountBase<Log, 2>
{
public:
    virtual ~Log();
    static Log* GetDefaultLog();
};

// src: PC_PDB_2019 0x1421afa50
Log* Log::GetDefaultLog()
{
    if ((DAT_14657e460 & 1) == 0) {
        DAT_14657e460 |= 1;
        new (&DAT_14657e450) Log;
        FUN_142936bcc(FUN_142c016c0);
    }
    return reinterpret_cast<Log*>(&DAT_14657e450);
}

}
}   // namespace f4m_1421afa50

// @f4 0x1421afab0
namespace f4m_1421afab0 {
extern void* DAT_14657e448;

void* FUN_1421afab0()
{
    return DAT_14657e448;
}
}   // namespace f4m_1421afab0

// @f4 0x1421afac0
namespace f4m_1421afac0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


int FUN_1421afac0(Object* apArg1)
{
    return apArg1->m0 & 0xf0000;
}
}   // namespace f4m_1421afac0

// @f4 0x1421afad0
namespace f4m_1421afad0 {
// src: PC_PDB_2019 0x1421afad0
// Logs a message by id, forwarding the variable arguments to the virtual logger.

struct LogMessageId
{
    unsigned int value;
};

struct Log
{
    virtual void v00();
    virtual void logById(const LogMessageId* id, const char* pfmt, va_list args);
    void FUN_1421afad0(const LogMessageId* id, const char* pfmt, ...);
};

void Log::FUN_1421afad0(const LogMessageId* id, const char* pfmt, ...)
{
    va_list args;
    va_start(args, pfmt);
    LogMessageId local = *id;
    this->logById(&local, pfmt, args);
}
}   // namespace f4m_1421afad0

// @f4 0x1421afb00
namespace f4m_1421afb00 {
// Empty stub: returns immediately without touching any state.
void FUN_1421afb00() {
}
}   // namespace f4m_1421afb00

// @f4 0x1421afb10
namespace f4m_1421afb10 {
void FUN_142936d62(void*);

void* FUN_1421afb10(void* apArg1)
{
    FUN_142936d62(apArg1);
    return apArg1;
}
}   // namespace f4m_1421afb10

// @f4 0x1421afb30
namespace f4m_1421afb30 {
extern "C" int _vsnprintf_s(char* buffer, uint64_t size, uint64_t count, char const* format, char* args);

uint64_t FUN_1421afb30(char* buffer, uint64_t count, char const* format, char* args)
{
    buffer[0] = 0;
    int result = _vsnprintf_s(buffer, count, (uint64_t)-1, format, args);
    if (result == -1)
    {
        buffer[count - 1] = 0;
        return count - 1;
    }
    return (uint64_t)(int64_t)result;
}
}   // namespace f4m_1421afb30

// @f4 0x1421afe90
namespace f4m_1421afe90 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    int ma0; // +0xa0
    uint8_t pada4[0x4];
    void* ma8; // +0xa8
    void* mb0; // +0xb0
};

extern unsigned char DAT_142c4bb83[];

Object* FUN_1421afe90(Object* apArg1)
{
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    (&apArg1->ma0)[0] = 0;
    apArg1->ma8 = DAT_142c4bb83;
    apArg1->mb0 = 0;
    return apArg1;
}
}   // namespace f4m_1421afe90

// @f4 0x1421aff10
namespace f4m_1421aff10 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_1421aff10(Object* apArg1, int apArg2, Object2* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3->m0;
    apArg1->m10 = apArg3->m8;
    return apArg1;
}
}   // namespace f4m_1421aff10

// @f4 0x1421aff30
namespace f4m_1421aff30 {
struct Element_1421aff30 {
    uint64_t unk00;                    
};

struct Holder_1421aff30 {
    void* unk00;                       
    Element_1421aff30* elements;       
};

float FUN_1421a8670(Element_1421aff30** element, uint64_t index);

float FUN_1421aff30(Holder_1421aff30* holder, uint64_t index)
{
    if (index != 0)
    {
        Element_1421aff30* element = &holder->elements[index - 1];
        return FUN_1421a8670(&element, index);
    }
    return 0.0f;
}
}   // namespace f4m_1421aff30

// @f4 0x1421aff70
namespace f4m_1421aff70 {
// src: PC_PDB_2019 0x1421aff70
// Scaleform::GFx::AS3::Abc::NamespaceSetInfo::GetSize

extern "C" int FUN_1421a8890(const unsigned char*& p);

namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {

class NamespaceSetInfo
{
public:
    unsigned __int64 GetSize() const;

private:
    const unsigned char* m_pData;   // 0x00
};

} } } } // namespace Scaleform::GFx::AS3::Abc

unsigned __int64 Scaleform::GFx::AS3::Abc::NamespaceSetInfo::GetSize() const
{
    const unsigned char* p = m_pData;
    return static_cast<unsigned int>(FUN_1421a8890(p));
}
}   // namespace f4m_1421aff70

// @f4 0x1421aff90
namespace f4m_1421aff90 {
// src: PC_PDB_2019 0x1421b0270

extern "C" int FUN_142936c92(const char* s1, const char* s2, size_t n);

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    size_t Size;

    StringDataPtr(const char* pstr, size_t sz) : pStr(pstr), Size(sz) {}

    bool operator==(const StringDataPtr& other) const {
        if (Size == other.Size) {
            if (other.pStr == pStr) {
                return true;
            }
            if (pStr && FUN_142936c92(pStr, other.pStr, Size) == 0) {
                return true;
            }
        }
        return false;
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

enum MultinameKind {
    MN_QName = 0,
    MN_QNameA = 1
};

template <class T>
int ReadU30(const T*& ptr);

template <class T>
Scaleform::StringDataPtr ReadStringPtr(const T*& ptr, size_t size);

struct StringView {
    const unsigned char* Data;

    Scaleform::StringDataPtr ToStringDataPtr() const {
        const unsigned char* ptr = Data;
        if (!ptr) {
            return Scaleform::StringDataPtr("", 0);
        }
        int len = ReadU30<unsigned char>(ptr);
        return ReadStringPtr<unsigned char>(ptr, static_cast<size_t>(static_cast<intptr_t>(len)));
    }
};

struct NamespaceInfo {
    uint32_t Kind;
    uint32_t pad04;
    const char* NameStr;
    size_t NameSize;
};

class ConstPool {
public:
    uint8_t pad00[0x40];
    StringView* ConstStrData;
    uint64_t pad48;
    uint64_t pad50;
    NamespaceInfo* ConstNamespaceData;
    uint8_t pad60[0x40];
    NamespaceInfo AnyNamespace;

    const NamespaceInfo& GetNamespace(intptr_t ind) const {
        if (ind == 0) {
            return AnyNamespace;
        }
        return ConstNamespaceData[ind];
    }
};

class Multiname {
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    MultinameKind Kind;

    bool IsQName() const {
        int k = Kind & 3;
        return k == MN_QName || k == MN_QNameA;
    }

    Scaleform::StringDataPtr GetName(const ConstPool& cp) const {
        return cp.ConstStrData[static_cast<uint32_t>(NameIndex)].ToStringDataPtr();
    }

    bool FUN_1421aff90(const ConstPool& cp) const;
};

bool Multiname::FUN_1421aff90(const ConstPool& cp) const {
    if (IsQName()) {
        Scaleform::StringDataPtr name = GetName(cp);
        const NamespaceInfo& ns = cp.GetNamespace(Ind);
        if ((ns.Kind & ~4u) == 0 && ns.NameSize == 0) {
            if (name == Scaleform::StringDataPtr("Boolean", 7)) {
                return true;
            }
        }
    }
    return false;
}

}
}
}
}
}   // namespace f4m_1421aff90
