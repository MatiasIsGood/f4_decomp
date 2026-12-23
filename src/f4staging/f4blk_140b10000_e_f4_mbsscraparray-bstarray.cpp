// src/f4staging/f4blk_140b10000_e_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <string.h>
#include <new>

// @f4 0x140b1e910
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140b1e910 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(0) {}
    ~Value()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, mValue.pData);
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & 0x8F) == 0xA; }

    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        bool BValue;
    } mValue;
    unsigned __int64 DataAux;
};

}
}

class TESForm;
class TESBoundObject;
class BGSInventoryList;

union BGSTypedFormValuePair {
    union SharedVal {
        uint32_t i;
        float f;
    };
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray;

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    __forceinline ~BSScrapArray()
    {
        if (data)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
    }
};

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> > RequirementArray;
typedef BSScrapArray<BSTTuple<TESBoundObject*, uint32_t> > ConsumedItemArray;

namespace InterfaceStrings {
const BSFixedString& QSoundMenuCancel();
}

namespace UIUtils {
void PlayMenuSound(const char* apSoundName);
}

const char* FUN_141b41fe0(const BSFixedString* apString);

class ExamineConfirmMenu {
public:
    struct InitData {
        char pad00[0x40];
    };
    struct InitDataBuild : InitData {
        InitDataBuild(const char* apQuestion, const char* apItemName, const RequirementArray& arRequirements, const ConsumedItemArray& arConsumedItems);
    };
    class ICallback {
    public:
        const void* const* pVTable;
    };
};

extern const void* const DAT_142d1c5d8[];
extern const char DAT_142d1bc00[10];

class ExamineMenu;

class ModConfirmCallback : public ExamineConfirmMenu::ICallback {
public:
    ModConfirmCallback(ExamineMenu* apMenu)
    {
        pMenu = apMenu;
        pVTable = DAT_142d1c5d8;
    }

    ExamineMenu* pMenu;
};

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        char pad00[0x10];
        RequirementArray* pRequirements;
    };

    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual const ModChoiceData* GetCurrentModChoiceData();
    virtual void OnTryCreateFailed();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual void Unk2f();
    virtual const char* GetBuildItemName();
    virtual void GetBuildConfirmQuestion(char* apBuffer, uint32_t auiBufferSize);

    bool GenerateBestRecipe(RequirementArray* apRequirements, const BGSInventoryList& arInventory, ConsumedItemArray& arConsumedItems);

    char pad08[0x18];
    Scaleform::GFx::Value MenuObj;
    char pad40[0x250 - 0x40];
    char InventoryList[8];
};

class ExamineMenu : public WorkbenchMenuBase {
protected:
    virtual bool TryCreate();

    bool CheckRequirements(const WorkbenchMenuBase::ModChoiceData& arData, bool abShowMessage);
    void ShowConfirmMenu(ExamineConfirmMenu::InitData* apInitData, ExamineConfirmMenu::ICallback* apCallback);
};

// src: PC_PDB_2019 0x140b1e910
bool ExamineMenu::TryCreate()
{
    bool bResult = false;
    if (GetCurrentModChoiceData())
    {
        Scaleform::GFx::Value autoBuild;
        MenuObj.GetMember(DAT_142d1bc00, &autoBuild);
        bResult = CheckRequirements(*GetCurrentModChoiceData(), true);
        if (bResult)
        {
            ConsumedItemArray consumedItems;
            bResult = GenerateBestRecipe(GetCurrentModChoiceData()->pRequirements, *(const BGSInventoryList*)InventoryList, consumedItems);
            char buildQuestion[0x104];
            memset(buildQuestion, 0, sizeof(buildQuestion));
            GetBuildConfirmQuestion(buildQuestion, sizeof(buildQuestion));
            ModConfirmCallback* pCallback = new (MemoryManager::Instance().Allocate(sizeof(ModConfirmCallback), 0, false)) ModConfirmCallback(this);
            ExamineConfirmMenu::InitDataBuild* pInitData = new (MemoryManager::Instance().Allocate(sizeof(ExamineConfirmMenu::InitDataBuild), 0, false)) ExamineConfirmMenu::InitDataBuild(buildQuestion, GetBuildItemName(), *GetCurrentModChoiceData()->pRequirements, consumedItems);
            ShowConfirmMenu(pInitData, pCallback);
        }
        else
        {
            UIUtils::PlayMenuSound(FUN_141b41fe0(&InterfaceStrings::QSoundMenuCancel()));
            OnTryCreateFailed();
        }
    }
    return bResult;
}
}   // namespace f4m_140b1e910
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
