// src/f4staging/f4blk_1420c0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420cfb60
namespace f4m_1420cfb60 {
namespace Scaleform {
struct MemoryHeap {
    virtual void pad00() = 0;
    virtual void pad08() = 0;
    virtual void pad10() = 0;
    virtual void pad18() = 0;
    virtual void pad20() = 0;
    virtual void pad28() = 0;
    virtual void pad30() = 0;
    virtual void pad38() = 0;
    virtual void pad40() = 0;
    virtual void pad48() = 0;
    virtual void pad50() = 0;
    virtual void pad58() = 0;
    virtual void Free(void* ptr) = 0;
};
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace GFx {

class Value;

namespace AS3 {

struct WeakProxy {
    unsigned int UseCount;
    void Release() {
        if (--UseCount == 0) {
            DAT_146577eb0->Free(this);
        }
    }
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kNamespace = 10
    };

    unsigned int Flags;
    unsigned int pad04;
    WeakProxy* VWeak;
    void* VObj1;
    void* VObj2;

private:
    void ReleaseInternal();

public:
    Value() : Flags(0), VWeak(0) {}

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    ~Value() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                VWeak->Release();
            } else {
                ReleaseInternal();
            }
        }
    }
};

namespace Impl {
class SparseArray {
public:
    void Set(unsigned __int64 ind, const AS3::Value& v);
};
}

class MovieRoot {
public:
    void GFxValue2ASValue(const GFx::Value& val, AS3::Value* presult);
};

struct MovieImplHolder {
    char pad00[0x18];
    MovieRoot* pMovieRoot;
};

struct ObjectInterface {
    char pad00[8];
    MovieImplHolder* pHolder;
};

struct ArrayObj {
    char pad00[0x40];
    Impl::SparseArray SA;
};

bool FUN_1420cfb60(ObjectInterface* apThis, ArrayObj* pdata, unsigned int idx, const GFx::Value& value) {
    MovieRoot* root = apThis->pHolder->pMovieRoot;
    AS3::Value asVal;
    root->GFxValue2ASValue(value, &asVal);
    pdata->SA.Set(idx, asVal);
    return true;
}

}
}
}
}   // namespace f4m_1420cfb60
