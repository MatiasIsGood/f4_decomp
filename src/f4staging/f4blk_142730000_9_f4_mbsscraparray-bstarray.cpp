// src/f4staging/f4blk_142730000_9_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>

// @f4 0x142739230
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142739230 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern "C" uint32_t _tls_index;
extern const char DAT_14307ddc0;
extern const char DAT_14307ddf8;
extern const char DAT_14307df30;
extern const char DAT_14307de40;
extern const char DAT_14307deb0;
extern const char DAT_14307eb68;
extern int DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void DAT_142b57d10();

int BSsprintf(char* buffer, uint64_t size, const char* format, ...);

namespace BSCRC32 {
void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);
    const char* QString() const;
    static const BSFixedString& QEmptyString();

    BSStringPool::Entry* pData;
};
extern BSFixedString DAT_1458d4170;

inline const BSFixedString& BSFixedString::QEmptyString()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(&DAT_142c4bb83);
        atexit(&DAT_142b57d10);
    }
    return DAT_1458d4170;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class TPointerTarget>
    static TPointerTarget* Acquire(TPointerTarget* pObject)
    {
        if (pObject)
            pObject->IncRef();
        return pObject;
    }

    template <class TPointerTarget>
    static void Release(TPointerTarget* pObject)
    {
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }
};

template <class TPointerTarget, class PointerPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(TPointerTarget* pObject) : pPtr(pObject) { PointerPolicy::Acquire(pObject); }
    BSTSmartPointer(const BSTSmartPointer& other) { TPointerTarget* p = other.pPtr; pPtr = 0; if (p) { p->IncRef(); pPtr = p; } }
    ~BSTSmartPointer() { PointerPolicy::Release(pPtr); }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        TPointerTarget* pNew = other.pPtr;
        if (pPtr != pNew)
        {
            PointerPolicy::Release(pPtr);
            PointerPolicy::Acquire(pNew);
            pPtr = pNew;
        }
        return *this;
    }
    BSTSmartPointer& operator=(TPointerTarget* pObject)
    {
        if (pPtr != pObject)
        {
            PointerPolicy::Release(pPtr);
            pPtr = pObject;
            PointerPolicy::Acquire(pPtr);
        }
        return *this;
    }
    TPointerTarget* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    TPointerTarget* pPtr;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : refCount(0) {}
    void IncRef() { _InterlockedIncrement(&refCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
};

enum MEM_CONTEXT : unsigned int
{
    MC_VM_STACK = 0x12,
    MC_VM_OBJECT = 0x14
};

// Q14: scoped thread-local memory-context guard (saves/sets/restores DAT_146a8c9c0)
struct AutoMemContext
{
    explicit AutoMemContext(MEM_CONTEXT memContext)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = static_cast<unsigned int>(memContext);
    }
    ~AutoMemContext() { DAT_146a8c9c0 = static_cast<unsigned int>(iOldMemContext); }

    MEM_CONTEXT iOldMemContext;
};

template <class TElement, class TArrayAllocator>
class BSTArray : public TArrayAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    bool Reserve(uint32_t auiCount)
    {
        BSTArrayAllocatorFunctor<TArrayAllocator> functor(static_cast<TArrayAllocator*>(this));
        size = 0;
        return InitialReserve(functor, auiCount, sizeof(TElement));
    }
    explicit BSTArray(uint32_t auiCount)
    {
        if (Reserve(auiCount))
        {
            TElement* pData = static_cast<TElement*>(TArrayAllocator::QBuffer());
            if (pData)
            {
                for (uint32_t i = 0; i < auiCount; ++i)
                    new (&pData[i]) TElement();
            }
            size = auiCount;
        }
    }
    template <class TSourceElement, class TSourceAllocator>
    BSTArray(const BSTArray<TSourceElement, TSourceAllocator>& other);
    ~BSTArray()
    {
        TElement* p = static_cast<TElement*>(TArrayAllocator::QBuffer());
        if (p)
        {
            // Q14: snapshot size before element destruction loop, then deallocate and clear size
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i)
                p[i].~TElement();
            TArrayAllocator::Deallocate();
            size = 0;
        }
    }
    TElement& operator[](uint32_t index) { return static_cast<TElement*>(TArrayAllocator::QBuffer())[index]; }
};

template <class TElement>
class BSScrapArray : public BSTArray<TElement, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiCount) : BSTArray<TElement, BSScrapArrayAllocator>(auiCount) {}
};


template <class TMapKey, class TMapValue>
class BSTScrapHashMap
{
public:
    struct Entry
    {
        TMapKey key;
        TMapValue value;
        Entry* pNext;
    };

    class const_iterator
    {
    public:
        const_iterator(Entry* apCurrent, Entry* apEnd) : pCurrent(apCurrent), pEnd(apEnd) {}
        const_iterator& operator++()
        {
            do
            {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
            return *this;
        }
        bool operator==(const const_iterator& arOther) const { return pCurrent == arOther.pCurrent; }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const Entry* operator->() const { return pCurrent; }
        operator bool() const { return pCurrent != 0; }
        Entry* pCurrent;
        Entry* pEnd;
    };

    const_iterator begin() const
    {
        Entry* pCur = 0;
        Entry* pEnd = 0;
        if (pEntries)
        {
            pCur = pEntries;
            pEnd = pEntries + uiEntryCount;
            while (pEntries && pCur < pEnd && !pCur->pNext)
                ++pCur;
        }
        return const_iterator(pCur, pEnd);
    }

    const_iterator end() const
    {
        Entry* pEnd = pEntries ? pEntries + uiEntryCount : 0;
        return const_iterator(pEnd, pEnd);
    }

    uint8_t unknown000[0xc];
    uint32_t uiEntryCount;
    uint8_t unknown010[0x18];
    Entry* pEntries;
};

namespace BSScript {

class Object;
class ObjectTypeInfo;
class IComplexType;
class IStackCallbackFunctor;
class Stack;
class Variable;
class PropertyTypeInfo;

class TypeInfo
{
public:
    enum RawType
    {
        kRawTypeNone = 0,
        kRawTypeObject = 1
    };

    TypeInfo()
    {
        uData.pComplexTypeInfo = 0;
        uData.eRawType = kRawTypeNone;
    }
    TypeInfo(RawType rawType)
    {
        uData.pComplexTypeInfo = 0;
        uData.eRawType = rawType;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& rObjType, bool bIsArray);
    bool operator==(const TypeInfo& other) const { return uData.pComplexTypeInfo == other.uData.pComplexTypeInfo; }
    bool IsArray() const
    {
        // Q14: mask low bit as uint8_t so TypeInfo::GetRawType emits movzx eax, cl
        uint32_t rawType = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(uData.pComplexTypeInfo));
        return (rawType - 0xb <= 6) || (static_cast<uint8_t>(rawType) & 1);
    }
    IComplexType* GetComplexType() const
    {
        return IsArray()
            ? reinterpret_cast<IComplexType*>(reinterpret_cast<uintptr_t>(uData.pComplexTypeInfo) & ~1)
            : uData.pComplexTypeInfo;
    }
    RawType GetRawType() const;
    ObjectTypeInfo* GetObjectTypeInfo() const;

    union
    {
        RawType eRawType;
        IComplexType* pComplexTypeInfo;
    } uData;
};

class IComplexType : public BSIntrusiveRefCounted
{
public:
    virtual ~IComplexType();
    virtual TypeInfo::RawType GetRawType() const = 0;
};

inline TypeInfo::RawType TypeInfo::GetRawType() const
{
    uint32_t rawType = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(uData.pComplexTypeInfo));
    if (rawType < 0x12)
        return static_cast<RawType>(rawType);
    IComplexType* pComplexType = GetComplexType();
    return static_cast<RawType>(pComplexType->GetRawType() + (IsArray() ? 10 : 0));
}

class ObjectTypeInfo : public IComplexType
{
public:
    virtual ~ObjectTypeInfo();
    virtual TypeInfo::RawType GetRawType() const;
    PropertyTypeInfo GetPropertyInfo(const BSFixedString& rName, bool bCheckParent) const;

    BSFixedString sName;
    ObjectTypeInfo* pParent;
private:
    uint8_t unknown020[0x38];
};

class Variable
{
public:
    Variable() : VarType(), uiValue(0) {}
    Variable(const TypeInfo& rType) : VarType(rType), uiValue(0) {}
    Variable(const Variable& other) : VarType(), uiValue(0) { Assign(other); }
    Variable& operator=(const Variable& other)
    {
        Assign(other);
        return *this;
    }
    ~Variable() { Cleanup(); }
    void FromObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& rObj);
    void FromObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& rObj, const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& rObjType);
    const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;
    void Cleanup();

    TypeInfo VarType;
    uint64_t uiValue;
private:
    void Assign(const Variable& other);
};

class Object
{
public:
    void IncRef();
    unsigned int DecRef();
    ~Object();
    static void operator delete(void* pObject)
    {
        if (pObject)
            MemoryManager::Instance().Deallocate(pObject, false);
    }
    bool QValid() const { return bValid; }
    unsigned int DecrementPropInitCounter()
    {
        if (uiRemainingPropsToInit)
            --uiRemainingPropsToInit;
        return uiRemainingPropsToInit;
    }
    Variable& GetVariableViaIndex(unsigned int uiIndex) { return aVariables[uiIndex]; }

    unsigned int bConstructed : 1;
    unsigned int bInitialized : 1;
    unsigned int bValid : 1;
    unsigned int uiRemainingPropsToInit : 29;
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;
    BSFixedString sCurrentState;
    void* pLockStructure;
    uint64_t hHandle;
    unsigned int uiRefCountAndHandleLock;
    Variable aVariables[1];
};

class PropertyTypeInfo
{
public:
    PropertyTypeInfo()
        : kSourceType(), unknown018(0),
          unknown020(), unknown028(), iVariableIndex(0xFFFFFFFFu), unknown034(0),
          unknown038(BSFixedString::QEmptyString())
    {
    }
    PropertyTypeInfo& operator=(const PropertyTypeInfo& other);

    BSFixedString unknown000;
    BSFixedString unknown008;
    TypeInfo kSourceType;
    uint32_t unknown018;
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> unknown020;
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> unknown028;
    uint32_t iVariableIndex;
    uint32_t unknown034;
    BSFixedString unknown038;
};

template <class TMapKey, class TMapValue>
class BSTHashMap
{
public:
    struct Entry
    {
        TMapKey key;
        TMapValue value;
        Entry* pNext;
    };

    bool GetAt(const TMapKey& rKey, TMapValue& rValue) const;
    void Grow();
    // Q14: inline body matching BSTScatterTable::SetAt (0x1427562d0) so c2 sees rValue does not escape
    bool SetAt(const TMapKey& rKey, const TMapValue& rValue)
    {
        if (!pEntries)
            return false;
        unsigned int uiHash = 0;
        BSCRC32::GenerateCRC(uiHash, rKey, 0);
        uint32_t uiIdx = uiHash & (uiSize - 1);
        Entry* pEntry = &pEntries[uiIdx];
        if (!pEntry->pNext)
        {
            pEntry->key = rKey;
            pEntry->value = rValue;
            pEntry->pNext = pSentinel;
            --uiFreeCount;
            return true;
        }
        for (Entry* pCur = pEntry; pCur != pSentinel; pCur = pCur->pNext)
        {
            if (pCur->key == rKey)
            {
                pCur->value = rValue;
                return true;
            }
        }
        return false;
    }

    uint64_t unknown000;
    uint32_t uiPad08;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiPad14;
    Entry* pSentinel;
    uint64_t unknown020;
    Entry* pEntries;
};

class Stack : public BSIntrusiveRefCounted
{
public:
    enum StackType
    {
        kStackType1 = 1
    };

    Stack(void* pPagePolicy, void* pHandlePolicy, uint32_t uiStackID, StackType eStackType, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& rCallback, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& rObj);
    ~Stack();
    static void* operator new(uint64_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pStack) { MemoryManager::Instance().Deallocate(pStack, false); }
};

class IStackCallbackFunctor : public BSIntrusiveRefCounted
{
public:
    virtual ~IStackCallbackFunctor();
    virtual void CallQueued() = 0;
    virtual void CallCanceled() = 0;
    virtual void StartMultiDispatch() = 0;
    virtual void EndMultiDispatch() = 0;
    virtual void operator()(Variable rValue) = 0;
    virtual bool CanSave() const;
};

namespace Internal {

class IFuncCallQuery : public BSIntrusiveRefCounted
{
public:
    enum CallType
    {
        kRawFunctionCall = 3
    };

    virtual ~IFuncCallQuery();
    virtual bool GetFunctionCallInfo(CallType& eCallType, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& rObjType, BSFixedString& rFunctionName, Variable& rSelf, BSScrapArray<Variable>& rArgs) const = 0;
};

class RawFuncCallQuery : public IFuncCallQuery
{
public:
    RawFuncCallQuery(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& rObjType, const BSFixedString& rFunctionName, const Variable& rSelf, const BSScrapArray<Variable>& rArgs)
        : eCallType(kRawFunctionCall), pObjType(rObjType.pPtr), sFunctionName(rFunctionName), self(rSelf), args(rArgs)
    {
    }
    static void* operator new(uint64_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    bool GetFunctionCallInfo(CallType& eCallType, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& rObjType, BSFixedString& rFunctionName, Variable& rSelf, BSScrapArray<Variable>& rArgs) const;

    CallType eCallType;
    uint8_t unknown014[4];
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pObjType;
    BSFixedString sFunctionName;
    Variable self;
    BSTArray<Variable, BSTArrayHeapAllocator> args;
};

} // Internal

class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& rMessage) const = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl;

template <>
class CachedErrorMessageImpl<char*> : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(char* apMessage) : Message(apMessage) {}
    void GetErrorMsg(BSFixedString& rMessage) const;

    char* Message;
    BSFixedString sCachedValue;
};

} // Internal

namespace Internal {
class VirtualMachine;
} // Internal

class ErrorLogger
{
public:
    enum Severity
    {
        kWarning = 1,
        kError = 2
    };

private:
    void PostError(char* apMessage, Severity eSeverity)
    {
        Internal::CachedErrorMessageImpl<char*> kMessage(apMessage);
        PostCachedError(kMessage, eSeverity);
    }
    void PostCachedError(const ICachedErrorMessage& rError, Severity eSeverity);
    friend class Internal::VirtualMachine;
};

extern BSFixedString DAT_14671ea18;

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual bool GetScriptObjectType(const BSFixedString& rTypeName, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& rObjType);
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual bool CastObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& rObj, const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& rObjType, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& rCastObj);

    uint64_t unknown008pad;
};

class IVMObjectBindInterface
{
public:
    virtual ~IVMObjectBindInterface();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual bool InitObjectProperties(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& rObj, const BSTScrapHashMap<BSFixedString, Variable>& rProperties, uint32_t uiNonConvertedProperties, bool bRunInitAfter) = 0;
};

namespace Internal {

class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface
{
public:
    virtual bool InitObjectProperties(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arObj, const BSTScrapHashMap<BSFixedString, Variable>& akProperties, uint32_t auiNonConvertedProperties, bool abRunInitAfter);
    bool GetProperty(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& rObjType, const char* pPropertyName, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& rObjTypeOut, PropertyTypeInfo& rPropertyInfo) const;
    bool QueueFunctionCall(Stack* pStack, const BSTSmartPointer<Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount>& rQuery);
    TypeInfo GetBaseObjectType()
    {
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spObjType;
        return GetScriptObjectType(DAT_14671ea18, spObjType) ? TypeInfo(spObjType, false) : TypeInfo(TypeInfo::kRawTypeObject);
    }

private:
    void CreateStack(Stack::StackType eStackType, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& rCallback, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& rObj, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& rStack);
    void CreateStackImpl(uint32_t uiStackID, Stack::StackType eStackType, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& rCallback, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& rObj, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& rStack);
    void CleanUpStack(Stack* pStack);
    void CallOnInit(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& rObj);

    uint8_t unknown018[0x68];
public:
    ErrorLogger& rkErrorLogger;
private:
    void* pPagePolicy;
    uint8_t unknown090[0x20];
    void* pHandlePolicy;
    uint8_t unknown0b8[0xbd58 - 0xb8];
    BSSpinLock kRunningStacksLock;
    BSTHashMap<uint32_t, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> > kAllRunningStacks;
    uint8_t unknownbd90[0xbdc0 - 0xbd90];
    uint32_t uiNextStackID;
};

} // Internal
} // BSScript

// Q14: callee body (0x14273d550) in BSScriptInternalVirtualMachine.obj;
// allows c2 mod-ref analysis to see GetProperty does not modify akProperties or pobjType.
inline bool BSScript::Internal::VirtualMachine::GetProperty(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& rObjType, const char* pPropertyName, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& rObjTypeOut, PropertyTypeInfo& rPropertyInfo) const
{
    if (!rObjType)
        return false;
    BSFixedString kName(pPropertyName);
    PropertyTypeInfo kFound(rObjType->GetPropertyInfo(kName, true));
    rPropertyInfo = kFound;
    if (rPropertyInfo.kSourceType.GetRawType() != TypeInfo::kRawTypeNone)
    {
        rObjTypeOut = rObjType;
        return true;
    }
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spParent(rObjType->pParent);
    return GetProperty(spParent, pPropertyName, rObjTypeOut, rPropertyInfo);
}

// Q14: callee body (0x1427422c0) in BSScriptInternalVirtualMachine.obj;
// exposes CreateStack's rStack mod-ref behavior to c2.
inline void BSScript::Internal::VirtualMachine::CreateStackImpl(uint32_t uiStackID, Stack::StackType eStackType, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& rCallback, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& rObj, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& rStack)
{
    BSAutoLock<BSSpinLock> kLock(kRunningStacksLock);
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spExisting;
    if (!kAllRunningStacks.GetAt(uiStackID, spExisting))
    {
        AutoMemContext kMemContext(MC_VM_STACK);
        rStack = new Stack(pPagePolicy, pHandlePolicy, uiStackID, eStackType, rCallback, rObj);
        while (!kAllRunningStacks.SetAt(uiStackID, rStack))
            kAllRunningStacks.Grow();
    }
}

// Q14: callee body (0x142742070) in BSScriptInternalVirtualMachine.obj;
// stays emitted out-of-line while exposing real mod-ref info for pstack.
inline void BSScript::Internal::VirtualMachine::CreateStack(Stack::StackType eStackType, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& rCallback, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& rObj, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& rStack)
{
    BSAutoLock<BSSpinLock> kLock(kRunningStacksLock);
    CreateStackImpl(uiNextStackID, eStackType, rCallback, rObj, rStack);
    ++uiNextStackID;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spExisting;
    while (kAllRunningStacks.GetAt(uiNextStackID, spExisting))
    {
        char swarningText[1024];
        BSsprintf(swarningText, sizeof(swarningText), &DAT_14307eb68, uiNextStackID);
        rkErrorLogger.PostError(swarningText, ErrorLogger::kError);
        ++uiNextStackID;
    }
}

// src: PC_PDB_2019 0x142739230
bool BSScript::Internal::VirtualMachine::InitObjectProperties(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arObj, const BSTScrapHashMap<BSFixedString, Variable>& akProperties, uint32_t auiNonConvertedProperties, bool abRunInitAfter)
{
    AutoMemContext kMemContext(MC_VM_OBJECT); // Q14: scoped thread-local memory-context guard
    bool bResult = false;
    if (arObj)
    {
        Variable kvarSelf(GetBaseObjectType());
        kvarSelf.FromObject(arObj);

        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pobjType(arObj->pType);

        typedef BSTScrapHashMap<BSFixedString, Variable> PropertyMap;
        for (PropertyMap::const_iterator it = akProperties.begin(); it != akProperties.end(); ++it)
        {
            BSFixedString spropName;
            Variable kpropValue;
            if (it.pCurrent)
            {
                spropName = it.pCurrent->key;
                kpropValue = it.pCurrent->value;
            }

            PropertyTypeInfo kpropInfo;
            BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> kactualObjType;
            const char* pName = spropName.QString();
            if (!GetProperty(pobjType, pName, kactualObjType, kpropInfo))
            {
                char swarningText[1024];
                const char* pPropStr = spropName.QString();
                const char* pObjStr = pobjType->sName.QString();
                BSsprintf(swarningText, sizeof(swarningText), &DAT_14307ddc0, pObjStr, pPropStr);
                rkErrorLogger.PostError(swarningText, ErrorLogger::kWarning);
                arObj->DecrementPropInitCounter();
            }
            else do
            {
                if (kpropInfo.unknown018 == 1)
                {
                    char swarningText[1024];
                    BSsprintf(swarningText, sizeof(swarningText), &DAT_14307ddf8, spropName.QString(), pobjType->sName.QString());
                    rkErrorLogger.PostError(swarningText, ErrorLogger::kWarning);
                    arObj->DecrementPropInitCounter();
                    break;
                }
                // Q14: member-wise pointer copy keeps TypeInfo as a scalar load in ksourceType
                TypeInfo ksourceType;
                ksourceType.uData.pComplexTypeInfo = kpropInfo.kSourceType.uData.pComplexTypeInfo;
                TypeInfo kdestType = kpropValue.VarType;
                bool bMatched = kdestType == ksourceType;
                if (!bMatched)
                {
                    if (ksourceType.GetRawType() == TypeInfo::kRawTypeObject && kdestType.GetRawType() == TypeInfo::kRawTypeObject)
                    {
                        const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& ksrcObj = kpropValue.AsObjectReference();
                        BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> kdestObj;
                        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spdestTypeInfo(ksourceType.GetObjectTypeInfo());
                        bMatched = CastObject(ksrcObj, spdestTypeInfo, kdestObj);
                        if (bMatched)
                        {
                            kpropValue.FromObject(kdestObj, spdestTypeInfo);
                        }
                    }
                }

                if (!bMatched)
                {
                    char swarningText[1024];
                    BSsprintf(swarningText, sizeof(swarningText), &DAT_14307df30, spropName.QString(), pobjType->sName.QString());
                    rkErrorLogger.PostError(swarningText, ErrorLogger::kWarning);
                    arObj->DecrementPropInitCounter();
                    break;
                }
                else if (kpropInfo.iVariableIndex != 0xFFFFFFFFu)
                {
                    if (arObj->QValid())
                    {
                        arObj->GetVariableViaIndex(static_cast<uint32_t>(kpropInfo.iVariableIndex)) = kpropValue;
                        arObj->DecrementPropInitCounter();
                        break;
                    }
                    else
                    {
                        char serrorText[1024];
                        BSsprintf(serrorText, sizeof(serrorText), &DAT_14307de40, spropName.QString(), pobjType->sName.QString());
                        rkErrorLogger.PostError(serrorText, ErrorLogger::kError);
                        arObj->DecrementPropInitCounter();
                        break;
                    }
                }
                else
                {
                    BSScrapArray<Variable> akArgs(1);
                    akArgs[0] = kpropValue;
                    BSTSmartPointer<Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> prawQueryInfo(new Internal::RawFuncCallQuery(pobjType, spropName, kvarSelf, akArgs));
                    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> pstack;
                    CreateStack(Stack::kStackType1, BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>(0), BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>(0), pstack);
                    if (!pstack || !QueueFunctionCall(pstack.pPtr, prawQueryInfo))
                    {
                        char swarningText[1024];
                        BSsprintf(swarningText, sizeof(swarningText), &DAT_14307deb0, spropName.QString(), pobjType->sName.QString());
                        rkErrorLogger.PostError(swarningText, ErrorLogger::kError);
                        arObj->DecrementPropInitCounter();
                        CleanUpStack(pstack.pPtr);
                    }
                }
            } while (false);
        }

        for (uint32_t i = 0; i < auiNonConvertedProperties; ++i)
            arObj->DecrementPropInitCounter();

        if (!(arObj->uiRemainingPropsToInit > 0) && abRunInitAfter)
            CallOnInit(arObj);

        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_142739230
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
