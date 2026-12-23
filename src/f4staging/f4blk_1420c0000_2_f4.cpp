// src/f4staging/f4blk_1420c0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420c2970
namespace f4m_1420c2970 {
class Allocator_1420c2970
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_1420c2970* DAT_146577eb0;

namespace Scaleform { namespace GFx {

class Value;

namespace AS3 {

struct WeakProxy { int RefCount; };

class Value;
void FUN_1420c6890(Value* v) throw();

class Value
{
public:
    Value() : Flags(0) { pWeak = 0; }
    ~Value() throw()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    int GetKind() const { return Flags & 0x1f; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    void ReleaseWeakRef() throw()
    {
        WeakProxy* pProxy = (WeakProxy*)pWeak;
        if (--pProxy->RefCount == 0)
            DAT_146577eb0->Free(pProxy);
        pWeak = 0;
        pObject = 0;
        extra = 0;
        Flags &= 0xfffffde0;
    }

    unsigned long Flags;
    void* pWeak;
    void* pObject;
    void* extra;
};

class MovieRoot
{
public:
    void GFxValue2ASValue(const GFx::Value& gfxValue, Value* pasValue);
};

namespace Impl {
class SparseArray
{
public:
    void PushBack(const Value& value);
};
}

}

class Value
{
public:
    class ObjectInterface
    {
    public:
        bool PushBack(void* pdata, const Value& value);

        char pad00[8];
        struct MovieImpl* pMovieRoot;       // 0x08
    };
};

struct SparseHolder_1420c2970
{
    char pad00[0x40];
    AS3::Impl::SparseArray array;           // 0x40
};

struct MovieImpl
{
    char pad00[0x18];
    AS3::MovieRoot* pAS3Root;               // 0x18
};

// src: PC_PDB_2019 0x1420c2970
bool Value::ObjectInterface::PushBack(void* pdata, const Value& value)
{
    AS3::MovieRoot* pRoot = ((MovieImpl*)pMovieRoot)->pAS3Root;
    AS3::Value asval;
    pRoot->GFxValue2ASValue(value, &asval);
    ((SparseHolder_1420c2970*)pdata)->array.PushBack(asval);
    return true;
}

} }
}   // namespace f4m_1420c2970
