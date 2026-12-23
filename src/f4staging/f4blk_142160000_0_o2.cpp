// src/f4staging/f4blk_142160000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142160e50
namespace f4m_142160e50 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {

class VM
{
};

class CheckResult
{
};

class Value
{
    uint8_t unknown000[0x20];
public:
    CheckResult Convert2Int32(long & result) const;
};

} } }

void FUN_142160e50(Scaleform::GFx::AS3::VM & vm, unsigned int n, long & result, unsigned int argc, const Scaleform::GFx::AS3::Value * argv)
{
    if (argc > n)
        argv[n].Convert2Int32(result);
}
}   // namespace f4m_142160e50

// @f4 0x142160e80
namespace f4m_142160e80 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult
{
public:
    unsigned long unk00;
};

class VM;

class Value
{
public:
    unsigned long Flags;
    class Extra
    {
    public:
        unsigned long long unk00;
    } Bonus;
    class VU
    {
    public:
        unsigned long long unk00;
        unsigned long long unk08;
    } value;

    CheckResult Convert2UInt32(unsigned long& result) const;
};

// src: PC_PDB_2019 0x142160e80
template <typename T>
void ReadArg(VM& vm, unsigned int n, T& result, unsigned int argc, Value const* argv)
{
    if (argc > n)
        argv[n].Convert2UInt32(result);
}

template void ReadArg<unsigned long>(VM&, unsigned int, unsigned long&, unsigned int, Value const*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142160e80

// @f4 0x142160eb0
namespace f4m_142160eb0 {
// src: PC_PDB_2019 0x142160eb0

namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult {
public:
    unsigned char Status;
};

class Value {
public:
    unsigned long Flags;
    unsigned long unk04;
    unsigned __int64 Bonus;
    unsigned __int64 valueLo;
    unsigned __int64 valueHi;

    CheckResult Convert2Number(double& result) const;
};

class VM {
public:
    unsigned char Initialized;
};

void ReadArg(VM& vm, unsigned int n, double& result, unsigned int argc, Value const* argv)
{
    if (argc > n)
    {
        argv[n].Convert2Number(result);
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142160eb0

// @f4 0x142160ee0
namespace f4m_142160ee0 {
// src: PC_PDB_2019 0x142160ee0
void FUN_1420c6890(void *object) throw();
extern char DAT_142ee1c10[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void ReadArg(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(DAT_142ee1c10), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_142160ee0

// @f4 0x142160fc0
namespace f4m_142160fc0 {
// src: PC_PDB_2019 0x142160fc0
void FUN_1420c6890(void *object) throw();
extern char DAT_142ec5628[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void FUN_142160fc0(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(DAT_142ec5628), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_142160fc0
