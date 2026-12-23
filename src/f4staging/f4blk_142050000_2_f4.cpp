// src/f4staging/f4blk_142050000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420520c0
namespace f4m_1420520c0 {
struct Sink_1420520c0;
struct Formatter_1420520c0;

void FUN_1421b5ae0(Formatter_1420520c0* self, const Sink_1420520c0& sink);
void FUN_1421b6130(Formatter_1420520c0* self);
void FUN_1421b9580(Formatter_1420520c0* self, const char* format);
void FUN_142052430(Formatter_1420520c0* self, const int& value);
void FUN_1421b7960(Formatter_1420520c0* self);

// Message formatter working in its own on-stack storage.
struct Formatter_1420520c0
{
    Formatter_1420520c0(const Sink_1420520c0& sink) { FUN_1421b5ae0(this, sink); }
    ~Formatter_1420520c0() { FUN_1421b6130(this); }

    void* vtable;
    uint64_t unk08;
    uint64_t length;
    char storage[0x3e8];
};

// Formats one integer argument into the sink and returns the length of the text produced.
uint64_t FUN_1420520c0(const Sink_1420520c0& sink, const char* format, const int& value)
{
    Formatter_1420520c0 formatter(sink);
    FUN_1421b9580(&formatter, format);
    FUN_142052430(&formatter, value);
    FUN_1421b7960(&formatter);
    return formatter.length;
}
}   // namespace f4m_1420520c0

// @f4 0x142052300
namespace f4m_142052300 {
// src: PC_PDB_2019 0x142052300
namespace Scaleform {

class MsgFormat
{
public:
    class Sink
    {
    public:
        int Type;
        void* SinkData[2];
    };
    MsgFormat(const Sink& r);
    virtual ~MsgFormat();
    void Parse(const char* fmt);
    void FinishFormatD();
    template <typename T> void FormatD1(const T& v);
    unsigned __int64 GetStrSize() const { return StrSize; }

    void* pad0;
    unsigned __int64 StrSize;
    char pad[0x3e8];
};

template <typename T1>
unsigned __int64 Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1)
{
    MsgFormat parsed_format(result);
    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FinishFormatD();
    return parsed_format.GetStrSize();
}

template unsigned __int64 Format<const char*>(const MsgFormat::Sink& result, const char* fmt, const char* const& v1);

}
}   // namespace f4m_142052300

// @f4 0x142052390
namespace f4m_142052390 {
// src: PC_PDB_2019 0x142052390
namespace Scaleform {

class StringDataPtr { public: const char* pStr; unsigned __int64 Size; };

class MsgFormat
{
public:
    class Sink
    {
    public:
        int Type;
        void* SinkData[2];
    };
    MsgFormat(const Sink& r);
    virtual ~MsgFormat();
    void Parse(const char* fmt);
    void FinishFormatD();
    template <typename T> void FormatD1(const T& v);
    unsigned __int64 GetStrSize() const { return StrSize; }

    void* pad0;
    unsigned __int64 StrSize;
    char pad[0x3e8];
};

template <typename T1>
unsigned __int64 Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1)
{
    MsgFormat parsed_format(result);
    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FinishFormatD();
    return parsed_format.GetStrSize();
}

template <typename T1, typename T2>
unsigned __int64 Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1, const T2& v2)
{
    MsgFormat parsed_format(result);
    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FormatD1(v2);
    parsed_format.FinishFormatD();
    return parsed_format.GetStrSize();
}

template unsigned __int64 Format<StringDataPtr, const char*>(const MsgFormat::Sink& result, const char* fmt, const StringDataPtr& v1, const char* const& v2);

}
}   // namespace f4m_142052390
