// src/f4staging/f4blk_1425a0000_7_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1425a7380
namespace f4m_1425a7380 {
// src: reasoned (bnet log level names "None".."Critical")
const char* FUN_1425a7700(int level);
// src: reasoned (bnet log output: level, category, prefix text, prefix length, format, arguments)
void FUN_1425a7c70(int level, int category, const char* prefix, unsigned __int64 prefixLength, const char* format, char* args);

extern void* DAT_1465a22c8;    // log callback installed by the client

// src: reasoned (small printf-formatted text buffer, 100 chars)
struct LogPrefixBuffer
{
    LogPrefixBuffer() : m_length(0) { m_text[0] = 0; }

    LogPrefixBuffer& FUN_1425a7930(const char* format, ...);

    const char* m_overflow;          // 00 (not used here)
    unsigned __int64 m_length;       // 08
    char m_text[100];                // 10
};

// src: reasoned (the format string "%s Log (%s): " builds the prefix "<source> Log (<level>): ")
void LogWithSourcePrefix(int level, int category, const char* source, const char* format, char* args)
{
    if (DAT_1465a22c8)
    {
        LogPrefixBuffer prefix;
        prefix.FUN_1425a7930("%s Log (%s): ", source, FUN_1425a7700(level));
        FUN_1425a7c70(level, category, prefix.m_text, prefix.m_length, format, args);
    }
}
}   // namespace f4m_1425a7380

// @f4 0x1425a7430
namespace f4m_1425a7430 {
// FUN_1425a7430: 289 bytes.
// src: reasoned -- logger helper in the f4blk_1425a0000_gs.cpp unit.

extern "C" {
    extern void* DAT_1465a22c8;
    extern char const DAT_143041e40[];
    size_t FUN_14259b740(char const* text);
    void FUN_1425a75e0(void* dst, char const* text, size_t length);
    char* FUN_1425a7700(int level);
    void FUN_1425a7960(void* dst, char const* format, wchar_t const* a, wchar_t const* b);
    void FUN_1425a7d40(int level, int severity, wchar_t const* text, size_t length,
                       void* arg5, void* arg6);
}

typedef struct {
    void* m_ptr;
    size_t m_length;
    wchar_t m_buffer[40];
} FixedString;

typedef struct {
    FixedString first;
    FixedString second;
    FixedString joined;
    char reserved[128];
} LogStrings;

// src: reasoned
void FUN_1425a7430(int level, int severity, char const* text, void* arg5, void* arg6)
{
    LogStrings ls;

    if (DAT_1465a22c8 == 0)
        return;

    ls.first.m_length = 0;
    ls.first.m_buffer[0] = 0;
    FUN_1425a75e0(&ls.first, text, FUN_14259b740(text) + 1);

    char* levelName = FUN_1425a7700(level);
    ls.second.m_length = 0;
    ls.second.m_buffer[0] = 0;
    FUN_1425a75e0(&ls.second, levelName, FUN_14259b740(levelName) + 1);

    ls.joined.m_length = 0;
    ls.joined.m_buffer[0] = 0;
    FUN_1425a7960(&ls.joined, DAT_143041e40, ls.first.m_buffer, ls.second.m_buffer);

    FUN_1425a7d40(level, severity, ls.joined.m_buffer, ls.joined.m_length, arg5, arg6);
}
}   // namespace f4m_1425a7430

// @f4 0x1425a75e0
namespace f4m_1425a75e0 {
// src: PC_PDB_2019 (callee symbols and argument roles)

struct Output_1425a75e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
};

struct FixedString_1425a71c0
{
    uint64_t unk00;
    uint64_t unk08;
    char buffer[0x28];

    void Append(const char* src, uint64_t len);
};

namespace bnet
{
enum LoggerSeverity
{
    LOG_SEV_NONE = 0,
    LOG_SEV_ERROR = 4
};

class BdkMemoryLogT;

class Logger
{
public:
    template <class T>
    static void Log(LoggerSeverity severity, const char* format, ...);
};
}

extern "C" uint64_t DAT_1465a22c8;
extern "C" int DAT_1438b09d4;
extern "C" int DAT_1438b09d8;
extern "C" char DAT_143041ea0[];
extern "C" char DAT_143041e60[];
extern "C" char DAT_143041ee0[];

uint64_t Convert(wchar_t* out, uint64_t capacity, const char* src, uint64_t len);
extern "C" void FUN_1425a7a00(Output_1425a75e0* output, uint64_t value);

static void ReportFailure(int64_t result, const char* shortFormat, const char* buffer)
{
    if (DAT_1438b09d8 >= 1)
        bnet::Logger::Log<bnet::BdkMemoryLogT>((bnet::LoggerSeverity)(result + 6),
            DAT_143041e60, buffer);
    else
        bnet::Logger::Log<bnet::BdkMemoryLogT>((bnet::LoggerSeverity)(result + 6),
            shortFormat);
}

void FUN_1425a75e0(Output_1425a75e0* output, const char* source, uint64_t length)
{
    output->unk08 = 0;
    output->unk10 = 0;

    if (length == 0)
        return;

    FixedString_1425a71c0 context;
    context.unk08 = 0;
    context.buffer[0] = 0;
    context.Append(source, length);

    uint64_t value = Convert(nullptr, 0, context.buffer, length);
    if (value == -1)
    {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 5)
            ReportFailure(value, DAT_143041ea0, context.buffer);
    }
    else
    {
        FUN_1425a7a00(output, value);
        uint64_t next = Convert((wchar_t*)&output->unk10, value + 1, context.buffer, length);
        if (next == -1)
        {
            if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 5)
                ReportFailure(next, DAT_143041ee0, context.buffer);
        }
    }
}
}   // namespace f4m_1425a75e0

// @f4 0x1425a7ad0
namespace f4m_1425a7ad0 {
// FUN_1425a7ad0: 101 bytes.
// src: reasoned

extern "C" {
    extern void (*DAT_1465a22c8)(int, int, const char*);
    size_t FUN_14259bae0(char* dst, size_t dst_size, const wchar_t* src, size_t max);
}

// src: reasoned
void FUN_1425a7ad0(int a1, int a2, const wchar_t* a3)
{
    char buffer[2048];
    FUN_14259bae0(buffer, 2048, a3, 2048);
    DAT_1465a22c8(a1, a2, buffer);
}
}   // namespace f4m_1425a7ad0

// @f4 0x1425a7c70
namespace f4m_1425a7c70 {
// src: REASONED

// The two helpers below build a line of text: the first sizes/fills the leading part of the buffer, the
// second appends the caller's part. Neither is named in the shared symbols, so they keep their address
// names. The sink is a function pointer reached through global storage.
void FUN_14259b920(const void* source, char* buffer, size_t size, size_t used);
int FUN_14259bb30(char* buffer, size_t size, const void* first, const void* second);
extern void (*DAT_1465a22c8)(int first, int second, const char* text);

void FUN_1425a7c70(int first, int second, const void* source, size_t used, const void* firstArg,
                   const void* secondArg)
{
    char buffer[0x800];

    FUN_14259b920(source, buffer, 0x800, used);
    int appended = FUN_14259bb30(buffer + used, 0x800 - used, firstArg, secondArg);

    size_t end = used + appended;
    if (end > 0x7fe)
        end = 0x7fe;

    buffer[end] = '\n';
    buffer[end + 1] = '\0';

    DAT_1465a22c8(first, second, buffer);
}
}   // namespace f4m_1425a7c70

// @f4 0x1425a7d40
namespace f4m_1425a7d40 {
void FUN_14259b950(const void* source, wchar_t* dest, size_t capacity);
int FUN_14259bb60(wchar_t* dest, size_t capacity, const void* format, void* args);
void FUN_14259bae0(char* dest, size_t destCapacity, const wchar_t* source, size_t sourceCapacity);

typedef void (*LogCallback)(int, int, const char*);
extern LogCallback DAT_1465a22c8;

void FUN_1425a7d40(int category, int level, const void* source, size_t prefixLength, const void* format, void* args)
{
    wchar_t wideBuffer[0x800];
    char narrowBuffer[0x800];

    FUN_14259b950(source, wideBuffer, 0x800);
    int written = FUN_14259bb60(wideBuffer + prefixLength, 0x800 - prefixLength, format, args);
    size_t length = prefixLength + written;
    if (length > 0x7fe)
        length = 0x7fe;
    wideBuffer[length] = L'\n';
    wideBuffer[length + 1] = L'\0';
    FUN_14259bae0(narrowBuffer, 0x800, wideBuffer, 0x800);
    DAT_1465a22c8(category, level, narrowBuffer);
}
}   // namespace f4m_1425a7d40
