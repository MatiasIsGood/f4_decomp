// src/f4staging/f4blk_1413a0000_a_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x1413aa6c0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1413aa6c0 {
#define BSTARRAY_SPECIAL_MEMBERS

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
            Allocator::Deallocate();
            size = 0;
        }
    }

    void push_back(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        if (uiIndex != 0xffffffff)
        {
            T* pItem = static_cast<T*>(this->data) + uiIndex;
            if (pItem)
                *pItem = arItem;
        }
    }
};

class BGSKeyword;

// src: PC_PDB_2019 (BSScrapArray)
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

// src: PC_PDB_2019 (BGSLocation)
class BGSLocation
{
public:
    static void CollectLinkedLocations(const BGSLocation& arLocation, const BGSKeyword& arKeyword, BSScrapArray<BGSLocation*>& arLocations);
};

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

namespace GameScript
{
// src: PC_PDB_2019 0x1413aa6c0
BSScript::ArrayWrapper<BGSLocation*> mem_Location_GetAllLinkedLocations(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BGSLocation* apSelf, BGSKeyword* arg1)
{
    BSScript::ArrayWrapper<BGSLocation*> kResult(*apVM);
    if (!apSelf)
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot find links to None Location"), auiStackID, BSScript::ErrorLogger::kError);
    }
    else if (!arg1)
    {
        apVM->PostErrorToLogger("Cannot find links with None Keyword", auiStackID, BSScript::ErrorLogger::kError);
    }
    else
    {
        BSScrapArray<BGSLocation*> linklocA(16);
        BGSLocation::CollectLinkedLocations(*apSelf, *arg1, linklocA);
        kResult.ReplaceArray(linklocA, *apVM);
    }
    return kResult;
}
} // namespace GameScript
}   // namespace f4m_1413aa6c0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
