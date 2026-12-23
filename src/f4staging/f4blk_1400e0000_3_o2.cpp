// src/f4staging/f4blk_1400e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <Windows.h>

// @f4 0x1400e3270
namespace f4m_1400e3270 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x58];
	void** pVtable60;
	char pad68[0x70];
	unsigned __int64 ud8;
};

extern void* DAT_142c54b78[];
extern void* DAT_142c54c40[];
void FUN_1400e0e70(Object*, unsigned int);

Object* FUN_1400e3270(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	FUN_1400e0e70(apThis, (unsigned int)auiArg2);
	apThis->ud8 = auiArg1;
	apThis->pVtable = DAT_142c54b78;
	apThis->pVtable60 = DAT_142c54c40;
	return apThis;
}
}   // namespace f4m_1400e3270

// @f4 0x1400e32c0
namespace f4m_1400e32c0 {
class QueuedAnimationResource {
public:
    virtual void UnusedSlot0();
    virtual void UnusedSlot1();
    virtual void UnusedSlot2();
    virtual void UnusedSlot3();
    virtual void UnusedSlot4();
    virtual void UnusedSlot5();
    virtual void UnusedSlot6();
    virtual const char* Name() const;
};

struct QueuedAnimationObject {
    char reserved[0xD8];
    QueuedAnimationResource* resource;
};

extern const char DAT_142c551e8[];
int FUN_1400431d0(char* buffer, size_t capacity, const char* format, ...);

bool FUN_1400e32c0(QueuedAnimationObject* animation, char* buffer, unsigned int capacity) {
    const char* name = animation->resource->Name();
    FUN_1400431d0(buffer, capacity, DAT_142c551e8, name);
    return true;
}
}   // namespace f4m_1400e32c0

// @f4 0x1400e3310
namespace f4m_1400e3310 {
extern __declspec(thread) uint32_t DAT_146a8c6d4;

struct Query_1400e3310
{
    char pad[0x30];
    void* handler;
};

struct Source_1400e3310
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual Query_1400e3310* GetQuery();    // 0x48
};

struct Params_1400e3310
{
    uint32_t zeroLo;
    uint32_t zeroHi;
    uint8_t f0 : 1;
    uint8_t f1 : 1;
    uint8_t f2 : 1;
    uint8_t f3 : 1;
    uint8_t f4 : 1;
    uint8_t f5 : 1;
};

struct Queued_1400e3310
{
    char pad[0xc0];
    uint32_t count;
    char padc4[0xc];
    uint32_t last;
    char padd4[4];
    Source_1400e3310* source;

    void FUN_1400e3310();
};

void FUN_140160a20(Source_1400e3310* source, Queued_1400e3310* self, uint32_t tls);
void FUN_1401376b0(Queued_1400e3310* self, Source_1400e3310* source, Params_1400e3310* params);

void Queued_1400e3310::FUN_1400e3310()
{
    FUN_140160a20(source, this, DAT_146a8c6d4);
    Params_1400e3310 params;
    params.zeroLo = params.zeroHi = 0;
    params.f0 = 1;
    params.f1 = 0;
    params.f2 = 1;
    params.f3 = 1;
    params.f4 = 0;
    params.f5 = 1;
    Query_1400e3310* query = source->GetQuery();
    if (query && query->handler)
        params.f5 = 0;
    uint32_t saved = count;
    FUN_1401376b0(this, source, &params);
    if (saved < count)
        last = saved;
}
}   // namespace f4m_1400e3310

// @f4 0x1400e33c0
namespace f4m_1400e33c0 {
extern void* DAT_145fff088;
extern void FUN_141ca39b0(void* manager, void* task);
// src: RTTI for QueuedAnimationObject, reasoned dispatch of a task without a dependency.
void DispatchUnlinkedAnimationTask(void* task)
{
    const uint8_t* data = static_cast<const uint8_t*>(task);
    if (!*reinterpret_cast<void* const*>(data + 0x48) &&
        *reinterpret_cast<const uint32_t*>(data + 0x34) != 6) {
        FUN_141ca39b0(DAT_145fff088, task);
    }
}
}   // namespace f4m_1400e33c0

// @f4 0x1400e33f0
namespace f4m_1400e33f0 {
extern void* DAT_145ac64f0;
void FUN_140d5ae70(void*, void*);

void FUN_1400e33f0(void* apArg1)
{
    FUN_140d5ae70(DAT_145ac64f0, apArg1);
}
}   // namespace f4m_1400e33f0

// @f4 0x1400e3410
namespace f4m_1400e3410 {
// src: PC_PDB_2019 0x1400e3410
// BackgroundProcessThread::BackgroundProcessThread

extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* lpEventAttributes,
                                                              int bManualReset,
                                                              int bInitialState,
                                                              const char* lpName);
extern __declspec(thread) volatile int DAT_146a8c9c0;

class BSTaskThread
{
public:
    BSTaskThread();
    virtual void FUN_1424e8b00();
};

namespace IOManager
{
    class ProcessQueue
    {
    public:
        ProcessQueue();

        unsigned char m_pad[0x1280];
    };
}

class BackgroundProcessThread : public BSTaskThread
{
public:
    BackgroundProcessThread();
    virtual void FUN_1424e8a00();

    unsigned char m_pad08[0xF8];      // +0x0008
    IOManager::ProcessQueue m_kQueue; // +0x0100
    void* m_hEvent;                   // +0x1380
    unsigned int m_uiState;           // +0x1388
};

BackgroundProcessThread::BackgroundProcessThread()
    : BSTaskThread()
    , m_kQueue()
{
    m_hEvent = CreateEventA(0, 0, 1, 0);
    m_uiState = 0;

    DAT_146a8c9c0 = DAT_146a8c9c0;
}
}   // namespace f4m_1400e3410

// @f4 0x1400e3490
namespace f4m_1400e3490 {
extern void* DAT_142c54c60;
extern "C" __declspec(thread) volatile int DAT_146a8c9c0;
extern "C" void (*DAT_142c17508)(void*);

extern "C" void FUN_141ca2240();
extern "C" void FUN_141ca2200(void* p);
extern "C" void FUN_141b15b20(void* p);
extern "C" void FUN_141ca25e0(void* queue);

class BackgroundProcessThread
{
public:
    virtual ~BackgroundProcessThread();

private:
    uint8_t pad08[0x88];
    bool field90;
    uint8_t pad91[0x36f];
    void* field400;
    uint8_t pad408[0xf78];
    void* field1380;
};

// src: PC_PDB_2019 0x1400e3490
BackgroundProcessThread::~BackgroundProcessThread()
{
    *(void**)this = &DAT_142c54c60;
    field90 = true;
    FUN_141ca2240();
    FUN_141b15b20(this);
    DAT_146a8c9c0 = DAT_146a8c9c0;
    DAT_142c17508(field1380);
    FUN_141ca25e0((uint8_t*)this + 0x100);
    FUN_141ca2200(this);
}
}   // namespace f4m_1400e3490

// @f4 0x1400e3710
namespace f4m_1400e3710 {
struct Widget
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    int unk40;
};

extern int (*DAT_142c175c0)();
extern void (*DAT_142c172a0)(void* target, int index, int value);

void FUN_141ca2240(void* self);

void FUN_1400e3710(Widget* self)
{
    int saved = self->unk40;
    if (saved != DAT_142c175c0())
    {
        FUN_141ca2240(self);
        DAT_142c172a0(*(void**)((char*)self + 0x1380), -1, 0);
    }
}
}   // namespace f4m_1400e3710

// @f4 0x1400e3760
namespace f4m_1400e3760 {
extern "C" {
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) int __stdcall SetEvent(void* eventHandle);
void FUN_141ca2240(void* object);
}

// src: reasoned name from the owning thread check and event signal.
void SignalEventFromOtherThread(void* object)
{
    const unsigned char* bytes = static_cast<const unsigned char*>(object);
    const uint32_t owningThread = *reinterpret_cast<const uint32_t*>(bytes + 0x40);
    if (owningThread != GetCurrentThreadId()) {
        FUN_141ca2240(object);
        SetEvent(*reinterpret_cast<void* const*>(bytes + 0x1380));
    }
}
}   // namespace f4m_1400e3760

// @f4 0x1400e37a0
namespace f4m_1400e37a0 {
// FUN_1400e37a0: runs FUN_141ca2640 on its part at +0x100, then FUN_141ca2240 on itself.
// src: reasoned (name unknown)
struct Inner_1400e37a0 {
    uint64_t unk00;  // 00

    void FUN_141ca2640();
};

struct Object_1400e37a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_1400e37a0 part;  // 100

    void FUN_141ca2240();
    void FUN_1400e37a0();
};

void Object_1400e37a0::FUN_1400e37a0()
{
    part.FUN_141ca2640();
    FUN_141ca2240();
}
}   // namespace f4m_1400e37a0

// @f4 0x1400e3810
namespace f4m_1400e3810 {
// src: reasoned — polls the object's wait handle without blocking.
bool TryWaitForObjectHandle(const void* object)
{
    HANDLE handle = *reinterpret_cast<HANDLE const*>(static_cast<const uint8_t*>(object) + 0x1380);
    return WaitForSingleObject(handle, 0) == WAIT_OBJECT_0;
}
}   // namespace f4m_1400e3810

// @f4 0x1400e3a00
namespace f4m_1400e3a00 {
class ModelLoader;
class NiBinaryStream;
namespace BSModelDB { void OutputCache(NiBinaryStream *, unsigned int); }
void FUN_1400e3a00(uint8_t *self);
class ModelLoader {
public:
    void Shutdown();
};

extern uint64_t DAT_1458cee90;
extern int DAT_1458d07b0;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400ea410(uint8_t *);

void FUN_141ca25e0(uint8_t *);

void FUN_1400e3a00(uint8_t *self)
{
    struct { uint32_t v; } w_v1;
    uint64_t *v2;

    w_v1.v = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x56;
    BSModelDB::OutputCache((NiBinaryStream *)((uint8_t *)0x0), 2);
    if (DAT_1458d07b0 == 0) {
        ((ModelLoader *)(self))->Shutdown();
    }
    v2 = *(uint64_t **)(self + 0x1300);
    if (v2 != (uint64_t *)0x0) {
        (*(void (**)(uint64_t *, uint64_t))*v2)(v2,1);
    }
    DAT_146a8c9c0 = w_v1.v;
    FUN_141ca25e0((uint8_t *)(self + 0x80));
    FUN_1400ea410 ((uint8_t *)(self + 0x40));
    FUN_1400ea410 ((uint8_t *)(self + 0x10));
    DAT_1458cee90 = 0;
    return;
}
}   // namespace f4m_1400e3a00

// @f4 0x1400e3ab0
namespace f4m_1400e3ab0 {
// The object reached through the extra field.
struct Sub
{
    unsigned char pad10[0x10];
    uint32_t flags;           // 0x10
    unsigned char pad14[6];
    uint8_t type;             // 0x1a
};

// The second input.
struct B
{
    unsigned char padE0[0xe0];
    Sub* extra;               // 0xe0
};

// The first input.
struct A;

// The result.
struct Result
{
    void* field0;             // 0x00
    int32_t field8;           // 0x08
};

static __forceinline bool TestFlag(Sub* sub)
{
    uint8_t bit = (uint8_t)(sub->flags >> 6);
    return (bit & 1) != 0;
}

extern "C" void* FUN_1400e69c0(A* a, B* b, uint8_t c);
extern "C" bool FUN_1403f4c90(B* b);
extern "C" bool FUN_14040ee40(B* b);
extern "C" int32_t FUN_1400fead0(A* a);

// Classifies the inputs and stores the result.
extern "C" Result* FUN_1400e3ab0(Result* out, A* a, B* b, uint8_t c)
{
    out->field0 = FUN_1400e69c0(a, b, c);

    if (b != 0 &&
        (FUN_1403f4c90(b) || FUN_14040ee40(b) ||
         (b->extra != 0 && b->extra->type == 0x1b && TestFlag(b->extra))))
    {
        out->field8 = 6;
    }
    else
    {
        out->field8 = FUN_1400fead0(a);
    }

    return out;
}
}   // namespace f4m_1400e3ab0

// @f4 0x1400e3b60
namespace f4m_1400e3b60 {
void FUN_141c8e3f0(void*, int, int);

void FUN_1400e3b60(void* apArg1, void* apArg2, int apArg3)
{
    FUN_141c8e3f0(apArg2, apArg3, apArg3);
}
}   // namespace f4m_1400e3b60
