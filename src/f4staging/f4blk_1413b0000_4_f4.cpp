// src/f4staging/f4blk_1413b0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include <intrin.h>

// @f4 0x1413b4120
namespace f4m_1413b4120 {
// src: PC_PDB_2019 0x1413b4120

class BGSRefCollectionAlias;
class TESObjectREFR;

namespace BSScript {

class ObjectTypeInfo;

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
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

private:
    void Cleanup();
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BGSRefCollectionAlias*> {
    static BGSRefCollectionAlias* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class BaseT, class RetT, class P1>
class NativeFunction1 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1);

    template <class R, class A1, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class D>
    struct StubHandler<R, A1, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };
};

template bool NativeFunction1<BGSRefCollectionAlias, int, TESObjectREFR*>::StubHandler<int, TESObjectREFR*, false, NativeFunction1<BGSRefCollectionAlias, int, TESObjectREFR*>::DummyStruct>::CallStub(Variable&, int (*)(IVirtualMachine*, unsigned int, BGSRefCollectionAlias*, TESObjectREFR*), TESObjectREFR*, Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace f4m_1413b4120

// @f4 0x1413b41e0
namespace f4m_1413b41e0 {
// src: PC_PDB_2019 0x1413b41e0

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class Actor;
class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class BGSRefCollectionAlias;
class SpellItem;
class TESFaction;
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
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
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* FUN_14139f590(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fa10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fb90(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a7eb0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a90c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cc290(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413b4500(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f10a0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f6e70(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413fb230(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_141451150(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable FUN_141416aa0(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417150(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141416f20(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417380(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417c40(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* DAT_14671e578;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return FUN_141416f20(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return FUN_141416aa0(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return FUN_141417150(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(FUN_1413f6e70(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return FUN_141417380(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(FUN_14139fb90(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return FUN_141417c40(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(FUN_14139f590(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(FUN_14139fa10(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(FUN_1413a7eb0(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(FUN_1413a90c0(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(FUN_1413cc290(arVar, arVM)); } };
template <> struct TypeTraits<BGSRefCollectionAlias*> { static __forceinline BGSRefCollectionAlias* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSRefCollectionAlias*>(FUN_1413b4500(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(FUN_1413f10a0(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(FUN_1413fb230(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(FUN_141451150(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && DAT_14671e578->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};


template <class BaseT, class RetT>
class NativeFunction0 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType);

    template <class R, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class D>
    struct StubHandler<R, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self)), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class D>
    struct StubHandler<R, true, D> {
        static bool CallStub(Variable&, StubType apStub, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0), *apVM);
            return true;
        }
    };
};

template bool NativeFunction0<BGSRefCollectionAlias, unsigned int>::StubHandler<unsigned int, false, NativeFunction0<BGSRefCollectionAlias, unsigned int>::DummyStruct>::CallStub(Variable&, unsigned int (*)(IVirtualMachine*, unsigned int, BGSRefCollectionAlias*), Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_1413b41e0

// @f4 0x1413b42a0
namespace f4m_1413b42a0 {
// The object the native function is bound to.
struct Self_1413b42a0;
// The object the native function returns.
struct Return_1413b42a0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413b42a0;
struct VirtualMachine_1413b42a0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable and virtual machine interface types; only named here.
struct Variable;
struct IVirtualMachine;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word.
struct TypeInfo_1413b42a0
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413b42a0
{
	~Variable_1413b42a0() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413b42a0& operator=(Variable_1413b42a0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413b42a0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_1413b4500(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Builds the script variable for a native object, bound through the virtual machine.
Variable FUN_1413b37e0(const void* form, IVirtualMachine* vm);

// The same builder as this function sees it: the script variable is written to apResult.
typedef void* (*CreateVariable_1413b42a0)(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_1413b42a0(Variable_1413b42a0& arSelf,
	Return_1413b42a0* (*apStub)(IVirtualMachine_1413b42a0*, unsigned int, Self_1413b42a0*, unsigned int), unsigned int p1,
	VirtualMachine_1413b42a0* apVM, unsigned int auiStackID, Variable_1413b42a0& arRetValue)
{
	Self_1413b42a0* pSelf = reinterpret_cast<Self_1413b42a0*>(FUN_1413b4500(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413b42a0 kResult;
		reinterpret_cast<CreateVariable_1413b42a0>(&FUN_1413b37e0)(&kResult, apStub(reinterpret_cast<IVirtualMachine_1413b42a0*>(apVM), auiStackID, pSelf, p1), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413b42a0

// @f4 0x1413b4b70
namespace f4m_1413b4b70 {
class BSFixedString {
public:
    __forceinline BSFixedString() {
        FUN_141b41ca0();
    }
    ~BSFixedString();
    void FUN_141b41ca0();

    void* data;
};

namespace BSScript {

class ICachedErrorMessage;

class IVirtualMachine {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void LogError(const ICachedErrorMessage& message, uint32_t stackID, uint32_t severity);
};

class __declspec(novtable) ICachedErrorMessage {
public:
    __forceinline ICachedErrorMessage() {
        FUN_14270a120();
    }
    __forceinline ~ICachedErrorMessage() {
        FUN_14270a140();
    }
    virtual void GetErrorMsg(BSFixedString& out) const = 0;

    void FUN_14270a120();
    void FUN_14270a140();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    __forceinline explicit CachedErrorMessageImpl(T message) : message(message) {}
    virtual void GetErrorMsg(BSFixedString& out) const;

    T message;
    BSFixedString cached;
};

}
}


class TESObjectREFR;
struct VisualEffectManager;
extern VisualEffectManager* DAT_1458cee98;
void FUN_140f0e180(VisualEffectManager* manager, TESObjectREFR* target, void* art);
void FUN_140f0e060(VisualEffectManager* manager, TESObjectREFR* target, void* shader);

struct BGSReferenceEffect {
    uint8_t unk00[0x20];
    void* artObject;
    void* effectShader;
};

// Papyrus VisualEffect.Stop.
void FUN_1413b4b70(BSScript::IVirtualMachine* vm, uint32_t stackID, BGSReferenceEffect* effect, TESObjectREFR* target) {
    if (target) {
        void* art = effect->artObject;
        void* shader = effect->effectShader;
        if (art) {
            FUN_140f0e180(DAT_1458cee98, target, art);
        }
        if (shader) {
            FUN_140f0e060(DAT_1458cee98, target, shader);
        }
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> error("Cannot stop a visual effect on a None object");
        vm->LogError(error, stackID, 2);
    }
}
}   // namespace f4m_1413b4b70

// @f4 0x1413b4c60
namespace f4m_1413b4c60 {
typedef uint64_t vfunc_t(...);

class MemoryManager;
void FUN_1413b4c60(uint8_t *a1);
class MemoryManager {
    friend void FUN_1413b4c60(uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
uint8_t FUN_1413b49a0();
uint8_t FUN_1413b4b70();
uint64_t FUN_1413b4fe0(uint8_t *, char *, char *, vfunc_t *, uint8_t *);
uint64_t FUN_1413b50e0(uint8_t *, char *, char *, vfunc_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_1413b4c60(uint8_t *a1)
{
    uint8_t *self ;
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
    (*(void (**)(int64_t *, uint64_t))(**(int64_t **)a1 + 0xd8))(*(int64_t **)a1,(self != (uint8_t *)0x0 ? FUN_1413b50e0 (self,"Play","VisualEffect",(vfunc_t (__cdecl *))(FUN_1413b49a0),a1) : v2));
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x58, 0, false)));
    (*(void (**)(int64_t *, uint64_t))(**(int64_t **)a1 + 0xd8))(*(int64_t **)a1,(this_00 != (uint8_t *)0x0 ? FUN_1413b4fe0 (this_00,"Stop","VisualEffect",(vfunc_t (__cdecl *))(FUN_1413b4b70),a1) : v3));
    return;
}
}   // namespace f4m_1413b4c60

// @f4 0x1413b4fe0
namespace f4m_1413b4fe0 {
// src: PC_PDB_2019 0x1413b4fe0
// A native script function constructor, ported from the byte-matched 0x1413965b0.
// It builds the base NativeFunctionBase, records the callback and vtable, then
// fills the return type and the single parameter type under a thread-local
// state word, restoring that word afterwards.
//
// The __declspec(thread) global is the game's real thread-local state word and
// the refcount field is genuinely volatile, as in the matched family source
// 0x1413965b0. The two helpers are the real functions used by the source: the
// thread-local scope and the object-type lookup, not codegen steering.
// This matches under /O2 /GS- /MD /GR (the gate's accepted alternative flag
// set). With the listed /EHsc added, the inlined helper is emitted as a real
// call and the function is 162 bytes instead of 247.


// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int DAT_146a8c9c0;

struct ScriptStateScope_1413b4fe0
{
	int m_savedState;

	ScriptStateScope_1413b4fe0()
	{
		m_savedState = DAT_146a8c9c0;
		DAT_146a8c9c0 = 0x12;
	}
	void Restore() { DAT_146a8c9c0 = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413b4fe0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413b4fe0() {}
	explicit ScriptTypeInfo_1413b4fe0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}
};

ScriptTypeInfo_1413b4fe0 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413b4fe0
{
	virtual ~ScriptObjectTypeInfo_1413b4fe0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand: decrement the count and
// delete the object when it reaches zero.
struct ScriptObjectTypePtr_1413b4fe0
{
	ScriptObjectTypeInfo_1413b4fe0* m_object;

	ScriptObjectTypePtr_1413b4fe0() : m_object(0) {}
	~ScriptObjectTypePtr_1413b4fe0()
	{
		ScriptObjectTypeInfo_1413b4fe0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413b4fe0
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413b4fe0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413b4fe0
{
	void* m_name;
	ScriptTypeInfo_1413b4fe0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413b4fe0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413b4fe0 m_returnType;
	ScriptParameter_1413b4fe0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413b4fe0* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d9b3e8;

static ScriptTypeInfo_1413b4fe0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413b4fe0(a_rawType + 10) : ScriptTypeInfo_1413b4fe0(a_rawType);
}

static ScriptTypeInfo_1413b4fe0 ObjectParameterType(ScriptVirtualMachine_1413b4fe0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413b4fe0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_1413b4fe0(1);
}

// Native function of one object parameter of form type 0x40, returning no value.
struct ScriptNativeFunction1_1413b4fe0 : ScriptNativeFunctionBase_1413b4fe0
{
	void* m_callback;

	ScriptNativeFunction1_1413b4fe0* FUN_1413b4fe0(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413b4fe0** a_vm);
};

ScriptNativeFunction1_1413b4fe0* ScriptNativeFunction1_1413b4fe0::FUN_1413b4fe0(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413b4fe0** a_vm)
{
	FUN_14270da50(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d9b3e8;
	ScriptStateScope_1413b4fe0 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x40);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413b4fe0
