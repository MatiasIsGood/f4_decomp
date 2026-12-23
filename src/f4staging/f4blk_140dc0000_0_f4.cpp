// src/f4staging/f4blk_140dc0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x140dc0050
namespace f4m_140dc0050 {
// Actor::PrecacheData (0x140dc0050): touches the actor's cached data (equipped items, actor values, aim graph
// variables, fight reactions, armor rating) so it is ready, and caches the face skinned node.

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class NiRTTI;
class NiObject
{
public:
    static NiObject* DynamicCast(const NiRTTI* apRTTI, const NiObject* apObject);
};
class NiAVObject : public NiObject
{
};
class BSFaceGenNiNode : public NiAVObject
{
};
extern NiRTTI DAT_145a01260;   // BSFaceGenNiNode::ms_RTTI

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryNoPrefix, bool abCheckGeometry);
};
extern BSFixedString DAT_1458d4f70;   // the face skin node name

// src: PC_PDB_2019 (ActorValueInfo)
class ActorValueInfo
{
public:
    bool GetIsHidden() const { return ((uiFlags >> 1) & 1) != 0; }

    char unk000[0x16c];
    unsigned int uiFlags;   // 16c
    unsigned int eType;     // 170
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

// src: PC_PDB_2019 (TESDataHandler, reduced)
class TESDataHandler
{
public:
    char unk000[0x998];
    BSTArray<ActorValueInfo*> ActorValueInfoA;   // 998
};
extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::pinstanceS

namespace ActorValue
{
    enum AVType
    {
        kDerived = 5,
        kAll = 10
    };

    // The filter of ForEachActorValue: the values of a type that are not hidden.
    template <class F>
    struct FilteredVisitor
    {
        FilteredVisitor(F& arFunctor, AVType aeType) : rFunctor(arFunctor), eType(aeType) {}
        __forceinline BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
        {
            if ((eType == kAll || apInfo->eType == (unsigned int)eType) && !apInfo->GetIsHidden())
                return rFunctor(apInfo);
            return BSContainer::kContinue;
        }
        F& rFunctor;
        AVType eType;
    };

    template <class F>
    __forceinline void ForEachActorValue(F& arFunctor, AVType aeType)
    {
        FilteredVisitor<F> kVisitor(arFunctor, aeType);
        DAT_1458cf080->ActorValueInfoA.ForEach(kVisitor);
    }
}

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual bool GetGraphVariableCacheFloat(int aiIndex, float& arValue) const;   // 80
    virtual bool GetGraphVariableCacheBool(int aiIndex, bool& arValue) const;     // 88
};

enum FIGHT_REACTION
{
    FIGHT_REACTION_NEUTRAL = 0
};

class ActorKnowledge
{
public:

    char cPad00[0x18];
    unsigned int eFightReaction;   // 18

protected:
    friend class Actor;
    FIGHT_REACTION CalculateFightReaction();
};

class AIProcess
{
public:
    struct EquippedItemLambda;
    BSContainer::ForEachResult FUN_140dd6c90(unsigned char aucSlots, const EquippedItemLambda& arFunctor) const;   // ForEachEquippedItem<lambda>
    BSReadWriteLock* FUN_140e4ba40();                                               // the knowledge array lock
    BSTArray<BSTTuple<void*, ActorKnowledge*> >* FUN_140e4ba60();                   // QKnowledgeArray
    void SetFaceSkinnedNode(BSFaceGenNiNode* apNode);
    BSFaceGenNiNode* GetFaceSkinnedNode();
    int QProcessLevel() const { return cProcessLevel; }

    char cPad00[0x10];
    void* pHigh;                // 10
    char cPad18[0xdf - 0x18];
    unsigned char cProcessLevel;    // df
};

class TESRace
{
public:
    bool QFlag1() const { return ((uiFlags >> 1) & 1) != 0; }

    char cPad000[0x1a0];
    unsigned int uiFlags;   // 1a0
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual NiAVObject* Get3D() const;
};

class Actor : public TESObjectREFR
{
public:
    void PrecalculateCachedValues();
    float GetAimHeading() const;
    float GetAimLooking() const;
    float GetArmorRating() const;
    int GetProcessLevel() const { return currentProcess ? currentProcess->cProcessLevel : -1; }

protected:
    virtual void PrecacheData();

public:
    char cPad08[0x48 - 0x08];
    IAnimationGraphManagerHolder kGraphHolder;  // 48
    char cPad50[0x58 - 0x50];
    ActorValueOwner kActorValueOwner;           // 58
    char cPad60[0x300 - 0x60];
    AIProcess* currentProcess;                  // 300
    char cPad308[0x418 - 0x308];
    TESRace* pRace;                             // 418
};

struct AIProcess::EquippedItemLambda
{
    Actor*& rpActor;
};

extern const float DAT_1437925d8;   // DEG_TO_RAD

// Gets every actor value of the actor.
struct GetActorValueLambda140dc0050
{
    Actor* pActor;
    __forceinline BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        pActor->kActorValueOwner.GetActorValue(*apInfo);
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140dc0050
void Actor::PrecacheData()
{
    if (!currentProcess)
        return;

    PrecalculateCachedValues();
    {
        Actor* pActor = this;
        AIProcess::EquippedItemLambda kEquipped = { pActor };
        currentProcess->FUN_140dd6c90(0x2b, kEquipped);
    }

    if (GetProcessLevel() == 0)
    {
        float fHeading;
        float fLooking;
        GetActorValueLambda140dc0050 kGetValue = { this };
        ActorValue::ForEachActorValue(kGetValue, ActorValue::kAll);

        {
            bool bValue = false;
            kGraphHolder.GetGraphVariableCacheBool(0xc, bValue);
        }
        GetAimHeading();
        GetAimLooking();

        {
            fHeading = 0.0f;
            fLooking = 0.0f;
            bool bAiming = false;
            bool bLooking = true;
            kGraphHolder.GetGraphVariableCacheBool(0x1f, bAiming);
            kGraphHolder.GetGraphVariableCacheBool(0x20, bLooking);
            if (bAiming && bLooking && kGraphHolder.GetGraphVariableCacheFloat(0x1d, fHeading) && kGraphHolder.GetGraphVariableCacheFloat(0x1e, fLooking))
            {
                fHeading *= DAT_1437925d8;
                fLooking *= DAT_1437925d8;
            }
            else
            {
                fLooking = 0.0f;
                fHeading = 0.0f;
            }
        }

        AIProcess* pProcess = currentProcess;
        if (pProcess->pHigh)
        {
            BSAutoReadLock kLock(pProcess->FUN_140e4ba40());
            const BSTArray<BSTTuple<void*, ActorKnowledge*> >& kKnowledge = *pProcess->FUN_140e4ba60();
            for (BSTArray<BSTTuple<void*, ActorKnowledge*> >::const_iterator it = kKnowledge.begin(), itEnd = kKnowledge.end(); it != itEnd; ++it)
            {
                ActorKnowledge* pKnowledge = it->second;
                if (pKnowledge->eFightReaction == 4)
                    pKnowledge->CalculateFightReaction();
            }
        }
    }

    GetArmorRating();
    NiAVObject* p3D = TESObjectREFR::Get3D();
    if (pRace->QFlag1() && p3D && currentProcess && currentProcess->cProcessLevel <= 1)
    {
        const bool bTrue = true;
        NiAVObject* pFaceNode = BSUtilities::GetObjectByName(p3D, DAT_1458d4f70, bTrue, bTrue);
        currentProcess->SetFaceSkinnedNode(static_cast<BSFaceGenNiNode*>(NiObject::DynamicCast(&DAT_145a01260, pFaceNode)));
        currentProcess->GetFaceSkinnedNode();
    }
}
}   // namespace f4m_140dc0050

// @f4 0x140dc0530
namespace f4m_140dc0530 {
class TESForm {
public:
  virtual ~TESForm();
  char pad08[0x12];
  unsigned char cFormType;
};
class TESBoundObject : public TESForm {};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *apInstanceBuffer,
                          unsigned int *apuiInitFence);
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem,
                          bool abAlignmentRequired);
static inline MemoryManager *GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  return &DAT_1438cc980;
}

class ExtraRefractionProperty {
public:
  char pad00[0x18];
  float fRefraction;
};
class ExtraDataList;
extern void FUN_140080790(ExtraDataList *self);
extern TBO_InstanceData *FUN_14008a430(ExtraDataList const *self);
extern ExtraRefractionProperty *FUN_14008abc0(ExtraDataList *self);
class ExtraDataList {
public:
  ~ExtraDataList() { FUN_140080790(this); }
  static void operator delete(void *apMem) {
    FUN_141b0f2e0(GetMemoryManager(), apMem, false);
  }
  long refCount;
};

template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer(const BSTSmartPointer &o) : p(o.p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  static void Release(T *ap) {
    if (ap && _InterlockedDecrement(&ap->refCount) == 0)
      delete ap;
  }
  ~BSTSmartPointer() { Release(p); }
  T *operator->() const { return p; }
  T *get() const { return p; }
  operator bool() const { return p != 0; }
  T *p;
};

class NiNode;
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual void v2();
  virtual void v3();
  virtual NiNode *IsNode();
  long refCount;
  char pad10[0xf8];
  unsigned __int64 uFlags;
};
template <class T> class NiPointer {
public:
  NiPointer(T *ap) : p(ap) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  static void Release(T *ap) {
    if (ap && _InterlockedDecrement(&ap->refCount) == 0)
      ap->DeleteThis();
  }
  ~NiPointer() { Release(p); }
  operator bool() const { return p != 0; }
  T *operator->() const { return p; }
  T *p;
};

class BGSObjectInstance {
public:
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
  BGSObjectInstance(const BGSObjectInstance &arOther);
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData> spInstanceData;
};
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  BSTSmartPointer<TBO_InstanceData> spInstanceData;
};
class BGSEquipIndex {
public:
  unsigned int uiIndex;
};
enum BIPED_OBJECT {};
enum ENUM_FORM_ID {};

class BGSBipedObjectForm {
public:
  virtual void b0();
  virtual void b1();
  virtual void b2();
  virtual void b3();
  virtual void b4();
  virtual void b5();
  virtual void b6();
  virtual bool FillsBipedSlot(int aiSlot) const;
};
class TESObjectARMOBase : public TESBoundObject {
public:
  char pad20[0x1c0];
};
class TESObjectARMO : public TESObjectARMOBase, public BGSBipedObjectForm {};
class TESObjectLIGH;
class TESAmmo;
class TESModel;
class TESNPC;
class TESWeaponForm : public TESBoundObject {
public:
  char pad20[0x2af];
  unsigned char cWeaponType;
  virtual void w0();
};

struct BIPOBJECT {
  TESForm *pItem;
  char pad08[0x18];
  TESModel *pPart;
  char pad28[0x30];
};
class BipedAnim {
public:
  char pad00[0x10];
  BIPOBJECT Object[32];
};

template <int A, int B> class BSUntypedPointerHandle;
template <class T, class H> class BSPointerHandle {
public:
  BSPointerHandle(const BSPointerHandle &o) : uiHandle(o.uiHandle) {}
  unsigned int uiHandle;
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;

namespace InventoryInterface {
class Handle;
}
extern void FUN_1401a3530(InventoryInterface::Handle *self);
namespace InventoryInterface {
class Handle {
public:
  Handle(ObjectRefHandle aOwner, TESBoundObject *apObject);
  ~Handle() { FUN_1401a3530(this); }
  unsigned int uiID;
};
} // namespace InventoryInterface

class AIProcess;
class Actor;
class ActorEquipManager;
class BGSEquipSlot;
class BGSInventoryInterface;
class BGSInventoryItem;
class BGSInventoryList;
class BSFixedString;
class ModelLoader;
class TaskQueueInterface;
struct INSTANCE_FILTER;

extern TESForm *FUN_140e3b150(AIProcess const *self);
extern NiAVObject *FUN_141c93980(NiAVObject *apScene,
                                 BSFixedString const &aName,
                                 bool bTestScenegraph, bool abDefer);
extern void FUN_140e3b170(AIProcess *self, TESForm *apTarget, Actor *apActor);
extern void FUN_140d58bb0(TaskQueueInterface *self, NiNode *apNode);
extern void FUN_140e2a670(AIProcess *self, Actor &arActor);
extern BGSBipedObjectForm const *FUN_140138af0(TESForm const *apForm);
extern TESObjectARMO *FUN_1405b4f50(TESNPC const *self);
extern BGSInventoryItem const *FUN_1401a3650(BGSInventoryInterface const *self,
                                             unsigned int const &arHandleID);
extern bool FUN_1401a7c00(BGSInventoryItem const *self, int aeFlag);
extern bool FUN_140e1cc90(ActorEquipManager const *self, TESForm *apForm,
                          TBO_InstanceData const *apData);
extern bool FUN_140e1c0b0(ActorEquipManager *self, Actor *apActor,
                          BGSObjectInstance const &arObject,
                          unsigned int auiNumber, BGSEquipSlot const *apSlot,
                          unsigned int auiStackID, bool abQueueEquip,
                          bool abForceEquip, bool abPlaySounds,
                          bool abApplyNow,
                          BGSEquipSlot const *apSlotBeingReplaced);
extern void FUN_1401be520(BipedAnim *self, TESModel *apModel,
                          bool abQueue3DTasks);
extern TESAmmo *FUN_140e70530(AIProcess const *self, BGSEquipIndex aEquipIndex);
extern BGSEquipSlot const *FUN_1403fe4f0(TESObjectREFR const *self,
                                         BGSEquipIndex aEquipIndex);
extern unsigned int FUN_1403fb480(TESObjectREFR const *self,
                                  TESBoundObject const *apObject);
extern void FUN_1403fbb00(TESObjectREFR *self, TESBoundObject *apObj,
                          BSTSmartPointer<ExtraDataList> aspExtra,
                          unsigned int auiCount, TESObjectREFR *apOldContainer,
                          INSTANCE_FILTER const *apInstanceFilter,
                          TESObjectREFR const *apOverrideRef);
extern bool FUN_1403fc990(TESObjectREFR *self);
extern void FUN_1401abcc0(BGSInventoryList *self, TESBoundObject *apObject,
                          unsigned int auiNumber, ExtraDataList const *apExtra,
                          BGSEquipIndex aEquipIndex, bool abForceEquip);
extern bool FUN_140dfdf90(Actor *self, BGSEquipIndex aEquipIndex);
extern bool FUN_1400e4680(ModelLoader const *self, TESObjectREFR const *apRef);
extern void FUN_140d5af30(TaskQueueInterface *self, Actor *apActor,
                          BGSObjectInstanceT<TESObjectWEAP> const &arWeapon,
                          BGSEquipIndex aEquipIndex);
extern bool FUN_140e74980(AIProcess const *self, int aeFlag);
extern TESObjectLIGH *FUN_140e001c0(Actor const *self,
                                    BGSEquipIndex aEquipIndex);
extern void FUN_140d5b220(TaskQueueInterface *self, Actor *apActor,
                          TESObjectLIGH *apTorch, BGSEquipIndex aEquipIndex);
extern void FUN_140409cf0(TESObjectREFR *self, TESObjectLIGH *apTorch,
                          BGSEquipIndex aEquipIndex);
extern void FUN_140d5b320(TaskQueueInterface *self, Actor *apActor,
                          TESAmmo *apAmmo, BGSEquipIndex aEquipIndex);
extern void FUN_140409f20(TESObjectREFR *self, TESAmmo *apAmmo,
                          BGSEquipIndex aEquipIndex);
extern void FUN_140e74920(AIProcess *self, int aeFlag);
extern bool FUN_1409cc980(Actor const &arActor);
extern void FUN_1409cbe90(Actor &arWearer, TESObjectARMO const &arArmor,
                          ExtraDataList const &arExtra);
extern NiAVObject *FUN_140405e50(TESObjectREFR const *self);
extern void FUN_140d70870(Actor *self, NiAVObject *apObject);
extern bool FUN_140e10e50(Actor *self);
extern void FUN_140dd6a30(TESForm *apObject, ExtraDataList *apExtra,
                          TBO_InstanceData *apData, bool &arbResult);
extern void FUN_140dd6960(TESForm *apObject, ExtraDataList *apExtra,
                          TBO_InstanceData *apData, bool &arbResult);

extern BSFixedString DAT_1458d54a0;
extern TaskQueueInterface *DAT_145ac64f0;
extern BGSInventoryInterface *DAT_1458d4980;
extern ActorEquipManager *DAT_1459d75c8;
extern Actor *DAT_1459d6fd0;
extern Actor *DAT_145aa4388;
extern BGSEquipIndex DAT_1458e2998;
extern ModelLoader *DAT_1458cee90;
extern bool DAT_1459d6ee1;
extern __declspec(thread) Actor *DAT_146a8c720;

class TESObjectWEAP : public TESForm {
public:
  virtual void w001();
  virtual void w002();
  virtual void w003();
  virtual void w004();
  virtual void w005();
  virtual void w006();
  virtual void w007();
  virtual void w008();
  virtual void w009();
  virtual void w010();
  virtual void w011();
  virtual void w012();
  virtual void w013();
  virtual void w014();
  virtual void w015();
  virtual void w016();
  virtual void w017();
  virtual void w018();
  virtual void w019();
  virtual void w020();
  virtual void w021();
  virtual void w022();
  virtual void w023();
  virtual void w024();
  virtual void w025();
  virtual void w026();
  virtual void w027();
  virtual void w028();
  virtual void w029();
  virtual void w030();
  virtual void w031();
  virtual void w032();
  virtual void w033();
  virtual void w034();
  virtual void w035();
  virtual void w036();
  virtual void w037();
  virtual void w038();
  virtual void w039();
  virtual void w040();
  virtual void w041();
  virtual void w042();
  virtual void w043();
  virtual void w044();
  virtual void w045();
  virtual void w046();
  virtual void w047();
  virtual void w048();
  virtual void w049();
  virtual void w050();
  virtual void w051();
  virtual void w052();
  virtual void w053();
  virtual void w054();
  virtual void w055();
  virtual void w056();
  virtual void w057();
  virtual void w058();
  virtual void w059();
  virtual void w060();
  virtual void w061();
  virtual void w062();
  virtual void w063();
  virtual void w064();
  virtual void w065();
  virtual void w066();
  virtual void w067();
  virtual void w068();
  virtual void w069();
  virtual void w070();
  virtual void w071();
  virtual void w072();
  virtual void w073();
  virtual void w074();
  virtual void w075();
  virtual void w076();
  virtual void w077();
  virtual void w078();
  virtual void w079();
  virtual void w080();
  virtual void w081();
  virtual void w082();
  virtual void w083();
  virtual void w084();
  virtual void w085();
  virtual void w086();
  virtual TBO_InstanceData *GetBaseInstanceData();
};

class TESObjectREFR : public TESForm {
public:
  virtual void v001();
  virtual void v002();
  virtual void v003();
  virtual void v004();
  virtual void v005();
  virtual void v006();
  virtual void v007();
  virtual void v008();
  virtual void v009();
  virtual void v010();
  virtual void v011();
  virtual void v012();
  virtual void Unk0d(int aiValue);
  virtual void v014();
  virtual void v015();
  virtual void v016();
  virtual void v017();
  virtual void v018();
  virtual void v019();
  virtual void v020();
  virtual void v021();
  virtual void v022();
  virtual void v023();
  virtual void v024();
  virtual void v025();
  virtual void v026();
  virtual void v027();
  virtual void v028();
  virtual void v029();
  virtual void v030();
  virtual void v031();
  virtual void v032();
  virtual void v033();
  virtual void v034();
  virtual void v035();
  virtual void v036();
  virtual void v037();
  virtual void v038();
  virtual void v039();
  virtual void v040();
  virtual void v041();
  virtual void v042();
  virtual void v043();
  virtual void v044();
  virtual void v045();
  virtual void v046();
  virtual void v047();
  virtual void v048();
  virtual void v049();
  virtual void v050();
  virtual void v051();
  virtual void v052();
  virtual void v053();
  virtual void v054();
  virtual void v055();
  virtual void v056();
  virtual void v057();
  virtual void v058();
  virtual void v059();
  virtual void v060();
  virtual void v061();
  virtual void v062();
  virtual void v063();
  virtual void v064();
  virtual void v065();
  virtual void v066();
  virtual void v067();
  virtual void v068();
  virtual void v069();
  virtual void v070();
  virtual void v071();
  virtual void v072();
  virtual void v073();
  virtual void v074();
  virtual void v075();
  virtual void v076();
  virtual void v077();
  virtual void v078();
  virtual void v079();
  virtual void v080();
  virtual void v081();
  virtual void v082();
  virtual void v083();
  virtual void v084();
  virtual void v085();
  virtual void v086();
  virtual void v087();
  virtual void v088();
  virtual void v089();
  virtual void v090();
  virtual void v091();
  virtual void v092();
  virtual void v093();
  virtual void v094();
  virtual void v095();
  virtual void v096();
  virtual void v097();
  virtual void v098();
  virtual void v099();
  virtual void v100();
  virtual void v101();
  virtual void v102();
  virtual void v103();
  virtual void v104();
  virtual void v105();
  virtual void v106();
  virtual void v107();
  virtual void v108();
  virtual void v109();
  virtual void v110();
  virtual void v111();
  virtual void v112();
  virtual void v113();
  virtual void v114();
  virtual void v115();
  virtual void v116();
  virtual void v117();
  virtual void v118();
  virtual void v119();
  virtual void v120();
  virtual void v121();
  virtual void v122();
  virtual void v123();
  virtual void v124();
  virtual void v125();
  virtual void v126();
  virtual void v127();
  virtual void v128();
  virtual void v129();
  virtual void v130();
  virtual void v131();
  virtual void v132();
  virtual void v133();
  virtual void v134();
  virtual void v135();
  virtual void v136();
  virtual void v137();
  virtual void v138();
  virtual void v139();
  virtual NiAVObject *GetCurrent3D() const;
  virtual void v141();
  virtual void v142();
  virtual void v143();
  virtual void v144();
  virtual void v145();
  virtual void v146();
  virtual void v147();
  virtual void v148();
  virtual void v149();
  virtual void v150();
  virtual void v151();
  virtual void v152();
  virtual void v153();
  virtual void v154();
  virtual void v155();
  virtual void v156();
  virtual void v157();
  virtual void v158();
  virtual void v159();
  virtual void v160();
  virtual const BSTSmartPointer<BipedAnim> &GetBiped(bool abFirstPerson) const;
  virtual void v162();
  virtual void v163();
  virtual void v164();
  virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, BGSEquipIndex aEquipIndex);
  virtual void v166();
  virtual void v167();
  virtual void v168();
  virtual void v169();
  virtual void v170();
  virtual void v171();
  virtual void v172();
  virtual void v173();
  virtual void v174();
  virtual void v175();
  virtual void v176();
  virtual void v177();
  virtual void v178();
  virtual void v179();
  virtual void v180();
  virtual void v181();
  virtual void v182();
  virtual void v183();
  virtual void v184();
  virtual void v185();
  virtual void v186();
  virtual void v187();
  virtual void v188();
  virtual void v189();
  virtual void v190();
  virtual void v191();
  virtual void v192();
  virtual void v193();
  virtual void v194();
  virtual void v195();
  virtual void v196();
  virtual void v197();
  virtual void v198();
  virtual void v199();
  virtual void v200();
  virtual void v201();
  virtual void v202();
  virtual void v203();
  virtual void v204();
  virtual void v205();
  virtual void v206();
  virtual void v207();
  virtual void v208();
  virtual void v209();
  virtual void v210();
  virtual void v211();
  virtual void v212();
  virtual void v213();
  virtual void v214();
  virtual void v215();
  virtual void v216();
  virtual void v217();
  virtual void v218();
  virtual void v219();
  virtual void v220();
  virtual void v221();
  virtual void v222();
  virtual void v223();
  virtual void v224();
  virtual void v225();
  virtual void v226();
  virtual void v227();
  virtual void v228();
  virtual void v229();
  virtual void v230();
  virtual void v231();
  virtual void SetRefraction(bool abRefract, float afPower);
  virtual void v233();
  virtual void v234();
  virtual void v235();
  virtual void v236();
  virtual void v237();
  virtual void v238();
  virtual void v239();
  virtual void v240();
  virtual void v241();
  virtual void v242();
  virtual void v243();
  virtual void v244();
  virtual void v245();
  virtual void v246();
  virtual void v247();
  virtual void v248();
  virtual void v249();
  virtual void v250();
  virtual void v251();
  virtual void v252();
  virtual void v253();
  virtual void v254();
  virtual void v255();
  virtual void v256();
  virtual void v257();
  virtual void v258();
  virtual void v259();
  virtual void v260();
  virtual void v261();
  virtual void v262();
  virtual void v263();
  virtual void v264();
  virtual void v265();
  virtual void v266();
  virtual void v267();
  virtual void v268();
  virtual void v269();
  virtual void v270();
  virtual void v271();
  virtual void v272();
  virtual void v273();
  virtual void v274();
  virtual void v275();
  virtual void v276();
  virtual void v277();
  virtual void v278();
  virtual void v279();
  virtual void v280();
  virtual void v281();
  virtual void v282();
  virtual void v283();
  virtual void v284();
  virtual void v285();
  virtual void v286();
  virtual void v287();
  virtual void v288();
  virtual void v289();
  virtual void v290();
  virtual void v291();
  virtual void v292();
  virtual void v293();
  virtual void v294();
  virtual void v295();
  virtual void v296();
  virtual void v297();
  virtual void v298();
  virtual void v299();
  virtual void WornArmorChanged(const BGSObjectInstance &arObject);
  BGSObjectInstance GetEquippedObject(BIPED_OBJECT aeBodyPart,
                                      ENUM_FORM_ID aeFormType) const;
  BGSObjectInstance GetEquippedObject(TESBoundObject *apObject) const;
  ObjectRefHandle GetHandle();
  char pad20[0xc0];
  TESNPC *pBaseObject;
  char padE8[0x10];
  BGSInventoryList *pInventoryList;
  BSTSmartPointer<ExtraDataList> spExtraList;
  char pad108[0x1f8];
  AIProcess *pCurrentProcess;
};

class Actor : public TESObjectREFR {
public:
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(
      BGSEquipIndex aEquipIndex) const;
  virtual bool AddWornItem(TESBoundObject *apObject,
                           BSTSmartPointer<ExtraDataList> aspExtra,
                           int aiNumber, bool abForceEquip,
                           BGSEquipIndex aEquipIndex);
};

// src: PC_PDB_2019 0x140dc0530
bool Actor::AddWornItem(TESBoundObject *apObject,
                        BSTSmartPointer<ExtraDataList> aspExtra, int aiNumber,
                        bool abForceEquip, BGSEquipIndex aEquipIndex) {
  AIProcess *pprocess = pCurrentProcess;
  if (pprocess) {
    TESForm *ptarget = FUN_140e3b150(pprocess);
    if (ptarget && ptarget == apObject) {
      NiAVObject *pobject =
          FUN_141c93980(GetCurrent3D(), DAT_1458d54a0, true, true);
      if (pobject) {
        NiNode *pnode = pobject->IsNode();
        if (pnode) {
          FUN_140e3b170(pprocess, 0, this);
          FUN_140d58bb0(DAT_145ac64f0, pnode);
          FUN_140e2a670(pCurrentProcess, *this);
        }
      }
    }
  }
  const BSTSmartPointer<BipedAnim> &rspBiped = GetBiped(false);
  bool bresult = true;
  if (FUN_140138af0(apObject) && rspBiped.p) {
    TESObjectARMO *pskin = FUN_1405b4f50(pBaseObject);
    for (int i = 0; i < 32; ++i) {
      TESObjectARMO *parmor =
          apObject->cFormType == 0x1d ? static_cast<TESObjectARMO *>(
                                            static_cast<TESForm *>(apObject))
                                      : 0;
      if (parmor && parmor->FillsBipedSlot(i)) {
        for (int j = 0; j < 32; ++j) {
          TESForm *pitem = rspBiped.p->Object[j].pItem;
          BGSBipedObjectForm *pbipedForm =
              dynamic_cast<BGSBipedObjectForm *>(pitem);
          if (pbipedForm && pbipedForm != pskin &&
              pbipedForm->FillsBipedSlot(i) && pitem->cFormType != 0x11) {
            TESForm *pequipped = GetEquippedObject(static_cast<BIPED_OBJECT>(i),
                                                   static_cast<ENUM_FORM_ID>(0))
                                     .pObject;
            InventoryInterface::Handle hequippedItem(
                GetHandle(), static_cast<TESBoundObject *>(pequipped));
            const BGSInventoryItem *pinventoryItem =
                FUN_1401a3650(DAT_1458d4980, hequippedItem.uiID);
            if (pinventoryItem && !abForceEquip &&
                FUN_1401a7c00(pinventoryItem, 3)) {
              bresult = false;
            } else {
              bresult = true;
              if (pinventoryItem) {
                TBO_InstanceData *pdata =
                    aspExtra.p ? FUN_14008a430(aspExtra.p) : 0;
                if (!FUN_140e1cc90(DAT_1459d75c8, pequipped, pdata)) {
                  BGSObjectInstance object(pequipped, 0);
                  FUN_140e1c0b0(DAT_1459d75c8, this, object, 1, 0, 0xffffffff,
                                false, abForceEquip, true, false, 0);
                }
                for (int k = 0; k < 32; ++k) {
                  const BIPOBJECT &rbipObject = rspBiped.p->Object[k];
                  if (pitem == rbipObject.pItem &&
                      pbipedForm->FillsBipedSlot(k))
                    FUN_1401be520(rspBiped.p, rbipObject.pPart, true);
                }
              }
            }
          }
        }
      }
    }
  }
  if (bresult) {
    if (pCurrentProcess && apObject->cFormType == 0x2c) {
      TESAmmo *pammo = FUN_140e70530(pCurrentProcess, aEquipIndex);
      if (pammo && static_cast<void *>(pammo) != apObject) {
        BGSObjectInstance object(reinterpret_cast<TESForm *>(pammo), 0);
        ActorEquipManager *pequipManager = DAT_1459d75c8;
        FUN_140e1c0b0(pequipManager, this, object, 0xffffffff,
                      FUN_1403fe4f0(this, aEquipIndex), 0xffffffff, false,
                      false, true, false, 0);
      }
    }
    if (FUN_1403fb480(this, apObject) == 0)
      FUN_1403fbb00(this, apObject, aspExtra, aiNumber, 0, 0, 0);
    bresult = FUN_1403fc990(this);
    if (bresult) {
      FUN_1401abcc0(pInventoryList, apObject, aiNumber, aspExtra.p,
                    aEquipIndex, abForceEquip);
      Unk0d(0x20);
      if (apObject->cFormType == 0x2b) {
        if (this == DAT_1459d6fd0 &&
            static_cast<TESWeaponForm *>(apObject)->cWeaponType == 7)
          FUN_140dfdf90(DAT_145aa4388, DAT_1458e2998);
        BGSObjectInstanceT<TESObjectWEAP> weapon(GetCurrentWeapon(aEquipIndex));
        if (weapon.pObject &&
            static_cast<unsigned char>(
                reinterpret_cast<TESWeaponForm *>(weapon.pObject)->cWeaponType -
                10) > 1) {
          if (!FUN_1400e4680(DAT_1458cee90, this)) {
            if (this != DAT_146a8c720) {
              FUN_140d5af30(DAT_145ac64f0, this, weapon, aEquipIndex);
            } else if (pCurrentProcess && !FUN_140e74980(pCurrentProcess, 1)) {
              AttachWeapon(weapon, aEquipIndex);
            }
          }
        }
        if (weapon.pObject) {
          bool bunused;
          TBO_InstanceData *pdata = weapon.spInstanceData.p;
          if (!pdata)
            pdata = weapon.pObject->GetBaseInstanceData();
          FUN_140dd6a30(weapon.pObject, aspExtra.p, pdata, bunused);
        }
      } else if (apObject->cFormType == 0x22) {
        TESObjectLIGH *ptorch = FUN_140e001c0(this, aEquipIndex);
        if (ptorch && pCurrentProcess && !FUN_140e74980(pCurrentProcess, 1)) {
          if (this != DAT_146a8c720)
            FUN_140d5b220(DAT_145ac64f0, this, ptorch, aEquipIndex);
          else
            FUN_140409cf0(this, ptorch, aEquipIndex);
        }
      } else if (apObject->cFormType == 0x2c) {
        if (pCurrentProcess) {
          TESAmmo *pammo = FUN_140e70530(pCurrentProcess, aEquipIndex);
          if (pammo && pCurrentProcess && !FUN_140e74980(pCurrentProcess, 1)) {
            if (this != DAT_146a8c720)
              FUN_140d5b320(DAT_145ac64f0, this, pammo, aEquipIndex);
            else
              FUN_140409f20(this, pammo, aEquipIndex);
          }
        }
      } else if (apObject->cFormType == 0x1d) {
        if (pCurrentProcess) {
          FUN_140e74920(pCurrentProcess, 1);
          FUN_140e74920(pCurrentProcess, 0x10);
        }
        BGSObjectInstance object(GetEquippedObject(apObject));
        WornArmorChanged(DAT_1459d6ee1 ? BGSObjectInstance(0, 0) : object);
        bool bunused;
        FUN_140dd6960(object.pObject, aspExtra.p, object.spInstanceData.p,
                      bunused);
        if (FUN_1409cc980(*this) && aspExtra.p)
          FUN_1409cbe90(*this,
                        *static_cast<TESObjectARMO *>(
                            static_cast<TESForm *>(apObject)),
                        *aspExtra.p);
      }
      FUN_140d70870(this, FUN_140405e50(this));
      if (FUN_140e10e50(this))
        SetRefraction(true, FUN_14008abc0(spExtraList.p)->fRefraction);
      NiAVObject *p3D = GetCurrent3D();
      NiPointer<NiAVObject> sp3D(p3D);
      if (p3D)
        p3D->uFlags &= ~0x40000000ull;
    }
  }
  return bresult;
}
}   // namespace f4m_140dc0530
