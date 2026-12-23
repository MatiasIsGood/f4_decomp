// src/f4staging/f4blk_141370000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141374150
namespace f4m_141374150 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141374150(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0xC0));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, char*, char*, uint32_t)>(value1))[2](value1, arg1, arg2, 0);
    }
}
}   // namespace f4m_141374150

// @f4 0x141374170
namespace f4m_141374170 {
// Interned-string helpers from BSSmallBlockAllocator/BSFixedString.
// src: BSFixedString
extern "C" void FUN_141b41d40(void** self, const char* text);
extern "C" void FUN_141b41ed0(void** self, const void* other);

// An interned string: one pointer to a reference-counted block.  src: BSFixedString
struct BSFixedString {
    void* data;  // +0x00

    BSFixedString(const char* text)
    {
        FUN_141b41d40(reinterpret_cast<void**>(this), text);
    }

    BSFixedString& operator=(const BSFixedString& other)
    {
        FUN_141b41ed0(reinterpret_cast<void**>(this), &other);
        return *this;
    }

    // Constructs an interned string in place.  src: BSFixedString ctor
    static void Construct(void** self, const char* text)
    {
        FUN_141b41d40(self, text);
    }
};

// The handler stored on the owner; the dispatch is its fourth virtual.
// src: reasoned name
struct Handler {
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Dispatch(int first, int second, int zero, BSFixedString* name);
};

// The owner of the handler.  src: reasoned name
struct Owner {
    char pad00[0xC0];
    Handler* handler;  // +0xC0
};

// Registers the static's destructor.  src: atexit
extern "C" char FUN_142936bcc(void (*destroy)());

// The destructor thunk and the "." literal the static is built from.
// src: reasoned name
extern "C" void DAT_142b57d10();
extern "C" char DAT_142c4bb83[];

// The lazily built static string and its guard.  src: reasoned name
extern "C" void* DAT_1458d4170;
extern "C" uint32_t DAT_1458d4178;

// Fills the caller's name from the static "." and forwards the request to the
// owner's handler.  src: reasoned name
void FUN_141374170(Owner* self, int first, int second, BSFixedString* name)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        BSFixedString::Construct(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }

    *name = *reinterpret_cast<BSFixedString*>(&DAT_1458d4170);

    Handler* handler = self->handler;
    if (handler != NULL)
        handler->Dispatch(first, second, 0, name);
}
}   // namespace f4m_141374170

// @f4 0x141374210
namespace f4m_141374210 {
struct BSFixedString_141374210
{
    uint64_t unk00;                       
    uint64_t unk08;                       
};

extern void FUN_141b41ca0(BSFixedString_141374210* str);
extern void FUN_141b41e60(BSFixedString_141374210* str);

struct LambdaCapture_141374210
{
    uint64_t arg;                         
    void* self;                           
};

struct CachedMessage_141374210
{
    const void* vtable;
    const void* data;
};

union ErrorOrCapture_141374210
{
    CachedMessage_141374210 message;
    LambdaCapture_141374210 capture;
};

union MessageOrString_141374210
{
    struct { uint64_t padding[1]; CachedMessage_141374210 message; } first;
    uint64_t words[4];
};

extern void FUN_14270a120(void* message);
extern void FUN_14270a8f0(void* logger, const void* message, int severity);
extern void FUN_14270a140(void* message);

extern char DAT_142d8dce0[];
extern char DAT_142d933e0[];

struct TickObject_141374210
{
    virtual void unk00() = 0;             
    virtual void unk08() = 0;             
    virtual void unk10() = 0;             
    virtual void unk18() = 0;             
    virtual void unk20(float dt) = 0;     
};

struct DumpObject_141374210
{
    virtual void unk00() = 0;             
    virtual void unk08() = 0;             
    virtual void unk10() = 0;             
    virtual void unk18() = 0;             
    virtual void unk20(const char* name, uint64_t arg) = 0;  
};

struct StateObject_141374210
{
    virtual void unk00() {}               
    virtual void unk08() {}               
    virtual void unk10() {}               
    virtual void unk18() {}               
    virtual void unk20() {}               
    virtual void unk28() {}               
    virtual uint64_t unk30() { return 0; } 
};

struct ErrorLogger_141374210
{
    uint8_t unk00[0x10];                  
};

struct GameVM_141374210
{
    uint8_t unk00[0xb0];                  
    TickObject_141374210* tickObject;     
    uint8_t unkB8[8];                     
    DumpObject_141374210* dumpObject;     
    uint8_t unkC8[0x68];                  
    ErrorLogger_141374210 logger;         
    uint8_t unk140[0xa0];                 
    StateObject_141374210 stateObject;    
};

extern float DAT_143845850;
extern float DAT_142c87544;
extern const char DAT_142d92e70[];
extern const char DAT_142ca0304[];

extern void FUN_141373230(GameVM_141374210* vm, bool freeze);
extern int64_t FUN_141b158f0();
extern bool FUN_1413734e0(const GameVM_141374210* vm);
extern void FUN_141372150(GameVM_141374210* vm, float dt);
extern const BSFixedString_141374210& FUN_140158810();

extern void FUN_1412cbbf0(void* obj, const char* name, uint64_t arg, const BSFixedString_141374210& str, const ErrorLogger_141374210& logger);
extern void FUN_1412ec210(void* obj, const char* name, uint64_t arg, const BSFixedString_141374210& str, void* extra);
extern void FUN_141313910(void* obj, const char* name, uint64_t arg, const ErrorLogger_141374210& logger);
extern void FUN_14147b100(void* obj, const char* name, uint64_t arg, const BSFixedString_141374210& str, const ErrorLogger_141374210& logger);
extern void FUN_141328a50(void* obj, const char* name, uint64_t arg, const BSFixedString_141374210& str, const ErrorLogger_141374210& logger);
extern void FUN_141330eb0(void* obj, const char* name, uint64_t arg, const BSFixedString_141374210& str, const ErrorLogger_141374210& logger);
extern void FUN_141337860(void* obj, const char* name, uint64_t arg, const BSFixedString_141374210& str, const ErrorLogger_141374210& logger);
extern void FUN_141353f60(void* obj, const char* name, uint64_t arg, const BSFixedString_141374210& str, const ErrorLogger_141374210& logger);
extern void FUN_14146c220(void* obj, const char* name, uint64_t arg, const BSFixedString_141374210& str, const ErrorLogger_141374210& logger);
extern void FUN_14146e7c0(void* obj, const char* name, uint64_t arg, const BSFixedString_141374210& str, const ErrorLogger_141374210& logger);
extern void FUN_141474f60(void* obj, const char* name, uint64_t arg, const BSFixedString_141374210& str, const ErrorLogger_141374210& logger);
extern void FUN_14147fc40(void* obj, const char* name, uint64_t arg, const BSFixedString_141374210& str, const ErrorLogger_141374210& logger);

extern void* DAT_145adc8f8;
extern void* DAT_145adcbb0;
extern void* DAT_145adccc0;
extern void* DAT_1459da220;
extern void* DAT_145adcde0;
extern void* DAT_1459da228;
extern void* DAT_145adcf00;
extern void* DAT_145add090;
extern void* DAT_145add3c0;
extern void* DAT_1459da230;
extern void* DAT_145add3c8;
extern void* DAT_145add3d0;

void FUN_141374210(GameVM_141374210* vm, uint64_t arg)
{
    if (arg == vm->stateObject.unk30())
        return;
    if (!vm->dumpObject)
        return;

    ErrorOrCapture_141374210 errorOrCapture;
    FUN_141373230(vm, true);
    int64_t startTime = FUN_141b158f0();
    int64_t timeout = (int64_t)(DAT_142c87544 * DAT_143845850);
    bool timedOut = false;

    if (!FUN_1413734e0(vm))
    {
        do
        {
            if (timedOut)
                break;
            FUN_141372150(vm, 0.0f);
            vm->tickObject->unk20(0.0f);
            if (FUN_141b158f0() - startTime > timeout)
            {
                BSFixedString_141374210 str;
                FUN_14270a120(&errorOrCapture.message);
                errorOrCapture.message.vtable = DAT_142d8dce0;
                errorOrCapture.message.data = DAT_142d92e70;
                FUN_141b41ca0(&str);
                FUN_14270a8f0(&vm->logger, &errorOrCapture.message, 2);
                FUN_141b41e60(&str);
                FUN_14270a140(&errorOrCapture.message);
                timedOut = true;
            }
        } while (!FUN_1413734e0(vm));
        if (timedOut)
            goto skipDumps;
    }

    {
        MessageOrString_141374210 mos;
        errorOrCapture.capture.arg = arg;
        errorOrCapture.capture.self = vm;
        FUN_14270a120(&mos.first.message);
        mos.first.message.vtable = DAT_142d933e0;
        mos.first.message.data = &errorOrCapture.capture;
        FUN_141b41ca0((BSFixedString_141374210*)&mos.words[3]);
        FUN_14270a8f0(&vm->logger, &mos.first.message, 0);
        FUN_141b41e60((BSFixedString_141374210*)&mos.words[3]);
        FUN_14270a140(&mos.first.message);
    }

    vm->dumpObject->unk20(DAT_142ca0304, arg);
    void* animMgr = DAT_145adc8f8;
    FUN_1412cbbf0(animMgr, DAT_142ca0304, arg, FUN_140158810(), vm->logger);
    void* tick = vm->tickObject;
    void* mgr1 = DAT_145adcbb0;
    FUN_1412ec210(mgr1, DAT_142ca0304, arg, FUN_140158810(), tick);
    FUN_141313910(DAT_145adccc0, DAT_142ca0304, arg, vm->logger);
    void* mgr3 = DAT_1459da220;
    FUN_14147b100(mgr3, DAT_142ca0304, arg, FUN_140158810(), vm->logger);
    void* mgr4 = DAT_145adcde0;
    FUN_141328a50(mgr4, DAT_142ca0304, arg, FUN_140158810(), vm->logger);
    void* mgr5 = DAT_1459da228;
    FUN_141330eb0(mgr5, DAT_142ca0304, arg, FUN_140158810(), vm->logger);
    void* mgr6 = DAT_145adcf00;
    FUN_141337860(mgr6, DAT_142ca0304, arg, FUN_140158810(), vm->logger);
    void* mgr7 = DAT_145add090;
    FUN_141353f60(mgr7, DAT_142ca0304, arg, FUN_140158810(), vm->logger);
    void* mgr8 = DAT_145add3c0;
    FUN_14146c220(mgr8, DAT_142ca0304, arg, FUN_140158810(), vm->logger);
    void* mgr9 = DAT_1459da230;
    FUN_14146e7c0(mgr9, DAT_142ca0304, arg, FUN_140158810(), vm->logger);
    void* mgr10 = DAT_145add3c8;
    FUN_141474f60(mgr10, DAT_142ca0304, arg, FUN_140158810(), vm->logger);
    void* mgr11 = DAT_145add3d0;
    FUN_14147fc40(mgr11, DAT_142ca0304, arg, FUN_140158810(), vm->logger);

skipDumps:
    FUN_141373230(vm, false);
}
}   // namespace f4m_141374210

// @f4 0x141374820
namespace f4m_141374820 {
extern uint8_t DAT_143815110;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_141374820(char* arg0)
{
    uint8_t value1 = DAT_143815110;
    if (value1 != 0) {
        return (arg0 + 0x4F0);
    }
    return 0;
}
}   // namespace f4m_141374820

// @f4 0x141374da0
namespace f4m_141374da0 {
struct Request;
void FUN_14054a210(void* member) throw();
void* FUN_1413831f0() throw();
void FUN_141383e10(void* source, Request* request) throw();

extern const int DAT_1436f1284;
extern __declspec(thread) int DAT_146a8c9c0;

// The part of a request that owns something and is released with it.
struct RequestDetails {
    RequestDetails() throw() : count(0), limit(0), extra(0), source(&DAT_1436f1284), tail(0) {}
    ~RequestDetails() throw() { FUN_14054a210(this); }

    uint32_t GetCount() const throw() { return count; }
    uint32_t GetLimit() const throw() { return limit; }

    uint32_t unk00;
    uint32_t count;
    uint32_t limit;
    uint32_t extra;
    const void* source;
    uint64_t unk18;
    uint64_t tail;
};

static bool Same(const uint32_t& a, const uint32_t& b) throw() { return a == b; }
static bool Differ(const uint32_t& a, const uint32_t& b) throw() { return a != b; }

struct Request {
    void* unk00;
    RequestDetails details;
};

// Switches the thread's mode for as long as it lives.
struct ModeScope {
    ModeScope(int mode) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = mode; }
    ~ModeScope() throw() { DAT_146a8c9c0 = saved; }

    int saved;
};

struct Worker {
    void FUN_141374da0() throw();
};

void FUN_141374840(Worker* worker, Request* request, void* a, void* b, void* c) throw();

// Fills a request from the shared source, with the thread's mode set to 0x12 meanwhile, and runs it when it asks for anything.
void Worker::FUN_141374da0() throw()
{
    ModeScope scope(0x12);
    Request request;
    FUN_141383e10(FUN_1413831f0(), &request);
    if (request.details.count - request.details.limit != 0) {
        FUN_141374840(this, &request, 0, 0, 0);
    }
}
}   // namespace f4m_141374da0

// @f4 0x141374e60
namespace f4m_141374e60 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_141374e60 {
    uint8_t unk00[0x604];
    BSSpinLock lock;
    uint32_t val60c;
};

uint32_t FUN_141374e60(Obj_141374e60* self) {
    LockGuard guard(&self->lock);
    return self->val60c;
}
}   // namespace f4m_141374e60

// @f4 0x141374ed0
namespace f4m_141374ed0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_141374ed0 {
    uint8_t unk00[0x604];
    BSSpinLock lock;
    uint32_t unk60c;
    uint32_t val610;
};

uint32_t FUN_141374ed0(Obj_141374ed0* self) {
    LockGuard guard(&self->lock);
    return self->val610;
}
}   // namespace f4m_141374ed0

// @f4 0x141374f40
namespace f4m_141374f40 {
struct SpinLock
{
    uint32_t owner;
    volatile long count;

    void Unlock()
    {
        const long previous = count;
        const long remaining = previous - 1;
        if (remaining == 0)
        {
            owner = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&count, 0, previous);
        }
        else
        {
            _InterlockedDecrement(&count);
        }
    }
};

void FUN_1400244d0(SpinLock* lock, uint32_t spinCount);

struct LockScope
{
    SpinLock* lock;

    void Enter(SpinLock* acquired)
    {
        lock = acquired;
        FUN_1400244d0(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Unlock();
    }
};

struct ScriptState
{
    uint8_t stateHeader[0x604];
    SpinLock stateLock;
    uint32_t pendingCount;
    uint32_t completedCount;
    uint32_t state;
};

uint32_t FUN_141374f40(ScriptState* script)
{
    LockScope scope;
    scope.Enter(&script->stateLock);
    const uint32_t state = script->state;
    scope.Leave();
    return state;
}
}   // namespace f4m_141374f40

// @f4 0x141374fb0
namespace f4m_141374fb0 {
struct Object;
struct Arg5;
class Type2_0;
class Type3_b0;

struct Object
{
	char pad00[0xb0];
	Type3_b0* pb0;
};

struct Arg5
{
	Type2_0* p0;
};

class Type2_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual unsigned __int64 V4();
};

class Type3_b0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, Arg5*);
};

unsigned __int64 FUN_141375060(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, Arg5*);

unsigned __int64 FUN_141374fb0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, Arg5* apArg5)
{
	Type2_0* v0 = (Type2_0*)apArg5->p0;
	if (v0)
	{
	v0->V3();
	}
	apThis->pb0->V43(auiArg1, auiArg2, auiArg3, auiArg4, apArg5);
	unsigned __int64 r2 = FUN_141375060(apThis, auiArg1, auiArg2, auiArg3, auiArg4, apArg5);
	Type2_0* v1 = (Type2_0*)apArg5->p0;
	unsigned __int64 v2;
	v2 = r2;
	if (v1)
	{
	unsigned __int64 r3 = v1->V4();
	v2 = r3;
	}
	return v2;
}
}   // namespace f4m_141374fb0
