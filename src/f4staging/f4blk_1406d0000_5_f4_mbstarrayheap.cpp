// src/f4staging/f4blk_1406d0000_5_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "TESFileContainer.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1406d5e50
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1406d5e50 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1406d5e50 (function name, parameter and the locals)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and layout names of the stand-in types; untouched ranges are gaps named by their offset)

class BGSLoadFormBuffer;
class BGSPreviewTransform;
class BGSSaveFormBuffer;
class BGSSoundTagComponent;
class BSFixedString;
class BGSInventoryList;
class BSPathingRequest;
class ExtraDataList;
class TESBoundObject;
class TESFile;
class TESObjectCELL;
class TESObjectREFR;
struct FORM;
struct FORM_GROUP;
struct LOADED_REF_DATA;
struct TBO_InstanceData;
namespace BGSMod
{
    namespace Template
    {
        class Items;
    }
}
template <class TMapKey, class TMapValue> struct BSTDefaultScatterTable;
template <class TMapKey, class TMapValue, template <class, class> class TMapPolicy> class BSTHashMap;

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer, the dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release); the bodies as the game's own copies of the reference instance (0x14001ee60, 0x14000a2c0, 0x14000a3b0, 0x14000a860, 0x14000b0e0) have them
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the low ten bits
// of the count are the references, the bits from eleven up the object's handle entry; a private stand-in because the
// shared header declares no QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    virtual ~BSHandleRefObject();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
    unsigned int QRefCount() const;
    bool IsHandleValid() const;
    void ClearHandleEntryIndex();
    void SetHandleEntryIndex(unsigned int);
};

// src: PDB 1.10.155 (base, virtual slots 0 to 73, members, GetDisabled with its body as the game's own copy at
// 0x140023460 has it); a private stand-in of the flag-only shared header because that header declares no GetDisabled
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
    virtual bool LoadPartial(TESFile*);
    virtual bool LoadEdit(TESFile* apFile);
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool CheckSaveGame(BGSSaveFormBuffer*) const;
    virtual void unknown080();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer*);
    virtual void Revert(BGSLoadFormBuffer*);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const TBO_InstanceData*) const;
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
    virtual void LoadObjectBound(TESFile*);
    virtual void SavePreviewTransform(CHUNK_ID);
    virtual void LoadPreviewTransform(TESFile*);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual const TESObjectREFR* IsReference() const;
    virtual TESObjectREFR* IsReference();
    virtual unsigned int GetRefCount() const;
    virtual const char* GetTextForParsedSubTag(const BSFixedString& aSubTag) const;
    virtual void Copy(TESForm* apCopy);
    virtual bool BelongsInGroup(FORM*, bool, bool);
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;
    virtual bool SetFormEditorID(char const*);
    virtual bool IsParentFormTree();
    virtual void unknown1e8();
    virtual bool IsFormTypeChild(unsigned char);
    virtual bool LoopingActivate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
    virtual bool Activate(TESObjectREFR*, TESObjectREFR*, TESBoundObject*, int);
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);
    virtual const char* GetObjectTypeName() const;
    virtual bool QAvailableInGame() const;
    virtual BGSMod::Template::Items* GetObjectTemplate();
    virtual BGSPreviewTransform* GetPreviewTransform();
    virtual BGSSoundTagComponent* GetSoundTagComponent();
    virtual unsigned int GetFilledSlots() const;
    virtual float GetDesirability(TBO_InstanceData*, const TESForm*) const;
    virtual void unknown248();

    bool GetDisabled() const { return (iFormFlags >> 11) & 1; }

    TESFileContainer SourceFiles;   // 0x8
    unsigned int iFormFlags;        // 0x10
    unsigned int iFormID;           // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;        // 0x1a
    unsigned char pad_001b[0x5];
};

// src: PDB 1.10.155 (the class template and its constructors and assignments with their parameter ahThat); a private
// stand-in of the flag-only shared header, whose implicit copy operations would pass the handle by register
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(const Handle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(unsigned int auiBits) { this->iBits = auiBits; }

    const BSPointerHandle& operator=(const BSPointerHandle& ahThat)
    {
        this->iBits = ahThat.iBits;
        return *this;
    }
    const BSPointerHandle& operator=(const Handle& ahThat)
    {
        this->iBits = ahThat.iBits;
        return *this;
    }
    const BSPointerHandle& operator=(unsigned int auiBits)
    {
        this->iBits = auiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}
    BSTArrayConstIterator& operator=(const BSTArrayConstIterator& arOther)
    {
        pCurrent = arOther.pCurrent;
        return *this;
    }

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    bool operator==(const BSTArrayConstIterator& arOther) const { return pCurrent == arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    const T* operator->() const { return pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    BSTArrayConstIterator& operator--()
    {
        --pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator() : BSTArrayConstIterator<T>(0) {}
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
    BSTArrayIterator(const BSTArrayConstIterator<T>& arOther) : BSTArrayConstIterator<T>(arOther) {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    T* operator->() const { return const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
    BSTArrayIterator& operator--()
    {
        --this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class over the kit's allocator and base: begin, end, operator[], Add and RemoveAt with its
// parameter, GetIndex, and MoveItems declared)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    unsigned int Add(const T& arItem);

    unsigned int GetIndex(const BSTArrayIterator<T>& arIterator) const
    {
        return static_cast<unsigned int>(arIterator.pCurrent - static_cast<const T*>(this->QBuffer()));
    }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere)
    {
        unsigned int uiIndex = GetIndex(aWhere);
        if (size == 1)
        {
            if (this->QBuffer())
                size = 0;
        }
        else
        {
            BSTArrayBase::MoveItems(static_cast<T*>(this->QBuffer()), uiIndex, uiIndex + 1, size - uiIndex - 1, sizeof(T));
            --size;
        }
        if (size == 0)
            return BSTArrayIterator<T>(0);
        return BSTArrayIterator<T>(static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    void Remove(unsigned int aiIndex, unsigned int aiHowMany)
    {
        if (aiHowMany == size)
        {
            if (this->QBuffer())
                size = 0;
        }
        else
        {
            BSTArrayBase::MoveItems(static_cast<T*>(this->QBuffer()), aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(T));
            size -= aiHowMany;
        }
    }

    void MoveItems(unsigned int, unsigned int, unsigned int);
};

// src: PDB 1.10.155 (member)
template <class TEvent>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                                   // 0x00
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;     // 0x08
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA; // 0x20
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA; // 0x38
    unsigned char cNotifying;                                           // 0x50
};

template <class T> struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (member)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PDB 1.10.155 (base, size 0x10)
class NiPoint3A : public NiPoint3
{
public:
    unsigned char pad_000c[0x4];
};

// src: PDB 1.10.155 (members)
struct OBJ_REFR
{
    NiPoint3A Angle;              // 0x0
    NiPoint3A Location;           // 0x10
    TESBoundObject* pObjectReference; // 0x20
};

class ActorCause;
class BGSAnimationSequencer;
class BGSBehaviorRootData;
class BGSDialogueBranch;
class BGSEquipSlot;
class BGSLocation;
class BGSObjectInstance;
class BGSOutfit;
class BGSScene;
class BSFaceGenNiNode;
class BipedAnim;
class DialogueResponse;
class Explosion;
class MagicCaster;
class MagicTarget;
class NiAVObject;
class NiNode;
class NiTransform;
class Projectile;
class TESActorBase;
class TESContainer;
class TESModel;
class TESObjectWEAP;
class TESPackage;
class TESRace;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSAnimationUpdateData;
struct hknpBodyId;
class hkVector4f;
enum BIPED_OBJECT {};
enum BGSEquipIndex {};
enum IO_TASK_PRIORITY {};
enum ITEM_REMOVE_REASON {};
enum RESET_3D_FLAGS {};
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace BGSInventoryItem
{
    class Stack;
}
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace MagicSystem
{
    enum CastingSource {};
}
template <class T0> class BGSObjectInstanceT;
template <class T0> class BSScrapArray;
template <int I0> class BSStaticStringT;

// src: PDB 1.10.155 (bases, members, virtual slots 74 to 192 in the PDB's order with overload groups in descending
// slot order, GetDistanceSqFromReference with its parameters; the size, 0x110); a private stand-in of the
// flag-only shared header, which declares no virtuals past TESForm's
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;

    TESObjectREFR(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra);
    TESObjectREFR();
    TESObjectREFR(const TESObjectREFR&);
    TESObjectREFR& operator=(const TESObjectREFR&);

    virtual ~TESObjectREFR();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3& arOriginalLocation, NiPoint3& arOriginalAngle, TESForm*& arpLocationForm, TESForm* apLocationForm);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation* apLocation);
    virtual void Update3DPosition(bool abWarp);
    virtual void UpdateSoundCallBack(bool abEndSceneAction);
    virtual bool SetDialoguewithPlayer(bool abFlag, bool, TESTopicInfo* apTopicInfo);
    virtual void AddDynamicIdleCRC(unsigned int auiCRC);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int* apCRCA, unsigned int auiRequestSize) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool abVal);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* apScene);
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch* apExclusiveBranch);
    virtual void StopCurrentDialogue(bool aForce);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause* apActorCause);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3& aposition);
    virtual void UpdateRefLight(float afDelta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(TESObjectREFR::RemoveItemData& arData);
    virtual void AddWornOutfitImpl(BGSOutfit* apOutfit, bool);
    virtual bool AddWornItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aiNumber, bool abForceEquip, BGSEquipIndex aEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLock);
    virtual void SendContainerChangedEvent(const TESObjectREFR* apOldContainer, const TESObjectREFR* apNewContainer, const TESBoundObject* apBaseObject, int aiCount, unsigned int auiReferenceFormID, unsigned short ausUniqueID) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aicount, TESObjectREFR* apOldContainer, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject* ap3d);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool abBackgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;
    virtual bool PopulateGraphProjectsToLoad(const NiAVObject* ap3D, BSScrapArray<BSStaticStringT<260> >& arProjectFilenameA) const;
    virtual TESModel* GetTESModel() const;
    virtual TESRace* GetVisualsRace() const;
    virtual void GetPhysicsTransform(NiTransform& arOutTransform) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual bool GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString>&) const;
    virtual bool GetBehaviorRootNameReplacement(BSFixedString&) const;
    virtual bool GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData>& arBehaviorRootA) const;
    virtual void OnHeadInitialized();
    virtual bool InitNonNPCAnimation(NiNode& arNodeForAnim);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& arNodeToTest);
    virtual void ModifyAnimationUpdateData(BSAnimationUpdateData&);
    virtual bool ShouldSaveAnimationOnUnloading() const;
    virtual bool ShouldSaveAnimationOnSaving() const;
    virtual bool ShouldPerformRevert() const;
    virtual void UpdateAnimation(float afDelta);
    virtual void CollectPickNodes();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped() const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(bool abFirstPerson) const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;
    virtual void SetBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped);
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex, bool);
    virtual void CreateInventoryList(const TESContainer* apContainer);
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow(bool);
    virtual void SetObjectReference(TESBoundObject* apObject);
    virtual void MoveHavok(bool abForceRec);
    virtual void GetLinearVelocity(NiPoint3& arVelocity) const;
    virtual void ApplyMovementDelta(float afTimeDelta, const NiPoint3A& arDelta, const NiPoint3& arAngleDelta);
    virtual void SetActionComplete(bool);
    virtual void SetMovementComplete(bool);
    virtual void Disable();
    virtual void ResetInventory(bool abLeveledOnly);
    virtual NiAVObject* GetCurrent3D() const;
    virtual Explosion* IsExplosion();
    virtual const Explosion* IsExplosion() const;
    virtual Projectile* IsProjectile();
    virtual const Projectile* IsProjectile() const;
    virtual bool OnAddCellPerformQueueReference(TESObjectCELL&) const;
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual bool TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry(bool);
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual TESObjectCELL* GetSaveParentCell() const;
    virtual void SetParentCell(TESObjectCELL* apCell);
    virtual bool IsDead(bool) const;

    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abDisabled, bool abSameSpace, bool abDiffZHeight) const;

    TESObjectCELL* pParentCell;  // 0xb8
    OBJ_REFR data;               // 0xc0
    LOADED_REF_DATA* pLoadedData; // 0xf0
    BGSInventoryList* pInventoryList; // 0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList; // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;          // 0x10b
    unsigned char pad_010c[0x4];
};

class HandleManager;

// src: the game's handle lookup (the entry fields as its copy reads them: the flags at 0x0 and the handle-counted object at 0x8, entries of 16 bytes)
struct QHandleEntry
{
    unsigned int uiFlags;
    unsigned char pad_0004[0x4];
    BSHandleRefObject* pHandleObject;
};
extern QHandleEntry DAT_1438cd030[]; // 0x1438cd030

// src: PDB 1.10.155 (the interface: GetSmartPointer with its parameters, the two overloads the PDB declares; the non-constant-reference overload's body as the game's own copy at 0x14000ab60 has it)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            unsigned int uiIndex = uiBits & 0x1fffff;
            unsigned int uiAge = uiBits & 0x3e00000;
            QHandleEntry& arEntry = DAT_1438cd030[uiIndex];
            T* pRef = arEntry.pHandleObject ? static_cast<T*>(arEntry.pHandleObject) : 0;
            arSmartPointer = pRef;
            if ((arEntry.uiFlags & (1 << 26)) == 0 || (arEntry.uiFlags & 0x3e00000) != uiAge || arSmartPointer->QHandleEntryIndex() != uiIndex)
            {
                arHandle = 0;
                arSmartPointer = (T*)0;
            }
        }
        else
        {
            arSmartPointer = (T*)0;
        }
        return arSmartPointer.getPtr() != 0;
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PDB 1.10.155 (the base)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        Manager::GetSmartPointer(arHandle, static_cast<NiPointer<TESObjectREFR>&>(*this));
    }
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        Manager::GetSmartPointer(arHandle, static_cast<NiPointer<TESObjectREFR>&>(*this));
    }
};

class BGSProcedureTravelExecState;
class IAIWorldLocation;
struct IProcedureTreeExecState;

template <class TItem, class TPayload>
class BGSTypedItem
{
public:
    virtual ~BGSTypedItem();
};

// src: PDB 1.10.155 (base, members; the size, 0x68)
class BGSProcedureFleeExecState : public BGSTypedItem<BGSProcedureFleeExecState, IProcedureTreeExecState>
{
protected:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetClosestAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);

public:
    const IAIWorldLocation* pLocation;                                       // 0x8
    BGSProcedureTravelExecState* pTravelExecState;                           // 0x10
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest; // 0x18
    NiPoint3 pFleePoint;                                                     // 0x20
    float fFleeDist;                                                         // 0x2c
    float fFleeDestinationRadius;                                            // 0x30
    float fAvoidNodeRadius;                                                  // 0x34
    float fDialogueTimer;                                                    // 0x38
    float fMaxDistRemaining;                                                 // 0x3c
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> AvoidRefsA; // 0x40
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTeleportDoor; // 0x58
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefFleeTo;    // 0x5c
    bool bFleeSucceeded;                                                     // 0x60
    bool bUseDynamicGoalLocation;                                            // 0x61
    bool bForgetDeadThreats;                                                 // 0x62
    bool bQuiet;                                                             // 0x63
    bool bFaceFleeTarget;                                                    // 0x64
    unsigned char pad_0065[0x3];
};

// BSUntypedPointerHandle<21,5>::hNull (src: PDB 1.10.155), the null handle: a static member the shared map does not name, read through its placeholder
extern unsigned int DAT_1438cce04;
extern const float DAT_142c48d68; // the initial closest distance, the largest finite float read from read-only data

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BGSProcedureFleeExecState::GetClosestAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spfromref(ahRef);
    if (!bUseDynamicGoalLocation)
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hNull;
        hNull.iBits = DAT_1438cce04;
        return hNull;
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hClosest;
    hClosest.iBits = DAT_1438cce04;
    float fClosestDistSq = DAT_142c48d68;
    unsigned int uiIndex = 0;
    for (BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href : AvoidRefsA)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(href);
        if (!spref || spref->GetDisabled() || (bForgetDeadThreats && spref->IsDead(false)))
        {
            AvoidRefsA.Remove(uiIndex, 1);
            break;
        }
        float fDistSq = spref->GetDistanceSqFromReference(spfromref.getPtr(), false, false, true);
        if (fClosestDistSq > fDistSq)
        {
            hClosest = href;
            fClosestDistSq = fDistSq;
        }
        ++uiIndex;
    }
    return hClosest;
}
}   // namespace f4m_1406d5e50
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
