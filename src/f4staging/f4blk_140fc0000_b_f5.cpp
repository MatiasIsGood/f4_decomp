// src/f4staging/f4blk_140fc0000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSPointerHandle.h"
#include "OBJ_REFR.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140fcb850
namespace f4m_140fcb850 {

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140fcb850 (function name)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and template argument names of the stand-in types,
// and the layouts of the stand-in types whose members are named; untouched ranges are gaps named by their offset)
class ActorCause;
class BGSAnimationSequencer;
class BGSDialogueBranch;
class BGSEquipSlot;
class BGSLocation;
class BGSObjectInstance;
class BGSScene;
class BSAnimationGraphManager;
class BSFaceGenNiNode;
class BSFixedString;
class BGSOutfit;
class DialogueResponse;
class ExtraDataList;
class MagicCaster;
class MagicTarget;
class NiAVObject;
class NiNode;
class NiRTTI;
class TESActorBase;
class TESPackage;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace MagicSystem
{
    enum CastingSource {};
}
enum BGSEquipIndex {};
enum BIPED_OBJECT {};
enum IO_TASK_PRIORITY {};
enum RESET_3D_FLAGS {};
enum ITEM_REMOVE_REASON
{
    IRR_NONE = 0
};
class BGSExplosion;
class TESBoundObject;

class BGSInventoryItem
{
public:
    class Stack;
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, the constructors, the destructor, the assignment and the member)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

// src: PDB 1.10.155 (class, members, the union and SetXMVector)
class NiPoint4
{
public:
    void SetXMVector(const __m128& arVector) { _mm_store_ps(m_pt, arVector); }

    NiPoint4& operator=(const NiPoint4& arOther)
    {
        m_pt[0] = arOther.m_pt[0];
        m_pt[1] = arOther.m_pt[1];
        m_pt[2] = arOther.m_pt[2];
        m_pt[3] = arOther.m_pt[3];
        return *this;
    }

    union
    {
        float m_pt[4];
        uint8_t unknown000[0x10];
    };
};

// src: PDB 1.10.155 (member, SetXMCol and its parameters, the assignment, FromEulerAnglesZXY)
class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arOther)
    {
        m_pEntry[0] = arOther.m_pEntry[0];
        m_pEntry[1] = arOther.m_pEntry[1];
        m_pEntry[2] = arOther.m_pEntry[2];
        return *this;
    }

    void SetXMCol(unsigned int auiIndex, const __m128& arRow) { m_pEntry[auiIndex].SetXMVector(arRow); }
    void FromEulerAnglesZXY(float, float, float);

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members, the size, 0x40)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155 (class, the new virtual functions up to IsNode in the PDB's order, overloads in descending slot order)
class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

// src: PDB 1.10.155 (class, the base, the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    uint8_t unknown010[0x18];
};

// src: PDB 1.10.155 (class, the base, SetSelectiveUpdate with its parameter, members at their offsets, the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    static const unsigned __int64 SELECTIVE_UPDATE_MASK = 2;

    virtual ~NiAVObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    void SetSelectiveUpdate(bool bUpdate)
    {
        unsigned __int64& uFlags = m_uFlags; // Q14: the flags word, kept for the bytes (the PDB lists no such local)
        if (bUpdate)
            uFlags |= SELECTIVE_UPDATE_MASK;
        else
            uFlags &= ~SELECTIVE_UPDATE_MASK;
    }

    uint8_t unknown028[0x8];
    NiTransform m_kLocal;
    uint8_t unknown070[0x98];
    unsigned __int64 m_uFlags;
    uint8_t unknown110[0x10];
};

// src: PDB 1.10.155 (class, the bases, the size, 0xe0)
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();

    uint8_t unknown010[0xe0 - 0x10];
};

// src: PDB 1.10.155 (class, virtual slots 0 to 4, GetAnimationGraphManager with its parameter); a private stand-in
// for the kit header, whose slot 4 is unresolved there
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString&);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const = 0;

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspAnimGraphMgr) const
    {
        return GetAnimationGraphManagerImpl(aspAnimGraphMgr);
    }
};

// src: PDB 1.10.155 (class, the bases, the new virtual functions from Predestroy in the PDB's order, overload groups in
// descending slot order, the size, 0x110); a private stand-in for the flag-only kit header, which does not declare
// these virtual functions or the holder's slot 4
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    struct RemoveItemData;

    virtual float GetBaseActorValue(const ActorValueInfo&) const;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation*);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo*);
    virtual void AddDynamicIdleCRC(unsigned int);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int*, unsigned int) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene*);
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch*);
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause*);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3&);
    virtual void UpdateRefLight(float);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData&);
    virtual void AddWornOutfitImpl(BGSOutfit*, bool);
    virtual bool AddWornItem(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, bool,
        BGSEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject*, bool);
    virtual void SendContainerChangedEvent(const TESObjectREFR*, const TESObjectREFR*, const TESBoundObject*, int, unsigned int, unsigned short) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, TESObjectREFR*, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject*);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject*, bool);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool) const;

    static bool HasAddonFlags(NiNode*);
    static bool AddMasterParticleAddonNodes(NiNode*, bool);

    uint8_t unknown060[0x60];
    OBJ_REFR data;
    uint8_t unknown0f0[0x20];
};

// src: PDB 1.10.155 (class, Apply)
class BSMagicShaderParticles
{
public:
    void Apply(TESObjectREFR*, unsigned int);
};

// src: PDB 1.10.155 (class, StartAnimations)
class NiTimeController
{
public:
    static void StartAnimations(NiObjectNET*);
};

namespace BSPrecomputedVisibility
{
    // src: PDB 1.10.155 (class, RegisterDynamicObject)
    class MultiCellVisibilityData
    {
    public:
        void RegisterDynamicObject(NiAVObject*);
    };
}

// The singleton manager's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised static pinstanceS of the singleton base's QInstancePtr for the multi-cell
// visibility data (src: PDB 1.10.155).
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;

// src: PDB 1.10.155 (class, the base, members at their offsets, the size, 0x270)
class Projectile : public TESObjectREFR
{
public:
    void Init3D();

private:
    uint8_t unknown110[0xe8];
    BSMagicShaderParticles* pParticles;
    uint8_t unknown200[0x5c];
    float fScale;
    uint8_t unknown260[0x10];
};

// src: PC_PDB_2019 0x140fcb850
void Projectile::Init3D()
{
    NiAVObject* p3D = Get3D();
    if (p3D)
    {
        p3D->m_kLocal.m_fScale = fabsf(fScale);

        NiAVObject* p3D2 = Get3D();
        if (p3D2)
        {
            p3D2->m_kLocal.m_Translate = data.Location;
            NiMatrix3 rotate;
            rotate.FromEulerAnglesZXY(data.Angle.z, data.Angle.x, data.Angle.y);
            p3D2->m_kLocal.m_Rotate = rotate;
            // Q14: a never-run loop keeps the game's aligned join label.
            for (int i = 0; i < 0; ++i) {}
        }

        p3D->SetSelectiveUpdate(false);
        if (p3D->IsNode() && HasAddonFlags(p3D->IsNode()))
            AddMasterParticleAddonNodes(p3D->IsNode(), false);

        if (pParticles)
            pParticles->Apply(this, 1);

        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmanager;
        if (!GetAnimationGraphManager(spmanager))
            NiTimeController::StartAnimations(p3D);

        DAT_1458d0aa8->RegisterDynamicObject(p3D);
    }
}
}   // namespace f4m_140fcb850
