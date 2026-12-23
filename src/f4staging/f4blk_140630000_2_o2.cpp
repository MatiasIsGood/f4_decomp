// src/f4staging/f4blk_140630000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x140632080
namespace f4m_140632080 {
// addr: 0x140632080
// src: STRING, PC_PDB_2019 0x140632080

extern "C" __declspec(thread) unsigned char DAT_146a8d539;  // per-thread physics lock state
extern const char DAT_142cbe5c0[];                          // "FOIslandActivationListener"

extern "C" void FUN_141d6d890(void* apWorld);  // markForWrite
extern "C" void FUN_141d6d8b0(void* apWorld);  // unmarkForWrite
extern "C" void FUN_141d6d8f0(void* apWorld);  // unmarkForRead
extern "C" void* FUN_1414c1b50(void* apWorld, unsigned int aeEventType);
extern "C" void* FUN_140424750(void* apSignal, const void* apMethod, const char* apName);
extern "C" void* FUN_140632e80(void* apSignal, const void* apMethod, const char* apName);
extern "C" void FUN_140631f80();  // onBodyActivationEvent
extern "C" void FUN_140632320();  // onBodyAddedSignal
extern "C" void FUN_140632450();  // onBodyRemovedSignal

struct bhkWorld_140632080  // src: PC_PDB_2019 0x140632080
{
    unsigned char pad00[0x60];
    void* spWorldNP;  // +0x60, physics world
};

struct hknpBSWorld_140632080
{
    unsigned char pad00[0x4d8];
    void* m_bodyAdded;    // +0x4d8
    void* m_bodyRemoved;  // +0x4e0
};

// FOIslandActivationListener::AddToWorld
void FUN_140632080(bhkWorld_140632080* apWorld)
{
    if (apWorld == nullptr)
        return;

    hknpBSWorld_140632080* pWorld = (hknpBSWorld_140632080*)apWorld->spWorldNP;
    if (pWorld == nullptr)
        return;

    hknpBSWorld_140632080* pUnlockWorld = pWorld;
    int unlockMode = 1;
    if (DAT_146a8d539 == 0)
    {
        FUN_141d6d890(pWorld);
    }
    else
    {
        pUnlockWorld = nullptr;
        unlockMode = 2;
    }

    void* pSignal = FUN_1414c1b50(pWorld, 0xbu);
    FUN_140424750(pSignal, (const void*)&FUN_140631f80, DAT_142cbe5c0);
    FUN_140632e80(&pWorld->m_bodyAdded, (const void*)&FUN_140632320, DAT_142cbe5c0);
    FUN_140632e80(&pWorld->m_bodyRemoved, (const void*)&FUN_140632450, DAT_142cbe5c0);

    if (pUnlockWorld != nullptr)
    {
        if (unlockMode == 0)
        {
            FUN_141d6d8f0(pUnlockWorld);
            return;
        }
        FUN_141d6d8b0(pUnlockWorld);
    }
}
}   // namespace f4m_140632080

// @f4 0x1406322d0
namespace f4m_1406322d0 {
void FUN_140011500(void* apObject);

int FUN_1406322d0(void** appObject)
{
	FUN_140011500(*appObject);
	return 1;
}
}   // namespace f4m_1406322d0

// @f4 0x140632300
namespace f4m_140632300 {
void FUN_1400115b0(void* apObject);

int FUN_140632300(void** appObject)
{
	FUN_1400115b0(*appObject);
	return 1;
}
}   // namespace f4m_140632300

// @f4 0x140632530
namespace f4m_140632530 {
class NiNode;
class TESObjectCELL;
class AIProcess;
class BSPortalGraph;

class NiAVObject {
public:
    struct Methods {
        void *inherited[6];
        NiNode *(*IsFadeNode)(NiAVObject *);
    } *methods;
    char pad08[0x20];
    NiNode *parent;
    char pad30[0x108 - 0x30];
    unsigned long long flags;
    NiNode *IsFadeNode() { return methods->IsFadeNode(this); }
    bool GetFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};

class TESObjectREFR;
class NiNode : public NiAVObject {
};

class TESObjectCELL {
public:
    NiNode *ActorNode() const;
    NiNode *DynamicNode() const;
    static void QueueAttachChild(TESObjectREFR *apRef, NiNode *apParent, bool aMultiboundTest);
};

class BSPortalGraph {
public:
    void DetachAlwaysRenderChild(NiAVObject *pkChild);
};

enum ENUM_FORM_ID { STAT_ID = 0x24, SCOL_ID = 0x25, ACHR_ID = 0x41 };
struct TESBoundObject {
    char pad[0x1a];
    unsigned char formType;
    ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)formType; }
};

struct LOADED_REF_DATA {
    char pad[0x20];
    unsigned short flags;
    bool GetFlag(unsigned bit) const { return (flags >> bit) & 1; }
    void SetFlag(unsigned short mask) { flags |= mask; }
};

class Actor;
class TESObjectREFR {
public:
    struct Methods {
        void *inherited[13];
        bool (*AddChange)(TESObjectREFR *, unsigned);
        void *inherited2[140 - 14];
        NiAVObject *(*Get3D)(TESObjectREFR *);
    } *methods;
    char pad08[0x12];
    unsigned char formType;
    char pad1b[0xb8 - 0x1b];
    TESObjectCELL *parentCell;
    char padc0[0xe0 - 0xc0];
    TESBoundObject *objectReference;
    char pade8[0xf0 - 0xe8];
    LOADED_REF_DATA *loadedData;

    bool AddChange(unsigned changeFlags) { return methods->AddChange(this, changeFlags); }
    NiAVObject *Get3D() { return methods->Get3D(this); }
    Actor *AsActor();
    bool GetEditorDead() const;
    bool GetMotionBlur() const;
    void SetMultiBoundRef(TESObjectREFR *apRef);
    bool IsLoadedFlag(unsigned bit) const { return loadedData ? loadedData->GetFlag(bit) : false; }
};

class Actor : public TESObjectREFR {
public:
    char pad[0x300 - sizeof(TESObjectREFR)];
    AIProcess *currentProcess;
    bool ShouldBeRagdolled() const;
};

inline Actor *TESObjectREFR::AsActor() {
    return formType == ACHR_ID ? static_cast<Actor *>(this) : 0;
}

struct DAT_146721b70_t {
    char pad[0x238];
    BSPortalGraph *portalGraph;
};
extern DAT_146721b70_t *DAT_146721b70;
extern int DAT_146721b30;

extern void FUN_140e2a350(AIProcess *self, bool abVal);

namespace FOIslandActivationListener {
void ReferenceActivated(TESObjectREFR &arRefr, bool abAddChangeToRefr);
}

// src: PC_PDB_2019 0x140632530
void FOIslandActivationListener::ReferenceActivated(TESObjectREFR &arRefr, bool abAddChangeToRefr) {
    ENUM_FORM_ID eType = arRefr.objectReference->GetFormType();
    if (eType == STAT_ID || eType == SCOL_ID)
        return;
    Actor *pActor = arRefr.AsActor();
    if (abAddChangeToRefr && (!pActor || pActor->ShouldBeRagdolled()))
    {
        if (arRefr.IsLoadedFlag(15))
            arRefr.AddChange(6);
        else
            arRefr.AddChange(4);
    }
    if (arRefr.IsLoadedFlag(5) || arRefr.IsLoadedFlag(13)) {
        arRefr.loadedData->SetFlag(0x80);
        return;
    }
    if (pActor && pActor->GetEditorDead() && pActor->currentProcess)
        FUN_140e2a350(pActor->currentProcess, true);
    bool bIsActor = arRefr.AsActor() != 0;
    NiNode *pParent = 0;
    if (arRefr.parentCell)
        pParent = bIsActor ? arRefr.parentCell->ActorNode() : arRefr.parentCell->DynamicNode();
    NiAVObject *p3D = arRefr.Get3D();
    if (pParent && p3D) {
        if (pParent != p3D->parent) {
            if (!bIsActor && DAT_146721b70->portalGraph)
                DAT_146721b70->portalGraph->DetachAlwaysRenderChild(p3D);
            TESObjectCELL::QueueAttachChild(&arRefr, pParent, true);
        }
        if (p3D->GetFlag(14)) {
            NiNode *pFade = p3D->IsFadeNode();
            if (pFade)
                pFade->flags |= 0x10000000;
        }
        arRefr.SetMultiBoundRef(0);
    }
    if (arRefr.GetMotionBlur())
        ++DAT_146721b30;
}
}   // namespace f4m_140632530

// @f4 0x1406326f0
namespace f4m_1406326f0 {
class NiNode;
class NiObjectNET;
class NiAVObject;
class Actor;
class AIProcess;
class TESObjectCELL;
class TESObjectREFR;
class TaskQueueInterface;
class bhkNPCollisionObject;
class bhkWorld;
class hknpBody;

struct hknpMotionPropertiesId
{
    enum Preset
    {
        kPreset_Invalid = 0,
        kPreset_Keyframed = 2
    };
};

class hknpBody
{
public:
    uint8_t aBodyData[0x44];
    uint32_t m_collisionFilterInfo; // +0x44
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& arBody);
    void SetMotionType(hknpMotionPropertiesId::Preset aePreset) const;
};

namespace TESHavokUtilities
{
    void ClearTelekinesisObject(bhkNPCollisionObject* apObject);
    void ClearNonSelfDamagingThrownObject(bhkNPCollisionObject* apObject);
    void PopTemporaryMass(bhkNPCollisionObject* apObject);
    void ClearPlayerGrabThrownObject(bhkNPCollisionObject* apObject);
}

class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    virtual void ObjSlot1();
    virtual void ObjSlot2();
    virtual void ObjSlot3();
    virtual NiNode* IsNode();         // +0x20 (slot 4)
    virtual void ObjSlot5();
    virtual NiAVObject* IsFadeNode(); // +0x30 (slot 6)

    bool HasControllerWithFlag100() const;
};

class NiAVObject : public NiObjectNET
{
public:
    uint8_t aObjectData[0x20]; // +0x08..+0x27
    NiNode* m_pkParent;        // +0x28
    uint8_t aAvData[0xd8];     // +0x30..+0x107
    uint64_t m_uFlags;         // +0x108
};

class NiNode : public NiAVObject
{
};

class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject);

    static int GetFlag(NiObjectNET* apObject, int aiMask)
    {
        BSXFlags* pFlags = Find(apObject);
        return pFlags ? (pFlags->m_iValue & aiMask) : 0;
    }

    uint8_t aHeader[0x18];
    int32_t m_iValue; // +0x18
};

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };

    struct FindInactiveCollision
    {
        bool* pbAllDeactivated;
    };

    template <class T>
    BSVisitControl TraverseScenegraphNPCollision(NiAVObject* apObject, const T& arVisitor);
}

class bhkWorld
{
public:
    static bool SetMotion(
        NiAVObject* apObject,
        hknpMotionPropertiesId::Preset aePreset,
        bool abRecurse,
        bool abForce,
        bool abAllowActivate);
};

class TaskQueueInterface
{
public:
    void QueueCellTransformChildTask(NiNode* apNode);
};

struct LOADED_REF_DATA
{
    uint8_t aHeader[0x20];
    uint16_t uiFlags; // +0x20
};

class TESObjectCELL : public TESForm
{
public:
    NiNode* DynamicNode() const;
    void AttachReference3D(TESObjectREFR* apRef, bool abOnTop, bool abQueueAttach);
};

class TESDataHandler
{
public:
    uint8_t aHeader[0x100d];
    bool bClearingData; // +0x100d
};

extern "C" void FUN_140e2a350(AIProcess* apProcess, bool abActive);

class TESObjectREFR : public TESForm
{
public:
    // TESForm occupies slots 0..73 (+0x000..+0x248)
    // Get3D: slot 140 (+0x460), IsExplosion: slot 180 (+0x5a0),
    // IsProjectile: slot 182 (+0x5b0), EventSuccessfullyProcessed: slot 214 (+0x6b0)
    virtual void RefVFunc74();
    virtual void RefVFunc75();
    virtual void RefVFunc76();
    virtual void RefVFunc77();
    virtual void RefVFunc78();
    virtual void RefVFunc79();
    virtual void RefVFunc80();
    virtual void RefVFunc81();
    virtual void RefVFunc82();
    virtual void RefVFunc83();
    virtual void RefVFunc84();
    virtual void RefVFunc85();
    virtual void RefVFunc86();
    virtual void RefVFunc87();
    virtual void RefVFunc88();
    virtual void RefVFunc89();
    virtual void RefVFunc90();
    virtual void RefVFunc91();
    virtual void RefVFunc92();
    virtual void RefVFunc93();
    virtual void RefVFunc94();
    virtual void RefVFunc95();
    virtual void RefVFunc96();
    virtual void RefVFunc97();
    virtual void RefVFunc98();
    virtual void RefVFunc99();
    virtual void RefVFunc100();
    virtual void RefVFunc101();
    virtual void RefVFunc102();
    virtual void RefVFunc103();
    virtual void RefVFunc104();
    virtual void RefVFunc105();
    virtual void RefVFunc106();
    virtual void RefVFunc107();
    virtual void RefVFunc108();
    virtual void RefVFunc109();
    virtual void RefVFunc110();
    virtual void RefVFunc111();
    virtual void RefVFunc112();
    virtual void RefVFunc113();
    virtual void RefVFunc114();
    virtual void RefVFunc115();
    virtual void RefVFunc116();
    virtual void RefVFunc117();
    virtual void RefVFunc118();
    virtual void RefVFunc119();
    virtual void RefVFunc120();
    virtual void RefVFunc121();
    virtual void RefVFunc122();
    virtual void RefVFunc123();
    virtual void RefVFunc124();
    virtual void RefVFunc125();
    virtual void RefVFunc126();
    virtual void RefVFunc127();
    virtual void RefVFunc128();
    virtual void RefVFunc129();
    virtual void RefVFunc130();
    virtual void RefVFunc131();
    virtual void RefVFunc132();
    virtual void RefVFunc133();
    virtual void RefVFunc134();
    virtual void RefVFunc135();
    virtual void RefVFunc136();
    virtual void RefVFunc137();
    virtual void RefVFunc138();
    virtual void RefVFunc139();
    virtual NiAVObject* Get3D(); // slot 140 (+0x460)
    virtual void RefVFunc141();
    virtual void RefVFunc142();
    virtual void RefVFunc143();
    virtual void RefVFunc144();
    virtual void RefVFunc145();
    virtual void RefVFunc146();
    virtual void RefVFunc147();
    virtual void RefVFunc148();
    virtual void RefVFunc149();
    virtual void RefVFunc150();
    virtual void RefVFunc151();
    virtual void RefVFunc152();
    virtual void RefVFunc153();
    virtual void RefVFunc154();
    virtual void RefVFunc155();
    virtual void RefVFunc156();
    virtual void RefVFunc157();
    virtual void RefVFunc158();
    virtual void RefVFunc159();
    virtual void RefVFunc160();
    virtual void RefVFunc161();
    virtual void RefVFunc162();
    virtual void RefVFunc163();
    virtual void RefVFunc164();
    virtual void RefVFunc165();
    virtual void RefVFunc166();
    virtual void RefVFunc167();
    virtual void RefVFunc168();
    virtual void RefVFunc169();
    virtual void RefVFunc170();
    virtual void RefVFunc171();
    virtual void RefVFunc172();
    virtual void RefVFunc173();
    virtual void RefVFunc174();
    virtual void RefVFunc175();
    virtual void RefVFunc176();
    virtual void RefVFunc177();
    virtual void RefVFunc178();
    virtual void RefVFunc179();
    virtual TESObjectREFR* IsExplosion(); // slot 180 (+0x5a0)
    virtual void RefVFunc181();
    virtual TESObjectREFR* IsProjectile(); // slot 182 (+0x5b0)
    virtual void RefVFunc183();
    virtual void RefVFunc184();
    virtual void RefVFunc185();
    virtual void RefVFunc186();
    virtual void RefVFunc187();
    virtual void RefVFunc188();
    virtual void RefVFunc189();
    virtual void RefVFunc190();
    virtual void RefVFunc191();
    virtual void RefVFunc192();
    virtual void RefVFunc193();
    virtual void RefVFunc194();
    virtual void RefVFunc195();
    virtual void RefVFunc196();
    virtual void RefVFunc197();
    virtual void RefVFunc198();
    virtual void RefVFunc199();
    virtual void RefVFunc200();
    virtual void RefVFunc201();
    virtual void RefVFunc202();
    virtual void RefVFunc203();
    virtual void RefVFunc204();
    virtual void RefVFunc205();
    virtual void RefVFunc206();
    virtual void RefVFunc207();
    virtual void RefVFunc208();
    virtual void RefVFunc209();
    virtual void RefVFunc210();
    virtual void RefVFunc211();
    virtual void RefVFunc212();
    virtual void RefVFunc213();
    virtual void EventSuccessfullyProcessed(); // slot 214 (+0x6b0)

    bool GetMotionBlur() const;
    bool GetEditorDead() const;
    bool GetHasMandatoryAnimUpdate() const;
    static bool IsAshPile(const TESForm& arForm);

    Actor* AsActor()
    {
        return (cFormType == 0x41) ? reinterpret_cast<Actor*>(this) : 0;
    }

    uint8_t aRefHeader[0x98];      // +0x20..+0xb7
    TESObjectCELL* pParentCell;    // +0xb8
    uint8_t aRefMiddle[0x30];      // +0xc0..+0xef
    LOADED_REF_DATA* pLoadedData;  // +0xf0
};

class Actor : public TESObjectREFR
{
public:
    uint8_t aActorData[0x208];  // +0xf8..+0x2ff
    AIProcess* pCurrentProcess; // +0x300
};

extern TESDataHandler* DAT_1458cf080;
extern TaskQueueInterface* DAT_145ac64f0;
extern int32_t DAT_146721b30;

namespace FOIslandActivationListener
{
    // src: PC_PDB_2019 0x1406326f0
    void ReferenceDeactivated(TESObjectREFR* apRefr, const hknpBody& arBody)
    {
        bhkNPCollisionObject* pCollisionObject = bhkNPCollisionObject::Getbhk(arBody);
        TESHavokUtilities::ClearTelekinesisObject(pCollisionObject);
        TESHavokUtilities::ClearNonSelfDamagingThrownObject(pCollisionObject);
        TESHavokUtilities::PopTemporaryMass(pCollisionObject);
        TESHavokUtilities::ClearPlayerGrabThrownObject(pCollisionObject);

        if (apRefr)
        {
            if (apRefr->pLoadedData)
                apRefr->pLoadedData->uiFlags &= ~0x80u;

            NiAVObject* pRoot = apRefr->Get3D();
            bool bAllDeactivated = true;

            if (apRefr->AsActor() || BSXFlags::GetFlag(pRoot, 8))
            {
                BSVisit::FindInactiveCollision kVisitor;
                kVisitor.pbAllDeactivated = &bAllDeactivated;
                BSVisit::TraverseScenegraphNPCollision(pRoot, kVisitor);
            }

            if (bAllDeactivated)
            {
                if (apRefr->IsProjectile())
                    apRefr->EventSuccessfullyProcessed();

                TESObjectCELL* pParentCell = apRefr->pParentCell;
                if (pParentCell && pRoot)
                {
                    NiNode* pParent = pRoot->m_pkParent;
                    if (pParent == pParentCell->DynamicNode())
                        pParentCell->AttachReference3D(apRefr, false, !DAT_1458cf080->bClearingData);
                }

                if (apRefr->GetMotionBlur())
                    DAT_146721b30 = 0;

                Actor* pActor = apRefr->AsActor();
                if (pActor && pActor->GetEditorDead() && pActor->pCurrentProcess)
                    FUN_140e2a350(pActor->pCurrentProcess, false);

                if (DAT_145ac64f0 && pRoot && !apRefr->AsActor() && !apRefr->IsExplosion())
                {
                    LOADED_REF_DATA* pLoaded = apRefr->pLoadedData;
                    uint8_t uiFlagBit = pLoaded ? (static_cast<uint8_t>(pLoaded->uiFlags >> 5) & 1) : 0;
                    if (uiFlagBit == 0)
                    {
                        TaskQueueInterface* pTaskQueue = DAT_145ac64f0;
                        pTaskQueue->QueueCellTransformChildTask(pRoot->IsNode());
                    }
                }

                if (TESObjectREFR::IsAshPile(*apRefr))
                    bhkWorld::SetMotion(pRoot, hknpMotionPropertiesId::kPreset_Invalid, true, false, true);

                if (pRoot && (static_cast<uint8_t>(pRoot->m_uFlags >> 14) & 1))
                {
                    NiAVObject* pFadeNode = pRoot->IsFadeNode();
                    if (pFadeNode &&
                        (static_cast<uint8_t>(pFadeNode->m_uFlags >> 28) & 1) &&
                        !pFadeNode->HasControllerWithFlag100() &&
                        !apRefr->GetHasMandatoryAnimUpdate())
                    {
                        pFadeNode->m_uFlags &= ~0x10000000ULL;
                    }
                }
            }
        }

        if ((arBody.m_collisionFilterInfo & 0x7F) == 0x14)
        {
            if (!apRefr || !apRefr->AsActor())
            {
                bhkNPCollisionObject* pCol = bhkNPCollisionObject::Getbhk(arBody);
                if (pCol)
                    pCol->SetMotionType(hknpMotionPropertiesId::kPreset_Keyframed);
            }
        }
    }
}
}   // namespace f4m_1406326f0

// @f4 0x1406329a0
namespace f4m_1406329a0 {
uint64_t FUN_141d80eb0(uint64_t);

bool FUN_1406329a0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_141d80eb0(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint8_t*>(value2) = static_cast<uint8_t>(static_cast<uint8_t>(callResult1) == 0);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value4);
    return value5 == static_cast<uint8_t>(0);
}
}   // namespace f4m_1406329a0

// @f4 0x1406329f0
namespace f4m_1406329f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406329f0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406329f0

// @f4 0x140632a70
namespace f4m_140632a70 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140632a70(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140632a70

// @f4 0x140632b40
namespace f4m_140632b40 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140632b40(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140632b40

// @f4 0x140632b90
namespace f4m_140632b90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140632b90(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140632b90

// @f4 0x140632c10
namespace f4m_140632c10 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140632c10(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140632c10

// @f4 0x140632c30
namespace f4m_140632c30 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140632c30(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140632c30

// @f4 0x140632ca0
namespace f4m_140632ca0 {
class TESForm;
class FormEntryArray;

struct FormEntry140632ca0 {
    TESForm* form;
};

struct FormTypeCollector140632ca0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry140632ca0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140632ca0(FormTypeCollector140632ca0* collector, const FormEntry140632ca0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140632ca0

// @f4 0x140632ce0
namespace f4m_140632ce0 {
void FUN_1400115b0(void* apArg1);

int FUN_140632ce0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140632ce0

// @f4 0x140632d20
namespace f4m_140632d20 {
struct Form_140632d20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140632d20
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140632d20** form);

struct Functor_140632d20
{
    const uint8_t* formType;
    Collector_140632d20** collector;

    uint32_t operator()(Form_140632d20** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140632d20(Functor_140632d20* self, Form_140632d20** form)
{
    return (*self)(form);
}
}   // namespace f4m_140632d20

// @f4 0x140632d90
namespace f4m_140632d90 {
class NiAVObject;
class NiNode;
class bhkNPCollisionObject;

// src: Reasoned declarations for the scene graph virtual interface.
class NiObject : public NiRefObject {
public:
    virtual const void* GetRTTI() const;
    virtual NiAVObject* IsNiAVObject();
    virtual NiNode* IsNiNode();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual void Reserved22();
    virtual void Reserved23();
    virtual void Reserved24();
    virtual bhkNPCollisionObject* IsNPCollisionObject();
};

class NiTimeController;
class NiExtraData;

// src: Reasoned layout of the named scene graph object.
class NiObjectNET : public NiObject {
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtra;
};

// src: Reasoned names for the scene graph transform and bound.
class NiTransform {
public:
    float m_Rotate[3][4];
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound {
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

// src: PC_PDB_2019 (scene graph pointer types).
class NiCollisionObject : public NiObject {};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PC_PDB_2019
class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

// src: Reasoned layout of the child pointer array.
template <class T>
class NiTArray {
public:
    virtual ~NiTArray();

    const T& GetAt(unsigned int index) const { return m_pBase[index]; }
    unsigned int GetSize() const { return m_usSize; }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usEffectiveSize;
    uint16_t m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
    NiTArray<NiPointer<NiAVObject> > m_kChildren;
};

// src: PC_PDB_2019 0x141d80eb0
class bhkNPCollisionObject : public NiCollisionObject {
public:
    bool IsActive() const;
};

namespace BSVisit {
// src: Reasoned names for traversal control and the visitor's captured flag.
enum BSVisitControl {
    kContinue,
    kStop,
    kSkipChildren
};

struct FindInactiveCollision {
    bool& hasInactiveCollision;

    BSVisitControl operator()(const bhkNPCollisionObject* collision) const
    {
        const bool inactive = !collision->IsActive();
        hasInactiveCollision = inactive;
        return hasInactiveCollision ? kContinue : kStop;
    }
};

template <class Visitor>
BSVisitControl TraverseScenegraphNPCollision(NiAVObject* apAVObject, const Visitor& visitor);

// src: PC_PDB_2019 0x140632d90
template <>
BSVisitControl TraverseScenegraphNPCollision(
    NiAVObject* apAVObject, const FindInactiveCollision& visitor)
{
    const BSVisitControl continueTraversal = kContinue;
    BSVisitControl result = continueTraversal;
    if (apAVObject) {
        NiCollisionObject* collision = apAVObject->m_spCollisionObject;
        if (collision && collision->IsNPCollisionObject()) {
            result = visitor(static_cast<bhkNPCollisionObject*>(collision));
            if (result == kSkipChildren) {
                result = continueTraversal;
                goto traversalComplete;
            }
        }

        NiNode* node = apAVObject->IsNiNode();
        if (node) {
            unsigned int childCount = node->m_kChildren.GetSize();
            for (unsigned int childIndex = 0; childIndex < childCount && result != kStop; ++childIndex) {
                result = TraverseScenegraphNPCollision(node->m_kChildren.GetAt(childIndex), visitor);
            }
        }
    }
traversalComplete:
    return result;
}
}
}   // namespace f4m_140632d90

// @f4 0x140632e80
namespace f4m_140632e80 {
extern unsigned long DAT_145b02960;
extern void* (__stdcall *DAT_142c175d0)(unsigned long);
extern const void* const DAT_142c86ac8;
extern const void* const DAT_142cbe608;

struct hknpWorld;
struct hknpBodyId;

struct hkSlot
{
    const void* vtable;
    uint64_t next;
    void* owner;
    void (*method)(hknpWorld*, hknpBodyId) throw();
};

struct hkSignalAllocatorVTable
{
    void* entry0;
    void* (__cdecl* allocate)(void*, uint32_t);
};

struct hkSignalAllocator
{
    hkSignalAllocatorVTable* vtable;
};

struct hkThreadAllocator
{
    int8_t pad0[0x58];
    hkSignalAllocator* allocator;
};

template <class T1, class T2>
class hkSignal2
{
public:
    struct Slot;

    Slot* subscribe(void (*method)(T1, T2), const char* name);
};

// src: PC_PDB_2019 0x140632e80
hkSignal2<hknpWorld*, hknpBodyId>::Slot* hkSignal2<hknpWorld*, hknpBodyId>::subscribe(void (*method)(hknpWorld*, hknpBodyId), char const* name)
{
    hkThreadAllocator* threadAllocator = (hkThreadAllocator*)DAT_142c175d0(DAT_145b02960);
    hkSignalAllocator* allocator = threadAllocator->allocator;
    hkSlot* slot;
    slot = (hkSlot*)allocator->vtable->allocate(allocator, 0x20);
    if (0 != slot)
    {
        slot->vtable = &DAT_142c86ac8;
        (&slot->next)[0] = *(uint64_t*)this & 0xfffffffffffffffcull;
        slot->owner = 0;
        *(uint64_t*)this = (*(unsigned int*)this & 3) | (uint64_t)slot;
        slot->vtable = &DAT_142cbe608;
        slot->method = method;
        return (Slot*)slot;
    }
    return 0;
}
}   // namespace f4m_140632e80

// @f4 0x140632f00
namespace f4m_140632f00 {
void FUN_1416a52e0(void* object, void* result, void* context, uint64_t* value, int count);

void* FUN_140632f00(void* object, void* result, uint64_t value)
{
    FUN_1416a52e0(object, result, 0, &value, 8);
    return result;
}
}   // namespace f4m_140632f00

// @f4 0x140632f30
namespace f4m_140632f30 {
void FUN_1416a52e0(void* object, void* result, void* context, uint64_t* value, int count);

void* FUN_140632f30(void* object, void* result, uint64_t value)
{
    FUN_1416a52e0(object, result, 0, &value, 8);
    return result;
}
}   // namespace f4m_140632f30

// @f4 0x140632fc0
namespace f4m_140632fc0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* FUN_140632fc0()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_140632fc0

// @f4 0x140632ff0
namespace f4m_140632ff0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_140632ff0(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_140632ff0
