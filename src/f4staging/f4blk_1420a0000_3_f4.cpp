// src/f4staging/f4blk_1420a0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420a3840
namespace f4m_1420a3840 {
namespace Scaleform {

class StringDataPtr;

namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount;
    void ReleaseNode();
};

namespace AS3 {

struct TypeInfo {};
extern const TypeInfo DAT_142ebdb48;

class VMAppDomain;

class Class {
public:
    char pad00[0x20];
    unsigned int RefCount;

    void AddRef() {
        RefCount = (RefCount + 1) & 0x8FBFFFFFu;
    }
};

struct Value {
    struct VU {
        Class* VObj;
        void* VPad;
    };

    unsigned int Flags;
    unsigned int pad04;
    void* Bonus;
    VU value;

    void AssignUnsafe(Class* cls) {
        Flags = (Flags & ~0x1Fu) | 0xD;
        VU u;
        u.VObj = cls;
        value = u;
        cls->AddRef();
    }
};

class VM {
public:
    enum ErrorID {
        eClassNotFoundError = 0x429
    };

    class Error {
    public:
        int ID;
        int pad04;
        ASStringNode* Message;
        Error(ErrorID id, VM& vm);
        ~Error() {
            ASStringNode* p = Message;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };

    char pad00[0xA8];
    bool HandleException;

private:
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

public:
    Class* GetClass(const StringDataPtr& name, VMAppDomain& domain);
    bool FUN_1420a3840(const StringDataPtr& name, VMAppDomain& domain, Value& result);
};

bool VM::FUN_1420a3840(const StringDataPtr& name, VMAppDomain& domain, Value& result) {
    Class* cls = GetClass(name, domain);
    if (cls) {
        result.AssignUnsafe(cls);
        return true;
    }
    if (!HandleException) {
        ThrowErrorInternal(Error(eClassNotFoundError, *this), DAT_142ebdb48);
    }
    return false;
}

}
}
}
}   // namespace f4m_1420a3840

// @f4 0x1420a3c00
namespace f4m_1420a3c00 {
namespace Scaleform {

class RefCountNTSImpl {
public:
    char pad00[8];
    mutable unsigned int RefCount;
    void AddRef() const { ++RefCount; }
    void Release() const;
};

template<typename T>
struct Ptr {
    T* pObject;

    Ptr(T* p = 0) : pObject(p) {
        if (pObject) pObject->AddRef();
    }
    Ptr(const Ptr& src) {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr() {
        if (pObject) pObject->Release();
    }
    T* GetPtr() const { return pObject; }
};

struct InnerObj {
    char pad00[0x60];
    Ptr<RefCountNTSImpl> pParent;

    Ptr<RefCountNTSImpl> GetParent() const {
        return pParent;
    }
};

struct OuterObj {
    char pad00[0x60];
    InnerObj* pInner;
};

RefCountNTSImpl* FUN_1420a3c00(OuterObj* apThis) {
    return (apThis->pInner ? apThis->pInner->GetParent() : Ptr<RefCountNTSImpl>(0)).GetPtr();
}

}
}   // namespace f4m_1420a3c00

// @f4 0x1420a3f20
namespace f4m_1420a3f20 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VMFile;
class VMAbcFile;
class VM;
namespace Abc {
    class Multiname;
    class File;
    class TraitInfo {
    public:
        const Multiname& GetTypeName(const File& arFile) const;
        uint8_t Kind;
    };
}
namespace Instances { namespace fl { class Namespace; } }
namespace ClassTraits { class Traits { public: uint8_t unk[208]; }; }

class Multiname {
public:
    Multiname(VMFile& arFile, const Abc::Multiname& arName);
    ~Multiname();
    uint8_t unk[0x30];
};

template <class T> class SPtr {
public:
    T* pObject;
    SPtr& SetPtr(T* apObject);
};

class VMFile { public: uint8_t unk[0x98]; const Abc::File* pAbc; };
class VMAbcFile : public VMFile {};

class VM {
public:
    uint8_t unk000[0x1d0];
    const ClassTraits::Traits* TraitsClassClass;
    const ClassTraits::Traits* TraitsObject;
    const ClassTraits::Traits* TraitsNamespace;
    const ClassTraits::Traits* TraitsFunction;
    const ClassTraits::Traits* TraitsBoolean;
    const ClassTraits::Traits* TraitsNumber;
    const ClassTraits::Traits* TraitsInt;
    const ClassTraits::Traits* TraitsUint;
    const ClassTraits::Traits* TraitsString;
    const ClassTraits::Traits* Resolve2ClassTraits(VMFile& arFile, const Abc::Multiname& arName);
};

class SlotInfo {
public:
    long ReadOnly : 2;
    long DontEnum : 2;
    long DontDelete : 2;
    long Internal : 2;
    long CppBinding : 2;
    long BindType : 5;
    long ValueInd : 17;
    long Padding01;
    SPtr<const Instances::fl::Namespace> pNs;
    SPtr<const ClassTraits::Traits> CTraits;
    SPtr<VMAbcFile> File;
    const Abc::TraitInfo* TI;
    const ClassTraits::Traits* GetDataType(VM& vm) const;
};

// src: PC_PDB_2019 0x1420a3f20
const ClassTraits::Traits* SlotInfo::GetDataType(VM& vm) const
{
    SlotInfo* self = const_cast<SlotInfo*>(this);
    if (!CTraits.pObject) {
        VMAbcFile* pFile = File.pObject;
        if (pFile && TI) {
            unsigned int uiKind = TI->Kind & 0xf;
            if (uiKind == 0 || uiKind - 4 <= 2) {
                const Abc::Multiname& rName = TI->GetTypeName(*pFile->pAbc);
                Multiname as3_nm(*pFile, rName);
                self->CTraits.SetPtr(vm.Resolve2ClassTraits(*File.pObject, rName));
            } else {
                self->CTraits.SetPtr(vm.TraitsFunction);
            }
        } else {
            switch (BindType) {
            case 0: case 1: case 2: self->CTraits.SetPtr(vm.TraitsClassClass); break;
            case 3: case 4: self->CTraits.SetPtr(vm.TraitsObject); break;
            case 5: self->CTraits.SetPtr(vm.TraitsBoolean); break;
            case 6: self->CTraits.SetPtr(vm.TraitsInt); break;
            case 7: self->CTraits.SetPtr(vm.TraitsUint); break;
            case 8: self->CTraits.SetPtr(vm.TraitsNumber); break;
            case 9: case 10: self->CTraits.SetPtr(vm.TraitsString); break;
            case 11: case 12: case 13: case 14: self->CTraits.SetPtr(vm.TraitsFunction); break;
            default: break;
            }
        }
    }
    return CTraits.pObject;
}

}}}
}   // namespace f4m_1420a3f20
