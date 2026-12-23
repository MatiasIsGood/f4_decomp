#include <functional>
#include <memory>
#include <intrin.h>
#include <stdlib.h>
#include "MemoryManager.h"

inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

extern __declspec(thread) unsigned int DAT_146a8c9c0;

class BSFixedString
{
public:
    BSFixedString() throw();
    BSFixedString(const char* s) throw();
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();
    const char* QString() const throw();


    const char* data;
};

extern unsigned int DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
void FUN_142b57d10();
extern const char DAT_142c4bb83[];
inline void* operator new(size_t, BSFixedString* p) throw() { return p; }
inline const BSFixedString& BSShaderDataEmptyPath() throw()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();

extern const char DAT_14307e3d0[];
extern const char DAT_14307e3f8[];
extern const char DAT_14307e488[];
extern const char DAT_14307e440[];
extern const void* const DAT_14307f8c0[];
extern const void* const DAT_14307fbd8[];

namespace BSScript
{
    class Object;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static bool ReleaseRef(T* p) throw()
    {
        return _InterlockedDecrement(&p->refCount) == 0;
    }
    static bool ReleaseRef(BSScript::Object* p) throw();

    template <class T>
    static void Acquire(T* p) throw()
    {
        _InterlockedIncrement(&p->refCount);
    }
};

template <class T, class Manager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : pPtr(0) {}
    BSTSmartPointer(T* p) throw() : pPtr(0)
    {
        if (p)
        {
            Manager::Acquire(p);
            pPtr = p;
        }
    }
    void Attach_142734970(T* p) throw()
    {
        if (p)
        {
            Manager::Acquire(p);
            pPtr = p;
        }
    }
    BSTSmartPointer(T* p, int) throw() : pPtr(p)
    {
        if (p)
            Manager::Acquire(p);
    }
    BSTSmartPointer(const BSTSmartPointer& other) throw() : pPtr(other.pPtr)
    {
        if (other.pPtr)
            Manager::Acquire(other.pPtr);
    }
    ~BSTSmartPointer() throw()
    {
        T* p = pPtr;
        if (p && Manager::ReleaseRef(p))
            delete p;
    }

    T* pPtr;
};

template <class T>
class BSScrapArray;

template <class T>
class BSTThreadScrapSTLAllocator : public std::allocator<T>
{
public:
    template <class U>
    struct rebind
    {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };

    BSTThreadScrapSTLAllocator() {}
    template <class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    BSTThreadScrapFunction(F* f) throw() : std::function<F>(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), f)
    {
    }
    ~BSTThreadScrapFunction() throw() {}
};

namespace BSScript
{
    class Variable;

    bool ZeroFunctionArguments(BSScrapArray<Variable>& args);

    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor() throw();
        virtual void v01();
        virtual void v02();
        virtual void OnBegin_142734970() throw();
        virtual void OnEnd_142734970() throw();

        long refCount;
    };

    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo() throw();
        bool GetVariableIsConst(unsigned int index, bool includeParents) const throw();

        long refCount;
        char pad0C[4];
        BSFixedString name;
    };

    class Object
    {
    public:
        ~Object() throw();
        unsigned int DecRef() throw();

        char pad00[8];
        ObjectTypeInfo* type;
        long refCount;
    };

    class IFunction
    {
    public:
        virtual ~IFunction() throw();

        long refCount;
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone,
            kObject
        };

        TypeInfo() throw()
        {
            data.complexType = 0;
            data.rawType = 0;
        }
        RawType GetRawType() const throw();
        ObjectTypeInfo* GetObjectTypeInfo() const throw();

        union
        {
            void* complexType;
            int rawType;
        } data;
    };

}

inline bool BSTSmartPointerIntrusiveRefCount::ReleaseRef(BSScript::Object* p) throw()
{
    return p->DecRef() == 0;
}

namespace BSScript
{
    class Variable
    {
    public:
        Variable(const Variable& rhs) throw()
        {
            value = 0;
            Assign(rhs);
        }
        ~Variable() throw() { Cleanup(); }
        const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const throw();
        void FromObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& obj,
            const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& type) throw();

        TypeInfo varType;
        unsigned __int64 value;

    private:
        void Assign(const Variable& rhs) throw();
        void Cleanup() throw();
    };

    class PropertyTypeInfo
    {
    public:
        PropertyTypeInfo() throw()
            : mode(0), autoVarIndex(0xFFFFFFFFu), userFlags(0), sourceName(BSShaderDataEmptyPath())
        {
        }

        BSFixedString name;
        BSFixedString docString;
        TypeInfo type;
        int mode;
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> getFunction;
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> setFunction;
        unsigned int autoVarIndex;
        int userFlags;
        BSFixedString sourceName;
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage() throw();
        virtual ~ICachedErrorMessage() throw();
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T value) throw() : message(value) {}

            T message;
            BSFixedString text;
        };
    }

    struct ConstPropLambda_142734970
    {
        const char* asPropName;
        const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>* pkactualObjType;
    };

    class __declspec(novtable) CachedErrorMessageBase_142734970 : public ICachedErrorMessage
    {
    public:
        explicit CachedErrorMessageBase_142734970(const void* const* apVftable) throw()
        {
            *(const void* const**)this = apVftable;
        }
    };

    class __declspec(novtable) ConstPropCachedError_142734970 : public CachedErrorMessageBase_142734970
    {
    public:
        explicit ConstPropCachedError_142734970(const ConstPropLambda_142734970& arFunctor) throw()
            : CachedErrorMessageBase_142734970(DAT_14307f8c0), rFunctor(arFunctor)
        {
        }

        const ConstPropLambda_142734970& rFunctor;
        BSFixedString sCachedValue;
    };

    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo,
            kWarning,
            kError
        };

        void PostError_142734970(char* message, Severity severity)
        {
            Internal::CachedErrorMessageImpl<char*> cached(message);
            PostCachedError(cached, severity);
        }

        void PostConstError_142734970(const ConstPropLambda_142734970& f, Severity severity)
        {
            ConstPropCachedError_142734970 cached(f);
            PostCachedError(cached, severity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& message, Severity severity) throw();
    };

    struct FuncImplBase_142734970
    {
        virtual void v00();
        virtual void v01();
        virtual void v02();
        virtual void v03();
        virtual void DeleteThis(bool deallocate) throw();
    };

    class SetVarFunction_142734970
    {
    public:
        SetVarFunction_142734970(Variable& arVar) throw()
        {
            pVftable = DAT_14307fbd8;
            pVar = &arVar;
            pImpl = reinterpret_cast<FuncImplBase_142734970*>(this);
        }
        ~SetVarFunction_142734970() throw()
        {
            if (pImpl)
                pImpl->DeleteThis(pImpl != reinterpret_cast<FuncImplBase_142734970*>(this));
        }
        operator const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>&() const throw()
        {
            return *reinterpret_cast<const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>*>(this);
        }

        const void* const* pVftable;
        Variable* pVar;
        void* pPad;
        FuncImplBase_142734970* pImpl;
    };

    namespace Internal
    {
        class AutoMemoryContext_142734970
        {
        public:
            AutoMemoryContext_142734970(unsigned int context) throw() : previous(DAT_146a8c9c0)
            {
                DAT_146a8c9c0 = context;
            }
            ~AutoMemoryContext_142734970() throw() { DAT_146a8c9c0 = previous; }

            unsigned int previous;
        };

        class AutoDispatch_142734970
        {
        public:
            AutoDispatch_142734970(
                const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& c) throw()
                : callback(c)
            {
                if (callback.pPtr)
                    callback.pPtr->OnBegin_142734970();
            }
            ~AutoDispatch_142734970() throw()
            {
                if (callback.pPtr)
                    callback.pPtr->OnEnd_142734970();
            }

            BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> callback;
        };

        class VirtualMachine
        {
        public:
            virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04();
            virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09();
            virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
            virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
            virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24();
            virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
            virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33();
            virtual bool CastObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apObject,
                const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apTargetType,
                BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apCastedObject) throw();
            virtual bool SetPropertyValue(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apSelf,
                const char* asPropName, const Variable& akNewValue,
                const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& aspCallback);
            __declspec(noalias) bool GetProperty(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& type,
                const char* name, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& owner,
                PropertyTypeInfo& info) const throw();

        private:
            bool DispatchPropCallImpl(bool get,
                const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& self, const BSFixedString& name,
                const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& arguments,
                const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& callback) throw();

            char pad08[0x78];
            ErrorLogger& errorLogger;
        };
    }
}

// src: PC_PDB_2019 0x142734970
bool BSScript::Internal::VirtualMachine::SetPropertyValue(
    const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apSelf, const char* asPropName,
    const Variable& akNewValue,
    const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& aspCallback)
{
    AutoMemoryContext_142734970 memoryContext(0x12);
    AutoDispatch_142734970 autoDispatch(aspCallback);
    bool result = false;
    struct Z0 { ~Z0() {} };
    if (apSelf.pPtr)
    {
        (void)(apSelf.pPtr ? Z0() : Z0());
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> kactualObjType;
        kactualObjType.Attach_142734970(apSelf.pPtr->type);
        PropertyTypeInfo kpropInfo;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pobjType;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>* apObj[1] = { &pobjType };
        if (!GetProperty(kactualObjType, asPropName, *apObj[0], kpropInfo))
        {
            char serrorText[1024];
            FormatTextBuffer(serrorText, sizeof(serrorText), DAT_14307e3d0,
                kactualObjType.pPtr->name.QString(), asPropName);
            errorLogger.PostError_142734970(serrorText, ErrorLogger::kError);
        }
        else if (kpropInfo.mode == 1)
        {
            char serrorText[1024];
            FormatTextBuffer(serrorText, sizeof(serrorText), DAT_14307e3f8, asPropName,
                kactualObjType.pPtr->name.QString());
            errorLogger.PostError_142734970(serrorText, ErrorLogger::kError);
        }
        else if (kpropInfo.autoVarIndex != 0xFFFFFFFFu && pobjType.pPtr->GetVariableIsConst(kpropInfo.autoVarIndex, true))
        {
            ConstPropLambda_142734970 kLambda = { asPropName, &kactualObjType };
            errorLogger.PostConstError_142734970(kLambda, ErrorLogger::kError);
        }
        else
        {
            TypeInfo kpropType(kpropInfo.type);
            bool bOK = akNewValue.varType.data.complexType == kpropInfo.type.data.complexType;
            Variable ksetVar(akNewValue);
            if (!bOK)
            {
                if (kpropType.GetRawType() == TypeInfo::kObject && akNewValue.varType.GetRawType() == TypeInfo::kObject)
                {
                    const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& kobj = akNewValue.AsObjectReference();
                    BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> kdestObj;
                    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spdestTypeInfo(kpropType.GetObjectTypeInfo(), 0);
                    bOK = CastObject(kobj, spdestTypeInfo, kdestObj);
                    if (bOK)
                        ksetVar.FromObject(kdestObj, spdestTypeInfo);
                }
            }
            if (bOK)
            {
                result = DispatchPropCallImpl(false, apSelf, BSFixedString(asPropName), SetVarFunction_142734970(ksetVar), aspCallback);
            }
            else
            {
                char serrorText[1024];
                FormatTextBuffer(serrorText, sizeof(serrorText), DAT_14307e440, asPropName,
                    kactualObjType.pPtr->name.QString());
                errorLogger.PostError_142734970(serrorText, ErrorLogger::kError);
            }
        }
    }
    else
    {
        char serrorText[1024];
        FormatTextBuffer(serrorText, sizeof(serrorText), DAT_14307e488,
            asPropName);
        errorLogger.PostError_142734970(serrorText, ErrorLogger::kError);
    }
    return result;
}
