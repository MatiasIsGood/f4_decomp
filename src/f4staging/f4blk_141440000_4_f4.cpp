// src/f4staging/f4blk_141440000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141444030
namespace f4m_141444030 {
struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* p;
};

class TESObjectREFR { public: enum { kTypeID = 0x40 }; };

namespace BSScript {

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kNoneArray = 10,
        kObjectArray = 11,
        kVarArray = 17,
        kFirstComplexType = 0x12,
        kArrayOffset = kNoneArray
    };

    // Either a RawType or a pointer to the ObjectTypeInfo of a script type (low bit set for an array of it).
    union {
        uintptr_t uiRawType;
        RawType eRawType;
    };

    TypeInfo() : uiRawType(0) {}
    explicit TypeInfo(RawType eType)
    {
        uiRawType = 0;
        eRawType = eType;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);

    static bool IsSimpleArray(uint32_t uiType) { return uiType - kObjectArray <= kVarArray - kObjectArray; }
    bool IsComplex() const { return (uint32_t)uiRawType >= kFirstComplexType; }
    bool IsArray() const
    {
        const RawType eType = static_cast<RawType>(uiRawType);
        return (eType >= kObjectArray && eType <= kVarArray) || (IsComplex() && (uiRawType & 1));
    }

    void SetArray()
    {
        if (IsArray())
            return;
        if (IsComplex())
            uiRawType |= 1;
        else
            eRawType = static_cast<RawType>(IsSimpleArray((uint32_t)uiRawType) ? (uint32_t)uiRawType
                                                                                : (uint32_t)uiRawType + kArrayOffset);
    }
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

__forceinline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
class ArrayWrapper {
public:
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

// src: PC_PDB_2019 0x141444030
template <>
TypeInfo ArrayWrapper<TESObjectREFR*>::QTypeInfo(IVirtualMachine& arVM)
{
    const TypeInfo kElement = GetTypeIDFromFormTypeID(TESObjectREFR::kTypeID, &arVM);
    TypeInfo kType(kElement);
    kType.SetArray();
    return kType;
}

}  // namespace BSScript
}   // namespace f4m_141444030
