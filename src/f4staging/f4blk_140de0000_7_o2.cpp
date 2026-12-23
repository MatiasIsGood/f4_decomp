// src/f4staging/f4blk_140de0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140de7040
namespace f4m_140de7040 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2d850[];
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de7040(void** self, uint32_t flags) {
    self[0] = DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de7040

// @f4 0x140de70b0
namespace f4m_140de70b0 {
extern const unsigned char DAT_142d2d850[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern void FUN_140f63730(void* subobj);
extern void FUN_141b41e60(void* str);
extern void FUN_141b0f450(void* buffer, unsigned* fence);
extern void FUN_141b0f2e0(void* buffer, void* object, bool deallocate);

struct ActorSpeedSmoothedChannel {
    char opaque[0x30];
};

// BSTAnimationGraphDataChannel<Actor,float,ActorSpeedSmoothedChannel> // src: PDB 1.10.155
struct GraphDataChannelSpeedSmoothed {
    const void* vftable;
    char gap08[8];
    BSFixedString channelName;
    char gap18[8];
    ActorSpeedSmoothedChannel speedChannel;
};

// Scalar deleting destructor // src: PDB 1.10.155
GraphDataChannelSpeedSmoothed* FUN_140de70b0(GraphDataChannelSpeedSmoothed* self, int flags)
{
    FUN_140f63730(&self->speedChannel);
    self->vftable = DAT_142d2d850;
    FUN_141b41e60(&self->channelName);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140de70b0

// @f4 0x140de7120
namespace f4m_140de7120 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2d850[];
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de7120(void** self, uint32_t flags) {
    self[0] = DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de7120

// @f4 0x140de7190
namespace f4m_140de7190 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2d850[];
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de7190(void** self, uint32_t flags) {
    self[0] = DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de7190

// @f4 0x140de7200
namespace f4m_140de7200 {
extern "C" void FUN_140f638f0(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142d2d850;
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct BSAnimationGraphChannel_140de70b0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern "C" void* FUN_140de7200(BSAnimationGraphChannel_140de70b0* self, uint32_t flags)
{
    FUN_140f638f0(reinterpret_cast<uint8_t*>(self) + 0x20);
    self->vtable = &DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140de7200

// @f4 0x140de7270
namespace f4m_140de7270 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2d850[];
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de7270(void** self, uint32_t flags) {
    self[0] = DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de7270

// @f4 0x140de72e0
namespace f4m_140de72e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2d850[];
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de72e0(void** self, uint32_t flags) {
    self[0] = DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de72e0

// @f4 0x140de7350
namespace f4m_140de7350 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2d850[];
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de7350(void** self, uint32_t flags) {
    self[0] = DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de7350

// @f4 0x140de73c0
namespace f4m_140de73c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct BSMovementDataChangedEvent;

// src: RTTI (BSTEventSink<BSMovementDataChangedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140de73c0(unsigned int flags);
};

template <>
void* BSTEventSink<BSMovementDataChangedEvent>::FUN_140de73c0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140de73c0

// @f4 0x140de7410
namespace f4m_140de7410 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct BSSubGraphActivationUpdate;

// src: RTTI (BSTEventSink<BSSubGraphActivationUpdate>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140de7410(unsigned int flags);
};

template <>
void* BSTEventSink<BSSubGraphActivationUpdate>::FUN_140de7410(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140de7410

// @f4 0x140de7460
namespace f4m_140de7460 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class bhkCharacterMoveFinishEvent;

// src: RTTI (BSTEventSink<bhkCharacterMoveFinishEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140de7460(unsigned int flags);
};

template <>
void* BSTEventSink<bhkCharacterMoveFinishEvent>::FUN_140de7460(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140de7460

// @f4 0x140de74b0
namespace f4m_140de74b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class bhkCharacterStateChangeEvent;

// src: RTTI (BSTEventSink<bhkCharacterStateChangeEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140de74b0(unsigned int flags);
};

template <>
void* BSTEventSink<bhkCharacterStateChangeEvent>::FUN_140de74b0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140de74b0

// @f4 0x140de7500
namespace f4m_140de7500 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class bhkNonSupportContactEvent;

// src: RTTI (BSTEventSink<bhkNonSupportContactEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140de7500(unsigned int flags);
};

template <>
void* BSTEventSink<bhkNonSupportContactEvent>::FUN_140de7500(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140de7500

// @f4 0x140de7550
namespace f4m_140de7550 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d40f10[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de7550(void** self, uint32_t flags) {
    *self = DAT_142d40f10;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de7550

// @f4 0x140de75a0
namespace f4m_140de75a0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_140de75a0(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140de75a0

// @f4 0x140de75f0
namespace f4m_140de75f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d40f10[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de75f0(void** self, uint32_t flags) {
    *self = DAT_142d40f10;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de75f0

// @f4 0x140de7640
namespace f4m_140de7640 {
// Releases a held reference-counted object and optionally frees the holder.

extern MemoryManager DAT_1438cc980;

struct RefCountedObject
{
    virtual void DeleteThis(unsigned int a_flags);
    long refCount;
};

struct RefHolder
{
    void* owner;
    RefCountedObject* object;
};

extern unsigned int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, unsigned int* a_state);

RefHolder* FUN_140de7640(RefHolder* a_this, unsigned int a_flags)
{
    RefCountedObject* object = a_this->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis(1);
    if (a_flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(a_this, false);
    }
    return a_this;
}
}   // namespace f4m_140de7640

// @f4 0x140de76b0
namespace f4m_140de76b0 {
struct OwnedObject;

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct RefCounted_140de76b0
{
    long refCount;                         
};

struct Object_140de76b0
{
    uint64_t unk00;                        
    RefCounted_140de76b0* child;           
};

void FUN_14249c4f0(RefCounted_140de76b0* child);
void FUN_141b0f450(uint64_t*,int*);
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);

static inline void freeObject_140de76b0(void* object)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450((uint64_t*)(reinterpret_cast<uint8_t*>(&DAT_1438cc980)), &DAT_1438cce00);
    FUN_141b0f2e0((uint64_t*)(reinterpret_cast<uint8_t*>(&DAT_1438cc980)), (OwnedObject*)object, false);
}

Object_140de76b0* FUN_140de76b0(Object_140de76b0* object, uint32_t flags)
{
    RefCounted_140de76b0* child = object->child;
    if (child != 0)
    {
        if (_InterlockedDecrement(&child->refCount) == 0)
        {
            FUN_14249c4f0(child);
            freeObject_140de76b0(child);
        }
    }
    if (flags & 1)
        freeObject_140de76b0(object);
    return object;
}
}   // namespace f4m_140de76b0

// @f4 0x140de7750
namespace f4m_140de7750 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual int vf3(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, Object*, int);
void FUN_141b0f450(void*, void*);

Object* FUN_140de7750(Object* apArg1, int apArg2)
{
    void* value2 = apArg1->m8;
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        if (apArg1->m8->vf3(apArg2) == 0)
        {
            value->vf0(1);
        }
        value2 = value;
    }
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
}   // namespace f4m_140de7750

// @f4 0x140de77d0
namespace f4m_140de77d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_140de77d0(void* apArg1, int apArg2)
{
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_140de77d0

// @f4 0x140de7830
namespace f4m_140de7830 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern void* DAT_142d40188[]; // ??_7CombatQueuedEvent@@6B@

void FUN_141b41e60(void* str) throw(); // releases a fixed string

// src: RTTI (CombatQueuedEventT<CombatAnimationEvent>)
struct CombatQueuedAnimationEvent_140de7830
{
    CombatQueuedAnimationEvent_140de7830* FUN_140de7830(uint32_t flags);

    void**  vtable;
    uint8_t unk08[8];
    uint8_t eventName[8]; // 0x10
    uint8_t payload[8];   // 0x18
};

// Virtual slot 0, the scalar deleting destructor: releases both strings, restores the base vtable and frees the
// block when asked.
CombatQueuedAnimationEvent_140de7830* CombatQueuedAnimationEvent_140de7830::FUN_140de7830(uint32_t flags)
{
    FUN_141b41e60(payload);
    FUN_141b41e60(eventName);
    vtable = DAT_142d40188;
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_140de7830

// @f4 0x140de78a0
namespace f4m_140de78a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d40f20[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de78a0(void** self, uint32_t flags) {
    *self = DAT_142d40f20;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de78a0

// @f4 0x140de78f0
namespace f4m_140de78f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d40f20[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de78f0(void** self, uint32_t flags) {
    *self = DAT_142d40f20;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de78f0

// @f4 0x140de7940
namespace f4m_140de7940 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d40f20[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de7940(void** self, uint32_t flags) {
    *self = DAT_142d40f20;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de7940

// @f4 0x140de7990
namespace f4m_140de7990 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d40f20[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de7990(void** self, uint32_t flags) {
    *self = DAT_142d40f20;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de7990

// @f4 0x140de79e0
namespace f4m_140de79e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d40f20[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de79e0(void** self, uint32_t flags) {
    *self = DAT_142d40f20;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de79e0

// @f4 0x140de7a30
namespace f4m_140de7a30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d40f20[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de7a30(void** self, uint32_t flags) {
    *self = DAT_142d40f20;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de7a30

// @f4 0x140de7a80
namespace f4m_140de7a80 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d40f20[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de7a80(void** self, uint32_t flags) {
    *self = DAT_142d40f20;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de7a80

// @f4 0x140de7ad0
namespace f4m_140de7ad0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d40f20[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de7ad0(void** self, uint32_t flags) {
    *self = DAT_142d40f20;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de7ad0

// @f4 0x140de7b20
namespace f4m_140de7b20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d40f20[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de7b20(void** self, uint32_t flags) {
    *self = DAT_142d40f20;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de7b20

// @f4 0x140de7b70
namespace f4m_140de7b70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d40f20[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de7b70(void** self, uint32_t flags) {
    *self = DAT_142d40f20;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de7b70

// @f4 0x140de7bc0
namespace f4m_140de7bc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d40f20[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de7bc0(void** self, uint32_t flags) {
    *self = DAT_142d40f20;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de7bc0

// @f4 0x140de7c10
namespace f4m_140de7c10 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142d40f20[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink140de7c10 {
    const void* const* vftable;

    EventSink140de7c10* FUN_140de7c10(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink140de7c10* EventSink140de7c10::FUN_140de7c10(uint32_t flags)
{
    vftable = DAT_142d40f20;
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
}   // namespace f4m_140de7c10

// @f4 0x140de7c60
namespace f4m_140de7c60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d40f20[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de7c60(void** self, uint32_t flags) {
    *self = DAT_142d40f20;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de7c60

// @f4 0x140de7cb0
namespace f4m_140de7cb0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d40f20[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de7cb0(void** self, uint32_t flags) {
    *self = DAT_142d40f20;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de7cb0

// @f4 0x140de7d00
namespace f4m_140de7d00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d40f20[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de7d00(void** self, uint32_t flags) {
    *self = DAT_142d40f20;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de7d00

// @f4 0x140de7d50
namespace f4m_140de7d50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140d6f1c0(void*, int);
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);

void* FUN_140de7d50(void* apArg1, int apArg2)
{
    FUN_140d6f1c0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_140de7d50

// @f4 0x140de7db0
namespace f4m_140de7db0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIAliasFunctor@TESObjectREFRDef@@)
namespace TESObjectREFRDef {
    class IAliasFunctor {
    public:
        virtual ~IAliasFunctor() {}
    };
}

// src: RTTI (.?AVAliasAddPackagesToListFunc@?A0xf44e5b54@@; in an anonymous namespace in the original)
class AliasAddPackagesToListFunc : public TESObjectREFRDef::IAliasFunctor {
public:
    virtual ~AliasAddPackagesToListFunc() {}
};

// src: RTTI (slot 0 of AliasAddPackagesToListFunc's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AliasAddPackagesToListFunc* object, unsigned int flags)
{
    object->AliasAddPackagesToListFunc::~AliasAddPackagesToListFunc();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140de7db0

// @f4 0x140de7e00
namespace f4m_140de7e00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14089cc70(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140de7e00(void* apArg1, int apArg2)
{
    FUN_14089cc70(apArg1, apArg2);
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
}   // namespace f4m_140de7e00

// @f4 0x140de7e60
namespace f4m_140de7e60 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (CombatQueuedEvent, vtable slot 0 is its scalar deleting destructor)
class CombatQueuedEvent
{
public:
	virtual ~CombatQueuedEvent() {}

	void* FUN_140de7e60(unsigned int flags);
};

void* CombatQueuedEvent::FUN_140de7e60(unsigned int flags)
{
	this->CombatQueuedEvent::~CombatQueuedEvent();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140de7e60

// @f4 0x140de7eb0
namespace f4m_140de7eb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIAliasFunctor@TESObjectREFRDef@@)
namespace TESObjectREFRDef {
    class IAliasFunctor {
    public:
        virtual ~IAliasFunctor() {}
    };
}

// src: RTTI (.?AVDeathItemAdder@?A0xf44e5b54@@; in an anonymous namespace in the original)
class DeathItemAdder : public TESObjectREFRDef::IAliasFunctor {
public:
    virtual ~DeathItemAdder() {}
};

// src: RTTI (slot 0 of DeathItemAdder's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DeathItemAdder* object, unsigned int flags)
{
    object->DeathItemAdder::~DeathItemAdder();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140de7eb0

// @f4 0x140de7f00
namespace f4m_140de7f00 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x218];
    unsigned char m220; // +0x220
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d40f10[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145ac6b70;
void* FUN_140de44f0(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140de7f00(Object* apArg1, int apArg2)
{
    DAT_145ac6b70 = 0;
    FUN_140de44f0(&apArg1->m220, apArg2);
    apArg1->m0 = DAT_142d40f10;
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
}   // namespace f4m_140de7f00

// @f4 0x140de7f80
namespace f4m_140de7f80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140ca0a90(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140de7f80(void* apArg1, int apArg2)
{
    FUN_140ca0a90(apArg1, apArg2);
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
}   // namespace f4m_140de7f80

// @f4 0x140de7fe0
namespace f4m_140de7fe0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIAliasFunctor@TESObjectREFRDef@@)
namespace TESObjectREFRDef {
    class IAliasFunctor {
    public:
        virtual ~IAliasFunctor() {}
    };
}

// src: RTTI (.?AVEnsureAliasCanBePickpocketedFunc@?A0xf44e5b54@@; in an anonymous namespace in the original)
class EnsureAliasCanBePickpocketedFunc : public TESObjectREFRDef::IAliasFunctor {
public:
    virtual ~EnsureAliasCanBePickpocketedFunc() {}
};

// src: RTTI (slot 0 of EnsureAliasCanBePickpocketedFunc's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(EnsureAliasCanBePickpocketedFunc* object, unsigned int flags)
{
    object->EnsureAliasCanBePickpocketedFunc::~EnsureAliasCanBePickpocketedFunc();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140de7fe0
