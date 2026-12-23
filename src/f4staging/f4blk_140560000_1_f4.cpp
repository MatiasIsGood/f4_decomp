// src/f4staging/f4blk_140560000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x140561be0
namespace f4m_140561be0 {
class ScrapHeap;
class TESObjectREFR;
class ExtraDataList;

void FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
void FUN_141b10fc0(BSTArrayBase* base);

// The block of a BSScrapArray: the scrap heap it was taken from, then the items.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pHeap;
    void* pData;
    uint32_t uiCapacity;
};

// A BSTArray on the scrap heap.
template <class T>
class BSScrapArray {
public:
    BSScrapArray(uint32_t auiInitialCapacity)
    {
        allocator.pHeap = 0;
        allocator.pData = 0;
        allocator.uiCapacity = 0;
        FUN_141b10d00(&base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        FUN_141b10d50(&base, functor, auiInitialCapacity, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (allocator.pData) {
            T* pItems = Items();
            uint32_t uiSize = base.size;
            for (uint32_t i = 0; i < uiSize; ++i) {
                pItems[i].~T();
            }
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    T* Items() { return static_cast<T*>(allocator.pData); }
    T* begin() { return base.size == 0 ? 0 : Items(); }
    T* end() { return base.size == 0 ? 0 : Items() + base.size; }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

class BGSKeyword;

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class TESForm;
class TESGlobal;

// src: PDB layout (size 0x18)
class ContainerItemExtra {
public:
    ~ContainerItemExtra();

    TESForm* pOwnerForm;
    union {
        TESGlobal* pOwnerGlobal;
        int iOwnerRank;
        void* pUnion;
    };
    float fHealthMult;
};

// src: PDB layout (size 0x28)
struct INSTANCE_FILTER {
    uint32_t uiLevelOverride;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, uint32_t> > KeywordChanceA;
};

class TESBoundObject;

// One object a leveled list resolved to.
struct CALCED_OBJECT {
    TESBoundObject* pObject;
    const char* pOverrideName;
    int iCount;
    ContainerItemExtra Extra;
    INSTANCE_FILTER InstanceFilter;
};

class TESForm {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1a();
    virtual void vf1b();
    virtual void vf1c();
    virtual void vf1d();
    virtual void vf1e();
    virtual void vf1f();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf2a();
    virtual void vf2b();
    virtual void vf2c();
    virtual void vf2d();
    virtual bool GetPlayable() const;

    void* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESBoundObject;

namespace BGSMod {
    namespace Template {
        // src: PDB layout (size 0x20)
        class Items : public BaseFormComponent {
        public:
            void* pTemplateA;
            void* pParentTemplateA;
            uint32_t uiCount;
        };
    }
}

// src: PDB layout (size 0x10)
class BGSPreviewTransform : public BaseFormComponent {
public:
    void* pTransform;
};

// src: PDB layout (size 0x8)
class BGSSoundTagComponent : public BaseFormComponent {
};

// src: PDB layout (size 0x68)
class TESBoundObject : public TESForm {
public:
    struct BOUND_DATA {
        int16_t BoundMin[3];
        int16_t BoundMax[3];
    };

    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

// src: PDB layout (size 0x30)
class TESLeveledList {
public:
    virtual ~TESLeveledList();

    void CalculateCurrentFormListForRef(TESObjectREFR* apRef, BSScrapArray<CALCED_OBJECT>& arCont, bool abSkipped);

    TESGlobal* pChanceGlobal;
    void* pKeywordChanceA;
    void* pLeveledListA;
    void* pScriptAddedListA;
    uint8_t ucScriptListCount;
    uint8_t ucBaseListCount;
    int8_t cChanceNone;
    uint8_t cLLFlags;
    uint8_t cMaxUseAllCount;
};

class TESLevItem : public TESBoundObject, public TESLeveledList {
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& aOther);
    ~BSTSmartPointer();

    T* pObject;
};

enum ITEM_REMOVE_REASON {
    IRR_NONE = 0
};

class TESObjectREFR {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1a();
    virtual void vf1b();
    virtual void vf1c();
    virtual void vf1d();
    virtual void vf1e();
    virtual void vf1f();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf2a();
    virtual void vf2b();
    virtual void vf2c();
    virtual void vf2d();
    virtual void vf2e();
    virtual void vf2f();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf3a();
    virtual void vf3b();
    virtual void vf3c();
    virtual void vf3d();
    virtual void vf3e();
    virtual void vf3f();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf4a();
    virtual void vf4b();
    virtual void vf4c();
    virtual void vf4d();
    virtual void vf4e();
    virtual void vf4f();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf5a();
    virtual void vf5b();
    virtual void vf5c();
    virtual void vf5d();
    virtual void vf5e();
    virtual void vf5f();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf6a();
    virtual void vf6b();
    virtual void vf6c();
    virtual void vf6d();
    virtual void vf6e();
    virtual void vf6f();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void AddObjectToContainer(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList> aspExtra, int aiCount, TESObjectREFR* apOldContainer, ITEM_REMOVE_REASON aeReason);
};

class BGSEntryPointFunctionData {
public:
    virtual ~BGSEntryPointFunctionData();
    virtual int GetType() const;
};

class BGSEntryPointFunctionDataLeveledList : public BGSEntryPointFunctionData {
public:
    void* pUnk08;
    void* pUnk10;
    TESLevItem* pLeveledList;
};

extern uint32_t DAT_1437135a0[];

class BGSEntryPointFunction {
public:
    enum ENTRY_POINT_FUNCTION_TYPE {
        EPFT_ADD_LEVELED_LIST = 1
    };

protected:
    static void AddLeveledListToTargetFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData);
};

// src: PC_PDB_2019 0x140561be0
void BGSEntryPointFunction::AddLeveledListToTargetFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData)
{
    if (aeFunctionType != EPFT_ADD_LEVELED_LIST || DAT_1437135a0[aeFunctionType] != acArgumentCount) {
        return;
    }
    for (uint32_t i = 0; i < acArgumentCount; ++i) {
        if (!apFunctionArgument[i]) {
            return;
        }
    }
    BGSEntryPointFunctionDataLeveledList* pData = static_cast<BGSEntryPointFunctionDataLeveledList*>(apData);
    if (pData && pData->GetType() != 3) {
        return;
    }
    TESObjectREFR* pTarget = static_cast<TESObjectREFR*>(apFunctionArgument[0]);
    BSScrapArray<CALCED_OBJECT> calcobjA(16);
    pData->pLeveledList->CalculateCurrentFormListForRef(apPerkOwner, calcobjA, false);
    for (CALCED_OBJECT& calc : calcobjA) {
        // The object is read and tested again after the virtual call.
        if (calc.pObject && calc.pObject->GetPlayable() && calc.pObject) {
            pTarget->AddObjectToContainer(calc.pObject, BSTSmartPointer<ExtraDataList>(), calc.iCount, 0, IRR_NONE);
        }
    }
}
}   // namespace f4m_140561be0

// @f4 0x140561f20
namespace f4m_140561f20 {
// src: PC_PDB_2019 0x140561f20
// Perk entry point "set boolean graph variable": sets the variable named by the entry's text to true on the
// target reference.

class TESObjectREFR;

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    void* pData;
};

bool FUN_141626a00(TESObjectREFR* apRef, const BSFixedString& arName, bool abValue);   // sets a graph variable

class BGSEntryPointFunctionData
{
public:
    virtual ~BGSEntryPointFunctionData();
    virtual int GetType() const;
};

class BGSEntryPointFunctionDataText : public BGSEntryPointFunctionData
{
public:
    const char* GetText() const { return pText ? pText : ""; }

    uint8_t unk08[0x18 - 0x08];
    const char* pText;
};

extern unsigned int DAT_1437135b4;   // argument count of this entry point function

class BGSEntryPointFunction
{
public:
    enum ENTRY_POINT_FUNCTION_TYPE
    {
    };

protected:
    static void SetBooleanGraphVariableFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType,
        unsigned char acArgumentCount, void** apFunctionArgument, void* apData);
};

inline bool CheckArguments140561f20(unsigned char acArgumentCount, void** apFunctionArgument)
{
    if (DAT_1437135b4 != acArgumentCount)
        return false;
    for (unsigned int i = 0; i < acArgumentCount; ++i)
    {
        if (!apFunctionArgument[i])
            return false;
    }
    return true;
}

void BGSEntryPointFunction::SetBooleanGraphVariableFunction(TESObjectREFR* apPerkOwner,
    ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument,
    void* apData)
{
    if (aeFunctionType == 5 && CheckArguments140561f20(acArgumentCount, apFunctionArgument))
    {
        BGSEntryPointFunctionDataText* pData = (BGSEntryPointFunctionDataText*)apData;
        if (!pData || pData->GetType() == 6)
        {
            TESObjectREFR* pRef = (TESObjectREFR*)apFunctionArgument[0];
            if (pRef && strlen(pData->GetText()))
            {
                BSFixedString name(pData->GetText());
                FUN_141626a00(pRef, name, true);
            }
        }
    }
}
}   // namespace f4m_140561f20
