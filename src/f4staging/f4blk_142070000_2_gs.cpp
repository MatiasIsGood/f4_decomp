// src/f4staging/f4blk_142070000_2_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420726c0
namespace f4m_1420726c0 {
namespace Scaleform {

struct StringBuffer {
    uint8_t data[0x20];
};

struct LongFormatter {
    uint8_t data[0x60];
};

struct FormatResult {
    const char* text;
    uint64_t length;
};

extern const char DAT_142eaf310[];

void FUN_1421b5860(LongFormatter* fmt, uint32_t value);
void FUN_1421b6e50(LongFormatter* fmt);
void FUN_1421b8660(LongFormatter* fmt, FormatResult* result);
void FUN_142124340(StringBuffer* sb, const char* text, uint64_t length);
void FUN_1421b6120(LongFormatter* fmt);

StringBuffer& operator<<(StringBuffer& sb, uint32_t v);

}

// src: PC_PDB_2019 0x1420726c0
Scaleform::StringBuffer& Scaleform::operator<<(Scaleform::StringBuffer& sb, uint32_t v)
{
    LongFormatter fmt;
    FormatResult r;

    FUN_1421b5860(&fmt, v);
    FUN_1421b6e50(&fmt);
    FUN_1421b8660(&fmt, &r);
    FUN_142124340(&sb, r.text, r.length);
    *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(&fmt) + 0x18) = DAT_142eaf310;
    FUN_1421b6120(&fmt);

    return sb;
}
}   // namespace f4m_1420726c0

// @f4 0x142072750
namespace f4m_142072750 {
struct Fmt
{
    char buf[0x18];
    void* vt;
    char buf2[0x40];
};

struct R
{
    void* p;
    void* e;
};

extern unsigned char DAT_142eaf310[];
void FUN_142124340(void*, void*, void*);
void FUN_1421b58e0(void*);
void FUN_1421b6120(void*);
void FUN_1421b6e50(void*);
void FUN_1421b8660(void*, void*);

void* FUN_142072750(void* sb)
{
    Fmt fmt;
    R r;
    FUN_1421b58e0(&fmt);
    FUN_1421b6e50(&fmt);
    FUN_1421b8660(&fmt, &r);
    FUN_142124340(sb, r.p, r.e);
    fmt.vt = DAT_142eaf310;
    FUN_1421b6120(&fmt);
    return sb;
}
}   // namespace f4m_142072750

// @f4 0x1420727e0
namespace f4m_1420727e0 {
extern const void* DAT_142eaf310[];

extern "C" void FUN_1421b5960(void* formatter, unsigned long value);
extern "C" void FUN_1421b6e50(void* formatter);
extern "C" void FUN_1421b8660(void* formatter, void* result);
extern "C" void FUN_142124340(void* sb, const char* text, long long length);
extern "C" void FUN_1421b6120(void* formatter);

namespace Scaleform
{

class StringBuffer
{
};

struct StringResult
{
    const char* text;
    long long length;
};

struct LongFormatter
{
    unsigned char data[0x60];
};

// src: PC_PDB_2019 0x1420727e0
StringBuffer& operator<<(StringBuffer& sb, unsigned long v)
{
    StringResult r;
    LongFormatter fmt;
    FUN_1421b5960(&fmt, v);
    FUN_1421b6e50(&fmt);
    FUN_1421b8660(&fmt, &r);
    FUN_142124340(&sb, r.text, r.length);
    *reinterpret_cast<const void**>(reinterpret_cast<uint8_t*>(&fmt) + 0x18) = DAT_142eaf310;
    FUN_1421b6120(&fmt);
    return sb;
}

}
}   // namespace f4m_1420727e0

// @f4 0x142072890
namespace f4m_142072890 {
extern const void* DAT_142eaf310;
extern "C" void FUN_1421b59e0(void* formatter, __int64 value);
extern "C" void FUN_1421b6e50(void* formatter);
extern "C" void FUN_1421b8660(void* formatter, void* result);
extern "C" void FUN_142124340(void* sb, const char* data, __int64 length);
extern "C" void FUN_1421b6120(void* formatter);

namespace Scaleform
{

class MemoryHeap;

class StringBuffer
{
 public:
    char* pData;
    unsigned __int64 Size;
    unsigned __int64 BufferSize;
    unsigned __int64 GrowSize;
    bool LengthIsSize;
    unsigned char pad29[7];
    MemoryHeap* pHeap;
};

class Formatter
{
 public:
    unsigned char data[0x28];
};

class LongFormatter : public Formatter
{
 public:
    unsigned char data2[0x38];
};

struct StringResult
{
    const char* data;
    __int64 length;
};

// src: PC_PDB_2019 0x142072890
StringBuffer& operator<<(StringBuffer& sb, __int64 v)
{
    LongFormatter r;
    FUN_1421b59e0(&r, v);
    FUN_1421b6e50(&r);
    StringResult fmt;
    FUN_1421b8660(&r, &fmt);
    FUN_142124340(&sb, fmt.data, fmt.length);
    *reinterpret_cast<const void**>(reinterpret_cast<uint8_t*>(&r) + 0x18) = &DAT_142eaf310;
    FUN_1421b6120(&r);
    return sb;
}

}
}   // namespace f4m_142072890

// @f4 0x142072920
namespace f4m_142072920 {
namespace Scaleform {

class StringBuffer {
public:
    void AppendString(const char* text, long long length);
};

class Formatter {
public:
    virtual ~Formatter();
};

class LongFormatter : public Formatter {
public:
    LongFormatter(unsigned long long value);
    void Convert();
};

StringBuffer& operator<<(StringBuffer& sb, unsigned long long v);

}

extern "C" void FUN_1421b5a50(void* formatter, unsigned long long value);
extern "C" void FUN_1421b6e50(void* formatter);
extern "C" void FUN_1421b8660(void* formatter, void* result);
extern "C" void FUN_142124340(void* sb, const char* text, long long length);
extern "C" void FUN_1421b6120(void* formatter);
extern const void* DAT_142eaf310;

// src: PC_PDB_2019 0x142072920
Scaleform::StringBuffer& Scaleform::operator<<(Scaleform::StringBuffer& sb, unsigned long long v)
{
    struct Result {
        const char* text;
        long long length;
    } r;
    char fmt[0x60];
    FUN_1421b5a50(fmt, v);
    FUN_1421b6e50(fmt);
    FUN_1421b8660(fmt, &r);
    FUN_142124340(&sb, r.text, r.length);
    *reinterpret_cast<const void**>(fmt + 0x18) = &DAT_142eaf310;
    FUN_1421b6120(fmt);
    return sb;
}
}   // namespace f4m_142072920
