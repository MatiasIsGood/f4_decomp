// src/f4staging/f4blk_142160000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142163e20
namespace f4m_142163e20 {
// src: PC_PDB_2019 0x142163e20
namespace Scaleform { namespace GFx {

class ASStringManager;

struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    char pad10[8];
    unsigned int RefCount;
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASStringManager
{
public:
    char pad[0x68];
    ASStringNode NullStringNode; // +0x68 (builtin)
};

class ASString
{
public:
    ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& s) : pNode(s.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    void operator=(const ASString& s)
    {
        ASStringNode* p = s.pNode;
        p->AddRef();
        pNode->Release();
        pNode = p;
    }
    void AssignNode(ASStringNode* p)
    {
        p->AddRef();
        pNode->Release();
        pNode = p;
    }
    ASStringManager* GetManager() const { return pNode->pManager; }
    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    bool Result;
};

class VM;

class Value
{
public:
    unsigned int Flags;
    void* Bonus;
    void* pValue;
    void* pad18;
    unsigned int GetKind() const { return Flags & 0x1f; }
    bool IsNull() const
    {
        unsigned int k = GetKind();
        return ((k - 12) <= 3 || k == 10) && pValue == 0;
    }
    CheckResult Convert2String(ASString& result) const;
};

template <typename R> class UnboxArgV0
{
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result) {}
    VM& vm;
    Value& result;
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, A0 def0);
    ASString a0;
};

template <>
UnboxArgV1<const Value, const ASString&>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const ASString& def0)
    : UnboxArgV0<const Value>(vm, result), a0(def0)
{
    if (argc > 0)
    {
        if (argv[0].IsNull())
            a0.AssignNode(&a0.GetManager()->NullStringNode);
        else
            argv[0].Convert2String(a0);
    }
}

} } }
}   // namespace f4m_142163e20
