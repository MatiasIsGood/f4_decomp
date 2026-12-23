// src/f4staging/f4blk_1404f0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1404f7430
namespace f4m_1404f7430 {
struct FUN_1404f7430_Target;

void FUN_140cf1220(FUN_1404f7430_Target* target, int flag);

extern uint8_t DAT_143789b88;
extern FUN_1404f7430_Target* DAT_145a735c8;

// Notifies the global target when the setting is enabled; always reports success.
bool FUN_1404f7430()
{
    if (DAT_143789b88) {
        FUN_140cf1220(DAT_145a735c8, 1);
    }
    return true;
}
}   // namespace f4m_1404f7430

// @f4 0x1404f7460
namespace f4m_1404f7460 {
extern uint8_t DAT_143789ba0;
extern void* DAT_145a735c8;

uint8_t FUN_140cee580(void*, uint32_t);
void FUN_140cf1220(void*, uint32_t);

bool FUN_1404f7460(void*, uint32_t value2)
{
    if (DAT_143789ba0 != 0) {
        if (FUN_140cee580(DAT_145a735c8, value2 | 0xffffffff) != 0) {
            FUN_140cf1220(DAT_145a735c8, 2);
        }
    }
    return true;
}
}   // namespace f4m_1404f7460

// @f4 0x1404f74a0
namespace f4m_1404f74a0 {
extern "C" __declspec(dllimport) int _stricmp(const char*, const char*);

extern char DAT_142c4bb83[];
extern void* DAT_145a735c8;

bool FUN_1404e37d0(void*, void*, void*, void*, void*, void*, void*, char*);
void FUN_140cf0ba0(void*, bool);

bool FUN_1404f74a0(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, void* a8)
{
    char buf[512];
    char* dst = buf;
    const char* src = DAT_142c4bb83;
    char c;
    do
    {
        c = *src++;
        *dst++ = c;
    } while (c != 0);

    if (!FUN_1404e37d0(a1, a2, a8, a3, a4, a5, a6, buf))
    {
        return false;
    }

    if (DAT_145a735c8)
    {
        if (_stricmp(buf, "ms") == 0)
        {
            FUN_140cf0ba0(DAT_145a735c8, true);
            return true;
        }
        FUN_140cf0ba0(DAT_145a735c8, false);
    }
    return true;
}
}   // namespace f4m_1404f74a0

// @f4 0x1404f7560
namespace f4m_1404f7560 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;
class BGSHeadPart;
class Actor;

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);  // parses the command's parameters

enum SEX {
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

// stand-in: the scrap heap allocator of a BSScrapArray
class BSScrapArrayAllocator {
public:
    void* m_heap;                       // 00
    void* data;                         // 08
    uint32_t capacity;                  // 10
};

void FUN_141b10d00(BSTArrayBase* array);            // BSTArrayBase constructor
void FUN_141b10fc0(BSTArrayBase* array);            // BSTArrayBase destructor
void FUN_141b114b0(BSScrapArrayAllocator* allocator);  // frees a scrap array's block

// stand-in: BSScrapArray<BGSHeadPart*> (constructed and destroyed by hand, see BSTArray.h)
class HeadPartArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// stand-in: TESActorBaseData
class TESActorBaseData {
public:
    void FUN_140149720(uint32_t flag, bool set, bool arg3);    // sets an actor base flag
};

class TESRace;

void FUN_1405ba4f0(TESRace* race, SEX sex, HeadPartArray& headParts);  // the default head parts of a race

// stand-in: TESNPC
class TESNPC {
public:
    SEX GetSex();
    void FUN_1405b12f0(BGSHeadPart* headPart, bool arg2);
    void FUN_1405b97c0();
    void FUN_1405b9050(HeadPartArray& headParts);
    void FUN_1405b9ae0(HeadPartArray& headParts);
    void FUN_1405b4e40();
    void FUN_1405bdb50(bool arg);
    void FUN_1405ba2e0(bool arg);

    uint8_t pad00[0x68];
    TESActorBaseData m_actorData;       // 68
    uint8_t pad69[0x1b8 - 0x69];
    TESRace* m_race;                    // 1b8
};

// stand-in: the loaded 3D data of a reference
class LoadedRefData {
public:
    virtual ~LoadedRefData();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();               // 20
};

// stand-in: AIProcess
class AIProcess {
public:
    void FUN_140e74920(uint32_t flags);     // requests an update
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual void vf1c8();
    virtual void vf1d0();
    virtual void vf1d8();
    virtual void vf1e0();
    virtual void vf1e8();
    virtual void vf1f0();
    virtual void vf1f8();
    virtual void vf200();
    virtual void vf208();
    virtual void vf210();
    virtual void vf218();
    virtual void vf220();
    virtual void vf228();
    virtual void vf230();
    virtual void vf238();
    virtual void vf240();
    virtual void vf248();
    virtual void vf250();
    virtual void vf258();
    virtual void vf260();
    virtual void vf268();
    virtual void vf270();
    virtual void vf278();
    virtual void vf280();
    virtual void vf288();
    virtual void vf290();
    virtual void vf298();
    virtual void vf2a0();
    virtual void vf2a8();
    virtual void vf2b0();
    virtual void vf2b8();
    virtual void vf2c0();
    virtual void vf2c8();
    virtual void vf2d0();
    virtual void vf2d8();
    virtual void vf2e0();
    virtual void vf2e8();
    virtual void vf2f0();
    virtual void vf2f8();
    virtual void vf300();
    virtual void vf308();
    virtual void vf310();
    virtual void vf318();
    virtual void vf320();
    virtual void vf328();
    virtual void vf330();
    virtual void vf338();
    virtual void vf340();
    virtual void vf348();
    virtual void vf350();
    virtual void vf358();
    virtual void vf360();
    virtual void vf368();
    virtual void vf370();
    virtual void vf378();
    virtual void vf380();
    virtual void vf388();
    virtual void vf390();
    virtual void vf398();
    virtual void vf3a0();
    virtual void vf3a8();
    virtual void vf3b0();
    virtual void vf3b8();
    virtual void vf3c0();
    virtual void vf3c8();
    virtual void vf3d0();
    virtual void vf3d8();
    virtual void vf3e0();
    virtual void vf3e8();
    virtual void vf3f0();
    virtual void vf3f8();
    virtual void vf400();
    virtual void vf408();
    virtual void vf410();
    virtual void vf418();
    virtual void vf420();
    virtual void vf428();
    virtual void vf430();
    virtual void vf438();
    virtual void vf440();
    virtual void vf448();
    virtual void vf450();
    virtual void vf458();
    virtual LoadedRefData* vf460();     // 460

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xe0 - 0x1b];
    TESNPC* m_baseForm;                 // e0
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    SEX FUN_140d74610();                // the actor's sex
    void FUN_140d8a1f0(uint32_t arg1, uint32_t arg2, bool arg3, uint32_t arg4);   // resets the actor's 3D

    uint8_t pade8[0x300 - 0xe8];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {
};

extern PlayerCharacter* DAT_145aa4388;              // the player
extern Actor* DAT_1459d6fd0;

// src: string in the executable (console command table: SexChange)
bool Cmd_SexChange_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t sex = -1;
    uint32_t resetHead = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &sex, &resetHead))
        return false;
    Actor* actor = DAT_145aa4388;
    if (thisObj && thisObj->AsActor())
        actor = (Actor*)thisObj;
    if (actor && actor->FUN_140d74610() != sex) {
        TESNPC* npc = actor->m_baseForm;
        SEX newSex = SEX_MALE;
        LoadedRefData* loaded = actor->vf460();
        if (loaded)
            loaded->vf020();
        if (sex == -1) {
            if (actor->FUN_140d74610() == SEX_MALE)
                newSex = SEX_FEMALE;
        } else if (sex == SEX_FEMALE) {
            newSex = SEX_FEMALE;
        }
        npc->m_actorData.FUN_140149720(1, newSex == SEX_FEMALE, true);
        HeadPartArray headParts;
        if (actor == DAT_1459d6fd0 && resetHead) {
            headParts.m_heap = 0;
            headParts.data = 0;
            headParts.capacity = 0;
            FUN_141b10d00(&headParts);
            TESRace* race = npc->m_race;
            FUN_1405ba4f0(race, npc->GetSex(), headParts);
            npc->FUN_1405b12f0(*(BGSHeadPart**)headParts.data, true);
            if (headParts.data) {
                FUN_141b114b0(&headParts);
                headParts.size = 0;
            }
            FUN_141b10fc0(&headParts);
        } else {
            npc->FUN_1405b97c0();
            headParts.m_heap = 0;
            headParts.data = 0;
            headParts.capacity = 0;
            FUN_141b10d00(&headParts);
            npc->FUN_1405b9050(headParts);
            npc->FUN_1405b9ae0(headParts);
            if (headParts.data) {
                FUN_141b114b0(&headParts);
                headParts.size = 0;
            }
            FUN_141b10fc0(&headParts);
        }
        npc->FUN_1405b4e40();
        npc->FUN_1405bdb50(false);
        npc->FUN_1405ba2e0(false);
        if (actor->m_currentProcess)
            actor->m_currentProcess->FUN_140e74920(0x20);
        actor->FUN_140d8a1f0(0, 0, true, 0);
    }
    return true;
}
}   // namespace f4m_1404f7560

// @f4 0x1404f7790
namespace f4m_1404f7790 {
// The console command's argument parser.  src: reasoned name
extern "C" bool FUN_1404e37d0(void* a1, void* a2, void* a3, void* a4,
                              void* a5, void* a6, void* a7, void* a8);

// Reads the current value of the argument.  src: reasoned name
extern "C" void FUN_14000a8a0(uint32_t* pValue, void* pArgument);

// Applies the value to the target.  src: reasoned name
extern "C" void FUN_140e3ccc0(void* pTarget, uint32_t* pValue, bool bFlag);

// The default value used when the argument has no explicit one.
// src: reasoned name
extern "C" uint32_t DAT_1438cce04;

// The object holding the target at +0x300.  src: reasoned name
struct TargetHolder {
    uint8_t pad000[0x300];
    void* m_pTarget;   // +0x300
};
extern "C" TargetHolder* DAT_145aa4388;

// Console handler: sets the requested value on the target.
// src: reasoned name
bool FUN_1404f7790(void* a1, void* a2, void* a3, void* a4,
                   void* a5, void* a6, void* a7, void* a8)
{
    void* pArgument = NULL;
    if (!FUN_1404e37d0(a1, a2, a8, a3, a4, a5, a6, &pArgument))
        return false;

    uint32_t uiValue;
    if (pArgument != NULL &&
        (*(uint32_t*)((char*)pArgument + 0x28) & 0x3ff) == 0)
        uiValue = DAT_1438cce04;
    else
        FUN_14000a8a0(&uiValue, pArgument);

    FUN_140e3ccc0(DAT_145aa4388->m_pTarget, &uiValue, false);
    return true;
}
}   // namespace f4m_1404f7790

// @f4 0x1404f7830
namespace f4m_1404f7830 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404c8490(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f7830(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404c8490(&state, 0, 0, value);
}
}   // namespace f4m_1404f7830

// @f4 0x1404f7870
namespace f4m_1404f7870 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404c85b0(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f7870(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404c85b0(&state, 0, 0, value);
}
}   // namespace f4m_1404f7870

// @f4 0x1404f78b0
namespace f4m_1404f78b0 {
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* FUN_14072a7d0(void* source);
    bool FUN_1404c8630(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f78b0(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404c8630(found, 0, context);
}
}   // namespace f4m_1404f78b0

// @f4 0x1404f7950
namespace f4m_1404f7950 {
struct ConditionParameters;
struct ObjectReference;
struct ConditionSource;
struct ConditionState;

struct ConditionContext
{
    ObjectReference* subject;
    void* parameters[11];
    uint32_t flags;
    bool swapSubjectAndTarget;
};

ConditionContext* FUN_14072a7d0(ConditionContext* context, ObjectReference* subject);
bool FUN_1404e37d0(const ConditionParameters* parameters, const uint8_t* script,
    uint32_t* cursor, ObjectReference* subject, ConditionSource* source,
    ConditionState* state, ObjectReference** references, ObjectReference** target);
bool FUN_1404c8750(ConditionContext* context, ObjectReference* target,
    uint32_t flags, float* result);

bool FUN_1404f7950(const ConditionParameters* parameters, const uint8_t* script,
    ObjectReference* subject, ConditionSource* source, ConditionState* state,
    ObjectReference** references, float* result, uint32_t* cursor)
{
    ObjectReference* target = 0;
    if (!FUN_1404e37d0(parameters, script, cursor, subject, source, state, references, &target))
        return false;

    ConditionContext context;
    FUN_14072a7d0(&context, subject);
    return FUN_1404c8750(&context, target, 0, result);
}
}   // namespace f4m_1404f7950

// @f4 0x1404f79f0
namespace f4m_1404f79f0 {
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* FUN_14072a7d0(void* source);
    bool FUN_1404c8800(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f79f0(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404c8800(found, 0, context);
}
}   // namespace f4m_1404f79f0

// @f4 0x1404f7a90
namespace f4m_1404f7a90 {
void FUN_14072a7d0(void* buffer, uint64_t value);
void FUN_1404c8630(void* buffer, uint64_t source, uint64_t index, uint64_t result);

extern uint64_t DAT_145aa4388;

void FUN_1404f7a90(uint64_t object, uint64_t count, uint64_t value, uint64_t index, uint64_t flags, uint64_t mode, uint64_t result)
{
    uint8_t buffer[0x70];
    uint64_t source = DAT_145aa4388;
    FUN_14072a7d0(buffer, value);
    FUN_1404c8630(buffer, source, 0, result);
}
}   // namespace f4m_1404f7a90

// @f4 0x1404f7ae0
namespace f4m_1404f7ae0 {
void FUN_14072a7d0(void* buffer, uint64_t value);
void FUN_1404c8750(void* buffer, uint64_t source, uint64_t index, uint64_t result);

extern uint64_t DAT_145aa4388;

void FUN_1404f7ae0(uint64_t object, uint64_t count, uint64_t value, uint64_t index, uint64_t flags, uint64_t mode, uint64_t result)
{
    uint8_t buffer[0x70];
    uint64_t source = DAT_145aa4388;
    FUN_14072a7d0(buffer, value);
    FUN_1404c8750(buffer, source, 0, result);
}
}   // namespace f4m_1404f7ae0

// @f4 0x1404f7b30
namespace f4m_1404f7b30 {
void FUN_14072a7d0(void* buffer, uint64_t value);
void FUN_1404c8800(void* buffer, uint64_t source, uint64_t index, uint64_t result);

extern uint64_t DAT_145aa4388;

void FUN_1404f7b30(uint64_t object, uint64_t count, uint64_t value, uint64_t index, uint64_t flags, uint64_t mode, uint64_t result)
{
    uint8_t buffer[0x70];
    uint64_t source = DAT_145aa4388;
    FUN_14072a7d0(buffer, value);
    FUN_1404c8800(buffer, source, 0, result);
}
}   // namespace f4m_1404f7b30

// @f4 0x1404f7b80
namespace f4m_1404f7b80 {
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* FUN_14072a7d0(void* source);
    bool FUN_1404c8930(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f7b80(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404c8930(found, 0, context);
}
}   // namespace f4m_1404f7b80

// @f4 0x1404f7c20
namespace f4m_1404f7c20 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404c8a30(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f7c20(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404c8a30(&state, 0, 0, value);
}
}   // namespace f4m_1404f7c20

// @f4 0x1404f7c60
namespace f4m_1404f7c60 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404c8ac0(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f7c60(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404c8ac0(&state, 0, 0, value);
}
}   // namespace f4m_1404f7c60

// @f4 0x1404f7ca0
namespace f4m_1404f7ca0 {
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* FUN_14072a7d0(void* source);
    bool FUN_1404c8b50(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f7ca0(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404c8b50(found, 0, context);
}
}   // namespace f4m_1404f7ca0

// @f4 0x1404f7d40
namespace f4m_1404f7d40 {
struct ScriptState;
struct ScriptReference;

// Decoder state for a script operand list; the first field is the owning script's cursor.
struct OperandCursor
{
    int32_t* position;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    int32_t field60;
    uint8_t field64;
};

bool FUN_1404e37d0(ScriptState* script, void* data, void* limit, int32_t* position, void* arg5, void* arg6, void* arg7, ScriptReference** reference);
OperandCursor* FUN_14072a7d0(OperandCursor* cursor, int32_t* position);
bool FUN_1404c8d40(OperandCursor* cursor, ScriptReference* reference, void* container, int32_t* result);

// Reads one reference operand from a script and, when it resolves, applies the operand cursor to it.
bool FUN_1404f7d40(ScriptState* script, void* data, int32_t* position, void* limit, void* arg5, void* arg6, int32_t* result, void* argument8)
{
    ScriptReference* reference = 0;
    if (!FUN_1404e37d0(script, data, argument8, position, limit, arg5, arg6, &reference))
    {
        return false;
    }
    OperandCursor cursor;
    FUN_14072a7d0(&cursor, position);
    return FUN_1404c8d40(&cursor, reference, 0, result);
}
}   // namespace f4m_1404f7d40

// @f4 0x1404f7de0
namespace f4m_1404f7de0 {
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* FUN_14072a7d0(void* source);
    bool FUN_1404c8e30(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f7de0(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404c8e30(found, 0, context);
}
}   // namespace f4m_1404f7de0

// @f4 0x1404f7e80
namespace f4m_1404f7e80 {
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* FUN_14072a7d0(void* source);
    bool FUN_1404c8f20(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f7e80(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404c8f20(found, 0, context);
}
}   // namespace f4m_1404f7e80

// @f4 0x1404f7f20
namespace f4m_1404f7f20 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404c9020(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f7f20(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404c9020(&state, 0, 0, value);
}
}   // namespace f4m_1404f7f20

// @f4 0x1404f7f60
namespace f4m_1404f7f60 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404c9090(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f7f60(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404c9090(&state, 0, 0, value);
}
}   // namespace f4m_1404f7f60

// @f4 0x1404f7fa0
namespace f4m_1404f7fa0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404c9140(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f7fa0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404c9140(&state, 0, 0, value);
}
}   // namespace f4m_1404f7fa0

// @f4 0x1404f7fe0
namespace f4m_1404f7fe0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404c9200(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f7fe0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404c9200(&state, 0, 0, value);
}
}   // namespace f4m_1404f7fe0
