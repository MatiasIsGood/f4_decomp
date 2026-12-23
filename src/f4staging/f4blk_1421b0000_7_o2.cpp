// src/f4staging/f4blk_1421b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421b70d0
namespace f4m_1421b70d0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.cpp, ResourceFormatter::Convert
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.h, ResourceFormatter / Formatter / FmtResource
// src: PC_PDB_2019 0x1421b70d0

namespace Scaleform {

typedef size_t UPInt;

class StringDataPtr
{
public:
    void* pData;
    UPInt Size;
    StringDataPtr() : pData(0), Size(0) {}
};

class ResourceFormatter;

class ResouceProvider
{
public:
    virtual ~ResouceProvider() {}
    virtual void Reserved1() {}
    virtual StringDataPtr MakeString(const class ResourceFormatterValue& rc, const class ResourceFormatterTAttrs& attrs) const;
};

class ResourceFormatterValue
{
public:
    char pad[24];
};

class ResourceFormatterTAttrs
{
public:
    ResourceFormatterTAttrs() : Num(0), Attrs(0) {}
    int Num;
    const void* Attrs;
};

class FormatterBase
{
public:
    virtual ~FormatterBase() {}
    char pad8[8];
    bool IsConverted;
    char pad7[7];
};

class ResourceFormatter : public FormatterBase
{
public:
    typedef ResourceFormatterTAttrs TAttrs;
    typedef ResourceFormatterValue ValueType;

    virtual void Convert();

    bool Converted() const { return IsConverted; }
    void SetConverted(bool value = true) { IsConverted = value; }

    StringDataPtr MakeString(const TAttrs& attrs) const
    {
        if (pRP)
            return pRP->MakeString(Value, attrs);
        return StringDataPtr();
    }

private:
    const ValueType Value;
    const ResouceProvider* pRP;
    StringDataPtr Result;
};

void ResourceFormatter::Convert()
{
    if (!Converted())
    {
        Result = MakeString(TAttrs());
        SetConverted();
    }
}

} // Scaleform
}   // namespace f4m_1421b70d0

// @f4 0x1421b7140
namespace f4m_1421b7140 {
struct Obj_1421b7140 { char pad[16]; bool f; void FUN_1421b7140(); };
void Obj_1421b7140::FUN_1421b7140() { f = true; }
}   // namespace f4m_1421b7140

// @f4 0x1421b7150
namespace f4m_1421b7150 {
__int64 FUN_1421b50c0(__int64, __int64);

void FUN_1421b7150(__int64 obj)
{
    __int64 value;
    __int64 ptr;
    __int64 value2;
    __int64 ptr2;
    __int64 value3;
    if (*(unsigned char*)((char*)obj + 0x10) == 0) {
        value = obj + 24;
        ptr = obj + 40;
        value2 = FUN_1421b50c0(obj + 32, value);
        if (value2 >= 0) {
            ptr2 = *(__int64*)((char*)obj + 0x20) + ((value2 + (value2 << 2) + 4) << 3);
            if (ptr2 != 0) {
                if (ptr == 0) goto done2;
                *(__int64*)ptr = *(__int64*)((char*)ptr2 + 8);
                value3 = *(__int64*)((char*)ptr2 + 0x10);
                goto done;
            }
        }
        *(__int64*)ptr = *(__int64*)((char*)obj + 0x38);
        value3 = *(__int64*)((char*)obj + 0x40);
        done:
        *(__int64*)((char*)ptr + 8) = value3;
        done2:
        *(unsigned char*)((char*)obj + 0x10) = 1;
    }
}
}   // namespace f4m_1421b7150

// @f4 0x1421b7220
namespace f4m_1421b7220 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.cpp, MsgFormat::Evaluate
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.h (Formatter, MsgFormat::StackArray, fmt_record)
// src: PC_PDB_2019 0x1421b7220

namespace Scaleform {

typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef size_t UPInt;
typedef long long SPInt;

class StringDataPtr
{
public:
    const char* pStr;
    UPInt       Size;

    StringDataPtr() : pStr(0), Size(0) {}
    StringDataPtr(const StringDataPtr& p) : pStr(p.pStr), Size(p.Size) {}
    StringDataPtr(const char* pstr, UPInt sz) : pStr(pstr), Size(sz) {}
    StringDataPtr(const char* pstr) : pStr(pstr), Size((pstr != 0) ? strlen(pstr) : 0) {}
};

bool IsSpace(StringDataPtr str);

class MsgFormat;

class FmtResource
{
public:
    virtual ~FmtResource() {};

public:
    struct TAttrs
    {
        TAttrs() : Num(0), Attrs(0) {}

        unsigned Num;
        UPInt*   Attrs;
    };

public:
    virtual unsigned Reflect(const TAttrs*& attrs) const;
};

class Formatter : public FmtResource
{
public:
    enum requirement_t
    {
        rtNone = 0,
        rtPrevStr = 1,
        rtPrevStrSS = 2,
        rtNextStr = 4,
        rtParent = 8
    };
    typedef UInt8 requirements_t;

    enum ParentRef
    {
        prNone,
        prPrev,
        prNext,
        prPos
    };

public:
    virtual ~Formatter();

public:
    virtual void Parse(const StringDataPtr& str);
    virtual void Convert() = 0;
    virtual StringDataPtr GetResult() const = 0;
    virtual UPInt GetSize() const = 0;
    virtual requirements_t GetRequirements() const;
    bool Converted() const { return IsConverted; }

public:
    virtual void SetPrevStr(const StringDataPtr&);
    virtual StringDataPtr GetPrevStr() const;

    virtual void SetNextStr(const StringDataPtr&);
    virtual StringDataPtr GetNextStr() const;

    virtual ParentRef GetParentRef() const;
    virtual unsigned char GetParentPos() const;
    virtual void SetParent(const FmtResource&);

private:
    MsgFormat*  pParentFmt;
    bool        IsConverted;
};

class MsgFormat
{
public:
    virtual void InitString(char* pbuffer, UPInt size) const;
    void Evaluate(UPInt ind);

private:
    enum ERecType {eStrType, eParamStrType, eFmtType};

    struct str_ptr
    {
        const char*     Str;
        unsigned char   Len;
        unsigned char   ArgNum;
    };

    struct fmt_ptr
    {
        Scaleform::Formatter* Formatter;
        bool            Allocated;
    };

    union fmt_value
    {
        str_ptr         String;
        fmt_ptr         Formatter;
    };

    class fmt_record
    {
    public:
        ERecType GetType() const
        {
            return RecType;
        }
        const fmt_value& GetValue() const
        {
            return RecValue;
        }

    private:
        ERecType    RecType;
        fmt_value   RecValue;
    };

    template <typename T>
    class ArrayPODStub
    {
    public:
        T*    Data;
        UPInt Size;
        UPInt Capacity;
        T& operator [] (UPInt index) { return Data[index]; }
        const T& operator [] (UPInt index) const { return Data[index]; }
    };

    template <typename T, UPInt SS = 8, class DA = ArrayPODStub<T> >
    class StackArray
    {
    public:
        typedef T       ValueType;

        UPInt GetSize() const { return Size; }

        ValueType& operator [] (UPInt index)
        {
            if (index < SS)
                return * reinterpret_cast<ValueType*>(StaticArray + index * sizeof(T));

            return DynamicArray[index - SS];
        }
        const ValueType& operator [] (UPInt index) const
        {
            if (index < SS)
                return * reinterpret_cast<const ValueType*>(StaticArray + index * sizeof(T));

            return DynamicArray[index - SS];
        }

    private:
        UPInt   Size;
        DA      DynamicArray;
        char    StaticArray[SS * sizeof(T)];
    };

    typedef StackArray<fmt_record, 16, ArrayPODStub<fmt_record> > DataType;

    UInt8                   EscapeChar;
    UInt8                   FirstArgNum;
    UInt16                  NonPosParamNum;
    UInt16                  UnboundFmtrInd;
    UPInt                   StrSize;
    SPInt                   DataInd;
    const void*             pLocaleProvider;
    char                    Result[0x18];

    DataType                Data;
};

void MsgFormat::Evaluate(UPInt ind)
{
    if (Data[ind].GetType() != eFmtType)
        return;

    Formatter& formatter = *Data[ind].GetValue().Formatter.Formatter;

    Formatter::requirements_t req = formatter.GetRequirements();

    if (req == Formatter::rtNone)
    {
        if (!formatter.Converted())
            formatter.Convert();

        return;
    }

    if (req & Formatter::rtPrevStrSS)
    {
        UPInt       prev_ind = ind - 1;
        const UPInt overflow = 0U - 1;
        bool        found = false;

        for (; prev_ind != overflow && !found; --prev_ind)
        {
            switch (Data[prev_ind].GetType())
            {
                case eStrType:
                    {
                        const str_ptr& sp = Data[prev_ind].GetValue().String;
                        StringDataPtr str(sp.Str, sp.Len);

                        if (IsSpace(str))
                        {
                            break;
                        }

                        formatter.SetPrevStr(str);
                    }

                    found = true;
                    break;
                case eFmtType:
                    {
                        const Formatter& parent_formatter = *Data[prev_ind].GetValue().Formatter.Formatter;

                        if (parent_formatter.GetRequirements() & Formatter::rtNextStr)
                        {
                            formatter.SetPrevStr(StringDataPtr("stub"));

                            found = true;
                            break;
                        }

                        if ((parent_formatter.GetRequirements() & Formatter::rtParent) &&
                            parent_formatter.GetParentRef() == Formatter::prNext)
                        {
                            formatter.SetPrevStr(StringDataPtr("stub"));

                            found = true;
                            break;
                        }

                        Evaluate(prev_ind);

                        if (IsSpace(parent_formatter.GetResult()))
                        {
                            break;
                        }

                        formatter.SetPrevStr(parent_formatter.GetResult());
                    }

                    found = true;
                    break;
                default:
                    break;
            };
        }

        if (!found)
        {
            formatter.SetPrevStr(StringDataPtr());
        }
    }

    if (req & Formatter::rtPrevStr)
    {
        UPInt       prev_ind = ind - 1;
        const UPInt overflow = 0U - 1;
        bool        found = false;

        for (; prev_ind != overflow && !found; --prev_ind)
        {
            switch (Data[prev_ind].GetType())
            {
                case eStrType:
                    {
                        const str_ptr& sp = Data[prev_ind].GetValue().String;
                        StringDataPtr str(sp.Str, sp.Len);

                        if (IsSpace(str))
                        {
                            break;
                        }

                        formatter.SetPrevStr(str);
                    }

                    found = true;
                    break;
                case eFmtType:
                    {
                        const Formatter& parent_formatter = *Data[prev_ind].GetValue().Formatter.Formatter;

                        parent_formatter.GetRequirements();

                        Evaluate(prev_ind);

                        if (IsSpace(parent_formatter.GetResult()))
                        {
                            break;
                        }

                        formatter.SetPrevStr(parent_formatter.GetResult());
                    }

                    found = true;
                    break;
                default:
                    break;
            };
        }

        if (!found)
        {
            formatter.SetPrevStr(StringDataPtr());
        }
    }

    if (req & Formatter::rtNextStr)
    {
        UPInt   next_ind = ind + 1;
        bool    found = false;
        const UPInt data_size = Data.GetSize();

        for (; next_ind < data_size && !found; ++next_ind)
        {
            switch (Data[next_ind].GetType())
            {
                case eStrType:
                    {
                        const str_ptr& sp = Data[next_ind].GetValue().String;
                        StringDataPtr str(sp.Str, sp.Len);

                        if (IsSpace(str))
                        {
                            break;
                        }

                        formatter.SetNextStr(str);
                    }

                    found = true;
                    break;
                case eFmtType:
                    {
                        const Formatter& parent_formatter = *Data[next_ind].GetValue().Formatter.Formatter;

                        parent_formatter.GetRequirements();

                        Evaluate(next_ind);

                        if (IsSpace(parent_formatter.GetResult()))
                        {
                            break;
                        }

                        formatter.SetNextStr(parent_formatter.GetResult());
                    }

                    found = true;
                    break;
                default:
                    break;
            };
        }

        if (!found)
        {
            formatter.SetNextStr(StringDataPtr());
        }
    }

    if (req & Formatter::rtParent)
    {
        UPInt       parent_ind = ind;
        const UPInt overflow = 0U - 1;
        bool        found = false;

        switch (formatter.GetParentRef())
        {
        case Formatter::prPrev:
            for (--parent_ind; parent_ind != overflow && !found; --parent_ind)
            {
                if (Data[parent_ind].GetType() == eFmtType)
                {
                    found = true;
                    break;
                }
            }

            if (found)
            {
                const Formatter& parent_formatter = *Data[parent_ind].GetValue().Formatter.Formatter;

                parent_formatter.GetRequirements();

                Evaluate(parent_ind);

                formatter.SetParent(parent_formatter);
            }

            break;
        case Formatter::prNext:
            for (++parent_ind; parent_ind < Data.GetSize() && !found; ++parent_ind)
            {
                if (Data[parent_ind].GetType() == eFmtType)
                {
                    found = true;
                    break;
                }
            }

            if (found)
            {
                Formatter& parent_formatter = *Data[parent_ind].GetValue().Formatter.Formatter;

                parent_formatter.GetRequirements();

                Evaluate(parent_ind);

                formatter.SetParent(parent_formatter);
            }

            break;
        case Formatter::prPos:
            {
                const unsigned char param_position = formatter.GetParentPos();
                unsigned char cur_param_position = 0;
                const UPInt data_size = Data.GetSize();

                for (parent_ind = 0; parent_ind < data_size && !found; ++parent_ind)
                {
                    if (Data[parent_ind].GetType() == eFmtType)
                    {
                        if (cur_param_position == param_position)
                        {
                            found = true;
                            break;
                        } else
                            ++cur_param_position;
                    }
                }

                if (found)
                {
                    Formatter& parent_formatter = *Data[parent_ind].GetValue().Formatter.Formatter;

                    Evaluate(parent_ind);

                    formatter.SetParent(parent_formatter);
                }
            }
            break;
        case Formatter::prNone:
            break;
        };
    }

    if (!formatter.Converted())
        formatter.Convert();
}

}
}   // namespace f4m_1421b7220

// @f4 0x1421b7960
namespace f4m_1421b7960 {
struct Object_1421b7960
{
    char pad00[9];
    uint8_t unk09;
    uint16_t unk0a;
};

void FUN_1421b6a50(Object_1421b7960* self);
void FUN_1421b8990(Object_1421b7960* self);

void FUN_1421b7960(Object_1421b7960* self)
{
    if (self->unk0a != 0)
    {
        self->unk09 = 0xff;
        FUN_1421b6a50(self);
    }
    else
    {
        FUN_1421b8990(self);
    }
}
}   // namespace f4m_1421b7960
