#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// The mutable handle lookup clears a stale handle as well as the output pointer.
// @f4-second-body 0x14000ab60
bool FUN_14000ab60(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned bits = aHandle.iBits;
    if (bits) {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(entry.spPointer));
        if (!(entry.iHandleEntryBits & 0x4000000) ||
            (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut->m_uiRefCount >> 11) != index) {
            aHandle.iBits = 0;
            spSmartPointerOut = static_cast<TESObjectREFR*>(nullptr);
        }
    } else {
        spSmartPointerOut = static_cast<TESObjectREFR*>(nullptr);
    }
    return spSmartPointerOut != nullptr;
}

class TESBoundObject : public TESForm {};
class TESObjectLIGH : public TESBoundObject {
public:
    char components[0x128];
    struct { int time; } data;
};
class TESObjectWEAP : public TESBoundObject {
public:
    char components[0x178];
    struct { char instanceData[311]; signed char eType; } WeaponData;
};
class PlayerCharacter : public Actor {
public:
    ExtraDataList *GetExtraList() { return spExtraList.pPtr; }
};
class BGSEquipIndex { public: unsigned uiIndex; };
class NiLight : public NiRefObject {};
class BSLight : public NiRefObject {};
struct REFR_LIGHT {
    NiPointer<NiLight> spLight;
    NiPointer<BSLight> spBSLight;
    float fWantDimmer;
};
class NiObjectNET : public NiRefObject {
public:
    void FUN_141b97820(BSFixedString &&);
};
class NiAVObject : public NiObjectNET {};
// Clone assignment calls the out-of-line specialization.
template<> NiPointer<NiAVObject>& NiPointer<NiAVObject>::operator=(NiAVObject*);
struct BGSObjectInstance {
    TESForm *pObject;
    // Only the identity of the instance is compared.
    TBO_InstanceData *spInstanceData;
};
struct BIPOBJECT {
    BGSObjectInstance Parent;
    void *pModExtra, *pArmorAddon;
    class TESModel *pPart;
    void *pSkinTexture;
    NiPointer<NiAVObject> spPartClone;
    char graphAndEffects[0x20];
};
class BipedAnim : public BSIntrusiveRefCounted {
public:
    class NiNode *pRoot;
    BIPOBJECT object[44], bufferedObjects[44];
    ObjectRefHandle hActorRef;
    ~BipedAnim();
    void SetBipedTorch(TESObjectLIGH *, BGSEquipIndex);
    void AttachBipedTorch(TESObjectLIGH *, BGSEquipIndex);
};
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPtr;
// The local biped owns one reference across both attachment paths.
struct BipedPointer : BipedPtr {
    explicit BipedPointer(BipedAnim *p) {
        pPtr = p;
        if (p) _InterlockedIncrement(reinterpret_cast<long *>(&p->uiRefCount));
    }
    ~BipedPointer() {
        BipedAnim *p = pPtr;
        if (p && !p->DecRef()) {
            p->~BipedAnim();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }
};
// The primary virtual calls use slots 139 and 162, beyond the listed form methods.
struct ActorMethods {
    void *formAndReference[139];
    NiAVObject *(*Get3D)(PlayerCharacter *, bool);
    void *actorMethods[22];
    BipedPtr &(*GetBiped)(Actor *);
};
static inline ActorMethods *Methods(Actor *actor) {
    return *reinterpret_cast<ActorMethods **>(actor);
}
class ShadowSceneNode;
class BSCullingProcess;
class ProcessLists;
// Slot and process enums use signed integer results. The invalid slot is -1.
extern int FUN_1403f5f00(TESObjectREFR *self);
extern bool FUN_140ea0ca0(PlayerCharacter *self, const BipedPtr &aspBiped);
// The attachment slot is passed as the same signed index that was tested against -1.
extern class NiAVObject * FUN_1401c1e60(class TESModel * apModel, int aeAttachmentType, class TESObjectREFR * apRequester, BipedPtr &apBiped, class NiAVObject * apObj3D);
extern void FUN_1428101e0(ShadowSceneNode *self, class BSCullingProcess * apCullingProcess);
extern bool FUN_14008ae40(ExtraDataList const *self, struct REFR_LIGHT & aLightOut);
extern class BSLight * FUN_142811700(ShadowSceneNode *self, class NiLight * apLight);
extern void FUN_140eb1280(PlayerCharacter *self, class BSLight * apLight, bool abFirstPerson);
extern void FUN_140eb0f60(PlayerCharacter *self);
extern void FUN_1403ff2b0(TESObjectREFR const *self, float afTime);
// The process level is tested as a 32-bit result.
extern int FUN_140db8920(Actor const *self);
// The default action is passed as a 32-bit enum value.
extern bool FUN_140e352d0(AIProcess *self, class Actor & arActor, int aeDefaultAction, class TESBoundObject * apObject, class TESObjectREFR * apRef);
extern int FUN_1400431d0(char * apDest, unsigned __int64 auiSize, char const * apFormat, ...);
// The handle copy is passed by address in a parameter home.
extern void FUN_140f0de40(ProcessLists *, const ObjectRefHandle &);
extern const char DAT_142c5dbb8[];  // Torch name format
extern int DAT_1436e5538[];
extern ProcessLists *DAT_1458cee98;
extern TESObjectREFR *DAT_1459d6fd0;
extern PlayerCharacter *DAT_145aa4388;
extern ShadowSceneNode *DAT_146721b70;
struct GameState {
    char state[0x360];
    unsigned flags;
    bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
extern GameState *DAT_145a73360;
// src: PC_PDB_2019 0x1401c0e60
void BipedAnim::AttachBipedTorch(TESObjectLIGH *apTorch, BGSEquipIndex aEquipIndex) {
    if (!apTorch || apTorch->cFormType != 34)
        return;
    NiPointer<TESObjectREFR> spactorRef;
    FUN_14000ab60(hActorRef, spactorRef);
    BipedPointer spthis(this);
    if (!spactorRef)
        return;

    int slot;
    if (apTorch->cFormType != 43)
        slot = aEquipIndex.uiIndex > 0 ? FUN_1403f5f00(spactorRef) : 32;
    else
        slot = aEquipIndex.uiIndex > 0 ? FUN_1403f5f00(spactorRef) :
            DAT_1436e5538[static_cast<TESObjectWEAP *>(static_cast<TESForm *>(apTorch))->WeaponData.eType];
    if (slot == -1)
        return;
    if (object[slot].pPart && bufferedObjects[slot].spPartClone &&
        object[slot].pPart == bufferedObjects[slot].pPart &&
        bufferedObjects[slot].Parent.pObject == object[slot].Parent.pObject &&
        bufferedObjects[slot].Parent.spInstanceData == object[slot].Parent.spInstanceData)
        return;
    SetBipedTorch(apTorch, aEquipIndex);
    if (!object[slot].pPart)
        return;

    ObjectRefHandle handle = hActorRef;
    FUN_140f0de40(DAT_1458cee98, handle);
    if (spactorRef == DAT_1459d6fd0) {
        PlayerCharacter *player = DAT_145aa4388;
        object[slot].spPartClone = FUN_1401c1e60(object[slot].pPart, slot, spactorRef, spthis,
            Methods(player)->Get3D(player, FUN_140ea0ca0(player, spthis)));
        FUN_1428101e0(DAT_146721b70, 0);
        REFR_LIGHT lightData;
        PlayerCharacter *playerRef = DAT_145aa4388;
        BSLight *light = 0;
        if (FUN_14008ae40(playerRef->GetExtraList(), lightData))
            light = FUN_142811700(DAT_146721b70, lightData.spLight);
        player = DAT_145aa4388;
        FUN_140eb1280(player, light, FUN_140ea0ca0(player, spthis));
        FUN_140eb0f60(DAT_145aa4388);
        FUN_1403ff2b0(DAT_145aa4388, static_cast<float>(apTorch->data.time));
    } else {
        object[slot].spPartClone = FUN_1401c1e60(object[slot].pPart, slot, spactorRef, spthis, 0);
    }

    TESObjectREFR *reference = spactorRef;
    Actor *actor = reference->cFormType == 65 ? static_cast<Actor *>(reference) : nullptr;
    if (actor && static_cast<WEAPON_STATE>(actor->nWeaponState) < 3) {
        AIProcess *process = actor->pCurrentProcess;
        if (process && FUN_140db8920(actor) == 0 && Methods(actor)->GetBiped(actor).pPtr == this &&
            (!DAT_145a73360 || !DAT_145a73360->HasFlag(1)))
            FUN_140e352d0(process, *actor, 43, apTorch, 0);
    }

    if (object[slot].Parent.pObject && object[slot].spPartClone) {
        char torchName[1024];
        // Q14: Capture the numeric ID before the virtual editor name lookup.
        struct FormID { unsigned value; };
        const FormID formID = { object[slot].Parent.pObject->GetFormID() };
        FUN_1400431d0(torchName, sizeof(torchName), DAT_142c5dbb8,
                      object[slot].Parent.pObject->GetFormEditorID(), formID.value);
        NiAVObject *partClone = object[slot].spPartClone;
        partClone->FUN_141b97820(BSFixedString(torchName));
    }
}
