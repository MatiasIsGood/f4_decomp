// src/f4staging/f4blk_140330000_9_f4_mbsintrusiverefcounted-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include <new>

// @f4 0x140339850
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140339850 {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;
class PlayerCharacter;
enum DIALOGUE_TYPE : int;
enum DIALOGUE_SUBTYPE : int;
enum PACKAGE_OBJECT_TYPE { kNoObjectType = 0 };
enum ContainerMenuMode : int;
enum ITEM_REMOVE_REASON : int;

class TESFullName : public BaseFormComponent {
public:
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;
};

class TESBoundObject : public TESForm {
public:
    unsigned char boundComponents[0x48];
};

class TESKey : public TESBoundObject, public TESFullName {};

class BGSOpenCloseForm {
public:
    enum OPEN_STATE { kOpen = 1 };
    virtual ~BGSOpenCloseForm();
    virtual void HandleOpenStart(TESObjectREFR*, TESObjectREFR*, bool);
    virtual void HandleCloseStart(TESObjectREFR*, TESObjectREFR*, bool);
    virtual void HandleOpenFinish(TESObjectREFR*, TESObjectREFR*);
};

struct REFR_LOCK {
    unsigned char cBaseLevel;
    TESKey* pKey;
    char cFlags;
};

class ExtraLock : public BSExtraData {
public:
    REFR_LOCK* pLock;
};

class BSTSmallArrayHeapAllocatorCore {
public:
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
    union {
        void* heap;
        unsigned local[2];
    } Buffer;
    BSTSmallArrayHeapAllocatorCore() {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }
    void* GetBuffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }
};

extern void FUN_141b11be0(BSTSmallArrayHeapAllocatorCore* self);
extern const void* DAT_142c52e70[];

// The allocator is passed through its functor and no vtable reset follows the append.
struct SmallFunctor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};
// The append receives the two fields of the functor by address.
extern unsigned FUN_141b10d80(BSTArrayBase* self, const SmallFunctor& functor, unsigned allocSize, unsigned elemSize);

// The four stack indices use the inline storage starting at the core's Buffer.
struct ItemStackAllocator : BSTSmallArrayHeapAllocatorCore {
    unsigned extendedBuffer[2];
};

static_assert(sizeof(ItemStackAllocator) == sizeof(BSTSmallArrayHeapAllocator<16>), "stack allocator size");

struct ItemStacks : ItemStackAllocator, BSTArrayBase {
    ~ItemStacks() {
        if (GetBuffer()) {
            FUN_141b11be0(this);
            size = 0;
        }
    }
    void Push(unsigned value) {
        SmallFunctor functor = { DAT_142c52e70, this };
        unsigned index = FUN_141b10d80(this, functor, uiAllocSize, sizeof(unsigned));
        if (index != 0xffffffff)
            new (&static_cast<unsigned*>(GetBuffer())[index]) unsigned(value);
    }
};

struct RemoveItemData {
    ItemStacks StackDataA;
    TESBoundObject* pObject;
    int iNumber;
    ITEM_REMOVE_REASON eReason;
    TESObjectREFR* pOtherContainer;
    const NiPoint3* pDropLoc;
    const NiPoint3* pRotate;
    RemoveItemData(TESBoundObject* item, int count, ITEM_REMOVE_REASON reason, TESObjectREFR* other)
        : pObject(item), iNumber(count), eReason(reason), pOtherContainer(other), pDropLoc(0), pRotate(0) {}
};

// The virtual call at slot 109 writes a handle through its second argument.
struct ReferenceMethods {
    void* precedingSlots[109];
    ReferenceHandle* (*RemoveItem)(TESObjectREFR*, ReferenceHandle*, RemoveItemData*);
};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    BGSObjectInstance(TESForm* form, TBO_InstanceData* instanceData);
    ~BGSObjectInstance() {
        TBO_InstanceData* data = spInstanceData;
        if (data && !data->DecRef())
            delete data;
    }
};

// The intervening form components put the open and close interface at offset 0xf0.
class ContainerComponents : public TESBoundObject {
    unsigned char components[0x88];
};

class TESObjectCONT : public ContainerComponents, public BGSOpenCloseForm {
public:
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef,
                          TESBoundObject* apObjecttoGet, int aicount);
};

extern TESObjectREFR* DAT_1459d6fd0;
extern PlayerCharacter* DAT_145aa4388;
extern const char* DAT_14372e810;

extern bool FUN_14047f770(TESObjectREFR const* self, Actor const* apTestOwner, bool abUseFaction, bool abRequiresOwner);
extern bool FUN_140e3a4d0(AIProcess* self, Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype,
                          TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack);
extern REFR_LOCK* FUN_14047fee0(TESObjectREFR const* self);
extern ExtraLock* FUN_140480060(TESObjectREFR* self);
extern bool FUN_140d90410(Actor const* self, TESBoundObject* apObj, PACKAGE_OBJECT_TYPE aeFormID, int ainumber,
                          unsigned int aId, PACKAGE_OBJECT_TYPE& aeMatchId);
extern void FUN_1400b7e10(REFR_LOCK* self, bool abLocked);
extern void FUN_1403edba0(TESObjectREFR* self);
extern int FUN_1400431d0(char* apDest, unsigned __int64 auiSize, char const* apFormat, ...);
extern void FUN_140ae1e90(char const* apcMessageA, char const* apcSoundA, bool abThrottle, bool abWarning);
extern bool FUN_14040c750(TESObjectREFR* self, TESObjectREFR* apActionRef, TESBoundObject* apObjecttoGet, int aiCount,
                          bool abDefaultProcessingOnly, bool abFromScript, bool abLooping);
extern bool FUN_140ead610(PlayerCharacter* self, TESObjectREFR* apLockedRef, bool abAutoAttempt);
extern BGSOpenCloseForm::OPEN_STATE FUN_1401439b0(TESObjectREFR const* apRef);
extern void FUN_141264f40(TESObjectREFR& arContainer, ContainerMenuMode aeMode, bool aContainerAnimatingOpen);
extern void FUN_140142c10(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
extern bool FUN_140143720(TESObjectREFR* apRef, bool abOpen, bool abSnap);
// GetHandle writes through a result pointer after the receiver.
extern ReferenceHandle& FUN_140411410(TESObjectREFR* self, ReferenceHandle* result);
// The setter receives the address returned by GetHandle.
extern void FUN_14008f490(ExtraDataList* self, const ReferenceHandle& ahRef);
extern bool FUN_14008b100(ExtraDataList const* self);
extern void FUN_140d828f0(Actor* self, TESObjectREFR* apRef, BGSObjectInstance* apObj, int ainumb,
                          int aiTotal, TESForm* apowner, bool abAllowWarning);

// src: PC_PDB_2019 0x140339850
bool TESObjectCONT::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef,
                             TESBoundObject* apObjecttoGet, int aicount) {
    Actor* actor = apActionRef
        ? (apActionRef->cFormType == 0x41 ? static_cast<Actor*>(apActionRef) : 0)
        : 0;
    PACKAGE_OBJECT_TYPE eUseItem = kNoObjectType;
    if (actor) {
        bool owner = false;
        if (apActionRef != DAT_1459d6fd0) {
            owner = FUN_14047f770(apItemActivated, actor, true, false);
        } else {
            FUN_140e3a4d0(actor->pCurrentProcess, actor, DIALOGUE_TYPE(7), DIALOGUE_SUBTYPE(0x77),
                          apItemActivated, 0, false, false, false, false);
        }

        REFR_LOCK* lock = FUN_14047fee0(apItemActivated);
        ExtraLock* extraLock = FUN_140480060(apItemActivated);
        if (lock && (lock->cFlags & 1) && !owner) {
            if (lock->pKey && FUN_140d90410(actor, lock->pKey, kNoObjectType, 1, 0, eUseItem)) {
                if (actor == DAT_1459d6fd0) {
                    if (extraLock) {
                        FUN_1400b7e10(extraLock->pLock, false);
                        FUN_1403edba0(apItemActivated);
                    }
                    const char* fmt = DAT_14372e810;
                    char pkeymessage[0xff];
                    FUN_1400431d0(pkeymessage, sizeof(pkeymessage), fmt, lock->pKey->GetFullName());
                    FUN_140ae1e90(pkeymessage, "UILockpickingUnlock", true, true);
                    FUN_14040c750(apItemActivated, actor, 0, 1, false, false, false);
                    return true;
                }
            } else if (actor == DAT_1459d6fd0) {
                if (!FUN_140ead610(DAT_145aa4388, apItemActivated, false))
                    return false;
            } else if (extraLock) {
                FUN_1400b7e10(extraLock->pLock, false);
                FUN_1403edba0(apItemActivated);
            }
        }

        if (actor == DAT_1459d6fd0) {
            bool opened = FUN_1401439b0(apItemActivated) == BGSOpenCloseForm::kOpen;
            FUN_141264f40(*apItemActivated, ContainerMenuMode(0), !opened);
            if (opened)
                HandleOpenFinish(apItemActivated, actor);
            else
                FUN_140142c10(apItemActivated, actor);
            return true;
        }

        FUN_140143720(apItemActivated, true, false);
        ExtraDataList* extra = apItemActivated->spExtraList.pPtr;
        ReferenceHandle handle;
        const ReferenceHandle& active = FUN_140411410(apItemActivated, &handle);
        FUN_14008f490(extra, active);

        if (apObjecttoGet) {
            RemoveItemData data(apObjecttoGet, aicount, ITEM_REMOVE_REASON(4), actor);
            data.StackDataA.Push(0);
            ReferenceHandle dropped;
            const ReferenceMethods* methods = *reinterpret_cast<const ReferenceMethods* const*>(apItemActivated);
            methods->RemoveItem(apItemActivated, &dropped, &data);
        }

        BGSObjectInstance objInstance(apObjecttoGet, 0);
        if (!FUN_14047f770(apItemActivated, actor, true, false) &&
            !FUN_14008b100(apItemActivated->spExtraList.pPtr)) {
            FUN_140d828f0(actor, apItemActivated, &objInstance, aicount, 1, 0, true);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140339850
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
