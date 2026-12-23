// src/f4staging/f4blk_141400000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141408030
namespace f4m_141408030 {
// src: PC_PDB_2019 0x141408030

struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BaseExtraList {
public:
    bool HasExtra(unsigned char type) const;
    void* unk00;
    void* unk08;
};

struct ExtraDataList {
    char unk00[0x08];
    BaseExtraList list;
    char unk18[0x08];
    BSReadWriteLock lock;
};

template <int A, int B>
class BSUntypedPointerHandle {
public:
    unsigned int value;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
    Handle handle;
};

class TESForm;

class TESObjectREFR {
public:
    char unk00[0x100];
    ExtraDataList* extraList;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

namespace BSScript {
    class IVirtualMachine;
    namespace ErrorLogger {
        enum Severity {
            SEVERITY_ERROR = 2
        };
    }
}

namespace RadioManager {
    float GetPlayerDistanceToTransmitter(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle);
}

namespace GameScript {
    void LogFormError(const TESForm* form, const char* msg, BSScript::IVirtualMachine* vm,
                      unsigned int stackID, BSScript::ErrorLogger::Severity severity);
}

extern float DAT_142c48d68;

float mem_ObjectReference_GetTransmitterDistance(BSScript::IVirtualMachine* vm, unsigned int stackID, TESObjectREFR* ref) {
    bool has = false;
    {
        ExtraDataList* extra = ref->extraList;
        BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> lock(extra->lock);
        has = extra->list.HasExtra(0x64);
    }
    if (!has) {
        {
            ExtraDataList* extra = ref->extraList;
            BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> lock(extra->lock);
            has = extra->list.HasExtra(0x82);
        }
        if (!has) {
            GameScript::LogFormError(reinterpret_cast<const TESForm*>(ref), "is not a radio transmitter",
                                     vm, stackID, BSScript::ErrorLogger::SEVERITY_ERROR);
            return DAT_142c48d68;
        }
    }
    return RadioManager::GetPlayerDistanceToTransmitter(ref->GetHandle());
}
}   // namespace f4m_141408030

// @f4 0x1414081d0
namespace f4m_1414081d0 {
class TESObjectREFR;

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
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

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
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
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

namespace GameScript
{
bool DirectLOSToTarget(const TESObjectREFR* apSource, const BSFixedString& arSourceNode, TESObjectREFR* apTarget, const BSFixedString& arTargetNode, bool& abResult);
} // namespace GameScript

// GameScript::`anonymous namespace'::mem_ObjectReference_HasDirectLOS
// src: PC_PDB_2019 0x1414081d0
bool FUN_1414081d0(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, TESObjectREFR* arg1, const BSFixedString& arg2, const BSFixedString& arg3)
{
    bool bResult = false;
    if (arg1)
    {
        bool btemp = false;
        bResult = GameScript::DirectLOSToTarget(apSelf, arg2, arg1, arg3, btemp);
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot request LOS to a None object"), auiStackID, BSScript::Severity_Error);
    }
    return bResult;
}
}   // namespace f4m_1414081d0

// @f4 0x141408290
namespace f4m_141408290 {
class BGSKeyword;
class TBO_InstanceData;
class TESContainer;

// src: PC_PDB_2019 (BSTObjectArenaScrapAllocBase)
class BSTObjectArenaScrapAllocBase
{
public:
    void* pScrapHeap;
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAlloc)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
};

// src: PC_PDB_2019 (BSTObjectArena<const BGSKeyword*,BSTObjectArenaScrapAlloc,32>)
template <class T, class Allocator, int N> class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    struct Iterator
    {
        Iterator(const Iterator& aRhs) : pCurrPos(aRhs.pCurrPos), pCurrPage(aRhs.pCurrPage) {}

        bool operator!=(const Iterator& aRhs) const { return pCurrPos != aRhs.pCurrPos; }
        T& operator*() const { return *pCurrPos; }
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= pCurrPage->kItems + N)
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = pCurrPage->kItems;
            }
            return *this;
        }

    private:
        friend class BSTObjectArena;
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        T* pCurrPos;
        Page* pCurrPage;
    };

    Iterator begin() const
    {
        return (pCurrHeadPos == pCurrAddPos) ? end() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= reinterpret_cast<char*>(pCurr->kItems + N) && pCurr->pNext)
            pPos = reinterpret_cast<char*>(pCurr->pNext->kItems);
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<const BGSKeyword*, BSTObjectArenaScrapAlloc, 32> KeywordArena;

// src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    static BGSInventoryItem& GetScratchItem();
};

// src: PC_PDB_2019 (BGSInventoryList)
class BGSInventoryList
{
public:
    char pad000[0x58];
    char kData[0x20];
    BSReadWriteLock kLock;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    char pad000[0x50];
    IKeywordFormBase kKeywordFormBase;
    char pad058[0xa0];
    BGSInventoryList* pInventoryList;
};

namespace GameScript
{
// src: PC_PDB_2019 (GameScript::RefrOrInventoryObj)
class RefrOrInventoryObj
{
public:
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    unsigned short usUniqueID;
};
} // namespace GameScript

// Tests each keyword against an inventory stack.  src: reasoned (HasKeywordsImpl visitor lambda)
struct HasStackKeywordsVisitor
{
    bool* pRetVal;
    const KeywordArena* pKeywords;
};

// Visits only the stack with the given unique ID.  src: reasoned (HasKeywordsImpl visitor lambda)
struct UniqueStackVisitor
{
    unsigned short usUniqueID;
    HasStackKeywordsVisitor* pVisitor;
};

// Visits the stacks of a container's scratch item.  src: reasoned (HasKeywordsImpl visitor lambda)
struct ScratchItemVisitor
{
    BGSInventoryItem* pItem;
    UniqueStackVisitor* pVisitor;
};

TESContainer* FUN_1404011f0(TESObjectREFR* apRef);
void FUN_14141ca60(void* apItems, UniqueStackVisitor* apVisitor);
void FUN_14141d4d0(TESContainer* apContainer, ScratchItemVisitor* apVisitor);

// Runs the visitor on the one inventory stack of apContainer that has the given unique ID.  A reference with an
// inventory list is walked under the list's read lock; one without a list yet is walked through the scratch item of
// its base container.  src: reasoned
inline void VisitUniqueStack(TESObjectREFR* apContainer, unsigned short ausUniqueID, HasStackKeywordsVisitor& arVisitor)
{
    BGSInventoryList* pList = apContainer->pInventoryList;
    UniqueStackVisitor kStackVisitor = {ausUniqueID, &arVisitor};
    if (pList)
    {
        BSAutoReadLock kLock(&pList->kLock);
        FUN_14141ca60(pList->kData, &kStackVisitor);
    }
    else
    {
        TESContainer* pBaseContainer = FUN_1404011f0(apContainer);
        if (pBaseContainer)
        {
            ScratchItemVisitor kScratchVisitor = {&BGSInventoryItem::GetScratchItem(), &kStackVisitor};
            FUN_14141d4d0(pBaseContainer, &kScratchVisitor);
        }
    }
}

namespace GameScript
{
namespace
{
// True when the tested object has one of the keywords: a placed reference is asked directly, keyword by keyword; an
// inventory object is looked up as a stack of its container.
// src: PC_PDB_2019 0x141408290
bool HasKeywordsImpl(const RefrOrInventoryObj& aRefrToTest, const KeywordArena& aKeywords)
{
    bool retVal = false;
    TESObjectREFR* pRef = aRefrToTest.pRef;
    if (pRef)
    {
        for (KeywordArena::Iterator kIter = aKeywords.begin(), kEnd = aKeywords.end(); kIter != kEnd; ++kIter)
        {
            retVal = pRef->kKeywordFormBase.HasKeyword(*kIter, 0);
            if (retVal)
                break;
        }
    }
    else
    {
        HasStackKeywordsVisitor kKeywordVisitor = {&retVal, &aKeywords};
        VisitUniqueStack(aRefrToTest.pContainer, aRefrToTest.usUniqueID, kKeywordVisitor);
    }
    return retVal;
}
} // namespace
} // namespace GameScript
}   // namespace f4m_141408290

// @f4 0x1414085f0
namespace f4m_1414085f0 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

class TESObjectREFR;
class BGSKeyword;

namespace GameScript
{
// src: PC_PDB_2019 (GameScript::RefrOrInventoryObj)
struct RefrOrInventoryObj
{
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    unsigned short usUniqueID;
};
} // namespace GameScript

// src: PC_PDB_2019 (BSTObjectArenaScrapAllocBase)
class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();

    void* pScrapHeap;
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAlloc)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiSize) const;
};

// src: PC_PDB_2019 (BSTObjectArena<const BGSKeyword*,BSTObjectArenaScrapAlloc,32>)
template <class T, class Allocator, int N> class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pAllocPage(0), pFreeEntry(0), pNextEntry(0), pFirstPage(0), uiSize(0) {}
    ~BSTObjectArena();

    void push_back(const T& arItem)
    {
        T* pEntry = AllocateEntry();
        if (pEntry)
            *pEntry = arItem;
    }

    T* AllocateEntry()
    {
        T* pEntry;
        if (pNextEntry == pFreeEntry)
        {
            Page* pPage = static_cast<Page*>(this->Allocate(sizeof(Page)));
            if (pPage)
            {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
            }
            else
            {
                pPage = 0;
            }
            pAllocPage = pPage;
            if (!pFirstPage)
                pFirstPage = pPage;
            pEntry = pPage->kItems;
        }
        else
        {
            pEntry = pNextEntry;
        }
        ++uiSize;
        pNextEntry = pEntry + 1;
        return pEntry;
    }

    Page* pHead;
    Page** ppTail;
    Page* pAllocPage;
    T* pFreeEntry;
    T* pNextEntry;
    Page* pFirstPage;
    unsigned int uiSize;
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

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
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
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript


namespace GameScript
{
bool FUN_141408290(RefrOrInventoryObj* apSelf, const BSTObjectArena<const BGSKeyword*, BSTObjectArenaScrapAlloc, 32>& arKeywords);

// src: PC_PDB_2019 0x1414085f0
bool mem_ObjectReference_HasKeyword(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, RefrOrInventoryObj* apSelf, BGSKeyword* arg1)
{
    bool bResult = false;
    if (arg1)
    {
        BSTObjectArena<const BGSKeyword*, BSTObjectArenaScrapAlloc, 32> keywords;
        keywords.push_back(arg1);
        bResult = FUN_141408290(apSelf, keywords);
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot check for a None keyword"), auiStackID, BSScript::Severity_Error);
    }
    return bResult;
}
} // namespace GameScript
}   // namespace f4m_1414085f0

// @f4 0x141408740
namespace f4m_141408740 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace GameScript
{
struct RefrOrInventoryObj;
}
class BGSKeyword;
class BGSListForm;

// src: PC_PDB_2019 (BSTObjectArenaScrapAllocBase)
class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();

    void* pScrapHeap;
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAlloc)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiSize) const;
};

// src: PC_PDB_2019 (BSTObjectArena<const BGSKeyword*,BSTObjectArenaScrapAlloc,32>)
template <class T, class Allocator, int N> class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pAllocPage(0), pFreeEntry(0), pNextEntry(0), pFirstPage(0), uiSize(0) {}
    ~BSTObjectArena();

    Page* pHead;
    Page** ppTail;
    Page* pAllocPage;
    T* pFreeEntry;
    T* pNextEntry;
    Page* pFirstPage;
    unsigned int uiSize;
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

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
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
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

// Collects the keywords of a form list into an arena.
struct CollectKeywordsFunctor
{
    BSTObjectArena<const BGSKeyword*, BSTObjectArenaScrapAlloc, 32>* pKeywords;
};

void FUN_14141d800(BGSListForm* apList, CollectKeywordsFunctor& arFunctor);
bool FUN_141408290(const GameScript::RefrOrInventoryObj& arObject, const BSTObjectArena<const BGSKeyword*, BSTObjectArenaScrapAlloc, 32>& arKeywords);

namespace GameScript
{
// src: PC_PDB_2019 0x141408740
bool mem_ObjectReference_HasKeywordInFormList(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, RefrOrInventoryObj* apSelf, BGSListForm* arg1)
{
    bool bResult = false;
    if (arg1)
    {
        BSTObjectArena<const BGSKeyword*, BSTObjectArenaScrapAlloc, 32> keywords;
        CollectKeywordsFunctor kCollector;
        kCollector.pKeywords = &keywords;
        FUN_14141d800(arg1, kCollector);
        bResult = keywords.uiSize > 0 && FUN_141408290(*apSelf, keywords);
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot check for keywords in a None form list"), auiStackID, BSScript::Severity_Error);
    }
    return bResult;
}
} // namespace GameScript
}   // namespace f4m_141408740

// @f4 0x1414088c0
namespace f4m_1414088c0 {
class NiAVObject;

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestScenegraph, bool abTestCollision);
};

namespace BSScript {

class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMsg) const = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(T aValue) : Value(aValue) {}
    virtual void GetErrorMsg(BSFixedString& arMsg) const;

    T Value;
    BSFixedString CachedMsg;
};

}

class IVirtualMachine
{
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
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void PostError(const ICachedErrorMessage& arMsg, unsigned int auiStackID, int aeSeverity);
};

}

class TESObjectREFR
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiAVObject* Get3D() const;
};

extern const char DAT_142da8640[];

// src: PC_PDB_2019 0x1414088c0 (GameScript::`anonymous namespace'::mem_ObjectReference_HasNode)
bool FUN_1414088c0(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, const BSFixedString& arg1)
{
    bool result = false;
    NiAVObject* p3D = apSelf->Get3D();
    if (p3D)
        result = BSUtilities::GetObjectByName(p3D, arg1, true, true) != 0;
    else
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142da8640), auiStackID, 2);
    return result;
}
}   // namespace f4m_1414088c0

// @f4 0x141408990
namespace f4m_141408990 {
class BGSLocationRefType;

// src: PC_PDB_2019 0x140480d10
class TESObjectREFR
{
public:
    bool HasLocationRefType(BGSLocationRefType* locationRefType) const;
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const void* entry;
};

namespace BSScript
{
class ErrorLogger
{
public:
    enum Severity
    {
        kError = 2
    };
};

// src: PC_PDB_2019 0x14270a120
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& text) const = 0;
};

namespace Internal
{
// src: RTTI
template <class Message>
class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    explicit CachedErrorMessageImpl(Message text) : message(text), cachedMessage() {}

    void GetErrorMsg(BSFixedString& text) const override;

private:
    Message message;
    mutable BSFixedString cachedMessage;
};
}

// src: RTTI
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();

private:
    // Virtual slots preceding the cached error logging methods.
    virtual void UnidentifiedSlot01();
    virtual void UnidentifiedSlot02();
    virtual void UnidentifiedSlot03();
    virtual void UnidentifiedSlot04();
    virtual void UnidentifiedSlot05();
    virtual void UnidentifiedSlot06();
    virtual void UnidentifiedSlot07();
    virtual void UnidentifiedSlot08();
    virtual void UnidentifiedSlot09();
    virtual void UnidentifiedSlot10();
    virtual void UnidentifiedSlot11();
    virtual void UnidentifiedSlot12();
    virtual void UnidentifiedSlot13();
    virtual void UnidentifiedSlot14();
    virtual void UnidentifiedSlot15();
    virtual void UnidentifiedSlot16();
    virtual void UnidentifiedSlot17();
    virtual void UnidentifiedSlot18();
    virtual void UnidentifiedSlot19();
    virtual void UnidentifiedSlot20();
    virtual void UnidentifiedSlot21();
    virtual void UnidentifiedSlot22();
    virtual void UnidentifiedSlot23();
    virtual void UnidentifiedSlot24();
    virtual void UnidentifiedSlot25();
    virtual void UnidentifiedSlot26();
    virtual void UnidentifiedSlot27();
    virtual void UnidentifiedSlot28();
    virtual void UnidentifiedSlot29();
    virtual void UnidentifiedSlot30();
    virtual void UnidentifiedSlot31();
    virtual void UnidentifiedSlot32();
    virtual void UnidentifiedSlot33();
    virtual void UnidentifiedSlot34();
    virtual void UnidentifiedSlot35();
    virtual void UnidentifiedSlot36();
    virtual void UnidentifiedSlot37();
    virtual void UnidentifiedSlot38();
    virtual void UnidentifiedSlot39();
    virtual void UnidentifiedSlot40();
    virtual void UnidentifiedSlot41();
    virtual void UnidentifiedSlot42();
    virtual void UnidentifiedSlot43();
    virtual void UnidentifiedSlot44();
    virtual void UnidentifiedSlot45();
    virtual void UnidentifiedSlot46();
    virtual void UnidentifiedSlot47();
    virtual void UnidentifiedSlot48();
    virtual void UnidentifiedSlot49();
    virtual void UnidentifiedSlot50();
    virtual void UnidentifiedSlot51();
    virtual void UnidentifiedSlot52();
    virtual void UnidentifiedSlot53();
    virtual void UnidentifiedSlot54();
    virtual void UnidentifiedSlot55();
    virtual void UnidentifiedSlot56();
    virtual void UnidentifiedSlot57();
    virtual void UnidentifiedSlot58();
    virtual void UnidentifiedSlot59();

    // src: PC_PDB_2019 0x14273fbe0
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message,
        ErrorLogger::Severity severity) const;

public:
    // src: PC_PDB_2019 0x14273fc70
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message,
        unsigned int stackID, ErrorLogger::Severity severity) const;
};
}

// src: reasoned name from the null location reference type check
extern const char DAT_142da8688[];

namespace GameScript
{
namespace
{
// src: PC_PDB_2019 0x141408990
bool mem_ObjectReference_HasLocRefType(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
    TESObjectREFR* apSelf, BGSLocationRefType* arg1)
{
    bool hasLocationRefType = false;
    if (arg1)
        hasLocationRefType = apSelf->HasLocationRefType(arg1);

    else
    {
        BSScript::Internal::CachedErrorMessageImpl<const char*> error(DAT_142da8688);
        apVM->PostCachedErrorToLogger(error, auiStackID, BSScript::ErrorLogger::kError);
    }
    return hasLocationRefType;
}
}
}
}   // namespace f4m_141408990

// @f4 0x141408b00
namespace f4m_141408b00 {
struct BSReadWriteLock {
    uint8_t unk[8];
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* lock;
    ScopedReadLock(BSReadWriteLock* l) : lock(l) { FUN_141b10930(lock); }
    ~ScopedReadLock() { if (lock) FUN_141b10bf0(lock); }
};

struct Entry1408b00 {
    uint8_t unk00[0x18];
    uint8_t sub18[8];
};

struct Inner1408b00 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj1408b00 {
    uint8_t unk00[0x1a];
    uint8_t b1a;
    uint8_t unk1b[0xe5];
    Inner1408b00* inner100;
};

extern void FUN_140e13670(Obj1408b00* obj, uint32_t a);
extern Entry1408b00* FUN_140080680(void* sub, uint8_t key);
extern void FUN_140c63910(void* sub, uint32_t a);

// src: PC_PDB_2019 0x141408b00
void fn_141408b00(void* a1, void* a2, Obj1408b00* arg3) {
    Obj1408b00* obj = (arg3->b1a == 0x41) ? arg3 : 0;
    if (obj) {
        FUN_140e13670(obj, 0);
        return;
    }
    Inner1408b00* inner = arg3->inner100;
    Entry1408b00* e;
    {
        ScopedReadLock guard(&inner->lock20);
        e = FUN_140080680(inner->sub8, 0x31);
    }
    if (e && e->sub18) {
        FUN_140c63910(e->sub18, 0);
    }
}
}   // namespace f4m_141408b00
