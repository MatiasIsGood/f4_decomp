// src/f4staging/f4blk_140eb0000_a_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiRefObject.h"

// @f4 0x140eba3c0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140eba3c0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140eba3c0 (function name)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (ours); bytes no
// member names are gaps named by their offset)

class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;

// src: PDB 1.10.155 (base, the destructor, virtual slots 2 to 4 (overload group in descending slot order), the size, 0x10)
class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    static const NiRTTI ms_RTTI;
};

// src: PDB 1.10.155 (base, the destructor, the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    virtual ~NiObjectNET();

    unsigned char unknown010[0x18];
};

class NiAVObject;

// src: PDB 1.10.155 (base, the destructor, the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    virtual ~NiAVObject();

    unsigned char unknown028[0xf8];
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer();
    NiPointer(T* apObject);
    ~NiPointer();

    operator T*() const;
    T* operator->() const;

    T* m_pObject;
};

template <class T> class NiTNewInterface;

// src: PDB 1.10.155 (the class template, from its instance NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >
// (the parameter names are ours), the destructor, the constructors, the copy assignment, the members used, the size, 0x18)
template <class T, class TAllocator>
class NiTArray
{
public:
    NiTArray(const NiTArray<T, TAllocator>&);
    NiTArray(unsigned int uiMaxSize, unsigned int uiGrowBy);
    NiTArray<T, TAllocator>& operator=(const NiTArray<T, TAllocator>&);

    virtual ~NiTArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (the class template, from its instance NiTObjectArray<NiPointer<NiAVObject> > (the parameter names are ours), base, the constructor, the size, 0x18)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
public:
    NiTObjectArray(unsigned int uiMaxSize, unsigned int uiGrowBy);
};

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int> (the parameter names are ours), the constructor, parameter names, member, the size, 0x4)
template <class T>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T aValue);

    T Value;
};

// src: PDB 1.10.155 (base, members, methods GetAt and GetChildCount with their parameter names, the size, 0x140)
class NiNode : public NiAVObject
{
public:
    unsigned int GetChildCount() const { return m_kChildren.m_usESize; }
    NiAVObject* GetAt(unsigned int i) const { return m_kChildren.m_pBase[i].m_pObject; }
    NiAVObject* GetAtChecked(unsigned int i) const { if (m_kChildren.m_usSize <= i) return 0; return GetAt(i); }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    BSTAtomicValue<unsigned int> DirtyState;
    float fMeshLODFadeAmount;
};

// src: PDB 1.10.155 (enumeration QUEST_OBJECTIVE_STATE)
enum QUEST_OBJECTIVE_STATE
{
    QOS_DORMANT = 0,
    QOS_DISPLAYED = 1,
    QOS_COMPLETED = 2,
    QOS_COMPLETED_DISPLAYED = 3,
    QOS_FAILED = 4,
    QOS_FAILED_DISPLAYED = 5
};

// src: PDB 1.10.155 (struct QUEST_DATA, its members)
struct QUEST_DATA
{
    float fQuestDelayTime;
    unsigned short usFlags;
    unsigned char ucPriority;
    unsigned char ucQuestType;
};

// src: PDB 1.10.155 (enumeration QUEST_TYPE)
enum QUEST_TYPE
{
    QTYPE_NONE = 0,
    QTYPE_MAINQUEST = 1,
    QTYPE_BROTHERHOOD = 2,
    QTYPE_INSTITUTE = 3,
    QTYPE_MINUTEMEN = 4,
    QTYPE_RAILROAD = 5,
    QTYPE_MISCELLANEOUS = 6,
    QTYPE_SIDEQUESTS = 7,
    QTYPE_DLC01 = 8,
    QTYPE_DLC02 = 9,
    QTYPE_DLC03 = 10,
    QTYPE_COUNT = 11
};

class TESQuest;

// src: PDB 1.10.155 (class and its size, 0x2f0; QUEST_DATA at 0xf0; methods GetActive and QQuestType)
class TESQuest
{
public:
    // src: PC_PDB_2019 0x1405d6aa0
    bool GetActive() const;
    QUEST_TYPE QQuestType() const;

    unsigned char unknown000[0xf0];
    QUEST_DATA data;
    unsigned char unknown0f8[0x2f0 - 0xf8];
};

// src: PDB 1.10.155 (class and its size, 0x28; member pOwnerQuest)
class BGSQuestObjective
{
public:
    TESQuest* GetOwner() const;

    unsigned char unknown000[8];
    TESQuest* pOwnerQuest;
    unsigned char unknown010[0x28 - 0x10];
};

// src: PDB 1.10.155 (the destructor, the constructors, methods QObjective, QOwner and QState, the members, the size, 0x10)
class BGSInstancedQuestObjective
{
public:
    BGSInstancedQuestObjective(BGSQuestObjective* apObj, unsigned int auiInstanceID);
    BGSInstancedQuestObjective();
    ~BGSInstancedQuestObjective();

    BGSQuestObjective* QObjective() const;
    TESQuest* QOwner() const;
    QUEST_OBJECTIVE_STATE QState() const;
    bool CheckState(QUEST_OBJECTIVE_STATE aeState) const;

    BGSQuestObjective* pObjective;
    unsigned int uiInstanceID;
    QUEST_OBJECTIVE_STATE eInstanceState;
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator();

    bool operator!=(const BSTArrayConstIterator& arOther) const;
    const T& operator*() const;
    const T* operator->() const;
    BSTArrayConstIterator& operator++();

protected:
    BSTArrayConstIterator(const T* apItem);

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: the constructor, begin, end, operator[] and QSize;
// a private stand-in because the kit's BSTArray_inst.h defines the template with no members)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const;
    BSTArrayConstIterator<T> end() const;
    const T& operator[](unsigned int auiIndex) const;
    unsigned int QSize() const;
};

// src: PDB 1.10.155 (class template, members; a private stand-in because the kit's BSTEventSource.h pulls in the kit's empty BSTArray)
template <class TEvent>
class BSTEventSource
{
private:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

class ActorCause;
class BGSAnimationSequencer;
struct BGSBehaviorRootData;
class BGSDecalGroup;
class BGSDialogueBranch;
class BGSEquipIndex;
class BGSEquipSlot;
class BGSKeyword;
class BGSLocation;
class BGSObjectInstance;
class BGSOutfit;
class BGSScene;
enum BIPED_OBJECT;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
class BSAnimationGraphManager;
struct BSAnimationUpdateData;
enum BSEventNotifyControl;
class BSFaceGenNiNode;
class BSFixedString;
class BShkbAnimationGraph;
class BipedAnim;
class DialogueResponse;
class Explosion;
class ExtraDataList;
class INISettingCollection;
enum IO_TASK_PRIORITY;
enum ITEM_REMOVE_REASON;
class MagicCaster;
class MagicTarget;
class NiPoint3;
class NiPoint3A;
class NiTransform;
class Projectile;
enum RESET_3D_FLAGS;
class TBO_InstanceData;
class TESActorBase;
class TESBoundObject;
class TESContainer;
class TESModel;
class TESObjectCELL;
class TESObjectREFR;
class TESObjectWEAP;
class TESPackage;
class TESRace;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
class hkVector4f;
struct hknpBodyId;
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
    enum CastingSource;
}
template <class T> class BGSObjectInstanceT;
template <class T, class TAllocator> class BSPointerHandle;
template <class T> class BSScrapArray;
template <int Chars> class BSStaticStringT;
template <class T> class BSTEventSource;
template <class T, template <class> class TAllocator> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle;
template <class T> class SettingT;

// src: PDB 1.10.155 (bases, virtual slots 74 to 140 (overload groups in descending slot order), the size, 0x110;
// a private stand-in for the TESObjectREFR header the kit ships, whose Get3D overloads land in the wrong slots there)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;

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
    virtual bool UpdateInDialogue(DialogueResponse* apResponse, bool);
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

    unsigned char unknown0b8[0x58];
};

// src: PDB 1.10.155 (base, the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    unsigned char unknown110[0x380];
};

// src: PDB 1.10.155 (base, member listObjectives, methods GetVoiceFollowNode and HasActiveQuests, the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    NiAVObject* GetVoiceFollowNode();
    bool HasActiveQuests() const;

    unsigned char unknown490[0x7d8 - 0x490];
    BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> listObjectives;
    unsigned char unknown7f0[0xe10 - 0x7f0];
};

NiAVObject* PlayerCharacter::GetVoiceFollowNode()
{
    NiAVObject* pObject3D = Get3D();
    NiNode* pNode = pObject3D ? pObject3D->IsNode() : 0;
    NiAVObject* pFollowNode = pNode ? pNode->GetAtChecked(0) : 0;
    return pFollowNode ? pFollowNode : pObject3D;
}
}   // namespace f4m_140eba3c0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
