// src/f4staging/f4blk_1420b0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420b3070
namespace f4m_1420b3070 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void Free(void* ptr) throw();
};

extern MemoryHeap* DAT_146577eb0;

class StringDataPtr {
public:
    const char* pStr;
    unsigned __int64 Size;

    StringDataPtr(const char* p, unsigned __int64 sz) throw() : pStr(p), Size(sz) {}
};

namespace GFx {
namespace AS3 {

class VMAppDomain;

template<int Stat>
class RefCountBaseGC {
    void ReleaseInternal() const throw();
public:
    char pad00[0x20];
    mutable unsigned int RefCount;

    void Release() const {
        unsigned int rc = RefCount;
        if (rc & 0x3FFFFFu) {
            RefCount = rc - 1;
            ReleaseInternal();
        }
    }
};

template<class T>
class SPtr {
public:
    T* pObject;

    ~SPtr() {
        if (pObject) {
            if ((unsigned __int64)pObject & 1) {
                pObject = (T*)((unsigned __int64)pObject - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct WeakProxy {
    unsigned int UseCount;
    void Release() {
        if (--UseCount == 0) {
            DAT_146577eb0->Free(this);
        }
    }
};

class Value {
    void ReleaseInternal() throw();
public:
    union {
        unsigned int Flags;
        struct {
            unsigned int Kind : 5;
            unsigned int Pad5 : 4;
            unsigned int WeakRef : 1;
        } Bits;
    };
    unsigned int pad04;
    WeakProxy* VWeak;
    void* VObj1;
    void* VObj2;

    ~Value() {
        if (static_cast<int>(Flags & 0x1F) > 9) {
            if ((static_cast<unsigned char>(Flags >> 9) & 1) != 0) {
                VWeak->Release();
                VWeak = 0;
                VObj1 = 0;
                VObj2 = 0;
                Bits.Kind = 0;
                Bits.WeakRef = 0;
            } else {
                ReleaseInternal();
            }
        }
    }
};

class VM;

class Multiname {
public:
    unsigned int Kind;                  // +0x00
    unsigned int pad04;
    SPtr<RefCountBaseGC<328> > Obj;     // +0x08
    Value Name;                         // +0x10

    Multiname(const VM& vm, const StringDataPtr& qname) throw();
};

namespace ClassTraits {
class Traits {
public:
    bool IsOfType(const Traits& other) const throw();
};
}

class VM {
public:
    char pad00[0x1a0];
    VMAppDomain* pAppDomain;

    const ClassTraits::Traits* Resolve2ClassTraits(const Multiname& mn, VMAppDomain& appDomain) throw();
};

struct Class_1420b3070 {
    char pad00[0x28];
    const ClassTraits::Traits* pClassTraits; // +0x28
};

struct Traits_1420b3070 {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48();
    virtual void v50() throw();
    char pad08[0x80];
    Class_1420b3070* pClass; // +0x88
};

struct Object_1420b3070 {
    char pad00[0x28];
    Traits_1420b3070* pTraits; // +0x28
};

struct Inner2_1420b3070 {
    char pad00[0x48];
    VM* pVM; // +0x48
};

struct Inner1_1420b3070 {
    char pad00[0x18];
    Inner2_1420b3070* p18; // +0x18
};

struct Holder_1420b3070 {
    char pad00[0x08];
    Inner1_1420b3070* p08; // +0x08

    bool IsByteArray_1420b3070(Object_1420b3070* obj);
};

bool Holder_1420b3070::IsByteArray_1420b3070(Object_1420b3070* obj) {
    VM* vm = p08->p18->pVM;
    Multiname mn(*vm, StringDataPtr("flash.utils.ByteArray", 21));
    const ClassTraits::Traits* ct = vm->Resolve2ClassTraits(mn, *vm->pAppDomain);
    if (ct) {
        Traits_1420b3070* tr = obj->pTraits;
        if (!tr->pClass) {
            tr->v50();
        }
        if (tr->pClass->pClassTraits->IsOfType(*ct)) {
            return true;
        }
    }
    return false;
}

}
}
}
}   // namespace f4m_1420b3070
