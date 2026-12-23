// src/f4staging/f4blk_141440000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141446900
namespace f4m_141446900 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

class ErrorLogger
{
public:
    enum Severity
    {
        kInfo,
        kWarning,
        kError,
        kFatal
    };
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);

    template <class T> void PostErrorToLogger(const T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;
};
} // namespace BSScript

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (NiPointer)
template <class T> class NiPointer
{
public:
    ~NiPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
            delete pOld;
    }

    T* pObject;
};

class TESObjectWEAP : public TESForm
{
};

class TESAmmo : public TESForm
{
};

// src: PC_PDB_2019 (BGSObjectInstance)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    NiPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 (BGSObjectInstanceT)
template <class T> class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData = 0) : BGSObjectInstance(apObject, apInstanceData) {}
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
private:
    unsigned int iIndex;
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const;
};

// src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface
{
public:
    void QueueWeaponFire(TESObjectWEAP* apWeapon, TESObjectREFR* apSource, BGSEquipIndex aEquipIndex, TESAmmo* apAmmo);
};

bool FUN_1403f4d40(TESObjectREFR* apRef);

extern TaskQueueInterface* DAT_145ac64f0;
extern const BGSEquipIndex DAT_1458e2998;

namespace GameScript
{
// src: PC_PDB_2019 0x141446900
void mem_Weapon_Fire(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectWEAP* apSelf, TESObjectREFR* arg1, TESAmmo* arg2)
{
    if (arg1)
    {
        if (FUN_1403f4d40(arg1))
        {
            Actor* pActor = arg1->cFormType == 0x41 ? static_cast<Actor*>(arg1) : 0;
            DAT_145ac64f0->QueueWeaponFire(apSelf, arg1, (apSelf && pActor) ? pActor->GetWeaponEquipIndex(apSelf) : DAT_1458e2998, arg2);
        }
        else
        {
            apVM->PostErrorToLogger("Cannot fire a weapon in an unloaded cell", auiStackID, BSScript::ErrorLogger::kError);
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot fire a weapon from a None source"), auiStackID, BSScript::ErrorLogger::kError);
    }
}
} // namespace GameScript
}   // namespace f4m_141446900

// @f4 0x141446aa0
namespace f4m_141446aa0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;

struct MemoryContextScope {
    unsigned int uiPrev;
    MemoryContextScope(unsigned int auiContext) {
        uiPrev = DAT_146a8c9c0;
        DAT_146a8c9c0 = auiContext;
    }
    ~MemoryContextScope() {
        DAT_146a8c9c0 = uiPrev;
    }
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apPtr) {
        if (apPtr) {
            apPtr->IncRef();
        }
    }
    static void Release(T* apPtr) {
        if (apPtr && apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCount<T>::Release(pPtr); }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class TESObjectWEAP;
class TESObjectREFR;
class TESAmmo;

namespace BSScript {
    class ObjectTypeInfo {
    public:
        virtual ~ObjectTypeInfo();
        void IncRef() { _InterlockedIncrement(&iRefCount); }
        long DecRef() { return _InterlockedDecrement(&iRefCount); }
        volatile long iRefCount; // 0x08
    };

    class TypeInfo {
    public:
        TypeInfo() : uiRawType(0) {}
        explicit TypeInfo(uint32_t auiType) : uiRawType(0) { eType = auiType; }
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arType, bool abIsArray);

        union {
            uint64_t uiRawType;
            uint32_t eType;
        };
    };

    class IFunction;

    class IVirtualMachine {
    public:
        virtual ~IVirtualMachine();
        virtual void VFunc01();
        virtual void VFunc02();
        virtual void VFunc03();
        virtual void VFunc04();
        virtual void VFunc05();
        virtual void VFunc06();
        virtual void VFunc07();
        virtual void VFunc08();
        virtual bool GetObjectTypeInfoByFormType(uint32_t auiFormType, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arOut) const;
        virtual void VFunc0A();
        virtual void VFunc0B();
        virtual void VFunc0C();
        virtual void VFunc0D();
        virtual void VFunc0E();
        virtual void VFunc0F();
        virtual void VFunc10();
        virtual void VFunc11();
        virtual void VFunc12();
        virtual void VFunc13();
        virtual void VFunc14();
        virtual void VFunc15();
        virtual void VFunc16();
        virtual void VFunc17();
        virtual void VFunc18();
        virtual void VFunc19();
        virtual void VFunc1A();
        virtual void BindNativeMethod(IFunction* apFunc);
    };

    namespace NF_util {
        class NativeFunctionBase {
        protected:
            NativeFunctionBase(const char* apFuncName, const char* apClassName, bool abIsStatic, uint32_t auiNumParams);
        public:
            virtual ~NativeFunctionBase();
            uint8_t pad08[0x28 - 0x08];
            TypeInfo kReturnType; // 0x28
            uint8_t pad30[0x50 - 0x30];
        };
    }

    template <class TClass, class TRet>
    class NativeFunction0 : public NF_util::NativeFunctionBase {
    public:
        typedef TRet (*FuncPtr)(IVirtualMachine*, uint32_t, TClass*);

        static void* operator new(size_t auiSize) {
            return MemoryManager::Instance().Allocate(auiSize, 0, false);
        }

        NativeFunction0(const char* apFuncName, const char* apClassName, FuncPtr apFunc,
                        const BSTSmartPointer<IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& arVM);

        FuncPtr pFunc; // 0x50
    };

    template <class TClass, class TRet, class TArg1, class TArg2>
    class NativeFunction2 : public NF_util::NativeFunctionBase {
    public:
        typedef TRet (*FuncPtr)(IVirtualMachine*, uint32_t, TClass*, TArg1, TArg2);

        static void* operator new(size_t auiSize) {
            return MemoryManager::Instance().Allocate(auiSize, 0, false);
        }

        NativeFunction2(const char* apFuncName, const char* apClassName, FuncPtr apFunc,
                        const BSTSmartPointer<IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& arVM);

        FuncPtr pFunc; // 0x50
    };

    inline TypeInfo GetAmmoTypeInfo(IVirtualMachine* apVM) {
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spType;
        return apVM->GetObjectTypeInfoByFormType(0x2c, spType)
            ? TypeInfo(spType, false)
            : TypeInfo(1);
    }

    template <>
    __forceinline NativeFunction0<TESObjectWEAP, TESAmmo*>::NativeFunction0(
        const char* apFuncName, const char* apClassName, FuncPtr apFunc,
        const BSTSmartPointer<IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& arVM)
        : NF_util::NativeFunctionBase(apFuncName, apClassName, false, 0)
        , pFunc(apFunc)
    {
        MemoryContextScope kScope(0x12);
        kReturnType = GetAmmoTypeInfo(arVM.pPtr);
    }
}

extern TESAmmo* DAT_141446a70(BSScript::IVirtualMachine*, uint32_t, TESObjectWEAP*);

namespace GameScript {
    // src: PC_PDB_2019 0x141446900
    void mem_Weapon_Fire(BSScript::IVirtualMachine* apVM, uint32_t auiStackID, TESObjectWEAP* apWeapon, TESObjectREFR* apSource, TESAmmo* apAmmo);
    void BindTESObjectWEAPToScript(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& arVM);
}

// src: PC_PDB_2019 0x141446aa0
void GameScript::BindTESObjectWEAPToScript(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& arVM) {
    MemoryContextScope kScope(0x17);
    arVM->BindNativeMethod(
        reinterpret_cast<BSScript::IFunction*>(
            new BSScript::NativeFunction2<TESObjectWEAP, void, TESObjectREFR*, TESAmmo*>(
                "Fire", "Weapon", &mem_Weapon_Fire, arVM)));
    arVM->BindNativeMethod(
        reinterpret_cast<BSScript::IFunction*>(
            new BSScript::NativeFunction0<TESObjectWEAP, TESAmmo*>(
                "GetAmmo", "Weapon", &DAT_141446a70, arVM)));
}
}   // namespace f4m_141446aa0
