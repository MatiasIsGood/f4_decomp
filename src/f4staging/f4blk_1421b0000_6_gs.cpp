// src/f4staging/f4blk_1421b0000_6_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421b6cd0
namespace f4m_1421b6cd0 {
// src: PC_PDB_2019 0x1421b6cd0 (function name, class names)
// src: PDB 1.10.155 (members, bit fields, local names, layouts, base classes, enum values, virtual slots)
namespace Scaleform
{
    unsigned __int64 SFsprintf(char* dest, unsigned __int64 destsize, const char* format, ...);

    class MsgFormat;

    // src: PDB 1.10.155 (slots)
    class FmtResource
    {
    public:
        virtual ~FmtResource();
    };

    // src: PDB 1.10.155 (base, members, Converted, SetConverted, slot Convert)
    class Formatter : public FmtResource
    {
    public:
        virtual void unknownVirtual008();
        virtual void unknownVirtual010();
        virtual void Convert() = 0;

        bool Converted() const { return IsConverted; }
        void SetConverted() { IsConverted = true; }

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // src: PDB 1.10.155 (bit fields, member)
    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    // src: PDB 1.10.155 (InitStruct; its one other slot is not used here)
    class String
    {
    public:
        struct InitStruct
        {
            virtual ~InitStruct();
        };
    };

    // src: PDB 1.10.155 (bases, members, PresentationType)
    class DoubleFormatter : public Formatter, public NumericBase, public String::InitStruct
    {
    public:
        enum PresentationType
        {
            FmtDecimal = 0,
            FmtScientific = 1,
            FmtSignificant = 2
        };

        virtual void Convert();

        PresentationType Type;
        const double Value;
        unsigned __int64 Len;
        char Buff[348];
    };

    void DoubleFormatter::Convert()
    {
        if (Converted())
        {
            return;
        }

        // the conversion letter for printf
        char conv = ' ';
        switch (Type)
        {
        case FmtDecimal:
            conv = 'f';
            break;
        case FmtScientific:
            conv = BigLetters ? 'E' : 'e';
            break;
        case FmtSignificant:
            conv = BigLetters ? 'G' : 'g';
            break;
        }

        // first build a format that builds the real format: "%%" keeps one '%' for the second pass
        char fmt[32];
        char format[32];
        char* out = fmt;
        *out++ = '%';
        *out++ = '%';
        if (ShowSign)
        {
            *out++ = '+';
        }
        if (SharpSign)
        {
            *out++ = '#';
        }
        if (BlankPrefix)
        {
            *out++ = ' ';
        }
        if (AlignLeft)
        {
            *out++ = '-';
        }
        if (PrefixChar == '0')
        {
            *out++ = PrefixChar;
        }

        if (Width != 1)
        {
            *out++ = '%';
            *out++ = 'd';
            *out++ = '.';
            *out++ = '%';
            *out++ = 'd';
            *out++ = conv;
            *out++ = '\0';
            SFsprintf(format, sizeof(format), fmt, Width, Precision);
        }
        else
        {
            *out++ = '.';
            *out++ = '%';
            *out++ = 'd';
            *out++ = conv;
            *out++ = '\0';
            SFsprintf(format, sizeof(format), fmt, Precision);
        }

        Len = SFsprintf(Buff, sizeof(Buff), format, Value);

        // a locale may print a decimal comma: make the first one a point
        for (ValueStr = Buff; *ValueStr != 0; ++ValueStr)
        {
            if (*ValueStr == ',')
            {
                *ValueStr = '.';
                break;
            }
        }
        ValueStr = Buff;
        SetConverted();
    }
}
}   // namespace f4m_1421b6cd0
