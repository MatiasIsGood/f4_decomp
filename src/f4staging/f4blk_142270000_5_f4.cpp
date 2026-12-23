// src/f4staging/f4blk_142270000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142275580
namespace f4m_142275580 {
// src: PC_PDB_2019 0x142275580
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

template unsigned __int64 Format<float>(const MsgFormat::Sink& result, const char* fmt, const float& v1);

}
}   // namespace f4m_142275580

// @f4 0x142275610
namespace f4m_142275610 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class String
    {
    public:
        void* pData;
    };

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
        template <typename T>
        void FormatD1(const T& v);
        void FinishFormatD();

        UPInt GetStrSize() const { return StrSize; }

        void* unk08;
        UPInt StrSize;
        uint8_t Buffer[0x3e8];
    };

    template <typename T1>
    UPInt Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1);

    // src: PC_PDB_2019 0x142275610
    template <>
    UPInt Format<String>(const MsgFormat::Sink& result, const char* fmt, const String& v1)
    {
        MsgFormat parsed(result);
        parsed.Parse(fmt);
        parsed.FormatD1(v1);
        parsed.FinishFormatD();
        return parsed.GetStrSize();
    }
}
}   // namespace f4m_142275610

// @f4 0x1422756a0
namespace f4m_1422756a0 {
namespace Scaleform {
class StringLH;
class MsgFormat {
public:
    class Sink;
    MsgFormat(const Sink&);
    virtual ~MsgFormat();
    void Parse(const char*);
    template<class T> void FormatD1(const T&);
    void FinishFormatD();
    void* output;
    size_t resultSize;
    char formatStorage[0x3e8];
};
// src: PC_PDB_2019 0x1422756a0
template<class T> size_t Format(const MsgFormat::Sink& result, const char* fmt, const T& v1) {
    MsgFormat format(result);
    format.Parse(fmt);
    format.FormatD1(v1);
    format.FinishFormatD();
    return format.resultSize;
}
template size_t Format<StringLH>(const MsgFormat::Sink&, const char*, const StringLH&);
}
}   // namespace f4m_1422756a0

// @f4 0x142275730
namespace f4m_142275730 {
// src: PC_PDB_2019 0x142275730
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

template unsigned __int64 Format<bool>(const MsgFormat::Sink& result, const char* fmt, const bool& v1);

}
}   // namespace f4m_142275730

// @f4 0x1422757c0
namespace f4m_1422757c0 {
// src: PC_PDB_2019 0x1422757c0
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

template unsigned __int64 Format<bool, unsigned int>(const MsgFormat::Sink& result, const char* fmt, const bool& v1, const unsigned int& v2);

}
}   // namespace f4m_1422757c0
