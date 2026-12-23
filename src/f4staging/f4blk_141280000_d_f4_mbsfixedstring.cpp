// src/f4staging/f4blk_141280000_d_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <functional>
#include <new>

// @f4 0x14128db30
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_14128db30 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class TESModel;
class BGSMaterialSwap;
struct BSExtraData;
class TESObjectREFR;
class QueuedFile;

class BGSPreviewTransform
{
public:
    void* pTransform;
    void* pTransformData;
};

class BGSModelMaterialSwap;

class TESModel
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual const char* GetModel();
    virtual void SetModel(const char* apModel);
    virtual BGSModelMaterialSwap* GetAsModelMaterialSwap();

    BSFixedString cModel;
    void* pTexturesA;
    void* pMaterialsA;
    void* pAddonsA;
    uint64_t uiCounts;
};

class BGSModelMaterialSwap : public TESModel
{
public:
    BGSMaterialSwap* GetMaterialSwap() const { return pMaterialSwap; }
    static BGSMaterialSwap* GetSwapOf(const BGSModelMaterialSwap* apModel) { if (apModel) return apModel->pMaterialSwap; return 0; }

    BGSMaterialSwap* pMaterialSwap;
    float fColorRemappingIndex;
};

struct BSTScatterTableBase_MaterialSwap
{
    uint64_t unk00;
};

class BGSMaterialSwap
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    BSTScatterTableBase_MaterialSwap materialSwapTable;
};

class TESForm
{
public:
    virtual void unknown000(); virtual void unknown008(); virtual void unknown010(); virtual void unknown018();
    virtual void unknown020(); virtual void unknown028(); virtual void unknown030(); virtual void unknown038();
    virtual void unknown040(); virtual void unknown048(); virtual void unknown050(); virtual void unknown058();
    virtual void unknown060(); virtual void unknown068(); virtual void unknown070(); virtual void unknown078();
    virtual void unknown080(); virtual void unknown088(); virtual void unknown090(); virtual void unknown098();
    virtual void unknown0a0(); virtual void unknown0a8(); virtual void unknown0b0(); virtual void unknown0b8();
    virtual void unknown0c0(); virtual void unknown0c8(); virtual void unknown0d0(); virtual void unknown0d8();
    virtual void unknown0e0(); virtual void unknown0e8(); virtual void unknown0f0(); virtual void unknown0f8();
    virtual void unknown100(); virtual void unknown108(); virtual void unknown110(); virtual void unknown118();
    virtual void unknown120(); virtual void unknown128(); virtual void unknown130(); virtual void unknown138();
    virtual void unknown140(); virtual void unknown148(); virtual void unknown150(); virtual void unknown158();
    virtual void unknown160(); virtual void unknown168(); virtual void unknown170(); virtual void unknown178();
    virtual void unknown180(); virtual void unknown188(); virtual void unknown190(); virtual void unknown198();
    virtual void unknown1a0(); virtual void unknown1a8(); virtual void unknown1b0(); virtual void unknown1b8();
    virtual void unknown1c0(); virtual void unknown1c8(); virtual void unknown1d0(); virtual void unknown1d8();
    virtual void unknown1e0(); virtual void unknown1e8(); virtual void unknown1f0(); virtual void unknown1f8();
    virtual void unknown200();
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);
    virtual void unknown210(); virtual void unknown218(); virtual void unknown220();
    virtual BGSPreviewTransform* GetPreviewTransform();

    void SetTemporary();
    unsigned int GetFormID() const { return iFormID; }

    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESBoundObject : public TESForm
{
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* pPreviewTransformData;
    uint64_t unk60;
};

class TESObjectSTAT : public TESBoundObject
{
public:
    TESObjectSTAT();

    BGSModelMaterialSwap model;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
};

class TESBoundObjectWithModel : public TESBoundObject
{
public:
    uint64_t unk68;
    uint64_t unk70;
    BGSModelMaterialSwap model;
};

class TESObjectARMO : public TESBoundObject
{
public:
    BGSModelMaterialSwap* GetWorldModel() const { return pWorldModel; }

    uint64_t unk68[0x4d];
    BGSModelMaterialSwap* pWorldModel;
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aeType);
};

class TESObjectREFR : public TESForm
{
public:
    virtual void unknown230(); virtual void unknown238(); virtual void unknown240(); virtual void unknown248();
    virtual void unknown250(); virtual void unknown258(); virtual void unknown260(); virtual void unknown268();
    virtual void unknown270(); virtual void unknown278(); virtual void unknown280(); virtual void unknown288();
    virtual void unknown290(); virtual void unknown298(); virtual void unknown2a0(); virtual void unknown2a8();
    virtual void unknown2b0(); virtual void unknown2b8(); virtual void unknown2c0(); virtual void unknown2c8();
    virtual void unknown2d0(); virtual void unknown2d8(); virtual void unknown2e0(); virtual void unknown2e8();
    virtual void unknown2f0(); virtual void unknown2f8(); virtual void unknown300(); virtual void unknown308();
    virtual void unknown310(); virtual void unknown318(); virtual void unknown320(); virtual void unknown328();
    virtual void unknown330(); virtual void unknown338(); virtual void unknown340(); virtual void unknown348();
    virtual void unknown350(); virtual void unknown358(); virtual void unknown360(); virtual void unknown368();
    virtual void unknown370(); virtual void unknown378(); virtual void unknown380(); virtual void unknown388();
    virtual void unknown390(); virtual void unknown398(); virtual void unknown3a0(); virtual void unknown3a8();
    virtual void unknown3b0(); virtual void unknown3b8(); virtual void unknown3c0(); virtual void unknown3c8();
    virtual void unknown3d0(); virtual void unknown3d8(); virtual void unknown3e0(); virtual void unknown3e8();
    virtual void unknown3f0(); virtual void unknown3f8(); virtual void unknown400(); virtual void unknown408();
    virtual void unknown410(); virtual void unknown418(); virtual void unknown420(); virtual void unknown428();
    virtual void unknown430(); virtual void unknown438(); virtual void unknown440(); virtual void unknown448();
    virtual void unknown450(); virtual void unknown458(); virtual void unknown460(); virtual void unknown468();
    virtual void unknown470(); virtual void unknown478(); virtual void unknown480(); virtual void unknown488();
    virtual void unknown490(); virtual void unknown498(); virtual void unknown4a0(); virtual void unknown4a8();
    virtual void unknown4b0(); virtual void unknown4b8(); virtual void unknown4c0(); virtual void unknown4c8();
    virtual void unknown4d0(); virtual void unknown4d8(); virtual void unknown4e0(); virtual void unknown4e8();
    virtual void unknown4f0(); virtual void unknown4f8(); virtual void unknown500(); virtual void unknown508();
    virtual void unknown510(); virtual void unknown518(); virtual void unknown520(); virtual void unknown528();
    virtual void unknown530(); virtual void unknown538(); virtual void unknown540(); virtual void unknown548();
    virtual void SetObjectReference(TESBoundObject* apObject);

    uint64_t unk20[0x1c];
    ExtraDataList* pExtraList;
};

namespace BSResource
{
class EntryQueue;
struct ModelEntry;
}
void FUN_14000e6f0(BSResource::EntryQueue* apQueue, BSResource::ModelEntry* apEntry); // EntryQueue<...>::Push

namespace BSModelDB
{
struct DBTraits
{
    struct ArgsType
    {
        unsigned int uiLODLevel;
        unsigned int uiTextureCount;
        unsigned char ucFlags;
    };
};

class NameContext
{
public:
    NameContext(const char* apName);
    ~NameContext();

    char cBuffer[0x108];
    const char* pName;
};
}

namespace BSResource
{
struct EntryBase
{
};

struct ModelEntry : public EntryBase
{
};

struct ID
{
    ID(const char* apName);

    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

class IEntryDB
{
public:
    bool ExistsIn(const ID& arID) const;
};

class EntryDBBaseUtil
{
public:
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

class EntryQueue
{
public:
    uint64_t pHead;
    uint64_t pTail;
    uint64_t uiLock;
};

class EntryBucketQueue
{
public:
    // Q14: the release queue's inline push
    void Push(ModelEntry* apEntry, unsigned int auiOffset)
    {
        f4m_14128db30::FUN_14000e6f0(&QBucket(uiStep + auiOffset), apEntry);
    }

    // Q14: the bucket accessor (keeps the index add as written)
    EntryQueue& QBucket(unsigned int auiIndex) { return Buckets[auiIndex % 512]; }

    EntryQueue Buckets[512];
    volatile unsigned int uiStep; // Q14: the step is read once, as a shared counter
};

class ModelEntryDB : public IEntryDB
{
public:
    // Q14: the database's inline release
    void Release(ModelEntry* apEntry)
    {
        if (EntryDBBaseUtil::ReleaseEntryAction(apEntry))
            ReleaseQueue.Push(apEntry, 511);
    }

    uint64_t unk00[0x110e0];
    EntryBucketQueue ReleaseQueue;
};

class RHandleType
{
public:
    RHandleType() : pEntry(0) {}
    ~RHandleType() { Release(pEntry); }

    static void Release(ModelEntry* apEntry);

    ModelEntry* pEntry;
};

enum ErrorCode
{
    kErrorCode_None = 0,
    kErrorCode_Pending = 6
};
}

extern BSResource::ModelEntryDB* DAT_1458cd0a0;

inline void BSResource::RHandleType::Release(ModelEntry* apEntry)
{
    if (apEntry)
        DAT_1458cd0a0->Release(apEntry);
}

BSResource::ErrorCode FUN_1401374d0(TESModel* apModel, BSResource::RHandleType& arHandle, QueuedFile* apFile, const BSModelDB::DBTraits::ArgsType& arArgs); // TESModelDB::Request

namespace ModelLoader
{
class BoundObjectInfo
{
public:
    BoundObjectInfo(TESBoundObject* apBound, TESObjectREFR* apRef, bool abHighDetail);

    TESModel* pModel;
    unsigned int uiLODMult;
};
}

class QueuedFile
{
public:
    virtual ~QueuedFile();
    void QueueMe();
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class BSQueuedResourceCollection : public QueuedFile
{
public:
};

void FUN_1402e6710(BSQueuedResourceCollection* apCollection, BSResource::RHandleType&& arHandle, bool abPending, BSFixedString&& arName); // BSQueuedResourceCollection<...>::Add
namespace nsInventory3DManager
{
class NewInventoryMenuItemLoadTask;
class NewInventoryMenuItemMaterialSwapTextureLoadTask
{
public:
    NewInventoryMenuItemMaterialSwapTextureLoadTask(NewInventoryMenuItemLoadTask* apParent);
};

class NewInventoryMenuItemMaterialSwapMaterialLoadTask : public QueuedFile
{
public:
    NewInventoryMenuItemMaterialSwapMaterialLoadTask(NewInventoryMenuItemMaterialSwapTextureLoadTask* apParent);
};

class NewInventoryMenuItemLoadTask : public BSQueuedResourceCollection
{
protected:
    virtual void unknown008(); virtual void unknown010(); virtual void unknown018(); virtual void unknown020();
    virtual void unknown028(); virtual void unknown030(); virtual void unknown038(); virtual void unknown040();
    virtual void unknown048(); virtual void unknown050(); virtual void unknown058(); virtual void unknown060();
    virtual void unknown068(); virtual void unknown070();
    virtual void DoRequestHandles();

public:
    uint64_t unk08[0x16];
    unsigned __int64 ItemHash;
    NiPointer<NewInventoryMenuItemMaterialSwapMaterialLoadTask> spMaterialSwapMaterialTask;
    NiPointer<NewInventoryMenuItemMaterialSwapTextureLoadTask> spMaterialSwapTextureTask;
    TESForm* pFormToLoad;
    TESBoundObject* pBound;
    TESObjectREFR* pTempRef;
    float fAlpha;
    unsigned int uiUniqueIndex;
    unsigned int Count;
};
}

struct CollectMaterial;
void FUN_141291210(const BSTScatterTableBase_MaterialSwap* apTable, const CollectMaterial& arFunctor); // BSTScatterTableBase<...>::ForEachImpl<CollectMaterial>

struct CollectMaterial
{
    CollectMaterial() {}
    CollectMaterial(nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask* apTask) : pTask(apTask) {}

    nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask* pTask;
};

struct ModIndexCaptures
{
    nsInventory3DManager::NewInventoryMenuItemLoadTask* pThis;
    std::hash<unsigned int>* pHashCharFn;
    BSModelDB::DBTraits::ArgsType* pArgs;
    BSResource::RHandleType* pHandle;

    ModIndexCaptures(nsInventory3DManager::NewInventoryMenuItemLoadTask* apThis, std::hash<unsigned int>* apHash, BSModelDB::DBTraits::ArgsType* apArgs, BSResource::RHandleType* apHandle)
        : pThis(apThis), pHashCharFn(apHash), pArgs(apArgs), pHandle(apHandle) {}
    ModIndexCaptures() {}
};

struct ModIndexFunctor
{
    bool* pDone;
    const ModIndexCaptures* pCaptures;
};

int BSsprintf(char* apBuffer, size_t uiSize, const char* apFormat, ...);
char* BSstristr(char* apString, const char* apSubString);
void* FUN_1400030d0(size_t size);
void FUN_1412939f0(NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask>* apPointer, nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask* apObject);
void FUN_1412939b0(NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask>* apPointer, nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask* apObject);
void FUN_1412916a0(BSExtraData* apExtra, ModIndexFunctor* const& arFunctor);

extern char DAT_142c57b00[];

// src: PC_PDB_2019 0x14128db30
void nsInventory3DManager::NewInventoryMenuItemLoadTask::DoRequestHandles()
{
    if (pBound)
    {
        ModelLoader::BoundObjectInfo info(pBound, pTempRef, true);
        TESModel* pModel = info.pModel; // Q14: the requested model, read once
        CollectMaterial collector1; // Q14: one collector per branch
        CollectMaterial collector2;
        CollectMaterial collector3;
        BSModelDB::DBTraits::ArgsType args; // Q14: the request locals live for the whole block
        std::hash<unsigned int> hashCharFn;
        unsigned int uiFormID;
        bool bDone;
        ModIndexCaptures captures;
        ModIndexFunctor functor;
        ModIndexFunctor* pFunctor;
        TESBoundObject* pOrigBound = pBound; // Q14: the replaced bound object
        if (pOrigBound->cFormType == 0x2b)
        {
            void* pMemory = MemoryManager::Instance().Allocate(sizeof(TESObjectSTAT), 0, false);
            TESObjectSTAT* pStat = pMemory ? new (pMemory) TESObjectSTAT : 0;
            pStat->SetTemporary();
            pStat->SetFormID(0x5c, true);
            pStat->pPreviewTransformData = pOrigBound->GetPreviewTransform()->pTransformData;
            pBound = pStat;
            pTempRef->SetObjectReference(pStat);
            TESObjectARMO* pArmor = static_cast<TESObjectARMO*>(pOrigBound);
            if (pArmor->pWorldModel && pArmor->pWorldModel->cModel.QLength())
            {
                pStat->model.SetModel(pArmor->pWorldModel->GetModel());
                BGSMaterialSwap* pSwap = pArmor->pWorldModel->pMaterialSwap;
                if (pSwap)
                {
                    pStat->model.pMaterialSwap = pSwap;
                    void* pTexMem = FUN_1400030d0(0xd8);
                    FUN_1412939f0(&spMaterialSwapTextureTask, pTexMem ? new (pTexMem) NewInventoryMenuItemMaterialSwapTextureLoadTask(this) : 0);
                    void* pMatMem = FUN_1400030d0(0xd0);
                    FUN_1412939b0(&spMaterialSwapMaterialTask, pMatMem ? new (pMatMem) NewInventoryMenuItemMaterialSwapMaterialLoadTask(spMaterialSwapTextureTask.m_pObject) : 0);
                    collector1.pTask = spMaterialSwapMaterialTask.m_pObject;
                    FUN_141291210(&pSwap->materialSwapTable, collector1);
                }
            }
            else if (static_cast<TESBoundObjectWithModel*>(pOrigBound)->model.cModel.QLength())
            {
                TESBoundObjectWithModel* pModelBound = static_cast<TESBoundObjectWithModel*>(pOrigBound);
                char cmodelName[260];
                BSsprintf(cmodelName, sizeof(cmodelName), DAT_142c57b00, pModelBound->model.GetModel());
                char* pFound = BSstristr(cmodelName, ".nif");
                if (pFound)
                {
                    *pFound = 0;
                    strcat_s(cmodelName, sizeof(cmodelName), "_1.nif");
                }
                BSModelDB::NameContext ctx(cmodelName);
                BSResource::ID id(ctx.pName);
                if (DAT_1458cd0a0->ExistsIn(id))
                    pStat->model.SetModel(cmodelName);
                else
                    pStat->model.SetModel(pModelBound->model.GetModel());
                BGSMaterialSwap* pSwap = pModelBound->model.GetAsModelMaterialSwap()->pMaterialSwap;
                if (pSwap)
                {
                    pStat->model.pMaterialSwap = pSwap;
                    void* pTexMem = FUN_1400030d0(0xd8);
                    FUN_1412939f0(&spMaterialSwapTextureTask, pTexMem ? new (pTexMem) NewInventoryMenuItemMaterialSwapTextureLoadTask(this) : 0);
                    void* pMatMem = FUN_1400030d0(0xd0);
                    FUN_1412939b0(&spMaterialSwapMaterialTask, pMatMem ? new (pMatMem) NewInventoryMenuItemMaterialSwapMaterialLoadTask(spMaterialSwapTextureTask.m_pObject) : 0);
                    collector2.pTask = spMaterialSwapMaterialTask.m_pObject;
                    FUN_141291210(&pSwap->materialSwapTable, collector2);
                }
            }
        }
        else if (pModel)
        {
            BGSModelMaterialSwap* pModelSwap = pModel->GetAsModelMaterialSwap();
            BGSMaterialSwap* pSwap = pModelSwap ? pModelSwap->GetMaterialSwap() : 0;
            if (pSwap)
            {
                void* pTexMem = FUN_1400030d0(0xd8);
                FUN_1412939f0(&spMaterialSwapTextureTask, pTexMem ? new (pTexMem) NewInventoryMenuItemMaterialSwapTextureLoadTask(this) : 0);
                void* pMatMem = FUN_1400030d0(0xd0);
                FUN_1412939b0(&spMaterialSwapMaterialTask, pMatMem ? new (pMatMem) NewInventoryMenuItemMaterialSwapMaterialLoadTask(spMaterialSwapTextureTask.m_pObject) : 0);
                collector3.pTask = spMaterialSwapMaterialTask.m_pObject;
                    FUN_141291210(&pSwap->materialSwapTable, collector3);
            }
        }

        if (pModel)
        {
            if (pBound && pBound->cFormType == 0x24)
                pModel = &static_cast<TESObjectSTAT*>(pBound)->model;
            args.uiLODLevel = info.uiLODMult;
            args.uiTextureCount = 7;
            args.ucFlags = (args.ucFlags & ~2) | 0x3d;
            BSResource::RHandleType hmodelHandle;
            BSResource::ErrorCode eResult = FUN_1401374d0(pModel, hmodelHandle, this, args);
            if (eResult == BSResource::kErrorCode_None || eResult == BSResource::kErrorCode_Pending)
                FUN_1402e6710(this, static_cast<BSResource::RHandleType&&>(hmodelHandle), eResult == BSResource::kErrorCode_Pending, BSFixedString());
            uiFormID = pFormToLoad->GetFormID();
            ItemHash += hashCharFn(uiFormID);
            if (pBound->cFormType == 0x2c && Count > 1)
                ItemHash += 0xad2aca77eab29d13ULL;
            if (pTempRef)
            {
                BSExtraData* pExtra = pTempRef->pExtraList->GetByType(0x35);
                if (pExtra)
                {
                    captures.pThis = this;
                    captures.pHashCharFn = &hashCharFn;
                    bDone = false;
                    captures.pArgs = &args;
                    captures.pHandle = &hmodelHandle;
                    functor.pDone = &bDone;
                    functor.pCaptures = &captures;
                    pFunctor = &functor;
                    FUN_1412916a0(pExtra, pFunctor);
                }
            }
        }
    }
    if (spMaterialSwapMaterialTask.m_pObject)
        spMaterialSwapMaterialTask.m_pObject->QueueMe();
}
}   // namespace f4m_14128db30
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
