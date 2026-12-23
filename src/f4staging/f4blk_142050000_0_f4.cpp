// src/f4staging/f4blk_142050000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142050400
namespace f4m_142050400 {
// src: PC_PDB_2019 0x142050400
// Scaleform AS3 thunk for Class method 1360 (a no-argument method returning a String): the unboxed result starts as
// the empty string; the method is called through the thunk's member-function pointer and, unless the VM is
// handling an exception, the string is boxed into the result value (the null string becomes a null object).

namespace Scaleform
{
namespace GFx
{
class ASStringManager;

class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    ASStringManager* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASStringManager
{
public:
    uint8_t unk00[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* GetNode() const { return pNode; }
    ASStringManager* GetManager() const { return pNode->pManager; }

    ASStringNode* pNode;
};

namespace AS3
{
class Object;
class __multiple_inheritance Class;

class StringManager
{
public:
    ASString CreateEmptyString() const { return ASString(&pStringManager->EmptyStringNode); }

    uint8_t unk00[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return HandleException; }
    StringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    StringManager* pStringManager;
    uint8_t unk18[0xa8 - 0x18];
    bool HandleException;
};

class Value
{
public:
    enum KindType
    {
        kString = 10,
        kObject = 12
    };

    union V1U
    {
        Object* VObj;
        ASStringNode* VStr;
    };

    struct VU
    {
        VU() {}
        explicit VU(Object* v) { V1.VObj = v; }
        explicit VU(ASStringNode* v) { V1.VStr = v; }

        V1U V1;
        void* V2;
    };

    void SetKind(KindType k) { Flags = (Flags & ~0x1f) | k; }
    Object* GetObject() const { return value.V1.VObj; }
    void AssignUnsafe(const ASString& v)
    {
        if (v.GetNode() == &v.GetManager()->NullStringNode)
        {
            value = VU(static_cast<Object*>(0));
            SetKind(kObject);
        }
        else
        {
            SetKind(kString);
            value = VU(v.GetNode());
            value.V1.VStr->AddRef();
        }
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;
};

inline void BoxArgV(Value& arResult, const ASString& arValue)
{
    arResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

struct ThunkInfo;

typedef void (Class::*ClassMethod142050400)(ASString& result);
extern ClassMethod142050400 DAT_146577cf8;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc0<Class, 1360, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                             unsigned int argc, const Value* argv)
{
    Class* obj = reinterpret_cast<Class*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*DAT_146577cf8)(args.r);
}
}
}
}
}   // namespace f4m_142050400
