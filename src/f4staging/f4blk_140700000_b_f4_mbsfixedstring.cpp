// src/f4staging/f4blk_140700000_b_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include <intrin.h>

// @f4 0x14070bc90
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_14070bc90 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// Combat caster/attack step for one actor: picks the item to use, equips it, then runs the attack phase machine
// (draw, aim, fire, cooldown, reload) and finally refreshes the process target.

struct HandleRefObject
{
    virtual void V00();
    virtual void DeleteThis();
    uint32_t refCount;

    void IncRef() { _InterlockedIncrement((long*)&refCount); }
    void DecRef()
    {
        if ((((uint32_t)_InterlockedExchangeAdd((long*)&refCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR;

class BGSEquipSlot
{
public:
    uint8_t unk00[0x20];
    BGSEquipSlot** items;
    uint8_t unk28[8];
    uint32_t count;
};

class BGSEquipType
{
public:
    virtual void H000(); virtual void H001(); virtual void H002(); virtual void H003(); virtual void H004(); virtual void H005(); virtual void H006();
    virtual BGSEquipSlot* GetList(int index);
};

class MagicItem;
class MagicCaster
{
public:
    bool CastSpell(MagicItem*, TESObjectREFR*, bool);
public:
    void InterruptCast(bool force);
    virtual void E000(); virtual void E001(); virtual void E002(); virtual void E003(); virtual void E004(); virtual void E005(); virtual void E006(); virtual void E007(); virtual void E008(); virtual void E009(); virtual void E010(); virtual void E011();
    virtual void E012(); virtual void E013(); virtual void E014(); virtual void E015(); virtual void E016(); virtual void E017(); virtual void E018(); virtual void E019();
    virtual void Refresh();
    virtual void E021();
    virtual int GetSlot();
    virtual void E023();
    virtual void SetDrawn(bool drawn);
    uint8_t unk08[0x20];
    void* pending;
    int32_t kind;
};

class MagicItem
{
public:
    virtual void R000(); virtual void R001(); virtual void R002(); virtual void R003(); virtual void R004(); virtual void R005(); virtual void R006(); virtual void R007(); virtual void R008(); virtual void R009(); virtual void R010(); virtual void R011();
    virtual void R012(); virtual void R013(); virtual void R014(); virtual void R015(); virtual void R016(); virtual void R017(); virtual void R018(); virtual void R019(); virtual void R020(); virtual void R021(); virtual void R022(); virtual void R023();
    virtual void R024(); virtual void R025(); virtual void R026(); virtual void R027(); virtual void R028(); virtual void R029(); virtual void R030(); virtual void R031(); virtual void R032(); virtual void R033(); virtual void R034(); virtual void R035();
    virtual void R036(); virtual void R037(); virtual void R038(); virtual void R039(); virtual void R040(); virtual void R041(); virtual void R042(); virtual void R043(); virtual void R044(); virtual void R045(); virtual void R046(); virtual void R047();
    virtual bool IsUsable();
    virtual void R049(); virtual void R050(); virtual void R051(); virtual void R052(); virtual void R053(); virtual void R054(); virtual void R055(); virtual void R056(); virtual void R057(); virtual void R058(); virtual void R059(); virtual void R060();
    virtual void R061(); virtual void R062(); virtual void R063(); virtual void R064(); virtual void R065(); virtual void R066(); virtual void R067(); virtual void R068(); virtual void R069(); virtual void R070(); virtual void R071(); virtual void R072();
    virtual void R073(); virtual void R074(); virtual void R075(); virtual void R076(); virtual void R077(); virtual void R078(); virtual void R079(); virtual void R080(); virtual void R081(); virtual void R082(); virtual void R083(); virtual void R084();
    virtual void R085(); virtual void R086(); virtual void R087(); virtual void R088(); virtual void R089(); virtual void R090(); virtual void R091(); virtual void R092(); virtual void R093(); virtual void R094(); virtual void R095(); virtual void R096();
    virtual void R097(); virtual void R098(); virtual void R099(); virtual void R100(); virtual void R101(); virtual void R102();
    virtual int GetSpellType();
    virtual void R104();
    virtual int GetFireMode();
    virtual void R106(); virtual void R107(); virtual void R108(); virtual void R109(); virtual void R110(); virtual void R111(); virtual void R112(); virtual void R113(); virtual void R114(); virtual void R115(); virtual void R116(); virtual void R117();
    virtual void R118(); virtual void R119();
    virtual float GetDrawTime();
    virtual void R121(); virtual void R122();
    virtual bool IsThrown();
    unsigned char unk08[0xc8];
};

class SpellItem : public MagicItem
{
public:
    BGSEquipType holder;
};

class TESObjectREFR
{
public:
    virtual void R000(); virtual void R001(); virtual void R002(); virtual void R003(); virtual void R004(); virtual void R005(); virtual void R006(); virtual void R007(); virtual void R008(); virtual void R009(); virtual void R010(); virtual void R011();
    virtual void R012(); virtual void R013(); virtual void R014(); virtual void R015(); virtual void R016(); virtual void R017(); virtual void R018(); virtual void R019(); virtual void R020(); virtual void R021(); virtual void R022(); virtual void R023();
    virtual void R024(); virtual void R025(); virtual void R026(); virtual void R027(); virtual void R028(); virtual void R029(); virtual void R030(); virtual void R031(); virtual void R032(); virtual void R033(); virtual void R034(); virtual void R035();
    virtual void R036(); virtual void R037(); virtual void R038(); virtual void R039(); virtual void R040(); virtual void R041(); virtual void R042(); virtual void R043(); virtual void R044(); virtual void R045(); virtual void R046(); virtual void R047();
    virtual bool IsUsable();
    virtual void R049(); virtual void R050(); virtual void R051(); virtual void R052(); virtual void R053(); virtual void R054(); virtual void R055(); virtual void R056(); virtual void R057(); virtual void R058(); virtual void R059(); virtual void R060();
    virtual void R061(); virtual void R062(); virtual void R063(); virtual void R064(); virtual void R065(); virtual void R066(); virtual void R067(); virtual void R068(); virtual void R069(); virtual void R070(); virtual void R071(); virtual void R072();
    virtual void R073(); virtual void R074(); virtual void R075(); virtual void R076(); virtual void R077(); virtual void R078(); virtual void R079(); virtual void R080(); virtual void R081(); virtual void R082(); virtual void R083(); virtual void R084();
    virtual void R085(); virtual void R086(); virtual void R087(); virtual void R088(); virtual void R089(); virtual void R090(); virtual void R091(); virtual void R092(); virtual void R093(); virtual void R094(); virtual void R095(); virtual void R096();
    virtual void R097(); virtual void R098(); virtual void R099(); virtual void R100(); virtual void R101(); virtual void R102();
    virtual void R103();
    virtual void R104();
    virtual void R105();
    virtual void R106(); virtual void R107(); virtual void R108(); virtual void R109(); virtual void R110(); virtual void R111(); virtual void R112(); virtual void R113(); virtual void R114(); virtual void R115(); virtual void R116(); virtual void R117();
    virtual void R118(); virtual void R119();
    virtual void R120();
    virtual void R121(); virtual void R122();
    virtual void R123();
    uint8_t unk08[0x12];
    uint8_t formType;
    uint8_t unk1b[5];
    HandleRefObject handleRef;

    void IncRefCount() { handleRef.IncRef(); }
    void DecRefCount() { handleRef.DecRef(); }

    uint8_t unk30[0xa0];
    NiPoint3 location;
    uint32_t unkdC;
    MagicItem* baseObject;
};

struct ActorState
{
    virtual void S000(); virtual void S001(); virtual void S002(); virtual void S003(); virtual void S004(); virtual void S005(); virtual void S006(); virtual void S007(); virtual void S008(); virtual void S009(); virtual void S010(); virtual void S011();
    virtual void S012(); virtual void S013(); virtual void S014(); virtual void S015(); virtual void S016(); virtual void S017(); virtual void S018(); virtual void S019(); virtual void S020(); virtual void S021(); virtual void S022(); virtual void S023();
    virtual void S024(); virtual void S025(); virtual void S026(); virtual void S027(); virtual void S028(); virtual void S029(); virtual void S030(); virtual void S031(); virtual void S032(); virtual void S033(); virtual void S034(); virtual void S035();
    virtual int GetLifeState();
    uint32_t unk08;
    uint32_t bReanimating : 1; uint32_t nWeaponState : 3; uint32_t unkFlags : 28;
};

struct InventoryEntry
{
    void* object;
    void* extra;
};

struct EntryIterator
{
    EntryIterator(InventoryEntry* p) : ptr(p) {}
    bool operator!=(const EntryIterator& spTargetRef) const { return ptr != spTargetRef.ptr; }
    void operator++() { ++ptr; }
    InventoryEntry* ptr;
};

struct Inventory
{
    uint8_t unk00[0x58];
    struct InventoryEntry* entries;
    uint8_t unk60[8];
    uint32_t entryCount;
    uint8_t unk6c[0xc];
    uint8_t lock[8];
};

class AIProcess;

class Actor;
inline Actor* TESObjectREFR_AsActor(TESObjectREFR* r) { return r->formType == 0x41 ? (Actor*)r : 0; }
class Actor : public TESObjectREFR
{
public:
    MagicCaster* GetMagicCaster(const BGSEquipSlot* slot);
    void SetLookAtTarget(const NiPoint3& position, float speed, float scale, float hold);
    virtual MagicCaster* GetEquipped(int pSlot);
    virtual void A125(); virtual void A126(); virtual void A127(); virtual void A128(); virtual void A129(); virtual void A130(); virtual void A131(); virtual void A132(); virtual void A133(); virtual void A134(); virtual void A135(); virtual void A136();
    virtual void A137(); virtual void A138(); virtual void A139(); virtual void A140(); virtual void A141(); virtual void A142(); virtual void A143(); virtual void A144(); virtual void A145(); virtual void A146(); virtual void A147(); virtual void A148();
    virtual void A149(); virtual void A150(); virtual void A151(); virtual void A152(); virtual void A153(); virtual void A154(); virtual void A155(); virtual void A156(); virtual void A157(); virtual void A158(); virtual void A159(); virtual void A160();
    virtual void A161(); virtual void A162(); virtual void A163(); virtual void A164(); virtual void A165(); virtual void A166(); virtual void A167(); virtual void A168(); virtual void A169(); virtual void A170(); virtual void A171(); virtual void A172();
    virtual void A173(); virtual void A174(); virtual void A175(); virtual void A176(); virtual void A177(); virtual void A178(); virtual void A179(); virtual void A180(); virtual void A181(); virtual void A182(); virtual void A183(); virtual void A184();
    virtual void A185(); virtual void A186(); virtual void A187(); virtual void A188(); virtual void A189(); virtual void A190(); virtual void A191(); virtual void A192(); virtual void A193(); virtual void A194(); virtual void A195(); virtual void A196();
    virtual void A197(); virtual void A198(); virtual void A199(); virtual void A200();
    virtual void SetAlert(bool alert);
    virtual void A202(); virtual void A203(); virtual void A204(); virtual void A205(); virtual void A206(); virtual void A207(); virtual void A208(); virtual void A209(); virtual void A210(); virtual void A211(); virtual void A212(); virtual void A213();
    virtual void A214(); virtual void A215(); virtual void A216(); virtual void A217(); virtual void A218(); virtual void A219(); virtual void A220(); virtual void A221(); virtual void A222(); virtual void A223(); virtual void A224(); virtual void A225();
    virtual void A226(); virtual void A227(); virtual void A228(); virtual void A229(); virtual void A230(); virtual void A231(); virtual void A232(); virtual void A233(); virtual void A234(); virtual void A235(); virtual void A236(); virtual void A237();
    virtual void A238(); virtual void A239(); virtual void A240(); virtual void A241(); virtual void A242(); virtual void A243(); virtual void A244(); virtual void A245(); virtual void A246(); virtual void A247(); virtual void A248();
    virtual void ResetCombat();
    uint8_t unke8[0x10];
    Inventory* inventory;
    uint8_t unk100[0x28];
    ActorState state;
    uint8_t unk138[0x1c8];
    AIProcess* pProcess;
};

class ITargetCheck
{
public:
    virtual void C000(); virtual void C001(); virtual void C002();
    virtual bool IsHostile(TESObjectREFR* apRef);
    virtual void C004();
    virtual bool CanSee(TESObjectREFR* apRef);
};

class IAIWorldLocation
{
public:
    virtual void G000(); virtual void G001(); virtual void G002(); virtual bool IsValidFor(TESObjectREFR* apRef); virtual void G004(); virtual bool IsReached(TESObjectREFR* apRef); virtual void G006(); virtual void G007(); virtual void G008(); virtual void G009(); virtual void G010(); virtual void G011();
    virtual void G012(); virtual void G013(); virtual void G014(); virtual void G015(); virtual void G016(); virtual void G017(); virtual void G018();
    virtual bool IsReady();
};

struct ProcedureParam
{
    uint8_t unk00[8];
    uint8_t flags;
    uint8_t unk09[7];
    union {
        float value;
        void* object;
    };
};

struct TargetPair
{
    Actor* pActor;
    void* source;
};

class PickerBase
{
public:
    virtual void V00();
};

class Picker : public PickerBase, public ProcedureParam
{
public:
    virtual void P001(); virtual void P002(); virtual void P003();
    virtual uint32_t* Pick(uint32_t* out, TargetPair* pair);
    virtual void P005(); virtual void P006(); virtual void P007();
    virtual bool HasMore();
    virtual void Advance();
};

struct BGSProcessParams
{
    Actor* pActor;
    void* source;
    void* key;
    uint8_t unk18[0x10];
    float delta;
};

class AttackAction;

struct UseMagicExecState
{
    uint8_t unk00[0x10];
    int32_t state;
    int32_t phase;
    int32_t failure;
    uint8_t unk1c[4];
    IAIWorldLocation* pLocation;
    ITargetCheck* sight;
    AttackAction* action;
    MagicItem* item;
    int32_t itemKind;
    uint32_t level;
    uint32_t targetHandle;
    int32_t slot;
    int16_t shots;
    uint8_t unk52[2];
    float timer;
};

class BGSProcessContext
{
public:
    BGSProcessParams& rParams;
    UseMagicExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureUseMagic
{
public:
    virtual void B000(); virtual void B001(); virtual void B002(); virtual void B003(); virtual void B004(); virtual void B005(); virtual void B006(); virtual void B007(); virtual void B008();
    virtual void Reset(BGSProcessContext& arContext) const;
    uint64_t parameters;
protected:
    void ProcessHigh(BGSProcessContext& arContext) const;
};

struct ItemQuery
{
    int32_t kind;
    MagicItem* result;
    int32_t count;
};

struct ActionValue
{
    virtual void V000();
    virtual AttackAction* Create();
};

struct ActionEntry
{
    void* key;
    ActionValue* value;
    ActionEntry* next;
};

struct ActionTable
{
    uint8_t unk00[0xc];
    uint32_t capacity;
    uint8_t unk10[8];
    ActionEntry* sentinel;
    uint8_t unk20[0x1800];
    ActionEntry* entries;
};

struct HashKey
{
    uint32_t hash;
};

struct NiObject
{
    virtual void Destroy(uint32_t flags);
    uint32_t refCount;
};

class BGSObjectInstance
{
public:
    ~BGSObjectInstance()
    {
        NiObject* h = holder;
        if (h && _InterlockedDecrement((long*)&h->refCount) == 0)
            h->Destroy(1);
    }
    MagicItem* pObject;
    NiObject* holder;
};

enum ACTOR_LOS_LOCATION { kAimLocation = 3 };
class AIProcess
{
public:
    MagicItem* GetCurrentPackageSpell();
    void SetProcedureHeadTrackTarget(Actor*, TESObjectREFR*);
    bool AimAtTarget(Actor* actor, TESObjectREFR* target, bool flag, float range, ACTOR_LOS_LOCATION mode);
    BGSObjectInstance GetEquippedItem(const BGSEquipSlot* apSlot) const;
};

struct RefPtr
{
    MagicItem* pObject;
    NiObject* holder;
    void Release()
    {
        NiObject* h = holder;
        if (h && _InterlockedDecrement((long*)&h->refCount) == 0)
            h->Destroy(1);
    }
};

struct InventoryVisitor
{
    void* filter;
    ItemQuery* query;
};

struct CoverVisit
{
    Actor* pActor;
    NiPointer<TESObjectREFR>* target;
    float* distance;
    UseMagicExecState* pExecState;
};

struct CoverVisitRef
{
    CoverVisit* visit;
};


class BGSAction;

class ActionInput
{
public:
    enum ACTIONPRIORITY { };
    // Q14: float member with brace zero-init matches the game's 4-byte stack-slot shape
    struct Data { float f; };
    virtual ~ActionInput();
protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData);
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

class ActionOutput
{
public:
    BSFixedString animEvent;
    BSFixedString targetEvent;
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, const Data& aData) : ActionInput(aePriority, apSource, apAction, apTarget, aData), ActionOutput(), result(0), unk50(0), unk58(0)
    {
        unk40 = _mm_setzero_si128();
    }
    virtual ~BGSActionData() {}
    uint32_t result;
    uint8_t unk3c[4];
    __m128i unk40;
    uint32_t unk50;
    uint8_t unk54[4];
    uint32_t unk58;
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, const Data& aData) : BGSActionData(aePriority, apSource, apAction, apTarget, aData) {}
    virtual ~TESActionData() {}
};

struct ActionGlobals
{
    uint8_t unk00[0x20];
    BGSAction* actions[64];
};

extern uint32_t DAT_1438cce04;
extern void* DAT_1458ceba8;
class ActorEquipManager
{
public:
    bool EquipSpell(Actor*, SpellItem*, const BGSEquipSlot*);
};
extern ActorEquipManager* DAT_1459d75c8;
extern uint8_t* DAT_1459d64c8;
extern float DAT_14371b948;
extern float DAT_143741b34;
extern float DAT_142c4b1a0;
extern float DAT_14371c2f0;
extern float DAT_142c48d60;


void FUN_140e35d50(AIProcess* pProcess, bool reset);
void FUN_140e378f0(AIProcess* pProcess, bool reset);
void FUN_140e47490(AIProcess* pProcess, bool reset);
void FUN_1407170e0(BGSProcessContext* ctx);
void FUN_140717100(BGSProcessContext* ctx);
ProcedureParam* FUN_1406c09e0(const void* settings, int id, void* key);
int FUN_140729520(void* picker);
MagicItem* FUN_140729530(void* picker);
int FUN_140729550(void* picker);
uint32_t* FUN_1407293f0(void* picker, uint32_t* out, TargetPair* pair);
// Q14: mark handle lookup as noalias so cached object loads survive the call as in the game
__declspec(noalias) void FUN_14000ac90(uint32_t* handle, NiPointer<TESObjectREFR>& out);
void FUN_14000ab60(uint32_t* handle, NiPointer<TESObjectREFR>& out);
int FUN_14071e420(MagicItem* item);
uint32_t* FUN_140411410(Actor* pActor, uint32_t* out);
void FUN_140e2a2a0(AIProcess* pProcess, Actor* pActor, uint32_t* handle);
ActionTable* FUN_1406bf130();
void FUN_141b10830(HashKey* key, void* name, int flags);
void FUN_140702750(AttackAction* action, IAIWorldLocation* location);
void FUN_140702790(AttackAction* action, BGSProcessContext* ctx, int flags);
BGSEquipSlot* FUN_140e11710(Actor* pActor, int aeCastingSource);
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
struct BSReadLockGuard {
    void* pLock;
    BSReadLockGuard(void* p) : pLock(p) { FUN_141b10930(pLock); }
    ~BSReadLockGuard() { if (pLock) FUN_141b10bf0(pLock); }
};
int FUN_14071eb10(ItemQuery* query, InventoryEntry* entry);
void* FUN_1404011f0(Actor* pActor);
void* FUN_1401a5f80();
void FUN_14070e340(void* inventory, InventoryVisitor* visitor);
void FUN_140e110f0(Actor* pActor, int kind, bool bDual, int* failure);

void FUN_1402f7b50(RefPtr* out, MagicItem* item, int flags);
bool FUN_140e1bcd0(void* manager, Actor* pActor, RefPtr* item, void* slot, int count, BGSEquipSlot* pSlot, bool a, bool b, bool c, bool d, bool e);

float FUN_14040f6f0(Actor* pActor, TESObjectREFR* target, int a, int b, bool c);
void FUN_14070e3d0(void* list, CoverVisitRef* visit);
bool FUN_140e138d0(Actor* pActor, TESObjectREFR* target);

float FUN_141b12e50(float low, float high);

ActionGlobals* FUN_14006b2a0();
bool FUN_140f1e880(TESActionData* actionData);

void FUN_140dafed0(Actor* pActor);

// Q14: our own helper for the random hold/pause time between two procedure parameters (order of the swap as in the game)
static inline float RandomRange(float low, float high)
{
    if (low > high) {
        float swap = high;
        high = low;
        low = swap;
    }
    float value = FUN_141b12e50(low, high);
    float result = DAT_142c4b1a0;
    if (value >= result)
        result = value;
    return result;
}

// src: PC_PDB_2019 0x14070bc90
void BGSProcedureUseMagic::ProcessHigh(BGSProcessContext& arContext) const
{
    Actor* pActor = arContext.rParams.pActor;
    bool bDualCast = false;
    AIProcess* pProcess = pActor->pProcess;
    NiPointer<TESObjectREFR> sptarget;
    if (!pProcess)
        return;
    UseMagicExecState* pExecState = &arContext.rExecState;
    uint32_t handle1;
    uint32_t handle2;
    uint32_t handle3;
    uint32_t handle4;
    InventoryVisitor visitor;
    RefPtr spmagicItemRef;
    TargetPair targetContext;
    if (pExecState->phase != 4 && pExecState->state != 0)
        FUN_140e35d50(pProcess, false);
    FUN_140e378f0(pProcess, true);
    FUN_140e47490(pProcess, true);
    int life = pActor->state.GetLifeState();
    if (life == 3 || life == 7) {
        pActor->ResetCombat();
        goto finish;
    }
    {
        void* key = arContext.rParams.key;
        IAIWorldLocation* pLocation = pExecState->pLocation;
        if (!pLocation || !pLocation->IsReady()) {
            Reset(arContext);
            pLocation = pExecState->pLocation;
        }
        if (!pLocation || !pLocation->IsReady()) {
            FUN_140717100(&arContext);
            goto finish;
        }
        if (pExecState->shots <= 0 && (pExecState->phase != 4 || pExecState->timer <= 0.0f)) {
            FUN_1407170e0(&arContext);
            goto finish;
        }
        if (!pExecState->item) {
            if (!pExecState->itemKind) {
                void* picker = FUN_1406c09e0(&parameters, 1, key)->object;
                MagicItem* item = 0;
                switch (FUN_140729520(picker)) {
                case 1: {
                    MagicItem* p = FUN_140729530(picker);
                    if (p && p->IsUsable())
                        item = p;
                    else
                        goto picked;
                    break;
                }
                case 2:
                    pExecState->item = 0;
                    pExecState->itemKind = FUN_140729550(picker);
                    goto picked;
                default: {
                    targetContext.source = arContext.rParams.source;
                    targetContext.pActor = pActor;
                    uint32_t* h = FUN_1407293f0(picker, &handle1, &targetContext);
                    NiPointer<TESObjectREFR> spRef;
                    FUN_14000ac90(h, spRef);
                    if (spRef) {
                        TESObjectREFR* r = spRef;
                        if (r->IsUsable())
                            item = r->baseObject;
                    }
                    break;
                }
                }
                if (item) {
                    pExecState->item = item;
                    pExecState->itemKind = FUN_14071e420(item);
                }
            picked:;
            }
            if (!pExecState->item && !pExecState->itemKind) {
                FUN_140717100(&arContext);
                goto finish;
            }
        }

        const void* settings;
        BGSEquipSlot* pRightSlot;
        BGSEquipSlot* pLeftSlot;
        uint8_t bCanFallback;
        NiPointer<TESObjectREFR> spTargetRef;
        FUN_14000ab60(&pExecState->targetHandle, spTargetRef);
        if (!spTargetRef) {
            TargetPair targContext;
            targContext.source = arContext.rParams.source;
            targContext.pActor = pActor;
            Picker* picker = static_cast<Picker*>(FUN_1406c09e0(&parameters, 2, key));
            pExecState->level = *FUN_140411410(pActor, &handle2);
            pExecState->targetHandle = *picker->Pick(&handle4, &targContext);
            while (pExecState->targetHandle == DAT_1438cce04 && picker->HasMore()) {
                picker->Advance();
                pExecState->targetHandle = *picker->Pick(&handle3, &targContext);
            }
            FUN_14000ab60(&pExecState->targetHandle, spTargetRef);
            if (!spTargetRef) {
                FUN_140717100(&arContext);
                goto done_early;
            }
        }
        {
            uint32_t handle = pExecState->targetHandle;
            FUN_140e2a2a0(pProcess, pActor, &handle);
        }
        if (pLocation->IsValidFor(pActor) && pLocation->IsValidFor(spTargetRef) && spTargetRef) {
            sptarget = spTargetRef;
        }
        if (pLocation->IsReached(pActor)) {
            pExecState->state = 3;
        } else {
            if (!pExecState->action) {
                AttackAction* action = 0;
                ActionTable* table = FUN_1406bf130();
                HashKey hashKey;
                FUN_141b10830(&hashKey, DAT_1458ceba8, 0);
                if (table->entries) {
                    ActionEntry* entry = &table->entries[(table->capacity - 1) & hashKey.hash];
                    if (entry && entry->next) {
                        // Q14: keep explicit found temporary so loop-exit null check matches the game
                        ActionEntry* found = 0;
                        do {
                            if (entry->key == DAT_1458ceba8) { found = entry; break; }
                            entry = entry->next;
                        } while (entry && entry != table->sentinel);
                        entry = found;
                        if (entry && entry->value)
                            action = entry->value->Create();
                    }
                }
                pExecState->action = action;
                FUN_140702750(action, pLocation);
            }
            if (pExecState->action)
                FUN_140702790(pExecState->action, &arContext, 0);
            pExecState->state = 0;
        }

        settings = &parameters;
        {
            void* ammoKey = arContext.rParams.key;
            ProcedureParam* ammo = FUN_1406c09e0(settings, 10, ammoKey);
            bDualCast = ammo ? ((ammo->flags >> 1) & 1) != 0 : false;
        }
        pRightSlot = FUN_140e11710(pActor, 1);
        pLeftSlot = FUN_140e11710(pActor, 0);
        bCanFallback = 1;
        if (!pExecState->item) {
            int kind = pExecState->itemKind;
            if ((uint32_t)(kind - 0x15) > 3) { bCanFallback = 0; } else {
                ItemQuery findObj;
                findObj.kind = kind;
                findObj.result = 0;
                findObj.count = 0;
                Inventory* inventory = pActor->inventory;
                if (inventory) {
                    BSReadLockGuard guard(inventory->lock);
                    EntryIterator it(inventory->entryCount == 0 ? 0 : inventory->entries);
                    EntryIterator end(inventory->entryCount == 0 ? 0 : inventory->entries + inventory->entryCount);
                    for (; it != end; ++it) {
                        if (FUN_14071eb10(&findObj, it.ptr) != 1)
                            break;
                    }
                } else {
                    void* container = FUN_1404011f0(pActor);
                    if (container) {
                        visitor.filter = FUN_1401a5f80();
                        visitor.query = &findObj;
                        FUN_14070e340(container, &visitor);
                    }
                }
                MagicItem* found = findObj.result;
                if (found && found->IsUsable()) {
                    pExecState->item = found;
                } else {
                    int failure = 0;
                    FUN_140e110f0(pActor, kind, bDualCast, &failure);
                    pExecState->item = pProcess->GetCurrentPackageSpell();
                    if (!pExecState->item || failure)
                        pExecState->failure = failure;
                }
            }
        }

        {
            int iActionIndex = 0x27;
            MagicItem* item = pExecState->item;
            bool bEquipped = false;
            MagicCaster* pCaster = 0;
            if (item) {
                int type = item->GetSpellType();
                BGSEquipSlot* pSlot = pRightSlot;
                SpellItem* pSpell = 0;
                bool unarmed = type == 0;
                if (!unarmed && type != 13) {
                    bDualCast = false;
                    pCaster = pActor->GetMagicCaster(pRightSlot);
                } else {
                    pSpell = static_cast<SpellItem*>(pExecState->item);
                    if (bDualCast && (!unarmed || pSpell->holder.GetList(0)->count <= 1)) {
                        bDualCast = false;
                    }
                    if (pSpell->holder.GetList(0) == pLeftSlot) {
                        pSlot = pLeftSlot;
                        iActionIndex = 0x23;
                    } else if (bDualCast) {
                        iActionIndex = 0x23;
                    }
                    if (bDualCast)
                        pCaster = pActor->GetEquipped(0);
                    else
                        pCaster = pActor->GetMagicCaster(pSlot);
                }
                pExecState->slot = pCaster->GetSlot();
                pCaster->SetDrawn(bDualCast);
                if (bDualCast) {
                    MagicItem* current = pExecState->item;
                    bEquipped = current == pProcess->GetEquippedItem(pLeftSlot).pObject;
                    current = pExecState->item;
                    bool bEquippedRight = current == pProcess->GetEquippedItem(pRightSlot).pObject;
                    if (bEquipped)
                        goto equipped;
                    if (!bEquippedRight) {
                        bEquipped = false;
                    } else {
                        iActionIndex = 0x27;
                        goto equipped;
                    }
                } else {
                    MagicItem* current = pExecState->item;
                    bEquipped = current == pProcess->GetEquippedItem(pSlot).pObject;
                    if (bEquipped)
                        goto equipped;
                }
                {
                    bool ok = true;
                    if (pSpell) {
                        if (bDualCast) {
                            if (pSpell->IsThrown()) {
                                ok = DAT_1459d75c8->EquipSpell(pActor, pSpell, 0);
                            } else {
                                BGSEquipSlot* list = pSpell->holder.GetList(0);
                                for (uint32_t i = 0; i < list->count; ++i) {
                                    BGSEquipSlot* s = list->items[i];
                                    if (!DAT_1459d75c8->EquipSpell(pActor, pSpell, s))
                                        ok = false;
                                }
                            }
                        } else {
                            ok = DAT_1459d75c8->EquipSpell(pActor, pSpell, pSlot);
                        }
                    } else {
                        FUN_1402f7b50(&spmagicItemRef, pExecState->item, 0);
                        ok = FUN_140e1bcd0(DAT_1459d75c8, pActor, &spmagicItemRef, 0, 1, pRightSlot, true, false, true, false, false);
                        spmagicItemRef.Release();
                    }
                    if (ok)
                        pExecState->phase = 1;
                }
            }
            if (!bEquipped) {
                if (!bCanFallback)
                    FUN_140717100(&arContext);
                else
                    pExecState->phase = 1;
                goto done;
            }
            equipped:;

            if ((int)pActor->state.nWeaponState < 3) {
                pActor->SetAlert(true);
                goto done_early;
            }
            // Q14: empty if arm preserves the cold-branch layout for phase = 0
            if (pExecState->item) {
            } else {
                pExecState->phase = 0;
                goto done_early;
            }
            uint8_t useCover = (FUN_1406c09e0(settings, 3, key)->flags >> 1) & 1;
            if (pExecState->sight && !pExecState->sight->CanSee(spTargetRef))
                pExecState->state = 1;
            if (sptarget && sptarget != pActor) {
                if (!pProcess->AimAtTarget(pActor, spTargetRef, 0, DAT_143741b34 * DAT_14371b948, kAimLocation))
                    pExecState->state = 2;
            }
            if (useCover) {
                float distance = FUN_14040f6f0(pActor, spTargetRef, 0, 0, true);
                uint8_t* lock = DAT_1459d64c8 + 0xe0;
                CoverVisit visit;
                visit.pActor = pActor;
                visit.target = &spTargetRef;
                visit.distance = &distance;
                visit.pExecState = pExecState;
                BSReadLockGuard guard(lock);
                CoverVisitRef visitRef;
                visitRef.visit = &visit;
                FUN_14070e3d0(lock + 0x10, &visitRef);
            }

            switch (pExecState->phase) {
            case 1:
                if ((int)pActor->state.nWeaponState >= 3)
                    pExecState->phase = 2;
                else
                    pActor->SetAlert(true);
                break;
            case 2:
                if (pExecState->state != 3)
                    break;
                pExecState->failure = 0;
                if (spTargetRef) {
                    bool started;
                    if (bDualCast) {
                        started = FUN_140e138d0(pActor, spTargetRef);
                    } else {
                        pCaster->Refresh();
                        started = pCaster->CastSpell(pExecState->item, spTargetRef, false);
                    }
                    if (started) {
                        pExecState->timer = pExecState->item->GetDrawTime();
                        ProcedureParam* low = FUN_1406c09e0(settings, 4, key);
                        ProcedureParam* high = FUN_1406c09e0(settings, 5, key);
                        float wait = RandomRange(high->value, low->value);
                        pExecState->phase = 3;
                        pExecState->timer = wait + pExecState->timer;
                        break;
                    }
                }
                pExecState->failure = 0;
                break;
            case 3: {
                int state = pCaster->kind;
                if (state == 6 || (uint32_t)(state - 1) <= 3) {
                    pExecState->timer = pExecState->timer - arContext.rParams.delta;
                    pCaster->Refresh();
                    if (pExecState->state == 3 && pExecState->timer <= 0.0f) {
                        if (pExecState->item->GetFireMode() == 2) {
                            --pExecState->shots;
                            pCaster->InterruptCast(false);
                            pExecState->phase = 5;
                        } else if (state == 3) {
                            ActionGlobals* globals = FUN_14006b2a0();
                            // Q14: pass zero-initialized Data through a const reference to match stack slot coloring and zero store
                            ActionInput::Data data0 = { 0 };
                            const ActionInput::Data& rd = data0;
                            TESActionData action((ActionInput::ACTIONPRIORITY)(state - 1), pActor, globals->actions[iActionIndex], 0, rd);
                            if (FUN_140f1e880(&action))
                                pExecState->phase = 6;
                        }
                    }
                    break;
                } else if (state != 0 && (uint32_t)(state - 7) > 2) {
                    break;
                }
                pCaster->InterruptCast(false); pExecState->phase = 1; break;
            }
            case 6: {
                int state = pCaster->kind;
                if (state != 3 && state != 4 && state != 6) {
                    pCaster->InterruptCast(false);
                    pExecState->phase = 1;
                }
                break;
            }
            case 5: {
                pExecState->phase = 4;
                ProcedureParam* low = FUN_1406c09e0(settings, 6, key);
                ProcedureParam* high = FUN_1406c09e0(settings, 7, key);
                pExecState->timer = RandomRange(low->value, high->value);
                break;
            }
            case 4:
                pExecState->timer = pExecState->timer - arContext.rParams.delta;
                if (pExecState->timer > 0.0f)
                    break;
                if (pCaster->pending)
                    break;
                pExecState->phase = 2;
                break;
            }
        }
    // Q14: paired exit labels preserve the compiler's common-tail-merge predecessor order for switch exits
    done_early:;
    done:;
    }
finish:
    {
        Actor* hit = 0;
        if (sptarget) {
            if (sptarget != pActor) {
                pActor->SetLookAtTarget(sptarget->location, DAT_14371c2f0 * DAT_143741b34, DAT_142c48d60, DAT_142c48d60);
                pProcess->AimAtTarget(pActor, sptarget, 0, DAT_143741b34 * DAT_14371b948, kAimLocation);
            } else {
                FUN_140dafed0(pActor);
            }
            hit = TESObjectREFR_AsActor(sptarget);
        } else {
            FUN_140dafed0(pActor);
        }
        // Q14: the head-track target is passed through a conditionally built smart pointer (the game's two destruction flags)
        pProcess->SetProcedureHeadTrackTarget(pActor, hit ? sptarget : NiPointer<TESObjectREFR>());
    }
}
}   // namespace f4m_14070bc90
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
