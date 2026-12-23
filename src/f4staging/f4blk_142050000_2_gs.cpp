// src/f4staging/f4blk_142050000_2_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142052150
namespace f4m_142052150 {
struct MsgFormat
{
    char m_pad[0x10];
    unsigned __int64 m_result;
    char m_rest[0x3df];
};

extern "C" void FUN_1421b5ae0(void* self, const void* sink);
extern "C" void FUN_1421b9580(void* self, const char* format);
extern "C" void FUN_142052520(void* self, const long* value);
extern "C" void FUN_1421b7960(void* self);
extern "C" void FUN_1421b6130(void* self);

// src: PC_PDB_2019 0x142052150
unsigned __int64 FUN_142052150(const void* sink, const char* format, const long& value)
{
    MsgFormat msg;
    FUN_1421b5ae0(&msg, sink);
    FUN_1421b9580(&msg, format);
    FUN_142052520(&msg, &value);
    FUN_1421b7960(&msg);
    unsigned __int64 result = msg.m_result;
    FUN_1421b6130(&msg);
    return result;
}
}   // namespace f4m_142052150

// @f4 0x1420521e0
namespace f4m_1420521e0 {
namespace Scaleform
{
namespace MsgFormat
{
class Sink
{
public:
    uint8_t data[0x18];
};

class MsgFormat
{
public:
    uint8_t data[0x400];
};
}

uint64_t Format(MsgFormat::Sink const& result, const char* fmt, const unsigned long& v1);
}

void FUN_1421b5ae0(Scaleform::MsgFormat::MsgFormat* parsedFormat, Scaleform::MsgFormat::Sink const& result);
void FUN_1421b9580(Scaleform::MsgFormat::MsgFormat* parsedFormat, const char* fmt);
void FUN_142052610(Scaleform::MsgFormat::MsgFormat* parsedFormat, const unsigned long& v1);
void FUN_1421b7960(Scaleform::MsgFormat::MsgFormat* parsedFormat);
void FUN_1421b6130(Scaleform::MsgFormat::MsgFormat* parsedFormat);

// src: PC_PDB_2019 0x1420521e0
uint64_t Scaleform::Format(MsgFormat::Sink const& result, const char* fmt, const unsigned long& v1)
{
    MsgFormat::MsgFormat parsed_format;
    FUN_1421b5ae0(&parsed_format, result);
    FUN_1421b9580(&parsed_format, fmt);
    FUN_142052610(&parsed_format, v1);
    FUN_1421b7960(&parsed_format);
    uint64_t value = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(&parsed_format) + 0x10);
    FUN_1421b6130(&parsed_format);
    return value;
}
}   // namespace f4m_1420521e0

// @f4 0x142052270
namespace f4m_142052270 {
namespace Scaleform {

class MsgFormat {
public:
    class Sink {
    public:
        int Kind;
        char* pBuffer;
        uint64_t BufferSize;
    };

    MsgFormat(const Sink& sink) throw();
    virtual ~MsgFormat() throw();
    void Parse(const char* fmt) throw();
    template <class T> void FormatD1(const T& v) throw();
    void FinishFormatD() throw();

    uint64_t GetResultLength() const { return ResultLength; }

private:
    char data0[8];
    uint64_t ResultLength;      // 0x10
    char data[0x3e8];
};

// src: PC_PDB_2019 0x142052270
template <class T1>
uint64_t Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1)
{
    MsgFormat parsed_format(result);
    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FinishFormatD();
    return parsed_format.GetResultLength();
}

template uint64_t Format<double>(const MsgFormat::Sink& result, const char* fmt, const double& v1);

}
}   // namespace f4m_142052270
