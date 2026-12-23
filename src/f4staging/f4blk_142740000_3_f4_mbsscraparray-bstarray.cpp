// src/f4staging/f4blk_142740000_3_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <functional>
#include <new>

// @f4 0x142743b10
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142743b10 {
// BSScript::Internal::VirtualMachine::DispatchPropCallImpl (0x142743b10): dispatches a property get or set
// call on a new stack, notifying the callback when queued or cancelled.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arRhs);
    ~BSFixedString();

    const char* pData;
};

// The per-thread memory context (TLS 0x9c0), set for the scope.
extern __declspec(thread) unsigned int DAT_146a8c9c0;
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiSaved; }
    unsigned int uiSaved;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    template <class T2, class Allocator2>
    BSTArray(const BSTArray<T2, Allocator2>& arCopy);
    ~BSTArray()
    {
        T* pData = static_cast<T*>(this->data);
        if (pData)
        {
            unsigned int uiSize = size;
            for (unsigned int i = 0; i < uiSize; ++i)
            {
                pData->~T();
                ++pData;
            }
            Allocator::Deallocate();
            size = 0;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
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
    explicit BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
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

    T* operator->() const { return pObject; }
    T* get() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    void IncRef() { _InterlockedIncrement(&iRefCount); }

    long iRefCount;
};

namespace BSScript
{
    class IVirtualMachine;
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();
        void IncRef() { _InterlockedIncrement(&iRefCount); }
        long DecRef() { return _InterlockedDecrement(&iRefCount); }
        long iRefCount;
    };

    class Variable
    {
    public:
        Variable() : uiType(0), pValue(0) { *reinterpret_cast<unsigned int*>(&uiType) = 0; }
        Variable(const Variable& arRhs) : uiType(0), pValue(0)
        {
            *reinterpret_cast<unsigned int*>(&uiType) = 0;
            Assign(arRhs);
        }
        ~Variable() { Cleanup(); }

    private:
        void Assign(const Variable& arRhs);
        void Cleanup();

        unsigned __int64 uiType;
        void* pValue;
    };

    template <class T>
    struct TypeTraits
    {
        static Variable CreateVarFromValue(const T& aValue, IVirtualMachine& arVM);
    };

    class Object
    {
    public:
        ~Object();
        void IncRef();
        unsigned int DecRef();
        static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

        BSTSmartPointer<ObjectTypeInfo> GetTypeInfo() const
        {
            BSTSmartPointer<ObjectTypeInfo> spType;
            ObjectTypeInfo* pTypeInfo = pType;
            if (pTypeInfo)
            {
                pTypeInfo->IncRef();
                spType.pObject = pTypeInfo;
            }
            return spType;
        }

        unsigned int uiFlags;           // 00
        ObjectTypeInfo* pType;          // 08
        BSFixedString sCurrentState;    // 10
    };

    class Stack
    {
    public:
        enum StackType
        {
            kNormal = 0
        };

        ~Stack();
        void IncRef() { _InterlockedIncrement(&iRefCount); }
        long DecRef() { return _InterlockedDecrement(&iRefCount); }
        static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

        long iRefCount;
    };

    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();
        virtual void CallQueued() = 0;
        virtual void CallCanceled() = 0;
        long iRefCount;
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };

        void PostError(const ICachedErrorMessage& arMessage, Severity aeSeverity) { PostCachedError(arMessage, aeSeverity); }

    private:
        void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
    };

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        long iRefCount;
    };

    class IVMObjectBindInterface
    {
    public:
        virtual ~IVMObjectBindInterface();
    };

    namespace Internal
    {
        class IFuncCallQuery : public BSIntrusiveRefCounted
        {
        public:
            enum CallType
            {
                kMethod = 0,
                kPropGet = 2,
                kPropSet = 3
            };

            virtual ~IFuncCallQuery();
            long DecRef() { return _InterlockedDecrement(&iRefCount); }
        };

        class RawFuncCallQuery : public IFuncCallQuery
        {
        public:
            static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
            static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

            RawFuncCallQuery(CallType aeType, const BSTSmartPointer<ObjectTypeInfo>& aspType, const BSFixedString& aName, const Variable& aSelf,
                             const BSScrapArray<Variable>& aArgs)
                : eCallType(aeType), spType(aspType), sName(aName), kSelf(aSelf), kArgs(aArgs)
            {
            }
            virtual ~RawFuncCallQuery();

            CallType eCallType;                                       // 10
            BSTSmartPointer<ObjectTypeInfo> spType;                   // 18
            BSFixedString sName;                                      // 20
            Variable kSelf;                                           // 28
            BSTArray<Variable, BSTArrayHeapAllocator> kArgs;          // 38
        };

        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface
        {
        public:
            bool QueueFunctionCall(Stack* apStack, const BSTSmartPointer<IFuncCallQuery>& aspQuery);

        private:
            __declspec(noalias) void CreateStack(Stack::StackType aeType, const BSTSmartPointer<IStackCallbackFunctor>& aspCallback,
                                                 const BSTSmartPointer<Object>& aspSelf, BSTSmartPointer<Stack>& aspStack);
            void CleanUpStack(Stack* apStack);
            bool DispatchPropCallImpl(bool aIsGetter, const BSTSmartPointer<Object>& aspSelf, const BSFixedString& aPropName,
                                      const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& aArguments,
                                      const BSTSmartPointer<IStackCallbackFunctor>& aspCallback);

            char cPad18[0x80 - 0x18];
            ErrorLogger* pErrorLogger;                                // 80
        };
    }
}

// vftable of CachedErrorMessageImpl<lambda_7aa398cdaccc55373dffd32cf1008a9e>
extern const void* const DAT_14307fa58[];

struct DispatchPropFailedLambda
{
    DispatchPropFailedLambda(const bool& arbIsGetter, const BSFixedString& arPropName, const BSTSmartPointer<BSScript::ObjectTypeInfo>& arspType)
        : rbIsGetter(arbIsGetter), rPropName(arPropName), rspType(arspType)
    {
    }

    const bool& rbIsGetter;
    const BSFixedString& rPropName;
    const BSTSmartPointer<BSScript::ObjectTypeInfo>& rspType;
};

namespace BSScript
{
    namespace Internal
    {
        class __declspec(novtable) CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
        };

        class __declspec(novtable) DispatchPropFailedMessage : public CachedErrorMessageBase
        {
        public:
            explicit DispatchPropFailedMessage(const DispatchPropFailedLambda& arFunctor) : CachedErrorMessageBase(DAT_14307fa58), rFunctor(arFunctor) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const DispatchPropFailedLambda& rFunctor;    // +0x08
            BSFixedString sMessage;                      // +0x10
        };
    }
}

// src: PC_PDB_2019 0x142743b10
bool BSScript::Internal::VirtualMachine::DispatchPropCallImpl(bool aIsGetter, const BSTSmartPointer<Object>& aspSelf,
                                                              const BSFixedString& aPropName,
                                                              const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& aArguments,
                                                              const BSTSmartPointer<IStackCallbackFunctor>& aspCallback)
{
    bool bResult = false;
    if (aspCallback)
        aspCallback->CallQueued();

    if (aspSelf)
    {
        BSTSmartPointer<ObjectTypeInfo> spType(aspSelf->GetTypeInfo());
        MemoryContextScope kScope(0x12);
        BSScrapArray<Variable> kArgs;
        if (aArguments(kArgs))
        {
            Variable kSelf = TypeTraits<BSTSmartPointer<Object> >::CreateVarFromValue(aspSelf, *this);
            BSTSmartPointer<IFuncCallQuery> spQuery(new RawFuncCallQuery(aIsGetter ? IFuncCallQuery::kPropGet : IFuncCallQuery::kPropSet,
                                                                         spType, aPropName, kSelf, kArgs));
            BSTSmartPointer<Stack> spStack;
            CreateStack(Stack::kNormal, aspCallback, BSTSmartPointer<Object>(), spStack);
            Stack* pStack = spStack.get();
            if (pStack && QueueFunctionCall(pStack, spQuery))
            {
                bResult = true;
            }
            else
            {
                DispatchPropFailedLambda kLambda(aIsGetter, aPropName, spType);
                bResult = false;
                ErrorLogger* pLog = pErrorLogger;
                pLog->PostError(DispatchPropFailedMessage(kLambda), ErrorLogger::kError);
                CleanUpStack(pStack);
            }
        }
    }

    if (!bResult && aspCallback)
        aspCallback->CallCanceled();

    return bResult;
}
}   // namespace f4m_142743b10
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
