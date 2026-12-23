// src/f4staging/f4blk_140150000_c_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "TESFileContainer.h"
#include "BSTArray.h"
#include "Setting.h"
#include <new>

// @f4 0x14015c940
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14015c940 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSKeyword;
class TESGlobal;
class TESLevItem;
class TESAmmo;
class TESObjectSTAT;
class BGSTransform;
class BGSMaterialSwap;
class EnchantmentItem;
class DestructibleObjectData;
class BGSEquipSlot;
class BGSSoundDescriptorForm;
class BGSImpactDataSet;
class BGSMaterialType;
class BGSInstanceNamingRules;
struct LEVELED_OBJECT;

namespace BGSTypedFormValuePair
{
    union SharedVal;
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (this->data)
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::QBuffer())[auiIndex]; }

    template <class T2, class A2>
    bool CopyTo(BSTArray<T2, A2>& arDest) const;

    void Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != static_cast<uint32_t>(-1))
            ConstructItems<const T&>(uiIndex, 1, arItem);
    }

private:
    template <class U>
    void ConstructItems(uint32_t auiIndex, uint32_t auiCount, U aItem);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class T, class A1, class A2>
bool CompareArrays(const BSTArray<T, A1>& arA, const BSTArray<T, A2>& arB);

class ContainerItemExtra
{
public:
    ContainerItemExtra();
    ~ContainerItemExtra();
    bool Compare(const ContainerItemExtra* apOther) const;
    void Copy(const ContainerItemExtra* apOther);
    bool IsDefault() const;

    TESForm* pOwnerForm;
    union
    {
        TESGlobal* pOwnerGlobal;
        int iOwnerRank;
        void* pUnion;
    };
    float fHealthMult;
};

struct INSTANCE_FILTER
{
    INSTANCE_FILTER() : uiLevelOverride(0), cTierStartLevel(0), cAltLevelsPerTier(0), bEpic(false) {}

    bool IsEmpty() const
    {
        return uiLevelOverride == 0 && cTierStartLevel == 0 && cAltLevelsPerTier == 0 && KeywordChanceA.size == 0;
    }
    bool operator==(const INSTANCE_FILTER& arOther) const
    {
        return uiLevelOverride == arOther.uiLevelOverride && cTierStartLevel == arOther.cTierStartLevel
            && cAltLevelsPerTier == arOther.cAltLevelsPerTier && bEpic == arOther.bEpic
            && CompareArrays(KeywordChanceA, arOther.KeywordChanceA);
    }
    INSTANCE_FILTER& operator=(const INSTANCE_FILTER& arOther)
    {
        uiLevelOverride = arOther.uiLevelOverride;
        cTierStartLevel = arOther.cTierStartLevel;
        cAltLevelsPerTier = arOther.cAltLevelsPerTier;
        arOther.KeywordChanceA.CopyTo(KeywordChanceA);
        bEpic = arOther.bEpic;
        return *this;
    }

    uint32_t uiLevelOverride;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int> > KeywordChanceA;
};

namespace BGSMod
{
    namespace Template
    {
        class Items : public BaseFormComponent
        {
        public:
            void* pItems;
            uint32_t uiCount;
            uint32_t uiAlloc;
            void* pExtra;
        };
    }
}

class BGSPreviewTransform : public BaseFormComponent
{
public:
    BGSTransform* pTransform;
};

class BGSSoundTagComponent : public BaseFormComponent
{
public:
};

class TESObject : public TESForm
{
public:
};

class TESBoundObject : public TESObject
{
public:
    struct BOUND_DATA
    {
        int16_t sMinX;
        int16_t sMinY;
        int16_t sMinZ;
        int16_t sMaxX;
        int16_t sMaxY;
        int16_t sMaxZ;
    };

    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

struct CALCED_OBJECT
{
    CALCED_OBJECT() : pObject(0), pOverrideName(0), iCount(0) {}

    TESBoundObject* pObject;
    const char* pOverrideName;
    int iCount;
    ContainerItemExtra ExtraData;
    INSTANCE_FILTER InstanceFilter;
};

class TESLeveledList : public BaseFormComponent
{
public:
    static TESLeveledList* AddCalcedObject(BSScrapArray<CALCED_OBJECT>& arCont, TESBoundObject* apObject, int aiCount, const ContainerItemExtra* apExtra, const INSTANCE_FILTER* apInstanceFilter, const char* apOverrideName);

    TESGlobal* pChanceGlobal;
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pKeywordChanceA;
    LEVELED_OBJECT* pLeveledListA;
    LEVELED_OBJECT** pScriptAddedListA;
    uint8_t ucScriptListCount;
    uint8_t ucBaseListCount;
    uint8_t cChanceNone;
    uint8_t cLLFlags;
    uint8_t cMaxUseAllCount;
};

class TESLevItem : public TESBoundObject, public TESLeveledList
{
public:
};

struct BGSLocalizedString
{
    BSFixedString cString;
};

struct BGSLocalizedStringDL
{
    uint32_t uiID;
};

class TESFullName : public BaseFormComponent
{
public:
    BGSLocalizedString FullName;
};

class TESModel : public BaseFormComponent
{
public:
    BSFixedString Model;
    void* pTextures;
    void* pAddons;
    uint32_t* pMaterials;
    uint32_t uiHash;
    uint32_t uiFlags;
};

class TESModelTextureSwap : public TESModel
{
public:
};

class BGSModelMaterialSwap : public TESModelTextureSwap
{
public:
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;
};

class TESTexture : public BaseFormComponent
{
public:
    BSFixedString TextureName;
};

class TESIcon : public TESTexture
{
public:
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    EnchantmentItem* pFormEnchanting;
    uint16_t usAmountofEnchantment;
    uint16_t usCastingType;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    DestructibleObjectData* pData;
};

class BGSEquipType : public BaseFormComponent
{
public:
    BGSEquipSlot* pEquipSlot;
};

class BGSPreloadable : public BaseFormComponent
{
public:
};

class BGSMessageIcon : public BaseFormComponent
{
public:
    TESIcon Icon;
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    BGSSoundDescriptorForm* pPickupSound;
    BGSSoundDescriptorForm* pPutdownSound;
};

class BGSBlockBashData : public BaseFormComponent
{
public:
    BGSImpactDataSet* pBlockBashImpactDataSet;
    BGSMaterialType* pAltBlockMaterialType;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    BGSKeyword** pKeywords;
    uint32_t uiNumKeywords;
};

class TESDescription : public BaseFormComponent
{
public:
    uint32_t uiFileOffset;
    uint32_t uiChunkOffset;
    BGSLocalizedStringDL DescriptionText;
};

class BGSInstanceNamingRulesForm : public BaseFormComponent
{
public:
    BGSInstanceNamingRules* pInstanceNamingRules;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
};

class TESObjectWEAP :
    public TESBoundObject,
    public TESFullName,
    public BGSModelMaterialSwap,
    public TESIcon,
    public TESEnchantableForm,
    public BGSDestructibleObjectForm,
    public BGSEquipType,
    public BGSPreloadable,
    public BGSMessageIcon,
    public BGSPickupPutdownSounds,
    public BGSBlockBashData,
    public BGSKeywordForm,
    public TESDescription,
    public BGSInstanceNamingRulesForm
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        BGSSoundDescriptorForm* pAttackSound;
        BGSSoundDescriptorForm* pAttackSound2D;
        BGSSoundDescriptorForm* pAttackLoop;
        BGSSoundDescriptorForm* pAttackFailSound;
        BGSSoundDescriptorForm* pIdleSound;
        BGSSoundDescriptorForm* pEquipSound;
        BGSSoundDescriptorForm* pUnequipSound;
        BGSSoundDescriptorForm* pFastEquipSound;
        BGSBlockBashData* pBlockBashData;
        TESObjectSTAT* pFirstPersonModel;
        TESAmmo* pAmmo;
        TESLevItem* pNPCAddAmmoList;
    };

    struct Data : public InstanceData
    {
    };

    Data WeaponData;
};

// src: PC_PDB_2019 0x14015c940
TESLeveledList* TESLeveledList::AddCalcedObject(BSScrapArray<CALCED_OBJECT>& arCont, TESBoundObject* apObject, int aiCount, const ContainerItemExtra* apExtra, const INSTANCE_FILTER* apInstanceFilter, const char* apOverrideName)
{
    TESLeveledList* pResult = 0;
    bool bFound = false;
    for (uint32_t i = 0; i < arCont.QSize(); ++i)
    {
        if (arCont[i].pObject == apObject
            && ((!apExtra && arCont[i].ExtraData.IsDefault()) || !arCont[i].ExtraData.Compare(apExtra))
            && (!apOverrideName || arCont[i].pOverrideName == apOverrideName))
        {
            CALCED_OBJECT& rCalced = arCont[i];
            if (!apInstanceFilter ? rCalced.InstanceFilter.IsEmpty() : *apInstanceFilter == rCalced.InstanceFilter)
            {
                rCalced.iCount += aiCount;
                bFound = true;
                i = arCont.QSize();
            }
        }
    }
    if (!bFound)
    {
        CALCED_OBJECT temp;
        temp.pObject = apObject;
        temp.iCount = aiCount;
        temp.pOverrideName = apOverrideName;
        if (apInstanceFilter)
            temp.InstanceFilter = *apInstanceFilter;
        if (apExtra)
            temp.ExtraData.Copy(apExtra);
        arCont.Add(temp);
        if (apObject->cFormType == 0x2b)
            pResult = static_cast<TESObjectWEAP*>(apObject)->WeaponData.pNPCAddAmmoList;
    }
    return pResult;
}
}   // namespace f4m_14015c940
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14015ced0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14015ced0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSLoadFormBuffer;
class BGSPreviewTransform;
class BGSSaveFormBuffer;
class BGSSoundTagComponent;
class BSFixedString;
struct FORM;
struct FORM_GROUP;
class TBO_InstanceData;
class TESBoundObject;
class TESFile;
class TESObjectREFR;
namespace BGSMod { namespace Template {
    class Items;
}}
template<class T0, class T1> struct BSTDefaultScatterTable;
template<class T0, class T1, template<class, class> class T2> class BSTHashMap;

class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* apFile);
    virtual bool LoadPartial(TESFile* apFile);
    virtual bool LoadEdit(TESFile* apFile);
    virtual TESForm* CreateDuplicateForm(
        bool abCreateEditorID,
        BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool CheckSaveGame(BGSSaveFormBuffer* apBuffer) const;
    virtual void FormSlot16();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void Revert(BGSLoadFormBuffer* apBuffer);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const TBO_InstanceData* apInstanceData) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool abVal);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool abDeleted);
    virtual void SetAltered(bool abAltered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile* apFile);
    virtual void SavePreviewTransform(CHUNK_ID aChunkID);
    virtual void LoadPreviewTransform(TESFile* apFile);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual const TESObjectREFR* IsReference() const;
    virtual TESObjectREFR* IsReference();
    virtual unsigned int GetRefCount() const;
    virtual const char* GetTextForParsedSubTag(const BSFixedString& aSubTag) const;
    virtual void Copy(TESForm* apCopy);
    virtual bool BelongsInGroup(FORM* apForm, bool abAllowParentGroups, bool abCurrentOnly);
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(uint32_t& aruiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char aFormAlignment[5];
};

class TESGlobal : public TESForm
{
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class AllocatorT = BSTArrayHeapAllocator>
class BSTArray : public AllocatorT, public BSTArrayBase
{
public:
    BSTArray() {}

    ~BSTArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }

    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<AllocatorT> functor(this);
        return BSTArrayBase::AddUninitialized(functor, this->capacity, sizeof(T));
    }

    uint32_t Add(const T& arVal)
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFFu)
        {
            T* pElem = static_cast<T*>(this->data) + uiIndex;
            if (pElem)
            {
                new (pElem) T(arVal);
            }
        }
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        uint32_t i;
        float f;
    };

    void InitItem(
        BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>*& arpPairs,
        TESForm* apOwner);
}

class ContainerItemExtra
{
public:
    void InitItem(TESForm* apOwner);
};

struct LEVELED_OBJECT
{
    TESForm* pForm;
    ContainerItemExtra* pItemExtra;
    uint16_t sCount;
    uint16_t sLevel;
    int8_t cChanceNone;
    uint8_t aObjectAlignment[3];
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& aruiCRC, uint64_t auiVal, uint32_t auiSeed);
}

class TESLeveledList;

struct SpecialGlobalMap
{
    struct Entry
    {
        const TESLeveledList* pKey;
        TESGlobal* pValue;
        Entry* pNext;
    };

    Entry* FindEntry(const TESLeveledList* apKey) const
    {
        uint32_t uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<uint64_t>(apKey), 0);
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                Entry* pSentinel = this->pSentinel;
                Entry* pFound = 0;
                do
                {
                    if (pEntry->pKey == apKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
                return pFound;
            }
        }
        return 0;
    }

    uint8_t aTableHeader[0x0c];
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    Entry* pSentinel;
    uint64_t uiAllocatorField;
    Entry* pEntries;
};

extern SpecialGlobalMap DAT_1436d7a00;

class TESLeveledList : public BaseFormComponent
{
public:
    virtual void InitComponent(TESForm* apOwner);

    void RemoveArrayIndices(const BSScrapArray<uint8_t>& arIndices);
    void SetSpecialGlobal(TESGlobal* apGlobal);

    TESGlobal* GetSpecialGlobalInline() const
    {
        TESGlobal* pGlobal = 0;
        SpecialGlobalMap::Entry* pEntry = DAT_1436d7a00.FindEntry(this);
        if (pEntry)
        {
            pGlobal = pEntry->pValue;
        }
        return pGlobal;
    }

    TESGlobal* pChanceGlobal;
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pKeywordChanceA;
    LEVELED_OBJECT* pLeveledListA;
    LEVELED_OBJECT** pScriptAddedListA;
    uint8_t ucScriptListCount;
    uint8_t ucBaseListCount;
    uint8_t cChanceNone;
    uint8_t cLLFlags;
    uint8_t cMaxUseAllCount;
};

struct ScopedLeveledListMemContext
{
    uint32_t uiPrevContext;

    explicit ScopedLeveledListMemContext(uint32_t auiContext)
        : uiPrevContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~ScopedLeveledListMemContext()
    {
        DAT_146a8c9c0 = uiPrevContext;
    }
};

static const uint32_t kMemContext_LeveledList = 0x62;

// src: PC_PDB_2019 0x14015ced0
void TESLeveledList::InitComponent(TESForm* apOwner)
{
    ScopedLeveledListMemContext kMemContext(kMemContext_LeveledList);

    BGSTypedFormValuePair::InitItem(pKeywordChanceA, apOwner);

    LEVELED_OBJECT* pList = pLeveledListA;
    TESFile* pFile = apOwner ? apOwner->GetFile(-1) : 0;

    if (pList)
    {
        BSScrapArray<uint8_t> indicesToRemove;
        for (uint8_t i = 0; i < ucBaseListCount; ++i)
        {
            uint32_t uitemp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pList[i].pForm));
            TESForm::AddCompileIndex(uitemp, pFile);
            pList[i].pForm = TESForm::GetFormByNumericID(uitemp);
            if (!pList[i].pForm)
            {
                indicesToRemove.Add(i);
                if (apOwner)
                {
                    apOwner->GetFormEditorIDLength();
                }
            }
            else if (pList[i].pItemExtra)
            {
                pList[i].pItemExtra->InitItem(apOwner);
            }
        }
        RemoveArrayIndices(indicesToRemove);
    }

    if (pChanceGlobal)
    {
        uint32_t tempint = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pChanceGlobal));
        if (tempint && apOwner)
        {
            TESForm::AddCompileIndex(tempint, apOwner->GetFile(-1));
            pChanceGlobal = dynamic_cast<TESGlobal*>(TESForm::GetFormByNumericID(tempint));
            if (!pChanceGlobal)
            {
                apOwner->GetFormEditorIDLength();
            }
        }
    }

    TESGlobal* pSpecialGlobal = GetSpecialGlobalInline();
    if (pSpecialGlobal)
    {
        uint32_t uitempint = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pSpecialGlobal));
        if (uitempint && apOwner)
        {
            TESForm::AddCompileIndex(uitempint, apOwner->GetFile(-1));
            pSpecialGlobal = dynamic_cast<TESGlobal*>(TESForm::GetFormByNumericID(uitempint));
            if (!pSpecialGlobal)
            {
                apOwner->GetFormEditorIDLength();
            }
        }
        SetSpecialGlobal(pSpecialGlobal);
    }
}
}   // namespace f4m_14015ced0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
