// src/f4staging/f4blk_141420000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x141427080
namespace f4m_141427080 {
// src: PC_PDB_2019 0x141427080

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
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

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = ctx;
    }
    ~BSAutoMemContext()
    {
        DAT_146a8c9c0 = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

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
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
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

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<TESObjectREFR, void, const ActorValueInfo*, float>::NativeFunction2(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, TESObjectREFR*, const ActorValueInfo*, float),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_141427080

// @f4 0x1414271a0
namespace f4m_1414271a0 {
// src: PC_PDB_2019 0x1414271a0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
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

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = ctx;
    }
    ~BSAutoMemContext()
    {
        DAT_146a8c9c0 = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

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
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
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

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<TESObjectREFR, void, const TESForm*, unsigned int>::NativeFunction2(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, TESObjectREFR*, const TESForm*, unsigned int),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1414271a0

// @f4 0x1414274f0
namespace f4m_1414274f0 {
// src: PC_PDB_2019 0x1414274f0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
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

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = ctx;
    }
    ~BSAutoMemContext()
    {
        DAT_146a8c9c0 = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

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
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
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

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<TESObjectREFR, bool, TESObjectREFR*, bool>::NativeFunction2(
    const char*,
    const char*,
    bool (*)(IVirtualMachine*, uint32_t, TESObjectREFR*, TESObjectREFR*, bool),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1414274f0

// @f4 0x141427610
namespace f4m_141427610 {
// src: PC_PDB_2019 0x141427610

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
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

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = ctx;
    }
    ~BSAutoMemContext()
    {
        DAT_146a8c9c0 = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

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
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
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

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<TESObjectREFR, bool, TESForm*, unsigned int>::NativeFunction2(
    const char*,
    const char*,
    bool (*)(IVirtualMachine*, uint32_t, TESObjectREFR*, TESForm*, unsigned int),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_141427610

// @f4 0x141427730
namespace f4m_141427730 {
// src: PC_PDB_2019 0x141427730

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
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

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = ctx;
    }
    ~BSAutoMemContext()
    {
        DAT_146a8c9c0 = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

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
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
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

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<TESObjectREFR, bool, TESForm*, BGSMod::Attachment::Mod*>::NativeFunction2(
    const char*,
    const char*,
    bool (*)(IVirtualMachine*, uint32_t, TESObjectREFR*, TESForm*, BGSMod::Attachment::Mod*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_141427730

// @f4 0x1414278c0
namespace f4m_1414278c0 {
// src: PC_PDB_2019 0x1414278c0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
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

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = ctx;
    }
    ~BSAutoMemContext()
    {
        DAT_146a8c9c0 = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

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
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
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

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1, class Arg2>
class NativeFunction3 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1, Arg2);

    NativeFunction3(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 3)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
        kDescTable.pEntries[2].second = GetRawType<Arg2>::Get(apVM);
    }

    virtual ~NativeFunction3();

protected:
    StubType pStub;
};

template NativeFunction3<GameScript::RefrOrInventoryObj, Actor*, TESNPC*, unsigned int, BGSEncounterZone*>::NativeFunction3(
    const char*,
    const char*,
    Actor* (*)(IVirtualMachine*, uint32_t, GameScript::RefrOrInventoryObj*, TESNPC*, unsigned int, BGSEncounterZone*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1414278c0

// @f4 0x141427b50
namespace f4m_141427b50 {
// src: PC_PDB_2019 0x141427b50

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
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

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = ctx;
    }
    ~BSAutoMemContext()
    {
        DAT_146a8c9c0 = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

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
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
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

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1, class Arg2>
class NativeFunction3 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1, Arg2);

    NativeFunction3(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 3)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
        kDescTable.pEntries[2].second = GetRawType<Arg2>::Get(apVM);
    }

    virtual ~NativeFunction3();

protected:
    StubType pStub;
};

template NativeFunction3<GameScript::RefrOrInventoryObj, bool, TESObjectREFR*, const BSFixedString&, const BSFixedString&>::NativeFunction3(
    const char*,
    const char*,
    bool (*)(IVirtualMachine*, uint32_t, GameScript::RefrOrInventoryObj*, TESObjectREFR*, const BSFixedString&, const BSFixedString&),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_141427b50

// @f4 0x141427d70
namespace f4m_141427d70 {
// src: PC_PDB_2019 0x141427d70

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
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

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = ctx;
    }
    ~BSAutoMemContext()
    {
        DAT_146a8c9c0 = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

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
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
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

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1, class Arg2>
class NativeFunction3 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1, Arg2);

    NativeFunction3(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 3)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        (&kRetType)[0] = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
        kDescTable.pEntries[2].second = GetRawType<Arg2>::Get(apVM);
    }

    virtual ~NativeFunction3();

protected:
    StubType pStub;
};

template NativeFunction3<TESObjectREFR, bool, const BSFixedString&, TESObjectREFR*, const BSFixedString&>::NativeFunction3(
    const char*,
    const char*,
    bool (*)(IVirtualMachine*, uint32_t, TESObjectREFR*, const BSFixedString&, TESObjectREFR*, const BSFixedString&),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_141427d70

// @f4 0x141427f90
namespace f4m_141427f90 {
// src: PC_PDB_2019 0x141427f90

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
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

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = ctx;
    }
    ~BSAutoMemContext()
    {
        DAT_146a8c9c0 = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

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
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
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

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1, class Arg2>
class NativeFunction3 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1, Arg2);

    NativeFunction3(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 3)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
        kDescTable.pEntries[2].second = GetRawType<Arg2>::Get(apVM);
    }

    virtual ~NativeFunction3();

protected:
    StubType pStub;
};

template NativeFunction3<TESObjectREFR, bool, TESObjectREFR*, const BSFixedString&, const BSFixedString&>::NativeFunction3(
    const char*,
    const char*,
    bool (*)(IVirtualMachine*, uint32_t, TESObjectREFR*, TESObjectREFR*, const BSFixedString&, const BSFixedString&),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_141427f90
