// src/f4staging/f4blk_140e20000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>
#include <emmintrin.h>
#include <stddef.h>

// @f4 0x140e21080
namespace f4m_140e21080 {
// Does nothing (an empty override or callback).
void FUN_140e21080()
{
}
}   // namespace f4m_140e21080

// @f4 0x140e21090
namespace f4m_140e21090 {
extern "C" void* FUN_14016af20(void* self, void* arg);
extern "C" void FUN_140e20fb0(void* self, void* arg);

struct Cls_140e21090 {
    uint8_t unk00[0x10];
    void (*unk10)(void*, void*);
};

extern "C" void FUN_140e21090(Cls_140e21090* self, void* a, void* b)
{
    void* rbx = FUN_14016af20(a, b);
    if (rbx != nullptr) {
        FUN_140e20fb0(self, rbx);
        void** vtbl = *reinterpret_cast<void***>(rbx);
        reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rbx, 1);
    }
    void (*fn)(void*, void*) = self->unk10;
    if (fn != nullptr) {
        fn(a, b);
    }
}
}   // namespace f4m_140e21090

// @f4 0x140e21110
namespace f4m_140e21110 {
class BGSActionData {
public:
    enum Flags { kEventReady = 2 };
    bool HasEvent() const
    {
        return (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + 0x58) & kEventReady) != 0;
    }
};
namespace ActorStateManager {
    bool TestAction(BGSActionData&);
    bool TestInterpretedAction(BGSActionData&);
}
namespace ActionInterpreter {
    bool InterpretAction(BGSActionData&);
}
class BGSSynchronizedAnimationManager {
public:
    bool InspectAction(BGSActionData&);
};
extern BGSSynchronizedAnimationManager* DAT_1459d7608;
class ActorMediator {
    bool DoActionGetEvent(BGSActionData&);
};

// src: PC_PDB_2019 0x140e21110
bool ActorMediator::DoActionGetEvent(BGSActionData& action)
{
    bool success = true;
    if (!action.HasEvent()) {
        if (!ActorStateManager::TestAction(action))
            success = false;
        if (!ActionInterpreter::InterpretAction(action))
            success = false;
        else if (success && !ActorStateManager::TestInterpretedAction(action))
            success = false;
        success &= DAT_1459d7608->InspectAction(action);
    }
    return success;
}
}   // namespace f4m_140e21110

// @f4 0x140e211a0
namespace f4m_140e211a0 {
// src: PC_PDB_2019 0x140e211a0 (ActorMediator::DoActionRunEvent, Game/AI/ActorMediator.cpp)

class ActionOutput
{
public:
    void ClearAnimEvent();

    unsigned char unk00[0x10];
    unsigned int eSequenceType;
};

class BGSActionData
{
public:
    virtual ~BGSActionData();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual BGSActionData* Clone() const;
    virtual bool Process();

    unsigned char unk08[0x28 - 0x8];
    ActionOutput kOutput;
    unsigned char unk3C[0x58 - 0x3c];
    unsigned int uiFlags;
};

class BGSAnimationSequencer
{
public:
    static bool EvaluateSequence(BGSActionData& arData);
};

class BGSSynchronizedAnimationManager
{
public:
    bool EvaluateAction(BGSActionData& arData, bool& arSynchronized);
    void PostEvaluateAction(BGSActionData& arData, bool abSucceeded);
};

class AnimationGraph
{
public:
    bool ProcessEvent(BGSActionData& arData);
};

namespace ActorStateManager
{
    void SetStatesBeforeAction(BGSActionData& arData);
    void SetStatesAfterAction(BGSActionData& arData, bool abSucceeded);
}

extern BGSSynchronizedAnimationManager* DAT_1459d7608;
extern AnimationGraph* DAT_145ac72f8;

class ActorMediator
{
public:
    bool DoActionRunEvent(BGSActionData& arData);
};

bool ActorMediator::DoActionRunEvent(BGSActionData& arData)
{
    bool bRunAgain = false;
    if (BGSAnimationSequencer::EvaluateSequence(arData))
        bRunAgain = arData.kOutput.eSequenceType == 2;

    bool bSynchronized = false;
    bool bResult = DAT_1459d7608->EvaluateAction(arData, bSynchronized);
    ActorStateManager::SetStatesBeforeAction(arData);
    if (bResult)
        bResult = DAT_145ac72f8->ProcessEvent(arData);
    ActorStateManager::SetStatesAfterAction(arData, bResult);
    if (bSynchronized)
        DAT_1459d7608->PostEvaluateAction(arData, bResult);

    if (bRunAgain)
    {
        arData.uiFlags &= ~3u;
        arData.kOutput.ClearAnimEvent();
        return arData.Process();
    }
    return bResult;
}
}   // namespace f4m_140e211a0

// @f4 0x140e21280
namespace f4m_140e21280 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e21280(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e21280

// @f4 0x140e21300
namespace f4m_140e21300 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e21300(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e21300

// @f4 0x140e21390
namespace f4m_140e21390 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e21390(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e21390

// @f4 0x140e213e0
namespace f4m_140e213e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e213e0(ManagedObject* const& object)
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
}   // namespace f4m_140e213e0

// @f4 0x140e21460
namespace f4m_140e21460 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140e21460(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e21460

// @f4 0x140e21480
namespace f4m_140e21480 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140e21480(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e21480

// @f4 0x140e21550
namespace f4m_140e21550 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

struct BSAnimationGraphEvent;

// src: RTTI (vtable ??_7?$BSTEventSink@UBSAnimationGraphEvent@@@@6B@)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event* event, void* source) = 0;
};

extern void* DAT_145aa4710;     // the singleton pointer

// Clears the singleton pointer when the instance goes away.
struct Singleton_140e21550
{
    ~Singleton_140e21550() { DAT_145aa4710 = 0; }
};

// src: RTTI (ActorMediator, slot 0)
class ActorMediator : public Singleton_140e21550, public BSTEventSink<BSAnimationGraphEvent>
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    void* FUN_140e21550(uint32_t flags);
};

// Deleting destructor.
void* ActorMediator::FUN_140e21550(uint32_t flags)
{
    this->ActorMediator::~ActorMediator();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_140e21550

// @f4 0x140e21680
namespace f4m_140e21680 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e21680(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e21680

// @f4 0x140e216d0
namespace f4m_140e216d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e216d0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e216d0

// @f4 0x140e21720
namespace f4m_140e21720 {
// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

class TESPackage;

// The package an actor runs, and its state.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ActorPackage {
public:
    ActorPackage();

    BSReadWriteLock lock;
    TESPackage* package;
    void* target;
    uint32_t state;
    int32_t index;
    float startTime;
    uint32_t flags;
    uint32_t unknown28;
};

// src: modding community (Buffout 4 PDB)
ActorPackage::ActorPackage() : package(0), target(0), state(0), index(-1), startTime(-1.0f), flags(0), unknown28(0)
{
}
}   // namespace f4m_140e21720

// @f4 0x140e217d0
namespace f4m_140e217d0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

struct Worker {
    virtual ~Worker();
    virtual void Slot1();
    virtual void* Acquire();
    virtual void Slot3();
    virtual void Finish();
};

struct Pair {
    uint32_t a;
    uint32_t b;
    Pair() : a(0), b(0) {}
};

struct Holder {
    BSSpinLock lock;
    uint64_t reserved08;
    Worker* worker;
    uint32_t state;
    int32_t index;
    float weight;
    Pair extra;

    void FUN_140e217d0(void* arg);
};

struct Context {
    void* arg;
    Holder* holder;
};

void FUN_140e22470(Holder* holder, void* item, Context* ctx);

static void Unlock(BSSpinLock* lock)
{
    lock->Unlock();
}

void Holder::FUN_140e217d0(void* arg)
{
    FUN_1400244d0(&lock, 0);
    Context ctx;
    ctx.arg = arg;
    ctx.holder = this;
    void* item = worker ? worker->Acquire() : 0;
    FUN_140e22470(this, item, &ctx);
    if (worker)
        worker->Finish();
    FUN_1400244d0(&lock, 0);
    Worker* w = worker;
    if (w) {
        worker = 0;
        delete w;
    }
    Unlock(&lock);
    weight = -1.0f;
    index = -1;
    extra.a = 0;
    extra.b = 0;
    state = 0;
    Unlock(&lock);
}
}   // namespace f4m_140e217d0

// @f4 0x140e218b0
namespace f4m_140e218b0 {
// src: PC_PDB_2019 0x140e218b0 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_145aa4388;
bool FUN_140717cf0(uint8_t*);
void FUN_1400244d0(uint8_t*, uint8_t*);

void FUN_140e218b0(uint8_t* self)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    bool r4;
    uint64_t t5;
    uint32_t t6;
    FUN_1400244d0(self, 0);
    if ((*(uint64_t*)(self + 0x8) != (uint64_t)0)) {
        t0 = DAT_145aa4388;
        if ((t0 != (uint64_t)0)) {
            if ((*(uint64_t*)(self + 0x8) == *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x9f8))) {
                *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x9f8) = (uint64_t)0;
            }
            v0 = t0;
        } else {
            v0 = (uint64_t)0;
        }
        t1 = *(uint64_t*)(self + 0x8);
        r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0xc4));
        if ((r2 == 0)) {
            t3 = *(uint64_t*)(self + 0x8);
            r4 = FUN_140717cf0((uint8_t*)t3);
            if (((uint8_t)r4 != (uint8_t)0x0)) {
                t5 = *(uint64_t*)(self + 0x8);
                *(uint64_t*)(self + 0x8) = (uint64_t)0;
                if ((t5 != (uint64_t)0)) {
                    ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t5)))(t5, 1);
                }
            } else {
                *(uint64_t*)(self + 0x8) = (uint64_t)0;
            }
        } else {
            *(uint64_t*)(self + 0x8) = (uint64_t)0;
        }
    }
    if ((*(uint64_t*)(self + 0x10) != (uint64_t)0)) {
        ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x10))))(*(uint64_t*)(self + 0x10), 1);
    }
    ((uint64_t*)(self + 0x10))[0] = (uint64_t)0;
    *(uint32_t*)(self + 0x20) = 0xbf800000u;
    *(uint32_t*)(self + 0x1c) = 0xffffffffu;
    *(uint64_t*)(self + 0x24) = (uint64_t)0;
    *(uint32_t*)(self + 0x18) = 0;
    if ((((uint64_t*)(self + 0x10))[0] != (uint64_t)0)) {
        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x10)) + 0x20))(*(uint64_t*)(self + 0x10));
    }
    t6 = *(uint32_t*)(self + 0x4);
    if (((t6 + 0xffffffffu) == 0)) {
        *(uint32_t*)(self) = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)(self + 0x4), 0, (int32_t)t6);
        return;
    } else {
        _InterlockedDecrement((long*)(self + 0x4));
        return;
    }
}
}   // namespace f4m_140e218b0

// @f4 0x140e21b40
namespace f4m_140e21b40 {
struct VirtObj_140e21b40 {
    virtual ~VirtObj_140e21b40();
};

struct Obj_140e21b40 {
    BSSpinLock lock;
    uint8_t unk08[0x8];
    VirtObj_140e21b40* ptr10;
};

void FUN_140e21b40(Obj_140e21b40* self, VirtObj_140e21b40* next) {
    self->lock.Lock();
    VirtObj_140e21b40* prev = self->ptr10;
    if (next != prev) {
        self->ptr10 = next;
        delete prev;
    }
    self->lock.Unlock();
}
}   // namespace f4m_140e21b40

// @f4 0x140e21bb0
namespace f4m_140e21bb0 {
struct Self140e21bb0 {
    void* f000; void* f008;
    void* value;
};

// src: reasoned - field accessor at offset 0x10
void FUN_140e21bb0(Self140e21bb0* self)
{
    self->value = nullptr;
}
}   // namespace f4m_140e21bb0

// @f4 0x140e21bc0
namespace f4m_140e21bc0 {
// Hands out a value.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void* Get() = 0;  // vtable +0x10
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* FUN_140e21bc0();
};

// The part's value, or null when there is no part.
void* Owner::FUN_140e21bc0()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_140e21bc0

// @f4 0x140e21be0
namespace f4m_140e21be0 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x18
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_140e21be0(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::FUN_140e21be0(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_140e21be0

// @f4 0x140e21c00
namespace f4m_140e21c00 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x20
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_140e21c00(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::FUN_140e21c00(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_140e21c00

// @f4 0x140e21e90
namespace f4m_140e21e90 {
struct Buffer {bool FUN_140d06bc0(unsigned*);void FUN_140d06e20(void*,unsigned,unsigned);void FUN_140009f10(void*);};
struct Form;struct LoadContext{void* a;void* b;};
void FUN_140e22b90(LoadContext*,Buffer*,Form*);
struct Payload{virtual void Delete(unsigned);virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void Load(LoadContext*);};
struct Form{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void Load(Buffer*);unsigned p8,pc,flags,id;unsigned short s18;unsigned char type;char fields1b[0xa9];long refs;void FUN_140718190(int);Payload* FUN_140e228f0();};
struct Manager{bool FUN_14011b060(unsigned);};extern Manager* DAT_1458cf080;
struct Registry{void FUN_140cde190(unsigned,unsigned);};extern Registry* DAT_145a73360;
Form* FUN_140717660(int);Form* FUN_140152c90(unsigned);Payload* FUN_140e229c0(int);
void FUN_1400244d0(BSSpinLock*,unsigned);
struct Object{BSSpinLock lock;Form* form;Payload* payload;unsigned f18,f1c,f20,f24;unsigned short f28;unsigned char f2a,f2b;
void FUN_140e218b0();void FUN_140e22530(Payload*);void FUN_140e21e90(Buffer*);
void ClearPayload(){FUN_1400244d0(&lock,0);Payload* p=payload;if(p){payload=0;p->Delete(1);}lock.Unlock();}
};
inline bool HasId(unsigned id){return id!=0;}
void Object::FUN_140e21e90(Buffer* buffer){
 FUN_140e218b0();unsigned id=0;bool error=buffer->FUN_140d06bc0(&id);
 if(HasId(id)||error){bool unresolved=false;
 if(DAT_1458cf080->FUN_14011b060(id)){
 signed char kind=0;buffer->FUN_140d06e20(&kind,1,1);
 if(kind!=-1){form=FUN_140717660(kind);DAT_145a73360->FUN_140cde190(id,form->id);form->Load(buffer);_InterlockedIncrement(&form->refs);}
 else{unresolved=true;form=(Form*)(size_t)id;}
 }else{Form* p=FUN_140152c90(id);if(!p||p->type!=0x52)p=0;form=p;if(p)_InterlockedIncrement(&p->refs);}
 signed char kind=-1;buffer->FUN_140d06e20(&kind,1,1);
 if(kind!=-1){{FUN_1400244d0(&lock,0);Payload* p=payload;if(p){payload=0;p->Delete(1);}lock.Unlock();}if(form){form->FUN_140718190(kind);Payload* p=form->FUN_140e228f0();FUN_140e22530(p);if(p){LoadContext context;FUN_140e22b90(&context,buffer,form);p->Load(&context);}}
 else{Payload* p=FUN_140e229c0(kind);FUN_140e22530(p);if(p){LoadContext context;FUN_140e22b90(&context,buffer,form);p->Load(&context);}FUN_140e22530(0);}}
 else {FUN_1400244d0(&lock,0);Payload* p=payload;if(p){payload=0;p->Delete(1);}lock.Unlock();}
 buffer->FUN_140d06e20(&f1c,4,4);buffer->FUN_140d06e20(&f20,4,4);buffer->FUN_140d06e20(&f24,4,4);buffer->FUN_140d06e20(&f28,2,2);buffer->FUN_140d06e20(&f2a,1,1);buffer->FUN_140d06e20(&f2b,1,1);buffer->FUN_140009f10(&f18);
 if(unresolved)f2a|=1;if(error)FUN_140e218b0();
 }
}
}   // namespace f4m_140e21e90
