// src/f4staging/f4blk_141370000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141375ad0
#pragma push_macro("BS_NOVTABLE")
namespace f4m_141375ad0 {
#define BS_NOVTABLE __declspec(novtable)

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* QString() const;

    void* pData;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject)
    {
        apObject->IncRef();
    }

    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    T* operator->() const { return pObject; }

    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (arRhs.pObject)
            RefManager::Acquire(arRhs.pObject);
    }

    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }

    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }

    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;
};

namespace BSScript
{
    class Object;
    class Variable;

    class BS_NOVTABLE IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();

        static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0
        };

        TypeInfo() : uiData(0) { SetRawType(kNone); }
        void SetRawType(RawType aeType) { *reinterpret_cast<uint32_t*>(&uiData) = aeType; }

        uint64_t uiData;
    };

    class Variable
    {
    public:
        Variable() : uiValue(0) {}

        TypeInfo kType;
        uint64_t uiValue;
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual bool SetPropertyValue(const BSTSmartPointer<Object>& arspObject, const char* apPropName, const Variable& arValue, const BSTSmartPointer<IStackCallbackFunctor>& arCallback);
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void Unk2B();
        virtual void Unk2C();
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk3A();
        virtual void Unk3B();
        virtual void PostError(const ICachedErrorMessage& arMessage, uint32_t auiStackID, ErrorLogger::Severity aeSeverity);
    };
}

extern const void* const DAT_142d93440[];

struct SetPropertyErrorLambda
{
    SetPropertyErrorLambda(const BSTSmartPointer<BSScript::Object>& arspObject, const BSFixedString& arPropName)
        : rspObject(arspObject), rPropName(arPropName)
    {
    }

    const BSTSmartPointer<BSScript::Object>& rspObject;
    const BSFixedString& rPropName;
};

namespace BSScript
{
    namespace Internal
    {
        class BS_NOVTABLE CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *reinterpret_cast<const void* const**>(this) = apVftable; }
        };

        class BS_NOVTABLE SetPropertyErrorMessage : public CachedErrorMessageBase
        {
        public:
            explicit SetPropertyErrorMessage(const SetPropertyErrorLambda& arFunctor)
                : CachedErrorMessageBase(DAT_142d93440), rFunctor(arFunctor)
            {
            }

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const SetPropertyErrorLambda& rFunctor;
            BSFixedString sMessage;
        };
    }
}

struct SpinLockInit : public BSSpinLock
{
    SpinLockInit()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

namespace
{
    class BaseCallbackAdapter : public BSScript::IStackCallbackFunctor
    {
    public:
        BaseCallbackAdapter() : uiState(0) {}
        virtual ~BaseCallbackAdapter();

        SpinLockInit kLock;
        uint32_t uiState;
        BSScript::Variable kResult;
    };

    class LatentCallback : public BaseCallbackAdapter
    {
    public:
        struct NoReturnValueTag {};

        LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine>& arpVM, uint32_t auiStackID, NoReturnValueTag)
            : pVM(arpVM), uiStackID(auiStackID), bReturnsValue(false)
        {
        }
        virtual ~LatentCallback();

        BSTSmartPointer<BSScript::IVirtualMachine> pVM;
        uint32_t uiStackID;
        bool bReturnsValue;
    };
}

class GameVM
{
public:
    void SetPropertyValueLatent(const BSTSmartPointer<BSScript::Object>& aspObject, const BSFixedString& aPropName, const BSScript::Variable& aValue, uint32_t auiStackID);

    uint8_t pad00[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;
};

// src: PC_PDB_2019 0x141375ad0
void GameVM::SetPropertyValueLatent(const BSTSmartPointer<BSScript::Object>& aspObject, const BSFixedString& aPropName, const BSScript::Variable& aValue, uint32_t auiStackID)
{
    bool bFailed;
    {
        LatentCallback* pCallback = new LatentCallback(pImpl, auiStackID, LatentCallback::NoReturnValueTag());
        BSScript::IVirtualMachine* pVM = pImpl.pObject;
        BSTSmartPointer<BSScript::IStackCallbackFunctor> spCallback(pCallback);
        const char* pName = aPropName.QString();
        bFailed = !pVM->SetPropertyValue(aspObject, pName, aValue, spCallback);
    }

    if (bFailed)
    {
        pImpl->PostError(
            BSScript::Internal::SetPropertyErrorMessage(SetPropertyErrorLambda(aspObject, aPropName)),
            auiStackID, BSScript::ErrorLogger::kError);
    }
}
}   // namespace f4m_141375ad0
#pragma pop_macro("BS_NOVTABLE")
