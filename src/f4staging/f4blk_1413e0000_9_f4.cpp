// src/f4staging/f4blk_1413e0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x1413e9230
namespace f4m_1413e9230 {
typedef uint64_t vfunc_t(...);

class MemoryManager;
void FUN_1413e9230(uint8_t *a1);
class MemoryManager {
    friend void FUN_1413e9230(uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
uint8_t FUN_1413e9000();
uint8_t FUN_1413e9170();
uint64_t FUN_1413e95b0(uint8_t *, char *, char *, vfunc_t *, uint8_t *);
uint64_t FUN_1413e96b0(uint8_t *, char *, char *, vfunc_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_1413e9230(uint8_t *a1)
{
    uint8_t *self;
    uint64_t v2;
    uint8_t *this_00;
    uint64_t v3;
    bool v5;

    v5 = DAT_1438cce00 != 2;
    MemoryContextScope ctx0(0x17);
    if (v5) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    self = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x58, 0, false)));
    v3 = 0;
    v2 = v3;
    (*(void (**)(int64_t *, uint64_t))(**(int64_t **)a1 + 0xd8))(*(int64_t **)a1,(self != (uint8_t *)0x0 ? FUN_1413e96b0 (self,"Play","EffectShader",(vfunc_t (__cdecl *))(FUN_1413e9000),a1) : v2));
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x58, 0, false)));
    (*(void (**)(int64_t *, uint64_t))(**(int64_t **)a1 + 0xd8))(*(int64_t **)a1,(this_00 != (uint8_t *)0x0 ? FUN_1413e95b0 (this_00,"Stop","EffectShader",(vfunc_t (__cdecl *))(FUN_1413e9170),a1) : v3));
    return;
}
}   // namespace f4m_1413e9230

// @f4 0x1413e95b0
namespace f4m_1413e95b0 {
// src: PC_PDB_2019 0x1413e95b0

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

template <class BaseT, class RetT, class Arg0>
class NativeFunction1 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0);

    NativeFunction1(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 1)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
    }

    virtual ~NativeFunction1();

protected:
    StubType pStub;
};

template NativeFunction1<TESEffectShader, void, TESObjectREFR*>::NativeFunction1(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, TESEffectShader*, TESObjectREFR*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1413e95b0

// @f4 0x1413e96b0
namespace f4m_1413e96b0 {
// src: PC_PDB_2019 0x1413e96b0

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

template NativeFunction2<TESEffectShader, void, TESObjectREFR*, float>::NativeFunction2(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, TESEffectShader*, TESObjectREFR*, float),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1413e96b0
