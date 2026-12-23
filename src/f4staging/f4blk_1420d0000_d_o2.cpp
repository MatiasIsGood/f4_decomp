// src/f4staging/f4blk_1420d0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420dd580
namespace f4m_1420dd580 {
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) throw() : Result(r) {}
    bool operator!() const throw() { return !Result; }
    bool Result;
};

class Value
{
public:
    CheckResult Convert2Int32(long& v) const;
    void SetSInt32(long v);
    char pad[32];
};

struct ValueStack
{
    Value* pCurrent;
    char pad[24];
};

class VM
{
public:
    void exec_bitnot();

    virtual void dummy0();
    char pad0[56];
    ValueStack OpStack;
};

// src: PC_PDB_2019 0x1420dd580
void VM::exec_bitnot()
{
    Value& _1 = *OpStack.pCurrent;
    long v;
    if (_1.Convert2Int32(v).Result)
        _1.SetSInt32(~v);
}

}}}
}   // namespace f4m_1420dd580
