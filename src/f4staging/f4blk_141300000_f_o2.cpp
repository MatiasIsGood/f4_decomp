// src/f4staging/f4blk_141300000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include <intrin.h>

// @f4 0x14130f070
namespace f4m_14130f070 {
void FUN_1412c5980(void* apThis);

void* FUN_14130f070(void* apThis)
{
	FUN_1412c5980(apThis);
	return apThis;
}
}   // namespace f4m_14130f070

// @f4 0x14130f090
namespace f4m_14130f090 {
void FUN_1412c5980(void* apThis);

void* FUN_14130f090(void* apThis)
{
	FUN_1412c5980(apThis);
	return apThis;
}
}   // namespace f4m_14130f090

// @f4 0x14130f0b0
namespace f4m_14130f0b0 {
void FUN_1412c5870(void* apThis);

void* FUN_14130f0b0(void* apThis)
{
	FUN_1412c5870(apThis);
	return apThis;
}
}   // namespace f4m_14130f0b0

// @f4 0x14130f0d0
namespace f4m_14130f0d0 {
void FUN_1412c5870(void* apThis);

void* FUN_14130f0d0(void* apThis)
{
	FUN_1412c5870(apThis);
	return apThis;
}
}   // namespace f4m_14130f0d0

// @f4 0x14130f200
namespace f4m_14130f200 {
void FUN_14130f200(std::function<void()>* callback)
{
    callback->~function();
}
}   // namespace f4m_14130f200

// @f4 0x14130f470
namespace f4m_14130f470 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_14130f470(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14130f470

// @f4 0x14130f570
namespace f4m_14130f570 {
extern const unsigned char DAT_142ca2068[];
extern const unsigned char DAT_142d8f198[];

// Reference-counted handle base embedded in script argument objects.  // src: PDB 1.10.155
struct BSHandleRefObject
{
    virtual void slot0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// Object carrying the handle base at offset 0x20.  // src: PDB 1.10.155 — TESObjectREFR layout
struct ActorObject
{
    unsigned char pad0[0x20];
    BSHandleRefObject handleRef;
};

// std::function implementation holding a single actor argument; the callable
// stores the actor pointer at offset 8.  // src: PDB 1.10.155
struct FuncImplActor
{
    const void* vftable;
    ActorObject* pObject;
};

// Destructor of the std::function wrapper for GameScript::SingleActorArgument.  // src: PDB 1.10.155
void FUN_14130f570(FuncImplActor* self)
{
    self->vftable = DAT_142d8f198;
    ActorObject* object = self->pObject;
    if (object != nullptr)
        object->handleRef.DecRefHandle();
    self->vftable = DAT_142ca2068;
}
}   // namespace f4m_14130f570

// @f4 0x14130f5c0
namespace f4m_14130f5c0 {
extern "C" void* DAT_142d8f458;
extern "C" void* DAT_142ca2068;

struct RefCounted_14130f5c0 {
    void* vtable;
    volatile long refCount;
};

struct Cls_14130f5c0 {
    void* vtable;
    uint8_t* ptr;
};

extern "C" void FUN_14130f5c0(Cls_14130f5c0* self)
{
    self->vtable = &DAT_142d8f458;
    uint8_t* p = self->ptr;
    if (p != nullptr) {
        RefCounted_14130f5c0* rc = reinterpret_cast<RefCounted_14130f5c0*>(p + 0x20);
        long prev = _InterlockedExchangeAdd(&rc->refCount, -1);
        if ((prev - 1) & 0x3FF) {
        } else {
            void** vt = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(RefCounted_14130f5c0*)>(vt[1])(rc);
        }
    }
    self->vtable = &DAT_142ca2068;
}
}   // namespace f4m_14130f5c0

// @f4 0x14130f610
namespace f4m_14130f610 {
extern void* DAT_142d8f498[];
extern void* DAT_142ca2068[];

// Shared control block that the holder points into; the reference count sits at offset 8.
struct ControlBlock {
    void* vtable;
    long refCount;
};

// Holds a pointer to a shared control block; the vtable slot is switched to the base table on exit.
struct FunctorHandle {
    void* vtable;
    char* block;
};

// Drops one reference on the control block embedded at block + 0x20. When the new count has its low 10 bits clear,
// the block's slot 1 (destroy) is called.
void FUN_14130f610(FunctorHandle* self) {
    self->vtable = DAT_142d8f498;
    char* block = self->block;
    if (block != nullptr) {
        ControlBlock* control = (ControlBlock*)(block + 0x20);
        if ((_InterlockedDecrement(&control->refCount) & 0x3ff) == 0) {
            ((void (*)(void*))((void**)control->vtable)[1])(control);
        }
    }
    self->vtable = DAT_142ca2068;
}
}   // namespace f4m_14130f610

// @f4 0x14130f660
namespace f4m_14130f660 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_14130f660();
};

void ObjectStub::FUN_14130f660()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_14130f660

// @f4 0x14130f740
namespace f4m_14130f740 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
void __fastcall FUN_140551440(void* arr, uint32_t newSize);
uint32_t __fastcall FUN_1404de1a0(const void* var);
void __fastcall FUN_1426f0960(void* var);
}

struct MemCtx_14130f740 {
    uint32_t saved;
    MemCtx_14130f740(uint32_t ctx) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~MemCtx_14130f740() { DAT_146a8c9c0 = saved; }
};

struct TypeInfo_14130f740 {
    uint64_t raw;
    TypeInfo_14130f740() {}
    TypeInfo_14130f740(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_14130f740 {
    TypeInfo_14130f740 type;
    uint64_t value;
    Variable_14130f740() {}
    Variable_14130f740(TypeInfo_14130f740 ty) : type(ty), value(0) {}
    ~Variable_14130f740() { FUN_1426f0960(this); }
    void Swap(Variable_14130f740& other) {
        TypeInfo_14130f740 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_14130f740 {
    uint64_t pad;
    Variable_14130f740* data;
};

struct Src_14130f740 {
    uint32_t f0;
};

// Packs a single native integer field into a Papyrus variable array.
// src: PC_PDB_2019 0x14130f740
bool PackStruct_14130f740(const Src_14130f740& src, VarArray_14130f740& outArr) {
    MemCtx_14130f740 ctx(0x12);
    FUN_140551440(&outArr, 1);
    {
        uint32_t v0 = src.f0;
        Variable_14130f740 tmp(TypeInfo_14130f740(3));
        if (FUN_1404de1a0(&tmp) == 3) {
            tmp.value = v0;
        }
        tmp.Swap(outArr.data[0]);
    }
    return true;
}
}   // namespace f4m_14130f740

// @f4 0x14130f860
namespace f4m_14130f860 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESPackageEvent;

// src: RTTI (BSTEventSink<TESPackageEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_14130f860(unsigned int flags);
};

template <>
void* BSTEventSink<TESPackageEvent>::FUN_14130f860(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14130f860

// @f4 0x14130f8b0
namespace f4m_14130f8b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESPerkEntryRunEvent;

// src: RTTI (BSTEventSink<TESPerkEntryRunEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_14130f8b0(unsigned int flags);
};

template <>
void* BSTEventSink<TESPerkEntryRunEvent>::FUN_14130f8b0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14130f8b0

// @f4 0x14130f900
namespace f4m_14130f900 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESQuestStageEvent;

// src: RTTI (BSTEventSink<TESQuestStageEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_14130f900(unsigned int flags);
};

template <>
void* BSTEventSink<TESQuestStageEvent>::FUN_14130f900(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14130f900

// @f4 0x14130f950
namespace f4m_14130f950 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESSceneActionEvent;

// src: RTTI (BSTEventSink<TESSceneActionEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_14130f950(unsigned int flags);
};

template <>
void* BSTEventSink<TESSceneActionEvent>::FUN_14130f950(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14130f950

// @f4 0x14130f9a0
namespace f4m_14130f9a0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int*);
void FUN_141b0f2e0(MemoryManager*, void*, int);
struct TESSceneEvent;
template <class T> struct BSTEventSink { virtual ~BSTEventSink(); };
extern void* DAT_142d8ef10[];
struct SceneSink { void* vtable; };
SceneSink* FUN_14130f9a0(SceneSink* sink, unsigned char flags) {
    sink->vtable = DAT_142d8ef10;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, sink, 0);
    }
    return sink;
}
}   // namespace f4m_14130f9a0

// @f4 0x14130f9f0
namespace f4m_14130f9f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESScenePhaseEvent;

// src: RTTI (BSTEventSink<TESScenePhaseEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_14130f9f0(unsigned int flags);
};

template <>
void* BSTEventSink<TESScenePhaseEvent>::FUN_14130f9f0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14130f9f0

// @f4 0x14130fa40
namespace f4m_14130fa40 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESTopicInfoEvent;

// src: RTTI (BSTEventSink<TESTopicInfoEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_14130fa40(unsigned int flags);
};

template <>
void* BSTEventSink<TESTopicInfoEvent>::FUN_14130fa40(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14130fa40

// @f4 0x14130fa90
namespace f4m_14130fa90 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TerminalMenuItemRunEvent;

// src: RTTI (BSTEventSink<TerminalMenuItemRunEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_14130fa90(unsigned int flags);
};

template <>
void* BSTEventSink<TerminalMenuItemRunEvent>::FUN_14130fa90(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14130fa90

// @f4 0x14130fae0
namespace f4m_14130fae0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142ca2068[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink14130fae0 {
    const void* const* vftable;

    EventSink14130fae0* FUN_14130fae0(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14130fae0* EventSink14130fae0::FUN_14130fae0(uint32_t flags)
{
    vftable = DAT_142ca2068;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14130fae0

// @f4 0x14130fb30
namespace f4m_14130fb30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c9bd48[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14130fb30(void** self, uint32_t flags) {
    *self = DAT_142c9bd48;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14130fb30

// @f4 0x14130fb80
namespace f4m_14130fb80 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14130fb80(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14130fb80

// @f4 0x14130fbd0
namespace f4m_14130fbd0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14130fbd0(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14130fbd0

// @f4 0x14130fc20
namespace f4m_14130fc20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14130fc20(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14130fc20

// @f4 0x14130fc70
namespace f4m_14130fc70 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142c9bd48[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink14130fc70 {
    const void* const* vftable;

    EventSink14130fc70* FUN_14130fc70(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14130fc70* EventSink14130fc70::FUN_14130fc70(uint32_t flags)
{
    vftable = DAT_142c9bd48;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14130fc70

// @f4 0x14130fcc0
namespace f4m_14130fcc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14130fcc0(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14130fcc0

// @f4 0x14130fd10
namespace f4m_14130fd10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14130fd10(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14130fd10

// @f4 0x14130fd60
namespace f4m_14130fd60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14130fd60(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14130fd60

// @f4 0x14130fdb0
namespace f4m_14130fdb0 {
struct StringCallback
{
    const void* vtable;
};

struct MemoryManager;
extern const char DAT_142c9bd48;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

StringCallback* FUN_14130fdb0(StringCallback* callback, uint32_t flags)
{
    callback->vtable = &DAT_142c9bd48;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, callback, false);
    }
    return callback;
}
}   // namespace f4m_14130fdb0

// @f4 0x14130fe00
namespace f4m_14130fe00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c9bd48[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14130fe00(void** self, uint32_t flags) {
    *self = DAT_142c9bd48;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14130fe00

// @f4 0x14130fe50
namespace f4m_14130fe50 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142ca2068[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct ScriptArgumentCallable
{
    const void* dispatch;

    ScriptArgumentCallable* FUN_14130fe50(uint8_t deleteFlags);
};

ScriptArgumentCallable* ScriptArgumentCallable::FUN_14130fe50(uint8_t deleteFlags)
{
    dispatch = DAT_142ca2068;
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14130fe50

// @f4 0x14130fea0
namespace f4m_14130fea0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14130fea0(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14130fea0

// @f4 0x14130fef0
namespace f4m_14130fef0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142ca2068[];
extern unsigned char DAT_142d8f198[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_14130fef0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d8f198;
    if (apArg1->m8 != 0)
    {
        Object3* sub = (Object3*)&apArg1->m8->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->vf1(apArg2);
        }
    }
    apArg1->m0 = DAT_142ca2068;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14130fef0

// @f4 0x14130ff80
namespace f4m_14130ff80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142ca2068[];
extern unsigned char DAT_142d8f458[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_14130ff80(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d8f458;
    if (apArg1->m8 != 0)
    {
        Object3* sub = (Object3*)&apArg1->m8->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->vf1(apArg2);
        }
    }
    apArg1->m0 = DAT_142ca2068;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14130ff80
