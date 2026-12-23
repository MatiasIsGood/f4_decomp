// src/f4staging/f4blk_142700000_5_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1427053e0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1427053e0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

int BSsprintf(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class BSFixedString, member pData, the constructors, the destructor and QString; the
// size, 0x8; the shared header does not declare its members yet)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;

    BSStringPool::Entry* pData;   // 0x00
};

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted, member uiRefCount, IncRef and DecRef; the size, 0x4)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;   // 0x00
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount, Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer, member pPtr, the default and copy constructors, the
// destructor, GetPtr and operator->; the size, 0x8)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) { pPtr = RefCountPolicy<T>::Acquire(arOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;   // 0x00
};

// src: PDB 1.10.155 (class template BSTArray over its allocator and base: the default constructor, the
// destructor, Clear with its parameter and operator[]; the bases at 0x0 and 0x18)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (class template BSScrapArray, base BSTArray<T, BSScrapArrayAllocator> at 0x0; the size, 0x20)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

namespace BSScript
{
    class IComplexType;
    class ObjectTypeInfo;

    // src: PDB 1.10.155 (class TypeInfo, the union member uData and its members, the enumeration RawType with
    // its enumerators, the default constructor and GetRawType; the size, 0x8)
    class TypeInfo
    {
    public:
        enum RawType
        {
            NONE = 0,
            OBJECT = 1,
            STRING = 2,
            INT = 3,
            FLOAT = 4,
            BOOL = 5,
            VAR = 6,
            STRUCT = 7,
            TYPE_MAX = 8,
            ARRAY_TYPE_START = 10,
            ARRAY_OBJECT = 11,
            ARRAY_STRING = 12,
            ARRAY_INT = 13,
            ARRAY_FLOAT = 14,
            ARRAY_BOOL = 15,
            ARRAY_VAR = 0x10,
            ARRAY_STRUCT = 0x11,
            ARRAY_TYPE_MAX = 0x12,
            RAWTYPE_FORCE_UINT32_SIZE = -1
        };

        TypeInfo()
        {
            uData.pComplexTypeInfo = 0;
            uData.eRawType = NONE;
        }

        RawType GetRawType() const;

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;   // 0x00
    };

    // src: PDB 1.10.155 (struct IObjectHandlePolicy, the virtual destructor and the virtual slots in declaration order with their
    // parameters; the size, 0x8)
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const = 0;
        virtual bool GetHandleType(unsigned __int64 auiHandle, unsigned int& aruiType) const = 0;
        virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const = 0;
        virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const = 0;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle) const = 0;
        virtual unsigned __int64 EmptyHandle() const = 0;
        virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject) const = 0;
        virtual bool HasParent(unsigned __int64 auiHandle) const = 0;
        virtual unsigned __int64 GetParentHandle(unsigned __int64 auiHandle) const = 0;
        virtual unsigned __int64 GetHandleScriptsMovedFrom(unsigned __int64 auiHandle) const = 0;
        virtual unsigned __int64 GetSaveRemappedHandle(unsigned __int64 auiHandle) const = 0;
        virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle) const = 0;
        virtual void PersistHandle(unsigned __int64 auiHandle) = 0;
        virtual void ReleaseHandle(unsigned __int64 auiHandle) = 0;
        virtual void ConvertHandleToString(unsigned __int64 auiHandle, BSFixedString& arsString) const = 0;
    };

    // src: PDB 1.10.155 (class Object, the bit fields and members at their offsets, the destructor, GetHandle, IncRef, DecRef, the static
    // operator delete and pHandlePolicy; the size, 0x30)
    class Object
    {
    public:
        ~Object();
        unsigned __int64 GetHandle() const;
        void IncRef();
        unsigned int DecRef();

        static void operator delete(void* apMem) { if (apMem) MemoryManager::Instance().Deallocate(apMem, false); }
        static IObjectHandlePolicy* pHandlePolicy;

        unsigned int bConstructed : 1;          // 0x00 bit 0
        unsigned int bInitialized : 1;          // 0x00 bit 1
        unsigned int bValid : 1;                // 0x00 bit 2
        unsigned int uiRemainingPropsToInit : 29;   // 0x00 bit 3
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;   // 0x08
        BSFixedString sCurrentState;            // 0x10
        void* pLockStructure;                   // 0x18
        unsigned __int64 hHandle;               // 0x20
        unsigned int uiRefCountAndHandleLock;   // 0x28
    };

    // src: PDB 1.10.155 (class Variable, VarType and uiValue at their offsets, the default constructor, the destructor, QType,
    // AsObjectReference, CastToString and Cleanup with their parameters; the size, 0x10)
    class Variable
    {
    public:
        Variable() : VarType(), uiValue(0) {}
        ~Variable() { Cleanup(); }

        const TypeInfo& QType() const { return VarType; }
        const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;
        void CastToString(char* asBuffer, unsigned int auiBufferSize, bool abQuoteStringType, bool abObjectHandleOnly) const;

    private:
        void Cleanup();

        TypeInfo VarType;           // 0x00
        unsigned __int64 uiValue;   // 0x08
    };

    // src: PDB 1.10.155 (class IComplexType, base BSIntrusiveRefCounted at 0x8, the destructor and virtual
    // slot 1; the size, 0x10)
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
        virtual TypeInfo::RawType GetRawType() const = 0;
    };

    // src: PDB 1.10.155 (class ObjectTypeInfo, base IComplexType, the destructor, virtual slot 1, QName and
    // sName at 0x10; the size, 0x58)
    class ObjectTypeInfo : public IComplexType
    {
    public:
        virtual ~ObjectTypeInfo();
        virtual TypeInfo::RawType GetRawType() const;

        const BSFixedString& QName() const { return sName; }

        BSFixedString sName;    // 0x10
        uint8_t unknown018[0x40];
    };

    // src: PDB 1.10.155 (class ICachedErrorMessage, the constructor, the virtual destructor and GetErrorMsg with its parameter; the size, 0x8)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arsMessage) const = 0;
    };

    namespace Internal
    {
        // src: PDB 1.10.155 (class template CachedErrorMessageImpl, base ICachedErrorMessage, members Message
        // at 0x8 and sCachedValue at 0x10, the constructor taking the message and GetErrorMsg; the size, 0x18)
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : Message(aMessage) {}
            virtual void GetErrorMsg(BSFixedString& arsMessage) const;

            T Message;                  // 0x08
            BSFixedString sCachedValue;   // 0x10
        };

        // src: PDB 1.10.155 (class IFuncCallQuery, base BSIntrusiveRefCounted at 0x8, the enumeration CallType
        // with its enumerators, the destructor and virtual slot 1; the size, 0x10)
        class IFuncCallQuery : public BSIntrusiveRefCounted
        {
        public:
            enum CallType
            {
                METHOD = 0,
                STATIC = 1,
                PROP_GET = 2,
                PROP_SET = 3,
                TYPE_MAX = 4
            };

            virtual ~IFuncCallQuery();
            virtual bool GetFunctionCallInfo(CallType& aeCallType, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arkObjType, BSFixedString& arsFuncName, Variable& arkSelf, BSScrapArray<Variable>& arkArgs) const = 0;
        };
    }

    // src: PDB 1.10.155 (class ErrorLogger, the enumeration Severity with its enumerators and the PostCachedError overload used here with its
    // parameters; the members and virtual slots a call here does not use are left out)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            ERR_INFO = 0,
            ERR_WARNING = 1,
            ERR_ERROR = 2,
            ERR_FATAL = 3,
            ERR_COUNT = 4
        };

    private:
        // private in the game: the decorated name of the call target is the private form (src: PDB 1.10.155, the public symbol); Stack calls it
        friend class Stack;
        void PostCachedError(const ICachedErrorMessage& aErrorFunctor, Severity aeSeverity);
    };

    // src: PDB 1.10.155 (class Stack, the DumpDebugInfo overload used here and DumpBaseDebugInfo with their parameters; the members a call
    // here does not use are left out)
    class Stack
    {
    public:
        void DumpDebugInfo(const BSTSmartPointer<Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount>& akCallQuery, ErrorLogger& arkErrorLogger) const;

    private:
        void DumpBaseDebugInfo(ErrorLogger& arkErrorLogger) const;
    };
}

// BSScript::Object::pHandlePolicy (src: PDB 1.10.155), read through its placeholder.
extern BSScript::IObjectHandlePolicy* DAT_14671e578;


// src: PC_PDB_2019 0x1427053e0
void BSScript::Stack::DumpDebugInfo(const BSTSmartPointer<BSScript::Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount>& akCallQuery, BSScript::ErrorLogger& arkErrorLogger) const
{
    DumpBaseDebugInfo(arkErrorLogger);

    BSScript::Internal::IFuncCallQuery::CallType ecallType = BSScript::Internal::IFuncCallQuery::METHOD;
    BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pobjType;
    BSFixedString sfuncName;
    BSScript::Variable kself;
    BSScrapArray<BSScript::Variable> kargs;

    if (akCallQuery.GetPtr() != 0 && akCallQuery->GetFunctionCallInfo(ecallType, pobjType, sfuncName, kself, kargs))
    {
        char sbuffer[1024];

        if (kself.QType().GetRawType() == BSScript::TypeInfo::OBJECT)
        {
            BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> spSelfObj(kself.AsObjectReference());
            BSFixedString sselfObj;
            DAT_14671e578->ConvertHandleToString(spSelfObj->GetHandle(), sselfObj);
            BSsprintf(sbuffer, 1024, "\t\t[%s].", sselfObj.QString());
        }
        else
        {
            strcpy_s(sbuffer, 1024, "\t\t<unknown self>.");
        }

        if (pobjType.GetPtr() != 0)
        {
            strcat_s(sbuffer, 1024, pobjType->QName().QString());
            strcat_s(sbuffer, 1024, ".");
        }
        else
        {
            strcat_s(sbuffer, 1024, "<unknown object>.");
        }

        strcat_s(sbuffer, 1024, sfuncName.QString());
        strcat_s(sbuffer, 1024, "() - (requested call)");
        arkErrorLogger.PostCachedError(BSScript::Internal::CachedErrorMessageImpl<char*>(sbuffer), BSScript::ErrorLogger::ERR_INFO);

        for (unsigned int i = 0; i < kargs.size; ++i)
        {
            char svarString[994];
            kargs[i].CastToString(svarString, 994, true, false);
            BSsprintf(sbuffer, 1024, "\t\t\t[param %u]: %s", i, svarString);
            arkErrorLogger.PostCachedError(BSScript::Internal::CachedErrorMessageImpl<char*>(sbuffer), BSScript::ErrorLogger::ERR_INFO);
        }
    }
}
}   // namespace f4m_1427053e0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
