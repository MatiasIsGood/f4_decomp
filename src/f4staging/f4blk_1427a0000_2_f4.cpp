// src/f4staging/f4blk_1427a0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1427a2120
namespace f4m_1427a2120 {
// BSTScatterTableBase<BSFixedString -> UnlinkedTypes::Function*, scrap allocator>::KillTable<lambda> as used by
// BSScript::LinkerProcessor while linking a state's functions: for every used entry the lambda converts the unlinked
// function (posting an error naming function, state and object and clearing the shared result on failure), adds the
// converted function to the linked type while the result is still good, and frees the unlinked function; then the
// entry is emptied. With abFreeMemory the entry block goes back to the scrap heap. The free counts are reset.
// No exception frame in the game: builds without /EHsc.
// Q14: KillTable's own name and CachedErrorMessageImpl<lambda_86f5c4639a23a24428b5166ae9993007>'s vtable carry VC2012
// lambda hashes (they depend on the source path), so the table is a stand-in with a FUN_ placeholder member and a
// novtable stand-in installs extern DAT_143083370 as the vptr (user OK 2026-12-03). The lambda body is __forceinline
// (the game inlines it into KillTable).

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

class ScrapHeap {
public:
    void Deallocate(void* apMemory);
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
private:
    T* ptr;
};

template <class Key, class T>
class BSTScrapHashMap;

// objects built with the thread scrap heap keep the heap pointer in the 8 bytes before them
template <class T>
inline void ScrapHeapDelete_1427a2120(T* apObject) {
    apObject->~T();
    ScrapHeap** ppBlock = reinterpret_cast<ScrapHeap**>(apObject) - 1;
    (*ppBlock)->Deallocate(ppBlock);
}

namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};

struct LinkedType {
    char pad00[0xd8];
    char kPropertyMap[0x30];   // d8: BSTScrapHashMap<BSFixedString, unsigned int>
    const BSTScrapHashMap<BSFixedString, unsigned int>* GetPropertyMap() const {
        return reinterpret_cast<const BSTScrapHashMap<BSFixedString, unsigned int>*>(kPropertyMap);
    }
};
}

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };

    template <class T>
    void PostError(const T& arFunctor, Severity aeSeverity) {
        PostCachedError(Internal::CachedErrorMessageImpl<T>(arFunctor), aeSeverity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& arError, Severity aeSeverity);
};

class IFunction {
public:
    virtual ~IFunction();
    volatile long uiRefCount;   // 08
};

namespace UnlinkedTypes {
struct Object;
class Function {
public:
    ~Function();
};
}

class IObjectProcessor {
public:
    virtual ~IObjectProcessor();
};

class LinkerProcessor : public IObjectProcessor {
    friend struct LinkStateFunctionsClosure_1427a2120;
protected:
    bool ConvertFunction(const UnlinkedTypes::Object& arObject, UnlinkedTypes::Function& arFunction, const BSFixedString& arFunctionName,
                         const BSFixedString& arStateName, const BSTScrapHashMap<BSFixedString, unsigned int>* apPropertyMap,
                         BSTSmartPointer<IFunction>& arConvertedFunction);
    bool AddFunction(const BSTSmartPointer<IFunction>& aspFunction, Internal::LinkedType& arType);

    void* pVM;                     // 08
    ErrorLogger& rErrorHandler;    // 10
};
}

extern const void* const DAT_143083370[];   // vtable of CachedErrorMessageImpl<lambda_86f5c4639a23a24428b5166ae9993007>

namespace BSScript {
// the conversion-error lambda's closure: [&arFunctionName, &arStateName, &arObject]
struct ConvertStateFunctionErrorClosure_1427a2120 {
    ConvertStateFunctionErrorClosure_1427a2120(const BSFixedString& arName, const BSFixedString& arState, const UnlinkedTypes::Object& arObj)
        : arFunctionName(arName), arStateName(arState), arObject(arObj) {}
    static const void* const* Vtable() { return DAT_143083370; }

    const BSFixedString& arFunctionName;
    const BSFixedString& arStateName;
    const UnlinkedTypes::Object& arObject;
};

// the per-function lambda's closure: [this, &arObject, &arStateName, &arLinkedType, &bResult]
struct LinkStateFunctionsClosure_1427a2120 {
    LinkerProcessor* pThis;
    const UnlinkedTypes::Object& arObject;
    const BSFixedString& arStateName;
    Internal::LinkedType& arLinkedType;
    bool& bResult;

    __forceinline void operator()(const BSFixedString& arFunctionName, UnlinkedTypes::Function* apFunction) const {
        if (apFunction) {
            BSTSmartPointer<IFunction> spFunction;
            if (!pThis->ConvertFunction(arObject, *apFunction, arFunctionName, arStateName, arLinkedType.GetPropertyMap(), spFunction)) {
                pThis->rErrorHandler.PostError(ConvertStateFunctionErrorClosure_1427a2120(arFunctionName, arStateName, arObject), ErrorLogger::kError);
                bResult = false;
            }
            if (bResult)
                pThis->AddFunction(spFunction, arLinkedType);
            ScrapHeapDelete_1427a2120(apFunction);
        }
    }
};
}

// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UnlinkedTypes::Function*, ..., BSTScatterTableScrapAllocator<...>, 8>>
struct FunctionTableEntry_1427a2120 {
    BSFixedString kKey;                          // 00
    BSScript::UnlinkedTypes::Function* pValue;   // 08
    FunctionTableEntry_1427a2120* pNext;         // 10
};

class FunctionTable_1427a2120 {
public:
    template <class F>
    void FUN_1427a2120(F& aFunctor, bool abFreeMemory);

    unsigned int uiPad00;                     // 00
    unsigned int uiCapacity;                  // 04
    unsigned int uiFree;                      // 08
    unsigned int uiLastFree;                  // 0c
    FunctionTableEntry_1427a2120* pSentinel;  // 10
    ScrapHeap* pHeap;                         // 18
    FunctionTableEntry_1427a2120* pEntries;   // 20
};

// src: PC_PDB_2019 0x1427a2120 (KillTable<lambda>)
template <>
void FunctionTable_1427a2120::FUN_1427a2120<BSScript::LinkStateFunctionsClosure_1427a2120>(BSScript::LinkStateFunctionsClosure_1427a2120& aFunctor, bool abFreeMemory) {
    if (pEntries) {
        FunctionTableEntry_1427a2120* pEntry = pEntries;
        for (unsigned int uiCount = uiCapacity; uiCount != 0; ++pEntry) {
            --uiCount;
            if (pEntry->pNext) {
                aFunctor(pEntry->kKey, pEntry->pValue);
                pEntry->pNext = 0;
                pEntry->kKey.~BSFixedString();
            }
        }
        if (abFreeMemory) {
            pHeap->Deallocate(pEntries);
            uiCapacity = 0;
            pEntries = 0;
        }
    } else {
        uiCapacity = 0;
    }
    uiFree = uiCapacity;
    uiLastFree = uiCapacity;
}
}   // namespace f4m_1427a2120
