// src/f4staging/f4blk_140320000_e_f4_mbsfixedstring-bstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "TESFileContainer.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>

// @f4 0x14032e1d0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14032e1d0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS


extern char DAT_1436e408c;
void* AllocateDefaultAlignedBytes(size_t auiSize);

extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

class TESFile;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSPreviewTransform;
class BGSSoundTagComponent;
class TBO_InstanceData;
class TESBoundObject;
class TESObjectREFR;
class TESRace;
struct FORM;
struct FORM_GROUP;
template<class T0, class T1> struct BSTDefaultScatterTable;
template<class T0, class T1, template<class, class> class T2> class BSTHashMap;
namespace BGSMod { namespace Template {
class Items;
}}

// src: PDB 1.10.155 (enumeration SEX: the enumerators)
enum SEX
{
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2,
};

class TESForm;
// src: PDB 1.10.155 (class BaseFormComponent: its virtuals in slot order)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm *formal);
    virtual void CopyComponent(BaseFormComponent *formal);
    virtual void CopyComponent(BaseFormComponent *, TESForm *);
};

// src: PDB 1.10.155 (class TESForm: its virtuals in slot order and its members)
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *formal);
    virtual bool LoadPartial(TESFile *formal);
    virtual bool LoadEdit(TESFile *apFile);
    virtual TESForm *CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm *, TESForm *, BSTDefaultScatterTable> *apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool FindInFileFast(TESFile *apFile);
    virtual bool CheckSaveGame(BGSSaveFormBuffer *formal) const;
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer *apBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer *formal);
    virtual void Revert(BGSLoadFormBuffer *formal);
    virtual void InitItemImpl();
    virtual TESFile *GetRevertFile() const;
    virtual TESFile *GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char *apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const TBO_InstanceData *formal) const;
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
    virtual void LoadObjectBound(TESFile *formal);
    virtual void SavePreviewTransform(CHUNK_ID formal);
    virtual void LoadPreviewTransform(TESFile *formal);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR *IsReference();
    virtual const TESObjectREFR *IsReference() const;
    virtual unsigned int GetRefCount() const;
    virtual const char *GetTextForParsedSubTag(const BSFixedString &aSubTag) const;
    virtual void Copy(TESForm *apCopy);
    virtual bool BelongsInGroup(FORM *, bool, bool);
    virtual void CreateGroupData(FORM *apOutGroupFORM, FORM_GROUP *apParentGroup);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char *GetFormEditorID() const;
    virtual bool SetFormEditorID(const char *formal);
    virtual bool IsParentForm();
    virtual bool IsParentFormTree();
    virtual bool IsFormTypeChild(unsigned char formal);
    virtual bool LoopingActivate(TESObjectREFR *apItemActivated, TESObjectREFR *apActionRef);
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);
    virtual const char *GetObjectTypeName() const;
    virtual bool QAvailableInGame() const;
    virtual BGSMod::Template::Items *GetObjectTemplate();
    virtual BGSPreviewTransform *GetPreviewTransform();
    virtual BGSSoundTagComponent *GetSoundTagComponent();
    virtual unsigned int GetFilledSlots() const;
    virtual unsigned int GetFilledSlotsImpl() const;
    virtual float GetDesirability(TBO_InstanceData *, const TESForm *) const;

    void LoadForm(TESFile *apFile);
    void LoadData(TESFile *apFile, void *data, unsigned short size);
    void LoadVMData(TESFile *apFile) const;
    void LoadSoundTagComponent(TESFile *apFile);
    void SetInitialized(bool value);

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char unknown001b[0x5];
};

// src: PDB 1.10.155 (class TESObject: the primary base)
class TESObject : public TESForm
{
};

// src: PDB 1.10.155 (class TESRaceForm: its member at its offset)
class TESRaceForm
{
public:
    virtual ~TESRaceForm();

    TESRace *pFormRace;
};

// src: PDB 1.10.155 (class BGSBipedObjectForm: its member at its offset)
struct BGSBipedObjectForm
{
    uint8_t unknown000[0x8];
    // src: PDB 1.10.155 (struct BIPED_MODEL: its member)
    struct BipedModelData
    {
        unsigned int iBipedObjectSlots;
        unsigned int unknown004;
    };
    BipedModelData bipedModelData;
};

class BGSTextureSet;
class BGSListForm;
class BGSFootstepSet;
class BGSArtObject;
class BGSMaterialSwap;
class BGSModelMaterialSwap;

namespace BSResource {
class ID;
}

// src: PDB 1.10.155 (class TESModel: its virtuals in slot order and its members)
class TESModel : public BaseFormComponent
{
public:
    virtual ~TESModel();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    virtual const char *GetModel() const;
    virtual void SetModel(const char *model);
    virtual BGSModelMaterialSwap *GetAsModelMaterialSwap();

    static void LoadFlags(TESModel *model, TESFile *apFile);
    static void LoadModelChildDataChunk(TESModel *model, TESFile *apFile);

    BSFixedString cModel;
    BSResource::ID *pTexturesA;
    BSResource::ID *pMaterialsA;
    unsigned int *pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
    unsigned char unknown02d[0x3];
};

// src: PDB 1.10.155 (class BGSModelMaterialSwap: its virtuals in slot order and its members)
class BGSModelMaterialSwap : public TESModel
{
public:
    virtual ~BGSModelMaterialSwap();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm *apForm);
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    virtual BGSModelMaterialSwap *GetAsModelMaterialSwap();

    static void LoadModelMaterialSwapChunk(BGSModelMaterialSwap *model, TESFile *apFile);
    static void LoadColorRemappingIndexChunk(BGSModelMaterialSwap *model, TESFile *apFile);

    BGSMaterialSwap *pSwapForm;
    float fColorRemappingIndex;
};

namespace BGSMod { namespace Template {
// src: PDB 1.10.155 (class BGSMod::Template::Items: the load operation used here)
class Items
{
public:
    void Load(TESFile *apFile);
};
}}


template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    void clear()
    {
        if (this->data)
            this->size = 0;
    }

    void Add(const T& item)
    {
        uint32_t index;
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kAllocator(this);
            index = AddUninitialized(kAllocator, this->capacity, sizeof(T));
        }
        new (&(*this)[index]) T(item);
    }
};

struct BSTScatterTableDefaultKVStorage {
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !pNext; }
    const K& GetKey() const { return first; }
    V& GetValue() { return second; }
    BSTScatterTableEntry* GetNext() const { return pNext; }
    void SetNext(BSTScatterTableEntry* apEntry) { pNext = apEntry; }
    void Construct(const K& aKey, const V& aValue, BSTScatterTableEntry* apNext)
    {
        new (&first) K(aKey);
        V& rValue = second;
        rValue = aValue;
        pNext = apNext;
    }
    void Relocate(const BSTScatterTableEntry& arOther) { memcpy_s(this, sizeof(BSTScatterTableEntry), &arOther, sizeof(arOther)); }

    K first;
    V second;
    BSTScatterTableEntry* pNext;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString> {
    static bool Equal(const BSFixedString& aLeft, const BSFixedString& aRight) { return aLeft.pData == aRight.pData; }
    static unsigned int Hash(const BSFixedString& aKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(aKey.pData), 0);
        return uiHash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() {}

    uint64_t unk00;
    E* pEntries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef HashPolicy Hasher;
    typedef Allocator AllocatorType;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel(Entry* apTerminator) : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(apTerminator) {}

    Entry* GetEntry(Entry* apTable, unsigned int auiHash) const { return apTable + (auiHash & (uiSize - 1)); }

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& aKey, const Value& aValue);
    Entry* GetNewEntry(Entry* apTable);

    template <class F>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, F& arPreviousValueHandler);

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
};

// @f4-second-body 0x14032fd40
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, F& arPreviousValueHandler)
{
    if (apTable) {
        Entry* pEntry = GetEntry(apTable, auiHashValue);
        if (pEntry->IsEmpty()) {
            pEntry->Construct(aKey, aValue, pTerminator);
            --uiFree;
            return true;
        }

        Entry* pCurrent = pEntry;
        do {
            if (Traits::Hasher::Equal(pCurrent->GetKey(), aKey)) {
                arPreviousValueHandler(pCurrent->GetValue());
                pCurrent->GetValue() = aValue;
                return true;
            }
            pCurrent = pCurrent->GetNext();
        } while (pCurrent != pTerminator);

        Entry* pNew = GetNewEntry(apTable);
        if (pNew) {
            Entry* pHome = GetEntry(apTable, Traits::Hasher::Hash(pEntry->GetKey()));
            if (pEntry == pHome) {
                ConstructEntry(pNew, pEntry->GetNext(), aKey, aValue);
                pEntry->SetNext(pNew);
            } else {
                while (pHome->GetNext() != pEntry)
                    pHome = pHome->GetNext();
                pNew->Relocate(*pEntry);
                pHome->SetNext(pNew);
                ConstructEntry(pEntry, pTerminator, aKey, aValue);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : Kernel(reinterpret_cast<typename Kernel::Entry*>(&DAT_1436e408c)) { this->pEntries = 0; }

    __forceinline void SetAt(const typename Kernel::Key& aKey, const typename Kernel::Value& aValue)
    {
        unsigned int uiHash = Traits::Hasher::Hash(aKey);
        typename Kernel::NoOpPreviousValueFunctor kFunctor;
        while (!Kernel::SetAt(this->pEntries, uiHash, aKey, aValue, kFunctor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V>
struct BSTDefaultScatterTable;

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    static void* operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }

    void SetAt(const K& aKey, const V& aValue) { kTable.SetAt(aKey, aValue); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > kTable;
};

class TESFile {
public:
    ENUM_FORM_ID GetTESForm();
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, unsigned int auiSize);

    uint8_t unknown000[0x2b8];
    unsigned int m_actualChunkSize;
    uint8_t unknown2bc[0x104];
};

struct OBJ_ARMA_OLD {
    unsigned char cPriority;
    unsigned char cModelRange[0x2];
    unsigned char cUnused[0x2];
    unsigned char cSoundValue;
    unsigned char unknown006[0x2];
    float fWeaponAdjust;
};

struct OBJ_ARMA {
    OBJ_ARMA(OBJ_ARMA_OLD aOAO)
    {
        cPriorityA[0] = cPriorityA[1] = aOAO.cPriority;
        cModelRange[0] = aOAO.cModelRange[0];
        cModelRange[1] = aOAO.cModelRange[1];
        cUnused[0] = aOAO.cUnused[0];
        cUnused[1] = aOAO.cUnused[1];
        cSoundValue = aOAO.cSoundValue;
        fWeaponAdjust = aOAO.fWeaponAdjust;
    }

    unsigned char cPriorityA[0x2];
    unsigned char cModelRange[0x2];
    unsigned char cUnused[0x2];
    unsigned char cSoundValue;
    unsigned char unknown007;
    float fWeaponAdjust;
};

typedef BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> ScaleModifierMap;

class TESObjectARMA : public TESObject, public TESRaceForm, public BGSBipedObjectForm {
public:
    virtual bool Load(TESFile* apFile);
    void UpdateBipedFacebonesModel(SEX eSex, bool abUpdate);

    OBJ_ARMA data;
    BGSModelMaterialSwap bipedModel[0x2];
    BGSModelMaterialSwap bipedModelFacebones[0x2];
    BGSModelMaterialSwap bipedModel1stPerson[0x2];
    BGSTextureSet* pSkinTexturesA[0x2];
    BGSListForm* pSkinTextureSwapListsA[0x2];
    BSTArray<TESRace*> AdditionalRaces;
    BGSFootstepSet* pFootstepSet;
    BGSArtObject* pArtObject;
    ScaleModifierMap* pScaleModifiers[0x2];
};

// src: PC_PDB_2019 0x14032e1d0
bool TESObjectARMA::Load(TESFile* apFile)
{
    ENUM_FORM_ID eFormType = apFile->GetTESForm();
    unsigned int currentBoneScaleSex = 0;
    BSFixedString currentBoneScaleBone;
    if ((unsigned char)eFormType != 0x69)
        return false;

    AdditionalRaces.clear();
    LoadForm(apFile);
    SetInitialized(false);

    CHUNK_ID eChunk = apFile->GetTESChunk();
    while (eChunk) {
        char stringBuf[260];
        unsigned int id;
        OBJ_ARMA_OLD oldData;
        NiPoint3 scales;
        switch (eChunk) {
        case (CHUNK_ID)0x304d414e:
            apFile->GetChunkData(&id, sizeof(id));
            pSkinTexturesA[0] = reinterpret_cast<BGSTextureSet*>(static_cast<uintptr_t>(id));
            break;
        case (CHUNK_ID)0x314d414e:
            apFile->GetChunkData(&id, sizeof(id));
            pSkinTexturesA[1] = reinterpret_cast<BGSTextureSet*>(static_cast<uintptr_t>(id));
            break;
        case (CHUNK_ID)0x324d414e:
            apFile->GetChunkData(&id, sizeof(id));
            pSkinTextureSwapListsA[0] = reinterpret_cast<BGSListForm*>(static_cast<uintptr_t>(id));
            break;
        case (CHUNK_ID)0x334d414e:
            apFile->GetChunkData(&id, sizeof(id));
            pSkinTextureSwapListsA[1] = reinterpret_cast<BGSListForm*>(static_cast<uintptr_t>(id));
            break;
        case (CHUNK_ID)0x32444f42:
            apFile->GetChunkData(&bipedModelData.iBipedObjectSlots, sizeof(bipedModelData.iBipedObjectSlots));
            break;
        case (CHUNK_ID)0x32444f4d:
            apFile->GetChunkData(stringBuf, sizeof(stringBuf));
            bipedModel[0].SetModel(stringBuf);
            break;
        case (CHUNK_ID)0x33444f4d:
            apFile->GetChunkData(stringBuf, sizeof(stringBuf));
            bipedModel[1].SetModel(stringBuf);
            break;
        case (CHUNK_ID)0x34444f4d:
            apFile->GetChunkData(stringBuf, sizeof(stringBuf));
            bipedModel1stPerson[0].SetModel(stringBuf);
            break;
        case (CHUNK_ID)0x35444f4d:
            apFile->GetChunkData(stringBuf, sizeof(stringBuf));
            bipedModel1stPerson[1].SetModel(stringBuf);
            break;
        case (CHUNK_ID)0x46324f4d:
            TESModel::LoadFlags(&bipedModel[0], apFile);
            break;
        case (CHUNK_ID)0x46334f4d:
            TESModel::LoadFlags(&bipedModel[1], apFile);
            break;
        case (CHUNK_ID)0x46344f4d:
            TESModel::LoadFlags(&bipedModel1stPerson[0], apFile);
            break;
        case (CHUNK_ID)0x46354f4d:
            TESModel::LoadFlags(&bipedModel1stPerson[1], apFile);
            break;
        case (CHUNK_ID)0x43324f4d:
            BGSModelMaterialSwap::LoadColorRemappingIndexChunk(&bipedModel[0], apFile);
            break;
        case (CHUNK_ID)0x43334f4d:
            BGSModelMaterialSwap::LoadColorRemappingIndexChunk(&bipedModel[1], apFile);
            break;
        case (CHUNK_ID)0x43344f4d:
            BGSModelMaterialSwap::LoadColorRemappingIndexChunk(&bipedModel1stPerson[0], apFile);
            break;
        case (CHUNK_ID)0x43354f4d:
            BGSModelMaterialSwap::LoadColorRemappingIndexChunk(&bipedModel1stPerson[1], apFile);
            break;
        case (CHUNK_ID)0x53324f4d:
            BGSModelMaterialSwap::LoadModelMaterialSwapChunk(&bipedModel[0], apFile);
            break;
        case (CHUNK_ID)0x53334f4d:
            BGSModelMaterialSwap::LoadModelMaterialSwapChunk(&bipedModel[1], apFile);
            break;
        case (CHUNK_ID)0x53344f4d:
            BGSModelMaterialSwap::LoadModelMaterialSwapChunk(&bipedModel1stPerson[0], apFile);
            break;
        case (CHUNK_ID)0x53354f4d:
            BGSModelMaterialSwap::LoadModelMaterialSwapChunk(&bipedModel1stPerson[1], apFile);
            break;
        case (CHUNK_ID)0x54324f4d:
            TESModel::LoadModelChildDataChunk(&bipedModel[0], apFile);
            break;
        case (CHUNK_ID)0x54334f4d:
            TESModel::LoadModelChildDataChunk(&bipedModel[1], apFile);
            break;
        case (CHUNK_ID)0x54344f4d:
            TESModel::LoadModelChildDataChunk(&bipedModel1stPerson[0], apFile);
            break;
        case (CHUNK_ID)0x54354f4d:
            TESModel::LoadModelChildDataChunk(&bipedModel1stPerson[1], apFile);
            break;
        case (CHUNK_ID)0x41544144:
            LoadData(apFile, &oldData, sizeof(oldData));
            // Q14: the first eight bytes of the old record are copied in before the conversion (the game keeps this store)
            *reinterpret_cast<uint64_t*>(&data) = *reinterpret_cast<uint64_t*>(&oldData);
            data = OBJ_ARMA(oldData);
            break;
        case (CHUNK_ID)0x4d414e44:
            apFile->GetChunkData(&data, sizeof(data));
            break;
        case (CHUNK_ID)0x424d5342:
            apFile->GetChunkData(stringBuf, sizeof(stringBuf));
            currentBoneScaleBone = stringBuf;
            break;
        case (CHUNK_ID)0x534d5342:
            apFile->GetChunkData(&scales, sizeof(scales));
            if (!pScaleModifiers[currentBoneScaleSex])
                pScaleModifiers[currentBoneScaleSex] = new ScaleModifierMap;
            pScaleModifiers[currentBoneScaleSex]->SetAt(currentBoneScaleBone, scales);
            break;
        case (CHUNK_ID)0x504d5342:
            apFile->GetChunkData(&currentBoneScaleSex, sizeof(currentBoneScaleSex));
            break;
        case (CHUNK_ID)0x4c444f4d:
            apFile->GetChunkData(&id, sizeof(id));
            AdditionalRaces.Add(reinterpret_cast<TESRace*>(static_cast<uintptr_t>(id)));
            break;
        case (CHUNK_ID)0x44494445: {
            AutoMemContext kContext(0x62);
            MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize, 8);
            char* pBuffer = static_cast<char*>(buffer.pPtr);
            apFile->GetChunkData(pBuffer, apFile->m_actualChunkSize);
            SetFormEditorID(pBuffer);
        } break;
        case (CHUNK_ID)0x444e424f:
            LoadObjectBound(apFile);
            break;
        case (CHUNK_ID)0x4554424f:
        case (CHUNK_ID)0x4c4d424f:
        case (CHUNK_ID)0x544c424f: {
            BGSMod::Template::Items* pItems = GetObjectTemplate();
            if (pItems)
                pItems->Load(apFile);
        } break;
        case (CHUNK_ID)0x44414d56:
            LoadVMData(apFile);
            break;
        case (CHUNK_ID)0x44444e53:
            apFile->GetChunkData(&id, sizeof(id));
            pFootstepSet = reinterpret_cast<BGSFootstepSet*>(static_cast<uintptr_t>(id));
            break;
        case (CHUNK_ID)0x4d414e4f:
            apFile->GetChunkData(&id, sizeof(id));
            pArtObject = reinterpret_cast<BGSArtObject*>(static_cast<uintptr_t>(id));
            break;
        case (CHUNK_ID)0x4d414e52: {
            unsigned int tempint = 0;
            apFile->GetChunkData(&tempint, sizeof(tempint));
            pFormRace = reinterpret_cast<TESRace*>(static_cast<uintptr_t>(tempint));
        } break;
        case (CHUNK_ID)0x4e525450:
            LoadPreviewTransform(apFile);
            break;
        case (CHUNK_ID)0x50435453:
            LoadSoundTagComponent(apFile);
            break;
        default:
            break;
        }

        if (!apFile->NextChunk())
            break;
        eChunk = apFile->GetTESChunk();
    }

    UpdateBipedFacebonesModel(SEX_MALE, false);
    UpdateBipedFacebonesModel(SEX_FEMALE, false);
    return true;
}
}   // namespace f4m_14032e1d0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
