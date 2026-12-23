// src/f4staging/f4blk_142120000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1421253e0
namespace f4m_1421253e0 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;

    namespace UTF8Util
    {
        void EncodeChar(char* pbuffer, SPInt* pindex, UInt32 ucs_character);
    }

    class String
    {
    public:
        struct DataDesc;

        UPInt InsertCharAt(UInt32 c, UPInt posAt);
        String& Insert(const char* substr, UPInt posAt, SPInt len);

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };
}

// Encodes the character as UTF-8 and inserts it at the given character position; returns its byte length.
// src: PC_PDB_2019 0x1421253e0
Scaleform::UPInt Scaleform::String::InsertCharAt(UInt32 c, UPInt posAt)
{
    char buf[8];
    SPInt index = 0;
    UTF8Util::EncodeChar(buf, &index, c);
    buf[(UPInt)index] = 0;
    Insert(buf, posAt, index);
    return (UPInt)index;
}
}   // namespace f4m_1421253e0

// @f4 0x142125460
namespace f4m_142125460 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;

    class MemoryHeap;

    namespace UTF8Util
    {
        void EncodeChar(char* pbuffer, SPInt* pindex, UInt32 ucs_character);
    }

    class StringBuffer
    {
    public:
        UPInt InsertCharAt(UInt32 c, UPInt posAt);
        void Insert(const char* substr, UPInt posAt, SPInt len);

        char* pData;
        UPInt Size;
        UPInt BufferSize;
        UPInt GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };
}

// Encodes the character as UTF-8 and inserts it at the given character position; returns its byte length.
// src: PC_PDB_2019 0x142125460
Scaleform::UPInt Scaleform::StringBuffer::InsertCharAt(UInt32 c, UPInt posAt)
{
    char buf[8];
    SPInt len = 0;
    UTF8Util::EncodeChar(buf, &len, c);
    buf[(UPInt)len] = 0;
    Insert(buf, posAt, len);
    return (UPInt)len;
}
}   // namespace f4m_142125460

// @f4 0x142125920
namespace f4m_142125920 {
namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t SPInt;

int SFtowlower(wchar_t charCode);

namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
void EncodeChar(char* pbuffer, SPInt* pindex, uint32_t ucsCharacter);
}

class String {
public:
    struct DataDesc {
        UPInt Size;
        volatile long RefCount;
        char Data[1];

        void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
        UPInt GetSize() const { return Size & 0x7fffffffffffffffull; }
    };

    String();
    String ToLower() const;
    void AppendString(const char* putf8str, SPInt utf8StrSz);

    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(reinterpret_cast<UPInt>(pData) & ~(UPInt)3); }

    DataDesc* pData;
};

}

extern Scaleform::String::DataDesc DAT_143867c98;

namespace Scaleform {

inline String::String() {
    pData = &DAT_143867c98;
    DAT_143867c98.AddRef();
}

// src: PC_PDB_2019 0x142125920
String String::ToLower() const {
    DataDesc* data = GetData();
    const char* psrc = data->Data;
    const char* pend = psrc + data->GetSize();
    String str;
    char buffer[512];
    SPInt bufferOffset = 0;
    while (psrc < pend) {
        do {
            unsigned long c = UTF8Util::DecodeNextChar_Advance0(&psrc);
            UTF8Util::EncodeChar(buffer, &bufferOffset, SFtowlower(static_cast<wchar_t>(c)));
        } while (psrc < pend && bufferOffset < SPInt(sizeof(buffer) - 8));
        str.AppendString(buffer, bufferOffset);
        bufferOffset = 0;
    }
    return str;
}

}
}   // namespace f4m_142125920

// @f4 0x142125a10
namespace f4m_142125a10 {
namespace Scaleform {

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

} // namespace Scaleform

extern Scaleform::StringDataDesc DAT_143867c98;

namespace Scaleform {

namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
void EncodeChar(char* pbuffer, int64_t* pindex, uint32_t ucsCharacter);
} // namespace UTF8Util

int32_t SFtowupper(wchar_t charCode);

class String {
public:
    typedef StringDataDesc DataDesc;

    union {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };

    String() {
        pData = &DAT_143867c98;
        _InterlockedExchangeAdd(&DAT_143867c98.RefCount, 1);
    }

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<uint64_t>(3));
    }

    void AppendString(const char* putf8str, int64_t sz);
    String ToUpper() const;
};

// src: PC_PDB_2019 0x142125a10
String String::ToUpper() const {
    DataDesc* pdata = GetData();
    const char* psource = pdata->Data;
    const char* pend = psource + (pdata->Size & 0x7fffffffffffffffULL);
    String str;
    int64_t bufferOffset = 0;
    char buffer[512];

    while (psource < pend) {
        do {
            uint32_t c = UTF8Util::DecodeNextChar_Advance0(&psource);
            UTF8Util::EncodeChar(buffer, &bufferOffset, static_cast<uint32_t>(SFtowupper(static_cast<wchar_t>(c))));
        } while (psource < pend && bufferOffset < 512 - 8);
        str.AppendString(buffer, bufferOffset);
        bufferOffset = 0;
    }
    return str;
}

} // namespace Scaleform
}   // namespace f4m_142125a10
