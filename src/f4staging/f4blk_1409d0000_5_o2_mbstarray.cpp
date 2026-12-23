// src/f4staging/f4blk_1409d0000_5_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1409d5f00
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1409d5f00 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate() throw();

    uint32_t uiAllocSize : 31;
    uint32_t bLocal : 1;
};

template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator() throw()
    {
        uiAllocSize = 0;
        bLocal = 1;
    }

    void* QBuffer() throw() { return bLocal ? static_cast<void*>(kData.cLocal) : kData.pHeap; }
    uint32_t QAllocSize() const throw() { return uiAllocSize; }

    union {
        void* pHeap;
        char cLocal[SIZE];
    } kData;
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase {
public:
    typedef BSTSmallArrayHeapAllocator<N * sizeof(T)> Allocator;

    ~BSTSmallArray() throw()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }

    void Add(const T& arItem) throw()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->QAllocSize(), sizeof(T));
        if (uiIndex != uint32_t(-1))
            new (static_cast<T*>(this->QBuffer()) + uiIndex) T(arItem);
    }
};

class TESBoundObject;
class NiPoint3;

class BGSConstructibleObject : public TESForm {
public:
    uint8_t ucUnknown20[0x60 - 0x20];
    TESForm* pCreatedItem;
};

namespace PowerArmor {
    TESForm* GetFirstRequiredItem(BGSConstructibleObject& arRecipe) throw();
}

class ObjectRefHandle {
public:
    ObjectRefHandle() throw();

    uint32_t uiHandle;
};

class TESObjectREFR;

enum ITEM_REMOVE_REASON { IRR_NONE = 0 };

struct RemoveItemData {
    RemoveItemData(TESForm* apObject, int32_t aiCount) throw()
        : pObject(apObject), iCount(aiCount), eReason(IRR_NONE), pOtherContainer(0), pDropLoc(0), pRotate(0) {}

    BSTSmallArray<uint32_t, 4> kStackData;
    TESForm* pObject;
    int32_t iCount;
    ITEM_REMOVE_REASON eReason;
    TESObjectREFR* pOtherContainer;
    const NiPoint3* pDropLoc;
    const NiPoint3* pRotate;
};

class TESObjectREFR {
public:
    virtual void Unk_00(); virtual void Unk_01(); virtual void Unk_02(); virtual void Unk_03(); virtual void Unk_04(); virtual void Unk_05();
    virtual void Unk_06(); virtual void Unk_07(); virtual void Unk_08(); virtual void Unk_09(); virtual void Unk_0A(); virtual void Unk_0B();
    virtual void Unk_0C(); virtual void Unk_0D(); virtual void Unk_0E(); virtual void Unk_0F(); virtual void Unk_10(); virtual void Unk_11();
    virtual void Unk_12(); virtual void Unk_13(); virtual void Unk_14(); virtual void Unk_15(); virtual void Unk_16(); virtual void Unk_17();
    virtual void Unk_18(); virtual void Unk_19(); virtual void Unk_1A(); virtual void Unk_1B(); virtual void Unk_1C(); virtual void Unk_1D();
    virtual void Unk_1E(); virtual void Unk_1F(); virtual void Unk_20(); virtual void Unk_21(); virtual void Unk_22(); virtual void Unk_23();
    virtual void Unk_24(); virtual void Unk_25(); virtual void Unk_26(); virtual void Unk_27(); virtual void Unk_28(); virtual void Unk_29();
    virtual void Unk_2A(); virtual void Unk_2B(); virtual void Unk_2C(); virtual void Unk_2D(); virtual void Unk_2E(); virtual void Unk_2F();
    virtual void Unk_30(); virtual void Unk_31(); virtual void Unk_32(); virtual void Unk_33(); virtual void Unk_34(); virtual void Unk_35();
    virtual void Unk_36(); virtual void Unk_37(); virtual void Unk_38(); virtual void Unk_39(); virtual void Unk_3A(); virtual void Unk_3B();
    virtual void Unk_3C(); virtual void Unk_3D(); virtual void Unk_3E(); virtual void Unk_3F(); virtual void Unk_40(); virtual void Unk_41();
    virtual void Unk_42(); virtual void Unk_43(); virtual void Unk_44(); virtual void Unk_45(); virtual void Unk_46(); virtual void Unk_47();
    virtual void Unk_48(); virtual void Unk_49(); virtual void Unk_4A(); virtual void Unk_4B(); virtual void Unk_4C(); virtual void Unk_4D();
    virtual void Unk_4E(); virtual void Unk_4F(); virtual void Unk_50(); virtual void Unk_51(); virtual void Unk_52(); virtual void Unk_53();
    virtual void Unk_54(); virtual void Unk_55(); virtual void Unk_56(); virtual void Unk_57(); virtual void Unk_58(); virtual void Unk_59();
    virtual void Unk_5A(); virtual void Unk_5B(); virtual void Unk_5C(); virtual void Unk_5D(); virtual void Unk_5E(); virtual void Unk_5F();
    virtual void Unk_60(); virtual void Unk_61(); virtual void Unk_62(); virtual void Unk_63(); virtual void Unk_64(); virtual void Unk_65();
    virtual void Unk_66(); virtual void Unk_67(); virtual void Unk_68(); virtual void Unk_69(); virtual void Unk_6A(); virtual void Unk_6B();
    virtual void Unk_6C();
    virtual ObjectRefHandle RemoveItem(RemoveItemData& arData) throw();
};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

// The lambda in PowerArmor.cpp that removes the first component of the armor's recipe (its own name cannot be spelled).
struct lambda_5211d43015a6aeaf6b12b8eacc684276 {
    TESForm*& rpArmor;
    bool& rbFound;
    TESObjectREFR*& rpContainer;

    BSContainer::ForEachResult operator()(TESForm* apForm) const throw();
};

// src: PC_PDB_2019 0x1409d5f00
BSContainer::ForEachResult lambda_5211d43015a6aeaf6b12b8eacc684276::operator()(TESForm* apForm) const throw()
{
    if (apForm && apForm->cFormType == 0x8F && !((uint8_t)(apForm->iFormFlags >> 5) & 1)) {
        BGSConstructibleObject* pRecipe = static_cast<BGSConstructibleObject*>(apForm);
        if (pRecipe->pCreatedItem && pRecipe->pCreatedItem->iFormID == rpArmor->iFormID) {
            rbFound = true;
            if (TESForm* pItem = PowerArmor::GetFirstRequiredItem(*pRecipe)) {
                RemoveItemData data(pItem, 1);
                data.kStackData.Add(0);
                rpContainer->RemoveItem(data);
            }
        }
    }
    return rbFound ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_1409d5f00
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
