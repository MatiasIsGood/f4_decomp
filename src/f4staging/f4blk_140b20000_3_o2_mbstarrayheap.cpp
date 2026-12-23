// src/f4staging/f4blk_140b20000_3_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140b23b60
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140b23b60 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name, parameters and captures; class, struct, member and layout of the stand-in types;
// untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

// src: PDB 1.10.155 (base; the size, 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    uint8_t unknown004[0x24];
};

// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

class TESObjectMISC : public TESBoundObject
{
};

// src: PDB 1.10.155 (members, the member at 0x0 and the nested class Stack)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        ExtraDataList& QExtra() const { return *spExtra.pPtr; }

        uint8_t unknown000[0x18];
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;
    };

    TESBoundObject* pObject;  // 00
    uint8_t unknown008[0x8];
};

class BGSKeyword
{
};

class ExamineMenu;

template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the count and the iterator range)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size); }
};

// src: PDB 1.10.155 (class; the instance pointer at 0x1458cf080)
class TESDataHandler
{
public:
    uint8_t unknown000[0xde8];
    BSTArray<TESForm*, BSTArrayHeapAllocator> pFormArrayA;
};

extern TESDataHandler* DAT_1458cf080;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// It is the inner lambda of this function, at namespace scope; its call operator is declared only: it runs only inside the declared-only FUN_140b23c50 instance below.
// src: PDB 1.10.155 (the captured locals' names)
struct ModListInnerVisit
{
    const BGSInventoryItem& arItem;
    const BGSKeyword*& pkeyword;
    TESBoundObject*& apObj;
    const BGSInventoryItem::Stack*& pstack;
    ExamineMenu* const& __this;

    ModListInnerVisit(const BGSInventoryItem& aItem, const BGSKeyword*& aKeyword, TESBoundObject*& aObj, const BGSInventoryItem::Stack*& aStack, ExamineMenu* const& aThis)
        : arItem(aItem), pkeyword(aKeyword), apObj(aObj), pstack(aStack), __this(aThis) {}

    BSContainer::ForEachResult operator()(TESForm* apForm) const;
};

// The outer lambda of ExamineMenu::BuildPossibleModList, written out as the closure the compiler generates (its captures and its call operator)
// because the checker binds only placeholders; the target below is its call operator's body.
// src: PDB 1.10.155 (the captured locals' names)
struct ModListOuterVisit
{
    const BGSKeyword*& pkeyword;
    TESBoundObject*& apObj;
    const BGSInventoryItem::Stack*& pstack;
    ExamineMenu* __this;
};

// FUN_140b23c50 (src: PDB 1.10.155): the inner lambda's call operator, declared only; the shared map has no name for it.
__declspec(noalias) BSContainer::ForEachResult FUN_140b23c50(const ModListInnerVisit& arFunc, TESForm* apForm);

BSContainer::ForEachResult FUN_140b23b60(const ModListOuterVisit& arVisit, const BGSInventoryItem& arItem)
{
    if (arItem.pObject && arItem.pObject->cFormType == 0x23)
    {
        const ModListInnerVisit innerVisit(arItem, arVisit.pkeyword, arVisit.apObj, arVisit.pstack, arVisit.__this);
        for (TESForm* pForm : DAT_1458cf080->pFormArrayA)
        {
            if (pForm && FUN_140b23c50(innerVisit, pForm) == BSContainer::Stop) break;
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140b23b60
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140b23c50
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140b23c50 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name, parameters and captures; class, struct, member and layout of the stand-in types;
// untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

// src: PDB 1.10.155 (base; the size, 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    uint8_t unknown004[0x24];
};

// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (class)
class TESObjectMISC : public TESBoundObject
{
};

// src: PDB 1.10.155 (members, the member at 0x0 and the nested class Stack)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        ExtraDataList& QExtra() const { return *spExtra.pPtr; }

        uint8_t unknown000[0x18];
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;
    };

    TESBoundObject* pObject;  // 00
    uint8_t unknown008[0x8];
};

// src: PC_PDB_2019 0x140569070 (GetTypedKeywordByIndex); src: PDB 1.10.155 (the KeywordType enumeration)
class BGSKeyword
{
public:
    enum KeywordType
    {
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, unsigned short ausIndex);
};

// src: PDB 1.10.155 (the member and GetKeyword's body through GetTypedKeywordByIndex)
template <int TKeywordKind>
class BGSTypedKeywordValue
{
public:
    BGSKeyword* GetKeyword() const { return BGSKeyword::GetTypedKeywordByIndex(static_cast<BGSKeyword::KeywordType>(TKeywordKind), KeywordIndex); }

    unsigned short KeywordIndex;
};

namespace BGSMod
{
    namespace Attachment
    {
        // src: PC_PDB_2019 0x1402f1dd0, 0x1402f1b70; src: PDB 1.10.155 (the base and the members at 0xc0)
        class Mod : public TESForm
        {
        public:
            TESObjectMISC* GetLooseMod() const;
            bool CanBeUsedOnForm(TESForm* apForm, const ExtraDataList& arExtraData) const;

            uint8_t unknown020[0xa0];
            BGSTypedKeywordValue<2> pAttachPoint;
        };
    }
}

// src: PDB 1.10.155 (class and members)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the count and the iterator range)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size); }

    template <class TFirst, class TSecond, class TThird>
    unsigned int Add(TFirst aFirst, TSecond aSecond, TThird aThird);
};

// src: PDB 1.10.155 (the nested struct and its first member; the member at 0x2d0)
class WorkbenchMenuBase
{
public:
    struct ModChoiceData
    {
        BGSMod::Attachment::Mod* pMod;
        uint8_t unknown008[0x30];
    };

    uint8_t unknown000[0x2d0];
    BSTArray<ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;
};

// src: PDB 1.10.155 (class and base)
class ExamineMenu : public WorkbenchMenuBase
{
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda inside the outer lambda of ExamineMenu::BuildPossibleModList: its captures in their order and its call operator)
class lambda_b6ecc8c14dd810a7027d9a7acd22016e
{
public:
    BSContainer::ForEachResult operator()(TESForm* apForm) const;

    const BGSInventoryItem& arItem;
    const BGSKeyword*& pkeyword;
    TESBoundObject*& apObj;
    const BGSInventoryItem::Stack*& pstack;
    ExamineMenu* const& __this;
};

// src: PDB 1.10.155 0x140b23c50 (the lambda's call operator)
BSContainer::ForEachResult lambda_b6ecc8c14dd810a7027d9a7acd22016e::operator()(TESForm* apForm) const
{
    if (!apForm) return BSContainer::Continue;

    BGSMod::Attachment::Mod* pMod = static_cast<BGSMod::Attachment::Mod*>(apForm);
    TESBoundObject* pObject = arItem.pObject;  // Q14: the item's object, kept for the bytes (the PDB lists no such local)
    if (pMod->GetLooseMod() != pObject) return BSContainer::Continue;
    if (pMod->pAttachPoint.GetKeyword() != pkeyword) return BSContainer::Continue;
    if (!pMod->CanBeUsedOnForm(apObj, pstack->QExtra())) return BSContainer::Continue;

    ExamineMenu* pMenu = __this;
    for (BSTArrayConstIterator<WorkbenchMenuBase::ModChoiceData> iter = pMenu->ModChoiceArray.begin(), iterEnd = pMenu->ModChoiceArray.end(); iter != iterEnd; ++iter) if ((*iter).pMod == pMod) return BSContainer::Continue;
    pMenu->ModChoiceArray.Add(nullptr, pMod, static_cast<unsigned char>(1));
    return BSContainer::Continue;
}
}   // namespace f4m_140b23c50
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
