// src/f4staging/f4blk_141a20000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141a2a3a0
namespace f4m_141a2a3a0 {
namespace hkbInternal { namespace hks {

class InternString;

template <class T, int N>
struct HksStaticVector
{
    HksStaticVector() throw() : m_end(&m_data[0]), m_last(&m_data[-1]) {}
    T m_data[N];
    T* m_end;
    T* m_last;
};

class CodeGenerator
{
public:
    class ExpDescription
    {
    public:
        explicit ExpDescription(unsigned int idx) throw()
            : kind(4), trueExit(-1), falseExit(-1), structLookupChain()
        {
            inferredProto = 0;
            inferredType = 4;
            dataIndex = idx;
        }

        int kind;                       // 0x00
        int pad04;
        unsigned int dataIndex;         // 0x08
        char pad0c[0x38 - 0x0c];
        int trueExit;                   // 0x38
        int falseExit;                  // 0x3c
        HksStaticVector<unsigned char, 16> structLookupChain;   // 0x40
        int inferredType;               // 0x60
        int pad64;
        void* inferredProto;            // 0x68
    };

protected:
    unsigned int resolveConstant(InternString* str);
    void initConstantStringExpression(ExpDescription& exp, InternString* str);
};

// src: PC_PDB_2019 0x141a2a3a0
void CodeGenerator::initConstantStringExpression(ExpDescription& exp, InternString* str)
{
    new (&exp) ExpDescription(resolveConstant(str));
}

}}
}   // namespace f4m_141a2a3a0
