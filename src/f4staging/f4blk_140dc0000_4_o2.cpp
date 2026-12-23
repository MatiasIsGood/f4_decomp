// src/f4staging/f4blk_140dc0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140dc4040
namespace f4m_140dc4040 {
void FUN_140dda3f0(char*, void*);
extern char* DAT_1458cee98;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140dc4040(char* arg0, uint8_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
        uint8_t f10;
    };
    Local20 out1;
    out1.f0 = arg0;
    char* value1 = DAT_1458cee98;
    out1.f10 = arg1;
    out1.f8 = 0x0;
    FUN_140dda3f0(value1, &out1);
    char* value3 = out1.f8;
    return value3;
}
}   // namespace f4m_140dc4040

// @f4 0x140dc4080
namespace f4m_140dc4080 {
struct Part;
bool FUN_140e710a0(Part* part);

// An object with an optional part at +0x2b8.  src: reasoned name
struct Owner {
    char unknown000[0x2b8];
    Part* part;

    bool FUN_140dc4080();
};

// Hands the part on when there is one.
bool Owner::FUN_140dc4080()
{
    if (part)
        return FUN_140e710a0(part);
    return false;
}
}   // namespace f4m_140dc4080

// @f4 0x140dc4200
namespace f4m_140dc4200 {
void FUN_14081dfc0();

void FUN_140dc4200(void)
{
    FUN_14081dfc0();
    return;
}
}   // namespace f4m_140dc4200

// @f4 0x140dc4210
namespace f4m_140dc4210 {
// mov eax, dword ptr [rip -> DAT_143792a30]. // src: reasoned name

extern "C" { extern int DAT_143792a30; }

int FUN_140dc4210(void)
{
    return DAT_143792a30;
}
}   // namespace f4m_140dc4210

// @f4 0x140dc4220
namespace f4m_140dc4220 {
struct ActorProcess;
struct ProcessData;

ProcessData* FUN_140e71230(ActorProcess* process);
bool FUN_1417216f0(ProcessData* data, void* first, void* second);

// The parts of Actor this function needs.
struct Actor
{
    uint8_t pad000[0x2b8];
    ActorProcess* currentProcess;  // 0x2b8

    bool FUN_140dc4220(void* first, void* second);
};

// Forwards the query to the actor's process data, failing when there is none.
bool Actor::FUN_140dc4220(void* first, void* second)
{
    if (currentProcess)
    {
        ProcessData* data = FUN_140e71230(currentProcess);
        if (data && FUN_1417216f0(data, first, second))
            return true;
    }
    return false;
}
}   // namespace f4m_140dc4220

// @f4 0x140dc4280
namespace f4m_140dc4280 {
struct ProcessState;
struct ProcessData;
struct QueryInput;
struct QueryResult;

struct Actor
{
    char actorState[0x2b8];
    ProcessState* process;

    bool FUN_140dc4280(const QueryInput* input, QueryResult* result);
};

ProcessData* FUN_140e71230(ProcessState* process);
bool FUN_141721720(ProcessData* data, const QueryInput* input, QueryResult* result);

bool Actor::FUN_140dc4280(const QueryInput* input, QueryResult* result)
{
    if (process)
    {
        ProcessData* data = FUN_140e71230(process);
        if (data && FUN_141721720(data, input, result))
            return true;
    }
    return false;
}
}   // namespace f4m_140dc4280

// @f4 0x140dc42e0
namespace f4m_140dc42e0 {
// src: PDB 1.10.155

struct AIProcess;
class BSAnimationGraphVariableCache;
class BSFixedString;

extern BSAnimationGraphVariableCache* FUN_140e71230(AIProcess* process);
extern bool FUN_141721750(BSAnimationGraphVariableCache* cache, const BSFixedString* variable, float* outValue);

class Actor
{
public:
	char pad[0x2B8];
	AIProcess* pCurrentProcess; // 0x2B8

	// src: PDB 1.10.155
	bool GetGraphVariableImpl(const BSFixedString* arVariable, float* arfOut);
};

bool Actor::GetGraphVariableImpl(const BSFixedString* arVariable, float* arfOut)
{
	AIProcess* process = pCurrentProcess;
	if (process != nullptr)
	{
		BSAnimationGraphVariableCache* variableCache = FUN_140e71230(process);
		if (variableCache != nullptr && FUN_141721750(variableCache, arVariable, arfOut))
		{
			return true;
		}
	}
	return false;
}
}   // namespace f4m_140dc42e0

// @f4 0x140dc4340
namespace f4m_140dc4340 {
// The actor's manager object and the target the call is forwarded to.
struct Object;

// The part of the actor this function reads.  src: RTTI (Actor, virtual slot 16)
struct Actor
{
    unsigned char pad00[0x2b8];
    Object* manager;   // 0x2b8
};

extern "C" Object* FUN_140e71230(Object* manager);
extern "C" bool FUN_1417217d0(Object* target, uint32_t value, void* argument);

// Forwards the call through the actor's manager.
extern "C" bool FUN_140dc4340(Actor* self, uint32_t value, void* argument)
{
    Object* manager = self->manager;
    Object* target = manager != 0 ? FUN_140e71230(manager) : 0;
    return manager != 0 && target != 0 && FUN_1417217d0(target, value, argument);
}
}   // namespace f4m_140dc4340

// @f4 0x140dc43a0
namespace f4m_140dc43a0 {
extern "C" void* FUN_140e71230(void* self);
extern "C" bool FUN_141721780(void* self, uint32_t a, void* b);

struct Cls_140dc43a0 {
    uint8_t unk00[0x2b8];
    void* ptr2b8;
};

extern "C" bool FUN_140dc43a0(Cls_140dc43a0* self, uint32_t a, void* b)
{
    void* p = self->ptr2b8;
    if (p != nullptr) {
        void* q = FUN_140e71230(p);
        if (q != nullptr) {
            if (FUN_141721780(q, a, b)) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140dc43a0

// @f4 0x140dc4400
namespace f4m_140dc4400 {
void* FUN_140e71230(void* process);

// src: reasoned
struct Data_140dc4400
{
    bool FUN_1417217b0(uint32_t id, void* argument);
};

// src: RTTI
class Actor
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual bool FUN_140dc4400(uint32_t id, void* argument); // slot 18

    uint8_t unk008[0x2B0];
    void*   process; // 0x2B8
};

// Virtual slot 18: forwards the query to the actor's process data, if any.
bool Actor::FUN_140dc4400(uint32_t id, void* argument)
{
    if (process)
    {
        Data_140dc4400* data = static_cast<Data_140dc4400*>(FUN_140e71230(process));
        if (data && data->FUN_1417217b0(id, argument))
            return true;
    }
    return false;
}
}   // namespace f4m_140dc4400

// @f4 0x140dc4460
namespace f4m_140dc4460 {
void FUN_1416a6e50(char*);
void FUN_1416f3350(char*, char*);
extern char* DAT_1459db6a8;
extern char* DAT_145a58600;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140dc4460(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        char* value2 = DAT_1459db6a8;
        if (value2 != 0) {
            FUN_1416a6e50(value2);
        }
        char* value4 = DAT_145a58600;
        if (value4 != 0) {
            char* value5 = *reinterpret_cast<char**>(arg1);
            FUN_1416f3350(value4, value5);
        }
        return;
    }
}
}   // namespace f4m_140dc4460

// @f4 0x140dc44b0
namespace f4m_140dc44b0 {
struct Task;
struct TaskDispatcher;

extern TaskDispatcher* DAT_145a58600;

void FUN_1416f3350(TaskDispatcher* dispatcher, Task* task);

void FUN_140dc44b0(void* context, Task* const& task)
{
    if (!task)
        return;
    TaskDispatcher* dispatcher = DAT_145a58600;
    if (dispatcher)
        FUN_1416f3350(dispatcher, task);
}
}   // namespace f4m_140dc44b0

// @f4 0x140dc44d0
namespace f4m_140dc44d0 {
struct EventManager;
struct EventObject;

extern EventManager* DAT_1459db6a8;

void FUN_1416a69c0(EventManager* manager, EventObject* object);

struct ActorEventHook
{
    void FUN_140dc44d0(EventObject** object);
};

// Forwards the object to the event manager when both exist.
void ActorEventHook::FUN_140dc44d0(EventObject** object)
{
    EventObject* current = *object;
    if (current && DAT_1459db6a8)
        FUN_1416a69c0(DAT_1459db6a8, current);
}
}   // namespace f4m_140dc44d0

// @f4 0x140dc44f0
namespace f4m_140dc44f0 {
void FUN_140e39370(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140dc44f0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x198));
    if (value1 != 0) {
        FUN_140e39370(value1, (arg0 - 0x168));
    }
}
}   // namespace f4m_140dc44f0

// @f4 0x140dc47e0
namespace f4m_140dc47e0 {
class Actor;

bool FUN_140dc47e0(const Actor*)
{
    return false;
}
}   // namespace f4m_140dc47e0

// @f4 0x140dc47f0
namespace f4m_140dc47f0 {
class AIProcess
{
public:
    char pad[0xdf];
    uint8_t flag;
};

class Actor
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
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
    virtual void v140();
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
    virtual bool ShouldSaveAnimationOnSaving() const;

    char pad[0x10a - 8];
    uint8_t eModelState;
    char pad2[0x300 - 0x10b];
    AIProcess* pCurrentProcess;
    uint32_t Value() const { return pCurrentProcess ? pCurrentProcess->flag : 1; }
};

// src: PC_PDB_2019 0x140dc47f0
//@@BODY
bool Actor::ShouldSaveAnimationOnSaving() const
{
    return eModelState == 2 && Value() == 0;
}
}   // namespace f4m_140dc47f0

// @f4 0x140dc4820
namespace f4m_140dc4820 {
struct Local10;

struct Local10
{
	char pad00[0x8];
};

extern unsigned __int64 DAT_145aa4288;
unsigned __int64 FUN_140411410(unsigned __int64, void*);
unsigned char FUN_1400fcd40(unsigned __int64, unsigned __int64);
unsigned char FUN_140d8a160(unsigned __int64);

unsigned char FUN_140dc4820(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	unsigned __int64 r0 = FUN_140411410(auiArg0, &kLocal10);
	unsigned char r1 = FUN_1400fcd40(DAT_145aa4288, r0);
	if (!(unsigned char)r1)
	{
	unsigned char r2 = FUN_140d8a160(auiArg0);
	if (!(unsigned char)r2)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140dc4820

// @f4 0x140dc4870
namespace f4m_140dc4870 {
struct Object;

struct Object
{
	char pad00[0x300];
	unsigned __int64 u300;
};

unsigned char FUN_140e71920(unsigned __int64, unsigned int, unsigned __int64);

unsigned char FUN_140dc4870(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u300;
	if (v0)
	{
	unsigned char r0 = FUN_140e71920(v0, 0, auiArg1);
	unsigned __int64 v1 = r0;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140dc4870

// @f4 0x140dc48b0
namespace f4m_140dc48b0 {
void FUN_141b10930(void* lock) throw();   // BSSpinLock::Lock (the lock's out-of-line acquire)
void FUN_141b10bf0(void* lock) throw();   // BSSpinLock::Unlock (the lock's out-of-line release)

// src: modding community (BSAutoLock: holds the lock for its scope)
struct ActorExtraAutoLock {
    void* lock;

    explicit ActorExtraAutoLock(void* l) throw() : lock(l) { FUN_141b10930(lock); }
    ~ActorExtraAutoLock() throw()
    {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

// src: modding community (ExtraDataList: its data at +8, its lock at +0x20)
struct ActorExtraDataList {
    uint8_t unk00[8];
    uint8_t data[0x18];   // 08
    uint8_t lock[8];      // 20
};

// src: reasoned layout from this function: the extra data of type 0xBB (its target at +0x20)
struct ActorExtraEntry {
    uint8_t unk00[0x20];
    void* target;   // 20
};

// src: RTTI (.?AVActor@@); fields from this function
struct ActorExtraView {
    uint8_t unk000[0x100];
    ActorExtraDataList* extra;   // 100
};

ActorExtraEntry* FUN_140080680(void* data, uint8_t type) throw();                     // finds the extra data of that type
uint32_t FUN_140d74630(ActorExtraView* actor) throw();                                // a value for the actor
void FUN_1405b3000(void* target, uint32_t value, void* argument, void* extra) throw(); // hands it to the target

// src: RTTI (slot 150 of Actor's vtable); the function's name is not known. Finds the actor's extra data of type
// 0xBB under its lock and, when it has a target, hands the actor's value and the argument to it.
bool FUN_140dc48b0(ActorExtraView* actor, void* argument)
{
    ActorExtraEntry* entry;
    {
        ActorExtraDataList* extra = actor->extra;
        ActorExtraAutoLock locker(extra->lock);
        entry = FUN_140080680(extra->data, 0xbb);
    }
    if (entry && entry->target) {
        FUN_1405b3000(entry->target, FUN_140d74630(actor), argument, 0);
        return true;
    }
    return false;
}
}   // namespace f4m_140dc48b0

// @f4 0x140dc4940
namespace f4m_140dc4940 {
struct Actor;
bool FUN_140430800(Actor *actor);
bool FUN_140e71aa0(void *process, unsigned char action, void *result, bool flag);

bool FUN_140dc4940(Actor *actor, unsigned char action, void *result)
{
    if (FUN_140430800(actor)) {
        void *process = *reinterpret_cast<void **>(reinterpret_cast<char *>(actor) + 0x300);
        if (process && FUN_140e71aa0(process, action, result, false))
            return true;
    }
    return false;
}
}   // namespace f4m_140dc4940

// @f4 0x140dc49b0
namespace f4m_140dc49b0 {
// Does nothing (an empty override or callback).
void FUN_140dc49b0()
{
}
}   // namespace f4m_140dc49b0
