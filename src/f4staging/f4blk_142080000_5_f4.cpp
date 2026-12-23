// src/f4staging/f4blk_142080000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420851c0
namespace f4m_1420851c0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
        {
            ReleaseNode();
        }
    }
};

struct ASString
{
    ASStringNode* pNode;

    ~ASString()
    {
        pNode->Release();
    }
};

namespace AS3 {

class Value;
struct TypeInfo;

namespace Abc {

class Multiname
{
public:
    uint64_t pad00[2];
};

struct MethodInfo
{
    uint32_t pad00;
    int32_t ReturnTypeInd;
};

struct MethodBodyInfo
{
    uint8_t pad00[0x18];
    int32_t MethodInfoInd;
};

struct File
{
    uint8_t pad00[0xB0];
    Multiname* Multinames;
    uint8_t padB8[0x28];
    MethodInfo** Methods;
    uint8_t padE8[0x70];
    MethodBodyInfo** MethodBodies;
};

}

class VMFile
{
public:
    uint8_t pad00[0x98];
    Abc::File* pFile;
};

namespace ClassTraits {

class Traits
{
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual bool Coerce(const Value& value, Value& result) const;
};

}

struct CallFrame
{
    uint8_t pad00[0x28];
    VMFile* pFile;
    int32_t MethodBodyInd;
    uint8_t pad34[0x54];
};

class VM
{
public:
    enum ErrorID
    {
        eVerifyError = 0x3F6,
        eTypeCoercionFailed = 0x40A
    };

    class Error
    {
    public:
        int32_t ID;
        uint32_t pad04;
        ASString Message;

        Error(ErrorID id, VM& vm);
    };

private:
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

public:
    uint8_t pad00[0xF0];
    size_t CallStackSize;
    uint8_t padF8[0x10];
    CallFrame** CallStackPages;

    const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);
    void Coerce2ReturnType(const Value& value, Value& result);
};

}
}
}

extern Scaleform::GFx::AS3::TypeInfo DAT_142ebdf70;

// src: PC_PDB_2019 0x1420851c0
void Scaleform::GFx::AS3::VM::Coerce2ReturnType(
    const Scaleform::GFx::AS3::Value& value,
    Scaleform::GFx::AS3::Value& result)
{
    size_t idx = CallStackSize - 1;
    const CallFrame& cf = CallStackPages[idx >> 6][idx & 0x3F];
    VMFile* pFile = cf.pFile;
    const Abc::File* pAbc = pFile->pFile;
    const Abc::MethodBodyInfo* mbi = pAbc->MethodBodies[cf.MethodBodyInd];
    const Abc::MethodInfo* mi = pAbc->Methods[mbi->MethodInfoInd];
    const Abc::Multiname& mn = pAbc->Multinames[mi->ReturnTypeInd];

    const ClassTraits::Traits* tr = Resolve2ClassTraits(*pFile, mn);
    if (tr)
    {
        if (!tr->Coerce(value, result))
        {
            ThrowErrorInternal(Error(eTypeCoercionFailed, *this), DAT_142ebdf70);
        }
    }
    else
    {
        ThrowErrorInternal(Error(eVerifyError, *this), DAT_142ebdf70);
    }
}
}   // namespace f4m_1420851c0
