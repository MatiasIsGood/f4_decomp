#include "f4_common.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include <intrin.h>

// Names and layouts: src: PDB 1.10.155 unless noted.

enum MEM_CONTEXT {};
enum IO_TASK_PRIORITY {};
enum ENUM_LOD_MULT {};
enum SEX {};

// Form types tested here (src: CommonLibF4 ENUM_FORM_ID)
enum
{
    kFormType_DOOR = 0x20,
    kFormType_LIGH = 0x22,
    kFormType_SCOL = 0x25,
    kFormType_BNDS = 0x35,
    kFormType_ACHR = 0x41
};

// The thread's current memory context and texture load level.
extern "C" __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;
extern "C" __declspec(thread) unsigned int DAT_146a8c6d4;

class TES;
class BGSKeyword;
class BGSTextureSet;
class BGSMaterialSwap;
class BGSDestructibleObjectForm;
class TESRace;
struct QueueData;
class QueuedReference;

extern TES* DAT_145aa4288;   // tes

template<class T> struct BSTSmartPointerGamebryoRefCount
{
    static void Acquire(T* apObject) { apObject->IncRefCount(); }
    static void Release(T* apObject) { apObject->DecRefCount(); }
};

template<class T, template<class> class RefManager> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != nullptr; }

    T* pPtr;
};

class IOTask
{
public:
    virtual ~IOTask();

    IO_TASK_PRIORITY QPriority() const { return (IO_TASK_PRIORITY)(iKey >> 56); }   // src: reasoned
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        long newRefCount = _InterlockedDecrement(&iRefCount);
        if (newRefCount == 0)
            delete this;
    }

    unsigned __int64 iKey;             // 0x08
    IOTask* pLeft;                     // 0x10
    IOTask* pRight;                    // 0x18
    IOTask** ppRoot;                   // 0x20
    unsigned __int64 uiParentAndBlack; // 0x28
    volatile long iRefCount;           // 0x30
    int eState;                        // 0x34
    bool bPausable;                    // 0x38
};

class QueuedFile : public IOTask
{
public:
    void QueueMe();

    MEM_CONTEXT eContext;              // 0x40
    QueuedFile* spParent;              // 0x48
    void* pChildren;                   // 0x50
    volatile unsigned int uiState;     // 0x58
};

namespace BSTextureDB
{
    class QueuedHandles : public QueuedFile
    {
    public:
        void AddRequest(const char* apName, bool abQueue, bool abIsDDX, unsigned int auiLevel, bool abNoMips, bool abNormalMap, bool abSRGB);
    };
}

template<class T> class BSAutoQueuedResourceCollection
{
public:
    BSAutoQueuedResourceCollection(QueuedFile* apParent, IO_TASK_PRIORITY aePriority) : pParent(apParent), ePriority(aePriority) {}
    virtual ~BSAutoQueuedResourceCollection()
    {
        if (spCollection)
            spCollection->QueueMe();
    }
    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>& operator->();

    BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;   // 0x08
    QueuedFile* pParent;                                                // 0x10
    IO_TASK_PRIORITY ePriority;                                         // 0x18
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    void IncRef() { _InterlockedIncrement(&iRefCount); }
    void DecRef()
    {
        long newRefCount = _InterlockedDecrement(&iRefCount);
        if (newRefCount == 0)
            delete this;
    }

    volatile long iRefCount;           // 0x08
};

class BaseExtraList
{
public:
    void* pHead;
    void* ppTail;
    void* pFlags;
};

class ExtraDataList
{
public:
    virtual ~ExtraDataList();
    BaseExtraList BaseExtras;          // 0x08
    BSReadWriteLock ExtraRWLock;       // 0x20
    volatile long iRefCount;           // 0x28
};

class TESModel : public BaseFormComponent
{
public:
    virtual const char* GetModel();                               // slot 7
    virtual void SetModel(const char* apModel);                   // slot 8
    virtual class BGSModelMaterialSwap* GetAsModelMaterialSwap(); // slot 9

    BSFixedString cModel;              // 0x08
    unsigned char pad10[0x20];
};

class BGSModelMaterialSwap : public TESModel
{
public:
    BGSMaterialSwap* pSwapForm;        // 0x30
    float fColorRemappingIndex;        // 0x38
};

class TESBoundObject : public TESForm
{
public:
    unsigned char pad20[0x48];
};

class BGSBendableSpline : public TESBoundObject
{
public:
    unsigned char pad68[0x20];
    BGSTextureSet* pTextureSet;        // 0x88
};

class TESObjectLIGH : public TESBoundObject
{
public:
    unsigned char pad68[0x130];
    BSFixedString cGoboTexture;        // 0x198
};

class TESFullName : public BaseFormComponent
{
public:
    BSFixedString cFullName;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    void* pData;
};

class BGSOpenCloseForm : public BaseFormComponent
{
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
};

class TESFurniture : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap, public BGSDestructibleObjectForm, public BGSOpenCloseForm, public BGSKeywordForm
{
};

struct RACE_DATA
{
    unsigned char pad00[0x58];
    unsigned int uiFlags2;             // 0x58
};

class TESRace
{
public:
    unsigned char pad00[0xc0];
    TESModel pSkeletonModel[2];        // 0xc0
    TESModel pSkeletonChargenModel[2]; // 0x120
    RACE_DATA Data;                    // 0x180
};

// The vtable slots the shared headers do not name yet.
struct TESObjectREFR_vtbl
{
    void* reserved[144];
    TESModel* (*GetTESModel)(const TESObjectREFR*);   // slot 144
};

struct IKeywordFormBase_vtbl
{
    void* dtr_IKeywordFormBase;
    bool (*HasKeyword)(const IKeywordFormBase*, const BGSKeyword*, const TBO_InstanceData*);   // slot 1
};

namespace ModelLoader
{
    struct BoundObjectInfo
    {
        TESModel* pTESModel;
        ENUM_LOD_MULT eLODFadeMult;
        bool bUseFirstPersonModelIfAvailable;
    };
}

namespace BSModelDB
{
    namespace DBTraits
    {
        struct ArgsType
        {
            ENUM_LOD_MULT eLODFadeMult;
            unsigned int uiLoadLevel;
            char bPrepareAfterLoad : 1;
            char bFaceGenModel : 1;
            char bUseErrorMarker : 1;
            char bPerformProcess : 1;
            char bCreateFadeNode : 1;
            char bLoadTextures : 1;
        };
    }
}

struct QueueData
{
    TESObjectREFR* pRef;
    QueuedReference* pQueue;
    BSModelDB::DBTraits::ArgsType* pArgs;
    unsigned int uiIndex;
};

class QueuedReference : public QueuedFile
{
public:
    virtual void QueueModels();

    unsigned char pad60[0x60];
    unsigned int HandlesA_iSize;       // 0xc0
    unsigned char padc4[0xc];
    unsigned int uiBaseModelIndex;     // 0xd0
    unsigned char padd4[0x234];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;   // 0x308
};

// Switches the thread's memory context for its scope.  // src: PDB 1.10.155
struct AutoMemContext
{
    explicit AutoMemContext(MEM_CONTEXT aeContext) : iOldMemContext(DAT_146a8c9c0) { DAT_146a8c9c0 = aeContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
template<class T> class NiPointer;
// Q14: declared noalias so that the smart pointer it fills stays cached across the calls below, as in the game.
__declspec(noalias) bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahRef, NiPointer<TESObjectREFR>& aspRef);
// BGSObjectInstanceExtra::TryQueue
unsigned int FUN_14003c840(const QueueData* aData);
// BaseExtraList::RemoveExtra
bool FUN_1400804c0(BaseExtraList* apList, unsigned char aeType);
// ExtraDataList::GetInstanceData
TBO_InstanceData* FUN_14008a430(const ExtraDataList* apList);
// ExtraDataList::CreateFurnitureEntryData
void FUN_14009bc50(ExtraDataList* apList, const IKeywordFormBase* apKeywords, IO_TASK_PRIORITY aePriority);
// ModelLoader::BoundObjectInfo::BoundObjectInfo
ModelLoader::BoundObjectInfo* FUN_1400e3ab0(ModelLoader::BoundObjectInfo* apInfo, TESBoundObject* apObject, TESObjectREFR* apRef, bool abFirstPerson);
// TES::IsCellLoaded
bool FUN_1400f73a0(TES* apTES, TESObjectCELL* apCell, bool abAllowAttached);
// TESModelDB::TESQueuedHandles::AddRequest
void FUN_1401376b0(QueuedReference* apHandles, TESModel* apModel, const BSModelDB::DBTraits::ArgsType* apArgs);
// BGSDestructibleObjectForm::GetDestructionForm
BGSDestructibleObjectForm* FUN_14013a360(TESForm* apForm);
// BGSDestructibleObjectForm::QueueFiles
void FUN_14013c700(BGSDestructibleObjectForm* apForm, TESBoundObject* apObject, IO_TASK_PRIORITY aePriority, QueuedFile* apParent);
// TESModel::QueueChildData
void FUN_140160a20(const TESModel* apModel, QueuedFile* apParent, unsigned int auiLevel);
// PowerArmor::GetFurnitureKeyword
BGSKeyword* FUN_1401e29d0();
// PowerArmor::GetDefaultFrameFurniture
TESFurniture* FUN_1401e2c70();
// BGSStaticCollection::QueueFiles
void FUN_1402fd9d0(TESBoundObject* apCollection, IO_TASK_PRIORITY aePriority, QueuedFile* apParent);
// TESObjectDOOR::RequestTransitionCell
void FUN_14033ecb0(TESObjectCELL* apCell);
// TESObjectREFR::QueueEmbeddedWeapons
void FUN_140404320(TESObjectREFR* apRef, QueuedReference* apHandles, BSModelDB::DBTraits::ArgsType* apArgs);
// TESObjectREFR::IsFurniture
bool FUN_14047c9a0(const TESObjectREFR* apRef);
// TESObjectREFR::GetTeleport
TESObjectCELL** FUN_14047fc20(const TESObjectREFR* apRef);
// BGSTextureSet::QueueTextureSet
void FUN_1404c3d90(const BGSTextureSet* apSet, IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFirstPerson);
// PowerArmor::QActorInPowerArmor
bool FUN_1409cc980(const Actor* apActor);
// PowerArmor::QueueFurnitureVisualsSync
void FUN_1409cf3f0(TESObjectREFR* apRef, QueueData* apData);
// Actor::GetSex
SEX FUN_140d74610(const Actor* apActor);
// BSReadWriteLock::LockForWrite
void FUN_141b109b0(BSReadWriteLock* apLock);
// BSReadWriteLock::UnlockWrite
void FUN_141b10c00(BSReadWriteLock* apLock);
// BSFixedString::QString
const char* FUN_141b41fe0(const BSFixedString* apString);
// BSFixedString::QLength
unsigned int FUN_141b42170(const BSFixedString* apString);

// Write-lock policy of the engine's scoped lock guard.  // src: PDB 1.10.155
template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { FUN_141b109b0(&arLock); }
    static void Unlock(T& arLock) { FUN_141b10c00(&arLock); }
};

template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 0x1400e1ac0
void QueuedReference::QueueModels()
{
    AutoMemContext memContext(eContext);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle = hRef;
    NiPointer<TESObjectREFR> spref;
    FUN_14000ac90(handle, spref);
    if (!spref.m_pObject)
        return;
    TESBoundObject* baseObject = spref->data.pObjectReference;
    unsigned char formType = baseObject->cFormType;
    if (formType == kFormType_SCOL)
    {
        FUN_1402fd9d0(baseObject, QPriority(), this);
        return;
    }
                Actor* actor = nullptr;
                if (spref->cFormType == kFormType_ACHR)
                    actor = static_cast<Actor*>(spref.m_pObject);

                if (formType == kFormType_DOOR)
                {
                    TESObjectCELL** teleport = FUN_14047fc20(spref.m_pObject);
                    if (teleport && *teleport)
                        FUN_14033ecb0(*teleport);
                }
                else if (formType == kFormType_BNDS)
                {
                    BGSTextureSet* textureSet = static_cast<BGSBendableSpline*>(baseObject)->pTextureSet;
                    if (textureSet)
                        FUN_1404c3d90(textureSet, QPriority(), this, false);
                }
                else if (formType == kFormType_LIGH && FUN_141b42170(&static_cast<TESObjectLIGH*>(baseObject)->cGoboTexture) != 0)
                {
                    BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> queuedtex(this, QPriority());
                    const char* textureName = FUN_141b41fe0(&static_cast<TESObjectLIGH*>(baseObject)->cGoboTexture);
                    queuedtex->AddRequest(textureName, true, false, 0, false, false, true);
                }

                TESModel* model = (*reinterpret_cast<TESObjectREFR_vtbl**>(spref.m_pObject))->GetTESModel(spref.m_pObject);
                if (model && *model->GetModel())
                {
                    unsigned int loadLevel = DAT_146a8c6d4;
                    if (!FUN_1400f73a0(DAT_145aa4288, spref->pParentCell, true))
                        loadLevel = 2;
                    ModelLoader::BoundObjectInfo info;
                    FUN_1400e3ab0(&info, baseObject, spref.m_pObject, false);
                    BSModelDB::DBTraits::ArgsType args;
                    args.eLODFadeMult = info.eLODFadeMult;
                    args.uiLoadLevel = loadLevel;
                    args.bPrepareAfterLoad = true;
                    args.bFaceGenModel = false;
                    args.bUseErrorMarker = true;
                    args.bPerformProcess = true;
                    args.bCreateFadeNode = false;
                    args.bLoadTextures = true;
                    BGSModelMaterialSwap* materialSwap = model->GetAsModelMaterialSwap();
                    args.bLoadTextures = materialSwap == nullptr || materialSwap->pSwapForm == nullptr;
                    QueueData qd;
                    qd.pRef = spref.m_pObject;
                    qd.pQueue = this;
                    qd.pArgs = &args;
                    qd.uiIndex = 0;
                    FUN_140160a20(model, this, loadLevel);
                    FUN_14003c840(&qd);

                    TBO_InstanceData* instanceData = FUN_14008a430(spref->spExtraList.pPtr);
                    if (instanceData)
                        instanceData->IncRef();
                    const IKeywordFormBase& keywordBase = *spref.m_pObject;
                    IKeywordFormBase_vtbl* keywordVtbl = *reinterpret_cast<IKeywordFormBase_vtbl* const*>(&keywordBase);
                    if (keywordVtbl->HasKeyword(&keywordBase, FUN_1401e29d0(), instanceData))
                        FUN_1409cf3f0(spref.m_pObject, &qd);
                    FUN_140404320(spref.m_pObject, qd.pQueue, &args);

                    args.bCreateFadeNode = true;
                    unsigned int handleCount = HandlesA_iSize;
                    FUN_1401376b0(this, info.pTESModel, &args);
                    if (handleCount < HandlesA_iSize)
                        uiBaseModelIndex = handleCount;

                    if (actor)
                    {
                        TESRace* race = actor->pRace;
                        if (race && ((unsigned char)(race->Data.uiFlags2 >> 18) & 1))
                        {
                            TESModel* skeletonModel = &race->pSkeletonChargenModel[FUN_140d74610(actor)];
                            if (FUN_141b42170(&skeletonModel->cModel) == 0)
                                skeletonModel = race->pSkeletonModel;
                            if (skeletonModel && skeletonModel != info.pTESModel)
                            {
                                unsigned int skeletonCount = HandlesA_iSize;
                                FUN_1401376b0(this, skeletonModel, &args);
                                if (skeletonCount < HandlesA_iSize)
                                    uiBaseModelIndex = skeletonCount;
                            }
                        }
                    }
                    if (instanceData)
                        instanceData->DecRef();
                }

                BGSDestructibleObjectForm* destructible = FUN_14013a360(baseObject);
                if (destructible)
                    FUN_14013c700(destructible, baseObject, QPriority(), this);

                bool inPowerArmor = actor && FUN_1409cc980(actor);
                if (FUN_14047c9a0(spref.m_pObject) || (actor && (((unsigned char)(actor->uiFlags >> 1) & 1) || inPowerArmor)))
                {
                    ExtraDataList* extraList = spref->spExtraList.pPtr;
                    {
                        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(extraList->ExtraRWLock);
                        FUN_1400804c0(&extraList->BaseExtras, 0xd4);
                    }
                    const IKeywordFormBase* keywords;
                    if (inPowerArmor)
                        keywords = FUN_1401e2c70();
                    else
                        keywords = &static_cast<const IKeywordFormBase&>(*spref.m_pObject);
                    if (keywords)
                        FUN_14009bc50(spref->spExtraList.pPtr, keywords, (IO_TASK_PRIORITY)0);
                }
}