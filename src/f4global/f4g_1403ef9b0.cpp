#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSPointerHandle.h"
#include "BSSimpleList.h"
#include <float.h>

class BGSLoadFormBuffer
{
  public:
    char loadState[0x40];
    unsigned iChangeFlags;
    bool HasChange(unsigned bit) const { return ((iChangeFlags >> bit) & 1) != 0; }
};
class TESObjectCELL : public TESForm
{
  public:
    char cellData[0x44 - sizeof(TESForm)];
    unsigned char cCellState;
};
class TESBoundObject : public TESForm
{
};
class TESFurniture : public TESBoundObject
{
  public:
    char furnitureData[0x17f - sizeof(TESBoundObject)];
    unsigned char flags;
    void HandleMultiActorFurnitureFullOnLoad(TESObjectREFR&) const;
};
class DoorTeleportData
{
  public:
    void* pTeleportData;
};
class NiUpdateData
{
  public:
    float fTime;
    void* pCamera;
    unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
    NiUpdateData(unsigned flags = 0)
        : fTime(0), pCamera(0), uiFlags(flags), uiRenderObjects(0), uiFadeNodeDepth(0)
    {
    }
};
class NiObjectNET
{
};
class NiAVObject : public NiObjectNET
{
};
class NiControllerManager
{
  public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET*);
};
class NavMeshObstacleManager
{
  public:
    void OnDoorOpen(TESObjectREFR*);
    void OnDoorClose(TESObjectREFR*);
};
class BGSInventoryList
{
  public:
    void FinishLoadGame(BGSLoadFormBuffer*);
};
enum OBJECT_ACTION
{
    OpenAction = 4
};
class BGSOpenCloseForm
{
  public:
    enum OPEN_STATE : int;
    static bool IsAnimating(const TESObjectREFR&);
    static void SnapHavokTo3D(TESObjectREFR*);
    static bool SetOpenState(TESObjectREFR*, bool, bool);
};
class TESObjectDOOR
{
  public:
    static void AttachTransitionCell(TESObjectREFR&);
};
namespace BSPrecomputedVisibility
{
namespace DoorStateData
{
void SetDoorIDOpen(unsigned, bool);
}
}
namespace AnimationUtils
{
bool CullBoneHelper(TESObjectREFR&, const BSFixedString&, bool, BSFixedString&);
}

struct ReadGuard
{
    BSReadWriteLock* lock;
    explicit ReadGuard(BSReadWriteLock& rw) : lock(&rw) { lock->LockForRead(); }
    ~ReadGuard()
    {
        if (lock)
            lock->UnlockRead();
    }
};
class BaseExtraList
{
  public:
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
    bool HasExtra(unsigned char) const;
    BSExtraData* GetExtraData(unsigned char) const;
};
struct CulledBone
{
    BSFixedString boneName, parentBoneName;
};
class ExtraCulledBones : public BSExtraData
{
  public:
    BSTArray<CulledBone, BSTArrayHeapAllocator> bones;
    bool empty() const { return bones.size == 0; }
    CulledBone* begin() { return empty() ? 0 : static_cast<CulledBone*>(bones.data); }
    CulledBone* end() { return empty() ? 0 : static_cast<CulledBone*>(bones.data) + bones.size; }
};
class ExtraDataList : public BSIntrusiveRefCounted
{
  public:
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
    void FinishLoadGame(BGSLoadFormBuffer*);
    void SetLastFinishedSequence(const char*);
    void RemoveSavedAnimation();
    void RemoveSavedHavokData();
    bool HasExtra(unsigned char type)
    {
        ReadGuard guard(ExtraRWLock);
        return ExtraData.HasExtra(type);
    }
    BSExtraData* GetExtraData(unsigned char type)
    {
        ReadGuard guard(ExtraRWLock);
        return ExtraData.GetExtraData(type);
    }
};
class TES;
enum IO_TASK_PRIORITY : int;
class ModelLoader
{
  public:
    void QueueReference(TESObjectREFR*, IO_TASK_PRIORITY, bool);
};
struct GameSettingsFlags
{
    char settings[0x360];
    unsigned uiFlags;
    bool StoreAttachPos() const { return ((uiFlags >> 1) & 1) != 0; }
};
extern GameSettingsFlags* DAT_145a73360;
extern NavMeshObstacleManager* DAT_1458d0af8;
extern ModelLoader* DAT_1458cee90;
extern TES* DAT_145aa4288;
extern BSFixedString DAT_1458d3500, DAT_1458d3508;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
extern ObjectRefHandle DAT_1438cce04;

// The handle calls take the address of the caller's copy. CreateHandle receives its result slot first.
extern void FUN_14008f490(ExtraDataList*, const ObjectRefHandle&);
extern ObjectRefHandle* FUN_14000a8a0(ObjectRefHandle*, TESObjectREFR*);
extern void FUN_1403e1fc0(TESObjectCELL*, const ObjectRefHandle&);
// GetAttachRef writes a single owning pointer. Its release uses the handle reference count.
struct AttachParent
{
    TESObjectREFR* m_pObject;
    AttachParent() : m_pObject(0) {}
    ~AttachParent()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};
struct CheckAttachGraph
{
    bool& animGraphInAttachHier;
};
struct UpdateAttachedChild
{
    TESObjectREFR* parent;
    NiUpdateData& update;
};
// Each visitor is passed by reference after the root. The first captures a flag and the second captures two
// pointers.
namespace BSVisit
{
enum BSVisitControl : int;
}
extern BSVisit::BSVisitControl FUN_140422fc0(TESObjectREFR*, const CheckAttachGraph&);
extern BSVisit::BSVisitControl FUN_140422ed0(TESObjectREFR*, const UpdateAttachedChild&);

// These virtual calls follow the shared form slots.
struct ReferenceMethods
{
    void* formAndReferenceMethods[136];
    void (*Set3D)(TESObjectREFR*, NiAVObject*, bool);
    void* sceneMethods[3];
    NiAVObject* (*Get3D)(const TESObjectREFR*);
    void* animationMethods[17];
    bool (*CanRevertAnimation)(TESObjectREFR*);
};
static inline const ReferenceMethods& Methods(TESObjectREFR* ref)
{
    return **reinterpret_cast<const ReferenceMethods* const*>(ref);
}
static inline TESObjectREFR* AsActor(TESObjectREFR* ref)
{
    return ref->cFormType == 0x41 ? ref : 0;
}
static inline bool TestFlag(const TESForm* form, unsigned bit)
{
    return ((form->iFormFlags >> bit) & 1) != 0;
}

// The form and animation calls receive their base subobject as the first argument.
extern bool FUN_140153cc0(TESForm const* self); // TESForm::IsCreated
extern bool FUN_1403f6b30(TESObjectREFR* self); // TESObjectREFR::GetOriginalOpenByDefaultState
extern void FUN_1403f9230(TESObjectREFR* self, OBJECT_ACTION type); // TESObjectREFR::ClearAction
extern class NiAVObject* FUN_140405e50(TESObjectREFR const* self);  // TESObjectREFR::Get3D
extern bool FUN_1403f2c70(TESObjectREFR* self, class NiControllerManager* apManager, char const* apSequence,
                          float afPosition);                             // TESObjectREFR::SetSequencePosition
extern void FUN_1403f91b0(TESObjectREFR* self, OBJECT_ACTION type);      // TESObjectREFR::SetAction
extern class DoorTeleportData* FUN_14047fc20(TESObjectREFR const* self); // TESObjectREFR::GetTeleport
extern BGSOpenCloseForm::OPEN_STATE FUN_1401439b0(
    class TESObjectREFR const* apRef); // BGSOpenCloseForm::GetOpenState
// The second argument addresses the owning reference slot.
extern void FUN_14008c480(ExtraDataList const* self, AttachParent& arspOutRef); // ExtraDataList::GetAttachRef
extern BSSimpleList<ObjectRefHandle>* FUN_14008c660(
    ExtraDataList const* self); // ExtraDataList::GetAttachRefChildren
extern void FUN_141ba3be0(NiAVObject* self, class NiUpdateData& arData); // NiAVObject::Update
extern IO_TASK_PRIORITY FUN_1400f8b00(TES* self, class TESObjectCELL const* apCell,
                                      class NiPoint3* apPos); // TES::GetCellPriority
extern bool FUN_14081cdb0(
    IAnimationGraphManagerHolder const* self); // IAnimationGraphManagerHolder::HasAnimationGraphManager
extern void FUN_140152980(TESForm* self, int aiChangeFlags); // TESForm::ForceChange
extern bool FUN_14081d2f0(
    IAnimationGraphManagerHolder* self,
    bool abPerformModifyInitialAnimationStateC); // IAnimationGraphManagerHolder::RevertAnimationGraphManager
extern bool FUN_14047c9a0(TESObjectREFR const* self); // TESObjectREFR::IsFurniture
extern bool FUN_14047c780(TESObjectREFR* self);       // TESObjectREFR::AllMarkerUsersInteracting

static inline TESBoundObject* GetObjectReference(const TESObjectREFR* ref)
{
    return ref->data.pObjectReference;
}
static inline TESFurniture* GetFurniture(const TESObjectREFR* ref)
{
    return FUN_14047c9a0(ref) ? static_cast<TESFurniture*>(GetObjectReference(ref)) : 0;
}
// The receiver is explicit because the shared reference class inherits only the base declaration.
// src: PC_PDB_2019 0x1403ef9b0
void FinishLoadGame(TESObjectREFR* self, BGSLoadFormBuffer* apLoadGameBuffer)
{
    self->TESForm::FinishLoadGame(apLoadGameBuffer);
    if (apLoadGameBuffer->iChangeFlags & (AsActor(self) ? 0xa6061b40 : 0xa6021f40))
        self->spExtraList.pPtr->FinishLoadGame(apLoadGameBuffer);

    if (!AsActor(self))
    {
        bool openStateChanged = apLoadGameBuffer->HasChange(23);
        if ((FUN_140153cc0(self) || openStateChanged) && !BGSOpenCloseForm::IsAnimating(*self))
        {
            bool close = FUN_1403f6b30(self);
            if (!openStateChanged)
                close = !close;
            if (close)
            {
                FUN_1403f9230(self, OpenAction);
                self->spExtraList.pPtr->SetLastFinishedSequence(DAT_1458d3508.QString());
                if (NiControllerManager* manager =
                        NiControllerManager::GetNiControllerManager(FUN_140405e50(self)))
                    FUN_1403f2c70(self, manager, DAT_1458d3500.QString(), -FLT_MAX);
                BGSOpenCloseForm::SnapHavokTo3D(self);
                if (self->data.pObjectReference && self->data.pObjectReference->cFormType == 0x20)
                {
                    DAT_1458d0af8->OnDoorClose(self);
                    BSPrecomputedVisibility::DoorStateData::SetDoorIDOpen(self->GetFormID(), false);
                }
            }
            else
            {
                FUN_1403f91b0(self, OpenAction);
                self->spExtraList.pPtr->SetLastFinishedSequence(DAT_1458d3500.QString());
                if (NiControllerManager* manager =
                        NiControllerManager::GetNiControllerManager(FUN_140405e50(self)))
                    FUN_1403f2c70(self, manager, DAT_1458d3508.QString(), -FLT_MAX);
                BGSOpenCloseForm::SnapHavokTo3D(self);
                if (self->data.pObjectReference && self->data.pObjectReference->cFormType == 0x20)
                {
                    DAT_1458d0af8->OnDoorOpen(self);
                    BSPrecomputedVisibility::DoorStateData::SetDoorIDOpen(self->GetFormID(), true);
                }
            }
            FUN_14008f490(self->spExtraList.pPtr, ObjectRefHandle(DAT_1438cce04));
        }

        if (DoorTeleportData* teleport = FUN_14047fc20(self))
        {
            if (!teleport->pTeleportData)
            {
                BGSOpenCloseForm::SetOpenState(self, false, true);
                self->spExtraList.pPtr->SetLastFinishedSequence(0);
                self->spExtraList.pPtr->RemoveSavedAnimation();
                self->spExtraList.pPtr->RemoveSavedHavokData();
            }
            else if (Methods(self).Get3D(self) && FUN_1401439b0(self) != 3)
            {
                TESObjectDOOR::AttachTransitionCell(*self);
            }
        }

        AttachParent spattachParent;
        FUN_14008c480(self->spExtraList.pPtr, spattachParent);
        BSSimpleList<ObjectRefHandle>* children = FUN_14008c660(self->spExtraList.pPtr);
        NiAVObject* root = Methods(self).Get3D(self);
        if (root && !spattachParent.m_pObject && children)
        {
            bool animGraphInAttachHier = false;
            CheckAttachGraph check = {animGraphInAttachHier};
            FUN_140422fc0(self, check);
            if (animGraphInAttachHier)
            {
                NiUpdateData parentUpdateData;
                FUN_141ba3be0(root, parentUpdateData);
                NiUpdateData childUpdateData(1);
                UpdateAttachedChild update = {self, childUpdateData};
                FUN_140422ed0(self, update);
            }
        }
    }

    if (self->pParentCell && apLoadGameBuffer->HasChange(26))
    {
        ObjectRefHandle handle;
        if ((self->m_uiRefCount & 0x3ff) == 0)
            handle = DAT_1438cce04;
        else
            FUN_14000a8a0(&handle, self);
        FUN_1403e1fc0(self->pParentCell, handle);
    }

    if (!DAT_145a73360->StoreAttachPos())
    {
        if (TestFlag(self, 11) || TestFlag(self, 5))
            Methods(self).Set3D(self, 0, true);
        else if (!Methods(self).Get3D(self) && self->pParentCell && self->pParentCell->cCellState == 8)
        {
            ModelLoader* loader = DAT_1458cee90;
            loader->QueueReference(self, FUN_1400f8b00(DAT_145aa4288, self->pParentCell, 0), true);
        }
    }
    if (DAT_145a73360->StoreAttachPos() && FUN_14081cdb0(self) && !apLoadGameBuffer->HasChange(28))
    {
        FUN_140152980(self, 0x10000000);
        if (Methods(self).CanRevertAnimation(self))
            FUN_14081d2f0(self, true);
    }

    if (self->spExtraList.pPtr->HasExtra(0xc1))
    {
        if (ExtraCulledBones* bones =
                static_cast<ExtraCulledBones*>(self->spExtraList.pPtr->GetExtraData(0xc1)))
        {
            for (auto& bone : *bones)
            {
                BSFixedString parentBone;
                AnimationUtils::CullBoneHelper(*self, bone.boneName, true, parentBone);
                bone.parentBoneName = parentBone;
            }
        }
    }

    TESFurniture* furniture = GetFurniture(self);
    if (furniture && (furniture->flags & 1) && FUN_14047c780(self))
        furniture->HandleMultiActorFurnitureFullOnLoad(*self);
    if ((apLoadGameBuffer->iChangeFlags & 0x08000020) && self->pInventoryList)
        self->pInventoryList->FinishLoadGame(apLoadGameBuffer);
}
