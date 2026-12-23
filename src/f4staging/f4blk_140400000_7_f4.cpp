// src/f4staging/f4blk_140400000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140407d80
namespace f4m_140407d80 {
// Refreshes a placed reference after its 3D or state changed: re-registers it
// with the managers, updates the 3D, and for actors re-runs their setup.

class ParentCell
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void V68(); virtual void V69();
    virtual void V70(); virtual void V71(); virtual void V72(); virtual void V73(); virtual void V74();
    virtual void V75(); virtual void V76(); virtual void V77(); virtual void V78(); virtual void V79();
    virtual bool IsLoaded();     // slot 80

    uint64_t unk08;
    uint32_t flags;              // +0x10
    uint32_t unk14;
    uint16_t unk18;
    uint8_t  formType;           // +0x1a
};

class BaseForm
{
public:
    virtual void V00();
    uint64_t unk08;
    uint32_t flags;              // +0x10
};

struct LoadedData
{
    uint64_t unk00;
    void*    root;               // +0x08
    uint64_t unk10[2];
    uint8_t  flags;              // +0x20
};

struct ExtraLock
{
    uint32_t unk00[2];
};

struct ExtraList
{
    uint64_t  unk00;
    uint64_t  data[3];           // +0x08
    ExtraLock lock;              // +0x20
};

class HandleObject
{
public:
    virtual void V00();
    virtual void DeleteThis();
    long refCount;               // +0x08
};

class AIProcess
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void SetState(uint32_t state);   // slot 35
    virtual int32_t GetState();              // slot 36
};

class ScriptHolder
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void Refresh(bool full);         // slot 45
};

class ObjectRef
{
public:
    virtual void V000(); virtual void V001(); virtual void V002(); virtual void V003(); virtual void V004();
    virtual void V005(); virtual void V006(); virtual void V007(); virtual void V008(); virtual void V009();
    virtual void V010(); virtual void V011(); virtual void V012(); virtual void V013(); virtual void V014();
    virtual void V015(); virtual void V016(); virtual void V017(); virtual void V018(); virtual void V019();
    virtual void V020(); virtual void V021(); virtual void V022(); virtual void V023(); virtual void V024();
    virtual void V025(); virtual void V026(); virtual void V027(); virtual void V028(); virtual void V029();
    virtual void V030(); virtual void V031(); virtual void V032(); virtual void V033(); virtual void V034();
    virtual void V035(); virtual void V036(); virtual void V037(); virtual void V038(); virtual void V039();
    virtual void V040(); virtual void V041(); virtual void V042(); virtual void V043(); virtual void V044();
    virtual void V045(); virtual void V046(); virtual void V047(); virtual void V048(); virtual void V049();
    virtual void V050(); virtual void V051(); virtual void V052(); virtual void V053(); virtual void V054();
    virtual void V055(); virtual void V056(); virtual void V057(); virtual void V058(); virtual void V059();
    virtual void V060(); virtual void V061(); virtual void V062(); virtual void V063(); virtual void V064();
    virtual void V065(); virtual void V066(); virtual void V067(); virtual void V068(); virtual void V069();
    virtual void V070(); virtual void V071(); virtual void V072(); virtual void V073(); virtual void V074();
    virtual void V075(); virtual void V076(); virtual void V077(); virtual void V078(); virtual void V079();
    virtual void V080(); virtual void V081(); virtual void V082(); virtual void V083(); virtual void V084();
    virtual void V085(); virtual void V086(); virtual void V087(); virtual void V088(); virtual void V089();
    virtual void V090(); virtual void V091(); virtual void V092(); virtual void V093(); virtual void V094();
    virtual void V095(); virtual void V096(); virtual void V097(); virtual void V098(); virtual void V099();
    virtual void V100(); virtual void V101(); virtual void V102(); virtual void V103(); virtual void V104();
    virtual void V105(); virtual void V106(); virtual void V107(); virtual void V108(); virtual void V109();
    virtual void V110(); virtual void V111(); virtual void V112(); virtual void V113(); virtual void V114();
    virtual void V115(); virtual void V116(); virtual void V117(); virtual void V118(); virtual void V119();
    virtual void V120(); virtual void V121(); virtual void V122(); virtual void V123(); virtual void V124();
    virtual void V125(); virtual void V126(); virtual void V127(); virtual void V128(); virtual void V129();
    virtual void V130(); virtual void V131(); virtual void V132();
    virtual void Update3DPosition();         // slot 133
    virtual void V134(); virtual void V135(); virtual void V136(); virtual void V137(); virtual void V138();
    virtual void V139();
    virtual ScriptHolder* GetScriptHolder(); // slot 140

    uint64_t     unk08;
    uint32_t     flags;          // +0x10
    uint32_t     unk14;
    uint16_t     unk18;
    uint8_t      formType;       // +0x1a
    uint8_t      unk1b[5];
    HandleObject handle;         // +0x20
    uint64_t     unk30[17];
    BaseForm*    baseForm;       // +0xb8
    uint64_t     unkc0[4];
    ParentCell*  parentCell;     // +0xe0
    uint64_t     unke8;
    LoadedData*  loadedData;     // +0xf0
    uint64_t     unkf8;
    ExtraList*   extraList;      // +0x100
    uint64_t     unk108[4];
    AIProcess    process;        // +0x128
    uint64_t     unk130[58];
    void*        combatGroup;    // +0x300
};

struct AnimUpdate
{
    float    time;
    void*    unk08;
    uint64_t unk10;
    uint32_t unk18;
};

class RefManager
{
public:
    bool FUN_1400e4680(ObjectRef* ref);
    void FUN_1400e3d80(ObjectRef* ref, uint32_t cellIndex, bool add);
};

class ActorManager
{
public:
    void FUN_140f09940(ObjectRef* actor);
};

class CellGrid
{
public:
    uint32_t FUN_1400f8b00(BaseForm* base, uint32_t unused);
};

struct SettingsBlock
{
    uint8_t  unk000[0x360];
    uint32_t flags;              // +0x360
};

extern __declspec(thread) ObjectRef* DAT_146a8c720;
extern __declspec(thread) void* DAT_146a8c718;
extern bool DAT_14378f110;
extern bool DAT_14378f0f8;
extern ParentCell* DAT_1459d6f08;
extern ParentCell* DAT_1459d6f00;
extern ParentCell* DAT_1459d6ef8;
extern ParentCell* DAT_1459d6f10;
extern RefManager* DAT_1458cee90;
extern ActorManager* DAT_1458cee98;
extern CellGrid* DAT_145aa4288;
extern SettingsBlock* DAT_145a73360;

bool FUN_1403b5990(BaseForm* base, ObjectRef* ref);
void FUN_140d9a170(ObjectRef* actor);
void FUN_141b10930(ExtraLock* lock);
void FUN_141b10bf0(ExtraLock* lock);
bool FUN_140080710(uint64_t* data, uint8_t type);
void FUN_1403f7790(ObjectRef* ref, bool force);
void FUN_141ba3be0(void* root, AnimUpdate* update);
bool FUN_1401f2f30(ObjectRef* ref);
void FUN_140d9ea70(ObjectRef* actor);
void FUN_140d9d510(ObjectRef* actor);
void FUN_140095dc0(ExtraList* extra, ObjectRef* ref);
void FUN_140d98da0(ObjectRef* actor);
void FUN_140d9e6b0(ObjectRef* actor);
bool FUN_140d71a40(ObjectRef* actor);
bool FUN_140e74980(void* group, uint32_t mask);
void FUN_140daeec0(ObjectRef* actor);
void FUN_140e28d10(void* group, ObjectRef* actor);
bool FUN_140dac6c0(ObjectRef* actor);
void FUN_140dac770(ObjectRef* actor, uint32_t state);
void* FUN_140093a10(ExtraList* extra);

struct ReadLocker
{
    explicit ReadLocker(ExtraLock* l) : lock(l) { FUN_141b10930(l); }
    ~ReadLocker() { if (lock) FUN_141b10bf0(lock); }
    ExtraLock* lock;
};

static inline bool HasExtra(ExtraList* extra, uint8_t type)
{
    ReadLocker guard(&extra->lock);
    return FUN_140080710(extra->data, type);
}

static inline void* Get3D(ObjectRef* ref)
{
    void* root = 0;
    if (ref == DAT_146a8c720)
        root = DAT_146a8c718;
    else if (ref->loadedData)
        root = ref->loadedData->root;
    return root;
}

static inline bool IsFullyLoaded(ObjectRef* ref)
{
    if (!ref->loadedData)
        return false;
    return (bool)(ref->loadedData->flags & 1);
}

static inline ObjectRef* AsActor(ObjectRef* ref)
{
    return ref->formType == 0x41 ? ref : 0;
}

static inline bool IsDisabledActor(ObjectRef* ref)
{
    ObjectRef* actor = AsActor(ref);
    if (!actor)
        return false;
    return (bool)((ref->flags >> 9) & 1);
}

void FUN_140407d80(ObjectRef* ref)
{
    bool skip = false;
    if (!DAT_14378f110 && ref->parentCell && ref->parentCell->IsLoaded()) {
        ParentCell* cell = ref->parentCell;
        if (cell && cell->formType != 0x22 && cell != DAT_1459d6f08 && cell != DAT_1459d6f00 && cell != DAT_1459d6ef8
            && cell != DAT_1459d6f10)
            skip = true;
    }

    void* root = Get3D(ref);
    if (!root || (ref->flags & 0x80000)) {
        if (!DAT_1458cee90->FUN_1400e4680(ref) && !(bool)((ref->flags >> 5) & 1) && !skip
            && FUN_1403b5990(ref->baseForm, ref)) {
            ObjectRef* actor = AsActor(ref);
            if (actor && !IsDisabledActor(actor)) {
                FUN_140d9a170(actor);
                DAT_1458cee98->FUN_140f09940(actor);
            }
            RefManager* manager = DAT_1458cee90;
            manager->FUN_1400e3d80(ref, DAT_145aa4288->FUN_1400f8b00(ref->baseForm, 0), true);
        }
    }

    if (Get3D(ref)) {
        bool has = HasExtra(ref->extraList, 0x3c);
        if (!has)
            FUN_1403f7790(ref, false);

        AnimUpdate update;
        update.time = 0.0f;
        update.unk08 = 0;
        update.unk10 = 0;
        update.unk18 = 0;
        FUN_141ba3be0(Get3D(ref), &update);

        if (!FUN_1401f2f30(ref))
            ref->Update3DPosition();

        ObjectRef* actor = AsActor(ref);
        if (actor) {
            _InterlockedIncrement(&actor->handle.refCount);
            if (IsFullyLoaded(ref)) {
                FUN_140d9ea70(actor);
                FUN_140d9d510(actor);
                FUN_140095dc0(ref->extraList, ref);
                FUN_140d98da0(actor);
                FUN_140d9e6b0(actor);
            }
            if (FUN_140d71a40(actor) && actor->combatGroup && ref->baseForm
                && (bool)((ref->baseForm->flags >> 13) & 1)
                && !(bool)((DAT_145a73360->flags >> 1) & 1)
                && !FUN_140e74980(actor->combatGroup, 0x80)) {
                int32_t state = actor->process.GetState();
                if (state != 3 && state != 7) {
                    actor->process.SetState(0);
                    FUN_140daeec0(actor);
                    FUN_140e28d10(actor->combatGroup, actor);
                    if (!FUN_140dac6c0(actor))
                        FUN_140dac770(actor, 2);
                }
            }
            HandleObject* handle = &actor->handle;
            if ((_InterlockedDecrement(&handle->refCount) & 0x3ff) == 0)
                handle->DeleteThis();
        } else if (ref->loadedData && (ref->loadedData->flags & 1)) {
            FUN_140095dc0(ref->extraList, ref);
        }
    } else if (FUN_140093a10(ref->extraList)) {
        ref->Update3DPosition();
    }

    if (ref->parentCell && ref->parentCell->IsLoaded()) {
        ParentCell* cell = ref->parentCell;
        if (cell && cell->formType != 0x22 && ref->GetScriptHolder())
            ref->GetScriptHolder()->Refresh(!DAT_14378f0f8);
    }
}
}   // namespace f4m_140407d80
