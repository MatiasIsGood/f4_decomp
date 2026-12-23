// src/f4staging/f4blk_142070000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142072630
namespace f4m_142072630 {
namespace Scaleform
{

class String
{
public:
    const char* pData;
    int64_t     length;
};

class StringBuffer
{
public:
    void AppendString(const char* pstr, int64_t length);
};

extern void* DAT_142eaf310;

class Formatter
{
public:
    virtual ~Formatter();
    virtual void Convert();

private:
    void* reserved0;
    void* reserved8;
};

class LongFormatter : public Formatter
{
public:
    LongFormatter(int value);
    virtual void Convert();

    void* vtable;
    char  text[0x40];

    void FUN_1421b8660(String* result);
};

} // namespace Scaleform

void* FUN_142072630(Scaleform::StringBuffer* buffer, int value)
{
    Scaleform::LongFormatter formatter(value);
    formatter.Convert();

    Scaleform::String result;
    formatter.FUN_1421b8660(&result);

    buffer->AppendString(result.pData, result.length);
    formatter.vtable = &Scaleform::DAT_142eaf310;
    return buffer;
}
}   // namespace f4m_142072630
