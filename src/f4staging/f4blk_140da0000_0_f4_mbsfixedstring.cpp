// src/f4staging/f4blk_140da0000_0_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "AIProcess.h"

// @f4 0x140da0660
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("VF")
namespace f4m_140da0660 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

template<class F> struct PtrTo { typedef F* T; };
#define VF(F, p, o) (*(PtrTo<F>::T)(*(uint8_t**)(p) + (o)))

struct RefObj { virtual void Delete(uint32_t flag); long refCount; };

class BSExtraData;
class BaseExtraList;
class ExtraDataList {
public:
    uint8_t pad00[0x08];
    uint8_t extraData[0x18];
    BSReadWriteLock lock;
};

class bhkWorld {
public:
    uint8_t pad00[0x60];
    void* spWorldNP;
};

class TESObjectCELL { public: bhkWorld* GetHavokWorld(); };
BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* list);

class BGSLoadFormBuffer {
public:
    void* vftable;
    uint8_t pad08[0x38];
    uint32_t uiChangeFlags;
};

struct TESRace {
    uint8_t pad00[0x1a0];
    uint32_t uiFlags;
};

class TESPackage {
public:
    uint8_t pad00[0x2a];
    uint16_t usPackFlags;
};

struct TESNPC {
    uint8_t pad00[0x68];
    uint8_t actorBaseData[0x08];
    uint32_t uiTemplateUseFlags;
    uint8_t pad74[0x144];
    TESRace* pRace;
    uint8_t pad1c0[0xe8];
    void* pPowerArmorRef;
    uint8_t pad2b0[0x18];
    void* pCrimeFaction;
};

struct bhkCharacterController {
    uint8_t pad00[0x334];
    uint32_t uiZeroLo;
    uint32_t uiZeroHi;
};

struct ProcessLists {
    uint8_t pad00[0x217];
    uint8_t bFlag217;
};

struct SaveLoadManager {
    uint8_t pad00[0x360];
    uint32_t uiFlags;
};

struct ActorValueSingleton {
    uint8_t pad00[0xc8];
    void* pAV_C8;
    uint8_t padD0[0x38];
    void* pAV_108;
    uint8_t pad110[0x1a0];
    void* pAV_2B0;
};

struct FormBase {
    uint8_t pad00[0x1a];
    uint8_t cFormType;
};

struct ActorStateSub {
    void* vftable;
    uint32_t uiState1;
    uint32_t uiState2;
};

struct SubObj {
    void* vftable;
};

struct ActorValueOwnerSub {
    virtual void Slot00();
    virtual float GetValue(void* av);
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void ModValue(int mod, void* av, float val);
};

class Actor {
public:
    virtual void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad08[0x08];
    uint32_t uiFormFlags;           // +0x010
    uint32_t iFormID;               // +0x014
    uint8_t pad18[0x02];
    uint8_t cFormType;              // +0x01a
    uint8_t pad1b[0x0d];
    uint32_t uiHandleRefCount;      // +0x028
    uint8_t pad2c[0x1c];
    SubObj animGraphHolder;         // +0x048
    uint8_t pad50[0x08];
    ActorValueOwnerSub actorValueOwner; // +0x058
    uint8_t pad60[0x58];
    TESObjectCELL* pParentCell;     // +0x0b8
    uint8_t padC0[0x20];
    TESNPC* pBaseForm;              // +0x0e0
    uint8_t padE8[0x18];
    ExtraDataList* spExtraList;     // +0x100
    uint8_t pad108[0x18];
    uint8_t magicTargetFlags;       // +0x120
    uint8_t pad121[0x07];
    ActorStateSub actorState;       // +0x128
    uint8_t pad138[0x198];
    struct Flags32 { uint32_t v; void Set(uint32_t b) { v |= b; } void Clear(uint32_t b) { v &= ~b; } } m_uFlags; // +0x2d0
    uint8_t pad2d4[0x2c];
    AIProcess* pCurrentProcess;     // +0x300
    uint8_t pad308[0x10];
    void* spMovementController;     // +0x318
    uint8_t pad320[0x08];
    void* pCombatController;        // +0x328
    uint8_t pad330[0x48];
    uint32_t eCriticalStage;        // +0x378
    uint8_t pad37c[0x10];
    uint32_t fVoiceTimer;           // +0x38c
    uint8_t pad390[0x38];
    void* pMagicCastersA[4];        // +0x3c8
    void* pSelectedSpell[4];        // +0x3e8
    void* pCastPowerItems;          // +0x408
    FormBase* pSelectedPower;       // +0x410
    TESRace* pRace;                 // +0x418
    uint8_t pad420[0x1c];
    uint32_t uiFlags;               // +0x43c
    uint8_t pad440[0x38];
    uint32_t iLastSeenTime;         // +0x478
    uint8_t pad47c[0x0c];
    uint8_t bRaceSwitchPending;     // +0x488
    uint8_t cSoundCallBackSet;      // +0x489
};

struct CFilter {
    union { uint32_t raw; struct { uint16_t layer; uint16_t group; } s; };
    CFilter() : raw(0) {}
};
struct ActionDataVal {
    union { float fData; int iData; uint32_t uiData; };
    ActionDataVal(float v = 0.0f) : fData(v) {}
};
struct IdlePair { void* a; void* b; IdlePair() : a(0), b(0) {} };
struct EmptyLambda { uint8_t v; };
struct AdditionFlags { uint8_t m_storage; AdditionFlags(uint8_t x = 0) : m_storage(x) {} };

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern __declspec(thread) uint8_t DAT_146a8d539;

extern void* DAT_1458d0ac0;
extern uint32_t DAT_14371cf88;
extern Actor* DAT_145aa4388;
extern SaveLoadManager* DAT_145a73360;
extern const float DAT_142c4b1a0;
extern const float DAT_142c4b1b8;
extern const float DAT_142d2bb84;
extern ProcessLists* DAT_1458cee98;
extern uint32_t DAT_1438cce04;
extern uint8_t DAT_1458d5010;
extern unsigned long DAT_145b02960;
extern void* DAT_14382a4d0;
extern void* DAT_145ac64f0;
extern void* DAT_1459d7608;
extern uint8_t DAT_145ac6798;

void FUN_1403ef9b0(Actor* a, BGSLoadFormBuffer* ld);
void FUN_140e424b0(AIProcess* p, BGSLoadFormBuffer* ld);
void FUN_14089fe70(void* p, BGSLoadFormBuffer* ld);
uint32_t FUN_140d1db40(void* p);
void* FUN_140405e50(Actor* a);
int FUN_140d8c710(Actor* a);
void FUN_140d9b2c0(Actor* a);
void FUN_140d9a9f0(Actor* a, int v);
float FUN_140d1dae0(void* p);
void FUN_140e291d0(AIProcess* p, float t, int v);
void FUN_140f09940(ProcessLists* m, Actor* a);
void FUN_140f097d0(ProcessLists* m, Actor* a);
void FUN_1400229c0(uint32_t* out, Actor* a);
void FUN_140f03950(ProcessLists* m, uint32_t* h, int lvl);
void FUN_140e34b00(AIProcess* p);
void FUN_140e768d0(AIProcess* p, float v);
void FUN_140e79dc0(AIProcess* p);
void FUN_140dd89d0(AIProcess* p, void* fn);
void FUN_140e7a7d0(AIProcess* p, Actor* a, bool b, int v);
Actor* FUN_140152c90(uint32_t id);
void FUN_140d8c470(Actor* a, int v);
bhkCharacterController* FUN_140e72d50(AIProcess* p);
void FUN_141d98ca0(bhkCharacterController* cc, bhkWorld* w);
void* FUN_140e78eb0(AIProcess* p);
bool FUN_1403f3ae0(Actor* a);
void FUN_1403ee090(Actor* a, int x, int y);
bool FUN_140e72e30(AIProcess* p, RefObj** out);

void FUN_141db5490(RefObj* m, void* obj, uint32_t group);
void* FUN_140080680(void* list, uint8_t type);
bool FUN_140080710(void* list, uint8_t type);
void FUN_1400c1ab0(void* x, void* obj);
bool FUN_140d8a160(Actor* a);
void FUN_140d64280(RefObj* m, bool* v);
void FUN_140dd5440(RefObj* m, struct Ev2* v);
void FUN_141ba3be0(void* obj, void* s);
void FUN_1401e4680(RefObj* m, uint8_t* v);
void FUN_1401e4550(RefObj* m, uint8_t* v);
void FUN_140dd59f0(Actor* a, Actor** fn);
TESPackage* FUN_140e2a710(AIProcess* p);
void FUN_141d6d890(void* w);
void FUN_141d6d8f0(void* w);
void FUN_141d6d8b0(void* w);
void FUN_140dde5d0(void* obj, bhkWorld** fn);
bool FUN_1404099d0(Actor* a, int v);
void* FUN_141c93980(void* obj, uint8_t* name, bool x, bool y);
void FUN_140dde4f0(void* obj, const EmptyLambda& t);
bool FUN_140024370(Actor* a);
void FUN_141d8da50(void* obj, int layer, uint32_t group);
void FUN_141d70e90(void* obj, int mode, bool x, bool y, bool z);
void FUN_140dd5570(RefObj* m, struct Ev2* v);
uint8_t* FUN_141506f20(void* heap, int n);
void FUN_141507190(void* heap, void* p, int n);
bool FUN_140e7a8a0(AIProcess* p);
void FUN_140dde0a0(void* obj, void* fn);
void FUN_1414bdbd0(void* w, void* data, int n, int mode, AdditionFlags x = 0);
void FUN_140dd4f80(RefObj* m, struct EvInt* v);
void FUN_140dd51e0(RefObj* m, uint8_t* v);
void FUN_140dd57d0(RefObj* m, uint8_t* v);
void FUN_140dd56a0(RefObj* m, uint8_t* v);
void FUN_141d70d60(void* obj, bool x, int y);
void FUN_140dd5310(RefObj* m, uint8_t* v);
void FUN_141d70a50(bhkWorld* w, void* obj, bool x, bool y, int z, bool q, void* r);
void FUN_141d8da80(void* obj, int layer, bool x);
void FUN_140e78c70(AIProcess* p, Actor* a);
void FUN_140d5be80(void* m, Actor* a);
void FUN_140d73ea0(Actor* a);
void FUN_140d9e6b0(Actor* a);
uint32_t FUN_140e75330(AIProcess* p);
void FUN_140e0eaa0(Actor* a, bool x, bool y, bool z);
void FUN_140e79a80(AIProcess* p);
ActorValueSingleton* FUN_14006b1f0();
void FUN_140ca6040(Actor* a);
void FUN_140d7dfe0(Actor* a);
void FUN_140e79d90(AIProcess* p);
void FUN_140d6e290(Actor* a);
void FUN_140078140(void* p);
void FUN_140e13c90(Actor* a, uint32_t i, int v);
void FUN_140e13e10(Actor* a, int v);
void FUN_140d5db60(void* m, Actor* a);
void FUN_140db7dd0(Actor* a);
void FUN_140e7a830(AIProcess* p, Actor* a);
bool FUN_140e38b20(AIProcess* p, Actor* a);
void FUN_140e38ca0(AIProcess* p, Actor* a);
void* FUN_140411410(Actor* a, uint32_t* out);
bool FUN_140811870(void* m, void* h);
uint8_t FUN_140e785d0(AIProcess* p);
void* FUN_140802cd0();
void* FUN_140802cb0();
void* FUN_140802c30();
bool FUN_140f92190(Actor* a, void* data, bool x);
void FUN_140e785f0(AIProcess* p, uint8_t* v);
uint8_t FUN_140e38ff0(AIProcess* p);
void FUN_140dc4c10(Actor* a, uint8_t v);
void FUN_140f928e0(Actor* a);
void FUN_140d71e60(Actor* a);
void FUN_140f915c0(Actor* a);
void FUN_140f29870(void* p);
bool FUN_140148a20(void* p, uint32_t v);
int FUN_140da3a30(Actor* a, void* x, int v);
bool FUN_1409cc980(Actor* a);
void* FUN_1401e2a30();
int FUN_1403ffea0(Actor* a, void* x, int v, bool b, void* p);
void FUN_1409ccfd0(Actor* a, int x, int y);
bool FUN_1406616d0(Actor* a, void* x);

struct Ev2 { uint8_t a; uint8_t b; };
struct EvInt { int a; uint8_t b; };

void FUN_14016a880(void* input);
class __declspec(novtable) ActionInput_FUN_14016a990 {
public:
    ActionInput_FUN_14016a990(int type, Actor* actor, void* action, void* target, ActionDataVal h);
    ~ActionInput_FUN_14016a990() { FUN_14016a880(this); }
    virtual void Unk00();
    void* f08; void* f10; void* f18; uint32_t f20;
};
struct ActionOutput {
    BSFixedString f00; BSFixedString f08; uint32_t f10; IdlePair f18; uint32_t f28;
    ActionOutput() : f10(0), f18(), f28(0) {}
};
class BGSActionData : public ActionInput_FUN_14016a990, public ActionOutput {
public:
    BGSActionData(int type, Actor* actor, void* action, void* target = 0, ActionDataVal h = 0.0f)
        : ActionInput_FUN_14016a990(type, actor, action, target, h), f58(0) {}
    virtual ~BGSActionData() { }
    uint32_t f58;
};
class TESActionData : public BGSActionData {
public:
    TESActionData(int type, Actor* actor, void* action, void* target = 0, ActionDataVal h = 0.0f) : BGSActionData(type, actor, action, target, h) {}
    virtual ~TESActionData() { }
    void FUN_140f1e880();
};

static inline void Release(RefObj* p) { if (p) { if (_InterlockedDecrement(&p->refCount) == 0) p->Delete(1); } }
template<class V, void (*F)(RefObj*, V*)> static inline void Visit(SubObj* holder, V* v)
{
    RefObj* m = 0;
    if (VF(bool (*)(SubObj*, RefObj**), holder, 0x20)(holder, &m))
        F(m, v);
    Release(m);
}

struct ReadLockGuard {
    BSReadWriteLock* lock;
    ReadLockGuard(BSReadWriteLock* l) : lock(l) { lock->LockForRead(); }
    void Release() { if (lock) lock->UnlockRead(); }
};
static inline void* ExtraGet(ExtraDataList* list, uint8_t type)
{ ReadLockGuard g(&list->lock); void* r = FUN_140080680(&list->extraData, type); g.Release(); return r; }
static inline bool ExtraHas(ExtraDataList* list, uint8_t type)
{ ReadLockGuard g(&list->lock); bool r = FUN_140080710(&list->extraData, type); g.Release(); return r; }

static inline bhkCharacterController* GetController(Actor* a) { AIProcess* p = a->pCurrentProcess; return p ? FUN_140e72d50(p) : 0; }
struct Ctrl { CFilter FUN_141d80640(); };
static inline int State(Actor* a) { ActorStateSub* s = &a->actorState; return VF(int (*)(ActorStateSub*), s, 0x120)(s); }
static inline bool IsDead(Actor* a, bool b) { return VF(bool (*)(Actor*, bool), a, 0x600)(a, b); }

struct LocalArr { void* data; int size; int cap; uint8_t* local; int n; int Cap() const { return cap & 0x3fffffff; } };
static inline void BufFree(void* al, void* p, int n) { VF(void (*)(void*, void*, int), al, 0x20)(al, p, n); }
struct LifoHeap { void* v; void* f08; int slab; uint8_t* cur; uint8_t* end; uint8_t* first; };
struct ArrFn { bhkWorld* w; bool b40; bool b41; LocalArr* arr; };
struct NiUpdateData {
    float fTime; void* pCamera; uint32_t Flags; uint32_t RenderObjects; uint32_t FadeNodeDepth;
    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};
struct LifeFn { Actor* a; bool* pb; };

static inline int Level(Actor* a) { AIProcess* p = a->pCurrentProcess; return p ? p->ucProcessLevel : -1; }

// src: PC_PDB_2019 0x140da0660
void Actor::FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Actor* a = this;
    BGSLoadFormBuffer* ld = apLoadGameBuffer;
    FUN_1403ef9b0(a, ld);
    AIProcess* proc = a->pCurrentProcess;
    if (proc) {
        FUN_140e424b0(proc, ld);
        if (a->pCombatController) {
            FUN_14089fe70(a->pCombatController, ld);
            if (a->iLastSeenTime != 0) {
                uint32_t wait = DAT_14371cf88;
                if (FUN_140d1db40(DAT_1458d0ac0) > a->iLastSeenTime + wait)
                    VF(void (*)(Actor*), a, 0x800)(a);
            }
        }
        uint32_t fl = a->uiFormFlags;
        if ((bool)((fl >> 11) & 1) || (bool)((fl >> 5) & 1)) {
            int lvl = Level(a);
            uint32_t h;
            if ((a->uiHandleRefCount & 0x3ff) == 0) h = DAT_1438cce04;
            else FUN_1400229c0(&h, a);
            FUN_140f03950(DAT_1458cee98, &h, lvl);
            AIProcess* p = a->pCurrentProcess;
            if (p) {
                FUN_140e34b00(p);
                MemoryManager::Instance().Deallocate(p, false);
            }
            a->pCurrentProcess = 0;
        } else if (!FUN_140405e50(a) && a != DAT_145aa4388) {
            if (Level(a) == 0 || Level(a) == 1) {
                int r = FUN_140d8c710(a);
                if ((uint32_t)(r - 2) <= 1) {
                    if ((bool)((DAT_145a73360->uiFlags >> 1) & 1)) {
                        if (r == 2) FUN_140d9b2c0(a);
                        else FUN_140d9a9f0(a, 0);
                        FUN_140e291d0(a->pCurrentProcess, FUN_140d1dae0(DAT_1458d0ac0) - DAT_142c4b1a0, 0);
                        FUN_140f09940(DAT_1458cee98, a);
                    } else {
                        FUN_140f097d0(DAT_1458cee98, a);
                    }
                }
            }
        }
        if (State(a) == 7) {
            if (a->pCurrentProcess && (bool)((a->uiFlags >> 8) & 1))
                FUN_140e768d0(a->pCurrentProcess, DAT_142c4b1b8);
            else
                a->uiFlags |= 0x20000;
        }
        if (a->pCurrentProcess) {
            if ((bool)((a->uiFlags >> 3) & 1)) FUN_140e79dc0(a->pCurrentProcess);
            bool bdrawn = (int)((a->actorState.uiState2 >> 1) & 7) >= 3;
            LifeFn fn; fn.a = a; fn.pb = &bdrawn;
            FUN_140dd89d0(a->pCurrentProcess, &fn);
            FUN_140e7a7d0(a->pCurrentProcess, a, bdrawn == 0, 2);
        }
    }
    if (!(bool)((a->m_uFlags.v >> 8) & 1)) {
        if (!GetSayToTopicInfoExtraData(a->spExtraList)) {
            Actor* f = FUN_140152c90(a->iFormID);
            if (f) {
                Actor* x = f->cFormType == 0x41 ? f : 0;
                if (x) {
                    x->cSoundCallBackSet = 1;
                    x->m_uFlags.Set(0x10000000);
                }
            }
        }
    }
    if ((bool)((DAT_145a73360->uiFlags >> 1) & 1)) {
        uint32_t fl = a->uiFormFlags;
        if (!(bool)((fl >> 11) & 1) && !(bool)((fl >> 5) & 1))
            FUN_140d8c470(a, FUN_140d8c710(a));
    } else if (DAT_1458cee98->bFlag217 != 0) {
        a->uiFlags |= 0x10000000;
    }
    if (IsDead(a, true)) {
        bhkCharacterController* cc = GetController(a);
        if (cc) FUN_141d98ca0(cc, 0);
        void* y = a->pCurrentProcess ? FUN_140e78eb0(a->pCurrentProcess) : 0;
        if (y) VF(void (*)(void*), y, 0x178)(y);
    }
    bool full;
    if (!(bool)((ld->uiChangeFlags >> 2) & 1) && (IsDead(a, true) || (a->actorState.uiState1 & 0x1e0000) == 0x20000))
        full = true;
    else
        full = false;
    bhkCharacterController* cc = GetController(a);
    if (full && FUN_1403f3ae0(a)) {
        if (cc) { cc->uiZeroLo = 0; cc->uiZeroHi = 0; }
        FUN_1403ee090(a, 0, 0);
    }
    VF(void (*)(Actor*), a, 0x950)(a);
    void* obj = FUN_140405e50(a);
    float zero = 0.0f;
    if (obj) {
        if (full) {
            RefObj* sp = 0;
            if (a->pCurrentProcess) {
                if (FUN_140e72e30(a->pCurrentProcess, &sp)) {
                    Ctrl* fc = (Ctrl*)GetController(a);
                    FUN_141db5490(sp, obj, (fc ? fc->FUN_141d80640() : CFilter()).s.group);
                }
            }
            Release(sp);
        }
        void* x98 = ExtraGet(a->spExtraList, 0x98);
        if (x98) FUN_1400c1ab0(x98, obj);
        bool pc = FUN_140d8a160(a);
        if (pc) {
            bool v = false;
            Visit<bool, FUN_140d64280>(&a->animGraphHolder, &v);
        }
        Ev2 e; e.b = pc; e.a = 0;
        Visit<Ev2, FUN_140dd5440>(&a->animGraphHolder, &e);
        NiUpdateData s;
        FUN_141ba3be0(obj, &s);
        if (full) {
            uint8_t v1 = 0;
            Visit<uint8_t, FUN_1401e4680>(&a->animGraphHolder, &v1);
            uint8_t v2 = 0;
            Visit<uint8_t, FUN_1401e4550>(&a->animGraphHolder, &v2);
        }
        Actor* self = a;
        FUN_140dd59f0(a, &self);
    }
    VF(void (*)(Actor*, bool), a, 0x280)(a, true);
    bhkWorld* world;
    if (a->pParentCell && (world = a->pParentCell->GetHavokWorld()) != 0) {
        bool rag = a->pRace ? (bool)((a->pRace->uiFlags >> 18) & 1) : false;
        bool pc = FUN_140d8a160(a);
        TESPackage* q = a->pCurrentProcess ? FUN_140e2a710(a->pCurrentProcess) : 0;
        bool big = (q && (bool)((q->usPackFlags >> 13) & 1)) ? true : false;
        bool keyed = false;
        bool attach = true;
        bool moving = State(a) != 0;
        if (moving || (a->actorState.uiState2 & 1) || (a->actorState.uiState1 & 0x1e00000) == 0xc00000 || big || (rag && !pc)) {
            bool t = true;
            attach = t;
            keyed = t;
            if ((a->actorState.uiState1 & 0x1e00000) == 0xc00000)
                { if (IsDead(a, false)) attach = false; }
        } else if (pc) {
            attach = false;
            keyed = true;
        }
        int mode = 1;
        void* hk;
        if (DAT_146a8d539 == 0) {
            hk = world->spWorldNP;
            if (hk) FUN_141d6d890(hk);
        } else {
            hk = 0;
            mode = 2;
        }
        if (obj) {
            bhkWorld* wfn = world;
            FUN_140dde5d0(obj, &wfn);
            int layer = (State(a) != 0 || rag) ? 0x21 : 8;
            if (pc) layer = !IsDead(a, true) ? 8 : 0x20;
            int motion = pc ? 1 : 2;
            void* extra = FUN_1404099d0(a, 0x1a) ? FUN_141c93980(obj, &DAT_1458d5010, true, true) : 0;
            FUN_140dde4f0(extra, EmptyLambda());
            uint32_t grp;
            if (!FUN_140024370(a)) {
                Ctrl* fc2 = (Ctrl*)GetController(a);
                grp = (fc2 ? fc2->FUN_141d80640() : CFilter()).s.group;
            } else grp = 0;
            FUN_141d8da50(obj, layer, grp);
            FUN_141d70e90(obj, motion, true, false, true);
            if (keyed) {
                Ev2 k; k.b = 0; k.a = moving == 0;
                Visit<Ev2, FUN_140dd5570>(&a->animGraphHolder, &k);
                LocalArr arr;
                arr.data = 0; arr.size = 0; arr.cap = 0x80000000; arr.n = 0x14;
                LifoHeap* heap = (LifoHeap*)TlsGetValue(DAT_145b02960);
                uint8_t* blk = heap->cur;
                uint8_t* next = blk + 0x80;
                if (0x80 <= heap->slab && next <= heap->end) heap->cur = next;
                else blk = FUN_141506f20(heap, 0x80);
                arr.data = blk; arr.local = blk; arr.cap = 0x80000014;
                bool hasX = (a->pCurrentProcess && FUN_140e7a8a0(a->pCurrentProcess)) ? true : false;
                ArrFn fn;
                fn.b41 = hasX;
                fn.arr = &arr; fn.w = world; fn.b40 = moving;
                FUN_140dde0a0(obj, &fn);
                FUN_1414bdbd0(world->spWorldNP, arr.data, arr.size, 2);
                if (pc) {
                    if (!IsDead(a, true)) {
                        EvInt ei; ei.b = 0; ei.a = 2;
                        Visit<EvInt, FUN_140dd4f80>(&a->animGraphHolder, &ei);
                        uint8_t v3 = 0;
                        Visit<uint8_t, FUN_140dd51e0>(&a->animGraphHolder, &v3);
                    }
                    uint8_t v4 = 0;
                    Visit<uint8_t, FUN_140dd57d0>(&a->animGraphHolder, &v4);
                    uint8_t v5 = 0;
                    Visit<uint8_t, FUN_140dd56a0>(&a->animGraphHolder, &v5);
                }
                uint8_t* loc = arr.local;
                arr.size = loc == arr.data ? 0 : arr.size;
                int bytes = (arr.n * 4 + 0x7f) & ~0x7f;
                LifoHeap* heap2 = (LifoHeap*)TlsGetValue(DAT_145b02960);
                int rounded = (bytes + 0xf) & ~0xf;
                if (bytes <= heap2->slab && loc + rounded == heap2->cur && heap2->first != loc) heap2->cur = loc;
                else FUN_141507190(heap2, loc, rounded);
                arr.size = 0;
                if (arr.cap >= 0)
                    BufFree(&DAT_14382a4d0, arr.data, arr.Cap() * 4);
            } else {
                FUN_141d70d60(obj, true, 0);
                uint8_t v6 = 0;
                Visit<uint8_t, FUN_140dd5310>(&a->animGraphHolder, &v6);
            }
            if (extra) {
                FUN_141d70a50(a->pParentCell->GetHavokWorld(), extra, true, false, 0, true, 0);
                FUN_141d70e90(extra, 1, true, true, false);
                FUN_141d8da80(extra, 0x20, true);
            }
        }
        if (cc) FUN_141d98ca0(cc, attach ? world : 0);
        if (hk) {
            if (mode == 0) FUN_141d6d8f0(hk);
            else FUN_141d6d8b0(hk);
        }
    }
    VF(void (*)(Actor*), a, 0x7d8)(a);
    if (State(a) == 7 || (a->actorState.uiState1 & 0x1e0000) == 0x60000 || IsDead(a, false)) {
        if (a->pCurrentProcess) FUN_140e78c70(a->pCurrentProcess, a);
    }
    if (a->eCriticalStage != 0 && VF(void* (*)(Actor*), a, 0x460)(a))
        FUN_140d5be80(DAT_145ac64f0, a);
    FUN_140d73ea0(a);
    FUN_140d9e6b0(a);
    if (a->pCurrentProcess && !FUN_140024370(a)) {
        uint32_t k = (a->actorState.uiState2 >> 18) & 3;
        if (k != 1 && k != 3 && State(a) != 0 && FUN_140e75330(a->pCurrentProcess) == 0xffffffffu)
            FUN_140e0eaa0(a, true, true, true);
    }
    void** it = a->pMagicCastersA;
    for (size_t n = 4; n; --n) {
        if (*it) VF(void (*)(void*, BGSLoadFormBuffer*), *it, 0xd8)(*it, ld);
        ++it;
    }
    if (a->pCurrentProcess) FUN_140e79a80(a->pCurrentProcess);
    VF(void (*)(Actor*), a, 0x868)(a);
    a->pRace = a->pBaseForm->pRace;
    ActorValueSingleton* av = FUN_14006b1f0();
    ActorValueOwnerSub* avo = &a->actorValueOwner;
    if (avo->GetValue(av->pAV_108) > zero)
        a->magicTargetFlags |= 2;
    FUN_140ca6040(a);
    if (!(bool)((DAT_145a73360->uiFlags >> 1) & 1) && !obj)
        FUN_140d7dfe0(a);
    if (ExtraHas(a->spExtraList, 0x92)) a->m_uFlags.Set(8);
    else a->m_uFlags.Clear(8);
    if ((bool)((a->actorState.uiState2 >> 9) & 1) && a->pCurrentProcess)
        FUN_140e79d90(a->pCurrentProcess);
    FUN_140d6e290(a);
    void** slot = a->pSelectedSpell;
    for (uint32_t i = 0; i < 4; ++i) {
        if (*slot && obj) FUN_140078140(*slot);
        else FUN_140e13c90(a, i, 0);
        ++slot;
    }
    FormBase* amm = a->pSelectedPower;
    if (amm) {
        if (obj) { if (amm->cFormType == 0x19) FUN_140078140(amm); }
        else FUN_140e13e10(a, 0);
    }
    if (a->bRaceSwitchPending & 1) FUN_140d5db60(DAT_145ac64f0, a);
    FUN_140db7dd0(a);
    if (a->pCurrentProcess) {
        FUN_140e7a830(a->pCurrentProcess, a);
        if (obj) {
            if (a->pCurrentProcess && FUN_140e38b20(a->pCurrentProcess, a)) {
                FUN_140e38ca0(a->pCurrentProcess, a);
                bool flag = false;
                uint32_t f = a->actorState.uiState2;
                if (!((int)((f >> 1) & 7) >= 3) && !(f & 0xc0000) && !FUN_140d8a160(a)) {
                    void* g = DAT_1459d7608;
                    uint32_t hh;
                    if (!FUN_140811870(g, FUN_140411410(a, &hh))) {
                        SubObj* gh = &a->animGraphHolder;
                        if (!VF(bool (*)(SubObj*, uint8_t*, bool*), gh, 0xa8)(gh, &DAT_145ac6798, &flag) || !flag) {
                            uint8_t st = FUN_140e785d0(a->pCurrentProcess);
                            if (st) {
                                void* act = st == 1 ? FUN_140802cd0() : FUN_140802cb0();
                                bool failed;
                                {
                                    TESActionData d(2, a, act);
                                    failed = !FUN_140f92190(a, &d, true);
                                }
                                if (failed) {
                                    TESActionData d2(2, a, FUN_140802c30());
                                    d2.FUN_140f1e880();
                                }
                            }
                        }
                    }
                }
                uint8_t z = 0;
                FUN_140e785f0(a->pCurrentProcess, &z);
            }
            FUN_140dc4c10(a, FUN_140e38ff0(a->pCurrentProcess));
        }
        FUN_140f928e0(a);
    }
    if ((bool)((a->m_uFlags.v >> 9) & 1)) FUN_140f097d0(DAT_1458cee98, a);
    FUN_140d71e60(a);
    FUN_140f915c0(a);
    if (a->spMovementController) FUN_140f29870(a->spMovementController);
    TESNPC* base = a->pBaseForm;
    if (base && (bool)((base->uiTemplateUseFlags >> 5) & 1) && !FUN_140148a20(&base->actorBaseData, 0xffffffffu)) {
        void* pk = a->pBaseForm->pCrimeFaction;
        if (pk && FUN_140da3a30(a, pk, 0) == -1)
            a->pBaseForm->pCrimeFaction = 0;
    }
    if (FUN_1409cc980(a)) {
        if (FUN_1403ffea0(a, FUN_1401e2a30(), 0x1d, true, 0) == 0 && a->pBaseForm && a->pBaseForm->pPowerArmorRef != 0)
            FUN_1409ccfd0(a, 0, 0);
    }
    a->fVoiceTimer = 0;
    if (VF(uint8_t (*)(BGSLoadFormBuffer*), ld, 8)(ld) < 0x41) {
        if (FUN_1406616d0(a, FUN_14006b1f0()->pAV_C8)) {
            ActorValueSingleton* av2 = FUN_14006b1f0();
            ActorValueOwnerSub* owner = &a->actorValueOwner;
            owner->ModValue(1, av2->pAV_2B0, DAT_142d2bb84);
        }
    }
}
}   // namespace f4m_140da0660
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("VF")
