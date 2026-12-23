// src/f4staging/f4blk_142050000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420516c0
namespace f4m_1420516c0 {
extern const char DAT_142eb4314[];
namespace Scaleform {
class String {
    void* data;
public:
    String();
    String(const String&);
    ~String();
};
class MsgFormat {
public:
    class Sink {
        int type;
        String* output;
        size_t capacity;
    public:
        Sink(String& string) : type(0), output(&string) {}
    };
    MsgFormat(const Sink&);
    virtual ~MsgFormat();
    void Parse(const char*);
    template<class T> void FormatD1(const T&);
    void FinishFormatD();
    void* output;
    size_t resultSize;
    char formatStorage[0x3e8];
};
// src: PC_PDB_2019 0x1420516c0
template<class T> String AsString(const T& value) {
    String result;
    MsgFormat format(result);
    format.Parse(DAT_142eb4314);
    format.FormatD1(value);
    format.FinishFormatD();
    return result;
}
template String AsString<long>(const long&);
}
}   // namespace f4m_1420516c0

// @f4 0x142051800
namespace f4m_142051800 {
namespace Scaleform
{
typedef unsigned __int64 UPInt;

class String
{
public:
    String();

    UPInt HeapTypeBits;
};

// src: PC_PDB_2019 (Scaleform::MsgFormat; layout from its constructor 0x1421b5ae0, only StrSize is read here)
class MsgFormat
{
public:
    // src: PC_PDB_2019 (Scaleform::MsgFormat::Sink, 24 bytes)
    class Sink
    {
    public:
        enum DataType
        {
            tStr,
            tStrDataPtr,
            tDataPtr
        };
        union SinkDataType
        {
            void* pStr;
            struct
            {
                char* pStr;
                UPInt Size;
            } DataPtr;
        };

        Sink(String& str) : Type(tStr) { SinkData.pStr = &str; }

        DataType Type;          // 00
        SinkDataType SinkData;  // 08
    };

    MsgFormat(const Sink& result);
    virtual ~MsgFormat();

    void Parse(const char* fmt);
    template <typename T> void FormatD1(const T& v);
    void FinishFormatD();

    UPInt GetStrSize() const { return StrSize; }

    unsigned short EscapeChar;      // 08 '%'
    unsigned short Flags;           // 0a
    unsigned int ArgRange;          // 0c
    UPInt StrSize;                  // 10
    UPInt FirstArgNum;              // 18
    UPInt NonPosParamNum;           // 20
    Sink Result;                    // 28
    UPInt Records[0x34];            // 40 parsed format records
    char Buffer[0x208];             // 1e0 inline string storage
    char* pBuffer;                  // 3e8
    UPInt BufferSize;               // 3f0
};


// "{0}"
extern const char DAT_142eb4314[];

template <typename T> String AsString(const T& v);

// src: PC_PDB_2019 0x142051800
template <> String AsString<double>(const double& v)
{
    String result;
    MsgFormat parsed(result);
    parsed.Parse(DAT_142eb4314);
    parsed.FormatD1(v);
    parsed.FinishFormatD();
    return result;
}

}  // namespace Scaleform
}   // namespace f4m_142051800
