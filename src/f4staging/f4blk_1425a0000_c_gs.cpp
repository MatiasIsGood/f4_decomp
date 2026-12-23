// src/f4staging/f4blk_1425a0000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1425ac5f0
namespace f4m_1425ac5f0 {
namespace bnet {
enum LoggerSeverity { kDebug, kInfo, kWarn, kError, kFatal };
class BdkMemoryLogT;
struct Logger {
    template <class T> static void Log(LoggerSeverity sev, const char* fmt, ...);
};
}

extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern char DAT_1465a22f0[];
extern void (*DAT_1465a34c0)(void*);

size_t FUN_14259b740(const char* text);
void FUN_14259ba40(const char* s);
int FUN_1425ac760(void* ctx, const char* s);

struct DynamicBuffer {
    char* m_first;
    char* m_last;
    char* m_end;

    DynamicBuffer()
        : m_first(0)
        , m_last(0)
        , m_end(0)
    {
    }

    ~DynamicBuffer()
    {
        if (m_first)
            DAT_1465a34c0(m_first);
    }

    size_t Capacity() const
    {
        return static_cast<size_t>(m_end - m_first);
    }

    void Clear()
    {
        m_last = m_first;
    }
};

struct FixedString {
    DynamicBuffer m_heap;
    size_t m_length;
    char m_buf[0x30];

    FixedString(const char* s)
        : m_length(0)
    {
        m_buf[0] = 0;
        m_heap.Clear();
        if (!s) {
            if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kFatal, DAT_1430383c0, "Appending FixedString with nullptr");
        } else {
            FUN_1425ab850(s, FUN_14259b740(s));
        }
    }

    void FUN_1425ab850(const char* s, size_t len);

    const char* CStr() const
    {
        if (m_heap.Capacity() != 0)
            return m_heap.m_first;
        return m_buf;
    }
};

// Constructs a temporary fixed string, passes it to the callback, and submits it to the global context.
int FUN_1425ac5f0(const char* apText)
{
    FixedString kValue(apText);
    FUN_14259ba40(kValue.CStr());
    return FUN_1425ac760(DAT_1465a22f0, kValue.CStr());
}
}   // namespace f4m_1425ac5f0
