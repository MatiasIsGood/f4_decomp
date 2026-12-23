// src/f4staging/f4blk_1404d0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x1404dc0c0
namespace f4m_1404dc0c0 {
class TESForm
{
public:
    char pad[0x1a];
    uint8_t formType;               // 0x1a
};

class BGSListForm
{
public:
    int GetItemIndex(const TESForm* form) const throw();
};

struct EquippedItem
{
    TESForm* item;                  // 0x00
    char pad[0x20];
};

struct ItemArray
{
    EquippedItem* data;             // 0x00
    char pad08[8];
    uint32_t size;                  // 0x10
};

struct ConditionResult
{
    float* result;                  // 0x00
    BGSListForm** list;             // 0x08
};

struct Functor_1404dc0c0
{
    const uint8_t* type;            // 0x00
    ConditionResult** captured;     // 0x08
};

struct Visitor_1404dc0c0
{
    const uint8_t* type;
    ConditionResult** captured;

    int operator()(const EquippedItem* it) const
    {
        if (it->item->formType == *type)
        {
            ConditionResult* c = *captured;
            BGSListForm* list = *c->list;
            int index = list->GetItemIndex(it->item);
            float value = index >= 0 ? 1.0f : 0.0f;
            *c->result = value;
            return value <= 0.0f;
        }
        return 1;
    }
};

int FUN_1404dc0c0(const ItemArray* array, const Visitor_1404dc0c0* functor)
{
    const EquippedItem* it = array->size == 0 ? 0 : array->data;
    const EquippedItem* last = array->size == 0 ? 0 : array->data + array->size;
    int result = 1;
    for (; it != last; ++it)
    {
        result = (*functor)(it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1404dc0c0

// @f4 0x1404dc1b0
namespace f4m_1404dc1b0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESForm;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    bool FUN_1401a6c20(unsigned int auiStackID) const;   // BGSInventoryItem::IsEquipped

    TESForm* pObject;
    void* pStackData;
};

// src: PC_PDB_2019 (BGSBipedObjectForm) + modding community (TestBodyPartByIndex in vtable slot 7)
class BGSBipedObjectForm
{
public:
    virtual ~BGSBipedObjectForm();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual bool TestBodyPartByIndex(unsigned int auiIndex) const;   // slot 7 (+0x38)
};

// src: PC_PDB_2019 (TESForm: form type at 0x1a)
class TESForm
{
public:
    char cData[0x1a];
    unsigned char cFormType;
};

// src: PC_PDB_2019 (TESObjectARMO: its BGSBipedObjectForm at 0x1e0)
class TESObjectARMO : public TESForm
{
public:
    char cData2[0x1e0 - 0x1b];
    BGSBipedObjectForm BipedObjectForm;
};

// The user lambda of the condition function: marks the result once an equipped armor covers the body part.
struct ArmorCoversBodyPartLambda
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        TESForm* pObject = arItem.pObject;
        if (pObject->cFormType == 0x1d && static_cast<TESObjectARMO*>(pObject)->BipedObjectForm.TestBodyPartByIndex(ruiBodyPart))
            rfResult = 1.0F;
        return rfResult == 1.0F ? BSContainer::Stop : BSContainer::Continue;
    }

    const unsigned int& ruiBodyPart;
    float& rfResult;
};

// The lambda that hands the equipped items to the user lambda.
struct EquippedItemLambda
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        if (arItem.FUN_1401a6c20(0))
            return rFunctor(arItem);
        return BSContainer::Continue;
    }

    const ArmorCoversBodyPartLambda& rFunctor;
};

// BSTArray<BGSInventoryItem>::ForEach<lambda> of TESConditionFunctions.cpp: visits the items until the functor stops.
// src: PC_PDB_2019 0x1404dc1b0
BSContainer::ForEachResult FUN_1404dc1b0(const BSTArray<BGSInventoryItem>& arItems, const EquippedItemLambda& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (BSTArray<BGSInventoryItem>::const_iterator it = arItems.begin(), itEnd = arItems.end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}
}   // namespace f4m_1404dc1b0

// @f4 0x1404dca80
namespace f4m_1404dca80 {
class BGSKeyword;

class TESObjectREFR : public TESForm {
public:
    bool WornHasKeyword(BGSKeyword* keyword) const;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T const* begin() const {
        T const* first = 0;
        if (size)
            first = static_cast<T const*>(data);
        return first;
    }

    T const* end() const {
        T const* last = 0;
        if (size)
            last = static_cast<T const*>(data) + size;
        return last;
    }
};

struct WornKeywordVisitor {
    TESObjectREFR*& actor;
    float& result;

    bool operator()(TESForm* form) const {
        if (form->cFormType == 4 && actor->WornHasKeyword(static_cast<BGSKeyword*>(static_cast<void*>(form))))
            result = 1.0f;
        return 1.0f != result;
    }
};

class BGSListForm : public TESForm {
public:
    template <class Visitor>
    void ForEachInList(const Visitor& visit);

private:
    BSTArray<TESForm*> ArrayOfForms;
    BSTArray<uint32_t>* pScriptAddedTempFormA;
    uint32_t iScriptAddedFormCount;
};

// src: PC_PDB_2019 0x1404dca80
template <>
void BGSListForm::ForEachInList(const WornKeywordVisitor& visit)
{
    TESForm* const* current = ArrayOfForms.begin();
    TESForm* const* last = ArrayOfForms.end();
    for (; current != last; ++current) {
        if (!visit(*current))
            break;
    }
}
}   // namespace f4m_1404dca80
