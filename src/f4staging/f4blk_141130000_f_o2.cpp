// src/f4staging/f4blk_141130000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <float.h>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x14113f150
namespace f4m_14113f150 {
struct Object_14113f150 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_14113f150 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_14113f150 handleRef;
};

struct PathSource_14113f150 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_14113f150 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_14113f150* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_14113f150 {
    Params_14113f150* params;
};

struct __declspec(align(16)) ReferenceHolder_14113f150 {
    Reference_14113f150* pointer;
};

void FUN_140023740(const uint32_t* handle, Reference_14113f150** reference);
float FUN_1410b6b10(Reference_14113f150* reference, const void* points);

static inline const void* PointsOrNull_14113f150(const PathSource_14113f150* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_14113f150(const Filter_14113f150* self, Reference_14113f150* reference)
{
    float distance = FUN_1410b6b10(reference, PointsOrNull_14113f150(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x14113f150
int FUN_14113f150(Filter_14113f150* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_14113f150 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, &sppartner.pointer);

    Reference_14113f150* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_14113f150(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_14113f150

// @f4 0x14113f220
namespace f4m_14113f220 {
struct Reference_14113f150;
struct Reference_140853bf0;

struct Object_14113f220 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_14113f220 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_14113f220 handleRef;
};

struct PathSource_14113f220 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_14113f220 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_14113f220* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_14113f220 {
    Params_14113f220* params;
};

struct __declspec(align(16)) ReferenceHolder_14113f220 {
    Reference_14113f220* pointer;
};
void FUN_140023740(const uint32_t*,Reference_14113f150**);
float FUN_1410b6b10(Reference_14113f150*,const void*);

static inline const void* PointsOrNull_14113f220(const PathSource_14113f220* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_14113f220(const Filter_14113f220* self, Reference_14113f220* reference)
{
    float distance = FUN_1410b6b10((Reference_14113f150*)((Reference_140853bf0*)reference), PointsOrNull_14113f220(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x14113f220
int FUN_14113f220(Filter_14113f220* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_14113f220 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, (Reference_14113f150**)((Reference_140853bf0**)&sppartner.pointer));

    Reference_14113f220* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_14113f220(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_14113f220

// @f4 0x14113f3f0
namespace f4m_14113f3f0 {
class CallbackArgument;

// src: reasoned layout from this function: two callbacks (the second takes the argument at +0x10), run in turn
struct TwoCallbackOwner {
    void (*finish)();                          // 00
    void (*run)(CallbackArgument* argument);   // 08
    CallbackArgument* argument;                // 10
};

// src: the function's name is not known. Runs the +8 callback on the +0x10 argument, then the +0 callback.
void FUN_14113f3f0(TwoCallbackOwner* owner)
{
    owner->run(owner->argument);
    owner->finish();
}
}   // namespace f4m_14113f3f0

// @f4 0x14113f410
namespace f4m_14113f410 {
extern "C" {
    void* FUN_1410c0ca0(void* param);
}

void FUN_14113f410(void* param) {
    struct TargetStruct {
        void* vtable;
        int32_t offset;
    };

    TargetStruct* target = (TargetStruct*)param;
    void* func_ptr = FUN_1410c0ca0(target);
    
    void (*func)(intptr_t) = (void (*)(intptr_t))target->vtable;
    func((intptr_t)func_ptr + target->offset);
}
}   // namespace f4m_14113f410

// @f4 0x14113f480
namespace f4m_14113f480 {
extern "C" {
    void* FUN_1410c0b30();
}

void FUN_14113f480(void* self) {
    void* target_func = FUN_1410c0b30();
    void* vtable_entry = *(void**)self;
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    typedef void (*FuncType)(void*);
    FuncType func = (FuncType)(*(void**)self);
    func(target_func);
}
}   // namespace f4m_14113f480

// @f4 0x14113f4a0
namespace f4m_14113f4a0 {
struct ThreadContext;
ThreadContext* FUN_1410c0b30();

struct ThreadContextPredicate
{
    bool (*test)(ThreadContext*);
};

bool FUN_14113f4a0(const ThreadContextPredicate* predicate)
{
    return !predicate->test(FUN_1410c0b30());
}
}   // namespace f4m_14113f4a0

// @f4 0x14113f4c0
namespace f4m_14113f4c0 {
class CallbackArgument;

// src: reasoned layout from this function: two callbacks (the second takes the argument at +0x10), run in turn
struct TwoCallbackOwner {
    void (*finish)();                          // 00
    void (*run)(CallbackArgument* argument);   // 08
    CallbackArgument* argument;                // 10
};

// src: the function's name is not known. Runs the +8 callback on the +0x10 argument, then the +0 callback.
void FUN_14113f4c0(TwoCallbackOwner* owner)
{
    owner->run(owner->argument);
    owner->finish();
}
}   // namespace f4m_14113f4c0

// @f4 0x14113f4e0
namespace f4m_14113f4e0 {
extern "C" {
    void* FUN_1410c0ca0(void* param);
}

void FUN_14113f4e0(void* param) {
    struct TargetStruct {
        void* vtable;
        int32_t offset;
    };

    TargetStruct* target = (TargetStruct*)param;
    void* func_ptr = FUN_1410c0ca0(target);
    
    void (*func)(intptr_t) = (void (*)(intptr_t))target->vtable;
    func((intptr_t)func_ptr + target->offset);
}
}   // namespace f4m_14113f4e0

// @f4 0x14113f550
namespace f4m_14113f550 {
// src: PDB 1.10.155  CombatBehaviorController::GetCurrentCombatState
struct CombatState;
CombatState* FUN_1410c0b30();

// src: PDB 1.10.155  CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)()>
struct CombatBehaviorMemberFunc
{
    bool (*Function)(CombatState*);
};

// src: PDB 1.10.155  CombatBehaviorMemberFunc<...>::operator bool
bool FUN_14113f550(CombatBehaviorMemberFunc* pthis)
{
    CombatState* currentState = FUN_1410c0b30();
    return pthis->Function(currentState);
}
}   // namespace f4m_14113f550

// @f4 0x14113f570
namespace f4m_14113f570 {
struct FunctionTable
{
    bool (*unknown000)(void* self);
};

void* FUN_1410c0b30();

bool FUN_14113f570(FunctionTable* table)
{
    void* self = FUN_1410c0b30();
    return !table->unknown000(self);
}
}   // namespace f4m_14113f570

// @f4 0x14113f870
namespace f4m_14113f870 {
class NiPoint3
{
public:
    NiPoint3() throw() {}
    NiPoint3(const NiPoint3& p) throw() : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) throw() { x = p.x; y = p.y; z = p.z; return *this; }
    float x, y, z;
};

extern const NiPoint3 DAT_145c08da0;

struct SingletonArray_14114d0e0
{
    char pad00[0x18];
    uint32_t count;             // 0x18
};

SingletonArray_14114d0e0* GetSingletonArray_14114d0e0() throw();

class CombatBehaviorContextBase;
class CombatBehaviorContextFlee;

template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase
{
};

template <class T>
class CombatStaticBlackboard
{
public:
    CombatStaticBlackboard() throw();
};

template <class T>
class Ptr_14113f870
{
public:
    Ptr_14113f870() throw() : p(0) {}
    T* p;
};

class CombatBehaviorContextHide
    : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlee, CombatBehaviorContextBase> >
{
public:
    CombatBehaviorContextHide() throw()
        : kPoint(DAT_145c08da0), uiFlags(0)
    {
    }
    static void* operator new(size_t, void* p) throw() { return p; }

    NiPoint3 kPoint;            // 0x00
    Ptr_14113f870<void> spTarget;   // 0x10
    uint32_t uiFlags;           // 0x18
};

class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    template <class T>
    ObjectPtr Allocate();
    void CheckBuffer(uint32_t size) throw();

    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// src: PC_PDB_2019 0x14113f870
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextHide>()
{
    uint32_t size = (((GetSingletonArray_14114d0e0()->count + 3) & ~3u) + 0x20 + 3) & ~3u;
    uint32_t newSize = uiSize + size;
    CheckBuffer(newSize);
    uint32_t position = uiSize;
    uiSize = newSize;
    ObjectPtr result;
    result.pStack = this;
    result.uiPosition = position;
    new (pBuffer + position) CombatBehaviorContextHide();
    return result;
}
}   // namespace f4m_14113f870

// @f4 0x14113f910
namespace f4m_14113f910 {
extern "C" void FUN_14086c050(void* self, uint32_t size);

struct Result_14113f910 {
    void* ptr;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" Result_14113f910* FUN_14113f910(void* self, Result_14113f910* out)
{
    uint32_t newSize = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0xC) + 8;
    FUN_14086c050(self, newSize);
    uint32_t oldSize = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0xC);
    out->ptr = self;
    out->unk08 = oldSize;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0xC) = newSize;
    return out;
}
}   // namespace f4m_14113f910

// @f4 0x14113f9c0
namespace f4m_14113f9c0 {
class Elem_FUN_14116d0c0
{
public:
    Elem_FUN_14116d0c0(float a, int b) throw();
    char storage[0x10];
};

struct Buffer_14113f9c0;
void FUN_14086c050(Buffer_14113f9c0* self, uint32_t newSize);

struct Buffer_14113f9c0;
struct Slot_14113f9c0
{
    Slot_14113f9c0(Buffer_14113f9c0* b, uint32_t o) : buffer(b), offset(o) {}
    Buffer_14113f9c0* buffer;   // 0
    uint32_t offset;            // 8
};

struct Buffer_14113f9c0
{
    char* data;                 // 0
    char pad[4];
    uint32_t size;              // 0xc

    Slot_14113f9c0 FUN_14113f9c0();
};
Slot_14113f9c0 Buffer_14113f9c0::FUN_14113f9c0()
{
    uint32_t newSize = size + 0x10;
    FUN_14086c050(this, newSize);
    uint32_t oldSize = size;
    Slot_14113f9c0 result(this, oldSize);
    size = newSize;
    new (data + oldSize) Elem_FUN_14116d0c0(0.0f, 0);
    return result;
}
}   // namespace f4m_14113f9c0

// @f4 0x14113faa0
namespace f4m_14113faa0 {
struct ScrapBuffer;

struct BufferSlot {
    ScrapBuffer* buffer;
    uint32_t offset;
};

struct NearestEntry {
    __forceinline NearestEntry() : first(0), second(0), distance(3.402823466e+38f) {}

    uint64_t first;
    uint64_t second;
    float distance;
    uint32_t unk14;
};

struct ScrapBuffer {
    BufferSlot FUN_14113faa0();
    void FUN_14086c050(uint32_t size);

    char* data;
    uint32_t capacity;
    uint32_t size;
};

// Appends a default entry and returns where it was placed.
BufferSlot ScrapBuffer::FUN_14113faa0() {
    uint32_t newSize = size + sizeof(NearestEntry);
    FUN_14086c050(newSize);
    BufferSlot slot;
    slot.buffer = this;
    slot.offset = size;
    size = newSize;
    new (data + slot.offset) NearestEntry();
    return slot;
}
}   // namespace f4m_14113faa0

// @f4 0x14113fb00
namespace f4m_14113fb00 {
// CombatBehaviorStack::Allocate<CombatBehaviorFlee,float>  // src: PDB 1.10.155

struct CombatBehaviorStack;

struct CombatBehaviorObjectPtr {
    CombatBehaviorStack* pStack;
    unsigned int uiPosition;
};

struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;

    CombatBehaviorObjectPtr FUN_14113fb00(float* arData1);
};

extern void FUN_14086c050(CombatBehaviorStack* aStack, unsigned int aSize);

CombatBehaviorObjectPtr CombatBehaviorStack::FUN_14113fb00(float* arData1)
{
    unsigned int newSize = uiSize + 24;
    FUN_14086c050(this, newSize);
    unsigned int uiSize = this->uiSize;
    CombatBehaviorObjectPtr result;
    result.pStack = this;
    result.uiPosition = uiSize;
    this->uiSize = newSize;
    unsigned char* object = &this->pBuffer[uiSize];
    if (object != nullptr)
    {
        *(unsigned __int64*)object = 0;
        *((unsigned __int64*)object + 1) = 0;
        *((float*)object + 4) = *arData1;
    }
    return result;
}
}   // namespace f4m_14113fb00

// @f4 0x14113fb70
namespace f4m_14113fb70 {
struct ZeroBlock16_14113fb70 { uint64_t a, b; };
struct ByteStack_14113fb70;
void FUN_14086c050(ByteStack_14113fb70* self, uint32_t size);
struct StackSlot_14113fb70 { ByteStack_14113fb70* owner; uint32_t offset; };
struct ByteStack_14113fb70 { char* data; uint32_t capacity; uint32_t size; StackSlot_14113fb70 Push16(); };
StackSlot_14113fb70 ByteStack_14113fb70::Push16() { uint32_t n = size + 0x10; FUN_14086c050(this, n); StackSlot_14113fb70 r; r.owner = this; r.offset = size; size = n; ZeroBlock16_14113fb70* p = (ZeroBlock16_14113fb70*)(data + r.offset); if (p) { p->a = 0; p->b = 0; } return r; }
}   // namespace f4m_14113fb70

// @f4 0x14113fbd0
namespace f4m_14113fbd0 {
struct ZeroBlock16_14113fbd0 { uint64_t a, b; };
struct ByteStack_14113fbd0;
void FUN_14086c050(ByteStack_14113fbd0* self, uint32_t size);
struct StackSlot_14113fbd0 { ByteStack_14113fbd0* owner; uint32_t offset; };
struct ByteStack_14113fbd0 { char* data; uint32_t capacity; uint32_t size; StackSlot_14113fbd0 Push16(); };
StackSlot_14113fbd0 ByteStack_14113fbd0::Push16() { uint32_t n = size + 0x10; FUN_14086c050(this, n); StackSlot_14113fbd0 r; r.owner = this; r.offset = size; size = n; ZeroBlock16_14113fbd0* p = (ZeroBlock16_14113fbd0*)(data + r.offset); if (p) { p->a = 0; p->b = 0; } return r; }
}   // namespace f4m_14113fbd0

// @f4 0x14113fc30
namespace f4m_14113fc30 {
struct Block_14113fc30
{
    Block_14113fc30() throw() : a(0), b(0), c(0), d(0), e(0) {}

    void* a;    // 0x00
    void* b;    // 0x08
    void* c;    // 0x10
    void* d;    // 0x18
    void* e;    // 0x20
};

struct Handle_14113fc30;

struct BehaviorStack_14113fc30
{
    Handle_14113fc30 FUN_14113fc30();

    char* data;                     // 0x00
    uint32_t pad08;
    uint32_t top;                   // 0x0C
};

struct Handle_14113fc30
{
    Handle_14113fc30(BehaviorStack_14113fc30* s, uint32_t o) throw() : stack(s), offset(o) {}
    BehaviorStack_14113fc30* stack; // 0x00
    uint32_t offset;                // 0x08
};

void FUN_14086c050(BehaviorStack_14113fc30* stack, uint32_t size);

Handle_14113fc30 BehaviorStack_14113fc30::FUN_14113fc30()
{
    uint32_t newTop = top + sizeof(Block_14113fc30);
    FUN_14086c050(this, newTop);
    uint32_t offset = top;
    Handle_14113fc30 handle(this, offset);
    top = newTop;
    new (data + offset) Block_14113fc30;
    return handle;
}
}   // namespace f4m_14113fc30

// @f4 0x14113fc90
namespace f4m_14113fc90 {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void FUN_14086c050(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* FUN_14113fc90(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    FUN_14086c050(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_14113fc90

// @f4 0x14113fce0
namespace f4m_14113fce0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7fd0(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7c40(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7be0();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// The game time.  src: reasoned (a .data float read as "now" by several behaviors)
extern float DAT_145ac7a08;

// A timer in the combat code: when it started and how long it runs.  src: reasoned
struct CombatTimer {
    CombatTimer() : startTime(-FLT_MAX), duration(-FLT_MAX) {}

    // Starts the timer now.  src: reasoned
    void Start(float length)
    {
        startTime = DAT_145ac7a08;
        duration = length;
    }

    float startTime;
    float duration;
};

// A behavior that hides.  src: RTTI (name); layout src: reasoned (two timers)
class CombatBehaviorHide {
public:
    CombatBehaviorHide()
    {
        hideTimer.Start(10000.0f);
        checkTimer.Start(1.0f);
    }

    // CombatBehaviorHide::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_14113c670();
    void Enter() { FUN_14113c670(); }

    CombatTimer hideTimer;
    CombatTimer checkTimer;
};

// Makes room for a CombatBehaviorHide on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorHide>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorHide) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorHide;
    return object;
}
}   // namespace f4m_14113fce0

// @f4 0x14113fdc0
namespace f4m_14113fdc0 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_14116e970(void* dst, void* src, float val);

struct Cls_14113fdc0 {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
};

struct Out_14113fdc0 {
    void* ptr;
    uint32_t unk08;
};

extern "C" Out_14113fdc0* FUN_14113fdc0(Cls_14113fdc0* self, Out_14113fdc0* out, void* (**getSrc)(), const float* val)
{
    uint32_t ebx = self->unk0c + 8;
    FUN_14086c050(self, ebx);
    uint32_t eax = self->unk0c;
    self->unk0c = ebx;
    out->ptr = self;
    out->unk08 = eax;
    uint8_t* rbx = static_cast<uint8_t*>(self->data) + eax;
    if (rbx != nullptr) {
        void* rax = (*getSrc)();
        FUN_14116e970(rbx, rax, *val);
    }
    return out;
}
}   // namespace f4m_14113fdc0

// @f4 0x14113fe40
namespace f4m_14113fe40 {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void FUN_14086c050(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* FUN_14113fe40(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    FUN_14086c050(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_14113fe40

// @f4 0x14113fe90
namespace f4m_14113fe90 {
// src: shared allocator-growth helper, bound by address in the symbol map.
void FUN_14086c050(void* buffer, uint32_t byteCount);

// src: neighbour pushes build a ref-counted payload from a float seed and a flag.
void FUN_14116cdc0(void* slot, float seed, bool flag);

// Float seed stored alongside the other curve constants in the image.
extern float DAT_142c48d68;

// Growable byte arena: data pointer at +0, capacity at +8, byte count at +0xC.
struct Arena
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t count;
};

// Handle handed back to the caller: owning arena at +0 and the count before
// the append at +8.
struct ArenaHandle
{
    Arena* arena;
    uint32_t count;
};

ArenaHandle* FUN_14113fe90(Arena* __restrict arena, ArenaHandle* __restrict out)
{
    uint32_t count = arena->count;
    uint32_t next = count + 8;
    FUN_14086c050(arena, next);

    uint32_t cur = arena->count;
    out->arena = arena;
    uintptr_t slot = (uintptr_t)arena->data + cur;
    out->count = cur;
    arena->count = next;

    if (slot)
        FUN_14116cdc0((void*)slot, DAT_142c48d68, true);

    return out;
}
}   // namespace f4m_14113fe90

// @f4 0x14113fef0
namespace f4m_14113fef0 {
// src: reasoned layout from this function: the returned value (a float and a cleared dword)
struct FloatResult {
    float value;      // 00
    uint32_t extra;   // 04

    FloatResult(float v) throw() : value(v), extra(0) {}
};

// src: reasoned layout from this function: the second argument (the queried object at +8)
struct FloatResultSubject {
    uint8_t unk00[8];
    void* object;   // 08
};

float FUN_1410b6a90(void* object, void* key);   // the value

// src: the function's name is not known. Returns FUN_1410b6a90(the subject's +8 object, *key) with a cleared second dword.
FloatResult FUN_14113fef0(FloatResultSubject* subject, void* const* key)
{
    return FloatResult(FUN_1410b6a90(subject->object, *key));
}
}   // namespace f4m_14113fef0

// @f4 0x14113ff20
namespace f4m_14113ff20 {
// src: reasoned layout from this function: the returned value (a float and a cleared dword)
struct FloatResult {
    float value;      // 00
    uint32_t extra;   // 04

    FloatResult(float v) throw() : value(v), extra(0) {}
};

// src: reasoned layout from this function: the second argument (the queried object at +8)
struct FloatResultSubject {
    uint8_t unk00[8];
    void* object;   // 08
};

float FUN_1410b6ad0(void* object, void* key);   // the value

// src: the function's name is not known. Returns FUN_1410b6ad0(the subject's +8 object, key) with a cleared second dword.
FloatResult FUN_14113ff20(FloatResultSubject* subject, void* key)
{
    return FloatResult(FUN_1410b6ad0(subject->object, key));
}
}   // namespace f4m_14113ff20

// @f4 0x14113ff50
namespace f4m_14113ff50 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool FUN_140023740(const unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
struct ProximityQuery {
  char request[0x78];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float FUN_1410b6b10(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    FUN_140023740(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
struct ProximityVisitor {
  ProximityQuery *query;
  bool outside(Actor *actor) const {
    float distance = FUN_1410b6b10(actor, query->region->begin());
    return distance > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void FUN_14113ff50(HandleList &list, const ProximityVisitor &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_14113ff50
