// src/f4staging/f4blk_141400000_5_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x141405770
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141405770 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T> class NiPointer
{
public:
    NiPointer(const NiPointer& aRhs)
    {
        T* pObject = aRhs.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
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
    virtual bool IsBoundObject() const;

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (NiPoint3A)
class NiPoint3A : public NiPoint3
{
public:
    float w;
};

// src: PC_PDB_2019 (OBJ_REFR)
struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    void* pObjectReference;
};

class TESObjectCELL;

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char pad030[0x88];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class BGSKeyword;
class BGSListForm;
class TESBoundObject;

// The allocator block of an array, cleared on construction.
template <class Allocator> class BSTArrayAllocatorBlock : public Allocator
{
public:
    BSTArrayAllocatorBlock()
    {
        this->heap = 0;
        this->data = 0;
        this->capacity = 0;
    }
};

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator> class BSTArray : public BSTArrayAllocatorBlock<Allocator>, public BSTArrayBase
{
public:
    BSTArray(uint32_t auiReserve)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        InitialReserve(kFunctor, auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->data)
        {
            T* pItem = static_cast<T*>(this->data);
            uint32_t uiSize = size;
            for (uint32_t i = 0; i < uiSize; ++i)
                pItem[i].~T();
            Allocator::Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    void push_back(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        T* pItem = static_cast<T*>(this->data) + uiIndex;
        if (pItem)
            *pItem = arItem;
    }

    template <class U> uint32_t Add(U aItem);
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    bool CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius(const BSScrapArray<TESBoundObject*>& arObjects, const NiPoint3& arCenter,
                                                              float afRadius, BSScrapArray<NiPointer<TESObjectREFR> >& arRefsOut) const;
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

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    TypeInfo() : uiData(0) {}
    TypeInfo(const TypeInfo& arType) : uiData(arType.uiData) {}

    union
    {
        uint32_t eRawType;
        uintptr_t uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    Variable() : varType()
    {
        varType.eRawType = 0;
        value.p = 0;
    }


    void Swap(Variable& arOther)
    {
        TypeInfo kType(arOther.varType);
        arOther.varType = varType;
        varType = kType;
        void* pValue = arOther.value.p;
        arOther.value.p = value.p;
        value.p = pValue;
    }

    void ChangeType(const TypeInfo& arType)
    {
        Variable kNew;
        kNew.varType = arType;
        Swap(kNew);
        kNew.Cleanup();
    }

    TypeInfo varType;
    union
    {
        int i;
        void* p;
    } value;

private:
    void Cleanup();
};

// src: PC_PDB_2019 (BSScript::ArrayWrapper)
template <class T> class ArrayWrapper
{
public:
    ArrayWrapper(IVirtualMachine& arVM) { kWrappedVar.ChangeType(QTypeInfo(arVM)); }

    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
    template <class Allocator> void ReplaceArray(const BSTArray<T, Allocator>& arArray, IVirtualMachine& arVM);

    Variable kWrappedVar;
};
} // namespace BSScript

// Gathers every bound object of a form list into the object array.
struct BoundObjectListCollector
{
    BSScrapArray<TESBoundObject*>* pObjects;
};

// BGSListForm::ForEachInList with the bound-object-gathering visitor.
void FUN_14141d9d0(BGSListForm* apList, BoundObjectListCollector& arVisitor);

extern TES* DAT_145aa4288;
extern const char DAT_142da8288[];

namespace GameScript
{
// src: PC_PDB_2019 0x141405770
BSScript::ArrayWrapper<TESObjectREFR*> mem_ObjectReference_FindAllReferencesOfType(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                                                                                    TESObjectREFR* apSelf, TESForm* arg1, float arg2)
{
    BSScript::ArrayWrapper<TESObjectREFR*> kResult(*apVM);
    if (arg1 && (arg1->IsBoundObject() || arg1->cFormType == 0x5e))
    {
        BSScrapArray<TESBoundObject*> objectA(16);
        if (arg1->IsBoundObject())
        {
            objectA.push_back(reinterpret_cast<TESBoundObject*>(arg1));
        }
        else
        {
            BoundObjectListCollector kVisitor = {&objectA};
            FUN_14141d9d0(reinterpret_cast<BGSListForm*>(arg1), kVisitor);
        }
        if (objectA.size)
        {
            BSScrapArray<NiPointer<TESObjectREFR> > temparray(128);
            if (DAT_145aa4288->CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius(objectA, apSelf->data.Location, arg2, temparray))
            {
                BSScrapArray<TESObjectREFR*> outrefA(temparray.size);
                for (uint32_t i = 0; i < temparray.size; ++i)
                    outrefA.Add(temparray[i]);
                kResult.ReplaceArray(outrefA, *apVM);
            }
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142da8288), auiStackID, BSScript::Severity_Error);
    }
    return kResult;
}
} // namespace GameScript
}   // namespace f4m_141405770
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141405b00
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141405b00 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T> class NiPointer
{
public:
    NiPointer(const NiPointer& aRhs)
    {
        T* pObject = aRhs.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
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
    virtual bool IsBoundObject() const;

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (NiPoint3A)
class NiPoint3A : public NiPoint3
{
public:
    float w;
};

// src: PC_PDB_2019 (OBJ_REFR)
struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    void* pObjectReference;
};

class TESObjectCELL;

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char pad030[0x88];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class BGSKeyword;
class BGSListForm;

// The allocator block of an array, cleared on construction.
template <class Allocator> class BSTArrayAllocatorBlock : public Allocator
{
public:
    BSTArrayAllocatorBlock()
    {
        this->heap = 0;
        this->data = 0;
        this->capacity = 0;
    }
};

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator> class BSTArray : public BSTArrayAllocatorBlock<Allocator>, public BSTArrayBase
{
public:
    BSTArray(uint32_t auiReserve)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        InitialReserve(kFunctor, auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->data)
        {
            T* pItem = static_cast<T*>(this->data);
            uint32_t uiSize = size;
            for (uint32_t i = 0; i < uiSize; ++i)
                pItem[i].~T();
            Allocator::Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    void push_back(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        T* pItem = static_cast<T*>(this->data) + uiIndex;
        if (pItem)
            *pItem = arItem;
    }

    template <class U> uint32_t Add(U aItem);
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    bool CollectAllReferencesWithKeywordsWithinRadius(const BSScrapArray<BGSKeyword*>& arKeywords, const NiPoint3& arCenter, float afRadius,
                                                      BSScrapArray<NiPointer<TESObjectREFR> >& arRefsOut) const;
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

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    TypeInfo() : uiData(0) {}
    TypeInfo(const TypeInfo& arType) : uiData(arType.uiData) {}

    union
    {
        uint32_t eRawType;
        uintptr_t uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    Variable() : varType()
    {
        varType.eRawType = 0;
        value.p = 0;
    }


    void Swap(Variable& arOther)
    {
        TypeInfo kType(arOther.varType);
        arOther.varType = varType;
        varType = kType;
        void* pValue = arOther.value.p;
        arOther.value.p = value.p;
        value.p = pValue;
    }

    void ChangeType(const TypeInfo& arType)
    {
        Variable kNew;
        kNew.varType = arType;
        Swap(kNew);
        kNew.Cleanup();
    }

    TypeInfo varType;
    union
    {
        int i;
        void* p;
    } value;

private:
    void Cleanup();
};

// src: PC_PDB_2019 (BSScript::ArrayWrapper)
template <class T> class ArrayWrapper
{
public:
    ArrayWrapper(IVirtualMachine& arVM) { kWrappedVar.ChangeType(QTypeInfo(arVM)); }

    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
    template <class Allocator> void ReplaceArray(const BSTArray<T, Allocator>& arArray, IVirtualMachine& arVM);

    Variable kWrappedVar;
};
} // namespace BSScript

// Gathers every keyword of a form list into the keyword array.
struct KeywordListCollector
{
    BSScrapArray<BGSKeyword*>* pKeywords;
};

// BGSListForm::ForEachInList with the keyword-gathering visitor.
void FUN_14141d8c0(BGSListForm* apList, KeywordListCollector& arVisitor);

extern TES* DAT_145aa4288;
extern const char DAT_142da82c8[];

namespace GameScript
{
// src: PC_PDB_2019 0x141405b00
BSScript::ArrayWrapper<TESObjectREFR*> mem_ObjectReference_FindAllReferencesWithKeyword(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                                                                                         TESObjectREFR* apSelf, TESForm* arg1, float arg2)
{
    BSScript::ArrayWrapper<TESObjectREFR*> kResult(*apVM);
    if (arg1 && (arg1->cFormType == 4 || arg1->cFormType == 0x5e))
    {
        BSScrapArray<BGSKeyword*> keywordA(16);
        if (arg1->cFormType == 4)
        {
            keywordA.push_back(reinterpret_cast<BGSKeyword*>(arg1));
        }
        else
        {
            KeywordListCollector kVisitor = {&keywordA};
            FUN_14141d8c0(reinterpret_cast<BGSListForm*>(arg1), kVisitor);
        }
        if (keywordA.size)
        {
            BSScrapArray<NiPointer<TESObjectREFR> > temparray(128);
            if (DAT_145aa4288->CollectAllReferencesWithKeywordsWithinRadius(keywordA, apSelf->data.Location, arg2, temparray))
            {
                BSScrapArray<TESObjectREFR*> outrefA(temparray.size);
                for (uint32_t i = 0; i < temparray.size; ++i)
                    outrefA.Add(temparray[i]);
                kResult.ReplaceArray(outrefA, *apVM);
            }
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142da82c8), auiStackID, BSScript::Severity_Error);
    }
    return kResult;
}
} // namespace GameScript
}   // namespace f4m_141405b00
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
