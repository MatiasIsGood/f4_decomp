// src/f4staging/f4blk_1425f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <assert.h>
#include <atomic>
#include <new>

// @f4 0x1425fb030
namespace f4m_1425fb030 {
class LoadQueue {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual bool IsDone();
};

struct WorldLoader {
    void FUN_1425f5610();
    void FUN_1425f5f30();
    void FUN_1425fb510();
    void FUN_1425fb5d0();
    void FUN_1425fb030();

    uint8_t unk00[0x1b260];
    uint32_t state;
    uint8_t unk1b264[0x138c];
    LoadQueue queue;
};

// Advances the loader state machine.
void WorldLoader::FUN_1425fb030() {
    switch (state) {
    case 0:
    case 4:
        FUN_1425f5610();
        break;
    case 1:
        FUN_1425fb5d0();
        break;
    case 2:
        FUN_1425fb510();
        break;
    case 3:
        FUN_1425f5610();
        if (queue.IsDone()) {
            state = 4;
            FUN_1425f5f30();
        }
        break;
    }
}
}   // namespace f4m_1425fb030

// @f4 0x1425fb470
namespace f4m_1425fb470 {
void FUN_1425ab7e0(void* __restrict apArg1) throw();
void FUN_1425fb470(void* apArg1)
{
    if (*(void**)((char*)apArg1 + 0x1c7f0) != nullptr)
        return;

    auto t2 = (char*)apArg1;
    apArg1 = t2 + 0x1c7d8;
    *(void**)((char*)apArg1 + 24) = nullptr;
    auto t3 = (char*)apArg1;
    t3[0x20] = 0;
    auto t1 = (char*)apArg1;
    *(void**)((char*)apArg1 + 8) = (*(void**)(t1));
    FUN_1425ab7e0(apArg1);
}
}   // namespace f4m_1425fb470

// @f4 0x1425fb4a0
namespace f4m_1425fb4a0 {
struct Obj {
    char m_pad_0x0[0x15d8];
    void* m_value;
};

void FUN_1425fb4a0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1425fb4a0

// @f4 0x1425fb4b0
namespace f4m_1425fb4b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1aac8];
    unsigned char m1aac8; // +0x1aac8
};

void FUN_1425ed960(void*);

void FUN_1425fb4b0(Object* apArg1)
{
    FUN_1425ed960(&apArg1->m1aac8);
}
}   // namespace f4m_1425fb4b0

// @f4 0x1425fb4c0
namespace f4m_1425fb4c0 {
void FUN_1425f5610();

void FUN_1425fb4c0(void)
{
    FUN_1425f5610();
    return;
}
}   // namespace f4m_1425fb4c0

// @f4 0x1425fb4d0
namespace f4m_1425fb4d0 {
uint64_t FUN_1425f5610();
class DispatchInterface1425fb4d0_18 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_1425f5f30(uint64_t);

uint64_t FUN_1425fb4d0(uint64_t arg1)
{
    FUN_1425f5610();
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface1425fb4d0_18*>(arg1 + 0x1c5f0)->Invoke();
    if (static_cast<uint8_t>(callResult2) == 0) {
        return callResult2;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x1b260) = 4;
    return FUN_1425f5f30(arg1);
}
}   // namespace f4m_1425fb4d0

// @f4 0x1425fb510
namespace f4m_1425fb510 {
extern "C" void FUN_1425f5610(void* self);
extern "C" void FUN_1426427e0(void* self);
extern "C" __declspec(dllimport) long long _Xtime_get_ticks();

struct Cls_1425fb510 {
    uint8_t unk00[0x450];
    uint8_t unk450[0x1b260 - 0x450];
    uint32_t unk_1b260;
    uint8_t unk_1b264[0x1c5f0 - 0x1b264];
    uint8_t unk_1c5f0[0x1c628 - 0x1c5f0];
    long long unk_1c628;
    uint8_t unk_1c630[0x1c7c8 - 0x1c630];
    long long unk_1c7c8;
};

extern "C" void FUN_1425fb510(Cls_1425fb510* self)
{
    FUN_1425f5610(self);

    void** vtbl = *reinterpret_cast<void***>(self->unk_1c5f0);
    void* obj = reinterpret_cast<void*(*)(void*)>(vtbl[7])(self->unk_1c5f0);

    long long base = self->unk_1c628;
    void** vtbl2 = *reinterpret_cast<void***>(obj);
    long long val = reinterpret_cast<long long(*)(void*)>(vtbl2[5])(obj);
    if (val + base != 0) {
        goto checkTime;
    }

    {
        void** vtbl3 = *reinterpret_cast<void***>(self->unk450);
        if (!reinterpret_cast<bool(*)(void*)>(vtbl3[4])(self->unk450)) {
            goto checkTime;
        }
        void** vtbl4 = *reinterpret_cast<void***>(self->unk450);
        void* r = reinterpret_cast<void*(*)(void*)>(vtbl4[2])(self->unk450);
        if (*reinterpret_cast<void**>(r) == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 8)) {
            goto doReset;
        }
    }

checkTime:
    if (self->unk_1c7c8 >= _Xtime_get_ticks()) {
        return;
    }

doReset:
    self->unk_1b260 = 3;
    FUN_1426427e0(self->unk_1c5f0);
}
}   // namespace f4m_1425fb510

// @f4 0x1425fb5d0
namespace f4m_1425fb5d0 {
extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern int64_t DAT_1438b6b40;

class Peer_1425fb5d0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual bool IsReady();     // 0x28
};

struct Client_1425fb5d0 {
    char pad0[0x1a950];
    Peer_1425fb5d0 peer;
    char pad1[0x1b260 - 0x1a950 - sizeof(Peer_1425fb5d0)];
    int state;
    char pad2[0x1c7c8 - 0x1b264];
    int64_t deadline;
};

void FUN_1425f5610(Client_1425fb5d0* c);
void FUN_1425faf40(Client_1425fb5d0* c);

void FUN_1425fb5d0(Client_1425fb5d0* self) {
    FUN_1425f5610(self);
    if (self->peer.IsReady()) {
        FUN_1425faf40(self);
        self->state = 2;
        self->deadline = _Xtime_get_ticks() + DAT_1438b6b40 * 10000;
    }
}
}   // namespace f4m_1425fb5d0

// @f4 0x1425fb630
namespace f4m_1425fb630 {
struct State_1425fb630 { unsigned char unknown[0x910]; unsigned active; };
struct Owner_1425fb630 { unsigned char unknown[0x1a950]; State_1425fb630 state; };
void FUN_1426427e0(State_1425fb630*);

void FUN_1425fb630(Owner_1425fb630* self)
{
    self->state.active = 1;
    FUN_1426427e0(&self->state);
}
}   // namespace f4m_1425fb630

// @f4 0x1425fb800
namespace f4m_1425fb800 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425fb800(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425fb800

// @f4 0x1425fb840
namespace f4m_1425fb840 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425fb840(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425fb840

// @f4 0x1425fb910
namespace f4m_1425fb910 {
// Same code as 0x140185cb0 (matched). Original name unknown.

struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_1425fb910(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_1425fb910

// @f4 0x1425fb920
namespace f4m_1425fb920 {
extern void* (*DAT_1466a3990)(void* source); // opens a handle on the source

// src: reasoned (an opened handle and its source)
struct Handle_1425fb920
{
    Handle_1425fb920(void* source);

    void* handle; // 0x00
    void* source; // 0x08
};

// Constructor: opens the source; keeps it only when the open succeeded.
Handle_1425fb920::Handle_1425fb920(void* s) : handle(NULL), source(NULL)
{
    handle = DAT_1466a3990(s);
    if (handle)
        source = s;
}
}   // namespace f4m_1425fb920

// @f4 0x1425fb960
namespace f4m_1425fb960 {
extern void (*DAT_1466a3998)(void* memory);   // the library's free function

struct CompressorBuffer
{
    void* memory;
    uint64_t size;
};

// Frees the memory of one of the compressor's buffers (run for each entry when the array goes out of scope).
void FUN_1425fb960(CompressorBuffer* buffer)
{
    if (buffer->memory)
        DAT_1466a3998(buffer->memory);
}
}   // namespace f4m_1425fb960

// @f4 0x1425fb9a0
namespace f4m_1425fb9a0 {
extern "C" void* DAT_1466a3998;
extern "C" void* DAT_1466a3990;

struct Cls_1425fb9a0 {
    void* ptr;
    void* unk08;
};

extern "C" bool FUN_1425fb9a0(Cls_1425fb9a0* self, void* arg)
{
    void* p = self->ptr;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1466a3998)(p);
        self->unk08 = nullptr;
    }
    void* r = reinterpret_cast<void*(*)(void*)>(DAT_1466a3990)(arg);
    self->ptr = r;
    if (r != nullptr) {
        self->unk08 = arg;
        return true;
    }
    return false;
}
}   // namespace f4m_1425fb9a0

// @f4 0x1425fba00
namespace f4m_1425fba00 {
__int64 FUN_1425fba00(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1425fba00

// @f4 0x1425fba10
namespace f4m_1425fba10 {
extern uint8_t DAT_1466a3988;
extern uint64_t DAT_1466a3990;
extern uint64_t DAT_1466a3998;
extern uint32_t DAT_1438b90a4;
extern char DAT_14304d7a8[];
extern char DAT_14304d7e0[];

struct GlobalPair_1425fba10 {
    uint64_t first;
    uint64_t second;
};

void FUN_1425fba10(GlobalPair_1425fba10* pair, const uint32_t* value)
{
    if (DAT_1466a3988)
    {
        _wassert((const wchar_t*)DAT_14304d7e0, (const wchar_t*)DAT_14304d7a8, 15);
    }
    DAT_1466a3988 = 1;
    DAT_1466a3990 = pair->first;
    DAT_1466a3998 = pair->second;
    DAT_1438b90a4 = *value;
}
}   // namespace f4m_1425fba10

// @f4 0x1425fbac0
namespace f4m_1425fbac0 {
struct HandlePair
{
    unsigned __int64 m_uiHandle;
    unsigned __int64 m_uiContext;
};
extern HandlePair DAT_1466a3990;
extern unsigned char DAT_1466a3988;
void FUN_1425fbac0(void)
{
    HandlePair kZero;
    kZero.m_uiHandle = 0;
    kZero.m_uiContext = 0;
    DAT_1466a3990 = kZero;
    DAT_1466a3988 = (unsigned char)kZero.m_uiHandle;
}
}   // namespace f4m_1425fbac0

// @f4 0x1425fbae0
namespace f4m_1425fbae0 {
// Answers the block's secondary link.
void* FUN_1425fbae0(void** block)
{
    return block[1];
}
}   // namespace f4m_1425fbae0

// @f4 0x1425fbaf0
namespace f4m_1425fbaf0 {
// mov eax, dword ptr [rip -> DAT_1466a39a0]. // src: reasoned name

extern "C" { extern int DAT_1466a39a0; }

int FUN_1425fbaf0(void)
{
    return DAT_1466a39a0;
}
}   // namespace f4m_1425fbaf0

// @f4 0x1425fbb00
namespace f4m_1425fbb00 {
extern int DAT_1466a39a0;
extern unsigned char DAT_1430578a0[];
int FUN_14264b840(void*);

void FUN_1425fbb00()
{
    DAT_1466a39a0 = FUN_14264b840(DAT_1430578a0);
}
}   // namespace f4m_1425fbb00

// @f4 0x1425fbb20
namespace f4m_1425fbb20 {
// Does nothing (an empty override or callback).
void FUN_1425fbb20()
{
}
}   // namespace f4m_1425fbb20

// @f4 0x1425fbb30
namespace f4m_1425fbb30 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425fbb30(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425fbb30

// @f4 0x1425fbb70
namespace f4m_1425fbb70 {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace bnet {

class BaseCallback;

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace bnet

bnet::UniquePtr<bnet::BaseCallback> FUN_1425fbb70(
    bnet::UniquePtr<bnet::BaseCallback>&& ptr,
    void (*newDeleter)(bnet::BaseCallback*))
{
    bnet::UniquePtr<bnet::BaseCallback> tmp(ptr.Release(), newDeleter);
    bnet::UniquePtr<bnet::BaseCallback> result;
    result.Swap(tmp);
    return result;
}
}   // namespace f4m_1425fbb70

// @f4 0x1425fbba0
namespace f4m_1425fbba0 {
extern const char DAT_1425fbb30[];
void FUN_1425fbb70(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1425fbba0(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1425fbb70(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_1425fbba0

// @f4 0x1425fbc10
namespace f4m_1425fbc10 {
// FUN_1425fbc10: constructor of the non-thread-safe bnet job composite (src: RTTI vftables).
extern "C" {
void FUN_1425ec320(void* self);                 // base constructor
void FUN_1425ec3a0(void* self);                 // base destructor
void FUN_142937244(void* first, unsigned int itemSize, int count,
                   void (*ctor)(void*), void (*dtor)(void*));  // `eh vector constructor iterator'
void FUN_1429372a8(void* first, unsigned int itemSize, unsigned int count,
                   void (*dtor)(void*));        // `eh vector destructor iterator'
void DAT_1425fbec0(void*);                      // element constructor
void DAT_1425fc150(void*);                      // element destructor
char DAT_14304db98[];                           // bnet::Job vftable
char DAT_14304dbe8[];                           // bnet::IJobCollection vftable
char DAT_14304db58[];                           // bnet::ProducerConsumerQueue vftable
}

struct Element {
    void* a;
    void* b;
    void* c;
};

struct Queue {
    void* vtbl;      // +0
    int state;       // +8
    Element elems[2]; // +0x10
};

struct Composite {
    void* jobVtbl;     // +0x00
    char pad08[0x10];  // +0x08
    void* collVtbl;    // +0x18
    char pad20[0xc0];  // +0x20
    Queue queue;       // +0xe0
};

void* FUN_1425fbc10(Composite* self)
{
    Queue* q;
    try {
        try {
            FUN_1425ec320(self);
        } catch (...) {
            throw;
        }
        self->jobVtbl = DAT_14304db98;
        self->collVtbl = DAT_14304dbe8;
        q = &self->queue;
        q->vtbl = DAT_14304db58;
        q->state = 0;
        FUN_142937244(q->elems, 0x18, 2, DAT_1425fbec0, DAT_1425fc150);
    } catch (...) {
        q->vtbl = DAT_14304dbe8;
        FUN_1429372a8(q->elems, 0x18, 2, DAT_1425fc150);
        FUN_1425ec3a0(self);
        throw;
    }
    return self;
}
}   // namespace f4m_1425fbc10

// @f4 0x1425fbc90
namespace f4m_1425fbc90 {
extern void* (*DAT_1465a34b8)(unsigned int size);

namespace bnet { enum BNetError { kNoError = 0 }; }

namespace bnet { namespace _impl {

class RefCount
{
public:
    RefCount()
    {
        count = 1;
    }
    virtual ~RefCount();
    std::atomic<long> count;        // 0x08
};

namespace FUN_1425ddfa0 { class Mutex { public: Mutex(); char nativeMutex[0x28]; }; }

class SharedMutex : public RefCount
{
public:
    SharedMutex() {}
    virtual ~SharedMutex();
    FUN_1425ddfa0::Mutex mutex;  // 0x10
};

class AsyncOperation;

namespace FUN_14264b970 { class ObservableBase { public: ObservableBase(); virtual ~ObservableBase(); void* owner; }; }

template <class T, class E>
class Observable : public FUN_14264b970::ObservableBase
{
public:
    Observable();
    virtual ~Observable() {}
    void* observer;
    SharedMutex* pMutex;        // 0x18
};

// src: RTTI
template<> Observable<AsyncOperation, BNetError>::Observable()
{
    observer = 0;
    void* memory = DAT_1465a34b8(sizeof(SharedMutex));
    pMutex = ::new (memory) SharedMutex;
}


}}
}   // namespace f4m_1425fbc90

// @f4 0x1425fbd20
namespace f4m_1425fbd20 {
extern uint8_t DAT_14304db58;
extern uint8_t DAT_1425fc150;
extern uint8_t DAT_1425fbec0;

void FUN_142937244(void* lanes, uint64_t itemSize, int count, const void* ctor, const void* dtor);

// One queue lane.
struct Lane_1425fbd20
{
    void* m0;
    void* m8;
    void* m10;
};

// Base holding the vtable; destroyed out of line.
struct QueueBase_1425fbd20
{
    QueueBase_1425fbd20(void* vtbl) : vtable(vtbl) {}
    ~QueueBase_1425fbd20();
    void* vtable;
};

// src: RTTI (bnet::ProducerConsumerQueue<UniquePtr<Job>, NonThreadSafe>)
struct Queue_1425fbd20 :QueueBase_1425fbd20
{
    Queue_1425fbd20();

    int m_count;
    Lane_1425fbd20 m_lanes[2];
};

Queue_1425fbd20::Queue_1425fbd20()
    : QueueBase_1425fbd20(&DAT_14304db58)
    , m_count(0)
{
    FUN_142937244(m_lanes, sizeof(Lane_1425fbd20), 2, &DAT_1425fbec0, &DAT_1425fc150);
}
}   // namespace f4m_1425fbd20

// @f4 0x1425fbd80
namespace f4m_1425fbd80 {
extern void* DAT_14304dbf8[];
extern void* DAT_14304dc48[];
void FUN_1425fbc10(void* apThis);

void** FUN_1425fbd80(void** apThis)
{
	FUN_1425fbc10(apThis);
	apThis[0] = DAT_14304dbf8;
	apThis[3] = DAT_14304dc48;
	return apThis;
}
}   // namespace f4m_1425fbd80

// @f4 0x1425fbdb0
namespace f4m_1425fbdb0 {
extern void* DAT_14304daf8[];
extern void* DAT_14304db48[];
void FUN_1425ec320(void* apThis);

void** FUN_1425fbdb0(void** apThis)
{
	FUN_1425ec320(apThis);
	apThis[0] = DAT_14304daf8;
	apThis[3] = DAT_14304db48;
	return apThis;
}
}   // namespace f4m_1425fbdb0

// @f4 0x1425fbde0
namespace f4m_1425fbde0 {
// src: RTTI — bnet::SuspendFlow constructor (vtable symbols in binary).
extern "C" void FUN_1425fccc0(void* self, void* arg1) throw(...);
extern "C" long _InterlockedExchange(volatile long* target, long value);

struct ResultSlot {
    void* pad00;
    void* field_08;
};

struct Result148 {
    ResultSlot* ptr;
    void (*del)(void*);
    ~Result148() throw(...);
};

struct Arg3 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual Result148 f4();
};

namespace bnet {
namespace ta {
    struct NonThreadSafe {};
    struct ErrorPropagation {};
}
struct Job {
    char pad08[0x10];
    virtual void j0() = 0;
};
struct IJobCollection {
    virtual void c0() = 0;
};
namespace _impl {
    class AsyncOperation {
        virtual ~AsyncOperation() throw(...) {}
    };
    template<class T, class E>
    struct Observable {
        Observable() throw(...);
        virtual ~Observable() throw(...);
        void* field_08;
        char pad10[0x18];
    };
}
enum BNetError {};
}

namespace FUN_1425fbc10 {
struct Composite : bnet::Job, bnet::IJobCollection {
    char pad_rest[0x100];
    Composite();
    virtual ~Composite() throw(...);
};
}

namespace bnet {
template<class T, class E>
struct Sequence : FUN_1425fbc10::Composite {
    virtual ~Sequence() throw(...);
};

struct SuspendFlow
    : Sequence<ta::NonThreadSafe, ta::ErrorPropagation>
    , _impl::Observable<_impl::AsyncOperation, BNetError>
{
    Result148 result_148;
    void* src_158;
    unsigned long long scale_160;
    long flags_168;
    SuspendFlow(void* arg1, void** arg2, Arg3* arg3);
};

SuspendFlow::SuspendFlow(void* arg1, void** arg2, Arg3* arg3)
    : Sequence<ta::NonThreadSafe, ta::ErrorPropagation>()
    , _impl::Observable<_impl::AsyncOperation, BNetError>()
    , result_148(arg3->f4())
{
    src_158 = *arg2;
    scale_160 = 0;
    _InterlockedExchange(&flags_168, 0);
    void* srcField = field_08;
    ResultSlot* dst = result_148.ptr;
    dst->field_08 = srcField;
    FUN_1425fccc0(this, arg1);
}
}
}   // namespace f4m_1425fbde0

// @f4 0x1425fbec0
namespace f4m_1425fbec0 {
// Same code as 0x1418f09f0 (matched). Original name unknown.

struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
};

Object* FUN_1425fbec0(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1425fbec0

// @f4 0x1425fbee0
namespace f4m_1425fbee0 {
// Bethesda.net client: destructor body of a job holding a two-slot producer/consumer queue of owned jobs
// (queue vtable by RTTI: bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>>). Real name unknown.

namespace bnet
{
    class Job;

    template <class T>
    class UniquePtr
    {
    public:
        ~UniquePtr();

        T* pObject;
        void (*pDeleter)(T*);
        void* pContext;
    };

    template <class T>
    class IProducerConsumerQueue
    {
    public:
        virtual ~IProducerConsumerQueue() {}
        virtual bool Push(T& arItem);
    };

    template <class T, class Slot, unsigned int N>
    class __declspec(novtable) FixedProducerConsumerQueue : public IProducerConsumerQueue<T>
    {
    public:
        unsigned int uiHead;
        unsigned int uiTail;
        Slot kItems[N];
    };

    class JobBase;
}

// One queue slot: an owned job (the slot destructor, at the address below, is not bound to a name yet).
namespace FUN_1425fc150
{
    struct JobSlot
    {
        ~JobSlot();

        bnet::Job* pJob;
        void (*pDeleter)(bnet::Job*);
        void* pContext;
    };
}

void FUN_1425ec3a0(bnet::JobBase* apThis);

namespace bnet
{
    class JobBase
    {
    public:
        ~JobBase() { FUN_1425ec3a0(this); }

        char unk00[0xe0];
    };

    class QueuedJob : public JobBase
    {
    public:
        FixedProducerConsumerQueue<UniquePtr<Job>, FUN_1425fc150::JobSlot, 2> kQueue;   // e0
    };
}

void FUN_1425fbee0(bnet::QueuedJob* apThis)
{
    apThis->~QueuedJob();
}
}   // namespace f4m_1425fbee0

// @f4 0x1425fbf40
namespace f4m_1425fbf40 {
namespace bnet { enum BNetError { kNoError = 0 }; }

namespace bnet { namespace _impl {

class AsyncOperation
{
public:
    virtual ~AsyncOperation() {}
    void* pad08;
};

template <class T, class E>
class Observable;

}}

void FUN_1425fc630(void* self);

namespace bnet { namespace _impl {

template <class T, class E>
class Observable : public T
{
public:
    virtual ~Observable() { FUN_1425fc630(this); }
    void FUN_1425fbf40();
    void* node;                 // 0x10
    void* shared;               // 0x18
    void* value;                // 0x20
};

template <>
void Observable<AsyncOperation, BNetError>::FUN_1425fbf40()
{
    this->Observable<AsyncOperation, BNetError>::~Observable();
}

}}
}   // namespace f4m_1425fbf40

// @f4 0x1425fbf80
namespace f4m_1425fbf80 {
extern char DAT_143043068[];
extern void FUN_1425fc150(void* element);
extern void FUN_1429372a8(void* array, unsigned __int64 elementSize, int count, void (*destroy)(void*));
struct QueueElement_1425fbf80 { unsigned __int64 fields[3]; };
struct QueueBase_1425fbf80 { void* vtable; unsigned __int64 field08; ~QueueBase_1425fbf80() { vtable = DAT_143043068; } };
class FUN_1425fbf80 : public QueueBase_1425fbf80 { public: QueueElement_1425fbf80 elements[2]; ~FUN_1425fbf80(); };
FUN_1425fbf80::~FUN_1425fbf80() {
 FUN_1429372a8(elements, sizeof(QueueElement_1425fbf80), 2, FUN_1425fc150);
}
}   // namespace f4m_1425fbf80
